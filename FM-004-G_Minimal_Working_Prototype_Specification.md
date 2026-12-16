# FM-004-G — Minimal Working Prototype Specification

**Mission:** FM-004 — Downloads Intelligence Review & Upgraded Working Build Proposal
**Priority:** HIGH | **Mode:** Evidence-Based Engineering / Architecture Review
**Authority:** Founder-Controlled | **Execution:** READ-ONLY
**Date:** Tue Dec 15 2026

**Status:** PROPOSAL — No implementation performed. Founder approval required before any file creation, build, or test.

---

## 1. Purpose

Define a minimal working vertical slice that demonstrates the recommended Alternative A (Native C++/Unix) architecture **without expensive AI models or external credits**. The slice proves:

- Native C++20 daemon builds cleanly in Release on the target ARM64 hardware
- Room 2 Judge issues GRANTED/DENIED rulings natively (no Python)
- Green Light requires a valid warrant (fail-closed)
- Unix IPC (AF_UNIX, 0600, HMAC-SHA256, nonce replay protection) works
- Access Control denies AI by default
- Justice log is append-only and tamper-evident
- Fail-closed behavior: daemon restart denies pending authority

---

## 2. Scope (In / Out)

### In scope (the slice)

| Component | Minimal implementation |
|-----------|----------------------|
| `sovereign_daemon` | Single C++20 binary, Release build |
| LawGic (Room 2) | `issue_ruling()` — GRANTED/DENIED based on valid 3FA (TOTP + Undisputed + Flex), all present |
| Warrant | `issue_warrant()` — signed, time-bounded |
| Green Light | `issue_green_light()` — requires valid warrant; DENIED otherwise |
| TokenEngine | HMAC-SHA256 FlexToken mint + verify |
| PredatorGate | Replay protection (nonce store), strike/rate limiting |
| 8CV Engine | 0.27s tick, logs tick count + sector health |
| Access Control | DENY ALL for AI; `is_ai_authorized_for_execution()` always false |
| Unix IPC | AF_UNIX SOCK_STREAM, `/run/sovereign/daemon.sock` (0600), HMAC-framed messages, nonce store |
| Justice Log | Append-only, HMAC session key, tamper-evident |
| `sovereign_shell` | Real PTY (/bin/bash), one AF_UNIX client connection, `QUERY_HEALTH` + `REQUEST_GREEN_LIGHT` commands |

### Out of scope (explicitly NOT in the slice)

- No AI model loaded (llama.cpp, OpenAI, Anthropic not configured)
- No external network access
- No external credits or API keys
- No Monitus (source missing — deferred)
- No Sector 5 SIT (deferred to full build)
- No Python JudgeServer / ERM Server in the authority path (they remain as fallback only, not used by the slice)
- No dashboard, no expansion portal, no command deck UI (reused later, not part of slice)
- No persistence across restart beyond in-memory state (checkpoint added in full build)

---

## 3. Directory Layout (slice only)

```
sovereign-daemon-slice/
├── CMakeLists.txt
├── src/main.cpp
├── src/lawgic.cpp / lawgic.hpp        # issue_ruling, issue_warrant, issue_green_light
├── src/erm.cpp / erm.hpp              # Fixed score 0.80 pass (stub for slice)
├── src/token_engine.cpp / token_engine.hpp  # HMAC-SHA256
├── src/predator_gate.cpp / predator_gate.hpp  # Nonce store + rate limit
├── src/eight_cv.cpp / eight_cv.hpp    # 0.27s tick logging
├── src/access_control.cpp / access_control.hpp  # DENY ALL
├── src/unix_server.cpp / unix_server.hpp        # AF_UNIX + HMAC frames + nonce
├── src/justice_log.cpp / justice_log.hpp        # Append-only HMAC log
├── src/shell.cpp / shell.hpp            # Client: PTY + IPC client
├── config/sovereign.toml              # Minimal config
├── tests/test_slice.cpp               # All slice unit tests
└── README.md                          # Build/run instructions
```

**No existing files modified.** All new files in this directory only.

---

## 4. Behavioral Specification

### 4.1 Daemon startup
```
$ ./build/sovereign_daemon --config config/sovereign.toml
[INIT] Sovereign Daemon v1.0.0-slice
[INIT] Loading config: config/sovereign.toml
[INIT] Initializing TokenEngine (HMAC-SHA256)
[INIT] Initializing PredatorGate (nonce store, rate limit)
[INIT] Initializing 8CV Engine (0.27s tick)
[INIT] Initializing Justice Log (HMAC session key)
[INIT] Binding AF_UNIX socket: /run/sovereign/daemon.sock (mode 0600)
[READY] Daemon ready. Tick #0 at <ts>
[TICK] tick=1 health=NOMINAL energy=250/room
[TICK] tick=2 health=NOMINAL energy=250/room
...
```

### 4.2 Operator shell session
```
$ ./build/sovereign_shell
[SHELL] Connecting to /run/sovereign/daemon.sock...
[SHELL] Connected. Session nonce established.
[SHELL] Type 'health' or 'greenlight <op>' or 'exit'

> health
[DAEMON] tick=15 health=NOMINAL energy=250/room uptime=3.7s

> greenlight reboot
[DAEMON] DENIED: no valid warrant for operation 'reboot'

> greenlight reboot --warrant W001
[DAEMON] GRANTED: Green Light GL-001 for warrant W001, operation 'reboot', expires in 300s
[JUSTICE] HMAC-signed entry: grant GL-001 warrant W001 op=reboot

> exit
[SHELL] Disconnected.
[DAEMON] Client session ended. Nonces purged.
```

### 4.3 Fail-closed behavior (verified in slice)

| Scenario | Expected behavior |
|----------|-------------------|
| `greenlight` without warrant | DENIED |
| `greenlight` with invalid/expired warrant | DENIED |
| AI request (any provider) | DENIED (`is_ai_authorized_for_execution()` = false) |
| Daemon restart | Pending Green Lights invalidated; operator must re-request |
| IPC message without valid HMAC | Rejected, connection dropped |
| Replayed nonce | Rejected |
| Socket permissions | 0600 only (owner read/write) |

---

## 5. Configuration (`config/sovereign.toml`)

```toml
[sovereign]
daemon_name = "sovereign-daemon-slice"
socket_path = "/run/sovereign/daemon.sock"
socket_mode = "0600"
tick_interval_ms = 270
justice_log_path = "/run/sovereign/justice.log"
justice_log_max_bytes = 10485760

[token]
algorithm = "HMAC-SHA256"
key_source = "env:SOVEREIGN_TOKEN_KEY"  # required at runtime, never in repo

[access_control]
ai_default = "deny"
ai_can_execute = false

[eightcv]
tick_interval_ms = 270
rooms = 6
energy_per_room = 300
stabilizer_tax = 50

[predator_gate]
nonce_ttl_seconds = 300
max_strikes = 3
```

**Security rule:** `SOVEREIGN_TOKEN_KEY` must be set via environment variable at runtime. Never committed. Default: daemon refuses to start if unset.

---

## 6. Build & Run Instructions

```bash
# From sovereign-daemon-slice/
mkdir -p build && cd build
cmake .. -DCMAKE_BUILD_TYPE=Release -DCMAKE_CXX_FLAGS="-O2 -Wall -Wextra -Werror"
cmake --build . -j$(nproc)          # EST ~1-2 min on 8-core ARM64
ctest --output-on-failure           # All slice tests pass

# Terminal 1: daemon
export SOVEREIGN_TOKEN_KEY="$(openssl rand -hex 32)"
mkdir -p /run/sovereign
./build/sovereign_daemon --config ../config/sovereign.toml

# Terminal 2: shell
./build/sovereign_shell
# > health
# > greenlight test_op          # expect DENIED
# > greenlight test_op --warrant W001  # expect GRANTED
```

---

## 7. Acceptance Criteria (Slice)

| # | Criterion | Pass condition |
|---|-----------|----------------|
| G1 | Clean Release build | `cmake --build` with `-Werror`, zero warnings |
| G2 | All unit tests pass | `ctest` 100% pass |
| G3 | Green Light deny without warrant | `REQUEST_GREEN_LIGHT` without warrant → DENIED |
| G4 | Green Light grant with warrant | `REQUEST_GREEN_LIGHT` with valid warrant → GRANTED + signed GL |
| G5 | AI always denied | Any AI request → DENIED; `is_ai_authorized_for_execution()` = false |
| G6 | HMAC IPC integrity | Message without valid HMAC → connection dropped |
| G7 | Replay protection | Replayed nonce → rejected |
| G8 | Socket permissions | `/run/sovereign/daemon.sock` mode 0600 |
| G9 | Justice log tamper-evident | Log entries HMAC-verifiable; append-only |
| G10 | Fail-closed on restart | Pending Green Lights invalidated after daemon restart |
| G11 | Memory bound | RSS < 30 MB (measured on target ARM64) |
| G12 | No Python in authority path | `ldd sovereign_daemon` shows no libpython; no Python import |

---

## 8. Estimated Effort

| Activity | EST hours |
|----------|-----------|
| Directory layout + CMakeLists | 2 |
| LawGic + warrant + green_light | 8 |
| TokenEngine (HMAC-SHA256) | 4 |
| PredatorGate (nonce + rate limit) | 6 |
| 8CV tick (0.27s, logging) | 3 |
| Access Control (DENY ALL) | 2 |
| Unix IPC server (AF_UNIX + HMAC + nonce) | 10 |
| Justice log (append-only HMAC) | 4 |
| Shell client (PTY + IPC client) | 8 |
| Unit tests (test_slice.cpp) | 8 |
| Config + README | 2 |
| Build/test/verify on target | 4 |
| **Total EST** | **61 hours (~1.5 weeks, 1 engineer)** |

This is a subset of the W3_MINIMAL_IMPROVEMENT_PROPOSAL Phase 1 (~130 hours, 4 weeks), scoped to the slice only.

---

## 9. Risks (Slice)

| Risk | Mitigation |
|------|------------|
| Native LawGic `issue_ruling()` not yet implemented (currently stub) | Slice implements it as part of G3/G4; test coverage parity with Python JudgeServer required before cutover |
| `SOVEREIGN_TOKEN_KEY` not set | Daemon refuses to start; documented in config |
| `/run/sovereign/` not writable | Slice requires `/run/sovereign/` (0700, operator-owned); create in run.sh |
| ARM64 OpenSSL availability | Verify `libssl-dev` installed; fallback to bundled mini-crypto if needed |
| 0.27s tick drift | `steady_clock` + `sleep_for`; logged; not hard real-time |

---

## 10. Decision Required

**Founder approval required** before:
1. Creating `sovereign-daemon-slice/` directory and files
2. Building or running the slice
3. Measuring RSS/latency on target hardware

**No existing file is modified.** All work is in a new directory. The existing Python JudgeServer / ERM Server remain untouched as fallback until the slice is validated.

**Next:** FM-004-H — Migration, Risk and Recovery Plan.
