# FLOW OPERATIONS CANONICAL ARCHITECTURE
## Mission R-003A — Authoritative Technical Baseline

**Date:** 2026-11-27  
**Branch:** mission/001-foundation  
**HEAD:** e6196cc  
**Status:** RECONCILED — Single canonical application identified

---

## 1. CANONICAL APPLICATION

### Entry Point
```
Primary:     dashboard/flow-operations.html (125,843 bytes)
Server:      dashboard/flow_server.py (port 8080)
Design:      dashboard/assets/flowstation-design.css
Core JS:     dashboard/assets/flowstation-core.js
Components:  dashboard/assets/components/ (11 files)
```

### Deprecated / Redundant
| Path | Reason |
|------|--------|
| `docs/flow-operations.html` | Exact duplicate of dashboard version |
| `dashboard/server.py` | Legacy MexiFLOW Industrial server (Mission 025) |
| `start_mexiflow.sh` / `stop_mexiflow.sh` | Legacy startup for deprecated server |
| `dashboard/flow_operations.html` (24,925 bytes) | Older version, superseded |

### Startup
```bash
# Canonical startup
./start_flow_operations.sh

# Starts flow_server.py on port 8080
# PID: /tmp/flowstation_dashboard.pid
# Log: /tmp/flowstation_dashboard.log
# Health: http://localhost:8080/api/health
```

---

## 2. ARCHITECTURE OVERVIEW

```
┌─────────────────────────────────────────────────────────────────┐
│                    BROWSER (Flow Operations SPA)                │
│  ┌─────────────┬─────────────┬─────────────┬─────────────────┐  │
│  │ Zone 1      │ Zone 2      │ Zone 3      │ Zone 4          │  │
│  │ Command     │ Mission     │ AI          │ Live Execution  │  │
│  │ Rail        │ Workspace   │ Operations  │                 │  │
│  └─────────────┴─────────────┴─────────────┴─────────────────┘  │
│  ┌─────────────────────────────────────────────────────────────┐ │
│  │ Zone 5: Authority Strip (full width)                        │ │
│  └─────────────────────────────────────────────────────────────┘ │
└─────────────────────────────────────────────────────────────────┘
                              │
                              ▼ HTTP/JSON + WebSocket (planned)
┌─────────────────────────────────────────────────────────────────┐
│              PYTHON SERVER (flow_server.py)                     │
│  ┌──────────────┬──────────────┬──────────────┬──────────────┐  │
│  │ Pipeline API │ Terminal API │ Files API    │ Demo API     │  │
│  │ (in-memory)  │ (simulated)  │ (real fs)    │ (background) │  │
│  └──────────────┴──────────────┴──────────────┴──────────────┘  │
│                              │                                    │
│              ┌───────────────┴───────────────┐                    │
│              ▼                               ▼                    │
│    ┌─────────────────────┐        ┌─────────────────────┐        │
│    │   C++ LIBRARIES     │        │   SYSTEM RESOURCES  │        │
│    │  (NOT BOUND)        │        │  (REAL - /proc, fs) │        │
│    │  • operator_shell   │        │  • CPU/RAM/Disk     │        │
│    │  • execution_console│        │  • Filesystem       │        │
│    │  • peu_adapter      │        │  • Network          │        │
│    │  • fc_flow_adapter  │        │                     │        │
│    │  • native_ai        │        │                     │        │
│    │  • memory_bank      │        │                     │        │
│    └─────────────────────┘        └─────────────────────┘        │
└─────────────────────────────────────────────────────────────────┘
```

---

## 3. COMPONENT REGISTRY

### Core Module
| File | Responsibility |
|------|----------------|
| `flowstation-core.js` | State management, API client, mode/layout controllers, event bus, refresh engine |

### Zone Components (5)
| Component | File | Zone | Mount Point |
|-----------|------|------|-------------|
| CommandRail | `command-rail.js` | 1 | `#zone1` |
| MissionWorkspace | `mission-workspace.js` | 2 | `#zone2` |
| AIOperations | `ai-operations.js` | 3 | `#zone3` |
| LiveExecution | `live-execution.js` | 4 | `#zone4` |
| AuthorityStrip | `authority-strip.js` | 5 | `#zone5` |

### Feature Components (6)
| Component | File | Purpose |
|-----------|------|---------|
| PipelineVisualizer | `pipeline-visualizer.js` | 6-stage pipeline, inspector |
| SyntheticDemo | `synthetic-demo.js` | 9-step pump monitoring |
| FileExplorer | `file-explorer.js` | Tree view, file detail |
| MemoryDepot | `memory-depot.js` | Records, provenance, supersession |
| GovernanceDisplay | `governance-display.js` | Authority, approvals, limitations |
| ProductOverview | `product-overview.js` | Capability matrix, boundaries |

### Design System
| File | Purpose |
|------|---------|
| `flowstation-design.css` | 2000+ lines: tokens, modes, layouts, utilities, components |

---

## 4. STATE MANAGEMENT

### FlowStation Core State (`FS.state`)

```javascript
{
  runtime: {          // From /api/runtime
    identity, version, uptime,
    compute: { cpu, ram, devices },
    pipeline: { phases, current, executions },
    operatorShell: { sessions, ipc }
  },
  services: {         // From /api/services
    peu, fcFlow, nativeAI, triage,
    operatorShell, executionConsole
  },
  system: {           // From /api/system
    hostname, platform, load, disk, network
  },
  pipeline: {         // Pipeline state
    stages: [6 stages],
    currentExecution: null,
    history: [],
    timeline: []
  },
  demo: {             // Synthetic demo
    running, scenario, step, data, proposal, result
  },
  governance: {       // Authority state
    judgeConnected, greenLight, approvals,
    peuAdapter, operatorAuthority
  },
  ui: {               // UI preferences
    mode: 'live'|'elegant'|'hypemode',
    layout: 'hybrid'|'cockpit'|'modular',
    theme: 'dark'|'light'|'auto',
    railExpanded, panels, inspectorOpen
  }
}
```

### Persistence
- **Mode/Layout/Theme:** `localStorage` (survives reload)
- **Pipeline/Executions:** In-memory only (lost on server restart)
- **Terminal sessions:** In-memory only
- **Demo state:** In-memory only

---

## 5. API CONTRACT

### Pipeline Execution

**Create Execution**
```
POST /api/pipeline/executions
{ name, description, operator_id }
→ { execution_id, execution: { steps[10], current_phase, progress } }
```

**Execute Step**
```
POST /api/pipeline/executions/{id}/steps/{step_id}/execute
→ { success, step: { status: COMPLETED|AWAITING_APPROVAL, output } }
```

**Advance Phase**
```
POST /api/pipeline/executions/{id}/phase
{ phase: FORGE|LOCK|SPLIT|SORT|INTEGRATE|VERIFY|COMPLETE|FAILED }
```

**Run Validation**
```
POST /api/pipeline/executions/{id}/validate
{ validator: crossbolt_integrity|reflex_halt|peu_authority|triage_witness|memory_provenance }
→ { passed, details, metrics }
```

### Approvals

**Request**
```
POST /api/approvals/request
{ execution_id, step_id, description, required_role, timeout_minutes }
→ { approval_id }
```

**Approve**
```
POST /api/approvals/approve
{ approval_id, approver_id, role }
```

**Deny**
```
POST /api/approvals/deny
{ approval_id, denier_id, reason }
```

### Terminal

**Create Session**
```
POST /api/terminal/sessions
{ operator_id, command, working_directory, cols, rows }
→ { session_id, session: { buffer } }
```

**Write Input**
```
POST /api/terminal/sessions/{id}/write
{ data: "command\n" }
→ { success }
```

**Read Output** (BROKEN)
```
GET /api/terminal/sessions/{id}/read?max=4096
→ { output, session_id }
```

### Files

```
GET  /api/files?path=/abs/path      → { path, items[{name,path,type,size,modified}] }
GET  /api/files/read?path=/abs/path → { path, content }
POST /api/files/write               → { success, path }
```

### Memory Depot

```
GET  /api/memory?kind=&current=  → { records[{id,kind,title,content,source,created_at,is_stale,tags}] }
POST /api/memory                 → { record }
```

### Demo

```
POST /api/demo/run   { scenario: "pump-monitoring" } → { success, demo }
GET  /api/demo/status                  → { running, step, data, proposal, result }
```

---

## 6. C++ BACKEND — BINDING REQUIREMENTS

### Missing Python Bindings (Priority Order)

| Library | Required Functions | Estimated Effort |
|---------|-------------------|------------------|
| `operator_shell` | `create_session`, `write_input`, `read_output`, `resize`, `list_sessions`, `destroy_session` | High — enables real terminal |
| `execution_console` | `create_execution`, `execute_step`, `approve_step`, `advance_phase`, `run_validation`, `get_audit_log`, `get_execution_log` | High — enables real pipeline |
| `peu_adapter` | `authenticate_operator`, `request_green_light`, `validate_undisputed_token`, `validate_flex_token` | Medium — enables real Green Light |
| `fc_flow_adapter` | `fire_crossbolt`, `verify_crossbolt`, `reflex_halt` | Medium — enables real crypto |
| `native_ai` | `infer`, `infer_stream`, `load_model` | Medium — enables live inference |
| `memory_bank` | `record`, `query`, `verify` | Low — enables real depot |

### Build Integration
```cmake
# Add to CMakeLists.txt
find_package(pybind11 REQUIRED)

# Example for operator_shell
pybind11_add_module(operator_shell_python
    src/operator/shell_python.cpp
)
target_link_libraries(operator_shell_python PRIVATE operator_shell pybind11::module)
```

---

## 7. VISUAL DESIGN SYSTEM — CANONICAL TOKENS

### Colors (Semantic)
```css
--fs-cyan:        #00d4aa;  /* Active info, command */
--fs-amber:       #fbbf24;  /* Execution, warnings */
--fs-green:       #22c55e;  /* Validated, success */
--fs-magenta:     #f472b6;  /* Detection, investigation */
--fs-purple:      #a855f7;  /* Intelligence, analysis */
--fs-red:         #ef4444;  /* Critical, failure */
```

### Surfaces
```css
--fs-surface-0:   #05070a;  /* Obsidian */
--fs-surface-1:   #0a0e14;  /* Graphite */
--fs-surface-2:   #111820;  /* Deep navy */
--fs-surface-3:   #1a2230;  /* Raised */
```

### Modes
| Mode | Accent | Density | Purpose |
|------|--------|---------|---------|
| LIVE | Cyan | Normal | Everyday operations |
| ELEGANT | Purple | Reduced | Presentations |
| HYPEMODE | Amber | Dense | Debug/emergency |

### Layouts
| Layout | Rail | Main | AI Panel | Terminal |
|--------|------|------|----------|----------|
| HYBRID | 64px | 1fr | 320px | 280px |
| COCKPIT | 64px | 2fr | 360px | 200px |
| MODULAR | 220px | 1fr | 340px | 300px |

---

## 8. OPERATIONAL CONSTRAINTS

### Current Limitations
1. **No persistence** — Server restart loses all pipeline/execution/terminal state
2. **Single-threaded** — `http.server` blocks on demo background thread
3. **No WebSocket** — Terminal output polling only, no streaming
4. **No authentication** — API endpoints open (operator_id passed in body)
5. **No C++ binding** — All "real" features simulated in Python

### Security Posture
- Terminal executes simulated commands only
- File API uses absolute paths (traversal possible)
- No authorization checks on any endpoint
- Green Light always returns false (safe fail-closed)
- Demo cannot affect real equipment

---

## 9. NEXT MISSION PRIORITIES

### R-004: Real Backend Binding
1. **pybind11 integration** for `operator_shell` → Real PTY terminal
2. **pybind11 integration** for `execution_console` → Real pipeline execution
3. **Async server migration** (aiohttp/FastAPI) → WebSocket streaming, concurrency
4. **SQLite persistence** → Pipeline/execution survives restart

### R-005: Authority Integration
1. **PEU adapter binding** → Real Green Light requests
2. **Judge socket connection** → `/tmp/sovereign/judge_python.sock`
3. **FC_FLOW core_engine link** → Real CrossBolt (146/50/74), REFLEX

### R-006: AI Runtime
1. **llama.cpp linkage** → Local provider real inference
2. **libcurl integration** → OpenAI/Anthropic external providers
3. **Model registry population** → Real model loading

---

## 10. FILE MANIFEST (Canonical)

```
dashboard/
├── flow-operations.html          # Primary entry point (125,843 bytes)
├── flow_server.py                # Canonical server (45,486 bytes)
├── start_flow_operations.sh      # Startup script
├── stop_flow_operations.sh       # Shutdown script
└── assets/
    ├── flowstation-design.css    # Design system (26,508 bytes)
    ├── flowstation-core.js       # Core module (26,508 bytes)
    └── components/
        ├── command-rail.js       # Zone 1 (11,014 bytes)
        ├── mission-workspace.js  # Zone 2 (15,081 bytes)
        ├── ai-operations.js      # Zone 3 (12,442 bytes)
        ├── live-execution.js     # Zone 4 (12,732 bytes)
        ├── authority-strip.js    # Zone 5 (8,286 bytes)
        ├── pipeline-visualizer.js# Pipeline engine (13,616 bytes)
        ├── synthetic-demo.js     # 9-step demo (11,431 bytes)
        ├── file-explorer.js      # File explorer (12,223 bytes)
        ├── memory-depot.js       # Memory depot (13,426 bytes)
        ├── governance-display.js # Governance (17,723 bytes)
        └── product-overview.js   # Product matrix (18,442 bytes)
```

---

## 11. VERIFICATION CHECKLIST

- [x] Single canonical HTML entry point identified
- [x] Single canonical server identified
- [x] Duplicate files documented
- [x] All 5 zones mapped to components
- [x] All 6 feature components mapped
- [x] Design system catalogued
- [x] State management documented
- [x] API contracts specified
- [x] C++ binding gaps identified
- [x] Visual tokens catalogued
- [x] Operational constraints documented
- [x] Next mission priorities ordered

---

**Authority:** This document establishes the canonical architecture for Flow Operations. All future work (R-004+) must reference this baseline.

**AI ASSISTS. THE OPERATOR COMMANDS.**