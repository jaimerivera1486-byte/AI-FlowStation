# W3_FOUNDER_DECISION_UPDATE_REGISTER.md
## Window 3 — Founder Decision Register (Updated)

**Mission**: W4-P1-002-W3-CAH-RECON — Central Arbitrator Hub Reconnaissance & Correction  
**Document ID**: W3-INV-001-FDR-001  
**Classification**: Founder-Authorized Investigation & Decision Register  
**Authority**: Founder — Sole Final Decision-Maker  
**Date**: 2026-12-06  
**Status**: COMPLETE — Decision Register Updated  
**Classification**: FOUNDER EYES ONLY

---

## 1. REGISTER PURPOSE

This register catalogs all decisions requiring Founder authorization, based on the Window 3 investigation and the W4-P1-002-W3-CAH-RECON challenge mission findings.

**Critical Finding**: ULTRA-015 claims all 9 critical fixes are complete and 91 tests passing. Source code verification shows ALL 17 vulnerabilities ULTRA-015 claims are fixed remain present in the source code. **No implementation work has actually been completed.**

All 12 decisions below remain PENDING.

---

## 2. DECISION REGISTER

### FD-W3-01: Confirm LawGic (Room 2) as Sole Green Light Authority

| Field | Value |
|-------|-------|
| **Decision ID** | FD-W3-01 |
| **Decision** | Confirm LawGic (Room 2) as sole Green Light authority; Room 0 (Apex/SOC) is advisory only |
| **Options** | A) LawGic sole authority / B) Room 0 co-authority |
| **Recommendation** | **APPROVE LawGic as sole Green Light authority** |
| **Status** | PENDING |
| **Evidence** | `src/rooms/room2_lawgic/room_core.cpp` — `issue_green_light()` only checks `warrant_id.empty()`; `src/room0/room0.cpp` — no `issue_green_light()` method |
| **Dependency** | None — independent decision |
| **Blocking** | All authority chain decisions depend on this |

---

### FD-W3-02: Confirm 3FA Definition (2FA + TOTP vs 3 Cryptographic Factors)

| Field | Value |
|-------|-------|
| **Decision ID** | FD-W3-02 |
| **Decision** | Confirm whether "3FA" means 3 cryptographic factors or 2FA + TOTP (current implementation) |
| **Options** | A) Implement 3 cryptographic factors / B) Accept 2FA + TOTP (current implementation) |
| **Recommendation** | **Accept 2FA + TOTP** (matches current implementation) |
| **Status** | PENDING |
| **Evidence** | `src/auth/auth_flow.cpp` — `validate_3fa()` checks `totp_passed && undisputed_received && flex_received` (all boolean); `src/rooms/room2_lawgic/room_core.cpp:366` — `bool ok = s.totp_passed && s.undisputed_received && s.flex_received` |
| **Dependency** | FD-W3-01 (LawGic sole authority) |

---

### FD-W3-03: Confirm Operator Revocation Authority

| Field | Value |
|-------|-------|
| **Decision ID** | FD-W3-03 |
| **Decision** | Confirm Operator can revoke Green Light and warrants |
| **Options** | A) Operator revokes Green Light and warrants / B) Operator cannot revoke |
| **Recommendation** | **Operator revokes** (current governance.py `auth_flow.py:100-105`) |
| **Status** | PENDING |
| **Evidence** | `src/auth/auth_flow.py:100-105` — `revoke_green_light()` allows Operator revocation |
| **Dependency** | FD-W3-01 (LawGic sole authority) |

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
| **Options** | A) Implement 3 cryptographic factors / B) Accept 2FA + TOTP (current) |
| **Recommendation** | **Accept 2FA + TOTP** (matches current implementation) |
| **Status** | PENDING |
| **Evidence** | `src/auth/auth_flow.cpp` — `validate_3fa()` returns boolean only; `src/rooms/room2_lawgic/room_core.cpp:366` — `bool ok = s.totp_passed && s.undisputed_received && s.flex_received` |
| **Dependency** | FD-W3-02 (same decision) |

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

---

### FD-W3-09: Approve Provisional Patents (3 Recommended)

| Field | Value |
|-------|-------|
| **Decision ID** | FD-W3-09 |
| **Decision** | File 3 provisional patents (Dual-Witness Enforcement, ScrambleBoot, Halt+Dual-Witness) |
| **Options** | Yes / No / Defer |
| **Recommendation** | **YES** — protects novel capabilities |
| **Status** | PENDING |
| **Impact** | Cost: $600-900 total; Timeline: within 12 months |
| **Dependency** | None |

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

## 4. DECISION PRIORITY MATRIX

| Priority | Decision IDs | Rationale |
|----------|--------------|-----------|
| **P0 — IMMEDIATE** | FD-W3-01, FD-W3-02, FD-W3-03, FD-W3-04, FD-W3-05 | Authority model must be defined before any implementation |
| **P1 — WEEK 1** | FD-W3-09, FD-W3-10, FD-W3-11, FD-W3-12 | Legal/IP protection and commercial model |
| **P2 — WEEK 2** | FD-W3-07, FD-W3-08 | Security validation before production |

---

## 5. DECISION DEPENDENCY GRAPH

```
FD-W3-01 (LawGic sole authority)
    │
    ├──► FD-W3-04 (Room 0 = Apex/SOC only)
    │
    └──► FD-W3-05 (CAH cannot issue GL)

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

## 6. REASONS FOR NON-DECISION

| Decision ID | Reason for Non-Decision | Required Evidence |
|-------------|------------------------|-------------------|
| FD-W3-01 | No decision maker has reviewed the authority boundary evidence | Source code review of `room2_lawgic/room_core.cpp` and `room0/room0.cpp` |
| FD-W3-02 | No decision maker has reviewed the 3FA implementation | Source code review of `auth_flow.cpp` and `room_core.cpp` |
| FD-W3-03 | No decision maker has reviewed Operator revocation authority | Source code review of `auth_flow.py` |
| FD-W3-04 | No decision maker has reviewed Room 0 authority scope | Source code review of `room0.cpp` |
| FD-W3-05 | No decision maker has reviewed CAH authority boundary | Architecture decision document `W4_P1_002_CAH_AUTHORITY_BOUNDARY.md` |
| FD-W3-06 | No decision maker has reviewed 3FA terminology | Source code review of `auth_flow.cpp` and `room_core.cpp` |
| FD-W3-07 | No decision maker has reviewed security audit requirements | Security audit cost estimate |
| FD-W3-08 | No decision maker has reviewed code audit requirements | Code audit cost estimate |
| FD-W3-09 | No decision maker has reviewed IP protection | Patent cost estimate |
| FD-W3-10 | No decision maker has reviewed license options | License comparison analysis |
| FD-W3-11 | No decision maker has reviewed pricing model | Pricing model analysis |
| FD-W3-12 | No decision maker has reviewed Community edition | Dual-licensing strategy analysis |

---

## 7. DECISION REQUEST FORMAT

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

## 8. CONFIRMED FACTS REQUIRING NO DECISION

| Fact | Evidence | Source |
|------|----------|--------|
| 17 CRITICAL vulnerabilities exist in D1 | Source code verification | `Sovereign_PEU @ 6957962` |
| ULTRA-015 claims are NOT supported by source | Source code verification | `daemon.cpp:57`, `erm_bridge.cpp:157`, `judge_server.py:23,47,150`, etc. |
| 5/6 rooms not linked in daemon | Source code verification | `src/daemon/sovereign_daemon.cpp` |
| All 5 D5 adapters are STUBs | Source code verification | `dashboard/flow_server.py` |
| D4 ERM stub returns false | Source code verification | `erm_stub.hpp:11-12` |
| D3 ExecutorNode uses XOR | Source code verification | `executor_node.cpp:81` |
| Python Judge TEST_MODE bypass | Source code verification | `judge_server.py:26,150` |
| Python Judge hardcoded key | Source code verification | `judge_server.py:23` |
| Python sockets 0666 | Source code verification | `judge_server.py:47`, `erm_server.py:51` |

---

**Document Complete**: W3_FOUNDER_DECISION_UPDATE_REGISTER.md  
**Classification**: FOUNDER EYES ONLY  
**Status**: COMPLETE — Decision Register  
**Authority**: Founder — Sole Final Decision-Maker