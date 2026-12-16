# FM-001-D: Selected Architecture and Technical Justification

**Mission**: FM-DEMON-001 — FLOW-MISSION — Master Engineering Directive  
**Report**: FM-001-D — Selected Architecture and Technical Justification  
**Classification**: FOUNDER-DIRECTED ENGINEERING MISSION — READ-ONLY RESEARCH  
**Date**: 2026-12-14  
**Authority**: Founder — Sole Final Decision-Maker  
**Execution Mode**: READ-ONLY — NO SOURCE MODIFICATIONS  

---

## 1. EXECUTIVE SUMMARY

**Selected Architecture: Architecture A — Pure Termux Native**

This is the only architecture that can be implemented immediately without Android SDK installation, fits within the 2.8GB available RAM budget, and provides direct integration with Sovereign PEU. Architectures B and C require Android NDK/SDK installation which is not currently available on the device.

---

## 2. SELECTION RATIONALE

### 2.1 Decision Matrix Summary

| Criterion | Architecture A | Architecture B | Architecture C |
|-----------|---------------|----------------|----------------|
| RAM footprint | **~250-400MB** | ~370-420MB | ~320-570MB |
| Can implement now | **YES** | NO (needs SDK) | NO (needs SDK) |
| PEU integration | DIRECT | Via JNI/socket | Via JNI/socket |
| Dev complexity | LOW (1-3 weeks) | MEDIUM (4-6 weeks) | HIGH (1-2 months) |
| Risk | LOW | MEDIUM | HIGH |
| Android SDK required | NO | YES | YES |

### 2.2 Why Architecture A Wins

| Factor | Evidence |
|--------|----------|
| **Implementable now** | gcc, g++, cmake, python3, node, tmux, ncurses-dev all installable via apt |
| **RAM constraint** | ~2.8GB available at idle; Architecture A uses ~250-400MB vs ~370-570MB for B/C |
| **PEU integration** | Same repository, same C++ codebase — no JNI/socket bridge complexity |
| **No SDK dependency** | No Android NDK, no Kotlin, no Java found on device |
| **Proven stack** | tmux 3.5a already installed; ncurses-dev available; gcc 14.2.0 available |

---

## 3. SELECTED ARCHITECTURE SPECIFICATION

### 3.1 Component Diagram

```
┌─────────────────────────────────────────────────────────────┐
│                     ANDROID TERMUX                          │
│  ┌─────────────────────────────────────────────────────┐   │
│  │  tmux session (4 panes)                             │   │
│  │  ├─ Pane 1: Main terminal (bash + neovim)           │   │
│  │  ├─ Pane 2: Build/test output                       │   │
│  │  ├─ Pane 3: Mission execution (FLOW-MISSION daemon) │   │
│  │  └─ Pane 4: Performance telemetry (live metrics)    │   │
│  │                                                       │   │
│  │  Floating controls (tmux pop-up window):            │   │
│  │  • Start/Stop mission                               │   │
│  │  • Workspace switch                                 │   │
│  │  • Performance monitor toggle                       │   │
│  │  • Quick file access                                │   │
│  │                                                       │   │
│  │  File browser: ncurses-based directory navigator    │   │
│  │  Code editor: neovim with LSP                       │   │
│  │  Performance notes: SQLite + append-only log        │   │
│  └─────────────────────────────────────────────────────┘   │
└─────────────────────────────────────────────────────────────┘
```

### 3.2 Component Specifications

| Component | Technology | Version | Source | RAM |
|-----------|-----------|---------|--------|-----|
| Terminal | foot | apt | ~30MB |
| Shell | bash | installed | ~10MB |
| Editor | neovim | apt | ~30MB |
| Multiplexer | tmux | installed 3.5a | ~15MB |
| TUI Framework | ncurses | libncurses-dev | ~5MB |
| C++ Compiler | g++ | 14.2.0 | ~20MB |
| Python | python3 | 3.13.5 | ~40MB |
| Node.js | node | 24.22.3 | ~50MB |
| Data Storage | SQLite | libsqlite3-dev | ~10MB |
| Android Integration | Termux:API | tools present | ~5MB |
| **TOTAL** | | | **~165MB** |

### 3.3 Memory Budget

| Component | Allocation | Justification |
|-----------|-----------|---------------|
| Android system + Termux + Debian base | ~4.8GB | Running at idle (MemTotal - MemAvailable) |
| FLOW-MISSION application stack | ~150-200MB | All components above |
| Working set (buffers, caches, logs) | ~100-200MB | Depends on workload |
| **Total application footprint** | **~250-400MB** | Within 2.8GB available |
| **Headroom for Android OOM** | **~2.4GB** | Conservative margin |

---

## 4. TECHNICAL JUSTIFICATION

### 4.1 Why C++ for Core Components

| Factor | Evidence |
|--------|----------|
| Compiler available | g++ 14.2.0 installed |
| Performance-critical | Terminal rendering, file I/O, IPC |
| PEU integration | Same language as Sovereign PEU source |
| Binary size | Small (~5-10MB per executable) |
| Memory control | Manual management, no GC pauses |
| ARM64 optimization | -march=native support |

### 4.2 Why Python for Scripting/Glue

| Factor | Evidence |
|--------|----------|
| Interpreter available | python3 3.13.5 installed |
| Rapid development | Faster iteration for mission logic |
| PEU integration | Can call C++ binaries via subprocess |
| Existing ecosystem | Many Python packages already installed |
| Memory overhead | ~40MB, acceptable for scripts |

### 4.3 Why tmux for Multiplexing

| Factor | Evidence |
|--------|----------|
| Already installed | tmux 3.5a |
| Persistent sessions | Survives disconnect |
| Multiple panes | 4-pane layout for dev workflow |
| Low overhead | ~15MB RAM |
| Proven on Termux | Widely used on Android |

### 4.4 Why neovim for Editing

| Factor | Evidence |
|--------|----------|
| Available via apt | neovim package |
| Modal editing | Efficient for code navigation |
| LSP support | Language Server Protocol for code intelligence |
| Plugin ecosystem | Extensible for mission-specific needs |
| Low overhead | ~30MB RAM |

### 4.5 Why ncurses for TUI

| Factor | Evidence |
|--------|----------|
| Development headers | libncurses-dev installed |
| Terminal abstraction | Works across terminal types |
| Low overhead | ~5MB RAM |
| Proven technology | Decades of use in terminal apps |
| Android-compatible | No GPU dependency |

### 4.6 Why SQLite for Data

| Factor | Evidence |
|--------|----------|
| Development headers | libsqlite3-dev installed |
| Zero-configuration | No server process |
| Single file | Easy backup/migration |
| ACID compliant | Reliable for performance notes |
| Low overhead | ~10MB RAM |

---

## 5. ARCHITECTURE COMPONENTS (FM-001-F THROUGH FM-001-P)

The following components will be built as part of FLOW-MISSION:

| Deliverable | Component | Technology | Estimated Effort |
|-------------|-----------|------------|-----------------|
| FM-001-F | Flow-Mission Interface | ncurses + neovim + tmux | 1 week |
| FM-001-G | Floating Control System | tmux pop-up windows | 3-5 days |
| FM-001-H | Code-File System | ncurses file browser | 1 week |
| FM-001-I | Multiplexer | tmux session management | 2-3 days |
| FM-001-J | Performance Notes | SQLite + append-only log | 1 week |
| FM-001-K | AI Integration | OpenCode API + Python | 1 week |
| FM-001-L | Sovereign Authority | Direct C++ integration with PEU | 1-2 weeks |
| FM-001-M | Benchmark Suite | C++ benchmarks + Python | 1 week |
| FM-001-N | Installation Strategy | Shell script + apt | 2-3 days |
| FM-001-O | Implementation Roadmap | Documentation | 2-3 days |
| FM-001-P | Prototype Directory | Repository structure | 2-3 days |

**Total estimated effort: 6-10 weeks** for a single developer.

---

## 6. INTEGRATION WITH SOVEREIGN PEU

FLOW-MISSION Architecture A integrates directly with Sovereign PEU because both reside in the AI-FlowStation repository:

```
FLOW-MISSION (tmux + neovim + C++ tools)
    │
    ├─ Direct C++ includes → src/peu/src/
    │   ├── LawGic (warrant/GL authority)
    │   ├── ERM (evidence store)
    │   ├── Buzzkill (enforcement)
    │   ├── UnixRelay (IPC transport)
    │   └── Tecuani (cross-sector coordination)
    │
    ├─ Shared build system → CMake (burners library)
    │
    └─ Same runtime environment → Debian PRoot
```

**No JNI bridge, no socket serialization, no process boundary** — direct in-process integration where needed.

---

## 7. RISK ASSESSMENT

| Risk | Severity | Likelihood | Mitigation |
|------|----------|------------|------------|
| tmux pop-up rendering issues on Android | MEDIUM | MEDIUM | Test early; fall back to split-pane |
| ncurses touch interaction poor | MEDIUM | HIGH | Use keyboard shortcuts as primary input |
| neovim LSP slow on ARM64 | LOW | MEDIUM | Use lightweight LSP or disable |
| SQLite corruption on power loss | LOW | LOW | WAL mode + regular backups |
| tmux session lost on app kill | MEDIUM | LOW | Use tmux resurrect plugin |
| Out of memory (Android OOM killer) | HIGH | LOW | Keep under 2GB; monitor RSS |

---

## 8. SOURCE EVIDENCE INDEX

| Ref | File | Repository | Commit |
|-----|------|------------|--------|
| R-01 | `src/peu/src/CMakeLists.txt` | AI-FlowStation | `9f0d98f` |
| R-02 | `src/peu/src/daemon/sovereign_daemon.cpp` | AI-FlowStation | `9f0d98f` |
| R-03 | `src/peu/src/relay/unix_relay.cpp` | AI-FlowStation | `9f0d98f` |
| R-04 | `src/peu/src/burners/buzzkill.cpp` | AI-FlowStation | `9f0d98f` |
| R-05 | `src/peu/src/burners/erm.cpp` | AI-FlowStation | `9f0d98f` |
| R-06 | `apt-cache search` | System | Current |
| R-07 | `which gcc g++ cmake make python3 node tmux neovim` | System | Current |
| R-08 | `cat /proc/meminfo` | System | Current |
| R-09 | `lscpu` | System | Current |

---

**End of Report FM-001-D — Selected Architecture and Technical Justification**

**Selected: Architecture A — Pure Termux Native. ~250-400MB RAM, 4-8 weeks development, implementable immediately, direct PEU integration.**

**Next: FM-001-E — Explicit 8GB Memory Budget**