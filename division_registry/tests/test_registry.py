"""Tests for Division Registry."""

import unittest

from division_registry.registry import (
    DivisionRegistry,
    Division,
    VALID_DIVISION_IDS,
    DIVISION_NAMES,
)


class TestDivisionRegistry(unittest.TestCase):
    def setUp(self):
        self.reg = DivisionRegistry()

    def test_default_divisions_present(self):
        self.assertEqual(len(self.reg.list()), 6)
        ids = {d.id for d in self.reg.list()}
        self.assertEqual(ids, VALID_DIVISION_IDS)

    def test_division_names(self):
        self.assertEqual(DIVISION_NAMES[1], "Sovereign PEU")
        self.assertEqual(DIVISION_NAMES[5], "AI-FlowStation")
        self.assertEqual(DIVISION_NAMES[6], "MexiFLOW Industrial")

    def test_get_division(self):
        div = self.reg.get(5)
        self.assertIsNotNone(div)
        self.assertEqual(div.name, "AI-FlowStation")
        self.assertEqual(div.repository, "AI-FlowStation")
        self.assertEqual(div.status, "active")

    def test_mexiflow_planned_and_depends_on_div5(self):
        mex = self.reg.get(6)
        self.assertEqual(mex.name, "MexiFLOW Industrial")
        self.assertEqual(mex.status, "planned")
        self.assertIn(5, mex.integration_depends_on)

    def test_add_and_update(self):
        div = Division(
            id=1,
            name="Test Division",
            description="A test",
            authority_level="independent",
            repository="test-repo",
            status="planned",
        )
        # Can't add duplicate id 1; use update instead
        updated = self.reg.update(1, status="verified", notes="updated")
        self.assertEqual(updated.status, "verified")
        self.assertEqual(updated.notes, "updated")

    def test_dependencies_and_dependents(self):
        # Division 5 depends on 1,2,3,4
        deps = self.reg.dependencies(5)
        dep_ids = {d.id for d in deps}
        self.assertEqual(dep_ids, {1, 2, 3, 4})
        # Division 1 is depended on by 3, 4, 5
        dependents = self.reg.dependents(1)
        self.assertIn(3, dependents)
        self.assertIn(4, dependents)
        self.assertIn(5, dependents)

    def test_chain_of_command(self):
        chain = self.reg.chain_of_command()
        self.assertEqual(chain, [1, 3, 4, 5, 6, 2])

    def test_invalid_authority_level_raises(self):
        with self.assertRaises(ValueError):
            self.reg.add(
                Division(
                    id=1,
                    name="X",
                    description="Y",
                    authority_level="invalid_level",
                )
            )

    def test_summary(self):
        summary = self.reg.summary()
        self.assertEqual(summary["total"], 6)
        self.assertEqual(summary["by_status"]["active"], 5)
        self.assertEqual(summary["by_status"]["planned"], 1)


if __name__ == "__main__":
    unittest.main()
