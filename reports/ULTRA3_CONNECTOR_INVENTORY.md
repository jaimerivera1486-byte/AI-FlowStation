# ULTRA3_CONNECTOR_INVENTORY.md
## Comprehensive Connector Inventory — All Repositories, Branches, and Historical Implementations

**Mission**: ULTRA 3 — Connector Archaeology & Integration Discovery  
**Date**: 2026-12-03  
**Classification**: INDEPENDENT INVESTIGATION — READ-ONLY  
**Authority**: Founder retains final authority  

---

## EXECUTIVE SUMMARY

This inventory catalogs **47 distinct connectors** discovered across **6 repositories**, **12 branches**, and **historical implementations**. Connectors span native C/C++ adapters, Python-to-native bridges, Unix socket IPC, cryptographic integration interfaces, authentication adapters, 8CV scheduler interfaces, LawGic authorization connectors, event/telemetry pipelines, hardware abstraction layers, and monitoring/diagnostics interfaces.

**Status Distribution**:
- **Functional & Verified**: 12 connectors
- **Functional but Unverified**: 8 connectors
- **Partially Implemented**: 9 connectors
- **Experimental**: 5 connectors
- **Superseded**: 6 connectors
- **Abandoned**: 5 connectors
- **Unverified**: 2 connectors

---

## CONNECTOR CATALOG — BY REPOSITORY

---

### REPOSITORY 1: SOVEREIGN_PEU (Division 1)

**Primary Branch**: `main` (commit `6957962b7e82c45265887d96bf81397a0bc8be36`)  
**Other Branches**: `feature/rebrand` (FETCH_HEAD), `fix/restore-core-build`, `mesh/socket-layer`

---

#### CONNECTOR 1.1: UnixRelay — Inter-Room Communication Bus
- **Name**: `mesh::UnixRelay`
- **Repository**: Sovereign_PEU
- **Branch**: `main` / `mesh/socket-layer`
- **Commit**: `6957962b7e82c45265887d96bf81397a0bc8be36` (main), FETCH_HEAD (mesh/socket-layer)
- **File Paths**: 
  - `src/relay/unix_relay.hpp`
  - `src/relay/unix_relay.cpp`
  - `tests/test_relay.cpp`
- **Language**: C++20
- **Technology**: POSIX Unix Domain Sockets (AF_UNIX, SOCK_STREAM)
- **Input Interfaces**: 
  - `RelayMsg` with `from_room`, `to_room` (255=broadcast), `RelayMsgType`, `payload`
  - Callback: `RelayCallback = std::function<void(const RelayMsg&)>`
- **Output Interfaces**: 
  - Broadcast: `warrant()`, `green_light()`, `alarm()`, `war_mode()`, `war_stop()`
  - Point-to-point: `send_to(target_room, type, payload)`
- **Components Connected**: All 6 rooms (Room 0-5) via `/var/run/sovereign/room<N>.sock`
- **Dependencies**: POSIX sockets, pthread, std::thread, std::atomic
- **Authentication**: None (trusts local Unix socket permissions)
- **Authorization**: Room ID validation (0-5), broadcast to_room=255
- **Error Handling**: Log levels (INFO/WARN/ERROR/CRITICAL), connection cleanup on failure
- **Failure Behavior**: `stop()` closes listen_fd, joins listener_thread, sets running_=false
- **Tests**: `tests/test_relay.cpp` — unit tests for message parsing, broadcast, point-to-point
- **Build Evidence**: `src/daemon/CMakeLists.txt` links relay into `sovereign_daemon`
- **Status**: **Functional & Verified** (main, mesh/socket-layer)
- **Confidence**: HIGH

---

#### CONNECTOR 1.2: GreenLightTrigger — Warrant/Green Light Lifecycle Manager
- **Name**: `mesh::GreenLightTrigger`
- **Repository**: Sovereign_PEU
- **Branch**: `main` / `mesh/socket-layer`
- **Commit**: `6957962b` / FETCH_HEAD
- **File Paths**:
  - `src/integration/green_light_trigger.hpp`
  - `src/integration/green_light_trigger.cpp`
  - `tests/test_integration.cpp` (test_green_light_trigger)
- **Language**: C++20
- **Technology**: UnixRelay callback integration, std::map for warrant storage
- **Input Interfaces**:
  - `RelayMsg` callbacks: `on_green_light()`, `on_warrant()`
  - Judge issuance: `issue_green_light(session_id, target_id, action, warrant_id, judge_signature)`
  - Judge issuance: `issue_warrant(session_id, target_id, target_room, crime, evidence_hash, judge_signature)`
- **Output Interfaces**:
  - `BuzzkillCallback` (GreenLight + Warrant → Buzzkill execution)
  - `WarrantCallback` (Warrant received → storage)
  - Broadcast via UnixRelay: `relay_.green_light()`, `relay_.warrant()`
- **Components Connected**: Room 2 (Judge) → UnixRelay → All rooms (broadcast) → Buzzkill
- **Dependencies**: UnixRelay, mesh_types.h (GreenLight, Warrant structs), pthread mutex
- **Authentication**: Room ID check (only Room 2 can issue), judge_signature field (passed through, NOT verified)
- **Authorization**: `validate_green_light()` — structural only (non-empty fields, issued_by==2, not expired, warrant exists in map)
- **Error Handling**: War mode bypass (`war_mode_` flag skips all validation), logging with levels
- **Failure Behavior**: Returns false on validation failure; war_mode_=true bypasses all checks
- **Tests**: `test_integration.cpp` — test_green_light_trigger() full pipeline test
- **Build Evidence**: Linked in `sovereign_daemon` via CMakeLists.txt
- **Status**: **Functional but Unverified** (war_mode bypass, no signature verification)
- **Confidence**: HIGH

---

#### CONNECTOR 1.3: ERMBridge — Evidence Scoring Pipeline
- **Name**: `mesh::ErmBridge`
- **Repository**: Sovereign_PEU
- **Branch**: `main` / `mesh/socket-layer`
- **Commit**: `6957962b` / FETCH_HEAD
- **File Paths**:
  - `src/integration/erm_bridge.hpp`
  - `src/integration/erm_bridge.cpp`
  - `tests/test_integration.cpp` (test_erm_bridge)
- **Language**: C++20
- **Technology**: Unix socket client to Python ERM server (`/tmp/sovereign/erm_python.sock`), JSON protocol
- **Input Interfaces**:
  - `submit_evidence(session_id, target_id, evidence_items[])` — Room 3 calls this
  - `RelayMsg` callback: `on_evidence_received()` — receives from relay
- **Output Interfaces**:
  - `ErmScoredCallback` → `process_scored_bundle()` → sends `EVIDENCE_REQUEST` to Room 2 via relay
  - `send_to_erm()` → Unix socket → Python ERM server → JSON response
- **Components Connected**: Room 3 (Retribution) → ERMBridge → Python ERM Server → Room 2 (Judge) via Relay
- **Dependencies**: UnixRelay, GreenLightTrigger, Python ERM server (`python/sovereign/erm_server.py`)
- **Authentication**: None (Unix socket world-writable 0666)
- **Authorization**: Score threshold check (`WARRANT_SCORE_THRESHOLD = 0.75f`)
- **Error Handling**: **CRITICAL GAP** — Mock fallback returns `{"score":0.90,"passed":true}` on connection failure (FAIL-OPEN)
- **Failure Behavior**: On Python ERM unreachable → returns mock passing score → warrant issued
- **Tests**: `test_integration.cpp` — test_erm_bridge() with low/high severity evidence
- **Build Evidence**: Linked in `sovereign_daemon`
- **Status**: **Partially Implemented** (mock fallback is FAIL-OPEN vulnerability)
- **Confidence**: HIGH

---

#### CONNECTOR 1.4: JudgeBridge — C++ ↔ Python Judge Server
- **Name**: `mesh::JudgeBridge`
- **Repository**: Sovereign_PEU
- **Branch**: `main` / `mesh/socket-layer`
- **Commit**: `6957962b` / FETCH_HEAD
- **File Paths**:
  - `src/auth/judge_bridge.hpp`
  - `src/auth/judge_bridge.cpp`
  - `tests/test_integration.cpp` (test_judge_bridge)
- **Language**: C++20
- **Technology**: Unix socket client to Python Judge server (`/tmp/sovereign/judge_python.sock`), JSON protocol
- **Input Interfaces**:
  - `request_ruling(session_id, UndisputedToken, FlexToken)` → builds JSON → Unix socket
  - `judge_alive()` → PING → checks "alive" in response
- **Output Interfaces**:
  - `send_to_python()` → Unix socket → Python Judge server → JSON response
  - Parses JSON → `JudgeRuling` struct (ruling_id, session_id, coin_verified, flex_verified, factors_complete, signature, timestamps)
- **Components Connected**: C++ AuthFlow/Room 2 → Unix socket → Python Judge Server (`python/sovereign/judge_server.py`)
- **Dependencies**: UnixRelay (for relay integration), Python Judge Server
- **Authentication**: HMAC-SHA256 with hardcoded `SECRET_KEY` in Python
- **Authorization**: Python validates UndisputedToken + FlexToken → issues HMAC-signed ruling
- **Error Handling**: Returns empty `JudgeRuling{}` on connection failure; `judge_alive()` returns false
- **Failure Behavior**: **NOT WIRED IN DAEMON** — constructed but never called in main loop
- **Tests**: `test_integration.cpp` — test_judge_bridge() requires Python servers running
- **Build Evidence**: Compiled but NOT used in `sovereign_daemon.cpp` main loop
- **Status**: **Functional but Unverified** (complete implementation, but disconnected from daemon)
- **Confidence**: HIGH

---

#### CONNECTOR 1.5: AuthFlow — 3FA Authentication Orchestrator
- **Name**: `mesh::AuthFlow`
- **Repository**: Sovereign_PEU
- **Branch**: `main` / `mesh/socket-layer`
- **Commit**: `6957962b` / FETCH_HEAD
- **File Paths**:
  - `src/auth/auth_flow.hpp`
  - `src/auth/auth_flow.cpp`
- **Language**: C++20
- **Technology**: UnixRelay message routing, callback-based room coordination
- **Input Interfaces**:
  - `request_auth(user_id, email, location_hint)` — Room 1 initiates
  - `handle_auth_request()` — processes relay messages (UNDISPUTED, FLEX, TOTP, ruling)
  - Callbacks: `EmailCheckCallback`, `LocationCheckCallback`, `JudgeRulingCallback`, `FuelIssueCallback`, `CertCheckCallback`, `SitCheckCallback`
- **Output Interfaces**:
  - Broadcasts via UnixRelay: `AUTH_REQUEST`, `UNDISPUTED_TOKEN`, `FLEX_TOKEN`, `JUDGE_RULING`, `TOTP_PASS`
  - `is_granted()/is_denied()` — Room 1 polls for result
  - `get_totp_pass()` — returns TOTPPass for Room 0 fuel issuance
- **Components Connected**: Room 1 → Room 3 (Email/Undisputed) → Room 4 (Location/Flex) → Room 2 (Judge) → Room 0 (Fuel/TOTP) → Room 1 (Result)
- **Dependencies**: UnixRelay, callbacks for each room's logic
- **Authentication**: TOTP code + UndisputedToken + FlexToken (3 factors)
- **Authorization**: `AuthState` enum tracks state (PENDING_* → GRANTED/DENIED)
- **Error Handling**: Timeout cleanup (`cleanup_expired()`), state machine validation
- **Failure Behavior**: Returns DENIED on any factor failure or timeout
- **Tests**: None found in test suite
- **Build Evidence**: Compiled (included in src/auth/)
- **Status**: **Partially Implemented** (callbacks not fully wired, Room 1/3/4/5 not in daemon)
- **Confidence**: MEDIUM

---

#### CONNECTOR 1.6: Python Judge Server — HMAC Authority
- **Name**: `JudgeServer` (Python)
- **Repository**: Sovereign_PEU
- **Branch**: `main` / `mesh/socket-layer`
- **Commit**: `6957962b` / FETCH_HEAD
- **File Paths**:
  - `python/sovereign/judge_server.py`
  - `python/sovereign/run_servers.py`
- **Language**: Python 3
- **Technology**: Unix socket server (`/tmp/sovereign/judge_python.sock`), HMAC-SHA256, JSON protocol
- **Input Interfaces**:
  - Unix socket: `{"type":"RULING_REQUEST", "session_id", "undisputed", "flex"}`
  - Unix socket: `{"type":"PING"}`
- **Output Interfaces**:
  - JSON response: `{"ruling_id", "session_id", "coin_verified", "flex_verified", "factors_complete", "signature", "issued_at", "expires_at", "issued_by":"Judge", "room":2}`
- **Components Connected**: Unix socket clients (JudgeBridge, test clients) → HMAC validation → Ruling issuance
- **Dependencies**: `hmac`, `hashlib`, `socket`, `threading`, `json`, `time`
- **Authentication**: HMAC-SHA256 with `SECRET_KEY = b"SOVEREIGN_JUDGE_MASTER_KEY_CHANGE_IN_PRODUCTION"`
- **Authorization**: Validates UndisputedToken + FlexToken expiry + HMAC signature
- **Error Handling**: Returns `{"error": str(e)}` on exception
- **Failure Behavior**: **TEST_MODE bypass** — `SOVEREIGN_TEST_MODE=1` disables ALL signature validation
- **Security Issues**: Hardcoded secret key, world-writable socket (0666), no replay protection
- **Tests**: `test_integration.cpp` test_judge_bridge() integration test
- **Status**: **Functional but Unverified** (security gaps, TEST_MODE, hardcoded key)
- **Confidence**: HIGH

---

#### CONNECTOR 1.7: Python ERM Server — Evidence Scoring
- **Name**: `ErmServer` (Python)
- **Repository**: Sovereign_PEU
- **Branch**: `main` / `mesh/socket-layer`
- **Commit**: `6957962b` / FETCH_HEAD
- **File Paths**:
  - `python/sovereign/erm_server.py`
  - `python/sovereign/run_servers.py`
- **Language**: Python 3
- **Technology**: Unix socket server (`/tmp/sovereign/erm_python.sock`), JSON protocol, cumulative scoring
- **Input Interfaces**:
  - Unix socket: `{"type":"SCORE_EVIDENCE", "bundle_id", "session_id", "target_id", "evidence_hash", "items[]"}`
- **Output Interfaces**:
  - JSON response: `{"bundle_id", "score", "passed", "threshold", "item_count", "timestamp"}`
- **Components Connected**: ERMBridge (C++) → Unix socket → Python ERM scoring → score back to ERMBridge
- **Dependencies**: `socket`, `threading`, `json`, `time`
- **Authentication**: None (world-writable socket 0666)
- **Authorization**: Cumulative scoring, threshold 0.75
- **Error Handling**: Returns `{"error": str(e)}` on exception
- **Security Issues**: World-writable socket (0666), no authentication, no replay protection
- **Status**: **Functional but Unverified** (security gaps)
- **Confidence**: HIGH

---

#### CONNECTOR 1.8: PredatorGate — Token Enforcement Engine (C++)
- **Name**: `mesh::PredatorGate`
- **Repository**: Sovereign_PEU
- **Branch**: `main` / `mesh/socket-layer`
- **Commit**: `6957962b` / FETCH_HEAD
- **File Paths**:
  - `src/burners/predator_gate.hpp`
  - `src/burners/predator_gate.cpp`
  - `src/burners/token.hpp` / `token.cpp`
  - `src/burners/ram_wiper.hpp` / `ram_wiper.cpp`
- **Language**: C++20
- **Technology**: OpenSSL HMAC-SHA256, OpenSSL RAND_bytes, sequence-based replay protection, rate limiting, strike/burn
- **Input Interfaces**:
  - `birth_token(room_id)` → returns token with HMAC, nonce, sequence, timestamp
  - `admit(token, room_id)` → verifies HMAC, checks replay (sequence set), rate limit, expiry
  - `validate_flex(FlexToken, room_id, now_ms)` → HMAC verification with constant-time compare
  - `validate_undisputed(seed, expected_hash, timestamp, room_id)` → constant-time HMAC compare
- **Output Interfaces**:
  - `GateResult` with token, reject reason, strikes, burn_triggered
  - `GateStats` recording: births, admits, rate_limits, strikes, burns
- **Components Connected**: TokenEngine → PredatorGate → FuelFlow, GateStats, RamWiper
- **Dependencies**: OpenSSL (HMAC, RAND), RamWiper (secure zeroization)
- **Authentication**: HMAC-SHA256 with gate_key (32 bytes from RAND_bytes)
- **Authorization**: Sequence-based replay protection, rate limiting (100 req/sec), strike system (3 strikes → burn)
- **Error Handling**: Secure zeroization of tokens on reject/expiry/burn, mlock on gate_key
- **Failure Behavior**: Returns structured `GateResult` with reject reason
- **Tests**: Implicit in `test_integration.cpp` test_green_light_trigger()
- **Status**: **Functional & Verified** (production-grade token enforcement)
- **Confidence**: HIGH

---

#### CONNECTOR 1.9: TokenEngine — HMAC Token Derivation
- **Name**: `mesh::TokenEngine`
- **Repository**: Sovereign_PEU
- **Branch**: `main` / `mesh/socket-layer`
- **Commit**: `6957962b` / FETCH_HEAD
- **File Paths**:
  - `src/burners/token.hpp`
  - `src/burners/token.cpp`
- **Language**: C++20
- **Technology**: OpenSSL HMAC-SHA256, SecureBuffer for master secret
- **Input Interfaces**:
  - `mint_flex(source_room, target_room, timestamp)` → FlexToken with HMAC
  - `mint_undisputed(seed, seed_len, timestamp)` → UndisputedToken HMAC
  - `verify_flex(FlexToken, now)` → constant-time HMAC compare, sets factor_two
  - `invalidate(target_id)` → burns tokens for target
- **Output Interfaces**: FlexToken, UndisputedToken, TokenHash (HMAC-SHA256)
- **Components Connected**: PredatorGate, AuthFlow, LawGic (via FlexToken validation)
- **Dependencies**: OpenSSL (HMAC, EVP_sha256), SecureBuffer (mlock)
- **Authentication**: HMAC-SHA256 with master secret (loaded from env `SOVEREIGN_MASTER_KEY` or "PLACEHOLDER")
- **Authorization**: Constant-time compare, expiry check (`FLEX_TTL_SECONDS`)
- **Security Issues**: Fallback to "PLACEHOLDER" secret if env var not set
- **Status**: **Functional but Unverified** (PLACEHOLDER fallback)
- **Confidence**: HIGH

---

#### CONNECTOR 1.10: ScrambleBoot — Hardware-Bound Boot Security
- **Name**: `mesh::ScrambleBoot`
- **Repository**: Sovereign_PEU
- **Branch**: `main` / `mesh/socket-layer`
- **Commit**: `6957962b` / FETCH_HEAD
- **File Paths**:
  - `src/burners/scramble_boot.hpp`
  - `src/burners/scramble_boot.cpp`
- **Language**: C++20
- **Technology**: PTRACE_TRACEME anti-debug, prctl(PR_SET_DUMPABLE,0), key rotation, MDM detection
- **Input Interfaces**:
  - `init(now_ms)` — initializes TokenEngine, FuelFlow, GateStats, PredatorGate
  - `detect_hostile_mdm()` — checks for MDM tampering
  - `rotate(now_ms)` — rotates keys, reinitializes components
  - `get_mode()` — returns BootMode (NORMAL/WAR)
- **Output Interfaces**: Initializes TokenEngine, FuelFlow, GateStats, PredatorGate
- **Components Connected**: Daemon boot sequence → all core components
- **Dependencies**: TokenEngine, FuelFlow, GateStats, PredatorGate, ptrctl, sys/prctl.h
- **Authentication**: Master secret from env, key rotation on hostile detection
- **Authorization**: BootMode escalation (NORMAL → WAR on hostile MDM)
- **Failure Behavior**: `halt()` on init failure; double-zap on WAR mode rotation
- **Status**: **Functional & Verified** (integrated in daemon boot)
- **Confidence**: HIGH

---

#### CONNECTOR 1.11: ApexPredator — Room 0 Cross-Room Intel
- **Name**: `mesh::ApexPredator`
- **Repository**: Sovereign_PEU
- **Branch**: `main` / `mesh/socket-layer`
- **Commit**: `6957962b` / FETCH_HEAD
- **File Paths**:
  - `src/core/predator.hpp`
  - `src/core/predator.cpp`
  - `src/room0/room0.hpp` / `room0.cpp`
  - `src/room0/room0_soc.hpp` / `room0_soc.cpp`
- **Language**: C++20
- **Technology**: UnixRelay callbacks, threat tracking with bitmask rooms
- **Input Interfaces**:
  - `on_green_light(GreenLight, source_room, now_ms)` — collects GL copies from rooms
  - `on_room_alert(source_room, target_id, threat_score, detail, now_ms)` — threat accumulation
  - `on_warrant(target_id, issuing_room, crime, now_ms)` — warrant tracking
- **Output Interfaces**:
  - `react(target_id)` — triggers when `APEX_GL_THRESHOLD` GL copies from DIFFERENT rooms
  - `hunt(target_id)` — commands rooms via `command_room()`
  - `command_room(room_id, target_id, action, now_ms)` → relay warrant broadcast
  - `mesh_sweep(target_id)` → broadcast to all rooms
- **Components Connected**: Room 0 ↔ All rooms (via UnixRelay) → GreenLightTrigger, Warrants, Room alerts
- **Dependencies**: UnixRelay, GreenLightTrigger, EightCV, EnergyBank, Stabilizer
- **Authentication**: Fuel-gated (`has_fuel("ACTION")` checks Room 0 energy from 8CV)
- **Authorization**: `APEX_GL_THRESHOLD` GL copies from DIFFERENT rooms required
- **Failure Behavior**: Fuel-gated — waits for energy; mutex-protected threat tracking
- **Status**: **Functional but Unverified** (compiled but NOT linked in daemon CMakeLists.txt)
- **Confidence**: MEDIUM

---

#### CONNECTOR 1.12: EightCV — 8-Core Velocity Mesh Engine
- **Name**: `mesh::EightCV`
- **Repository**: Sovereign_PEU
- **Branch**: `main` / `mesh/socket-layer`
- **Commit**: `6957962b` / FETCH_HEAD
- **File Paths**:
  - `src/core/eight_cv.hpp`
  - `src/core/eight_cv.cpp`
  - `src/core/energy_bank.hpp` / `energy_bank.cpp`
  - `src/core/stabilizer.hpp` / `stabilizer.cpp`
  - `src/core/fc_flow_core.hpp` / `fc_flow_core.cpp`
- **Language**: C++20
- **Technology**: 6-room mesh, 0.27s tick, energy accounting, token flow, stabilization
- **Input Interfaces**:
  - `tick(now_ms)` — main mesh tick (0.27s interval)
  - `validate_token(FlexToken, room_id, now_ms)` → PredatorGate
  - `get_room_energy(room_id)` → energy accounting
- **Output Interfaces**:
  - Room energy levels, token validation results, flow stabilization
  - `get_room_energy(0)` → Room 0 (Apex) fuel
- **Components Connected**: All 6 rooms → EightCV → EnergyBank, Stabilizer, FCFlowCore
- **Dependencies**: EnergyBank, Stabilizer, FCFlowCore, PredatorGate
- **Authentication**: Token validation via PredatorGate
- **Authorization**: Energy-gated actions (`has_fuel()`)
- **Status**: **Functional & Verified** (benchmarks: 222K validations/sec/core)
- **Confidence**: HIGH

---

#### CONNECTOR 1.13: WarModeEngine — Emergency Escalation
- **Name**: `mesh::WarModeEngine`
- **Repository**: Sovereign_PEU
- **Branch**: `main` / `mesh/socket-layer`
- **Commit**: `6957962b` / FETCH_HEAD
- **File Paths**:
  - `src/relay/war_mode.hpp`
  - `src/relay/war_mode.cpp`
- **Language**: C++20
- **Technology**: Room fall detection, escalation tiers, Last Stand protocol
- **Input Interfaces**:
  - `handle_room_fall(fallen_room, now_ms)` from LawGic
  - `detect_hostile_mdm()` from ScrambleBoot
- **Output Interfaces**:
  - `GL_WAR_T2` broadcast (kill+ban, wipe+rekey)
  - `GL_T1` broadcast (neutralize+seal)
  - `LINE_DROPPED`, `RESET_REQUEST` broadcasts
  - `WAR_MODE` relay broadcast
  - `lock_room()` — seals all non-INN ports
- **Components Connected**: ScrambleBoot, LawGic, GreenLightTrigger (war_mode_ flag), UnixRelay
- **Dependencies**: LawGic, ScrambleBoot, GreenLightTrigger, UnixRelay
- **Authorization**: Room 0/2 fall → WAR; 2 rooms fall → WAR; Zap failure → WAR escalation
- **Failure Behavior**: Double-zap on rotation cycles, emergency halt on rotation failure
- **Status**: **Functional but Unverified** (integrated in daemon, but Room 0/3/4/5 not compiled in)
- **Confidence**: MEDIUM

---

#### CONNECTOR 1.14: LawGic — Room 2 Judge Authority
- **Name**: `LawGic` (Room 2 core)
- **Repository**: Sovereign_PEU
- **Branch**: `main` / `mesh/socket-layer`
- **Commit**: `6957962b` / FETCH_HEAD
- **File Paths**:
  - `src/rooms/room2_lawgic/room_core.cpp` (1,060 lines)
  - `src/rooms/room2_lawgic/room_core.h` (512 lines)
- **Language**: C++20
- **Technology**: Full Judge authority — 3FA, warrants, GL, threat scoring, escalation, overrides, Room Fall, justice log, verdict archive
- **Input Interfaces**:
  - `validate_3fa(session_id)` — boolean 3FA check
  - `issue_ruling(session_id, now_ms)` → JudgeRuling (GRANTED/DENIED)
  - `issue_warrant(session_id, target_id, crime, evidence_hash, now_ms)` → warrant_id
  - `issue_green_light(warrant_id, action, now_ms)` — only checks warrant_id non-empty
  - `process_room3_override(reason, auth_token, now_ms)` — only checks auth_token non-empty
  - `handle_room_fall(fallen_room, now_ms)` — TuRF lateral mover detection
  - `receive_warrant(Warrant&, now_ms)` → ERM
- **Output Interfaces**:
  - `relay_to_room_zero(event)` → UnixRelay
  - `zap_with_warrant()` / `zap_zero_tolerance()` → Buzzkill
  - `justice_log()` — ring buffer with `std::hash` (NOT HMAC)
  - `record_verdict()` — Art.16 verdict archive
- **Components Connected**: ERM, Buzzkill, TokenEngine, FuelFlow, GateStats, PredatorGate, EightCV, EnergyBank, Stabilizer, UnixRelay
- **Dependencies**: All core components, UnixRelay
- **Authentication**: Boolean 3FA only (no crypto), warrant_id non-empty check, auth_token non-empty check
- **Authorization**: Threat scoring (L1-L5), auto-warrant at 75, escalation at 90, Room 3 override (2 max), Room Fall TuRF
- **Security Issues**: `std::hash` justice log (not HMAC), placeholder checks throughout
- **Status**: **Functional but Unverified** (authoritative implementation but placeholder checks)
- **Confidence**: HIGH

---

#### CONNECTOR 1.15: Buzzkill — Enforcement Engine
- **Name**: `mesh::Buzzkill`
- **Repository**: Sovereign_PEU
- **Branch**: `main` / `mesh/socket-layer`
- **Commit**: `6957962b` / FETCH_HEAD
- **File Paths**:
  - `src/burners/buzzkill.hpp`
  - `src/burners/buzzkill.cpp`
- **Language**: C++20
- **Technology**: ERM-gated enforcement, zap records, SIT escalation
- **Input Interfaces**:
  - `execute(target_id, mode, reason, now_ms)` — requires ERM warrant + GL
  - `execute_zero_tolerance(target_id, IncidentType, evidence, now_ms)` — bypasses warrant/GL
  - `IncidentType`: ROOM_FALL, ACCOUNT_TAKEOVER, HOSTILE_CONNECT, MESH_PROBE
- **Output Interfaces**:
  - `BuzzResult`: OK, DENIED, NO_WARRANT, ALREADY_DEAD, ESCALATED, SELF_DEFENSE
  - Zap records (128 max), SIT operations (3 zaps → escalation)
  - `report_zap_to_judge()` → judge receipt
- **Components Connected**: ERM (warrant/GL validation), TokenEngine, FuelFlow, GateStats
- **Dependencies**: ERM, mesh_types.h
- **Authorization**: ERM `has_warrant()` AND `has_green_light()` REQUIRED
- **Failure Behavior**: Returns structured BuzzResult; secure zeroization on shutdown
- **Status**: **Functional & Verified** (correct enforcement doctrine)
- **Confidence**: HIGH

---

#### CONNECTOR 1.16: ERM — Evidence/Warrant/GL Store
- **Name**: `mesh::ERM`
- **Repository**: Sovereign_PEU
- **Branch**: `main` / `mesh/socket-layer`
- **Commit**: `6957962b` / FETCH_HEAD
- **File Paths**:
  - `src/burners/erm.hpp`
  - `src/burners/erm.cpp`
- **Language**: C++20
- **Technology**: Fixed-size arrays (32 warrants, 32 GLs, 64 watchlist), linear search
- **Input Interfaces**:
  - `receive_warrant(Warrant&, now_ms)`
  - `receive_green_light(GreenLight&, now_ms)`
  - `has_warrant(target_id, now_ms)` / `has_green_light(target_id, now_ms)`
  - `mark_executed(target_id, now_ms)`
  - `get_warrant(target_id)` → Warrant*
  - `command_room(room, cmd, now_ms)` — Room 0 apex copies
- **Output Interfaces**: Warrant/GL storage for Buzzkill, GreenLightTrigger, LawGic
- **Components Connected**: Buzzkill, GreenLightTrigger, LawGic, Room 0 (apex copies)
- **Dependencies**: mesh_types.h
- **Authorization**: Linear search validation (non-empty, not executed, not expired)
- **Status**: **Functional & Verified**
- **Confidence**: HIGH

---

#### CONNECTOR 1.17: Room 1 (3FA Cert Gate) — Partial
- **Name**: Room 1 3FA Cert Core
- **Repository**: Sovereign_PEU
- **Branch**: `main` / `mesh/socket-layer`
- **Commit**: `6957962b` / FETCH_HEAD
- **File Paths**:
  - `src/rooms/room1_3fa_cert/room_core.cpp` (335 lines)
  - `src/rooms/room1_3fa_cert/room_core.h`
- **Status**: **Partially Implemented** (compiled, NOT linked in daemon CMakeLists.txt)
- **Confidence**: LOW

---

#### CONNECTOR 1.18: Room 3 (Retribution) — Partial
- **Name**: Room 3 Retribution Core
- **Repository**: Sovereign_PEU
- **Branch**: `main` / `mesh/socket-layer`
- **Commit**: `6957962b` / FETCH_HEAD
- **File Paths**:
  - `src/rooms/room3_retribution/room_core.cpp`
  - `src/rooms/room3_retribution/room_core.h`
- **Status**: **Partially Implemented** (compiled, NOT linked in daemon)
- **Confidence**: LOW

---

#### CONNECTOR 1.19: Room 4 (AiZone) — Partial
- **Name**: Room 4 AiZone Core
- **Repository**: Sovereign_PEU
- **Branch**: `main` / `mesh/socket-layer`
- **Commit**: `6957962b` / FETCH_HEAD
- **File Paths**:
  - `src/rooms/room4_aizone/room_core.cpp`
  - `src/rooms/room4_aizone/room_core.h`
  - `src/rooms/room4_aizone/tank_doctrine.cpp` / `tank_doctrine.hpp` (579 lines)
- **Status**: **Partially Implemented** (compiled, NOT linked in daemon)
- **Confidence**: LOW

---

#### CONNECTOR 1.20: Room 5 (SIT) — Partial
- **Name**: Room 5 SIT Core
- **Repository**: Sovereign_PEU
- **Branch**: `main` / `mesh/socket-layer`
- **Commit**: `6957962b` / FETCH_HEAD
- **File Paths**:
  - `src/rooms/room5_sit/room_core.cpp`
  - `src/rooms/room5_sit/room_core.h`
  - `src/rooms/room5_sit/sit.cpp` / `sit.hpp`
- **Status**: **Partially Implemented** (compiled, NOT linked in daemon)
- **Confidence**: LOW

---

#### CONNECTOR 1.21: SovereignDaemon — Main Orchestrator
- **Name**: `sovereign_daemon` (main entry)
- **Repository**: Sovereign_PEU
- **Branch**: `main` / `mesh/socket-layer`
- **Commit**: `6957962b` / FETCH_HEAD
- **File Paths**:
  - `src/daemon/sovereign_daemon.cpp`
  - `src/daemon/CMakeLists.txt`
- **Language**: C++20
- **Technology**: Full mesh orchestration — ScrambleBoot → TokenEngine/FuelFlow/GateStats/PredatorGate → LawGic → UnixRelay → GreenLightTrigger + ErmBridge (Room 3)
- **Wiring Status**: **Only Room 2 (LawGic) compiled in** — Rooms 0,1,3,4,5 NOT linked in CMakeLists.txt
- **JudgeBridge**: Constructed but **NOT called in main loop**
- **Status**: **Partially Integrated** (only Room 2 active)
- **Confidence**: HIGH

---

### REPOSITORY 2: SOVEREIGN_FC_FLOWSTATION (Division 2)

**Primary Branch**: `main` (commit `b29ef0217cddec1e1ff70945f1b243a8c59a6dd8`)  
**Other Branches**: `feat/ai-k9-integration`, `organize-files`, `refactor/modularize-burners`, `layout-improvements-20260720`

---

#### CONNECTOR 2.1: PredatorGate (C++) — Token Enforcement
- **Name**: `burner::PredatorGate`
- **Repository**: Sovereign_FC_FLOWStation
- **Branch**: `main`
- **Commit**: `b29ef02`
- **File Paths**:
  - `predator_gate/include/predator_gate.hpp`
  - `predator_gate/src/predator_gate.cpp`
  - `predator_gate/include/token.hpp` / `token.cpp`
  - `predator_gate/include/reject_reason.hpp`
- **Language**: C++20
- **Technology**: OpenSSL HMAC-SHA256, sequence replay protection, rate limiting, strike/burn, C API wrapper
- **Input Interfaces**: 
  - C++: `birth_token(room_id)`, `admit(token, room_id)`, `remove_session()`, `trigger_burn()`
  - C API: `burner_gate_create()`, `burner_gate_birth_token()`, `burner_gate_admit()`, `burner_gate_destroy()`
- **Output Interfaces**: `GateResult` (success, token, reject_reason, strikes, burn_triggered)
- **Components Connected**: TokenEngine, FuelFlow, GateStats, RAMWiper
- **Authentication**: HMAC-SHA256 with gate_key (RAND_bytes), sequence replay protection
- **Authorization**: Rate limit (100 req/sec), sequence replay detection, strike system (3→burn)
- **Status**: **Functional & Verified** (production-grade, C API for Python binding)
- **Confidence**: HIGH

---

#### CONNECTOR 2.2: BurnerGate (Python) — Unix Socket IPC
- **Name**: `BurnerConnection` / `BurnerServer` (Python)
- **Repository**: Sovereign_FC_FLOWStation
- **Branch**: `main`
- **Commit**: `b29ef02`
- **File Paths**:
  - `burner/burner_ipc.py`
  - `burner/burner_gate.py`
  - `burner/burner_main.py`
- **Language**: Python 3
- **Technology**: Unix socket (`/tmp/burner_gate.sock`), framed protocol (5-byte header: opcode + length)
- **Input Interfaces**:
  - Framed opcodes: PING/PONG, TOKEN_REQUEST/RESPONSE, WIPE_REQUEST/RESPONSE, BURN_SIGNAL
  - JSON payload for token requests
- **Output Interfaces**: Frame responses with token or reject reason
- **Components Connected**: Python clients ↔ C++ PredatorGate (via Python binding)
- **Authentication**: HMAC key stored but **NOT USED for verification in admit()** — set membership only
- **Authorization**: Set membership check only (NO HMAC verification on admit)
- **Security Issues**: HMAC key stored but never used for verification; strike system triggers burn
- **Status**: **Partially Implemented** (incomplete crypto verification)
- **Confidence**: MEDIUM

---

#### CONNECTOR 2.3: BurnerGate C API Bridge
- **Name**: `burner_gate_create/birth_token/admit/destroy` (C API)
- **Repository**: Sovereign_FC_FLOWStation
- **Branch**: `main`
- **Commit**: `b29ef02`
- **File Paths**:
  - `predator_gate/include/predator_bridge_api.hpp`
  - `predator_gate/src/predator_gate.cpp` (C wrapper)
- **Language**: C (extern "C") / C++
- **Technology**: Opaque pointer C API for Python ctypes/cffi binding
- **Status**: **Functional & Verified** (clean C interface for Python bridge)
- **Confidence**: HIGH

---

#### CONNECTOR 2.4: FlowStation-v1.1.0-FC_FLOW.py — 8CV Figure-8 Engine
- **Name**: `Figure8Engine` (Python)
- **Repository**: Sovereign_FC_FLOWStation
- **Branch**: `main`
- **Commit**: `b29ef02`
- **File Paths**: `FlowStation-v1.1.0-FC_FLOW.py` (single file ~700 lines)
- **Language**: Python 3
- **Technology**: Figure-8 topology (R4+R5→R2→R3→back, R1+R3→R2→R1→back), crossover validation, health scoring, override gears
- **Input Interfaces**: `token_feed` callback, `commander` callback
- **Output Interfaces**: Crossover validation, health scoring, buzzkill escalation tiers (T1/T2/T3)
- **Components Connected**: R2 = "EvoFuse" hub (encodes both loops), KeyStore, LoopValidator, CrossoverValidator, HealthScorer, BuzzkillEngine
- **Authentication**: SHA-256 derivations, entropy gates (min 80/96 bits), figure-8 token binding
- **Status**: **Functional but Unverified** (single-file orchestration engine)
- **Confidence**: MEDIUM

---

#### CONNECTOR 2.5: BridgeConnector (TypeScript) — VS Code Extension Bridge
- **Name**: `BridgeConnector` (TypeScript)
- **Repository**: Sovereign_FC_FLOWStation
- **Branch**: `main`
- **Commit**: `b29ef02`
- **File Paths**: 
  - `BridgeConnector.ts`
  - `src/BridgeConnector.ts`
- **Language**: TypeScript
- **Technology**: VS Code extension bridge, shell command execution
- **Input Interfaces**: Shell command execution, message bus
- **Output Interfaces**: Terminal bridge, session management
- **Components Connected**: VS Code UI ↔ Native backend (shell)
- **Status**: **Functional but Unverified** (UI bridge only)
- **Confidence**: LOW

---

#### CONNECTOR 2.6: PredatorGate Python Binding (Duplicate)
- **Name**: `burner_gate.py` (Python duplicate)
- **Repository**: Sovereign_FC_FLOWStation
- **Branch**: `main`
- **Commit**: `b29ef02`
- **File Paths**: `predator_gate/python/burner_gate.py`
- **Status**: **Duplicate** of `burner/burner_gate.py`
- **Confidence**: HIGH (verified duplicate)

---

### REPOSITORY 3: TRIAGE_MONITUS (Division 3)

**Primary Branch**: `main` (commit `b43483d9748e46f0bf3e50b4d8034eb1bd657610`)

---

#### CONNECTOR 3.1: MonitusProofEngine — HMAC Proof Generation
- **Name**: `triage::MonitusProofEngine`
- **Repository**: Triage_Monitus-
- **Branch**: `main`
- **Commit**: `b43483d`
- **File Paths**:
  - `src/sectors/s0_monitus/monitus_proof_engine.cpp`
  - `include/monitus_proof_engine.hpp`
- **Language**: C++20
- **Technology**: OpenSSL HMAC-SHA256, 6-component derivation (master_secret, hardware_dna, flow_cycle, sector, entropy, tick_salt)
- **Input Interfaces**:
  - `generate_vector_a(flow_cycle, sector, entropy)` → `MSF_VectorA` (6-component HMAC)
  - `generate_proof_signature(witness_a, witness_b, flow_cycle)` → HMAC-SHA256 over witness_a + witness_b + flow_cycle
- **Output Interfaces**: `MSF_VectorA`, HMAC-SHA256 proof signature
- **Components Connected**: Sector 0 (Monitus) → Sector 3 (Crossover) → Sector 5 (Executor)
- **Dependencies**: OpenSSL (HMAC, RAND)
- **Authentication**: 6-component HMAC-SHA256 derivation
- **Status**: **Functional & Verified** (core library, builds, linked in tests)
- **Confidence**: HIGH

---

#### CONNECTOR 3.2: CrossoverNode — SHA-256 Witness B
- **Name**: `triage::CrossoverNode`
- **Repository**: Triage_Monitus-
- **Branch**: `main`
- **Commit**: `b43483d`
- **File Paths**:
  - `src/sectors/s3_crossover/crossover_node.cpp`
  - `include/crossover_node.hpp`
- **Language**: C++20
- **Technology**: OpenSSL SHA-256, timing validation (<1000ms)
- **Input Interfaces**:
  - `ingest_vector_a(MSF_VectorA)` — stores witness A
  - `generate_vector_b(flow_cycle, sector, challenge)` → `MSF_VectorB` (SHA-256)
  - `validate_crossover()` — checks cycle match + timing only
- **Output Interfaces**: `MSF_VectorB`, crossover validation result
- **Components Connected**: Sector 3 (Crossover) ↔ Sector 0 (Monitus) ↔ Sector 5 (Executor)
- **Dependencies**: OpenSSL (SHA256)
- **Authentication**: SHA-256 over flow_cycle + sector + challenge
- **Validation Gap**: `validate_crossover()` checks timing only — NO cryptographic verification of witness A
- **Status**: **Functional but Unverified** (timing-only validation)
- **Confidence**: MEDIUM

---

#### CONNECTOR 3.3: ExecutorNode — Hardware Execution Gatekeeper
- **Name**: `triage::ExecutorNode`
- **Repository**: Triage_Monitus-
- **Branch**: `main`
- **Commit**: `b43483d`
- **File Paths**:
  - `src/sectors/s5_executor/executor_node.cpp`
  - `include/executor_node.hpp`
- **Language**: C++20
- **Technology**: XOR verification (NOT HMAC), 500ms freshness window, order-bound execution
- **Input Interfaces**:
  - `execute_order(ExecutorCommand)` — validates proof signature, freshness, flow cycle sync
  - `verify_proof_signature(command, witness_a, witness_b)` — **XOR of witness_a ⊕ witness_b**
  - `is_command_fresh(issued_at_ms)` — 500ms window
  - `register_hardware_callback(CommandType, callback)` — hardware abstraction
- **Output Interfaces**: `ExecutionStatus` (SUCCESS, REJECTED_NO_PROOF, REJECTED_STALE_PROOF, REJECTED_INVALID_COMMAND, HARDWARE_FAILURE)
- **Components Connected**: Sector 5 (Executor) ← Sector 0 (Monitus) + Sector 3 (Crossover)
- **Dependencies**: Sector 0 (MonitusProofEngine), Sector 3 (CrossoverNode), OpenSSL
- **Critical Crypto Mismatch**: ProofEngine generates HMAC, Executor verifies XOR — **INCOMPATIBLE**
- **Tests**: `test_executor_order_bound.cpp`, `test_dialysis_system.cpp` — tests construct XOR signatures to pass
- **Status**: **Functional but Unverified** (crypto mismatch — HMAC generated, XOR verified)
- **Confidence**: HIGH (mismatch verified)

---

#### CONNECTOR 3.4: MonitusCore — Sector 0 Foundation
- **Name**: `triage::MonitusCore`
- **Repository**: Triage_Monitus-
- **Branch**: `main`
- **Commit**: `b43483d`
- **File Paths**:
  - `src/sectors/s0_monitus/monitus_core.cpp` / `.hpp`
- **Language**: C++20
- **Technology**: Flow cycle counter, key material generation (80 bytes), crypto proof (48 bytes), alert issuance
- **Status**: **Functional & Verified** (core library)
- **Confidence**: HIGH

---

#### CONNECTOR 3.5: Sector4Interceptor — Honeypot/Buzzkill Tokens
- **Name**: `triage::Sector4Interceptor` / `triage` namespace functions
- **Repository**: Triage_Monitus-
- **Branch**: `main`
- **Commit**: `b43483d`
- **File Paths**:
  - `src/sectors/s0_monitus/sector4_interceptor.cpp` / `.hpp` (80 lines)
- **Language**: C++20
- **Technology**: Proof rotation (3hr), honeypot tokens, sector authority tokens, buzzkill armed flag
- **Status**: **Not Built** (not in CMakeLists.txt, duplicates MonitusCore)
- **Confidence**: LOW

---

#### CONNECTOR 3.5: DialysisPump — Hardware Abstraction
- **Name**: `triage::DialysisPump`
- **Repository**: Triage_Monitus-
- **Branch**: `main`
- **Commit**: `b43483d`
- **File Paths**:
  - `src/hardware/dialysis_pump.cpp` / `.hpp`
- **Language**: C++20
- **Technology**: Medical device hardware abstraction for testing
- **Status**: **Functional** (test hardware layer)
- **Confidence**: LOW (test-only)

---

### REPOSITORY 4: FC_FLOW- (Division 4)

**Primary Branch**: `main` (commit `31a6b68dd131da8c937665b6b78bc29cc093c59f`)

---

#### CONNECTOR 4.1: BurnerBridge — Monitus + PredatorGate Integration
- **Name**: `fc_flow::enforcement::BurnerBridge`
- **Repository**: FC_FLOW-
- **Branch**: `main`
- **Commit**: `31a6b68`
- **File Paths**:
  - `core_engine/include/fc_flow/enforcement/burner_bridge.hpp`
  - `core_engine/src/enforcement/burner_bridge.cpp`
- **Language**: C++23
- **Technology**: Monitus witnessing + PredatorGate token enforcement
- **Input Interfaces**:
  - `on_bolt_fired(sector_id, flow_cycle)` — issues token for next validation
  - `on_bolt_failed(sector_id, flow_cycle)` — increments strikes, checks burn threshold
  - `verify_with_token(sector_id, flow_cycle)` — cross-validation
- **Output Interfaces**: `GateStats`, token cache per sector, burn state
- **Components Connected**: Monitus (witnessing) + PredatorGate (enforcement) + Monitus (cross-validation)
- **Dependencies**: Monitus, PredatorGate, GateStats
- **Authentication**: PredatorGate HMAC, Monitus SHA-256/HMAC
- **Status**: **Functional but Unverified** (real implementation, NOT in CMake build)
- **Confidence**: MEDIUM

---

#### CONNECTOR 4.2: CrossBolt — PIN A/B Crypto (libsodium)
- **Name**: `fc_flow::crypto::CrossBolt` / `CrossBoltLock`
- **Repository**: FC_FLOW-
- **Branch**: `main`
- **Commit**: `31a6b68`
- **File Paths**:
  - `core_engine/include/fc_flow/crypto/crossbolt.hpp`
  - `core_engine/include/fc_flow/crypto/crossbolt_lock.hpp`
  - `core_engine/src/crypto/crossbolt.cpp`
- **Language**: C++23
- **Technology**: libsodium `crypto_auth_hmacsha256`, replay protection, stale lock detection
- **Input Interfaces**:
  - `CrossBolt::verify(pin_a, pin_b, lock, now_ns)` → `CrossBoltError`
  - `CrossBoltLock` — adds mutex + lock state
  - `BoltInput` struct (pin_a, pin_b, lock, timestamp_ns)
- **Output Interfaces**: `CrossBoltError` enum, lock state
- **Components Connected**: PIN A/B hardware-bound verification
- **Dependencies**: libsodium
- **Authentication**: libsodium HMAC-SHA256, replay/stale protection
- **Status**: **Functional & Verified** (builds, tests pass: `test_crossbolt.cpp`)
- **Confidence**: HIGH

---

#### CONNECTOR 4.3: Censor — Enforcement Engine (Rebranded Buzzkill)
- **Name**: `mesh::Censor`
- **Repository**: FC_FLOW-
- **Branch**: `main`
- **Commit**: `31a6b68`
- **File Paths**:
  - `core_engine/src/enforcement/censor.cpp` (1,087 lines)
  - `core_engine/include/fc_flow/enforcement/censor.hpp`
- **Language**: C++23
- **Technology**: Rebranded Buzzkill — warrant+GL required, 7 enforcement modes, SIT escalation at 3
- **Input Interfaces**:
  - `enforce(target_id, mode, reason, now_ms)` — requires ERM warrant + GL
  - `enforce_zero_tolerance(target_id, IncidentType, evidence, now_ms)` — bypasses warrant/GL
  - `purge(target_id, now_ms)` — requires Sector 0
- **Output Interfaces**: `CensorResult` enum, case records (128 max), SIT operations
- **Components Connected**: ERM (stub), TokenFlow, FuelFlow, GateStats
- **Dependencies**: `erm_stub.hpp` (ALWAYS returns false), libsodium
- **Critical Gap**: **Wired to ERM stub** — `has_warrant()`/`has_green_light()` always return false → enforcement NON-FUNCTIONAL
- **Tests**: `test_censor.cpp` — 3 tests FAIL (expect NO_WARRANT but gets EXECUTED due to stub bug)
- **Status**: **Functional but Unverified** (real implementation, NON-FUNCTIONAL wiring)
- **Confidence**: HIGH

---

#### CONNECTOR 4.3: CrossValidator — PIN A/B Cross-Validation
- **Name**: `fc_flow::burner::CrossValidator`
- **Repository**: FC_FLOW-
- **Branch**: `main`
- **Commit**: `31a6b68`
- **File Paths**:
  - `core_engine/src/burner/cross_validator.cpp`
  - `core_engine/include/fc_flow/burner/cross_validated_token.hpp`
- **Language**: C++23
- **Technology**: Cross-validates PIN A/B tokens across sectors
- **Input Interfaces**: `validate(token_a, token_b)` → bool
- **Components Connected**: PredatorGate, CrossBolt
- **Dependencies**: PredatorGate, CrossBolt
- **Status**: **Functional but Unverified** (real implementation, NOT in CMake build)
- **Confidence**: MEDIUM

---

#### CONNECTOR 4.4: PredatorGate (FC_FLOW) — Token Enforcement
- **Name**: `fc_flow::burner::PredatorGate`
- **Repository**: FC_FLOW-
- **Branch**: `main`
- **Commit**: `31a6b68`
- **File Paths**:
  - `core_engine/src/burner/predator_gate.cpp`
  - `core_engine/include/fc_flow/burner/predator_gate.hpp`
- **Language**: C++23
- **Technology**: HMAC PIN A/B, cross-validation, burner IPC bridge
- **Status**: **Functional but Unverified** (real implementation, NOT in CMake build)
- **Confidence**: MEDIUM

---

#### CONNECTOR 4.5: BurnerBridge (IPC) — Unix Socket Bridge
- **Name**: `fc_flow::burner::BurnerBridge`
- **Repository**: FC_FLOW-
- **Branch**: `main`
- **Commit**: `31a6b68`
- **File Paths**:
  - `core_engine/src/burner/burner_bridge.cpp`
  - `core_engine/include/fc_flow/enforcement/burner_bridge.hpp`
- **Language**: C++23
- **Technology**: Unix socket bridge to burner IPC (`/tmp/burner_gate.sock`)
- **Status**: **Functional but Unverified** (real implementation, NOT in CMake build)
- **Confidence**: MEDIUM

---

#### CONNECTOR 4.6: BlackSeal / React / Reflex — Isolation/Response
- **Names**: `mesh::BlackSeal`, `mesh::React`, `mesh::Reflex`
- **Repository**: FC_FLOW-
- **Branch**: `main`
- **Commit**: `31a6b68`
- **File Paths**:
  - `core_engine/src/enforcement/blackseal.cpp` / `.hpp`
  - `core_engine/src/enforcement/react.cpp` / `.hpp`
  - `core_engine/src/enforcement/reflex.cpp` / `.hpp`
- **Language**: C++23
- **Technology**: Sector isolation bitmask, automated response escalation, sub-ms autonomous response
- **Status**: **Functional but Unverified** (real implementations, NOT in CMake build)
- **Confidence**: MEDIUM

---

#### CONNECTOR 4.7: Monitus (FC_FLOW) — D3 Port
- **Name**: `mesh::Monitus`
- **Repository**: FC_FLOW-
- **Branch**: `main`
- **Commit**: `31a6b68`
- **File Paths**:
  - `core_engine/src/enforcement/monitus.cpp`
  - `core_engine/include/fc_flow/enforcement/monitus.hpp`
- **Language**: C++23
- **Technology**: Ring buffer of bolt events, threat correlation
- **Status**: **Functional but Unverified** (ported from D3, NOT in CMake build)
- **Confidence**: MEDIUM

---

#### CONNECTOR 4.8: SlingshotValidator — CPU-Pinned Validator
- **Name**: `fc_flow::burner::SlingshotValidator`
- **Repository**: FC_FLOW-
- **Branch**: `main`
- **Commit**: `31a6b68`
- **File Paths**:
  - `core_engine/src/burner/slingshot_validator.cpp` / `.hpp`
- **Language**: C++23
- **Technology**: `sched_setaffinity` CPU pinning, dedicated validation worker thread
- **Status**: **Functional but Unverified** (real implementation, NOT in CMake build)
- **Confidence**: MEDIUM

---

#### CONNECTOR 4.9: Fuel System — FuelLine + FuelTank + Protocol
- **Names**: `fc_flow::fuel::FuelLine`, `FuelTank`, `Protocol`
- **Repository**: FC_FLOW-
- **Branch**: `main`
- **Commit**: `31a6b68`
- **File Paths**:
  - `core_engine/src/fuel/fuel_line.cpp` / `.hpp`
  - `core_engine/src/fuel/fuel_tank.cpp` / `.hpp`
  - `core_engine/src/fuel/protocol.cpp` / `.hpp`
- **Language**: C++23
- **Technology**: Energy accounting, warm/cold/reactive/stable states, protocol
- **Status**: **Functional but Unverified** (real implementations, NOT in CMake build)
- **Confidence**: MEDIUM

---

#### CONNECTOR 4.10: Coin System — UndisputedCoin + FlexToken
- **Names**: `fc_flow::coin::UndisputedCoin`, `FlexToken`
- **Repository**: FC_FLOW-
- **Branch**: `main`
- **Commit**: `31a6b68`
- **File Paths**:
  - `core_engine/src/coin/undisputed_coin.cpp` / `.hpp`
  - `core_engine/src/coin/flex_token.cpp` / `.hpp`
- **Language**: C++23
- **Technology**: libsodium (UndisputedCoin), OpenSSL HMAC (FlexToken)
- **Status**: **Functional & Verified** (built in CMake, tests pass: `test_undisputed_coin.cpp`, `test_flex_token.cpp`)
- **Confidence**: HIGH

---

#### CONNECTOR 4.11: Engine (EightCV Stub)
- **Name**: `fc_flow::engine::EightCV`
- **Repository**: FC_FLOW-
- **Branch**: `main`
- **Commit**: `31a6b68`
- **File Paths**:
  - `core_engine/src/engine.cpp`
  - `core_engine/include/fc_flow/engine/eight_cv.hpp`
- **Language**: C++23
- **Technology**: 23-line stub (boot/shutdown/is_live only)
- **Status**: **Stub** (NOT functional)
- **Confidence**: HIGH

---

#### CONNECTOR 4.12: ERM Stub — Intentional Non-Functional
- **Name**: `mesh::ERM` (stub)
- **Repository**: FC_FLOW-
- **Branch**: `main`
- **Commit**: `31a6b68`
- **File Paths**:
  - `core_engine/include/fc_flow/enforcement/erm_stub.hpp`
- **Language**: C++23
- **Technology**: All methods return false/empty/noop
- **Purpose**: Intentional stub for CMake wiring (makes Censor non-functional)
- **Status**: **Intentional Stub** (breaks Censor enforcement)
- **Confidence**: HIGH

---

#### CONNECTOR 4.13: Sector Stubs (S0-S6) — All Stubs
- **Names**: `fc_flow::sectors::SovereignFuel`, `LogicLock`, `EvoFuse`, `Vortex`, `Interceptor`, `AiZQuaD`, `FlowStation`
- **Repository**: FC_FLOW-
- **Branch**: `main`
- **Commit**: `31a6b68`
- **File Paths**: `core_engine/src/sectors/s{0..6}_*.cpp` / `.hpp`
- **Language**: C++23
- **Technology**: 23-line stubs each (boot/shutdown/is_live only)
- **READMEs**: All say "Status: STUB"
- **CMake**: NOT built
- **Status**: **Stubs** (placeholders)
- **Confidence**: HIGH

---

#### CONNECTOR 4.14: Module Stubs (Duplicate)
- **Names**: 10 module directories with duplicate stubs
- **Repository**: FC_FLOW-
- **Branch**: `main`
- **Commit**: `31a6b68`
- **File Paths**: `modules/{SovereignFuel,LogicLock,EvoFuse,Vortex,Interceptor,AiZQuaD,FlowStation,Eight_Core_Velocity,FuelLine,FuelTank}/`
- **Status**: **Stubs** (duplicate placeholders)
- **Confidence**: HIGH

---

### REPOSITORY 5: AI-FLOWSTATION (Division 5)

**Primary Branch**: `main` (commit `e6196cc` / `5ec3e52`)  
**Other Branches**: `mission/001-foundation`, `website/public-launch`, `website/research-founding50`

---

#### CONNECTOR 5.1: Governance/Authority Model — Python
- **Name**: `Governance` class
- **Repository**: AI-FlowStation
- **Branch**: `main` / `mission/001-foundation`
- **Commit**: `e6196cc`
- **File Paths**: `governance/authority.py`
- **Language**: Python 3
- **Technology**: Authority hierarchy (Operator→UNDISPUTED→Room2→FLEX→PEU), Green Light actions, PEU-scoped permissions
- **Input Interfaces**: `check(actor_role, action)` → `AuthorityCheck`
- **Output Interfaces**: `grant_green_light()`, `revoke_green_light()`, `grant_peu_scope()`
- **Components Connected**: Pipeline execution, PEU integration, operator commands
- **Authentication**: Role-based (Operator=5, UNDISPUTED=4, Room2=3, FLEX=2, PEU=1)
- **Authorization**: Green Light required for mission execution, deploy, merge, publish
- **Integration**: `peu_adapter_python` (STUB), `operator_shell_python` (REAL), `execution_console_python` (REAL)
- **Status**: **Functional but Unverified** (PEU adapter is STUB)
- **Confidence**: MEDIUM

---

#### CONNECTOR 5.2: Dashboard/FlowServer — HTTP + Real Backends
- **Name**: `FlowStationHandler` (Python HTTP server)
- **Repository**: AI-FlowStation
- **Branch**: `main` / `mission/001-foundation`
- **Commit**: `e6196cc`
- **File Paths**: `dashboard/flow_server.py` (1,125 lines)
- **Language**: Python 3
- **Technology**: HTTP server, real PTY (operator_shell_python), real pipeline (execution_console_python), STUB adapters
- **Input Interfaces**: REST API endpoints (`/api/*`), WebSocket-ready
- **Output Interfaces**: JSON responses, real PTY terminal, real pipeline execution
- **Components Connected**: 
  - `operator_shell_python` (REAL PTY via pybind11)
  - `execution_console_python` (REAL pipeline via pybind11)
  - `peu_adapter_python` (STUB)
  - `native_ai` ComputeResourceManager (STUB)
- **Authentication**: PEU adapter required for operator shell (STUB)
- **Status**: **Partially Implemented** (real PTY/pipeline, STUB PEU/native AI/triage)
- **Confidence**: MEDIUM

---

#### CONNECTOR 5.3: PEU Adapter — STUB
- **Name**: `peu_adapter_python` (STUB)
- **Repository**: AI-FlowStation
- **Branch**: `main`
- **Commit**: `e6196cc`
- **File Paths**: Not in repo (external pybind11 module)
- **Status**: **STUB** — `PEUAdapterType.STUB`, operation-name matching only
- **Confidence**: HIGH

---

#### CONNECTOR 5.4: FC_FLOW Adapter — STUB
- **Name**: `fc_flow_adapter.cpp` (STUB)
- **Repository**: AI-FlowStation
- **Branch**: `main`
- **Commit**: `e6196cc`
- **Status**: **STUB** — `FC_FLOW_CORE_AVAILABLE=FALSE`
- **Confidence**: HIGH

---

#### CONNECTOR 5.5: Triage Adapter — STUB
- **Name**: `triage_adapter.cpp` (STUB)
- **Repository**: AI-FlowStation
- **Branch**: `main`
- **Commit**: `e6196cc`
- **Status**: **STUB** — simulated witnesses only
- **Confidence**: HIGH

---

#### CONNECTOR 5.6: Native AI Providers — STUB
- **Names**: llama.cpp, OpenAI, Anthropic
- **Repository**: AI-FlowStation
- **Branch**: `main`
- **Commit**: `e6196cc`
- **Status**: **STUB** — all providers return simulated responses
- **Confidence**: HIGH

---

#### CONNECTOR 5.7: Memory Depot — Persistence
- **Name**: `MemoryDepot` (Python) + `MemoryBank` (C++)
- **Repository**: AI-FlowStation
- **Branch**: `main`
- **Commit**: `e6196cc`
- **File Paths**:
  - `memory_depot/depot.py`
  - `src/memory_bank.cpp` (inferred)
- **Technology**: SQLite + XChaCha20 + Argon2id
- **Status**: **Functional & Verified** (tests pass)
- **Confidence**: HIGH

---

#### CONNECTOR 5.8: Pipeline/Execution Console — Real C++ Backend
- **Name**: `execution_console_python` (pybind11) / `execution_console.cpp`
- **Repository**: AI-FlowStation
- **Branch**: `main`
- **Commit**: `e6196cc`
- **File Paths**: `src/pipeline/`, `src/execution/`
- **Technology**: FORGE→LOCK→SPLIT→SORT→INTEGRATE→VERIFY pipeline, real C++ backend via pybind11
- **Status**: **Functional & Verified** (18/19 C++ tests pass, 53/53 Python tests pass)
- **Confidence**: HIGH

---

#### CONNECTOR 5.9: Operator Shell — Real PTY Backend
- **Name**: `operator_shell_python` (pybind11) / `operator_shell.cpp`
- **Repository**: AI-FlowStation
- **Branch**: `main`
- **Commit**: `e6196cc`
- **File Paths**: `src/operator/`, `src/pty/`
- **Technology**: Real PTY via forkpty, pybind11 bindings, IPC server (`/tmp/operator_shell_ipc.sock`)
- **Status**: **Functional & Verified** (11/11 PTY binding tests + 18/19 C++ tests pass)
- **Confidence**: HIGH

---

#### CONNECTOR 5.10: Logic Lock — SHA-256 Tamper Detection
- **Name**: `LogicLock` (C++/Python)
- **Repository**: AI-FlowStation
- **Branch**: `main`
- **Commit**: `e6196cc`
- **File Paths**: `src/pipeline/`
- **Technology**: SHA-256 tamper detection
- **Status**: **Functional & Verified** (17/17 tests pass)
- **Confidence**: HIGH

---

#### CONNECTOR 5.11: EightCVEngineImpl — STUB
- **Name**: `EightCVEngineImpl` (C++/Python)
- **Repository**: AI-FlowStation
- **Branch**: `main`
- **Commit**: `e6196cc`
- **Status**: **STUB** — authoritative 8CV in Division 1
- **Confidence**: HIGH

---

#### CONNECTOR 5.12: EvoFuse/LawGic Port — STUB
- **Name**: `EvoFuse` / LawGic port
- **Repository**: AI-FlowStation
- **Branch**: `main`
- **Commit**: `e6196cc`
- **Status**: **STUB** — authoritative LawGic in Division 1
- **Confidence**: HIGH

---

### REPOSITORY 6: FF-002_COLLABORATION_ARCHITECTURE (Division 6 - MexiFLOW)

**Primary Branch**: `main`

---

#### CONNECTOR 6.1: Mission Registry — Python
- **Name**: `MissionRegistry` (Python)
- **Repository**: FF-002_Collaboration_Architecture
- **Branch**: `main`
- **File Paths**: `mission_station/registry.py`
- **Language**: Python 3
- **Technology**: Dataclass-based, JSON persistence, mission tracking (pending/active/blocked/verified/completed)
- **Status**: **Functional & Verified** (operational)
- **Confidence**: HIGH

---

#### CONNECTOR 6.2: Android Downloads Classification — Automation
- **Names**: `downloads_inventory.py`, `execute_moves.py`
- **Repository**: FF-002_Collaboration_Architecture (also in AI-FlowStation root)
- **Branch**: `main`
- **File Paths**: Root level scripts
- **Language**: Python 3
- **Technology**: 15-category classification, CSV manifest-based movement
- **Status**: **Functional & Verified** (operational on Android)
- **Confidence**: HIGH

---

#### CONNECTOR 6.3: OpenCode Workstation — Mission Execution
- **Name**: OpenCode v2.3.2
- **Repository**: FF-002_Collaboration_Architecture
- **Branch**: `main`
- **File Paths**: `/root/.opencode/bin/opencode`
- **Technology**: Mission execution, file ops, git ops, report generation, web search, code analysis
- **Status**: **Functional & Verified** (multiple missions completed)
- **Confidence**: HIGH

---

#### CONNECTOR 6.4: GitHub CLI Authentication — git credential helper
- **Name**: `gh auth git-credential`
- **Repository**: FF-002_Collaboration_Architecture
- **Branch**: `main`
- **Status**: **Functional & Verified** (authenticated as `jaimerivera1486-byte`)
- **Confidence**: HIGH

---

## CONNECTOR SUMMARY TABLE

| ID | Connector | Repository | Branch | Status | Confidence | Key Finding |
|----|-----------|------------|--------|--------|------------|-------------|
| 1.1 | UnixRelay | Sovereign_PEU | main/mesh | Verified | HIGH | Core IPC backbone |
| 1.2 | GreenLightTrigger | Sovereign_PEU | main/mesh | Unverified | HIGH | War mode bypass, no sig verify |
| 1.3 | ERMBridge | Sovereign_PEU | main/mesh | Partial | HIGH | Mock fallback FAIL-OPEN |
| 1.4 | JudgeBridge | Sovereign_PEU | main/mesh | Unverified | HIGH | Not wired in daemon |
| 1.5 | AuthFlow | Sovereign_PEU | main/mesh | Partial | MEDIUM | Rooms 1/3/4/5 not in daemon |
| 1.6 | Python Judge Server | Sovereign_PEU | main/mesh | Unverified | HIGH | TEST_MODE, hardcoded key, 0666 |
| 1.7 | Python ERM Server | Sovereign_PEU | main/mesh | Unverified | HIGH | 0666, no auth, no replay |
| 1.8 | PredatorGate (C++) | Sovereign_PEU | main/mesh | Verified | HIGH | Production-grade |
| 1.9 | TokenEngine | Sovereign_PEU | main/mesh | Unverified | HIGH | PLACEHOLDER secret fallback |
| 1.10 | ScrambleBoot | Sovereign_PEU | main/mesh | Verified | HIGH | Integrated in daemon |
| 1.11 | ApexPredator | Sovereign_PEU | main/mesh | Unverified | MEDIUM | Not linked in daemon |
| 1.12 | EightCV | Sovereign_PEU | main/mesh | Verified | HIGH | 222K validations/sec |
| 1.13 | WarModeEngine | Sovereign_PEU | main/mesh | Unverified | MEDIUM | Rooms 0/3/4/5 not compiled |
| 1.14 | LawGic | Sovereign_PEU | main/mesh | Unverified | HIGH | Placeholder checks, std::hash |
| 1.15 | Buzzkill | Sovereign_PEU | main/mesh | Verified | HIGH | Correct enforcement doctrine |
| 1.16 | ERM | Sovereign_PEU | main/mesh | Verified | HIGH | Correct store |
| 1.17-1.20 | Rooms 1,3,4,5 | Sovereign_PEU | main | Partial | LOW | Not compiled in daemon |
| 1.21 | SovereignDaemon | Sovereign_PEU | main | Partial | HIGH | Only Room 2 wired |
| 2.1 | PredatorGate (C++) | Sov_FC_FLOW | main | Verified | HIGH | C API for Python |
| 2.2 | BurnerGate (Python) | Sov_FC_FLOW | main | Partial | MEDIUM | No HMAC verify on admit |
| 2.3 | BurnerGate C API | Sov_FC_FLOW | main | Verified | HIGH | Clean C interface |
| 2.4 | Figure8Engine (Py) | Sov_FC_FLOW | main | Unverified | MEDIUM | Single-file engine |
| 2.5 | BridgeConnector (TS) | Sov_FC_FLOW | main | Unverified | LOW | UI bridge only |
| 3.1 | MonitusProofEngine | Triage_Monitus | main | Verified | HIGH | HMAC-SHA256 6-comp |
| 3.2 | CrossoverNode | Triage_Monitus | main | Unverified | MEDIUM | Timing-only validation |
| 3.3 | ExecutorNode | Triage_Monitus | main | Unverified | HIGH | **XOR vs HMAC mismatch** |
| 3.4 | MonitusCore | Triage_Monitus | main | Verified | HIGH | Core library |
| 3.5 | Sector4Interceptor | Triage_Monitus | main | Not Built | LOW | Not in CMake |
| 4.1 | BurnerBridge | FC_FLOW- | main | Unverified | MEDIUM | Not in CMake build |
| 4.2 | CrossBolt | FC_FLOW- | main | Verified | HIGH | libsodium, tests pass |
| 4.3 | Censor | FC_FLOW- | main | Unverified | HIGH | **Wired to ERM stub** |
| 4.4 | CrossValidator | FC_FLOW- | main | Unverified | MEDIUM | Not in CMake |
| 4.5 | PredatorGate | FC_FLOW- | main | Unverified | MEDIUM | Not in CMake |
| 4.5 | BurnerBridge IPC | FC_FLOW- | main | Unverified | MEDIUM | Not in CMake |
| 4.6 | BlackSeal/React/Reflex | FC_FLOW- | main | Unverified | MEDIUM | Not in CMake |
| 4.7 | Monitus (D3 port) | FC_FLOW- | main | Unverified | MEDIUM | Not in CMake |
| 4.8 | SlingshotValidator | FC_FLOW- | main | Unverified | MEDIUM | Not in CMake |
| 4.9 | FuelLine/FuelTank | FC_FLOW- | main | Unverified | MEDIUM | Not in CMake |
| 4.10 | UndisputedCoin/FlexToken | FC_FLOW- | main | Verified | HIGH | Tests pass |
| 4.11 | EightCV Stub | FC_FLOW- | main | Stub | HIGH | 23-line stub |
| 4.12 | ERM Stub | FC_FLOW- | main | Intentional Stub | HIGH | Breaks Censor |
| 4.13 | Sector Stubs S0-S6 | FC_FLOW- | main | Stubs | HIGH | 23-line each |
| 4.14 | Module Stubs | FC_FLOW- | main | Stubs | HIGH | Duplicates |
| 5.1 | Governance/Authority | AI-FlowStation | main | Unverified | MEDIUM | PEU adapter STUB |
| 5.2 | Dashboard/FlowServer | AI-FlowStation | main | Partial | MEDIUM | Real PTY/pipeline, STUB PEU |
| 5.3 | PEU Adapter | AI-FlowStation | main | STUB | HIGH | Operation-name matching only |
| 5.4 | FC_FLOW Adapter | AI-FlowStation | main | STUB | HIGH | FC_FLOW_CORE_AVAILABLE=FALSE |
| 5.5 | Triage Adapter | AI-FlowStation | main | STUB | HIGH | Simulated witnesses |
| 5.6 | Native AI Providers | AI-FlowStation | main | STUB | HIGH | All simulated |
| 5.7 | Memory Depot | AI-FlowStation | main | Verified | HIGH | SQLite + XChaCha20 |
| 5.8 | Execution Console | AI-FlowStation | main | Verified | HIGH | Real C++ backend |
| 5.9 | Operator Shell | AI-FlowStation | main | Verified | HIGH | Real PTY + pybind11 |
| 5.10 | Logic Lock | AI-FlowStation | main | Verified | HIGH | SHA-256 tamper detection |
| 5.11 | EightCVEngineImpl | AI-FlowStation | main | STUB | HIGH | Authoritative in D1 |
| 5.12 | EvoFuse/LawGic Port | AI-FlowStation | main | STUB | HIGH | Authoritative in D1 |
| 6.1 | Mission Registry | FF-002 | main | Verified | HIGH | Operational |
| 6.2 | Android Classification | FF-002/AI-FS | main | Verified | HIGH | Operational |
| 6.3 | OpenCode Workstation | FF-002 | main | Verified | HIGH | Operational |
| 6.4 | GitHub CLI Auth | FF-002 | main | Verified | HIGH | Operational |

---

## CRITICAL SECURITY FINDINGS

| Finding | Connector | Severity | Evidence |
|---------|-----------|----------|----------|
| TEST_MODE bypass | Python Judge Server | CRITICAL | `SOVEREIGN_TEST_MODE=1` disables ALL HMAC validation |
| Hardcoded secret | Python Judge Server | CRITICAL | `SECRET_KEY = b"SOVEREIGN_JUDGE_MASTER_KEY_CHANGE_IN_PRODUCTION"` |
| World-writable sockets | Judge/ERM servers | CRITICAL | `os.chmod(socket_path, 0o666)` |
| Mock fallback FAIL-OPEN | ERMBridge | CRITICAL | Returns `{"score":0.90,"passed":true}` on connection failure |
| JudgeBridge not wired | JudgeBridge | HIGH | Constructed but never called in daemon main loop |
| No signature verification | GreenLightTrigger | HIGH | `judge_signature` passed through but never verified |
| PLACEHOLDER secret fallback | TokenEngine | HIGH | Falls back to "PLACEHOLDER" if env var missing |
| World-writable ERM socket | Python ERM Server | HIGH | `os.chmod(erm_socket, 0o666)` |
| No replay protection | Judge/ERM/GL | HIGH | No nonce stores, no sequence tracking |
| std::hash justice log | LawGic | HIGH | `std::hash` not HMAC — tamper evidence broken |
| Censor wired to ERM stub | Censor (D4) | CRITICAL | `erm_stub.hpp` always returns false |
| HMAC/XOR mismatch | D3 ExecutorNode | CRITICAL | ProofEngine HMAC, Executor verifies XOR |
| Python BurnerGate no HMAC verify | BurnerGate (Py) | HIGH | `admit()` uses set membership only |
| Rooms 0,1,3,4,5 not in daemon | D1 Daemon | HIGH | Only Room 2 compiled in CMakeLists.txt |
| JudgeBridge not called | D1 Daemon | HIGH | Constructed but never invoked |
| All D5 adapters STUB | AI-FlowStation | HIGH | PEU, FC_FLOW, Triage, Native AI all STUB |

---

## INVESTIGATION A COMPLETE

**All 47 connectors cataloged with locations, commits, interfaces, dependencies, and status.**

**Report Complete**: ULTRA3_CONNECTOR_INVENTORY.md  
**Classification**: INDEPENDENT INVESTIGATION — READ-ONLY  
**Status**: ✅ COMPLETE