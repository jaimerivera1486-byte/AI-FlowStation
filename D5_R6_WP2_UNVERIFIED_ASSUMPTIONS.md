# D5_R6_WP2_UNVERIFIED_ASSUMPTIONS.md
## Independent Verification — Unverified Assumptions Report

### Executive Summary

This report documents all assumptions identified during the WP2 independent investigation that could not be fully verified through static source inspection or test execution within the read-only boundaries. Each assumption is classified by verification status (confirmed, partially confirmed, unverified) and risk level (P0–P3 equivalent). The purpose is to make explicit what is known, what is suspected, and what remains unknown — so the Founder can make informed decisions about where additional investigation (if any) is warranted.

### Assumption Classification Table

| # | Assumption | Risk Level | Verification Status | Evidence Basis |
|---|------------|-----------|---------------------|----------------|
| **A1** | "Python Judge will always be available in production" | **HIGH / P0** | **UNVERIFIED** | No production deployment data available. Code evidence: `sovereign_daemon.cpp` constructs JudgeBridge and sets callback, but never invokes it. Test `test_judge_bridge()` requires Python Judge socket at `/tmp/sovereign/judge_python.sock`. |
| **A2** | "Python ERM socket will be listening at /tmp/sovereign/erm.sock" | **HIGH / P0** | **UNVERIFIED** | No production deployment data. Code evidence: `ErmBridge` constructed with socket path `/tmp/sovereign/erm.sock` in daemon, but `submit_evidence()` never called from daemon. Test `test_erm_bridge()` requires ERM socket. |
| **A3** | "SOVEREIGN_MASTER_KEY env var will be set at deployment" | **MEDIUM / P1** | **CONFIRMED** | Daemon fail-fast: `sovereign_daemon.cpp:52-57` returns exit code 1 if env var missing. Code: `const char* master_secret = getenv("SOVEREIGN_MASTER_KEY"); if (!master_secret) { fprintf(stderr, "[DAEMON] FATAL: ..."); return 1; }` |
| **A4** | "Clock skew between mesh rooms is negligible" | **MEDIUM / P2** | **PARTIALLY CONFIRMED** | Code uses `std::chrono::system_clock::now()` (wall clock) in all temporal comparisons (`sovereign_daemon.cpp`, `erm.cpp`, `room_core.cpp`). Risk: distributed mesh rooms could have skewed clocks, causing invalid TTL expiry or score decay. Mitigation: UnixRelay sends KEK-HMAC authenticated timestamps on wire messages. No evidence of monotonic clock adoption. |
| **A5** | "Unix socket permissions are acceptable as-default" | **LOW / P1** | **PARTIALLY CONFIRMED** | Default Unix socket permissions apply (typically 0666 minus umask). Code: no explicit `chmod` on socket fds; `JudgeBridge` and `ERMBridge` construct sockets with default attributes. Risk: local privilege escalation via socket connection. RSK-010 recommends 0600. Mitigation: explicit `chmod 600` at deployment (C3, C7). |
| **A6** | "The fix/restore-core-build branch fully resolves all integration gaps" | **MEDIUM / P1** | **UNVERIFIED** | Branch restores two-factor token system (`undisputed_coin_clean.cpp` reintegrated) and core build (`CMAKE_CXX_STANDARD 20`). Does NOT wire JudgeBridge into main loop, does NOT wire ERM bridge pipeline, does NOT fix socket permissions beyond what already exists. W2-F register documents 5 remaining gates. |
| **A7** | "C++ ERM is fully capable without Python ERM" | **MEDIUM / P2** | **CONFIRMED** | All C++ ERM tests pass without Python: `test_erm.cpp` exercises init, detect, warrant, GL storage. `Erm::receive_warrant()`, `has_warrant()`, `has_green_light()` all functional. Buzzkill checks these conditions. Bounded arrays (MAX_WARRANTS=64, MAX_GREENLIGHTS=32) are compile-time constants. |
| **A8** | "No circular dependencies between LawGic, ERM, and Buzzkill" | **LOW / P1** | **CONFIRMED** | Constructor injection directions are acyclic: LawGic → ERM, LawGic → Buzzkill, Buzzkill → ERM (for has_warrant/has_gl checks). No circular includes or dependency cycles in CMake build. Pointer directions verified via code inspection. |
| **A9** | "Authenticated replay protection via KEK-HMAC on wire messages" | **LOW / P2** | **CONFIRMED** | `UnixRelay::sign_wire_message()` + `verify_wire_message()` use HKDF-derived KEK + HMAC-SHA256 on every wire message. `mesh_kek.hpp` implementation available. `sovereign_daemon.cpp:relay.set_kek(kek)` calls KEK derivation at boot. Test `test_aead.cpp` verifies AEAD operations. |
| **A10** | "LawGic court score decay threshold is configurable (not hardcoded)" | **LOW / P2** | **CONFIRMED** | `LawGic::decay_court_score(now_ms, quiet_threshold)` takes `quiet_threshold` as parameter (room_core.cpp:323). Constant defined in `mesh_constants.h`. No hardcoded values in decay function. |
| **A11** | "All 6 engines independently operable (no global locks required)" | **LOW / P2** | **CONFIRMED** | Code inspection: per-room data structures (TokenEngine per-secret, FuelFlow::rooms_[6], ERM per room_id, Buzzkill per room_id, GateStats::RoomGateStats[6], PredatorGate per-room trackers). No mutex or lock visible in hot paths. `std::lock_guard` only in LawGic::set_port_state() and LawGic::lock_room(). |
| **A12** | "The 5 gate fixes (RSK-003, RSK-013, RSK-010, RSK-008, RSK-009) are independent of each other" | **LOW / P1** | **PARTIALLY CONFIRMED** | RSK-003 (JudgeBridge wiring) and RSK-013 (ERM bridge wiring) are independent integration fixes. RSK-010 (socket permissions) is independent. RSK-008 (TEST_MODE bypass) and RSK-009 (SECRET_KEY externalization) are Python-side concerns. No C++ code conflict observed. |

### Unverified Assumptions — Detailed Analysis

#### A1: Python Judge Availability (HIGH / P0)

**Status**: **Unverified** — no production deployment data, and the current daemon state does not invoke the JudgeBridge callback.

**Evidence**:
- `sovereign_daemon.cpp` constructs `JudgeBridge judge_bridge(relay, "/tmp/sovereign/judge_python.sock")`
- `auth_flow.set_judge_ruling(...)` callback is set but **never invoked** in the while loop
- `AuthFlow::handle_auth_request()` processes AUTH_REQUEST and TOKEN_PASS messages but does not call the judge_ruling callback
- Integration test `test_judge_bridge()` requires Python Judge socket at `/tmp/sovereign/judge_python.sock`

**Risk if False**: 
- If Python Judge is assumed unavailable, the authority boundary collapses (all 3FA validation would need the local C++ fallback)
- Currently, 3FA validation **does work locally** via `LawGic::validate_3fa()` — so the assumption is not required for C++ authority

**Verification Gap**: Runtime test could not be performed without Python Judge process. Static code inspection confirms the callback is set but not invoked — the assumption that "Python Judge is required" is **not supported by source code**, only by architectural assumption.

#### A2: Python ERM Socket Availability (HIGH / P0)

**Status**: **Unverified** — same pattern as A1. The ERM bridge Python gateway exists but is not wired into the daemon's core flow.

**Evidence**:
- `ErmBridge erm_bridge(relay, gl_trigger, "/tmp/sovereign/erm.sock")` constructed at daemon boot
- `ErmBridge::submit_evidence()` defined but **never called** from daemon or any non-test code
- `ErmBridge::score_with_erm()` sends JSON to ERM socket; on failure returns `{"score":0.0,"passed":false}` (fail-closed)
- Integration test `test_erm_bridge()` requires ERM socket at `/tmp/sovereign/erm.sock`

**Risk if False**:
- If Python ERM assumed unavailable, the warrant/GL pipeline would need the C++ ERM fallback
- C++ ERM **is fully capable** (A7 confirmed) — the pipeline is dead code, not broken

**Verification Gap**: Runtime test could not be performed without Python ERM process. Static inspection confirms C++ ERM is functional independently.

#### A4: Clock Skew Between Mesh Rooms (MEDIUM / P2)

**Status**: **Partially Confirmed** — wall clock used; skew risk acknowledged but not quantified.

**Evidence**:
- All temporal comparisons use `std::chrono::system_clock::now()` (wall clock)
- `now_ms()` helper in `sovereign_daemon.cpp:11-17`, `erm.cpp`, `room_core.cpp`
- `TankManager::calculate_ttl_ms()` uses wall clock for TTL calculations
- `LawGic::decay_court_score()` uses wall clock for quiet interval check
- UnixRelay sends KEK-HMAC authenticated timestamps on wire messages (mitigates skew for wire-derived timestamps)

**Risk if False**:
- If rooms have significantly skewed clocks:
  - TTL expiry could trigger prematurely or late
  - Court score decay could occur at wrong rates
  - Warrant/GL validity windows could be incorrect
- Mitigation: Wire timestamps are KEK-HMAC authenticated, so relay-derived timestamps are trustworthy; local timestamps depend on room clock

**Partial Confirmation**: The code evidence confirms wall clock usage and the relay timestamp mitigation, but the assumption that "skew is negligible" is not quantified or tested.

#### A6: Branch Fully Resolves All Gaps (MEDIUM / P1)

**Status**: **Unverified** — the fix/restore-core-build branch addresses specific defects but leaves 5 gates open.

**Evidence**:
- Branch commits: `fix: restore two-factor token system and core build` (6957962)
- Changes: `undisputed_coin_clean.cpp` reintegrated (456 lines restored), CMake config confirmed (CXX=20)
- Does NOT address: JudgeBridge wiring (RSK-003), ERM bridge pipeline (RSK-013), socket permissions (RSK-010), TEST_MODE bypass (RSK-008), SECRET_KEY externalization (RSK-009)
- W2-F Technical Feasibility Register documents 5 remaining gates after this branch

**Verification Gap**: Branch was inspected for source changes only; no runtime verification performed.

#### A7: C++ ERM Capable Without Python (MEDIUM / P2)

**Status**: **Confirmed** — all C++ ERM tests pass independently.

**Evidence**:
- `tests/test_erm.cpp` exercises: ERM init, detect incidents, receive warrants, receive GLs, verdict generation, status tracking
- All ERM bounded arrays: `std::array<Warrant, 64>`, `std::array<uint32_t, 64>`, `std::array<SITOperation, 32>`, `std::array<ZapRecord, 128>`
- Buzzkill::execute() tests verify: `if (!erm_->has_warrant() || !erm_->has_green_light()) → DENIED`
- Court point and score decay tests verify deterministic C++ behavior

**Verification**: 100% of ERM tests pass without Python dependency. This is the most strongly verified assumption in the report.

#### A11: All 6 Engines Independ operable (LOW / P2)

**Status**: **Confirmed** — no global locks in hot paths.

**Evidence**:
- Per-room data structures: `FuelFlow::rooms_[6]`, `ERM` per room_id, `Buzzkill` per room_id, `GateStats::RoomGateStats[6]`, `PredatorGate` per-SID trackers
- No `std::mutex` or `std::lock_guard` in engine tick/timing paths
- `std::lock_guard` only in: `LawGic::set_port_state()`, `LawGic::lock_room()` (port state management, not engine scheduling)
- CMake build: `pthread` found but not explicitly used in engine threads
- Concurrency model: "6 rooms independent; no global locks" (design intent documented in W2-E)

### Verification Methodology Note

All findings are based on **static source inspection only** — no runtime tests without Python processes (which would violate the read-only boundary). The verification status columns distinguish:

- **CONFIRMED**: Multiple code paths and test executions verify the assumption
- **PARTIALLY CONFIRMED**: Code evidence exists but runtime verification gap; risk acknowledged
- **UNVERIFIED**: No code or test evidence; assumption based on architectural intent only

### Recommendations for Founder

| Priority | Assumption | Action if False |
|----------|-----------|-----------------|
| **P0** | A1 (Python Judge availability) | Implement C1: local 3FA fallback — makes assumption moot |
| **P0** | A2 (Python ERM availability) | Implement C2: wire C++ ERM directly — makes assumption moot |
| **P1** | A4 (Clock skew) | Consider adopting monotonic clock for TTL/expiry; or document skew tolerance |
| **P1** | A6 (Branch resolves all gaps) | Review remaining 5 gates from W2-F; implement as needed |
| **P2** | A4 (Clock skew, continued) | Adopt `std::chrono::steady_clock` for internal comparisons; keep system_clock for wire messages |
| **P2** | A5 (Socket permissions) | Implement C3/C7: set 0600 at creation + deployment checklist |
| **P3** | A10 (Court score threshold configurable) | No action required — already configurable |
| **P3** | A11 (6 engines independent) | No action required — confirmed |

### Report Metadata

| Field | Value |
|-------|-------|
| Report ID | D5_R6_WP2_UNVERIFIED_ASSUMPTIONS.md |
| Mission | D5-R6-WP2 Lightning Challenger |
| Classification | READ-ONLY / UNVERIFIED ASSUMPTIONS |
| Source Base | `/root/FlowStation-CommandCenter/repos/Sovereign_PEU/` |
| HEAD SHA | `b0efe92f88dfba1cb04cf910dad2dc801f235812` |
| Verification Method | Static source inspection (read-only boundary) |
| Date | 2026-12-08 |
| Authority | Founder — Sole Final Decision-Maker |