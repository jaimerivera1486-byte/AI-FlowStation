"""MexiFLOW Industrial — Asset Routes

Handles all asset types: Equipment, Sensor, Controller, CommEndpoint
"""

from __future__ import annotations

from typing import List, Optional, Union
from fastapi import APIRouter, Depends, HTTPException, status, Query
from sqlalchemy.ext.asyncio import AsyncSession
from sqlalchemy import select, func
from sqlalchemy.orm import selectinload
from pydantic import BaseModel, Field, ConfigDict, field_validator

from mexiflow_industrial.domain.models import (
    Asset, Equipment, Sensor, Controller, CommEndpoint,
    AssetRelationship, Sector, OperationalZone, Facility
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
from mexiflow_industrial.core.logging import get_structured_logger, trace_context


router = APIRouter(prefix="/assets", tags=["Assets"])
logger = get_structured_logger("assets")


# ─── Pydantic Schemas ───

class AssetBase(BaseModel):
    facility_id: str
    sector_id: Optional[str] = None
    operational_zone_id: Optional[str] = None
    asset_type: str = Field(..., pattern=r"^(equipment|sensor|controller|comm_endpoint|instrument|other)$")
    code: str = Field(..., min_length=1, max_length=64, pattern=r"^[A-Z0-9_-]+$")
    name: str = Field(..., min_length=1, max_length=128)
    manufacturer: Optional[str] = Field(None, max_length=128)
    model: Optional[str] = Field(None, max_length=128)
    serial_number: Optional[str] = Field(None, max_length=128)
    installation_date: Optional[str] = None  # ISO date
    commissioning_date: Optional[str] = None
    warranty_expiry: Optional[str] = None
    status: str = Field("planned", pattern=r"^(planned|installed|commissioning|operational|standby|maintenance|faulty|decommissioned)$")
    criticality: str = Field("C", pattern=r"^[ABCD]$")
    documentation_refs: List[str] = Field(default_factory=list)


class AssetCreate(AssetBase):
    pass


class AssetUpdate(BaseModel):
    sector_id: Optional[str] = None
    operational_zone_id: Optional[str] = None
    name: Optional[str] = Field(None, min_length=1, max_length=128)
    manufacturer: Optional[str] = Field(None, max_length=128)
    model: Optional[str] = Field(None, max_length=128)
    serial_number: Optional[str] = Field(None, max_length=128)
    installation_date: Optional[str] = None
    commissioning_date: Optional[str] = None
    warranty_expiry: Optional[str] = None
    status: Optional[str] = Field(None, pattern=r"^(planned|installed|commissioning|operational|standby|maintenance|faulty|decommissioned)$")
    criticality: Optional[str] = Field(None, pattern=r"^[ABCD]$")
    documentation_refs: Optional[List[str]] = None


class AssetResponse(AssetBase):
    model_config = ConfigDict(from_attributes=True)
    
    id: str
    created_at: str
    updated_at: str
    is_active: bool
    created_by: Optional[str] = None
    updated_by: Optional[str] = None


class AssetDetailResponse(AssetResponse):
    # Type-specific details (populated based on asset_type)
    equipment: Optional[dict] = None
    sensor: Optional[dict] = None
    controller: Optional[dict] = None
    comm_endpoint: Optional[dict] = None
    telemetry_point_count: int = 0
    relationship_count: int = 0


# Type-specific schemas

class EquipmentBase(BaseModel):
    equipment_type: str = Field(..., pattern=r"^(pump|motor|compressor|turbine|valve|tank|vessel|heat_exchanger|filter|conveyor|robot|other)$")
    driven_by_id: Optional[str] = None
    drives_id: Optional[str] = None
    process_function: Optional[str] = Field(None, max_length=64)
    design_pressure: Optional[float] = None
    design_temperature: Optional[float] = None
    design_flow: Optional[float] = None
    design_flow_unit: Optional[str] = Field(None, max_length=16)
    material: Optional[str] = Field(None, max_length=64)
    p_and_id_ref: Optional[str] = Field(None, max_length=64)


class EquipmentCreate(EquipmentBase):
    pass


class EquipmentUpdate(BaseModel):
    equipment_type: Optional[str] = Field(None, pattern=r"^(pump|motor|compressor|turbine|valve|tank|vessel|heat_exchanger|filter|conveyor|robot|other)$")
    driven_by_id: Optional[str] = None
    drives_id: Optional[str] = None
    process_function: Optional[str] = Field(None, max_length=64)
    design_pressure: Optional[float] = None
    design_temperature: Optional[float] = None
    design_flow: Optional[float] = None
    design_flow_unit: Optional[str] = Field(None, max_length=16)
    material: Optional[str] = Field(None, max_length=64)
    p_and_id_ref: Optional[str] = Field(None, max_length=64)


class SensorBase(BaseModel):
    sensor_type: str = Field(..., pattern=r"^(temperature|pressure|flow|level|vibration|current|voltage|speed|torque|position|analytical|other)$")
    measurement_variable: str = Field(..., min_length=1, max_length=64)
    unit: str = Field(..., min_length=1, max_length=16)
    range_min: Optional[float] = None
    range_max: Optional[float] = None
    accuracy_class: Optional[str] = Field(None, max_length=16)
    sample_rate_hz: Optional[float] = None
    deadband: Optional[float] = None
    alarm_limits: dict = Field(default_factory=dict)
    signal_type: str = Field("4-20mA", pattern=r"^(4-20mA|0-10V|HART|Profibus|Foundation_Fieldbus|Modbus|OPC_UA|MQTT|wireless|other)$")
    controller_id: Optional[str] = None


class SensorCreate(SensorBase):
    pass


class SensorUpdate(BaseModel):
    sensor_type: Optional[str] = Field(None, pattern=r"^(temperature|pressure|flow|level|vibration|current|voltage|speed|torque|position|analytical|other)$")
    measurement_variable: Optional[str] = Field(None, min_length=1, max_length=64)
    unit: Optional[str] = Field(None, min_length=1, max_length=16)
    range_min: Optional[float] = None
    range_max: Optional[float] = None
    accuracy_class: Optional[str] = Field(None, max_length=16)
    sample_rate_hz: Optional[float] = None
    deadband: Optional[float] = None
    alarm_limits: Optional[dict] = None
    signal_type: Optional[str] = Field(None, pattern=r"^(4-20mA|0-10V|HART|Profibus|Foundation_Fieldbus|Modbus|OPC_UA|MQTT|wireless|other)$")
    controller_id: Optional[str] = None


class ControllerBase(BaseModel):
    controller_type: str = Field(..., pattern=r"^(PLC|DCS|RTU|PAC|Edge_Gateway|Safety_PLC|other)$")
    vendor: Optional[str] = Field(None, max_length=64)
    firmware_version: Optional[str] = Field(None, max_length=32)
    program_name: Optional[str] = Field(None, max_length=128)
    program_version: Optional[str] = Field(None, max_length=32)
    scan_time_ms: Optional[int] = None
    redundancy_mode: str = Field("none", pattern=r"^(none|hot_standby|warm_standby|cold_standby)$")
    safety_certified: bool = False
    ip_address: Optional[str] = Field(None, max_length=45)
    backup_ip: Optional[str] = Field(None, max_length=45)


class ControllerCreate(ControllerBase):
    pass


class ControllerUpdate(BaseModel):
    controller_type: Optional[str] = Field(None, pattern=r"^(PLC|DCS|RTU|PAC|Edge_Gateway|Safety_PLC|other)$")
    vendor: Optional[str] = Field(None, max_length=64)
    firmware_version: Optional[str] = Field(None, max_length=32)
    program_name: Optional[str] = Field(None, max_length=128)
    program_version: Optional[str] = Field(None, max_length=32)
    scan_time_ms: Optional[int] = None
    redundancy_mode: Optional[str] = Field(None, pattern=r"^(none|hot_standby|warm_standby|cold_standby)$")
    safety_certified: Optional[bool] = None
    ip_address: Optional[str] = Field(None, max_length=45)
    backup_ip: Optional[str] = Field(None, max_length=45)


class CommEndpointBase(BaseModel):
    protocol: str = Field(..., pattern=r"^(OPC_UA|MQTT|Modbus_TCP|Modbus_RTU|Ethernet_IP|Profinet|HART|WirelessHART|ISA100|other)$")
    endpoint_url: str = Field(..., min_length=1, max_length=256)
    port: Optional[int] = Field(None, ge=1, le=65535)
    authentication: dict = Field(default_factory=dict)
    polling_interval_ms: Optional[int] = None
    timeout_ms: Optional[int] = None
    retry_policy: dict = Field(default_factory=dict)


class CommEndpointCreate(CommEndpointBase):
    pass


class CommEndpointUpdate(BaseModel):
    protocol: Optional[str] = Field(None, pattern=r"^(OPC_UA|MQTT|Modbus_TCP|Modbus_RTU|Ethernet_IP|Profinet|HART|WirelessHART|ISA100|other)$")
    endpoint_url: Optional[str] = Field(None, min_length=1, max_length=256)
    port: Optional[int] = Field(None, ge=1, le=65535)
    authentication: Optional[dict] = None
    polling_interval_ms: Optional[int] = None
    timeout_ms: Optional[int] = None
    retry_policy: Optional[dict] = None


# ─── CRUD Instances ───

asset_crud = CRUDBase[Asset, AssetCreate, AssetUpdate](Asset)
equipment_crud = CRUDBase[Equipment, EquipmentCreate, EquipmentUpdate](Equipment)
sensor_crud = CRUDBase[Sensor, SensorCreate, SensorUpdate](Sensor)
controller_crud = CRUDBase[Controller, ControllerCreate, ControllerUpdate](Controller)
comm_endpoint_crud = CRUDBase[CommEndpoint, CommEndpointCreate, CommEndpointUpdate](CommEndpoint)


# ─── Helper Functions ───

async def _validate_references(db: AsyncSession, asset_in: AssetCreate) -> None:
    """Validate all foreign key references."""
    validate_ulid(asset_in.facility_id, "facility_id")
    facility = await db.get(Facility, asset_in.facility_id)
    if not facility:
        raise HTTPException(status_code=404, detail="Facility not found")
    
    if asset_in.sector_id:
        validate_ulid(asset_in.sector_id, "sector_id")
        sector = await db.get(Sector, asset_in.sector_id)
        if not sector or sector.facility_id != asset_in.facility_id:
            raise HTTPException(status_code=404, detail="Sector not found in this facility")
    
    if asset_in.operational_zone_id:
        validate_ulid(asset_in.operational_zone_id, "operational_zone_id")
        zone = await db.get(OperationalZone, asset_in.operational_zone_id)
        if not zone or zone.sector_id != asset_in.sector_id:
            raise HTTPException(status_code=404, detail="Operational zone not found in this sector")


async def _check_code_unique(db: AsyncSession, facility_id: str, code: str, exclude_id: Optional[str] = None) -> None:
    """Check asset code uniqueness within facility."""
    query = select(Asset).where(Asset.facility_id == facility_id, Asset.code == code)
    if exclude_id:
        query = query.where(Asset.id != exclude_id)
    existing = await db.execute(query)
    if existing.scalar_one_or_none():
        raise HTTPException(
            status_code=409,
            detail=f"Asset with code '{code}' already exists in this facility"
        )


async def _create_type_specific(db: AsyncSession, asset: Asset, asset_in: AssetCreate) -> None:
    """Create type-specific record based on asset_type."""
    if asset_in.asset_type == "equipment":
        equip_data = asset_in.model_dump()
        # Extract equipment-specific fields
        equip_fields = {k: v for k, v in equip_data.items() 
                       if k in EquipmentBase.model_fields}
        equip = Equipment(asset_id=asset.id, **equip_fields)
        db.add(equip)
    
    elif asset_in.asset_type == "sensor":
        sensor_data = asset_in.model_dump()
        sensor_fields = {k: v for k, v in sensor_data.items() 
                        if k in SensorBase.model_fields}
        sensor = Sensor(asset_id=asset.id, **sensor_fields)
        db.add(sensor)
    
    elif asset_in.asset_type == "controller":
        ctrl_data = asset_in.model_dump()
        ctrl_fields = {k: v for k, v in ctrl_data.items() 
                      if k in ControllerBase.model_fields}
        ctrl = Controller(asset_id=asset.id, **ctrl_fields)
        db.add(ctrl)
    
    elif asset_in.asset_type == "comm_endpoint":
        comm_data = asset_in.model_dump()
        comm_fields = {k: v for k, v in comm_data.items() 
                      if k in CommEndpointBase.model_fields}
        comm = CommEndpoint(asset_id=asset.id, **comm_fields)
        db.add(comm)


async def _update_type_specific(db: AsyncSession, asset: Asset, asset_in: AssetUpdate) -> None:
    """Update type-specific record."""
    if asset.asset_type == "equipment" and asset.equipment:
        equip_data = asset_in.model_dump(exclude_unset=True)
        equip_fields = {k: v for k, v in equip_data.items() 
                       if k in EquipmentUpdate.model_fields}
        for field, value in equip_fields.items():
            setattr(asset.equipment, field, value)
    
    elif asset.asset_type == "sensor" and asset.sensor:
        sensor_data = asset_in.model_dump(exclude_unset=True)
        sensor_fields = {k: v for k, v in sensor_data.items() 
                        if k in SensorUpdate.model_fields}
        for field, value in sensor_fields.items():
            setattr(asset.sensor, field, value)
    
    elif asset.asset_type == "controller" and asset.controller:
        ctrl_data = asset_in.model_dump(exclude_unset=True)
        ctrl_fields = {k: v for k, v in ctrl_data.items() 
                      if k in ControllerUpdate.model_fields}
        for field, value in ctrl_fields.items():
            setattr(asset.controller, field, value)
    
    elif asset.asset_type == "comm_endpoint" and asset.comm_endpoint:
        comm_data = asset_in.model_dump(exclude_unset=True)
        comm_fields = {k: v for k, v in comm_data.items() 
                      if k in CommEndpointUpdate.model_fields}
        for field, value in comm_fields.items():
            setattr(asset.comm_endpoint, field, value)


# ─── Routes ───

@router.post(
    "",
    response_model=AssetResponse,
    status_code=status.HTTP_201_CREATED,
    summary="Create asset",
)
async def create_asset(
    asset_in: AssetCreate,
    db: AsyncSession = Depends(get_db),
    trace: dict = Depends(get_trace_context),
):
    """Create a new asset with type-specific details."""
    await _validate_references(db, asset_in)
    await _check_code_unique(db, asset_in.facility_id, asset_in.code)
    
    with trace_context(trace_id=trace.get("trace_id")):
        # Create base asset
        asset_data = asset_in.model_dump()
        # Remove type-specific fields from base
        base_fields = {k: v for k, v in asset_data.items() if k in AssetBase.model_fields}
        asset = Asset(**base_fields)
        db.add(asset)
        await db.flush()
        
        # Create type-specific record
        await _create_type_specific(db, asset, asset_in)
        
        await db.refresh(asset)
    
    return AssetResponse.model_validate(asset)


@router.get(
    "",
    response_model=PaginatedResponse[AssetResponse],
    summary="List assets",
)
async def list_assets(
    facility_id: Optional[str] = Query(None, description="Filter by facility"),
    sector_id: Optional[str] = Query(None, description="Filter by sector"),
    asset_type: Optional[str] = Query(None, description="Filter by asset type"),
    pagination: PaginationParams = Depends(get_pagination),
    filters: FilterParams = Depends(get_filters),
    db: AsyncSession = Depends(get_db),
    trace: dict = Depends(get_trace_context),
):
    """List assets with pagination and filtering."""
    extra_filters = []
    if facility_id:
        validate_ulid(facility_id, "facility_id")
        extra_filters.append(Asset.facility_id == facility_id)
    if sector_id:
        validate_ulid(sector_id, "sector_id")
        extra_filters.append(Asset.sector_id == sector_id)
    if asset_type:
        extra_filters.append(Asset.asset_type == asset_type)
    
    with trace_context(trace_id=trace.get("trace_id")):
        items, total = await asset_crud.get_multi(
            db, pagination=pagination, filters=filters, extra_filters=extra_filters
        )
    
    return PaginatedResponse.create(
        items=[AssetResponse.model_validate(i) for i in items],
        total=total,
        pagination=pagination,
    )


@router.get(
    "/{asset_id}",
    response_model=AssetDetailResponse,
    summary="Get asset by ID",
)
async def get_asset(
    asset_id: str,
    db: AsyncSession = Depends(get_db),
    trace: dict = Depends(get_trace_context),
):
    """Get asset details with type-specific information."""
    validate_ulid(asset_id)
    
    with trace_context(trace_id=trace.get("trace_id")):
        result = await db.execute(
            select(Asset)
            .options(
                selectinload(Asset.equipment),
                selectinload(Asset.sensor),
                selectinload(Asset.controller),
                selectinload(Asset.comm_endpoint),
            )
            .where(Asset.id == asset_id)
        )
        asset = result.scalar_one_or_none()
    
    if not asset:
        raise HTTPException(status_code=404, detail="Asset not found")
    
    # Count related data
    from mexiflow_industrial.domain.models import TelemetryPoint, AssetRelationship
    
    tp_result = await db.execute(
        select(func.count(TelemetryPoint.id)).where(TelemetryPoint.asset_id == asset_id)
    )
    tp_count = tp_result.scalar_one()
    
    rel_result = await db.execute(
        select(func.count(AssetRelationship.id)).where(
            (AssetRelationship.source_asset_id == asset_id) |
            (AssetRelationship.target_asset_id == asset_id)
        )
    )
    rel_count = rel_result.scalar_one()
    
    # Build response with type-specific details
    response = AssetDetailResponse.model_validate(asset)
    response.telemetry_point_count = tp_count
    response.relationship_count = rel_count
    
    if asset.equipment:
        response.equipment = {
            "equipment_type": asset.equipment.equipment_type,
            "driven_by_id": asset.equipment.driven_by_id,
            "drives_id": asset.equipment.drives_id,
            "process_function": asset.equipment.process_function,
            "design_pressure": asset.equipment.design_pressure,
            "design_temperature": asset.equipment.design_temperature,
            "design_flow": asset.equipment.design_flow,
            "design_flow_unit": asset.equipment.design_flow_unit,
            "material": asset.equipment.material,
            "p_and_id_ref": asset.equipment.p_and_id_ref,
        }
    if asset.sensor:
        response.sensor = {
            "sensor_type": asset.sensor.sensor_type,
            "measurement_variable": asset.sensor.measurement_variable,
            "unit": asset.sensor.unit,
            "range_min": asset.sensor.range_min,
            "range_max": asset.sensor.range_max,
            "accuracy_class": asset.sensor.accuracy_class,
            "sample_rate_hz": asset.sensor.sample_rate_hz,
            "deadband": asset.sensor.deadband,
            "alarm_limits": asset.sensor.alarm_limits,
            "signal_type": asset.sensor.signal_type,
            "controller_id": asset.sensor.controller_id,
        }
    if asset.controller:
        response.controller = {
            "controller_type": asset.controller.controller_type,
            "vendor": asset.controller.vendor,
            "firmware_version": asset.controller.firmware_version,
            "program_name": asset.controller.program_name,
            "program_version": asset.controller.program_version,
            "scan_time_ms": asset.controller.scan_time_ms,
            "redundancy_mode": asset.controller.redundancy_mode,
            "safety_certified": asset.controller.safety_certified,
            "ip_address": asset.controller.ip_address,
            "backup_ip": asset.controller.backup_ip,
        }
    if asset.comm_endpoint:
        response.comm_endpoint = {
            "protocol": asset.comm_endpoint.protocol,
            "endpoint_url": asset.comm_endpoint.endpoint_url,
            "port": asset.comm_endpoint.port,
            "polling_interval_ms": asset.comm_endpoint.polling_interval_ms,
            "timeout_ms": asset.comm_endpoint.timeout_ms,
            "retry_policy": asset.comm_endpoint.retry_policy,
        }
    
    return response


@router.patch(
    "/{asset_id}",
    response_model=AssetResponse,
    summary="Update asset",
)
async def update_asset(
    asset_id: str,
    asset_in: AssetUpdate,
    db: AsyncSession = Depends(get_db),
    trace: dict = Depends(get_trace_context),
):
    """Update asset details."""
    validate_ulid(asset_id)
    
    with trace_context(trace_id=trace.get("trace_id")):
        asset = await asset_crud.get(db, asset_id)
    
    if not asset:
        raise HTTPException(status_code=404, detail="Asset not found")
    
    # Check code uniqueness if changing
    if asset_in.code and asset_in.code != asset.code:
        await _check_code_unique(db, asset.facility_id, asset_in.code, asset_id)
    
    with trace_context(trace_id=trace.get("trace_id")):
        asset = await asset_crud.update(db, asset, asset_in)
        await _update_type_specific(db, asset, asset_in)
        await db.refresh(asset)
    
    return AssetResponse.model_validate(asset)


@router.delete(
    "/{asset_id}",
    response_model=MessageResponse,
    summary="Delete asset (soft delete)",
)
async def delete_asset(
    asset_id: str,
    db: AsyncSession = Depends(get_db),
    trace: dict = Depends(get_trace_context),
):
    """Soft delete an asset."""
    validate_ulid(asset_id)
    
    with trace_context(trace_id=trace.get("trace_id")):
        deleted = await asset_crud.delete(db, asset_id)
    
    if not deleted:
        raise HTTPException(status_code=404, detail="Asset not found")
    
    return MessageResponse(message="Asset deleted successfully")


# ─── Asset Relationships ───

class AssetRelationshipBase(BaseModel):
    source_asset_id: str
    target_asset_id: str
    relationship_type: str = Field(..., pattern=r"^(parent_child|feeds|controls|monitors|powers|communicates_with|redundancy_pair|safety_instrumented_function)$")
    description: Optional[str] = None
    metadata: dict = Field(default_factory=dict)


class AssetRelationshipCreate(AssetRelationshipBase):
    pass


class AssetRelationshipResponse(AssetRelationshipBase):
    model_config = ConfigDict(from_attributes=True)
    id: str
    created_at: str
    is_active: bool


@router.post(
    "/{asset_id}/relationships",
    response_model=AssetRelationshipResponse,
    status_code=status.HTTP_201_CREATED,
    summary="Create asset relationship",
)
async def create_asset_relationship(
    asset_id: str,
    rel_in: AssetRelationshipCreate,
    db: AsyncSession = Depends(get_db),
    trace: dict = Depends(get_trace_context),
):
    """Create a relationship from this asset to another."""
    validate_ulid(asset_id)
    validate_ulid(rel_in.source_asset_id, "source_asset_id")
    validate_ulid(rel_in.target_asset_id, "target_asset_id")
    
    if rel_in.source_asset_id != asset_id:
        raise HTTPException(status_code=400, detail="source_asset_id must match path asset_id")
    
    if rel_in.source_asset_id == rel_in.target_asset_id:
        raise HTTPException(status_code=400, detail="Cannot create relationship to self")
    
    # Verify both assets exist
    source = await db.get(Asset, rel_in.source_asset_id)
    target = await db.get(Asset, rel_in.target_asset_id)
    if not source or not target:
        raise HTTPException(status_code=404, detail="Source or target asset not found")
    
    # Check for existing relationship
    existing = await db.execute(
        select(AssetRelationship).where(
            AssetRelationship.source_asset_id == rel_in.source_asset_id,
            AssetRelationship.target_asset_id == rel_in.target_asset_id,
            AssetRelationship.relationship_type == rel_in.relationship_type
        )
    )
    if existing.scalar_one_or_none():
        raise HTTPException(status_code=409, detail="Relationship already exists")
    
    with trace_context(trace_id=trace.get("trace_id")):
        rel = AssetRelationship(**rel_in.model_dump())
        db.add(rel)
        await db.flush()
        await db.refresh(rel)
    
    return AssetRelationshipResponse.model_validate(rel)


@router.get(
    "/{asset_id}/relationships",
    response_model=List[AssetRelationshipResponse],
    summary="Get asset relationships",
)
async def get_asset_relationships(
    asset_id: str,
    direction: str = Query("both", pattern=r"^(source|target|both)$"),
    db: AsyncSession = Depends(get_db),
    trace: dict = Depends(get_trace_context),
):
    """Get all relationships for an asset."""
    validate_ulid(asset_id)
    
    with trace_context(trace_id=trace.get("trace_id")):
        if direction == "source":
            query = select(AssetRelationship).where(AssetRelationship.source_asset_id == asset_id)
        elif direction == "target":
            query = select(AssetRelationship).where(AssetRelationship.target_asset_id == asset_id)
        else:
            query = select(AssetRelationship).where(
                (AssetRelationship.source_asset_id == asset_id) |
                (AssetRelationship.target_asset_id == asset_id)
            )
        result = await db.execute(query)
        relationships = list(result.scalars().all())
    
    return [AssetRelationshipResponse.model_validate(r) for r in relationships]


@router.delete(
    "/{asset_id}/relationships/{rel_id}",
    response_model=MessageResponse,
    summary="Delete asset relationship",
)
async def delete_asset_relationship(
    asset_id: str,
    rel_id: str,
    db: AsyncSession = Depends(get_db),
    trace: dict = Depends(get_trace_context),
):
    """Delete an asset relationship."""
    validate_ulid(asset_id)
    validate_ulid(rel_id)
    
    with trace_context(trace_id=trace.get("trace_id")):
        rel = await db.get(AssetRelationship, rel_id)
        if not rel:
            raise HTTPException(status_code=404, detail="Relationship not found")
        
        if rel.source_asset_id != asset_id and rel.target_asset_id != asset_id:
            raise HTTPException(status_code=400, detail="Relationship does not belong to this asset")
        
        await db.delete(rel)
        await db.flush()
    
    return MessageResponse(message="Relationship deleted successfully")