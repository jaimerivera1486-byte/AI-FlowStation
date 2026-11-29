"""
AiZQuad Lab — MEXIFLOW-DEMO — read_sensor
━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━
Type    : function
Origin  : main.py
Lines   : 31 → 39
Room    : mexiflow-demo

FC_FLOW MESH | Sovereign PEU
"""
from typing import Dict, List, Optional
from dataclasses import dataclass
from datetime import datetime

# Read a sensor value (simulated).

# Depends on: SensorReading

def read_sensor(sensor_id: str) -> Optional[SensorReading]:
    """Read a sensor value (simulated)."""
    import random
    return SensorReading(
        sensor_id=sensor_id,
        value=round(random.uniform(20.0, 100.0), 2),
        unit="°C",
        timestamp=datetime.now(),
    )
