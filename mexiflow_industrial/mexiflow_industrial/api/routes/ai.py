"""MexiFLOW Industrial — AI Specialist Routes

Analysis requests, specialist responses, dual-agent challenge, and operator decisions.
"""

from __future__ import annotations

from typing import List, Optional
from datetime import datetime, timezone
from fastapi import APIRouter, Depends, HTTPException, status, Query
from sqlalchemy.ext.asyncio import AsyncSession
from sqlalchemy import select, func
from sqlalchemy.orm import selectinload
from pydantic import BaseModel, Field, ConfigDict

from mexiflow_industrial.domain.models import (
    AnalysisRequest, AIResponse, DualAgentChallenge, OperatorDecision,
    AIAgentRole, ModelProvider, AIModel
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


router = APIRouter(prefix="/ai", tags=["AI Specialists"])
logger = get_structured_logger("ai")

analysis_crud = CRUDBase[AnalysisRequest, "AnalysisRequestCreate", "AnalysisRequestUpdate"](AnalysisRequest)
response_crud = CRUDBase[AIResponse, "AIResponseCreate", "AIResponseUpdate"](AIResponse)
challenge_crud = CRUDBase[DualAgentChallenge, "DualAgentChallengeCreate", "DualAgentChallengeUpdate"](DualAgentChallenge)
decision_crud = CRUDBase[OperatorDecision, "OperatorDecisionCreate", "OperatorDecisionUpdate"](OperatorDecision)
role_crud = CRUDBase[AIAgentRole, "AIAgentRoleCreate", "AIAgentRoleUpdate"](AIAgentRole)


# ─── Pydantic Schemas ───

class AnalysisRequestBase(BaseModel):
    session_id: Optional[str] = None
    trigger_type: str = Field(..., pattern=r"^(incident_created|alarm_escalated|operator_request|scheduled|threshold_breach)$")
    trigger_ref_id: Optional[str] = None
    assigned_roles: List[str] = Field(..., min_length=1)
    context: dict = Field(default_factory=dict)
    evidence_refs: List[str] = Field(default_factory=list)
    priority: str = Field("NORMAL", pattern=r"^(LOW|NORMAL|HIGH|URGENT)$")
    timeout_seconds: int = Field(120, ge=10, le=600)


class AnalysisRequestCreate(AnalysisRequestBase):
    pass


class AnalysisRequestUpdate(BaseModel):
    priority: Optional[str] = Field(None, pattern=r"^(LOW|NORMAL|HIGH|URGENT)$")
    timeout_seconds: Optional[int] = Field(None, ge=10, le=600)


class AnalysisRequestResponse(BaseModel):
    model_config = ConfigDict(from_attributes=True)
    
    id: str
    session_id: Optional[str]
    trigger_type: str
    trigger_ref_id: Optional[str]
    assigned_roles: List[str]
    context: dict
    evidence_refs: List[str]
    priority: str
    timeout_seconds: int
    status: str
    started_at: Optional[str]
    completed_at: Optional[str]
    created_at: str


class AnalysisRequestDetailResponse(AnalysisRequestResponse):
    responses: List[dict] = Field(default_factory=list)
    challenges: List[dict] = Field(default_factory=list)
    decisions: List[dict] = Field(default_factory=list)


class AIResponseBase(BaseModel):
    request_id: str
    role_id: str
    model_id: str
    content: str
    reasoning: Optional[str] = None
    evidence_cited: List[str] = Field(default_factory=list)
    confidence: float = Field(0.0, ge=0.0, le=1.0)
    uncertainty_notes: Optional[str] = None
    hypotheses: List[dict] = Field(default_factory=list)
    recommendations: List[dict] = Field(default_factory=list)
    raw_response: Optional[str] = None
    latency_ms: int = 0
    token_usage: dict = Field(default_factory=dict)
    status: str = Field("SUCCESS", pattern=r"^(SUCCESS|PARTIAL|ERROR|FILTERED)$")


class AIResponseCreate(AIResponseBase):
    pass


class AIResponseResponse(BaseModel):
    model_config = ConfigDict(from_attributes=True)
    
    id: str
    request_id: str
    role_id: str
    model_id: str
    content: str
    reasoning: Optional[str]
    evidence_cited: List[str]
    confidence: float
    uncertainty_notes: Optional[str]
    hypotheses: List[dict]
    recommendations: List[dict]
    latency_ms: int
    token_usage: dict
    status: str
    created_at: str


class DualAgentChallengeResponse(BaseModel):
    model_config = ConfigDict(from_attributes=True)
    
    id: str
    request_id: str
    primary_response_id: str
    challenger_response_id: str
    coordinator_response_id: Optional[str]
    disagreements: List[dict]
    consensus_reached: bool
    consolidated_recommendation: Optional[str]
    created_at: str


class OperatorDecisionBase(BaseModel):
    request_id: str
    incident_id: Optional[str] = None
    operator_id: str
    decision: str = Field(..., pattern=r"^(ACCEPT|REJECT|MODIFY|DEFER|ESCALATE)$")
    rationale: str = Field(..., min_length=1)
    modifications: dict = Field(default_factory=dict)
    acknowledged_recommendations: List[str] = Field(default_factory=list)
    rejected_recommendations: List[dict] = Field(default_factory=list)


class OperatorDecisionCreate(OperatorDecisionBase):
    pass


class OperatorDecisionResponse(BaseModel):
    model_config = ConfigDict(from_attributes=True)
    
    id: str
    request_id: str
    incident_id: Optional[str]
    operator_id: str
    decision: str
    rationale: str
    modifications: dict
    acknowledged_recommendations: List[str]
    rejected_recommendations: List[dict]
    created_at: str


# ─── Role Management Schemas ───

class AIAgentRoleBase(BaseModel):
    role_code: str = Field(..., min_length=1, max_length=32, pattern=r"^[A-Z_]+$")
    name: str = Field(..., min_length=1, max_length=128)
    description: Optional[str] = None
    system_prompt: str = Field(..., min_length=1)
    capabilities: List[str] = Field(default_factory=list)
    required_evidence_types: List[str] = Field(default_factory=list)
    model_preferences: dict = Field(default_factory=dict)


class AIAgentRoleCreate(AIAgentRoleBase):
    pass


class AIAgentRoleUpdate(BaseModel):
    name: Optional[str] = Field(None, min_length=1, max_length=128)
    description: Optional[str] = None
    system_prompt: Optional[str] = None
    capabilities: Optional[List[str]] = None
    required_evidence_types: Optional[List[str]] = None
    model_preferences: Optional[dict] = None
    is_active: Optional[bool] = None


class AIAgentRoleResponse(BaseModel):
    model_config = ConfigDict(from_attributes=True)
    
    id: str
    role_code: str
    name: str
    description: Optional[str]
    system_prompt: str
    capabilities: List[str]
    required_evidence_types: List[str]
    model_preferences: dict
    is_active: bool
    created_at: str
    updated_at: str


# ─── Routes ───

# Analysis Requests

@router.post(
    "/analysis",
    response_model=AnalysisRequestResponse,
    status_code=status.HTTP_201_CREATED,
    summary="Create analysis request",
)
async def create_analysis_request(
    request_in: AnalysisRequestCreate,
    db: AsyncSession = Depends(get_db),
    trace: dict = Depends(get_trace_context),
):
    """Create a new AI analysis request."""
    # Validate trigger reference
    if request_in.trigger_ref_id:
        validate_ulid(request_in.trigger_ref_id, "trigger_ref_id")
    
    # Validate roles exist
    for role_code in request_in.assigned_roles:
        role = await db.execute(
            select(AIAgentRole).where(AIAgentRole.role_code == role_code)
        )
        if not role.scalar_one_or_none():
            raise HTTPException(status_code=404, detail=f"Role '{role_code}' not found")
    
    # Validate evidence references
    for ref in request_in.evidence_refs:
        validate_ulid(ref, "evidence_ref")
    
    with trace_context(trace_id=trace.get("trace_id")):
        request = await analysis_crud.create(db, request_in)
    
    log_audit(
        action="ai.analysis_request",
        resource_type="ai",
        resource_id=request.id,
        details={"trigger_type": request.trigger_type, "roles": request.assigned_roles},
        result="SUCCESS",
    )
    
    return AnalysisRequestResponse.model_validate(request)


@router.get(
    "/analysis",
    response_model=PaginatedResponse[AnalysisRequestResponse],
    summary="List analysis requests",
)
async def list_analysis_requests(
    status: Optional[str] = Query(None, pattern=r"^(QUEUED|ROUTING|IN_PROGRESS|CHALLENGE_PHASE|COMPLETED|FAILED|TIMEOUT)$"),
    trigger_type: Optional[str] = Query(None),
    pagination: PaginationParams = Depends(get_pagination),
    filters: FilterParams = Depends(get_filters),
    db: AsyncSession = Depends(get_db),
    trace: dict = Depends(get_trace_context),
):
    """List analysis requests."""
    extra_filters = []
    if status:
        extra_filters.append(AnalysisRequest.status == status)
    if trigger_type:
        extra_filters.append(AnalysisRequest.trigger_type == trigger_type)
    
    with trace_context(trace_id=trace.get("trace_id")):
        items, total = await analysis_crud.get_multi(
            db, pagination=pagination, filters=filters, extra_filters=extra_filters
        )
    
    return PaginatedResponse.create(
        items=[AnalysisRequestResponse.model_validate(i) for i in items],
        total=total,
        pagination=pagination,
    )


@router.get(
    "/analysis/{request_id}",
    response_model=AnalysisRequestDetailResponse,
    summary="Get analysis request with responses",
)
async def get_analysis_request(
    request_id: str,
    db: AsyncSession = Depends(get_db),
    trace: dict = Depends(get_trace_context),
):
    """Get analysis request with all responses, challenges, and decisions."""
    validate_ulid(request_id)
    
    with trace_context(trace_id=trace.get("trace_id")):
        result = await db.execute(
            select(AnalysisRequest)
            .options(
                selectinload(AnalysisRequest.responses).selectinload(AIResponse.role),
                selectinload(AnalysisRequest.challenges),
                selectinload(AnalysisRequest.decisions),
            )
            .where(AnalysisRequest.id == request_id)
        )
        request = result.scalar_one_or_none()
    
    if not request:
        raise HTTPException(status_code=404, detail="Analysis request not found")
    
    response = AnalysisRequestDetailResponse.model_validate(request)
    
    # Add response details
    response.responses = [
        {
            "id": r.id,
            "role_id": r.role_id,
            "role_code": r.role.role_code if r.role else "UNKNOWN",
            "model_id": r.model_id,
            "content": r.content,
            "reasoning": r.reasoning,
            "evidence_cited": r.evidence_cited,
            "confidence": r.confidence,
            "uncertainty_notes": r.uncertainty_notes,
            "hypotheses": r.hypotheses,
            "recommendations": r.recommendations,
            "status": r.status,
            "latency_ms": r.latency_ms,
            "token_usage": r.token_usage,
            "created_at": r.created_at.isoformat(),
        }
        for r in request.responses
    ]
    
    response.challenges = [
        {
            "id": c.id,
            "primary_response_id": c.primary_response_id,
            "challenger_response_id": c.challenger_response_id,
            "coordinator_response_id": c.coordinator_response_id,
            "disagreements": c.disagreements,
            "consensus_reached": c.consensus_reached,
            "consolidated_recommendation": c.consolidated_recommendation,
        }
        for c in request.challenges
    ]
    
    response.decisions = [
        {
            "id": d.id,
            "decision": d.decision,
            "operator_id": d.operator_id,
            "rationale": d.rationale,
        }
        for d in request.decisions
    ]
    
    return response


# AI Responses

@router.get(
    "/responses/{response_id}",
    response_model=AIResponseResponse,
    summary="Get AI response",
)
async def get_ai_response(
    response_id: str,
    db: AsyncSession = Depends(get_db),
    trace: dict = Depends(get_trace_context),
):
    """Get a single AI response."""
    validate_ulid(response_id)
    
    with trace_context(trace_id=trace.get("trace_id")):
        result = await db.execute(
            select(AIResponse)
            .options(
                selectinload(AIResponse.role),
                selectinload(AIResponse.model),
            )
            .where(AIResponse.id == response_id)
        )
        response = result.scalar_one_or_none()
    
    if not response:
        raise HTTPException(status_code=404, detail="AI response not found")
    
    return AIResponseResponse.model_validate(response)


# Dual-Agent Challenge

@router.post(
    "/analysis/{request_id}/challenge",
    response_model=DualAgentChallengeResponse,
    status_code=status.HTTP_201_CREATED,
    summary="Run dual-agent challenge",
)
async def run_dual_agent_challenge(
    request_id: str,
    primary_response_id: str = Query(..., description="Primary analyst response ID"),
    challenger_response_id: str = Query(..., description="Challenger response ID"),
    coordinator_response_id: Optional[str] = Query(None, description="Optional coordinator response ID"),
    db: AsyncSession = Depends(get_db),
    trace: dict = Depends(get_trace_context),
):
    """Create a dual-agent challenge for an analysis request."""
    config = get_config()
    
    if not config.ai.dual_agent_challenge_enabled:
        raise HTTPException(status_code=400, detail="Dual-agent challenge is disabled")
    
    validate_ulid(request_id)
    validate_ulid(primary_response_id)
    validate_ulid(challenger_response_id)
    if coordinator_response_id:
        validate_ulid(coordinator_response_id)
    
    # Verify responses belong to request
    for rid in [primary_response_id, challenger_response_id]:
        resp = await db.get(AIResponse, rid)
        if not resp or resp.request_id != request_id:
            raise HTTPException(status_code=404, detail=f"Response {rid} not found for this request")
    
    with trace_context(trace_id=trace.get("trace_id")):
        # Get the responses for analysis
        primary = await db.get(AIResponse, primary_response_id)
        challenger = await db.get(AIResponse, challenger_response_id)
        
        # Analyze disagreements (simplified - in production would use AI)
        disagreements = _analyze_disagreements(primary, challenger)
        
        # Build consolidated recommendation
        consolidated = _build_consolidated_recommendation(primary, challenger, disagreements)
        
        challenge = DualAgentChallenge(
            request_id=request_id,
            primary_response_id=primary_response_id,
            challenger_response_id=challenger_response_id,
            coordinator_response_id=coordinator_response_id,
            disagreements=disagreements,
            consensus_reached=len(disagreements) == 0,
            consolidated_recommendation=consolidated,
        )
        db.add(challenge)
        await db.flush()
        await db.refresh(challenge)
    
    log_audit(
        action="ai.dual_agent_challenge",
        resource_type="ai",
        resource_id=challenge.id,
        details={
            "request_id": request_id,
            "disagreement_count": len(disagreements),
            "consensus": len(disagreements) == 0,
        },
        result="SUCCESS",
    )
    
    return DualAgentChallengeResponse.model_validate(challenge)


def _analyze_disagreements(primary: AIResponse, challenger: AIResponse) -> List[dict]:
    """Analyze disagreements between two AI responses (simplified)."""
    disagreements = []
    
    # Compare confidence
    if abs(primary.confidence - challenger.confidence) > 0.3:
        disagreements.append({
            "point": "confidence_assessment",
            "primary_view": f"confidence={primary.confidence:.2f}",
            "challenger_view": f"confidence={challenger.confidence:.2f}",
            "severity": "medium",
        })
    
    # Compare recommendations
    primary_recs = {r.get("action"): r for r in primary.recommendations if isinstance(r, dict)}
    challenger_recs = {r.get("action"): r for r in challenger.recommendations if isinstance(r, dict)}
    
    all_actions = set(primary_recs.keys()) | set(challenger_recs.keys())
    for action in all_actions:
        p_rec = primary_recs.get(action)
        c_rec = challenger_recs.get(action)
        
        if p_rec and not c_rec:
            disagreements.append({
                "point": f"recommendation:{action}",
                "primary_view": "recommended",
                "challenger_view": "not mentioned",
                "severity": "high",
            })
        elif c_rec and not p_rec:
            disagreements.append({
                "point": f"recommendation:{action}",
                "primary_view": "not mentioned",
                "challenger_view": "recommended",
                "severity": "high",
            })
        elif p_rec and c_rec and p_rec.get("risk_level") != c_rec.get("risk_level"):
            disagreements.append({
                "point": f"risk_assessment:{action}",
                "primary_view": f"risk={p_rec.get('risk_level')}",
                "challenger_view": f"risk={c_rec.get('risk_level')}",
                "severity": "high",
            })
    
    # Compare hypotheses
    primary_hyps = {h.get("description"): h for h in primary.hypotheses if isinstance(h, dict)}
    challenger_hyps = {h.get("description"): h for h in challenger.hypotheses if isinstance(h, dict)}
    
    all_hyps = set(primary_hyps.keys()) | set(challenger_hyps.keys())
    for hyp in all_hyps:
        if hyp in primary_hyps and hyp not in challenger_hyps:
            disagreements.append({
                "point": f"hypothesis:{hyp[:50]}",
                "primary_view": "considered",
                "challenger_view": "not considered",
                "severity": "medium",
            })
        elif hyp in challenger_hyps and hyp not in primary_hyps:
            disagreements.append({
                "point": f"hypothesis:{hyp[:50]}",
                "primary_view": "not considered",
                "challenger_view": "considered",
                "severity": "medium",
            })
    
    return disagreements


def _build_consolidated_recommendation(
    primary: AIResponse,
    challenger: AIResponse,
    disagreements: List[dict]
) -> str:
    """Build consolidated recommendation preserving disagreements."""
    lines = [
        "CONSOLIDATED RECOMMENDATION (Dual-Agent Challenge)",
        "=" * 50,
        "",
    ]
    
    if not disagreements:
        lines.append("CONSENSUS: Both agents agree on the assessment.")
        lines.append("")
    else:
        lines.append(f"DISAGREEMENTS IDENTIFIED: {len(disagreements)}")
        lines.append("")
        for d in disagreements:
            lines.append(f"  - {d['point']}: Primary={d['primary_view']} | Challenger={d['challenger_view']} [{d['severity']}]")
        lines.append("")
    
    lines.append("PRIMARY ANALYST RECOMMENDATIONS:")
    for r in primary.recommendations:
        if isinstance(r, dict):
            lines.append(f"  - {r.get('action', 'N/A')}: {r.get('description', 'N/A')} [risk={r.get('risk_level', 'N/A')}]")
    
    lines.append("")
    lines.append("CHALLENGER RECOMMENDATIONS:")
    for r in challenger.recommendations:
        if isinstance(r, dict):
            lines.append(f"  - {r.get('action', 'N/A')}: {r.get('description', 'N/A')} [risk={r.get('risk_level', 'N/A')}]")
    
    lines.append("")
    lines.append("UNCERTAINTY NOTES:")
    lines.append(f"  Primary: {primary.uncertainty_notes or 'None stated'}")
    lines.append(f"  Challenger: {challenger.uncertainty_notes or 'None stated'}")
    
    return "\n".join(lines)


# Operator Decisions

@router.post(
    "/decisions",
    response_model=OperatorDecisionResponse,
    status_code=status.HTTP_201_CREATED,
    summary="Record operator decision",
)
async def record_operator_decision(
    decision_in: OperatorDecisionCreate,
    db: AsyncSession = Depends(get_db),
    trace: dict = Depends(get_trace_context),
):
    """Record an operator's decision on an AI analysis."""
    validate_ulid(decision_in.request_id)
    validate_ulid(decision_in.operator_id)
    if decision_in.incident_id:
        validate_ulid(decision_in.incident_id)
    
    # Verify request exists
    request = await db.get(AnalysisRequest, decision_in.request_id)
    if not request:
        raise HTTPException(status_code=404, detail="Analysis request not found")
    
    # Verify acknowledged recommendations exist
    for rec_id in decision_in.acknowledged_recommendations:
        validate_ulid(rec_id)
        resp = await db.get(AIResponse, rec_id)
        if not resp or resp.request_id != decision_in.request_id:
            raise HTTPException(status_code=404, detail=f"Response {rec_id} not found for this request")
    
    with trace_context(trace_id=trace.get("trace_id")):
        decision = await decision_crud.create(db, decision_in)
    
    log_audit(
        action="ai.operator_decision",
        resource_type="ai",
        resource_id=decision.id,
        actor_id=decision.operator_id,
        details={
            "request_id": decision.request_id,
            "decision": decision.decision,
            "acknowledged_count": len(decision.acknowledged_recommendations),
            "rejected_count": len(decision.rejected_recommendations),
        },
        result="SUCCESS",
    )
    
    return OperatorDecisionResponse.model_validate(decision)


@router.get(
    "/decisions",
    response_model=PaginatedResponse[OperatorDecisionResponse],
    summary="List operator decisions",
)
async def list_operator_decisions(
    request_id: Optional[str] = Query(None),
    operator_id: Optional[str] = Query(None),
    decision: Optional[str] = Query(None, pattern=r"^(ACCEPT|REJECT|MODIFY|DEFER|ESCALATE)$"),
    pagination: PaginationParams = Depends(get_pagination),
    filters: FilterParams = Depends(get_filters),
    db: AsyncSession = Depends(get_db),
    trace: dict = Depends(get_trace_context),
):
    """List operator decisions."""
    extra_filters = []
    if request_id:
        validate_ulid(request_id)
        extra_filters.append(OperatorDecision.request_id == request_id)
    if operator_id:
        validate_ulid(operator_id)
        extra_filters.append(OperatorDecision.operator_id == operator_id)
    if decision:
        extra_filters.append(OperatorDecision.decision == decision)
    
    with trace_context(trace_id=trace.get("trace_id")):
        items, total = await decision_crud.get_multi(
            db, pagination=pagination, filters=filters, extra_filters=extra_filters
        )
    
    return PaginatedResponse.create(
        items=[OperatorDecisionResponse.model_validate(i) for i in items],
        total=total,
        pagination=pagination,
    )


# Role Management

@router.post(
    "/roles",
    response_model=AIAgentRoleResponse,
    status_code=status.HTTP_201_CREATED,
    summary="Create AI agent role",
)
async def create_ai_role(
    role_in: AIAgentRoleCreate,
    db: AsyncSession = Depends(get_db),
    trace: dict = Depends(get_trace_context),
):
    """Create a new AI agent role."""
    # Check code uniqueness
    existing = await db.execute(
        select(AIAgentRole).where(AIAgentRole.role_code == role_in.role_code)
    )
    if existing.scalar_one_or_none():
        raise HTTPException(status_code=409, detail=f"Role '{role_in.role_code}' already exists")
    
    with trace_context(trace_id=trace.get("trace_id")):
        role = await role_crud.create(db, role_in)
    
    return AIAgentRoleResponse.model_validate(role)


@router.get(
    "/roles",
    response_model=List[AIAgentRoleResponse],
    summary="List AI agent roles",
)
async def list_ai_roles(
    is_active: Optional[bool] = Query(None),
    db: AsyncSession = Depends(get_db),
    trace: dict = Depends(get_trace_context),
):
    """List all AI agent roles."""
    extra_filters = []
    if is_active is not None:
        extra_filters.append(AIAgentRole.is_active == is_active)
    
    with trace_context(trace_id=trace.get("trace_id")):
        result = await db.execute(
            select(AIAgentRole).where(*extra_filters).order_by(AIAgentRole.role_code)
        )
        roles = list(result.scalars().all())
    
    return [AIAgentRoleResponse.model_validate(r) for r in roles]


@router.get(
    "/roles/{role_id}",
    response_model=AIAgentRoleResponse,
    summary="Get AI agent role",
)
async def get_ai_role(
    role_id: str,
    db: AsyncSession = Depends(get_db),
    trace: dict = Depends(get_trace_context),
):
    """Get AI agent role details."""
    validate_ulid(role_id)
    
    with trace_context(trace_id=trace.get("trace_id")):
        role = await role_crud.get(db, role_id)
    
    if not role:
        raise HTTPException(status_code=404, detail="Role not found")
    
    return AIAgentRoleResponse.model_validate(role)


@router.patch(
    "/roles/{role_id}",
    response_model=AIAgentRoleResponse,
    summary="Update AI agent role",
)
async def update_ai_role(
    role_id: str,
    role_in: AIAgentRoleUpdate,
    db: AsyncSession = Depends(get_db),
    trace: dict = Depends(get_trace_context),
):
    """Update AI agent role."""
    validate_ulid(role_id)
    
    with trace_context(trace_id=trace.get("trace_id")):
        role = await role_crud.get(db, role_id)
    
    if not role:
        raise HTTPException(status_code=404, detail="Role not found")
    
    with trace_context(trace_id=trace.get("trace_id")):
        role = await role_crud.update(db, role, role_in)
    
    return AIAgentRoleResponse.model_validate(role)