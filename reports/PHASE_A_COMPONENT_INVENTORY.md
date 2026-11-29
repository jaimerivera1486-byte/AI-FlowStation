# PHASE A — FOCUSED SOURCE INVENTORY
## MISSION R-003 — FLOW OPERATIONS & VISUAL PRESTIGE

**Date:** 2026-11-27  
**Branch:** mission/001-foundation  
**HEAD:** e6196cc  
**Working Tree:** Modified (3 files) + 100+ untracked

---

## 1. EXISTING APPLICATION ENTRY POINTS

| Entry Point | Type | Location | Status |
|-------------|------|----------|--------|
| MexiFLOW Dashboard v1 | Python HTTP Server | `dashboard/server.py` | **WORKING** — Single-file embedded HTML/JS |
| MexiFLOW Dashboard v2 | FastAPI + Python Dashboard | `mexiflow_industrial/web/dashboard.py` | **WORKING** — Industrial operator control center |
| MexiFLOW API Server | FastAPI | `mexiflow_industrial/api/main.py` | **WORKING** — Full REST API with health, telemetry, events, incidents, AI, governance |
| VS Code Extension | TypeScript | `src/ide/src/srcextension.ts` | **PARTIAL** — Room/tree views, commands, session panel |
| C++ Libraries | Static Libraries | `build/lib*.a` | **VERIFIED** — 11 libraries, 15 test suites |

---

## 2. UI FRAMEWORK & STYLES

| Component | Technology | Location | Notes |
|-----------|------------|----------|-------|
| Dashboard v1 | Vanilla HTML/CSS/JS (embedded in Python) | `dashboard/server.py:335-759` | Monospace, cyan accent, responsive grid, demo mode banner |
| Dashboard v2 | Vanilla HTML/CSS/JS (embedded in Python) | `mexiflow_industrial/web/dashboard.py:149-635` | CSS variables, JetBrains Mono, 4-col grid, light/dark support |
| VS Code Extension | VS Code Webview API + TreeView | `src/ide/src/` | Room panels, session panel, mesh/tree/audit views |

**No React/Vue/Svelte framework** — all vanilla JS for zero-dependency Android compatibility.

---

## 3. ROUTES / TABS (Dashboard v1)

| Route | Handler | Description |
|-------|---------|-------------|
| `/` or `/index.html` | `serve_dashboard()` | Main dashboard HTML |
| `/api/state` | `serve_api_state()` | Complete JSON state |
| `/api/runtime` | `serve_api_runtime()` | Runtime/compute/pipeline/shell |
| `/api/services` | `serve_api_services()` | PEU, FC_FLOW, Native AI, Triage, Operator Shell, Execution Console |
| `/api/system` | `serve_api_system()` | System health (load, disk, network) |
| `/api/health` | `serve_health_check()` | Basic health check |
| `/static/*` | `serve_static()` | Returns 404 (embedded) |

**Dashboard v2 Routes:**
| Route | Handler | Description |
|-------|---------|-------------|
| `/` or `/index.html` | `serve_dashboard()` | Industrial dashboard HTML |
| `/api/industrial/status` | `serve_industrial_status()` | Facilities, assets, telemetry, events, incidents, AI, integrations |
| `/api/health` | `serve_health()` | Health check |

---

## 4. RUNTIME STATE SOURCES (Actual, Not Simulated)

| Source | Library | Capability | Verification |
|--------|---------|------------|--------------|
| Compute Resources | `native_ai` (ComputeResourceManager) | CPU, RAM, devices, Android/Termux/PRoot detection | **REAL** — `/proc` + sysfs fallback |
| Operator Shell | `operator_shell` | PTY sessions, IPC Unix socket, session ownership, reconnect | **VERIFIED** — 20/20 tests pass |
| Execution Console | `execution_console` | FORGE→LOCK→SPLIT→SORT→INTEGRATE→VERIFY pipeline, approvals, validations, audit | **VERIFIED** — 14/14 tests pass |
| PEU Adapter | `peu_adapter` | Governance (STUB), Turf Control, Green Light requests, fuel, ERM, Buzzkill | **STUB** — operation-name matching only |
| FC_FLOW Adapter | `fc_flow_adapter` | CrossBolt (fallback), REFLEX, BlackSeal, Censor, Monitus | **PARTIAL** — fallback only, Div 4 core_engine not linked |
| Native AI | `native_ai` | Provider registry, model router, inference engine (STUB providers) | **ARCHITECTURE ONLY** — no live inference |
| Triage Adapter | `triage_adapter` | Witness paths S0/S3/S5 | **STUB** — simulated |
| Memory Bank | `memory_bank` | SQLite + XChaCha20-Poly1305 + Argon2id | **VERIFIED** — tests pass |
| Memory Depot | `memory_depot/depot.py` | Append-only records with current/stale tracking | **WORKING** — Python implementation |

---

## 5. EXISTING VISUAL ASSETS & BRAND

| Asset | Location | Description |
|-------|----------|-------------|
| MexiFLOW Logo | Embedded in dashboards | "MF" icon with cyan/blue gradient |
| TECUANI Campaign | `docs/commanders-choice.html`, `docs/founding-50.html` | Imperial founding collection, separate from operations |
| Color Scheme (v1) | `dashboard/server.py:341-449` | Obsidian `#0a0a0f`, graphite `#11151c`, cyan `#00d4aa`, amber `#ffaa00` |
| Color Scheme (v2) | `mexiflow_industrial/web/dashboard.py:159-171` | CSS variables: `--bg #0a0f1a`, `--accent #00d4aa`, `--warning #fbbf24`, `--danger #ef4444`, `--success #22c55e`, `--purple #a855f7` |
| Typography | Both dashboards | Monospace/JetBrains Mono, 13px base |

---

## 6. OPERATOR SHELL, PTY, IPC, WORKFLOW COMPONENTS

| Component | File | Key Features |
|-----------|------|--------------|
| PTY Session | `src/operator/shell.cpp:35-286` | forkpty, reader thread, scrollback (10k lines), resize, reconnect, cursor catch-up, ownership |
| Shell Manager | `src/operator/shell.cpp:292-567` | 32 max sessions, PEU auth required, Unix socket IPC (line protocol), create/destroy/list |
| Execution Console | `src/execution/console.cpp:24-808` | Pipeline phases, steps with prerequisites, operator approval, Green Light for LOCK/INTEGRATE, validations, audit log, room assignment |
| Pipeline Auth | `src/pipeline_auth/pipeline_auth.cpp` | Wraps execution console with operator auth, memory bank, AI access control, PEU |

---

## 7. AI INTERFACES

| Interface | File | Status |
|-----------|------|--------|
| Native AI Desk | `src/native_ai/native_ai.cpp:8-83` | Session-based, surface-approved, simulated responses |
| Provider Registry | `src/native_ai/native_ai.cpp:101-165` | Register providers, availability check |
| Model Router | `src/native_ai/native_ai.cpp:149-165` | Routes to desk |
| Model Providers (C++) | `src/native_ai/model_provider.cpp` | LlamaCpp (STUB), OpenAI (STUB), Anthropic (STUB), Factory, Registry, InferenceEngine |
| AI Specialists (Python) | `mexiflow_industrial/ai/specialists.py` | 6 roles: reliability, process, safety, environmental, instrumentation, operations |
| AI Orchestrator (Python) | `mexiflow_industrial/ai/orchestrator.py` | Routes requests, challenge phase, consensus |

**Critical:** All providers are STUBs — `simulated: true` in responses. No live model inference.

---

## 8. TESTS (15 Test Suites)

| Test | Library | Status (from CMake) |
|------|---------|---------------------|
| test_peu_governance | peu_adapter | Built |
| test_turf_control | peu_adapter | Built |
| test_crossbolt_adapter | fc_flow_adapter | Built |
| test_reflex_adapter | fc_flow_adapter | Built |
| test_integration | integration_adapter | Built |
| test_triage_adapter | triage_adapter | Built |
| test_native_ai_model_provider | native_ai | Built |
| test_compute_resource | native_ai | Built |
| test_operator_shell | operator_shell | Built |
| test_execution_console | execution_console | Built |
| test_operator_auth | operator_auth | Built |
| test_memory_bank | memory_bank | Built |
| test_ai_access_control | ai_access_control | Built |
| test_pipeline_auth | pipeline_auth | Built |
| test_peu_adapter_real | peu_adapter | Built |

---

## 9. COMPONENT REUSE MAP FOR MISSION R-003

| Mission Requirement | Existing Component | Reuse Strategy |
|---------------------|-------------------|----------------|
| **Three Operating Modes** | None | New: Mode selector in Command Rail, CSS variable themes |
| **Three Workspace Layouts** | Dashboard v2 grid (1-4 cols) | Extend: HYBRID/COMMAND COCKPIT/MODULAR presets |
| **Zone 1: Command Rail** | Dashboard headers | New: Compact nav with project/mission/mode/layout selectors |
| **Zone 2: Mission Workspace** | Industrial dashboard cards | Extend: Active mission, pipeline state, artifacts |
| **Zone 3: AI Operations** | AI Specialist Desk card + Native AI desk | Connect: Provider status, agent assignment, proposal status |
| **Zone 4: Live Execution** | Operator Shell + Execution Console | Integrate: PTY terminal, pipeline execution, IPC |
| **Zone 5: Authority Strip** | Dashboard status badges | Extend: Real PEU/Judge status, pending approvals, validation |
| **Flow Operations Pipeline** | Execution Console phases | Visualize: FORGE→LOCK→SPLIT→SORT→INTEGRATE→VERIFY with inspection |
| **Synthetic Demo** | Telemetry service + AI orchestrator | Build: Pump monitoring with explicit SYNTHETIC labels |
| **File Explorer** | VS Code RoomTreeView + forge/ dir | New: MiXplorer-style + IDE tree in web dashboard |
| **Memory Depot** | memory_depot/depot.py | Expose: Current/stale/verified/proposed via API |
| **Governance Display** | PEU Adapter + Execution Console approvals | Show: Real Green Light state, Room 2 connection, no fabrication |
| **Product Presentation** | TECUANI campaign pages | Separate: Professional overview, capability classification |

---

## 10. BASELINE CONDITION

- **Branch:** `mission/001-foundation`
- **HEAD:** `e6196cc` (feat(alas): finalize Commander's Choice Tecuani Imperial founding collection)
- **Modified files (preserved):** `docs/FOUNDING_ARCHIVE.md`, `docs/commanders-choice.html`, `start_mexiflow.sh`, `stop_mexiflow.sh`
- **Untracked files:** 100+ (reports, build artifacts, mexiflow_industrial, forge, etc.)
- **Build:** Complete in `build/` with 11 static libraries
- **Tests:** 15 executables built, ready to run

---

## 11. NEXT: PHASE B — VISUAL FOUNDATION

Create design tokens, color system, typography, spacing, icons, panel surfaces, responsive behavior as a shared CSS/JS module consumable by both dashboards and future webviews.