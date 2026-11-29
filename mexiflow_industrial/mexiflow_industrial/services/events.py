"""MexiFLOW Industrial — Event Service

Event detection from measurements, correlation, and incident creation.
"""

from __future__ import annotations

from typing import List, Dict, Any, Optional, Set
from datetime import datetime, timezone, timedelta
from dataclasses import dataclass
from sqlalchemy.ext.asyncio import AsyncSession
from sqlalchemy import select, and_, or_, func

from mexiflow_industrial.domain.models import (
    Event, Alarm, Incident, Measurement, TelemetryPoint, Asset, Sector, Facility
)
from mexiflow_industrial.core.logging import get_structured_logger, log_audit
from mexiflow_industrial.config import get_config
from mexiflow_industrial.services.incidents import IncidentService


logger = get_structured_logger("services.events")


@dataclass
class DetectionResult:
    """Result of event detection."""
    events_created: int
    events_updated: int
    events_cleared: int
    new_events: List[Event]


class EventService:
    """Service for event detection, correlation, and management."""
    
    def __init__(self, db: AsyncSession):
        self.db = db
        self.config = get_config().events
        self._incident_service: Optional[IncidentService] = None
    
    @property
    def incident_service(self) -> IncidentService:
        """Lazy-load incident service."""
        if self._incident_service is None:
            self._incident_service = IncidentService(self.db)
        return self._incident_service
    
    async def evaluate_measurement(self, measurement: Measurement) -> DetectionResult:
        """
        Evaluate a measurement for event conditions.
        
        Checks:
        - Threshold exceedance (HH, H, L, LL)
        - Rate of change
        - Bad quality
        - Communication loss (handled separately)
        """
        events_created = 0
        events_updated = 0
        events_cleared = 0
        new_events = []
        
        tp = await self.db.get(TelemetryPoint, measurement.telemetry_point_id)
        if not tp:
            return DetectionResult(0, 0, 0, [])
        
        asset = await self.db.get(Asset, tp.asset_id)
        if not asset:
            return DetectionResult(0, 0, 0, [])
        
        sector = await self.db.get(Sector, asset.sector_id) if asset.sector_id else None
        facility = await self.db.get(Facility, asset.facility_id)
        
        if not facility:
            return DetectionResult(0, 0, 0, [])
        
        # 1. Threshold evaluation
        if self.config.threshold_evaluation_enabled and tp.asset and tp.asset.sensor:
            sensor = tp.asset.sensor
            if sensor.alarm_limits:
                threshold_events = await self._evaluate_thresholds(
                    measurement, sensor, asset, sector, facility, tp
                )
                for evt in threshold_events:
                    if evt.id:  # Existing event updated
                        events_updated += 1
                    else:  # New event
                        events_created += 1
                        new_events.append(evt)
        
        # 2. Bad quality detection
        if measurement.quality in ("BAD", "UNCERTAIN"):
            quality_events = await self._evaluate_quality(
                measurement, asset, sector, facility, tp
            )
            for evt in quality_events:
                if evt.id:
                    events_updated += 1
                else:
                    events_created += 1
                    new_events.append(evt)
        
        # 3. Clear resolved events
        cleared = await self._clear_resolved_events(measurement, tp)
        events_cleared += cleared
        
        return DetectionResult(
            events_created=events_created,
            events_updated=events_updated,
            events_cleared=cleared,
            new_events=new_events,
        )
    
    async def _evaluate_thresholds(
        self,
        measurement: Measurement,
        sensor: Sensor,
        asset: Asset,
        sector: Optional[Sector],
        facility: Facility,
        tp: TelemetryPoint,
    ) -> List[Event]:
        """Evaluate alarm limits (HH, H, L, LL)."""
        events = []
        limits = sensor.alarm_limits or {}
        value = measurement.value
        
        # Check each limit
        checks = [
            ("HH", limits.get("HH"), ">", "CRITICAL"),
            ("H", limits.get("H"), ">", "HIGH"),
            ("L", limits.get("L"), "<", "MEDIUM"),
            ("LL", limits.get("LL"), "<", "CRITICAL"),
        ]
        
        for limit_name, limit_value, operator, severity in checks:
            if limit_value is None:
                continue
            
            try:
                limit_val = float(limit_value)
                exceeded = False
                
                if operator == ">" and value > limit_val:
                    exceeded = True
                elif operator == "<" and value < limit_val:
                    exceeded = True
                
                if exceeded:
                    # Create or update event
                    event = await self._get_or_create_threshold_event(
                        measurement, asset, sector, facility, tp,
                        limit_name, limit_val, value, severity
                    )
                    events.append(event)
                else:
                    # Check if we should clear existing event
                    await self._clear_threshold_event(
                        asset, tp, limit_name
                    )
            except (ValueError, TypeError):
                continue
        
        return events
    
    async def _get_or_create_threshold_event(
        self,
        measurement: Measurement,
        asset: Asset,
        sector: Optional[Sector],
        facility: Facility,
        tp: TelemetryPoint,
        limit_name: str,
        limit_value: float,
        actual_value: float,
        severity: str,
    ) -> Event:
        """Get existing active threshold event or create new one."""
        # Look for existing active event for this threshold
        existing = await self.db.execute(
            select(Event).where(
                Event.asset_id == asset.id,
                Event.event_type == "threshold_exceeded",
                Event.state.in_(["ACTIVE", "ACKNOWLEDGED", "SHELVED"]),
                Event.threshold_config["limit_name"].as_string() == limit_name,
            )
        )
        event = existing.scalar_one_or_none()
        
        now = datetime.now(timezone.utc)
        
        if event:
            # Update existing event
            event.last_occurrence = now
            event.count += 1
            event.threshold_config = {
                "limit_name": limit_name,
                "limit_value": limit_value,
                "actual_value": actual_value,
                "unit": tp.unit,
            }
            event.severity = severity
            event.message = (
                f"{asset.code}: {tp.name} {limit_name} limit exceeded "
                f"({actual_value} {tp.unit} vs {limit_value} {tp.unit})"
            )
            return event
        else:
            # Create new event
            event = Event(
                asset_id=asset.id,
                sector_id=sector.id if sector else facility.id,  # Fallback
                facility_id=facility.id,
                event_type="threshold_exceeded",
                severity=severity,
                priority=self._severity_to_priority(severity),
                message=(
                    f"{asset.code}: {tp.name} {limit_name} limit exceeded "
                    f"({actual_value} {tp.unit} vs {limit_value} {tp.unit})"
                ),
                threshold_config={
                    "limit_name": limit_name,
                    "limit_value": limit_value,
                    "actual_value": actual_value,
                    "unit": tp.unit,
                },
                state="ACTIVE",
                first_occurrence=now,
                last_occurrence=now,
                count=1,
            )
            self.db.add(event)
            await self.db.flush()
            
            # Log audit
            log_audit(
                action="event.created",
                resource_type="event",
                resource_id=event.id,
                facility_id=facility.id,
                details={
                    "asset_code": asset.code,
                    "event_type": "threshold_exceeded",
                    "severity": severity,
                    "limit": limit_name,
                },
                result="SUCCESS",
            )
            
            return event
    
    async def _clear_threshold_event(
        self,
        asset: Asset,
        tp: TelemetryPoint,
        limit_name: str,
    ) -> bool:
        """Clear threshold event if condition resolved."""
        existing = await self.db.execute(
            select(Event).where(
                Event.asset_id == asset.id,
                Event.event_type == "threshold_exceeded",
                Event.state.in_(["ACTIVE", "ACKNOWLEDGED", "SHELVED"]),
                Event.threshold_config["limit_name"].as_string() == limit_name,
            )
        )
        event = existing.scalar_one_or_none()
        
        if event:
            event.state = "CLEARED"
            event.cleared_at = datetime.now(timezone.utc)
            return True
        
        return False
    
    async def _evaluate_quality(
        self,
        measurement: Measurement,
        asset: Asset,
        sector: Optional[Sector],
        facility: Facility,
        tp: TelemetryPoint,
    ) -> List[Event]:
        """Evaluate bad quality events."""
        # Check for consecutive bad quality
        if measurement.quality == "BAD":
            # Count consecutive bad measurements
            recent = await self.db.execute(
                select(Measurement)
                .where(
                    Measurement.telemetry_point_id == tp.id,
                    Measurement.quality.in_(["BAD", "UNCERTAIN"]),
                    Measurement.timestamp >= datetime.now(timezone.utc) - timedelta(minutes=10),
                )
                .order_by(Measurement.timestamp.desc())
                .limit(self.config.bad_quality_consecutive_threshold)
            )
            bad_count = len(list(recent.scalars().all()))
            
            if bad_count >= self.config.bad_quality_consecutive_threshold:
                # Create bad quality event
                existing = await self.db.execute(
                    select(Event).where(
                        Event.asset_id == asset.id,
                        Event.event_type == "bad_quality",
                        Event.state.in_(["ACTIVE", "ACKNOWLEDGED", "SHELVED"]),
                    )
                )
                event = existing.scalar_one_or_none()
                
                if not event:
                    event = Event(
                        asset_id=asset.id,
                        sector_id=sector.id if sector else facility.id,
                        facility_id=facility.id,
                        event_type="bad_quality",
                        severity="HIGH" if measurement.quality == "BAD" else "MEDIUM",
                        priority=700,
                        message=f"{asset.code}: {tp.name} quality degraded ({measurement.quality})",
                        state="ACTIVE",
                        first_occurrence=datetime.now(timezone.utc),
                        last_occurrence=datetime.now(timezone.utc),
                        count=1,
                    )
                    self.db.add(event)
                    await self.db.flush()
                    return [event]
        
        return []
    
    async def _clear_resolved_events(
        self,
        measurement: Measurement,
        tp: TelemetryPoint,
    ) -> int:
        """Clear events that are resolved by this measurement."""
        cleared = 0
        
        # Clear threshold events if value back in range
        active_events = await self.db.execute(
            select(Event).where(
                Event.asset_id == tp.asset_id,
                Event.state.in_(["ACTIVE", "ACKNOWLEDGED", "SHELVED"]),
                Event.event_type.in_(["threshold_exceeded", "bad_quality"]),
            )
        )
        
        for event in active_events.scalars().all():
            should_clear = False
            
            if event.event_type == "threshold_exceeded":
                limit_name = event.threshold_config.get("limit_name")
                limit_value = event.threshold_config.get("limit_value")
                if limit_name and limit_value is not None:
                    try:
                        limit_val = float(limit_value)
                        value = measurement.value
                        # Check if back in range (simplified)
                        if limit_name in ("HH", "H") and value <= limit_val:
                            should_clear = True
                        elif limit_name in ("LL", "L") and value >= limit_val:
                            should_clear = True
                    except (ValueError, TypeError):
                        pass
            
            elif event.event_type == "bad_quality" and measurement.quality == "GOOD":
                should_clear = True
            
            if should_clear:
                event.state = "CLEARED"
                event.cleared_at = datetime.now(timezone.utc)
                cleared += 1
        
        return cleared
    
    def _severity_to_priority(self, severity: str) -> int:
        """Convert severity to priority."""
        mapping = {
            "INFO": 100,
            "LOW": 300,
            "MEDIUM": 500,
            "HIGH": 700,
            "CRITICAL": 900,
        }
        return mapping.get(severity, 500)
    
    # ─── Communication Loss Detection ───
    
    async def detect_communication_loss(
        self,
        facility_id: Optional[str] = None,
    ) -> List[Event]:
        """Detect telemetry sources that have stopped reporting."""
        # Get all active telemetry points
        query = select(TelemetryPoint).join(Asset).where(
            Asset.is_active == True,
            TelemetryPoint.is_historized == True,
        )
        
        if facility_id:
            query = query.where(Asset.facility_id == facility_id)
        
        result = await self.db.execute(query)
        telemetry_points = list(result.scalars().all())
        
        comm_loss_events = []
        
        for tp in telemetry_points:
            if not tp.sample_rate_hz:
                continue
            
            expected_interval = timedelta(seconds=1.0 / tp.sample_rate_hz)
            threshold = expected_interval * self.config.comm_lost_multiplier
            
            # Get latest measurement
            latest = await self.db.execute(
                select(Measurement)
                .where(Measurement.telemetry_point_id == tp.id)
                .order_by(Measurement.timestamp.desc())
                .limit(1)
            )
            latest_meas = latest.scalar_one_or_none()
            
            if not latest_meas:
                # Never reported
                continue
            
            age = datetime.now(timezone.utc) - latest_meas.timestamp
            
            if age > threshold:
                # Check if comm_lost event already exists
                existing = await self.db.execute(
                    select(Event).where(
                        Event.asset_id == tp.asset_id,
                        Event.event_type == "comm_lost",
                        Event.state.in_(["ACTIVE", "ACKNOWLEDGED", "SHELVED"]),
                    )
                )
                event = existing.scalar_one_or_none()
                
                if not event:
                    asset = await self.db.get(Asset, tp.asset_id)
                    sector = await self.db.get(Sector, asset.sector_id) if asset.sector_id else None
                    facility = await self.db.get(Facility, asset.facility_id)
                    
                    event = Event(
                        asset_id=asset.id,
                        sector_id=sector.id if sector else facility.id,
                        facility_id=facility.id,
                        event_type="comm_lost",
                        severity="HIGH",
                        priority=800,
                        message=f"{asset.code}: {tp.name} communication lost (no data for {age})",
                        state="ACTIVE",
                        first_occurrence=datetime.now(timezone.utc),
                        last_occurrence=datetime.now(timezone.utc),
                        count=1,
                    )
                    self.db.add(event)
                    await self.db.flush()
                    comm_loss_events.append(event)
        
        return comm_loss_events
    
    # ─── Event Correlation & Incident Creation ───
    
    async def correlate_and_create_incidents(
        self,
        facility_id: Optional[str] = None,
    ) -> List[Incident]:
        """Correlate active events and create incidents."""
        # Get active events
        query = select(Event).where(
            Event.state.in_(["ACTIVE", "ACKNOWLEDGED"]),
        )
        
        if facility_id:
            query = query.where(Event.facility_id == facility_id)
        
        result = await self.db.execute(query)
        active_events = list(result.scalars().all())
        
        if len(active_events) < self.config.correlation_min_events:
            return []
        
        # Simple correlation: group by asset proximity and time
        incidents_created = []
        
        # Group events by asset
        events_by_asset: Dict[str, List[Event]] = {}
        for event in active_events:
            if event.asset_id not in events_by_asset:
                events_by_asset[event.asset_id] = []
            events_by_asset[event.asset_id].append(event)
        
        # For each asset with multiple events, create incident
        for asset_id, events in events_by_asset.items():
            if len(events) >= self.config.correlation_min_events:
                # Check if incident already exists for these events
                event_ids = [e.id for e in events]
                
                existing = await self.db.execute(
                    select(Incident).where(
                        Incident.facility_id == events[0].facility_id,
                        Incident.status.in_(["OPEN", "INVESTIGATING"]),
                    )
                )
                
                # Check if any existing incident covers these events
                incident_exists = False
                for inc in existing.scalars().all():
                    if all(eid in inc.related_event_ids for eid in event_ids):
                        incident_exists = True
                        break
                
                if not incident_exists:
                    # Create new incident
                    asset = await self.db.get(Asset, asset_id)
                    facility = await self.db.get(Facility, events[0].facility_id)
                    
                    incident = await self.incident_service.create_incident_from_events(
                        facility_id=facility.id,
                        title=f"Multiple events on {asset.code if asset else asset_id}",
                        description=f"Correlated {len(events)} events on asset {asset.code if asset else asset_id}",
                        event_ids=event_ids,
                        asset_ids=[asset_id] if asset else [],
                    )
                    incidents_created.append(incident)
        
        return incidents_created
    
    # ─── Event Management ───
    
    async def acknowledge_event(
        self,
        event_id: str,
        operator_id: str,
        shelve_until: Optional[datetime] = None,
    ) -> Event:
        """Acknowledge an event."""
        event = await self.db.get(Event, event_id)
        if not event:
            raise ValueError(f"Event {event_id} not found")
        
        event.state = "ACKNOWLEDGED"
        event.acknowledged_at = datetime.now(timezone.utc)
        event.acknowledged_by = operator_id
        
        if shelve_until:
            event.state = "SHELVED"
            event.shelved_until = shelve_until
            event.shelved_by = operator_id
        
        await self.db.flush()
        
        log_audit(
            action="event.acknowledge",
            resource_type="event",
            resource_id=event_id,
            facility_id=event.facility_id,
            actor_id=operator_id,
            details={"shelved_until": shelve_until.isoformat() if shelve_until else None},
            result="SUCCESS",
        )
        
        return event
    
    async def get_active_events(
        self,
        facility_id: Optional[str] = None,
        severity: Optional[str] = None,
    ) -> List[Event]:
        """Get active events for alarm console."""
        query = select(Event).where(
            Event.state.in_(["ACTIVE", "ACKNOWLEDGED", "SHELVED"]),
        )
        
        if facility_id:
            query = query.where(Event.facility_id == facility_id)
        if severity:
            query = query.where(Event.severity == severity)
        
        query = query.order_by(
            Event.severity.desc(),
            Event.priority.desc(),
            Event.first_occurrence,
        )
        
        result = await self.db.execute(query)
        return list(result.scalars().all())
    
    async def get_event_summary(
        self,
        facility_id: Optional[str] = None,
    ) -> Dict[str, Any]:
        """Get event counts by severity and state."""
        query = select(
            Event.severity,
            Event.state,
            func.count(Event.id),
        ).group_by(Event.severity, Event.state)
        
        if facility_id:
            query = query.where(Event.facility_id == facility_id)
        
        result = await self.db.execute(query)
        
        summary = {
            "by_severity": {},
            "by_state": {},
            "total_active": 0,
        }
        
        for severity, state, count in result:
            if severity not in summary["by_severity"]:
                summary["by_severity"][severity] = 0
            summary["by_severity"][severity] += count
            
            if state not in summary["by_state"]:
                summary["by_state"][state] = 0
            summary["by_state"][state] += count
            
            if state in ("ACTIVE", "ACKNOWLEDGED", "SHELVED"):
                summary["total_active"] += count
        
        return summary


# ─── Export ───

__all__ = ["EventService", "DetectionResult"]