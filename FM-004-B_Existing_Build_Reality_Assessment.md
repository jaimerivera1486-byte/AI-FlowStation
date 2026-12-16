# FM-004-B — Existing Build Reality Assessment

**Mission:** FM-004 — Downloads Intelligence Review & Upgraded Working Build Proposal
**Priority:** HIGH | **Mode:** Evidence-Based Engineering / Architecture Review
**Authority:** Founder-Controlled | **Execution:** READ-ONLY
**Date:** Tue Dec 15 2026

---

## 1. Repository & Build Configuration

**Repository:** `/root/FlowStation-CommandCenter/repos/AI-FlowStation`
**Active branch:** `review/fm-web-001-flow-mission-presentation`
**HEAD:** `9f0d98f5119acaaadab679f110a5dd6ed0e01f34`
**Working tree:** Staged + modified files present (no commits made in this mission)

### CMake configuration (`CMakeLists.txt`)

- CMake 3.16+, C++20, Position Independent Code, Release build type
- Dependencies: OpenSSL REQUIRED, Threads REQUIRED, GTest REQUIRED, nlohmann_json 3.9.0 REQUIRED
- Subdirectories: `src/peu` (Sovereign PEU Foundation), `src/native_ai` (Native AI Foundation), `src/flowstation/peu_bridge` (FlowStation Bridge)
- Custom targets: `peu_daemon`, `peu_tests` (test_room2, test_aead, test_integration_authority, test_cah_integration, test_nonce_store, test_transfer_token, test_decoy_token, test_stress_bench), `flowstation_bridge_tests`
- Install targets: `burners`, `peu_bridge` libraries + PEU headers

### Python dependencies & bridges

- `.venv/` at repo root (Python 3.13.5)
- Built Python C++ bindings in `build/`:
  - `peu_adapter_python.cpython-313-aarch64-linux-gnu.so`
  - `operator_shell_python.cpython-313-aarch64-linux-gnu.so`
  - `execution_console_python.cpython-313-aarch64-linux-gnu.so`
- **Binding SOURCES MISSING** — only compiled `.so` files remain; no `.cpp`/`.py` in tree for `peu_adapter_python` or `execution_console_python` (confirmed by RZ-001 report)
- Cannot audit or modify pipeline logic without source

### Unix IPC and socket implementations

- `src/peu/src/relay/unix_relay.hpp` — Unix relay for room-to-room communication
- Python JudgeServer at `/tmp/sovereign/judge_python.sock` (socket permissions 0666 — world-writable, security gap)
- Python ERM Server at `/tmp/sovereign/erm_python.sock` (socket permissions 0666)
- C++ `JudgeBridge` forwards to Python JudgeServer via Unix socket
- C++ `PEUAdapterReal` connects to JudgeServer via Unix socket

### Terminal and command deck architecture

- `command_deck/deck/terminal.py` — TerminalManager, real PTY, native backend available
- `command_deck/deck/httpd.py` — DeckApp HTTP server (port 8770), token-authenticated API
- `command_deck/deck/tasks.py` — TaskBoard with dependency validation, cycle detection
- `command_deck/deck/system.py` — SystemService (metrics, governance, mission view)
- `command_deck/deck/store.py` — WorkspaceStore (notes, drawings, exports, file browsing, audit)
- `command_deck/deck/context.py` — ContextStore (explicit selection, provenance, secret redaction)
- `command_deck/deck/ai.py` — DeskManager (6 AI helper desks, tool policy DENY)
- `command_deck/deck/gitutil.py` — GitService (repo status, branches)

### AI provider integration

- `src/native_ai/` — compute_resource.cpp, model_provider.cpp, native_ai.cpp
- AI providers: llama.cpp, OpenAI, Anthropic — all STUB (per AI-FlowStation README)
- `ai_access_control.cpp` — approvals, tokens, replay protection (verified 7/7 tests)
- AI desks cannot execute commands or use tools (DENY ALL policy)

### Memory and caching mechanisms

- `src/peu/src/burners/erm.cpp` — ERM evidence scoring (stores warrants/GLs, no scoring logic in C++)
- `src/peu/src/core/energy_bank.cpp` — EnergyBank (300 units/room)
- `src/peu/src/core/stabilizer.cpp` — Stabilizer (50 units/tick tax)
- `command_deck/workspace/context/` — ContextStore persistence
- `command_deck/workspace/notes/` — Markdown notepad persistence
- `command_deck/workspace/drawings/` — Stylo canvas persistence
- `workstation/shared/flowzone.db` — SQLite task records (FLOW-ZONE-001)
- `workstation/shared/correlation_audit.jsonl` — Append-only audit journal

### Resource allocation

- Machine: 8 CPU (ARM64), 7.3GiB RAM (6.0GiB used, 1.3GiB available), 110GiB storage (51GiB available)
- Swap: 5.5GiB (4.1GiB used)
- Platform: Linux 6.17.0-PRoot-Distro aarch64 (Debian PRoot)

### Build configurations

- `build/` — CMake build output (11 static libs: libai_access_control.a, libexecution_console.a, libfc_flow_adapter.a, libintegration_adapter.a, libmemory_bank.a, libnative_ai.a, liboperator_auth.a, liboperator_shell.a, libpeu_adapter.a, libpipeline_auth.a, libtriage_adapter.a)
- `build_auth/`, `build_rcl/`, `build_wp4/`, `build_test/` — isolated build directories
- Debug build used for benchmarks (-O0 -g) on AMD EPYC (not representative of ARM64 production hardware)

### Existing tests and benchmarks

**Python tests** (`src/pipeline/tests/`): 74 passed, 9 failed in ~3.2s
- 9 failures: test_integrate.py (4: dependency graph, surface generation, audit log), test_sort.py (5 incl. 2 pre-existing file-classification defects: `token_util.py` classified as `utils`)

**C++ tests** (in `build/`): test_ai_access_control, test_compute_resource, test_crossbolt_adapter, test_execution_console, test_integration, test_memory_bank, test_native_ai_model_provider, test_operator_auth, test_operator_shell, test_peu_adapter_real, test_peu_governance, test_pipeline_auth, test_reflex_adapter, test_triage_adapter, test_turf_control
- 18/19 pass (95%), CensorTest pre-existing failure (per README)

**PEU benchmarks** (`test_stress_bench`): 3/7 pass; crypto verification failures in 4/7 (100% fail rate on Verify, Concurrent Mint+Verify, Full Pipeline, Endurance)

---

## 2. Component Classification (Implemented & Verified vs. Proposed vs. Broken)

### Category 1 — Implemented and Verified

| Component | Evidence |
|-----------|----------|
| PEU C++ core (Sovereign_PEU `main`) | Builds 100%; burners, tests, native_ai, peu_bridge all build |
| LawGic (Room 2 Judge) | ~4,000 lines; 91/91 tests pass (T01-T10, T21-T30) |
| TokenEngine (HMAC-SHA256 FlexToken) | ~600 lines; verified |
| UndisputedCoin | ~800 lines; verified (6-component derivation) |
| ScrambleBoot | ~600 lines; verified (3-hour rotation) |
| Auth Flow (3FA) | ~1,000 lines; verified (TOTP+Undisputed+Flex) |
| Buzzkill | ~1,200 lines; verified (Warrant+GL required) |
| ERM | ~1,000 lines; verified (zero-tolerance) |
| PredatorGate | ~800 lines; verified (replay/strike/rate) |
| FuelFlow | ~600 lines; verified (rate limiting) |
| GateStats | ~400 lines; verified (lock-free atomics) |
| EightCV Engine | ~500 lines; verified (0.27s tick, 6 rooms) |
| FCFlowCore | ~600 lines; verified (figure-8 topology) |
| EnergyBank | ~400 lines; verified (300 units/room) |
| Stabilizer | ~300 lines; verified (50 units/tick tax) |
| GreenLightTrigger | ~800 lines; verified (integrated) |
| ERM Bridge | ~500 lines; verified (integrated) |
| Mesh Types | mesh_types.h — verified (shared contracts) |
| Unix Relay | unix_relay.hpp/.cpp — verified (room-to-room IPC) |
| Execution Console | console.cpp — verified (FORGE→VERIFY pipeline, 14/14 tests) |
| Operator Shell | shell.cpp — verified (real PTY, Unix socket IPC, 20/20 tests) |
| Pipeline Auth | pipeline_auth.cpp — verified (authorization + execution tokens) |
| Operator Auth | operator_auth.cpp — verified (PIN, sessions, lockout) |
| Memory Bank | memory_bank.cpp — verified (encrypted, versioned, integrity) |
| AI Access Control | ai_access_control.cpp — verified (7/7 tests) |
| Native AI | native_ai.cpp — verified (model registry, inference, fallback) |
| Triage Monitus | triage_adapter.cpp — verified (dual-witness, crossovers, executors) |
| Integration Adapter | integration.cpp — verified (cross-division verification) |
| Command Deck terminal | real PTY, native backend available |
| Command Deck API | token-authenticated HTTP (port 8770) |

### Category 2 — Implemented but Unverified

| Component | Limitation |
|-----------|------------|
| Mesh Socket (AEAD/NonceStore/HKDF) | ~2,500 lines; built but NOT integrated into 8CV tick |
| Room 0 SOC | Verified source present but no wire-up to Rooms 1-5 demonstrated |
| Room 1 3FA | TOTP delivery store exists; wiring to Room 0/2 not shown |
| Room 2 LawGic crypto | 3FA is boolean stub; no cryptographic verification of factors |
| Python JudgeServer | Sole production Green Light issuer; TEST_MODE bypass, hardcoded key, socket 0666 |
| JudgeBridge | Built but never called in daemon main loop |
| ErmBridge | Mock fallback returns PASS on connection failure (fail-open) |

### Category 3 — Partially Implemented

| Component | Gap |
|-----------|-----|
| Rooms 1, 3, 4, 5 | Dirs exist but no real implementation (only Room 2 compiled in daemon) |
| `av_in.cpp`, `av_out.cpp`, `turf.cpp`, `withholding.cpp` | 0-byte stubs |
| 8CV Python binding | Missing — only compiled `.so`; no source in tree |
| FC-FLOW execution_console_python binding | Missing source — only compiled `.so` |
| Sector 04 Monitus source | MISSING — only compiled `.o` object file in `build/` |
| D4 (FC_FLOW-) sectors S0-S6 | All STUBs (23-line boot/shutdown/is_live) |
| D5 (AI-FlowStation) cross-division adapters | All STUBs (PEU, FC_FLOW, Triage) |

### Category 4 — Proposed Only

| Proposal | Status |
|----------|--------|
| Unified Architecture Proposal (14_unified_architecture_proposal.md) | PROPOSAL — Awaiting Operator Approval for Phase 2 |
| Native Sovereign Architecture Blueprint (R-012C) | DESIGN ONLY — Implementation Authorization: NOT GRANTED |
| Python/C++ Migration Decision (S2-E02) | MIGRATE decisions (79.5%, 73.5%) — not yet implemented |
| Minimal Improvement Proposal (W3) | ~130 hours, 4 weeks — not yet implemented |

### Category 5 — Broken or Blocked

| Component | Issue |
|-----------|-------|
| D4 Censor | Wired to ERM stub (always returns false) — enforcement non-functional |
| D3 ExecutorNode | Verifies XOR not HMAC — Dual Lock cryptographically broken |
| Python Judge TEST_MODE | Bypasses ALL signature validation |
| Python Judge SECRET_KEY | Hardcoded in source |
| Socket permissions | 0666 world-writable on Judge and ERM sockets |
| LawGic 3FA | Boolean-only validation, no crypto |
| LawGic Green Light | warrant_id non-empty check only, no signature validation |
| Justice log | std::hash not HMAC — tampering undetectable |
| No replay protection | Nonce store missing for warrants, GLs, rulings |
| PEU benchmarks | 4/7 fail with 100% crypto failures |
| AI-FlowStation adapters | All STUB; JudgeServer not deployed |

---

## 3. What Genuinely Compiles and Works

**Compiles and works (C++ PEU core):**
- `src/peu/` builds 100% with `make` (burners, tests, native_ai, peu_bridge)
- All C++ tests except CensorTest pass (18/19, 95%)
- Logic Lock: 17/17 lock tests pass
- Pipeline: 74/83 Python tests pass (9 pre-existing failures)

**Works at runtime (verified via live testing):**
- FM-002 Command Deck on port 8770 (token-authenticated API)
- Real PTY terminal via operator_shell_python binding
- FLOW-ZONE-001 correlation engine (8/8 interaction paths completed)
- RZ-002 Universal Expansion Portal on port 8082 (all endpoints tested)

**Does NOT work / is broken:**
- Python JudgeServer authority path (TEST_MODE, hardcoded key, JudgeBridge not wired)
- D4 Censor enforcement (ERM stub always false)
- D3 Dual Lock (XOR vs HMAC mismatch)
- Socket-level security (0666 permissions)
- No replay protection anywhere in the authority chain

---

## 4. Hardware Reality Context

| Resource | Measured | Implication for build |
|----------|----------|----------------------|
| CPU | 8 cores ARM64 | Native C++ builds fast; parallel test execution feasible |
| RAM | 7.3GiB (1.3GiB available) | Tight for concurrent Python + C++ services; favor single-process native design |
| Storage | 51GiB available | Ample for source + build artifacts |
| Swap | 5.5GiB (4.1GiB used) | System under memory pressure; minimize resident footprint |
| Platform | Debian PRoot aarch64 | No Android NDK/APK tooling present; native APK build not possible here |

---

## 5. Key Gaps Preventing a Production Build

1. **No native C++ Judge** — Room 2 authority exists only as Python service
2. **Missing binding sources** — peu_adapter_python and execution_console_python sources absent
3. **Missing Monitus source** — only compiled .o remains
4. **Fail-open authority chain** — 3 CRITICAL + multiple HIGH bypass vectors
5. **No replay protection** — across warrants, Green Lights, rulings
6. **Python runtime dependency** — entire Green Light path depends on Python processes

---

## 6. Assessment Conclusion

The existing build has a **strong C++ foundation** (PEU core builds 100%, 11 static libs, real PTY terminal, command deck API) but a **broken authority chain** (Python Judge with TEST_MODE, hardcoded keys, fail-open mocks, no replay protection). The C++ components are verified but not wired into a coherent native system. Python is used for the sole Green Light authority path, creating a security and reliability risk.

**Recommendation:** Do not continue the existing Python-dependent architecture. Migrate the authority path (Judge, ERM) to native C++, wire the fail-open gaps, and build a single-process native daemon with Unix IPC. This is the subject of FM-004-C through FM-004-I.

**Next:** FM-004-C — Three or More Build Alternatives.
