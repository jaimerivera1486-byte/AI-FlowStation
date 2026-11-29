"""MexiFLOW Industrial — Database Initialization Script

Creates database schema and optionally seeds with demo data.
"""

from __future__ import annotations

import asyncio
import sys
from pathlib import Path

# Add project root to path
sys.path.insert(0, str(Path(__file__).parent.parent.parent))

from mexiflow_industrial.config import get_config, reset_config_cache
from mexiflow_industrial.core.database import init_database, close_database
from mexiflow_industrial.core.logging import setup_logging, get_logger
from mexiflow_industrial.ai.specialists import SpecialistRegistry


logger = get_logger("scripts.init_db")


async def main(
    drop_existing: bool = False,
    seed_demo: bool = False,
    environment: str = "development",
) -> int:
    """Initialize database."""
    
    # Reset config cache to pick up environment
    reset_config_cache()
    
    # Override environment
    import os
    os.environ["MEXIFLOW_ENV"] = environment
    
    config = get_config()
    setup_logging(config.logging)
    
    logger.info(
        "Initializing MexiFLOW Industrial database",
        extra={"environment": environment, "drop_existing": drop_existing, "seed_demo": seed_demo}
    )
    
    try:
        # Initialize schema
        await init_database(drop_existing=drop_existing)
        
        if seed_demo:
            await seed_demo_data()
        
        logger.info("Database initialization complete")
        return 0
        
    except Exception as e:
        logger.error("Database initialization failed", extra={"error": str(e)}, exc_info=True)
        return 1
    finally:
        await close_database()


async def seed_demo_data() -> None:
    """Seed database with demo data for testing."""
    from mexiflow_industrial.core.database import get_session
    from mexiflow_industrial.domain.models import (
        Organization, Facility, Sector, ProductionLine, OperationalZone,
        Asset, Equipment, Sensor, Controller, CommEndpoint,
        TelemetryPoint, AIAgentRole
    )
    from mexiflow_industrial.ai.specialists import SpecialistRegistry
    import ulid
    from datetime import datetime, timezone
    
    logger.info("Seeding demo data", extra={})
    
    async with get_session() as db:
        # Create organization
        org = Organization(
            code="MXF",
            name="MexiFLOW Industrial Demo",
            legal_name="MexiFLOW Industrial S.A. de C.V.",
            country="MX",
            timezone="America/Mexico_City",
        )
        db.add(org)
        await db.flush()
        
        # Create facility
        facility = Facility(
            organization_id=org.id,
            code="PLANTA-01",
            name="Planta Demonstrativa",
            facility_type="factory",
            address="Av. Industrial 123, Querétaro, QRO",
            latitude=20.5888,
            longitude=-100.3899,
            status="operational",
        )
        db.add(facility)
        await db.flush()
        
        # Create sectors
        sector_process = Sector(
            facility_id=facility.id,
            code="PROCESS",
            name="Process Area",
            sector_type="process",
        )
        sector_utility = Sector(
            facility_id=facility.id,
            code="UTILITY",
            name="Utilities",
            sector_type="utility",
        )
        db.add_all([sector_process, sector_utility])
        await db.flush()
        
        # Create production line
        line = ProductionLine(
            sector_id=sector_process.id,
            code="LINE-01",
            name="Production Line 1",
            product_codes=["PROD-A", "PROD-B"],
            design_capacity=1000,
            design_capacity_unit="units/h",
        )
        db.add(line)
        await db.flush()
        
        # Create operational zone
        zone = OperationalZone(
            production_line_id=line.id,
            sector_id=sector_process.id,
            code="ZONE-PUMP-01",
            name="Pump Station Zone",
            zone_type="control",
            safety_class="SIL1",
        )
        db.add(zone)
        await db.flush()
        
        # Create pump equipment
        pump_asset = Asset(
            facility_id=facility.id,
            sector_id=sector_process.id,
            operational_zone_id=zone.id,
            asset_type="equipment",
            code="P-101",
            name="Charge Pump P-101",
            manufacturer="Grundfos",
            model="CR 32-4",
            serial_number="GF-2024-001",
            installation_date=datetime(2024, 1, 15, tzinfo=timezone.utc),
            commissioning_date=datetime(2024, 2, 1, tzinfo=timezone.utc),
            status="operational",
            criticality="B",
        )
        db.add(pump_asset)
        await db.flush()
        
        pump_equip = Equipment(
            asset_id=pump_asset.id,
            equipment_type="pump",
            process_function="charge_pump",
            design_pressure=16.0,
            design_temperature=120.0,
            design_flow=50.0,
            design_flow_unit="m3/h",
            material="Stainless Steel 316",
            p_and_id_ref="PID-101",
        )
        db.add(pump_equip)
        
        # Create motor equipment
        motor_asset = Asset(
            facility_id=facility.id,
            sector_id=sector_process.id,
            operational_zone_id=zone.id,
            asset_type="equipment",
            code="M-101",
            name="Motor M-101 (P-101 Driver)",
            manufacturer="Siemens",
            model="1LE1003-1DB4",
            serial_number="SI-2024-001",
            installation_date=datetime(2024, 1, 15, tzinfo=timezone.utc),
            status="operational",
            criticality="B",
        )
        db.add(motor_asset)
        await db.flush()
        
        motor_equip = Equipment(
            asset_id=motor_asset.id,
            equipment_type="motor",
            process_function="pump_driver",
            design_pressure=0.0,
            design_temperature=80.0,
        )
        db.add(motor_equip)
        
        # Link pump and motor
        pump_equip.driven_by = motor_equip
        motor_equip.drives = pump_equip
        
        # Create temperature sensor on pump
        temp_sensor_asset = Asset(
            facility_id=facility.id,
            sector_id=sector_process.id,
            operational_zone_id=zone.id,
            asset_type="sensor",
            code="TT-101",
            name="Pump Bearing Temp DE (TT-101)",
            manufacturer="Emerson",
            model="Rosemount 3144P",
            serial_number="EM-2024-001",
            status="operational",
            criticality="B",
        )
        db.add(temp_sensor_asset)
        await db.flush()
        
        temp_sensor = Sensor(
            asset_id=temp_sensor_asset.id,
            sensor_type="temperature",
            measurement_variable="bearing_temperature_de",
            unit="°C",
            range_min=-50.0,
            range_max=200.0,
            accuracy_class="±0.5°C",
            sample_rate_hz=1.0,
            deadband=0.5,
            alarm_limits={"HH": 95.0, "H": 85.0, "L": 10.0, "LL": 5.0},
            signal_type="4-20mA",
        )
        db.add(temp_sensor)
        
        # Create vibration sensor
        vib_sensor_asset = Asset(
            facility_id=facility.id,
            sector_id=sector_process.id,
            operational_zone_id=zone.id,
            asset_type="sensor",
            code="VT-101",
            name="Pump Vibration (VT-101)",
            manufacturer="Bently Nevada",
            model="3300 XL",
            serial_number="BN-2024-001",
            status="operational",
            criticality="A",
        )
        db.add(vib_sensor_asset)
        await db.flush()
        
        vib_sensor = Sensor(
            asset_id=vib_sensor_asset.id,
            sensor_type="vibration",
            measurement_variable="vibration_velocity",
            unit="mm/s",
            range_min=0.0,
            range_max=50.0,
            accuracy_class="±5%",
            sample_rate_hz=10.0,
            deadband=0.1,
            alarm_limits={"HH": 12.0, "H": 8.0, "L": 0.5, "LL": 0.0},
            signal_type="4-20mA",
        )
        db.add(vib_sensor)
        
        # Create pressure sensor
        press_sensor_asset = Asset(
            facility_id=facility.id,
            sector_id=sector_process.id,
            operational_zone_id=zone.id,
            asset_type="sensor",
            code="PT-101",
            name="Pump Discharge Pressure (PT-101)",
            manufacturer="Endress+Hauser",
            model="Cerabar PMP51",
            serial_number="EH-2024-001",
            status="operational",
            criticality="B",
        )
        db.add(press_sensor_asset)
        await db.flush()
        
        press_sensor = Sensor(
            asset_id=press_sensor_asset.id,
            sensor_type="pressure",
            measurement_variable="discharge_pressure",
            unit="bar",
            range_min=0.0,
            range_max=25.0,
            accuracy_class="±0.2%",
            sample_rate_hz=1.0,
            deadband=0.1,
            alarm_limits={"HH": 18.0, "H": 15.0, "L": 2.0, "LL": 1.0},
            signal_type="4-20mA",
        )
        db.add(press_sensor)
        
        # Create telemetry points for sensors
        for sensor_asset, name, unit in [
            (temp_sensor_asset, "P-101 Bearing Temp DE", "°C"),
            (vib_sensor_asset, "P-101 Vibration Velocity", "mm/s"),
            (press_sensor_asset, "P-101 Discharge Pressure", "bar"),
        ]:
            tp = TelemetryPoint(
                asset_id=sensor_asset.id,
                name=name,
                description=f"Telemetry point for {sensor_asset.code}",
                unit=unit,
                data_type="float",
                sample_rate_hz=1.0,
                deadband=0.1,
                is_historized=True,
                retention_days=365,
            )
            db.add(tp)
        
        await db.flush()
        
        # Create comm endpoint asset
        comm_asset = Asset(
            facility_id=facility.id,
            sector_id=sector_process.id,
            operational_zone_id=zone.id,
            asset_type="comm_endpoint",
            code="OPC-UA-01",
            name="OPC UA Gateway",
            manufacturer="Generic",
            model="OPC UA Server",
            status="operational",
            criticality="C",
        )
        db.add(comm_asset)
        await db.flush()
        
        comm_endpoint = CommEndpoint(
            asset_id=comm_asset.id,
            protocol="OPC_UA",
            endpoint_url="opc.tcp://localhost:4840",
            port=4840,
            polling_interval_ms=1000,
            timeout_ms=5000,
            retry_policy={"max_retries": 3, "backoff_ms": 1000},
        )
        db.add(comm_endpoint)
        await db.flush()
        
        logger.info("Demo data seeded successfully", extra={})


if __name__ == "__main__":
    import argparse
    
    parser = argparse.ArgumentParser(description="Initialize MexiFLOW Industrial database")
    parser.add_argument("--drop", action="store_true", help="Drop existing tables")
    parser.add_argument("--seed", action="store_true", help="Seed demo data")
    parser.add_argument("--env", default="development", choices=["development", "staging", "production"])
    
    args = parser.parse_args()
    
    exit_code = asyncio.run(main(
        drop_existing=args.drop,
        seed_demo=args.seed,
        environment=args.env,
    ))
    
    sys.exit(exit_code)