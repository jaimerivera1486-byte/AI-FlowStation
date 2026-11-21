"""Tests for Memory Depot."""

import unittest
import tempfile
import os
from pathlib import Path

from memory_depot.depot import MemoryDepot, DepotRecord


class TestMemoryDepot(unittest.TestCase):
    def setUp(self):
        self.tmp = tempfile.NamedTemporaryFile(suffix=".json", delete=False)
        self.tmp.close()
        self.depot = MemoryDepot(Path(self.tmp.name))

    def tearDown(self):
        os.unlink(self.tmp.name)

    def test_record_and_get(self):
        r = self.depot.record(
            kind="decision",
            title="Use Python stdlib",
            content="No external dependencies",
            source="operator directive",
        )
        self.assertIsNotNone(r.id)
        got = self.depot.get(r.id)
        self.assertIsNotNone(got)
        self.assertEqual(got.title, "Use Python stdlib")
        self.assertEqual(got.kind, "decision")
        self.assertFalse(got.is_stale)

    def test_duplicate_id_raises(self):
        r = self.depot.record(
            kind="decision",
            title="T",
            content="C",
            source="S",
            record_id="R0000001",
        )
        with self.assertRaises(ValueError):
            self.depot.record(
                kind="decision",
                title="T2",
                content="C2",
                source="S2",
                record_id="R0000001",
            )

    def test_supersede_marks_stale(self):
        old = self.depot.record(
            kind="decision",
            title="Old",
            content="Old content",
            source="S",
        )
        new = self.depot.supersede(
            old.id,
            DepotRecord(
                id="R_NEW",
                kind="decision",
                title="New",
                content="New content",
                source="S",
            ),
        )
        self.assertTrue(self.depot.get(old.id).is_stale)
        self.assertEqual(self.depot.get(old.id).superseded_by, new.id)
        self.assertFalse(self.depot.get(new.id).is_stale)

    def test_list_current_excludes_stale(self):
        self.depot.record(kind="decision", title="A", content="C", source="S")
        self.depot.record(kind="knowledge", title="B", content="C", source="S")
        # make first stale via supersede
        first = self.depot.list_current()[0]
        self.depot.supersede(
            first.id,
            DepotRecord(
                id="R_REPL",
                kind="decision",
                title="Replacement",
                content="C",
                source="S",
            ),
        )
        current = self.depot.list_current()
        titles = [r.title for r in current]
        self.assertNotIn(first.title, titles)
        self.assertIn("Replacement", titles)
        self.assertIn("B", titles)

    def test_list_all_includes_stale(self):
        self.depot.record(kind="decision", title="A", content="C", source="S")
        first = self.depot.list_current()[0]
        self.depot.supersede(
            first.id,
            DepotRecord(
                id="R_REPL",
                kind="decision",
                title="Replacement",
                content="C",
                source="S",
            ),
        )
        all_records = self.depot.list_all()
        titles = [r.title for r in all_records]
        self.assertIn("A", titles)  # stale record still present
        self.assertIn("Replacement", titles)

    def test_filter_by_kind(self):
        self.depot.record(kind="decision", title="D", content="C", source="S")
        self.depot.record(kind="knowledge", title="K", content="C", source="S")
        decisions = self.depot.list_current(kind="decision")
        self.assertEqual(len(decisions), 1)
        self.assertEqual(decisions[0].title, "D")

    def test_search(self):
        self.depot.record(kind="decision", title="PEU boundary", content="security", source="S")
        results = self.depot.search("PEU")
        self.assertEqual(len(results), 1)
        results = self.depot.search("security")
        self.assertEqual(len(results), 1)
        results = self.depot.search("nonexistent")
        self.assertEqual(len(results), 0)

    def test_summary(self):
        self.depot.record(kind="decision", title="A", content="C", source="S")
        self.depot.record(kind="knowledge", title="B", content="C", source="S")
        summary = self.depot.summary()
        self.assertEqual(summary["total"], 2)
        self.assertEqual(summary["current"], 2)
        self.assertEqual(summary["stale"], 0)
        self.assertEqual(summary["by_kind"]["decision"], 1)

    def test_persistence_roundtrip(self):
        self.depot.record(kind="decision", title="Persist", content="C", source="S")
        depot2 = MemoryDepot(Path(self.tmp.name))
        self.assertEqual(len(depot2.list_all()), 1)
        self.assertEqual(depot2.get(list(depot2._records.keys())[0]).title, "Persist")


if __name__ == "__main__":
    unittest.main()
