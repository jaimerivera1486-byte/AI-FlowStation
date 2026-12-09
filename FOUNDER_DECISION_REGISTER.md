# FOUNDER_DECISION_REGISTER.md
## ULTRA — Founder Decision Register

**Mission**: ULTRA — Six-Division Report Intelligence & Architecture Review  
**Date**: 2026-12-05  
**Classification**: FOUNDER-LEVEL ARCHITECTURE INTELLIGENCE  
**Authority**: Founder — Sole Final Decision-Maker  

---

## 1. DECISION REGISTER OVERVIEW

This register tracks all decisions requiring explicit Founder approval. Each decision is tracked with options, recommendation, and final ruling.

**Status Legend**: ⏳ **PENDING** | ✅ **APPROVED** | 🔄 **REVISED** | ⏸ **DEFERRED** | ❌ **REJECTED**

---

## 2. ARCHITECTURAL AUTHORITY DECISIONS

### FD-001: Room 0 "GL Consensus" vs LawGic "Sole GL Authority"
| Field | Value |
|-------|-------|
| **Status** | ⏳ **PENDING** |
| **Category** | Authority Architecture |
| **Question** | Does Room 0 "GL consensus" mean Room 0 has veto/approval over LawGic GL, or does Room 0 merely facilitate while LawGic decides? |
| **Options** | A) Room 0 facilitates consensus, LawGic issues GL (current implementation)<br>B) Room 0 has veto/approval power over LawGic GL |
| **Recommendation** | **Option A** — Room 0 facilitates consensus building, LawGic remains sole GL issuer |
| **Impact** | Defines whether Room 0 has operational veto power |
| **Dependencies** | LawGic Judge implementation, Room 0 consensus logic |
| **Founder Decision** | ⏳ **PENDING** |
| **Decision Date** | — |
| **Rationale** | — |

### FD-002: War Mode Authorization
| Field | Value |
|-------|-------|
| **Status** | ⏳ **PENDING** |
| **Category** | Authority Architecture |
| **Question** | Who authorizes War Mode? LawGic alone, or LawGic + Operator dual approval? |
| **Options** | A) LawGic Judge sole authority for War Mode<br>B) LawGic + Operator dual approval required |
| **Recommendation** | **Option B** — Dual approval for War Mode (highest authority action) |
| **Impact** | Defines War Mode activation authority |
| **Dependencies** | LawGic Judge, Operator Rank 5 |
| **Founder Decision** | ⏳ **PENDING** |
| **Decision Date** | — |
| **Rationale** | — |

### FD-003: Room Fall Trigger Authority
| Field | Value |
|-------|-------|
| **Status** | ⏳ **PENDING** |
| **Category** | Authority Architecture |
| **Question** | What triggers Room Fall? Automatic on authority chain break, or Operator manual trigger only? |
| **Options** | A) Automatic on authority chain break (current implementation)<br>B) Operator manual trigger only |
| **Recommendation** | **Option A** — Automatic with Operator override capability |
| **Impact** | Defines fail-closed behavior trigger |
| **Dependencies** | Room Fall logic, Operator override |
| **Founder Decision** | ⏳ **PENDING** |
| **Decision Date** | — |
| **Rationale** | — |

### FD-004: Room Fall Recovery
| Field | Value |
|-------|-------|
| **Status** | ⏳ **PENDING** |
| **Category** | Authority Architecture |
| **Question** | How does system recover from Room Fall? Automatic after Operator auth, or manual Operator intervention only? |
| **Options** | A) Automatic after Operator authentication<br>B) Manual Operator intervention required |
| **Recommendation** | **Option B** — Manual Operator intervention required (highest security) |
| **Impact** | Defines recovery procedure after fail-closed |
| **Dependencies** | Room Fall logic, Operator authentication |
| **Founder Decision** | ⏳ **PENDING** |
| **Decision Date** | — |
| **Rationale** | — |

### FD-005: Override Limit (Max 2)
| Field | Value |
|-------|-------|
| **Status** | ⏳ **PENDING** |
| **Category** | Authority Architecture |
| **Question** | Should override limit remain at maximum 2, or be increased/removed? |
| **Options** | A) Keep at 2 (current)<br>B) Increase to 3<br>C) Remove limit |
| **Recommendation** | **Option A** — Keep at 2 (current, proven) |
| **Impact** | Defines Operator override authority limits |
| **Dependencies** | LawGic Judge override logic |
| **Founder Decision** | ⏳ **PENDING** |
| **Decision Date** | — |
| **Rationale** | — |

### FD-006: Justice Log Cryptography
| Field | Value |
|-------|-------|
| **Status** | ⏳ **PENDING** |
| **Category** | Security Architecture |
| **Question** | Replace justice_log `std::hash` with HMAC-SHA256? |
| **Options** | A) HMAC-SHA256 (required for cryptographic integrity)<br>B) Keep `std::hash` (current, weak) |
| **Recommendation** | **Option A** — HMAC-SHA256 mandatory for cryptographic integrity |
| **Impact** | Cryptographic integrity of audit trail |
| **Dependencies** | Justice log implementation |
| **Founder Decision** | ⏳ **PENDING** |
| **Decision Date** | — |
| **Rationale** | — |

### FD-007: Key Rotation Scope
| Field | Value |
|-------|-------|
| **Status** | ⏳ **PENDING** |
| **Category** | Security Architecture |
| **Question** | Full rotation of all master secrets, or partial (Judge/ERM only)? |
| **Options** | A) Full rotation (all master secrets)<br>B) Partial (Judge/ERM only) |
| **Recommendation** | **Option A** — Full rotation (all master secrets) |
| **Impact** | Comprehensive key hygiene |
| **Dependencies** | HSM integration, key management system |
| **Founder Decision** | ⏳ **PENDING** |
| **Decision Date** | — |
| **Rationale** | — |

### FD-008: HSM Integration
| Field | Value |
|-------|-------|
| **Status** | ⏳ **PENDING** |
| **Category** | Security Architecture |
| **Question** | Mandatory HSM integration for production, or optional? |
| **Options** | A) Mandatory for production<br>B) Optional |
| **Recommendation** | **Option A** — Mandatory for production |
| **Impact** | Hardware security module requirement |
| **Dependencies** | HSM procurement, integration |
| **Founder Decision** | ⏳ **PENDING** |
| **Decision Date** | — |
| **Rationale** | — |

---

## 3. PLAZA DE OPERACIONES DECISIONS

### FD-PLAZA-01: Plaza Status
| Field | Value |
|-------|-------|
| **Status** | ⏳ **PENDING** |
| **Category** | Plaza Architecture |
| **Question** | Should Plaza be presented as implemented or proposed concept? |
| **Options** | A) Proposed concept (label as such)<br>B) Implemented (show evidence) |
| **Recommendation** | **Option A** — Label as proposed concept |
| **Impact** | Document accuracy, investor expectations |
| **Dependencies** | Plaza implementation status |
| **Founder Decision** | ⏳ **PENDING** |
| **Decision Date** | — |
| **Rationale** | — |

### FD-PLAZA-02: Division Ownership
| Field | Value |
|-------|-------|
| **Status** | ⏳ **PENDING** |
| **Category** | Plaza Architecture |
| **Question** | Which division owns Plaza Core? |
| **Options** | A) D6 (MexiFLOW Industrial) owns Plaza Core<br>B) D5 (AI-FlowStation) owns Plaza Core<br>C) New Plaza Division |
| **Recommendation** | **Option B** — D5 (AI-FlowStation) owns Plaza Core (orchestration expertise) |
| **Impact** | Division responsibility, resource allocation |
| **Dependencies** | D5 capacity, D6 requirements |
| **Founder Decision** | ⏳ **PENDING** |
| **Decision Date** | — |
| **Rationale** | — |

### FD-PLAZA-03: Guest Access Level
| Field | Value |
|-------|-------|
| **Status** | ⏳ **PENDING** |
| **Category** | Plaza Architecture |
| **Question** | What level of access do guests have? |
| **Options** | A) Read-only observation only<br>B) Limited interaction (scenario selection) |
| **Recommendation** | **Option A** — Read-only observation only |
| **Impact** | Guest experience, security boundary |
| **Dependencies** | Guest terminal design |
| **Founder Decision** | ⏳ **PENDING** |
| **Decision Date** | — |
| **Rationale** | — |

### FD-PLAZA-04: Evaluator Access Level
| Field | Value |
|-------|-------|
| **Status** | ⏳ **PENDING** |
| **Category** | Plaza Architecture |
| **Question** | What level of access do technical evaluators have? |
| **Options** | A) Deep evidence inspection only<br>B) Evidence + limited interaction |
| **Recommendation** | **Option A** — Deep evidence inspection only |
| **Impact** | Evaluator capabilities, security boundary |
| **Dependencies** | Evaluator console design |
| **Founder Decision** | ⏳ **PENDING** |
| **Decision Date** | — |
| **Rationale** | — |

### FD-PLAZA-05: Synthetic vs Production Data Separation
| Field | Value |
|-------|-------|
| **Status** | ⏳ **PENDING** |
| **Category** | Plaza Architecture |
| **Question** | How strictly should synthetic and production data be separated? |
| **Options** | A) Strict separation (separate DBs, token namespaces)<br>B) Shared DB with tags |
| **Recommendation** | **Option A** — Strict separation (separate DBs, token namespaces) |
| **Impact** | Data integrity, security, compliance |
| **Dependencies** | Database architecture, token namespaces |
| **Founder Decision** | ⏳ **PENDING** |
| **Decision Date** | — |
| **Rationale** | — |

### FD-PLAZA-06: Emergency Stop Scope
| Field | Value |
|-------|-------|
| **Status** | ⏳ **PENDING** |
| **Category** | Plaza Architecture |
| **Question** | What does emergency stop affect? |
| **Options** | A) Plaza only<br>B) Plaza + dependent synthetic<br>C) Plaza + production |
| **Recommendation** | **Option A** — Plaza only |
| **Impact** | Safety boundary, production protection |
| **Dependencies** | Emergency stop implementation |
| **Founder Decision** | ⏳ **PENDING** |
| **Decision Date** | — |
| **Rationale** | — |

### FD-PLAZA-07: Plaza in Venture Dossier
| Field | Value |
|-------|-------|
| **Status** | ⏳ **PENDING** |
| **Category** | Documentation |
| **Question** | How should Plaza appear in Venture Dossier? |
| **Options** | A) Include as proposed concept<br>B) Include as implemented<br>C) Exclude |
| **Recommendation** | **Option A** — Include as proposed concept |
| **Impact** | Investor perception, document accuracy |
| **Dependencies** | Venture Dossier content |
| **Founder Decision** | ⏳ **PENDING** |
| **Decision Date** | — |
| **Rationale** | — |

---

## 4. FOUNDING 50 BENEFIT DECISIONS

**Status**: ⏳ **ALL PENDING** — 30 benefits require individual decisions

| Benefit ID | Proposed Benefit | Deliverable? | Financial/Legal Obligation? | Decision |
|------------|------------------|--------------|----------------------------|----------|
| B-01 | Lifetime advisory role* | Advisory capacity only | No financial obligation | ⏳ PENDING |
| B-02 | Direct founder access* | Direct communication channel | Time commitment | ⏳ PENDING |
| B-03 | Governance vote weight 2x* | Enhanced voting rights | Governance structure change | ⏳ PENDING |
| B-04 | Architecture review board* | Board seat | Governance obligation | ⏳ PENDING |
| B-05 | Technical veto power* | Veto on technical decisions | Technical authority | ⏳ PENDING |
| B-06 | Lifetime license* | Perpetual software license | IP licensing | ⏳ PENDING |
| B-07 | Security audit access* | Audit participation | Confidentiality agreement | ⏳ PENDING |
| B-08 | Key ceremony participant* | Ceremonial role | Ceremonial only | ⏳ PENDING |
| B-09 | Veto on crypto changes* | Veto on cryptographic parameters | Technical authority | ⏳ PENDING |
| B-10 | Pilot program priority* | Early access to pilots | No cost obligation | ⏳ PENDING |
| B-11 | Industrial advisory board* | Board seat | Governance obligation | ⏳ PENDING |
| B-12 | Factory visit access* | Facility tours | Safety/liability waiver | ⏳ PENDING |
| B-13 | Model approval authority* | Veto on model deployment | Technical authority | ⏳ PENDING |
| B-14 | Training data veto* | Veto on training data | Data governance | ⏳ PENDING |
| B-15 | Local-first veto* | Veto on cloud dependencies | Architecture authority | ⏳ PENDING |
| B-16 | Governance council seat* | Council seat | Governance obligation | ⏳ PENDING |
| B-17 | Workflow veto* | Veto on workflow changes | Process authority | ⏳ PENDING |
| B-18 | Process design input* | Process design participation | Advisory | ⏳ PENDING |
| B-19 | Archive access* | Memory Depot/Archive access | Data access | ⏳ PENDING |
| B-20 | Provenance authority* | Provenance decisions | Data governance | ⏳ PENDING |
| B-21 | Retention policy vote* | Retention policy decisions | Data governance | ⏳ PENDING |
| B-22 | Topology design input* | Network topology decisions | Architecture authority | ⏳ PENDING |
| B-23 | Token economics vote* | Tokenomics decisions | Financial governance | ⏳ PENDING |
| B-24 | Mesh parameter veto* | Mesh parameter veto | Technical authority | ⏳ PENDING |
| B-25 | Token architecture veto* | Token architecture veto | Technical authority | ⏳ PENDING |
| B-26 | Key ceremony lead* | Ceremonial leadership | Ceremonial only | ⏳ PENDING |
| B-27 | Identity standard vote* | Identity standard decisions | Technical authority | ⏳ PENDING |
| B-28 | Community council seat* | Council seat | Advisory obligation | ⏳ PENDING |
| B-29 | Grant allocation vote* | Grant allocation decisions | Financial authority | ⏳ PENDING |
| B-30 | Hackathon judge* | Hackathon participation | Time commitment | ⏳ PENDING |

**Equity Path (Separate Decision)**:
| Item | Description | Decision |
|-------|-------------|----------|
| Equity Seat | One designated seat may be offered via equity arrangement | ⏳ **PENDING** — Requires separate legal negotiation and documentation |

---

## 4. TECHNICAL ARCHITECTURE DECISIONS

### FD-TECH-01: D3 HMAC→XOR Mismatch Fix Approach
| Field | Value |
|-------|-------|
| **Status** | ⏳ **PENDING** |
| **Category** | Technical Architecture |
| **Question** | How to fix Executor Node HMAC→XOR mismatch? |
| **Options** | A) Fix Executor to verify HMAC (recommended)<br>B) Change Proof Engine to emit XOR |
| **Recommendation** | **Option A** — Fix Executor to verify HMAC |
| **Impact** | Restores Dual Lock proof path |
| **Dependencies** | D3 Executor Node, Proof Engine |
| **Founder Decision** | ⏳ **PENDING** |

### FD-TECH-02: D4 ERM Stub Resolution
| Field | Value |
|-------|-------|
| **Status** | ⏳ **PENDING** |
| **Category** | Technical Architecture |
| **Question** | How to resolve D4 Censor ERM stub? |
| **Options** | A) Wire real ERM from D1<br>B) Implement Censor-native warrant check |
| **Recommendation** | **Option A** — Wire real ERM from D1 (preserves architecture) |
| **Impact** | Enables Censor functionality |
| **Dependencies** | D1 ERM Server, D4 Censor |
| **Founder Decision** | ⏳ **PENDING** |

### FD-TECH-02: D4 Sectors S0-S6 Implementation
| Field | Value |
|-------|-------|
| **Status** | ⏳ **PENDING** |
| **Category** | Technical Architecture |
| **Question** | Implement D4 sectors S0-S6 or deprecate? |
| **Options** | A) Implement all S0-S6<br>B) Deprecate sector architecture |
| **Recommendation** | **Option A** — Implement (architecture designed for it) |
| **Impact** | Completes D4 architecture |
| **Dependencies** | D4 sector implementations |
| **Founder Decision** | ⏳ **PENDING** |

### FD-TECH-03: Cross-Repo Adapters Priority
| Field | Value |
|-------|-------|
| **Status** | ⏳ **PENDING** |
| **Category** | Technical Architecture |
| **Question** | Priority order for cross-repo adapter implementation? |
| **Options** | A) PEU Adapter first, then FC_FLOW, then Triage<br>B) FC_FLOW Adapter first, then PEU, then Triage<br>C) All in parallel |
| **Recommendation** | **Option A** — PEU Adapter first (foundational), then FC_FLOW, then Triage |
| **Impact** | Enables live mesh integration |
| **Dependencies** | D1 Judge/ERM servers, D4 Censor, D3 Monitus |
| **Founder Decision** | ⏳ **PENDING** |

### FD-TECH-04: Mesh Socket Layer Integration
| Field | Value |
|-------|-------|
| **Status** | ⏳ **PENDING** |
| **Category** | Technical Architecture |
| **Question** | Merge `mesh/socket-layer` branch into main? |
| **Options** | A) Merge after testing<br>B) Keep separate until D1 security gaps fixed |
| **Recommendation** | **Option B** — Keep separate until D1 security gaps fixed |
| **Impact** | Live mesh communication readiness |
| **Dependencies** | D1 security gaps (TEST_MODE, keys, sockets, relay) |
| **Founder Decision** | ⏳ **PENDING** |

---

## 4. FUNDING & RESOURCE DECISIONS

### FD-FUND-01: Funding Priority
| Field | Value |
|-------|-------|
| **Status** | ⏳ **PENDING** |
| **Category** | Funding Strategy |
| **Question** | Primary funding focus? |
| **Options** | A) Grants first (INADEM, CONACYT), then equity<br>B) Equity first, grants secondary<br>C) Corporate pilots first, then grants/equity |
| **Recommendation** | **Option A** — Grants first (non-dilutive), then equity |
| **Impact** | Capital structure, dilution |
| **Dependencies** | Grant applications, investor conversations |
| **Founder Decision** | ⏳ **PENDING** |

### FD-FUND-02: Cash Runway Target
| Field | Value |
|-------|-------|
| **Status** | ⏳ **PENDING** |
| **Category** | Funding Strategy |
| **Question** | Target cash runway? |
| **Options** | A) 12 months ($150K)<br>B) 18 months ($250K)<br>C) 24 months ($500K) |
| **Recommendation** | **Option B** — 18 months ($250K base case) |
| **Impact** | Runway, fundraising urgency |
| **Dependencies** | Fundraising timeline |
| **Founder Decision** | ⏳ **PENDING** |

### FD-FUND-03: Equity Structure
| Field | Value |
|-------|-------|
| **Status** | ⏳ **PENDING** |
| **Category** | Funding Strategy |
| **Question** | Equity structure for investment? |
| **Options** | A) SAFE with $3M cap, MFN, pro-rata<br>B) SAFE with $5M cap, MFN, pro-rata<br>C) Priced equity round |
| **Recommendation** | **Option A** — SAFE $3M cap, MFN, pro-rata |
| **Impact** | Valuation, investor terms |
| **Dependencies** | Investor negotiations |
| **Founder Decision** | ⏳ **PENDING** |

---

## 5. MEXIFLOW INDUSTRIAL DECISIONS

### FD-MEX-01: Industrial Pilot Timeline
| Field | Value |
|-------|-------|
| **Status** | ⏳ **PENDING** |
| **Category** | Product Strategy |
| **Question** | Target timeline for first industrial pilot? |
| **Options** | A) 12 months<br>B) 18 months<br>C) 24 months |
| **Recommendation** | **Option B** — 18 months realistic |
| **Impact** | Resource planning, fundraising timeline |
| **Dependencies** | D1-D5 stabilization, partner LOIs |
| **Founder Decision** | ⏳ **PENDING** |

### FD-MEX-02: PLC/SCADA Protocol Scope
| Field | Value |
|-------|-------|
| **Status** | ⏳ **PENDING** |
| **Category** | Product Strategy |
| **Question** | Which PLC/SCADA protocols for MVP? |
| **Options** | A) Full protocol support (OPC-UA, Modbus, Profinet, EtherNet/IP)<br>B) OPC-UA + Modbus only (MVP)<br>C) Partner-specific only |
| **Recommendation** | **Option B** — OPC-UA + Modbus only (MVP) |
| **Impact** | Development scope, timeline |
| **Dependencies** | Industrial partner requirements |
| **Founder Decision** | ⏳ **PENDING** |

### FD-MEX-03: Safety Certification Scope
| Field | Value |
|-------|-------|
| **Status** | ⏳ **PENDING** |
| **Category** | Product Strategy |
| **Question** | Safety certification scope for pilot? |
| **Options** | A) Full IEC 61508 SIL 2<br>B) ISO 13849 PL d only<br>C) Defer to pilot phase |
| **Recommendation** | **Option B** — ISO 13849 PL d for pilot |
| **Impact** | Certification cost, timeline |
| **Dependencies** | Pilot partner requirements |
| **Founder Decision** | ⏳ **PENDING** |

---

## 5. DECISION TRACKING LOG

| Decision ID | Date Decided | Decision | Rationale |
|-------------|--------------|----------|-----------|
| — | — | — | — |

---

## 6. DECISION SUMMARY

| Category | Total Decisions | Pending | Approved | Deferred | Rejected |
|----------|-----------------|---------|----------|----------|----------|
| Authority Architecture | 8 | 8 | 0 | 0 | 0 |
| Plaza de Operaciones | 7 | 7 | 0 | 0 | 0 |
| Founding 50 Benefits | 30 | 30 | 0 | 0 | 0 |
| Technical Architecture | 4 | 4 | 0 | 0 | 0 |
| Funding & Resources | 3 | 3 | 0 | 0 | 0 |
| MexiFLOW Industrial | 3 | 3 | 0 | 0 | 0 |
| **TOTAL** | **55** | **55** | **0** | **0** | **0** |

---

## 7. NEXT STEPS

1. **Founder Review** — Review all pending decisions in this register
2. **Decision Session** — Schedule decision session with Founder
3. **Record Decisions** — Update this register with decisions and rationale
3. **Communicate Decisions** — Communicate to relevant teams
4. **Proceed to Stage D** — Design and final render with approved decisions

---

**Register Status**: ⏳ **ALL DECISIONS PENDING** — Awaiting Founder Review  
**Next Review**: Upon Founder availability  
**Authority**: Founder — Sole Final Decision-Maker  

---

**Register Generated**: 2026-12-05  
**Authority**: Founder — Sole Final Decision-Maker  
**Classification**: FOUNDER-LEVEL ARCHITECTURE INTELLIGENCE