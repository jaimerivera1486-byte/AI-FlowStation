# S2-E04_FOUNDER_DECISION_BRIEF.md
## Founder Decision Brief — PEU Authority & Green Light Integrity Audit

**Mission**: S2-E04 — PEU Authority & Green Light Integrity Audit  
**Date**: 2026-12-02  
**Classification**: INDEPENDENT AUDIT — READ-ONLY  
**Prepared For**: Founder — Final Authority  

---

## EXECUTIVE SUMMARY

**Direct Answer to Your Six Questions:**

| Question | Answer | Confidence |
|----------|--------|------------|
| **Is Room 2 demonstrably the sole Green Light authority?** | **NO** — Architecture documents it as sole authority, but implementation has multiple bypass paths. Python JudgeServer is sole HMAC authority but disconnected from C++ daemon. C++ LawGic uses boolean-only stub. | **VERIFIED** |
| **Can an operation bypass that authority?** | **YES** — 5 critical bypass paths identified (TEST_MODE, ERM mock fallback, JudgeBridge not wired, War Mode, socket perms). Any local user can forge Green Lights. | **VERIFIED** |
| **Is the JudgeBridge operationally integrated?** | **NO** — Fully implemented, tests pass, but **never called in daemon main loop**. C++ LawGic uses local boolean-only stub. | **VERIFIED** |
| **Does failure result in a safe denial?** | **NO** — ERM Server failure triggers mock fallback returning PASS (fail-open). TEST_MODE bypasses all crypto. War Mode bypasses all validation. | **VERIFIED** |
| **What must be fixed before implementation authorization?** | **6 P0 fixes required** (remove ERM mock, remove TEST_MODE, rotate key, fix socket perms, wire JudgeBridge, fix master secret fallback). Plus 7 P1 crypto fixes. | **VERIFIED** |
| **What evidence remains missing?** | No XML schemas found in any division. No persistent audit log verification. No production deployment evidence. No hardware DNA strategy for CrossBolt. No GitLab integration. | **VERIFIED** |

---

## DETAILED ANSWERS

### 1. Is Room 2 demonstrably the sole Green Light authority?

**Architecture Claim**: Room 2 (LawGic) is the sole Judge — issues warrants, Green Lights, validates 3FA, manages threat scores, handles overrides, detects room falls.

**Implementation Reality**: 
- ✅ C++ LawGic implements complete Judge logic (1,060 lines)
- ✅ Python JudgeServer implements HMAC-signed rulings (sole crypto authority)
- ❌ **JudgeBridge not wired** — C++ LawGic uses local `issue_ruling()` stub (boolean-only)
- ❌ **GreenLightTrigger** only checks `warrant_id.empty()` — no crypto validation
- ❌ **ERM Bridge mock fallback** — evidence scoring returns PASS on failure

**Conclusion**: Room 2 is **documented** as sole authority but **not enforced** as such. The cryptographic authority (Python JudgeServer) is disconnected. The operational path (C++ LawGic) has no cryptographic validation.

---

### 2. Can an operation bypass that authority?

**YES — Five Critical Bypass Paths:**

| # | Bypass | Trigger | Impact |
|---|--------|---------|--------|
| 1 | **TEST_MODE** | `export SOVEREIGN_TEST_MODE=1` | All HMAC validation bypassed in JudgeServer |
| 2 | **ERM Mock Fallback** | ERM Server down/unreachable | Returns `{"score":0.90,"passed":true}` → warrant/GL issued |
| 3 | **JudgeBridge Disconnected** | Daemon running (current state) | C++ LawGic uses boolean-only stub, no HMAC rulings |
| 4 | **War Mode** | Hostile MDM detected | `GreenLightTrigger` bypasses ALL warrant/GL validation |
| 5 | **Local Socket Spoofing** | Any local user (0666 perms) | Connect to Judge/ERM sockets, forge requests |

**Composite Attack**: Local user + TEST_MODE + ERM down = **complete authority chain compromise**.

---

### 3. Is the JudgeBridge operationally integrated?

**NO.**

- **Implementation**: Complete (150 lines, JSON/Unix socket, health check)
- **Tests**: Pass (when Python servers running)
- **Daemon Construction**: Created at `sovereign_daemon.cpp:98`
- **Daemon Usage**: **Never called** in main loop (lines 130-200)
- **Result**: C++ LawGic `issue_ruling()` is a local stub checking only boolean 3FA flags. Python JudgeServer (sole HMAC authority) disconnected.

---

### 4. Does failure result in a safe denial?

**NO — Multiple Fail-Open Paths:**

| Failure | Current Behavior | Safe? |
|---------|------------------|-------|
| JudgeServer down | Bridge returns empty → DENIED | ✅ Yes (but Bridge not wired) |
| **ERM Server down** | **Mock fallback → PASS** | ❌ **FAIL-OPEN** |
| **JudgeBridge not wired** | **C++ stub → boolean 3FA** | ❌ **FAIL-OPEN** |
| **TEST_MODE=1** | **All crypto bypassed** | ❌ **FAIL-OPEN** |
| War Mode | Bypasses GL validation | ⚠️ By design |
| Socket 0666 | Local spoofing | ❌ **FAIL-OPEN** |
| Replay attack | No protection | ❌ **FAIL-OPEN** |
| Justice log tamper | std::hash recomputable | ❌ **FAIL-OPEN** |

**Only Safe Failure**: Buzzkill correctly denies when ERM returns no warrant/GL — **but only if ERM is functional**.

---

### 5. What must be fixed before implementation authorization?

**P0 — MANDATORY (6 fixes, ~11 hours):**

1. **Remove ERM mock fallback** — `erm_bridge.cpp:157` return error on connection failure
2. **Remove TEST_MODE** — `judge_server.py:17,68-73` remove entirely
3. **Rotate SECRET_KEY to env var** — `judge_server.py:13` require `SOVEREIGN_JUDGE_SECRET_KEY`
4. **Fix socket permissions** — `judge_server.py:52`, `erm_server.py:45` → 0600
5. **Wire JudgeBridge in daemon** — Call `request_ruling()` from LawGic
6. **Fix master secret fallback** — `sovereign_daemon.cpp:68` fail if env var missing

**P1 — CRYPTOGRAPHIC INTEGRITY (7 fixes, ~19 hours):**

7. HMAC verification in `GreenLightTrigger::validate_green_light()`
8. Warrant validation in `LawGic::issue_green_light()`
9. HMAC verification in `LawGic::process_room3_override()`
10. FlexToken validation in `LawGic::handle_room_fall()`
11. Replace `std::hash` justice log with HMAC-SHA256
12. Add nonce stores for replay protection (Judge, ERM, GL)
13. Fix D2 Python burner gate HMAC verification

**Total Before Authorization**: **~30 hours (4 days)** for P0+P1

---

### 6. What evidence remains missing?

| Missing Evidence | Impact |
|------------------|--------|
| **No XML schemas** in any division (`git log --all -- '*.xml'` empty) | "Original Python/XML architecture" not found in repos/history |
| **No persistent audit log verification** | Justice log + verdict archive in-memory only, lost on restart |
| **No production deployment evidence** | Daemon never run with all 6 rooms wired; Python servers not deployed |
| **No hardware DNA strategy for CrossBolt** | D4 CrossBolt requires TPM/CPU ID/PUF — undefined |
| **No GitLab integration** | 5 GitHub repos, no GitLab remotes, no CI/CD, no SSH keys |
| **No rate limiting evidence** | All services unbounded — DoS vulnerable |
| **No key rotation evidence** | Hardcoded keys, no rotation mechanism |
| **D3 HMAC/XOR mismatch unresolved** | ProofEngine HMAC, ExecutorNode XOR — tests pass only via XOR construction |

---

## RISK ASSESSMENT MATRIX

| Risk | Likelihood | Impact | Current State |
|------|------------|--------|---------------|
| Local user forges Green Light | HIGH (0666 sockets + TEST_MODE) | CRITICAL | **EXPOSED** |
| ERM crash → unauthorized execution | MEDIUM (mock fallback) | CRITICAL | **EXPOSED** |
| Daemon runs without Python Judge | HIGH (current state) | HIGH | **EXPOSED** |
| War Mode triggered → bypass | LOW-MEDIUM | HIGH | **BY DESIGN** |
| Justice log tampered undetected | MEDIUM | HIGH | **EXPOSED** |
| Replay attack on warrants/GLs | MEDIUM | MEDIUM | **EXPOSED** |
| Hardcoded key compromised | HIGH (in source) | CRITICAL | **EXPOSED** |
| D4 Censor non-functional | HIGH (ERM stub) | MEDIUM | **BROKEN** |
| D3 Dual Lock crypto broken | HIGH (XOR vs HMAC) | HIGH | **BROKEN** |

---

## RECOMMENDATION

**DO NOT AUTHORIZE PRODUCTION DEPLOYMENT** until:

1. ✅ All 6 P0 fixes implemented and verified
2. ✅ All 7 P1 cryptographic fixes implemented and verified
3. ✅ Independent re-test of full authority chain (3FA → Judge → Warrant → GL → Buzzkill)
4. ✅ Daemon runs with all 6 rooms compiled and wired
5. ✅ Python JudgeServer + ERM Server deployed as system services (not manual)
6. ✅ Socket permissions 0600, env vars configured, TEST_MODE removed
7. ✅ Rate limiting implemented on all services

**Estimated Time to Authorization Readiness**: **2-3 weeks** (1 engineer, full-time)

**Alternative**: Authorize **staged deployment** — Phase 1: P0 fixes only, run in test environment with simulated attacks, then P1, then production.

---

## DECISION REQUIRED

**Founder must decide:**

| Decision | Options | Recommendation |
|----------|---------|----------------|
| **Authorization** | Approve / Defer / Conditional | **Defer** — P0+P1 required |
| **Branch Management** | Archive feature/rebrand, mesh/socket-layer, organize-files | **Archive all three** |
| **GitLab Adoption** | GitHub Actions first / Add GitLab / Hybrid | **GitHub Actions first** |
| **Hardware DNA** | TPM 2.0 / CPU ID / PUF / Soft fallback | **TPM 2.0 if available, CPU ID fallback** |
| **Native AI Priority** | llama.cpp local / OpenAI / Anthropic / Hybrid | **llama.cpp local first** |
| **MexiFLOW Scope** | Full industrial control / Intelligence only | **Intelligence only (safety boundary)** |

---

**Brief Complete**: S2-E04_FOUNDER_DECISION_BRIEF.md  
**Classification**: INDEPENDENT AUDIT — READ-ONLY  
**Authority**: Founder retains final authority  
**Status**: ✅ COMPLETE — Ready for Founder Review