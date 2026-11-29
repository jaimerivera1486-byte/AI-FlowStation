"""MexiFLOW Industrial — Incidents Routes"""

from __future__ import annotations

from typing import List, Optional
from datetime import datetime, timezone, timedelta
from fastapi import APIRouter, Depends, HTTPException, status, Query
from sqlalchemy.ext.asyncio import AsyncSession
from sqlalchemy import select, func, and_
from sqlalchemy.orm import selectinload
from pydantic import BaseModel, Field, ConfigDict

from mexiflow_industrial.domain.models import Incident, Event, Asset, Facility, OperatorDecision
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


router = APIRouter(prefix="/incidents", tags=["Incidents"])
logger = get_structured_logger("incidents")

incident_crud = CRUDBase[Incident, "IncidentCreate", "IncidentUpdate"](Incident)


# ─── Pydantic Schemas ───

class IncidentBase(BaseModel):
    facility_id: str
    title: str = Field(..., min_length=1, max_length=256)
    description: Optional[str] = None
    severity: str = Field("MODERATE", pattern=r"^(MINOR|MODERATE|MAJOR|CRITICAL)$")
    category: str = Field("other", pattern=r"^(equipment_failure|process_upset|safety_event|environmental|quality|security|maintenance|other)$")
    related_event_ids: List[str] = Field(default_factory=list)
    related_asset_ids: List[str] = Field(default_factory=list)


class IncidentCreate(IncidentBase):
    pass


class IncidentUpdate(BaseModel):
    title: Optional[str] = Field(None, min_length=1, max_length=256)
    description: Optional[str] = None
    severity: Optional[str] = Field(None, pattern=r"^(MINOR|MODERATE|MAJOR|CRITICAL)$")
    status: Optional[str] = Field(None, pattern=r"^(OPEN|INVESTIGATING|CONTAINED|RESOLVED|CLOSED)$")
    category: Optional[str] = Field(None, pattern=r"^(equipment_failure|process_upset|safety_event|environmental|quality|security|maintenance|other)$")
    root_cause: Optional[str] = None
    corrective_action: Optional[str] = None
    preventive_action: Optional[str] = None
    related_event_ids: Optional[List[str]] = None
    related_asset_ids: Optional[List[str]] = None


class IncidentResponse(BaseModel):
    model_config = ConfigDict(from_attributes=True)
    
    id: str
    facility_id: str
    title: str
    description: Optional[str]
    severity: str
    status: str
    category: str
    root_cause: Optional[str]
    corrective_action: Optional[str]
    preventive_action: Optional[str]
    related_event_ids: List[str]
    related_asset_ids: List[str]
    detected_at: str
    acknowledged_at: Optional[str]
    acknowledged_by: Optional[str]
    contained_at: Optional[str]
    resolved_at: Optional[str]
    closed_at: Optional[str]
    closed_by: Optional[str]
    created_at: str
    updated_at: str


class IncidentDetailResponse(IncidentResponse):
    facility_name: str = ""
    related_events: List[dict] = Field(default_factory=list)
    related_assets: List[dict] = Field(default_factory=list)
    decisions: List[dict] = Field(default_factory=list)


class IncidentStatusUpdate(BaseModel):
    status: str = Field(..., pattern=r"^(OPEN|INVESTIGATING|CONTAINED|RESOLVED|CLOSED)$")
    operator_id: str
    notes: Optional[str] = None


# ─── Routes ───

@router.post(
    "",
    response_model=IncidentResponse,
    status_code=status.HTTP_201_CREATED,
    summary="Create incident",
)
async def create_incident(
    incident_in: IncidentCreate,
    db: AsyncSession = Depends(get_db),
    trace: dict = Depends(get_trace_context),
):
    """Create a new incident from correlated events."""
    validate_ulid(incident_in.facility_id, "facility_id")
    
    # Verify facility
    facility = await db.get(Facility, incident_in.facility_id)
    if not facility:
        raise HTTPException(status_code=404, detail="Facility not found")
    
    # Verify related events exist
    if incident_in.related_event_ids:
        for eid in incident_in.related_event_ids:
            validate_ulid(eid, "event_id")
        events = await db.execute(
            select(Event).where(Event.id.in_(incident_in.related_event_ids))
        )
        found = list(events.scalars().all())
        if len(found) != len(incident_in.related_event_ids):
            raise HTTPException(status_code=404, detail="One or more related events not found")
    
    # Verify related assets exist
    if incident_in.related_asset_ids:
        for aid in incident_in.related_asset_ids:
            validate_ulid(aid, "asset_id")
        assets = await db.execute(
            select(Asset).where(Asset.id.in_(incident_in.related_asset_ids))
        )
        found = list(assets.scalars().all())
        if len(found) != len(incident_in.related_asset_ids):
            raise HTTPException(status_code=404, detail="One or more related assets not found")
    
    with trace_context(trace_id=trace.get("trace_id")):
        incident = await incident_crud.create(db, incident_in)
    
    log_audit(
        action="incident.create",
        resource_type="incident",
        resource_id=incident.id,
        facility_id=incident.facility_id,
        details={"title": incident.title, "severity": incident.severity, "category": incident.category},
        result="SUCCESS",
    )
    
    return IncidentResponse.model_validate(incident)


@router.get(
    "",
    response_model=PaginatedResponse[IncidentResponse],
    summary="List incidents",
)
async def list_incidents(
    facility_id: Optional[str] = Query(None),
    status: Optional[str] = Query(None, pattern=r"^(OPEN|INVESTIGATING|CONTAINED|RESOLVED|CLOSED)$"),
    severity: Optional[str] = Query(None, pattern=r"^(MINOR|MODERATE|MAJOR|CRITICAL)$"),
    category: Optional[str] = Query(None),
    start_time: Optional[str] = Query(None),
    end_time: Optional[str] = Query(None),
    pagination: PaginationParams = Depends(get_pagination),
    filters: FilterParams = Depends(get_filters),
    db: AsyncSession = Depends(get_db),
    trace: dict = Depends(get_trace_context),
):
    """List incidents with pagination and filtering."""
    extra_filters = []
    
    if facility_id:
        validate_ulid(facility_id, "facility_id")
        extra_filters.append(Incident.facility_id == facility_id)
    if status:
        extra_filters.append(Incident.status == status)
    if severity:
        extra_filters.append(Incident.severity == severity)
    if category:
        extra_filters.append(Incident.category == category)
    if start_time:
        try:
            start_ts = datetime.fromisoformat(start_time.replace("Z", "+00:00"))
            extra_filters.append(Incident.detected_at >= start_ts)
        except ValueError:
            raise HTTPException(status_code=400, detail="Invalid start_time format")
    if end_time:
        try:
            end_ts = datetime.fromisoformat(end_time.replace("Z", "+00:00"))
            extra_filters.append(Incident.detected_at <= end_ts)
        except ValueError:
            raise HTTPException(status_code=400, detail="Invalid end_time format")
    
    with trace_context(trace_id=trace.get("trace_id")):
        items, total = await incident_crud.get_multi(
            db, pagination=pagination, filters=filters, extra_filters=extra_filters
        )
    
    return PaginatedResponse.create(
        items=[IncidentResponse.model_validate(i) for i in items],
        total=total,
        pagination=pagination,
    )


@router.get(
    "/open",
    response_model=List[IncidentResponse],
    summary="Get open incidents",
)
async def get_open_incidents(
    facility_id: Optional[str] = Query(None),
    limit: int = Query(50, ge=1, le=200),
    db: AsyncSession = Depends(get_db),
    trace: dict = Depends(get_trace_context),
):
    """Get open incidents for dashboard."""
    extra_filters = [Incident.status.in_(["OPEN", "INVESTIGATING", "CONTAINED"])]
    
    if facility_id:
        validate_ulid(facility_id, "facility_id")
        extra_filters.append(Incident.facility_id == facility_id)
    
    with trace_context(trace_id=trace.get("trace_id")):
        query = select(Incident).where(*extra_filters).order_by(
            Incident.severity.desc(), Incident.detected_at
        ).limit(limit)
        result = await db.execute(query)
        items = list(result.scalars().all())
    
    return [IncidentResponse.model_validate(i) for i in items]


@router.get(
    "/{incident_id}",
    response_model=IncidentDetailResponse,
    summary="Get incident by ID",
)
async def get_incident(
    incident_id: str,
    db: AsyncSession = Depends(get_db),
    trace: dict = Depends(get_trace_context),
):
    """Get incident details with related events, assets, and decisions."""
    validate_ulid(incident_id)
    
    with trace_context(trace_id=trace.get("trace_id")):
        result = await db.execute(
            select(Incident)
            .options(
                selectinload(Incident.facility),
                selectinload(Incident.related_events),
                selectinload(Incident.decisions),
            )
            .where(Incident.id == incident_id)
        )
        incident = result.scalar_one_or_none()
    
    if not incident:
        raise HTTPException(status_code=404, detail="Incident not found")
    
    # Get related assets
    assets = []
    if incident.related_asset_ids:
        asset_result = await db.execute(
            select(Asset).where(Asset.id.in_(incident.related_asset_ids))
        )
        assets = list(asset_result.scalars().all())
    
    response = IncidentDetailResponse.model_validate(incident)
    response.facility_name = incident.facility.name
    
    response.related_events = [
        {
            "id": e.id,
            "event_type": e.event_type,
            "severity": e.severity,
            "message": e.message,
            "state": e.state,
            "first_occurrence": e.first_occurrence.isoformat(),
            "asset_code": e.asset.code if e.asset else "N/A",
        }
        for e in incident.related_events
    ]
    
    response.related_assets = [
        {"id": a.id, "code": a.code, "name": a.name, "asset_type": a.asset_type}
        for a in assets
    ]
    
    response.decisions = [
        {
            "id": d.id,
            "decision": d.decision,
            "operator_id": d.operator_id,
            "rationale": d.rationale,
            "created_at": d.created_at.isoformat(),
        }
        for d in incident.decisions
    ]
    
    return response


@router.patch(
    "/{incident_id}",
    response_model=IncidentResponse,
    summary="Update incident",
)
async def update_incident(
    incident_id: str,
    incident_in: IncidentUpdate,
    db: AsyncSession = Depends(get_db),
    trace: dict = Depends(get_trace_context),
):
    """Update incident details."""
    validate_ulid(incident_id)
    
    with trace_context(trace_id=trace.get("trace_id")):
        incident = await incident_crud.get(db, incident_id)
    
    if not incident:
        raise HTTPException(status_code=404, detail="Incident not found")
    
    # Validate related events if provided
    if incident_in.related_event_ids is not None:
        for eid in incident_in.related_event_ids:
            validate_ulid(eid, "event_id")
        events = await db.execute(
            select(Event).where(Event.id.in_(incident_in.related_event_ids))
        )
        found = list(events.scalars().all())
        if len(found) != len(incident_in.related_event_ids):
            raise HTTPException(status_code=404, detail="One or more related events not found")
    
    with trace_context(trace_id=trace.get("trace_id")):
        incident = await incident_crud.update(db, incident, incident_in)
    
    log_audit(
        action="incident.update",
        resource_type="incident",
        resource_id=incident_id,
        facility_id=incident.facility_id,
        details=incident_in.model_dump(exclude_unset=True),
        result="SUCCESS",
    )
    
    return IncidentResponse.model_validate(incident)


@router.post(
    "/{incident_id}/status",
    response_model=IncidentResponse,
    summary="Update incident status",
)
async def update_incident_status(
    incident_id: str,
    status_update: IncidentStatusUpdate,
    db: AsyncSession = Depends(get_db),
    trace: dict = Depends(get_trace_context),
):
    """Update incident status with lifecycle transitions."""
    validate_ulid(incident_id)
    validate_ulid(status_update.operator_id, "operator_id")
    
    with trace_context(trace_id=trace.get("trace_id")):
        incident = await incident_crud.get(db, incident_id)
    
    if not incident:
        raise HTTPException(status_code=404, detail="Incident not found")
    
    # Validate status transition
    valid_transitions = {
        "OPEN": ["INVESTIGATING", "CLOSED"],
        "INVESTIGATING": ["CONTAINED", "OPEN", "CLOSED"],
        "CONTAINED": ["RESOLVED", "INVESTIGATING", "CLOSED"],
        "RESOLVED": ["CLOSED", "CONTAINED"],
        "CLOSED": ["OPEN"],  # Reopen
    }
    
    if status_update.status not in valid_transitions.get(incident.status, []):
        raise HTTPException(
            status_code=409,
            detail=f"Invalid status transition from '{incident.status}' to '{status_update.status}'"
        )
    
    now = datetime.now(timezone.utc)
    incident.status = status_update.status
    
    if status_update.status == "INVESTIGATING" and incident.acknowledged_at is None:
        incident.acknowledged_at = now
        incident.acknowledged_by = status_update.operator_id
    elif status_update.status == "CONTAINED" and incident.contained_at is None:
        incident.contained_at = now
    elif status_update.status == "RESOLVED" and incident.resolved_at is None:
        incident.resolved_at = now
    elif status_update.status == "CLOSED" and incident.closed_at is None:
        incident.closed_at = now
        incident.closed_by = status_update.operator_id
    
    await db.flush()
    await db.refresh(incident)
    
    log_audit(
        action="incident.status_change",
        resource_type="incident",
        resource_id=incident_id,
        facility_id=incident.facility_id,
        actor_id=status_update.operator_id,
        details={
            "previous_status": incident.status,
            "new_status": status_update.status,
            "notes": status_update.notes,
        },
        result="SUCCESS",
    )
    
    return IncidentResponse.model_validate(incident)


@router.post(
    "/{incident_id}/acknowledge",
    response_model=IncidentResponse,
    summary="Acknowledge incident",
)
async def acknowledge_incident(
    incident_id: str,
    operator_id: str = Query(..., description="Operator ID"),
    db: AsyncSession = Depends(get_db),
    trace: dict = Depends(get_trace_context),
):
    """Acknowledge an incident (transition to INVESTIGATING)."""
    validate_ulid(incident_id)
    validate_ulid(operator_id, "operator_id")
    
    with trace_context(trace_id=trace.get("trace_id")):
        incident = await incident_crud.get(db, incident_id)
    
    if not incident:
        raise HTTPException(status_code=404, detail="Incident not found")
    
    if incident.status != "OPEN":
        raise HTTPException(
            status_code=409,
            detail=f"Can only acknowledge OPEN incidents (current: {incident.status})"
        )
    
    incident.status = "INVESTIGATING"
    incident.acknowledged_at = datetime.now(timezone.utc)
    incident.acknowledged_by = operator_id
    
    await db.flush()
    await db.refresh(incident)
    
    log_audit(
        action="incident.acknowledge",
        resource_type="incident",
        resource_id=incident_id,
        facility_id=incident.facility_id,
        actor_id=operator_id,
        result="SUCCESS",
    )
    
    return IncidentResponse.model_validate(incident)


@router.delete(
    "/{incident_id}",
    response_model=MessageResponse,
    summary="Delete incident (soft delete)",
)
async def delete_incident(
    incident_id: str,
    db: AsyncSession = Depends(get_db),
    trace: dict = Depends(get_trace_context),
):
    """Soft delete an incident (only if CLOSED)."""
    validate_ulid(incident_id)
    
    with trace_context(trace_id=trace.get("trace_id")):
        incident = await incident_crud.get(db, incident_id)
    
    if not incident:
        raise HTTPException(status_code=404, detail="Incident not found")
    
    if incident.status != "CLOSED":
        raise HTTPException(
            status_code=409,
            detail="Can only delete CLOSED incidents"
        )
    
    deleted = await incident_crud.delete(db, incident_id)
    
    if not deleted:
        raise HTTPException(status_code=404, detail="Incident not found")
    
    return MessageResponse(message="Incident deleted successfully")