"""MexiFLOW Industrial — Facility Routes"""

from __future__ import annotations

from typing import List, Optional
from fastapi import APIRouter, Depends, HTTPException, status
from sqlalchemy.ext.asyncio import AsyncSession
from sqlalchemy import select, func
from pydantic import BaseModel, Field, ConfigDict

from mexiflow_industrial.domain.models import Facility, Organization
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


router = APIRouter(prefix="/facilities", tags=["Facilities"])
logger = get_structured_logger("facilities")

crud = CRUDBase[Facility, "FacilityCreate", "FacilityUpdate"](Facility)


# ─── Pydantic Schemas ───

class FacilityBase(BaseModel):
    organization_id: str
    code: str = Field(..., min_length=1, max_length=32, pattern=r"^[A-Z0-9_-]+$")
    name: str = Field(..., min_length=1, max_length=128)
    facility_type: str = Field("plant", pattern=r"^(plant|refinery|factory|warehouse|depot|other)$")
    address: Optional[str] = Field(None, max_length=512)
    latitude: Optional[float] = Field(None, ge=-90, le=90)
    longitude: Optional[float] = Field(None, ge=-180, le=180)
    timezone: Optional[str] = Field(None, max_length=64)
    status: str = Field("planned", pattern=r"^(planned|construction|commissioning|operational|maintenance|decommissioned)$")


class FacilityCreate(FacilityBase):
    pass


class FacilityUpdate(BaseModel):
    name: Optional[str] = Field(None, min_length=1, max_length=128)
    facility_type: Optional[str] = Field(None, pattern=r"^(plant|refinery|factory|warehouse|depot|other)$")
    address: Optional[str] = Field(None, max_length=512)
    latitude: Optional[float] = Field(None, ge=-90, le=90)
    longitude: Optional[float] = Field(None, ge=-180, le=180)
    timezone: Optional[str] = Field(None, max_length=64)
    status: Optional[str] = Field(None, pattern=r"^(planned|construction|commissioning|operational|maintenance|decommissioned)$")


class FacilityResponse(FacilityBase):
    model_config = ConfigDict(from_attributes=True)
    
    id: str
    created_at: str
    updated_at: str
    is_active: bool


class FacilityDetailResponse(FacilityResponse):
    sector_count: int = 0
    asset_count: int = 0


# ─── Routes ───

@router.post(
    "",
    response_model=FacilityResponse,
    status_code=status.HTTP_201_CREATED,
    summary="Create facility",
)
async def create_facility(
    facility_in: FacilityCreate,
    db: AsyncSession = Depends(get_db),
    trace: dict = Depends(get_trace_context),
):
    """Create a new facility."""
    validate_ulid(facility_in.organization_id, "organization_id")
    
    # Verify organization exists
    org = await db.get(Organization, facility_in.organization_id)
    if not org:
        raise HTTPException(
            status_code=status.HTTP_404_NOT_FOUND,
            detail="Organization not found"
        )
    
    # Check code uniqueness within organization
    existing = await db.execute(
        select(Facility).where(
            Facility.organization_id == facility_in.organization_id,
            Facility.code == facility_in.code
        )
    )
    if existing.scalar_one_or_none():
        raise HTTPException(
            status_code=status.HTTP_409_CONFLICT,
            detail=f"Facility with code '{facility_in.code}' already exists in this organization"
        )
    
    with trace_context(trace_id=trace.get("trace_id")):
        facility = await crud.create(db, facility_in)
    
    return FacilityResponse.model_validate(facility)


@router.get(
    "",
    response_model=PaginatedResponse[FacilityResponse],
    summary="List facilities",
)
async def list_facilities(
    organization_id: Optional[str] = Query(None, description="Filter by organization"),
    pagination: PaginationParams = Depends(get_pagination),
    filters: FilterParams = Depends(get_filters),
    db: AsyncSession = Depends(get_db),
    trace: dict = Depends(get_trace_context),
):
    """List facilities with pagination and filtering."""
    extra_filters = []
    if organization_id:
        validate_ulid(organization_id, "organization_id")
        extra_filters.append(Facility.organization_id == organization_id)
    
    with trace_context(trace_id=trace.get("trace_id")):
        items, total = await crud.get_multi(
            db, pagination=pagination, filters=filters, extra_filters=extra_filters
        )
    
    return PaginatedResponse.create(
        items=[FacilityResponse.model_validate(i) for i in items],
        total=total,
        pagination=pagination,
    )


@router.get(
    "/{facility_id}",
    response_model=FacilityDetailResponse,
    summary="Get facility by ID",
)
async def get_facility(
    facility_id: str,
    db: AsyncSession = Depends(get_db),
    trace: dict = Depends(get_trace_context),
):
    """Get facility details with sector and asset counts."""
    validate_ulid(facility_id)
    
    with trace_context(trace_id=trace.get("trace_id")):
        facility = await crud.get(db, facility_id)
    
    if not facility:
        raise HTTPException(
            status_code=status.HTTP_404_NOT_FOUND,
            detail="Facility not found"
        )
    
    # Count sectors and assets
    from mexiflow_industrial.domain.models import Sector, Asset
    
    sector_result = await db.execute(
        select(func.count(Sector.id)).where(Sector.facility_id == facility_id)
    )
    sector_count = sector_result.scalar_one()
    
    asset_result = await db.execute(
        select(func.count(Asset.id)).where(Asset.facility_id == facility_id)
    )
    asset_count = asset_result.scalar_one()
    
    response = FacilityDetailResponse.model_validate(facility)
    response.sector_count = sector_count
    response.asset_count = asset_count
    
    return response


@router.patch(
    "/{facility_id}",
    response_model=FacilityResponse,
    summary="Update facility",
)
async def update_facility(
    facility_id: str,
    facility_in: FacilityUpdate,
    db: AsyncSession = Depends(get_db),
    trace: dict = Depends(get_trace_context),
):
    """Update facility details."""
    validate_ulid(facility_id)
    
    with trace_context(trace_id=trace.get("trace_id")):
        facility = await crud.get(db, facility_id)
    
    if not facility:
        raise HTTPException(
            status_code=status.HTTP_404_NOT_FOUND,
            detail="Facility not found"
        )
    
    with trace_context(trace_id=trace.get("trace_id")):
        facility = await crud.update(db, facility, facility_in)
    
    return FacilityResponse.model_validate(facility)


@router.delete(
    "/{facility_id}",
    response_model=MessageResponse,
    summary="Delete facility (soft delete)",
)
async def delete_facility(
    facility_id: str,
    db: AsyncSession = Depends(get_db),
    trace: dict = Depends(get_trace_context),
):
    """Soft delete a facility."""
    validate_ulid(facility_id)
    
    with trace_context(trace_id=trace.get("trace_id")):
        # Check for sectors
        from mexiflow_industrial.domain.models import Sector
        result = await db.execute(
            select(Sector).where(Sector.facility_id == facility_id)
        )
        sectors = list(result.scalars().all())
        
        if sectors:
            raise HTTPException(
                status_code=status.HTTP_409_CONFLICT,
                detail=f"Cannot delete facility with {len(sectors)} sectors. Delete sectors first."
            )
        
        deleted = await crud.delete(db, facility_id)
    
    if not deleted:
        raise HTTPException(
            status_code=status.HTTP_404_NOT_FOUND,
            detail="Facility not found"
        )
    
    return MessageResponse(message="Facility deleted successfully")