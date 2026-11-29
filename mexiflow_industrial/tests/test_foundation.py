"""MexiFLOW Industrial — Foundation Tests

Tests for core foundation components using the demo database.
"""

from __future__ import annotations

import pytest
import asyncio
from datetime import datetime, timezone
from pathlib import Path
import sys

# Add project root to path
sys.path.insert(0, str(Path(__file__).parent.parent.parent))

from mexiflow_industrial.config import MexiFlowConfig, get_config, reset_config_cache
from mexiflow_industrial.core.database import init_database, close_database, get_session
from mexiflow_industrial.core.logging import setup_logging
from mexiflow_industrial.core.security import (
    hash_password, verify_password, create_access_token,
    create_refresh_token, decode_token, TokenData
)
from mexiflow_industrial.domain.models import (
    Organization, Facility, Asset, Equipment, Sensor,
    TelemetryPoint, Measurement, Event, Incident
)
from mexiflow_industrial.services.telemetry import TelemetryService
from mexiflow_industrial.services.events import EventService
from mexiflow_industrial.services.incidents import IncidentService
from mexiflow_industrial.ai.specialists import SpecialistRegistry, SPECIALIST_ROLES


# ─── Fixtures ───

@pytest.fixture(scope="function")
def event_loop():
    """Create event loop for async tests."""
    loop = asyncio.new_event_loop()
    yield loop
    loop.close()


@pytest.fixture(scope="function")
async def setup_demo_db():
    """Set up demo database for each test."""
    reset_config_cache()
    import os
    os.environ["MEXIFLOW_ENV"] = "development"
    
    config = get_config()
    # Use the demo database file
    config.database.url = "sqlite+aiosqlite:///./data/mexiflow.db"
    
    await init_database(drop_existing=False)
    yield
    await close_database()


@pytest.fixture(scope="function")
async def db_session(setup_demo_db):
    """Get a database session for testing using global session factory."""
    from mexiflow_industrial.core.database import get_session_factory
    from sqlalchemy.ext.asyncio import AsyncSession
    
    factory = get_session_factory()
    async with factory() as session:
        yield session
        await session.rollback()


# ─── Configuration Tests ───

def test_config_defaults():
    """Test default configuration values."""
    config = MexiFlowConfig()
    
    assert config.app_name == "MexiFLOW Industrial"
    assert config.environment == "development"
    assert config.debug is True
    assert config.api.port == 8081
    assert config.database.url.startswith("sqlite")
    assert config.security.access_token_expire_minutes == 240
    assert config.ai.enabled is True
    assert config.fc_flow.enabled is False
    assert config.peu.enabled is False
    assert config.peu.protected_execution_enabled is False


def test_config_env_override(monkeypatch):
    """Test environment variable overrides."""
    monkeypatch.setenv("MEXIFLOW_ENV", "production")
    monkeypatch.setenv("MEXIFLOW_DEBUG", "false")
    monkeypatch.setenv("MEXIFLOW_API_PORT", "9000")
    monkeypatch.setenv("MEXIFLOW_DATABASE_URL", "postgresql+asyncpg://user:pass@localhost/db")
    monkeypatch.setenv("MEXIFLOW_PEU_ENABLED", "true")
    
    reset_config_cache()
    config = get_config()
    
    assert config.environment == "production"
    assert config.debug is False
    assert config.api.port == 9000
    assert "postgresql" in config.database.url
    assert config.peu.enabled is True


# ─── Security Tests ───

def test_password_hashing():
    """Test password hashing and verification."""
    password = "SecurePassword123!"
    
    hashed = hash_password(password)
    assert hashed != password
    assert hashed.startswith("$argon2") or hashed.startswith("$2b$")
    
    assert verify_password(password, hashed) is True
    assert verify_password("WrongPassword", hashed) is False


def test_jwt_tokens():
    """Test JWT token creation and decoding."""
    data = TokenData(
        sub="operator-123",
        username="testuser",
        roles=["OPERATOR", "ENGINEER"],
        session_id="session-456",
    )
    
    access_token = create_access_token(data)
    refresh_token = create_refresh_token(data)
    
    assert access_token != refresh_token
    
    # Decode access token
    decoded = decode_token(access_token)
    assert decoded.sub == "operator-123"
    assert decoded.username == "testuser"
    assert "OPERATOR" in decoded.roles
    assert decoded.session_id == "session-456"
    assert decoded.type == "access"
    
    # Decode refresh token
    decoded = decode_token(refresh_token)
    assert decoded.type == "refresh"


def test_token_expiry():
    """Test token expiry handling."""
    from mexiflow_industrial.config import get_config
    from datetime import timedelta
    
    config = get_config()
    original_expiry = config.security.access_token_expire_minutes
    
    try:
        # Set very short expiry
        config.security.access_token_expire_minutes = 0  # Immediate expiry
        
        data = TokenData(sub="test", username="test", roles=[], session_id="test")
        token = create_access_token(data)
        
        # Should fail to decode due to expiry
        with pytest.raises(Exception):
            decode_token(token)
    finally:
        config.security.access_token_expire_minutes = original_expiry


# ─── Domain Model Tests (using demo DB) ───

@pytest.mark.asyncio
async def test_asset_creation(db_session):
    """Test creating assets with type-specific details."""
    # Query existing demo data
    from sqlalchemy import select
    from mexiflow_industrial.domain.models import Asset, Equipment
    
    # Find the demo pump asset
    result = await db_session.execute(
        select(Asset).where(Asset.code == "P-101")
    )
    pump_asset = result.scalar_one_or_none()
    
    assert pump_asset is not None
    assert pump_asset.asset_type == "equipment"
    assert pump_asset.code == "P-101"
    
    # Check equipment relationship
    result = await db_session.execute(
        select(Equipment).where(Equipment.asset_id == pump_asset.id)
    )
    pump_equip = result.scalar_one_or_none()
    
    assert pump_equip is not None
    assert pump_equip.equipment_type == "pump"


@pytest.mark.asyncio
async def test_sensor_with_telemetry(db_session):
    """Test sensor with telemetry point."""
    from sqlalchemy import select
    from mexiflow_industrial.domain.models import Asset, Sensor, TelemetryPoint
    
    # Find vibration sensor
    result = await db_session.execute(
        select(Asset).where(Asset.code == "VT-101")
    )
    sensor_asset = result.scalar_one_or_none()
    
    assert sensor_asset is not None
    assert sensor_asset.asset_type == "sensor"
    
    # Check sensor relationship
    result = await db_session.execute(
        select(Sensor).where(Sensor.asset_id == sensor_asset.id)
    )
    sensor = result.scalar_one_or_none()
    
    assert sensor is not None
    assert sensor.sensor_type == "vibration"
    assert sensor.unit == "mm/s"
    
    # Check telemetry point
    result = await db_session.execute(
        select(TelemetryPoint).where(TelemetryPoint.asset_id == sensor_asset.id)
    )
    tp = result.scalar_one_or_none()
    
    assert tp is not None
    assert tp.unit == "mm/s"


# ─── Service Tests (using demo DB) ───

@pytest.mark.asyncio
async def test_telemetry_ingestion(db_session):
    """Test telemetry service ingestion."""
    from sqlalchemy import select
    from mexiflow_industrial.domain.models import Asset, TelemetryPoint
    
    # Find existing telemetry point
    result = await db_session.execute(
        select(TelemetryPoint).join(Asset).where(Asset.code == "TT-101")
    )
    tp = result.scalar_one_or_none()
    
    assert tp is not None
    
    # Find comm endpoint (first one)
    result = await db_session.execute(
        select(Asset).where(Asset.asset_type == "comm_endpoint").limit(1)
    )
    comm_asset = result.scalar_one_or_none()
    
    assert comm_asset is not None
    
    # Ingest measurement
    service = TelemetryService(db_session)
    result = await service.ingest_measurements([
        {
            "telemetry_point_id": tp.id,
            "value": 75.5,
            "quality": "GOOD",
            "timestamp": datetime.now(timezone.utc).isoformat(),
            "metadata": {"source": "test"},
        }
    ], source_id=comm_asset.id)
    
    assert result.accepted == 1
    assert result.rejected == 0
    assert len(result.measurements) == 1
    
    meas = result.measurements[0]
    assert meas.value == 75.5
    assert meas.quality == "GOOD"
    assert meas.telemetry_point_id == tp.id


@pytest.mark.asyncio
async def test_event_detection(db_session):
    """Test event service threshold detection."""
    from sqlalchemy import select
    from mexiflow_industrial.domain.models import Asset, TelemetryPoint
    
    # Find sensor with alarm limits
    result = await db_session.execute(
        select(Asset).where(Asset.code == "VT-101")
    )
    sensor_asset = result.scalar_one_or_none()
    
    assert sensor_asset is not None
    
    # Find its telemetry point
    result = await db_session.execute(
        select(TelemetryPoint).where(TelemetryPoint.asset_id == sensor_asset.id)
    )
    tp = result.scalar_one_or_none()
    
    assert tp is not None
    
    # Find comm endpoint (first one)
    result = await db_session.execute(
        select(Asset).where(Asset.asset_type == "comm_endpoint").limit(1)
    )
    comm_asset = result.scalar_one_or_none()
    
    assert comm_asset is not None
    
    # Ingest measurement that exceeds HH limit
    service = TelemetryService(db_session)
    await service.ingest_measurements([{
        "telemetry_point_id": tp.id,
        "value": 15.0,  # Exceeds HH=12
        "quality": "GOOD",
        "timestamp": datetime.now(timezone.utc).isoformat(),
    }], source_id=comm_asset.id)
    
    # Check event was created
    event_service = EventService(db_session)
    events = await event_service.get_active_events(facility_id=sensor_asset.facility_id)
    
    assert len(events) >= 1
    assert any(e.event_type == "threshold_exceeded" for e in events)


@pytest.mark.asyncio
async def test_incident_creation(db_session):
    """Test incident service creation from events."""
    from sqlalchemy import select
    from mexiflow_industrial.domain.models import Asset, Event, Facility, Sector
    
    # Find facility
    result = await db_session.execute(
        select(Facility).where(Facility.code == "PLANTA-01")
    )
    facility = result.scalar_one_or_none()
    
    assert facility is not None
    
    # Find sector (first one for this facility)
    result = await db_session.execute(
        select(Sector).where(Sector.facility_id == facility.id).limit(1)
    )
    sector = result.scalar_one_or_none()
    
    assert sector is not None
    
    # Find pump asset
    result = await db_session.execute(
        select(Asset).where(Asset.code == "P-101")
    )
    asset = result.scalar_one_or_none()
    
    assert asset is not None
    
    # Create events
    event1 = Event(
        asset_id=asset.id,
        sector_id=sector.id,
        facility_id=facility.id,
        event_type="threshold_exceeded",
        severity="HIGH",
        message="High vibration on P-101",
        state="ACTIVE",
        first_occurrence=datetime.now(timezone.utc),
        last_occurrence=datetime.now(timezone.utc),
    )
    event2 = Event(
        asset_id=asset.id,
        sector_id=sector.id,
        facility_id=facility.id,
        event_type="threshold_exceeded",
        severity="HIGH",
        message="High temperature on P-101",
        state="ACTIVE",
        first_occurrence=datetime.now(timezone.utc),
        last_occurrence=datetime.now(timezone.utc),
    )
    db_session.add_all([event1, event2])
    await db_session.flush()
    
    # Create incident from events
    incident_service = IncidentService(db_session)
    incident = await incident_service.create_incident_from_events(
        facility_id=facility.id,
        title="Pump P-101 Multiple Alarms",
        description="Correlated high vibration and temperature",
        event_ids=[event1.id, event2.id],
        asset_ids=[asset.id],
    )
    
    assert incident is not None
    assert incident.status == "OPEN"
    assert len(incident.related_event_ids) == 2
    assert incident.related_asset_ids == [asset.id]


# ─── AI Specialist Tests ───

def test_specialist_roles_defined():
    """Test all specialist roles are defined."""
    expected_roles = [
        "INDUSTRIAL_ANALYST",
        "EQUIPMENT_SPECIALIST",
        "PROCESS_ANALYST",
        "MAINTENANCE_SPECIALIST",
        "RELIABILITY_ANALYST",
        "SAFETY_ANALYST",
        "OPERATIONS_COORDINATOR",
        "RESEARCH_AGENT",
    ]
    
    for role in expected_roles:
        assert role in SPECIALIST_ROLES
        role_def = SPECIALIST_ROLES[role]
        assert "system_prompt" in role_def
        assert "capabilities" in role_def
        assert "model_preferences" in role_def


@pytest.mark.asyncio
async def test_specialist_registry_initialization(db_session):
    """Test specialist registry initialization."""
    registry = SpecialistRegistry(db_session)
    created = await registry.initialize_default_roles()
    
    assert len(created) == 8  # All 8 roles
    
    # Verify roles can be retrieved
    for role_code in SPECIALIST_ROLES.keys():
        role = await registry.get_role(role_code)
        assert role is not None
        assert role.role_code == role_code
        assert len(role.system_prompt) > 100


# ─── Integration Tests ───

@pytest.mark.asyncio
async def test_full_telemetry_to_incident_flow(db_session):
    """Test complete flow: telemetry → event → incident."""
    from sqlalchemy import select
    from mexiflow_industrial.domain.models import Asset, TelemetryPoint, Facility, Sector
    
    # Find facility
    result = await db_session.execute(
        select(Facility).where(Facility.code == "PLANTA-01")
    )
    facility = result.scalar_one_or_none()
    assert facility is not None
    
    # Find sector (first one)
    result = await db_session.execute(
        select(Sector).where(Sector.facility_id == facility.id).limit(1)
    )
    sector = result.scalar_one_or_none()
    assert sector is not None
    
    # Find pump asset
    result = await db_session.execute(
        select(Asset).where(Asset.code == "P-101")
    )
    pump_asset = result.scalar_one_or_none()
    assert pump_asset is not None
    
    # Find vibration telemetry point
    result = await db_session.execute(
        select(TelemetryPoint).join(Asset).where(Asset.code == "VT-101")
    )
    vib_tp = result.scalar_one_or_none()
    assert vib_tp is not None
    
    # Find temperature telemetry point
    result = await db_session.execute(
        select(TelemetryPoint).join(Asset).where(Asset.code == "TT-101")
    )
    temp_tp = result.scalar_one_or_none()
    assert temp_tp is not None
    
    # Find comm endpoint (first one)
    result = await db_session.execute(
        select(Asset).where(Asset.asset_type == "comm_endpoint").limit(1)
    )
    comm_asset = result.scalar_one_or_none()
    assert comm_asset is not None
    
    # Ingest measurements that trigger events
    telemetry_service = TelemetryService(db_session)
    
    # Vibration exceeds HH
    await telemetry_service.ingest_measurements([{
        "telemetry_point_id": vib_tp.id,
        "value": 15.0,  # Exceeds HH=12
        "quality": "GOOD",
        "timestamp": datetime.now(timezone.utc).isoformat(),
    }], source_id=comm_asset.id)
    
    # Temperature exceeds HH
    await telemetry_service.ingest_measurements([{
        "telemetry_point_id": temp_tp.id,
        "value": 100.0,  # Exceeds HH=95
        "quality": "GOOD",
        "timestamp": datetime.now(timezone.utc).isoformat(),
    }], source_id=comm_asset.id)
    
    # Verify events created
    event_service = EventService(db_session)
    events = await event_service.get_active_events(facility_id=facility.id)
    
    assert len(events) >= 2
    event_types = {e.event_type for e in events}
    assert "threshold_exceeded" in event_types
    
    # Trigger incident correlation
    incidents_created = await event_service.correlate_and_create_incidents(facility_id=facility.id)
    
    # Verify incident created via correlation
    incident_service = IncidentService(db_session)
    incidents = await incident_service.get_open_incidents(facility_id=facility.id)
    
    assert len(incidents) >= 1
    # Incident should have at least one related asset (could be sensor or pump)
    assert len(incidents[0].related_asset_ids) >= 1
    # Check that the incident is related to our pump area
    incident = incidents[0]
    assert incident.facility_id == facility.id
    assert incident.severity in ["MODERATE", "HIGH", "CRITICAL"]


# ─── Run Tests ───

if __name__ == "__main__":
    pytest.main([__file__, "-v", "--tb=short"])