# FM-004-H — Migration, Risk and Recovery Plan

**Mission:** FM-004 — Downloads Intelligence Review & Upgraded Working Build Proposal
**Priority:** HIGH | **Mode:** Evidence-Based Engineering / Architecture Review
**Authority:** Founder-Controlled | **Execution:** READ-ONLY
**Date:** Tue Dec 15 2026

**Status:** PROPOSAL — No implementation performed. Founder approval required before any migration, cutover, or decommissioning.

---

## 1. Migration Strategy Overview

The migration moves the authority path from the existing Python-dependent architecture to the recommended native C++/Unix daemon (Alternative A). It follows the W3_MINIMAL_IMPROVEMENT_PROPOSAL.md phased approach, extended to full native migration.

**Core principle:** Zero-downtime, fail-closed, reversible at every phase. Python JudgeServer / ERM Server remain as fallback until the C++ replacement is validated in production.

---

## 2. Migration Phases

### Phase 0 — Read-only reconnaissance (COMPLETED — this mission)

| Activity | Status |
|----------|--------|
| Downloads directory inventory | Complete (~180 entries, 15 folders) |
| Key engineering reports read | Complete (20+ reports) |
| Existing build reconnaissance | Complete (CMake, Python bindings, tests, benchmarks) |
| Build alternatives designed | Complete (FM-004-C) |
| Performance comparison | Complete (FM-004-D) |
| Recommended architecture | Complete (FM-004-E — Alternative A) |
| Native build blueprint | Complete (FM-004-F) |
| Minimal working prototype spec | Complete (FM-004-G) |

**No files modified.** No commits. No builds beyond existing verification.

---

### Phase 1 — D1 Authority Restoration (weeks 1-2, per W3 P0 fixes)

Objective: Restore D1 (Sovereign_PEU `main`) as the sole authoritative Green Light authority with all 6 rooms operational and Python Judge HMAC authority connected.

| # | Fix | File | EST effort | Risk if deferred | Founder approval |
|---|-----|------|------------|------------------|------------------|
| 1 | Wire JudgeBridge in daemon main loop | `src/daemon/sovereign_daemon.cpp` | 2 hrs | Python HMAC authority disconnected | Yes |
| 2 | Remove ERMBridge mock fallback | `src/integration/erm_bridge.cpp:157` | 30 min | FAIL-OPEN on ERM failure | Yes |
| 3 | Remove Python Judge TEST_MODE | `python/sovereign/judge_server.py:26,150-153` | 30 min | FAIL-OPEN bypasses ALL crypto | Yes |
| 4 | Rotate Python Judge SECRET_KEY | `python/sovereign/judge_server.py:23` | 30 min | Hardcoded key in source | Yes |
| 5 | Fix socket permissions (0666→0600) | `judge_server.py:47`, `erm_server.py:45` | 15 min | Local privilege escalation | Yes |
| 6 | Remove TokenEngine PLACEHOLDER fallback | `sovereign_daemon.cpp:68` | 15 min | "PLACEHOLDER" master key | Yes |
| 7 | Wire Rooms 1,3,4,5 in daemon | `src/daemon/CMakeLists.txt` + daemon | 2 hrs | Only Room 2 compiled | Yes |
| 8 | Wire ApexPredator in daemon | `src/daemon/CMakeLists.txt` + daemon | 1 hr | Room 0 SOC missing | Yes |

**Phase 1 acceptance criteria:**
- [ ] All 6 rooms compiled in daemon
- [ ] JudgeBridge called in daemon main loop
- [ ] Python Judge Server: TEST_MODE removed, key rotated, socket 0600
- [ ] ERMBridge mock fallback removed (fail closed)
- [ ] All 6 rooms operational in daemon

---

### Phase 2 — D4 Enforcement Activation (weeks 2-3)

Objective: Activate D4 (FC_FLOW-) enforcement by removing stubs and wiring real components.

| # | Fix | File | EST effort | Impact | Founder approval |
|---|-----|------|------------|--------|------------------|
| 1 | Remove ERM Stub from D4 CMake | `FC_FLOW-/core_engine/CMakeLists.txt` | 30 min | Enables Censor | Yes |
| 2 | Add D4 Real Components to CMake | `core_engine/CMakeLists.txt` | 2 hrs | Activates 9 components | Yes |
| 3 | Wire D4 Censor to Real ERM | `censor.cpp` + ERM port | 2 hrs | Enables enforcement | Yes |
| 4 | Wire D4 BurnerBridge to BurnerIPC | `burner_bridge.cpp` + socket | 1 hr | Enables D2↔D4 burner | Yes |
| 5 | Activate CrossBolt | `core_engine/CMakeLists.txt` | 30 min | PIN A/B crypto | Yes |

---

### Phase 3 — Native C++ Authority Migration (weeks 3-6)

Objective: Migrate Python JudgeServer → C++ LawGic `issue_ruling()` (MIG-001, 79.5% → MIGRATE) and Python ERM Server → C++ ERM scoring (MIG-002, 73.5% → MIGRATE).

| # | Activity | EST effort | Validation | Founder approval |
|---|----------|------------|------------|------------------|
| 1 | Implement LawGic::issue_ruling() with HMAC-SHA256 rulings | 1 week | Property-based tests vs Python JudgeServer | Yes |
| 2 | Implement C++ ERM cumulative scoring (threshold 0.75, weight table identical to Python) | 1 week | Property-based tests vs Python ERM Server | Yes |
| 3 | Remove JudgeBridge (replaced by native LawGic) | 2 hrs | Daemon uses native LawGic only | Yes |
| 4 | Remove ErmBridge (replaced by native ERM) | 2 hrs | Daemon uses native ERM only | Yes |
| 5 | Add replay protection (nonce store, sequence tracking) for warrants/GLs/rulings | 3 days | Replay rejected in tests | Yes |
| 6 | Justice log: std::hash → HMAC session key | 1 day | Tamper detection verified | Yes |
| 7 | Full cutover: operator shell to native daemon IPC | 1 day | End-to-end test passes | Yes |

**Phase 3 rollback:** Python JudgeServer / ERM Server kept running as fallback until C++ validated for 1 week in production-like conditions.

---

### Phase 4 — Decommission Python Authority (week 6+, Founder approval)

Objective: Stop Python JudgeServer / ERM Server processes; remove Python from authority path.

| # | Activity | EST effort | Founder approval |
|---|----------|------------|------------------|
| 1 | Stop Python JudgeServer process | 30 min | Yes |
| 2 | Stop Python ERM Server process | 30 min | Yes |
| 3 | Remove `peu_adapter_python` dependency from command deck | 1 day | Yes |
| 4 | Remove `execution_console_python` binding dependency | 1 day | Yes |
| 5 | Retain `src/peu/` source as reference (do not delete) | — | — |

**Rollback:** Python processes can be restarted instantly (no data loss — authority state is in C++ daemon + warrants/GLs).

---

## 3. Risk Register

| ID | Risk | Likelihood | Impact | Mitigation | Owner |
|----|------|------------|--------|------------|-------|
| R-01 | Native LawGic `issue_ruling()` rulings differ from Python JudgeServer | Medium | High (authority divergence) | Property-based tests; run both in parallel during Phase 3; compare rulings on identical inputs | Engineer |
| R-02 | C++ ERM scoring weight table differs from Python (threshold 0.75 mismatch) | Medium | High (evidence scoring divergence) | Property-based tests matching Python weight table exactly | Engineer |
| R-03 | Replay protection adds latency to authority path | Low | Medium | Measure latency in slice (FM-004-G G11); optimize if >5ms | Engineer |
| R-04 | `SOVEREIGN_TOKEN_KEY` not set at runtime | Low | High (daemon refuses to start) | Document in config; run.sh checks and fails fast with clear message | Operator |
| R-05 | `/run/sovereign/` not writable or wrong permissions | Low | Medium | run.sh creates directory (0700, operator-owned) | Operator |
| R-06 | ARM64 OpenSSL not available | Low | High | Verify `libssl-dev`; fallback to minimal crypto implementation | Engineer |
| R-07 | 0.27s tick drift under load | Low | Low | `steady_clock` + `sleep_for`; logged; not hard real-time | Engineer |
| R-08 | Existing 9 Python test failures block cutover | Medium | Medium | Isolate failures (pre-existing, not introduced); do not block native migration | Engineer |
| R-09 | Binding sources missing (cannot rebuild `.so`) | Medium | Medium | Alternative A does not depend on `.so` bindings; native calls replace them | Engineer |
| R-10 | Monitus source missing (only .o) | Medium | Medium | Defer Monitus integration to full build; slice does not require it | Engineer |

**Risk tolerance:** No cutover to Phase 3 until R-01 and R-02 are resolved with property-based tests showing parity.

---

## 4. Rollback Plan

### Rollback trigger conditions
- Native LawGic rulings diverge from Python JudgeServer on >0.1% of test inputs
- C++ ERM scoring diverges from Python ERM on >0.1% of test inputs
- Any fail-open behavior detected in native authority path
- Daemon crash rate > 1 per 24 hours during validation week

### Rollback procedure (reversible at any Phase 3 step)
1. Stop `sovereign_daemon`
2. Restart Python JudgeServer (`python sovereign/judge_server.py`)
3. Restart Python ERM Server (`python sovereign/erm_server.py`)
4. Re-point operator shell to Python JudgeServer socket (`/tmp/sovereign/judge_python.sock`)
5. Verify end-to-end: operator issues command → Python Green Light → enforcement

**Data loss:** None. Warrants and Green Lights are time-bounded; pending requests are re-issued after rollback. No persistent authority state is lost (Python servers are stateless w.r.t. warrants; C++ daemon state is in-memory and re-derivable).

**Rollback time:** EST < 10 minutes (process restarts only).

---

## 5. Recovery Procedures

### Daemon crash recovery
1. `sovereign_daemon` crashes → all authority stops (fail-closed)
2. Operator shell detects disconnection, displays "Daemon unavailable — authority denied"
3. Restart daemon: `./build/sovereign_daemon --config config/sovereign.toml`
4. On restart: all pending Green Lights invalidated; nonce store cleared
5. Operator re-requests any needed Green Light (re-authentication)

**Recovery time:** EST < 5 seconds (daemon restart) + operator re-request time.

### Python JudgeServer / ERM Server crash (during fallback period)
1. Detect via health check (socket connect fails)
2. Restart process
3. Pending authority denied until server responds (fail-closed)

### Socket permission regression (0600 → 0666)
1. Detect via audit log or permission check
2. `chmod 0600 /run/sovereign/daemon.sock /tmp/sovereign/*.sock`
3. Investigate cause; add file permission test to CI

### Replay attack detected
1. nonce_store rejects replayed nonce → connection dropped
2. Event logged to Justice Log (HMAC-signed)
3. PredatorGate increments strike count for the client
4. After max_strikes (3), client temporarily blocked

---

## 6. Testing & Validation Gates

### Gate 1 — Before Phase 1 cutover
- [ ] All 6 rooms compile in daemon
- [ ] Existing PEU tests pass (18/19, 95%)
- [ ] Socket permissions verified 0600
- [ ] TEST_MODE removed from Python JudgeServer
- [ ] SECRET_KEY rotated

### Gate 2 — Before Phase 3 cutover (native authority)
- [ ] LawGic::issue_ruling() matches Python JudgeServer on 1000+ property-based inputs
- [ ] C++ ERM scoring matches Python ERM on 1000+ property-based inputs
- [ ] Replay protection unit tests pass (nonce, sequence, expiry)
- [ ] Justice log HMAC verification passes (tamper detection)
- [ ] Fail-closed tests: every failure mode → DENY (zero fail-open)
- [ ] Slice acceptance criteria FM-004-G G1-G12 all pass

### Gate 3 — Before Phase 4 decommission (remove Python)
- [ ] Native daemon runs 7 days production-like without authority-path failure
- [ ] Python JudgeServer / ERM Server confirmed unused for 7 days (audit log shows zero queries)
- [ ] Rollback tested successfully at least once

---

## 7. Rollback Decision Matrix

| Condition | Action |
|-----------|--------|
| Native LawGic divergence > 0.1% | Rollback to Python JudgeServer; fix native implementation; re-test |
| C++ ERM divergence > 0.1% | Rollback to Python ERM Server; fix native implementation; re-test |
| Any fail-open in native path | Immediate rollback; security review before retry |
| Daemon crash > 1/24h during validation | Investigate; fix stability; extend validation week |
| All gates pass | Proceed to next phase |

---

## 8. Communication & Approval Checkpoints

| Checkpoint | Decision | Founder approval required |
|------------|----------|---------------------------|
| Start Phase 1 (D1 fixes) | Authorize P0 fixes | Yes |
| Start Phase 3 (native migration) | Authorize LawGic + ERM migration | Yes |
| Gate 2 pass (native authority ready) | Authorize cutover to native daemon | Yes |
| Phase 4 (decommission Python) | Authorize removing Python from authority path | Yes |
| Any rollback | Authorize rollback execution | Yes (retroactive notification acceptable for emergency) |

---

## 9. Timeline Summary

| Week | Phase | Activity |
|------|-------|----------|
| 0 (now) | Phase 0 | Reconnaissance complete; this report delivered |
| 1-2 | Phase 1 | D1 Authority Restoration (8 P0 fixes) |
| 2-3 | Phase 2 | D4 Enforcement Activation |
| 3-6 | Phase 3 | Native C++ Authority Migration (Judge + ERM) |
| 6+ | Phase 4 | Decommission Python Authority |

**Total EST:** 6 weeks to full native authority, assuming Founder approval at each checkpoint and 1 engineer.

---

## 10. Decision Required

**Founder approval required** before:
1. Beginning Phase 1 (modifying `src/daemon/sovereign_daemon.cpp`, `src/integration/erm_bridge.cpp`, `python/sovereign/judge_server.py`)
2. Beginning Phase 3 (implementing native LawGic `issue_ruling()`, native ERM scoring)
3. Cutting operator shell to native daemon IPC (Phase 3 Gate 2)
4. Decommissioning Python JudgeServer / ERM Server (Phase 4)

**No files are modified in this mission.** All changes are proposed only, pending Founder approval.

**Next:** FM-004-I — Founder Decision Brief.
