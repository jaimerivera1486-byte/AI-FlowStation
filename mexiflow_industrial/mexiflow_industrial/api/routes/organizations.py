"""MexiFLOW Industrial — Organization Routes"""

from __future__ import annotations

from typing import List, Optional
from fastapi import APIRouter, Depends, HTTPException, status, Query
from sqlalchemy.ext.asyncio import AsyncSession
from sqlalchemy import select
from pydantic import BaseModel, Field, ConfigDict

from mexiflow_industrial.domain.models import Organization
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
from mexiflow_industrial.core.logging import get_structured_logger, trace_context


router = APIRouter(prefix="/organizations", tags=["Organizations"])
logger = get_structured_logger("organizations")

crud = CRUDBase[Organization, "OrganizationCreate", "OrganizationUpdate"](Organization)


# ─── Pydantic Schemas ───

class OrganizationBase(BaseModel):
    code: str = Field(..., min_length=1, max_length=32, pattern=r"^[A-Z0-9_-]+$")
    name: str = Field(..., min_length=1, max_length=128)
    legal_name: Optional[str] = Field(None, max_length=256)
    country: Optional[str] = Field(None, pattern=r"^[A-Z]{2}$")
    timezone: str = Field("UTC", max_length=64)


class OrganizationCreate(OrganizationBase):
    pass


class OrganizationUpdate(BaseModel):
    name: Optional[str] = Field(None, min_length=1, max_length=128)
    legal_name: Optional[str] = Field(None, max_length=256)
    country: Optional[str] = Field(None, pattern=r"^[A-Z]{2}$")
    timezone: Optional[str] = Field(None, max_length=64)


class OrganizationResponse(OrganizationBase):
    model_config = ConfigDict(from_attributes=True)
    
    id: str
    created_at: str
    updated_at: str
    is_active: bool


class OrganizationDetailResponse(OrganizationResponse):
    facility_count: int = 0


# ─── Routes ───

@router.post(
    "",
    response_model=OrganizationResponse,
    status_code=status.HTTP_201_CREATED,
    summary="Create organization",
)
async def create_organization(
    org_in: OrganizationCreate,
    db: AsyncSession = Depends(get_db),
    trace: dict = Depends(get_trace_context),
):
    """Create a new organization."""
    # Check code uniqueness
    existing = await db.execute(
        select(Organization).where(Organization.code == org_in.code)
    )
    if existing.scalar_one_or_none():
        raise HTTPException(
            status_code=status.HTTP_409_CONFLICT,
            detail=f"Organization with code '{org_in.code}' already exists"
        )
    
    with trace_context(trace_id=trace.get("trace_id")):
        org = await crud.create(db, org_in)
    
    return OrganizationResponse.model_validate(org)


@router.get(
    "",
    response_model=PaginatedResponse[OrganizationResponse],
    summary="List organizations",
)
async def list_organizations(
    pagination: PaginationParams = Depends(get_pagination),
    filters: FilterParams = Depends(get_filters),
    db: AsyncSession = Depends(get_db),
    trace: dict = Depends(get_trace_context),
):
    """List organizations with pagination and filtering."""
    with trace_context(trace_id=trace.get("trace_id")):
        items, total = await crud.get_multi(db, pagination=pagination, filters=filters)
    
    return PaginatedResponse.create(
        items=[OrganizationResponse.model_validate(i) for i in items],
        total=total,
        pagination=pagination,
    )


@router.get(
    "/{org_id}",
    response_model=OrganizationDetailResponse,
    summary="Get organization by ID",
)
async def get_organization(
    org_id: str,
    db: AsyncSession = Depends(get_db),
    trace: dict = Depends(get_trace_context),
):
    """Get organization details with facility count."""
    validate_ulid(org_id)
    
    with trace_context(trace_id=trace.get("trace_id")):
        org = await crud.get(db, org_id)
    
    if not org:
        raise HTTPException(
            status_code=status.HTTP_404_NOT_FOUND,
            detail="Organization not found"
        )
    
    # Count facilities
    from mexiflow_industrial.domain.models import Facility
    result = await db.execute(
        select(func.count(Facility.id)).where(Facility.organization_id == org_id)
    )
    facility_count = result.scalar_one()
    
    response = OrganizationDetailResponse.model_validate(org)
    response.facility_count = facility_count
    
    return response


@router.patch(
    "/{org_id}",
    response_model=OrganizationResponse,
    summary="Update organization",
)
async def update_organization(
    org_id: str,
    org_in: OrganizationUpdate,
    db: AsyncSession = Depends(get_db),
    trace: dict = Depends(get_trace_context),
):
    """Update organization details."""
    validate_ulid(org_id)
    
    with trace_context(trace_id=trace.get("trace_id")):
        org = await crud.get(db, org_id)
    
    if not org:
        raise HTTPException(
            status_code=status.HTTP_404_NOT_FOUND,
            detail="Organization not found"
        )
    
    # Check code uniqueness if changing
    if org_in.code and org_in.code != org.code:
        existing = await db.execute(
            select(Organization).where(Organization.code == org_in.code)
        )
        if existing.scalar_one_or_none():
            raise HTTPException(
                status_code=status.HTTP_409_CONFLICT,
                detail=f"Organization with code '{org_in.code}' already exists"
            )
    
    with trace_context(trace_id=trace.get("trace_id")):
        org = await crud.update(db, org, org_in)
    
    return OrganizationResponse.model_validate(org)


@router.delete(
    "/{org_id}",
    response_model=MessageResponse,
    summary="Delete organization (soft delete)",
)
async def delete_organization(
    org_id: str,
    db: AsyncSession = Depends(get_db),
    trace: dict = Depends(get_trace_context),
):
    """Soft delete an organization."""
    validate_ulid(org_id)
    
    with trace_context(trace_id=trace.get("trace_id")):
        # Check for facilities
        from mexiflow_industrial.domain.models import Facility
        result = await db.execute(
            select(Facility).where(Facility.organization_id == org_id)
        )
        facilities = list(result.scalars().all())
        
        if facilities:
            raise HTTPException(
                status_code=status.HTTP_409_CONFLICT,
                detail=f"Cannot delete organization with {len(facilities)} facilities. Delete facilities first."
            )
        
        deleted = await crud.delete(db, org_id)
    
    if not deleted:
        raise HTTPException(
            status_code=status.HTTP_404_NOT_FOUND,
            detail="Organization not found"
        )
    
    return MessageResponse(message="Organization deleted successfully")