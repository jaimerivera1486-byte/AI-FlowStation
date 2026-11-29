"""MexiFLOW Industrial — Governance Routes

Authentication, sessions, approvals, executions, and audit logging.
"""

from __future__ import annotations

from typing import List, Optional
from datetime import datetime, timezone, timedelta
from fastapi import APIRouter, Depends, HTTPException, status, Query, Body
from fastapi.security import HTTPBearer, HTTPAuthorizationCredentials
from sqlalchemy.ext.asyncio import AsyncSession
from sqlalchemy import select, func, and_
from sqlalchemy.orm import selectinload
from pydantic import BaseModel, Field, ConfigDict
import hashlib
import secrets
import jwt

from mexiflow_industrial.domain.models import (
    Operator, Session, ApplicationRole, Permission,
    ApprovalRequest, ExecutionRequest, AuditEvent
)
from mexiflow_industrial.api.routes.base import (
    CRUDBase,
    PaginationParams,
    FilterParams,
    PaginatedResponse,
    get_pagination,
    get_filters,
    get_db,
    validate_ulid,
    get_trace_context,
    MessageResponse,
)
from mexiflow_industrial.core.logging import get_structured_logger, trace_context, log_audit
from mexiflow_industrial.config import get_config
from mexiflow_industrial.core.security import (
    hash_password, verify_password, create_access_token,
    create_refresh_token, decode_token, TokenData
)


router = APIRouter(prefix="/auth", tags=["Governance & Security"])
logger = get_structured_logger("governance")

security = HTTPBearer(auto_error=False)

operator_crud = CRUDBase[Operator, "OperatorCreate", "OperatorUpdate"](Operator)
session_crud = CRUDBase[Session, "SessionCreate", "SessionUpdate"](Session)
role_crud = CRUDBase[ApplicationRole, "ApplicationRoleCreate", "ApplicationRoleUpdate"](ApplicationRole)
approval_crud = CRUDBase[ApprovalRequest, "ApprovalRequestCreate", "ApprovalRequestUpdate"](ApprovalRequest)
execution_crud = CRUDBase[ExecutionRequest, "ExecutionRequestCreate", "ExecutionRequestUpdate"](ExecutionRequest)


# ─── Pydantic Schemas ───

class LoginRequest(BaseModel):
    username: str
    password: str
    mfa_code: Optional[str] = None


class LoginResponse(BaseModel):
    access_token: str
    refresh_token: str
    token_type: str = "bearer"
    expires_in: int
    operator: dict


class RefreshRequest(BaseModel):
    refresh_token: str


class OperatorBase(BaseModel):
    username: str = Field(..., min_length=3, max_length=64, pattern=r"^[a-zA-Z0-9_-]+$")
    email: Optional[str] = Field(None, max_length=256)
    full_name: str = Field(..., min_length=1, max_length=128)
    role_codes: List[str] = Field(default_factory=list)
    facility_ids: List[str] = Field(default_factory=list)


class OperatorCreate(OperatorBase):
    password: str = Field(..., min_length=12)


class OperatorUpdate(BaseModel):
    email: Optional[str] = Field(None, max_length=256)
    full_name: Optional[str] = Field(None, min_length=1, max_length=128)
    role_codes: Optional[List[str]] = None
    facility_ids: Optional[List[str]] = None
    is_active: Optional[bool] = None
    mfa_enabled: Optional[bool] = None


class OperatorResponse(BaseModel):
    model_config = ConfigDict(from_attributes=True)
    
    id: str
    username: str
    email: Optional[str]
    full_name: str
    role_codes: List[str]
    facility_ids: List[str]
    is_active: bool
    last_login: Optional[str]
    mfa_enabled: bool
    created_at: str


class SessionResponse(BaseModel):
    model_config = ConfigDict(from_attributes=True)
    
    id: str
    operator_id: str
    ip_address: Optional[str]
    user_agent: Optional[str]
    created_at: str
    expires_at: str
    last_activity: str
    is_active: bool
    mfa_verified: bool


class ApplicationRoleResponse(BaseModel):
    model_config = ConfigDict(from_attributes=True)
    
    id: str
    role_code: str
    name: str
    description: Optional[str]
    permissions: List[str]
    inherits_from_id: Optional[str]


class PermissionResponse(BaseModel):
    model_config = ConfigDict(from_attributes=True)
    
    id: str
    permission_code: str
    description: Optional[str]
    resource_type: str
    action: str


class ApprovalRequestBase(BaseModel):
    operation: str = Field(..., min_length=1, max_length=64)
    target_asset_id: Optional[str] = None
    parameters: dict = Field(default_factory=dict)
    justification: str = Field(..., min_length=1)
    risk_assessment: Optional[str] = None
    required_approvers: int = Field(1, ge=1, le=5)
    approver_role_codes: List[str] = Field(default_factory=list)
    expires_in_hours: int = Field(24, ge=1, le=168)


class ApprovalRequestCreate(ApprovalRequestBase):
    pass


class ApprovalAction(BaseModel):
    approver_id: str
    decision: str = Field(..., pattern=r"^(APPROVE|REJECT)$")
    rationale: str = Field(..., min_length=1)


class ApprovalRequestResponse(BaseModel):
    model_config = ConfigDict(from_attributes=True)
    
    id: str
    requester_id: str
    operation: str
    target_asset_id: Optional[str]
    parameters: dict
    justification: str
    risk_assessment: Optional[str]
    required_approvers: int
    approver_role_codes: List[str]
    status: str
    approvals: List[dict]
    created_at: str
    expires_at: str
    executed_at: Optional[str]
    executed_by: Optional[str]


class ExecutionRequestResponse(BaseModel):
    model_config = ConfigDict(from_attributes=True)
    
    id: str
    approval_request_id: str
    operator_id: str
    command: str
    target_endpoint_id: str
    expected_response: dict
    actual_response: Optional[dict]
    status: str
    sent_at: Optional[str]
    completed_at: Optional[str]


class AuditEventResponse(BaseModel):
    model_config = ConfigDict(from_attributes=True)
    
    id: str
    timestamp: str
    actor_id: Optional[str]
    actor_role: Optional[str]
    action: str
    resource_type: str
    resource_id: Optional[str]
    facility_id: Optional[str]
    details: dict
    result: str
    error_message: Optional[str]
    correlation_id: Optional[str]


# ─── Dependencies ───

async def get_current_operator(
    credentials: HTTPAuthorizationCredentials = Depends(security),
    db: AsyncSession = Depends(get_db),
) -> Operator:
    """Get current operator from JWT token."""
    if not credentials:
        raise HTTPException(
            status_code=status.HTTP_401_UNAUTHORIZED,
            detail="Not authenticated",
            headers={"WWW-Authenticate": "Bearer"},
        )
    
    try:
        token_data = decode_token(credentials.credentials)
    except jwt.ExpiredSignatureError:
        raise HTTPException(
            status_code=status.HTTP_401_UNAUTHORIZED,
            detail="Token expired",
            headers={"WWW-Authenticate": "Bearer"},
        )
    except jwt.PyJWTError:
        raise HTTPException(
            status_code=status.HTTP_401_UNAUTHORIZED,
            detail="Invalid token",
            headers={"WWW-Authenticate": "Bearer"},
        )
    
    # Get session
    session = await db.get(Session, token_data.session_id)
    if not session or not session.is_active:
        raise HTTPException(
            status_code=status.HTTP_401_UNAUTHORIZED,
            detail="Session invalid or expired",
            headers={"WWW-Authenticate": "Bearer"},
        )
    
    # Check session expiry
    if session.expires_at < datetime.now(timezone.utc):
        session.is_active = False
        await db.flush()
        raise HTTPException(
            status_code=status.HTTP_401_UNAUTHORIZED,
            detail="Session expired",
            headers={"WWW-Authenticate": "Bearer"},
        )
    
    # Update last activity
    session.last_activity = datetime.now(timezone.utc)
    await db.flush()
    
    # Get operator
    operator = await db.get(Operator, session.operator_id)
    if not operator or not operator.is_active:
        raise HTTPException(
            status_code=status.HTTP_401_UNAUTHORIZED,
            detail="Operator not found or inactive",
        )
    
    return operator


async def require_permission(
    permission_code: str,
    operator: Operator = Depends(get_current_operator),
    db: AsyncSession = Depends(get_db),
) -> Operator:
    """Check if operator has required permission."""
    # Get operator's roles
    roles = await db.execute(
        select(ApplicationRole).where(ApplicationRole.role_code.in_(operator.role_codes))
    )
    operator_roles = list(roles.scalars().all())
    
    # Check permissions (including inherited)
    for role in operator_roles:
        all_perms = set(role.permissions)
        # Check inherited roles
        current = role.inherits_from
        while current:
            parent = await db.get(ApplicationRole, current)
            if parent:
                all_perms.update(parent.permissions)
                current = parent.inherits_from
            else:
                break
        
        if permission_code in all_perms:
            return operator
    
    raise HTTPException(
        status_code=status.HTTP_403_FORBIDDEN,
        detail=f"Permission denied: {permission_code} required",
    )


# ─── Auth Routes ───

@router.post(
    "/login",
    response_model=LoginResponse,
    summary="Operator login",
)
async def login(
    login_req: LoginRequest,
    db: AsyncSession = Depends(get_db),
    trace: dict = Depends(get_trace_context),
):
    """Authenticate operator and create session."""
    with trace_context(trace_id=trace.get("trace_id")):
        # Find operator
        result = await db.execute(
            select(Operator).where(Operator.username == login_req.username)
        )
        operator = result.scalar_one_or_none()
    
    if not operator or not operator.is_active:
        log_audit(
            action="auth.login_failed",
            resource_type="session",
            details={"username": login_req.username, "reason": "invalid_credentials"},
            result="FAILURE",
        )
        raise HTTPException(
            status_code=status.HTTP_401_UNAUTHORIZED,
            detail="Invalid credentials",
        )
    
    # Verify password
    if not verify_password(login_req.password, operator.password_hash):
        log_audit(
            action="auth.login_failed",
            resource_type="session",
            actor_id=operator.id,
            details={"username": login_req.username, "reason": "invalid_password"},
            result="FAILURE",
        )
        raise HTTPException(
            status_code=status.HTTP_401_UNAUTHORIZED,
            detail="Invalid credentials",
        )
    
    # Check MFA if enabled
    if operator.mfa_enabled:
        if not login_req.mfa_code:
            raise HTTPException(
                status_code=status.HTTP_400_BAD_REQUEST,
                detail="MFA code required",
            )
        # TODO: Verify TOTP code
        # For now, accept any 6-digit code
        if not login_req.mfa_code.isdigit() or len(login_req.mfa_code) != 6:
            raise HTTPException(
                status_code=status.HTTP_400_BAD_REQUEST,
                detail="Invalid MFA code format",
            )
    
    config = get_config()
    security_config = config.security
    
    # Create session
    session_id = str(__import__("ulid").new())
    expires_at = datetime.now(timezone.utc) + timedelta(minutes=security_config.access_token_expire_minutes)
    
    session = Session(
        id=session_id,
        operator_id=operator.id,
        token_hash=hashlib.sha256(secrets.token_bytes(32)).hexdigest(),
        expires_at=expires_at,
        mfa_verified=operator.mfa_enabled,
    )
    db.add(session)
    await db.flush()
    
    # Create tokens
    access_token = create_access_token(
        TokenData(
            sub=operator.id,
            username=operator.username,
            roles=operator.role_codes,
            session_id=session_id,
        )
    )
    
    refresh_token = create_refresh_token(
        TokenData(
            sub=operator.id,
            username=operator.username,
            roles=operator.role_codes,
            session_id=session_id,
        )
    )
    
    # Update operator last login
    operator.last_login = datetime.now(timezone.utc)
    await db.flush()
    
    log_audit(
        action="auth.login",
        resource_type="session",
        resource_id=session_id,
        actor_id=operator.id,
        actor_role=operator.role_codes[0] if operator.role_codes else "unknown",
        details={"username": operator.username, "mfa_verified": operator.mfa_enabled},
        result="SUCCESS",
    )
    
    return LoginResponse(
        access_token=access_token,
        refresh_token=refresh_token,
        expires_in=security_config.access_token_expire_minutes * 60,
        operator=OperatorResponse.model_validate(operator).model_dump(),
    )


@router.post(
    "/refresh",
    response_model=LoginResponse,
    summary="Refresh access token",
)
async def refresh_token(
    refresh_req: RefreshRequest,
    db: AsyncSession = Depends(get_db),
):
    """Refresh access token using refresh token."""
    try:
        token_data = decode_token(refresh_req.refresh_token)
    except jwt.ExpiredSignatureError:
        raise HTTPException(status_code=401, detail="Refresh token expired")
    except jwt.PyJWTError:
        raise HTTPException(status_code=401, detail="Invalid refresh token")
    
    # Verify session still valid
    session = await db.get(Session, token_data.session_id)
    if not session or not session.is_active:
        raise HTTPException(status_code=401, detail="Session invalid")
    
    if session.expires_at < datetime.now(timezone.utc):
        session.is_active = False
        await db.flush()
        raise HTTPException(status_code=401, detail="Session expired")
    
    # Get operator
    operator = await db.get(Operator, session.operator_id)
    if not operator or not operator.is_active:
        raise HTTPException(status_code=401, detail="Operator not found or inactive")
    
    config = get_config()
    security_config = config.security
    
    # Create new access token
    access_token = create_access_token(
        TokenData(
            sub=operator.id,
            username=operator.username,
            roles=operator.role_codes,
            session_id=token_data.session_id,
        )
    )
    
    # Create new refresh token
    new_refresh_token = create_refresh_token(
        TokenData(
            sub=operator.id,
            username=operator.username,
            roles=operator.role_codes,
            session_id=token_data.session_id,
        )
    )
    
    return LoginResponse(
        access_token=access_token,
        refresh_token=new_refresh_token,
        expires_in=security_config.access_token_expire_minutes * 60,
        operator=OperatorResponse.model_validate(operator).model_dump(),
    )


@router.post(
    "/logout",
    response_model=MessageResponse,
    summary="Operator logout",
)
async def logout(
    operator: Operator = Depends(get_current_operator),
    credentials: HTTPAuthorizationCredentials = Depends(security),
    db: AsyncSession = Depends(get_db),
    trace: dict = Depends(get_trace_context),
):
    """Logout operator (invalidate session)."""
    # Extract session ID from token
    token_data = decode_token(credentials.credentials)
    session = await db.get(Session, token_data.session_id)
    
    if session:
        with trace_context(trace_id=trace.get("trace_id")):
            session.is_active = False
            await db.flush()
    
    log_audit(
        action="auth.logout",
        resource_type="session",
        resource_id=token_data.session_id,
        actor_id=operator.id,
        result="SUCCESS",
    )
    
    return MessageResponse(message="Logged out successfully")


@router.get(
    "/me",
    response_model=OperatorResponse,
    summary="Get current operator",
)
async def get_current_operator_info(
    operator: Operator = Depends(get_current_operator),
):
    """Get current operator information."""
    return OperatorResponse.model_validate(operator)


# ─── Operator Management ───

@router.post(
    "/operators",
    response_model=OperatorResponse,
    status_code=status.HTTP_201_CREATED,
    summary="Create operator (admin only)",
)
async def create_operator(
    operator_in: OperatorCreate,
    operator: Operator = Depends(require_permission("operator:create")),
    db: AsyncSession = Depends(get_db),
    trace: dict = Depends(get_trace_context),
):
    """Create a new operator (requires admin permission)."""
    # Check username uniqueness
    existing = await db.execute(
        select(Operator).where(Operator.username == operator_in.username)
    )
    if existing.scalar_one_or_none():
        raise HTTPException(status_code=409, detail="Username already exists")
    
    if operator_in.email:
        existing = await db.execute(
            select(Operator).where(Operator.email == operator_in.email)
        )
        if existing.scalar_one_or_none():
            raise HTTPException(status_code=409, detail="Email already exists")
    
    # Validate role codes
    for role_code in operator_in.role_codes:
        role = await db.execute(
            select(ApplicationRole).where(ApplicationRole.role_code == role_code)
        )
        if not role.scalar_one_or_none():
            raise HTTPException(status_code=404, detail=f"Role '{role_code}' not found")
    
    # Validate facility IDs
    for fid in operator_in.facility_ids:
        validate_ulid(fid, "facility_id")
        facility = await db.get(Facility, fid)
        if not facility:
            raise HTTPException(status_code=404, detail=f"Facility {fid} not found")
    
    with trace_context(trace_id=trace.get("trace_id")):
        new_operator = Operator(
            username=operator_in.username,
            email=operator_in.email,
            full_name=operator_in.full_name,
            role_codes=operator_in.role_codes,
            facility_ids=operator_in.facility_ids,
            password_hash=hash_password(operator_in.password),
        )
        db.add(new_operator)
        await db.flush()
        await db.refresh(new_operator)
    
    log_audit(
        action="operator.create",
        resource_type="operator",
        resource_id=new_operator.id,
        actor_id=operator.id,
        details={"username": new_operator.username, "roles": new_operator.role_codes},
        result="SUCCESS",
    )
    
    return OperatorResponse.model_validate(new_operator)


@router.get(
    "/operators",
    response_model=PaginatedResponse[OperatorResponse],
    summary="List operators",
)
async def list_operators(
    is_active: Optional[bool] = Query(None),
    pagination: PaginationParams = Depends(get_pagination),
    filters: FilterParams = Depends(get_filters),
    operator: Operator = Depends(require_permission("operator:read")),
    db: AsyncSession = Depends(get_db),
    trace: dict = Depends(get_trace_context),
):
    """List operators (requires read permission)."""
    extra_filters = []
    if is_active is not None:
        extra_filters.append(Operator.is_active == is_active)
    
    with trace_context(trace_id=trace.get("trace_id")):
        items, total = await operator_crud.get_multi(
            db, pagination=pagination, filters=filters, extra_filters=extra_filters
        )
    
    return PaginatedResponse.create(
        items=[OperatorResponse.model_validate(i) for i in items],
        total=total,
        pagination=pagination,
    )


# ─── Roles & Permissions ───

@router.get(
    "/roles",
    response_model=List[ApplicationRoleResponse],
    summary="List application roles",
)
async def list_roles(
    operator: Operator = Depends(require_permission("role:read")),
    db: AsyncSession = Depends(get_db),
    trace: dict = Depends(get_trace_context),
):
    """List all application roles."""
    with trace_context(trace_id=trace.get("trace_id")):
        result = await db.execute(select(ApplicationRole).order_by(ApplicationRole.role_code))
        roles = list(result.scalars().all())
    
    return [ApplicationRoleResponse.model_validate(r) for r in roles]


@router.get(
    "/permissions",
    response_model=List[PermissionResponse],
    summary="List permissions",
)
async def list_permissions(
    operator: Operator = Depends(require_permission("permission:read")),
    db: AsyncSession = Depends(get_db),
    trace: dict = Depends(get_trace_context),
):
    """List all permissions."""
    with trace_context(trace_id=trace.get("trace_id")):
        result = await db.execute(select(Permission).order_by(Permission.permission_code))
        perms = list(result.scalars().all())
    
    return [PermissionResponse.model_validate(p) for p in perms]


# ─── Approval Requests ───

@router.post(
    "/approvals",
    response_model=ApprovalRequestResponse,
    status_code=status.HTTP_201_CREATED,
    summary="Create approval request",
)
async def create_approval_request(
    approval_in: ApprovalRequestCreate,
    operator: Operator = Depends(get_current_operator),
    db: AsyncSession = Depends(get_db),
    trace: dict = Depends(get_trace_context),
):
    """Create an approval request for a protected operation."""
    # Verify target asset if provided
    if approval_in.target_asset_id:
        validate_ulid(approval_in.target_asset_id, "target_asset_id")
        asset = await db.get(Asset, approval_in.target_asset_id)
        if not asset:
            raise HTTPException(status_code=404, detail="Target asset not found")
    
    # Verify approver roles exist
    for role_code in approval_in.approver_role_codes:
        role = await db.execute(
            select(ApplicationRole).where(ApplicationRole.role_code == role_code)
        )
        if not role.scalar_one_or_none():
            raise HTTPException(status_code=404, detail=f"Approver role '{role_code}' not found")
    
    expires_at = datetime.now(timezone.utc) + timedelta(hours=approval_in.expires_in_hours)
    
    with trace_context(trace_id=trace.get("trace_id")):
        approval = ApprovalRequest(
            requester_id=operator.id,
            operation=approval_in.operation,
            target_asset_id=approval_in.target_asset_id,
            parameters=approval_in.parameters,
            justification=approval_in.justification,
            risk_assessment=approval_in.risk_assessment,
            required_approvers=approval_in.required_approvers,
            approver_role_codes=approval_in.approver_role_codes,
            expires_at=expires_at,
        )
        db.add(approval)
        await db.flush()
        await db.refresh(approval)
    
    log_audit(
        action="approval.request",
        resource_type="approval",
        resource_id=approval.id,
        actor_id=operator.id,
        details={"operation": approval.operation, "asset": approval.target_asset_id},
        result="SUCCESS",
    )
    
    return ApprovalRequestResponse.model_validate(approval)


@router.get(
    "/approvals",
    response_model=PaginatedResponse[ApprovalRequestResponse],
    summary="List approval requests",
)
async def list_approval_requests(
    status: Optional[str] = Query(None, pattern=r"^(PENDING|APPROVED|REJECTED|EXPIRED|CANCELLED)$"),
    requester_id: Optional[str] = Query(None),
    pagination: PaginationParams = Depends(get_pagination),
    filters: FilterParams = Depends(get_filters),
    operator: Operator = Depends(get_current_operator),
    db: AsyncSession = Depends(get_db),
    trace: dict = Depends(get_trace_context),
):
    """List approval requests."""
    extra_filters = []
    if status:
        extra_filters.append(ApprovalRequest.status == status)
    if requester_id:
        validate_ulid(requester_id)
        extra_filters.append(ApprovalRequest.requester_id == requester_id)
    
    with trace_context(trace_id=trace.get("trace_id")):
        items, total = await approval_crud.get_multi(
            db, pagination=pagination, filters=filters, extra_filters=extra_filters
        )
    
    return PaginatedResponse.create(
        items=[ApprovalRequestResponse.model_validate(i) for i in items],
        total=total,
        pagination=pagination,
    )


@router.get(
    "/approvals/{approval_id}",
    response_model=ApprovalRequestResponse,
    summary="Get approval request",
)
async def get_approval_request(
    approval_id: str,
    operator: Operator = Depends(get_current_operator),
    db: AsyncSession = Depends(get_db),
    trace: dict = Depends(get_trace_context),
):
    """Get approval request details."""
    validate_ulid(approval_id)
    
    with trace_context(trace_id=trace.get("trace_id")):
        approval = await approval_crud.get(db, approval_id)
    
    if not approval:
        raise HTTPException(status_code=404, detail="Approval request not found")
    
    return ApprovalRequestResponse.model_validate(approval)


@router.post(
    "/approvals/{approval_id}/action",
    response_model=ApprovalRequestResponse,
    summary="Approve or reject approval request",
)
async def action_approval_request(
    approval_id: str,
    action: ApprovalAction,
    operator: Operator = Depends(get_current_operator),
    db: AsyncSession = Depends(get_db),
    trace: dict = Depends(get_trace_context),
):
    """Approve or reject an approval request."""
    validate_ulid(approval_id)
    validate_ulid(action.approver_id, "approver_id")
    
    with trace_context(trace_id=trace.get("trace_id")):
        approval = await approval_crud.get(db, approval_id)
    
    if not approval:
        raise HTTPException(status_code=404, detail="Approval request not found")
    
    if approval.status != "PENDING":
        raise HTTPException(status_code=409, detail=f"Approval is not pending (status: {approval.status})")
    
    if approval.expires_at < datetime.now(timezone.utc):
        approval.status = "EXPIRED"
        await db.flush()
        raise HTTPException(status_code=409, detail="Approval request has expired")
    
    # Check if approver has required role
    approver = await db.get(Operator, action.approver_id)
    if not approver:
        raise HTTPException(status_code=404, detail="Approver not found")
    
    has_role = any(role in approver.role_codes for role in approval.approver_role_codes)
    if not has_role:
        raise HTTPException(status_code=403, detail="Approver does not have required role")
    
    # Check if already approved by this approver
    for existing in approval.approvals:
        if existing.get("approver_id") == action.approver_id:
            raise HTTPException(status_code=409, detail="Already voted on this approval")
    
    # Add approval
    approval.approvals.append({
        "approver_id": action.approver_id,
        "decision": action.decision,
        "rationale": action.rationale,
        "timestamp": datetime.now(timezone.utc).isoformat(),
    })
    
    # Check if approved
    approve_count = sum(1 for a in approval.approvals if a["decision"] == "APPROVE")
    reject_count = sum(1 for a in approval.approvals if a["decision"] == "REJECT")
    
    if reject_count > 0:
        approval.status = "REJECTED"
    elif approve_count >= approval.required_approvers:
        approval.status = "APPROVED"
    
    await db.flush()
    await db.refresh(approval)
    
    log_audit(
        action="approval.action",
        resource_type="approval",
        resource_id=approval_id,
        actor_id=operator.id,
        details={"decision": action.decision, "approve_count": approve_count},
        result="SUCCESS",
    )
    
    return ApprovalRequestResponse.model_validate(approval)


# ─── Execution Requests ───

@router.get(
    "/executions",
    response_model=PaginatedResponse[ExecutionRequestResponse],
    summary="List execution requests",
)
async def list_executions(
    status: Optional[str] = Query(None, pattern=r"^(QUEUED|SENDING|SENT|CONFIRMED|FAILED|TIMEOUT)$"),
    operator_id: Optional[str] = Query(None),
    pagination: PaginationParams = Depends(get_pagination),
    filters: FilterParams = Depends(get_filters),
    operator: Operator = Depends(require_permission("execution:read")),
    db: AsyncSession = Depends(get_db),
    trace: dict = Depends(get_trace_context),
):
    """List execution requests."""
    extra_filters = []
    if status:
        extra_filters.append(ExecutionRequest.status == status)
    if operator_id:
        validate_ulid(operator_id)
        extra_filters.append(ExecutionRequest.operator_id == operator_id)
    
    with trace_context(trace_id=trace.get("trace_id")):
        items, total = await execution_crud.get_multi(
            db, pagination=pagination, filters=filters, extra_filters=extra_filters
        )
    
    return PaginatedResponse.create(
        items=[ExecutionRequestResponse.model_validate(i) for i in items],
        total=total,
        pagination=pagination,
    )


# ─── Audit Events ───

@router.get(
    "/audit",
    response_model=PaginatedResponse[AuditEventResponse],
    summary="Query audit events",
)
async def query_audit_events(
    actor_id: Optional[str] = Query(None),
    action: Optional[str] = Query(None),
    resource_type: Optional[str] = Query(None),
    facility_id: Optional[str] = Query(None),
    start_time: Optional[str] = Query(None),
    end_time: Optional[str] = Query(None),
    result: Optional[str] = Query(None, pattern=r"^(SUCCESS|FAILURE|DENIED|ERROR)$"),
    pagination: PaginationParams = Depends(get_pagination),
    filters: FilterParams = Depends(get_filters),
    operator: Operator = Depends(require_permission("audit:read")),
    db: AsyncSession = Depends(get_db),
    trace: dict = Depends(get_trace_context),
):
    """Query audit events."""
    extra_filters = []
    
    if actor_id:
        validate_ulid(actor_id)
        extra_filters.append(AuditEvent.actor_id == actor_id)
    if action:
        extra_filters.append(AuditEvent.action == action)
    if resource_type:
        extra_filters.append(AuditEvent.resource_type == resource_type)
    if facility_id:
        validate_ulid(facility_id)
        extra_filters.append(AuditEvent.facility_id == facility_id)
    if result:
        extra_filters.append(AuditEvent.result == result)
    if start_time:
        try:
            start_ts = datetime.fromisoformat(start_time.replace("Z", "+00:00"))
            extra_filters.append(AuditEvent.timestamp >= start_ts)
        except ValueError:
            raise HTTPException(status_code=400, detail="Invalid start_time format")
    if end_time:
        try:
            end_ts = datetime.fromisoformat(end_time.replace("Z", "+00:00"))
            extra_filters.append(AuditEvent.timestamp <= end_ts)
        except ValueError:
            raise HTTPException(status_code=400, detail="Invalid end_time format")
    
    # Default: last 7 days
    if not start_time and not end_time:
        default_start = datetime.now(timezone.utc) - timedelta(days=7)
        extra_filters.append(AuditEvent.timestamp >= default_start)
    
    with trace_context(trace_id=trace.get("trace_id")):
        query = select(AuditEvent).where(*extra_filters).order_by(AuditEvent.timestamp.desc())
        count_query = select(func.count(AuditEvent.id)).where(*extra_filters)
        
        query = query.offset(pagination.offset).limit(pagination.limit)
        
        result = await db.execute(query)
        items = list(result.scalars().all())
        
        count_result = await db.execute(count_query)
        total = count_result.scalar_one()
    
    return PaginatedResponse.create(
        items=[AuditEventResponse.model_validate(i) for i in items],
        total=total,
        pagination=pagination,
    )


# ─── Security Status ───

@router.get(
    "/security/status",
    response_model=dict,
    summary="Get security status",
)
async def get_security_status(
    operator: Operator = Depends(get_current_operator),
    db: AsyncSession = Depends(get_db),
    trace: dict = Depends(get_trace_context),
):
    """Get current security status."""
    config = get_config()
    
    # Active sessions
    active_sessions = await db.execute(
        select(func.count(Session.id)).where(
            Session.is_active == True,
            Session.expires_at > datetime.now(timezone.utc)
        )
    )
    session_count = active_sessions.scalar_one()
    
    # Failed logins (last hour)
    recent_failures = await db.execute(
        select(func.count(AuditEvent.id)).where(
            AuditEvent.action == "auth.login_failed",
            AuditEvent.timestamp >= datetime.now(timezone.utc) - timedelta(hours=1)
        )
    )
    failed_logins = recent_failures.scalar_one()
    
    return {
        "peu_integration": {
            "enabled": config.peu.enabled,
            "protected_execution": config.peu.protected_execution_enabled,
            "status": "DISABLED - Future integration" if not config.peu.enabled else "CONFIGURED",
        },
        "fc_flow_integration": {
            "enabled": config.fc_flow.enabled,
            "status": "DISABLED - Future integration" if not config.fc_flow.enabled else "CONFIGURED",
        },
        "sessions": {
            "active": session_count,
            "max_per_operator": 5,
        },
        "authentication": {
            "mfa_required_roles": config.security.require_mfa_for_roles,
            "session_timeout_minutes": config.security.access_token_expire_minutes,
            "max_failed_attempts": config.security.max_failed_login_attempts,
            "lockout_minutes": config.security.lockout_duration_minutes,
        },
        "recent_activity": {
            "failed_logins_last_hour": failed_logins,
        },
        "protected_execution": {
            "enabled": False,  # NEVER enabled without real PEU
            "note": "Protected execution requires real PEU authorization",
        },
    }