"""MexiFLOW Industrial — Incident Service

Incident lifecycle management and AI analysis coordination.
"""

from __future__ import annotations

from typing import List, Dict, Any, Optional
from datetime import datetime, timezone
from sqlalchemy.ext.asyncio import AsyncSession
from sqlalchemy import select

from mexiflow_industrial.domain.models import (
    Incident, Event, Asset, Facility, AnalysisRequest, OperatorDecision
)
from mexiflow_industrial.core.logging import get_structured_logger, log_audit
from mexiflow_industrial.ai.orchestrator import AIOrchestrator


logger = get_structured_logger("services.incidents")


class IncidentService:
    """Service for incident lifecycle management."""
    
    def __init__(self, db: AsyncSession):
        self.db = db
        self._ai_orchestrator: Optional[AIOrchestrator] = None
    
    @property
    def ai_orchestrator(self) -> AIOrchestrator:
        """Lazy-load AI orchestrator."""
        if self._ai_orchestrator is None:
            self._ai_orchestrator = AIOrchestrator(self.db)
        return self._ai_orchestrator
    
    async def create_incident_from_events(
        self,
        facility_id: str,
        title: str,
        description: str,
        event_ids: List[str],
        asset_ids: Optional[List[str]] = None,
        severity: str = "MODERATE",
        category: str = "equipment_failure",
    ) -> Incident:
        """Create incident from correlated events."""
        # Verify facility
        facility = await self.db.get(Facility, facility_id)
        if not facility:
            raise ValueError(f"Facility {facility_id} not found")
        
        # Verify events exist
        events = []
        for eid in event_ids:
            event = await self.db.get(Event, eid)
            if not event:
                raise ValueError(f"Event {eid} not found")
            events.append(event)
        
        # Verify assets
        assets = []
        if asset_ids:
            for aid in asset_ids:
                asset = await self.db.get(Asset, aid)
                if not asset:
                    raise ValueError(f"Asset {aid} not found")
                assets.append(asset)
        
        # Determine detected_at from earliest event
        detected_at = min(e.first_occurrence for e in events)
        
        incident = Incident(
            facility_id=facility_id,
            title=title,
            description=description,
            severity=severity,
            status="OPEN",
            category=category,
            related_event_ids=event_ids,
            related_asset_ids=asset_ids or [],
            detected_at=detected_at,
        )
        
        self.db.add(incident)
        await self.db.flush()
        
        # Link events
        for event in events:
            # The relationship is via incident_events association table
            # We store event IDs in the incident record
            pass
        
        log_audit(
            action="incident.created",
            resource_type="incident",
            resource_id=incident.id,
            facility_id=facility_id,
            details={
                "title": title,
                "severity": severity,
                "category": category,
                "event_count": len(event_ids),
                "asset_count": len(asset_ids or []),
            },
            result="SUCCESS",
        )
        
        # Trigger AI analysis
        await self._trigger_ai_analysis(incident)
        
        return incident
    
    async def _trigger_ai_analysis(self, incident: Incident) -> None:
        """Trigger AI analysis for new incident."""
        # Determine which specialist roles to invoke
        # Based on incident category and severity
        roles = ["INDUSTRIAL_ANALYST", "EQUIPMENT_SPECIALIST"]
        
        if incident.category == "safety_event":
            roles.append("SAFETY_ANALYST")
        elif incident.category == "maintenance":
            roles.append("MAINTENANCE_SPECIALIST")
        elif incident.category == "process_upset":
            roles.append("PROCESS_ANALYST")
        
        if incident.severity in ("MAJOR", "CRITICAL"):
            roles.append("OPERATIONS_COORDINATOR")
            roles.append("RELIABILITY_ANALYST")
        
        # Create analysis request
        request = AnalysisRequest(
            trigger_type="incident_created",
            trigger_ref_id=incident.id,
            assigned_roles=roles,
            context={
                "incident_id": incident.id,
                "incident_title": incident.title,
                "incident_description": incident.description,
                "severity": incident.severity,
                "category": incident.category,
                "facility_id": incident.facility_id,
                "related_assets": incident.related_asset_ids,
                "related_events": incident.related_event_ids,
            },
            evidence_refs=incident.related_event_ids + incident.related_asset_ids,
            priority="HIGH" if incident.severity in ("MAJOR", "CRITICAL") else "NORMAL",
            timeout_seconds=180,
        )
        
        self.db.add(request)
        await self.db.flush()
        
        # Process asynchronously (in production, this would be a background task)
        # For now, process synchronously
        try:
            await self.ai_orchestrator.process_analysis_request(request.id)
        except Exception as e:
            logger.error("AI analysis failed for incident", incident_id=incident.id, error=str(e))
    
    async def update_incident_status(
        self,
        incident_id: str,
        new_status: str,
        operator_id: str,
        notes: Optional[str] = None,
    ) -> Incident:
        """Update incident status with lifecycle validation."""
        incident = await self.db.get(Incident, incident_id)
        if not incident:
            raise ValueError(f"Incident {incident_id} not found")
        
        # Validate transition
        valid_transitions = {
            "OPEN": ["INVESTIGATING", "CLOSED"],
            "INVESTIGATING": ["CONTAINED", "OPEN", "CLOSED"],
            "CONTAINED": ["RESOLVED", "INVESTIGATING", "CLOSED"],
            "RESOLVED": ["CLOSED", "CONTAINED"],
            "CLOSED": ["OPEN"],  # Reopen
        }
        
        if new_status not in valid_transitions.get(incident.status, []):
            raise ValueError(
                f"Invalid status transition from '{incident.status}' to '{new_status}'"
            )
        
        now = datetime.now(timezone.utc)
        incident.status = new_status
        
        if new_status == "INVESTIGATING" and incident.acknowledged_at is None:
            incident.acknowledged_at = now
            incident.acknowledged_by = operator_id
        elif new_status == "CONTAINED" and incident.contained_at is None:
            incident.contained_at = now
        elif new_status == "RESOLVED" and incident.resolved_at is None:
            incident.resolved_at = now
        elif new_status == "CLOSED" and incident.closed_at is None:
            incident.closed_at = now
            incident.closed_by = operator_id
        
        await self.db.flush()
        
        log_audit(
            action="incident.status_change",
            resource_type="incident",
            resource_id=incident_id,
            facility_id=incident.facility_id,
            actor_id=operator_id,
            details={
                "previous_status": incident.status,
                "new_status": new_status,
                "notes": notes,
            },
            result="SUCCESS",
        )
        
        return incident
    
    async def add_investigation_note(
        self,
        incident_id: str,
        operator_id: str,
        note: str,
        note_type: str = "investigation",
    ) -> Incident:
        """Add investigation note to incident."""
        incident = await self.db.get(Incident, incident_id)
        if not incident:
            raise ValueError(f"Incident {incident_id} not found")
        
        # Store notes in metadata
        notes = incident.metadata.get("investigation_notes", [])
        notes.append({
            "timestamp": datetime.now(timezone.utc).isoformat(),
            "operator_id": operator_id,
            "type": note_type,
            "content": note,
        })
        incident.metadata["investigation_notes"] = notes
        incident.updated_at = datetime.now(timezone.utc)
        
        await self.db.flush()
        
        log_audit(
            action="incident.note_added",
            resource_type="incident",
            resource_id=incident_id,
            facility_id=incident.facility_id,
            actor_id=operator_id,
            details={"note_type": note_type},
            result="SUCCESS",
        )
        
        return incident
    
    async def record_root_cause(
        self,
        incident_id: str,
        operator_id: str,
        root_cause: str,
        corrective_action: Optional[str] = None,
        preventive_action: Optional[str] = None,
    ) -> Incident:
        """Record root cause analysis results."""
        incident = await self.db.get(Incident, incident_id)
        if not incident:
            raise ValueError(f"Incident {incident_id} not found")
        
        incident.root_cause = root_cause
        if corrective_action:
            incident.corrective_action = corrective_action
        if preventive_action:
            incident.preventive_action = preventive_action
        incident.updated_at = datetime.now(timezone.utc)
        
        await self.db.flush()
        
        log_audit(
            action="incident.root_cause_recorded",
            resource_type="incident",
            resource_id=incident_id,
            facility_id=incident.facility_id,
            actor_id=operator_id,
            result="SUCCESS",
        )
        
        return incident
    
    async def link_event(
        self,
        incident_id: str,
        event_id: str,
    ) -> Incident:
        """Link an event to an incident."""
        incident = await self.db.get(Incident, incident_id)
        event = await self.db.get(Event, event_id)
        
        if not incident or not event:
            raise ValueError("Incident or event not found")
        
        if event_id not in incident.related_event_ids:
            incident.related_event_ids.append(event_id)
            incident.updated_at = datetime.now(timezone.utc)
            await self.db.flush()
        
        return incident
    
    async def unlink_event(
        self,
        incident_id: str,
        event_id: str,
    ) -> Incident:
        """Unlink an event from an incident."""
        incident = await self.db.get(Incident, incident_id)
        if not incident:
            raise ValueError(f"Incident {incident_id} not found")
        
        if event_id in incident.related_event_ids:
            incident.related_event_ids.remove(event_id)
            incident.updated_at = datetime.now(timezone.utc)
            await self.db.flush()
        
        return incident
    
    async def get_incident_with_details(self, incident_id: str) -> Optional[Dict[str, Any]]:
        """Get incident with full details including events, assets, decisions."""
        incident = await self.db.get(Incident, incident_id)
        if not incident:
            return None
        
        # Get related events
        events = []
        for eid in incident.related_event_ids:
            event = await self.db.get(Event, eid)
            if event:
                events.append({
                    "id": event.id,
                    "event_type": event.event_type,
                    "severity": event.severity,
                    "message": event.message,
                    "state": event.state,
                    "first_occurrence": event.first_occurrence.isoformat(),
                    "asset_code": event.asset.code if event.asset else "N/A",
                })
        
        # Get related assets
        assets = []
        for aid in incident.related_asset_ids:
            asset = await self.db.get(Asset, aid)
            if asset:
                assets.append({
                    "id": asset.id,
                    "code": asset.code,
                    "name": asset.name,
                    "asset_type": asset.asset_type,
                    "status": asset.status,
                })
        
        # Get AI analysis requests
        analysis_requests = await self.db.execute(
            select(AnalysisRequest).where(AnalysisRequest.trigger_ref_id == incident_id)
        )
        requests = list(analysis_requests.scalars().all())
        
        ai_analyses = []
        for req in requests:
            responses = await self.db.execute(
                select(AIResponse).where(AIResponse.request_id == req.id)
            )
            ai_analyses.append({
                "request_id": req.id,
                "status": req.status,
                "trigger_type": req.trigger_type,
                "assigned_roles": req.assigned_roles,
                "responses": [
                    {
                        "role_id": r.role_id,
                        "confidence": r.confidence,
                        "recommendations": r.recommendations,
                        "uncertainty_notes": r.uncertainty_notes,
                    }
                    for r in responses.scalars().all()
                ],
            })
        
        # Get operator decisions
        decisions = await self.db.execute(
            select(OperatorDecision).where(OperatorDecision.incident_id == incident_id)
        )
        operator_decisions = [
            {
                "id": d.id,
                "decision": d.decision,
                "operator_id": d.operator_id,
                "rationale": d.rationale,
                "created_at": d.created_at.isoformat(),
            }
            for d in decisions.scalars().all()
        ]
        
        return {
            "incident": incident,
            "events": events,
            "assets": assets,
            "ai_analyses": ai_analyses,
            "decisions": operator_decisions,
        }
    
    async def get_open_incidents(
        self,
        facility_id: Optional[str] = None,
        limit: int = 50,
    ) -> List[Incident]:
        """Get open incidents for dashboard."""
        query = select(Incident).where(
            Incident.status.in_(["OPEN", "INVESTIGATING", "CONTAINED"]),
        )
        
        if facility_id:
            query = query.where(Incident.facility_id == facility_id)
        
        query = query.order_by(
            Incident.severity.desc(),
            Incident.detected_at,
        ).limit(limit)
        
        result = await self.db.execute(query)
        return list(result.scalars().all())
    
    async def get_incident_summary(
        self,
        facility_id: Optional[str] = None,
    ) -> Dict[str, Any]:
        """Get incident counts by status and severity."""
        query = select(
            Incident.status,
            Incident.severity,
            func.count(Incident.id),
        ).group_by(Incident.status, Incident.severity)
        
        if facility_id:
            query = query.where(Incident.facility_id == facility_id)
        
        result = await self.db.execute(query)
        
        summary = {
            "by_status": {},
            "by_severity": {},
            "total_open": 0,
        }
        
        for status, severity, count in result:
            if status not in summary["by_status"]:
                summary["by_status"][status] = 0
            summary["by_status"][status] += count
            
            if severity not in summary["by_severity"]:
                summary["by_severity"][severity] = 0
            summary["by_severity"][severity] += count
            
            if status in ("OPEN", "INVESTIGATING", "CONTAINED"):
                summary["total_open"] += count
        
        return summary


# ─── Export ───

__all__ = ["IncidentService"]