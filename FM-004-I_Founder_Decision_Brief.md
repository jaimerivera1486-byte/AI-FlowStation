# FM-004-I — Founder Decision Brief

**Mission:** FM-004 — Downloads Intelligence Review & Upgraded Working Build Proposal
**Priority:** HIGH | **Mode:** Evidence-Based Engineering / Architecture Review
**Authority:** Founder-Controlled | **Execution:** READ-ONLY
**Date:** Tue Dec 15 2026

**Status:** DECISION REQUESTED — No implementation performed. All deliverables are proposals pending Founder approval.

---

## 1. Executive Summary

FM-004 conducted a read-only evidence-based review of the Downloads directory (`/storage/emulated/0/Download`, ~180 entries across 15 numbered folders) and the existing AI-FlowStation repository. The review examined 20+ engineering reports covering architecture, migration decisions, benchmarks, sector implementations, and fail-closed security.

**Bottom line recommendation:** Adopt **Alternative A — Native C++/Unix Architecture** as the upgraded working build. Migrate the authority path (Room 2 Judge + ERM) from Python to native C++, wire the fail-open gaps, and build a single-process sovereign daemon with Unix IPC. Preserve all verified C++ implementations (LawGic, TokenEngine, Buzzkill, ERM, PredatorGate, 8CV, Execution Console, Operator Shell). Do **not** continue the existing Python-dependent authority path (security score 2/8, 25 verified bypass vectors).

**No implementation has been performed.** All deliverables are proposals. Founder approval is required before any file creation, build, cutover, or decommissioning.

---

## 2. What Was Reviewed (Evidence Base)

**Downloads directory:** `/storage/emulated/0/Download` (symlinked at `/root/Downloads`)
- 15 numbered folders (01 Funding → 15 General Documents)
- ~180 top-level files and folders
- 20+ engineering reports read in full (not just filenames)

**Key reports informing this decision:**
- `REDMI_SOVEREIGN_AI_FLOWSTATION_ULTRA_BUILD_REPORT.md` — D1 C++ `main` is sole authoritative implementation; 12 critical vulnerabilities
- `S2-E02_PYTHON_CPP_MIGRATION_DECISION.md` — Migration matrix: MIG-001 (Judge→C++) 79.5% → MIGRATE; MIG-002 (ERM→C++) 73.5% → MIGRATE
- `S2-E04_FAIL_CLOSED_ASSESSMENT.md` — PEU authority chain does NOT fail closed; 3 CRITICAL fail-open risks
- `S2-E04_GREENLIGHT_BYPASS_REGISTER.md` — 25 bypass vectors (BP-001 to BP-025), 5 CRITICAL
- `SOVEREIGN_PEU_BENCHMARK_BASELINE.md` — 3/7 benchmarks pass; 4/7 have 100% crypto failures
- `W3_MINIMAL_IMPROVEMENT_PROPOSAL.md` — ~130 hours, 4 weeks minimal repair path
- `RZ-001_ROOM_ZERO_SECTOR_OPERATIONS_REPORT_2026-12-14.md` — 4 of 5 sectors have native C++; Monitus source missing
- `SECTOR2_COMPLETE_DISCOVERY_INVENTORY.md` — 27 Sector 2 implementations across 4 divisions, 3 architectural generations

**All deliverables:**
- FM-004-A — Downloads Engineering Source Register
- FM-004-B — Existing Build Reality Assessment
- FM-004-C — Three or More Build Alternatives
- FM-004-D — Performance and Resource Comparison
- FM-004-E — Recommended Upgraded Architecture
- FM-004-F — Native Build and Integration Blueprint
- FM-004-G — Minimal Working Prototype Specification
- FM-004-H — Migration, Risk and Recovery Plan
- FM-004-I — Founder Decision Brief (this document)

---

## 3. Existing Build Reality (FM-004-B)

**Strengths (verified, working):**
- C++ PEU core builds 100%; 11 static libraries
- LawGic Room 2 Judge: 91/91 tests pass
- Real PTY terminal (operator_shell_python, 20/20 tests)
- Command Deck on port 8770 (token-authenticated API)
- FLOW-ZONE-001 correlation engine: 8/8 interaction paths completed
- RZ-002 Universal Expansion Portal on port 8082 (all endpoints tested)

**Critical weaknesses (verified in source):**
- Python JudgeServer is sole Green Light issuer; TEST_MODE bypasses ALL crypto (BP-001)
- Hardcoded SECRET_KEY in Python source (BP-002)
- World-writable sockets 0666 (BP-003, BP-004)
- JudgeBridge not wired in daemon (BP-005)
- ERM mock fallback returns PASS (BP-009) — **fail-open**
- No replay protection anywhere (BP-016, BP-017, BP-018)
- D3 ExecutorNode verifies XOR not HMAC (BP-021) — Dual Lock broken
- 4/7 PEU benchmarks fail with 100% crypto failures

**Classification:** Strong C++ foundation, broken Python authority path.

---

## 4. Build Alternatives Compared (FM-004-C / FM-004-D)

| Alternative | Description | Composite Score | Security (8 max) | Best For |
|-------------|-------------|-----------------|------------------|----------|
| **A — Native C++/Unix** (RECOMMENDED) | Single C++20 daemon, no Python in authority path, AF_UNIX IPC | ~4.4/5 | 8/8 | Single-operator workstation; sovereign authority |
| B — Hybrid Native | C++ core + Python restricted to read-only tooling | ~4.3/5 | 8/8 | If Python research tooling is a hard requirement |
| C — Optimized Existing | Preserve existing, fix duplication, migrate authority | ~3.0/5 | 2/8 | NOT recommended — preserves broken Python path |
| D — Federated Multi-Daemon | 5 independent sector daemons | ~4.0/5 | 8/8 | Future; too complex for current scope |

**Key measurements (actual, from FM-002 benchmark + PEU baseline):**
- Test suite: 1.3364s baseline / 1.1867s optimized; 74 passed / 9 failed (pre-existing)
- Mission startup: 158.49ms (Python DeckConfig import proxy)
- Failure recovery: 0.01ms (in-memory)
- RAM baseline: 12.93MB (benchmark process only)
- PEU mint throughput: 328,321 ops/sec (below 700k target); verify throughput 1,410,429 ops/sec but 100% crypto failures

**Caveat:** Benchmarks ran on AMD EPYC Debug -O0, not the actual ARM64 target. Must re-measure on target hardware.

---

## 5. Recommended Architecture (FM-004-E)

**Alternative A — Native C++/Unix Architecture**

Single-process `sovereign_daemon` (C++20) containing:
- Room 2 LawGic Judge (sole Green Light issuer, native C++)
- ERM (cumulative evidence scoring, threshold 0.75)
- Green Light Trigger + Buzzkill (enforcement only on valid warrant+GL)
- TokenEngine (HMAC-SHA256), UndisputedCoin, ScrambleBoot
- PredatorGate (replay protection, strike/rate limiting)
- 8CV Engine (0.27s tick, sector health)
- AI Access Control (DENY ALL default; AI never authorizes execution)
- Execution Console (FORGE→VERIFY pipeline, under Green Light)
- Justice Log (HMAC session key, tamper-evident)
- Unix IPC server (AF_UNIX, 0600 sockets, HMAC-SHA256 frames, nonce store)

**Invariants preserved:**
- AI assists; operator commands (AI Access Control DENY ALL)
- Room 2 / Justice Py remains sole Green Light authority
- Sovereign PEU read-only and fail-closed
- AI never authorizes execution
- No direct PLC or actuator control
- Historical FC-FLOW and 8CV implementations preserved
- Proposal vs. verified distinction maintained
- Founder approval required for architectural changes

---

## 6. Migration Plan (FM-004-H)

**4 phases over ~6 weeks:**

| Phase | Activity | EST | Founder approval |
|-------|----------|-----|------------------|
| 0 | Reconnaissance (complete) | — | — |
| 1 | D1 Authority Restoration (8 P0 fixes: wire JudgeBridge, remove ERM mock, remove TEST_MODE, rotate key, fix sockets, wire rooms) | ~1 week | Yes |
| 2 | D4 Enforcement Activation (remove ERM stub, wire real components) | ~1 week | Yes |
| 3 | Native C++ Authority Migration (LawGic + ERM to C++, replay protection, HMAC justice log, cutover) | ~2-3 weeks | Yes |
| 4 | Decommission Python Authority (stop Python servers, remove dependencies) | ~1-2 days | Yes |

**Rollback:** Python JudgeServer / ERM Server kept as fallback until C++ validated for 1 week. Rollback = process restarts only (< 10 min), no data loss.

**Risk tolerance:** No cutover to Phase 3 until native LawGic and ERM match Python on property-based tests (>99.9% parity) and fail-closed tests pass (zero fail-open).

---

## 7. Minimal Working Prototype (FM-004-G)

**Vertical slice** — demonstrates the architecture without AI models or external credits:
- `sovereign_daemon` (native C++20, Release build)
- LawGic issue_ruling/warrant/green_light
- TokenEngine HMAC-SHA256
- PredatorGate nonce store + rate limit
- 8CV 0.27s tick
- Access Control DENY ALL
- Unix IPC (AF_UNIX 0600, HMAC, nonce)
- Justice Log (append-only HMAC)
- `sovereign_shell` (real PTY + IPC client)
- EST effort: ~61 hours (~1.5 weeks, 1 engineer)
- All 12 acceptance criteria (G1-G12) must pass

**No existing files modified.** New directory only.

---

## 8. Decision Requested

The Founder is asked to approve (or reject) the following:

| # | Decision | Description | Approval needed before |
|---|----------|-------------|----------------------|
| D1 | Adopt Alternative A | Native C++/Unix architecture as the upgraded working build target | All subsequent work |
| D2 | Authorize Phase 1 | D1 Authority Restoration (8 P0 fixes to existing files) | Modifying existing source |
| D3 | Authorize Phase 3 | Native LawGic + ERM migration (MIG-001, MIG-002) | Creating native authority code |
| D4 | Authorize cutover | Operator shell to native daemon IPC (Phase 3 Gate 2) | Changing authority path |
| D5 | Authorize Phase 4 | Decommission Python JudgeServer / ERM from authority path | Removing Python processes |

**Recommended:** Approve D1-D5 in sequence, with Gate 2 (native authority parity + fail-closed tests) as the hard stop before D4/D5.

---

## 9. What Is NOT Approved by This Brief

- No files created, modified, deleted, or committed
- No builds performed beyond existing verification
- No commits, pushes, or merges
- No firewall changes or public network exposure
- No credential or enterprise setting changes
- No Python JudgeServer / ERM removal (Phase 4 requires separate approval D5)
- No Monitus or Sector 5 SIT integration (sources missing; deferred)

---

## 10. Next Steps (if approved)

1. **FM-004-G slice build** — Create `sovereign-daemon-slice/`, build in Release, run all 12 acceptance criteria on target ARM64 hardware
2. **Phase 1 P0 fixes** — Wire JudgeBridge, remove ERM mock, remove TEST_MODE, rotate key, fix sockets (with D2 approval)
3. **Phase 3 native migration** — Implement LawGic `issue_ruling()` + C++ ERM, property-based parity tests vs Python (with D3 approval)
4. **Gate 2 review** — Verify native authority parity + fail-closed before cutover (with D4 approval)
5. **Phase 4 decommission** — Stop Python authority servers (with D5 approval)

---

## 11. Deliverable Index

| ID | Filename | Status |
|----|----------|--------|
| FM-004-A | `FM-004-A_Downloads_Engineering_Source_Register.md` | Complete |
| FM-004-B | `FM-004-B_Existing_Build_Reality_Assessment.md` | Complete |
| FM-004-C | `FM-004-C_Build_Alternatives.md` | Complete |
| FM-004-D | `FM-004-D_Performance_Resource_Comparison.md` | Complete |
| FM-004-E | `FM-004-E_Recommended_Upgraded_Architecture.md` | Complete |
| FM-004-F | `FM-004-F_Native_Build_Integration_Blueprint.md` | Complete |
| FM-004-G | `FM-004-G_Minimal_Working_Prototype_Specification.md` | Complete |
| FM-004-H | `FM-004-H_Migration_Risk_Recovery_Plan.md` | Complete |
| FM-004-I | `FM-004-I_Founder_Decision_Brief.md` | Complete (this document) |

All files located at: `/root/FlowStation-CommandCenter/repos/AI-FlowStation/`

---

**End of brief. Awaiting Founder decision on D1-D5.**
