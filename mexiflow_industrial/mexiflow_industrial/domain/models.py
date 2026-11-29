"""MexiFLOW Industrial — SQLAlchemy ORM Models

All models use ULID primary keys (stored as CHAR(26)).
Timestamps are UTC with timezone awareness.
"""

from __future__ import annotations

import ulid
from datetime import datetime, timezone
from typing import Optional, List
from sqlalchemy import (
    String, Text, DateTime, Float, Integer, Boolean, JSON, Enum, ForeignKey,
    Index, UniqueConstraint, CheckConstraint, func, text
)
from sqlalchemy.orm import Mapped, mapped_column, relationship, declarative_mixin
from sqlalchemy.dialects.sqlite import JSON as SQLiteJSON

from mexiflow_industrial.core.database import Base


# ─── Mixins ───

class TimestampMixin:
    """Created/updated timestamps."""
    created_at: Mapped[datetime] = mapped_column(
        DateTime(timezone=True),
        default=lambda: datetime.now(timezone.utc),
        nullable=False,
    )
    updated_at: Mapped[datetime] = mapped_column(
        DateTime(timezone=True),
        default=lambda: datetime.now(timezone.utc),
        onupdate=lambda: datetime.now(timezone.utc),
        nullable=False,
    )


class SoftDeleteMixin:
    """Soft delete flag."""
    is_active: Mapped[bool] = mapped_column(Boolean, default=True, nullable=False, index=True)


class ULIDMixin:
    """ULID primary key."""
    id: Mapped[str] = mapped_column(
        String(26),
        primary_key=True,
        default=lambda: str(ulid.new()),
        nullable=False,
    )


# ─── Organization Hierarchy ───

class Organization(Base, ULIDMixin, TimestampMixin, SoftDeleteMixin):
    __tablename__ = "organizations"
    
    code: Mapped[str] = mapped_column(String(32), unique=True, nullable=False, index=True)
    name: Mapped[str] = mapped_column(String(128), nullable=False)
    legal_name: Mapped[Optional[str]] = mapped_column(String(256), nullable=True)
    country: Mapped[Optional[str]] = mapped_column(String(2), nullable=True)  # ISO 3166-1
    timezone: Mapped[str] = mapped_column(String(64), default="UTC", nullable=False)
    
    # Relationships
    facilities: Mapped[List["Facility"]] = relationship(
        back_populates="organization", cascade="all, delete-orphan"
    )
    
    __table_args__ = (
        Index("ix_organizations_code_active", "code", "is_active"),
    )


class Facility(Base, ULIDMixin, TimestampMixin, SoftDeleteMixin):
    __tablename__ = "facilities"
    
    organization_id: Mapped[str] = mapped_column(
        String(26), ForeignKey("organizations.id"), nullable=False, index=True
    )
    code: Mapped[str] = mapped_column(String(32), nullable=False, index=True)
    name: Mapped[str] = mapped_column(String(128), nullable=False)
    facility_type: Mapped[str] = mapped_column(
        String(32), default="plant", nullable=False
    )  # plant, refinery, factory, warehouse, depot, other
    address: Mapped[Optional[str]] = mapped_column(String(512), nullable=True)
    latitude: Mapped[Optional[float]] = mapped_column(Float, nullable=True)
    longitude: Mapped[Optional[float]] = mapped_column(Float, nullable=True)
    timezone: Mapped[Optional[str]] = mapped_column(String(64), nullable=True)
    status: Mapped[str] = mapped_column(
        String(16), default="planned", nullable=False
    )  # planned, construction, commissioning, operational, maintenance, decommissioned
    
    # Relationships
    organization: Mapped["Organization"] = relationship(back_populates="facilities")
    sectors: Mapped[List["Sector"]] = relationship(
        back_populates="facility", cascade="all, delete-orphan"
    )
    assets: Mapped[List["Asset"]] = relationship(back_populates="facility")
    incidents: Mapped[List["Incident"]] = relationship(back_populates="facility")
    events: Mapped[List["Event"]] = relationship(back_populates="facility")
    
    __table_args__ = (
        UniqueConstraint("organization_id", "code", name="uq_facility_org_code"),
        Index("ix_facilities_org_status", "organization_id", "status"),
    )


class Sector(Base, ULIDMixin, TimestampMixin, SoftDeleteMixin):
    __tablename__ = "sectors"
    
    facility_id: Mapped[str] = mapped_column(
        String(26), ForeignKey("facilities.id"), nullable=False, index=True
    )
    parent_sector_id: Mapped[Optional[str]] = mapped_column(
        String(26), ForeignKey("sectors.id"), nullable=True, index=True
    )
    code: Mapped[str] = mapped_column(String(32), nullable=False, index=True)
    name: Mapped[str] = mapped_column(String(128), nullable=False)
    sector_type: Mapped[str] = mapped_column(
        String(32), default="process", nullable=False
    )  # process, utility, packaging, storage, maintenance, safety, environmental, other
    description: Mapped[Optional[str]] = mapped_column(Text, nullable=True)
    
    # Relationships
    facility: Mapped["Facility"] = relationship(back_populates="sectors")
    parent_sector: Mapped[Optional["Sector"]] = relationship(
        remote_side="Sector.id", back_populates="child_sectors"
    )
    child_sectors: Mapped[List["Sector"]] = relationship(
        back_populates="parent_sector", cascade="all, delete-orphan"
    )
    production_lines: Mapped[List["ProductionLine"]] = relationship(
        back_populates="sector", cascade="all, delete-orphan"
    )
    operational_zones: Mapped[List["OperationalZone"]] = relationship(
        back_populates="sector", cascade="all, delete-orphan"
    )
    assets: Mapped[List["Asset"]] = relationship(back_populates="sector")
    events: Mapped[List["Event"]] = relationship(back_populates="sector")
    
    __table_args__ = (
        UniqueConstraint("facility_id", "code", name="uq_sector_facility_code"),
        Index("ix_sectors_facility_parent", "facility_id", "parent_sector_id"),
    )


class ProductionLine(Base, ULIDMixin, TimestampMixin, SoftDeleteMixin):
    __tablename__ = "production_lines"
    
    sector_id: Mapped[str] = mapped_column(
        String(26), ForeignKey("sectors.id"), nullable=False, index=True
    )
    code: Mapped[str] = mapped_column(String(32), nullable=False, index=True)
    name: Mapped[str] = mapped_column(String(128), nullable=False)
    product_codes: Mapped[List[str]] = mapped_column(JSON, default=list, nullable=False)
    design_capacity: Mapped[Optional[float]] = mapped_column(Float, nullable=True)
    design_capacity_unit: Mapped[Optional[str]] = mapped_column(String(16), nullable=True)
    
    # Relationships
    sector: Mapped["Sector"] = relationship(back_populates="production_lines")
    operational_zones: Mapped[List["OperationalZone"]] = relationship(
        back_populates="production_line", cascade="all, delete-orphan"
    )
    process_conditions: Mapped[List["ProcessCondition"]] = relationship(
        back_populates="production_line", cascade="all, delete-orphan"
    )
    
    __table_args__ = (
        UniqueConstraint("sector_id", "code", name="uq_prodline_sector_code"),
    )


class OperationalZone(Base, ULIDMixin, TimestampMixin, SoftDeleteMixin):
    __tablename__ = "operational_zones"
    
    production_line_id: Mapped[Optional[str]] = mapped_column(
        String(26), ForeignKey("production_lines.id"), nullable=True, index=True
    )
    sector_id: Mapped[str] = mapped_column(
        String(26), ForeignKey("sectors.id"), nullable=False, index=True
    )
    code: Mapped[str] = mapped_column(String(32), nullable=False, index=True)
    name: Mapped[str] = mapped_column(String(128), nullable=False)
    zone_type: Mapped[str] = mapped_column(
        String(32), default="control", nullable=False
    )  # control, safety, environmental, hazardous, clean, other
    safety_class: Mapped[Optional[str]] = mapped_column(String(16), nullable=True)  # SIL0-SIL4
    
    # Relationships
    production_line: Mapped[Optional["ProductionLine"]] = relationship(back_populates="operational_zones")
    sector: Mapped["Sector"] = relationship(back_populates="operational_zones")
    assets: Mapped[List["Asset"]] = relationship(back_populates="operational_zone")
    
    __table_args__ = (
        UniqueConstraint("sector_id", "code", name="uq_zone_sector_code"),
        UniqueConstraint("production_line_id", "code", name="uq_zone_prodline_code"),
    )


# ─── Assets ───

class Asset(Base, ULIDMixin, TimestampMixin, SoftDeleteMixin):
    __tablename__ = "assets"
    
    facility_id: Mapped[str] = mapped_column(
        String(26), ForeignKey("facilities.id"), nullable=False, index=True
    )
    sector_id: Mapped[Optional[str]] = mapped_column(
        String(26), ForeignKey("sectors.id"), nullable=True, index=True
    )
    operational_zone_id: Mapped[Optional[str]] = mapped_column(
        String(26), ForeignKey("operational_zones.id"), nullable=True, index=True
    )
    asset_type: Mapped[str] = mapped_column(
        String(32), nullable=False, index=True
    )  # equipment, sensor, controller, comm_endpoint, instrument, other
    code: Mapped[str] = mapped_column(String(64), nullable=False, index=True)
    name: Mapped[str] = mapped_column(String(128), nullable=False)
    manufacturer: Mapped[Optional[str]] = mapped_column(String(128), nullable=True)
    model: Mapped[Optional[str]] = mapped_column(String(128), nullable=True)
    serial_number: Mapped[Optional[str]] = mapped_column(String(128), nullable=True)
    installation_date: Mapped[Optional[datetime]] = mapped_column(DateTime(timezone=True), nullable=True)
    commissioning_date: Mapped[Optional[datetime]] = mapped_column(DateTime(timezone=True), nullable=True)
    warranty_expiry: Mapped[Optional[datetime]] = mapped_column(DateTime(timezone=True), nullable=True)
    status: Mapped[str] = mapped_column(
        String(16), default="planned", nullable=False, index=True
    )  # planned, installed, commissioning, operational, standby, maintenance, faulty, decommissioned
    criticality: Mapped[str] = mapped_column(String(16), default="C", nullable=False)  # A, B, C, D
    documentation_refs: Mapped[List[str]] = mapped_column(JSON, default=list, nullable=False)
    created_by: Mapped[Optional[str]] = mapped_column(String(26), nullable=True)
    updated_by: Mapped[Optional[str]] = mapped_column(String(26), nullable=True)
    
    # Relationships
    facility: Mapped["Facility"] = relationship(back_populates="assets")
    sector: Mapped[Optional["Sector"]] = relationship(back_populates="assets")
    operational_zone: Mapped[Optional["OperationalZone"]] = relationship(back_populates="assets")
    
    # Polymorphic relationships
    equipment: Mapped[Optional["Equipment"]] = relationship(
        back_populates="asset", uselist=False, cascade="all, delete-orphan"
    )
    sensor: Mapped[Optional["Sensor"]] = relationship(
        back_populates="asset", uselist=False, cascade="all, delete-orphan"
    )
    controller: Mapped[Optional["Controller"]] = relationship(
        back_populates="asset", uselist=False, cascade="all, delete-orphan"
    )
    comm_endpoint: Mapped[Optional["CommEndpoint"]] = relationship(
        back_populates="asset", uselist=False, cascade="all, delete-orphan"
    )
    
    # Self-referential relationships
    source_relationships: Mapped[List["AssetRelationship"]] = relationship(
        foreign_keys="AssetRelationship.source_asset_id",
        back_populates="source_asset", cascade="all, delete-orphan"
    )
    target_relationships: Mapped[List["AssetRelationship"]] = relationship(
        foreign_keys="AssetRelationship.target_asset_id",
        back_populates="target_asset", cascade="all, delete-orphan"
    )
    
    # Operational
    telemetry_points: Mapped[List["TelemetryPoint"]] = relationship(back_populates="asset")
    measurements: Mapped[List["Measurement"]] = relationship(back_populates="asset")
    events: Mapped[List["Event"]] = relationship(back_populates="asset")
    operational_states: Mapped[List["OperationalState"]] = relationship(
        back_populates="asset", cascade="all, delete-orphan"
    )
    maintenance_records: Mapped[List["MaintenanceRecord"]] = relationship(
        back_populates="asset", cascade="all, delete-orphan"
    )
    
    __table_args__ = (
        UniqueConstraint("facility_id", "code", name="uq_asset_facility_code"),
        Index("ix_assets_facility_type_status", "facility_id", "asset_type", "status"),
        Index("ix_assets_sector_status", "sector_id", "status"),
        CheckConstraint(
            "asset_type IN ('equipment', 'sensor', 'controller', 'comm_endpoint', 'instrument', 'other')",
            name="ck_asset_type"
        ),
        CheckConstraint(
            "status IN ('planned', 'installed', 'commissioning', 'operational', 'standby', 'maintenance', 'faulty', 'decommissioned')",
            name="ck_asset_status"
        ),
    )


class Equipment(Base, ULIDMixin, TimestampMixin):
    __tablename__ = "equipment"
    
    asset_id: Mapped[str] = mapped_column(
        String(26), ForeignKey("assets.id"), unique=True, nullable=False
    )
    equipment_type: Mapped[str] = mapped_column(
        String(32), nullable=False, index=True
    )  # pump, motor, compressor, turbine, valve, tank, vessel, heat_exchanger, filter, conveyor, robot, other
    driven_by_id: Mapped[Optional[str]] = mapped_column(
        String(26), ForeignKey("equipment.asset_id"), nullable=True
    )
    drives_id: Mapped[Optional[str]] = mapped_column(
        String(26), ForeignKey("equipment.asset_id"), nullable=True
    )
    process_function: Mapped[Optional[str]] = mapped_column(String(64), nullable=True)
    design_pressure: Mapped[Optional[float]] = mapped_column(Float, nullable=True)
    design_temperature: Mapped[Optional[float]] = mapped_column(Float, nullable=True)
    design_flow: Mapped[Optional[float]] = mapped_column(Float, nullable=True)
    design_flow_unit: Mapped[Optional[str]] = mapped_column(String(16), nullable=True)
    material: Mapped[Optional[str]] = mapped_column(String(64), nullable=True)
    p_and_id_ref: Mapped[Optional[str]] = mapped_column(String(64), nullable=True)
    
    # Relationships
    asset: Mapped["Asset"] = relationship(back_populates="equipment")
    # Self-referential: equipment driven by another equipment (motor)
    driven_by_id: Mapped[Optional[str]] = mapped_column(
        String(26), ForeignKey("equipment.asset_id"), nullable=True
    )
    drives_id: Mapped[Optional[str]] = mapped_column(
        String(26), ForeignKey("equipment.asset_id"), nullable=True
    )
    # Relationships loaded via foreign keys
    # Use post_update=True on one side to break circular dependency
    driven_by: Mapped[Optional["Equipment"]] = relationship(
        "Equipment",
        foreign_keys="Equipment.driven_by_id",
        remote_side="Equipment.asset_id",
    )
    drives: Mapped[Optional["Equipment"]] = relationship(
        "Equipment",
        foreign_keys="Equipment.drives_id",
        remote_side="Equipment.asset_id",
        post_update=True,
    )
    
    __table_args__ = (
        CheckConstraint(
            "equipment_type IN ('pump', 'motor', 'compressor', 'turbine', 'valve', 'tank', 'vessel', 'heat_exchanger', 'filter', 'conveyor', 'robot', 'other')",
            name="ck_equipment_type"
        ),
    )


class Sensor(Base, ULIDMixin, TimestampMixin):
    __tablename__ = "sensors"
    
    asset_id: Mapped[str] = mapped_column(
        String(26), ForeignKey("assets.id"), unique=True, nullable=False
    )
    sensor_type: Mapped[str] = mapped_column(
        String(32), nullable=False, index=True
    )  # temperature, pressure, flow, level, vibration, current, voltage, speed, torque, position, analytical, other
    measurement_variable: Mapped[str] = mapped_column(String(64), nullable=False)
    unit: Mapped[str] = mapped_column(String(16), nullable=False)
    range_min: Mapped[Optional[float]] = mapped_column(Float, nullable=True)
    range_max: Mapped[Optional[float]] = mapped_column(Float, nullable=True)
    accuracy_class: Mapped[Optional[str]] = mapped_column(String(16), nullable=True)
    sample_rate_hz: Mapped[Optional[float]] = mapped_column(Float, nullable=True)
    deadband: Mapped[Optional[float]] = mapped_column(Float, nullable=True)
    alarm_limits: Mapped[dict] = mapped_column(JSON, default=dict, nullable=False)  # {HH, H, L, LL}
    signal_type: Mapped[str] = mapped_column(
        String(32), default="4-20mA", nullable=False
    )  # 4-20mA, 0-10V, HART, Profibus, Foundation_Fieldbus, Modbus, OPC_UA, MQTT, wireless, other
    controller_id: Mapped[Optional[str]] = mapped_column(
        String(26), ForeignKey("controllers.asset_id"), nullable=True
    )
    
    # Relationships
    asset: Mapped["Asset"] = relationship(back_populates="sensor")
    controller: Mapped[Optional["Controller"]] = relationship(back_populates="sensors")
    telemetry_point: Mapped[Optional["TelemetryPoint"]] = relationship(
        back_populates="sensor",
        uselist=False,
        cascade="all, delete-orphan",
        foreign_keys="TelemetryPoint.sensor_id",
        primaryjoin="Sensor.asset_id==TelemetryPoint.sensor_id",
        overlaps="telemetry_points",
    )
    
    __table_args__ = (
        CheckConstraint(
            "sensor_type IN ('temperature', 'pressure', 'flow', 'level', 'vibration', 'current', 'voltage', 'speed', 'torque', 'position', 'analytical', 'other')",
            name="ck_sensor_type"
        ),
    )


class Controller(Base, ULIDMixin, TimestampMixin):
    __tablename__ = "controllers"
    
    asset_id: Mapped[str] = mapped_column(
        String(26), ForeignKey("assets.id"), unique=True, nullable=False
    )
    controller_type: Mapped[str] = mapped_column(
        String(32), nullable=False
    )  # PLC, DCS, RTU, PAC, Edge_Gateway, Safety_PLC, other
    vendor: Mapped[Optional[str]] = mapped_column(String(64), nullable=True)
    firmware_version: Mapped[Optional[str]] = mapped_column(String(32), nullable=True)
    program_name: Mapped[Optional[str]] = mapped_column(String(128), nullable=True)
    program_version: Mapped[Optional[str]] = mapped_column(String(32), nullable=True)
    scan_time_ms: Mapped[Optional[int]] = mapped_column(Integer, nullable=True)
    redundancy_mode: Mapped[str] = mapped_column(
        String(16), default="none", nullable=False
    )  # none, hot_standby, warm_standby, cold_standby
    safety_certified: Mapped[bool] = mapped_column(Boolean, default=False, nullable=False)
    ip_address: Mapped[Optional[str]] = mapped_column(String(45), nullable=True)
    backup_ip: Mapped[Optional[str]] = mapped_column(String(45), nullable=True)
    
    # Relationships
    asset: Mapped["Asset"] = relationship(back_populates="controller")
    sensors: Mapped[List["Sensor"]] = relationship(back_populates="controller")
    comm_endpoints: Mapped[List["CommEndpoint"]] = relationship(
        back_populates="controller", cascade="all, delete-orphan"
    )
    
    __table_args__ = (
        CheckConstraint(
            "controller_type IN ('PLC', 'DCS', 'RTU', 'PAC', 'Edge_Gateway', 'Safety_PLC', 'other')",
            name="ck_controller_type"
        ),
    )


class CommEndpoint(Base, ULIDMixin, TimestampMixin):
    __tablename__ = "comm_endpoints"
    
    asset_id: Mapped[str] = mapped_column(
        String(26), ForeignKey("assets.id"), unique=True, nullable=False
    )
    controller_id: Mapped[Optional[str]] = mapped_column(
        String(26), ForeignKey("controllers.asset_id"), nullable=True, index=True
    )
    protocol: Mapped[str] = mapped_column(
        String(32), nullable=False, index=True
    )  # OPC_UA, MQTT, Modbus_TCP, Modbus_RTU, Ethernet_IP, Profinet, HART, WirelessHART, ISA100, other
    endpoint_url: Mapped[str] = mapped_column(String(256), nullable=False)
    port: Mapped[Optional[int]] = mapped_column(Integer, nullable=True)
    authentication: Mapped[dict] = mapped_column(JSON, default=dict, nullable=False)  # Encrypted at rest
    polling_interval_ms: Mapped[Optional[int]] = mapped_column(Integer, nullable=True)
    timeout_ms: Mapped[Optional[int]] = mapped_column(Integer, nullable=True)
    retry_policy: Mapped[dict] = mapped_column(JSON, default=dict, nullable=False)
    
    # Relationships
    asset: Mapped["Asset"] = relationship(back_populates="comm_endpoint")
    controller: Mapped[Optional["Controller"]] = relationship(back_populates="comm_endpoints")
    measurements: Mapped[List["Measurement"]] = relationship(back_populates="source")
    
    __table_args__ = (
        CheckConstraint(
            "protocol IN ('OPC_UA', 'MQTT', 'Modbus_TCP', 'Modbus_RTU', 'Ethernet_IP', 'Profinet', 'HART', 'WirelessHART', 'ISA100', 'other')",
            name="ck_comm_protocol"
        ),
    )


class AssetRelationship(Base, ULIDMixin, TimestampMixin):
    __tablename__ = "asset_relationships"
    
    source_asset_id: Mapped[str] = mapped_column(
        String(26), ForeignKey("assets.id"), nullable=False, index=True
    )
    target_asset_id: Mapped[str] = mapped_column(
        String(26), ForeignKey("assets.id"), nullable=False, index=True
    )
    relationship_type: Mapped[str] = mapped_column(
        String(32), nullable=False
    )  # parent_child, feeds, controls, monitors, powers, communicates_with, redundancy_pair, safety_instrumented_function
    description: Mapped[Optional[str]] = mapped_column(Text, nullable=True)
    is_active: Mapped[bool] = mapped_column(Boolean, default=True, nullable=False)
    metadata: Mapped[dict] = mapped_column(JSON, default=dict, nullable=False)
    
    # Relationships
    source_asset: Mapped["Asset"] = relationship(
        foreign_keys=[source_asset_id], back_populates="source_relationships"
    )
    target_asset: Mapped["Asset"] = relationship(
        foreign_keys=[target_asset_id], back_populates="target_relationships"
    )
    
    __table_args__ = (
        UniqueConstraint("source_asset_id", "target_asset_id", "relationship_type", name="uq_asset_rel"),
        CheckConstraint(
            "relationship_type IN ('parent_child', 'feeds', 'controls', 'monitors', 'powers', 'communicates_with', 'redundancy_pair', 'safety_instrumented_function')",
            name="ck_asset_rel_type"
        ),
        CheckConstraint("source_asset_id != target_asset_id", name="ck_asset_rel_no_self"),
    )


# ─── Telemetry ───

class TelemetryPoint(Base, ULIDMixin, TimestampMixin):
    __tablename__ = "telemetry_points"
    
    asset_id: Mapped[str] = mapped_column(
        String(26), ForeignKey("assets.id"), nullable=False, index=True, unique=True
    )  # 1:1 with Sensor asset
    sensor_id: Mapped[Optional[str]] = mapped_column(
        String(26), ForeignKey("sensors.asset_id"), nullable=True, index=True
    )  # Reference to sensor asset
    name: Mapped[str] = mapped_column(String(128), nullable=False)
    description: Mapped[Optional[str]] = mapped_column(Text, nullable=True)
    unit: Mapped[str] = mapped_column(String(16), nullable=False)
    data_type: Mapped[str] = mapped_column(
        String(16), default="float", nullable=False
    )  # float, int, bool, string, enum
    sample_rate_hz: Mapped[Optional[float]] = mapped_column(Float, nullable=True)
    deadband: Mapped[Optional[float]] = mapped_column(Float, nullable=True)
    is_historized: Mapped[bool] = mapped_column(Boolean, default=True, nullable=False)
    retention_days: Mapped[int] = mapped_column(Integer, default=365, nullable=False)
    
    # Relationships
    asset: Mapped["Asset"] = relationship(back_populates="telemetry_points", overlaps="sensor")
    sensor: Mapped[Optional["Sensor"]] = relationship(
        back_populates="telemetry_point",
        foreign_keys="TelemetryPoint.sensor_id",
        primaryjoin="TelemetryPoint.sensor_id==Sensor.asset_id",
        overlaps="telemetry_points",
    )
    measurements: Mapped[List["Measurement"]] = relationship(back_populates="telemetry_point")
    
    __table_args__ = (
        CheckConstraint(
            "data_type IN ('float', 'int', 'bool', 'string', 'enum')",
            name="ck_telemetry_data_type"
        ),
    )


class Measurement(Base, ULIDMixin):
    __tablename__ = "measurements"
    # No TimestampMixin - only created_at (ingestion time)
    # Primary timestamp is the measurement timestamp
    
    telemetry_point_id: Mapped[str] = mapped_column(
        String(26), ForeignKey("telemetry_points.id"), nullable=False, index=True
    )
    asset_id: Mapped[str] = mapped_column(
        String(26), ForeignKey("assets.id"), nullable=False, index=True
    )
    value: Mapped[float] = mapped_column(Float, nullable=False)
    quality: Mapped[str] = mapped_column(
        String(16), default="GOOD", nullable=False
    )  # GOOD, UNCERTAIN, BAD, SUBSTITUTED
    quality_substatus: Mapped[Optional[str]] = mapped_column(String(32), nullable=True)
    timestamp: Mapped[datetime] = mapped_column(
        DateTime(timezone=True), nullable=False, index=True
    )
    received_at: Mapped[datetime] = mapped_column(
        DateTime(timezone=True),
        default=lambda: datetime.now(timezone.utc),
        nullable=False,
        index=True
    )
    source_id: Mapped[str] = mapped_column(
        String(26), ForeignKey("comm_endpoints.asset_id"), nullable=False, index=True
    )
    metadata: Mapped[dict] = mapped_column(JSON, default=dict, nullable=False)
    
    # Relationships
    telemetry_point: Mapped["TelemetryPoint"] = relationship(back_populates="measurements")
    asset: Mapped["Asset"] = relationship(back_populates="measurements")
    source: Mapped["CommEndpoint"] = relationship(back_populates="measurements")
    source_events: Mapped[List["Event"]] = relationship(
        secondary="event_source_measurements", back_populates="source_measurements"
    )
    
    __table_args__ = (
        Index("ix_measurements_point_time", "telemetry_point_id", "timestamp"),
        Index("ix_measurements_asset_time", "asset_id", "timestamp"),
        Index("ix_measurements_received", "received_at"),
        CheckConstraint(
            "quality IN ('GOOD', 'UNCERTAIN', 'BAD', 'SUBSTITUTED')",
            name="ck_measurement_quality"
        ),
    )


# Association table for Event <-> Measurement many-to-many
class EventSourceMeasurement(Base):
    __tablename__ = "event_source_measurements"
    
    event_id: Mapped[str] = mapped_column(
        String(26), ForeignKey("events.id"), primary_key=True
    )
    measurement_id: Mapped[str] = mapped_column(
        String(26), ForeignKey("measurements.id"), primary_key=True
    )


# ─── Events & Incidents ───

class Event(Base, ULIDMixin, TimestampMixin):
    __tablename__ = "events"
    
    asset_id: Mapped[str] = mapped_column(
        String(26), ForeignKey("assets.id"), nullable=False, index=True
    )
    sector_id: Mapped[str] = mapped_column(
        String(26), ForeignKey("sectors.id"), nullable=False, index=True
    )
    facility_id: Mapped[str] = mapped_column(
        String(26), ForeignKey("facilities.id"), nullable=False, index=True
    )
    event_type: Mapped[str] = mapped_column(
        String(32), nullable=False, index=True
    )  # threshold_exceeded, rate_of_change, bad_quality, comm_lost, state_change, custom
    severity: Mapped[str] = mapped_column(
        String(16), default="INFO", nullable=False, index=True
    )  # INFO, LOW, MEDIUM, HIGH, CRITICAL
    priority: Mapped[int] = mapped_column(Integer, default=500, nullable=False)
    message: Mapped[str] = mapped_column(String(512), nullable=False)
    threshold_config: Mapped[dict] = mapped_column(JSON, default=dict, nullable=False)
    state: Mapped[str] = mapped_column(
        String(16), default="ACTIVE", nullable=False, index=True
    )  # ACTIVE, ACKNOWLEDGED, SHELVED, CLEARED, SUPPRESSED
    first_occurrence: Mapped[datetime] = mapped_column(
        DateTime(timezone=True), nullable=False, index=True
    )
    last_occurrence: Mapped[datetime] = mapped_column(
        DateTime(timezone=True), nullable=False, index=True
    )
    cleared_at: Mapped[Optional[datetime]] = mapped_column(DateTime(timezone=True), nullable=True)
    acknowledged_at: Mapped[Optional[datetime]] = mapped_column(DateTime(timezone=True), nullable=True)
    acknowledged_by: Mapped[Optional[str]] = mapped_column(String(26), nullable=True)
    shelved_until: Mapped[Optional[datetime]] = mapped_column(DateTime(timezone=True), nullable=True)
    shelved_by: Mapped[Optional[str]] = mapped_column(String(26), nullable=True)
    count: Mapped[int] = mapped_column(Integer, default=1, nullable=False)
    
    # Relationships
    asset: Mapped["Asset"] = relationship(back_populates="events")
    sector: Mapped["Sector"] = relationship(back_populates="events")
    facility: Mapped["Facility"] = relationship(back_populates="events")
    source_measurements: Mapped[List["Measurement"]] = relationship(
        secondary="event_source_measurements", back_populates="source_events"
    )
    incidents: Mapped[List["Incident"]] = relationship(
        secondary="incident_events", back_populates="related_events"
    )
    
    __table_args__ = (
        Index("ix_events_asset_time", "asset_id", "first_occurrence"),
        Index("ix_events_facility_severity_state", "facility_id", "severity", "state"),
        Index("ix_events_active", "state"),
        CheckConstraint(
            "event_type IN ('threshold_exceeded', 'rate_of_change', 'bad_quality', 'comm_lost', 'state_change', 'custom')",
            name="ck_event_type"
        ),
        CheckConstraint(
            "severity IN ('INFO', 'LOW', 'MEDIUM', 'HIGH', 'CRITICAL')",
            name="ck_event_severity"
        ),
        CheckConstraint(
            "state IN ('ACTIVE', 'ACKNOWLEDGED', 'SHELVED', 'CLEARED', 'SUPPRESSED')",
            name="ck_event_state"
        ),
    )


class Alarm(Event):
    __tablename__ = "alarms"
    
    id: Mapped[str] = mapped_column(
        String(26), ForeignKey("events.id"), primary_key=True
    )
    alarm_class: Mapped[str] = mapped_column(
        String(16), default="process", nullable=False
    )  # process, equipment, safety, environmental, security, quality
    alarm_group: Mapped[Optional[str]] = mapped_column(String(32), nullable=True)
    requires_ack: Mapped[bool] = mapped_column(Boolean, default=True, nullable=False)
    auto_clear: Mapped[bool] = mapped_column(Boolean, default=False, nullable=False)
    escalation_policy: Mapped[Optional[str]] = mapped_column(String(64), nullable=True)
    shelve_allowed: Mapped[bool] = mapped_column(Boolean, default=True, nullable=False)
    
    __mapper_args__ = {
        "polymorphic_identity": "alarm",
    }
    
    __table_args__ = (
        CheckConstraint(
            "alarm_class IN ('process', 'equipment', 'safety', 'environmental', 'security', 'quality')",
            name="ck_alarm_class"
        ),
    )


class Incident(Base, ULIDMixin, TimestampMixin):
    __tablename__ = "incidents"
    
    facility_id: Mapped[str] = mapped_column(
        String(26), ForeignKey("facilities.id"), nullable=False, index=True
    )
    title: Mapped[str] = mapped_column(String(256), nullable=False)
    description: Mapped[Optional[str]] = mapped_column(Text, nullable=True)
    severity: Mapped[str] = mapped_column(
        String(16), default="MODERATE", nullable=False, index=True
    )  # MINOR, MODERATE, MAJOR, CRITICAL
    status: Mapped[str] = mapped_column(
        String(16), default="OPEN", nullable=False, index=True
    )  # OPEN, INVESTIGATING, CONTAINED, RESOLVED, CLOSED
    category: Mapped[str] = mapped_column(
        String(32), default="other", nullable=False
    )  # equipment_failure, process_upset, safety_event, environmental, quality, security, maintenance, other
    root_cause: Mapped[Optional[str]] = mapped_column(Text, nullable=True)
    corrective_action: Mapped[Optional[str]] = mapped_column(Text, nullable=True)
    preventive_action: Mapped[Optional[str]] = mapped_column(Text, nullable=True)
    related_event_ids: Mapped[List[str]] = mapped_column(JSON, default=list, nullable=False)
    related_asset_ids: Mapped[List[str]] = mapped_column(JSON, default=list, nullable=False)
    detected_at: Mapped[datetime] = mapped_column(
        DateTime(timezone=True), nullable=False, index=True
    )
    acknowledged_at: Mapped[Optional[datetime]] = mapped_column(DateTime(timezone=True), nullable=True)
    acknowledged_by: Mapped[Optional[str]] = mapped_column(String(26), nullable=True)
    contained_at: Mapped[Optional[datetime]] = mapped_column(DateTime(timezone=True), nullable=True)
    resolved_at: Mapped[Optional[datetime]] = mapped_column(DateTime(timezone=True), nullable=True)
    closed_at: Mapped[Optional[datetime]] = mapped_column(DateTime(timezone=True), nullable=True)
    closed_by: Mapped[Optional[str]] = mapped_column(String(26), nullable=True)
    
    # Relationships
    facility: Mapped["Facility"] = relationship(back_populates="incidents")
    related_events: Mapped[List["Event"]] = relationship(
        secondary="incident_events", back_populates="incidents"
    )
    decisions: Mapped[List["OperatorDecision"]] = relationship(back_populates="incident")
    
    __table_args__ = (
        Index("ix_incidents_facility_status", "facility_id", "status"),
        Index("ix_incidents_detected", "detected_at"),
        CheckConstraint(
            "severity IN ('MINOR', 'MODERATE', 'MAJOR', 'CRITICAL')",
            name="ck_incident_severity"
        ),
        CheckConstraint(
            "status IN ('OPEN', 'INVESTIGATING', 'CONTAINED', 'RESOLVED', 'CLOSED')",
            name="ck_incident_status"
        ),
        CheckConstraint(
            "category IN ('equipment_failure', 'process_upset', 'safety_event', 'environmental', 'quality', 'security', 'maintenance', 'other')",
            name="ck_incident_category"
        ),
    )


# Association table for Incident <-> Event many-to-many
class IncidentEvent(Base):
    __tablename__ = "incident_events"
    
    incident_id: Mapped[str] = mapped_column(
        String(26), ForeignKey("incidents.id"), primary_key=True
    )
    event_id: Mapped[str] = mapped_column(
        String(26), ForeignKey("events.id"), primary_key=True
    )


class OperationalState(Base, ULIDMixin):
    __tablename__ = "operational_states"
    
    asset_id: Mapped[str] = mapped_column(
        String(26), ForeignKey("assets.id"), nullable=False, index=True
    )
    state: Mapped[str] = mapped_column(
        String(32), nullable=False
    )  # STOPPED, STARTING, RUNNING, STOPPING, STANDBY, MAINTENANCE, FAULT, TRIPPED, UNKNOWN
    substate: Mapped[Optional[str]] = mapped_column(String(64), nullable=True)
    reason: Mapped[Optional[str]] = mapped_column(String(256), nullable=True)
    operator_id: Mapped[Optional[str]] = mapped_column(String(26), nullable=True)
    started_at: Mapped[datetime] = mapped_column(
        DateTime(timezone=True), nullable=False, index=True
    )
    ended_at: Mapped[Optional[datetime]] = mapped_column(DateTime(timezone=True), nullable=True)
    is_current: Mapped[bool] = mapped_column(Boolean, default=True, nullable=False, index=True)
    
    # Relationships
    asset: Mapped["Asset"] = relationship(back_populates="operational_states")
    
    __table_args__ = (
        Index("ix_opstate_asset_current", "asset_id", "is_current"),
        CheckConstraint(
            "state IN ('STOPPED', 'STARTING', 'RUNNING', 'STOPPING', 'STANDBY', 'MAINTENANCE', 'FAULT', 'TRIPPED', 'UNKNOWN')",
            name="ck_opstate_state"
        ),
    )


class MaintenanceRecord(Base, ULIDMixin, TimestampMixin):
    __tablename__ = "maintenance_records"
    
    asset_id: Mapped[str] = mapped_column(
        String(26), ForeignKey("assets.id"), nullable=False, index=True
    )
    work_order_id: Mapped[Optional[str]] = mapped_column(String(64), nullable=True)
    maintenance_type: Mapped[str] = mapped_column(
        String(16), default="corrective", nullable=False
    )  # preventive, predictive, corrective, emergency, modification
    description: Mapped[Optional[str]] = mapped_column(Text, nullable=True)
    findings: Mapped[Optional[str]] = mapped_column(Text, nullable=True)
    parts_replaced: Mapped[List[dict]] = mapped_column(JSON, default=list, nullable=False)
    labor_hours: Mapped[Optional[float]] = mapped_column(Float, nullable=True)
    cost: Mapped[Optional[float]] = mapped_column(Float, nullable=True)
    performed_by: Mapped[Optional[str]] = mapped_column(String(26), nullable=True)
    contractor: Mapped[Optional[str]] = mapped_column(String(128), nullable=True)
    started_at: Mapped[datetime] = mapped_column(DateTime(timezone=True), nullable=False)
    completed_at: Mapped[Optional[datetime]] = mapped_column(DateTime(timezone=True), nullable=True)
    next_due_at: Mapped[Optional[datetime]] = mapped_column(DateTime(timezone=True), nullable=True)
    
    # Relationships
    asset: Mapped["Asset"] = relationship(back_populates="maintenance_records")
    
    __table_args__ = (
        CheckConstraint(
            "maintenance_type IN ('preventive', 'predictive', 'corrective', 'emergency', 'modification')",
            name="ck_maintenance_type"
        ),
    )


class ProcessCondition(Base, ULIDMixin, TimestampMixin):
    __tablename__ = "process_conditions"
    
    production_line_id: Mapped[str] = mapped_column(
        String(26), ForeignKey("production_lines.id"), nullable=False, index=True
    )
    name: Mapped[str] = mapped_column(String(128), nullable=False)
    description: Mapped[Optional[str]] = mapped_column(Text, nullable=True)
    expected_ranges: Mapped[dict] = mapped_column(JSON, default=dict, nullable=False)
    is_active: Mapped[bool] = mapped_column(Boolean, default=False, nullable=False)
    detected_at: Mapped[datetime] = mapped_column(DateTime(timezone=True), nullable=False)
    ended_at: Mapped[Optional[datetime]] = mapped_column(DateTime(timezone=True), nullable=True)
    
    # Relationships
    production_line: Mapped["ProductionLine"] = relationship(back_populates="process_conditions")


# ─── AI Layer ───

class AIAgentRole(Base, ULIDMixin, TimestampMixin, SoftDeleteMixin):
    __tablename__ = "ai_agent_roles"
    
    role_code: Mapped[str] = mapped_column(String(32), unique=True, nullable=False)
    name: Mapped[str] = mapped_column(String(128), nullable=False)
    description: Mapped[Optional[str]] = mapped_column(Text, nullable=True)
    system_prompt: Mapped[str] = mapped_column(Text, nullable=False)
    capabilities: Mapped[List[str]] = mapped_column(JSON, default=list, nullable=False)
    required_evidence_types: Mapped[List[str]] = mapped_column(JSON, default=list, nullable=False)
    model_preferences: Mapped[dict] = mapped_column(JSON, default=dict, nullable=False)


class ModelProvider(Base, ULIDMixin, TimestampMixin, SoftDeleteMixin):
    __tablename__ = "model_providers"
    
    provider_code: Mapped[str] = mapped_column(String(32), unique=True, nullable=False)
    name: Mapped[str] = mapped_column(String(128), nullable=False)
    api_endpoint: Mapped[Optional[str]] = mapped_column(String(256), nullable=True)
    api_key_ref: Mapped[Optional[str]] = mapped_column(String(128), nullable=True)
    capabilities: Mapped[List[str]] = mapped_column(JSON, default=list, nullable=False)
    rate_limits: Mapped[dict] = mapped_column(JSON, default=dict, nullable=False)
    is_available: Mapped[bool] = mapped_column(Boolean, default=True, nullable=False)
    priority: Mapped[int] = mapped_column(Integer, default=100, nullable=False)


class AIModel(Base, ULIDMixin, TimestampMixin, SoftDeleteMixin):
    __tablename__ = "ai_models"
    
    provider_id: Mapped[str] = mapped_column(
        String(26), ForeignKey("model_providers.id"), nullable=False, index=True
    )
    model_code: Mapped[str] = mapped_column(String(64), nullable=False)
    name: Mapped[str] = mapped_column(String(128), nullable=False)
    context_window: Mapped[int] = mapped_column(Integer, default=4096, nullable=False)
    supports_functions: Mapped[bool] = mapped_column(Boolean, default=False, nullable=False)
    supports_vision: Mapped[bool] = mapped_column(Boolean, default=False, nullable=False)
    cost_input_per_mtok: Mapped[float] = mapped_column(Float, default=0.0, nullable=False)
    cost_output_per_mtok: Mapped[float] = mapped_column(Float, default=0.0, nullable=False)
    is_active: Mapped[bool] = mapped_column(Boolean, default=True, nullable=False)
    
    # Relationships
    provider: Mapped["ModelProvider"] = relationship()
    
    __table_args__ = (
        UniqueConstraint("provider_id", "model_code", name="uq_model_provider_code"),
    )


class AnalysisRequest(Base, ULIDMixin, TimestampMixin):
    __tablename__ = "analysis_requests"
    
    session_id: Mapped[Optional[str]] = mapped_column(String(26), nullable=True, index=True)
    trigger_type: Mapped[str] = mapped_column(
        String(32), nullable=False
    )  # incident_created, alarm_escalated, operator_request, scheduled, threshold_breach
    trigger_ref_id: Mapped[Optional[str]] = mapped_column(String(26), nullable=True)
    assigned_roles: Mapped[List[str]] = mapped_column(JSON, default=list, nullable=False)
    context: Mapped[dict] = mapped_column(JSON, default=dict, nullable=False)
    evidence_refs: Mapped[List[str]] = mapped_column(JSON, default=list, nullable=False)
    priority: Mapped[str] = mapped_column(String(16), default="NORMAL", nullable=False)
    timeout_seconds: Mapped[int] = mapped_column(Integer, default=120, nullable=False)
    status: Mapped[str] = mapped_column(
        String(16), default="QUEUED", nullable=False, index=True
    )  # QUEUED, ROUTING, IN_PROGRESS, CHALLENGE_PHASE, COMPLETED, FAILED, TIMEOUT
    started_at: Mapped[Optional[datetime]] = mapped_column(DateTime(timezone=True), nullable=True)
    completed_at: Mapped[Optional[datetime]] = mapped_column(DateTime(timezone=True), nullable=True)
    
    # Relationships
    responses: Mapped[List["AIResponse"]] = relationship(
        back_populates="request", cascade="all, delete-orphan"
    )
    challenges: Mapped[List["DualAgentChallenge"]] = relationship(
        back_populates="request", cascade="all, delete-orphan"
    )
    decisions: Mapped[List["OperatorDecision"]] = relationship(
        back_populates="request", cascade="all, delete-orphan"
    )
    
    __table_args__ = (
        CheckConstraint(
            "trigger_type IN ('incident_created', 'alarm_escalated', 'operator_request', 'scheduled', 'threshold_breach')",
            name="ck_analysis_trigger"
        ),
        CheckConstraint(
            "status IN ('QUEUED', 'ROUTING', 'IN_PROGRESS', 'CHALLENGE_PHASE', 'COMPLETED', 'FAILED', 'TIMEOUT')",
            name="ck_analysis_status"
        ),
    )


class AIResponse(Base, ULIDMixin):
    __tablename__ = "ai_responses"
    
    request_id: Mapped[str] = mapped_column(
        String(26), ForeignKey("analysis_requests.id"), nullable=False, index=True
    )
    role_id: Mapped[str] = mapped_column(
        String(26), ForeignKey("ai_agent_roles.id"), nullable=False, index=True
    )
    model_id: Mapped[str] = mapped_column(
        String(26), ForeignKey("ai_models.id"), nullable=False, index=True
    )
    content: Mapped[str] = mapped_column(Text, nullable=False)
    reasoning: Mapped[Optional[str]] = mapped_column(Text, nullable=True)
    evidence_cited: Mapped[List[str]] = mapped_column(JSON, default=list, nullable=False)
    confidence: Mapped[float] = mapped_column(Float, default=0.0, nullable=False)
    uncertainty_notes: Mapped[Optional[str]] = mapped_column(Text, nullable=True)
    hypotheses: Mapped[List[dict]] = mapped_column(JSON, default=list, nullable=False)
    recommendations: Mapped[List[dict]] = mapped_column(JSON, default=list, nullable=False)
    raw_response: Mapped[Optional[str]] = mapped_column(Text, nullable=True)
    latency_ms: Mapped[int] = mapped_column(Integer, default=0, nullable=False)
    token_usage: Mapped[dict] = mapped_column(JSON, default=dict, nullable=False)
    status: Mapped[str] = mapped_column(
        String(16), default="SUCCESS", nullable=False
    )  # SUCCESS, PARTIAL, ERROR, FILTERED
    created_at: Mapped[datetime] = mapped_column(
        DateTime(timezone=True),
        default=lambda: datetime.now(timezone.utc),
        nullable=False
    )
    
    # Relationships
    request: Mapped["AnalysisRequest"] = relationship(back_populates="responses")
    role: Mapped["AIAgentRole"] = relationship()
    model: Mapped["AIModel"] = relationship()
    primary_challenges: Mapped[List["DualAgentChallenge"]] = relationship(
        foreign_keys="DualAgentChallenge.primary_response_id",
        back_populates="primary_response"
    )
    challenger_challenges: Mapped[List["DualAgentChallenge"]] = relationship(
        foreign_keys="DualAgentChallenge.challenger_response_id",
        back_populates="challenger_response"
    )
    
    __table_args__ = (
        CheckConstraint("confidence >= 0.0 AND confidence <= 1.0", name="ck_ai_confidence"),
        CheckConstraint(
            "status IN ('SUCCESS', 'PARTIAL', 'ERROR', 'FILTERED')",
            name="ck_ai_status"
        ),
    )


class DualAgentChallenge(Base, ULIDMixin, TimestampMixin):
    __tablename__ = "dual_agent_challenges"
    
    request_id: Mapped[str] = mapped_column(
        String(26), ForeignKey("analysis_requests.id"), nullable=False, index=True
    )
    primary_response_id: Mapped[str] = mapped_column(
        String(26), ForeignKey("ai_responses.id"), nullable=False
    )
    challenger_response_id: Mapped[str] = mapped_column(
        String(26), ForeignKey("ai_responses.id"), nullable=False
    )
    coordinator_response_id: Mapped[Optional[str]] = mapped_column(
        String(26), ForeignKey("ai_responses.id"), nullable=True
    )
    disagreements: Mapped[List[dict]] = mapped_column(JSON, default=list, nullable=False)
    consensus_reached: Mapped[bool] = mapped_column(Boolean, default=False, nullable=False)
    consolidated_recommendation: Mapped[Optional[str]] = mapped_column(Text, nullable=True)
    
    # Relationships
    request: Mapped["AnalysisRequest"] = relationship(back_populates="challenges")
    primary_response: Mapped["AIResponse"] = relationship(
        foreign_keys=[primary_response_id], back_populates="primary_challenges"
    )
    challenger_response: Mapped["AIResponse"] = relationship(
        foreign_keys=[challenger_response_id], back_populates="challenger_challenges"
    )
    coordinator_response: Mapped[Optional["AIResponse"]] = relationship(
        foreign_keys=[coordinator_response_id]
    )


class OperatorDecision(Base, ULIDMixin, TimestampMixin):
    __tablename__ = "operator_decisions"
    
    request_id: Mapped[str] = mapped_column(
        String(26), ForeignKey("analysis_requests.id"), nullable=False, index=True
    )
    incident_id: Mapped[Optional[str]] = mapped_column(
        String(26), ForeignKey("incidents.id"), nullable=True
    )
    operator_id: Mapped[str] = mapped_column(
        String(26), nullable=False, index=True
    )
    decision: Mapped[str] = mapped_column(
        String(16), nullable=False
    )  # ACCEPT, REJECT, MODIFY, DEFER, ESCALATE
    rationale: Mapped[str] = mapped_column(Text, nullable=False)
    modifications: Mapped[dict] = mapped_column(JSON, default=dict, nullable=False)
    acknowledged_recommendations: Mapped[List[str]] = mapped_column(JSON, default=list, nullable=False)
    rejected_recommendations: Mapped[List[dict]] = mapped_column(JSON, default=list, nullable=False)
    
    # Relationships
    request: Mapped["AnalysisRequest"] = relationship(back_populates="decisions")
    incident: Mapped[Optional["Incident"]] = relationship(back_populates="decisions")
    
    __table_args__ = (
        CheckConstraint(
            "decision IN ('ACCEPT', 'REJECT', 'MODIFY', 'DEFER', 'ESCALATE')",
            name="ck_decision_type"
        ),
    )


# ─── Governance & Execution ───

class Operator(Base, ULIDMixin, TimestampMixin, SoftDeleteMixin):
    __tablename__ = "operators"
    
    username: Mapped[str] = mapped_column(String(64), unique=True, nullable=False, index=True)
    email: Mapped[Optional[str]] = mapped_column(String(256), unique=True, nullable=True)
    full_name: Mapped[str] = mapped_column(String(128), nullable=False)
    role_codes: Mapped[List[str]] = mapped_column(JSON, default=list, nullable=False)
    facility_ids: Mapped[List[str]] = mapped_column(JSON, default=list, nullable=False)
    last_login: Mapped[Optional[datetime]] = mapped_column(DateTime(timezone=True), nullable=True)
    password_hash: Mapped[str] = mapped_column(String(128), nullable=False)
    mfa_enabled: Mapped[bool] = mapped_column(Boolean, default=False, nullable=False)
    mfa_secret: Mapped[Optional[str]] = mapped_column(String(64), nullable=True)  # Encrypted


class ApplicationRole(Base, ULIDMixin, TimestampMixin):
    __tablename__ = "application_roles"
    
    role_code: Mapped[str] = mapped_column(String(32), unique=True, nullable=False)
    name: Mapped[str] = mapped_column(String(64), nullable=False)
    description: Mapped[Optional[str]] = mapped_column(Text, nullable=True)
    permissions: Mapped[List[str]] = mapped_column(JSON, default=list, nullable=False)
    inherits_from_id: Mapped[Optional[str]] = mapped_column(
        String(26), ForeignKey("application_roles.id"), nullable=True
    )
    
    # Relationships
    inherits_from: Mapped[Optional["ApplicationRole"]] = relationship(
        remote_side="ApplicationRole.id", back_populates="children"
    )
    children: Mapped[List["ApplicationRole"]] = relationship(back_populates="inherits_from")


class Permission(Base, ULIDMixin):
    __tablename__ = "permissions"
    
    permission_code: Mapped[str] = mapped_column(String(64), unique=True, nullable=False)
    description: Mapped[Optional[str]] = mapped_column(String(256), nullable=True)
    resource_type: Mapped[str] = mapped_column(String(32), nullable=False)
    action: Mapped[str] = mapped_column(String(16), nullable=False)


class Session(Base, ULIDMixin, TimestampMixin):
    __tablename__ = "sessions"
    
    operator_id: Mapped[str] = mapped_column(
        String(26), ForeignKey("operators.id"), nullable=False, index=True
    )
    token_hash: Mapped[str] = mapped_column(String(128), nullable=False)
    ip_address: Mapped[Optional[str]] = mapped_column(String(45), nullable=True)
    user_agent: Mapped[Optional[str]] = mapped_column(String(512), nullable=True)
    expires_at: Mapped[datetime] = mapped_column(
        DateTime(timezone=True), nullable=False, index=True
    )
    last_activity: Mapped[datetime] = mapped_column(
        DateTime(timezone=True),
        default=lambda: datetime.now(timezone.utc),
        nullable=False
    )
    is_active: Mapped[bool] = mapped_column(Boolean, default=True, nullable=False)
    mfa_verified: Mapped[bool] = mapped_column(Boolean, default=False, nullable=False)
    
    # Relationships
    operator: Mapped["Operator"] = relationship()
    
    __table_args__ = (
        Index("ix_sessions_operator_active", "operator_id", "is_active"),
        Index("ix_sessions_expires", "expires_at"),
    )


class ApprovalRequest(Base, ULIDMixin, TimestampMixin):
    __tablename__ = "approval_requests"
    
    requester_id: Mapped[str] = mapped_column(
        String(26), ForeignKey("operators.id"), nullable=False
    )
    operation: Mapped[str] = mapped_column(String(64), nullable=False)
    target_asset_id: Mapped[Optional[str]] = mapped_column(
        String(26), ForeignKey("assets.id"), nullable=True
    )
    parameters: Mapped[dict] = mapped_column(JSON, default=dict, nullable=False)
    justification: Mapped[str] = mapped_column(Text, nullable=False)
    risk_assessment: Mapped[Optional[str]] = mapped_column(Text, nullable=True)
    required_approvers: Mapped[int] = mapped_column(Integer, default=1, nullable=False)
    approver_role_codes: Mapped[List[str]] = mapped_column(JSON, default=list, nullable=False)
    status: Mapped[str] = mapped_column(
        String(16), default="PENDING", nullable=False, index=True
    )  # PENDING, APPROVED, REJECTED, EXPIRED, CANCELLED
    approvals: Mapped[List[dict]] = mapped_column(JSON, default=list, nullable=False)
    expires_at: Mapped[datetime] = mapped_column(DateTime(timezone=True), nullable=False)
    executed_at: Mapped[Optional[datetime]] = mapped_column(DateTime(timezone=True), nullable=True)
    executed_by: Mapped[Optional[str]] = mapped_column(String(26), nullable=True)
    
    # Relationships
    requester: Mapped["Operator"] = relationship()
    execution: Mapped[Optional["ExecutionRequest"]] = relationship(
        back_populates="approval", uselist=False, cascade="all, delete-orphan"
    )
    
    __table_args__ = (
        CheckConstraint(
            "status IN ('PENDING', 'APPROVED', 'REJECTED', 'EXPIRED', 'CANCELLED')",
            name="ck_approval_status"
        ),
    )


class ExecutionRequest(Base, ULIDMixin, TimestampMixin):
    __tablename__ = "execution_requests"
    
    approval_request_id: Mapped[str] = mapped_column(
        String(26), ForeignKey("approval_requests.id"), nullable=False, unique=True
    )
    operator_id: Mapped[str] = mapped_column(
        String(26), ForeignKey("operators.id"), nullable=False
    )
    command: Mapped[str] = mapped_column(String(256), nullable=False)
    target_endpoint_id: Mapped[str] = mapped_column(
        String(26), ForeignKey("comm_endpoints.asset_id"), nullable=False
    )
    expected_response: Mapped[dict] = mapped_column(JSON, default=dict, nullable=False)
    actual_response: Mapped[Optional[dict]] = mapped_column(JSON, nullable=True)
    status: Mapped[str] = mapped_column(
        String(16), default="QUEUED", nullable=False
    )  # QUEUED, SENDING, SENT, CONFIRMED, FAILED, TIMEOUT
    sent_at: Mapped[Optional[datetime]] = mapped_column(DateTime(timezone=True), nullable=True)
    completed_at: Mapped[Optional[datetime]] = mapped_column(DateTime(timezone=True), nullable=True)
    
    # Relationships
    approval: Mapped["ApprovalRequest"] = relationship(back_populates="execution")
    operator: Mapped["Operator"] = relationship()
    target_endpoint: Mapped["CommEndpoint"] = relationship()
    
    __table_args__ = (
        CheckConstraint(
            "status IN ('QUEUED', 'SENDING', 'SENT', 'CONFIRMED', 'FAILED', 'TIMEOUT')",
            name="ck_execution_status"
        ),
    )


class AuditEvent(Base, ULIDMixin):
    __tablename__ = "audit_events"
    
    timestamp: Mapped[datetime] = mapped_column(
        DateTime(timezone=True),
        default=lambda: datetime.now(timezone.utc),
        nullable=False,
        index=True
    )
    actor_id: Mapped[Optional[str]] = mapped_column(String(26), nullable=True, index=True)
    actor_role: Mapped[Optional[str]] = mapped_column(String(32), nullable=True)
    action: Mapped[str] = mapped_column(String(64), nullable=False, index=True)
    resource_type: Mapped[str] = mapped_column(String(32), nullable=False)
    resource_id: Mapped[Optional[str]] = mapped_column(String(26), nullable=True)
    facility_id: Mapped[Optional[str]] = mapped_column(
        String(26), ForeignKey("facilities.id"), nullable=True, index=True
    )
    details: Mapped[dict] = mapped_column(JSON, default=dict, nullable=False)
    result: Mapped[str] = mapped_column(
        String(16), default="SUCCESS", nullable=False
    )  # SUCCESS, FAILURE, DENIED, ERROR
    error_message: Mapped[Optional[str]] = mapped_column(String(512), nullable=True)
    correlation_id: Mapped[Optional[str]] = mapped_column(String(26), nullable=True, index=True)
    ip_address: Mapped[Optional[str]] = mapped_column(String(45), nullable=True)
    user_agent: Mapped[Optional[str]] = mapped_column(String(512), nullable=True)
    
    __table_args__ = (
        Index("ix_audit_timestamp", "timestamp"),
        Index("ix_audit_actor_time", "actor_id", "timestamp"),
        Index("ix_audit_resource", "resource_type", "resource_id"),
        Index("ix_audit_correlation", "correlation_id"),
        CheckConstraint(
            "result IN ('SUCCESS', 'FAILURE', 'DENIED', 'ERROR')",
            name="ck_audit_result"
        ),
    )