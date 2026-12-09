# W4_P1_002_W3_CAH_INTEGRATION_MATRIX.md
## Central Arbitrator Hub — Integration Matrix

**Mission**: W4-P1-002-W3-CAH-RECON — Central Arbitrator Hub Reconnaissance & Correction  
**Document ID**: W4-P1-002-W3-CAH-INTEGRATION-001  
**Classification**: Founder-Authorized Read-Only Reconnaissance  
**Authority**: Founder — Sole Final Architectural Decision-Maker  
**Date**: 2026-12-06  
**Status**: COMPLETE — Gate A Integration Matrix  
**Classification**: FOUNDER EYES ONLY

---

## 1. MATRIX PURPOSE

Document the integration status of every component that the Central Arbitrator Hub (CAH) must connect to. Each integration records actual source evidence, current status, and whether it can support CAH integration.

---

## 2. INTEGRATION STATUS LEGEND

| Status | Definition |
|--------|------------|
| **VERIFIED** | Source present, compiles, links, tested, evidence documented |
| **PARTIAL** | Source present, some functionality works, gaps documented |
| **BROKEN** | Source present but non-functional (stub, mock, missing deps) |
| **MISSING** | No implementation exists |
| **NOT_WIRED** | Implemented but not connected to daemon |

---

## 3. DIVISION 1 — SOVEREIGN_PEU INTEGRATIONS

| # | Component | Source Path | Current Status | Interface | Auth | Runtime Status | Evidence Level | CAH Integration Required | Blocker |
|---|-----------|-------------|----------------|-----------|------|----------------|----------------|------------------------|---------|
| D1-01 | LawGic (Room 2) | `src/rooms/room2_lawgic/room_core.cpp` | VERIFIED, COMPILED, LINKED | C++ class, Unix socket for Python Judge | HMAC-SHA256 | Compiles, links, **wired in daemon** | SOURCE_PRESENT, IMPLEMENTED, COMPILED, LINKED, REACHABLE | ✅ REQUIRED | BLOCKER-005, 006 |
| D1-02 | Room 0 Apex | `src/room0/room0.cpp/hpp`, `room0_soc.cpp/hpp` | VERIFIED, COMPILED | C++ class, Unix socket (`room0.sock`) | HMAC-SHA256 | Compiles, links, **NOT wired in daemon** | SOURCE_PRESENT, IMPLEMENTED, COMPILED, LINKED, NOT_REACHABLE | ✅ REQUIRED | Not linked |
| D1-03 | GreenLightTrigger | `src/integration/green_light_trigger.cpp` | VERIFIED, COMPILED, LINKED | C++ class, callback-based, in-process | None (trusted) | Compiles, links, **wired in daemon** | SOURCE_PRESENT, IMPLEMENTED, COMPILED, LINKED, REACHABLE | ✅ REQUIRED | BLOCKER-007 |
| D1-04 | ERMBridge | `src/integration/erm_bridge.cpp` | BROKEN (FAIL-OPEN mock) | C++ class, Unix socket to Python ERM | HMAC-SHA256 | Compiles, links, **wired in daemon** | SOURCE_PRESENT, IMPLEMENTED, COMPILED, LINKED, REACHABLE, FAIL-OPEN | ✅ REQUIRED | BLOCKER-002 |
| D1-05 | JudgeBridge | `src/auth/judge_bridge.cpp` | BUILT, NOT WIRED | C++ class, Unix socket to Python Judge | HMAC-SHA256 | Compiles, links, **NOT wired in daemon** | SOURCE_PRESENT, IMPLEMENTED, COMPILED, LINKED, NOT_REACHABLE | ✅ REQUIRED | BLOCKER-003 |
| D1-06 | AuthFlow | `src/auth/auth_flow.cpp` | VERIFIED, COMPILED | C++ class, callback-based 3FA | HMAC-SHA256 | Compiles, links, **callbacks unwired** | SOURCE_PRESENT, IMPLEMENTED, COMPILED, LINKED, NOT_REACHABLE | ✅ REQUIRED | BLOCKER-004 |
| D1-07 | UnixRelay | `src/relay/unix_relay.cpp` | VERIFIED, COMPILED, LINKED | C++ class, 9 message types | None (transport) | Compiles, links, **wired in daemon** | SOURCE_PRESENT, IMPLEMENTED, COMPILED, LINKED, REACHABLE | ✅ REQUIRED | No auth/encryption |
| D1-08 | Buzzkill | `src/burners/buzzkill.cpp` | VERIFIED, COMPILED, LINKED | C++ class, ERM-gated | ERM validation | Compiles, links, **wired in daemon** | SOURCE_PRESENT, IMPLEMENTED, COMPILED, LINKED, REACHABLE | ✅ REQUIRED | ERM mock |
| D1-09 | PredatorGate | `src/burners/predator_gate.cpp` | VERIFIED, COMPILED, LINKED | C++ class, HMAC-SHA256 | HMAC-SHA256 | Compiles, links, **wired in daemon** | SOURCE_PRESENT, IMPLEMENTED, COMPILED, LINKED, REACHABLE | ✅ REQUIRED | TokenEngine PLACEHOLDER |
| D1-10 | TokenEngine | `src/burners/token.cpp` | VERIFIED, COMPILED, LINKED | C++ class, HMAC-SHA256 | HMAC-SHA256 | Compiles, links, **PLACEHOLDER fallback** | SOURCE_PRESENT, IMPLEMENTED, COMPILED, LINKED, REACHABLE, PLACEHOLDER | ✅ REQUIRED | BLOCKER-001 |
| D1-11 | Python Judge | `python/sovereign/judge_server.py` | BROKEN | Unix socket, HMAC validation | HMAC-SHA256 (hardcoded key) | Runs, TEST_MODE bypass | SOURCE_PRESENT, IMPLEMENTED, CRITICAL_VULNS | ✅ REQUIRED | BLOCKER-008, 009, 010 |
| D1-12 | Python ERM | `python/sovereign/erm_server.py` | PARTIAL | Unix socket, evidence scoring | None | Runs, 0666 perms, no auth | SOURCE_PRESENT, IMPLEMENTED, INSECURE | ✅ REQUIRED | BLOCKER-010 |

---

## 4. DIVISION 2 — SOVEREIGN_FC_FLOWSTATION INTEGRATIONS

| # | Component | Source Path | Current Status | Interface | Auth | Runtime Status | Evidence Level | CAH Integration Required | Blocker |
|---|-----------|-------------|----------------|-----------|------|----------------|----------------|------------------------|---------|
| D2-01 | PredatorGate C API | `predator_gate/src/predator_gate.cpp` | VERIFIED, COMPILED | C API | HMAC-SHA256 | Compiles, links | VERIFIED, IMPLEMENTED, COMPILED | OPTIONAL (D1 PredatorGate available) | None |
| D2-02 | Python BurnerGate | `python/burner_gate.py` | BROKEN | Python class, set membership | NO HMAC | Runs, NO HMAC verification | VERIFIED, IMPLEMENTED, BROKEN | NOT REQUIRED (use D1 PredatorGate) | BLOCKER-001 impact |

---

## 5. DIVISION 3 — TRIAGE_MONITUS- INTEGRATIONS

| # | Component | Source Path | Current Status | Interface | Auth | Runtime Status | Evidence Level | CAH Integration Required | Blocker |
|---|-----------|-------------|----------------|-----------|------|----------------|----------------|------------------------|---------|
| D3-01 | MonitusProofEngine | `src/sectors/s0_monitus/monitus_proof_engine.cpp` | VERIFIED, COMPILED | C++ class, HMAC-SHA256 | HMAC-SHA256 | Compiles, links, tested | VERIFIED, IMPLEMENTED, COMPILED, LINKED | ✅ REQUIRED (for dual-witness) | None |
| D3-02 | ExecutorNode | `src/sectors/s5_executor/executor_node.cpp` | BROKEN (XOR verify) | C++ class, order-bound execution | XOR (not HMAC) | Compiles, links, XOR verification | VERIFIED, IMPLEMENTED, COMPILED, LINKED, BROKEN_CRYPTO | ✅ REQUIRED (for dual-witness) | BLOCKER-011 |
| D3-03 | CrossoverNode | `src/sectors/s3_crossover/crossover_node.cpp` | PARTIAL | C++ class, crossover validation | Timing-only | Compiles, links, timing-only | VERIFIED, IMPLEMENTED, COMPILED, PARTIAL | ✅ REQUIRED (for dual-witness) | BLOCKER-012 |
| D3-04 | Sector4Interceptor | `src/sectors/s0_monitus/sector4_interceptor.cpp` | NOT BUILT | C++ class, not built | - | Not in CMakeLists | SOURCE_PRESENT, NOT_BUILT | OPTIONAL | Not built |

---

## 6. DIVISION 4 — FC_FLOW- INTEGRATIONS

| # | Component | Source Path | Current Status | Interface | Auth | Runtime Status | Evidence Level | CAH Integration Required | Blocker |
|---|-----------|-------------|----------------|-----------|------|----------------|----------------|------------------------|---------|
| D4-01 | CrossBolt | `core_engine/src/crypto/crossbolt.cpp` | VERIFIED, COMPILED | C++ class, dual-witness | HMAC-SHA256 + SHA-256 | Compiles, links, verified | VERIFIED, IMPLEMENTED, COMPILED, LINKED | ✅ RECOMMENDED (alternative to D3) | None |
| D4-02 | REFLEX | `core_engine/src/enforcement/reflex.cpp` | VERIFIED, COMPILED | C++ class, sub-5ms halt | None | Compiles, links, verified | VERIFIED, IMPLEMENTED, COMPILED, LINKED | OPTIONAL | None |
| D4-03 | Censor | `core_engine/src/enforcement/censor.cpp` | BROKEN (ERM stub) | C++ class, ERM-gated | ERM (stub) | Compiles, wired to ERM stub | VERIFIED, IMPLEMENTED, COMPILED, NON_FUNCTIONAL | OPTIONAL | BLOCKER-013, 014 |
| D4-04 | ERM Stub | `core_engine/include/fc_flow/enforcement/erm_stub.hpp` | STUB | C++ header, always false | None | Always returns false | SOURCE_PRESENT, STUB | NOT REQUIRED | BLOCKER-013 |
| D4-05 | BlackSeal/React/Slingshot/Monitus | `core_engine/src/enforcement/` | STUBS | C++ headers only | None | Not built | SOURCE_PRESENT, STUB | OPTIONAL | Not built |

---

## 7. DIVISION 5 — AI-FLOWSTATION INTEGRATIONS

| # | Component | Source Path | Current Status | Interface | Auth | Runtime Status | Evidence Level | CAH Integration Required | Blocker |
|---|-----------|-------------|----------------|-----------|------|----------------|----------------|------------------------|---------|
| D5-01 | Division Registry | `division_registry/registry.py` | VERIFIED, IMPLEMENTED | Python class, 6-division map | None | Runs, tested | VERIFIED, IMPLEMENTED, TESTED | OPTIONAL | None |
| D5-02 | Governance Authority | `governance/authority.py` | VERIFIED, IMPLEMENTED | Python class, role hierarchy | Role-based | Runs, tested | VERIFIED, IMPLEMENTED, TESTED | ✅ RECOMMENDED | None |
| D5-03 | Flow Server Dashboard | `dashboard/flow_server.py` | VERIFIED, IMPLEMENTED | HTTP server, REST API | HMAC per request | Runs, tested | VERIFIED, IMPLEMENTED, TESTED | ✅ RECOMMENDED | None |
| D5-04 | Operator Shell | `operator_shell.cpp` | VERIFIED, IMPLEMENTED | C++ PTY manager, IPC server | IPC auth | Verified, tested | VERIFIED, IMPLEMENTED, COMPILED, LINKED, TESTED | ✅ RECOMMENDED | None |
| D5-05 | Execution Console | `execution_console.cpp` | VERIFIED, IMPLEMENTED | C++ pipeline engine | N/A | Verified, tested | VERIFIED, IMPLEMENTED, COMPILED, LINKED, TESTED | ✅ RECOMMENDED | None |
| D5-06 | PEU Adapter | `peu_adapter.cpp` | STUB | C++ adapter, STUB | STUB only | Compiles, STUB only | SOURCE_PRESENT, STUB | ✅ REQUIRED | BLOCKER-015 |
| D5-07 | Triage Adapter | `triage_adapter.cpp` | STUB | C++ adapter, STUB | STUB only | Compiles, STUB only | SOURCE_PRESENT, STUB | ✅ REQUIRED | BLOCKER-016 |
| D5-08 | FC_FLOW Adapter | `fc_flow_adapter.cpp` | STUB | C++ adapter, STUB | STUB only | Compiles, STUB only | SOURCE_PRESENT, STUB | ✅ REQUIRED | BLOCKER-017 |
| D5-09 | Native AI Provider | `native_ai/` | STUB | C++/Python, STUB | STUB only | Compiles, STUB only | SOURCE_PRESENT, STUB | OPTIONAL | Not built |

---

## 5. CROSS-DIVISION ADAPTER STATUS

| Adapter | Division Source | Division Target | Current State | Required For CAH | Blocker |
|---------|----------------|-----------------|---------------|------------------|---------|
| PEU Adapter | D5 → D1 | D1 LawGic, ERM, Judge, Rooms | STUB (operation-name matching) | REQUIRED | BLOCKER-015 |
| FC_FLOW Adapter | D5 → D4 | D4 Censor, CrossBolt, BlackSeal, React, Reflex | STUB (FC_FLOW_CORE_AVAILABLE=FALSE) | REQUIRED | BLOCKER-017 |
| Triage Adapter | D5 → D3 | D3 Monitus, ExecutorNode, Crossover | STUB (simulated witnesses) | REQUIRED | BLOCKER-016 |
| Native AI Provider | D5 → External | llama.cpp / OpenAI / Anthropic | STUB | OPTIONAL | Not built |

---

## 6. PYTHON SERVICES STATUS

| Service | Repository | Status | Critical Issues | Required Fix |
|---------|------------|--------|-----------------|--------------|
| Judge Server | D1 `python/sovereign/judge_server.py` | BROKEN | TEST_MODE bypass, hardcoded key, 0666 perms, no replay | Remove TEST_MODE, rotate key, fix perms, add replay |
| ERM Server | D1 `python/sovereign/erm_server.py` | PARTIAL | 0666 perms, no auth, no replay, no key rotation | Fix perms, add auth, replay, key rotation |

---

## 7. INTEGRATION PRIORITY MATRIX

| Priority | Integration | Required For | Depends On | Effort |
|----------|-------------|--------------|------------|--------|
| P0 | D1 LawGic → CAH | CAH authorization | D1 fixes (005, 006) | Medium |
| P0 | D1 JudgeBridge → CAH | CAH 3FA validation | D1 fix (003) | Low |
| P0 | D1 ERMBridge → CAH | CAH evidence scoring | D1 fix (002) | Low |
| P0 | D1 GreenLightTrigger → CAH | CAH GL distribution | D1 fix (007) | Medium |
| P0 | D3 MonitusProofEngine → CAH | CAH dual-witness | None | Medium |
| P0 | D3 ExecutorNode → CAH | CAH enforcement execution | D3 fix (011) | Medium |
| P1 | D5 PEU Adapter → D1 | CAH → D1 integration | D1 fixes | High |
| P1 | D5 Triage Adapter → D3 | CAH → D3 integration | D3 fixes | High |
| P1 | D5 FC_FLOW Adapter → D4 | CAH → D4 integration | D4 fixes (013, 014) | High |
| P2 | D1 Room 0 Apex → CAH | CAH SOC integration | D1 link Room 0 | Medium |
| P2 | D5 Division Registry → CAH | CAH division awareness | None | Low |
| P2 | D5 Governance Authority → CAH | CAH operator authority | None | Low |
| P2 | D5 Flow Server → CAH | CAH dashboard | None | Low |
| P2 | D5 Operator Shell → CAH | CAH operator interface | None | Low |
| P2 | D5 Execution Console → CAH | CAH pipeline | None | Low |

---

## 8. CROSS-DIVISION ADAPTER STATUS SUMMARY

| Adapter | D5 → Target | Current State | Required For CAH | Blocker |
|---------|-------------|---------------|----------------|---------|
| PEU Adapter | D5 → D1 | STUB | REQUIRED | BLOCKER-015 |
| FC_FLOW Adapter | D5 → D4 | STUB | REQUIRED | BLOCKER-017 |
| Triage Adapter | D5 → D3 | STUB | REQUIRED | BLOCKER-016 |
| Native AI Provider | D5 → External | STUB | OPTIONAL | Not built |

**All four D5 adapters are currently STUBs — no real cross-division integration exists.**

---

## 9. EVIDENCE LEVEL SUMMARY

| Evidence Level | D1 | D2 | D3 | D4 | D5 | Total |
|---------------|-----|-----|-----|-----|-----|-------|
| SOURCE_PRESENT | 18 | 4 | 5 | 9 | 11 | 55 |
| IMPLEMENTED | 16 | 4 | 4 | 3 | 10 | 37 |
| COMPILED | 16 | 4 | 4 | 3 | 10 | 37 |
| LINKED | 16 | 4 | 4 | 3 | 10 | 37 |
| REACHABLE | 4 | 1 | 1 | 1 | 8 | 19 |
| EXERCISED | 3 | 0 | 1 | 0 | 8 | 12 |
| SECURITY_TESTED | 0 | 0 | 0 | 0 | 0 | 0 |
| PRODUCTION_REVIEWED | 0 | 0 | 0 | 0 | 0 | 0 |

**Critical Gap**: Zero components at SECURITY_TESTED or PRODUCTION_REVIEWED across all divisions.

---

## 10. CONCLUSION

The integration matrix reveals that D1 Sovereign_PEU provides the strongest foundation but has 13 critical blockers. D5 AI-FlowStation has excellent dashboard/operator infrastructure but all cross-division adapters are stubs. D3 Triage_Monitus provides dual-lock cryptography but ExecutorNode has XOR mismatch. D4 FC_FLOW is largely non-functional (ERM stub breaks Censor).

**No component has been security-tested or production-reviewed.** All CAH integration depends on resolving D1 blockers first.

---

**Document Complete**: W4_P1_002_W3_CAH_INTEGRATION_MATRIX.md  
**Classification**: FOUNDER EYES ONLY  
**Status**: COMPLETE — Gate A Integration Matrix  
**Authority**: Founder — Sole Final Decision-Maker