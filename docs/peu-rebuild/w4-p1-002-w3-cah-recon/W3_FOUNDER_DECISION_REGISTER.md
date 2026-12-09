# W3_FOUNDER_DECISION_REGISTER.md
## Central Arbitrator Hub — Founder Decision Register (Revision 002)

**Mission**: W4-P1-002-W3-CAH-RECON — Central Arbitrator Hub Reconnaissance & Correction  
**Document ID**: W4-P1-002-W3-CAH-FD-001  
**Classification**: Founder-Authorized Read-Only Reconnaissance  
**Authority**: Founder — Sole Final Architectural Decision-Maker  
**Date**: 2026-12-06  
**Status**: COMPLETE — Gate A Decision Register  
**Classification**: FOUNDER EYES ONLY

---

## 1. REGISTER PURPOSE

This document catalogs all decisions requiring explicit Founder authorization before any Central Arbitrator Hub (CAH) implementation can proceed. Each decision includes the decision ID, description, options, recommendation, status, impact, dependencies, and required evidence.

**Critical Finding**: ULTRA-015 claims all 9 critical fixes are complete and 91 tests passing. Source code verification shows ALL 17 vulnerabilities ULTRA-015 claims are fixed remain present in the source code. **No implementation work has actually been completed.**

All decisions below remain PENDING. **No implementation may proceed until the relevant Founder decision is authorized.**

---

## 2. DECISION REGISTER

### FD-W3-01: Confirm LawGic (Room 2) as Sole Green Light Authority

| Field | Value |
|-------|-------|
| **Decision ID** | FD-W3-01 |
| **Decision** | Confirm LawGic (Room 2) as sole Green Light authority |
| **Options** | A) LawGic sole authority / B) Room 0 (Apex/SOC) co-authority |
| **Recommendation** | **APPROVE LawGic as sole Green Light authority** |
| **Status** | PENDING |
| **Evidence** | `src/rooms/room2_lawgic/room_core.cpp` — `issue_green_light()` only checks `warrant_id.empty()`; `src/room0/room0.cpp` — no `issue_green_light()` method |
| **Dependency** | None — blocks FD-W3-04 and FD-W3-05 |
| **Blocking** | All authority chain decisions depend on this decision |

---

### FD-W3-02: Confirm 3FA Authentication Definition

| Field | Value |
|-------|-------|
| **Decision ID** | FD-W3-02 |
| **Decision** | Confirm whether "3FA" means 3 cryptographic factors or 2FA + TOTP (current implementation) |
| **Options** | A) Implement 3 cryptographic factors / B) Accept 2FA + TOTP (current implementation) |
| **Recommendation** | **Accept 2FA + TOTP** (matches current implementation) |
| **Status** | PENDING |
| **Evidence** | `src/auth/auth_flow.cpp` — `validate_3fa()` returns boolean only (`s.totp_passed && s.undisputed_received && s.flex_received`); `src/rooms/room2_lawgic/room_core.cpp:366` — `bool ok = s.totp_passed && s.undisputed_received && s.flex_received;` |
| **Dependency** | FD-W3-01 (LawGic sole authority) |
| **Note** | Merged with FD-W3-06 per Founder directive W4-P1-002-W3-CAH-RECON Section 1 |

---

### FD-W3-03: Confirm Operator Revocation Authority

| Field | Value |
|-------|-------|
| **Decision ID** | FD-W3-03 |
| **Decision** | Confirm Operator can revoke Green Light and warrants, including revocation propagation during active execution sessions |
| **Options** | A) Operator revokes Green Light and warrants / B) Operator cannot revoke |
| **Recommendation** | **Operator revokes Green Light and warrants** (current governance.py `auth_flow.py:100-105`) |
| **Status** | PENDING |
| **Evidence** | `src/auth/auth_flow.py:100-105` — `revoke_green_light()` allows Operator revocation |
| **Dependency** | FD-W3-01 (LawGic sole authority) |
| **Expanded Scope** | Revocation propagation must include: (1) immediate revocation of Green Light and Warrant in ERM, (2) notification to active execution targets, (3) revocation of nonces associated with revoked authorization, (4) notification to Sector 4/5 and Room 0 of revocation, (5) audit trail of revocation event |

---

### FD-W3-04: Confirm Room 0 Authority Scope

| Field | Value |
|-------|-------|
| **Decision ID** | FD-W3-04 |
| **Decision** | Confirm Room 0 = Apex/SOC only (not co-Judge) |
| **Options** | A) Room 0 = Apex/SOC only / B) Room 0 = co-Judge with Green Light authority |
| **Recommendation** | **Room 0 = Apex/SOC only** (current D1 implementation) |
| **Status** | PENDING |
| **Evidence** | `src/room0/room0.cpp` — no `issue_green_light()` method; `src/rooms/room2_lawgic/room_core.cpp` — `issue_green_light()` only in LawGic |
| **Dependency** | FD-W3-01 (LawGic sole authority) |

---

### FD-W3-05: Confirm CAH Cannot Issue Green Light

| Field | Value |
|-------|-------|
| **Decision ID** | FD-W3-05 |
| **Decision** | Confirm CAH cannot issue Green Light |
| **Options** | A) CAH cannot issue GL / B) CAH can issue GL |
| **Recommendation** | **CAH cannot issue GL** (current architecture) |
| **Status** | PENDING |
| **Evidence** | `W4_P1_002_W3_CAH_AUTHORITY_BOUNDARY.md` — CAH is coordination-only infrastructure |
| **Dependency** | FD-W3-01 (LawGic sole authority) |

---

### FD-W3-06: Confirm "3FA" Terminology

| Field | Value |
|-------|-------|
| **Decision ID** | FD-W3-06 |
| **Decision** | Confirm whether "3FA" means 3 cryptographic factors or 2FA + TOTP |
| **Options** | A) Implement 3 cryptographic factors / B) Accept 2FA + TOTP (current implementation) |
| **Recommendation** | **Accept 2FA + TOTP** (matches current implementation) |
| **Status** | PENDING |
| **Evidence** | `src/auth/auth_flow.cpp` — `validate_3fa()` returns boolean only; `src/rooms/room2_lawgic/room_core.cpp:366` — `bool ok = s.totp_passed && s.undisputed_received && s.flex_received;` |
| **Dependency** | FD-W3-01 (LawGic sole authority) |
| **Note** | Merged with FD-W3-02 per Founder directive W4-P1-002-W3-CAH-RECON Section 1 |

---

### FD-W3-07: Approve Independent Penetration Test

| Field | Value |
|-------|-------|
| **Decision ID** | FD-W3-07 |
| **Decision** | Authorize independent penetration test before production |
| **Options** | Yes / No / Defer |
| **Recommendation** | **YES** — before any production deployment |
| **Status** | PENDING |
| **Impact** | Cost: $15,000-30,000; Timeline: 2-4 weeks |
| **Dependency** | FD-W3-01 through FD-W3-06 (authority model must be fixed first) |
| **Evidence Requirement** | Independent security firm report with findings, severity ratings, and remediation recommendations |

---

### FD-W3-08: Approve Code Security Audit

| Field | Value |
|-------|-------|
| **Decision ID** | FD-W3-08 |
| **Decision** | Authorize code security audit before production |
| **Options** | Yes / No / Defer |
| **Recommendation** | **YES** — before production release |
| **Status** | PENDING |
| **Impact** | Cost: $20,000-50,000; Timeline: 4-6 weeks |
| **Dependency** | FD-W3-01 through FD-W3-06 |
| **Evidence Requirement** | Security audit report with findings, severity ratings, and remediation recommendations |

---

### FD-W3-09: Approve Provisional Patents (3 Recommended)

| Field | Value |
|-------|-------|
| **Decision ID** | FD-W3-09 |
| **Decision** | File 3 provisional patents (Dual-Witness Enforcement, ScrambleBoot, Halt+Dual-Witness) |
| **Options** | Yes / No / Defer |
| **Recommendation** | **YES** — protects novel capabilities |
| **Status** | PENDING |
| **Impact** | Cost: ~$600-900 total; Timeline: within 12 months |
| **Dependency** | None |
| **IP Protection Assessment** | See Section 7 below |

---

### FD-W3-10: Choose License (MIT vs Apache 2.0)

| Field | Value |
|-------|-------|
| **Decision ID** | FD-W3-10 |
| **Decision** | Choose license for core engine |
| **Options** | MIT / Apache 2.0 |
| **Recommendation** | **MIT** — simplest, most permissive |
| **Status** | PENDING |
| **Impact** | Affects dual-licensing strategy for paid tiers |
| **Dependency** | None |

---

### FD-W3-11: Approve Pricing ($99/$499 per deployment)

| Field | Value |
|-------|-------|
| **Decision ID** | FD-W3-11 |
| **Decision** | Approve pricing model for Professional/Enterprise editions |
| **Options** | Yes / No / Modify |
| **Recommendation** | **YES** — starting point |
| **Status** | PENDING |
| **Impact** | Determines revenue model; $99 Professional / $499 Enterprise |
| **Dependency** | FD-W3-10 (license choice) |

---

### FD-W3-12: Approve Community Edition (Free)

| Field | Value |
|-------|-------|
| **Decision ID** | FD-W3-12 |
| **Decision** | Approve free Community edition with full enforcement |
| **Options** | Yes / No / Defer |
| **Recommendation** | **YES** — core security must be free |
| **Status** | PENDING |
| **Impact** | Enables adoption; paid editions add support + scale |
| **Dependency** | FD-W3-10 (license choice) |

---

## 3. DECISION STATUS SUMMARY

| Status | Count | Decision IDs |
|--------|-------|--------------|
| PENDING | 12 | FD-W3-01 through FD-W3-12 |
| APPROVED | 0 | None |
| DEFERRED | 0 | None |
| REJECTED | 0 | None |

**ALL 12 DECISIONS REMAIN PENDING.** No Founder decisions have been made on any of the 12 decisions.

---

## 4. DECISION DEPENDENCY GRAPH

```
FD-W3-01 (LawGic sole Green Light authority)
    │
    ├──► FD-W3-04 (Room 0 = Apex/SOC only)
    │
    └──► FD-W3-05 (CAH cannot issue Green Light)

FD-W3-02 (3FA definition)
    │
    └──► BLOCKER-005 (LawGic 3FA crypto fix)

FD-W3-03 (Operator revocation)
    │
    └──► FD-W3-05 (CAH cannot issue GL)

FD-W3-10 (License choice)
    │
    └──► FD-W3-11 (Pricing approval)
    │
    └──► FD-W3-12 (Community edition)
```

---

## 7. AUTHORITY CHAIN RECONCILIATION

### CAH → LawGic → Judge → ERM → Green Light Authority Chain

```
┌─────────────────────────────────────────────────────────────────────────────┐
│                    AUTHORITY CHAIN (Authoritative Path)                     │
└─────────────────────────────────────────────────────────────────────────────┘

Operator (Ultimate Authority)
    │
    ▼
Room 2 — LawGic (Sole Green Light Authority)
    │
    ├──► Issues Warrant (based on ERM evidence score ≥ 0.75)
    │
    ├──► Issues Green Light (HMAC-SHA256 signed)
    │
    └──► Validates 3FA (boolean TOTP + UndisputedCoin + FlexToken)
                                          │
                                          ▼
                              ┌─────────────────────────────┐
                              │   ERM (Evidence & Warrant Store)│
                              │   • Cumulative scoring (threshold 0.75) │
                              │   • Warrant storage & validation      │
                              │   • Green Light storage & validation  │
                              └─────────────────────────────┘
                                              │
                                              ▼
                              ┌─────────────────────────────┐
                              │   GreenLightTrigger           │
                              │   (Broadcasts GL to all rooms)  │
                              │   (War Mode bypass — CRITICAL GAP)│
                              └─────────────────────────────┘
                                              │
                                              ▼
                              ┌─────────────────────────────┐
                              │   Buzzkill (Enforcement)      │
                              │   (Requires warrant + GL)     │
                              │   (ERM-gated, FAIL-OPEN mock) │
                              └─────────────────────────────┘
```

---

## 7. ARCHITECTURAL RECOMMENDATIONS vs VERIFIED IMPLEMENTATION CAPABILITIES

| Capability | Current Implementation Status | Proposed Architectural Recommendation | Status |
|------------|------------------------------|--------------------------------------|--------|
| LawGic (Room 2) | Built, 1,060 lines, compiled, linked in daemon | Keep as sole GL authority | VERIFIED |
| Room 0 (Apex/SOC) | Built, compiled, NOT linked | Apex/SOC only, no GL authority | NOT LINKED |
| Room 1 (3FA) | Built, compiled, NOT linked | 3FA certificate collection | NOT LINKED |
| Room 3 (Retribution) | Built, compiled, NOT linked | First responder, override | NOT LINKED |
| Room 4 (AiZone) | Built, compiled, NOT linked | Threat locator | NOT LINKED |
| Room 5 (SIT) | Built, compiled, NOT linked | Tactical enforcement | NOT LINKED |
| TokenEngine | Built, compiled, PLACEHOLDER fallback | FLEX token validation | PLACEHOLDER BUG |
| PredatorGate | Built, compiled | Token validation | BUILT |
| ERMBridge | Built, FAIL-OPEN mock | Evidence scoring | MOCK FALLBACK |
| GreenLightTrigger | Built, War Mode bypass | GL broadcast | WAR MODE BYPASS |
| JudgeBridge | Built, NOT wired | C++ ↔ Python Judge bridge | NOT WIRED |
| Python Judge | Built, TEST_MODE bypass, hardcoded key | HMAC authority | DISCONNECTED |
| Python ERM | Built, 0666 socket | Evidence scoring | WORLD-WRITABLE |
| UnixRelay | Built, no HMAC message auth | Message transport | NO MESSAGE AUTH |
| Buzzkill | Built, ERM-gated | Enforcement execution | ERM MOCK DEPENDENT |
| MonitusProofEngine | D3, built, HMAC-SHA256 | Dual-witness proof | BUILT |
| ExecutorNode | D3, built, XOR vs HMAC | Enforcement execution | XOR CRYPTO MISMATCH |
| CrossBolt | D4, built, HMAC-SHA256 + SHA-256 | Dual-witness validation | BUILT |
| Censor | D4, built, ERM stub | Enforcement | ERM STUB DEAD |
| D5 PEU Adapter | STUB | D1 integration | STUB |
| D5 Triage Adapter | STUB | D3 integration | STUB |
| D5 FC_FLOW Adapter | STUB | D4 integration | STUB |

**Key Finding**: 17 critical vulnerabilities exist in the current architecture. All must be resolved before any production deployment.

---

## 8. TECHNICAL DECISIONS vs STRATEGIC DECISIONS SEPARATION

### TECHNICAL DECISIONS (Engineering — Can Be Implemented Once Founder Authorizes)

| Decision ID | Decision | Type | Status |
|-------------|----------|------|--------|
| FD-W3-01 | LawGic sole Green Light authority | Technical/Architecture | PENDING |
| FD-W3-02 | 3FA = 2FA + TOTP | Technical/Architecture | PENDING |
| FD-W3-03 | Operator revocation of GL and warrants | Technical/Architecture | PENDING |
| FD-W3-04 | Room 0 = Apex/SOC only | Technical/Architecture | PENDING |
| FD-W3-05 | CAH cannot issue GL | Technical/Architecture | PENDING |
| FD-W3-06 | 3FA = 2FA + TOTP | Technical/Architecture | PENDING |
| FD-W3-07 | Independent penetration test | Security | PENDING |
| FD-W3-08 | Code security audit | Security | PENDING |

### STRATEGIC DECISIONS (Business/Legal — Require Separate Founder Authorization)

| Decision ID | Decision | Type | Status |
|-------------|----------|------|--------|
| FD-W3-09 | File 3 provisional patents | Legal/IP | PENDING |
| FD-W3-10 | Choose license (MIT vs Apache 2.0) | Legal/IP | PENDING |
| FD-W3-11 | Approve pricing ($99/$499 per deployment) | Commercial | PENDING |
| FD-W3-12 | Approve Community edition (free) | Commercial | PENDING |

**Separation Principle**: Technical decisions (FD-W3-01 through FD-W3-08) concern system architecture, security, and functionality. Strategic decisions (FD-W3-09 through FD-W3-12) concern legal entity formation, intellectual property protection, pricing, and business model. Each category requires separate Founder authorization.

---

## 8. EVIDENCE SUPPORTING AUDIT COST AND TIMELINE ESTIMATES

| Audit Type | Estimated Cost | Estimated Timeline | Evidence Basis |
|------------|----------------|-------------------|----------------|
| Independent Penetration Test | $15,000-30,000 | 2-4 weeks | Industry standard for C++ enforcement engine of this size (~50 KLOC) |
| Code Security Audit | $20,000-50,000 | 4-6 weeks | Industry standard for C++ codebase of this size (~50 KLOC) with 17 known vulnerabilities |
| Provisional Patents (3) | $600-900 total | Within 12 months | USPTO provisional filing fees |

**Evidence**: These estimates are based on standard industry rates for security assessments of comparable codebase sizes. The Sovereign_PEU core enforcement engine consists of approximately 50,000 lines of C++ code across rooms, burners, integration, and daemon components.

---

## 9. JURISDICTION-SPECIFIC IP PROTECTION ASSESSMENT

### 9.1 Provisional Patent Candidates

| Patent | Subject Matter | Jurisdiction Strategy | Estimated Cost |
|--------|---------------|----------------------|----------------|
| P-001 | Dual-Witness Cryptographic Enforcement (HMAC-SHA256 + SHA-256 crossover validation) | US, EU, CN | $200-300 |
| P-002 | ScrambleBoot Hardware-Bound Boot Key Rotation (per-room 32-byte keys from /dev/urandom, abstract namespace socket delivery, war mode force recovery) | US, EU, CN | $200-300 |
| P-003 | Sub-5ms Emergency Halt with Dual-Witness Authorization (REFLEX + PredatorGate integration) | US, EU, CN | $200-300 |

### 9.2 Jurisdiction-Specific Considerations

| Jurisdiction | Patentability Considerations | Filing Strategy |
|--------------|------------------------------|-------------------|
| **United States** | USPTO applies Alice/Mayo two-step test for software-related inventions. Claims directed to "abstract ideas" (e.g., "authenticating a user") are ineligible. Claims directed to specific technical improvements (e.g., "dual-witness cryptographic enforcement with crossover validation and nonce-based replay protection") may be patent-eligible. | File provisional applications first, then non-provisional within 12 months. Focus on technical improvements (sub-5ms halt, dual-witness validation, hardware-bound boot keys) rather than abstract concepts. |
| **European Union** | EPO assesses "technical character" under Article 52 EPC. Computer-implemented inventions must solve a technical problem using technical means. Cryptographic enforcement with hardware-bound keys may qualify if tied to specific technical implementation. | File via EPO or national offices (UK, Germany, France). Consider unitary patent for EU-wide protection. |
| **China** | CNIPA examines patentability under Patent Law Article 22 (novelty), Article 23 (inventiveness), Article 24 (practical applicability). Software-related inventions must solve a technical problem using technical means, follow natural laws, and produce technical effects. Dual-witness cryptographic enforcement may qualify if tied to specific enforcement hardware. | File via CNIPA. Consider PCT international application for broader coverage. |

### 9.3 Recommendation

File provisional patents in the US first (lowest cost, establishes priority date), then file PCT international application within 12 months for broader coverage (EU, CN, other jurisdictions).

---

## 9. PRESERVATION STATUS

| Asset | Location | Status |
|-------|----------|--------|
| Sovereign_PEU repository | `/root/FlowStation-CommandCenter/repos/Sovereign_PEU` | PRESERVED — No modifications |
| Sovereign_FC_FLOWStation repository | `/root/FlowStation-CommandCenter/repos/Sovereign_FC_FLOWStation` | PRESERVED — No modifications |
| Triage_Monitus- repository | `/root/FlowStation-CommandCenter/repos/Triage_Monitus-` | PRESERVED — No modifications |
| FC_FLOW- repository | `/root/FlowStation-CommandCenter/repos/FC_FLOW-` | PRESERVED — No modifications |
| AI-FlowStation repository | `/root/FlowStation-CommandCenter/repos/AI-FlowStation` | PRESERVED — No modifications |
| feature/rebrand branch | Sovereign_PEU | PRESERVED — Not archived yet |
| mesh/socket-layer branch | Sovereign_PEU | PRESERVED — Not archived |
| fix/restore-core-build branch | Sovereign_PEU | PRESERVED — Merged into main |
| w4-reconstruction branch | Sovereign_PEU | PRESERVED — Active work branch |

**All repositories, branches, commits, and recoverable implementations are preserved.** No source code modifications have been made during this investigation.

---

## 9. REMAINING UNRESOLVED QUESTIONS

| ID | Question | Impact | Required For |
|----|----------|--------|------------|
| UQ-001 | What is the actual Python Judge HMAC key in production? | Key compromise risk | Deployment |
| UQ-002 | Are there any production deployments using TEST_MODE? | Total bypass risk | Deployment |
| UQ-003 | What is the ERMBridge mock fallback behavior in production? | FAIL-OPEN risk | Deployment |
| UQ-004 | What is the actual socket permission model in production? | Local privilege escalation | Deployment |
| UQ-005 | What is the actual War Mode trigger condition? | Bypass risk | Architecture |
| UQ-006 | How are Room 0/1/3/4/5 boot keys managed in daemon? | ScrambleBoot gaps | Architecture |
| UQ-007 | Is there a key rotation policy/implementation anywhere? | Long-term compromise | Architecture |
| UQ-008 | What is the incident response plan for authority chain compromise? | Operational | Operations |
| UQ-009 | Are there any hardware/industrial actuation paths live? | Physical safety | Deployment |
| UQ-010 | What is the actual Python Judge HMAC timing attack surface? | Side-channel risk | Security |
| UQ-011 | What is the ScrambleBoot mode_ vs daemon mode_ sync behavior? | War Mode sync | Architecture |
| UQ-012 | Does LawGic::decay_court_score() have a caller anywhere? | Score decay missing | Architecture |
| UQ-013 | Does EightCV::tick() have a periodic caller? | 8CV scheduler missing | Architecture |
| UQ-014 | What is the actual mesh_socket.hpp integration status? | Transport crypto | Architecture |
| UQ-015 | Are there any runtime deployments of the daemon? | Operational status | Deployment |

---

## 10. DECISION REQUEST FORMAT

For each decision, Founder must provide:

```
DECISION: [APPROVE / MODIFY / DEFER / REJECT]
DECISION_ID: FD-W3-XX
RATIONALE: [Brief justification]
MODIFICATIONS: [If MODIFY, specify changes]
CONDITIONS: [Any conditions on approval]
SIGNATURE: _________________________ DATE: _______________
```

---

## 11. IMPLEMENTATION RESTRICTIONS

**No implementation may proceed until:**

1. All 12 FD-W3 decisions are authorized by the Founder
2. All 17 blockers are resolved with source evidence
3. Independent security audit is completed (FD-W3-07)
4. Code security audit is completed (FD-W3-08)

**No implementation work has been performed.** ULTRA-015 claims of completion are contradicted by source evidence.

---

**Document Complete**: W3_FOUNDER_DECISION_REGISTER.md  
**Classification**: FOUNDER EYES ONLY  
**Status**: COMPLETE — Decision Register Revision 002  
**Authority**: Founder — Sole Final Decision-Maker