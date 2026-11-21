"""Tests for Mission Station registry."""

import unittest
import tempfile
import os
from pathlib import Path

from mission_station.registry import MissionRegistry, Mission, VALID_STATUSES


class TestMissionRegistry(unittest.TestCase):
    def setUp(self):
        self.tmp = tempfile.NamedTemporaryFile(suffix=".json", delete=False)
        self.tmp.close()
        self.reg = MissionRegistry(storage_path=Path(self.tmp.name))

    def tearDown(self):
        os.unlink(self.tmp.name)

    def test_register_creates_pending_mission(self):
        m = self.reg.register(
            objectives=["Build foundation"],
            acceptance_criteria=["Tests pass"],
            notes="Initial",
        )
        self.assertEqual(m.status, "pending")
        self.assertEqual(m.objectives, ["Build foundation"])
        self.assertEqual(m.acceptance_criteria, ["acceptance_criteria"] if False else ["Tests pass"])
        self.assertEqual(m.notes, "Initial")
        self.assertIsNotNone(m.id)
        self.assertTrue(m.id.startswith("M"))

    def test_register_duplicate_id_raises(self):
        self.reg.register(objectives=["a"], mission_id="M0000001")
        with self.assertRaises(ValueError):
            self.reg.register(objectives=["b"], mission_id="M0000001")

    def test_get_and_list(self):
        m1 = self.reg.register(objectives=["one"])
        m2 = self.reg.register(objectives=["two"])
        self.assertIsNotNone(self.reg.get(m1.id))
        self.assertEqual(len(self.reg.list()), 2)

    def test_status_transitions(self):
        m = self.reg.register(objectives=["x"])
        self.assertEqual(m.status, "pending")
        self.reg.activate(m.id)
        self.assertEqual(self.reg.get(m.id).status, "active")
        self.reg.block(m.id)
        self.assertEqual(self.reg.get(m.id).status, "blocked")
        self.reg.verify(m.id)
        self.assertEqual(self.reg.get(m.id).status, "verified")
        self.reg.complete(m.id)
        self.assertEqual(self.reg.get(m.id).status, "completed")

    def test_invalid_status_raises(self):
        m = self.reg.register(objectives=["x"])
        with self.assertRaises(ValueError):
            self.reg.set_status(m.id, "not_a_status")

    def test_add_objective_and_evidence(self):
        m = self.reg.register(objectives=["initial"])
        self.reg.add_objective(m.id, "additional")
        self.reg.add_evidence(m.id, "test evidence")
        updated = self.reg.get(m.id)
        self.assertEqual(updated.objectives, ["initial", "additional"])
        self.assertEqual(updated.evidence, ["test evidence"])

    def test_summary_counts(self):
        self.reg.register(objectives=["a"])
        self.reg.register(objectives=["b"])
        self.reg.activate(self.reg.list()[0].id)
        summary = self.reg.summary()
        self.assertEqual(summary["total"], 2)
        self.assertEqual(summary["by_status"]["pending"], 1)
        self.assertEqual(summary["by_status"]["active"], 1)

    def test_valid_statuses(self):
        self.assertEqual(
            VALID_STATUSES,
            {"pending", "active", "blocked", "verified", "completed"},
        )

    def test_persistence_roundtrip(self):
        m = self.reg.register(objectives=["persist me"])
        mid = m.id
        # Create a new registry loading the same file
        reg2 = MissionRegistry(storage_path=Path(self.tmp.name))
        reg2.load()
        self.assertIsNotNone(reg2.get(mid))
        self.assertEqual(reg2.get(mid).objectives, ["persist me"])


if __name__ == "__main__":
    unittest.main()
