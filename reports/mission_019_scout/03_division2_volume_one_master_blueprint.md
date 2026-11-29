# Division 2 Volume One Master Blueprint Recovery
## Mission 019 Scout — Division 2 Sovereign_FC_FLOWStation Architecture Recovery

**Date**: 2026-11-24  
**Source Repository**: `/root/FlowStation-CommandCenter/repos/Sovereign_FC_FLOWStation`  
**Branch**: `main` (HEAD: `47d46a6`)  
**Remote**: `origin` → `https://github.com/jaimerivera1486-byte/Sovereign_FC_FLOWStation.git`  
**Status**: ⚠️ **PARTIAL RECOVERY** — Architecture documented, critical components missing

---

## Executive Summary

Division 2 (Sovereign_FC_FLOWStation) is **FlowStation Volume One** — the original browser-based 4-room sovereign development interface. This is the **master blueprint** for the entire FlowStation architecture.

### Recovery Status: ⚠️ PARTIAL

| Component | Status | Notes |
|-----------|--------|-------|
| Python Pipeline Tools | ✅ COMPLETE | flow_lock, flow_split, flow_sort, flow_integrate, lab_status |
| Python Core Modules | ✅ COMPLETE | ai_session.py, copilot_bridge.py |
| Python Burner Subsystem | ✅ COMPLETE | 5 burner modules |
| Python Pipeline Tests | ✅ COMPLETE | 6 test files recovered |
| TypeScript VS Code Extension | ⚠️ PARTIAL | ~15/20 files recovered; **LayoutManager, Room 3/4, PipelineState MISSING** |
| Room UI HTML Files | ❌ MISSING | 4 room HTML files + build_ui.py NOT in repo |
| Build/Config Files | ✅ COMPLETE | package.json, tsconfig.json, requirements.txt |
| Python Main Server | ✅ COMPLETE | FlowStation-v1.1.0-FC_FLOW.py (1527 lines) |

---

## Volume One Architecture (from FlowStationLab_Notes)

### The Pipeline (FORGE → SPLIT → SORT → INTEGRATE)

```
PHASE 1 — LOGIC FORGE
  You + AI build logic
  Versions compete
  Best wins
  Room Zero signs off
  Room LOCKED ✅

PHASE 2 — MODULAR SPLITTER
  Locked logic in
  Clean modules out
  One job per module

PHASE 3 — UNIX FILE SORTER
  Modules get filed
  Unix-style structure
  Header/Source separated
  Namespaced. Organized.

PHASE 4 — C++ INTEGRATION
  Python logic → C++ precision
  Tight. Fast. Sovereign.
  Mesh ready.
```

### 8CV Fuel Mesh (6-Room Topology)

```
┌─────────────────────────────────────────────────────┐
│  R0: SovereignFuel  — Core power, entropy source    │
│  R1: LogicLock      — Auth & access control         │
│  R2: EvoFuse        — HUB, AI fusion brain          │
│  R3: PassPatrol     — Shared node, crossover        │
│  R4: FlowControl    — Bottom loop giver             │
│  R5: AiZquad        — Bottom loop giver             │
└─────────────────────────────────────────────────────┘
```

**Figure-8 Dual-Loop Topology**:
- **BOTTOM**: R4 + R5 → R2 (encodes) → R3 (decodes+adds) → back
- **TOP**: R1 + R3 → R2 (encodes) → R1 (decodes) → back
- **HUB**: R2 EvoFuse — the AI fusion brain
- **POWER**: R0 Sovereign Fuel — feeds key entropy into every room

---

## Four-Room Browser Interface (Original Design)

### Room Layout (2x2 Grid)

```
┌──────────────────────────┬──────────────────────────────┐
│  ROOM 1                  │  ROOM 2                      │
│  Command Post            │  File Menu + Status          │
│  (Top Left)              │  (Top Right)                 │
├──────────────────────────┼──────────────────────────────┤
│  ROOM 4                  │  ROOM 3                      │
│  AI Chat                 │  Terminal + File System      │
│  (Bottom Left)           │  (Bottom Right)              │
└──────────────────────────┴──────────────────────────────┘
```

### Room Specifications (from Lab Notes)

| Room | Name | Purpose | Key Features |
|------|------|---------|--------------|
| **Room 1** | Command Post | Pipeline control, engine status, room selection | Phase buttons, room status, engine cores, quick actions |
| **Room 2** | File Center | Dual-mode: MiXplorer grid + Code View | Current file, pipeline position, AI pending actions |
| **Room 3** | Execution Terminal | Direct execution, real-time output | Live terminal, lock/verify/status controls |
| **Room 4** | AI Chat | AI Partner (K9 Soldier) | Copilot chat, suggestions, code review, approval buttons |

### UI Data Flow

```
USER INPUT
    ↓
Goes straight to ROOM 3 terminal
    ↓
Piped to tool (make, flow_lock.py, etc)
    ↓
Tool processes
    ↓
Output appears in ROOM 3 terminal
    ↓
Status updates in ROOM 2
    ↓
Menu updates in ROOM 1
    ↓
AI gets context in ROOM 4
```

---

## Version One Implementation (Python)

### Main Server: `FlowStation-v1.1.0-FC_FLOW.py` (1527 lines)

**Architecture**:
- **HTTP Server**: Port 8080 (compiled 4-room UI)
- **WebSocket Server**: Port 8081 (real-time streaming)
- **Pure Python stdlib**: No external dependencies
- **8CV Engine**: 8 concurrent loops at 3.7Hz (270ms cycle)
- **Figure-8 Dual-Loop**: TOP + BOTTOM loops meeting at R2/R3

**Key Components**:

| Component | File | Purpose |
|-----------|------|---------|
| TerminalBridge | `TerminalBridge.ts` | WebSocket/HTTP bridge to Python backend |
| SessionManager | `SessionManager.ts` | PIN/TTL session management |
| SessionPanel | `SessionPanel.ts` | Session UI panel |
| TerminalBridgeFactory | `TerminalBridgeFactory.ts` | Factory pattern |
| PipelineState | (inline in TerminalBridge.ts) | Pipeline state management |
| SessionManager (Python) | `SessionManager.ts` | PIN/TTL session state |

### Pipeline Tools (Python)

| Tool | File | Phase | Purpose |
|------|------|-------|---------|
| `flow_lock.py` | `flow_lock.py` | FORGE | Lock room logic with SHA-256 signature |
| `flow_split.py` | `flow_split.py` | SPLIT | Module splitting (Python AST + C++ regex) |
| `flow_sort.py` | `flow_sort.py` | SORT | Unix file sorting (12 categories) |
| `flow_integrate.py` | `flow_integrate.py` | INTEGRATE | Merge, seal, surface, wire, verify |
| `lab_status.py` | `lab_status.py` | STATUS | Dashboard with pipeline/mesh/engine status |

### Phase Tools Detail

#### flow_lock.py — Phase 1: Logic Locking
- `lock <room> <version>` — Lock room with SHA-256 signature
- `verify <room>` — Verify lock integrity
- `list` — List all locked rooms
- `unlock <room>` — Remove lock (requires confirmation)

#### flow_split.py — Phase 2: Module Splitting
- `split <room>` — Split locked room into modules
- `status <room>` — Show split status
- `list` — List all split rooms
- `clean <room>` — Clean split output

#### flow_sort.py — Phase 3: Unix File Sorter
- `sort <room>` — Sort modules into 12 categories
- `tree <room>` — Show directory tree
- `status <room>` — Show sort status
- `list` — List all sorted rooms

**12 Sort Categories** (by priority):
1. `core` — Core logic, algorithms, main processing
2. `data` — Data models, schemas, structures
3. `io` — Input/output, file operations, streams
4. `validation` — Validators, sanitizers, checkers
5. `utils` — Utilities, helpers, common functions
6. `config` — Configuration, constants, settings
7. `interfaces` — Abstract classes, interfaces, protocols
8. `headers` — C/C++ header files
9. `imports` — Import declarations, dependency maps
10. `tests` — Test files, test cases, fixtures
11. `misc` — Uncategorized files

#### flow_integrate.py — Phase 4: Integration
- `unlock` — Unlock workstation (PIN)
- `lock` — Lock workstation
- `merge <room>` — Merge versions
- `seal <room>` — Seal with SHA-256 signature + surface
- `surface <room>` — Generate AI surface (_surface.py)
- `wire <room>` — Wire into mesh
- `verify <room>` — Verify logic lock
- `access <room> <grant|deny|revoke>` — AI access control
- `audit <room>` — Audit log
- `status` — Full integration status
- `build <room>` — Full pipeline: merge → seal → surface → wire

### Session Management (PIN/TTL)

**Security**: PBKDF2-SHA256 with 260,000 iterations, fixed salt
**TTL**: Configurable (default 4 hours)
**Max Attempts**: 3 (then permanent lock)
**Session File**: `shared/.session` (JSON with expires_at)
**PIN File**: `shared/.pin` (hex hash, mode 0600)

---

## VS Code Extension Architecture (TypeScript)

### Extension Structure

```
src/
├── extension.ts              # Main entry point
├── communication/
│   └── MessageBus.ts         # Inter-room communication
├── pipeline/
│   ├── PipelineState.ts      # Track forge/split/sort/integrate
│   ├── RoomLockManager.ts    # Lock/verify rooms
│   └── EngineManager.ts      # 8 core engine status
├── communication/
│   ├── MessageBus.ts         # Inter-room communication
│   └── TerminalBridge.ts     # Connect to terminal
├── rooms/
│   ├── Room1Panel.ts         # Command Post (top-left)
│   ├── Room2Panel.ts         # File Status (top-right)
│   ├── Room3Panel.ts         # MISSING — Terminal
│   ├── Room4Panel.ts         | MISSING — AI Chat
│   └── LayoutManager.ts      | MISSING — 4-room layout handler
└── webviews/
    ├── room1.html            ← Command Post UI
    ├── room2.html            ← File Status UI
    ├── room3.html            | MISSING
    ├── room4.html            | MISSING
    ├── room1.css
    ├── room2.css
    └── shared.js
```

### Existing TypeScript Files (Recovered)

| File | Status | Purpose |
|------|--------|---------|
| `srcextension.ts` | ✅ | Main entry point |
| `srcroomsRoom1Panel.ts` | ✅ | Command Post webview |
| `srcroomsRoom2Panel.ts` | ✅ | File Status webview |
| `TerminalBridge.ts` | ✅ | Python bridge (1109 lines) |
| `TerminalBridgeFactory.ts` | ✅ | Factory |
| `SessionManager.ts` | ✅ | Session management |
| `SessionPanel.ts` | ✅ | Session UI panel |
| `BridgeConnector.ts` | ✅ | Python bridge connector |
| `AuditTreeView.ts` | ✅ | Audit tree view |
| `MeshTreeView.ts` | ✅ | Mesh tree view |
| `RoomTreeView.ts` | ✅ | Room tree view |
| `SessionPanel.ts` | ✅ | Session panel |
| `StatusBarManager.ts` | ✅ | Status bar |
| `DialogPanel.ts` | ✅ | Dialog UI |
| `CommandRegistry.ts` | ✅ | Command registry |
| `BridgeConnector.ts` | ✅ | Bridge connector |
| `TerminalBridgeFactory.ts` | ✅ | Terminal bridge factory |
| `LayoutManager.ts` | ❌ **MISSING** | 4-room layout handler |
| `PipelineState.ts` | ⚠️ INLINE | Defined inline in TerminalBridge.ts |
| `rooms/Room3Panel.ts` | ❌ **MISSING** | Terminal webview |
| `rooms/Room4Panel.ts` | ❌ **MISSING** | AI Chat webview |
| `rooms/LayoutManager.ts` | ❌ **MISSING** | 4-room layout handler |
| `pipeline/PipelineState.ts` | ⚠️ INLINE | Defined in TerminalBridge.ts |

---

## Missing Critical Components

### 1. LayoutManager.ts (CRITICAL)
**Referenced in**: `srcextension.ts` line 20: `layoutManager = new LayoutManager(context);`
**Purpose**: 4-room 2x2 grid layout management
**Specification from Lab Notes**:
- Room 1: ViewColumn.One (top-left) — Command Post
- Room 2: ViewColumn.Two (top-right) — File Status
- Room 3: Terminal panel (bottom-right) — built-in terminal
- Room 4: Copilot Chat panel (bottom-left) — built-in

### 2. Room 3 Panel (Terminal) — MISSING
**Purpose**: Execution Terminal with live PTY output
**Lab Notes Spec**: Direct command execution, real-time output streaming, Lock/Verify/Status controls

### 3. Room 4 Panel (AI Chat) — MISSING
**Purpose**: AI Partner / K9 Soldier interface
**Features**: AI chat with suggestion system, approval buttons

### 3. PipelineState.ts (EXTRACTION NEEDED)
Currently defined inline in `TerminalBridge.ts` lines 161-178. Needs extraction to separate module.

### 4. Room HTML Files (MISSING - 4 files)
| File | Description |
|------|-------------|
| `room1_command_post.html` | Command Center UI |
| `room2_file_status.html` | File Center UI (MiXplorer + Code View) |
| `room3_terminal.html` | Execution Terminal UI |
| `room4_ai_chat.html` | AI Partner UI |

### 5. Build Script
| File | Purpose |
|------|---------|
| `rooms/build_ui.py` | Compiles 4 rooms → `compiled.html` |

---

## Pipeline State Machine (from TerminalBridge.ts)

```typescript
// Phase definitions
type PipelinePhase = "LOCK" | "SPLIT" | "SORT" | "INTEGRATE" | "VERIFY" | "WIRE" | "SEAL";

// Phase transitions: FORGE → LOCK → SPLIT → SORT → INTEGRATE → VERIFY
```

---

## Key Classes (Python)

### TerminalBridge (TypeScript)
- Command execution engine with real-time stdout/stderr streaming
- Session management (PIN/TTL)
- AI access control (grant/revoke/check)
- Pipeline phase execution (lock/split/sort/integrate)
- Mesh manifest reader
- Logic lock verification
- Token feed for AI agents
- WebSocket server (port 8081) + HTTP server (port 8080)

### FlowStation (Python)
- 8CV Engine with Figure-8 topology
- Key rotation with grace cycles
- Health scoring with buzzkill escalation
- Crossover validation (figure-8 token)
- Reactive optimizer (token rate stabilization)
- WebSocket/HTTP servers

---

## Recovery Actions Required

| Priority | Component | Action |
|----------|-----------|--------|
| CRITICAL | LayoutManager.ts | Reconstruct from Lab Notes 2x2 grid spec |
| CRITICAL | Room3Panel.ts | Implement Terminal webview |
| CRITICAL | Room4Panel.ts | Implement AI Chat webview |
| HIGH | PipelineState.ts | Extract from TerminalBridge.ts |
| HIGH | Room HTML files | Reconstruct from Lab Notes |
| HIGH | build_ui.py | Reconstruct from Lab Notes |
| HIGH | PipelineState.ts (separate) | Extract from TerminalBridge.ts |

---

## Division 2 Source Provenance

| File | Source Path | Target Path | Status |
|------|-------------|-------------|--------|
| FlowStation-v1.1.0-FC_FLOW.py | Root | src/version_one/ | ✅ RECOVERED |
| flow_lock.py | Root | src/pipeline/ | ✅ RECOVERED |
| flow_split.py | Root | src/pipeline/ | ✅ RECOVERED |
| flow_sort.py | Root | src/pipeline/ | ✅ RECOVERED |
| flow_integrate.py | Root | src/pipeline/ | ✅ RECOVERED |
| lab_status.py | Root | src/pipeline/ | ✅ RECOVERED |
| ai_memory.py | Root | src/version_one/ | ✅ RECOVERED |
| TerminalBridge.ts | Root | src/ide/src/ | ✅ RECOVERED |
| TerminalBridgeFactory.ts | Root | src/ide/src/ | ✅ RECOVERED |
| SessionManager.ts | Root | src/ide/src/ | ✅ RECOVERED |
| SessionPanel.ts | Root | src/ide/src/ | ✅ RECOVERED |
| BridgeConnector.ts | Root | src/ide/src/ | ✅ RECOVERED |
| TerminalBridgeFactory.ts | Root | src/ide/src/ | ✅ RECOVERED |
| (all .ts files) | Root/*.ts | src/ide/src/ | ✅ RECOVERED (15/20) |
| package.json | Root | src/ide/ | ✅ RECOVERED |
| tsconfig.json | Root | src/ide/ | ✅ RECOVERED |
| requirements.txt | Root | src/pipeline/ | ✅ RECOVERED |
| pyproject.toml | Root | src/version_one/ | ✅ RECOVERED |
| FlowStationLab_Notes (1).py | Root | reports/ | ✅ RECOVERED |

---

## Missing Components Summary

| Component | Status | Reconstruction Source |
|-----------|--------|----------------------|
| LayoutManager.ts | ❌ MISSING | Lab Notes 2x2 grid spec + srcextension.ts usage |
| Room3Panel.ts | ❌ MISSING | Lab Notes Room 3 spec |
| Room4Panel.ts | ❌ MISSING | Lab Notes Room 4 spec |
| PipelineState.ts | ⚠️ INLINE | Extract from TerminalBridge.ts |
| room1_command_post.html | ❌ MISSING | Lab Notes Room 1 spec |
| room2_file_status.html | ❌ MISSING | Lab Notes Room 2 spec |
| room3_terminal.html | ❌ MISSING | Lab Notes Room 3 spec |
| room4_ai_chat.html | ❌ MISSING | Lab Notes Room 4 spec |
| build_ui.py | ❌ MISSING | Lab Notes build spec |
| PipelineState.ts (separate) | ⚠️ INLINE | Extract from TerminalBridge.ts |

---

## Next Steps for Recovery

1. **Extract PipelineState** from TerminalBridge.ts to separate module
2. **Implement LayoutManager.ts** per Lab Notes 2x2 grid specification
3. **Implement Room3Panel.ts** (Terminal webview) per Lab Notes
4. **Implement Room4Panel.ts** (AI Chat webview) per Lab Notes
5. **Reconstruct Room HTML files** from Lab Notes specifications
6. **Reconstruct build_ui.py** from Lab Notes build specification
7. **Verify TypeScript compilation** with `npx tsc`
8. **Run original Python server** to validate end-to-end

---

**Report Location**: `reports/mission_019_scout/03_division2_volume_one_master_blueprint.md`  
**Android Downloads**: `/storage/emulated/0/Download/03_division2_volume_one_master_blueprint_2026-11-24.md`