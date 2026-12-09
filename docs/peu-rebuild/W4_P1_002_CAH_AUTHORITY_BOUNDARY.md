# W4_P1_002_CAH_AUTHORITY_BOUNDARY.md
## Central Arbitrator Hub — Authority Boundary Definition

**Mission**: W4-P1-002-W3-CAH-RECON — Central Arbitrator Hub Reconciliation & Correction  
**Document ID**: W4-P1-002-CAH-AUTH-001  
**Classification**: Founder-Authorized Investigation & Evidence Recovery  
**Authority**: Founder — Sole Final Decision-Maker  
**Date**: 2026-12-06  
**Status**: COMPLETE — Gate A Authority Boundary Analysis  
**Classification**: FOUNDER EYES ONLY

---

## 1. EXECUTIVE SUMMARY

This document establishes the authoritative boundary definitions for the Central Arbitrator Hub (CAH) architecture. It defines which components hold which authorities, where authority boundaries exist between components, and where authority conflicts or gaps exist in the current implementation.

**Critical Finding**: The current Sovereign PEU architecture has NO single component with complete authority. Authority is fragmented across Division 1 (Sovereign_PEU main), Division 3 (Triage_Monitus-), Division 4 (FC_FLOW-), and Division 5 (AI-FlowStation), with no component holding complete authority over the complete authority chain.

---

## 2. AUTHORITY COMPONENT INVENTORY

### 2.1 Authority Component Inventory

| Component | Division | File | Status | Authority Type | Authority Scope | Verified |
|-----------|----------|------|--------|--------------|-------------|
| LawGic (Room 2) | D1 | `src/rooms/room2_lawgic/room_core.cpp` | COMPILED+LINKED | Green Light issuance, Warrant issuance, 3FA validation | Sole Green Light Authority within Room 2 | VERIFIED |
| PredatorGate | D1 | `src/burners/predator_gate.cpp` | COMPILED+LINKED | Token validation, strike/burn, rate limiting | Token validation authority | VERIFIED |
| TokenEngine | D1 | `src/burners/token.cpp` | COMPILED+LINKED | HMAC-SHA256 token derivation | Token minting and verification | VERIFIED |
| ScrambleBoot | D1 | `src/burners/scramble_boot.cpp` | ✅ COMPILED+LINKED | Hardware-bound boot key generation/delivery | Boot key authority | VERIFIED |
| ERM | D1 | `src/burners/erm.cpp` | ✅ COMPILED+LINKED | Evidence store, warrant/GL store | Evidence store authority | VERIFIED |
| Buzzkill | D1 | `src/burners/buzzkill.cpp` | ✅ COMPILED+LINKED | ERM-gated enforcement, 7 modes | Enforcement authority | VERIFIED |
| GreenLightTrigger | D1 | `src/integration/green_light_trigger.cpp` | ✅ COMPILED+LINKED | GL broadcast | Green Light distribution | VERIFIED |
| UnixRelay | D1 | `src/relay/unix_relay.cpp` | ✅ COMPILED+LINKED | POSIX AF_UNIX SOCK_STREAM, 9 message types | Message transport | VERIFIED |
| JudgeBridge | D1 | `src/auth/judge_bridge.cpp` | ✅ COMPILED, NOT WIRED | C++↔Python bridge | C++↔Python communication | NOT WIR |
| AuthFlow | D1 | `src/auth/auth_flow.cpp` | ✅ COMPILED, CALLBACKS UNWIRED | 3FA orchestration state machine | 3FA flow orchestration | CALLBACKS UNWIRED |
| GreenLightTrigger | D1 | `src/integration/green_light_trigger.cpp` | ✅ COMPILED+LINKED | GL broadcast | Green Light distribution | VERIFIED |
| ERMBridge | D1 | `src/integration/erm_bridge.cpp` | ✅ COMPILED+LINKED | Evidence bridge | Evidence pipeline | FAIL-OPEN MOCK |
| Python Judge Server | D1 | `python/sovereign/judge_server.py` | ✅ RUNS (separate process) | HMAC-SHA256 rulings | Python-side HMAC authority | TEST_MODE BYPASS |
| Python ERM Server | D1 | `python/sovereign/erm_server.py` | ✅ RUNS (separate process) | Evidence scoring | ERM server | WORLD-WRITABLE SOCKET |
| MonitusProofEngine | D3 | `src/sectors/s0_monitus/monitus_proof_engine.cpp` | ✅ COMPILED+LINKED | HMAC-SHA256 derivation | Dual-witness proof generation | VERIFIED |
| ExecutorNode | D3 | `src/sectors/s5_executor/executor_node.cpp` | ✅ COMPILED+LINKED | Order-bound execution | Enforcement execution | XOR CRYPTO MISMATCH |
| CrossoverNode | D3 | `src/sectors/s3_crossover/crossover_node.cpp` | ✅ COMPILED+LINKED | SHA-256 challenge-response | Crossover validation | SHA-256 NOT HMAC |
| Sector4Interceptor | D3 | `src/sectors/s0_monitus/sector4_interceptor.cpp` | ✅ NOT BUILT | Sector 4 interception | Sector 4 threat response | NOT BUILT |
| CrossBolt | D4 | `core_engine/src/crypto/crossbolt.cpp` | ✅ COMPILED+LINKED | HMAC-SHA256 + SHA-256 dual-witness | Dual-witness validation | VERIFIED |
| REFLEX | D4 | `core_engine/src/enforcement/reflex.cpp` | ✅ COMPILED+LINKED | Sub-5ms halt | Emergency halt | VERIFIED |
| Censor | D4 | `core_engine/src/enforcement/censor.cpp` | ✅ COMPILED+LINKED | ERM-gated enforcement | Enforcement execution | ERM STUB BREAKS IT |
| ERM Stub | D4 | `core_engine/include/fc_flow/enforcement/erm_stub.hpp` | ✅ STUB | Always returns false | Stub ERM | FAILS CENSOR |
| BlackSeal | D4 | `core_engine/src/enforcement/blackseal.cpp` | ✅ STUB | Header only | Not built | STUB |
| React | D4 | `core_engine/src/enforcement/react.cpp` | ✅ STUB | Header only | Not built | STUB |
| Slingshot | D4 | `core_engine/src/enforcement/reflex.cpp` | ✅ STUB | Header only | Not built | STUB |
| 8CV Engine | D4 | `core_engine/src/engine.cpp` | ✅ STUB | 8-core engine | 8CV engine | STUB (23 lines) |
| Sectors S0-S6 | D4 | `core_engine/src/sectors/s*.cpp` | ✅ STUB | Sector implementations | Sector implementations | ALL STUBS |
| Division Registry | D5 | `division_registry/registry.py` | ✅ COMPILED+LINKED | 6-division authority map | Division authority registry | VERIFIED |
| Governance Authority | D5 | `governance/authority.py` | ✅ COMPILED+LINKED | Role hierarchy (Operator > UNDISPUTED > Room 2 > FLEX > PEU_INTEGRATION) | Authority validation | VERIFIED |
| Flow Server | D5 | `dashboard/flow_server.py` | ✅ COMPILED+LINKED | HTTP server, REST API, WebSocket | Server interface | VERIFIED |
| Operator Shell | D5 | `operator_shell.cpp` | ✅ COMPILED+LINKED | PTY manager, IPC server | Operator interface | VERIFIED |
| Execution Console | D5 | `execution_console.cpp` | ✅ COMPILED+LINKED | Pipeline engine | Execution coordination | VERIFIED |
| Memory Depot | D5 | `memory_depot/depot.py` | ✅ COMPILED+LINKED | Persistent notes + working memory | Memory depot | VERIFIED |
| Mission Station | D5 | `mission_station/registry.py` | ✅ COMPILED+LINKED | Mission registry | Mission management | VERIFIED |
| PEU Adapter | D5 | `peu_adapter.cpp` | ✅ STUB | `peu.PEUAdapterType.STUB` | D1 integration | STUB |
| FC_FLOW Adapter | D5 | `fc_flow_adapter.cpp` | ✅ STUB | `FC_FLOW_CORE_AVAILABLE=FALSE` | D4 integration | STUB |
| Triage Adapter | D5 | `triage_adapter.cpp` | ✅ STUB | Simulated witnesses | D3 integration | STUB |
| Native AI Provider | D5 | `native_ai/` | ✅ STUB | llama.cpp placeholder | AI provider | STUB |

---

## 2. AUTHORITY CHAIN ANALYSIS

### 2.1 Complete Authority Chain (D1 Sovereign_PEU main)

```
┌─────────────────────────────────────────────────────────────────────────────┐
│                    CORE AUTHORITY CHAIN (D1 Sovereign_PEU main)             │
├─────────────────────────────────────────────────────────────────────────────┤
│                                                                             │
│  Room 2 LawGic ──┐                                                        │
│                   │                                                        │
│                   ▼                                                        │
│              ┌─────────────┐                                              │
│              │   ERM       │                                              │
│              │   (Warrant  │                                              │
│              │   & GL      │                                              │
│              │   store)    │                                              │
│              └──────┬─────┘                                              │
│                   │                                                        │
│                   ▼                                                        │
│              ┌─────────────┐                                              │
│              │   Buzzkill  │                                              │
│              │   (ERM-gated │                                              │
│              │   enforcement)│                                              │
│              └────────┬─────┘                                              │
│                   │                                                        │
│                   ▼                                                        │
│              ┌─────────────┐                                              │
│              │   Buzzkill  │                                              │
│              │   executes  │                                              │
│              │   enforcement │                                              │
│              └─────────────┘                                              │
│                   │                                                        │
│                   ▼                                                        │
│              ┌─────────────┐                                              │
│              │   Target    │                                              │
│              │   enforcement │                                              │
│              │   executed    │                                              │
│              └─────────────┘                                              │
│                                                                             │
│  CRITICAL GAPS:                                                               │
│  1. JudgeBridge NOT wired — Python Judge HMAC authority disconnected       │
│  2. ERMBridge FAIL-OPEN — returns passed:true when ERM unreachable        │
│  3. GreenLightTrigger War Mode bypass — bypasses ALL validation            │
│  4. Rooms 0,1,3,4,5 NOT linked in daemon — only Room 2 linked             │
│  5. Python Judge TEST_MODE bypass — disables ALL HMAC validation           │
│  6. Python Judge hardcoded SECRET_KEY — forgeable signatures              │
│  7. Python sockets 0666 — world-writable, local spoofing                   │
│                                                                             │
│  8 of 17 CRITICAL vulnerabilities are in the authority chain itself.      │
└─────────────────────────────────────────────────────────────────────────────┘
```

---

## 2. AUTHORITY BOUNDARY VIOLATIONS

| ID | Violation | Component | Location | Evidence |
|------|-----------|-----------|----------|----------|
| AB-001 | JudgeBridge not wired — Python Judge HMAC authority disconnected from C++ LawGic | `src/daemon/sovereign_daemon.cpp` | `grep judge_bridge` returns NO results — JudgeBridge created but never called |
| BZ-002 | ERMBridge FAIL-OPEN mock — returns `passed:true` when ERM unreachable | `src/integration/erm_bridge.cpp:157` | `return "{\"score\":0.90,\"passed\":true}"` |
| BZ-003 | GreenLightTrigger War Mode bypass — bypasses ALL validation | `src/integration/green_light_trigger.cpp:173-179` | `if (war_mode_) { ... bypass ... }` |
| BZ-004 | Python Judge TEST_MODE bypass — disables ALL HMAC validation | `python/sovereign/judge_server.py:26,150` | `TEST_MODE = os.environ.get('SOVEREIGN_TEST_MODE', '0') == '1'` |
| BZ-005 | Python Judge hardcoded SECRET_KEY | `python/sovereign/judge_server.py:23` | `SECRET_KEY = b"SOVEREIGN_JUDGE_MASTER_KEY_CHANGE_IN_PRODUCTION"` |
| BZ-006 | Python sockets world-writable (0666) | `judge_server.py:47`, `erm_server.py:51` | `os.chmod(self.socket_path, 0o666)` |
| BZ-007 | D3 ExecutorNode XOR vs HMAC mismatch | `src/sectors/s5_executor/executor_node.cpp:79-87` | `expected_signature[i] = witness_a.undisputed_coin[i] ^ witness_b.challenge_hash[i]` |
| BZ-008 | Room 3 override only checks `auth_token.empty()` | `src/rooms/room3_retribution/room_core.cpp:665-674` | No HMAC, no replay, no scope validation |
| BZ-009 | Justice Log uses `std::hash` not HMAC-SHA256 | `src/rooms/room2_lawgic/room_core.cpp:924-950` | `std::hash<std::string> hasher` |
| BZ-010 | 5/6 rooms not linked in daemon | `src/daemon/CMakeLists.txt` | Only room2_lawgic.cpp included; rooms 0,1,3,4,5 missing |
| BZ-011 | All cross-division adapters are STUBs | `dashboard/flow_server.py:55-60,474,488` | `peu.PEUAdapterType.STUB`, `"triage_adapter.cpp (SIMULATED)"`, `"fc_flow_adapter.cpp (fallback)"` |

---

## 7. AUTHORITY SEPARATION ANALYSIS

| Authority Type | Current Holder | Should Hold | Gap | Evidence |
|----------------|---------------|-------------|-------|
| Green Light Issuance | LawGic (Room 2) | LawGic (Room 2) | ✅ Correct |
| Warrant Issuance | LawGic (Room 2) | LawGic (Room 2) | ✅ Correct |
| 3FA Validation | LawGic (boolean-only) | LawGic (cryptographic) | ⚠️ Boolean only, no HMAC |
| Token Validation | PredatorGate | PredatorGate | ✅ Correct |
| Evidence Scoring | ERM | ERM | ✅ Correct |
| Enforcement Execution | Buzzkill | Buzzkill | ✅ Correct but depends on broken ERMBridge |
| Boot Key Generation | ScrambleBoot | ScrambleBoot | ✅ Correct |
| Cross-division Adapters | All STUBs | Real implementations | ❌ All stubs |

---

## 8. CONCLUSION

The authority chain in Sovereign_PEU `main` is **fragmented and incomplete**. While individual components (LawGic, PredatorGate, TokenEngine, ERM, Buzzkill, ScrambleBoot, UnixRelay) are implemented and compiled, the critical integration points are broken:

1. **JudgeBridge** — built but never called in daemon
2. **ERMBridge** — FAIL-OPEN mock returns `passed:true`
3. **GreenLightTrigger** — War Mode bypasses all validation
4. **AuthFlow** — callbacks for Rooms 1,3,4,5 unwired
5. **Rooms 0,1,3,4,5** — not linked in daemon
6. **Python Judge** — TEST_MODE bypass, hardcoded key, world-writable socket

The authority chain is **broken at multiple points** and cannot function as a complete authority chain without addressing all 17 blockers identified in the Branch Verification Register.

---

**Document Complete**: W4_P1_002_CAH_AUTHORITY_BOUNDARY.md  
**Classification**: FOUNDER EYES ONLY  
**Status**: COMPLETE — Authority Boundary Analysis  
**Authority**: Founder — Sole Final Decision-Maker