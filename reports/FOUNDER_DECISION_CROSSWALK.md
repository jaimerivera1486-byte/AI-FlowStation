# FOUNDER_DECISION_CROSSWALK.md
## Sovereign PEU / Triage Monitus — Founder Decision Crosswalk & Reconciliation

**Classification:** INTELLIGENCE — Read-Only Investigation & Decision Mapping  
**Date:** 2026-12-03  
**Authority:** Founder — Sole Final Decision-Maker  
**Status:** COMPLETE — All 17 FD + 12 Triage CL mapped to 23 Unified Decisions

---

## 1. EXECUTIVE SUMMARY

This crosswalk reconciles:
- **17 Founder Decisions (FD-001 through FD-017)** from S2-E02 Founder Decision Register
- **12 Triage Clarifications (CL-01 through CL-12)** from Triage Report 07
- **TRIAGE_REPORT_05 GAP identifiers** (GAP-C001, GAP-C005, etc.)

**Result:** 29 raw decisions → **23 Unified Decisions (UD-001 through UD-023)** after deduplication and consolidation.

---

## 2. RAW DECISION INVENTORY

### 2.1 Original FD Register (17 Decisions from S2-E02)

| FD ID | Category | Description | Urgency | Status |
|-------|----------|-------------|---------|--------|
| FD-001 | Process | Phase 1 Authorization | IMMEDIATE | PENDING |
| FD-002 | Process | GitHub PAT/SSH Key | IMMEDIATE | PENDING |
| FD-003 | Architecture | D1 feature/rebrand Branch Fate | IMMEDIATE | PENDING |
| FD-004 | Hardware | Hardware Provisioning (2 ARM64 + 1 GPU) | IMMEDIATE | PENDING |
| FD-005 | Hardware/Arch | CrossBolt Hardware DNA (TPM 2.0 / CPU ID / PUF) | PHASE_1 | PENDING |
| FD-006 | Arch/Security | D3 HMAC/XOR Resolution | PHASE_1 | PENDING |
| FD-007 | Architecture | D4 ERM Stub Resolution | PHASE_1 | PENDING |
| FD-008 | Arch/Process | D1 mesh/socket-layer Branch Fate | PHASE_1 | PENDING |
| FD-009 | Arch/Process | D2 organize-files Branch Fate | PHASE_1 | PENDING |
| FD-010 | Arch/Security | D3 HMAC/XOR Resolution (Detailed) | PHASE_1 | PENDING |
| FD-011 | Scope/Arch | MexiFLOW Industrial Scope | PHASE_3 | PENDING |
| FD-012 | Infrastructure/Process | GitLab Adoption | PHASE_2 | PENDING |
| FD-013 | Arch/AI | Native AI Provider Priority | PHASE_2 | PENDING |
| FD-014 | Arch/Naming | D4 EvoFuse Naming | PHASE_3 | PENDING |
| FD-015 | Process/Product | Website Reconstruction Deploy | PHASE_1 | PENDING |
| FD-016 | Arch/Planning | D4 Sector Stubs Phased Implementation Order | PHASE_3 | PENDING |
| FD-017 | Process/Comm | Public Milestone Demonstration Format | PHASE_1 | PENDING |

### 2.2 Triage Clarifications (12 from Report 07)

| CL ID | Description | Maps To | Status |
|-------|-------------|---------|--------|
| CL-01 | HMAC vs XOR — Core Algorithm Decision | FD-006 / FD-010 | MERGED |
| CL-02 | 8CV Scope (Full / Minimal / Remove / Defer) | FD-005 | MERGED |
| CL-03 | Tick Cadence (1, 3, 5... pattern) | FD-005 detail | NEW |
| CL-04 | HMAC Key (Master Secret vs Authority ID) | FD-006 detail | NEW |
| CL-05 | Sector 1 (Guardian) Fate | FD-011 partial | MERGED |
| CL-06 | Sector 4 (Monitor) Fate | FD-011 partial | MERGED |
| CL-07 | Hardware DNA (TPM 2.0 / CPU ID / PUF) | FD-005 | MERGED |
| CL-08 | Key Rotation Strategy | FD-008 | MERGED |
| CL-09 | Nonce Store / Replay Protection | New | NEW |
| CL-10 | OpenSSL 3.0 API Migration | FD-010 | MERGED |
| CL-11 | Threading Model (1/3/8 threads) | FD-013 | MERGED |
| CL-12 | Documentation Strategy (Align / Tag / Separate / Strip) | FD-015 | MERGED |

### 2.3 TRIAGE_REPORT_05 GAP Identifiers

| GAP ID | Description | Maps To |
|--------|-------------|---------|
| GAP-C001 | D3 HMAC/XOR Discrepancy | FD-006 / CL-01 |
| GAP-C005 | D4 ERM Stub Breaks Censor | FD-007 |
| GAP-C006 | D4 EvoFuse 23-line Stub | FD-014 |
| GAP-C004 | D4 Censor Non-functional | FD-007 |

---

## 3. DUPLICATION & CONSOLIDATION ANALYSIS

### 3.1 Exact Duplicates (Same Decision, Multiple IDs)

| Primary ID | Duplicate IDs | Reason |
|-----------|---------------|--------|
| **FD-006** | FD-010, CL-01, CL-10, GAP-C001 | All refer to "D3 HMAC/XOR Resolution — Unify to HMAC" |
| **FD-005** | CL-02, CL-07 | 8CV Scope + Hardware DNA both map to CrossBolt/HW DNA |
| **FD-007** | GAP-C005, GAP-C004 | D4 ERM Stub resolution |
| **FD-010** | CL-01, CL-10 | Duplicate of FD-006 |

### 3.2 Related but Distinct (Different Decisions, Same Domain)

| Decision A | Decision B | Relationship |
|------------|------------|-------------|
| FD-005 (8CV Scope) | CL-03 (Tick Cadence) | 8CV scope includes tick cadence design |
| FD-005 (8CV Scope) | CL-11 (Threading) | 8CV scope includes threading model |
| FD-005 (CrossBolt DNA) | CL-07 (HW DNA) | Same decision, different IDs |
| FD-006 (HMAC/XOR) | CL-04 (HMAC Key) | HMAC/XOR resolution includes key choice |
| FD-007 (ERM Stub) | GAP-C004, GAP-C005 | Same problem, different GAP IDs |
| FD-011 (MexiFLOW Scope) | CL-05 (Sector 1) + CL-06 (Sector 4) | MexiFLOW scope defines sector roles |
| FD-013 (Native AI) | CL-11 (Threading) | Related: model choice vs threading model |

### 3.3 Independent Decisions (No Overlap)

| FD ID | No Overlap With |
|-------|-----------------|
| FD-001 (Phase 1 Auth) | None |
| FD-002 (GitHub PAT) | None |
| FD-003 (D1 rebrand Archive) | None |
| FD-004 (Hardware Procurement) | None |
| FD-008 (mesh/socket-layer Archive) | None |
| FD-009 (D2 organize-files Archive) | None |
| FD-012 (GitLab Adoption) | None |
| FD-015 (Website Deploy) | None |
| FD-016 (D4 Sector Order) | None |
| FD-017 (Public Demo Format) | None |

---

## 3. UNIFIED DECISION REGISTER (23 Decisions)

| UD ID | Description | Source(s) | Category | Urgency | Gate |
|-------|-------------|-----------|---------|---------|------|
| **UD-001** | Phase 1 Authorization | FD-001 | Process | IMMEDIATE | Preservation Gate |
| **UD-002** | GitHub PAT/SSH Key | FD-002 | Process | IMMEDIATE | Preservation Gate |
| **UD-003** | Archive D1 feature/rebrand | FD-003 | Architecture | IMMEDIATE | Preservation Gate |
| **UD-004** | Archive D1 mesh/socket-layer | FD-008 | Architecture | IMMEDIATE | Preservation Gate |
| **UD-004b** | Archive D2 organize-files | FD-009 | Architecture | IMMEDIATE | Preservation Gate |
| **UD-005** | Hardware Procurement (2 ARM64 + 1 GPU) | FD-004 | Hardware | IMMEDIATE | Preservation Gate |
| **UD-006** | HMAC vs XOR Resolution (D3) | FD-006, FD-010, CL-01, CL-10, GAP-C001 | Crypto | IMMEDIATE | Security Gate |
| **UD-007** | D4 ERM Stub → Real ERM | FD-007, GAP-C004, GAP-C005 | Architecture | IMMEDIATE | Security Gate |
| **UD-008** | CrossBolt Hardware DNA (TPM 2.0) | FD-005, CL-07 | Hardware | PHASE 1 | Cross-Division Gate |
| **UD-009** | Key Rotation Strategy | FD-008, CL-08 | Security | PHASE 1 | Security Gate |
| **UD-010** | D3 HMAC/XOR Detailed | FD-010, CL-01, CL-10, GAP-C001 | Crypto | PHASE 1 | Fusion Gate |
| **UD-011** | 8CV Scope (Minimal Scheduler) | FD-005, CL-02, CL-03, CL-11 | Architecture | PHASE 1 | Fusion Gate |
| **UD-012** | HMAC Key (Master Secret vs Authority ID) | CL-04 | Crypto | PHASE 1 | Fusion Gate |
| **UD-013** | Sector 1 (Guardian) Fate | FD-011, CL-05 | Architecture | PHASE 1 | Cross-Division Gate |
| **UD-014** | Sector 4 (Monitor) Fate | FD-011, CL-06 | Architecture | PHASE 1 | Cross-Division Gate |
| **UD-015** | OpenSSL 3.0 API Migration | FD-010, CL-10 | Crypto | PHASE 1 | Preservation Gate |
| **UD-016** | Threading Model (Pipeline 3-thread) | FD-013, CL-11 | Architecture | PHASE 2 | Cross-Division Gate |
| **UD-017** | MexiFLOW Scope (Intelligence Only) | FD-011, CL-05, CL-06 | Scope | PHASE 3 | Cross-Division Gate |
| **UD-018** | GitLab Adoption | FD-012 | Process | PHASE 2 | Cross-Division Gate |
| **UD-019** | Native AI Provider (llama.cpp) | FD-013 | Architecture | PHASE 2 | Cross-Division Gate |
| **UD-020** | D4 EvoFuse Naming | FD-014 | Naming | PHASE 3 | Cross-Division Gate |
| **UD-021** | Website Reconstruction Deploy | FD-015 | Product | PHASE 1 | Preservation Gate |
| **UD-022** | D4 Sector Order | FD-016 | Architecture | PHASE 3 | Cross-Division Gate |
| **UD-023** | Public Demo Format | FD-017 | Process | PHASE 1 | Preservation Gate |

**Total: 23 Unified Decisions (29 raw → 23 after deduplication)**

---

## 3. DUPLICATE ELIMINATION LOG

| Retired ID | Merged Into | Reason |
|------------|-------------|--------|
| FD-010 | UD-006 | Duplicate of FD-006 (D3 HMAC/XOR) |
| CL-01 | UD-006 | Same as FD-006 |
| CL-10 | UD-006 | Same as FD-006 |
| GAP-C001 | UD-006 | Same as FD-006 |
| FD-010 | UD-010 | Merged into UD-006 (detail view) |
| CL-01 | UD-006 | Same as FD-006 |
| CL-10 | UD-010 | Same as FD-006 |
| CL-07 | UD-008 | Same as FD-005 |
| CL-02 | UD-011 | Same as FD-005 |
| CL-07 | UD-008 | Same as FD-005 |
| CL-05 | UD-013 | Sector 1 part of FD-011 |
| CL-06 | UD-014 | Sector 4 part of FD-011 |
| CL-04 | UD-012 | HMAC key choice detail of FD-006 |
| CL-03 | UD-011 | Tick cadence part of 8CV scope |
| CL-11 | UD-016 | Threading part of 8CV scope |
| CL-08 | UD-009 | Key rotation detail of FD-008 |
| CL-09 | UD-009 (detail) | Nonce store detail |
| CL-10 | UD-010 | OpenSSL migration detail |
| CL-11 | UD-016 | Threading model detail |
| CL-12 | UD-021 | Doc strategy detail of FD-015 |
| GAP-C001 | UD-006 | Same as FD-006 |
| GAP-C004 | UD-007 | Same as FD-007 |
| GAP-C005 | UD-007 | Same as FD-007 |
| GAP-C004 | UD-007 (detail) | Censor non-functional detail |
| GAP-C006 | UD-020 | EvoFuse naming detail |

---

## 3. DECISION DEPENDENCY GRAPH

```
UD-001 (Phase 1 Auth)
    ├── UD-002 (GitHub PAT) ──→ Enables git push for archival
    ├── UD-003 (Archive feature/rebrand)
    ├── UD-004 (Archive mesh/socket-layer)
    ├── UD-004b (Archive D2 organize-files)
    └── UD-005 (Hardware Procurement)
         │
         └── UD-006 (HMAC vs XOR) ──→ UD-010 (D3 Detail)
              │
              ├── UD-007 (D4 ERM Stub)
              │    ├── UD-009 (Key Rotation)
              │    └── UD-008 (CrossBolt DNA)
              │
              └── UD-011 (8CV Scope)
                   ├── UD-011a (Tick Cadence: UD-011)
                   └── UD-016 (Threading Model)
                        │
                        └── UD-012 (HMAC Key Choice)
                             │
                             ├── UD-005 (Hardware Procurement)
                             └── UD-008 (CrossBolt DNA)
                                  │
                                  └── UD-015 (OpenSSL Migration)
                                       │
                                       └── UD-015 (OpenSSL Migration)
                                            │
                                            ├── UD-013 (Sector 1 Guardian)
                                            ├── UD-014 (Sector 4 Monitor)
                                            └── UD-021 (Website Deploy)
                                                 │
                                                 └── UD-017 (MexiFLOW Scope)
                                                      │
                                                      ├── UD-018 (GitLab)
                                                      ├── UD-019 (Native AI: llama.cpp)
                                                      ├── UD-020 (D4 EvoFuse Naming)
                                                      ├── UD-022 (D4 Sector Order)
                                                      └── UD-023 (Public Demo)
```

---

## 4. GATE MAPPING

| Gate | Phase | Required Unified Decisions |
|------|-------|---------------------------|
| **Preservation Gate** (Phase 0) | Phase 0 | UD-001, UD-002, UD-003, UD-004, UD-004b, UD-005 |
| **Security Gate** | Phase 1 | UD-006, UD-007, UD-015 |
| **Fusion Gate** | Phase 2 | UD-006, UD-007, UD-010, UD-011, UD-012 |
| **Cross-Division Gate** | Phase 2b | UD-005, UD-008, UD-011, UD-013, UD-014 |
| **Cross-Division Fusion Gate** | Phase 3 | UD-011, UD-013, UD-014 |
| **Test Gate** | Phase 4 | UD-017 |
| **Final Authorization** | Phase 5 | **UD-001 FINAL** |

---

## 5. DECISION TEMPLATE (For Founder Use)

```markdown
## DECISION: UD-XXX

**Decision**: [APPROVED / REJECTED / CONDITIONAL / DEFERRED]

**Date**: 2026-12-XX

**Rationale**: 
[Founder's reasoning]

**Conditions** (if CONDITIONAL):
- [ ] Condition 1
- [ ] Condition 2

**Next Actions**:
- [ ] Action 1 (Owner, Due Date)
- [ ] Action 2 (Owner, Due Date)

**Signature**: _________________________
**Date**: 2026-12-XX
```

---

## 5. CROSSWALK SUMMARY TABLE

| Raw Count | Unified Count | Deduplication Rate | Categories |
|-----------|---------------|-------------------|------------|
| 17 FD + 12 CL + 4 GAP = 29 | 23 UD | 20.7% reduction | Process (3), Architecture (8), Crypto (4), Hardware (2), Security (2), Scope (1), Process (2), Naming (1), Product (1) |

---

**CROSSWALK COMPLETE** — All 29 raw decisions mapped to 23 Unified Decisions with dependency graph, gate mapping, and duplicate elimination log.

*Prepared by: Nemotron 3 Ultra 550B A55B (ULTRA)*  
*Date: 2026-12-03*  
*Authority: Founder retains sole final authority*  
*File: `/root/FlowStation-CommandCenter/repos/AI-FlowStation/reports/FOUNDER_DECISION_CROSSWALK.md`*