"""Memory Depot — persistent decision and knowledge store for Division 5.

Records decisions, technical knowledge, mission reports, and project state
with provenance, timestamps, and current/stale separation. Never silently
overwrites historical decisions.
"""

from __future__ import annotations

from dataclasses import dataclass, field, asdict
from datetime import datetime, timezone
from typing import Dict, List, Optional
import json
import uuid
from pathlib import Path


# ---------------------------------------------------------------------------
# Model
# ---------------------------------------------------------------------------


@dataclass
class DepotRecord:
    """A single memory depot record."""

    id: str
    kind: str              # "decision" | "knowledge" | "report" | "state"
    title: str
    content: str
    source: str            # provenance: where this came from
    created_at: str = field(default_factory=lambda: _now())
    updated_at: str = field(default_factory=lambda: _now())
    is_stale: bool = False
    superseded_by: Optional[str] = None  # id of record that replaces this one
    tags: List[str] = field(default_factory=list)

    def to_dict(self) -> dict:
        return asdict(self)

    @classmethod
    def from_dict(cls, data: dict) -> "DepotRecord":
        return cls(**data)


def _now() -> str:
    return datetime.now(timezone.utc).isoformat()


# ---------------------------------------------------------------------------
# Depot
# ---------------------------------------------------------------------------


class MemoryDepot:
    """Persistent, append-oriented memory store with current/stale tracking."""

    def __init__(self, storage_path: Path) -> None:
        self._storage_path = storage_path
        self._records: Dict[str, DepotRecord] = {}
        self._load()

    # -- writing ------------------------------------------------------------

    def record(
        self,
        kind: str,
        title: str,
        content: str,
        source: str,
        record_id: Optional[str] = None,
        tags: Optional[List[str]] = None,
    ) -> DepotRecord:
        """Append a new record. Never overwrites an existing id."""
        rid = record_id or f"R{str(uuid.uuid4().int)[:8]}"
        if rid in self._records:
            raise ValueError(f"Record {rid} already exists; use supersede() to replace")
        record = DepotRecord(
            id=rid,
            kind=kind,
            title=title,
            content=content,
            source=source,
            tags=list(tags or []),
        )
        self._records[rid] = record
        self._save()
        return record

    def supersede(self, old_id: str, new_record: DepotRecord) -> DepotRecord:
        """Mark an existing record as stale and add its replacement."""
        old = self._records.get(old_id)
        if old is None:
            raise KeyError(f"Record {old_id} not found")
        old.is_stale = True
        old.superseded_by = new_record.id
        old.updated_at = _now()
        self._records[new_record.id] = new_record
        self._save()
        return new_record

    # -- reading ------------------------------------------------------------

    def get(self, record_id: str) -> Optional[DepotRecord]:
        return self._records.get(record_id)

    def list_current(self, kind: Optional[str] = None) -> List[DepotRecord]:
        """Return non-stale records, optionally filtered by kind."""
        results = [r for r in self._records.values() if not r.is_stale]
        if kind is not None:
            results = [r for r in results if r.kind == kind]
        return results

    def list_all(self, kind: Optional[str] = None) -> List[DepotRecord]:
        """Return all records including stale, optionally filtered by kind."""
        results = list(self._records.values())
        if kind is not None:
            results = [r for r in results if r.kind == kind]
        return results

    def search(self, query: str) -> List[DepotRecord]:
        """Case-insensitive substring search on title and content."""
        q = query.lower()
        return [
            r
            for r in self._records.values()
            if q in r.title.lower() or q in r.content.lower()
        ]

    # -- summary ------------------------------------------------------------

    def summary(self) -> dict:
        current = sum(1 for r in self._records.values() if not r.is_stale)
        stale = sum(1 for r in self._records.values() if r.is_stale)
        kinds: Dict[str, int] = {}
        for r in self._records.values():
            kinds[r.kind] = kinds.get(r.kind, 0) + 1
        return {
            "total": len(self._records),
            "current": current,
            "stale": stale,
            "by_kind": kinds,
        }

    # -- persistence --------------------------------------------------------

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
        self._records = {rid: DepotRecord.from_dict(d) for rid, d in data.items()}
