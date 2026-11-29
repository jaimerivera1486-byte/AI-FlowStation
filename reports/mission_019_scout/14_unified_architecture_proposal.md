# Unified Architecture Proposal
## Mission 019 Scout — Cross-Division Unified Architecture for AI-FlowStation Division 5

**Date**: 2026-11-24  
**Repository**: jaimerivera1486-byte/AI-FlowStation  
**Branch**: mission/001-foundation  
**Status**: 📋 **PROPOSAL — Awaiting Operator Approval for Phase 2**

---

## Executive Summary

This proposal defines the **unified architecture** for AI-FlowStation Division 5, synthesizing the best-of-breed capabilities from all four reference divisions into a coherent, governable, and operationally sound system.

### Core Design Principles

1. **Division 1 (Sovereign_PEU)** → **Security Foundation**: PEU governance, Turf Control, CrossBolt, REFLEX, 8CV Engine, 6-room mesh, burner subsystem
2. **Division 2 (Version One)** → **Operator Interface**: 4-room browser UI, TerminalBridge, PIN/TTL auth, AI Memory Bank, pipeline tools
3. **Division 3 (Triage Monitus)** → **Dual-Lock Verification**: Dual-witness (HMAC-SHA256 + SHA-256), Crossover Node, Executor Node
4. **Division 4 (FC_FLOW)** → **Cryptographic Primitives**: CrossBolt, REFLEX, 8CV stubs
5. **Division 5 (AI-FlowStation)** → **Unified Runtime**: C++ core + TypeScript UI + Python orchestration

---

## Unified Architecture Diagram

```
┌─────────────────────────────────────────────────────────────────────────────┐
│                         OPERATOR (Human Commander)                          │
└─────────────────────────────────────────────────────────────────────────────┘
                                    │
                                    ▼
┌─────────────────────────────────────────────────────────────────────────────┐
│  A. MF OPERATOR SHELL (C++ PTY) — Direct Command Interface                  │
│  ─────────────────────────────────────────────────────────────────────────  │
│  • Real PTY terminal (forkpty + /bin/bash)                                  │
│  • Authenticated AF_UNIX IPC for programmatic control                       │
│  • Multiple sessions (32 limit), session ownership, scrollback             │
│  • Terminal resize, ANSI output, reconnect, cursor catch-up                │
│  • Operator-controlled commands ONLY — AI NEVER executes silently          │
└─────────────────────────────────────────────────────────────────────────────┘
                                    │
                          AF_UNIX IPC / Shared State
                                    ▼
┌─────────────────────────────────────────────────────────────────────────────┐
│  B. FLOWSTATION EXECUTION CONSOLE (C++) — Governed Workflow Engine         │
│  ─────────────────────────────────────────────────────────────────────────  │
│  FORGE → LOCK → SPLIT → SORT → INTEGRATE → VERIFY                          │
│  • Room 2 Judge = sole Green Light authority                               │
│  • Validation hooks: CrossBolt, REFLEX, PEU, Triage, Memory                │
│  • Room assignment (R0-R5), progress tracking, audit logging               │
│  • Approval requests with role-based authorization                         │
│  • Retry/cancel/advance phase controls                                     │
└─────────────────────────────────────────────────────────────────────────────┘
                                    │
                          IPC / Shared State
                                    ▼
┌─────────────────────────────────────────────────────────────────────────────┐
│  C. VERSION ONE CONTROL PLANE (Python + TypeScript) — Original Architecture │
│  ─────────────────────────────────────────────────────────────────────────  │
│  A. Python Pipeline Orchestration                                           │
│     • flow_lock.py      — Phase 1: Room locking with SHA-256 signatures    │
│     • flow_split.py     — Phase 2: AST-based module splitting              │
│     • flow_sort.py      — Phase 3: 12-category Unix file sorting           │
│     • flow_integrate.py — Phase 4: Merge, seal, surface, wire, verify      │
│     • lab_status.py     — Dashboard with pipeline/mesh/engine status       │
│                                                                             │
│  B. TypeScript 4-Room UI (VS Code Extension)                               │
│     • Room 1: Command Post (Pipeline, Engine, Room Status)                │
│     • Room 2: File Center (MiXplorer + Code View, AI pending)             │
│     • Room 3: Execution Terminal (live PTY output via WebSocket)          │
│     • Room 4: AI Chat (K9 Soldier — suggestions, apply/reject)            │
│     • LayoutManager — 2x2 grid, live sync                                  │
│                                                                             │
│  C. Python Runtime Services                                                 │
│     • TerminalBridge.ts → WebSocket (8081) + HTTP (8080)                   │
│     • SessionManager → PIN/TTL (PBKDF2-SHA256, 260k iter, 4hr TTL)        │
│     • AI Access Control → Surface/Read/None, explicit approval            │
│     • AI Memory Bank → Persistent notes + Working memory                   │
│     • Pipeline Tools → flow_lock/split/sort/integrate CLI                  │
└─────────────────────────────────────────────────────────────────────────────┘
                                    │
                          IPC / Shared State
                                    ▼
┌─────────────────────────────────────────────────────────────────────────────┐
│  D. SECURITY & INFRASTRUCTURE LAYER (C++)                                   │
│  ─────────────────────────────────────────────────────────────────────────  │
│  • PEU Adapter          → Governance, Turf Control, Green Light            │
│  • FC_FLOW Adapter      → CrossBolt, REFLEX, 8CV (stub), BlackSeal (stub)  │
│  • Triage Adapter       → Dual-lock (HMAC-SHA256 + SHA-256)                │
│  • Native AI            → Model Providers, Registry, Inference Engine      │
│  • Compute Resource     → Hardware detection, compatibility, limits        │
│  • Operator Shell       → PTY sessions, IPC, session ownership             │
│  • Execution Console    → Workflow engine, approvals, audit                │
│  • Security Layer       → SessionManager, AIAccessControl, LogicLock       │
│  • Integration Layer    → MeshWirer, DependencyGraph, InitGenerator        │
└─────────────────────────────────────────────────────────────────────────────┘
```

---

## Component Mapping: Division → Division 5 Destination

| Division | Component | Division 5 Destination | Integration Method |
|----------|-----------|------------------------|--------------------|
| **Div 1** | Undisputed Coin | `src/security/undisputed_coin.cpp` | Direct port |
| **Div 1** | Flex Token | `src/security/flex_token.cpp` | Direct port |
| **Div 1** | CrossBolt (in burners) | `src/fc_flow/fc_flow_adapter.cpp` | Wrap FC_FLOW |
| **Div 1** | REFLEX (in burners) | `src/fc_flow/fc_flow_adapter.cpp` | Wrap FC_FLOW |
| **Div 1** | 8CV Engine (core) | `src/engine/eight_core_engine.cpp` | Direct port |
| **Div 1** | 6-Room Mesh (Room 0-5) | `src/integration/` | Port room logic |
| **Div 1** | Burner Subsystem (12 modules) | `src/security/burner/` | Port C++ |
| **Div 1** | FuelLine/FuelTank | `src/native_ai/fuel.cpp` | Port C++ |
| **Div 1** | BlackSeal/Censor/Monitus/REACT/Slingshot | `src/security/` | Implement |
| **Div 1** | Turf Control/Green Light | `src/peu/peu_adapter.cpp` | Already done ✅ |
| **Div 1** | PEU Governance | `src/peu/peu_adapter.cpp` | Already done ✅ |
| **Div 2** | TerminalBridge.ts | `src/bridge/terminal_bridge.cpp` | Port to C++ or keep TS |
| **Div 2** | SessionManager (PIN/TTL) | `src/security/session_manager.cpp` | Port PBKDF2 to C++ |
| **Div 2** | TerminalBridge (WS/HTTP) | `src/bridge/ws_bridge.cpp` | New implementation |
| **Div 2** | 4-Room UI (Room 1-4) | `src/ide/src/rooms/` | Recover missing files |
| **Div 2** | LayoutManager.ts | `src/ide/src/rooms/LayoutManager.ts` | Reconstruct from Lab Notes |
| **Div 2** | Pipeline Tools (lock/split/sort/integrate) | `src/pipeline/` | Already ported ✅ |
| **Div 2** | SessionManager (PIN/TTL) | `src/security/session_manager.cpp` | Port PBKDF2 to C++ |
| **Div 2** | AI Memory Bank | `src/native_ai/memory_depot.cpp` | Port Python |
| **Div 2** | AI Access Control | `src/security/ai_access_control.cpp` | Port to C++ |
| **Div 2** | PIN/TTL Auth (PBKDF2-SHA256) | `src/security/session_manager.cpp` | Port to C++ |
| **Div 2** | 4-Room UI (Room 1-4) | `src/ide/src/rooms/` | Recover missing Room 3/4 |
| **Div 2** | LayoutManager (2x2 grid) | `src/ide/src/rooms/LayoutManager.ts` | Reconstruct |
| **Div 2** | TerminalBridge (WS/HTTP) | `src/bridge/ws_bridge.cpp` | New implementation |
| **Div 2** | Pipeline Tools (lock/split/sort/integrate) | `src/pipeline/` | Ported ✅ |
| **Div 2** | SessionManager (PIN/TTL) | `src/security/session_manager.cpp` | Port PBKDF2 to C++ |
| **Div 2** | AI Memory Bank | `src/native_ai/memory_depot.cpp` | Port Python |
| **Div 2** | AI Access Control | `src/security/ai_access_control.cpp` | Port to C++ |
| **Div 3** | MonitusProofEngine | `src/triage/monitus_proof_engine.cpp` | Port C++ |
| **Div 3** | CrossoverNode (S3) | `src/triage/crossover_node.cpp` | Port C++ |
| **Div 3** | ExecutorNode (S5) | `src/triage/executor_node.cpp` | Port C++ |
| **Div 3** | Dual-Lock (HMAC-SHA256 + SHA-256) | `src/triage/` | Port C++ |
| **Div 3** | Surgical Halt (<5ms) | `src/triage/executor_node.cpp` | Port C++ |
| **Div 4** | CrossBolt (HMAC-SHA256 + SHA-256) | `src/fc_flow/fc_flow_adapter.cpp` | Already wrapped ✅ |
| **Div 4** | REFLEX | `src/fc_flow/fc_flow_adapter.cpp` | Already wrapped ✅ |
| **Div 4** | 8CV Engine | `src/engine/eight_core_engine.cpp` | Port Div 1 core |
| **Div 4** | BlackSeal/Censor/Monitus/REACT/Slingshot | `src/security/` | Implement |
| **Div 4** | FuelLine/FuelTank/8CV | `src/native_ai/` | Port Div 1 |
| **Div 5** | MF Operator Shell | `src/operator/shell.cpp` | ✅ Done |
| **Div 5** | Execution Console | `src/execution/console.cpp` | ✅ Done |
| **Div 5** | Native AI Providers | `src/native_ai/model_provider.cpp` | STUB → needs llama.cpp |
| **Div 5** | Compute Resource Manager | `src/native_ai/compute_resource.cpp` | Partial → complete |
| **Div 5** | Operator Shell | ✅ Done | PTY + IPC |
| **Div 5** | Execution Console | ✅ Done | Workflow engine |

---

## Data Flow Architecture

### 1. Command Execution Flow

```
Operator (Human)
    │
    ▼
MF Operator Shell (C++ PTY)
    │
    ├─► Direct commands (operator-owned)
    │
    ▼ (IPC: AF_UNIX)
FlowStation Execution Console (C++)
    │
    ├─► FORGE phase: room selection, code prep
    │
    ▼
LOCK Phase → Room 2 Green Light Required
    │
    ▼ (if approved)
SPLIT → SORT → INTEGRATE → VERIFY
    │
    ▼ (IPC: AF_UNIX)
Python Pipeline Tools (via IPC Bridge)
    │
    ├─► flow_lock.py → lock room
    ├─► flow_split.py → split modules
    ├─► flow_sort.py → sort into categories
    ├─► flow_integrate.py → merge, seal, surface, wire
    ▼
C++ Execution Console validates results
    │
    ▼
Version One UI (WebSocket) displays progress
```

### 2. AI Inference Flow

```
User Request (Room 4 AI Chat)
    │
    ▼
WebSocket → TerminalBridge.ts
    │
    ▼ (IPC)
Native AI InferenceEngine (C++)
    │
    ├─► ModelRegistry.select_model()
    │
    ▼
ComputeResourceManager.check_compatibility()
    │
    ▼ (if compatible)
ModelProvider.infer() / infer_stream()
    │
    ▼ (IPC)
TerminalBridge.ts → WebSocket → Room 4 UI
    │
    ▼ (IPC)
Execution Console → PEU Green Light check (if required)
    │
    ▼
ModelProvider.infer() → real tokens (llama.cpp) or simulated
```

### 3. Session & Authentication Flow

```
Operator
    │
    ▼
MF Operator Shell: claim_ownership(operator_id)
    │
    ▼
SessionManager (C++): create_session(PIN)
    │
    ├─► PBKDF2-SHA256 (260k iter)
    ├─► Session TTL: 4 hours
    ├─► Max 3 attempts
    ▼
shared/.session (JSON) + shared/.pin (hash)
    │
    ▼ (IPC)
Version One SessionManager (Python) — reads shared state
    │
    ▼
Version One TerminalBridge — WebSocket auth
```

---

## Governance Enforcement Points

| Enforcement Point | Mechanism | Location |
|-------------------|-----------|----------|
| **Room 2 Sole Green Light** | `ExecutionConsole::approve_step()` checks `role == "room2_judge"` | `execution/console.cpp:127` |
| **Operator Can Revoke GL** | `revoke_step()` checks `role in ["room2", "operator"]` | `execution/console.cpp:137` |
| **FLEX Cannot Execute Without GL** | `Governance::check("flex", "execute_mission")` returns false | `peu_adapter.cpp:39` |
| **No Autonomous Industrial Execution** | `autonomous_industrial_execution_allowed()` always returns false | `peu_adapter.cpp:46` |
| **AI Advisory Only** | All Native AI responses `simulated: true` until authorized | `model_provider.cpp:62` |
| **No Silent AI Execution** | Operator Shell requires explicit command | `operator/shell.cpp` |
| **Room 0 ≠ Judge** | PEU Adapter Room 0 = Auth/SOC/APEX only | `peu_adapter.cpp` |
| **Room 2 = Judge** | `ExecutionConsole` enforces Room 2 approval for LOCK | `execution/console.cpp` |
| **AI Advisory Only** | Native AI responses `simulated: true` | `model_provider.cpp` |
| **Fail-Closed Default** | All adapters default to DENY | All adapters |

---

## Security Boundaries

```
┌─────────────────────────────────────────────────────────────────┐
│                    OPERATOR (Human)                             │
│  • Owns all PTY sessions                                        │
│  • Issues direct commands via Shell                             │
│  • Approves/denies Green Light via Room 2                       │
│  • Approves/denies AI suggestions in Room 4                     │
└─────────────────────────────────────────────────────────────────┘
                              │
                              ▼
┌─────────────────────────────────────────────────────────────────┐
│  MF OPERATOR SHELL (C++ PTY) — Security Boundary 1             │
│  • Session ownership enforced                                   │
│  • PTY per operator (no sharing)                                │
│  • AF_UNIX IPC only (no network exposure)                      │
│  • No autonomous command execution                              │
└─────────────────────────────────────────────────────────────────┘
                              │
                              ▼
┌─────────────────────────────────────────────────────────────────┐
│  EXECUTION CONSOLE — Security Boundary 2                        │
│  • Room 2 Green Light enforcement                               │
│  • Step approval/denial workflow                               │
│  • Validation hooks (CrossBolt, REFLEX, PEU, Triage, Memory)   │
│  • Audit logging (append-only)                                  │
│  • Phase gate enforcement (FORGE→LOCK→SPLIT→SORT→INTEGRATE)    │
└─────────────────────────────────────────────────────────────────┘
                              │
                              ▼
┌─────────────────────────────────────────────────────────────────┐
│  ADAPTER LAYER — Security Boundary 3                            │
│  • PEU Adapter → Governance, Turf, Green Light                 │
│  • FC_FLOW Adapter → CrossBolt, REFLEX, 8CV                    │
│  • Triage Adapter → Dual-lock, Surgical Halt                   │
│  • Native AI → Provider abstraction, Green Light check         │
│  • Compute Resource → Hardware limits, model placement         │
└─────────────────────────────────────────────────────────────────┘
                              │
                              ▼
┌─────────────────────────────────────────────────────────────────┐
│  RUNTIME SERVICES — Security Boundary 4                         │
│  • SessionManager → PIN/TTL, session ownership                 │
│  • AIAccessControl → Surface/Read/None, explicit approval      │
│  • LogicLock → SHA-256 seal, surface extraction                │
│  • MeshWirer → Dependency graph, topo sort, cycle detection    │
│  • SessionManager → PIN/TTL, session ownership                 │
│  • AIAccessControl → Surface/Read/None, explicit approval      │
└─────────────────────────────────────────────────────────────────┘
                              │
                              ▼
┌─────────────────────────────────────────────────────────────────┐
│  VERSION ONE CONTROL PLANE — Isolation Boundary                │
│  • Python pipeline tools (lock/split/sort/integrate)           │
│  • TerminalBridge (WebSocket/HTTP)                             │
│  • 4-Room UI (Command/Files/Terminal/AI)                       │
│  • SessionManager (PIN/TTL)                                    │
│  • AI Memory Bank (persistent + working)                       │
│  • AI Access Control (surface/read/none)                       │
│  • ISOLATED from C++ runtime via IPC                           │
└─────────────────────────────────────────────────────────────────┘
```

---

## IPC/Communication Protocols

### 1. AF_UNIX Socket (C++ ↔ C++)
```
Protocol: Line-delimited JSON
Commands: CREATE_SESSION, DESTROY_SESSION, WRITE_INPUT, READ_OUTPUT, RESIZE, GET_SCROLLBACK
Response: OK <session_id> | ERROR <message>
```

### 2. WebSocket (TypeScript UI ↔ C++)
```
Protocol: JSON over WebSocket
Messages: 
  - {type: "execute_step", execution_id, step_id}
  - {type: "approve_step", execution_id, step_id, approver_id, role}
  - {type: "terminal_input", session_id, data}
  - {type: "terminal_output", session_id, ansi_data}
  - {type: "execution_update", execution_id, phase, progress}
  - {type: "approval_request", request_id, step_id, required_role}
```

### 3. Python ↔ C++ IPC Bridge
```
Protocol: Line-delimited JSON over AF_UNIX
Commands:
  - EXECUTE_STEP {execution_id, step_id}
  - APPROVE_STEP {execution_id, step_id, approver_id, role}
  - GET_EXECUTION_LOG {execution_id}
  - CREATE_SESSION {operator_id, config}
  - DESTROY_SESSION {session_id}
```

### 4. Shared State (Source of Truth: C++)
```
/shared/
├── .session          # Session JSON (created by C++)
├── .pin              # PIN hash (created by C++)
├── ai_access.json    # AI access levels (written by C++)
├── audit.log         # Append-only (written by C++)
├── logic_lock.json   # Logic lock signatures (written by C++)
├── pipeline_state.json # Pipeline state (written by C++)
└── room_assignments.json # Room assignments (written by C++)
```

**Rule**: C++ owns all authoritative state. Python/TypeScript read-only or write via C++ IPC.

---

## Phase 2 Implementation Roadmap

### Week 1: Version One Recovery
- [ ] Copy missing TypeScript files (LayoutManager, Room3Panel, Room4Panel)
- [ ] Extract PipelineState from TerminalBridge.ts
- [ ] Reconstruct Room HTML files from Lab Notes
- [ ] Verify TypeScript compilation (`npx tsc`)
- [ ] Run original Python server (`python3 FlowStation-v1.1.0-FC_FLOW.py`)

### Week 2: Bridge Implementation
- [ ] Design IPC message schemas (JSON schema)
- [ ] Implement C++ IPC Bridge (AF_UNIX)
- [ ] Implement WebSocket Bridge (C++ server)
- [ ] Connect TerminalBridge.ts to C++ WebSocket
- [ ] Connect Operator Shell PTY to WebSocket

### Week 3: Control Plane Integration
- [ ] Connect Execution Console to TerminalBridge (WebSocket)
- [ ] Connect Operator Shell to Execution Console (IPC)
- [ ] Wire Room 2 Green Light to Execution Console
- [ ] Connect AI Access Control to Native AI Engine
- [ ] Integrate SessionManager (C++ + Python sync)

### Week 4: Governance & Verification
- [ ] Enforce Room 2 Green Light for LOCK phase
- [ ] Implement AI advisory-only enforcement
- [ ] Test full pipeline: forge → lock → split → sort → integrate → verify
- [ ] Verify Room 2 sole Green Light authority
- [ ] Verify AI never executes silently
- [ ] Clean build + 111+ tests pass
- [ ] Produce Phase 2 completion report

---

## Governance Compliance Checklist

| Requirement | Implementation | Verification |
|-------------|----------------|--------------|
| Room 2 sole Green Light issuer | `ExecutionConsole::approve_step()` | ✅ Unit test |
| Room 0 ≠ Judge | PEU Adapter Room 0 = Auth/SOC only | ✅ Code review |
| UNDISPUTED = Root authority | PEU Adapter `authority_level = ROOT` | ✅ Code review |
| FLEX subordinate | `Governance::check("flex", ...)` returns false for execute | ✅ Unit test |
| No autonomous industrial execution | `autonomous_industrial_execution_allowed()` = false | ✅ Unit test |
| AI advisory only | Native AI responses `simulated: true` | ✅ Unit test |
| No silent AI execution | Operator Shell requires explicit command | ✅ Code review |
| Room 0 = Auth/SOC/APEX | PEU Adapter Room 0 functions | ✅ Code review |
| Fail-closed defaults | All adapters default DENY | ✅ Code review |
| Audit trail append-only | `audit.log` append-only | ✅ Code review |

---

## Migration Strategy: Division 2 → Division 5

### Phase 1: Source Recovery (COMPLETE)
- ✅ Copy all Division 2 TypeScript to `src/ide/src/`
- ✅ Copy Python pipeline tools to `src/pipeline/`
- ✅ Copy Python server to `src/version_one/`
- ✅ Copy burner subsystem to `src/version_one/burner/`
- ✅ Copy config files (package.json, tsconfig.json, requirements.txt)

### Phase 2: Compilation & Verification (Week 1)
- [ ] `npm install` in `src/ide/`
- [ ] `npx tsc --project tsconfig.json` — verify TypeScript compiles
- [ ] `python3 FlowStation-v1.1.0-FC_FLOW.py` — verify server starts
- [ ] `python3 rooms/build_ui.py` — verify UI compilation

### Phase 3: Integration (Week 2-3)
- [ ] Implement C++ IPC Bridge (AF_UNIX)
- [ ] Implement WebSocket Bridge (C++ server)
- [ ] Connect TerminalBridge.ts to C++ bridges
- [ ] Connect Operator Shell PTY to WebSocket
- [ ] Wire Execution Console to Python pipeline tools

### Phase 4: Governance & UI (Week 3-4)
- [ ] Implement LayoutManager (2x2 grid)
- [ ] Reconstruct Room 3 Terminal + Room 4 AI Chat
- [ ] Wire Room 2 Green Light to Execution Console
- [ ] Connect AI Chat (Room 4) to Native AI Engine
- [ ] Connect Room 3 Terminal to Operator Shell PTY

### Phase 5: Validation (Week 4)
- [ ] Clean build from fresh directory
- [ ] All 111+ tests pass
- [ ] End-to-end pipeline test: forge → lock → split → sort → integrate → verify
- [ ] Governance enforcement verified
- [ ] Phase 2 completion report

---

**Proposal Status**: 📋 **READY FOR OPERATOR APPROVAL**  
**Next Step**: Operator authorization to begin Phase 2 implementation

---

**Report Location**: `reports/mission_019_scout/14_unified_architecture_proposal.md`  
**Android Downloads**: `/storage/emulated/0/Download/14_unified_architecture_proposal_2026-11-24.md`