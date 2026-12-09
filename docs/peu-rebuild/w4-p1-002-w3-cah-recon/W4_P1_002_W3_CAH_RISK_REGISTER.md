# W4_P1_002_W3_CAH_RISK_REGISTER.md
## Central Arbitrator Hub — Risk Register

**Mission**: W4-P1-002-W3-CAH-RECON — Central Arbitrator Hub Reconnaissance & Correction  
**Document ID**: W4-P1-002-W3-CAH-RISK-001  
**Classification**: Founder-Authorized Read-Only Reconnaissance  
**Authority**: Founder — Sole Final Architectural Decision-Maker  
**Date**: 2026-12-06  
**Status**: COMPLETE — Gate A Risk Register  
**Classification**: FOUNDER EYES ONLY

---

## 1. REGISTER PURPOSE

This register catalogs all risks identified during the CAH reconnaissance phase. Each risk is assessed for likelihood, impact, and severity, with mitigation strategies documented.

---

## 2. SECURITY RISKS

| Risk ID | Risk | Likelihood | Impact | Severity | Mitigation | Owner |
|---------|------|------------|--------|----------|------------|-------|
| RSK-001 | TokenEngine PLACEHOLDER fallback invalidates all downstream crypto | High | Critical | Critical | Remove PLACEHOLDER; require env var; fail closed | Developer |
| RSK-002 | ERMBridge FAIL-OPEN mock allows warrants without evidence | High | Critical | Critical | Remove mock; fail closed on ERM unreachable | Developer |
| BLOCKER-003 | JudgeBridge not wired; Python HMAC authority disconnected | High | Critical | Critical | Wire JudgeBridge in daemon main loop | Developer |
| BLOCKER-004 | AuthFlow callbacks unwired; 3FA flow incomplete | High | Critical | Critical | Wire callbacks for Rooms 1,3,4,5 | Developer |
| BLOCKER-005 | LawGic boolean-only 3FA validation | High | Critical | Critical | Implement HMAC-signed 3FA validation | Developer |
| BLOCKER-006 | LawGic Green Light no signature verification | High | Critical | Critical | Add HMAC-SHA256 signature verification | Developer |
| BLOCKER-007 | GreenLightTrigger War Mode bypasses all validation | High | Critical | Critical | Remove War Mode bypass | Developer |
| BLOCKER-008 | Python Judge TEST_MODE bypass | High | Critical | Critical | Remove TEST_MODE entirely | Developer |
| BLOCKER-009 | Python Judge hardcoded SECRET_KEY | High | Critical | Critical | Externalize to env var; fail if missing | Developer |
| BLOCKER-010 | Python sockets world-writable (0666) | High | Critical | Critical | Fix to 0600; restrict to sovereign user | Developer |
| BLOCKER-011 | D3 ExecutorNode XOR vs HMAC mismatch | High | Critical | Critical | Replace XOR with HMAC-SHA256 | Developer |
| BLOCKER-013 | D4 ERM stub always returns false | High | Critical | Critical | Remove stub; wire real ERM | Developer |
| BLOCKER-014 | D4 Censor wired to ERM stub | High | Critical | Critical | Wire Censor to real ERM | Developer |
| BLOCKER-015 | D5 PEU Adapter STUB | High | Critical | Critical | Implement real D1 integration | Developer |
| BLOCKER-016 | D5 Triage Adapter STUB | High | Critical | Critical | Implement real D3 integration | Developer |
| BLOCKER-017 | D5 FC_FLOW Adapter STUB | High | Critical | Critical | Implement real D4 integration | Developer |

---

## 3. ARCHITECTURAL RISKS

| Risk ID | Risk | Likelihood | Impact | Severity | Mitigation | Owner |
|---------|------|------------|--------|----------|------------|-------|
| RSK-012 | CAH authority boundary violations | Medium | Critical | High | Explicit interface contracts; code review | Architect |
| RSK-013 | Circular dependency: Green Light → Warrant → Evidence → Green Light | Medium | Critical | High | Reorder: Evidence → Warrant → Green Light | Architect |
| RSK-014 | "3FA" is actually 2FA + TOTP (boolean only) | Medium | High | High | Implement cryptographic TOTP or rename | Developer |
| RSK-015 | HMAC vs public-key signature terminology confusion | Medium | High | High | Use correct terminology; document key ownership | Architect |
| RSK-016 | Nonce check-then-act race condition | Medium | High | High | Atomic consume-once nonce store | Developer |
| RSK-017 | Authorization/revocation during execution not handled | Medium | High | High | Define halt states; revocation checkpoints | Architect |
| RSK-018 | Audit log not tamper-evident (std::hash, not HMAC) | Medium | High | High | Implement HMAC-SHA256 chain; append-only | Developer |
| RSK-019 | Cross-division adapters are stubs | High | High | High | Implement real adapters for D1/D3/D4 | Developer |
| RSK-020 | No independent security audit of PEU | Low | Critical | High | Commission independent security audit | Founder |

---

## 4. OPERATIONAL RISKS

| Risk ID | Risk | Likelihood | Impact | Severity | Mitigation | Owner |
|---------|------|------------|--------|----------|------------|-------|
| RSK-021 | D1 fixes reveal deeper architectural issues | Medium | High | High | Incremental integration; extensive logging | Developer |
| RSK-022 | ERM mock removal breaks daemon | Medium | High | High | Feature flag; gradual rollout | Developer |
| RSK-023 | Room 3/4/5 archive incompatibility | Medium | Medium | Medium | Archive inspection before restore | Developer |
| RSK-024 | Force Secure parity incomplete | Medium | High | High | Parallel run; automated comparison | Developer |
| RSK-025 | Cross-division adapter complexity | High | Medium | High | Phased implementation; contract tests | Developer |
| RSK-026 | Founder decisions delayed | Medium | High | High | Prioritize decisions; provide clear options | Founder |
| RSK-027 | Engineering resource constraints | Medium | Medium | High | Parallel work streams; prioritize critical path | Management |

---

## 5. RISK HEAT MAP

| Impact | Critical | High | Medium | Low |
|--------|----------|------|--------|-----|
| **Critical** | RSK-001 through RSK-011 | RSK-012 through RSK-018 | | |
| **High** | RSK-019 through RSK-021 | RSK-022 through RSK-027 | | |
| **Medium** | | | | |
| **Low** | | | | |

---

## 6. RISK MITIGATION PRIORITY

| Priority | Risk IDs | Action |
|----------|----------|--------|
| **P0 — IMMEDIATE** | RSK-001 through RSK-011 | Fix before any CAH implementation |
| **P1 — WEEK 1** | RSK-012 through RSK-018 | Fix before CAH integration |
| **P2 — WEEK 2-3** | RSK-019 through RSK-021 | Fix during CAH implementation |
| **P3 — WEEK 3-4** | RSK-022 through RSK-027 | Monitor and mitigate |

---

## 7. RISK ACCEPTANCE

| Risk ID | Accepted By | Reason | Acceptance Date |
|---------|-------------|--------|-----------------|
| None | — | No risks accepted; all require mitigation | — |

---

**Document Complete**: W4_P1_002_W3_CAH_RISK_REGISTER.md  
**Classification**: FOUNDER EYES ONLY  
**Status**: COMPLETE — Gate A Risk Register  
**Authority**: Founder — Sole Final Decision-Maker