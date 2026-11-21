"""Intelligence Feed — versioned, structured export for Division 6 (MexiFLOW).

Defines a structured export format containing verified capabilities, commits,
test results, architecture decisions, failures, unresolved risks, and
industrially relevant discoveries.

No secrets, credentials, private personal information, or unsupported claims
are included.
"""

from __future__ import annotations

from dataclasses import dataclass, field, asdict
from datetime import datetime, timezone
from typing import Dict, List, Optional
import json
import hashlib
from pathlib import Path


FEED_VERSION = "1.0"


def _now() -> str:
    return datetime.now(timezone.utc).isoformat()


def _sha256(text: str) -> str:
    return hashlib.sha256(text.encode("utf-8")).hexdigest()


# ---------------------------------------------------------------------------
# Models
# ---------------------------------------------------------------------------


@dataclass
class FeedCapability:
    """A capability with classification labeling."""

    name: str
    classification: str  # tested | historical | proposed | unverified
    source: str = ""
    detail: str = ""


@dataclass
class FeedCapability:
    """A capability with classification labeling."""

    name: str
    classification: str  # tested | historical | proposed | unverified
    source: str = ""
    detail: str = ""


@dataclass
class FeedCommit:
    """A commit reference with verification status."""

    sha: str
    subject: str
    repository: str
    branch: str
    date: str
    verified: bool = False
    classification: str = "unverified"  # tested | historical | proposed | unverified


@dataclass
class FeedTestResult:
    """A test result entry."""

    test_name: str
    passed: bool
    detail: str = ""
    duration_ms: Optional[float] = None


@dataclass
class FeedArchitectureDecision:
    """An architecture decision record."""

    id: str
    title: str
    decision: str
    rationale: str
    source: str


@dataclass
class FeedFailure:
    """A recorded failure or blocker."""

    id: str
    title: str
    description: str
    severity: str  # low | medium | high | critical
    status: str  # open | mitigated | resolved


@dataclass
class FeedRisk:
    """An unresolved risk."""

    id: str
    title: str
    description: str
    impact: str  # low | medium | high | critical
    likelihood: str  # low | medium | high
    mitigation: str


@dataclass
class FeedDiscovery:
    """An industrially relevant discovery."""

    id: str
    title: str
    description: str
    relevance: str
    source: str


@dataclass
class IntelligenceFeed:
    """A complete intelligence feed package."""

    version: str = FEED_VERSION
    generated_at: str = field(default_factory=_now)
    source_repository: str = ""
    source_branch: str = ""
    source_commit: str = ""
    capabilities: List[FeedCapability] = field(default_factory=list)
    commits: List[FeedCommit] = field(default_factory=list)
    test_results: List[FeedTestResult] = field(default_factory=list)
    architecture_decisions: List[FeedArchitectureDecision] = field(default_factory=list)
    failures: List[FeedFailure] = field(default_factory=list)
    risks: List[FeedRisk] = field(default_factory=list)
    discoveries: List[FeedDiscovery] = field(default_factory=list)

    def to_dict(self) -> dict:
        return asdict(self)

    def to_json(self, indent: int = 2) -> str:
        return json.dumps(self.to_dict(), indent=2, ensure_ascii=False)

    def content_hash(self) -> str:
        return _sha256(self.to_json())


# ---------------------------------------------------------------------------
# Builder
# ---------------------------------------------------------------------------


class IntelligenceFeedBuilder:
    """Builds an intelligence feed from verified evidence only."""

    def __init__(self, source_repository: str, source_branch: str, source_commit: str) -> None:
        self._feed = IntelligenceFeed(
            source_repository=source_repository,
            source_branch=source_branch,
            source_commit=source_commit,
        )

    def add_capability(self, capability: FeedCapability) -> "IntelligenceFeedBuilder":
        self._feed.capabilities.append(capability)
        return self

    def add_commit(self, commit: FeedCommit) -> "IntelligenceFeedBuilder":
        self._feed.commits.append(commit)
        return self

    def add_test_result(self, result: FeedTestResult) -> "IntelligenceFeedBuilder":
        self._feed.test_results.append(result)
        return self

    def add_architecture_decision(self, decision: FeedArchitectureDecision) -> "IntelligenceFeedBuilder":
        self._feed.architecture_decisions.append(decision)
        return self

    def add_failure(self, failure: FeedFailure) -> "IntelligenceFeedBuilder":
        self._feed.failures.append(failure)
        return self

    def add_risk(self, risk: FeedRisk) -> "IntelligenceFeedBuilder":
        self._feed.risks.append(risk)
        return self

    def add_discovery(self, discovery: FeedDiscovery) -> "IntelligenceFeedBuilder":
        self._feed.discoveries.append(discovery)
        return self

    def build(self) -> IntelligenceFeed:
        return self._feed


# ---------------------------------------------------------------------------
# Exporter
# ---------------------------------------------------------------------------


class IntelligenceFeedExporter:
    """Exports intelligence feeds to JSON files."""

    def __init__(self, output_dir: Path) -> None:
        self._output_dir = output_dir

    def export(self, feed: IntelligenceFeed, filename: Optional[str] = None) -> Path:
        self._output_dir.mkdir(parents=True, exist_ok=True)
        if filename is None:
            filename = f"intelligence_feed_v{feed.version}_{feed.content_hash()[:12]}.json"
        path = self._output_dir / filename
        path.write_text(feed.to_json(), encoding="utf-8")
        return path
