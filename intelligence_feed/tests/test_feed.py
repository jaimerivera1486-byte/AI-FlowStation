"""Tests for Intelligence Feed."""

import unittest
import tempfile
import os
from pathlib import Path

from intelligence_feed.feed import (
    IntelligenceFeed,
    IntelligenceFeedBuilder,
    IntelligenceFeedExporter,
    FeedCapability,
    FeedCommit,
    FeedTestResult,
    FeedArchitectureDecision,
    FeedFailure,
    FeedRisk,
    FeedDiscovery,
    FEED_VERSION,
)


class TestIntelligenceFeed(unittest.TestCase):
    def test_feed_version(self):
        self.assertEqual(FEED_VERSION, "1.0")

    def test_build_minimal_feed(self):
        builder = IntelligenceFeedBuilder(
            source_repository="AI-FlowStation",
            source_branch="mission/001-foundation",
            source_commit="abc123",
        )
        feed = builder.build()
        self.assertEqual(feed.version, FEED_VERSION)
        self.assertEqual(feed.source_repository, "AI-FlowStation")
        self.assertEqual(len(feed.capabilities), 0)
        self.assertIsNotNone(feed.generated_at)
        self.assertIsNotNone(feed.content_hash())

    def test_add_capability(self):
        builder = IntelligenceFeedBuilder("R", "b", "c")
        builder.add_capability(
            FeedCapability(
                name="Mission registry",
                classification="tested",
                source="mission_station tests",
                detail="10/10 tests passed",
            )
        )
        feed = builder.build()
        self.assertEqual(len(feed.capabilities), 1)
        self.assertEqual(feed.capabilities[0].name, "Mission registry")
        self.assertEqual(feed.capabilities[0].classification, "tested")

    def test_add_commit(self):
        builder = IntelligenceFeedBuilder("R", "b", "c")
        builder.add_commit(
            FeedCommit(
                sha="abc123",
                subject="Initial foundation",
                repository="AI-FlowStation",
                branch="mission/001-foundation",
                date="2026-11-21T00:00:00+00:00",
                verified=True,
                classification="tested",
            )
        )
        feed = builder.build()
        self.assertEqual(len(feed.commits), 1)
        self.assertTrue(feed.commits[0].verified)
        self.assertEqual(feed.commits[0].classification, "tested")

    def test_add_test_result(self):
        builder = IntelligenceFeedBuilder("R", "b", "c")
        builder.add_test_result(
            FeedTestResult(test_name="test_registry", passed=True, detail="All OK")
        )
        feed = builder.build()
        self.assertEqual(len(feed.test_results), 1)
        self.assertTrue(feed.test_results[0].passed)

    def test_add_architecture_decision(self):
        builder = IntelligenceFeedBuilder("R", "b", "c")
        builder.add_architecture_decision(
            FeedArchitectureDecision(
                id="AD-001",
                title="Use Python stdlib",
                decision="No external dependencies",
                rationale="Android/Termux compatibility",
                source="operator directive",
            )
        )
        feed = builder.build()
        self.assertEqual(len(feed.architecture_decisions), 1)

    def test_add_failure(self):
        builder = IntelligenceFeedBuilder("R", "b", "c")
        builder.add_failure(
            FeedFailure(
                id="F-001",
                title="Push blocked",
                description="No network access",
                severity="high",
                status="open",
            )
        )
        feed = builder.build()
        self.assertEqual(len(feed.failures), 1)
        self.assertEqual(feed.failures[0].status, "open")

    def test_add_risk(self):
        builder = IntelligenceFeedBuilder("R", "b", "c")
        builder.add_risk(
            FeedRisk(
                id="RISK-001",
                title="GitLab access unknown",
                description="Cannot verify mexiflow-industrial access",
                impact="medium",
                likelihood="medium",
                mitigation="Create local export first",
            )
        )
        feed = builder.build()
        self.assertEqual(len(feed.risks), 1)

    def test_add_discovery(self):
        builder = IntelligenceFeedBuilder("R", "b", "c")
        builder.add_discovery(
            FeedDiscovery(
                id="D-001",
                title="Repo 5 is empty shell",
                description="Only README and issue templates present",
                relevance="Foundation must be built from scratch",
                source="repository inspection",
            )
        )
        feed = builder.build()
        self.assertEqual(len(feed.discoveries), 1)

    def test_to_json_is_valid(self):
        builder = IntelligenceFeedBuilder("R", "b", "c")
        builder.add_capability(
            FeedCapability(
                name="Mission registry",
                classification="tested",
                source="mission_station tests",
                detail="10/10 tests passed",
            )
        )
        feed = builder.build()
        js = feed.to_json()
        self.assertIsInstance(js, str)
        self.assertIn("Mission registry", js)
        self.assertIn('"source_repository": "R"', js)
        self.assertIn('"classification": "tested"', js)

    def test_content_hash_deterministic(self):
        fixed_ts = "2026-11-21T00:00:00+00:00"
        builder = IntelligenceFeedBuilder("R", "b", "c")
        builder.add_capability(
            FeedCapability(name="X", classification="tested", source="S", detail="D")
        )
        feed1 = builder.build()
        feed1.generated_at = fixed_ts
        builder2 = IntelligenceFeedBuilder("R", "b", "c")
        builder2.add_capability(
            FeedCapability(name="X", classification="tested", source="S", detail="D")
        )
        feed2 = builder2.build()
        feed2.generated_at = fixed_ts
        self.assertEqual(feed1.content_hash(), feed2.content_hash())

    def test_capability_classifications(self):
        builder = IntelligenceFeedBuilder("R", "b", "c")
        builder.add_capability(
            FeedCapability(
                name="Mission Station",
                classification="tested",
                source="mission_station tests",
                detail="52/52 tests passed",
            )
        )
        builder.add_capability(
            FeedCapability(
                name="Undisputed token",
                classification="historical",
                source="Sovereign_PEU README",
                detail="Original C++ implementation",
            )
        )
        builder.add_capability(
            FeedCapability(
                name="Division 6 integration",
                classification="proposed",
                source="operator directive",
                detail="Pending GitLab access",
            )
        )
        builder.add_capability(
            FeedCapability(
                name="Cloud integration",
                classification="unverified",
                source="roadmap",
                detail="No evidence of implementation",
            )
        )
        feed = builder.build()
        classifications = {c.name: c.classification for c in feed.capabilities}
        self.assertEqual(classifications["Mission Station"], "tested")
        self.assertEqual(classifications["Undisputed token"], "historical")
        self.assertEqual(classifications["Division 6 integration"], "proposed")
        self.assertEqual(classifications["Cloud integration"], "unverified")

    def test_exporter_writes_file(self):
        builder = IntelligenceFeedBuilder("R", "b", "c")
        builder.add_capability(
            FeedCapability(
                name="Export test",
                classification="tested",
                source="test",
                detail="D",
            )
        )
        feed = builder.build()
        tmp = tempfile.NamedTemporaryFile(suffix=".json", delete=False)
        tmp.close()
        os.unlink(tmp.name)  # remove file, keep dir path
        outdir = Path(tmp.name).parent
        exporter = IntelligenceFeedExporter(outdir)
        path = exporter.export(feed, filename="test_feed.json")
        self.assertTrue(path.exists())
        content = path.read_text(encoding="utf-8")
        self.assertIn("Export test", content)
        os.unlink(path)


if __name__ == "__main__":
    unittest.main()
