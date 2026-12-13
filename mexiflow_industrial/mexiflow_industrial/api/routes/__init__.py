"""MexiFLOW Industrial — API Routes Package"""

from mexiflow_industrial.api.routes import (
    organizations,
    facilities,
    assets,
    telemetry,
    events,
    incidents,
    ai,
    governance,
)

__all__ = [
    "organizations",
    "facilities",
    "assets",
    "telemetry",
    "events",
    "incidents",
    "ai",
    "governance",
]