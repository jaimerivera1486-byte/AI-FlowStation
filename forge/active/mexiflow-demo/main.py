"""
MexiFLOW Industrial — Demo Room
Sovereign PEU | FC_FLOW MESH
"""

from typing import Dict, List, Optional
from dataclasses import dataclass
from datetime import datetime


@dataclass
class SensorReading:
    """Industrial sensor data point."""
    sensor_id: str
    value: float
    unit: str
    timestamp: datetime
    quality: str = "GOOD"


@dataclass
class ProcessStatus:
    """Process control status."""
    process_id: str
    state: str  # RUNNING, STOPPED, ALARM, MAINTENANCE
    setpoint: float
    actual: float
    alarm_active: bool = False


def read_sensor(sensor_id: str) -> Optional[SensorReading]:
    """Read a sensor value (simulated)."""
    import random
    return SensorReading(
        sensor_id=sensor_id,
        value=round(random.uniform(20.0, 100.0), 2),
        unit="°C",
        timestamp=datetime.now(),
    )


def control_loop(process: ProcessStatus) -> ProcessStatus:
    """Basic PID-like control loop (simulated)."""
    error = process.setpoint - process.actual
    adjustment = error * 0.1
    process.actual += adjustment
    process.alarm_active = abs(error) > 5.0
    return process


def get_system_health() -> Dict[str, str]:
    """Return overall system health status."""
    return {
        "plc_connection": "OK",
        "scada_link": "OK",
        "historian": "OK",
        "safety_system": "ARMED",
        "redundancy": "ACTIVE",
    }


def emergency_stop(process_id: str) -> bool:
    """Emergency stop a process (requires authorization)."""
    # In production: check PEU authorization
    print(f"EMERGENCY STOP: {process_id}")
    return True
