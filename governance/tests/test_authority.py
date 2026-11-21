"""Tests for Governance authority model."""

import unittest

from governance.authority import (
    Governance,
    AuthorityCheck,
    ROLE_OPERATOR,
    ROLE_UNDISPUTED,
    ROLE_FLEX,
    ROLE_ROOM2,
    ROLE_PEU_INTEGRATION,
    GREEN_LIGHT_ACTIONS,
    FLEX_ACTIONS,
    PEU_SCOPED_ACTIONS,
)


class TestGovernance(unittest.TestCase):
    def setUp(self):
        self.gov = Governance()

    def test_operator_allowed(self):
        result = self.gov.check(ROLE_OPERATOR, "execute_mission")
        self.assertTrue(result.allowed)
        self.assertEqual(result.reason, "Operator is ultimate authority")

    def test_undisputed_root_authority(self):
        result = self.gov.check(ROLE_UNDISPUTED, "authorize_peu_integration")
        self.assertTrue(result.allowed)
        self.assertIn("root authority", result.reason)

    def test_flex_subordinate_validation_allowed(self):
        result = self.gov.check(ROLE_FLEX, "verify_commit")
        self.assertTrue(result.allowed)
        self.assertIn("subordinate validation", result.reason)

    def test_flex_cannot_execute_without_green_light(self):
        result = self.gov.check(ROLE_FLEX, "execute_mission")
        self.assertFalse(result.allowed)
        self.assertTrue(result.requires_green_light)

    def test_room2_green_light_granted(self):
        self.gov.grant_green_light(ROLE_ROOM2, "execute_mission")
        self.assertTrue(self.gov.green_light_status()["granted"])
        self.gov.revoke_green_light(ROLE_ROOM2)

    def test_only_room2_can_grant_green_light(self):
        with self.assertRaises(PermissionError):
            self.gov.grant_green_light(ROLE_OPERATOR, "execute_mission")

    def test_peu_integration_requires_scope(self):
        result = self.gov.check(ROLE_PEU_INTEGRATION, "access_security_sector")
        self.assertFalse(result.allowed)
        self.assertIn("permission-scoped", result.reason)

    def test_no_autonomous_industrial_execution(self):
        self.assertFalse(self.gov.autonomous_industrial_execution_allowed(ROLE_OPERATOR))
        self.assertFalse(self.gov.autonomous_industrial_execution_allowed(ROLE_UNDISPUTED))
        self.assertFalse(self.gov.autonomous_industrial_execution_allowed(ROLE_FLEX))

    def test_green_light_revocation(self):
        self.gov.grant_green_light(ROLE_ROOM2, "merge_to_main")
        self.assertTrue(self.gov.green_light_status()["granted"])
        self.gov.revoke_green_light(ROLE_OPERATOR)
        self.assertFalse(self.gov.green_light_status()["granted"])

    def test_green_light_status_structure(self):
        status = self.gov.green_light_status()
        self.assertIn("granted", status)
        self.assertIn("granted_by", status)
        self.assertIn("granted_at", status)

    def test_unknown_role_denied(self):
        result = self.gov.check("unknown_role", "execute_mission")
        self.assertFalse(result.allowed)
        self.assertIn("Unknown role", result.reason)

    def test_peu_scope_grant_and_revoke(self):
        self.gov.grant_peu_scope("scope-1", "testing", ROLE_OPERATOR)
        status = self.gov.peu_scope_status()
        self.assertIn("scope-1", status["active_scopes"])
        self.gov.revoke_peu_scope("scope-1", ROLE_OPERATOR)
        self.assertNotIn("scope-1", self.gov.peu_scope_status()["active_scopes"])

    def test_only_operator_or_undisputed_grant_peu_scope(self):
        with self.assertRaises(PermissionError):
            self.gov.grant_peu_scope("scope-1", "testing", ROLE_FLEX)


if __name__ == "__main__":
    unittest.main()
