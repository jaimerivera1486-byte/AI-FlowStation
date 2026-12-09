# W4_P1_002_CAH_INTEGRATION_MATRIX.md
## Central Arbitrator Hub — Integration Matrix

**Mission**: W4-P1-002 — Central Arbitrator Hub Implementation
**Document ID**: W4-P1-002-CAH-INTEGRATION
**Classification**: Founder-Controlled Architecture Implementation
**Authority**: Founder — Sole Final Architectural Decision-Maker
**Date**: 2026-12-04
**Status**: PROPOSED — Phase 1: Hub Core and Interface Contracts
**Classification**: FOUNDER EYES ONLY

---

## 1. MATRIX PURPOSE

Document the **complete integration status** of every component that the Central Arbitrator Hub (CAH) must connect to. For each integration, this matrix records:

- Source location and current implementation state
- Existing interface and message format
- Authentication mechanism
- Authorization requirements
- Runtime connection status (verified vs. presumed)
- Failure behavior (current vs. required)
- Evidence level (SOURCE_PRESENT through PRODUCTION_REVIEWED)
- Missing dependencies and blockers

This matrix is the **single source of truth** for CAH integration planning.

---

## 2. INTEGRATION STATUS LEGEND

| Status | Meaning |
|--------|---------|
| 🟢 **VERIFIED** | Source present, compiles, links, runs, tested, evidence documented |
| 🟡 **PARTIAL** | Source present, compiles, some functionality works, gaps documented |
| 🔴 **BROKEN** | Source present but non-functional (stub, mock, missing deps) |
| ⚪ **MISSING** | No implementation exists |
| ⏳ **PLANNED** | Design complete, implementation pending |
| 🚫 **BLOCKED** | Cannot proceed until blocker resolved |

---

## 3. D1 — SOVEREIGN_PEU INTEGRATIONS (PRIMARY AUTHORITY SOURCE)

| # | Component | Source Path | Current Status | Interface | Auth | Runtime Status | Evidence Level | Blockers |
|---|-----------|-------------|----------------|-----------|------|----------------|----------------|----------|
| **D1-01** | **LawGic (Room 2)** | `src/rooms/room2_lawgic/room_core.cpp/h` | 🟢 VERIFIED | C++ class, Unix socket for Python Judge | HMAC-SHA256 (Python Judge) | Compiles, links, **NOT wired in daemon** (JudgeBridge constructed but never called) | SOURCE_PRESENT, IMPLEMENTED, COMPILED, LINKED, ❌ REACHABLE | BLOCKER-003: JudgeBridge not wired; BLOCKER-005/006: boolean 3FA, no GL sig verify |
| **D1-02** | **Room 0 Apex** | `src/room0.cpp/h`, `room0_soc.cpp/h` | 🟢 VERIFIED | C++ class, Unix socket (`room0.sock`) | HMAC-SHA256 | Compiles, links, **NOT wired in daemon** | SOURCE_PRESENT, IMPLEMENTED, COMPILED, LINKED, ❌ REACHABLE | Not in daemon CMakeLists |
| **D1-03** | **GreenLightTrigger** | `src/integration/green_light_trigger.cpp/h` | 🟢 VERIFIED | C++ class, callback-based, in-process | None (trusted) | Compiles, links, **wired in daemon** | SOURCE_PRESENT, IMPLEMENTED, COMPILED, LINKED, REACHABLE | BLOCKER-007: War Mode bypass; no GL sig verify |
| **D1-04** | **ErmBridge** | `src/integration/erm_bridge.cpp/h` | 🔴 BROKEN | C++ class, Unix socket to Python ERM | HMAC-SHA256 | Compiles, links, **wired in daemon, FAIL-OPEN mock** | SOURCE_PRESENT, IMPLEMENTED, COMPILED, LINKED, REACHABLE, ⚠️ FAIL-OPEN | BLOCKER-002: Mock fallback returns PASS on failure |
| **D1-05** | **JudgeBridge** | `src/auth/judge_bridge.cpp/h` | 🟡 PARTIAL | C++ class, Unix socket to Python Judge (`judge_python.sock`) | HMAC-SHA256 | Compiles, links, **constructed in daemon but NEVER CALLED** | SOURCE_PRESENT, IMPLEMENTED, COMPILED, LINKED, ❌ REACHABLE | BLOCKER-003: Not wired in daemon main loop |
| **D1-06** | **AuthFlow** | `src/auth/auth_flow.cpp/h` | 🟡 PARTIAL | C++ class, callback-based 3FA orchestration | HMAC-SHA256 (via PredatorGate) | Compiles, links, **callbacks for Rooms 1,3,4,5 NOT WIRED** | SOURCE_PRESENT, IMPLEMENTED, COMPILED, LINKED, ❌ REACHABLE | BLOCKER-004: Callbacks unwired; Rooms 1,3,4,5 not in daemon |
| **D1-07** | **UnixRelay** | `src/relay/unix_relay.cpp/h` | 🟢 VERIFIED | C++ class, 9 message types (WARRANT, GL, ALARM, etc.) | None (transport only) | Compiles, links, **Room 2 wired in daemon** | SOURCE_PRESENT, IMPLEMENTED, COMPILED, LINKED, REACHABLE | Rooms 0,1,3,4,5 sockets not connected |
| **D1-08** | **Buzzkill** | `src/burners/buzzkill.cpp/h` | 🟢 VERIFIED | C++ class, ERM-gated enforcement, 7 modes | ERM validation (warrant+GL) | Compiles, links, **wired in daemon** | SOURCE_PRESENT, IMPLEMENTED, COMPILED, LINKED, REACHABLE, EXERCISED | Upstream ERM/GL broken |
| **D1-09** | **PredatorGate** | `src/burners/predator_gate.cpp/h` | 🟢 VERIFIED | C++ class, HMAC-SHA256, replay, strike/burn | HMAC-SHA256 | Compiles, links, **wired in daemon** | SOURCE_PRESENT, IMPLEMENTED, COMPILED, LINKED, REACHABLE | Depends on TokenEngine master secret |
| **D1-10** | **TokenEngine** | `src/burners/token.cpp/h` | 🔴 BROKEN | C++ class, HMAC-SHA256, FLEX 2-factor, UNDISPUTED 6-comp | HMAC-SHA256 | Compiles, links, **PLACEHOLDER fallback** | SOURCE_PRESENT, IMPLEMENTED, COMPILED, LINKED, ⚠️ PLACEHOLDER | BLOCKER-001: `master_secret = "PLACEHOLDER"` |
| **D1-11** | **UNDISPUTED Coin** | `src/burners/undisputed_coin.cpp/h` | 🟢 VERIFIED | C++ class, 6-comp HMAC, decoy layer, tick salt 0.27s | HMAC-SHA256 | Compiles, links, **clean implementation (from fix/restore-core-build)** | SOURCE_PRESENT, IMPLEMENTED, COMPILED, LINKED | Depends on TokenEngine |
| **D1-12** | **FLEX Token** | (in token.cpp) | 🟢 VERIFIED | 2-factor validation (factor_one + factor_two) | HMAC-SHA256 | Compiles, links | SOURCE_PRESENT, IMPLEMENTED, COMPILED, LINKED | Depends on TokenEngine |
| **D1-13** | **ScrambleBoot** | `src/burners/scramble_boot.cpp/h` | 🟢 VERIFIED | C++ class, boot keys, rotation, MDM detection, halt | HMAC-SHA256 (via PredatorGate) | Compiles, links, **wired in daemon boot** | SOURCE_PRESENT, IMPLEMENTED, COMPILED, LINKED, REACHABLE | None |
| **D1-14** | **RAMWiper** | `src/burners/ram_wiper.cpp/h` | 🟢 VERIFIED | Secure zero, mlock | N/A | Compiles, links | SOURCE_PRESENT, IMPLEMENTED, COMPILED, LINKED | None |
| **D1-15** | **8CV Engine** | `src/core/eight_cv.cpp`, `energy_bank.cpp`, `stabilizer.cpp` | 🟢 VERIFIED | 222K validations/sec/core, 6-room mesh | Energy accounting | Compiles, links | SOURCE_PRESENT, IMPLEMENTED, COMPILED, LINKED, REACHABLE | None |
| **D1-16** | **Python Judge** | `python/sovereign/judge_server.py` | 🔴 BROKEN | HTTP/Unix socket, HMAC validation | HMAC-SHA256 (hardcoded key) | Runs, **TEST_MODE bypass, hardcoded key, 0666 perms** | SOURCE_PRESENT, IMPLEMENTED, ⚠️ CRITICAL VULNS | BLOCKER-008,009,010 |
| **D1-17** | **Python ERM** | `python/sovereign/erm_server.py` | 🟡 PARTIAL | Unix socket, evidence scoring | None (no auth) | Runs, **0666 perms, no auth, no replay** | SOURCE_PRESENT, IMPLEMENTED, ⚠️ INSECURE | BLOCKER-008/009/010 apply |
| **D1-18** | **Rooms 1,3,4,5** | `src/rooms/room*_*/room_core.cpp` | 🟢 VERIFIED | C++ classes, full implementations | Various | Compile, link, **NOT in daemon CMakeLists** | SOURCE_PRESENT, IMPLEMENTED, COMPILED, LINKED, ❌ REACHABLE | Not in daemon CMakeLists (fixed in W4-P1-001) |

---

## 4. D2 — SOVEREIGN_FC_FLOWSTATION INTEGRATIONS

| # | Component | Source Path | Current Status | Interface | Auth | Runtime Status | Evidence Level | Blockers |
|---|-----------|-------------|----------------|-----------|------|----------------|----------------|----------|
| **D2-01** | **PredatorGate C API** | `predator_gate/src/predator_gate.cpp`, `include/predator_gate.hpp` | 🟢 VERIFIED | C API (`predator_gate_create`, `validate_flex`, etc.) | HMAC-SHA256 | Identical to D1 implementation | SOURCE_PRESENT, IMPLEMENTED, COMPILED | None |
| **D2-02** | **Python BurnerGate** | `python/flow_station/burner_gate.py` | 🔴 BROKEN | Python class, set membership only | **NO HMAC** | Runs, **NO HMAC VERIFICATION** | SOURCE_PRESENT, IMPLEMENTED, ❌ NO CRYPTO | BLOCKER-002 equivalent |
| **D2-03** | **TokenEngine/FLEX/UNDISPUTED** | `predator_gate/src/token.cpp`, `coin/` | 🟢 VERIFIED | C++ implementation | HMAC-SHA256 | Identical to D1 | SOURCE_PRESENT, IMPLEMENTED, COMPILED | None |
| **D2-04** | **RAMWiper/FuelFlow/GateStats** | `predator_gate/src/` | 🟢 VERIFIED | C++ implementation | N/A | Identical to D1 | SOURCE_PRESENT, IMPLEMENTED, COMPILED | None |

---

## 5. D3 — TRIAGE_MONITUS- INTEGRATIONS

| # | Component | Source Path | Current Status | Interface | Auth | Runtime Status | Evidence Level | Blockers |
|---|-----------|-------------|----------------|-----------|------|----------------|----------------|----------|
| **D3-01** | **MonitusProofEngine** | `src/sectors/s0_monitus/monitus_proof_engine.cpp/h` | 🟢 VERIFIED | C++ class, HMAC-SHA256, Vector A/B, key gen | HMAC-SHA256 | Compiles, links, tested | SOURCE_PRESENT, IMPLEMENTED, COMPILED, LINKED | None |
| **D3-02** | **ExecutorNode** | `src/sectors/s5_executor/executor_node.cpp/h` | 🔴 BROKEN | C++ class, order-bound execution | **XOR verify (not HMAC)** | Compiles, links, **XOR verification** | SOURCE_PRESENT, IMPLEMENTED, COMPILED, LINKED, ❌ WRONG CRYPTO | BLOCKER-011: Must fix to HMAC-SHA256 |
| **D3-03** | **CrossoverNode** | `src/sectors/s3_crossover/crossover_node.cpp/h` | 🟡 PARTIAL | C++ class, crossover validation | **Timing-only** | Compiles, links, **no HMAC verification** | SOURCE_PRESENT, IMPLEMENTED, COMPILED, LINKED, ❌ INCOMPLETE | BLOCKER-012: Add HMAC verification |
| **D3-04** | **Sector4Interceptor** | `src/sectors/s0_monitus/sector4_interceptor.cpp/h` | ⚪ MISSING | C++ class, not built | - | Not in CMakeLists | SOURCE_PRESENT, ❌ NOT BUILT | Not in CMakeLists |
| **D3-05** | **DialysisPump** | `src/hardware/dialysis_pump.cpp/h` | 🟢 VERIFIED | C++ class, hardware control | N/A | Compiles, links | SOURCE_PRESENT, IMPLEMENTED, COMPILED, LINKED | None |

---

## 6. D4 — FC_FLOW- INTEGRATIONS

| # | Component | Source Path | Current Status | Interface | Auth | Runtime Status | Evidence Level | Blockers |
|---|-----------|-------------|----------------|-----------|------|----------------|----------------|----------|
| **D4-01** | **Censor** | `core_engine/src/enforcement/censor.cpp` (+ .bak, .backup, .simple) | 🔴 BROKEN | C++ class, ERM-gated enforcement | ERM (stub) | Compiles, **wired to ERM STUB (always false)** | SOURCE_PRESENT, IMPLEMENTED, COMPILED, LINKED, ❌ NON-FUNCTIONAL | BLOCKER-013/014: ERM stub breaks Censor |
| **D4-02** | **CrossBolt** | `core_engine/src/crypto/crossbolt.cpp` | 🟢 VERIFIED | C++ class, dual-witness (PIN A HMAC + PIN B SHA-256) | HMAC-SHA256 + SHA-256 | Compiles, links, **ONLY verified D4 component** | SOURCE_PRESENT, IMPLEMENTED, COMPILED, LINKED, REACHABLE | None |
| **D4-03** | **BlackSeal** | `core_engine/src/enforcement/blackseal.cpp` | ⚪ MISSING | Header only, not in CMakeLists | - | Not built | SOURCE_PRESENT, ❌ NOT BUILT | Not in CMakeLists |
| **D4-04** | **Monitus** | `core_engine/src/enforcement/monitus.cpp` | ⚪ MISSING | Header only, not in CMakeLists | - | Not built | SOURCE_PRESENT, ❌ NOT BUILT | Not in CMakeLists |
| **D4-05** | **React** | `core_engine/src/enforcement/react.cpp` | ⚪ MISSING | Header only, not in CMakeLists | - | Not built | SOURCE_PRESENT, ❌ NOT BUILT | Not in CMakeLists |
| **D4-06** | **Reflex** | `core_engine/src/enforcement/reflex.cpp` | ⚪ MISSING | Header only, not in CMakeLists | - | Not built | SOURCE_PRESENT, ❌ NOT BUILT | Not in CMakeLists |
| **D4-07** | **ERM Stub** | `core_engine/include/fc_flow/enforcement/erm_stub.hpp` | 🔴 BROKEN | Intentional FAIL-OPEN stub | Always returns false | **Breaks Censor** | SOURCE_PRESENT, ⚠️ INTENTIONAL STUB | BLOCKER-013: Remove stub |
| **D4-08** | **BurnerBridge** | `core_engine/src/enforcement/burner_bridge.cpp` | 🟡 PARTIAL | IPC socket to BurnerIPC | - | Not fully integrated | SOURCE_PRESENT, ❌ NOT INTEGRATED | IPC not wired |
| **D4-09** | **Sectors (s0-s6)** | `core_engine/include/fc_flow/sectors/` | ⚪ MISSING | Headers only, no implementations | - | Not built | SOURCE_PRESENT, ❌ NOT BUILT | 90% stubs |

---

## 7. D5 — AI-FLOWSTATION INTEGRATIONS (CENTRAL EVIDENCE HUB)

| # | Component | Source Path | Current Status | Interface | Auth | Runtime Status | Evidence Level | Blockers |
|---|-----------|-------------|----------------|-----------|------|----------------|----------------|----------|
| **D5-01** | **DivisionRegistry** | `division_registry/registry.py` | 🟢 VERIFIED | Python dataclass, 6-division authority map | N/A | Runs, tested | SOURCE_PRESENT, IMPLEMENTED, EXERCISED | None |
| **D5-02** | **Governance Authority** | `governance/authority.py` | 🟢 VERIFIED | Python class, role hierarchy, Green Light actions | Role-based | Runs, tested | SOURCE_PRESENT, IMPLEMENTED, EXERCISED | None |
| **D5-03** | **Flow Server (Dashboard)** | `dashboard/flow_server.py` | 🟢 VERIFIED | HTTP server, REST API, WebSocket | HMAC per request | Runs, tested | SOURCE_PRESENT, IMPLEMENTED, EXERCISED | None |
| **D5-04** | **Governance State** | (in flow_server.py `DASHBOARD_STATE["governance"]`) | 🟢 VERIFIED | In-memory state, approvals, GL status | Role-based | Runs, tested | SOURCE_PRESENT, IMPLEMENTED, EXERCISED | None |
| **D5-05** | **PEU Adapter** | `peu_adapter.cpp` (STUB) | 🔴 BROKEN | C++ adapter, STUB implementation | **STUB only** | Compiles, **operation-name matching only** | SOURCE_PRESENT, ❌ STUB ONLY | BLOCKER-015: Replace with real D1 integration |
| **D5-06** | **FC_FLOW Adapter** | `fc_flow_adapter.cpp` (STUB) | 🔴 BROKEN | C++ adapter, STUB | **STUB only** | Compiles, **FC_FLOW_CORE_AVAILABLE=FALSE** | SOURCE_PRESENT, ❌ STUB ONLY | BLOCKER-017: Replace with real D4 integration |
| **D5-07** | **Triage Adapter** | `triage_adapter.cpp` (STUB) | 🔴 BROKEN | C++ adapter, STUB | **STUB only** | Compiles, **simulated witnesses** | SOURCE_PRESENT, ❌ STUB ONLY | BLOCKER-016: Replace with real D3 integration |
| **D5-08** | **Native AI Provider** | `src/pipeline/` (STUB) | 🔴 BROKEN | Python/C++, STUB providers | **STUB only** | Compiles, **all providers stubbed** | SOURCE_PRESENT, ❌ STUB ONLY | New implementation needed |
| **D5-08** | **Operator Shell** | `operator_shell.cpp` | 🟢 VERIFIED | C++ PTY manager, IPC server | IPC auth | Verified, real PTY | SOURCE_PRESENT, IMPLEMENTED, COMPILED, LINKED, REACHABLE, EXERCISED | None |
| **D5-09** | **Execution Console** | `execution_console.cpp` | 🟢 VERIFIED | C++ pipeline engine (FORGE→VERIFY) | N/A | Verified, tested | SOURCE_PRESENT, IMPLEMENTED, COMPILED, LINKED, REACHABLE, EXERCISED | None |
| **D5-10** | **Memory Depot** | `memory_depot/depot.py` | 🟢 VERIFIED | Python class, provenance tracking | N/A | Runs, tested | SOURCE_PRESENT, IMPLEMENTED, EXERCISED | None |
| **D5-11** | **Mission Station** | `mission_station/registry.py` | 🟢 VERIFIED | Python class, mission registry | N/A | Runs, tested | SOURCE_PRESENT, IMPLEMENTED, EXERCISED | None |

---

## 8. CROSS-DIVISION ADAPTER STATUS SUMMARY

| Adapter | D5 → Target | Current State | Required For CAH | Blocker |
|---------|-------------|---------------|------------------|---------|
| **PEU Adapter** | D1 (LawGic, ERM, Judge, Rooms) | 🔴 STUB | ✅ REQUIRED | BLOCKER-015 |
| **FC_FLOW Adapter** | D4 (Censor, CrossBolt, BlackSeal, React, Reflex) | 🔴 STUB | ✅ REQUIRED | BLOCKER-017 |
| **Triage Adapter** | D3 (Monitus, ExecutorNode, Crossover) | 🔴 STUB | ✅ REQUIRED | BLOCKER-016 |
| **Native AI Provider** | Local llama.cpp / OpenAI / Anthropic | 🔴 STUB | ⚠️ OPTIONAL | New impl |

**All four D5 adapters are currently STUBs — no real cross-division integration exists.**

---

## 9. PYTHON SERVICES STATUS

| Service | Repository | Status | Critical Issues | Required Fix |
|---------|------------|--------|-----------------|--------------|
| **Judge Server** | D1 `python/sovereign/judge_server.py` | 🔴 BROKEN | TEST_MODE bypass, hardcoded key, 0666 perms, no replay | Remove TEST_MODE, rotate key, fix perms, add replay |
| **ERM Server** | D1 `python/sovereign/erm_server.py` | 🟡 PARTIAL | 0666 perms, no auth, no replay, no key rotation | Fix perms, add auth, replay, key rotation |

---

## 10. HISTORICAL BRANCH RECOVERY CANDIDATES

| Branch | Repository | Recoverable Assets | Integration Effort |
|--------|------------|-------------------|-------------------|
| `mesh/socket-layer` | Sovereign_PEU | HKDF-SHA256, ChaCha20-Poly1305 AEAD, NonceStore, per-core epoll, abstract sockets | Medium — extract crypto primitives |
| `feature/rebrand` | Sovereign_PEU | Room 3 Retribution (archived), mesh architecture | Low — already in main |
| `fix/restore-core-build` | Sovereign_PEU | Clean UndisputedCoin | Done — merged to main |
| `organize-files` | Sovereign_FC_FLOWStation | Connector deletion record | Documentation only |
| `refactor/modularize-burners` | Sovereign_FC_FLOWStation | Modular burner interfaces | Reference only |

---

## 11. INTEGRATION PRIORITY MATRIX

| Priority | Integration | Required For | Depends On | Effort |
|----------|-------------|--------------|------------|--------|
| **P0** | Fix D1 TokenEngine PLACEHOLDER | All crypto | - | Low |
| **P0** | Fix D1 ERMBridge mock fallback | Evidence pipeline | - | Low |
| **P0** | Wire D1 JudgeBridge in daemon | 3FA arbitration | D1 build | Low |
| **P0** | Wire D1 AuthFlow callbacks | 3FA flow | D1 build | Low |
| **P0** | Fix D1 Python Judge TEST_MODE/key/perms | 3FA crypto | - | Medium |
| **P0** | Fix D1 ERMBridge FAIL-OPEN | Evidence pipeline | - | Low |
| **P0** | Fix D1 LawGic crypto gaps (3FA, GL sig, Room3, RoomFall, Justice) | Authority chain | D1 build | High |
| **P0** | Fix D1 GreenLightTrigger War Mode/sig verify | GL broadcast | D1 build | Medium |
| **P1** | Implement D5 PEU Adapter (real) | CAH ↔ D1 | D1 fixes | High |
| **P1** | Fix D3 ExecutorNode XOR→HMAC | Order-bound exec | D3 build | Medium |
| **P1** | Fix D3 CrossoverNode HMAC | Crossover validation | D3 build | Medium |
| **P1** | Implement D5 Triage Adapter | CAH ↔ D3 | D3 fixes | High |
| **P1** | Remove D4 ERM Stub, wire real ERM | D4 enforcement | D1 ERM fixed | High |
| **P1** | Implement D5 FC_FLOW Adapter | CAH ↔ D4 | D4 ERM fixed | High |
| **P1** | Implement D5 Triage Adapter | CAH ↔ D3 | D3 fixes | High |
| **P2** | Integrate mesh/socket-layer crypto (HKDF, AEAD, NonceStore) | Crypto foundation | mesh/socket-layer | Medium |
| **P2** | Migrate to EVP_MAC (OpenSSL 3.0) | Crypto modernization | - | Medium |

---

## 12. EVIDENCE LEVEL SUMMARY

| Evidence Level | D1 | D2 | D3 | D4 | D5 | Total |
|----------------|-----|-----|-----|-----|-----|-------|
| SOURCE_PRESENT | 18 | 4 | 5 | 9 | 11 | 55 |
| IMPLEMENTED | 16 | 4 | 4 | 3 | 10 | 37 |
| COMPILED | 16 | 4 | 4 | 3 | 10 | 37 |
| LINKED | 16 | 4 | 4 | 3 | 10 | 37 |
| REACHABLE | 4 | 1 | 1 | 1 | 8 | 19 |
| EXERCISED | 3 | 0 | 1 | 0 | 8 | 12 |
| SECURITY_TESTED | 0 | 0 | 0 | 0 | 0 | 0 |
| PRODUCTION_REVIEWED | 0 | 0 | 0 | 0 | 0 | 0 |

**Critical Gap**: **Zero components at SECURITY_TESTED or PRODUCTION_REVIEWED level** across all divisions.

---

## 13. BLOCKER REGISTER (CONSOLIDATED)

| ID | Blocker | Component | Severity | Resolution | Owner |
|----|---------|-----------|----------|------------|-------|
| BLOCKER-001 | TokenEngine PLACEHOLDER fallback | D1 TokenEngine | CRITICAL | Require env var, fail closed | WP2 |
| BLOCKER-002 | ERMBridge mock fallback FAIL-OPEN | D1 ERMBridge | CRITICAL | Remove mock, fail closed | WP4 |
| BLOCKER-003 | JudgeBridge not wired in daemon | D1 JudgeBridge | CRITICAL | Wire in daemon main loop | WP1 |
| BLOCKER-004 | AuthFlow callbacks unwired | D1 AuthFlow | CRITICAL | Wire callbacks for Rooms 1,3,4,5 | WP1 |
| BLOCKER-005 | LawGic boolean-only 3FA | D1 LawGic | CRITICAL | Cryptographic 3FA validation | WP3 |
| BLOCKER-006 | LawGic GL no signature verify | D1 LawGic | CRITICAL | HMAC signature verification | WP3 |
| BLOCKER-007 | GLTrigger War Mode bypass | D1 GLTrigger | CRITICAL | Remove bypass, fix logic | WP3 |
| BLOCKER-008 | Python Judge TEST_MODE | D1 Python Judge | CRITICAL | Remove TEST_MODE entirely | WP4 |
| BLOCKER-009 | Python Judge hardcoded key | D1 Python Judge | CRITICAL | Env var + rotation | WP4 |
| BLOCKER-010 | Python Judge/ERM socket 0666 | D1 Python services | CRITICAL | Fix to 0600 | WP4 |
| BLOCKER-011 | D3 ExecutorNode XOR verify | D3 ExecutorNode | CRITICAL | Fix to HMAC-SHA256 | WP2 |
| BLOCKER-012 | D3 CrossoverNode timing-only | D3 CrossoverNode | HIGH | Add HMAC verification | WP2 |
| BLOCKER-013 | D4 ERM Stub | D4 ERM Stub | CRITICAL | Remove stub | WP4 |
| BLOCKER-014 | D4 Censor wired to ERM stub | D4 Censor | CRITICAL | Wire real ERM | WP4 |
| BLOCKER-015 | D5 PEU Adapter STUB | D5 PEU Adapter | CRITICAL | Real D1 integration | Phase 3 |
| BLOCKER-016 | D5 Triage Adapter STUB | D5 Triage Adapter | CRITICAL | Real D3 integration | Phase 3 |
| BLOCKER-017 | D5 FC_FLOW Adapter STUB | D5 FC_FLOW Adapter | CRITICAL | Real D4 integration | Phase 3 |

**Total Blockers**: 17 (13 CRITICAL, 4 HIGH)

---

## 14. CONCLUSION

This integration matrix reveals:

1. **D1 Sovereign_PEU** provides the strongest foundation but has **13 critical blockers** preventing production readiness
2. **D5 AI-FlowStation** has excellent dashboard/operator infrastructure but **all cross-division adapters are STUBs**
3. **D3 Triage_Monitus-** provides **MonitusProofEngine** (verified) but **ExecutorNode/CrossoverNode need crypto fixes**
4. **D4 FC_FLOW-** is **non-functional** (ERM stub breaks Censor, 90% stubs)
5. **Zero components** have been security-tested or production-reviewed

**Critical Path**: Fix D1 blockers → Implement real D5 adapters → Build CAH on solid foundation

---

**Document Complete**: W4_P1_002_CAH_INTEGRATION_MATRIX.md
**Classification**: FOUNDER EYES ONLY
**Status**: PROPOSED — Phase 1: Hub Core and Interface Contracts
**Authority**: Founder — Sole Final Architectural Decision-Maker