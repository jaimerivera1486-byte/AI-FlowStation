"""MexiFLOW Industrial — Industrial Memory Depot

Extends AI-FlowStation MemoryDepot with industrial-specific record types,
asset linking, verification status, and provenance chains.
"""

from __future__ import annotations

from dataclasses import dataclass, field, asdict
from datetime import datetime, timezone
from typing import Dict, List, Optional, Any
from enum import Enum
import json
import uuid
from pathlib import Path

from mexiflow_industrial.config import get_config
from mexiflow_industrial.core.logging import get_structured_logger


logger = get_structured_logger("memory.depot")


# ─── Industrial Record Kinds ───

class IndustrialRecordKind(str, Enum):
    """Extended record kinds for industrial knowledge."""
    # Base kinds (from AI-FlowStation)
    DECISION = "decision"
    KNOWLEDGE = "knowledge"
    REPORT = "report"
    STATE = "state"
    
    # Industrial extensions
    INCIDENT = "incident"
    MAINTENANCE = "maintenance"
    PROCEDURE = "procedure"
    LESSON_LEARNED = "lesson_learned"
    AI_ANALYSIS = "ai_analysis"
    OPERATOR_CORRECTION = "operator_correction"
    CALIBRATION = "calibration"
    INSPECTION = "inspection"
    VENDOR_BULLETIN = "vendor_bulletin"
    STANDARD_REFERENCE = "standard_reference"
    ROOT_CAUSE_ANALYSIS = "root_cause_analysis"


class VerificationStatus(str, Enum):
    """Verification status for industrial records."""
    UNVERIFIED = "unverified"
    VERIFIED = "verified"
    SUPERSEDED = "superseded"
    CONFLICTING = "conflicting"
    ARCHIVED = "archived"


class RecordSource(str, Enum):
    """Source classification for records."""
    OPERATOR = "operator"
    ENGINEER = "engineer"
    AI_SPECIALIST = "ai_specialist"
    AUTOMATED_SYSTEM = "automated_system"
    VENDOR_DOCUMENTATION = "vendor_documentation"
    STANDARD = "standard"
    REGULATORY = "regulatory"
    LESSONS_LEARNED_DB = "lessons_learned_db"
    INCIDENT_REPORT = "incident_report"
    MAINTENANCE_RECORD = "maintenance_record"
    CALIBRATION_CERTIFICATE = "calibration_certificate"


# ─── Industrial Record ───

@dataclass
class IndustrialRecord:
    """Extended memory record with industrial context."""
    
    # Core identity
    id: str
    kind: str  # IndustrialRecordKind
    title: str
    content: str
    source: str  # RecordSource
    
    # Timestamps
    created_at: str = field(default_factory=lambda: datetime.now(timezone.utc).isoformat())
    updated_at: str = field(default_factory=lambda: datetime.now(timezone.utc).isoformat())
    
    # Lifecycle
    is_stale: bool = False
    superseded_by: Optional[str] = None
    verification_status: str = VerificationStatus.UNVERIFIED.value
    verified_at: Optional[str] = None
    verified_by: Optional[str] = None
    
    # Industrial context
    asset_ids: List[str] = field(default_factory=list)  # Related asset ULIDs
    facility_ids: List[str] = field(default_factory=list)  # Related facility ULIDs
    incident_ids: List[str] = field(default_factory=list)  # Related incident ULIDs
    time_range_start: Optional[str] = None  # ISO datetime
    time_range_end: Optional[str] = None
    
    # Provenance
    provenance_chain: List[str] = field(default_factory=list)  # Chain of record IDs
    derived_from: Optional[str] = None  # Parent record ID
    confidence: float = 1.0  # 0.0-1.0 for AI-generated
    
    # Classification
    tags: List[str] = field(default_factory=list)
    classification: str = "internal"  # internal, restricted, public
    
    # Metadata
    metadata: Dict[str, Any] = field(default_factory=dict)
    
    def to_dict(self) -> dict:
        return asdict(self)
    
    @classmethod
    def from_dict(cls, data: dict) -> "IndustrialRecord":
        return cls(**data)
    
    def add_provenance(self, parent_id: str) -> None:
        """Add parent to provenance chain."""
        if parent_id not in self.provenance_chain:
            self.provenance_chain.append(parent_id)
            self.derived_from = parent_id
            self.updated_at = datetime.now(timezone.utc).isoformat()
    
    def supersede(self, new_record_id: str) -> None:
        """Mark this record as superseded."""
        self.is_stale = True
        self.superseded_by = new_record_id
        self.updated_at = datetime.now(timezone.utc).isoformat()
        self.verification_status = VerificationStatus.SUPERSEDED.value
    
    def verify(self, operator_id: str) -> None:
        """Mark as verified by operator."""
        self.verification_status = VerificationStatus.VERIFIED.value
        self.verified_at = datetime.now(timezone.utc).isoformat()
        self.verified_by = operator_id
        self.updated_at = datetime.now(timezone.utc).isoformat()
    
    def mark_conflicting(self) -> None:
        """Mark as having conflicting information."""
        self.verification_status = VerificationStatus.CONFLICTING.value
        self.updated_at = datetime.now(timezone.utc).isoformat()


# ─── Industrial Memory Depot ───

class IndustrialMemoryDepot:
    """Persistent, append-oriented industrial memory store."""
    
    def __init__(self, storage_path: Path):
        self._storage_path = storage_path
        self._records: Dict[str, IndustrialRecord] = {}
        self._load()
    
    # ─── Writing ───
    
    def record(
        self,
        kind: str,
        title: str,
        content: str,
        source: str,
        record_id: Optional[str] = None,
        asset_ids: Optional[List[str]] = None,
        facility_ids: Optional[List[str]] = None,
        incident_ids: Optional[List[str]] = None,
        time_range_start: Optional[str] = None,
        time_range_end: Optional[str] = None,
        tags: Optional[List[str]] = None,
        provenance_chain: Optional[List[str]] = None,
        derived_from: Optional[str] = None,
        confidence: float = 1.0,
        classification: str = "internal",
        metadata: Optional[Dict[str, Any]] = None,
        verification_status: str = VerificationStatus.UNVERIFIED.value,
    ) -> IndustrialRecord:
        """Append a new industrial record."""
        rid = record_id or f"IM{str(uuid.uuid4().int)[:10]}"
        if rid in self._records:
            raise ValueError(f"Record {rid} already exists; use supersede() to replace")
        
        record = IndustrialRecord(
            id=rid,
            kind=kind,
            title=title,
            content=content,
            source=source,
            asset_ids=list(asset_ids or []),
            facility_ids=list(facility_ids or []),
            incident_ids=list(incident_ids or []),
            time_range_start=time_range_start,
            time_range_end=time_range_end,
            tags=list(tags or []),
            provenance_chain=list(provenance_chain or []),
            derived_from=derived_from,
            confidence=confidence,
            classification=classification,
            metadata=metadata or {},
            verification_status=verification_status,
        )
        
        self._records[rid] = record
        self._save()
        
        logger.info("Recorded industrial memory", id=rid, kind=kind, source=source)
        return record
    
    def supersede(self, old_id: str, new_record: IndustrialRecord) -> IndustrialRecord:
        """Mark an existing record as stale and add its replacement."""
        old = self._records.get(old_id)
        if old is None:
            raise KeyError(f"Record {old_id} not found")
        
        old.is_stale = True
        old.superseded_by = new_record.id
        old.updated_at = datetime.now(timezone.utc).isoformat()
        old.verification_status = VerificationStatus.SUPERSEDED.value
        
        # Link provenance
        new_record.add_provenance(old_id)
        
        self._records[new_record.id] = new_record
        self._save()
        return new_record
    
    def verify_record(self, record_id: str, operator_id: str) -> IndustrialRecord:
        """Mark a record as verified by an operator."""
        record = self._records.get(record_id)
        if record is None:
            raise KeyError(f"Record {record_id} not found")
        
        record.verify(operator_id)
        self._save()
        return record
    
    def add_correction(
        self,
        original_id: str,
        correction_content: str,
        operator_id: str,
        correction_title: Optional[str] = None,
    ) -> IndustrialRecord:
        """Add an operator correction to an AI analysis or automated record."""
        original = self._records.get(original_id)
        if original is None:
            raise KeyError(f"Original record {original_id} not found")
        
        # Create correction record
        correction = self.record(
            kind=IndustrialRecordKind.OPERATOR_CORRECTION.value,
            title=correction_title or f"Correction to: {original.title}",
            content=correction_content,
            source=RecordSource.OPERATOR.value,
            asset_ids=original.asset_ids,
            facility_ids=original.facility_ids,
            incident_ids=original.incident_ids,
            derived_from=original_id,
            provenance_chain=[original_id] + original.provenance_chain,
            confidence=1.0,  # Operator corrections are high confidence
            verification_status=VerificationStatus.VERIFIED.value,
            verified_by=operator_id,
            verified_at=datetime.now(timezone.utc).isoformat(),
            metadata={"corrects_record": original_id},
        )
        
        # Mark original as having correction
        original.metadata["has_correction"] = True
        original.metadata["correction_id"] = correction.id
        original.updated_at = datetime.now(timezone.utc).isoformat()
        
        self._save()
        return correction
    
    def link_incident(self, record_id: str, incident_id: str) -> IndustrialRecord:
        """Link a record to an incident."""
        record = self._records.get(record_id)
        if record is None:
            raise KeyError(f"Record {record_id} not found")
        
        if incident_id not in record.incident_ids:
            record.incident_ids.append(incident_id)
            record.updated_at = datetime.now(timezone.utc).isoformat()
            self._save()
        
        return record
    
    # ─── Reading ───
    
    def get(self, record_id: str) -> Optional[IndustrialRecord]:
        return self._records.get(record_id)
    
    def list_current(
        self,
        kind: Optional[str] = None,
        asset_id: Optional[str] = None,
        facility_id: Optional[str] = None,
        incident_id: Optional[str] = None,
        verification_status: Optional[str] = None,
        source: Optional[str] = None,
    ) -> List[IndustrialRecord]:
        """Return non-stale records with optional filters."""
        results = [r for r in self._records.values() if not r.is_stale]
        
        if kind:
            results = [r for r in results if r.kind == kind]
        if asset_id:
            results = [r for r in results if asset_id in r.asset_ids]
        if facility_id:
            results = [r for r in results if facility_id in r.facility_ids]
        if incident_id:
            results = [r for r in results if incident_id in r.incident_ids]
        if verification_status:
            results = [r for r in results if r.verification_status == verification_status]
        if source:
            results = [r for r in results if r.source == source]
        
        return results
    
    def list_all(
        self,
        kind: Optional[str] = None,
        include_stale: bool = False,
    ) -> List[IndustrialRecord]:
        """Return all records including stale, optionally filtered."""
        results = list(self._records.values())
        if not include_stale:
            results = [r for r in results if not r.is_stale]
        if kind:
            results = [r for r in results if r.kind == kind]
        return results
    
    def search(self, query: str) -> List[IndustrialRecord]:
        """Case-insensitive substring search on title and content."""
        q = query.lower()
        return [
            r for r in self._records.values()
            if q in r.title.lower() or q in r.content.lower()
        ]
    
    def get_by_provenance(self, ancestor_id: str) -> List[IndustrialRecord]:
        """Get all records derived from an ancestor."""
        return [
            r for r in self._records.values()
            if ancestor_id in r.provenance_chain
        ]
    
    def get_verification_queue(
        self,
        kinds: Optional[List[str]] = None,
    ) -> List[IndustrialRecord]:
        """Get records awaiting verification."""
        target_kinds = kinds or [
            IndustrialRecordKind.AI_ANALYSIS.value,
            IndustrialRecordKind.AUTOMATED_SYSTEM.value,
        ]
        return [
            r for r in self._records.values()
            if not r.is_stale
            and r.kind in target_kinds
            and r.verification_status == VerificationStatus.UNVERIFIED.value
        ]
    
    # ─── Summary ───
    
    def summary(self) -> dict:
        current = sum(1 for r in self._records.values() if not r.is_stale)
        stale = sum(1 for r in self._records.values() if r.is_stale)
        
        kinds: Dict[str, int] = {}
        verification: Dict[str, int] = {}
        sources: Dict[str, int] = {}
        
        for r in self._records.values():
            kinds[r.kind] = kinds.get(r.kind, 0) + 1
            verification[r.verification_status] = verification.get(r.verification_status, 0) + 1
            sources[r.source] = sources.get(r.source, 0) + 1
        
        return {
            "total": len(self._records),
            "current": current,
            "stale": stale,
            "by_kind": kinds,
            "by_verification": verification,
            "by_source": sources,
        }
    
    # ─── Persistence ───
    
    def _save(self) -> None:
        self._storage_path.parent.mkdir(parents=True, exist_ok=True)
        data = {rid: r.to_dict() for rid, r in self._records.items()}
        self._storage_path.write_text(json.dumps(data, indent=2), encoding="utf-8")
    
    def _load(self) -> None:
        if not self._storage_path.exists():
            return
        text = self._storage_path.read_text(encoding="utf-8").strip()
        if not text:
            return
        data = json.loads(text)
        self._records = {rid: IndustrialRecord.from_dict(d) for rid, d in data.items()}


# ─── Factory ───

def create_industrial_memory_depot() -> IndustrialMemoryDepot:
    """Create memory depot from config."""
    config = get_config()
    storage_path = config.data_dir / "industrial_memory.json"
    return IndustrialMemoryDepot(storage_path)


# ─── Export ───

__all__ = [
    "IndustrialRecord",
    "IndustrialMemoryDepot",
    "IndustrialRecordKind",
    "VerificationStatus",
    "RecordSource",
    "create_industrial_memory_depot",
]