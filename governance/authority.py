"""Governance model — authority boundaries for AI-FlowStation Development.

Authority relationships:
  Operator            — ultimate authority (outside the system)
  UNDISPUTED          — root authority within the PEU model
  FLEX                — subordinate validation under UNDISPUTED
  Room 2              — sole Green Light authority for mission execution
  PEU integration     — permission-scoped only
  No autonomous industrial execution
"""

from __future__ import annotations

from dataclasses import dataclass, field
from typing import Dict, List, Optional


# Authority roles
ROLE_OPERATOR = "operator"
ROLE_UNDISPUTED = "undisputed"       # root authority
ROLE_FLEX = "flex"                   # subordinate validation
ROLE_ROOM2 = "room2"                 # sole Green Light authority
ROLE_PEU_INTEGRATION = "peu_integration"  # permission-scoped

ALL_ROLES = {
    ROLE_OPERATOR,
    ROLE_UNDISPUTED,
    ROLE_FLEX,
    ROLE_ROOM2,
    ROLE_PEU_INTEGRATION,
}

# Hierarchy: higher index = higher authority
AUTHORITY_RANK = {
    ROLE_OPERATOR: 5,
    ROLE_UNDISPUTED: 4,
    ROLE_ROOM2: 3,
    ROLE_FLEX: 2,
    ROLE_PEU_INTEGRATION: 1,
}

# Actions that require Green Light (Room 2)
GREEN_LIGHT_ACTIONS = {
    "execute_mission",
    "deploy_foundation",
    "merge_to_main",
    "publish_intelligence_feed",
    "authorize_peu_integration",
}

# Actions that FLEX can perform (subordinate validation)
FLEX_ACTIONS = {
    "verify_commit",
    "validate_test_result",
    "check_dependency",
    "audit_record",
}

# Actions that require PEU-scoped permission
PEU_SCOPED_ACTIONS = {
    "access_security_sector",
    "modify_authorization",
    "renew_permission_lease",
}


@dataclass
class AuthorityCheck:
    """Result of an authority check."""

    allowed: bool
    actor_role: str
    action: str
    reason: str
    requires_green_light: bool = False
    green_light_granted: bool = False


class Governance:
    """Development governance and authority enforcement."""

    def __init__(self) -> None:
        self._green_light_granted: bool = False
        self._granted_by: Optional[str] = None
        self._granted_at: Optional[str] = None
        self._active_peu_scopes: Dict[str, str] = {}  # scope_id -> reason

    # -- Green Light (Room 2) ----------------------------------------------

    def grant_green_light(self, granted_by: str, action: str) -> None:
        """Room 2 grants Green Light for a specific action."""
        if granted_by != ROLE_ROOM2:
            raise PermissionError("Only Room 2 can grant Green Light")
        if action not in GREEN_LIGHT_ACTIONS:
            raise ValueError(f"Action {action} does not require Green Light")
        self._green_light_granted = True
        self._granted_by = granted_by
        self._granted_at = _now()

    def revoke_green_light(self, revoked_by: str) -> None:
        if revoked_by != ROLE_ROOM2 and revoked_by != ROLE_OPERATOR:
            raise PermissionError("Only Room 2 or Operator can revoke Green Light")
        self._green_light_granted = False
        self._granted_by = None
        self._granted_at = None

    def green_light_status(self) -> dict:
        return {
            "granted": self._green_light_granted,
            "granted_by": self._granted_by,
            "granted_at": self._granted_at,
        }

    # -- authority check ---------------------------------------------------

    def check(self, actor_role: str, action: str) -> AuthorityCheck:
        """Check whether an actor role is authorized to perform an action."""
        if actor_role not in ALL_ROLES:
            return AuthorityCheck(
                allowed=False,
                actor_role=actor_role,
                action=action,
                reason=f"Unknown role: {actor_role}",
            )

        requires_gl = action in GREEN_LIGHT_ACTIONS

        if actor_role == ROLE_OPERATOR:
            return AuthorityCheck(
                allowed=True,
                actor_role=actor_role,
                action=action,
                reason="Operator is ultimate authority",
                requires_green_light=requires_gl,
                green_light_granted=self._green_light_granted,
            )

        if actor_role == ROLE_UNDISPUTED:
            return AuthorityCheck(
                allowed=True,
                actor_role=actor_role,
                action=action,
                reason="UNDISPUTED is root authority within PEU model",
                requires_green_light=requires_gl,
                green_light_granted=self._green_light_granted,
            )

        if actor_role == ROLE_FLEX:
            if action in FLEX_ACTIONS:
                return AuthorityCheck(
                    allowed=True,
                    actor_role=actor_role,
                    action=action,
                    reason="FLEX subordinate validation",
                    requires_green_light=requires_gl,
                    green_light_granted=self._green_light_granted,
                )
            if requires_gl and self._green_light_granted:
                return AuthorityCheck(
                    allowed=True,
                    actor_role=actor_role,
                    action=action,
                    reason="FLEX action under Green Light",
                    requires_green_light=True,
                    green_light_granted=True,
                )
            return AuthorityCheck(
                allowed=False,
                actor_role=actor_role,
                action=action,
                reason="FLEX is subordinate; requires Green Light or Operator/UNDISPUTED",
                requires_green_light=requires_gl,
                green_light_granted=self._green_light_granted,
            )

        if actor_role == ROLE_ROOM2:
            if action in GREEN_LIGHT_ACTIONS:
                return AuthorityCheck(
                    allowed=True,
                    actor_role=actor_role,
                    action=action,
                    reason="Room 2 is sole Green Light authority",
                    requires_green_light=True,
                    green_light_granted=True,
                )
            return AuthorityCheck(
                allowed=False,
                actor_role=actor_role,
                action=action,
                reason="Room 2 authority limited to Green Light actions",
                requires_green_light=requires_gl,
                green_light_granted=self._green_light_granted,
            )

        if actor_role == ROLE_PEU_INTEGRATION:
            if action in PEU_SCOPED_ACTIONS and self._active_peu_scopes:
                return AuthorityCheck(
                    allowed=True,
                    actor_role=actor_role,
                    action=action,
                    reason="PEU-scoped permission active",
                    requires_green_light=requires_gl,
                    green_light_granted=self._green_light_granted,
                )
            return AuthorityCheck(
                allowed=False,
                actor_role=actor_role,
                action=action,
                reason="PEU integration is permission-scoped; no active scope",
                requires_green_light=requires_gl,
                green_light_granted=self._green_light_granted,
            )

        return AuthorityCheck(
            allowed=False,
            actor_role=actor_role,
            action=action,
            reason="No authorization rule matches",
            requires_green_light=requires_gl,
            green_light_granted=self._green_light_granted,
        )

    # -- PEU-scoped permissions --------------------------------------------

    def grant_peu_scope(self, scope_id: str, reason: str, granted_by: str) -> None:
        if granted_by not in (ROLE_OPERATOR, ROLE_UNDISPUTED):
            raise PermissionError("Only Operator or UNDISPUTED can grant PEU scope")
        self._active_peu_scopes[scope_id] = reason

    def revoke_peu_scope(self, scope_id: str, revoked_by: str) -> None:
        if revoked_by not in (ROLE_OPERATOR, ROLE_UNDISPUTED):
            raise PermissionError("Only Operator or UNDISPUTED can revoke PEU scope")
        self._active_peu_scopes.pop(scope_id, None)

    def peu_scope_status(self) -> dict:
        return {"active_scopes": dict(self._active_peu_scopes)}

    # -- industrial execution guard ----------------------------------------

    def autonomous_industrial_execution_allowed(self, actor_role: str) -> bool:
        """Always False — no autonomous industrial execution."""
        return False


def _now() -> str:
    from datetime import datetime, timezone

    return datetime.now(timezone.utc).isoformat()
