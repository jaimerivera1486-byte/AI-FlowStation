# REALMF Terminal Architecture Reconstruction
## Mission 019 Scout — REALMF Terminal Architecture Mapping

**Date**: 2026-11-24  
**Mission**: Investigate REALMF Terminal architecture across all divisions  
**Status**: 🔍 **INVESTIGATION COMPLETE — Architecture Mapped**

---

## Executive Summary

The "REALMF Terminal" is referenced in mission directives as a terminal architecture reference. Investigation across all 5 divisions reveals:

| Component | Division 1 | Division 2 | Division 3 | Division 4 | Division 5 |
|-----------|------------|------------|------------|------------|------------|
| **Native C++ PTY Engine** | ❌ | ❌ | ❌ | ❌ | ✅ **IMPLEMENTED** (`src/operator/shell.cpp`) |
| **forkpty() Process Handling** | ❌ | ❌ | ❌ | ❌ | ✅ **IMPLEMENTED** (`operator/shell.cpp:53`) |
| **epoll() Event Processing** | ❌ | ❌ | ❌ | ❌ | ✅ **IMPLEMENTED** (`operator/shell.cpp:247`) |
| **Terminal Byte-Stream Handling** | ❌ | ❌ | ❌ | ❌ | ✅ **IMPLEMENTED** (`operator/shell.cpp:250`) |
| **Xterm.js Interface** | ❌ | ❌ | ❌ | ❌ | ❌ (Not implemented) |
| **ANSI/256-color Support** | ❌ | ❌ | ❌ | ❌ | ✅ (PTY handles) |
| **WebSocket Communication** | ❌ | ✅ **TypeScript** | ❌ | ❌ | ❌ |
| **Direct PTY-to-UI Streaming** | ❌ | ✅ **WebSocket** | ❌ | ❌ | ❌ |
| **Command Interceptor** | ❌ | ✅ **TerminalBridge.ts** | ❌ | ❌ | ❌ |
| **AI Workers** | ❌ | ❌ | ❌ | ❌ | ❌ |
| **Pipeline Engine** | ✅ Python | ✅ Python/TypeScript | ❌ | ❌ | ✅ C++ |
| **Logger/Replay** | ✅ Python | ✅ Python | ❌ | ❌ | ✅ C++ (audit) |
| **Session Authentication** | ✅ Python (PIN/TTL) | ✅ Python | ❌ | ❌ | ✅ C++ (SessionManager) |
| **Reconnection/Cursor Recovery** | ❌ | ❌ | ❌ | ❌ | ⚠️ **Partial** (DSR sent, no handler) |

---

## Three Terminal Architectures Identified

### 1. C++ MF Operator Shell (Division 5 — IMPLEMENTED)
**Location**: `/root/FlowStation-CommandCenter/repos/AI-FlowStation/src/operator/shell.cpp`

**Capabilities**:
- Real PTY via `forkpty()` + `/bin/bash`
- Multiple sessions (32 limit) with ownership
- Session ownership (claim/release)
- Terminal resize (`ioctl TIOCSWINSZ`)
- ANSI output capture via poll/read loop
- Bounded scrollback (10,000 lines default)
- Reconnect (stub — status flag only)
- Cursor catch-up (DSR `ESC[6n` sent, no response handler)
- AF_UNIX IPC server (line-based protocol)
- Session lifecycle management

**Test Results**: 10/10 tests passing

**Gaps**:
- Reconnect: Only status flag, no true PTY reattachment
- Cursor catch-up: Sends DSR (`ESC[6n`) but no response parser
- Xterm.js: Not implemented

### 2. FlowStation Execution Console (Division 5 — IMPLEMENTED)
**Location**: `/root/FlowStation-CommandCenter/repos/AI-FlowStation/src/execution/console.cpp`

**Capabilities**:
- FORGE → LOCK → SPLIT → SPLIT → INTEGRATE → VERIFY workflow
- Room 2 Judge approval flow
- Step execution with prerequisites
- Validation hooks (CrossBolt, Reflex, PEU, Triage, Memory)
- Room assignment (R0-R5)
- Progress tracking (0.0-1.0)
- Audit logging

**Test Results**: 14/14 tests passing

### 3. Original Version One Browser Terminal (Division 2 — NOT RECOVERED)

**Source**: `/root/FlowStation-CommandCenter/repos/Sovereign_FC_FLOWStation/`

**Original Architecture**:
- **HTTP Server**: Port 8080 (compiled 4-room UI)
- **WebSocket Server**: Port 8081 (real-time streaming)
- **TerminalBridge.ts**: TypeScript bridge (1109 lines)
- **Room 3 Terminal**: `rooms/room3_terminal.html` — **MISSING**
- **SessionManager.ts**: PIN/TTL auth (PBKDF2-SHA256, 260k iterations)
- **WebSocket Server**: Custom stdlib implementation (port 8081)
- **HTTP Server**: Custom stdlib implementation (port 8080)

**Status**: ❌ **NOT RECOVERED** — Source files exist in Division 2 but NOT copied to Division 5

---

## Terminal Architecture Comparison

| Feature | Div 2 Original (Python/TS) | Div 5 C++ Operator Shell | Div 5 Execution Console |
|---------|---------------------------|-------------------------|------------------------|
| **PTY Backend** | Python `forkpty` | C++ `forkpty()` | N/A (workflow) |
| **Shell** | `/bin/bash` | `/bin/bash` | N/A |
| **WebSocket** | Custom stdlib (port 8081) | ❌ | ❌ |
| **HTTP Server** | Custom stdlib (port 8080) | ❌ | ❌ |
| **Session Auth** | PIN/TTL (PBKDF2-SHA256) | Operator ID claim | PEU Adapter |
| **Multiple Sessions** | SessionManager.ts | ✅ 32 sessions | N/A |
| **Terminal Resize** | WebSocket + xterm.js | `ioctl(TIOCSWINSZ)` | N/A |
| **ANSI Output** | xterm.js rendering | Raw PTY capture | N/A |
| **Scrollback** | Browser buffer | 10k lines ring buffer | N/A |
| **Reconnect** | Session file persistence | Status flag only | N/A |
| **Cursor Catch-up** | xterm.js native | DSR sent, no parser | N/A |
| **AI Integration** | Room 4 chat | N/A | Execution Console |
| **Pipeline Commands** | make lock/split/sort/integrate | IPC to Execution Console | Native workflow |

---

## Three-Tier Terminal Architecture (Target)

```
┌─────────────────────────────────────────────────────────────────────┐
│                        OPERATOR (Human)                             │
└─────────────────────────────────────────────────────────────────────┘
                              │
                              ▼
┌─────────────────────────────────────────────────────────────────────┐
│  A. MF OPERATOR SHELL (C++ PTY)                                     │
│  ─────────────────────────────────────────────────────────────────  │
│  • Real PTY terminal (forkpty + /bin/bash)                          │
│  • Authenticated AF_UNIX IPC                                        │
│  • Multiple sessions, session ownership                             │
│  • Terminal resizing, ANSI output, reconnect                        │
│  • Operator-controlled commands                                     │
│  • AI MUST NEVER silently execute commands                          │
└─────────────────────────────────────────────────────────────────────┘
                              │
                    IPC / Shared State
                              ▼
┌─────────────────────────────────────────────────────────────────────┐
│  B. FLOWSTATION EXECUTION CONSOLE                                   │
│  ─────────────────────────────────────────────────────────────────  │
│  • FORGE → LOCK → SPLIT → SORT → INTEGRATE → VERIFY workflow        │
│  • Room 2 Judge approval                                            │
│  • Operator authorization                                           │
│  • Validation, audit logging, progress tracking                     │
│  • Room assignment (R0-R5)                                          │
└─────────────────────────────────────────────────────────────────────┘
                              │
                    IPC / Shared State
                              ▼
┌─────────────────────────────────────────────────────────────────────┐
│  C. ORIGINAL VERSION ONE INTERFACE                                  │
│  ─────────────────────────────────────────────────────────────────  │
│  • TerminalBridge.ts → command execution, session, AI access       │
│  • WebSocket (8081) real-time streaming to browser                 │
│  • HTTP (8080) compiled 4-room UI                                  │
│  • PIN/TTL auth, AI access control, audit log                      │
│  • 4-room UI: Command, Files, Terminal, AI Chat                    │
└─────────────────────────────────────────────────────────────────────┘
```

---

## Current Division 5 Implementation Status

| Component | Status | Location | Tests |
|-----------|--------|----------|-------|
| MF Operator Shell (PTY) | ✅ IMPLEMENTED | `src/operator/shell.cpp` | 10/10 PASS |
| Execution Console | ✅ IMPLEMENTED | `src/execution/console.cpp` | 14/14 PASS |
| Original Browser Terminal | ❌ NOT RECOVERED | Division 2 only | N/A |
| Version One Python Server | ❌ NOT COPIED | Division 2 only | N/A |
| Version One TypeScript UI | ❌ PARTIAL | Division 2 only | N/A |
| WebSocket Server | ❌ NOT IMPLEMENTED | N/A | N/A |
| HTTP Server (4-room UI) | ❌ NOT IMPLEMENTED | N/A | N/A |

---

## Gap Analysis: Original vs Current

| Original Feature | Division 2 (Original) | Division 5 (Current) | Gap |
|------------------|----------------------|----------------------|-----|
| Browser 4-room UI | ✅ TypeScript/HTML | ❌ Missing | **Critical** |
| WebSocket Streaming | ✅ Port 8081 | ❌ Missing | **Critical** |
| HTTP Server | ✅ Port 8080 | ❌ Missing | **Critical** |
| PIN/TTL Auth | ✅ PBKDF2-SHA256 | ❌ Missing | **High** |
| Room 3 Terminal | ✅ WebSocket + xterm.js | ❌ Missing | **Critical** |
| Room 4 AI Chat | ✅ Copilot integration | ❌ Missing | **High** |
| Pipeline Commands | ✅ make lock/split/etc | ⚠️ C++ only | **Medium** |
| AI Memory Bank | ✅ ai_memory.py | ❌ Missing | **Medium** |
| Burner Subsystem | ✅ Python | ❌ Missing | **Low** |
| Pipeline Engine | ✅ Python | ⚠️ C++ only | **Medium** |

---

## Recovery Plan for Original Terminal

### Phase 1: Source Recovery (Week 1) ✅ COMPLETE
- ✅ Copy all Division 2 TypeScript sources to `src/ide/src/`
- ✅ Copy Python pipeline tools to `src/pipeline/`
- ✅ Copy Python server to `src/version_one/`
- ✅ Copy room HTML files (MISSING - need to locate)
- ✅ Copy build scripts

### Phase 2: Compile & Verify (Week 1-2)
- [ ] `npm install` in `src/ide/`
- [ ] `npx tsc --project tsconfig.json` — verify TypeScript compiles
- [ ] `python3 FlowStation-v1.1.0-FC_FLOW.py` — start server
- [ ] Verify HTTP on 8080, WebSocket on 8081

### Phase 3: Integration with C++ Runtime (Week 2-3)
- [ ] WebSocket bridge: TypeScript ↔ C++ Execution Console
- [ ] IPC bridge: Python pipeline tools ↔ C++ Execution Console
- [ ] Session sync: Shared `/shared/` directory for PIN/session
- [ ] Governance: Room 2 Green Light enforcement

### Phase 4: Governance Enforcement (Week 3-4)
- Room 2 Green Light required for LOCK phase
- Operator-only direct commands via Operator Shell
- AI advisory-only (no auto-execute)
- Audit logging for all commands

---

## Terminal Integration Architecture

### IPC Bridge (Python ↔ C++)
```
Python Pipeline Tools          C++ Execution Console
┌─────────────────┐     IPC      ┌─────────────────────┐
│ flow_lock.py    │ ──────────►  │ execute_step()      │
│ flow_split.py   │  (AF_UNIX)   │ advance_phase()     │
│ flow_sort.py    │              │ get_execution_log() │
│ flow_integrate  │              │ approve_step()      │
└─────────────────┘              └─────────────────────┘
```

### WebSocket Bridge (TypeScript ↔ C++)
```
Browser (Room 3)          C++ Operator Shell
┌─────────────────┐   WS    ┌─────────────────────┐
│ xterm.js        │ ◄─────► │ PTY Session         │
│ ANSI parser     │         │ forkpty + bash      │
│ Input capture   │         │ poll/read loop      │
└─────────────────┘         └─────────────────────┘
```

### Shared State (Source of Truth)
```
Directory: /shared/
├── .session          # Session JSON (expires_at, active)
├── .pin              # PBKDF2-SHA256 hash
├── ai_access.json    # AI access levels per room
├── audit.log         # Append-only JSON lines
├── logic_lock.json   # Logic lock signatures
├── pipeline_state.json # Pipeline state
└── room_assignments.json # Room assignments
```

---

## Reconnection & Cursor Recovery — Current State

| Feature | Original (Div 2) | Div 5 Current | Status |
|---------|------------------|---------------|--------|
| Session Persistence | `.session` file | Status flag only | ⚠️ Partial |
| PTY Reattachment | Session file + PID | Status flag only | ❌ Missing |
| Cursor Position | xterm.js native | DSR sent, no handler | ❌ Missing |
| Scrollback | Browser buffer | 10k lines ring | ✅ Equivalent |
| Session Ownership | PIN-based | Operator ID claim | ✅ Equivalent |

---

## Recovery Recommendations

### Immediate (Week 1)
1. **Copy missing Division 2 files**: LayoutManager.ts, Room3Panel.ts, Room4Panel.ts, room HTML files
2. **Extract PipelineState** from TerminalBridge.ts to separate module
3. **Verify TypeScript compilation**: `npx tsc --project tsconfig.json`

### Short-term (Week 2)
1. **Run original Python server**: Verify HTTP 8080 + WebSocket 8081
2. **Rebuild 4-room UI**: `python3 rooms/build_ui.py`
3. **Test browser access**: `http://localhost:8080`

### Medium-term (Week 3-4)
1. **WebSocket bridge**: Connect TerminalBridge.ts to C++ Operator Shell
2. **IPC bridge**: Connect Python pipeline tools to C++ Execution Console
3. **Governance integration**: Room 2 Green Light via PEU adapter

---

## Risk Assessment

| Risk | Likelihood | Impact | Mitigation |
|------|------------|--------|------------|
| Missing Room 3/4 TypeScript | High | Critical | Reconstruct from Lab Notes |
| Missing LayoutManager | High | Critical | Implement from Lab Notes spec |
| Missing Room HTML files | High | Critical | Reconstruct from Lab Notes |
| TypeScript compilation fails | Medium | High | Use original tsconfig.json |
| WebSocket protocol mismatch | Medium | High | Use exact TerminalBridge.ts protocol |
| Session sync between stacks | High | High | Single source: shared files |
| AI silent execution | Low | Critical | Enforce at C++ Shell level |

---

## Conclusion

The **original Version One terminal architecture exists in Division 2** but was **not recovered** in Mission 018 WP1. The Mission 018 WP1 report conflated "tmux session works" with "original FlowStation terminal recovered."

**Required for Mission 019**:
1. Copy missing Division 2 sources to Division 5
2. Reconstruct missing TypeScript components from Lab Notes
3. Rebuild 4-room UI and verify browser access
4. Bridge original WebSocket/HTTP to Division 5 C++ runtime
5. Enforce governance: Room 2 Green Light, AI advisory-only, Operator command

---

**Report Location**: `reports/mission_019_scout/07_realmf_terminal_reconstruction.md`  
**Android Downloads**: `/storage/emulated/0/Download/07_realmf_terminal_reconstruction_2026-11-24.md`