# FM-004-C — Three or More Build Alternatives

**Mission:** FM-004 — Downloads Intelligence Review & Upgraded Working Build Proposal
**Priority:** HIGH | **Mode:** Evidence-Based Engineering / Architecture Review
**Authority:** Founder-Controlled | **Execution:** READ-ONLY
**Date:** Tue Dec 15 2026

---

## 1. Alternative A — Native C++ / Unix Architecture

### Overview
A single-process native C++ daemon built on the existing Sovereign PEU C++ core (Division 1 `main` branch), with all authority components (Judge/Room 2, ERM, Green Light, Buzzkill, PredatorGate, 8CV, TokenEngine, UndisputedCoin, ScrambleBoot) implemented natively in C++20. Unix-domain sockets provide IPC between the daemon and a thin CLI/operator shell. No Python runtime in the authority path.

### Core
- **Language:** C++20
- **Build:** CMake, single `sovereign_daemon` executable linking all burners/core/integration modules
- **Process model:** Single daemon process + optional operator shell client (AF_UNIX IPC)
- **Authority:** Room 2 LawGic Judge = sole Green Light issuer (native C++, HMAC-SHA256 rulings)
- **AI integration:** AI Access Control module (DENY ALL by default; explicit operator approval for any tool use; AI never authorizes execution)

### Unix-native process communication
- AF_UNIX sockets (SOCK_STREAM) for daemon ↔ operator shell and daemon ↔ sector adapters
- Socket permissions 0600 (owner-only), abstract namespace optional, no world-writable sockets
- Nonce store + sequence tracking for replay protection on warrants, Green Lights, rulings
- HMAC-SHA256 message integrity on all IPC

### Lightweight resource management
- 8CV engine (0.27s tick) for sector health coordination and energy accounting
- EnergyBank (300 units/room), Stabilizer (50 units/tick tax)
- In-process memory (no external cache server); fixed-size ring buffers for audit journal

### Native execution and verification boundaries
- All crypto: OpenSSL HMAC-SHA256, Ed25519 signatures
- No TEST_MODE, no hardcoded keys, no mock fallbacks (fail-closed by default)
- Justice log: HMAC with session key (not std::hash)
- Build with `-O2 -Wall -Wextra -Werror` (not Debug -O0)

### Modular AI provider integration
- AI provider interface (C++ abstract base): `llama.cpp` (local), `OpenAI`, `Anthropic` — all behind interface, all DENY by default
- Providers loaded via config file; no provider can bypass AI Access Control
- No model files or API keys in repository; credentials injected at runtime via env var only

### Minimal runtime dependencies
- OpenSSL (crypto), pthreads, nlohmann_json (config), GoogleTest (tests)
- No Python interpreter required for any authority or execution path

---

## 2. Alternative B — Hybrid Native Architecture

### Overview
C++ execution core for authority, safety-critical, and real-time paths; Python restricted to optional research, tooling, and non-safety adapters. Unix IPC between independently testable services. Each service owns its state and communicates via typed messages.

### C++ execution core
- Same sovereign daemon as Alternative A (Judge, ERM, Green Light, Buzzkill, 8CV, TokenEngine, PredatorGate, Execution Console, Operator Shell)
- Fail-closed authority chain; replay protection; HMAC on all IPC
- Single binary or small set of cooperating daemons (one per sector boundary)

### Python restricted to optional tooling/adapters
- Python used ONLY for: research scripts, log analysis, benchmark tooling, optional adapters that consume (never issue) authority
- Python adapters connect to C++ daemon via AF_UNIX as **clients only** — read-only queries, no Green Light issuance
- Python processes cannot authenticate as operator; no write path to authority state

### Unix IPC between independent components
- Each sector service: own AF_UNIX socket, own process
- Typed protobuf-like or JSON messages with HMAC integrity
- Service discovery via well-known socket paths in `/run/sovereign/` (0600 per socket)
- Supervisor process restarts crashed services (fail-closed: restart denies pending authority until re-validated)

### Independently testable services
- Each service has own test binary (GoogleTest)
- Integration tests run against real sockets (not mocks)
- Contract tests define IPC message schemas; schema drift fails CI

### Configurable AI providers
- AI provider config in YAML/JSON; provider implementations behind C++ interface
- Python tooling can call providers for research (read-only) but never for execution approval

---

## 3. Alternative C — Optimized Existing Architecture

### Overview
Preserve valuable existing components (C++ PEU core, real PTY terminal, command deck, correlation engine, expansion portal), eliminate unnecessary duplication, improve build configuration, reduce runtime overhead, strengthen testing and integration.

### Preserve valuable existing components
- `src/peu/` C++ core (builds 100%, verified)
- `command_deck/` — terminal, notes, drawings, AI desks, task board, context engine (verified live)
- `workstation/correlation/` — FLOW-ZONE-001 correlation engine (8/8 paths verified)
- `dashboard/expansion_portal/` — RZ-002 Universal Expansion Portal (verified live)
- `build/*.so` bindings — reuse where sources unavailable (re-wrap, don't rebuild)

### Eliminate unnecessary duplication
- Remove duplicate `dashboard/flow-operations.html` copies (docs/ is exact duplicate of dashboard/)
- Remove legacy `dashboard/server.py` (Mission 025 superseded)
- Consolidate `start_mexiflow.sh`/`stop_mexiflow.sh` with command_deck `run.py`
- Single canonical dashboard (flow_server.py port 8080) + command deck (port 8770) + expansion portal (port 8082)

### Improve build configuration
- Single CMakeLists.txt at root (current is already modular; add missing subdirectories for all burners/core)
- Build all test binaries by default (currently test_room2.cpp not in CMakeLists — 36 tests never run)
- Add `-O2` release builds for benchmarks (current benchmarks run Debug -O0)
- Isolated build directories (`build/`) preserved; no in-tree builds

### Reduce runtime overhead
- Replace Python JudgeServer dependency with C++ LawGic `issue_ruling()` (migrate per S2-E02 MIG-001, 79.5%)
- Replace Python ERM mock fallback with C++ ERM scoring (migrate per S2-E02 MIG-002, 73.5%)
- Remove fail-open mocks: ERM mock fallback → deny; TEST_MODE → removed; hardcoded key → env var only
- Socket permissions 0666 → 0600

### Strengthen testing and integration
- Fix 9 pre-existing Python test failures (test_integrate, test_sort)
- Add replay protection tests (nonce store, sequence tracking)
- Add fail-closed tests: every failure mode must deny execution
- CI: build + test on every change; benchmarks on release builds only

---

## 4. Alternative D — Federated Multi-Daemon (proposed, evidence-supported)

### Overview
Extends Alternative B with explicit sector daemons (one per sector: PEU, FC-FLOW, 8CV, Monitus, Sector 5 SIT), each independently deployable, communicating via typed Unix IPC. Sector daemons are independently versioned and restartable. This matches the rebranded Division 4 IParts model and the five-sector correlation requirement.

### Sector daemon model
- **Sector 1 (PEU):** authority, permissions, Green Light — binds Room 2 Judge
- **Sector 2 (FC-FLOW):** orchestration, event routing, correlation — Execution Console
- **Sector 3 (8CV):** memory, resource accounting — 8CV engine + EnergyBank
- **Sector 4 (Monitus):** monitoring, diagnostics, evidence — needs source recovered
- **Sector 5 (SIT):** intelligence, honeypot, escalation — Doom Squad

### Inter-sector IPC
- Typed messages over AF_UNIX with HMAC-SHA256 integrity
- Sector registry (well-known socket paths); health checks every 8CV tick (0.27s)
- Fail-closed: if a sector daemon is unreachable, dependent sectors deny authority

### Evidence support
- RZ-001 report confirms four of five sectors have native C++ implementations; Sector 4 Monitus source missing (only .o)
- SECTOR2 inventory documents 27 implementations across 4 divisions; rebranded IParts model in Division 4

---

## 5. Alternative Summary Table

| Dimension | A: Native C++/Unix | B: Hybrid Native | C: Optimized Existing | D: Federated Multi-Daemon |
|-----------|-------------------|------------------|----------------------|--------------------------|
| Primary language | C++20 | C++20 core + Python tooling | C++20 + Python (reduced) | C++20 per sector |
| Authority path | Native C++ (no Python) | Native C++ (Python read-only) | C++ (migrated from Python) | Native C++ per sector |
| IPC | AF_UNIX (daemon↔shell) | AF_UNIX (service mesh) | AF_UNIX + existing bindings | AF_UNIX (sector mesh) |
| Python runtime | None in authority path | Optional tooling only | Reduced (migrated out) | Optional tooling only |
| Build | Single daemon | Core daemon + service daemons | Existing + fixes | 5 independent daemons |
| Complexity | Low | Medium | Medium | High |
| Testability | High (single binary) | High (per service) | Medium (existing gaps) | High (per service) |
| Deployment | Simple | Moderate | Simple | Complex |

---

## 6. Evaluation Approach (FM-004-D)

Each alternative will be scored in FM-004-D using the engineering evaluation matrix: RAM, CPU, startup time, compilation time, runtime latency, dependency count, storage, maintainability, portability, testability, AI provider flexibility, offline capability, security boundaries, integration complexity, long-term scalability. Measurements will be taken where possible; estimates marked clearly otherwise.

**No alternative is assumed superior before benchmarking.**

**Next:** FM-004-D — Performance and Resource Comparison.
