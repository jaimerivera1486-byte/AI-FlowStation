# W3-P0 Missing Evidence and Uncertainty Register

**Mission:** W3-P0 — Baseline Preservation & Repository Archaeology  
**Date:** 2026-12-04  
**Authority:** Founder — Sole Final Decision-Maker  
**Classification:** READ-ONLY INSPECTION / PRESERVATION / DOCUMENTATION

---

## 1. EXECUTIVE SUMMARY

This register documents all missing evidence, unverified claims, contradictions, and uncertainties discovered during the baseline inspection. Each entry includes the claim, source, evidence status, and resolution requirements.

**Total Uncertainties Registered:** 35+

---

## 2. MISSING SOURCE EVIDENCE

### 2.1 Sovereign_PEU (Division 1)

| Missing Evidence | Expected Location | Status | Impact |
|------------------|-------------------|--------|--------|
| Room 0 separate implementation | `src/rooms/room0_*/` | **NOT FOUND** | Room 0 integrated in daemon; no separate room_core |
| Room 2 LawGic test execution | `tests/test_room2.cpp` | **SOURCE PRESENT, NOT TESTED** | 36 tests exist but not in CMakeLists (local fix) |
| JudgeBridge runtime integration | `src/auth/judge_bridge.cpp` | **SOURCE PRESENT, NOT WIRED** | Python Judge disconnected |
| ERMBridge runtime integration | `src/integration/erm_bridge.cpp` | **SOURCE PRESENT, NOT WIRED** | Python ERM disconnected |
| UnixRelay auth/encrypt/replay | `src/relay/unix_relay.cpp` | **NOT IMPLEMENTED** | Transport naked |
| mesh/socket-layer integration | Branch `mesh/socket-layer` | **BRANCH DIVERGENT** | HKDF/AEAD/NonceStore not in main |
| AV_IN implementation | `src/core/av_in.cpp` | **EMPTY FILE (0 lines)** | TuRF Sector Zero missing |
| AV_OUT implementation | `src/core/av_out.cpp` | **EMPTY FILE (0 lines)** | Recovery orchestration missing |
| 8CV Tick Scheduler | `src/core/eight_cv.cpp` | **NOT IMPLEMENTED** | Counter only; no 8-core loops |
| test_room2.cpp in CMakeLists | `tests/CMakeLists.txt` | **LOCAL FIX ONLY** | 36 tests never run |
| feature/rebrand LawGic deletion | Branch `feature/rebrand` | **ARCHIVED NOT MERGED** | 38KB LawGic deleted |

### 2.2 Sovereign_FC_FLOWStation (Division 2)

| Missing Evidence | Expected Location | Status | Impact |
|------------------|-------------------|--------|--------|
| Rooms 1,3,4,5 implementations | `src/rooms/room*_*/` | **DELETED** in organize-files | 4 of 6 rooms gone |
| PredatorGate C++ integration | `predator_gate/` | **SEPARATE BUILD** | Not integrated with PEU |
| Figure-8 8CV topology | `FlowStation-v1.1.0-FC_FLOW.py` | **PYTHON ONLY** | Not in C++ |
| Burner modules | `burner_modules/` | **PYTHON** | Not in C++ |
| Organized-files deletions | Commit `45f5972` | **MERGED** | Build system + AiZQuad deleted |

### 2.3 Triage_Monitus- (Division 3)

| Missing Evidence | Expected Location | Status | Impact |
|------------------|-------------------|--------|--------|
| Sector 1 (Guardian) implementation | `src/sectors/s1_guardian/` | **STUB** (enum only) | Authority management missing |
| Sector 4 (Monitor) implementation | `src/sectors/s4_monitor/` | **STUB** (enum only) | Vitals monitoring missing |
| HMAC vs XOR resolution | `executor_node.cpp` vs `monitus_proof_engine.cpp` | **CONTRADICTION** | Crypto mismatch |
| Dual Lock test coverage | Tests | **UNVERIFIED** | 2-of-2 witness not tested |
| 8CV timing implementation | Sector 0 | **CLAIMED NOT IMPLEMENTED** | 3.7Hz heartbeat missing |

### 2.4 FC_FLOW- (Division 4)

| Missing Evidence | Expected Location | Status | Impact |
|------------------|-------------------|--------|--------|
| S0-S6 sector implementations | `sectors/s*.hpp` | **ALL STUBS** | Division 4 non-functional |
| ERM real implementation | `enforcement/erm_stub.hpp` | **STUB** | Breaks Censor |
| EightCV 8-core loops | `engine.cpp` | **STUB** | "8 concurrent loops pending" |
| BlackSeal implementation | `enforcement/blackseal.cpp` | **STUB** | Advanced enforcement missing |
| React implementation | `enforcement/react.cpp` | **STUB** | Advanced enforcement missing |
| Reflex implementation | `enforcement/reflex.cpp` | **STUB** | Advanced enforcement missing |
| CrossBolt full implementation | `crypto/crossbolt.cpp` | **STUB** | libsodium only |
| Censor.cpp.simple vs censor.cpp | Both in enforcement/ | **DIVERGENT** | Two architectures |
| ERM stub replacement | `erm_stub.hpp` | **NOT DONE** | Censor non-functional |

### 2.5 AI-FlowStation (Division 5)

| Missing Evidence | Expected Location | Status | Impact |
|------------------|-------------------|--------|--------|
| SEU PoC integration tests | `seu_poc/` | **BUILT NOT TESTED** | PoC built but not validated |
| MexiFLOW Industrial config | `mexiflow_industrial/` | **UNTRACKED** | Industrial config missing |
| Hardware procurement status | `OP-03_HARDWARE_WORKSTATION_SPONSORSHIP_SHORTLIST.md` | **DOCUMENTED NOT EXECUTED** | 2 ARM64 + 1 GPU pending |

---

## 3. UNVERIFIED CLAIMS

### 3.1 Performance Claims

| Claim | Source | Evidence Status | Required Validation |
|-------|--------|-----------------|---------------------|
| "8CV: 8 concurrent encode/decode loops at 3.7Hz heartbeat" | `eight_cv.hpp:4` | **NO SCHEDULER** | Run tick loop; measure frequency |
| "Zero heap allocation in tick loop" | `eight_cv.hpp:4` | **NO TICK LOOP** | Memory profile during operation |
| "900,867 attacks blocked (100% success)" | Triage_Monitus- `87bcda5` | **NO ARTIFACTS** | Reproduce torture test |
| "20-second torture test" | Triage_Monitus- `87bcda5` | **NO ARTIFACTS** | Reproduce with attack suite |
| "All tests passing (6/6)" | Triage_Monitus- `e284ce6` | **NOT RUN** | Execute test suite |
| "Better than SIGKILL" | Buzzkill/Censor | **PARTIAL** | Requires warrant+GL |

### 3.2 Security Claims

| Claim | Source | Evidence Status | Required Validation |
|-------|--------|-----------------|---------------------|
| "TEST_MODE for development only" | `judge_server.py:26` | **FALSE** - `SOVEREIGN_TEST_MODE=1` enables in prod | Remove TEST_MODE |
| "EvoFuse = AI Fusion Hub" | D2/D4 docs | **3 DIFFERENT MEANINGS** | Document/rename |
| "Room 2 = LawGic/Judge" | PEU main | **CONTRADICTED** | 3 variants exist |
| "8CV 8-core velocity" | Multiple | **COUNTER ONLY** | Implement scheduler |
| "Dual Lock enforced" | Triage_Monitus | **XOR NOT HMAC** | Fix ExecutorNode |

---

## 4. CONTRADICTIONS

### 4.1 Naming Collisions

| Name | Meaning 1 | Meaning 2 | Meaning 3 | Division(s) |
|------|-----------|-----------|-----------|-------------|
| **EvoFuse** | D1: LawGic stub (93 lines) | D2: 8CV Hub (Figure-8) | D4: Judge stub (23 lines) | D1, D2, D4 |
| **Room 2** | D1: LawGic/Judge | D2: EvoFuse (Hub) | D3: Crossover | D4: EvoFuse stub | D1, D2, D3, D4 |
| **Room 0** | D1: Apex/Sovereign Fuel | D2: SovereignFuel | D3: Monitus | D4: SovereignFuel | D1, D2, D3, D4 |
| **Room 1** | D1: 3FA-CRT | D2: LogicLock (DEL) | D3: Guardian (STUB) | D4: LogicLock | D1, D2, D3, D4 |
| **Room 3** | D1: Retribution | D2: Pass Patrol (DEL) | D3: Crossover | D4: Vortex | D1, D2, D3, D4 |
| **Room 4** | D1: AiZone | D2: FlowControl (DEL) | D3: Monitor (STUB) | D4: Interceptor | D1, D2, D3, D4 |
| **Room 5** | D1: SIT Doom Squad | D2: AiZquad (DEL) | D3: Executor | D4: AiZQuaD | D1, D2, D3, D4 |
| **8CV** | D1: Counter only | D2: Figure-8 dual-loop | D3: 8CV timing | D4: STUB | D1, D2, D3, D4 |

### 4.2 Crypto Contradictions

| Component | Algorithm A | Algorithm B | Location |
|-----------|-------------|-------------|----------|
| **ExecutorNode** | XOR verification | HMAC-SHA256 (ProofEngine) | Triage_Monitus- |
| **FCFlowCore.mint_token()** | `simple_hash()` deterministic | HMAC-SHA256 (TokenEngine) | Sovereign_PEU |
| **UndisputedCoin** | 6-component HMAC (main) | EVP_MAC (feature/rebrand) | libsodium (D4) | 3 variants |
| **Censor.zero_tolerance** | 4 incidents (bak) | 7 incidents (current) | FC_FLOW- |

### 4.3 Architecture Contradictions

| Aspect | Claim A | Claim B | Evidence |
|--------|---------|---------|----------|
| **Room 2 Authority** | Sole Green Light Authority (PEU main) | EvoFuse is Judge (D2) | 3 different "Room 2" |
| **EvoFuse Role** | LawGic replacement (D1 rebrand) | 8CV Hub (D2) | Judge stub (D4) | 3 implementations |
| **8CV Implementation** | 8-core at 3.7Hz (README) | Counter only (code) | No scheduler |
| **ERM in D4** | Censor requires ERM | ERM is stub (always false) | Censor non-functional |
| **Judge Bridge** | Exists in code | Not wired in daemon | Python Judge disconnected |

---

## 5. UNCERTAINTIES REQUIRING FOUNDER DECISION

| Uncertainty | Options | Recommendation |
|-------------|---------|----------------|
| **feature/rebrand branch** | Archive / Merge / Discard | **Archive** - Preserves deleted LawGic; too divergent to merge |
| **mesh/socket-layer branch** | Archive / Merge / Discard | **Archive** - Transport enhancements valuable; daemon missing |
| **organize-files branch** | Already merged | **Archive** - Preserves deleted build system |
| **EvoFuse naming** | Rename D1 stub / Rename D2 Hub / Rename D4 stub | **Rename all three** - Document each |
| **Room numbering** | Standardize across divisions | **Document mapping** - 4 different meanings per room |
| **ERM stub in D4** | Replace with real ERM / Keep stub | **Replace** - Censor non-functional |
| **ExecutorNode crypto** | Fix XOR→HMAC / Keep XOR | **Fix to HMAC** - Align with ProofEngine |
| **test_room2.cpp** | Add to CMakeLists / Keep excluded | **Add** - 36 tests restore LawGic coverage |
| **Python Judge TEST_MODE** | Remove / Keep with warning | **Remove** - Critical security hole |
| **8CV Scheduler** | Implement / Keep counter | **Implement** - Core architecture claim |

---

## 6. EVIDENCE GAPS BY EVIDENCE CLASSIFICATION

| Classification | Components | Count |
|----------------|------------|-------|
| **SOURCE_PRESENT only** | S0-S6 sectors (D4), ERM stub, BlackSeal, React, Reflex, CrossBolt, EightCV (D4) | 10+ |
| **IMPLEMENTED not COMPILED** | None (all source compiles) | 0 |
| **COMPILED not LINKED** | Rooms 1,3,4,5 (PEU), JudgeBridge, ERMBridge, D2 PredatorGate | 7+ |
| **LINKED not REACHABLE** | Rooms 1,3,4,5 (linked in lib but not daemon) | 4 |
| **REACHABLE not EXERCISED** | LawGic 3FA crypto, UnixRelay auth, ERMBridge | 3+ |
| **EXERCISED not SECURITY_TESTED** | TokenEngine, Buzzkill, PredatorGate | 3+ |
| **SECURITY_TESTED not PROD_REVIEWED** | All components | All |

---

## 7. FOUNDER DECISIONS REQUIRED (FD-*)

| Decision ID | Decision | Options | Urgency |
|-------------|----------|---------|---------|
| FD-001 | Archive feature/rebrand? | Archive / Merge / Discard | IMMEDIATE |
| FD-002 | Archive mesh/socket-layer? | Archive / Merge / Discard | IMMEDIATE |
| FD-003 | Archive organize-files? | Archive (already merged) | IMMEDIATE |
| FD-004 | Commit test_room2 CMakeLists fix? | Yes / No | IMMEDIATE |
| FD-005 | Commit censor.cpp local changes? | Yes / No | IMMEDIATE |
| FD-006 | Remove Python Judge TEST_MODE? | Yes / No | IMMEDIATE |
| FD-007 | Archive dangerous branches? | Archive / Keep | IMMEDIATE |
| FD-008 | Hardware procurement (2 ARM64 + 1 GPU)? | Approve / Defer | HIGH |
| FD-009 | EvoFuse rename strategy? | Rename all / Document / Defer | HIGH |
| FD-010 | Room numbering standardization? | Standardize / Map / Defer | HIGH |
| FD-011 | Replace D4 ERM stub? | Yes / No | HIGH |
| FD-012 | Fix ExecutorNode XOR→HMAC? | Yes / No | HIGH |
| FD-013 | Implement 8CV Tick Scheduler? | Yes / No | HIGH |
| FD-014 | Implement AV_IN / AV_OUT? | Yes / No | HIGH |
| FD-015 | Link all 6 rooms in daemon? | Yes / No | HIGH |

---

## 8. CONCLUSION

**Total Missing Evidence Items:** 40+  
**Total Unverified Claims:** 15+  
**Total Contradictions:** 12+  
**Total Founder Decisions Required:** 15

**Critical Path:** The repository baseline is sufficiently reliable for W3-P1 authorization **only after** FD-001 through FD-007 are resolved and the dangerous branches are archived. The core architecture (6 rooms, TokenEngine, ERM, Buzzkill, ScrambleBoot) is preserved and documented. The critical gaps are: 5/6 rooms disconnected, Python services unwired, transport naked, and Division 4 non-functional.

---

*Prepared by: W3-P0 Baseline Preservation Agent*  
*Date: 2026-12-04*  
*Authority: Founder retains sole final authority*  
*File: `/root/FlowStation-CommandCenter/repos/AI-FlowStation/w3_p0_reports/W3_P0_MISSING_EVIDENCE_AND_UNCERTAINTY_REGISTER.md`*