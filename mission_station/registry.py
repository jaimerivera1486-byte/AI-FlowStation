"""Mission Station — Mission registry for AI-FlowStation Division 5.

Tracks missions with identifiers, status, objectives, acceptance criteria,
and evidence. Status values: pending, active, blocked, verified, completed.
"""

from __future__ import annotations

from dataclasses import dataclass, field, asdict
from datetime import datetime, timezone
from typing import Dict, List, Optional
import json
import uuid
from pathlib import Path


# ---------------------------------------------------------------------------
# Status model
# ---------------------------------------------------------------------------

VALID_STATUSES = {"pending", "active", "blocked", "verified", "completed"}


@dataclass
class Mission:
    """A single mission record."""

    id: str
    status: str
    objectives: List[str] = field(default_factory=list)
    acceptance_criteria: List[str] = field(default_factory=list)
    evidence: List[str] = field(default_factory=list)
    created_at: str = field(default_factory=lambda: _now())
    updated_at: str = field(default_factory=lambda: _now())
    notes: str = ""

    def to_dict(self) -> dict:
        return asdict(self)

    @classmethod
    def from_dict(cls, data: dict) -> "Mission":
        return cls(**data)


def _now() -> str:
    return datetime.now(timezone.utc).isoformat()


# ---------------------------------------------------------------------------
# Registry
# ---------------------------------------------------------------------------


class MissionRegistry:
    """In-memory mission registry with optional JSON persistence."""

    def __init__(self, storage_path: Optional[Path] = None) -> None:
        self._missions: Dict[str, Mission] = {}
        self._storage_path = storage_path

    # -- registration -------------------------------------------------------

    def register(
        self,
        objectives: List[str],
        acceptance_criteria: Optional[List[str]] = None,
        mission_id: Optional[str] = None,
        notes: str = "",
    ) -> Mission:
        """Register a new mission with status 'pending'."""
        mid = mission_id or f"M{str(uuid.uuid4().int)[:8]}"
        if mid in self._missions:
            raise ValueError(f"Mission {mid} already exists")
        mission = Mission(
            id=mid,
            status="pending",
            objectives=list(objectives),
            acceptance_criteria=list(acceptance_criteria or []),
            notes=notes,
        )
        self._missions[mid] = mission
        self._persist()
        return mission

    def get(self, mission_id: str) -> Optional[Mission]:
        return self._missions.get(mission_id)

    def list(self) -> List[Mission]:
        return list(self._missions.values())

    # -- status transitions -------------------------------------------------

    def set_status(self, mission_id: str, status: str) -> Mission:
        """Transition a mission to a new status."""
        if status not in VALID_STATUSES:
            raise ValueError(f"Invalid status: {status}")
        mission = self._missions.get(mission_id)
        if mission is None:
            raise KeyError(f"Mission {mission_id} not found")
        mission.status = status
        mission.updated_at = _now()
        self._persist()
        return mission

    def activate(self, mission_id: str) -> Mission:
        return self.set_status(mission_id, "active")

    def block(self, mission_id: str) -> Mission:
        return self.set_status(mission_id, "blocked")

    def verify(self, mission_id: str) -> Mission:
        return self.set_status(mission_id, "verified")

    def complete(self, mission_id: str) -> Mission:
        return self.set_status(mission_id, "completed")

    # -- objectives / acceptance criteria / evidence -----------------------

    def add_objective(self, mission_id: str, objective: str) -> Mission:
        mission = self._require(mission_id)
        mission.objectives.append(objective)
        mission.updated_at = _now()
        self._persist()
        return mission

    def add_acceptance_criterion(self, mission_id: str, criterion: str) -> Mission:
        mission = self._require(mission_id)
        mission.acceptance_criteria.append(criterion)
        mission.updated_at = _now()
        self._persist()
        return mission

    def add_evidence(self, mission_id: str, evidence: str) -> Mission:
        mission = self._require(mission_id)
        mission.evidence.append(evidence)
        mission.updated_at = _now()
        self._persist()
        return mission

    def set_notes(self, mission_id: str, notes: str) -> Mission:
        mission = self._require(mission_id)
        mission.notes = notes
        mission.updated_at = _now()
        self._persist()
        return mission

    # -- summary ------------------------------------------------------------

    def summary(self) -> dict:
        counts: Dict[str, int] = {s: 0 for s in VALID_STATUSES}
        for m in self._missions.values():
            counts[m.status] = counts.get(m.status, 0) + 1
        return {
            "total": len(self._missions),
            "by_status": counts,
            "mission_ids": sorted(self._missions.keys()),
        }

    # -- persistence --------------------------------------------------------

    def _require(self, mission_id: str) -> Mission:
        mission = self._missions.get(mission_id)
        if mission is None:
            raise KeyError(f"Mission {mission_id} not found")
        return mission

    def _persist(self) -> None:
        if self._storage_path is None:
            return
        self._storage_path.parent.mkdir(parents=True, exist_ok=True)
        data = {mid: m.to_dict() for mid, m in self._missions.items()}
        self._storage_path.write_text(json.dumps(data, indent=2), encoding="utf-8")

    def load(self) -> None:
        if self._storage_path is None or not self._storage_path.exists():
            return
        data = json.loads(self._storage_path.read_text(encoding="utf-8"))
        self._missions = {mid: Mission.from_dict(d) for mid, d in data.items()}
