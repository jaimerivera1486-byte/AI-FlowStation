# CHATGPT_REVIEW_GUIDE.md
## ChatGPT Review Guide — PEU Rebuild Evidence Hub

**Mission**: W3-EVIDENCE-HUB-001  
**Date**: 2026-12-03  
**Classification**: FOUNDER AUTHORIZED — DOCUMENTATION & EVIDENCE CONSOLIDATION  
**Authority**: Founder retains sole final architectural authority.

---

## 1. QUICK START — REPOSITORY MAP

### 1.1 Repository Location
- **Repository**: `jaimerivera1486-byte/AI-FlowStation`
- **Branch**: `rebuild/peu-evidence-baseline`
- **Evidence Root**: `docs/peu-rebuild/evidence/`

### 1.2 Directory Structure
```
docs/peu-rebuild/
├── README.md                          ← This guide
├── evidence/
│   ├── original-reports/              # 12 core tactical evaluation reports (from /sdcard/Download)
│   ├── architecture/                  # 5 architecture analysis reports
│   ├── division-audits/               # 6 division-specific audit reports
│   ├── historical-recovery/           # 8 historical/recovery reports
│   ├── security-findings/             # 5 security vulnerability reports
│   ├── mission-reports/               # 20+ mission/OP reports (OP-11, W2, W3, S2-E04, etc.)
│   ├── indexes/                       # 4 index files (manifest, cross-ref, contradictions, missing)
│   └── security-findings/             # Security vulnerability reports
└── review/
    ├── CHATGPT_REVIEW_GUIDE.md        ← You are here
    ├── EVIDENCE_CROSS_REFERENCE.md    # Component-to-report mapping
    ├── CONTRADICTION_REGISTER.md      # 25 contradictions with resolution paths
    ├── MISSING_EVIDENCE_REGISTER.md   # 16 missing evidence items
    └── CENTRAL_EVIDENCE_MANIFEST.md   # Master manifest with 176 entries
```

---

## 2. RECOMMENDED READING ORDER

### Phase 1: Foundation (Read First)
1. **TACTICAL_EVALUATION_MASTER_REPORT.md** — Executive summary, overall scores, critical findings
2. **SIX_DIVISION_CAPABILITY_MATRIX.md** — Capability matrix with weighted scores per division
3. **AUTHORITY_AND_INTERDIVISION_DEPENDENCY_MAP.md** — Authority hierarchy, message flows, dependencies
4. **UNIFIED_RECONSTRUCTION_RECOMMENDATION.md** — 4-phase reconstruction plan (16 weeks)

### Phase 2: Deep Dives (Core Architecture)
5. **8CV_ARCHITECTURE_AND_TIMING_AUDIT.md** — 8CV timing, energy model, mesh socket gap
5. **AUTHORITY_AND_INTERDIVISION_DEPENDENCY_MAP.md** — Authority hierarchy, message flows
6. **BUZZKILL_ENFORCEMENT_ANALYSIS.md** — Enforcement engine, trigger conditions, fail-safes
7. **TECUANI_TURFCONTROL_ANALYSIS.md** — TurfControl (integrated in FCFlowCore), Tecuani = branding

### Phase 3: Special Units & Divisions
8. **ROOM_3_4_5_DOOM_SQUAD_ANALYSIS.md** — SEU viability, Doom Squad role
9. **SECTOR_ENFORCEMENT_UNIT_POC_REPORT.md** — PoC results (7/10 pass, 3 fail)
10. **W2_DIVISION4_ALL_ROOMS_AUDIT.md** — D4 room foundation loss, all STUBs
11. **W2_CENTRAL_HUB_PROPOSED_ARCHITECTURE.md** — Central Hub proposal
12. **8CV_ARCHITECTURE_AND_TIMING_AUDIT.md** — 8CV timing, energy, mesh socket gap

### Phase 4: Security & Weaknesses
13. **CRITICAL_WEAKNESS_AND_RECOVERY_REGISTER.md** — 27 weaknesses (12 critical)
11. **CRITICAL_WEAKNESS_AND_RECOVERY_REGISTER.md** — 27 weaknesses (12 critical)
12. **BUZZKILL_ENFORCEMENT_ANALYSIS.md** — Enforcement engine details
13. **W3_UNDISPUTED_FLEX_COMPATIBILITY.md** — HMAC vs XOR mismatch (critical)

### Phase 3: Historical & Cross-Division
13. **W2_ARBITRATOR_HISTORICAL_RECOVERY.md** — 3 generations of Central Hub
13. **W2_ARBITRATOR_COMPONENT_COMPARISON.md** — Component comparison matrix
14. **W2_DIVISION4_ALL_ROOMS_AUDIT.md** — D4 room foundation loss
15. **SECTOR2_CROSS_DIVISION_CAPABILITY_MAP.md** — Cross-division capability map

### Phase 4: Security & Decisions
17. **CRITICAL_WEAKNESS_AND_RECOVERY_REGISTER.md** — 27 weaknesses, recovery tracking
18. **FOUNDER_DECISION_REGISTER.md** — 15 decisions requiring approval
18. **CONTRADICTION_REGISTER.md** — 25 contradictions with resolution paths
19. **MISSING_EVIDENCE_REGISTER.md** — 16 missing evidence items
20. **CENTRAL_EVIDENCE_MANIFEST.md** — Master manifest with 176 entries

---

## 3. KEY ARCHITECTURAL QUESTIONS TO ANSWER

### Authority & Governance
1. **Room 0 vs Room 2 Authority**: Room 2 = sole Green Light issuer; Room 0 = Apex/federal override only
2. **Operator Supremacy**: Rank 5, ultimate authority, can revoke GL
3. **UNDISPUTED + FLEX**: UNDISPUTED = root authority; FLEX = subordinate; both required for validation
7. **GreenLightTrigger/War Mode**: Room 2 issues GL; War Mode bypasses GL at ≥2 fallen rooms

### Authentication & Tokens
3. **UNDISPUTED + FLEX Dual Lock**: Both factors required (`factor_one` + `factor_two`)
4. **FLEX Internal**: Never exposed outside mesh
5. **PredatorGate**: Fuel cost + HMAC-SHA256 const-time + replay protection + secure zero
8. **Judge Server**: Python only; critical vulns (TEST_MODE, hardcoded key, chmod 0666, timing attack)

### Enforcement & Containment
5. **Buzzkill**: Only enforcement engine; requires warrant+GL; zero-tolerance bounded (4 types)
5. **Doom Squad**: Execution engine for Room 5; campaign-driven; calls `buzzkill` binary
5. **TurfControl**: Integrated in FCFlowCore (not separate); TURF layer = token check, eval, zap, predator

### Mesh & Timing
2. **8CV Engine**: 0.27s tick, 6 rooms, replenish→flow→stabilize→validate→health
2. **Mesh Socket Gap**: AEAD/NonceStore/HKDF in `mesh_socket.hpp` but NOT in 8CV tick
2. **ScrambleBoot**: 6 rooms default boot, rotation with WAR escalation, hostile MDM detection

### Cross-Division Integration
10. **D1→D2**: PredatorGate duplicated (not shared library)
11. **D1→D3**: MonitusProofEngine HMAC vs ExecutorNode XOR mismatch (CRITICAL)
11. **D1→D4**: Buzzkill→Censor rebrand; ERM STUB breaks Censor
13. **D1→D5**: Governance model reimplemented in Python; PEU integration permission-scoped

---

## 4. CRITICAL UNRESOLVED QUESTIONS (Require Founder Decisions)

| # | Question | Status | Decision Ref |
|---|----------|--------|--------------|
| 1 | Phase 0 Critical Fixes authorization | **PENDING** | Decision 1 |
| 2 | Repair Strategy (Option C vs others) | **PENDING** | Decision 2 |
| 3 | Authority Model (Federated vs Single) | **PENDING** | Decision 3 |
| 4 | C++ Judge Implementation | **PENDING** | Decision 4 |
| 4b | Key Rotation + HSM Scope | **PENDING** | Decision 4b |
| 5 | FC_FLOW- Censor Rebuild | **PENDING** | Decision 5 |
| 6 | ExecutorNode XOR→HMAC Fix | **PENDING** | Decision 6 |
| 7 | Mesh Socket Integration | **PENDING** | Decision 7 |
| 8 | Historical Recovery Scope | **PENDING** | Decision 8 |
| 9 | Key Rotation Scope | **PENDING** | Decision 9 |
| 10 | Operator Override Limit | **PENDING** | Decision 10 |
| 11 | Division 4 Restoration | **PENDING** | Decision 11 |
| 12 | C++ ERM Server | **PENDING** | Decision 12 |
| 13 | Test Rewrite | **PENDING** | Decision 13 |
| 14 | Branch Merge Strategy | **PENDING** | Decision 14 |
| 15 | Resources & Timeline | **PENDING** | Decision 15 |

---

## 5. WHERE TO FIND SOURCE CODE

### Primary Repositories (all in `/root/FlowStation-CommandCenter/repos/`)

| Repo | Path | Key Files |
|------|------|-----------|
| **Sovereign_PEU** | `/root/FlowStation-CommandCenter/repos/Sovereign_PEU/` | Core enforcement (LawGic, 8CV, ERM, Buzzkill, PredatorGate, Room 0, ScrambleBoot, mesh_socket.hpp) |
| **Sovereign_FC_FLOWStation** | `/root/FlowStation-CommandCenter/repos/Sovereign_FC_FLOWStation/` | Python flow tools, PredatorGate Python bridge |
| **Triage_Monitus-** | `/root/FlowStation-CommandCenter/repos/Triage_Monitus-/` | MonitusProofEngine (HMAC), ExecutorNode (XOR bug) |
| **FC_FLOW-** | `/root/FlowStation-CommandCenter/repos/FC_FLOW-/` | Division 4 sectors (all STUBs), Censor, CrossBolt, Reflex, React, Blackseal |
| **AI-FlowStation** | `/root/FlowStation-CommandCenter/repos/AI-FlowStation/` | Dashboard, Governance, Pipeline, PTY, Memory Depot, adapters |

### Key Source Files to Inspect

| Component | File Path | Key Lines |
|-----------|-----------|-----------|
| **LawGic Judge** | `Sovereign_PEU/rooms/room2_lawgic/room_core.cpp` | 1-600 (warrants, GL, 3FA, threat scoring) |
| **Room 0 Apex** | `Sovereign_PEU/room0.cpp` | 1-541 (federal predator, SOC, war mode) |
| **8CV Engine** | `Sovereign_PEU/src/core/eight_cv.cpp` | 92-124 (tick pipeline), 27 (0.27s tick) |
| **ERM (C++)** | `Sovereign_PEU/src/burners/erm.cpp` | 1-509 (incident detection, warrant/GL mgmt) |
| **Buzzkill** | `Sovereign_PEU/src/burners/buzzkill.cpp` | 82-177 (execute), 179-220 (zero tolerance) |
| **PredatorGate** | `Sovereign_PEU/src/burners/predator_gate.cpp` | 49-108 (validate_flex, HMAC, fuel, replay) |
| **Mesh Socket** | `Sovereign_PEU/include/mesh_socket.hpp` | Full file (AEAD, NonceStore, HKDF, decoy) |
| **8CV Tick** | `Sovereign_PEU/src/core/eight_cv.cpp` | 92-124 (pipeline), 27 (0.27s tick) |
| **ExecutorNode** | `Triage_Monitus-/src/sectors/s5_executor/executor_node.cpp` | 71-91 (XOR bug lines 80-82) |
| **MonitusProofEngine** | `Triage_Monitus-/src/sectors/s0_monitus/monitus_proof_engine.cpp` | 122-160 (HMAC proof gen) |
| **Python Judge** | `Sovereign_PEU/python/sovereign/judge_server.py` | 26,150-153 (TEST_MODE), 23 (hardcoded key), 47 (chmod 0666) |
| **ExecutorNode XOR** | `Triage_Monitus-/src/sectors/s5_executor/executor_node.cpp` | 80-82 (XOR bug) |
| **MonitusProofEngine** | `Triage_Monitus-/src/sectors/s0_monitus/monitus_proof_engine.cpp` | 122-160 (HMAC proof gen) |
| **FC_FLOW- Censor** | `FC_FLOW-/core_engine/src/enforcement/censor.cpp` | 91-106 (ERM STUB calls) |
| **FC_FLOW- ERM STUB** | `FC_FLOW-/core_engine/include/fc_flow/enforcement/erm_stub.hpp` | 9-16 (all false) |
| **FC_FLOW- Sectors** | `FC_FLOW-/core_engine/src/sectors/*.cpp` | All STUBs |
| **FC_FLOW- CrossBolt** | `FC_FLOW-/core_engine/src/enforcement/crossbolt.cpp` | Unwired |
| **8CV Tick** | `Sovereign_PEU/src/core/eight_cv.cpp` | 92-124 (pipeline), 27 (0.27s) |
| **Mesh Socket** | `Sovereign_PEU/include/mesh_socket.hpp` | Full file (AEAD/NonceStore/HKDF) |
| **Python Judge** | `Sovereign_PEU/python/sovereign/judge_server.py` | 26,150-153 (TEST_MODE), 23 (key), 47 (chmod 0666) |
| **ExecutorNode XOR** | `Triage_Monitus-/src/sectors/s5_executor/executor_node.cpp` | 80-82 (XOR bug) |
| **MonitusProofEngine** | `Triage_Monitus-/src/sectors/s0_monitus/monitus_proof_engine.cpp` | 122-160 (HMAC proof gen) |

---

## 5. HOW TO NAVIGATE THE EVIDENCE

### Using the Indexes
1. **CENTRAL_EVIDENCE_MANIFEST.md** — Master list of all 176 entries with SHA-256 (when available)
2. **EVIDENCE_CROSS_REFERENCE.md** — Component → Report mapping (39 components mapped)
3. **CONTRADICTION_REGISTER.md** — 25 contradictions with resolution paths
4. **MISSING_EVIDENCE_REGISTER.md** — 16 missing evidence items with verification commands

### Searching for Specific Topics
- **Authority questions** → `AUTHORITY_AND_INTERDIVISION_DEPENDENCY_MAP.md`
- **Security vulnerabilities** → `CRITICAL_WEAKNESS_AND_RECOVERY_REGISTER.md`
- **Component comparisons** → `W2_ARBITRATOR_COMPONENT_COMPARISON.md`
- **Historical evolution** → `W2_ARBITRATOR_HISTORICAL_RECOVERY.md`
- **Division 4 specifics** → `W2_DIVISION4_ALL_ROOMS_AUDIT.md`
- **Tactical scenarios** → `TACTICAL_SCENARIO_TEST_RESULTS.md`
- **Reconstruction plan** → `UNIFIED_RECONSTRUCTION_RECOMMENDATION.md`
- **Founder decisions needed** → `FOUNDER_DECISION_REGISTER.md`

---

## 6. IMPORTANT UNRESOLVED QUESTIONS (ChatGPT Should Address)

### Architecture
1. **Should the Central Hub be a new component or LawGic+Room 0 federation?**
2. **Is the 6-room model fixed or should D4 adopt 7-sector model?**
3. **Should TurfControl be extracted as separate component?**
4. **Is the 6-room mesh sufficient for industrial scale?**

### Security
5. **What is the timeline for C++ Judge replacement?**
6. **What HSM vendor/standard for key rotation?**
5. **What is the acceptable risk window for TEST_MODE removal?**
5. **What is the migration path for existing Python Judge deployments?**

### Integration
9. **Can mesh socket be integrated without breaking 8CV timing?**
9. **What is the rollback plan for mesh integration?**
10. **How to handle D4 sector migration without downtime?**

### Testing & Validation
11. **What test coverage is required for C++ Judge?**
11. **How to validate HMAC→XOR fix without breaking existing deployments?**
12. **What are the acceptance criteria for mesh integration?**

---

## 7. FILES THAT ARE ORIGINAL EVIDENCE vs GENERATED INDEXES

### Original Evidence (Preserved As-Is)
- All files in `evidence/original-reports/`
- All files in `evidence/architecture/`
- All files in `evidence/division-audits/`
- All files in `evidence/historical-recovery/`
- All files in `evidence/security-findings/`
- All files in `evidence/mission-reports/`
- Source code files in the 5 repositories

### Generated Indexes (Created by ULTRA)
- `indexes/CENTRAL_EVIDENCE_MANIFEST.md`
- `indexes/EVIDENCE_CROSS_REFERENCE.md`
- `indexes/CONTRADICTION_REGISTER.md`
- `indexes/MISSING_EVIDENCE_REGISTER.md`
- `review/CHATGPT_REVIEW_GUIDE.md` (this file)
- `review/EVIDENCE_CROSS_REFERENCE.md`
- `review/CONTRADICTION_REGISTER.md`
- `review/MISSING_EVIDENCE_REGISTER.md`
- `review/CENTRAL_EVIDENCE_MANIFEST.md`

---

## 8. FINAL NOTES FOR CHATGPT

### What NOT to Assume
- ❌ Source presence ≠ operational capability
- ❌ Test passing ≠ production readiness (see `test_dual_crypto.cpp`)
- ❅ Header file existence ≠ implementation complete (D4 sectors)
- ❌ Python service running ≠ production ready (Judge/ERM servers)
- ❌ Design document ≠ implementation (W2_CENTRAL_HUB_PROPOSED_ARCHITECTURE.md is proposal)

### What TO Trust
- ✅ Source code in Sovereign_PEU main branch (D1 core)
- ✅ Test results with specific numbers (222K/523K/sec, 116/117 tests)
- ✅ Explicit code references with line numbers
- ✅ Explicit "STUB" markings in D4 code
- ✅ Explicit "STUB" markings in FC_FLOW- ERM/TokenFlow/FuelFlow/GateStats

### Verification Protocol
1. **Always check source code first** — reports can be outdated
2. **Verify line numbers** — code changes, line numbers shift
3. **Check git history** — recent commits may have fixed issues
4. **Cross-reference multiple reports** — use EVIDENCE_CROSS_REFERENCE.md
5. **Flag contradictions** — use CONTRADICTION_REGISTER.md
5. **Note missing evidence** — use MISSING_EVIDENCE_REGISTER.md

---

## 9. CONTACT & ESCALATION

- **Founder Authority**: All architectural decisions require Founder approval (see `FOUNDER_DECISION_REGISTER.md`)
- **15 Decisions Pending**: See `FOUNDER_DECISION_REGISTER.md` for signature block
- **No Implementation Authorized**: This is evidence consolidation only
- **READ-ONLY Mission**: No source modifications, no deployments, no external communications

---

**Welcome to the PEU Rebuild Evidence Hub.** This hub contains everything needed to independently assess the architecture, identify contradictions, verify claims against source code, and produce the next authoritative reconstruction blueprint.

**Start with**: `TACTICAL_EVALUATION_MASTER_REPORT.md` → `SIX_DIVISION_CAPABILITY_MATRIX.md` → `AUTHORITY_AND_INTERDIVISION_DEPENDENCY_MAP.md`

---

**Document**: CHATGPT_REVIEW_GUIDE.md  
**Version**: 1.0  
**Date**: 2026-12-03  
**Classification**: FOUNDER AUTHORIZED — DOCUMENTATION & EVIDENCE CONSOLIDATION  
**Status**: ✅ COMPLETE — Review guide created