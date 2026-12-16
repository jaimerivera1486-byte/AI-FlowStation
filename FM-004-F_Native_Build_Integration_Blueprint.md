# FM-004-F — Native Build and Integration Blueprint

**Mission:** FM-004 — Downloads Intelligence Review & Upgraded Working Build Proposal
**Priority:** HIGH | **Mode:** Evidence-Based Engineering / Architecture Review
**Authority:** Founder-Controlled | **Execution:** READ-ONLY
**Date:** Tue Dec 15 2026

**Status:** PROPOSAL — No implementation performed. Founder approval required before any file creation, modification, commit, or build.

---

## 1. Proposed Directory Structure

```
sovereign-daemon/                      # New native C++20 daemon (Alternative A)
├── CMakeLists.txt                     # Root build: single sovereign_daemon binary + tests
├── src/
│   ├── main.cpp                       # Daemon entry point; signal handling; service init
│   ├── authority/                     # Room 2 Judge + Green Light + Warrants
│   │   ├── lawgic.cpp / lawgic.hpp    # Native C++ LawGic::issue_ruling() (replaces Python JudgeServer)
│   │   ├── warrant.cpp / warrant.hpp  # Signed warrant issuance/validation
│   │   └── green_light.cpp / green_light.hpp  # Green Light issuance (requires valid warrant)
│   ├── erp/                           # Evidence & Resource Management
│   │   ├── erm.cpp / erm.hpp          # C++ ERM scoring (replaces Python ERM Server)
│   │   └── evidence.cpp / evidence.hpp # Evidence bundles, scoring threshold 0.75
│   ├── enforcement/                   # Buzzkill + PredatorGate
│   │   ├── buzzkill.cpp / buzzkill.hpp    # Enforcement tiers (Surgical/Scorched/LiveBurn)
│   │   └── predator_gate.cpp / predator_gate.hpp  # Replay/strike/rate limiting
│   ├── token/                         # TokenEngine + UndisputedCoin + ScrambleBoot
│   │   ├── token_engine.cpp / token_engine.hpp  # HMAC-SHA256 FlexToken
│   │   ├── undisputed_coin.cpp / undisputed_coin.hpp
│   │   └── scramble_boot.cpp / scramble_boot.hpp
│   ├── core/                          # 8CV + FCFlowCore + Energy
│   │   ├── eight_cv.cpp / eight_cv.hpp      # 0.27s tick, sector health
│   │   ├── fc_flow_core.cpp / fc_flow_core.hpp  # Figure-8 token topology
│   │   ├── energy_bank.cpp / energy_bank.hpp    # 300 units/room
│   │   └── stabilizer.cpp / stabilizer.hpp      # 50 units/tick tax
│   ├── ipc/                           # Unix-domain socket server
│   │   ├── unix_server.cpp / unix_server.hpp    # AF_UNIX SOCK_STREAM, 0600 per socket
│   │   ├── nonce_store.cpp / nonce_store.hpp    # Replay protection (nonces + sequences)
│   │   └── hmac_frame.cpp / hmac_frame.hpp      # HMAC-SHA256 framed messages
│   ├── ai/                            # AI Access Control (DENY ALL default)
│   │   ├── access_control.cpp / access_control.hpp
│   │   └── provider_interface.hpp     # C++ abstract base for AI providers
│   ├── console/                       # Execution Console (FORGE→VERIFY)
│   │   └── console.cpp / console.hpp
│   ├── shell/                         # Operator shell client (separate binary)
│   │   └── shell.cpp / shell.hpp      # Real PTY, AF_UNIX client to daemon
│   └── log/                           # Justice Log (HMAC session key)
│       └── justice_log.cpp / justice_log.hpp
├── include/sovereign/                 # Public headers (installed)
├── config/
│   └── sovereign.toml                 # Daemon configuration (providers, socket paths, thresholds)
├── tests/
│   ├── CMakeLists.txt
│   ├── test_lawgic.cpp
│   ├── test_erm.cpp
│   ├── test_green_light.cpp
│   ├── test_buzzkill.cpp
│   ├── test_predator_gate.cpp
│   ├── test_token_engine.cpp
│   ├── test_eight_cv.cpp
│   ├── test_console.cpp
│   ├── test_access_control.cpp
│   ├── test_unix_ipc.cpp
│   ├── test_nonce_store.cpp
│   └── test_justice_log.cpp
├── tools/
│   ├── benchmark_latency.cpp          # Unix IPC round-trip latency
│   └── benchmark_throughput.cpp       # Authority path ops/sec
├── scripts/
│   ├── build.sh                       # cmake -S . -B build -DCMAKE_BUILD_TYPE=Release && cmake --build build -j$(nproc)
│   ├── test.sh                        # ctest --output-on-failure
│   └── run.sh                         # ./build/sovereign_daemon --config config/sovereign.toml
└── docs/
    └── ARCHITECTURE.md                # This blueprint reference
```

**Retained from existing repo (not moved, not deleted):**
- `/root/FlowStation-CommandCenter/repos/AI-FlowStation/src/peu/` — existing C++ PEU core (reference implementation)
- `/root/FlowStation-CommandCenter/repos/AI-FlowStation/command_deck/` — existing command deck (terminal, notes, drawings, AI desks)
- `/root/FlowStation-CommandCenter/repos/AI-FlowStation/dashboard/` — existing dashboard + expansion portal

**New files only** — all under a new directory; no existing file modified without Founder approval.

---

## 2. Component Responsibilities

| Component | Input | Output | Authority boundary |
|-----------|-------|--------|-------------------|
| `main.cpp` | Config file, signals | Daemon process, service lattice | Process lifecycle only |
| `lawgic.cpp` | 3FA tokens (TOTP, Undisputed, Flex) | Signed ruling (GRANTED/DENIED), warrant | **SOLE Green Light issuer** |
| `erm.cpp` | Evidence bundle | Score (0.0-1.0), pass/fail (threshold 0.75) | Scoring only; no GL issuance |
| `green_light.cpp` | Valid warrant + operator request | Green Light (signed, time-bounded) | Requires warrant; no AI issuance |
| `buzzkill.cpp` | Green Light + warrant | Enforcement action (tiered) | Executes only on valid GL+warrant |
| `predator_gate.cpp` | Token, warrant, GL | Allow/deny + strike/rate count | Replay protection, strike tracking |
| `token_engine.cpp` | Key material | HMAC-SHA256 FlexToken (mint/verify) | Token validation only |
| `eight_cv.cpp` | Tick (0.27s) | Sector health, energy accounting | Health observation only |
| `access_control.cpp` | AI request + context | Approve/deny AI request | DENY ALL by default; AI never authorizes |
| `console.cpp` | Pipeline command (FORGE→VERIFY) | Pipeline state, audit events | Execution under Green Light only |
| `unix_server.cpp` | AF_UNIX connections | Typed HMAC-framed messages | Transport only; no authorization |
| `nonce_store.cpp` | Nonce/sequence | Seen/unseen + expiry | Replay prevention |
| `justice_log.cpp` | Audit event | Append-only HMAC-signed log entry | Tamper-evident; no deletion |
| `shell.cpp` (client) | Operator keystrokes | PTY output, daemon queries | No authority; read-only queries |

---

## 3. CMake Architecture

**Root `CMakeLists.txt`:**

```cmake
cmake_minimum_required(VERSION 3.16)
project(SovereignDaemon VERSION 1.0.0 LANGUAGES CXX)
set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_POSITION_INDEPENDENT_CODE ON)
if(NOT CMAKE_BUILD_TYPE) set(CMAKE_BUILD_TYPE Release) endif()

find_package(OpenSSL REQUIRED)
find_package(Threads REQUIRED)
find_package(nlohmann_json 3.9.0 REQUIRED)
find_package(GTest REQUIRED)

enable_testing()

# Source sets
set(AUTHORITY_SRCS src/authority/lawgic.cpp src/authority/warrant.cpp src/authority/green_light.cpp)
set(ERP_SRCS     src/erp/erm.cpp src/erp/evidence.cpp)
set(ENFORCE_SRCS src/enforcement/buzzkill.cpp src/enforcement/predator_gate.cpp)
set(TOKEN_SRCS   src/token/token_engine.cpp src/token/undisputed_coin.cpp src/token/scramble_boot.cpp)
set(CORE_SRCS    src/core/eight_cv.cpp src/core/fc_flow_core.cpp src/core/energy_bank.cpp src/core/stabilizer.cpp)
set(IPC_SRCS     src/ipc/unix_server.cpp src/ipc/nonce_store.cpp src/ipc/hmac_frame.cpp)
set(AI_SRCS      src/ai/access_control.cpp)
set(CONSOLE_SRCS src/console/console.cpp)
set(LOG_SRCS     src/log/justice_log.cpp)
set(MAIN_SRCS    src/main.cpp)

add_executable(sovereign_daemon
    ${MAIN_SRCS} ${AUTHORITY_SRCS} ${ERP_SRCS} ${ENFORCE_SRCS}
    ${TOKEN_SRCS} ${CORE_SRCS} ${IPC_SRCS} ${AI_SRCS} ${CONSOLE_SRCS} ${LOG_SRCS}
)
target_link_libraries(sovereign_daemon PRIVATE OpenSSL::SSL OpenSSL::Crypto Threads::Threads nlohmann_json::nlohmann_json)
target_include_directories(sovereign_daemon PRIVATE include)

# Tests
add_executable(test_sovereign tests/test_*.cpp)
target_link_libraries(test_sovereign PRIVATE GTest::gtest_main GTest::gtest OpenSSL::Crypto)
add_test(NAME sovereign_tests COMMAND test_sovereign)

# Benchmarks (release only)
add_executable(benchmark_latency tools/benchmark_latency.cpp)
target_link_libraries(benchmark_latency PRIVATE OpenSSL::Crypto Threads::Threads)
add_executable(benchmark_throughput tools/benchmark_throughput.cpp)
target_link_libraries(benchmark_throughput PRIVATE OpenSSL::Crypto)

install(TARGETS sovereign_daemon RUNTIME DESTINATION bin)
install(TARGETS test_sovereign RUNTIME DESTINATION bin)
install(DIRECTORY include/sovereign/ DESTINATION include/sovereign)
```

**Build commands:**
```bash
mkdir -p build && cd build
cmake .. -DCMAKE_BUILD_TYPE=Release -DCMAKE_CXX_FLAGS="-O2 -Wall -Wextra -Werror"
cmake --build . -j$(nproc)          # ~1-2 min EST on 8-core ARM64
ctest --output-on-failure           # all tests must pass
./sovereign_daemon --config ../config/sovereign.toml
```

---

## 4. Dependency Graph

```
sovereign_daemon
├── OpenSSL::SSL / OpenSSL::Crypto    # HMAC-SHA256, Ed25519, nonce crypto
├── Threads::Threads                  # std::thread, mutex, atomic
├── nlohmann_json                     # Config parsing, message serialization
└── (internal, acyclic by layer)
    ├── authority/  ← erp/ (evidence), token/ (token validation)
    ├── erp/        ← token/ (token validation for evidence submission)
    ├── enforcement/ ← authority/ (warrant+GL required), token/
    ├── token/      ← (leaf)
    ├── core/       ← token/ (FCFlowCore uses tokens)
    ├── ipc/        ← token/ (HMAC key), core/ (8CV tick for health)
    ├── ai/         ← ipc/ (IPC to query daemon state), authority/ (warrant check for tool use)
    ├── console/    ← authority/ (Green Light required for pipeline), erp/ (evidence recording)
    └── log/        ← ipc/ (HMAC session key)

Dependency rule: No cycles. Authority layer depends downward only; IPC is transport (no authority logic).
```

**No Python dependency** in the daemon or any authority path. Python (if used for tooling) is a separate process connecting as an IPC client.

---

## 5. Runtime Process Model

```
Process 1: sovereign_daemon (PID 1 of the sovereign subsystem)
  - Main thread: signal handling, service lifecycle
  - IPC thread: AF_UNIX accept loop (operator shell, optional Python tooling)
  - 8CV thread: 0.27s tick (steady_clock + sleep_for), sector health, energy replenish
  - Justice log thread: append-only HMAC-signed entries (serialized)
  - Worker pool: bounded (4 threads on 8-core ARM64), for CPU-bound crypto (token mint/verify)
  
Process 2: sovereign_shell (operator client, launched by operator)
  - PTY thread: real forkpty() /bin/bash
  - IPC client thread: AF_UNIX to daemon, read-only queries + operator commands
  - UI thread: terminal rendering (existing command_deck terminal.py logic reused)

Process 3 (optional): python_tooling (research only)
  - AF_UNIX client to daemon, read-only queries
  - CANNOT issue warrants, Green Lights, or enforcement
  - Authenticated as non-operator; DENY ALL for mutations
```

**Failure model:**
- Daemon crash → all authority stops (fail-closed). Shell reconnects on restart; pending authority denied until re-validated.
- IPC client disconnect → daemon cleans up that client's nonces and pending state.
- 8CV tick miss → logged; sector health degraded but authority path continues (fail-closed, no auto-GL).

---

## 6. IPC Contracts

### Socket paths (all 0600, `/run/sovereign/`)
- `/run/sovereign/daemon.sock` — operator shell + optional tooling
- `/run/sovereign/health.sock` — health checks (8CV tick)

### Message framing (HMAC-SHA256)
```
+--------+--------+--------+--------+--------+
|  magic | version|  type  |  len   | nonce  |  12 bytes
+--------+--------+--------+--------+--------+
|                           payload (len bytes)               |
+-------------------------------------------------------------+
|              HMAC-SHA256 (32 bytes, over header+payload)    |
+-------------------------------------------------------------+
```

### Message types (client → daemon)
| Type | Payload | Response |
|------|---------|----------|
| `QUERY_HEALTH` | none | sector health, 8CV tick, memory |
| `QUERY_TOKEN_STATUS` | token_id | valid/invalid, expiry |
| `REQUEST_GREEN_LIGHT` | warrant_id, operation | GRANTED/DENIED + signed GL (operator only) |
| `SUBMIT_EVIDENCE` | evidence_bundle | score, pass/fail |
| `AI_REQUEST` | provider, prompt, context | APPROVED/DENIED (DENY ALL default) |
| `PIPELINE_CMD` | FORGE|LOCK|SPLIT|SORT|INTEGRATE|VERIFY | pipeline state (GL required) |

### Message types (daemon → client)
| Type | Payload |
|------|---------|
| `RULING` | GRANTED/DENIED, signature, nonce |
| `GREEN_LIGHT` | signed GL, warrant_id, expiry |
| `EVIDENCE_SCORE` | score, threshold, pass/fail |
| `ERROR` | code, message, fail-closed=true |

**Integrity:** Every message carries HMAC-SHA256 over header+payload using a per-session key established at connection. Replay rejected via nonce_store (nonce + sequence, 5-minute expiry).

---

## 7. Memory Allocation Strategy

| Strategy | Detail |
|----------|--------|
| **No dynamic allocation in hot path** | Token mint/verify, nonce check, HMAC — stack or preallocated buffers |
| **Fixed-size ring buffers** | Justice log (append-only, configurable max entries, oldest overwritten when full) |
| **Preallocated nonce store** | Open-addressing hash table, fixed capacity, LRU eviction |
| **No Python heap** | Eliminates Python memory overhead (~20-40MB RSS) |
| **Bounded worker pool** | 4 threads (8-core ARM64), queue depth 64; backpressure when full |
| **mmap for large evidence** | Evidence bundles >64KB mmap'd to temp file, not heap |
| **Estimated RSS** | 15-30 MB (daemon) + 5-10 MB (shell) EST; to be measured on target |

---

## 8. AI Provider Interface

```cpp
// include/sovereign/ai/provider_interface.hpp
class AIProvider {
public:
    virtual ~AIProvider() = default;
    virtual std::string id() const = 0;
    virtual bool is_available() const = 0;
    virtual std::string complete(const std::string& prompt, const Context& ctx) = 0;
};

// Access Control (DENY ALL default)
class AccessControl {
public:
    // AI can REQUEST; operator must APPROVE any tool use
    bool request_ai_tool(const std::string& tool, const Context& ctx);   // returns pending
    bool approve_ai_tool(const std::string& request_id, OperatorId op);  // operator only
    bool is_ai_authorized_for_execution() const;                          // always false
};
```

**Providers (behind interface, all DENY by default):**
- `llama.cpp` (local model, config path)
- `OpenAI` (API key from env var only, never in repo)
- `Anthropic` (API key from env var only, never in repo)

**Rule:** No provider can bypass `AccessControl`. `is_ai_authorized_for_execution()` always returns `false`. AI output is advisory only.

---

## 9. Memory/Cache Strategy

| Cache | Content | TTL | Eviction | Security |
|-------|---------|-----|----------|----------|
| Nonce store | Nonce + sequence + timestamp | 5 min | LRU | Replay protection |
| Token cache | Verified token → validity | 10 min | LRU | HMAC-verified tokens only |
| Sector health | 8CV tick output | 1 tick (0.27s) | Overwrite | Observation only |
| Justice log | Append-only audit | None (until rotation) | Rotate at 100MB | HMAC session key |

**No shared cache between client and daemon** — each client has own nonce context; daemon authoritative.

---

## 10. Testing Architecture

| Test layer | Framework | Scope | Pass criterion |
|------------|-----------|-------|----------------|
| Unit tests | GoogleTest | Each component (lawgic, erm, token, predator_gate, eight_cv, nonce_store, justice_log) | 100% pass |
| IPC contract tests | GoogleTest + real sockets | Message framing, HMAC verification, replay rejection | 100% pass |
| Authority fail-closed tests | GoogleTest | Every failure mode (ERM down, judge down, socket down) → DENY | 100% pass (zero fail-open) |
| Integration tests | C++ + shell | Operator issues command via PTY → daemon → GL → enforcement | End-to-end success |
| Benchmarks | Custom | Latency (IPC round-trip), throughput (authority ops/sec) | Measured, compared to baseline |

**Existing gaps to close (per FM-004-B):**
- `test_room2.cpp` not in CMakeLists (36 tests never run) — FIX
- 9 pre-existing Python test failures — FIX or isolate
- Add replay protection tests (nonce store, sequence tracking) — NEW

---

## 11. Build and Installation Commands

```bash
# From the sovereign-daemon directory
mkdir -p build
cd build
cmake .. -DCMAKE_BUILD_TYPE=Release -DCMAKE_CXX_FLAGS="-O2 -Wall -Wextra -Werror"
cmake --build . -j$(nproc)          # Build daemon + tests + benchmarks
ctest --output-on-failure           # Run all tests
./sovereign_daemon --config ../config/sovereign.toml   # Run daemon
# In another terminal:
./build/sovereign_shell              # Operator shell (PTY + IPC client)
```

**Installation:**
```bash
cmake --install build                # Installs sovereign_daemon, test_sovereign, headers
# Runtime: create /run/sovereign/ (0700, operator-owned)
# Config: config/sovereign.toml (providers, socket paths, thresholds)
```

---

## 12. Migration Strategy (from existing implementation)

**Phase 0 — Read-only (current state):**
- No existing files modified. All new files under `sovereign-daemon/`.
- Existing `src/peu/`, `command_deck/`, `dashboard/` preserved as reference.

**Phase 1 — Stand up native daemon (parallel, no cutover):**
- Build `sovereign_daemon` alongside existing `src/peu/` build.
- Verify native LawGic `issue_ruling()` matches Python JudgeServer rulings (property-based tests).
- Verify native ERM scoring matches Python ERM weight table exactly.

**Phase 2 — Cut authority path (Founder approval required):**
- Point operator shell at native daemon IPC (instead of Python JudgeServer socket).
- Remove Python JudgeServer from authority path (TEST_MODE removed, key rotated, socket 0600).
- Remove ERM mock fallback (fail-closed).

**Phase 3 — Decommission Python authority (Founder approval required):**
- Stop Python JudgeServer / ERM Server processes.
- Remove `peu_adapter_python` dependency from command deck (re-wrap to native IPC or remove).
- Retain `src/peu/` source as reference; do not delete.

**Rollback:** Python JudgeServer / ERM Server kept as fallback until C++ validated in production (per S2-E02 MIG-001/002 rollback plan).

---

## 13. Minimal Working Vertical Slice

**Goal:** Demonstrate the architecture without expensive AI models or external credits.

**Scope (single operator workstation, offline):**
1. `sovereign_daemon` with: LawGic (stub ruling: GRANTED/DENIED on valid 3FA), ERM (fixed score 0.80 pass), Green Light, Buzzkill (log-only enforcement), TokenEngine (HMAC-SHA256), 8CV (tick logging), Access Control (DENY ALL), Unix IPC server (0600, HMAC, nonce).
2. `sovereign_shell` with: real PTY (/bin/bash), one AF_UNIX connection to daemon, `QUERY_HEALTH` and `REQUEST_GREEN_LIGHT` commands.
3. No AI model loaded; `AIProvider` interface exists but `llama.cpp`/`OpenAI`/`Anthropic` return "provider not configured" (DENY).
4. No network; no external credits; no external services.

**Acceptance criteria for vertical slice:**
- Daemon builds in Release (-O2) with zero warnings (`-Werror`).
- All unit tests pass (100%).
- Operator shell connects via AF_UNIX, gets health, receives DENIED for Green Light without warrant, GRANTED with valid warrant.
- Justice log append-only, HMAC-verifiable.
- Fail-closed: daemon restart denies pending authority until re-validated.
- RSS < 30MB EST (measure on target).

**Estimated effort:** ~2-3 weeks (1 engineer), subset of W3 Phase 1.

---

## 14. Decision Required

This blueprint proposes new files only under `sovereign-daemon/`; no existing file is modified. **Founder approval is required** before:
1. Creating the `sovereign-daemon/` directory and files
2. Building or testing the daemon
3. Cutting the operator shell to the native IPC path
4. Removing Python JudgeServer / ERM from the authority path

**Next:** FM-004-G — Minimal Working Prototype Specification.
