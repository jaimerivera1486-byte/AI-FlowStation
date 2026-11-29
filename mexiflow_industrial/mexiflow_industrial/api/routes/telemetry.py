"""MexiFLOW Industrial — Telemetry Routes

Telemetry point management and measurement ingestion/query.
"""

from __future__ import annotations

from typing import List, Optional
from datetime import datetime, timezone, timedelta
from fastapi import APIRouter, Depends, HTTPException, status, Query, Body
from sqlalchemy.ext.asyncio import AsyncSession
from sqlalchemy import select, func, and_
from sqlalchemy.orm import selectinload
from pydantic import BaseModel, Field, ConfigDict, field_validator

from mexiflow_industrial.domain.models import (
    TelemetryPoint, Measurement, Asset, Sensor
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


router = APIRouter(prefix="/telemetry", tags=["Telemetry"])
logger = get_structured_logger("telemetry")

telemetry_crud = CRUDBase[TelemetryPoint, "TelemetryPointCreate", "TelemetryPointUpdate"](TelemetryPoint)


# ─── Pydantic Schemas ───

class TelemetryPointBase(BaseModel):
    asset_id: str
    name: str = Field(..., min_length=1, max_length=128)
    description: Optional[str] = None
    unit: str = Field(..., min_length=1, max_length=16)
    data_type: str = Field("float", pattern=r"^(float|int|bool|string|enum)$")
    sample_rate_hz: Optional[float] = Field(None, gt=0)
    deadband: Optional[float] = None
    is_historized: bool = True
    retention_days: int = Field(365, ge=1, le=3650)


class TelemetryPointCreate(TelemetryPointBase):
    pass


class TelemetryPointUpdate(BaseModel):
    name: Optional[str] = Field(None, min_length=1, max_length=128)
    description: Optional[str] = None
    unit: Optional[str] = Field(None, min_length=1, max_length=16)
    data_type: Optional[str] = Field(None, pattern=r"^(float|int|bool|string|enum)$")
    sample_rate_hz: Optional[float] = Field(None, gt=0)
    deadband: Optional[float] = None
    is_historized: Optional[bool] = None
    retention_days: Optional[int] = Field(None, ge=1, le=3650)


class TelemetryPointResponse(TelemetryPointBase):
    model_config = ConfigDict(from_attributes=True)
    
    id: str
    created_at: str
    updated_at: str


class TelemetryPointDetailResponse(TelemetryPointResponse):
    asset_code: str = ""
    sensor_type: Optional[str] = None
    measurement_count: int = 0
    latest_value: Optional[float] = None
    latest_timestamp: Optional[str] = None
    latest_quality: Optional[str] = None


class MeasurementCreate(BaseModel):
    """Single measurement ingestion."""
    telemetry_point_id: str
    value: float
    quality: str = Field("GOOD", pattern=r"^(GOOD|UNCERTAIN|BAD|SUBSTITUTED)$")
    quality_substatus: Optional[str] = None
    timestamp: str  # ISO 8601 with timezone
    source_id: str  # CommEndpoint asset_id
    metadata: dict = Field(default_factory=dict)


class MeasurementBatchCreate(BaseModel):
    """Batch measurement ingestion."""
    measurements: List[MeasurementCreate] = Field(..., min_length=1, max_length=1000)


class MeasurementResponse(BaseModel):
    model_config = ConfigDict(from_attributes=True)
    
    id: str
    telemetry_point_id: str
    asset_id: str
    value: float
    quality: str
    quality_substatus: Optional[str]
    timestamp: str
    received_at: str
    source_id: str
    metadata: dict


class MeasurementQuery(BaseModel):
    """Query parameters for measurements."""
    telemetry_point_id: Optional[str] = None
    asset_id: Optional[str] = None
    start_time: Optional[str] = None
    end_time: Optional[str] = None
    quality: Optional[str] = None
    limit: int = Field(1000, ge=1, le=10000)


# ─── Routes ───

@router.post(
    "/points",
    response_model=TelemetryPointResponse,
    status_code=status.HTTP_201_CREATED,
    summary="Create telemetry point",
)
async def create_telemetry_point(
    tp_in: TelemetryPointCreate,
    db: AsyncSession = Depends(get_db),
    trace: dict = Depends(get_trace_context),
):
    """Create a telemetry point for a sensor asset."""
    validate_ulid(tp_in.asset_id, "asset_id")
    
    # Verify asset exists and is a sensor
    asset = await db.get(Asset, tp_in.asset_id)
    if not asset:
        raise HTTPException(status_code=404, detail="Asset not found")
    if asset.asset_type != "sensor":
        raise HTTPException(status_code=400, detail="Asset must be of type 'sensor'")
    if asset.sensor is None:
        raise HTTPException(status_code=400, detail="Sensor details not found for this asset")
    
    # Check for existing telemetry point (1:1 with sensor)
    existing = await db.execute(
        select(TelemetryPoint).where(TelemetryPoint.asset_id == tp_in.asset_id)
    )
    if existing.scalar_one_or_none():
        raise HTTPException(status_code=409, detail="Telemetry point already exists for this sensor")
    
    with trace_context(trace_id=trace.get("trace_id")):
        tp = await telemetry_crud.create(db, tp_in)
    
    return TelemetryPointResponse.model_validate(tp)


@router.get(
    "/points",
    response_model=PaginatedResponse[TelemetryPointResponse],
    summary="List telemetry points",
)
async def list_telemetry_points(
    asset_id: Optional[str] = Query(None, description="Filter by asset"),
    facility_id: Optional[str] = Query(None, description="Filter by facility (via asset)"),
    pagination: PaginationParams = Depends(get_pagination),
    filters: FilterParams = Depends(get_filters),
    db: AsyncSession = Depends(get_db),
    trace: dict = Depends(get_trace_context),
):
    """List telemetry points with pagination and filtering."""
    extra_filters = []
    if asset_id:
        validate_ulid(asset_id, "asset_id")
        extra_filters.append(TelemetryPoint.asset_id == asset_id)
    if facility_id:
        validate_ulid(facility_id, "facility_id")
        # Join via asset
        extra_filters.append(
            TelemetryPoint.asset_id.in_(
                select(Asset.id).where(Asset.facility_id == facility_id)
            )
        )
    
    with trace_context(trace_id=trace.get("trace_id")):
        items, total = await telemetry_crud.get_multi(
            db, pagination=pagination, filters=filters, extra_filters=extra_filters
        )
    
    return PaginatedResponse.create(
        items=[TelemetryPointResponse.model_validate(i) for i in items],
        total=total,
        pagination=pagination,
    )


@router.get(
    "/points/{tp_id}",
    response_model=TelemetryPointDetailResponse,
    summary="Get telemetry point by ID",
)
async def get_telemetry_point(
    tp_id: str,
    db: AsyncSession = Depends(get_db),
    trace: dict = Depends(get_trace_context),
):
    """Get telemetry point with asset context and latest measurement."""
    validate_ulid(tp_id)
    
    with trace_context(trace_id=trace.get("trace_id")):
        result = await db.execute(
            select(TelemetryPoint)
            .options(selectinload(TelemetryPoint.asset).selectinload(Asset.sensor))
            .where(TelemetryPoint.id == tp_id)
        )
        tp = result.scalar_one_or_none()
    
    if not tp:
        raise HTTPException(status_code=404, detail="Telemetry point not found")
    
    # Get latest measurement
    meas_result = await db.execute(
        select(Measurement)
        .where(Measurement.telemetry_point_id == tp_id)
        .order_by(Measurement.timestamp.desc())
        .limit(1)
    )
    latest = meas_result.scalar_one_or_none()
    
    # Count measurements
    count_result = await db.execute(
        select(func.count(Measurement.id)).where(Measurement.telemetry_point_id == tp_id)
    )
    meas_count = count_result.scalar_one()
    
    response = TelemetryPointDetailResponse.model_validate(tp)
    response.asset_code = tp.asset.code
    response.sensor_type = tp.asset.sensor.sensor_type if tp.asset.sensor else None
    response.measurement_count = meas_count
    
    if latest:
        response.latest_value = latest.value
        response.latest_timestamp = latest.timestamp.isoformat()
        response.latest_quality = latest.quality
    
    return response


@router.patch(
    "/points/{tp_id}",
    response_model=TelemetryPointResponse,
    summary="Update telemetry point",
)
async def update_telemetry_point(
    tp_id: str,
    tp_in: TelemetryPointUpdate,
    db: AsyncSession = Depends(get_db),
    trace: dict = Depends(get_trace_context),
):
    """Update telemetry point configuration."""
    validate_ulid(tp_id)
    
    with trace_context(trace_id=trace.get("trace_id")):
        tp = await telemetry_crud.get(db, tp_id)
    
    if not tp:
        raise HTTPException(status_code=404, detail="Telemetry point not found")
    
    with trace_context(trace_id=trace.get("trace_id")):
        tp = await telemetry_crud.update(db, tp, tp_in)
    
    return TelemetryPointResponse.model_validate(tp)


@router.delete(
    "/points/{tp_id}",
    response_model=MessageResponse,
    summary="Delete telemetry point",
)
async def delete_telemetry_point(
    tp_id: str,
    db: AsyncSession = Depends(get_db),
    trace: dict = Depends(get_trace_context),
):
    """Delete a telemetry point."""
    validate_ulid(tp_id)
    
    with trace_context(trace_id=trace.get("trace_id")):
        deleted = await telemetry_crud.delete(db, tp_id)
    
    if not deleted:
        raise HTTPException(status_code=404, detail="Telemetry point not found")
    
    return MessageResponse(message="Telemetry point deleted successfully")


# ─── Measurement Ingestion ───

@router.post(
    "/measurements",
    response_model=MessageResponse,
    status_code=status.HTTP_202_ACCEPTED,
    summary="Ingest single measurement",
)
async def ingest_measurement(
    measurement: MeasurementCreate,
    db: AsyncSession = Depends(get_db),
    trace: dict = Depends(get_trace_context),
):
    """Ingest a single measurement value."""
    return await _ingest_measurements(db, [measurement], trace)


@router.post(
    "/measurements/batch",
    response_model=MessageResponse,
    status_code=status.HTTP_202_ACCEPTED,
    summary="Ingest batch measurements",
)
async def ingest_measurements_batch(
    batch: MeasurementBatchCreate,
    db: AsyncSession = Depends(get_db),
    trace: dict = Depends(get_trace_context),
):
    """Ingest multiple measurements in a batch."""
    return await _ingest_measurements(db, batch.measurements, trace)


async def _ingest_measurements(
    db: AsyncSession,
    measurements: List[MeasurementCreate],
    trace: dict,
) -> MessageResponse:
    """Internal batch ingestion with validation."""
    config = get_config()
    telemetry_config = config.telemetry
    
    valid_count = 0
    rejected_count = 0
    errors = []
    
    with trace_context(trace_id=trace.get("trace_id")):
        for i, m in enumerate(measurements):
            try:
                # Validate telemetry point
                validate_ulid(m.telemetry_point_id, "telemetry_point_id")
                tp = await db.get(TelemetryPoint, m.telemetry_point_id)
                if not tp:
                    raise ValueError(f"Telemetry point {m.telemetry_point_id} not found")
                
                # Parse timestamp
                try:
                    ts = datetime.fromisoformat(m.timestamp.replace("Z", "+00:00"))
                except ValueError:
                    raise ValueError(f"Invalid timestamp format: {m.timestamp}")
                
                # Validate timestamp (clock skew and stale data checks)
                now = datetime.now(timezone.utc)
                if ts > now + timedelta(seconds=telemetry_config.clock_skew_tolerance_seconds):
                    raise ValueError(f"Timestamp too far in future: {ts}")
                if ts < now - timedelta(days=telemetry_config.stale_data_threshold_days):
                    raise ValueError(f"Timestamp too old (stale): {ts}")
                
                # Validate source
                validate_ulid(m.source_id, "source_id")
                source = await db.get(Asset, m.source_id)
                if not source or source.asset_type != "comm_endpoint":
                    raise ValueError(f"Invalid source: {m.source_id}")
                
                # Range validation if configured
                if telemetry_config.validation_strict and tp.range_min is not None and tp.range_max is not None:
                    margin = (tp.range_max - tp.range_min) * 0.5
                    if m.value < (tp.range_min - margin) or m.value > (tp.range_max + margin):
                        raise ValueError(f"Value {m.value} outside expected range [{tp.range_min}, {tp.range_max}]")
                
                # Check for duplicate (same point + timestamp + value within window)
                if telemetry_config.duplicate_window_ms > 0:
                    window_start = ts - timedelta(milliseconds=telemetry_config.duplicate_window_ms)
                    window_end = ts + timedelta(milliseconds=telemetry_config.duplicate_window_ms)
                    dup_check = await db.execute(
                        select(Measurement).where(
                            Measurement.telemetry_point_id == m.telemetry_point_id,
                            Measurement.timestamp >= window_start,
                            Measurement.timestamp <= window_end,
                            Measurement.value == m.value
                        )
                    )
                    if dup_check.scalar_one_or_none():
                        logger.warning("Duplicate measurement rejected", 
                                     telemetry_point_id=m.telemetry_point_id,
                                     timestamp=m.timestamp,
                                     value=m.value)
                        rejected_count += 1
                        continue
                
                # Create measurement
                meas = Measurement(
                    telemetry_point_id=m.telemetry_point_id,
                    asset_id=tp.asset_id,
                    value=m.value,
                    quality=m.quality,
                    quality_substatus=m.quality_substatus,
                    timestamp=ts,
                    source_id=m.source_id,
                    metadata=m.metadata,
                )
                db.add(meas)
                valid_count += 1
                
            except Exception as e:
                rejected_count += 1
                errors.append({"index": i, "error": str(e)})
                logger.warning("Measurement rejected", index=i, error=str(e))
        
        await db.flush()
    
    logger.info("Measurement ingestion complete", valid=valid_count, rejected=rejected_count)
    
    if rejected_count > 0 and valid_count == 0:
        raise HTTPException(
            status_code=status.HTTP_400_BAD_REQUEST,
            detail={"message": "All measurements rejected", "errors": errors}
        )
    
    return MessageResponse(
        message=f"Ingested {valid_count} measurements, rejected {rejected_count}",
        success=valid_count > 0
    )


# ─── Measurement Query ───

@router.get(
    "/measurements",
    response_model=PaginatedResponse[MeasurementResponse],
    summary="Query measurements",
)
async def query_measurements(
    telemetry_point_id: Optional[str] = Query(None, description="Filter by telemetry point"),
    asset_id: Optional[str] = Query(None, description="Filter by asset"),
    start_time: Optional[str] = Query(None, description="Start time (ISO 8601)"),
    end_time: Optional[str] = Query(None, description="End time (ISO 8601)"),
    quality: Optional[str] = Query(None, description="Filter by quality"),
    pagination: PaginationParams = Depends(get_pagination),
    db: AsyncSession = Depends(get_db),
    trace: dict = Depends(get_trace_context),
):
    """Query measurements with time range and filters."""
    extra_filters = []
    
    if telemetry_point_id:
        validate_ulid(telemetry_point_id, "telemetry_point_id")
        extra_filters.append(Measurement.telemetry_point_id == telemetry_point_id)
    
    if asset_id:
        validate_ulid(asset_id, "asset_id")
        extra_filters.append(Measurement.asset_id == asset_id)
    
    if start_time:
        try:
            start_ts = datetime.fromisoformat(start_time.replace("Z", "+00:00"))
            extra_filters.append(Measurement.timestamp >= start_ts)
        except ValueError:
            raise HTTPException(status_code=400, detail="Invalid start_time format")
    
    if end_time:
        try:
            end_ts = datetime.fromisoformat(end_time.replace("Z", "+00:00"))
            extra_filters.append(Measurement.timestamp <= end_ts)
        except ValueError:
            raise HTTPException(status_code=400, detail="Invalid end_time format")
    
    if quality:
        extra_filters.append(Measurement.quality == quality)
    
    # Default time range: last 24 hours if none specified
    if not start_time and not end_time:
        default_start = datetime.now(timezone.utc) - timedelta(hours=24)
        extra_filters.append(Measurement.timestamp >= default_start)
    
    with trace_context(trace_id=trace.get("trace_id")):
        query = select(Measurement).where(*extra_filters).order_by(Measurement.timestamp.desc())
        count_query = select(func.count(Measurement.id)).where(*extra_filters)
        
        # Apply pagination
        query = query.offset(pagination.offset).limit(pagination.limit)
        
        result = await db.execute(query)
        items = list(result.scalars().all())
        
        count_result = await db.execute(count_query)
        total = count_result.scalar_one()
    
    return PaginatedResponse.create(
        items=[MeasurementResponse.model_validate(i) for i in items],
        total=total,
        pagination=pagination,
    )


@router.get(
    "/measurements/latest",
    response_model=List[MeasurementResponse],
    summary="Get latest measurements for telemetry points",
)
async def get_latest_measurements(
    telemetry_point_ids: List[str] = Query(..., description="List of telemetry point IDs"),
    db: AsyncSession = Depends(get_db),
    trace: dict = Depends(get_trace_context),
):
    """Get the latest measurement for each telemetry point."""
    if len(telemetry_point_ids) > 100:
        raise HTTPException(status_code=400, detail="Maximum 100 telemetry points per request")
    
    for tp_id in telemetry_point_ids:
        validate_ulid(tp_id, "telemetry_point_id")
    
    with trace_context(trace_id=trace.get("trace_id")):
        # Use window function for latest per telemetry point
        from sqlalchemy import func
        from sqlalchemy.dialects.postgresql import DISTINCT_ON
        
        # Simplified: get latest for each
        results = []
        for tp_id in telemetry_point_ids:
            result = await db.execute(
                select(Measurement)
                .where(Measurement.telemetry_point_id == tp_id)
                .order_by(Measurement.timestamp.desc())
                .limit(1)
            )
            meas = result.scalar_one_or_none()
            if meas:
                results.append(MeasurementResponse.model_validate(meas))
    
    return results