# W4_P1_002_CAH_BLOCKER_REGISTER.md
## Central Arbitrator Hub — Blocker Register

**Mission**: W4-P1-002 — Central Arbitrator Hub Implementation
**Document ID**: W4-P1-002-CAH-BLOCKERS
**Classification**: Founder-Controlled Architecture Implementation
**Authority**: Founder — Sole Final Architectural Decision-Maker
**Date**: 2026-12-04
**Status**: ACTIVE — Blocker Tracking
**Classification**: FOUNDER EYES ONLY

---

## 1. REGISTER PURPOSE

Track all **blockers** that prevent the Central Arbitrator Hub (CAH) from functioning as a production authority coordinator. Each blocker is categorized by severity, tracks resolution status, and identifies the required work package (WP) for resolution.

**Critical Principle**: The CAH **cannot function as a production authority coordinator** until all CRITICAL blockers are resolved. HIGH blockers must be resolved before production deployment.

---

## 2. BLOCKER SEVERITY CLASSIFICATION

| Severity | Definition | Resolution Required |
|----------|------------|---------------------|
| **CRITICAL** | CAH cannot function as authority coordinator; fundamental authority chain broken | Must resolve before CAH operational |
| **HIGH** | Significant functionality impaired; production deployment blocked | Must resolve before production deployment |
| **MEDIUM** | Functionality degraded; workaround exists | Should resolve before production |
| **LOW** | Minor issue; cosmetic or minor functionality | Nice to fix |

---

## 3. BLOCKER REGISTER

### 3.1 D1 — SOVEREIGN_PEU BLOCKERS (PRIMARY AUTHORITY SOURCE)

| ID | Blocker | Component | Severity | Description | Resolution | WP | Status | Owner |
|----|---------|-----------|----------|-------------|------------|----|--------|-------|
| **BLOCKER-001** | TokenEngine PLACEHOLDER fallback | D1 `src/daemon/sovereign_daemon.cpp:68` | **CRITICAL** | `if (!master_secret) master_secret = "PLACEHOLDER"` — invalidates ALL downstream crypto (PredatorGate, FLEX, UNDISPUTED, Tank Tokens) | Require `SOVEREIGN_MASTER_SECRET` env var; fail closed if missing | WP2 | 🔴 OPEN | |
| **BLOCKER-002** | ERMBridge FAIL-OPEN mock fallback | D1 `src/integration/erm_bridge.cpp:140-157` | **CRITICAL** | Returns `{"score":0.90,"passed":true}` on Python ERM connection failure — warrants/GL issued without evidence | Remove mock fallback; on connect failure → return `{"error":"ERM_UNREACHABLE","score":0.0,"passed":false}` | WP4 | 🔴 OPEN | |
| **BLOCKER-003** | JudgeBridge not wired in daemon | D1 `src/daemon/sovereign_daemon.cpp:98,130-200` | **CRITICAL** | JudgeBridge constructed at line 98 but **never called** in main loop (130-200) — Python Judge HMAC authority disconnected | Wire JudgeBridge in daemon main loop; call on relevant messages | WP1 | 🔴 OPEN | |
| **BLOCKER-004** | AuthFlow callbacks unwired | D1 `src/auth/auth_flow.cpp` | **CRITICAL** | AuthFlow built but callbacks for Rooms 1,3,4,5 never registered — 3FA flow cannot complete | Register AuthFlow callbacks for Rooms 1,3,4,5 in daemon init | WP1 | 🔴 OPEN | |
| **BLOCKER-005** | LawGic boolean-only 3FA validation | D1 `src/rooms/room2_lawgic/room_core.cpp:405-420` | **CRITICAL** | `validate_3fa()` returns boolean only — no cryptographic receipt, no HMAC verification | Return cryptographic receipt (JudgeRuling struct); verify UNDISPUTED+FLEX HMACs | WP3 | 🔴 OPEN | |
| **BLOCKER-006** | LawGic GL no signature verification | D1 `src/rooms/room2_lawgic/room_core.cpp:460-472` | **CRITICAL** | `issue_green_light()` only checks `warrant_id.empty()` — no evidence validation, no HMAC signature on GL | Require evidence score >= 0.75; sign GL with LawGic HMAC key; verify on receipt | WP3 | 🔴 OPEN | |
| **BLOCKER-007** | GreenLightTrigger War Mode bypass | D1 `src/integration/green_light_trigger.cpp:142-148` | **CRITICAL** | `war_mode_` flag bypasses ALL validation (warrant, GL, evidence) | Remove War Mode bypass; War Mode = enhanced Zap types only (Operator-only) | WP3 | 🔴 OPEN | |
| **BLOCKER-008** | Python Judge TEST_MODE bypass | D1 `python/sovereign/judge_server.py:150-153` | **CRITICAL** | `SOVEREIGN_TEST_MODE=1` disables ALL HMAC validation — total crypto bypass | Remove TEST_MODE entirely; enforce HMAC always | WP4 | 🔴 OPEN | |
| **BLOCKER-009** | Python Judge hardcoded SECRET_KEY | D1 `python/sovereign/judge_server.py:23` | **CRITICAL** | `SECRET_KEY = b"SOVEREIGN_JUDGE_MASTER_KEY_CHANGE_IN_PRODUCTION"` — forgeable signatures | Require `SOVEREIGN_JUDGE_SECRET` env var; rotate on startup; fail if missing | WP4 | 🔴 OPEN | |
| **BLOCKER-010** | Python Judge/ERM socket 0666 perms | D1 `python/sovereign/judge_server.py:47`, `erm_server.py` | **CRITICAL** | `chmod 0666` on Unix sockets — local privilege escalation, spoofing | Fix to 0600; restrict to sovereign user | WP4 | 🔴 OPEN | |
| **BLOCKER-011** | D3 ExecutorNode XOR verification | D3 `src/sectors/s5_executor/executor_node.cpp:79` | **CRITICAL** | `verify_proof_signature()` uses XOR instead of HMAC-SHA256 — proof verification broken | Implement HMAC-SHA256 verification matching MonitusProofEngine | WP2 | 🔴 OPEN | |
| **BLOCKER-012** | D3 CrossoverNode timing-only | D3 `src/sectors/s3_crossover/crossover_node.cpp` | **HIGH** | Verifies timing only, no HMAC verification — crossover validation incomplete | Add HMAC-SHA256 verification matching MonitusProofEngine | WP2 | 🟡 OPEN | |
| **BLOCKER-013** | D4 ERM Stub | D4 `core_engine/include/fc_flow/enforcement/erm_stub.hpp` | **CRITICAL** | Intentional stub always returns false — "for safety" but breaks all enforcement | Remove `erm_stub` from CMakeLists; implement real ERM or port D1 ERM | WP4 | 🔴 OPEN | |
| **BLOCKER-014** | D4 Censor wired to ERM stub | D4 `core_engine/src/enforcement/censor.cpp:95` | **CRITICAL** | Censor calls `erm_->has_warrant()` which always returns false — enforcement dead | Remove ERM stub; wire real ERM (port D1 ERM or implement D4 ERM) | WP4 | 🔴 OPEN | |
| **BLOCKER-015** | D5 PEU Adapter STUB | D5 `peu_adapter.cpp` | **CRITICAL** | STUB only — operation-name matching, no real D1 integration | Implement real PEU Adapter: Unix socket to D1 LawGic, JudgeBridge, ERMBridge | Phase 3 | 🔴 OPEN | |
| **BLOCKER-016** | D5 Triage Adapter STUB | D5 `triage_adapter.cpp` | **CRITICAL** | STUB only — simulated witnesses, no real D3 integration | Implement real Triage Adapter: connect to D3 MonitusProofEngine, ExecutorNode | Phase 3 | 🔴 OPEN | |
| **BLOCKER-017** | D5 FC_FLOW Adapter STUB | D5 `fc_flow_adapter.cpp` | **CRITICAL** | STUB only — `FC_FLOW_CORE_AVAILABLE=FALSE` | Implement real FC_FLOW Adapter: connect to D4 Censor, CrossBolt, BlackSeal, React, Reflex | Phase 3 | 🔴 OPEN | |

---

## 4. BLOCKER STATUS SUMMARY

| Severity | Total | Open | In Progress | Resolved |
|-----------|-------|------|-------------|----------|
| **CRITICAL** | 13 | 13 | 0 | 0 |
| **HIGH** | 1 | 1 | 0 | 0 |
| **MEDIUM** | 0 | 0 | 0 | 0 |
| **LOW** | 0 | 0 | 0 | 0 |
| **TOTAL** | **14** | **14** | **0** | **0** |

---

## 5. BLOCKER RESOLUTION ROADMAP

### Phase 1 (Week 1-2): Foundation & Core Fixes
| Blocker | Target | Dependencies |
|---------|--------|--------------|
| BLOCKER-003 (JudgeBridge wiring) | Week 1 | D1 build stable |
| BLOCKER-004 (AuthFlow callbacks) | Week 1 | D1 build stable |
| BLOCKER-001 (TokenEngine PLACEHOLDER) | Week 1 | Env var mechanism |
| BLOCKER-002 (ERMBridge mock) | Week 1 | Python ERM reachable |

### Phase 2 (Week 2-3): Crypto & LawGic Hardening
| Blocker | Target | Dependencies |
|---------|--------|--------------|
| BLOCKER-005 (LawGic 3FA crypto) | Week 2 | JudgeBridge wired |
| BLOCKER-006 (LawGic GL sig verify) | Week 2 | LawGic 3FA fixed |
| BLOCKER-007 (GLTrigger War Mode) | Week 2 | GLTrigger accessible |
| BLOCKER-011 (ExecutorNode XOR) | Week 2 | D3 build stable |
| BLOCKER-012 (CrossoverNode HMAC) | Week 3 | D3 build stable |

### Phase 3 (Week 3-4): Python Services & D4/D5
| Blocker | Target | Dependencies |
|---------|--------|--------------|
| BLOCKER-008 (Judge TEST_MODE) | Week 3 | Python Judge accessible |
| BLOCKER-009 (Judge hardcoded key) | Week 3 | Env var mechanism |
| BLOCKER-010 (Socket perms) | Week 3 | Python services |
| BLOCKER-013 (D4 ERM Stub) | Week 3 | D1 ERM fixed |
| BLOCKER-014 (D4 Censor) | Week 4 | D4 ERM wired |

### Phase 4 (Week 4-5): D5 Adapters
| Blocker | Target | Dependencies |
|---------|--------|--------------|
| BLOCKER-015 (D5 PEU Adapter) | Week 4 | D1 fixes complete |
| BLOCKER-016 (D5 Triage Adapter) | Week 4 | D3 fixes complete |
| BLOCKER-017 (D5 FC_FLOW Adapter) | Week 5 | D4 fixes complete |

---

## 6. BLOCKER DEPENDENCY GRAPH

```
BLOCKER-001 (TokenEngine PLACEHOLDER)
    │
    ├──→ BLOCKER-005 (LawGic 3FA) ──→ BLOCKER-006 (GL sig verify)
    ├──→ BLOCKER-002 (ERMBridge mock)
    ├──→ BLOCKER-011 (ExecutorNode XOR)
    └──→ BLOCKER-013 (D4 ERM Stub) ──→ BLOCKER-014 (D4 Censor)

BLOCKER-003 (JudgeBridge wiring)
    ├──→ BLOCKER-004 (AuthFlow callbacks)
    └──→ BLOCKER-005 (LawGic 3FA)

BLOCKER-008 (Judge TEST_MODE)
    ├──→ BLOCKER-009 (Judge hardcoded key)
    └──→ BLOCKER-010 (Socket perms)

BLOCKER-015 (D5 PEU Adapter)
    ├──→ Requires: BLOCKER-001, 002, 003, 004, 005, 006, 007 resolved

BLOCKER-016 (D5 Triage Adapter)
    ├──→ Requires: BLOCKER-011, 012 resolved

BLOCKER-017 (D5 FC_FLOW Adapter)
    ├──→ Requires: BLOCKER-013, 014 resolved
```

---

## 7. BLOCKER RESOLUTION EVIDENCE REQUIREMENTS

For each blocker resolution, the following evidence **must** be captured:

| Evidence | Format | Storage |
|----------|--------|---------|
| **Code change** | Git diff (before/after) | Git history |
| **Build verification** | Clean build log | Build log |
| **Unit test pass** | Test output (all tests pass) | Test log |
| **Integration test pass** | Test output (relevant tests) | Test log |
| **Regression test pass** | Test output (no regressions) | Test log |
| **Security test pass** | Security test output | Security test log |
| **Functional verification** | Demo or manual test | Video/log |
| **Security review sign-off** | PDF sign-off | Security review |

---

## 8. BLOCKER TRACKING

| ID | Status | Assigned | Target Date | Actual Date | Notes |
|----|--------|----------|-------------|-------------|-------|
| BLOCKER-001 | 🔴 OPEN | | Week 1 | | |
| BLOCKER-002 | 🔴 OPEN | | Week 1 | | |
| BLOCKER-003 | 🔴 OPEN | | Week 1 | | |
| BLOCKER-004 | 🔴 OPEN | | Week 1 | | |
| BLOCKER-005 | 🔴 OPEN | | Week 2 | | |
| BLOCKER-006 | 🔴 OPEN | | Week 2 | | |
| BLOCKER-007 | 🔴 OPEN | | Week 2 | | |
| BLOCKER-008 | 🔴 OPEN | | Week 3 | | |
| BLOCKER-009 | 🔴 OPEN | | Week 3 | | |
| BLOCKER-010 | 🔴 OPEN | | Week 3 | | |
| BLOCKER-011 | 🔴 OPEN | | Week 2 | | |
| BLOCKER-012 | 🟡 OPEN | | Week 3 | | |
| BLOCKER-013 | 🔴 OPEN | | Week 3 | | |
| BLOCKER-014 | 🔴 OPEN | | Week 4 | | |
| BLOCKER-015 | 🔴 OPEN | | Week 4 | | |
| BLOCKER-016 | 🔴 OPEN | | Week 4 | | |
| BLOCKER-017 | 🔴 OPEN | | Week 5 | | |

---

## 8. ESCALATION CRITERIA

| Condition | Escalation |
|-----------|------------|
| CRITICAL blocker not resolved by target date | Immediate Founder notification |
| Two or more CRITICAL blockers blocking same work package | Founder review of roadmap |
| Blocker resolution introduces regression | Immediate halt, root cause analysis |
| Blocker cannot be resolved within 2x target timeline | Founder decision: workaround vs. defer |

---

## 9. CONCLUSION

**14 blockers** (13 CRITICAL, 1 HIGH) currently prevent the CAH from functioning as a production authority coordinator. **All CRITICAL blockers must be resolved** before the CAH can operate as an authority coordinator.

**Resolution is tracked per the roadmap above.** Founder review required if any blocker cannot be resolved within the target timeline.

---

**Document Complete**: W4_P1_002_CAH_BLOCKER_REGISTER.md
**Classification**: FOUNDER EYES ONLY
**Status**: ACTIVE — Blocker Tracking
**Authority**: Founder — Sole Final Architectural Decision-Maker