# W4_P1_002_W3_CAH_PATCH_PROPOSALS.md
## Central Arbitrator Hub — Patch Proposals

**Mission**: W4-P1-002-W3-CAH-RECON — Central Arbitrator Hub Reconnaissance & Correction  
**Document ID**: W4-P1-002-W3-CAH-PATCH-001  
**Classification**: Founder-Authorized Read-Only Reconnaissance  
**Authority**: Founder — Sole Final Architectural Decision-Maker  
**Date**: 2026-12-06  
**Status**: PROPOSED — Gate B Correction Artifact  
**Classification**: FOUNDER EYES ONLY

---

## 1. PURPOSE

This document contains proposed patch implementations for each of the 17 confirmed blockers. These are **proposals only** — no implementation has begun, no patches have been applied to any repository. Each patch proposal includes the exact file, line numbers, current code, proposed change, and testing requirements.

**WARNING**: These patches modify production source code. Founder authorization required before any patch is applied.

---

## 2. PATCH PROPOSALS

### PP-001: TokenEngine PLACEHOLDER Removal

| Field | Value |
|-------|-------|
| **Patch ID** | PP-001 |
| **Blocker** | BLOCKER-001 |
| **File** | `src/daemon/sovereign_daemon.cpp` |
| **Lines** | 56-57 |
| **Current Code** | ```cpp\nconst char* master_secret = getenv("SOVEREIGN_MASTER_KEY");\nif (!master_secret) master_secret = "PLACEHOLDER";\n``` |
| **Proposed Change** | ```cpp\nconst char* master_secret = getenv("SOVEREIGN_MASTER_KEY");\nif (!master_secret) {\n    log("FATAL: SOVEREIGN_MASTER_KEY environment variable not set", "CRITICAL");\n    std::exit(1);\n}\n``` |
| **Reasoning** | Remove PLACEHOLDER fallback; require explicit master secret via environment variable; fail closed if missing |
| **Testing** | Unit test: missing env var → daemon fails to start; Unit test: valid env var → daemon starts |
| **Founder Decision** | Required |

---

### PP-002: ERMBridge Mock Fallback Removal

| Field | Value |
|-------|-------|
| **Patch ID** | PP-002 |
| **Blocker** | BLOCKER-002 |
| **File** | `src/integration/erm_bridge.cpp` |
| **Lines** | 154-157 |
| **Current Code** | ```cpp\nlog("Python ERM unreachable", "WARN");\nreturn "{\\"score\\":0.90,\\"passed\\":true}";  // FAIL-OPEN!  \n``` |
| **Proposed Change** | ```cpp\nlog("Python ERM unreachable", "WARN");\nreturn "{\\"score\\":0.0,\\"passed\\":false}";  // FAIL-CLOSED  \n``` |
| **Reasoning** | Remove FAIL-OPEN mock; fail closed when ERM unreachable |
| **Testing** | Unit test: ERM unreachable → `passed: false`; Unit test: ERM error → `passed: false` |
| **Founder Decision** | Required |

---

### PP-003: JudgeBridge Wiring in Daemon

| Field | Value |
|-------|-------|
| **Patch ID** | PP-003 |
| **Blocker** | BLOCKER-003 |
| **File** | `src/daemon/sovereign_daemon.cpp` |
| **Lines** | Around line 129-130 |
| **Current Code** | ```cpp\nmesh::ErmBridge erm_bridge(...);\n// JudgeBridge not instantiated\n``` |
| **Proposed Change** | ```cpp\nmesh::ErmBridge erm_bridge(...);\nmesh::JudgeBridge judge_bridge(...);  // Wire JudgeBridge\n``` |
| **Reasoning** | Wire JudgeBridge in daemon main loop so Python Judge HMAC authority is connected |
| **Testing** | Integration test: daemon calls `judge_bridge.request_ruling()` |
| **Founder Decision** | Required |

---

### PP-004: AuthFlow Callbacks Wiring

| Field | Value |
|-------|-------|
| **Patch ID** | PP-004 |
| **Blocker** | BLOCKER-004 |
| **File** | `src/auth/auth_flow.cpp` |
| **Lines** | Throughout `auth_flow.cpp` |
| **Current Code** | Callbacks for Rooms 1, 3, 4, 5 not registered |
| **Proposed Change** | Register callbacks for Rooms 1, 3, 4, 5 in AuthFlow initialization |
| **Reasoning** | Wire AuthFlow callbacks so 3FA flow can complete end-to-end through daemon |
| **Testing** | Integration test: 3FA flow completes DRAFT → PENDING_AUTH → ACTIVE |
| **Founder Decision** | Required |

---

### PP-005: LawGic Boolean 3FA → Cryptographic

| Field | Value |
|-------|-------|
| **Patch ID** | PP-005 |
| **Blocker** | BLOCKER-005 |
| **File** | `src/rooms/room2_lawgic/room_core.cpp` |
| **Lines** | 366 |
| **Current Code** | ```cpp\nbool ok = s.totp_passed && s.undisputed_received && s.flex_received;\n``` |
| **Proposed Change** | ```cpp\nbool ok = s.totp_verified && s.undisputed_verified && s.flex_verified;\n``` |
| **Reasoning** | Replace boolean flags with cryptographic verification |
| **Testing** | Unit test: boolean-only rejected; HMAC-verified tokens accepted |
| **Founder Decision** | Required |

---

### PP-006: LawGic Green Light Signature

| Field | Value |
|-------|-------|
| **Patch ID** | PP-006 |
| **Blocker** | BLOCKER-006 |
| **File** | `src/rooms/room2_lawgic/room_core.cpp` |
| **Lines** | 420-428 |
| **Current Code** | ```cpp\nbool LawGic::issue_green_light(\n    const std::string& warrant_id,\n    const std::string& action,\n    int64_t now_ms\n) {\n    if (warrant_id.empty()) {\n        log("GREEN LIGHT DENIED — no warrant", "WARN");\n        return false;\n    }\n    log("GREEN LIGHT — warrant=" + warrant_id + " action=" + action);\n    relay_to_room_zero("GREEN_LIGHT:warrant=" + warrant_id + ":action=" + action);\n    return true;\n}\n``` |
| **Proposed Change** | Add HMAC-SHA256 signature verification and signing |
| **Reasoning** | Green Light issuance must be cryptographically signed |
| **Testing** | Unit test: valid signature accepted; forged signature rejected |
| **Founder Decision** | Required |

---

### PP-007: GreenLightTrigger War Mode Removal

| Field | Value |
|-------|-------|
| **Patch ID** | PP-007 |
| **Blocker** | BLOCKER-007 |
| **File** | `src/integration/green_light_trigger.cpp` |
| **Lines** | 173-179 |
| **Current Code** | ```cpp\nif (war_mode_) {\n    log("⚔ WAR MODE — GL bypass, executing: " + gl.action, "WAR");\n    Warrant empty_warrant;\n    if (on_buzzkill_) on_buzzkill_(gl, empty_warrant);\n    return;\n}\n``` |
| **Proposed Change** | Remove War Mode bypass; War Mode = enhanced Zap types only, not validation bypass |
| **Reasoning** | War Mode must not bypass authorization validation |
| **Testing** | Unit test: `war_mode=true` with invalid GL → rejected |
| **Founder Decision** | Required |

---

### PP-008: Python Judge TEST_MODE Removal

| Field | Value |
|-------|-------|
| **Patch ID** | PP-008 |
| **Blocker** | BLOCKER-008 |
| **File** | `python/sovereign/judge_server.py` |
| **Lines** | 26, 35, 150 |
| **Current Code** | ```python\nTEST_MODE = os.environ.get('SOVEREIGN_TEST_MODE', '0') == '1'\n...if TEST_MODE:\n    ...disable HMAC validation...``` |
| **Proposed Change** | Remove TEST_MODE entirely; enforce HMAC validation always |
| **Reasoning** | TEST_MODE disables ALL cryptographic validation |
| **Testing** | Unit test: `SOVEREIGN_TEST_MODE=1` → HMAC still required |
| **Founder Decision** | Required |

---

### PP-009: Python Judge Key Rotation

| Field | Value |
|-------|-------|
| **Patch ID** | PP-009 |
| **Blocker** | BLOCKER-009 |
| **File** | `python/sovereign/judge_server.py` |
| **Lines** | 23 |
| **Current Code** | `SECRET_KEY = b"SOVEREIGN_JUDGE_MASTER_KEY_CHANGE_IN_PRODUCTION"` |
| **Proposed Change** | ```python\nSECRET_KEY = os.environ.get("SOVEREIGN_JUDGE_SECRET")\nif not SECRET_KEY:\n    raise ValueError("SOVEREIGN_JUDGE_SECRET environment variable required")\n``` |
| **Reasoning** | Remove hardcoded key; require environment variable |
| **Testing** | Unit test: missing env var → judge server fails to start |
| **Founder Decision** | Required |

---

### PP-010: Python Socket Permissions

| Field | Value |
|-------|-------|
| **Patch ID** | PP-010 |
| **Blocker** | BLOCKER-010 |
| **File** | `python/sovereign/judge_server.py` line 47; `python/sovereign/erm_server.py` line 47 |
| **Current Code** | `os.chmod(self.socket_path, 0o666)` |
| **Proposed Change** | `os.chmod(self.socket_path, 0o600)` |
| **Reasoning** | World-writable sockets allow local spoofing |
| **Testing** | Unit test: socket permissions verified |
| **Founder Decision** | Required |

---

### PP-011: D3 ExecutorNode XOR → HMAC

| Field | Value |
|-------|-------|
| **Patch ID** | PP-011 |
| **Blocker** | BLOCKER-011 |
| **File** | `src/sectors/s5_executor/executor_node.cpp` |
| **Lines** | 79-87 |
| **Current Code** | ```cpp\nfor (i = 0; i < 32; ++i)\n    expected_signature[i] = witness_a.undisputed_coin[i] ^ witness_b.challenge_hash[i];\n``` |
| **Proposed Change** | Replace XOR with HMAC-SHA256 matching PredatorGate |
| **Reasoning** | XOR verification is cryptographically broken; must use HMAC-SHA256 |
| **Testing** | Unit test: XOR verification rejected; HMAC-SHA256 required |
| **Founder Decision** | Required |

---

### PP-012: D3 CrossoverNode HMAC

| Field | Value |
|-------|-------|
| **Patch ID** | PP-012 |
| **Blocker** | BLOCKER-012 |
| **File** | `src/sectors/s3_crossover/crossover_node.cpp` |
| **Lines** | 67-70 |
| **Current Code** | Timing-only validation |
| **Proposed Change** | Add HMAC-SHA256 verification of crossover proof |
| **Reasoning** | Timing-only validation is insufficient |
| **Testing** | Unit test: XOR verification rejected; HMAC-SHA256 required |
| **Founder Decision** | Required |

---

### PP-013: D4 ERM Stub Removal

| Field | Value |
|-------|-------|
| **Patch ID** | PP-013 |
| **Blocker** | BLOCKER-013 |
| **File** | `core_engine/include/fc_flow/enforcement/erm_stub.hpp` |
| **Lines** | 11-12 |
| **Current Code** | ```cpp\nbool has_warrant(const std::string& target_id, uint64_t now_ms) const { return false; }\nbool has_green_light(const std::string& target_id, uint64_t now_ms) const { return false; }\n``` |
| **Proposed Change** | Remove `erm_stub.hpp`; wire real ERM implementation |
| **Reasoning**: | ERM stub always returns false — Censor enforcement dead |
| **Testing** | Integration test: ERM returns real scores |
| **Founder Decision** | Required |

---

### PP-014: D4 Censor Real ERM Wiring

| Field | Value |
|-------|-------|
| **Patch ID** | PP-014 |
| **Blocker** | BLOCKER-014 |
| **File** | `core_engine/src/enforcement/censor.cpp` |
| **Lines** | 41-42, 91-109 |
| **Current Code** | `#include "erm_stub.hpp"`; `erm_->has_warrant()` returns false |
| **Proposed Change** | Wire Censor to real ERM implementation |
| **Reasoning**: | Censor wired to stub = enforcement dead |
| **Testing** | Integration test: Censor uses real ERM responses |
| **Founder Decision** | Required |

---

### PP-015: D5 PEU Adapter Implementation

| Field | Value |
|-------|-------|
| **Patch ID** | PP-015 |
| **Blocker** | BLOCKER-015 |
| **File** | `dashboard/flow_server.py` |
| **Lines** | 55-60 |
| **Current Code** | `_real_peu_adapter = peu.create_peu_adapter(peu.PEUAdapterType.STUB)` |
| **Proposed Change** | Implement real PEU Adapter connecting to D1 LawGic, ERMBridge, JudgeBridge |
| **Reasoning**: | PEU Adapter STUB = no real D1 integration |
| **Testing** | Integration test: D1 calls succeed through adapter |
| **Founder Decision** | Required |

---

### PP-016: D5 Triage Adapter Implementation

| Field | Value |
|-------|-------|
| **Patch ID** | PP-016 |
| **Blocker** | BLOCKER-016 |
| **File** | `dashboard/flow_server.py` |
| **Lines** | 488 |
| **Current Code** | `"source": "triage_adapter.cpp (SIMULATED)"` |
| **Proposed Change** | Implement real Triage Adapter connecting to D3 MonitusProofEngine, ExecutorNode |
| **Reasoning**: | Triage Adapter STUB = no real D3 integration |
| **Testing** | Integration test: D3 calls succeed through adapter |
| **Founder Decision** | Required |

---

### PP-017: D5 FC_FLOW Adapter Implementation

| Field | Value |
|-------|-------|
| **Patch ID** | PP-017 |
| **Blocker** | BLOCKER-017 |
| **File** | `dashboard/flow_server.py` |
| **Lines** | 474 |
| **Current Code** | `"source": "fc_flow_adapter.cpp (fallback)"` |
| **Proposed Change** | Implement real FC_FLOW Adapter connecting to D4 Censor, CrossBolt |
| **Reasoning**: | FC_FLOW Adapter STUB = no real D4 integration |
| **Testing** | Integration test: D4 calls succeed through adapter |
| **Founder Decision** | Required |

---

## 4. PATCH DEPENDENCY ORDER

| Order | Patch ID | Blocker | Dependencies |
|-------|----------|---------|--------------|
| 1 | PP-001 | BLOCKER-001 | None |
| 2 | PP-002 | BLOCKER-002 | None |
| 3 | PP-003 | BLOCKER-003 | None |
| 4 | PP-004 | BLOCKER-004 | None |
| 5 | PP-008 | BLOCKER-008 | None |
| 6 | PP-009 | BLOCKER-009 | PP-008 |
| 7 | PP-010 | BLOCKER-010 | None |
| 8 | PP-005 | BLOCKER-005 | PP-003 |
| 9 | PP-006 | BLOCKER-006 | PP-005 |
| 10 | PP-007 | BLOCKER-007 | PP-006 |
| 11 | PP-011 | BLOCKER-011 | None |
| 12 | PP-012 | BLOCKER-012 | PP-011 |
| 13 | PP-013 | BLOCKER-013 | None |
| 14 | PP-014 | BLOCKER-014 | PP-013 |
| 15 | PP-015 | BLOCKER-015 | PP-001 through PP-007 |
| 16 | PP-016 | BLOCKER-016 | PP-011, PP-012 |
| 17 | PP-017 | BLOCKER-017 | PP-013, PP-014 |

---

## 5. PATCH VALIDATION CRITERIA

| Criterion | Threshold |
|-----------|-----------|
| Each patch compiles without errors | 100% |
| Each patch passes unit tests | 100% |
| Each patch passes integration tests | 100% |
| No regressions in existing functionality | 100% |
| All FAIL-OPEN paths converted to FAIL-CLOSED | 100% |

---

## 6. ROLLBACK PLAN

| Scenario | Rollback Action |
|----------|-----------------|
| Patch introduces compilation error | Revert to previous commit |
| Patch breaks existing functionality | Revert to previous commit |
| Patch introduces new vulnerability | Revert + security review |
| Patch causes performance regression | Revert + performance review |

---

## 7. CONCLUSION

All 17 patches have been specified with exact file paths, line numbers, current code, proposed changes, and testing requirements. **No patches have been applied to any repository.** Founder approval required before any patch is implemented.

---

**Document Complete**: W4_P1_002_W3_CAH_PATCH_PROPOSALS.md  
**Classification**: FOUNDER EYES ONLY  
**Status**: PROPOSED — Gate B Correction Artifact  
**Authority**: Founder — Sole Final Decision-Maker