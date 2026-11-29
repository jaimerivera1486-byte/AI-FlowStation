"""MexiFLOW Industrial — Telemetry Service

Telemetry ingestion, validation, normalization, and persistence.
"""

from __future__ import annotations

from typing import List, Dict, Any, Optional
from datetime import datetime, timezone, timedelta
from dataclasses import dataclass
from sqlalchemy.ext.asyncio import AsyncSession
from sqlalchemy import select, and_, func
from sqlalchemy.orm import selectinload

from mexiflow_industrial.domain.models import (
    Measurement, TelemetryPoint, Asset, Sensor, CommEndpoint
)
from mexiflow_industrial.core.logging import get_structured_logger, log_audit
from mexiflow_industrial.config import get_config
from mexiflow_industrial.services.events import EventService


logger = get_structured_logger("services.telemetry")


@dataclass
class IngestionResult:
    """Result of telemetry ingestion."""
    accepted: int
    rejected: int
    errors: List[Dict[str, Any]]
    measurements: List[Measurement]


class TelemetryService:
    """Service for telemetry ingestion and processing."""
    
    def __init__(self, db: AsyncSession):
        self.db = db
        self.config = get_config().telemetry
        self._event_service: Optional[EventService] = None
    
    @property
    def event_service(self) -> EventService:
        """Lazy-load event service."""
        if self._event_service is None:
            self._event_service = EventService(self.db)
        return self._event_service
    
    async def ingest_measurements(
        self,
        measurements: List[Dict[str, Any]],
        source_id: str,
        operator_id: Optional[str] = None,
    ) -> IngestionResult:
        """
        Ingest multiple measurements with validation.
        
        Args:
            measurements: List of measurement dicts with keys:
                - telemetry_point_id (str)
                - value (float)
                - quality (str): GOOD, UNCERTAIN, BAD, SUBSTITUTED
                - quality_substatus (str, optional)
                - timestamp (str, ISO 8601)
                - metadata (dict, optional)
            source_id: CommEndpoint asset_id
            operator_id: Optional operator ID for audit
        
        Returns:
            IngestionResult with counts and created measurements
        """
        # Validate source
        result = await self.db.execute(select(Asset).where(Asset.id == source_id))
        source = result.scalar_one_or_none()
        if not source or source.asset_type != "comm_endpoint":
            raise ValueError(f"Invalid source: {source_id} is not a comm_endpoint")
        
        accepted = 0
        rejected = 0
        errors = []
        created_measurements = []
        
        now = datetime.now(timezone.utc)
        
        for i, m in enumerate(measurements):
            try:
                # Validate telemetry point
                tp_id = m.get("telemetry_point_id")
                if not tp_id:
                    raise ValueError("Missing telemetry_point_id")
                
                result = await self.db.execute(
                    select(TelemetryPoint)
                    .options(
                        selectinload(TelemetryPoint.asset).selectinload(Asset.sensor)
                    )
                    .where(TelemetryPoint.id == tp_id)
                )
                tp = result.scalar_one_or_none()
                if not tp:
                    raise ValueError(f"Telemetry point {tp_id} not found")
                
                # Parse timestamp
                ts_str = m.get("timestamp")
                if not ts_str:
                    raise ValueError("Missing timestamp")
                
                try:
                    ts = datetime.fromisoformat(ts_str.replace("Z", "+00:00"))
                except ValueError:
                    raise ValueError(f"Invalid timestamp format: {ts_str}")
                
                # Clock skew check
                if ts > now + timedelta(seconds=self.config.clock_skew_tolerance_seconds):
                    raise ValueError(f"Timestamp too far in future: {ts}")
                
                # Stale data check
                if ts < now - timedelta(days=self.config.stale_data_threshold_days):
                    raise ValueError(f"Timestamp too old (stale): {ts}")
                
                # Value validation
                value = m.get("value")
                if value is None:
                    raise ValueError("Missing value")
                
                if not isinstance(value, (int, float)):
                    raise ValueError(f"Value must be numeric: {value}")
                
                # Range sanity check (if sensor has range)
                if tp.asset and tp.asset.sensor:
                    sensor = tp.asset.sensor
                    if sensor.range_min is not None and sensor.range_max is not None:
                        margin = (sensor.range_max - sensor.range_min) * 0.5
                        if value < (sensor.range_min - margin) or value > (sensor.range_max + margin):
                            if self.config.validation_strict:
                                raise ValueError(
                                    f"Value {value} outside expected range "
                                    f"[{sensor.range_min}, {sensor.range_max}]"
                                )
                
                # Quality validation
                quality = m.get("quality", "GOOD")
                if quality not in ("GOOD", "UNCERTAIN", "BAD", "SUBSTITUTED"):
                    raise ValueError(f"Invalid quality: {quality}")
                
                # Duplicate detection
                if self.config.duplicate_window_ms > 0:
                    window_start = ts - timedelta(milliseconds=self.config.duplicate_window_ms)
                    window_end = ts + timedelta(milliseconds=self.config.duplicate_window_ms)
                    
                    dup_check = await self.db.execute(
                        select(Measurement).where(
                            Measurement.telemetry_point_id == tp_id,
                            Measurement.timestamp >= window_start,
                            Measurement.timestamp <= window_end,
                            Measurement.value == value,
                        )
                    )
                    if dup_check.scalar_one_or_none():
                        logger.debug("Duplicate measurement rejected", 
                                   telemetry_point_id=tp_id, timestamp=ts_str, value=value)
                        rejected += 1
                        continue
                
                # Create measurement
                measurement = Measurement(
                    telemetry_point_id=tp_id,
                    asset_id=tp.asset_id,
                    value=float(value),
                    quality=quality,
                    quality_substatus=m.get("quality_substatus"),
                    timestamp=ts,
                    source_id=source_id,
                    metadata=m.get("metadata", {}),
                )
                
                self.db.add(measurement)
                await self.db.flush()
                
                # Trigger event detection
                await self.event_service.evaluate_measurement(measurement)
                
                created_measurements.append(measurement)
                accepted += 1
                
            except Exception as e:
                rejected += 1
                errors.append({"index": i, "error": str(e)})
                logger.warning("Measurement rejected", index=i, error=str(e))
        
        await self.db.flush()
        
        logger.info("Telemetry ingestion complete", 
                   accepted=accepted, rejected=rejected, source=source_id)
        
        # Audit log
        log_audit(
            action="telemetry.ingest",
            resource_type="measurement",
            facility_id=None,  # Could be derived from asset
            actor_id=operator_id,
            details={
                "source_id": source_id,
                "accepted": accepted,
                "rejected": rejected,
                "error_count": len(errors),
            },
            result="SUCCESS" if accepted > 0 else "PARTIAL",
        )
        
        return IngestionResult(
            accepted=accepted,
            rejected=rejected,
            errors=errors,
            measurements=created_measurements,
        )
    
    async def get_latest_measurements(
        self,
        telemetry_point_ids: List[str],
    ) -> Dict[str, Optional[Measurement]]:
        """Get latest measurement for each telemetry point."""
        results = {}
        
        for tp_id in telemetry_point_ids:
            result = await self.db.execute(
                select(Measurement)
                .where(Measurement.telemetry_point_id == tp_id)
                .order_by(Measurement.timestamp.desc())
                .limit(1)
            )
            results[tp_id] = result.scalar_one_or_none()
        
        return results
    
    async def get_measurement_statistics(
        self,
        telemetry_point_id: str,
        start_time: datetime,
        end_time: datetime,
    ) -> Dict[str, Any]:
        """Get statistical summary of measurements in time range."""
        result = await self.db.execute(
            select(
                func.count(Measurement.id),
                func.avg(Measurement.value),
                func.min(Measurement.value),
                func.max(Measurement.value),
                func.stddev(Measurement.value),
            ).where(
                Measurement.telemetry_point_id == telemetry_point_id,
                Measurement.timestamp >= start_time,
                Measurement.timestamp <= end_time,
                Measurement.quality == "GOOD",
            )
        )
        
        row = result.first()
        if not row or row[0] == 0:
            return {"count": 0}
        
        return {
            "count": row[0],
            "mean": float(row[1]) if row[1] else None,
            "min": float(row[2]) if row[2] else None,
            "max": float(row[3]) if row[3] else None,
            "stddev": float(row[4]) if row[4] else None,
        }
    
    async def get_measurement_history(
        self,
        telemetry_point_id: str,
        start_time: datetime,
        end_time: datetime,
        limit: int = 1000,
        quality_filter: Optional[str] = None,
    ) -> List[Measurement]:
        """Get measurement history for a telemetry point."""
        query = select(Measurement).where(
            Measurement.telemetry_point_id == telemetry_point_id,
            Measurement.timestamp >= start_time,
            Measurement.timestamp <= end_time,
        )
        
        if quality_filter:
            query = query.where(Measurement.quality == quality_filter)
        
        query = query.order_by(Measurement.timestamp.desc()).limit(limit)
        
        result = await self.db.execute(query)
        return list(result.scalars().all())
    
    async def detect_stale_telemetry(
        self,
        facility_id: Optional[str] = None,
        threshold_multiplier: float = 2.0,
    ) -> List[TelemetryPoint]:
        """Detect telemetry points with stale data."""
        # Get telemetry points with their expected sample rates
        query = select(TelemetryPoint).join(Asset).where(Asset.is_active == True)
        
        if facility_id:
            query = query.where(Asset.facility_id == facility_id)
        
        result = await self.db.execute(query)
        telemetry_points = list(result.scalars().all())
        
        stale_points = []
        now = datetime.now(timezone.utc)
        
        for tp in telemetry_points:
            if tp.sample_rate_hz and tp.sample_rate_hz > 0:
                expected_interval = timedelta(seconds=1.0 / tp.sample_rate_hz)
                threshold = expected_interval * threshold_multiplier
                
                # Get latest measurement
                latest = await self.db.execute(
                    select(Measurement)
                    .where(Measurement.telemetry_point_id == tp.id)
                    .order_by(Measurement.timestamp.desc())
                    .limit(1)
                )
                latest_meas = latest.scalar_one_or_none()
                
                if latest_meas:
                    age = now - latest_meas.timestamp
                    if age > threshold:
                        stale_points.append(tp)
                else:
                    # No measurements ever
                    stale_points.append(tp)
        
        return stale_points


# ─── Export ───

__all__ = ["TelemetryService", "IngestionResult"]