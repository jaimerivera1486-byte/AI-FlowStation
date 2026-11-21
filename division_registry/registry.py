"""Division Registry — Divisions 1-6 with authority boundaries and
integration dependencies for AI-FlowStation Division 5.

Divisions:
  1. Sovereign PEU          — privacy enforcement and authorization
  2. Triage Monitus         — double-witness cryptographic verification
  3. Sovereign FlowStation  — runtime and AI orchestration
  4. FC_FLOW                — fuel command flow mesh architecture
  5. AI-FlowStation         — unified development workstation (this repo)
  6. MexiFLOW Industrial    — independent industrial intelligence center
"""

from __future__ import annotations

from dataclasses import dataclass, field, asdict
from typing import Dict, List, Optional


VALID_DIVISION_IDS = {1, 2, 3, 4, 5, 6}

DIVISION_NAMES = {
    1: "Sovereign PEU",
    2: "Triage Monitus",
    3: "Sovereign FlowStation",
    4: "FC_FLOW",
    5: "AI-FlowStation",
    6: "MexiFLOW Industrial",
}

DIVISION_DESCRIPTIONS = {
    1: "Privacy enforcement and authorization architecture (Undisputed / FLEX).",
    2: "Double-witness cryptographic verification for medical device safety.",
    3: "Runtime and AI orchestration environment.",
    4: "Fuel Command Flow mesh — connected security and permission architecture.",
    5: "Unified sovereign development and orchestration workstation (this repo).",
    6: "Independent industrial intelligence and evolution center (GitLab).",
}

VALID_AUTHORITY_LEVELS = {"root", "subordinate", "peer", "independent", "green-light"}


@dataclass
class Division:
    """A single division entry."""

    id: int
    name: str
    description: str
    authority_level: str = "independent"
    authority_over: List[int] = field(default_factory=list)
    verified_by: Optional[int] = None
    integration_depends_on: List[int] = field(default_factory=list)
    repository: Optional[str] = None
    status: str = "planned"  # planned | active | verified | decommissioned
    notes: str = ""

    def to_dict(self) -> dict:
        return asdict(self)

    @classmethod
    def from_dict(cls, data: dict) -> "Division":
        return cls(**data)


# ---------------------------------------------------------------------------
# Registry
# ---------------------------------------------------------------------------


class DivisionRegistry:
    """Registry of divisions with authority boundaries and dependencies."""

    def __init__(self) -> None:
        self._divisions: Dict[int, Division] = {}
        self._initialize_defaults()

    def _initialize_defaults(self) -> None:
        """Seed Divisions 1-6 with operator-established relationships."""
        defaults = [
            Division(
                id=1,
                name=DIVISION_NAMES[1],
                description=DIVISION_DESCRIPTIONS[1],
                authority_level="subordinate",
                verified_by=None,
                integration_depends_on=[],
                repository="Sovereign_PEU",
                status="active",
                notes="PEU security and governance. Undisputed is root authority; FLEX is subordinate.",
            ),
            Division(
                id=2,
                name=DIVISION_NAMES[2],
                description=DIVISION_DESCRIPTIONS[2],
                authority_level="independent",
                verified_by=None,
                integration_depends_on=[],
                repository="Triage_Monitus-",
                status="active",
                notes="Double-witness crypto verification. Not part of PEU chain of command.",
            ),
            Division(
                id=3,
                name=DIVISION_NAMES[3],
                description=DIVISION_DESCRIPTIONS[3],
                authority_level="peer",
                verified_by=None,
                integration_depends_on=[1],
                repository="Sovereign_FC_FLOWStation",
                status="active",
                notes="FlowStation runtime and AI orchestration. Depends on PEU for authorization.",
            ),
            Division(
                id=4,
                name=DIVISION_NAMES[4],
                description=DIVISION_DESCRIPTIONS[4],
                authority_level="peer",
                verified_by=None,
                integration_depends_on=[1, 3],
                repository="FC_FLOW-",
                status="active",
                notes="FC_FLOW mesh architecture. Depends on PEU and FlowStation.",
            ),
            Division(
                id=5,
                name=DIVISION_NAMES[5],
                description=DIVISION_DESCRIPTIONS[5],
                authority_level="peer",
                verified_by=None,
                integration_depends_on=[1, 2, 3, 4],
                repository="AI-FlowStation",
                status="active",
                notes="Division 5 — unified development workstation. Fuses divisions 1-4.",
            ),
            Division(
                id=6,
                name=DIVISION_NAMES[6],
                description=DIVISION_DESCRIPTIONS[6],
                authority_level="independent",
                verified_by=None,
                integration_depends_on=[5],
                repository="mexiflow-industrial",
                status="planned",
                notes="Division 6 — MexiFLOW Industrial. Independent GitLab project. Receives curated intelligence from Division 5.",
            ),
        ]
        for div in defaults:
            self._divisions[div.id] = div

    # -- CRUD ---------------------------------------------------------------

    def get(self, division_id: int) -> Optional[Division]:
        return self._divisions.get(division_id)

    def list(self) -> List[Division]:
        return [self._divisions[i] for i in sorted(self._divisions)]

    def add(self, division: Division) -> Division:
        if division.id in self._divisions:
            raise ValueError(f"Division {division.id} already exists")
        if division.id not in VALID_DIVISION_IDS:
            raise ValueError(f"Invalid division id: {division.id}")
        if division.authority_level not in VALID_AUTHORITY_LEVELS:
            raise ValueError(f"Invalid authority level: {division.authority_level}")
        self._divisions[division.id] = division
        return division

    def update(self, division_id: int, **fields) -> Division:
        division = self._divisions.get(division_id)
        if division is None:
            raise KeyError(f"Division {division_id} not found")
        for key, value in fields.items():
            if not hasattr(division, key):
                raise AttributeError(f"Division has no field {key}")
            setattr(division, key, value)
        return division

    # -- authority / dependency queries -------------------------------------

    def chain_of_command(self) -> List[int]:
        """Return division ids in authority order (root first)."""
        # Undisputed (root) is external to divisions; FLEX/PEU is subordinate.
        # Order: PEU(1) as security anchor, then FlowStation(3), FC_FLOW(4),
        # AI-FlowStation(5), then MexiFLOW(6) as independent consumer.
        return [1, 3, 4, 5, 6, 2]

    def dependents(self, division_id: int) -> List[int]:
        """Return divisions that depend on the given division."""
        return [
            d.id
            for d in self._divisions.values()
            if division_id in d.integration_depends_on
        ]

    def dependencies(self, division_id: int) -> List[Division]:
        """Return the divisions this division depends on."""
        division = self._divisions.get(division_id)
        if division is None:
            return []
        return [self._divisions[d] for d in division.integration_depends_on if d in self._divisions]

    def summary(self) -> dict:
        statuses: Dict[str, int] = {}
        for d in self._divisions.values():
            statuses[d.status] = statuses.get(d.status, 0) + 1
        return {
            "total": len(self._divisions),
            "by_status": statuses,
            "division_ids": sorted(self._divisions.keys()),
        }
