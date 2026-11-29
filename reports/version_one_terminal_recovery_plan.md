# Version One Terminal Recovery Plan
## AI-FlowStation Division 5 — Original FlowStation Terminal Restoration

**Date**: 2026-11-22  
**Repository**: jaimerivera1486-byte/AI-FlowStation  
**Branch**: mission/001-foundation  
**HEAD**: d69936e  
**Development Session**: aiflowstation-dev

---

## Executive Summary

This plan documents the recovery of the **Original FlowStation Version One Terminal** (Sovereign_FC_FLOWStation) into AI-FlowStation Division 5.

**Finding**: The original terminal architecture (TypeScript TerminalBridge.ts + Room 3 HTML UI + WebSocket/HTTP servers) was **NOT recovered** in Mission 018 WP1. Only a generic tmux session and a new C++ PTY shell were implemented. This plan restores the original browser-facing 4-room terminal interface with its WebSocket streaming, PIN authentication, and pipeline command execution.

---

## 1. Original Version One Architecture (Recovered)

### 1.1 Source Location
**Source Repository**: `/root/FlowStation-CommandCenter/repos/Sovereign_FC_FLOWStation/`

### 1.2 Core Components

| Component | File | Lines | Language | Purpose |
|-----------|------|-------|----------|---------|
| **Terminal Bridge** | `TerminalBridge.ts` | 1,109 | TypeScript | Command execution, session mgmt, AI access, audit, mesh |
| **Terminal Bridge Factory** | `TerminalBridgeFactory.ts` | ~100 | TypeScript | Factory pattern for bridge instances |
| **Session Manager** | `SessionManager.ts` | ~200 | TypeScript | PIN/TTL session state (PBKDF2-SHA256) |
| **Session Panel** | `SessionPanel.ts` | ~450 | TypeScript | Session UI panel |
| **Full Python Server** | `FlowStation-v1.1.0-FC_FLOW.py` | 1,527 | Python | HTTP (8080) + WebSocket (8081) server |
| **AI Memory** | `ai_memory.py` | ~200 | Python | Persistent + working memory |

### 1.3 4-Room Browser UI

| Room | File | Purpose |
|------|------|---------|
| **Room 1: Command Post** | `rooms/room1_command_post.html` | Pipeline control, engine status, room selection |
| **Room 2: File Center** | `rooms/room2_file_status.html` | Dual-mode: MiXplorer grid + Code View |
| **Room 3: Execution Terminal** | `rooms/room3_terminal.html` | Direct command execution, real-time output |
| **Room 4: AI Chat** | `rooms/room4_ai_chat.html` | AI partner with suggestion system |

**Build System**: `rooms/build_ui.py` compiles 4 rooms → `rooms/compiled.html`

### 1.4 Pipeline Commands (Python Backend)

| Command | Python Module | Pipeline Phase |
|---------|---------------|----------------|
| `lock` | `flow_lock.py` | LOCK — cryptographic sealing |
| `split` | `flow_split.py` | SPLIT — logic decomposition |
| `sort` | `flow_sort.py` | SORT — organization, validation |
| `integrate` | `flow_integrate.py` | INTEGRATE — final assembly |
| `runFullPipeline` | `FlowStation-v1.1.0-FC_FLOW.py` | FORGE→LOCK→SPLIT→SORT→INTEGRATE |

### 1.5 Burner Subsystem (Python)

| Module | File | Purpose |
|--------|------|---------|
| Burner Gate | `burner/burner_gate.py` | Hardware gate control |
| Burner IPC | `burner/burner_ipc.py` | Inter-process communication |
| Burner Main | `burner/burner_main.py` | Main burner loop |
| Burner RAM | `burner/burner_ram.py` | RAM wiping |
| Burner State | `burner/burner_state.py` | State persistence |

### 1.6 Network Architecture

| Service | Port | Protocol | Purpose |
|---------|------|----------|---------|
| HTTP Server | 8080 | HTTP/1.1 | Compiled 4-room UI, static assets |
| WebSocket Server | 8081 | WS (custom) | Real-time terminal streaming, events |

---

## 2. Recovery Status Assessment

### 2.1 What Exists in AI-FlowStation (Division 5)

| Component | Status | Notes |
|-----------|--------|-------|
| TMUX session (`aiflowstation-dev`) | ✅ Working | Persistent, survives detach |
| C++ MF Operator Shell (PTY) | ✅ Implemented | 10 tests pass, real PTY, IPC |
| C++ Execution Console | ✅ Implemented | 14 tests pass, FORGE→VERIFY workflow |
| Original TypeScript TerminalBridge | ❌ **NOT RECOVERED** | Source exists in Sovereign_FC_FLOWStation |
| Original Room 3 Terminal UI | ❌ **NOT RECOVERED** | HTML/JS files not copied |
| Original WebSocket Server | ❌ **NOT RECOVERED** | Port 8081 not implemented |
| Original HTTP Server (4-room UI) | ❌ **NOT RECOVERED** | Port 8080 not implemented |
| PIN/TTL Authentication | ❌ **NOT RECOVERED** | PBKDF2-SHA256, 260k iterations |
| Pipeline Commands (lock/split/sort/integrate) | ❌ **NOT RECOVERED** | Python modules exist in source |
| AI Memory Bank | ❌ **NOT RECOVERED** | Persistent + working memory |
| Burner Subsystem | ❌ **NOT RECOVERED** | Gate, IPC, RAM, State |

### 2.2 What Was Implemented Instead (Mission 018 WP1 + WP2+)

| Implemented | Classification | Gap from Original |
|-------------|----------------|-------------------|
| TMUX persistent session | Infrastructure | Not browser-facing |
| C++ PTY Operator Shell | New implementation | No browser UI, no WebSocket |
| C++ Execution Console | New implementation | No Room 2 UI, no browser |
| TMUX config (`.tmux.conf`) | Configuration | Terminal multiplexer only |

**Key Finding**: The WP1 report claimed "Persistent Terminal Infrastructure complete" but **conflated tmux persistence with the original FlowStation terminal architecture**. The original browser-facing terminal with WebSocket streaming, PIN auth, and 4-room UI was NOT recovered.

---

## 3. Recovery Plan

### Phase 1: Source Recovery & Verification (Week 1)

#### 3.1.1 Copy Original Sources
```bash
# Target: /root/FlowStation-CommandCenter/repos/AI-FlowStation/src/version_one/
cp -r /root/FlowStation-CommandCenter/repos/Sovereign_FC_FLOWStation/TerminalBridge.ts src/version_one/
cp -r /root/FlowStation-CommandCenter/repos/Sovereign_FC_FLOWStation/TerminalBridgeFactory.ts src/version_one/
cp -r /root/FlowStation-CommandCenter/repos/Sovereign_FC_FLOWStation/SessionManager.ts src/version_one/
cp -r /root/FlowStation-CommandCenter/repos/Sovereign_FC_FLOWStation/SessionPanel.ts src/version_one/
cp -r /root/FlowStation-CommandCenter/repos/Sovereign_FC_FLOWStation/FlowStation-v1.1.0-FC_FLOW.py src/version_one/
cp -r /root/FlowStation-CommandCenter/repos/Sovereign_FC_FLOWStation/rooms/ src/version_one/rooms/
cp -r /root/FlowStation-CommandCenter/repos/Sovereign_FC_FLOWStation/burner/ src/version_one/burner/
cp -r /root/FlowStation-CommandCenter/repos/Sovereign_FC_FLOWStation/ai_memory.py src/version_one/
cp -r /root/FlowStation-CommandCenter/repos/Sovereign_FC_FLOWStation/flow_lock.py src/version_one/
cp -r /root/FlowStation-CommandCenter/repos/Sovereign_FC_FLOWStation/flow_split.py src/version_one/
cp -r /root/FlowStation-CommandCenter/repos/Sovereign_FC_FLOWStation/flow_sort.py src/version_one/
cp -r /root/FlowStation-CommandCenter/repos/Sovereign_FC_FLOWStation/flow_integrate.py src/version_one/
cp -r /root/FlowStation-CommandCenter/repos/Sovereign_FC_FLOWStation/package.json src/version_one/
```

#### 3.1.2 Verify TypeScript Compilation
```bash
cd /root/FlowStation-CommandCenter/repos/AI-FlowStation/src/version_one
npm install  # Uses package.json from original
npx tsc --project tsconfig.json
```

#### 3.1.3 Verify Python Server Runs
```bash
cd /root/FlowStation-CommandCenter/repos/AI-FlowStation/src/version_one
python3 FlowStation-v1.1.0-FC_FLOW.py
# Should start HTTP on 8080, WebSocket on 8081
```

### Phase 2: Integration with Division 5 Components (Week 2)

#### 3.2.1 Architecture Decision Point
**Option A**: Run original Python/TypeScript stack alongside C++ components
- Pros: Zero porting effort, original behavior preserved
- Cons: Two runtimes (Python + C++), IPC complexity

**Option B**: Port TerminalBridge.ts to C++
- Pros: Single runtime, native integration
- Cons: Significant porting effort (1,100+ lines TypeScript)

**Recommendation**: **Option A** for initial recovery. Run original Python/TypeScript stack as a separate process, connect via IPC to C++ Execution Console and Operator Shell.

#### 3.2.2 Integration Architecture

```
┌─────────────────────┐     IPC/Shared State      ┌──────────────────────┐
│  C++ Components     │ ◄──────────────────────► │  Version One Stack   │
│  (Division 5 Core)  │                           │  (Python/TypeScript) │
│                     │  • Execution Console      │                      │
│  • Operator Shell   │  • Operator Shell         │  • TerminalBridge.ts │
│  • Execution Console│                           │  • Python HTTP/WS    │
│  • Adapters (PEU,   │                           │  • 4-room UI         │
│    FC_FLOW, Triage) │                           │  • Pipeline cmds     │
└─────────────────────┘                           └──────────────────────┘
```

**Integration Points**:
1. **Execution Console ↔ TerminalBridge**: WebSocket or IPC for pipeline commands
2. **Operator Shell ↔ TerminalBridge**: PTY session sharing or WebSocket bridge
3. **Adapters → TerminalBridge**: PEU/FC_FLOW/Triage data via shared files or IPC

#### 3.2.3 Shared State Design
| State | Location | Access |
|-------|----------|--------|
| Pipeline executions | Shared JSON files (`/shared/`) | Read/Write both |
| Session state | `shared/.session` (JSON) | Read/Write both |
| PIN hash | `shared/.pin` (hex) | Read both, Write Python |
| AI access | `shared/ai_access.json` | Read/Write both |
| Audit log | `shared/audit.log` (append-only) | Append both |
| Mesh manifest | `integration/output/mesh/mesh_manifest.json` | Read both |

### Phase 3: Browser UI Restoration (Week 3)

#### 3.3.1 Rebuild 4-Room UI
```bash
cd /root/FlowStation-CommandCenter/repos/AI-FlowStation/src/version_one/rooms
python3 build_ui.py
# Generates compiled.html with all 4 rooms
```

#### 3.3.2 Verify Browser Access
1. Start Python server: `python3 FlowStation-v1.1.0-FC_FLOW.py`
2. Open browser: `http://localhost:8080`
3. Verify 4 rooms load:
   - Room 1: Command Post (pipeline control)
   - Room 2: File Center (MiXplorer + Code View)
   - Room 3: Execution Terminal (real-time output)
   - Room 4: AI Chat (K9 Soldier mode)

#### 3.3.3 Verify Terminal Functionality
1. Set PIN via UI or `TerminalBridge.setupPin()`
2. Unlock workstation via UI
3. Execute pipeline command in Room 1
4. Observe real-time output in Room 3 via WebSocket
4. Check audit log in `shared/audit.log`

### Phase 4: Integration with Division 5 C++ Components (Week 4)

#### 3.4.1 Connect Execution Console (C++) to TerminalBridge (TypeScript)
| Direction | Mechanism | Implementation |
|-----------|-----------|----------------|
| Console → TerminalBridge | HTTP POST / WebSocket | Execute pipeline commands |
| TerminalBridge → Console | WebSocket events | Phase changes, approvals, output |
| Console → TerminalBridge | Shared files | Audit log, mesh manifest |

#### 3.4.2 Connect Operator Shell (C++) to TerminalBridge
| Direction | Mechanism | Implementation |
|-----------|-----------|----------------|
| Shell → TerminalBridge | WebSocket | PTY output streaming |
| TerminalBridge → Shell | WebSocket commands | PTY input injection, resize |

#### 3.4.3 Governance Enforcement
- **Room 2 Green Light**: Execution Console enforces; TerminalBridge UI shows approval buttons
- **Operator Authority**: Direct Shell access bypasses workflow; UI shows "Operator Shell" tab
- **AI Advisory Only**: TerminalBridge AI chat shows suggestions; no auto-execute

---

## 4. File Inventory for Recovery

### 4.1 TypeScript Sources (Exact Copies)
| Source | Destination | Lines |
|--------|-------------|-------|
| `TerminalBridge.ts` | `src/version_one/TerminalBridge.ts` | 1,109 |
| `TerminalBridgeFactory.ts` | `src/version_one/TerminalBridgeFactory.ts` | ~100 |
| `SessionManager.ts` | `src/version_one/SessionManager.ts` | ~200 |
| `SessionPanel.ts` | `src/version_one/SessionPanel.ts` | ~450 |
| `AuditTreeView.ts` | `src/version_one/AuditTreeView.ts` | ~150 |
| `BridgeConnector.ts` | `src/version_one/BridgeConnector.ts` | ~100 |
| `CommandRegistry.ts` | `src/version_one/CommandRegistry.ts` | ~200 |
| `DialogPanel.ts` | `src/version_one/DialogPanel.ts` | ~200 |
| `FluidDialog.ts` | `src/version_one/FluidDialog.ts` | ~150 |
| `FluidDisplay.ts` | `src/version_one/FluidDisplay.ts` | ~100 |
| `FluidScanner.ts` | `src/version_one/FluidScanner.ts` | ~100 |
| `MeshTreeView.ts` | `src/version_one/MeshTreeView.ts` | ~200 |
| `RoomTreeView.ts` | `src/version_one/RoomTreeView.ts` | ~150 |
| `StatusBarManager.ts` | `src/version_one/StatusBarManager.ts` | ~100 |

### 4.2 Python Sources (Exact Copies)
| Source | Destination | Lines |
|--------|-------------|-------|
| `FlowStation-v1.1.0-FC_FLOW.py` | `src/version_one/FlowStation-v1.1.0-FC_FLOW.py` | 1,527 |
| `ai_memory.py` | `src/version_one/ai_memory.py` | ~200 |
| `flow_lock.py` | `src/version_one/flow_lock.py` | ~300 |
| `flow_split.py` | `src/version_one/flow_split.py` | ~300 |
| `flow_sort.py` | `src/version_one/flow_sort.py` | ~300 |
| `flow_integrate.py` | `src/version_one/flow_integrate.py` | ~300 |
| `burner/burner_gate.py` | `src/version_one/burner/burner_gate.py` | ~100 |
| `burner/burner_ipc.py` | `src/version_one/burner/burner_ipc.py` | ~150 |
| `burner/burner_main.py` | `src/version_one/burner/burner_main.py` | ~200 |
| `burner/burner_ram.py` | `src/version_one/burner/burner_ram.py` | ~100 |
| `burner/burner_state.py` | `src/version_one/burner/burner_state.py` | ~100 |

### 4.3 Room UI Files (Exact Copies)
| Source | Destination |
|--------|-------------|
| `rooms/room1_command_post.html` | `src/version_one/rooms/room1_command_post.html` |
| `rooms/room2_file_status.html` | `src/version_one/rooms/room2_file_status.html` |
| `rooms/room3_terminal.html` | `src/version_one/rooms/room3_terminal.html` |
| `rooms/room4_ai_chat.html` | `src/version_one/rooms/room4_ai_chat.html` |
| `rooms/build_ui.py` | `src/version_one/rooms/build_ui.py` |

### 4.4 Configuration Files (Exact Copies)
| Source | Destination |
|--------|-------------|
| `package.json` | `src/version_one/package.json` |
| `tsconfig.json` | `src/version_one/tsconfig.json` |
| `requirements.txt` | `src/version_one/requirements.txt` |
| `requirements-dev.txt` | `src/version_one/requirements-dev.txt` |
| `pyproject.toml` | `src/version_one/pyproject.toml` |
| `.gitignore` | `src/version_one/.gitignore` |

---

## 5. Verification Checklist

### 5.1 Source Recovery
- [ ] All TypeScript files copied to `src/version_one/`
- [ ] All Python files copied to `src/version_one/`
- [ ] All room HTML files copied
- [ ] Configuration files copied
- [ ] `npm install` succeeds
- [ ] `npx tsc` compiles without errors
- [ ] `python3 FlowStation-v1.1.0-FC_FLOW.py` starts without errors
- [ ] HTTP server responds on port 8080
- [ ] WebSocket server responds on port 8081

### 5.2 Browser UI
- [ ] `python3 rooms/build_ui.py` generates `compiled.html`
- [ ] `http://localhost:8080` loads 4-room interface
- [ ] Room 1: Command Post loads pipeline controls
- [ ] Room 2: File Center loads MiXplorer + Code View
- [ ] Room 3: Execution Terminal connects to WebSocket
- [ ] Room 4: AI Chat loads K9 Soldier interface

### 5.3 Terminal Functionality
- [ ] PIN setup works (PBKDF2-SHA256)
- [ ] Unlock with PIN works (TTL session)
- [ ] Pipeline commands execute: lock, split, sort, integrate
- [ ] Real-time output streams to Room 3 via WebSocket
- [ ] Audit log entries appear in `shared/audit.log`
- [ ] Mesh manifest readable
- [ ] Logic lock verification works

### 5.4 Integration with C++ Components
- [ ] Execution Console (C++) can trigger pipeline via TerminalBridge
- [ ] TerminalBridge streams output to Room 3 UI
- [ ] Operator Shell (C++) PTY output visible in Version One UI
- [ ] Room 2 Green Light approval works via UI
- [ ] Audit log captures all commands from both stacks
- [ ] All 111 existing C++ tests still pass

---

## 6. Risk Assessment

| Risk | Likelihood | Impact | Mitigation |
|------|------------|--------|------------|
| TypeScript compilation fails | Medium | High | Use exact original `tsconfig.json`, same Node.js version |
| Python dependencies missing | Low | Medium | Use original `requirements.txt`, virtualenv |
| WebSocket protocol mismatch | Medium | High | Use exact TerminalBridge.ts protocol, version handshake |
| Port conflicts (8080/8081) | Low | Medium | Configurable ports, different from C++ components |
| Session sync between stacks | High | High | Single source of truth: shared files in `/shared/` |
| AI silent execution | Low | Critical | Enforce at C++ Shell level: no auto-execute |
| Room 2 approval bypass | Low | Critical | Enforce at Execution Console level |

---

## 7. Success Criteria

| Criterion | Verification Method |
|-----------|---------------------|
| Original TypeScript compiles | `npx tsc --project tsconfig.json` |
| Python server starts | `python3 FlowStation-v1.1.0-FC_FLOW.py` |
| 4-room UI loads | Browser: `http://localhost:8080` |
| Room 3 terminal streams output | WebSocket frames visible in DevTools |
| Pipeline commands execute | Room 1 → Room 3 output visible |
| PIN auth works | Lock/unlock via UI |
| Audit log appended | `tail -f shared/audit.log` |
| C++ tests still pass | `make test` (111 tests) |
| Execution Console triggers pipeline | C++ → TypeScript IPC |
| Operator Shell PTY visible in UI | PTY output in Room 3 |

---

## 8. Timeline Summary

| Week | Focus | Deliverable |
|------|-------|-------------|
| 1 | Source Recovery | All original sources in `src/version_one/`, compiles/runs |
| 2 | Integration Architecture | IPC design, shared state, decision on Option A vs B |
| 3 | Browser UI Restoration | 4-room UI loads, terminal streams output |
| 4 | C++ Integration | Execution Console ↔ TerminalBridge, governance enforced |

---

**Report Location**: `reports/version_one_terminal_recovery_plan.md`  
**Android Downloads**: `/storage/emulated/0/Download/version_one_terminal_recovery_plan_2026-11-22.md`