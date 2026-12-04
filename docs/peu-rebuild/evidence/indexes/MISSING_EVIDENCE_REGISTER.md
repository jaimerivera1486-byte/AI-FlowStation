# MISSING_EVIDENCE_REGISTER.md
## Missing Evidence Register — Claims Without Verifiable Source Evidence

**Mission**: W3-EVIDENCE-HUB-001  
**Date**: 2026-12-03  
**Classification**: FOUNDER AUTHORIZED — DOCUMENTATION & EVIDENCE CONSOLIDATION  
**Authority**: Founder retains sole final architectural authority.

---

## 1. MISSING EVIDENCE ENTRIES

### ME-01: Justice Log HMAC Implementation
| Field | Detail |
|-------|--------|
| **ID** | ME-01 |
| **Claim** | "Justice log uses std::hash not HMAC" |
| **Source** | `CRITICAL_WEAKNESS_AND_RECOVERY_REGISTER.md` (CW-10) |
| **Expected Location** | `Sovereign_PEU/src/burners/erm.cpp` or `src/burners/buzzkill.cpp` or `rooms/room2_lawgic/room_core.cpp` |
| **Search Performed** | `grep -r "justice_log" .` in Sovereign_PEU repo |
| **Result** | No matches found |
| **Impact** | Audit trail not tamper-evident; no cryptographic integrity for justice log |
| **Required Action** | Implement HMAC-SHA256 for justice log entries |
| **Priority** | P0 |
| **Status** | **MISSING** — No source evidence found |
| **Related** | CW-10 in CRITICAL_WEAKNESS_AND_RECOVERY_REGISTER.md |

---

### ME-02: C++ Judge Implementation
| Field | Detail |
|-------|--------|
| **ID** | ME-02 |
| **Claim** | "C++ Judge implementation exists / will be implemented" |
| **Source** | `CRITICAL_WEAKNESS_AND_RECOVERY_REGISTER.md` (CW-11), `W2_CENTRAL_HUB_PROPOSED_ARCHITECTURE.md`, `FOUNDER_DECISION_REGISTER.md` (Decision 4) |
| **Expected Location** | `Sovereign_PEU/src/auth/` or `Sovereign_PEU/src/integration/` or new `Sovereign_PEU/src/judge/` |
| **Search Performed** | `find . -name "*judge*" -type f` in Sovereign_PEU repo; `grep -r "class Judge" .` |
| **Result** | Only Python Judge Server found (`python/sovereign/judge_server.py`); no C++ Judge implementation |
| **Impact** | Python dependency for core arbitration remains; security vulnerabilities persist |
| **Required Action** | Implement C++ Judge in LawGic/CAH per Decision 4 |
| **Priority** | P0 |
| **Status** | **MISSING** — No C++ implementation found |
| **Related** | CW-11 in CRITICAL_WEAKNESS_AND_RECOVERY_REGISTER.md; Decision 4 in FOUNDER_DECISION_REGISTER.md |

---

### ME-03: Key Rotation / HSM Integration
| Field | Detail |
|-------|--------|
| **ID** | ME-03 |
| **Claim** | "Key rotation schedule + HSM for master secrets" |
| **Source** | `CRITICAL_WEAKNESS_AND_RECOVERY_REGISTER.md` (CW-12), `FOUNDER_DECISION_REGISTER.md` (Decision 4b), `UNIFIED_RECONSTRUCTION_RECOMMENDATION.md` (Phase 4.1) |
| **Expected Location** | Key management module in `Sovereign_PEU/src/auth/` or `Sovereign_PEU/src/crypto/` |
| **Search Performed** | `grep -r "key.*rotat" .`; `grep -r "HSM\|hsm" .` in Sovereign_PEU repo |
| **Result** | No key rotation logic found; no HSM integration code |
| **Impact** | Long-term key compromise = total system compromise; no forward secrecy |
| **Required Action** | Implement key rotation schedule + HSM integration per Decision 4b |
| **Priority** | P0 |
| **Status** | **MISSING** — No implementation found |
| **Related** | CW-12 in CRITICAL_WEAKNESS_AND_RECOVERY_REGISTER.md; Decision 4b in FOUNDER_DECISION_REGISTER.md |

---

### ME-04: C++ Judge Implementation (Duplicate)
| Field | Detail |
|-------|--------|
| **ID** | ME-04 (Duplicate of ME-02) |
| **Claim** | "C++ Judge implementation exists / will be implemented" |
| **Status** | **MISSING** — Duplicate of ME-02 |

---

### ME-05: Key Rotation / HSM Code (Duplicate)
| Field | Detail |
|-------|--------|
| **ID** | ME-05 (Duplicate of ME-03) |
| **Claim** | "Key rotation / HSM implementation exists" |
| **Status** | **MISSING** — Duplicate of ME-03 |

---

### ME-06: C++ ERM Server Implementation
| Field | Detail |
|-------|--------|
| **ID** | ME-06 |
| **Claim** | "C++ ERM Server implementation exists" |
| **Source** | `CRITICAL_WEAKNESS_AND_RECOVERY_REGISTER.md` (HW-02), `FOUNDER_DECISION_REGISTER.md` (Decision 12) |
| **Expected Location** | `Sovereign_PEU/src/erm/` or `Sovereign_PEU/src/integration/` |
| **Search Performed** | `find . -name "*erm*" -type f` in Sovereign_PEU repo; `grep -r "class ERM" . --include="*.cpp" --include="*.hpp"` |
| **Result** | Only Python ERM Server found (`python/sovereign/erm_server.py`); C++ ERM class exists in `src/burners/erm.cpp` but no standalone C++ server |
| **Impact** | Python dependency for evidence scoring remains; no C++ ERM server for CAH |
| **Required Action** | Implement C++ ERM Server in CAH per Decision 12 |
| **Priority** | P1 |
| **Status** | **MISSING** — No C++ ERM Server implementation found |
| **Related** | HW-02 in CRITICAL_WEAKNESS_AND_RECOVERY_REGISTER.md; Decision 12 in FOUNDER_DECISION_REGISTER.md |

---

### ME-07: FC_FLOW- Sector S0-S6 Implementations
| Field | Detail |
|-------|--------|
| **ID** | ME-07 |
| **Claim** | "Sectors S0-S6 have functional implementations" |
| **Source** | `SECTOR2_UNIQUE_CAPABILITY_REGISTER.md`, `SECTOR2_CROSS_DIVISION_CAPABILITY_MAP.md` |
| **Expected Location** | `FC_FLOW-/core_engine/src/sectors/s*.cpp` |
| **Search Performed** | `ls FC_FLOW-/core_engine/src/sectors/` and `cat FC_FLOW-/core_engine/src/sectors/s*.cpp` |
| **Result** | S0: STUB (boot/shutdown only); S1: Header only; S2: Header only; S3: Header only; S4: STUB (boot/shutdown only); S5: Header only; S6: Header only |
| **Impact** | Division 4 has zero functional enforcement sectors |
| **Required Action** | Implement full sector logic per room foundation per Decision 11 |
| **Priority** | P0 |
| **Status** | **MISSING** — All sectors are STUBs |
| **Related** | CW-08, ME-07 in CRITICAL_WEAKNESS_AND_RECOVERY_REGISTER.md; Decision 11 |

---

### ME-08: Mesh Socket Integration in 8CV Tick
| Field | Detail |
|-------|--------|
| **ID** | ME-08 |
| **Claim** | "Mesh socket (AEAD/NonceStore/HKDF) integrated into 8CV tick pipeline" |
| **Source** | `UNIFIED_RECONSTRUCTION_RECOMMENDATION.md` (Phase 1.1), `W2_MINIMAL_REPAIR_PROPOSAL.md` (Phase 1) |
| **Expected Location** | `Sovereign_PEU/src/core/eight_cv.cpp` in `tick()` function |
| **Search Performed** | `grep -n "mesh_socket\|AEAD\|NonceStore\|HKDF" Sovereign_PEU/src/core/eight_cv.cpp` |
| **Result** | No mesh socket calls in `eight_cv.cpp:92-124` tick pipeline; `mesh_socket.hpp` exists but unused in 8CV |
| **Impact** | No live mesh communication; crypto primitives exist but disconnected |
| **Required Action** | Integrate mesh socket send/receive into 8CV tick pipeline per Phase 1.1 |
| **Priority** | P0 |
| **Status** | **MISSING** — Not integrated in 8CV tick pipeline |
| **Related** | CW-09 in CRITICAL_WEAKNESS_AND_RECOVERY_REGISTER.md; Decision 7 |

---

### ME-09: C++ Judge Implementation (Duplicate)
| Field | Detail |
|-------|--------|
| **ID** | ME-09 (Duplicate of ME-02) |
| **Claim** | "C++ Judge implementation exists" |
| **Status** | **MISSING** — Duplicate of ME-02 |

---

### ME-10: Key Rotation / HSM Code (Duplicate)
| Field | Detail |
|-------|--------|
| **ID** | ME-10 (Duplicate of ME-03) |
| **Claim** | "Key rotation / HSM code implemented" |
| **Status** | **MISSING** — Duplicate of ME-03 |

---

### ME-11: C++ ERM Server Implementation
| Field | Detail |
|-------|--------|
| **ID** | ME-11 |
| **Claim** | "C++ ERM Server implementation exists" |
| **Source** | `CRITICAL_WEAKNESS_AND_RECOVERY_REGISTER.md` (HW-02), `FOUNDER_DECISION_REGISTER.md` (Decision 12) |
| **Expected Location** | `Sovereign_PEU/src/erm/` or `Sovereign_PEU/src/integration/` |
| **Search Performed** | `find . -name "*erm*" -type f` in Sovereign_PEU repo; `grep -r "class ERM" . --include="*.cpp" --include="*.hpp"` |
| **Result** | Only Python ERM Server found (`python/sovereign/erm_server.py`); C++ ERM class exists in `src/burners/erm.cpp` but no standalone C++ server |
| **Impact** | Python dependency for evidence scoring remains; no C++ ERM server for CAH |
| **Required Action** | Implement C++ ERM Server in CAH per Decision 12 |
| **Priority** | P1 |
| **Status** | **MISSING** — No C++ ERM Server implementation found |
| **Related** | HW-02 in CRITICAL_WEAKNESS_AND_RECOVERY_REGISTER.md; Decision 12 in FOUNDER_DECISION_REGISTER.md |

---

### ME-12: FC_FLOW- Sector S0-S6 Implementations (Duplicate)
| Field | Detail |
|-------|--------|
| **ID** | ME-12 (Duplicate of ME-07) |
| **Claim** | "FC_FLOW- Sectors S0-S6 have functional implementations" |
| **Status** | **MISSING** — Duplicate of ME-07 |

---

### ME-13: Mesh Socket Tests/Examples in Main Branch
| Field | Detail |
|-------|--------|
| **ID** | ME-13 |
| **Claim** | "Mesh socket tests/examples available in main branch" |
| **Source** | `W2_MINIMAL_REPAIR_PROPOSAL.md` (Phase 1), `W2_MINIMAL_REPAIR_PROPOSAL.md` references `mesh/socket-layer` branch |
| **Expected Location** | `Sovereign_PEU/tests/` or `Sovereign_PEU/examples/` in main branch |
| **Search Performed** | `git branch -a | grep mesh`; `git log --oneline mesh/socket-layer` |
| **Result** | Tests/examples only in `mesh/socket-layer` branch (`f0666e9`); not merged to main |
| **Impact** | No validation of mesh crypto primitives in CI/main branch |
| **Required Action** | Merge tests/examples from `mesh/socket-layer` to main per Decision 14 |
| **Priority** | P1 |
| **Status** | **MISSING** — Tests/examples only in branch, not merged to main |
| **Related** | HW-12 in CRITICAL_WEAKNESS_AND_RECOVERY_REGISTER.md; Decision 14 |

---

### ME-14: HKDF/Transfer Tokens/Decoy in Main Branch
| Field | Detail |
|-------|--------|
| **ID** | ME-14 |
| **Claim** | "HKDF helpers, Transfer Token signing, Decoy Adapter available in main" |
| **Source** | `UNIFIED_RECONSTRUCTION_RECOMMENDATION.md` (Phase 3.1-3.3), `W2_MINIMAL_REPAIR_PROPOSAL.md` |
| **Expected Location** | `Sovereign_PEU/include/mesh_kek.hpp` or `include/mesh_transfer_token.hpp` in main |
| **Search Performed** | `git branch -a | grep feature`; `git log --oneline feature/rebrand` |
| **Result** | HKDF helpers, Transfer Token signing, Decoy Adapter only in `feature/rebrand` branch (`f83c5e0`); not merged to main |
| **Impact** | Crypto primitives unavailable in production/main branch |
| **Required Action** | Cherry-pick capabilities to main per Decision 14 |
| **Priority** | P1 |
| **Status** | **MISSING** — Only in `feature/rebrand` branch, not merged to main |
| **Related** | HW-13 in CRITICAL_WEAKNESS_AND_RECOVERY_REGISTER.md; Decision 14 |

---

### ME-15: Modular Burner Architecture / Python Bridge
| Field | Detail |
|-------|--------|
| **ID** | ME-15 |
| **Claim** | "Modular burner architecture + Python bridge implemented" |
| **Source** | `UNIFIED_RECONSTRUCTION_RECOMMENDATION.md` (Phase 3.5-3.6), `W2_MINIMAL_REPAIR_PROPOSAL.md` |
| **Expected Location** | `Sovereign_FC_FLOWStation/predator_gate/fc_flow/burner/` or similar |
| **Search Performed** | `ls Sovereign_FC_FLOWStation/predator_gate/fc_flow/burner/`; `git branch -a | grep refactor` |
| **Result** | Only in `refactor/modularize-burners` branch (`b6aa541`); not merged to main |
| **Impact** | Cleaner burner abstraction unavailable in production |
| **Required Action** | Evaluate and merge if complete per Decision 14 |
| **Priority** | P2 |
| **Status** | **MISSING** — Only in `refactor/modularize-burners` branch |
| **Related** | HW-14 in CRITICAL_WEAKNESS_AND_RECOVERY_REGISTER.md; Decision 14 |

---

### ME-16: Sovereign Tune Script
| Field | Detail |
|-------|--------|
| **ID** | ME-16 |
| **Claim** | "Sovereign Tune Script for mesh runtime tuning" |
| **Source** | `UNIFIED_RECONSTRUCTION_RECOMMENDATION.md` (Phase 3.7), `W2_MINIMAL_REPAIR_PROPOSAL.md` |
| **Expected Location** | `Sovereign_PEU/scripts/sovereign_tune` or similar |
| **Search Performed** | `find . -name "*tune*" -type f`; `grep -r "sovereign_tune" .` |
| **Result** | Referenced in `mesh/socket-layer` branch commit `b91dc89` ("add sovereign_tune script"); not in main |
| **Impact** | Mesh runtime tuning capability unavailable in production |
| **Required Action** | Recover from `mesh/socket-layer` branch per Phase 3.7 |
| **Priority** | P3 |
| **Status** | **MISSING** — Only in `mesh/socket-layer` branch |
| **Related** | HW-15 in CRITICAL_WEAKNESS_AND_RECOVERY_REGISTER.md; Decision 14 |

---

### ME-17: C++ ERM Server Implementation (Duplicate)
| Field | Detail |
|-------|--------|
| **ID** | ME-17 (Duplicate of ME-06) |
| **Claim** | "C++ ERM Server implementation exists" |
| **Status** | **MISSING** — Duplicate of ME-06 |

---

### ME-18: HKDF/Transfer Tokens/Decoy in Main (Duplicate)
| Field | Detail |
|-------|--------|
| **ID** | ME-18 (Duplicate of ME-14) |
| **Claim** | "HKDF/Transfer Tokens/Decoy available in main" |
| **Status** | **MISSING** — Duplicate of ME-14 |

---

### ME-19: Modular Burner Architecture (Duplicate)
| Field | Detail |
|-------|--------|
| **ID** | ME-19 (Duplicate of ME-15) |
| **Claim** | "Modular burner architecture implemented" |
| **Status** | **MISSING** — Duplicate of ME-15 |

---

### ME-20: Predator Gate Python Bridge (Duplicate)
| Field | Detail |
|-------|--------|
| **ID** | ME-20 |
| **Claim** | "Predator Gate Python Bridge implemented" |
| **Status** | **MISSING** — Duplicate of ME-15 (part of modular burner refactor) |

---

### ME-21: Sovereign Tune Script (Duplicate)
| Field | Detail |
|-------|--------|
| **ID** | ME-21 (Duplicate of ME-16) |
| **Claim** | "Sovereign Tune Script implemented" |
| **Status** | **MISSING** — Duplicate of ME-16 |

---

## 2. MISSING EVIDENCE SUMMARY

| Category | Total | Critical (P0) | High (P1) | Medium (P2) | Low (P3) |
|----------|-------|---------------|-----------|-------------|----------|
| **Security/Crypto** | 5 | 3 (ME-01, ME-02, ME-03) | 1 (ME-06) | 1 (ME-13) | 0 |
| **Core Implementation** | 5 | 2 (ME-07, ME-08) | 2 (ME-11, ME-14) | 1 (ME-15) | 0 |
| **Testing/Validation** | 1 | 0 | 1 (ME-13) | 0 | 0 |
| **Historical Recovery** | 3 | 0 | 1 (ME-14) | 1 (ME-15) | 1 (ME-16) |
| **Total** | **16 unique** (21 with duplicates) | **5** | **4** | **2** | **1** |

---

## 3. MISSING EVIDENCE BY PRIORITY

| Priority | Missing Evidence | Required Action |
|----------|------------------|-----------------|
| **P0** | ME-01 (Justice Log HMAC), ME-02/09 (C++ Judge), ME-03/10 (Key Rotation/HSM), ME-07 (D4 Sectors), ME-08 (Mesh Socket in 8CV) | Implement immediately — blocks production |
| **P1** | ME-06/11 (C++ ERM Server), ME-11/17 (C++ ERM Server), ME-14 (HKDF/Transfer/Decoy), ME-13 (Mesh Tests) | Implement in Phase 1-2 |
| **P2** | ME-15/19 (Modular Burners), ME-18 (HKDF/Decoy), ME-19/20 (Burner Bridge) | Implement in Phase 2-3 |
| **P3** | ME-16/21 (Sovereign Tune Script) | Recover in Phase 3+ |

---

## 3. VERIFICATION COMMANDS FOR EACH MISSING EVIDENCE

| ID | Verification Command |
|----|---------------------|
| ME-01 | `grep -r "justice_log" Sovereign_PEU/src/` |
| ME-02/09 | `find Sovereign_PEU -name "*judge*" -type f`; `grep -r "class Judge" Sovereign_PEU/src/` |
| ME-03/10 | `grep -r "key.*rotat" Sovereign_PEU/src/`; `grep -r "HSM\|hsm" Sovereign_PEU/src/` |
| ME-06/11 | `find Sovereign_PEU -name "*erm*" -type f`; `grep -r "class ERM" Sovereign_PEU/src/ --include="*.cpp" --include="*.hpp"` |
| ME-07 | `ls FC_FLOW-/core_engine/src/sectors/`; `cat FC_FLOW-/core_engine/src/sectors/s*.cpp` |
| ME-08 | `grep -n "mesh_socket\|AEAD\|NonceStore\|HKDF" Sovereign_PEU/src/core/eight_cv.cpp` |
| ME-11 | Same as ME-06 |
| ME-13 | `git branch -a | grep mesh`; `git log --oneline mesh/socket-layer` |
| ME-14 | `git branch -a | grep feature`; `git log --oneline feature/rebrand` |
| ME-15 | `ls Sovereign_FC_FLOWStation/predator_gate/fc_flow/burner/`; `git branch -a | grep refactor` |
| ME-16 | `find . -name "*tune*" -type f`; `grep -r "sovereign_tune" .` |

---

**Report Complete**: MISSING_EVIDENCE_REGISTER.md  
**Classification**: FOUNDER AUTHORIZED — DOCUMENTATION & EVIDENCE CONSOLIDATION  
**Status**: ✅ COMPLETE — Missing evidence register created with 16 unique entries