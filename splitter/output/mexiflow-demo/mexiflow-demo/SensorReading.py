"""
AiZQuad Lab — MEXIFLOW-DEMO — SensorReading
━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━
Type    : class
Origin  : main.py
Lines   : 12 → 18
Room    : mexiflow-demo

FC_FLOW MESH | Sovereign PEU
"""
from typing import Dict, List, Optional
from dataclasses import dataclass
from datetime import datetime

# Industrial sensor data point.

class SensorReading:
    """Industrial sensor data point."""
    sensor_id: str
    value: float
    unit: str
    timestamp: datetime
    quality: str = "GOOD"
