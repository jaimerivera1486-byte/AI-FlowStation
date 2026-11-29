# MF Operator Shell Integration Plan
## AI-FlowStation Division 5 — Terminal Architecture Integration

**Date**: 2026-11-22  
**Repository**: jaimerivera1486-byte/AI-FlowStation  
**Branch**: mission/001-foundation  
**HEAD**: d69936e  
**Development Session**: aiflowstation-dev

---

## Executive Summary

This plan defines how to integrate the **MF Operator Shell** (real PTY terminal with AF_UNIX IPC) with the **FlowStation Execution Console** (FORGE→LOCK→SPLIT→SORT→INTEGRATE→VERIFY workflow) and the **Original Version One Terminal** (TypeScript TerminalBridge.ts + Room 3 UI).

**Key Principle**: Keep three terminal components **separate but interoperable**:
- A. MF Operator Shell — Real PTY, authenticated IPC, session ownership
- B. FlowStation Execution Console — Governed workflow, Room 2 approval
- C. Original Version One Interface — Browser-facing, WebSocket, 4-room UI

---

## 1. Current State Assessment

### 1.1 MF Operator Shell (IMPLEMENTED ✅)
**Files**: `src/operator/shell.cpp`, `include/operator/shell.hpp`
**Tests**: 10/10 PASS

| Feature | Status | Notes |
|---------|--------|-------|
| Real PTY (`forkpty` + `/bin/bash`) | ✅ | Sub-process with full terminal semantics |
| Multiple sessions (32 limit) | ✅ | Session manager with ownership |
| Session ownership (claim/release) | ✅ | Operator-scoped access control |
| Terminal resize (`ioctl TIOCSWINSZ`) | ✅ | Dynamic cols/rows |
| ANSI output capture | ✅ | Poll-based reader thread |
| Bounded scrollback (10k lines) | ✅ | Ring buffer with line splitting |
| Reconnect | ⚠️ Stub | Status flag only, no PTY reattachment |
| Cursor catch-up (DSR `ESC[6n`) | ⚠️ Partial | Sends request, no response handler |
| AF_UNIX IPC server | ✅ | Line-based protocol, non-blocking |
| Session lifecycle | ✅ | Create/destroy/list/filter |

### 1.2 FlowStation Execution Console (IMPLEMENTED ✅)
**Files**: `src/execution/console.cpp`, `include/execution/console.hpp`
**Tests**: 14/14 PASS

| Feature | Status | Notes |
|---------|--------|-------|
| Pipeline phases (FORGE→LOCK→SPLIT→SORT→INTEGRATE→VERIFY) | ✅ | 12 default steps |
| Step execution with prerequisites | ✅ | Dependency checking |
| Room 2 Judge approval flow | ✅ | LOCK phase requires approval |
| Operator/UNDISPUTED approval | ✅ | Role-based authorization |
| Phase transitions | ✅ | Validation + audit |
| Validation hooks | ✅ | CrossBolt, Reflex, PEU, Triage, Memory |
| Room assignment (R0-R5) | ✅ | Metadata-based |
| Progress tracking | ✅ | 0.0-1.0 completion |
| Audit logging | ✅ | Timestamped entries |
| Step retry/denial | ✅ | Failed step recovery |

### 1.3 Original Version One Terminal (RECOVERED — NOT INTEGRATED)
**Source**: `/root/FlowStation-CommandCenter/repos/Sovereign_FC_FLOWStation/`

| Component | File | Lines | Purpose |
|-----------|------|-------|---------|
| TerminalBridge.ts | TerminalBridge.ts | 1,109 | Command execution, session mgmt, AI access, audit |
| TerminalBridgeFactory.ts | TerminalBridgeFactory.ts | ~100 | Factory pattern |
| SessionManager.ts | SessionManager.ts | ~200 | PIN/TTL session state |
| SessionPanel.ts | SessionPanel.ts | ~450 | Session UI panel |
| Room 3 Terminal UI | rooms/room3_terminal.html | — | Execution terminal browser UI |
| Room 1 Command Post | rooms/room1_command_post.html | — | Command center UI |
| Room 2 File Center | rooms/room2_file_status.html | — | MiXplorer + Code View |
| Room 4 AI Chat | rooms/room4_ai_chat.html | — | AI partner UI |
| Build Script | rooms/build_ui.py | ~200 | Compiles 4-room interface |
| Full Python Server | FlowStation-v1.1.0-FC_FLOW.py | 1,527 | HTTP (8080) + WebSocket (8081) |

**Key Original Capabilities**:
- WebSocket server (port 8081) for real-time terminal streaming
- HTTP server (port 8080) for compiled 4-room interface
- PIN authentication (PBKDF2-SHA256, 260k iterations, 4h TTL)
- Pipeline commands: `lock`, `split`, `sort`, `integrate`, `runFullPipeline`
- AI access control (grant/revoke/check per room)
- Audit log (append-only JSON lines)
- Mesh manifest reader, logic lock verification

---

## 2. Integration Architecture

### 2.1 Three-Tier Terminal Architecture

```
┌─────────────────────────────────────────────────────────────────────┐
│                        OPERATOR (Human)                             │
└─────────────────────────────────────────────────────────────────────┘
                              │
                              ▼
┌─────────────────────────────────────────────────────────────────────┐
│  A. MF OPERATOR SHELL (C++ PTY)                                     │
│  ─────────────────────────────────────────────────────────────────  │
│  • Real PTY terminal (forkpty + bash)                               │
│  • AF_UNIX IPC for programmatic control                             │
│  • Session ownership, multiple sessions, scrollback                 │
│  • Operator commands ONLY — AI never executes silently              │
│  • No browser dependency — works in any terminal                    │
└─────────────────────────────────────────────────────────────────────┘
                              │
                    IPC / Shared State
                              ▼
┌─────────────────────────────────────────────────────────────────────┐
│  B. FLOWSTATION EXECUTION CONSOLE (C++ Workflow)                    │
│  ─────────────────────────────────────────────────────────────────  │
│  • FORGE → LOCK → SPLIT → SORT → INTEGRATE → VERIFY                 │
│  • Room 2 Judge = sole Green Light authority                        │
│  • Validation hooks (CrossBolt, Reflex, PEU, Triage, Memory)        │
│  • Audit log, approval requests, progress tracking                  │
│  • Room assignment (R0-R5)                                          │
└─────────────────────────────────────────────────────────────────────┘
                              │
                    IPC / Shared State
                              ▼
┌─────────────────────────────────────────────────────────────────────┐
│  C. ORIGINAL VERSION ONE INTERFACE (TypeScript/Python)              │
│  ─────────────────────────────────────────────────────────────────  │
│  • TerminalBridge.ts → command execution, session, AI access        │
│  • WebSocket (8081) for real-time terminal streaming                │
│  • HTTP (8080) for compiled 4-room browser UI                       │
│  • PIN/TTL auth, AI access control, audit log                       │
│  • 4-room UI: Command Post, File Center, Terminal, AI Chat          │
└─────────────────────────────────────────────────────────────────────┘
```

### 2.2 Separation of Concerns

| Layer | Responsibility | Interface |
|-------|----------------|-----------|
| **A. Operator Shell** | Raw PTY I/O, session mgmt, operator authentication | AF_UNIX IPC (line protocol) |
| **B. Execution Console** | Workflow governance, approvals, validations, audit | C++ API + shared state |
| **C. Version One UI** | Browser terminal, 4-room workflow, AI chat | WebSocket + HTTP |

**Critical Rule**: AI must **never** execute commands silently. All command execution flows through Operator Shell (A) with explicit operator authorization.

---

## 3. Integration Points

### 3.1 A ↔ B: Operator Shell ↔ Execution Console

| Direction | Mechanism | Data Flow |
|-----------|-----------|-----------|
| Shell → Console | IPC command | `EXECUTE_STEP {execution_id, step_id}` |
| Console → Shell | IPC response | `STEP_OUTPUT {stdout, stderr, exit_code}` |
| Console → Shell | IPC command | `RESIZE {cols, rows}` |
| Shell → Console | IPC event | `SESSION_EVENT {created, destroyed, resized}` |

**Implementation**: Extend `ShellManager::process_ipc_request()` and `ExecutionConsole` to send/receive structured IPC messages.

### 3.2 B ↔ C: Execution Console ↔ Version One UI

| Direction | Mechanism | Data Flow |
|-----------|-----------|-----------|
| Console → UI | WebSocket event | `phase_change {phase, room, status}` |
| UI → Console | HTTP/WebSocket command | `execute_step {execution_id, step_id}` |
| Console → UI | WebSocket event | `approval_request {step_id, required_role}` |
| UI → Console | WebSocket command | `approve_step {execution_id, step_id, role}` |
| Console → UI | WebSocket event | `validation_result {validator, passed, details}` |
| Console → UI | WebSocket event | `audit_entry {timestamp, action, room, detail}` |

**Implementation**: Add WebSocket server to Execution Console (or separate bridge process) that Version One TerminalBridge.ts connects to.

### 3.3 A ↔ C: Operator Shell ↔ Version One UI

| Direction | Mechanism | Data Flow |
|-----------|-----------|-----------|
| Shell → UI | WebSocket event | `terminal_output {session_id, ansi_data}` |
| UI → Shell | WebSocket command | `terminal_input {session_id, keystrokes}` |
| UI → Shell | WebSocket command | `terminal_resize {session_id, cols, rows}` |
| Shell → UI | WebSocket event | `session_status {session_id, status, owner}` |

**Implementation**: Version One TerminalBridge.ts already has WebSocket client; extend MF Operator Shell with WebSocket server (or bridge).

---

## 4. Governance Model Enforcement

### 4.1 Authority Hierarchy (Preserved)

| Role | Authority | Green Light | Command Execution |
|------|-----------|-------------|-------------------|
| **Operator** | Ultimate | Can grant/revoke | Direct via Shell (A) |
| **Room 2 (Judge)** | Sole Green Light issuer | ✅ Grant/Revoke | Via Console (B) approval |
| **UNDISPUTED** | Root within PEU | Can approve LOCK | Via Console (B) |
| **FLEX** | Subordinate validator | ❌ Cannot grant | Via Console (B) steps |
| **AI** | Advisory only | ❌ Never | ❌ Never silently |

### 4.2 Command Execution Flow

```
Operator types command in Shell (A)
        │
        ▼
Shell (A) validates session ownership
        │
        ▼
If workflow command (FORGE/LOCK/SPLIT/SORT/INTEGRATE/VERIFY):
        │
        ▼
Execution Console (B) creates/advances execution
        │
        ▼
If LOCK phase → Room 2 approval required
        │
        ▼
Room 2 (Judge) approves via UI (C) or Console (B)
        │
        ▼
Console (B) executes step via Shell (A) IPC
        │
        ▼
Shell (A) runs command in PTY, streams output
        │
        ▼
Output → Shell (A) → Console (B) audit log → UI (C) WebSocket
```

---

## 5. Implementation Plan

### Phase 1: A ↔ B Integration (Week 1)
| Task | Owner | Effort |
|------|-------|--------|
| Define IPC message schema (JSON) | Backend | 1 day |
| Extend `ShellManager::process_ipc_request()` for workflow commands | Backend | 2 days |
| Add IPC client to `ExecutionConsole` | Backend | 2 days |
| Implement step execution via Shell IPC | Backend | 2 days |
| Add PTY output streaming to Console audit | Backend | 1 day |
| Integration tests (A ↔ B) | QA | 2 days |

### Phase 2: C Recovery & B ↔ C Integration (Week 2-3)
| Task | Owner | Effort |
|------|-------|--------|
| Copy Version One sources to AI-FlowStation (`src/version_one/`) | Backend | 1 day |
| Build/run original Python server (`FlowStation-v1.1.0-FC_FLOW.py`) | Backend | 1 day |
| Verify TerminalBridge.ts compiles (TypeScript) | Backend | 1 day |
| Add WebSocket server to Execution Console (or bridge process) | Backend | 3 days |
| Implement B ↔ C WebSocket message handlers | Backend | 3 days |
| Connect Version One TerminalBridge.ts to Console WebSocket | Frontend | 2 days |
| Test 4-room UI with live Console backend | QA | 2 days |

### Phase 3: A ↔ C Integration (Week 3)
| Task | Owner | Effort |
|------|-------|--------|
| Add WebSocket server to MF Operator Shell (or bridge) | Backend | 2 days |
| Extend TerminalBridge.ts to connect to Shell WebSocket | Frontend | 2 days |
| Implement PTY output → WebSocket streaming | Backend | 2 days |
| Implement WebSocket input → PTY injection | Backend | 1 day |
| Test browser terminal with live PTY backend | QA | 2 days |

### Phase 4: Governance Hardening (Week 4)
| Task | Owner | Effort |
|------|-------|--------|
| Enforce Room 2 Green Light for LOCK phase | Backend | 1 day |
| Add Operator-only direct command execution | Backend | 1 day |
| Add AI advisory-only mode (no auto-execute) | Backend | 1 day |
| Audit log integrity (append-only, tamper-evident) | Backend | 2 days |
| End-to-end integration tests | QA | 3 days |

---

## 6. Source Files to Recover (Version One)

### 6.1 Required Copies (to `src/version_one/`)
```
/root/FlowStation-CommandCenter/repos/Sovereign_FC_FLOWStation/
├── TerminalBridge.ts           → src/version_one/TerminalBridge.ts
├── TerminalBridgeFactory.ts    → src/version_one/TerminalBridgeFactory.ts
├── SessionManager.ts           → src/version_one/SessionManager.ts
├── SessionPanel.ts             → src/version_one/SessionPanel.ts
├── FlowStation-v1.1.0-FC_FLOW.py  → src/version_one/FlowStation-v1.1.0-FC_FLOW.py
├── rooms/
│   ├── room1_command_post.html     → src/version_one/rooms/
│   ├── room2_file_status.html      → src/version_one/rooms/
│   ├── room3_terminal.html         → src/version_one/rooms/
│   ├── room4_ai_chat.html          → src/version_one/rooms/
│   ├── build_ui.py                 → src/version_one/rooms/
│   └── compiled.html               → (generated)
├── burner/
│   ├── burner_gate.py          → src/version_one/burner/
│   ├── burner_ipc.py           → src/version_one/burner/
│   ├── burner_main.py          → src/version_one/burner/
│   ├── burner_ram.py           → src/version_one/burner/
│   └── burner_state.py         → src/version_one/burner/
├── ai_memory.py                → src/version_one/ai_memory.py
├── flow_lock.py                → src/version_one/flow_lock.py
├── flow_split.py               → src/version_one/flow_split.py
├── flow_sort.py                → src/version_one/flow_sort.py
├── flow_integrate.py           → src/version_one/flow_integrate.py
└── package.json                → src/version_one/package.json
```

### 6.2 Build Integration
- Add `src/version_one/` to CMake as documentation/reference (not compiled)
- Add npm/build scripts for TypeScript compilation
- Document how to run original Python server alongside C++ components

---

## 7. Risk Assessment

| Risk | Likelihood | Impact | Mitigation |
|------|------------|--------|------------|
| TypeScript compilation fails | Medium | High | Use existing `tsconfig.json`, verify Node.js version |
| WebSocket protocol mismatch | Medium | High | Define strict message schemas, version protocol |
| PTY/WebSocket encoding issues | Medium | Medium | Use UTF-8, handle ANSI escape sequences |
| Session sync between A/B/C | High | High | Single source of truth: Execution Console owns execution state |
| AI silent execution | Low | Critical | Enforce at Shell (A) level: no auto-execute without operator |
| Room 2 approval bypass | Low | Critical | Enforce at Console (B) level: LOCK phase requires approval |

---

## 7. Success Criteria

| Criterion | Verification |
|-----------|--------------|
| Operator can run PTY commands in Shell (A) | `test_operator_shell` passes |
| Workflow execution via Console (B) | `test_execution_console` passes |
| Room 2 approval required for LOCK | Integration test |
| Operator can execute direct commands | Manual test |
| AI never executes silently | Code review + test |
| Version One UI connects to Console (B) | Browser test |
| Version One terminal connects to Shell (A) | Browser test |
| All 111 existing tests still pass | CI regression |
| Audit log captures all commands | Log inspection |

---

**Report Location**: `reports/operator_shell_integration_plan.md`  
**Android Downloads**: `/storage/emulated/0/Download/operator_shell_integration_plan_2026-11-22.md`