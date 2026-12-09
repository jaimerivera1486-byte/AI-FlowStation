# W4_P1_002_W3_CAH_FOUNDER_DECISION_REGISTER.md
## Central Arbitrator Hub — Founder Decision Register

**Mission**: W4-P1-002-W3-CAH-RECON — Central Arbitrator Hub Reconnaissance & Correction  
**Document ID**: W4-P1-002-W3-CAH-FD-001  
**Classification**: Founder-Authorized Read-Only Reconnaissance  
**Authority**: Founder — Sole Final Architectural Decision-Maker  
**Date**: 2026-12-06  
**Status**: COMPLETE — Gate A Decision Register  
**Classification**: FOUNDER EYES ONLY

---

## 1. REGISTER PURPOSE

This register catalogs all decisions requiring explicit Founder authorization before CAH implementation can proceed. Each decision includes the decision ID, description, options, recommendation, status, and impact.

**Total Decisions Requiring Founder Approval: 12**

---

## 2. ARCHITECTURAL DECISIONS

### FD-W3-01: Confirm LawGic as Sole Green Light Authority

| Field | Value |
|-------|-------|
| **Decision ID** | FD-W3-01 |
| **Decision** | Confirm LawGic (Room 2) as sole Green Light authority |
| **Options** | A) LawGic sole authority / B) Room 0 co-authority |
| **Recommendation** | LawGic sole authority (current D1 implementation) |
| **Status** | PENDING |
| **Impact** | Confirms Room 0 as Apex/SOC only; no Room 0 Green Light issuance |
| **Dependencies** | None |

---

### FD-W3-02: Confirm 3FA Definition

| Field | Value |
|-------|-------|
| **Decision ID** | FD-W3-02 |
| **Decision** | Confirm whether "3FA" means 3 cryptographic factors or 2FA + TOTP |
| **Options** | A) Implement 3 cryptographic factors / B) Accept 2FA + TOTP (current) |
| **Recommendation** | Accept 2FA + TOTP (matches current implementation) |
| **Status** | PENDING |
| **Impact** | Determines whether TOTP needs cryptographic validation |
| **Dependencies** | BLOCKER-005 |

---

### FD-W3-03: Confirm Operator Revocation Authority

| Field | Value |
|-------|-------|
| **Decision ID** | FD-W3-03 |
| **Decision** | Confirm Operator can revoke Green Light and warrants |
| **Options** | A) Operator revokes / B) Operator cannot revoke |
| **Recommendation** | Operator revokes (current governance.py) |
| **Status** | PENDING |
| **Impact** | Defines Operator override capability |
| **Dependencies** | None |

---

### FD-W3-04: Confirm Room 0 Authority Scope

| Field | Value |
|-------|-------|
| **Decision ID** | FD-W3-04 |
| **Decision** | Confirm Room 0 = Apex/SOC only (not co-Judge) |
| **Options** | A) Room 0 = Apex/SOC only / B) Room 0 = co-Judge |
| **Recommendation** | Room 0 = Apex/SOC only (current D1) |
| **Status** | PENDING |
| **Impact** | Prevents Room 0 from issuing Green Lights |
| **Dependencies** | FD-W3-01 |

---

### FD-W3-05: Confirm CAH Cannot Issue Green Light

| Field | Value |
|-------|-------|
| **Decision ID** | FD-W3-05 |
| **Decision** | Confirm CAH cannot issue Green Light |
| **Options** | A) CAH cannot issue GL / B) CAH can issue GL |
| **Recommendation** | CAH cannot issue GL |
| **Status** | PENDING |
| **Impact** | CAH remains coordination-only, not authorization |
| **Dependencies** | FD-W3-01 |

---

### FD-W3-06: Confirm "3FA" Terminology

| Field | Value |
|-------|-------|
| **Decision ID** | FD-W3-05 |
| **Decision** | Confirm whether "3FA" means 3 cryptographic factors or 2FA + TOTP |
| **Options** | A) Implement 3 cryptographic factors / B) Accept 2FA + TOTP (current) |
| **Recommendation** | Accept 2FA + TOTP (matches current implementation) |
| **Status** | PENDING |
| **Impact** | Determines whether TOTP needs cryptographic validation |
| **Dependencies** | BLOCKER-005 |

---

## 3. SECURITY DECISIONS

### FD-W3-07: Approve Independent Penetration Test

| Field | Value |
|-------|-------|
| **Decision ID** | FD-W3-07 |
| **Decision** | Authorize independent penetration test before production |
| **Options** | Yes / No / Defer |
| **Recommendation** | YES — before any production deployment |
| **Status** | PENDING |
| **Impact** | Cost: $15,000-30,000; Timeline: 2-4 weeks |
| **Dependencies** | POC-01 implementation complete |

---

### FD-W3-08: Approve Code Security Audit

| Field | Value |
|-------|-------|
| **Decision ID** | FD-W3-08 |
| **Decision** | Authorize code security audit before production |
| **Options** | Yes / No / Defer |
| **Recommendation** | YES — before production release |
| **Status** | PENDING |
| **Impact** | Cost: $20,000-50,000; Timeline: 4-6 weeks |
| **Dependencies** | POC-01 implementation complete |

---

### FD-W3-09: Approve Provisional Patents (3 Recommended)

| Field | Value |
|-------|-------|
| **Decision ID** | FD-W3-09 |
| **Decision** | File 3 provisional patents (Dual-Witness Enforcement, ScrambleBoot, Halt+Dual-Witness) |
| **Options** | Yes / No / Defer |
| **Recommendation** | YES — protects novel capabilities |
| **Status** | PENDING |
| **Impact** | Cost: ~$600-900 total; Timeline: within 12 months |
| **Dependencies** | None |

---

### FD-W3-10: Choose License (MIT vs Apache 2.0)

| Field | Value |
|-------|-------|
| **Decision ID** | FD-W3-10 |
| **Decision** | Choose license for core engine |
| **Options** | MIT / Apache 2.0 |
| **Recommendation** | MIT — simplest, most permissive |
| **Status** | PENDING |
| **Impact** | Affects dual-licensing strategy for paid tiers |
| **Dependencies** | None |

---

### FD-W3-11: Approve Pricing ($99/$499 per deployment)

| Field | Value |
|-------|-------|
| **Decision ID** | FD-W3-11 |
| **Decision** | Approve pricing model for Professional/Enterprise editions |
| **Options** | Yes / No / Modify |
| **Recommendation** | YES — starting point |
| **Status** | PENDING |
| **Impact** | Determines revenue model; $99 Professional / $499 Enterprise |
| **Dependencies** | FD-W3-10 |

---

### FD-W3-12: Approve Community Edition (Free)

| Field | Value |
|-------|-------|
| **Decision ID** | FD-W3-12 |
| **Decision** | Approve free Community edition with full enforcement |
| **Options** | Yes / No / Defer |
| **Recommendation** | YES — core security must be free |
| **Status** | PENDING |
| **Impact** | Enables adoption; paid editions add support + scale |
| **Dependencies** | FD-W3-10 |

---

## 3. DECISION STATUS SUMMARY

| Status | Count | IDs |
|--------|-------|-----|
| PENDING | 12 | FD-W3-01 through FD-W3-12 |
| APPROVED | 0 | — |
| DEFERRED | 0 | — |
| REJECTED | 0 | — |

---

## 4. DECISION DEPENDENCY GRAPH

```
FD-W3-01 (LawGic sole authority)
    │
    ├──► FD-W3-04 (Room 0 = Apex/SOC only)
    │
    └──► FD-W3-05 (CAH cannot issue GL)

FD-W3-02 (3FA definition)
    │
    └──► BLOCKER-005 (LawGic 3FA crypto)

FD-W3-03 (Operator revocation)
    │
    └──► FD-W3-05 (CAH cannot issue GL)

FD-W3-10 (License choice)
    │
    └──► FD-W3-11 (Pricing approval)

FD-W3-11 (Pricing approval)
    │
    └──► FD-W3-12 (Community edition)
```

---

## 3. DECISION IMPACT MATRIX

| Decision | Blocks | Enables | Cost | Timeline |
|----------|----------|---------|------|----------|
| FD-W3-01 | FD-W3-04, FD-W3-05 | CAH authority model | None | Immediate |
| FD-W3-02 | BLOCKER-005 | LawGic 3FA implementation | None | Immediate |
| FD-W3-03 | FD-W3-05 | Operator override capability | None | Immediate |
| FD-W3-04 | FD-W3-01 | Room 0 authority boundary | None | Immediate |
| FD-W3-05 | FD-W3-01, FD-W3-03 | CAH role definition | None | Immediate |
| FD-W3-07 | POC-01 validation | Production readiness | $15,000-30,000 | 2-4 weeks |
| FD-W3-08 | POC-01 validation | Production readiness | $20,000-50,000 | 4-6 weeks |
| FD-W3-09 | IP protection | IP security | $600-900 | 12 months |
| FD-W3-10 | FD-W3-11 | Licensing model | None | Immediate |
| FD-W3-11 | FD-W3-12 | Revenue model | None | Immediate |
| FD-W3-12 | FD-W3-11 | Community adoption | None | Immediate |

---

## 4. DECISION REQUEST FORMAT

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

**Document Complete**: W4_P1_002_W3_CAH_FOUNDER_DECISION_REGISTER.md  
**Classification**: FOUNDER EYES ONLY  
**Status**: COMPLETE — Gate A Decision Register  
**Authority**: Founder — Sole Final Decision-Maker