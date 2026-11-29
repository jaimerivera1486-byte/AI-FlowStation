"""MexiFLOW Industrial — Events and Alarms Routes"""

from __future__ import annotations

from typing import List, Optional
from datetime import datetime, timezone, timedelta
from fastapi import APIRouter, Depends, HTTPException, status, Query
from sqlalchemy.ext.asyncio import AsyncSession
from sqlalchemy import select, func, and_, or_
from sqlalchemy.orm import selectinload
from pydantic import BaseModel, Field, ConfigDict

from mexiflow_industrial.domain.models import Event, Alarm, Asset, Sector, Facility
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


router = APIRouter(prefix="/events", tags=["Events & Alarms"])
logger = get_structured_logger("events")

event_crud = CRUDBase[Event, "EventCreate", "EventUpdate"](Event)


# ─── Pydantic Schemas ───

class EventBase(BaseModel):
    asset_id: str
    event_type: str = Field(..., pattern=r"^(threshold_exceeded|rate_of_change|bad_quality|comm_lost|state_change|custom)$")
    severity: str = Field("INFO", pattern=r"^(INFO|LOW|MEDIUM|HIGH|CRITICAL)$")
    priority: int = Field(500, ge=1, le=1000)
    message: str = Field(..., min_length=1, max_length=512)
    threshold_config: dict = Field(default_factory=dict)


class EventCreate(EventBase):
    pass


class EventUpdate(BaseModel):
    state: Optional[str] = Field(None, pattern=r"^(ACTIVE|ACKNOWLEDGED|SHELVED|CLEARED|SUPPRESSED)$")
    acknowledged_by: Optional[str] = None
    shelved_until: Optional[str] = None  # ISO datetime
    shelved_by: Optional[str] = None


class EventResponse(BaseModel):
    model_config = ConfigDict(from_attributes=True)
    
    id: str
    asset_id: str
    sector_id: str
    facility_id: str
    event_type: str
    severity: str
    priority: int
    message: str
    threshold_config: dict
    state: str
    first_occurrence: str
    last_occurrence: str
    cleared_at: Optional[str]
    acknowledged_at: Optional[str]
    acknowledged_by: Optional[str]
    shelved_until: Optional[str]
    shelved_by: Optional[str]
    count: int
    created_at: str


class EventDetailResponse(EventResponse):
    asset_code: str = ""
    asset_name: str = ""
    sector_name: str = ""
    facility_name: str = ""
    source_measurements: List[dict] = Field(default_factory=list)


class EventAcknowledge(BaseModel):
    acknowledged_by: str
    shelved_until: Optional[str] = None


# ─── Routes ───

@router.get(
    "",
    response_model=PaginatedResponse[EventResponse],
    summary="List events",
)
async def list_events(
    asset_id: Optional[str] = Query(None, description="Filter by asset"),
    sector_id: Optional[str] = Query(None, description="Filter by sector"),
    facility_id: Optional[str] = Query(None, description="Filter by facility"),
    severity: Optional[str] = Query(None, pattern=r"^(INFO|LOW|MEDIUM|HIGH|CRITICAL)$"),
    state: Optional[str] = Query(None, pattern=r"^(ACTIVE|ACKNOWLEDGED|SHELVED|CLEARED|SUPPRESSED)$"),
    event_type: Optional[str] = Query(None),
    start_time: Optional[str] = Query(None, description="Filter by first_occurrence (ISO 8601)"),
    end_time: Optional[str] = Query(None, description="Filter by first_occurrence (ISO 8601)"),
    pagination: PaginationParams = Depends(get_pagination),
    filters: FilterParams = Depends(get_filters),
    db: AsyncSession = Depends(get_db),
    trace: dict = Depends(get_trace_context),
):
    """List events with pagination and filtering."""
    extra_filters = []
    
    if asset_id:
        validate_ulid(asset_id, "asset_id")
        extra_filters.append(Event.asset_id == asset_id)
    if sector_id:
        validate_ulid(sector_id, "sector_id")
        extra_filters.append(Event.sector_id == sector_id)
    if facility_id:
        validate_ulid(facility_id, "facility_id")
        extra_filters.append(Event.facility_id == facility_id)
    if severity:
        extra_filters.append(Event.severity == severity)
    if state:
        extra_filters.append(Event.state == state)
    if event_type:
        extra_filters.append(Event.event_type == event_type)
    if start_time:
        try:
            start_ts = datetime.fromisoformat(start_time.replace("Z", "+00:00"))
            extra_filters.append(Event.first_occurrence >= start_ts)
        except ValueError:
            raise HTTPException(status_code=400, detail="Invalid start_time format")
    if end_time:
        try:
            end_ts = datetime.fromisoformat(end_time.replace("Z", "+00:00"))
            extra_filters.append(Event.first_occurrence <= end_ts)
        except ValueError:
            raise HTTPException(status_code=400, detail="Invalid end_time format")
    
    # Default: show active events first, last 24 hours if no time filter
    if not start_time and not end_time:
        default_start = datetime.now(timezone.utc) - timedelta(hours=24)
        extra_filters.append(Event.first_occurrence >= default_start)
    
    with trace_context(trace_id=trace.get("trace_id")):
        items, total = await event_crud.get_multi(
            db, pagination=pagination, filters=filters, extra_filters=extra_filters
        )
    
    return PaginatedResponse.create(
        items=[EventResponse.model_validate(i) for i in items],
        total=total,
        pagination=pagination,
    )


@router.get(
    "/active",
    response_model=List[EventResponse],
    summary="Get active events",
)
async def get_active_events(
    facility_id: Optional[str] = Query(None, description="Filter by facility"),
    severity: Optional[str] = Query(None, pattern=r"^(LOW|MEDIUM|HIGH|CRITICAL)$"),
    limit: int = Query(100, ge=1, le=500),
    db: AsyncSession = Depends(get_db),
    trace: dict = Depends(get_trace_context),
):
    """Get currently active events (for alarm console)."""
    extra_filters = [
        Event.state.in_(["ACTIVE", "ACKNOWLEDGED", "SHELVED"])
    ]
    
    if facility_id:
        validate_ulid(facility_id, "facility_id")
        extra_filters.append(Event.facility_id == facility_id)
    if severity:
        extra_filters.append(Event.severity == severity)
    
    with trace_context(trace_id=trace.get("trace_id")):
        query = select(Event).where(*extra_filters).order_by(
            Event.severity.desc(), Event.priority.desc(), Event.first_occurrence
        ).limit(limit)
        result = await db.execute(query)
        items = list(result.scalars().all())
    
    return [EventResponse.model_validate(i) for i in items]


@router.get(
    "/{event_id}",
    response_model=EventDetailResponse,
    summary="Get event by ID",
)
async def get_event(
    event_id: str,
    db: AsyncSession = Depends(get_db),
    trace: dict = Depends(get_trace_context),
):
    """Get event details with asset context and source measurements."""
    validate_ulid(event_id)
    
    with trace_context(trace_id=trace.get("trace_id")):
        result = await db.execute(
            select(Event)
            .options(
                selectinload(Event.asset),
                selectinload(Event.sector),
                selectinload(Event.facility),
                selectinload(Event.source_measurements),
            )
            .where(Event.id == event_id)
        )
        event = result.scalar_one_or_none()
    
    if not event:
        raise HTTPException(status_code=404, detail="Event not found")
    
    response = EventDetailResponse.model_validate(event)
    response.asset_code = event.asset.code
    response.asset_name = event.asset.name
    response.sector_name = event.sector.name
    response.facility_name = event.facility.name
    
    if event.source_measurements:
        response.source_measurements = [
            {
                "id": m.id,
                "telemetry_point_id": m.telemetry_point_id,
                "value": m.value,
                "quality": m.quality,
                "timestamp": m.timestamp.isoformat(),
            }
            for m in event.source_measurements
        ]
    
    return response


@router.post(
    "/{event_id}/acknowledge",
    response_model=EventResponse,
    summary="Acknowledge event",
)
async def acknowledge_event(
    event_id: str,
    ack: EventAcknowledge,
    db: AsyncSession = Depends(get_db),
    trace: dict = Depends(get_trace_context),
):
    """Acknowledge an event (optionally shelve)."""
    validate_ulid(event_id)
    validate_ulid(ack.acknowledged_by, "acknowledged_by")
    
    with trace_context(trace_id=trace.get("trace_id")):
        event = await event_crud.get(db, event_id)
    
    if not event:
        raise HTTPException(status_code=404, detail="Event not found")
    
    if event.state not in ["ACTIVE", "SHELVED"]:
        raise HTTPException(
            status_code=409,
            detail=f"Cannot acknowledge event in state '{event.state}'"
        )
    
    # Update event
    event.state = "ACKNOWLEDGED"
    event.acknowledged_at = datetime.now(timezone.utc)
    event.acknowledged_by = ack.acknowledged_by
    
    if ack.shelved_until:
        try:
            shelve_ts = datetime.fromisoformat(ack.shelved_until.replace("Z", "+00:00"))
            event.state = "SHELVED"
            event.shelved_until = shelve_ts
            event.shelved_by = ack.acknowledged_by
        except ValueError:
            raise HTTPException(status_code=400, detail="Invalid shelved_until format")
    
    await db.flush()
    await db.refresh(event)
    
    # Audit log
    log_audit(
        action="event.acknowledge",
        resource_type="event",
        resource_id=event_id,
        facility_id=event.facility_id,
        actor_id=ack.acknowledged_by,
        details={"previous_state": event.state, "shelved_until": ack.shelved_until},
        result="SUCCESS",
    )
    
    return EventResponse.model_validate(event)


@router.post(
    "/{event_id}/clear",
    response_model=EventResponse,
    summary="Clear event",
)
async def clear_event(
    event_id: str,
    cleared_by: str = Query(..., description="Operator ID"),
    db: AsyncSession = Depends(get_db),
    trace: dict = Depends(get_trace_context),
):
    """Manually clear an event."""
    validate_ulid(event_id)
    validate_ulid(cleared_by, "cleared_by")
    
    with trace_context(trace_id=trace.get("trace_id")):
        event = await event_crud.get(db, event_id)
    
    if not event:
        raise HTTPException(status_code=404, detail="Event not found")
    
    if event.state == "CLEARED":
        raise HTTPException(status_code=409, detail="Event already cleared")
    
    event.state = "CLEARED"
    event.cleared_at = datetime.now(timezone.utc)
    event.acknowledged_by = cleared_by
    event.acknowledged_at = datetime.now(timezone.utc)
    
    await db.flush()
    await db.refresh(event)
    
    log_audit(
        action="event.clear",
        resource_type="event",
        resource_id=event_id,
        facility_id=event.facility_id,
        actor_id=cleared_by,
        result="SUCCESS",
    )
    
    return EventResponse.model_validate(event)


@router.post(
    "/{event_id}/suppress",
    response_model=EventResponse,
    summary="Suppress event",
)
async def suppress_event(
    event_id: str,
    suppressed_by: str = Query(..., description="Operator ID"),
    db: AsyncSession = Depends(get_db),
    trace: dict = Depends(get_trace_context),
):
    """Suppress an event (hide from active view)."""
    validate_ulid(event_id)
    validate_ulid(suppressed_by, "suppressed_by")
    
    with trace_context(trace_id=trace.get("trace_id")):
        event = await event_crud.get(db, event_id)
    
    if not event:
        raise HTTPException(status_code=404, detail="Event not found")
    
    event.state = "SUPPRESSED"
    event.acknowledged_by = suppressed_by
    event.acknowledged_at = datetime.now(timezone.utc)
    
    await db.flush()
    await db.refresh(event)
    
    log_audit(
        action="event.suppress",
        resource_type="event",
        resource_id=event_id,
        facility_id=event.facility_id,
        actor_id=suppressed_by,
        result="SUCCESS",
    )
    
    return EventResponse.model_validate(event)


# ─── Alarms (Specialized Events) ───

@router.get(
    "/alarms/active",
    response_model=List[EventResponse],
    summary="Get active alarms",
)
async def get_active_alarms(
    facility_id: Optional[str] = Query(None),
    alarm_class: Optional[str] = Query(None),
    limit: int = Query(100, ge=1, le=500),
    db: AsyncSession = Depends(get_db),
    trace: dict = Depends(get_trace_context),
):
    """Get active alarms (polymorphic Event query)."""
    extra_filters = [
        Event.state.in_(["ACTIVE", "ACKNOWLEDGED", "SHELVED"]),
    ]
    
    if facility_id:
        validate_ulid(facility_id, "facility_id")
        extra_filters.append(Event.facility_id == facility_id)
    
    with trace_context(trace_id=trace.get("trace_id")):
        query = select(Event).where(*extra_filters).order_by(
            Event.severity.desc(), Event.priority.desc(), Event.first_occurrence
        ).limit(limit)
        result = await db.execute(query)
        items = list(result.scalars().all())
    
    # Filter for alarms by checking if they have Alarm subclass data
    # In practice, we'd use polymorphic loading, but for now return all active events
    return [EventResponse.model_validate(i) for i in items]


@router.get(
    "/summary",
    response_model=dict,
    summary="Get event summary",
)
async def get_event_summary(
    facility_id: Optional[str] = Query(None),
    db: AsyncSession = Depends(get_db),
    trace: dict = Depends(get_trace_context),
):
    """Get event counts by severity and state."""
    extra_filters = []
    if facility_id:
        validate_ulid(facility_id, "facility_id")
        extra_filters.append(Event.facility_id == facility_id)
    
    with trace_context(trace_id=trace.get("trace_id")):
        # Count by severity
        severity_counts = {}
        for sev in ["INFO", "LOW", "MEDIUM", "HIGH", "CRITICAL"]:
            count_q = select(func.count(Event.id)).where(
                Event.severity == sev,
                Event.state.in_(["ACTIVE", "ACKNOWLEDGED", "SHELVED"]),
                *extra_filters
            )
            result = await db.execute(count_q)
            severity_counts[sev] = result.scalar_one()
        
        # Count by state
        state_counts = {}
        for st in ["ACTIVE", "ACKNOWLEDGED", "SHELVED", "CLEARED", "SUPPRESSED"]:
            count_q = select(func.count(Event.id)).where(
                Event.state == st,
                *extra_filters
            )
            result = await db.execute(count_q)
            state_counts[st] = result.scalar_one()
        
        # Total active
        active_q = select(func.count(Event.id)).where(
            Event.state.in_(["ACTIVE", "ACKNOWLEDGED", "SHELVED"]),
            *extra_filters
        )
        active_result = await db.execute(active_q)
        total_active = active_result.scalar_one()
    
    return {
        "total_active": total_active,
        "by_severity": severity_counts,
        "by_state": state_counts,
        "facility_id": facility_id,
    }