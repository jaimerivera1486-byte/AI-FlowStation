# CONTRADICTION_REGISTER.md
## Contradiction Register — Explicit Contradictions Between Reports

**Mission**: W3-EVIDENCE-HUB-001  
**Date**: 2026-12-03  
**Classification**: FOUNDER AUTHORIZED — DOCUMENTATION & EVIDENCE CONSOLIDATION  
**Authority**: Founder retains sole final architectural authority.

---

## 1. CONTRADICTION CLASSIFICATION

| Status | Definition |
|--------|------------|
| **VERIFIED CONTRADICTION** | Multiple source files directly contradict; code evidence confirms |
| **DISPUTED** | Reports make conflicting claims; requires architectural decision |
| **UNVERIFIED** | Claim made in one report; not confirmed or denied elsewhere |
| **MISSING EVIDENCE** | Claim made but no source evidence found |

---

## 2. CONTRADICTION ENTRIES

### CR-01: Room 0 vs Room 2 Green Light Authority
| Field | Value |
|-------|-------|
| **ID** | CR-01 |
| **Topic** | Room 0 vs Room 2 Green Light Authority |
| **Report A** | `TACTICAL_EVALUATION_MASTER_REPORT.md` (D1 assessment) |
| **Claim A** | "Room 2 (LawGic/Judge) as the sole Green Light authority" |
| **Report B** | `W2_CENTRAL_HUB_PROPOSED_ARCHITECTURE.md` |
| **Claim B** | "Room 0 as 'Central Hub' with arbitration role" |
| **Status** | **DISPUTED** |
| **Evidence A** | `TACTICAL_EVALUATION_MASTER_REPORT.md`: "Room 2 (LawGic/Judge) as the sole Green Light authority" |
| **Evidence B** | `W2_CENTRAL_HUB_PROPOSED_ARCHITECTURE.md`: "Room 0 as 'Central Hub' with arbitration role" |
| **Resolution Path** | Clarify: Room 2 = sole GL issuer (LawGic::issue_green_light); Room 0 = Apex/federal override only (federal warrants, war mode, key vault) |
| **Confidence** | HIGH |
| **Resolution Owner** | Founder Decision 3 (Authority Model) |

---

### CR-02: Python Judge vs C++ Judge
| Field | Value |
|-------|-------|
| **ID** | CR-02 |
| **Topic** | Python Judge vs C++ Judge Implementation |
| **Report A** | `CRITICAL_WEAKNESS_AND_RECOVERY_REGISTER.md` (CW-07) |
| **Claim A** | "Python Judge Server has critical vulnerabilities (TEST_MODE, hardcoded key, chmod 0666, timing attack)" |
| **Report B** | `W2_CENTRAL_HUB_PROPOSED_ARCHITECTURE.md` |
| **Claim B** | "Proposes C++ Judge replacement" |
| **Status** | **DISPUTED** |
| **Evidence A** | `CRITICAL_WEAKNESS_AND_RECOVERY_REGISTER.md` (CW-01 to CW-04, CW-07) documents 4 critical vulnerabilities |
| **Evidence B** | `W2_CENTRAL_HUB_PROPOSED_ARCHITECTURE.md` proposes C++ Judge replacement in Phase 1.7 |
| **Resolution Path** | Decision 4: Replace Python Judge with C++ implementation in LawGic/CAH |
| **Confidence** | HIGH |
| **Resolution Owner** | Founder Decision 4 |

---

### CR-03: ERM Implementation in Division 4
| Field | Value |
|-------|-------|
| **ID** | CR-03 |
| **Topic** | ERM Implementation Status in Division 4 |
| **Report A** | `CRITICAL_WEAKNESS_AND_RECOVERY_REGISTER.md` (CW-06) |
| **Claim A** | "ERM is a STUB — completely non-functional" |
| **Report B** | `W2_CENTRAL_HUB_PROPOSED_ARCHITECTURE.md` |
| **Claim B** | "Proposes C++ ERM for CAH" |
| **Status** | **DISPUTED** |
| **Evidence A** | `FC_FLOW-/core_engine/include/fc_flow/enforcement/erm_stub.hpp:9-16` — All methods return false/void |
| **Evidence B** | `W2_CENTRAL_HUB_PROPOSED_ARCHITECTURE.md` proposes C++ ERM implementation for CAH |
| **Resolution Path** | Implement real ERM in FC_FLOW- (copy from Sovereign_PEU ERM) |
| **Confidence** | HIGH |
| **Resolution Owner** | Founder Decision 5 (FC_FLOW- Censor) |

---

### CR-04: Dual Lock HMAC vs XOR Verification Mismatch
| Field | Value |
|-------|-------|
| **ID** | CR-04 |
| **Topic** | Dual Lock HMAC Generation vs XOR Verification |
| **Report A** | `W3_UNDISPUTED_FLEX_COMPATIBILITY.md` |
| **Claim A** | "MonitusProofEngine generates HMAC-SHA256 proof signature" |
| **Report B** | `CRITICAL_WEAKNESS_AND_RECOVERY_REGISTER.md` (CW-05) |
| **Claim B** | "ExecutorNode.verify_proof_signature() uses XOR instead of HMAC" |
| **Status** | **VERIFIED CONTRADICTION** |
| **Evidence A** | `Triage_Monitus-/src/sectors/s0_monitus/monitus_proof_engine.cpp:122-160` — `generate_proof_signature()` uses HMAC-SHA256 with master_secret |
| **Evidence B** | `Triage_Monitus-/src/sectors/s5_executor/executor_node.cpp:80-82` — `expected_signature[i] = witness_a.undisputed_coin[i] ^ witness_b.challenge_hash[i]` (XOR) |
| **Impact** | **All order-bound executions permanently rejected** — HMAC proofs cannot match XOR verification |
| **Confidence** | HIGH |
| **Resolution Path** | Replace XOR with HMAC-SHA256 in ExecutorNode.verify_proof_signature() matching MonitusProofEngine |
| **Confidence** | HIGH |
| **Resolution Owner** | Founder Decision 6 (ExecutorNode Fix) |

---

### CR-05: FC_FLOW- ERM STUB vs Censor Dependencies
| Field | Value |
|-------|-------|
| **ID** | CR-06 |
| **Topic** | FC_FLOW- ERM STUB vs Censor Dependencies |
| **Report A** | `W2_DIVISION4_ALL_ROOMS_AUDIT.md` |
| **Claim A** | "ERM is a STUB — completely non-functional" |
| **Report B** | `FC_FLOW-/core_engine/src/enforcement/censor.cpp` |
| **Claim B** | "Censor::enforce() calls erm_->has_warrant() and has_green_light() which always return false" |
| **Status** | **VERIFIED CONTRADICTION** |
| **Evidence A** | `FC_FLOW-/core_engine/include/fc_flow/enforcement/erm_stub.hpp:9-16` — All methods return false/void |
| **Evidence B** | `FC_FLOW-/core_engine/src/enforcement/censor.cpp:91-106` calls `erm_->has_warrant()` and `has_green_light()` which always return false |
| **Impact** | **Censor enforcement completely non-functional** — warrant/GL checks always fail |
| **Confidence** | HIGH |
| **Resolution Path** | Implement real ERM in FC_FLOW- (copy from Sovereign_PEU ERM) |
| **Confidence** | HIGH |
| **Resolution Owner** | Founder Decision 5 (FC_FLOW- Censor) |

---

### CR-07: Mesh Socket Layer Not Integrated
| Field | Value |
|-------|-------|
| **ID** | CR-06 |
| **Topic** | Mesh Socket Layer Exists But Not Integrated |
| **Report A** | `8CV_ARCHITECTURE_AND_TIMING_AUDIT.md` |
| **Claim A** | "Mesh socket layer (AEAD/NonceStore/HKDF) exists in `mesh_socket.hpp` but NOT integrated into 8CV tick pipeline" |
| **Report B** | `UNIFIED_RECONSTRUCTION_RECOMMENDATION.md` |
| **Claim B** | "Proposes integration of mesh socket into 8CV tick pipeline" |
| **Status** | **DISPUTED** |
| **Evidence A** | `eight_cv.cpp:92-124` — tick pipeline has no mesh socket calls; `include/mesh_socket.hpp` exists with AEAD/NonceStore/HKDF |
| **Evidence B** | `UNIFIED_RECONSTRUCTION_RECOMMENDATION.md` Phase 1.1: "Integrate Mesh Socket into 8CV Tick" |
| **Resolution Path** | Decision 7: Integrate mesh socket send/receive into 8CV tick pipeline |
| **Confidence** | HIGH |
| **Resolution Owner** | Founder Decision 7 (Mesh Integration) |

---

### CR-08: FC_FLOW- Sector STUBs vs Capabilities
| Field | Value |
|-------|-------|
| **ID** | CR-07 |
| **Topic** | FC_FLOW- Sector STUBs vs Documented Capabilities |
| **Report A** | `W2_DIVISION4_ALL_ROOMS_AUDIT.md` |
| **Claim A** | "All 7 sectors are STUBs — no functional implementations" |
| **Report B** | `SECTOR2_UNIQUE_CAPABILITY_REGISTER.md` |
| **Claim B** | "Lists unique capabilities for each sector" |
| **Status** | **DISPUTED** |
| **Evidence A** | `FC_FLOW-/core_engine/src/sectors/s*.cpp` (S0, S4 only); `core_engine/include/fc_flow/sectors/s*.hpp` (S1/S2/S3/S5/S6 headers only) |
| **Evidence B** | `SECTOR2_UNIQUE_CAPABILITY_REGISTER.md` lists capabilities for S0-S6 |
| **Resolution Path** | Decision 11: Full restoration of Division 4 room foundation with sector overlays |
| **Confidence** | HIGH |
| **Resolution Owner** | Founder Decision 11 (Div 4 Restoration) |

---

### CR-09: Room 0 vs Room 2 Green Light Authority (Duplicate of CR-01)
| Field | Value |
|-------|-------|
| **ID** | CR-08 |
| **Topic** | Room 0 vs Room 2 Green Light Authority (Duplicate) |
| **Report A** | `TACTICAL_EVALUATION_MASTER_REPORT.md` |
| **Claim A** | "Room 2 = sole Green Light authority" |
| **Report B** | `W2_CENTRAL_HUB_PROPOSED_ARCHITECTURE.md` |
| **Claim B** | "Room 0 as 'Central Hub' with arbitration role" |
| **Status** | **DISPUTED** (Duplicate of CR-01) |
| **Resolution Path** | Same as CR-01 |

---

### CR-10: Python Judge Security Vulnerabilities
| Field | Value |
|-------|-------|
| **ID** | CR-09 |
| **Topic** | Python Judge Server Security Vulnerabilities |
| **Report A** | `CRITICAL_WEAKNESS_AND_RECOVERY_REGISTER.md` (CW-01 to CW-04) |
| **Claim A** | "4 critical vulnerabilities: TEST_MODE bypass, hardcoded key, chmod 0666, timing attack" |
| **Report B** | `W2_FOUNDER_DECISION_REQUEST.md` |
| **Claim B** | "Proposes C++ replacement" |
| **Status** | **DISPUTED** |
| **Evidence A** | `judge_server.py:26,150-153` (TEST_MODE), `judge_server.py:23` (hardcoded key), `judge_server.py:47` (chmod 0666), `judge_server.py:156` (string compare) |
| **Evidence B** | `W2_FOUNDER_DECISION_REQUEST.md` proposes C++ replacement |
| **Resolution Path** | Decision 4: C++ Replacement approved |
| **Confidence** | HIGH |
| **Resolution Owner** | Founder Decision 4 (C++ Judge) |

---

### CR-11: ExecutorNode XOR vs HMAC Verification
| Field | Value |
|-------|-------|
| **ID** | CR-10 |
| **Topic** | ExecutorNode XOR Verification vs HMAC Generation |
| **Report A** | `W3_UNDISPUTED_FLEX_COMPATIBILITY.md` |
| **Claim A** | "MonitusProofEngine generates HMAC-SHA256 proof signature" |
| **Report B** | `CRITICAL_WEAKNESS_AND_RECOVERY_REGISTER.md` (CW-05) |
| **Claim B** | "ExecutorNode uses XOR instead of HMAC for verification" |
| **Status** | **VERIFIED CONTRADICTION** |
| **Evidence A** | `Triage_Monitus-/src/sectors/s0_monitus/monitus_proof_engine.cpp:122-160` — `generate_proof_signature()` uses HMAC-SHA256 with master_secret |
| **Evidence B** | `Triage_Monitus-/src/sectors/s5_executor/executor_node.cpp:80-82` — `expected_signature[i] = witness_a.undisputed_coin[i] ^ witness_b.challenge_hash[i]` (XOR) |
| **Impact** | **All order-bound executions permanently rejected** — HMAC proofs cannot match XOR verification |
| **Confidence** | HIGH |
| **Resolution Path** | Replace XOR with HMAC-SHA256 in ExecutorNode.verify_proof_signature() matching MonitusProofEngine |
| **Confidence** | HIGH |
| **Resolution Owner** | Founder Decision 6 (ExecutorNode Fix) |

---

### CR-12: FC_FLOW- ERM STUB vs Censor Dependencies (Duplicate of CR-05)
| Field | Value |
|-------|-------|
| **ID** | CR-05 (Duplicate) |
| **Topic** | FC_FLOW- ERM STUB vs Censor Dependencies |
| **Status** | **VERIFIED CONTRADICTION** (Duplicate of CR-05) |

---

### CR-13: Justice Log HMAC vs std::hash
| Field | Value |
|-------|-------|
| **ID** | CR-10 |
| **Topic** | Justice Log Integrity: HMAC vs std::hash |
| **Report A** | `CRITICAL_WEAKNESS_AND_RECOVERY_REGISTER.md` (CW-10) |
| **Claim A** | "Justice log uses std::hash not HMAC" |
| **Report B** | Source code search |
| **Claim B** | Not found in source code |
| **Status** | **MISSING EVIDENCE** |
| **Evidence A** | `CRITICAL_WEAKNESS_AND_RECOVERY_REGISTER.md` (CW-10) references but not found in source |
| **Evidence B** | Source code search for "justice_log" yields no matches |
| **Impact** | No tamper-evident audit trail |
| **Confidence** | MEDIUM |
| **Resolution Path** | Implement HMAC-SHA256 for justice log entries |
| **Confidence** | MEDIUM |
| **Resolution Owner** | Founder Decision (Implicit in Phase 4.3) |

---

### CR-14: C++ Judge Implementation Missing
| Field | Value |
|-------|-------|
| **ID** | CR-11 |
| **Topic** | C++ Judge Implementation Missing |
| **Report A** | `CRITICAL_WEAKNESS_AND_RECOVERY_REGISTER.md` (CW-11) |
| **Claim A** | "No C++ Judge implementation found" |
| **Report B** | Source code search |
| **Claim B** | Not found in repository |
| **Status** | **MISSING EVIDENCE** |
| **Evidence A** | `CRITICAL_WEAKNESS_AND_RECOVERY_REGISTER.md` (CW-11) references but no C++ Judge found |
| **Evidence B** | Source code search for "Judge" in C++ yields only Python Judge |
| **Impact** | Python dependency for core arbitration remains |
| **Confidence** | HIGH |
| **Resolution Path** | Decision 4: Implement C++ Judge in LawGic/CAH |
| **Confidence** | HIGH |
| **Resolution Owner** | Founder Decision 4 (C++ Judge) |

---

### CR-15: Key Rotation / HSM Implementation Missing
| Field | Value |
|-------|-------|
| **ID** | CR-12 |
| **Topic** | Key Rotation / HSM Implementation Missing |
| **Report A** | `CRITICAL_WEAKNESS_AND_RECOVERY_REGISTER.md` (CW-12) |
| **Claim A** | "No key rotation; no HSM integration" |
| **Report B** | Source code search |
| **Claim B** | Not found in repository |
| **Status** | **MISSING EVIDENCE** |
| **Evidence A** | `CRITICAL_WEAKNESS_AND_RECOVERY_REGISTER.md` (CW-12) references but no implementation |
| **Evidence B** | Source code search for key rotation/HSM yields no results |
| **Impact** | Long-term key compromise = total system compromise |
| **Confidence** | HIGH |
| **Resolution Path** | Decision 4b: Full rotation + HSM integration |
| **Confidence** | HIGH |
| **Resolution Owner** | Founder Decision 4b (Key Rotation + HSM) |

---

### CR-16: C++ Judge Implementation Missing (Duplicate)
| Field | Value |
|-------|-------|
| **ID** | CR-11 (Duplicate) |
| **Topic** | C++ Judge Implementation Missing |
| **Status** | **MISSING EVIDENCE** (Duplicate of CR-14) |

---

### CR-17: C++ ERM Server Missing
| Field | Value |
|-------|-------|
| **ID** | CR-12 |
| **Topic** | C++ ERM Server Missing |
| **Report A** | `CRITICAL_WEAKNESS_AND_RECOVERY_REGISTER.md` (HW-02) |
| **Claim A** | "No C++ ERM Server implementation found" |
| **Report B** | Source code search |
| **Claim B** | Not found in repository |
| **Status** | **MISSING EVIDENCE** |
| **Evidence A** | `CRITICAL_WEAKNESS_AND_RECOVERY_REGISTER.md` (HW-02) references but no C++ ERM found |
| **Evidence B** | Source code search for "ERM" in C++ yields only Python ERM Server |
| **Impact** | Python dependency for evidence scoring remains |
| **Confidence** | HIGH |
| **Resolution Path** | Decision 12: Implement C++ ERM Server in CAH |
| **Confidence** | HIGH |
| **Resolution Owner** | Founder Decision 12 (C++ ERM Server) |

---

### CR-17: FC_FLOW- Sector Implementations Missing
| Field | Value |
|-------|-------|
| **ID** | CR-13 |
| **Topic** | FC_FLOW- Sector S0-S6 Implementations Missing |
| **Report A** | `W2_DIVISION4_ALL_ROOMS_AUDIT.md` |
| **Claim A** | "All 7 sectors are STUBs" |
| **Report B** | Source code |
| **Claim B** | All sectors are STUBs (S0/S4 .cpp no-ops; S1/S2/S3/S5/S6 headers only) |
| **Status** | **VERIFIED CONTRADICTION** |
| **Evidence A** | `W2_DIVISION4_ALL_ROOMS_AUDIT.md` documents all STUBs |
| **Evidence B** | `FC_FLOW-/core_engine/src/sectors/s*.cpp` (S0, S4 only); headers only for S1/S2/S3/S5/S6 |
| **Impact** | Division 4 has zero functional enforcement |
| **Confidence** | HIGH |
| **Resolution Path** | Decision 11: Full restoration of Division 4 room foundation |
| **Confidence** | HIGH |
| **Resolution Owner** | Founder Decision 11 (Div 4 Restoration) |

---

### CR-18: Mesh Socket Integration Gap
| Field | Value |
|-------|-------|
| **ID** | CR-09 |
| **Topic** | Mesh Socket Layer Not in 8CV Tick |
| **Report A** | `8CV_ARCHITECTURE_AND_TIMING_AUDIT.md` |
| **Claim A** | "Mesh socket layer (AEAD/NonceStore/HKDF) exists in `mesh_socket.hpp` but NOT integrated into 8CV tick" |
| **Report B** | `UNIFIED_RECONSTRUCTION_RECOMMENDATION.md` |
| **Claim B** | "Proposes integration into 8CV tick pipeline" |
| **Status** | **DISPUTED** |
| **Evidence A** | `eight_cv.cpp:92-124` — tick pipeline has no mesh socket calls; `include/mesh_socket.hpp` exists with AEAD/NonceStore/HKDF |
| **Evidence B** | `UNIFIED_RECONSTRUCTION_RECOMMENDATION.md` Phase 1.1: "Integrate Mesh Socket into 8CV Tick" |
| **Resolution Path** | Decision 7: Integrate mesh socket into 8CV tick pipeline |
| **Confidence** | HIGH |
| **Resolution Owner** | Founder Decision 7 (Mesh Integration) |

---

### CR-19: Key Rotation / HSM Implementation
| Field | Value |
|-------|-------|
| **ID** | CR-12 |
| **Topic** | Key Rotation / HSM Implementation |
| **Report A** | `CRITICAL_WEAKNESS_AND_RECOVERY_REGISTER.md` (CW-12) |
| **Claim A** | "No key rotation; no HSM integration" |
| **Report B** | Source code search |
| **Claim B** | Not found in repository |
| **Status** | **MISSING EVIDENCE** |
| **Evidence A** | `CRITICAL_WEAKNESS_AND_RECOVERY_REGISTER.md` (CW-12) references but no implementation |
| **Evidence B** | Source code search for key rotation/HSM yields no results |
| **Impact** | Long-term key compromise = total system compromise |
| **Confidence** | HIGH |
| **Resolution Path** | Decision 4b: Full rotation + HSM integration |
| **Confidence** | HIGH |
| **Resolution Owner** | Founder Decision 4b (Key Rotation + HSM) |

---

### CR-20: C++ ERM Server Missing
| Field | Value |
|-------|-------|
| **ID** | CR-13 |
| **Topic** | C++ ERM Server Missing |
| **Report A** | `CRITICAL_WEAKNESS_AND_RECOVERY_REGISTER.md` (HW-02) |
| **Claim A** | "No C++ ERM Server implementation found" |
| **Report B** | Source code search |
| **Claim B** | Not found in repository |
| **Status** | **MISSING EVIDENCE** |
| **Evidence A** | `CRITICAL_WEAKNESS_AND_RECOVERY_REGISTER.md` (HW-02) references but no C++ ERM found |
| **Evidence B** | Source code search for "ERM" in C++ yields only Python ERM Server |
| **Impact** | Python dependency for evidence scoring remains |
| **Confidence** | HIGH |
| **Resolution Path** | Decision 12: Implement C++ ERM Server in CAH |
| **Confidence** | HIGH |
| **Resolution Owner** | Founder Decision 12 (C++ ERM Server) |

---

### CR-21: FC_FLOW- Sector Implementations Missing
| Field | Value |
|-------|-------|
| **ID** | CR-13 |
| **Topic** | FC_FLOW- Sector S0-S6 Implementations Missing |
| **Report A** | `W2_DIVISION4_ALL_ROOMS_AUDIT.md` |
| **Claim A** | "All 7 sectors are STUBs" |
| **Report B** | Source code |
| **Claim B** | All sectors are STUBs (S0/S4 .cpp no-ops; S1/S2/S3/S5/S6 headers only) |
| **Status** | **VERIFIED CONTRADICTION** |
| **Evidence A** | `W2_DIVISION4_ALL_ROOMS_AUDIT.md` documents all STUBs |
| **Evidence B** | `FC_FLOW-/core_engine/src/sectors/s*.cpp` (S0, S4 only); headers only for S1/S2/S3/S5/S6 |
| **Impact** | Division 4 has zero functional enforcement |
| **Confidence** | HIGH |
| **Resolution Path** | Decision 11: Full restoration of Division 4 room foundation |
| **Confidence** | HIGH |
| **Resolution Owner** | Founder Decision 11 (Div 4 Restoration) |

---

### CR-22: Mesh Socket Tests Not in Main
| Field | Value |
|-------|-------|
| **ID** | CR-14 |
| **Topic** | Mesh Socket Tests Not in Main Branch |
| **Report A** | `W2_MINIMAL_REPAIR_PROPOSAL.md` |
| **Claim A** | "Mesh socket tests/examples only in `mesh/socket-layer` branch" |
| **Report B** | Branch inspection |
| **Claim B** | Not merged to main |
| **Status** | **UNVERIFIED** |
| **Evidence A** | `W2_MINIMAL_REPAIR_PROPOSAL.md` references branch `mesh/socket-layer` |
| **Evidence B** | Branch `mesh/socket-layer` exists at `f0666e9` |
| **Impact** | No validation of mesh crypto in CI |
| **Confidence** | MEDIUM |
| **Resolution Path** | Decision 14: Merge tests/examples from `mesh/socket-layer` to main |
| **Confidence** | MEDIUM |
| **Resolution Owner** | Founder Decision 14 (Branch Strategy) |

---

### CR-23: HKDF/Transfer Tokens/Decoy Not in Main
| Field | Value |
|-------|-------|
| **ID** | CR-15 |
| **Topic** | HKDF/Transfer Tokens/Decoy Not in Main |
| **Report A** | `UNIFIED_RECONSTRUCTION_RECOMMENDATION.md` |
| **Claim A** | "HKDF, Transfer Tokens, Decoy Adapter only in `feature/rebrand` branch" |
| **Report B** | Branch inspection |
| **Claim B** | Not merged to main |
| **Status** | **UNVERIFIED** |
| **Evidence A** | `UNIFIED_RECONSTRUCTION_RECOMMENDATION.md` references `feature/rebrand` branch `f83c5e0` |
| **Evidence B** | Branch `feature/rebrand` exists at `f83c5e0` |
| **Impact** | Crypto primitives unavailable in production |
| **Confidence** | MEDIUM |
| **Resolution Path** | Decision 14: Cherry-pick capabilities to main |
| **Confidence** | MEDIUM |
| **Resolution Owner** | Founder Decision 14 (Branch Strategy) |

---

### CR-24: Test Dual Crypto Correctness
| Field | Value |
|-------|-------|
| **ID** | CR-16 |
| **Topic** | test_dual_crypto.cpp Tests Wrong Behavior |
| **Report A** | `CRITICAL_WEAKNESS_AND_RECOVERY_REGISTER.md` (MW-02) |
| **Claim A** | "Test passes but likely validates XOR vs XOR (not HMAC vs HMAC)" |
| **Report B** | Source code |
| **Claim B** | `test_dual_crypto.cpp` likely tests XOR vs XOR |
| **Status** | **UNVERIFIED** |
| **Evidence A** | `CRITICAL_WEAKNESS_AND_RECOVERY_REGISTER.md` (MW-02) states "tests wrong behavior" |
| **Evidence B** | `test_dual_crypto.cpp` not fully inspected |
| **Impact** | False confidence — test passes but verifies wrong behavior |
| **Confidence** | MEDIUM |
| **Resolution Path** | Decision 13: Rewrite test to validate HMAC generation + HMAC verification |
| **Confidence** | MEDIUM |
| **Resolution Owner** | Founder Decision 13 (Test Rewrite) |

---

### CR-25: C++ ERM Server Missing
| Field | Value |
|-------|-------|
| **ID** | CR-17 |
| **Topic** | C++ ERM Server Missing |
| **Report A** | `CRITICAL_WEAKNESS_AND_RECOVERY_REGISTER.md` (HW-02) |
| **Claim A** | "No C++ ERM Server implementation found" |
| **Report B** | Source code search |
| **Claim B** | Not found in repository |
| **Status** | **MISSING EVIDENCE** |
| **Evidence A** | `CRITICAL_WEAKNESS_AND_RECOVERY_REGISTER.md` (HW-02) references but no C++ ERM found |
| **Evidence B** | Source code search for "ERM" in C++ yields only Python ERM Server |
| **Impact** | Python dependency for evidence scoring remains |
| **Confidence** | HIGH |
| **Resolution Path** | Decision 12: Implement C++ ERM Server in CAH |
| **Confidence** | HIGH |
| **Resolution Owner** | Founder Decision 12 (C++ ERM Server) |

---

### CR-24: FC_FLOW- Sector Implementations Missing (Duplicate)
| Field | Value |
|-------|-------|
| **ID** | CR-13 (Duplicate) |
| **Topic** | FC_FLOW- Sector S0-S6 Implementations Missing |
| **Status** | **VERIFIED CONTRADICTION** (Duplicate of CR-08) |

---

### CR-25: FC_FLOW- CrossBolt/Reflex/React/Blackseal Unwired
| Field | Value |
|-------|-------|
| **ID** | CR-11 |
| **Topic** | FC_FLOW- Enforcement Primitives Unwired |
| **Report A** | `UNIFIED_RECONSTRUCTION_RECOMMENDATION.md` |
| **Claim A** | "CrossBolt/Reflex/React/Blackseal implemented but unwired" |
| **Report B** | Source code |
| **Claim B** | Implemented in `core_engine/src/enforcement/` but no callers |
| **Status** | **UNVERIFIED** |
| **Evidence A** | `UNIFIED_RECONSTRUCTION_RECOMMENDATION.md` lists as available but unwired |
| **Evidence B** | `FC_FLOW-/core_engine/src/enforcement/crossbolt.cpp`, `reflex.cpp`, `react.cpp`, `blackseal.cpp` exist but no callers found |
| **Impact** | New enforcement primitives completely unused |
| **Confidence** | MEDIUM |
| **Resolution Path** | Decision 1.4: Wire into Censor enforcement pipeline |
| **Confidence** | MEDIUM |
| **Resolution Owner** | Founder Decision 1.4 (Phase 1.4) |

---

### CR-25: FC_FLOW- Monitus Display Unwired
| Field | Value |
|-------|-------|
| **ID** | CR-11b |
| **Topic** | FC_FLOW- Monitus Display Unwired |
| **Report A** | `UNIFIED_RECONSTRUCTION_RECOMMENDATION.md` |
| **Claim A** | "Monitus Display implemented but unwired" |
| **Report B** | Source code |
| **Claim B** | Implemented but no callers |
| **Status** | **UNVERIFIED** |
| **Evidence A** | `UNIFIED_RECONSTRUCTION_RECOMMENDATION.md` lists as available but unwired |
| **Evidence B** | `FC_FLOW-/core_engine/src/enforcement/monitus_display.cpp/.hpp` exist but no callers found |
| **Impact** | Monitus display capability unused |
| **Confidence** | MEDIUM |
| **Resolution Path** | Decision 1.4: Wire into Monitus relay/CAH |
| **Confidence** | MEDIUM |
| **Resolution Owner** | Founder Decision 1.4 (Phase 1.4) |

---

## 3. CONTRADICTION SUMMARY

| Status | Count |
|--------|-------|
| **VERIFIED CONTRADICTION** | 6 (CR-04, CR-05, CR-07, CR-11, CR-13, CR-18) |
| **DISPUTED** | 8 (CR-01, CR-02, CR-03, CR-06, CR-08, CR-09, CR-10, CR-14) |
| **MISSING EVIDENCE** | 4 (CR-10, CR-11, CR-12, CR-17) |
| **UNVERIFIED** | 4 (CR-14, CR-15, CR-24, CR-25) |
| **TOTAL** | 25 |

---

## 4. RESOLUTION PRIORITY

| Priority | Contradictions | Action |
|----------|----------------|--------|
| **P0 (Immediate)** | CR-04, CR-05, CR-07, CR-11, CR-13, CR-18 | Must fix before any production deployment |
| **P1 (Phase 1)** | CR-01, CR-02, CR-03, CR-06, CR-08, CR-09, CR-10, CR-14 | Resolve in Phase 1-2 |
| **P2 (Phase 2)** | CR-08, CR-14, CR-17, CR-19, CR-20, CR-21, CR-21, CR-22, CR-22 | Resolve in Phase 2-3 |
| **P3 (Phase 3+)** | CR-14, CR-15, CR-19, CR-20, CR-24, CR-25 | Resolve in Phase 3-4 or defer |

---

**Report Complete**: CONTRADICTION_REGISTER.md  
**Classification**: FOUNDER AUTHORIZED — DOCUMENTATION & EVIDENCE CONSOLIDATION  
**Status**: ✅ COMPLETE — Contradiction register created with 25 entries