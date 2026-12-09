# OPEN_QUESTIONS.md

## Unresolved Engineering Questions

**Mission**: AF-INTEL-HUB-001  
**Repository**: AI-FlowStation  
**Branch**: rebuild/peu-evidence-baseline (e660777)  
**Date**: 2026-12-08  

---

## P0 — Critical (Block Production Deployment)

| ID | Question | Context | Blocking |
|----|----------|---------|----------|
| OQ-P0-001 | What is the exact atomic write pattern for bridge request files? | Bridge writes `*_req_*.json` directly. PEU can read partial writes. | FD-ARCH-001 |
| OQ-P0-002 | What is the exact symlink/path validation for `shared/` directory? | Bridge uses `shared_dir_ / filename` without canonicalization. | FD-ARCH-002 |
| OQ-P0-003 | What is the request ID format and deduplication protocol? | No request IDs currently. Replay attacks trivial. | FD-ARCH-003 |
| OQ-P0-004 | What is the HMAC scheme for request/response authentication? | No message integrity currently. | FD-ARCH-004 |
| OQ-P0-005 | What is the request TTL and cleanup mechanism? | Request files accumulate indefinitely. | FD-ARCH-005 (implied) |
| OQ-P0-006 | What is the file locking mechanism for `shared/` concurrency? | No locking currently. Concurrent writes corrupt. | FD-SEC-001 |
| OQ-P0-007 | What is the HMAC scheme for `audit.log` integrity? | No integrity check on audit log. | FD-SEC-002 |
| OQ-P0-008 | What are the request size limits and I/O timeouts? | Unbounded payloads, no timeouts. | FD-SEC-002 (implied) |
| OQ-P0-009 | How are invariant tests TEST-01 through TEST-10 integrated into CI? | Implemented in framework but not in test suite. | FD-TEST-002 |
| OQ-P0-010 | What is the crash recovery procedure for incomplete request files? | No reconciliation on restart. | FD-TEST-003 |

---

## P1 — High Priority (Security/Functional Deficiency)

| ID | Question | Context | Blocking |
|----|----------|---------|----------|
| OQ-P1-001 | What are the dedicated unit tests for each W3 module (A-F)? | 0/6 modules have dedicated tests. | FD-TEST-001 |
| OQ-P1-002 | What is the crash recovery test procedure for Evidence Continuity? | HMAC chain, hash chain, crash recovery untested. | FD-TEST-003 |
| OQ-P1-003 | What is the disconnect/reconnect test procedure for Tecuani? | Local ops preservation during disconnect untested. | FD-TEST-003 |
| OQ-P1-004 | What is the concurrent request stress test procedure? | No concurrency testing for bridge/PEU. | FD-TEST-003 |
| OQ-P1-005 | What is the replay attack test procedure for bridges? | No replay protection currently. | FD-TEST-003 |
| OQ-P1-006 | What is the actual Tecuani local operation implementation? | All 6 capabilities are stubs returning `true`. | FD-INT-001 |
| OQ-P1-007 | What is the sync reconciliation protocol on FlowStation reconnect? | Push/pull logic exists but untested. | FD-INT-001 |
| OQ-P1-008 | What is the bridge cache staleness mitigation for 2s TTL? | 2s stale `ACTIVE` window exists. | FD-ARCH-006 (implied) |
| OQ-P1-009 | What are the payload size limits for bridge requests? | No limits currently. DoS vector. | FD-SEC-002 |
| OQ-P1-010 | What are the I/O timeouts for bridge file operations? | No timeouts. Hang risk. | FD-SEC-002 |
| OQ-P1-011 | What is the file locking mechanism for `shared/` (flock/fcntl)? | No locking currently. | FD-SEC-001 |
| OQ-P1-012 | What is the process identity verification for bridge/PEU? | No PID/UID verification. | FD-SEC-003 (implied) |
| OQ-P1-013 | What is the audit log HMAC scheme and key rotation? | No HMAC on audit.log. | FD-SEC-002 |
| OQ-P1-014 | What is the request cleanup daemon design? | No TTL/cleanup for `*_req_*.json`. | FD-ARCH-005 |
| OQ-P1-015 | What is the maximum concurrent request limit for bridge? | No limit. DoS vector. | FD-SEC-002 |

---

## P2 — Important (Incomplete Verification / Engineering Weakness)

| ID | Question | Context |
|----|----------|---------|
| OQ-P2-001 | What is the daemon integration status for W3 modules (A-F)? | 0/6 modules wired into `sovereign_daemon`. |
| OQ-P2-002 | What is the Reflex module status and integration plan? | In development, not integrated. |
| OQ-P2-003 | What is the Room 1 (3FA Cert Gate) daemon integration status? | Not wired into daemon. |
| OQ-P2-003 | What is the Room 3 (Retribution) daemon integration status? | Not wired into daemon. |
| OQ-P2-004 | What is the Room 4 (AiZone) daemon integration status? | Not wired into daemon. |
| OQ-P2-005 | What is the Room 5 (SIT) daemon integration status? | Not wired into daemon. |
| OQ-P2-006 | What is the ERM Bridge mock fallback removal plan? | Currently returns 0.90/passed on connect failure. |
| OQ-P2-007 | What is the Judge Bridge wiring plan in daemon main loop? | Not currently wired. |
| OQ-P2-008 | What is the Python Judge/ERM hardening plan? | Remove TEST_MODE, rotate keys, fix socket perms. |
| OQ-P2-009 | What is the Tank Token activation decision (FD-TT-001 through FD-TT-008)? | Requires Founder decisions. |
| OQ-P2-010 | What is the Force Secure migration decision (FD-MIG-001 through FD-MIG-008)? | Requires Founder decisions. |
| OQ-P2-011 | What is the Reflex module activation criteria? | Safety bounds require FD-HONEYPOT decisions. |
| OQ-P2-012 | What is the Bounty/Wanted protocol activation decision? | Protocol only; separate authorization needed. |
| OQ-P2-013 | What is the live honeypot deployment safety decision? | Requires FD-HONEYPOT decisions. |
| OQ-P2-013 | What is the industrial actuation deployment decision? | Explicitly prohibited without authorization. |
| OQ-P2-014 | What is the automatic NUKE/cascade policy? | Explicitly prohibited. |
| OQ-P2-014 | What is the War Mode bypass restoration decision? | Explicitly prohibited. |
| OQ-P2-015 | What is the mock-to-production promotion criteria? | Explicitly prohibited without authorization. |

---

## Architectural Questions (Requires Founder Decision)

| ID | Question | Context |
|----|----------|---------|
| AQ-001 | Should Force Secure deployment proceed? | FD-MIG-001 through FD-MIG-008 pending. |
| AQ-002 | Should Tank Token be activated? | FD-TT-001 through FD-TT-008 pending. |
| AQ-003 | Should live Bounty/Wanted missions be authorized? | Protocol only; separate authorization needed. |
| AQ-004 | Should live honeypot deployment be authorized? | Requires FD-HONEYPOT decisions. |
| AQ-005 | Should industrial actuation be enabled? | Explicitly prohibited without explicit authorization. |
| AQ-006 | Should automatic NUKE/cascade be enabled? | Explicitly prohibited. |
| AQ-007 | Should War Mode bypass be restored? | Explicitly prohibited. |
| AQ-008 | Should mock-to-production promotion be allowed? | Explicitly prohibited without authorization. |

---

## Verification Gaps (From WP6-D Behavioral Matrix)

| Target | Missing Verification | Priority |
|--------|---------------------|----------|
| Evidence Continuity | HMAC chain test, hash chain test, crash recovery test, duplicate/missing detection | P1 |
| Recovery Lifecycle | State transition tests, authorization gating, attempt limiting, quarantine | P1 |
| Verification Engine | L0-L6 level tests, health status transitions, stale detection, built-in tests | P1 |
| Synthetic Failure | TEST-01 through TEST-10 in CI, failure injection harness | P0 |
| Independent Assurance | Window 1/2 integration tests, regression registry, evidence collection | P1 |
| Tecuani Independence | Disconnect/reconnect tests, local capability tests, sync reconciliation | P1 |

---

## Benchmark Clarifications Needed

| Question | Context |
|----------|---------|
| Why does Benchmark 2 (Verify Throughput) use a stale timestamp for verification? | Test design defect — timestamp mismatch causes 100% crypto failures. |
| Why does Benchmark 3 (Concurrent Mint+Verify) show 100% crypto failures? | Implementation defect in `verify_flex` or token format. |
| Why does Benchmark 6 (Full Pipeline Reject) show 100% crypto failures? | Same root cause as Benchmark 3. |
| Why does Benchmark 7 (20s Endurance) show 100% crypto failures? | Same root cause as Benchmark 3. |
| Are Benchmarks 2,3,6,7 testing rejection or acceptance paths? | They test rejection paths — 100% crypto failures = correct rejection. |

---

## Evidence Gaps

| Gap | Description | Impact |
|-----|-------------|--------|
| No crash recovery testing | Cannot verify `recover_from_crash()` or HMAC/hash chain recovery | HIGH |
| No prolonged disconnect testing | Cannot verify Tecuani local ops preservation | HIGH |
| No replay attack reproduction | Cannot verify replay protection (currently none) | HIGH |
| No concurrent request testing | Cannot verify bridge/PEU under load | MEDIUM |
| No audit log integrity testing | Cannot verify HMAC chain on audit.log | HIGH |
| No partial write testing | Cannot verify atomic write behavior | HIGH |
| No symlink attack testing | Cannot verify path traversal protection | HIGH |
| No request size limit testing | Cannot verify DoS protection | MEDIUM |

---

## Architecture Clarifications Needed

| Question | Context |
|----------|---------|
| What is the exact Room 0 daemon integration sequence? | Room 0 not wired into daemon. |
| What is the Room 1 (3FA) daemon integration sequence? | Room 1 not wired into daemon. |
| What is the Room 3 (Retribution) daemon integration sequence? | Room 3 not wired into daemon. |
| What is the Room 4 (AiZone) daemon integration sequence? | Room 4 not wired into daemon. |
| What is the Room 5 (SIT) daemon integration sequence? | Room 5 not wired into daemon. |
| What is the ERM Bridge mock fallback removal timeline? | Currently returns 0.90/passed on connect failure. |
| What is the Judge Bridge wiring plan in daemon main loop? | Not currently wired. |
| What is the Python Judge/ERM hardening plan? | Remove TEST_MODE, rotate keys, fix socket perms. |
| What is the Tank Token activation decision? | FD-TT-001 through FD-TT-008 pending. |
| What is the Force Secure migration decision? | FD-MIG-001 through FD-MIG-008 pending. |
| What is the Reflex module activation criteria? | Requires FD-HONEYPOT decisions. |
| What is the Bounty/Wanted protocol activation decision? | Protocol only; separate authorization. |
| What is the live honeypot deployment safety decision? | Requires FD-HONEYPOT decisions. |
| What is the industrial actuation deployment decision? | Explicitly prohibited without explicit authorization. |
| What is the automatic NUKE/cascade policy? | Explicitly prohibited. |
| AQ-007 | War Mode bypass restoration decision | Explicitly prohibited. |
| AQ-008 | Mock-to-production promotion criteria | Explicitly prohibited without authorization. |

---

## Evidence Gaps

| Gap | Description | Related Reports |
|-----|-------------|-----------------|
| No runtime crash recovery evidence | `recover_from_crash()` stub returns true | WP6-D |
| No prolonged disconnect evidence | Tecuani local ops not tested under disconnect | WP6-D |
| No replay attack reproduction | Bridge has no replay protection | WP6-C |
| No concurrent stress evidence | Bridge not tested under concurrent load | WP6-C |
| No audit HMAC verification | `audit.log` has no integrity check | WP6-C, WP6-E |
| No partial write testing | Bridge writes directly, no atomic pattern | WP6-C |
| No symlink attack testing | No path validation on `shared/` | WP6-C |
| No request size limit testing | No payload bounds enforced | WP6-C |
| No concurrent request testing | Bridge not tested under concurrent access | WP6-C |
| No audit continuity under failure | Audit log not tested under crash/load | WP6-C |

---

## Status Key

| Status | Meaning |
|--------|---------|
| 🔴 BLOCKED | Requires Founder authorization to proceed |
| 🟡 OPEN | Under investigation, no decision yet |
| 🟢 RESOLVED | Answered with evidence |
| ⚪ DEFERRED | Lower priority, deferred to later phase |

---

**Last Updated**: 2026-12-08  
**HEAD**: e660777  
**Branch**: rebuild/peu-evidence-baseline