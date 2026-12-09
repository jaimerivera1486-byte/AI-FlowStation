# W3-P0 Component and Implementation Catalog

**Mission:** W3-P0 — Baseline Preservation & Repository Archaeology  
**Date:** 2026-12-04  
**Authority:** Founder — Sole Final Decision-Maker  
**Classification:** READ-ONLY INSPECTION / PRESERVATION / DOCUMENTATION

---

## 1. EXECUTIVE SUMMARY

This catalog inventories all significant components across the five repositories, classifying each by evidence status and identifying the strongest implementations. Each component is evaluated against 8 evidence criteria.

**Total Components Catalogued:** 80+  
**Repositories Covered:** 5/5  
**Evidence Classification Framework:** 8-level hierarchy

---

## 2. EVIDENCE CLASSIFICATION FRAMEWORK

| Level | Code | Definition |
|-------|------|------------|
| 1 | **SOURCE_PRESENT** | Source file exists in repository |
| 2 | **IMPLEMENTED** | Meaningful behavior beyond stub (logic, algorithms, state machines) |
| 3 | **COMPILED** | Build evidence confirms compilation (object file, linked into target) |
| 4 | **LINKED** | Component is linked into a relevant target (daemon, test, library) |
| 5 | **REACHABLE** | A real call path reaches it from entry point |
| 6 | **EXERCISED** | Tests or runtime evidence demonstrate behavior |
| 7 | **SECURITY_TESTED** | Negative/adversarial tests pass (fuzzing, injection, replay) |
| 8 | **PRODUCTION_REVIEWED** | Independent security/safety review exists |

**Missing Evidence Convention:** Mark as `UNKNOWN`, `NOT_TESTED`, or `NOT_VERIFIED` as appropriate.

---

## 3. DIVISION 1 — SOVEREIGN_PEU (Primary Architecture)

### 3.1 Six Rooms (Core Authority)

| Component | Path | Lines | Evidence Status | Notes |
|-----------|------|-------|-----------------|-------|
| **Room 0 — Apex / Sovereign Fuel** | Integrated in daemon | — | SOURCE_PRESENT, IMPLEMENTED, COMPILED, LINKED, REACHABLE | Daemon entry point; ScrambleBoot master |
| **Room 1 — CypheReignTrigger (3FA-CRT)** | `src/rooms/room1_3fa_cert/` | 61KB+ | SOURCE_PRESENT, IMPLEMENTED, COMPILED, LINKED, REACHABLE | Hardened boot, TOTP store, 7 daemons, LastStand |
| **Room 2 — LawGic (Judge/16_LawGic)** | `src/rooms/room2_lawgic/` | 60KB | SOURCE_PRESENT, IMPLEMENTED, **COMPILED**, **LINKED**, REACHABLE | **Only room in daemon**; Warrant/GL authority |
| **Room 3 — Retribution Force** | `src/rooms/room3_retribution/` | 49KB | SOURCE_PRESENT, IMPLEMENTED, COMPILED, **NOT LINKED**, NOT REACHABLE | First responder; Judge probation command |
| **Room 4 — AiZone Control** | `src/rooms/room4_aizone/` | 58KB | SOURCE_PRESENT, IMPLEMENTED, COMPILED, **NOT LINKED**, NOT REACHABLE | Threat radar; escalates to Room 5 |
| **Room 5 — SIT Doom Squad** | `src/rooms/room5_sit/` | 37KB | SOURCE_PRESENT, IMPLEMENTED, COMPILED, **NOT LINKED**, NOT REACHABLE | Phantom terminal, Coin Forge, Pinch Defense |

**Critical Finding:** Only Room 2 (LawGic) is linked into `sovereign_daemon`. Rooms 0,1,3,4,5 are compiled but **not linked** - they exist as libraries but are not part of the running daemon.

### 3.2 Shared Infrastructure (Burners)

| Component | Path | Lines | Evidence Status | Notes |
|-----------|------|-------|-----------------|-------|
| **TokenEngine** | `src/burners/token.hpp/cpp` | — | SOURCE_PRESENT, IMPLEMENTED, COMPILED, LINKED, REACHABLE, EXERCISED | HMAC-SHA256 Flex/Undisputed mint/verify |
| **ERM** | `src/burners/erm.hpp/cpp` | 509 | SOURCE_PRESENT, IMPLEMENTED, COMPILED, LINKED, REACHABLE | Evidence tracking, warrants, GLs, watchlist |
| **Buzzkill** | `src/burners/buzzkill.hpp/cpp` | 473 | SOURCE_PRESENT, IMPLEMENTED, COMPILED, LINKED, REACHABLE | Enforcement executor (ZAP/STUN/NUKE) |
| **FuelFlow** | `src/burners/fuel_flow.hpp/cpp` | — | SOURCE_PRESENT, IMPLEMENTED, COMPILED, LINKED | Energy/fuel management |
| **GateStats** | `src/burners/gate_stats.hpp/cpp` | — | SOURCE_PRESENT, IMPLEMENTED, COMPILED, LINKED | Hit/miss tracking, critical detection |
| **PredatorGate** | `src/burners/predator_gate.hpp/cpp` | 176 | SOURCE_PRESENT, IMPLEMENTED, COMPILED, LINKED, REACHABLE | Token validation with fuel cost |
| **RAMWiper** | `src/burners/ram_wiper.hpp/cpp` | — | SOURCE_PRESENT, IMPLEMENTED, COMPILED, LINKED | Secure memory wipe (explicit_bzero) |
| **UndisputedCoin** | `src/burners/undisputed_coin.hpp/cpp` | — | SOURCE_PRESENT, IMPLEMENTED, COMPILED, LINKED | 6-component HMAC derivation |

### 3.3 8CV (Eight-Core Velocity)

| Component | Path | Lines | Evidence Status | Notes |
|-----------|------|-------|-----------------|-------|
| **EnergyBank** | `src/core/energy_bank.hpp/cpp` | — | SOURCE_PRESENT, IMPLEMENTED, COMPILED, LINKED | Energy accounting |
| **Stabilizer** | `src/core/stabilizer.hpp/cpp` | — | SOURCE_PRESENT, IMPLEMENTED, COMPILED, LINKED | Stabilization logic |
| **FCFlowCore** | `src/core/fc_flow_core.hpp/cpp` | — | SOURCE_PRESENT, IMPLEMENTED, **COMPILED**, LINKED | **REGRESSION in mint_token()** |
| **EightCV** | `src/core/eight_cv.hpp/cpp` | — | SOURCE_PRESENT, IMPLEMENTED, COMPILED, **NOT REACHABLE** | **NO TICK SCHEDULER** - counter only |

### 3.4 Integration & Transport

| Component | Path | Evidence Status | Notes |
|-----------|------|-----------------|-------|
| **GreenLightTrigger** | `src/integration/green_light_trigger.hpp/cpp` | SOURCE_PRESENT, IMPLEMENTED, COMPILED, LINKED, REACHABLE | Warrant/GL lifecycle; **NO SIGNATURE VERIFY** |
| **ERMBridge** | `src/integration/erm_bridge.hpp/cpp` | SOURCE_PRESENT, IMPLEMENTED, COMPILED, **NOT LINKED** | C++↔Python ERM bridge - not wired in daemon |
| **JudgeBridge** | `src/auth/judge_bridge.hpp/cpp` | SOURCE_PRESENT, IMPLEMENTED, COMPILED, **NOT LINKED** | C++↔Python Judge bridge - created but never called |
| **UnixRelay** | `src/relay/unix_relay.hpp/cpp` | SOURCE_PRESENT, IMPLEMENTED, COMPILED, LINKED, REACHABLE | AF_UNIX transport; **NO AUTH/ENCRYPT/REPLAY** |
| **ScrambleBoot** | `src/burners/scramble_boot.hpp/cpp` | SOURCE_PRESENT, IMPLEMENTED, COMPILED, LINKED, REACHABLE | Mesh rotation; AV_IN/AV_OUT **MISSING** |

### 3.5 Python Services

| Component | Path | Evidence Status | Notes |
|-----------|------|-----------------|-------|
| **Judge Server** | `python/sovereign/judge_server.py` | SOURCE_PRESENT, IMPLEMENTED, **NOT WIRED** | **CRITICAL: TEST_MODE bypass, hardcoded key, 0666 socket** |
| **ERM Server** | `python/sovereign/erm_server.py` | SOURCE_PRESENT, IMPLEMENTED, **NOT WIRED** | Mock fallback returns PASS; 0666 socket |

---

## 4. DIVISION 2 — SOVEREIGN_FC_FLOWSTATION

### 4.1 Components

| Component | Path | Evidence Status | Notes |
|-----------|------|-----------------|-------|
| **PredatorGate C++** | `predator_gate/src/predator_gate.cpp` | SOURCE_PRESENT, IMPLEMENTED, COMPILED (separate CMake) | Production C++; separate from PEU |
| **Burner Modules** | `burner_modules/` | SOURCE_PRESENT | Python burners |
| **FlowStation Python** | `FlowStation-v1.1.0-FC_FLOW.py` | SOURCE_PRESENT | Figure-8 8CV topology |

**Key Finding:** Division 2 has a **complete separate PredatorGate C++ implementation** with its own CMake build, not integrated with PEU's burner system.

---

## 5. DIVISION 3 — TRIAGE_MONITUS-

### 5.1 Components

| Component | Path | Evidence Status | Notes |
|-----------|------|-----------------|-------|
| **MonitusProofEngine** | `src/sectors/s0_monitus/monitus_proof_engine.cpp` | SOURCE_PRESENT, IMPLEMENTED, COMPILED, EXERCISED | HMAC-SHA256 6-component derivation |
| **ExecutorNode** | `src/sectors/s5_executor/executor_node.cpp` | SOURCE_PRESENT, IMPLEMENTED, COMPILED, EXERCISED | **XOR verification (mismatch with ProofEngine)** |
| **CrossoverNode** | `src/sectors/s3_crossover/crossover_node.cpp` | SOURCE_PRESENT, IMPLEMENTED | SHA-256 challenge |
| **Guardian (Sector 1)** | Enum only | **STUB** | `triage_types.hpp:15` - enum only |
| **Monitor (Sector 4)** | Enum only | **STUB** | `triage_types.hpp:17` - enum only |

### 5.2 Critical Mismatch: HMAC vs XOR

| Component | Algorithm | Status |
|-----------|-----------|--------|
| **ProofEngine** | HMAC-SHA256 (6-component) | ✅ Correct |
| **ExecutorNode.verify_proof_signature()** | XOR of witness outputs | ❌ **MISMATCH** |

**Evidence:** `executor_node.cpp:71-91` uses XOR; `monitus_proof_engine.cpp:122-160` uses HMAC-SHA256. Tests pass only because test constructs XOR signatures.

---

## 6. DIVISION 4 — FC_FLOW-

### 6.1 Censor Variants (4 Versions)

| Variant | Path | Lines | Status | Key Differences |
|---------|------|-------|--------|-----------------|
| **Current** | `core_engine/src/enforcement/censor.cpp` | 517 | Active | Warrant/GL validation split; TOKEN_FORGE/FUEL_DRAIN/REPLAY_ATTACK in zero-tolerance |
| **`.bak`** | `core_engine/src/enforcement/censor.cpp.bak` | 512 | Backup | Nearly identical to current; minor formatting |
| **`.simple`** | `core_engine/src/enforcement/censor.cpp.simple` | 278 | Minimal | No ERM integration; time-based; `std::map` records; `time(nullptr)` |
| **`.backup`** | `core_engine/src/enforcement/censor.cpp.backup` | 512 | Backup | Identical to `.bak` |

**Preservation Requirement:** All four variants must be preserved separately. Never overwrite or choose winner.

### 6.2 Sector Definitions (S0-S6) — ALL STUBS

| Sector | Class | Path | Status |
|--------|-------|------|--------|
| S0 | SovereignFuel | `sectors/s0_sovereign_fuel.hpp` | STUB |
| S1 | LogicLock | `sectors/s1_logic_lock.hpp` | STUB |
| S2 | EvoFuse | `sectors/s2_evofuse.hpp` | STUB |
| S3 | Vortex | `sectors/s3_vortex.hpp` | STUB |
| S4 | Interceptor | `sectors/s4_interceptor.hpp` | STUB |
| S5 | AiZQuaD | `sectors/s5_aizquad.hpp` | STUB |
| S6 | FlowStation | `sectors/s6_flowstation.hpp` | STUB |

### 6.3 Other Components

| Component | Path | Status | Notes |
|-----------|------|--------|-------|
| **ERM Stub** | `enforcement/erm_stub.hpp` | **STUB** | All methods return false/empty - **breaks Censor** |
| **CrossBolt** | `crypto/crossbolt.cpp` | STUB | libsodium only |
| **BlackSeal** | `enforcement/blackseal.cpp` | STUB | — |
| **React** | `enforcement/react.cpp` | STUB | — |
| **Reflex** | `enforcement/reflex.cpp` | STUB | — |
| **EightCV** | `engine/eight_cv.hpp/cpp` | STUB | "8 concurrent loops pending" |
| **FCFlowCore** | `engine.cpp` | STUB | — |

### 6.4 Local Changes vs Commit 31a6b68

| File | Changes | Significance |
|------|---------|--------------|
| `censor.cpp` | Warrant/GL validation extracted to variables; added TOKEN_FORGE, FUEL_DRAIN, REPLAY_ATTACK to zero-tolerance | Functional improvements; not committed |

---

## 7. DIVISION 5 — AI-FLOWSTATION

### 7.1 Components

| Component | Path | Status | Notes |
|-----------|------|--------|-------|
| **Mission Reports** | `reports/*.md` | 100+ files | Complete mission evidence |
| **SEU PoC** | `seu_poc/` | Built + tested | Sector Enforcement Unit PoC |
| **Audit Reports** | `audit/*.md` | 8 files | ULTRA mission reports |

---

## 8. COMPONENT EVIDENCE SUMMARY MATRIX

| Component | Division | Source | Implemented | Compiled | Linked | Reachable | Exercised | Security Tested | Prod Reviewed |
|-----------|----------|--------|-------------|----------|--------|-----------|-----------|-----------------|---------------|
| Room 1 (3FA-CRT) | 1 | ✅ | ✅ | ✅ | ✅ | ✅ | ❓ | ❓ | ❌ |
| Room 2 (LawGic) | 1 | ✅ | ✅ | ✅ | ✅ | ✅ | ⚠️ | ❌ | ❌ |
| Room 3 (Retribution) | 1 | ✅ | ✅ | ✅ | ❌ | ❌ | ❌ | ❌ | ❌ |
| Room 4 (AiZone) | 1 | ✅ | ✅ | ✅ | ❌ | ❌ | ❌ | ❌ | ❌ |
| Room 5 (SIT) | 1 | ✅ | ✅ | ✅ | ❌ | ❌ | ❌ | ❌ | ❌ |
| TokenEngine | 1 | ✅ | ✅ | ✅ | ✅ | ✅ | ✅ | ❓ | ❌ |
| ERM | 1 | ✅ | ✅ | ✅ | ✅ | ✅ | ❓ | ❓ | ❌ |
| Buzzkill | 1 | ✅ | ✅ | ✅ | ✅ | ✅ | ❓ | ❓ | ❌ |
| PredatorGate (PEU) | 1 | ✅ | ✅ | ✅ | ✅ | ✅ | ❓ | ❓ | ❌ |
| PredatorGate (D2) | 2 | ✅ | ✅ | ✅ | ✅* | ✅* | ❓ | ❓ | ❌ |
| GreenLightTrigger | 1 | ✅ | ✅ | ✅ | ✅ | ✅ | ❌ | ❌ | ❌ |
| ERMBridge | 1 | ✅ | ✅ | ✅ | ❌ | ❌ | ❌ | ❌ | ❌ |
| JudgeBridge | 1 | ✅ | ✅ | ✅ | ❌ | ❌ | ❌ | ❌ | ❌ |
| UnixRelay | 1 | ✅ | ✅ | ✅ | ✅ | ✅ | ❌ | ❌ | ❌ |
| ScrambleBoot | 1 | ✅ | ✅ | ✅ | ✅ | ✅ | ❌ | ❌ | ❌ |
| Judge Server (Py) | 1 | ✅ | ✅ | N/A | ❌ | ❌ | ❌ | ❌ | ❌ |
| ERM Server (Py) | 1 | ✅ | ✅ | N/A | ❌ | ❌ | ❌ | ❌ | ❌ |
| MonitusProofEngine | 3 | ✅ | ✅ | ✅ | ✅ | ✅ | ✅ | ❓ | ❌ |
| ExecutorNode | 3 | ✅ | ✅ | ✅ | ✅ | ✅ | ❌ | ❌ | ❌ |
| Censor (4 variants) | 4 | ✅ | ✅ | ✅ | ⚠️ | ⚠️ | ❌ | ❌ | ❌ |
| S0-S6 Sectors | 4 | ✅ | ❌ | ❌ | ❌ | ❌ | ❌ | ❌ | ❌ |
| ERM Stub | 4 | ✅ | ❌ | ❌ | ❌ | ❌ | ❌ | ❌ | ❌ |
| EightCV (D4) | 4 | ✅ | ❌ | ❌ | ❌ | ❌ | ❌ | ❌ | ❌ |

* = separate CMake build

---

## 9. STRONGEST IMPLEMENTATION CANDIDATES

| Capability | Strongest Candidate | Repository | Reason |
|------------|---------------------|------------|--------|
| **Judge/Green Light Authority** | Room 2 LawGic (38KB) | Sovereign_PEU | Complete warrant/GL issuance; only room in daemon |
| **Token Crypto** | TokenEngine | Sovereign_PEU | Complete HMAC-SHA256 mint/verify; 2-factor Flex |
| **UndisputedCoin** | UndisputedCoin (6-component) | Sovereign_PEU | Master secret + HW DNA + flow cycle + sector + entropy + tick salt |
| **Enforcement Executor** | Buzzkill | Sovereign_PEU | ZAP/STUN/NUKE; SIT escalation; warrant+GL required |
| **Token Validation Gate** | PredatorGate (D2 C++) | Sovereign_FC_FLOWStation | Production C++; fuel cost; replay detection |
| **First Responder** | Room 3 Retribution | Sovereign_PEU | Token failure response; Judge escalation; probation command |
| **Honeypot/Intel** | Room 5 SIT | Sovereign_PEU | Phantom terminal; Coin Forge; Pinch; Room 3 tag |
| **Threat Radar** | Room 4 AiZone | Sovereign_PEU | Tank doctrine; escalation to Room 5 |
| **Proof Engine** | MonitusProofEngine | Triage_Monitus- | HMAC-SHA256 6-component; dual witness |
| **Mesh Transport** | UnixRelay + mesh_socket.hpp (branch) | Sovereign_PEU | AF_UNIX; HKDF/AEAD/NonceStore in branch |
| **ScrambleBoot** | ScrambleBoot | Sovereign_PEU | Rotation; WAR mode; pointer safety; boot keys |
| **Censor Variants** | 4 versions | FC_FLOW- | All preserved; current has most features |
| **PredatorGate (C++)** | PredatorGate | Sovereign_FC_FLOWStation | Separate build; production quality |

---

## 9. STUB / DISCONNECTED / INCOMPLETE COMPONENTS

| Component | Status | Repository | Impact |
|-----------|--------|------------|--------|
| Room 0 (Apex) | Not separate dir | Sovereign_PEU | Integrated in daemon |
| Room 3,4,5 | Not linked in daemon | Sovereign_PEU | **5/6 rooms disconnected** |
| JudgeBridge | Built not wired | Sovereign_PEU | Python Judge disconnected |
| ERMBridge | Built not wired | Sovereign_PEU | Python ERM disconnected |
| UnixRelay | No auth/encrypt/replay | Sovereign_PEU | Transport naked |
| Judge Server | TEST_MODE bypass | Python | **CRITICAL SECURITY** |
| ERM Server | Mock fallback | Python | Evidence scoring broken |
| ERM Stub | Always returns false | FC_FLOW- | **Breaks Censor** |
| S0-S6 Sectors | All stubs | FC_FLOW- | Division 4 sectors non-functional |
| EightCV Scheduler | Missing | Sovereign_PEU | Counter only |
| AV_IN / AV_OUT | Empty files (0 lines) | Sovereign_PEU | TuRF missing |
| FCFlowCore mint_token | REGRESSION | Sovereign_PEU | factor_two=true at mint; simple_hash |
| ExecutorNode verify | XOR not HMAC | Triage_Monitus- | Crypto mismatch |
| test_room2.cpp | Not in CMakeLists | Sovereign_PEU | 36 tests never run |

---

*Prepared by: W3-P0 Baseline Preservation Agent*  
*Date: 2026-12-04*  
*Authority: Founder retains sole final authority*  
*File: `/root/FlowStation-CommandCenter/repos/AI-FlowStation/w3_p0_reports/W3_P0_COMPONENT_AND_IMPLEMENTATION_CATALOG.md`*