# AI-FlowStation

**Operator-controlled, local-first AI engineering platform.**
**Sovereign PEU (Privacy Enforcement Unit): foundational privacy and security architecture (Division 1).**
**MexiFLOW Industrial: projected industrial AI orchestration initiative.**

---

## Quick Start — MexiFLOW Industrial Dashboard

```bash
# Clone and enter the repository
cd /root/FlowStation-CommandCenter/repos/AI-FlowStation

# Start MexiFLOW Industrial dashboard (runs on port 8080)
./start_mexiflow.sh

# Access the dashboard at http://localhost:8080
# Or on your phone via Termux: http://<device-ip>:8080

# Stop when done
./stop_mexiflow.sh
```

### Startup Options

```bash
# Run in foreground (blocks terminal, useful for debugging)
./start_mexiflow.sh --foreground

# Skip pipeline demo, start dashboard only
./start_mexiflow.sh --no-demo

# Custom port (default: 8080)
MEXIFLOW_PORT=3000 ./start_mexiflow.sh

# Custom host binding (default: 0.0.0.0 for LAN access)
MEXIFLOW_HOST=127.0.0.1 ./start_mexiflow.sh
```

### Dashboard Features (IMPLEMENTED)

The web dashboard at `http://localhost:8080` provides real-time visibility into:

- **Identity** — MexiFLOW Industrial version, platform, security model
- **Pipeline Status** — All 6 phases (FORGE→LOCK→SPLIT→SORT→INTEGRATE→VERIFY) with execution state
- **Mesh Rooms** — 6 sovereign rooms + demo room with lock status, module counts, versions
- **8-Core Engine** — Visual core status (active/idle)
- **Security** — PEU status, workstation lock state, session expiry, audit log count
- **Resources** — Disk usage, CPU load, memory, platform info
- **Recent Audit** — Last 10 security/audit events with timestamps

The dashboard auto-refreshes every 3 seconds and works on mobile browsers.

---

## Pipeline Demo (IMPLEMENTED)

The startup script runs a complete 6-phase pipeline on the `mexiflow-demo` room:

1. **FORGE** — Prepare development work
2. **LOCK** — Cryptographic logic lock with SHA-256 signature (tamper detection verified)
3. **SPLIT** — AST-based decomposition into modules (functions, classes, constants, config, utils, tests, auth, api)
4. **SORT** — Sovereign categorization into core/config/utils/tests/auth/api directories
5. **INTEGRATE** — Merge, seal, surface generation, mesh wiring, manifest generation
6. **VERIFY** — CrossBolt integrity, Reflex halt, PEU authority, Triage witness, Memory provenance

This demonstrates the full FC_FLOW MESH workflow with Sovereign PEU authorization logic (Green Light workflow coded; PEU adapter currently STUB — JudgeServer not deployed).

---

## Architecture Overview

```
AI-FlowStation (Division 5)          Sovereign PEU (Division 1)          FC_FLOW- (Division 4)
├── Four-room Dashboard              ├── LawGic Judge (Room 2)  ✅       ├── Censor (rebranded Buzzkill) ⚠️
├── Pipeline FORGE→VERIFY  ✅        ├── 8CV Engine (6-room)    ✅       ├── CrossBolt (PIN A/B)        ⚠️
├── Logic Lock (SHA-256)   ✅        ├── Buzzkill Enforcement   ✅       ├── BlackSeal/React/Reflex     ⚠️
├── PTY Terminal (C++)     ✅        ├── PredatorGate           ✅       ├── Monitus (port of Div 3)    ⚠️
├── Memory Depot (Python)  ✅        ├── ERM + Python ERM Server✅       ├── PredatorGate/CrossValidator⚠️
├── Governance/Authority   ✅        ├── Python Judge Server    ✅       └── Sectors S0–S6            🔄 STUB
├── PEU Adapter            🔄 STUB   ├── Room 0 SOC/Apex        ✅       (EvoFuse S2 = 23-line STUB)
├── FC_FLOW Adapter        🔄 STUB   └── ScrambleBoot/War Mode  ✅
├── Triage Adapter         🔄 STUB
├── Native AI Providers    🔄 STUB   Triage Monitus (Division 3)
└── EightCVEngineImpl      🔄 STUB       ├── Monitus Proof Engine (HMAC) ✅
                                    ├── Crossover Node (SHA-256)  ✅
                                    └── Executor Node (XOR verify) ⚠️ MISMATCH
```

**Legend:** ✅ IMPLEMENTED/EVIDENCED | 🔄 IN DEVELOPMENT | ⚠️ EXPERIMENTAL/STUB | 🔄 STUB

---

## Capability Classification (Evidence-Based)

| Capability | Classification | Evidence |
|------------|----------------|----------|
| **AI-FlowStation Four-Room Dashboard** | ✅ IMPLEMENTED | 15+ API endpoints, HTTP 8080, mobile-responsive |
| **Pipeline FORGE→VERIFY** | ✅ IMPLEMENTED | E2E test passes, 74/83 Python tests pass, 17/19 C++ tests pass |
| **Logic Lock (SHA-256 + tamper detection)** | ✅ IMPLEMENTED | 17/17 lock tests pass |
| **PTY Terminal (C++ Operator Shell)** | ✅ IMPLEMENTED | 20/20 C++ tests, 11/11 pybind11 binding tests |
| **Memory Depot + Memory Bank** | ✅ IMPLEMENTED | Python + C++ (SQLite + XChaCha20 + Argon2id) |
| **Governance/Authority Model** | ✅ IMPLEMENTED | 14/14 tests, Green Light workflow coded |
| **Sovereign PEU LawGic (Room 2)** | ✅ IMPLEMENTED | 1,060 lines, 3FA, warrants, GL, threat L1–L5, Room Fall |
| **8CV Engine (Division 1)** | ✅ IMPLEMENTED | 6-room mesh, 0.27s tick, token validation, benchmarks |
| **Buzzkill Enforcement** | ✅ IMPLEMENTED | Warrant+GL required, zero-tolerance, SIT escalation at 3 |
| **PredatorGate (Token HMAC/Replay/Strike/Burn)** | ✅ IMPLEMENTED | Production C++ implementation, mlock, secure_zero |
| **Python Judge Server** | ✅ IMPLEMENTED | Sole Green Light issuer in production, HMAC ruling signatures |
| **Python ERM Server** | ✅ IMPLEMENTED | Evidence scoring (threshold 0.75) |
| **PEU Adapter (AI-FlowStation)** | 🔄 STUB | JudgeServer not deployed (/tmp/sovereign/judge_python.sock) |
| **FC_FLOW Adapter (AI-FlowStation)** | 🔄 STUB | FC_FLOW_CORE_AVAILABLE=FALSE in CMake |
| **Triage Adapter (AI-FlowStation)** | 🔄 STUB | Simulated witnesses only |
| **Native AI Providers** | 🔄 STUB | llama.cpp, OpenAI, Anthropic — all STUB |
| **EightCVEngineImpl (AI-FlowStation)** | 🔄 STUB | Authoritative 8CV in Division 1 |
| **EvoFuse / LawGic Port (AI-FlowStation)** | 🔄 STUB | Authoritative LawGic in Division 1 |
| **CrossBolt / BlackSeal / REFLEX / Censor** | ⚠️ EXPERIMENTAL | Implemented in Div 4, unwired / ERM stub |
| **Triage Monitus Dual Lock** | ⚠️ EXPERIMENTAL | HMAC path vs XOR verify mismatch (Div 3) |
| **FC_FLOW- Sectors S0–S6** | 🔄 STUB | All 23-line boot/shutdown/is_live stubs |

---

## Development Workflow

```bash
# Run tests
cd /root/FlowStation-CommandCenter/repos/AI-FlowStation

# Python pipeline tests (53/53 pass)
.venv/bin/python -m pytest src/pipeline/tests/ -v

# C++ tests (18/19 pass, 95% — CensorTest pre-existing failure)
cd build && ctest --output-on-failure

# Manual pipeline commands
.venv/bin/python src/pipeline/flow_lock.py lock my-room v1
.venv/bin/python src/pipeline/flow_split.py split my-room
.venv/bin/python src/pipeline/flow_sort.py sort my-room
.venv/bin/python src/pipeline/flow_integrate.py unlock  # Enter PIN: 123456
.venv/bin/python src/pipeline/flow_integrate.py merge my-room
.venv/bin/python src/pipeline/flow_integrate.py seal my-room
.venv/bin/python src/pipeline/flow_integrate.py surface my-room
.venv/bin/python src/pipeline/flow_integrate.py wire my-room

# Check status
.venv/bin/python src/pipeline/lab_status.py
```

---

## Mobile/Termux Usage

On Android with Termux + Debian PRoot:

1. Install dependencies: `pkg install python git cmake build-essential libssl-dev`
2. Clone repo to `~/FlowStation-CommandCenter/repos/AI-FlowStation`
3. Run `./start_mexiflow.sh`
4. Access dashboard at `http://localhost:8080` (on device) or `http://<phone-ip>:8080` (from network)

The dashboard is responsive and works on phone screens.

---

## Security Notes

- Workstation requires 6-digit PIN (default demo: `123456`)
- Session expires after 4 hours of inactivity
- All operations audit-logged to `shared/audit.log`
- Sovereign PEU protects LOCK and INTEGRATE phases (Green Light workflow coded; PEU adapter STUB)
- No cloud dependencies — fully local operation
- Google Fonts CDN only external dependency (with fallback stacks)
- No credentials or secrets exposed in dashboard
- **Explicit:** `autonomous_industrial_execution_allowed()` returns `false`

---

## File Structure

```
AI-FlowStation/
├── start_mexiflow.sh              # Main startup script
├── stop_mexiflow.sh               # Shutdown script
├── src/
│   ├── pipeline/
│   │   ├── mexiflow_dashboard.py  # Web dashboard server (1125 lines)
│   │   ├── flow_lock.py           # Phase 1: Logic lock (SHA-256)
│   │   ├── flow_split.py          # Phase 2: AST module split
│   │   ├── flow_sort.py           # Phase 3: Sovereign sort
│   │   ├── flow_integrate.py      # Phase 4-6: Integrate + PIN auth
│   │   ├── lab_status.py          # Terminal status display
│   │   └── tests/                 # pytest test suite (53 tests)
│   ├── operator/shell.cpp         # Real PTY terminal with IPC (20/20 tests)
│   ├── operator/python/operator_shell_python.cpp  # pybind11 bindings
│   ├── execution/console.cpp      # Pipeline execution console (14/14 tests)
│   ├── native_ai/                 # Native AI desk & providers (STUB)
│   ├── security/                  # Security modules
│   ├── peu/                       # PEU adapter (STUB)
│   ├── fc_flow/                   # FC_FLOW adapter (STUB)
│   ├── triage/                    # Triage adapter (STUB)
│   └── ...                        # Other modules
├── build/                         # CMake build output (11 static libs)
├── forge/                         # Phase 1 workspace
├── splitter/                      # Phase 2 output
├── sorter/                        # Phase 3 output
├── integration/                   # Phase 4-6 output (mesh)
└── shared/                        # Session, PIN, audit logs
```

---

## The Three Systems — Clear Distinctions

### AI-FlowStation (Division 5) — The Development Platform
**Status: CORE IMPLEMENTED**
The operator-controlled AI engineering platform: four-room command center, sovereign pipeline, Logic Lock, real PTY terminal, Memory Depot, governance/authority model with Green Light workflow. **PEU/FC_FLOW/Triage adapters are STUB.**

### Sovereign PEU (Division 1) — The Foundational Security Architecture
**Status: AUTHORITATIVE IMPLEMENTATION**
Privacy Enforcement Unit — the foundational privacy and security architecture. Created from moral principles: protection, discipline, justice, human responsibility (inspired by command structures for disciplined containment operations) and Article 16 of the Mexican Constitution (privacy and data protection).

**Authoritative components:** LawGic Judge (Room 2, 1,060 lines), 8CV Engine, Buzzkill, ERM, PredatorGate, Python Judge Server (sole Green Light issuer), Room 0 SOC/Apex, ScrambleBoot, War Mode.
**Known security gaps:** TEST_MODE bypasses all signatures, hardcoded keys, socket chmod 0666, relay unauthenticated.

### FC_FLOW MESH — The Connected Security Architecture
**Division 1:** Buzzkill, PredatorGate, 8CV, ERM, GreenLightTrigger — production implementations.
**Division 4 (FC_FLOW-):** Rebranded namespace (`fc_flow::`/`mesh::`). Censor (rebranded Buzzkill), CrossBolt, BlackSeal, React, Reflex, Monitus witnessing — real implementations but **unwired**; ERM stub makes Censor non-functional; all sectors S0–S6 are STUBs.

### Triage Monitus (Division 3) — Dual Lock Proof Engine
**Status: SPECIALIZED IMPLEMENTATION**
Double-witness cryptographic architecture: Monitus Proof Engine (HMAC-SHA256, 6 components), Crossover Node (SHA-256), Executor Node (order-bound hardware gatekeeper). **Critical mismatch:** Proof engine generates HMAC, executor verifies XOR — incompatible. Tests pass only because they match XOR.

### MexiFLOW Industrial — Projected Industrial Initiative
**Status: PROJECTED / PLANNED**
Industrial AI orchestration initiative: engineering workflows, manufacturing intelligence, operational decision support. **Not a current product.** Does not control PLCs, machinery, SIL systems, or emergency stops. Architecture provides governance, validation, evidence, authorization — execution physical layer remains in certified systems under responsible operators.

---

## Authority Model (Implemented in AI-FlowStation)

```
Operator (rank 5, ultimate authority)
    │
    ▼
Room 2 / LawGic (sole Green Light authority for critical execution)
    │
    ├── AI Partner (surface-only access, proposes only)
    ├── Requires Green Light for: process termination, network restriction, privileged ops, industrial equipment, cross-sector auth, automated execution
    └── Memory Depot: persistent records, session memory wiped on logout
```

**Implemented in:** `governance/authority.py` (14/14 tests), `ai_access_control.cpp` (7/7 tests), `pipeline_auth.cpp` (passes).
**Sovereign PEU LawGic is the authoritative Judge.** AI-FlowStation governance model mirrors this; PEU adapter is STUB.

---

## Design Principles

1. **Public building** — Make it possible for users and developers to create new capabilities.
2. **Modularity** — Keep components expandable and independently maintainable.
3. **Sovereign authority** — Undisputed (Division 1 LawGic) remains the ultimate authority in the PEU model.
4. **Layered security** — FLEX (Division 1) provides subordinate verification and coordination.
5. **Reactive defense** — Security events handled through defined policies and response levels (Buzzkill/Censor).
6. **Controlled execution** — AI never independently acquires authority to execute consequential actions.
7. **Interoperability** — Modules communicate through defined interfaces and shared platform services.
8. **Transparency** — Clearly distinguish implemented capabilities from planned architecture.
9. **Extensibility** — The ecosystem should be able to grow beyond its original applications.
10. **Human operator commands** — AI assists; the operator commands.

---

## Development Status Summary

| Component | Status | Key Evidence |
|-----------|--------|--------------|
| AI-FlowStation Core | ✅ IMPLEMENTED | 53/53 Python tests, 18/19 C++ tests (95%) |
| Sovereign PEU (Div 1) | ✅ IMPLEMENTED | LawGic 1060 lines, 8CV, Buzzkill, JudgeServer |
| Triage Monitus (Div 3) | ✅ IMPLEMENTED (specialized) | Dual Lock HMAC/SHA-256, executor XOR mismatch |
| FC_FLOW- (Div 4) | ⚠️ PARTIAL | Censor/CrossBolt/Reflex real but unwired; sectors STUB |
| Cross-repo Adapters | 🔄 STUB | PEU/FC_FLOW/Triage adapters STUB in AI-FlowStation |
| Native AI Inference | 🔄 STUB | All providers (llama.cpp, OpenAI, Anthropic) STUB |
| MexiFLOW Industrial | 📋 PLANNED | Projected initiative, not a product |

---

## Join the MexiFLOW Founding Community

**Proudly from Mexico to the world.**
From Piedras Negras, Coahuila. Built solo. ARM64. Zero funding. Ships whether funded or not.

MexiFLOW Industrial is developing an industrial AI orchestration initiative built around privacy, security, engineering intelligence, and human supervision. Inspired by command structures for disciplined containment operations and by Article 16 of the Constitución Política de los Estados Unidos Mexicanos (privacy and data protection). **Inspiration, not certification. No government endorsement, military affiliation, or constitutional certification implied.**

We welcome conversations with:

- Developers and software engineers
- AI and automation researchers
- Industrial and cybersecurity specialists
- Technology and strategic partners
- Mentors, investors, and funding connections
- Universities, accelerators, competitions, and innovation programs

We are advancing toward a pre-seed funding milestone. Access to development hardware remains a significant constraint as we work to expand our engineering, testing, and validation capabilities.

Interested in contributing expertise, exploring a collaboration, connecting us with a program, or discussing a potential partnership?

**General contact:** info@mexiflow-industrial.com
**Funding:** funding@mexiflow-industrial.com
**Research:** research@mexiflow-industrial.com
**Founder:** founder@mexiflow-industrial.com

---

AI-FlowStation is our development platform.
MexiFLOW Industrial is our projected industrial initiative.
Sovereign PEU (Privacy Enforcement Unit) remains the foundational part of our security and privacy architecture.

The future is something we build together.