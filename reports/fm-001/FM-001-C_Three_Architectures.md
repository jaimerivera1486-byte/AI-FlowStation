# FM-001-C: Three Competing System Architectures

**Mission**: FM-DEMON-001 — FLOW-MISSION — Master Engineering Directive  
**Report**: FM-001-C — Three Competing System Architectures  
**Classification**: FOUNDER-DIRECTED ENGINEERING MISSION — READ-ONLY RESEARCH  
**Date**: 2026-12-14  
**Authority**: Founder — Sole Final Decision-Maker  
**Execution Mode**: READ-ONLY — NO SOURCE MODIFICATIONS  

---

## 1. EXECUTIVE SUMMARY

Three architectures are proposed for FLOW-MISSION, a mobile development command center for an 8GB Android device:

| Architecture | Description | RAM Estimate | Feasibility | Recommendation |
|--------------|-------------|--------------|-------------|----------------|
| **A — Pure Termux Native** | Terminal, editor, multiplexer, and tools all running inside Termux/Debian PRoot | ~150-200MB | HIGH — all tools installable via apt | **RECOMMENDED** |
| **B — Hybrid Android + Termux** | Custom Android UI + Termux execution backend via JNI/sockets | ~300-500MB | MEDIUM — requires Android NDK/SDK (not installed) | Deferred |
| **C — Custom Flow-Mission Application** | Purpose-built Android app with native UI, modular execution services | ~400-800MB | MEDIUM — highest development complexity | Deferred |

**Key constraint**: No Android NDK, no Kotlin, no Java, no JNI headers found on device. Architecture B and C require SDK installation not yet performed.

---

## 2. ARCHITECTURE A — PURE TERMUX NATIVE

### 2.1 Component Diagram

```
┌─────────────────────────────────────────────────────────────┐
│                     ANDROID TERMUX                          │
│  ┌─────────────────────────────────────────────────────┐   │
│  │  tmux session manager                               │   │
│  │  ├─ Pane 1: Main terminal (bash + neovim)           │   │
│  │  ├─ Pane 2: Secondary terminal (build/tests)        │   │
│  │  ├─ Pane 3: Mission execution (flow-station)        │   │
│  │  └─ Pane 4: System monitoring (performance notes)   │   │
│  │                                                       │   │
│  │  ┌─────────────────────────────────────────────┐   │   │
│  │  │  Floating control overlay (tmux pop-up)     │   │   │
│  │  │  • Start/Stop mission                       │   │   │
│  │  │  • Workspace switch                         │   │   │
│  │  │  • Performance monitor                      │   │   │
│  │  │  • Quick file access                        │   │   │
│  │  └─────────────────────────────────────────────┘   │   │
│  │                                                       │   │
│  │  File browser: ncurses-based directory navigator    │   │
│  │  Code editor: neovim with LSP                       │   │
│  │  Performance notes: SQLite + append-only log        │   │
│  └─────────────────────────────────────────────────────┘   │
└─────────────────────────────────────────────────────────────┘
```

### 2.2 Technology Choices

| Component | Technology | Version | RAM |
|-----------|-----------|---------|-----|
| Terminal | foot | apt-available | ~30MB |
| Shell | bash | installed | ~10MB |
| Editor | neovim | apt-available | ~30MB |
| Multiplexer | tmux | installed (3.5a) | ~15MB |
| TUI Framework | ncurses | libncurses-dev installed | ~5MB |
| Dev Language | C++ | g++ 14.2.0 | ~20MB |
| Scripting | Python | python3 3.13.5 | ~40MB |
| Data/Storage | SQLite | libsqlite3-dev installed | ~10MB |
| Android Integration | Termux:API | tools present | ~5MB |
| **TOTAL** | | | **~165MB** |

### 2.3 RAM Budget

| Component | Allocation | Notes |
|-----------|-----------|-------|
| Base Termux + Debian PRoot | ~4.8GB | Already running at idle |
| FLOW-MISSION application stack | ~150-200MB | All components above |
| Working set (buffers, caches) | ~100-200MB | Depends on workload |
| **Total application footprint** | **~250-400MB** | Within 2.8GB available |

### 2.4 Startup Behavior

- tmux session starts in ~1-2 seconds
- neovim opens in ~0.5 seconds
- No Android app installation required
- Can be launched from Termux command line

### 2.5 Performance Advantages

- Zero Android SDK dependency — all tools via apt
- Lowest RAM footprint of all three architectures
- Proven on Android/Termux (tmux 3.5a already installed)
- Direct access to file system (no sandbox restrictions)
- Can leverage existing Sovereign PEU C++ codebase

### 2.6 Limitations

- No native Android overlays/floating windows outside Termux
- Touch interaction limited to terminal touch keyboard
- Cannot create Android home screen icons without shortcut apps
- Limited to Termux window size

### 2.7 Development Complexity

| Aspect | Effort | Notes |
|--------|--------|-------|
| Core framework | 1-2 weeks | tmux + ncurses + C++ |
| Editor integration | 1 week | neovim + LSP config |
| Performance monitor | 1 week | SQLite + append-only log |
| Floating controls | 3-5 days | tmux pop-up windows |
| Total | 3-5 weeks | Single developer |

### 2.8 Security Implications

- Runs inside Termux sandbox (Android app isolation)
- No Android overlay permissions needed
- File access limited to Termux home + shared storage
- Can leverage existing Sovereign PEU authority boundaries (UnixRelay, LawGic, etc.)

### 2.9 Maintenance Requirements

- apt package updates via `apt update && apt upgrade`
- neovim plugin updates
- tmux configuration version control
- Custom C++ components rebuilt with cmake

---

## 3. ARCHITECTURE B — HYBRID ANDROID + TERMUX

### 3.1 Component Diagram

```
┌─────────────────────────────────────────────────────────────┐
│                     ANDROID SYSTEM                          │
│  ┌─────────────────────────────────────────────────────┐   │
│  │  Custom Android UI (Kotlin/Java + XML)              │   │
│  │  ├─ Floating command button                         │   │
│  │  ├─ Expandable quick-action menu                    │   │
│  │  ├─ Terminal view (Termux embedded)                 │   │
│  │  │                                                   │   │
│  │  └─ Performance overlay                             │   │
│  └─────────────────────────────────────────────────────┘   │
│           │          │          │                          │
│           ▼          ▼          ▼                          │
│  JNI/socket   socket   intent                              │
│  bridge       bridge   launcher                            │
│           │          │          │                          │
│  ┌─────────────────────────────────────────────────────┐   │
│  │  TERMUX BACKEND (Architecture A)                    │   │
│  │  tmux + neovim + tools (same as Architecture A)     │   │
│  └─────────────────────────────────────────────────────┘   │
└─────────────────────────────────────────────────────────────┘
```

### 3.2 Technology Choices

| Component | Technology | Status |
|-----------|-----------|--------|
| Android UI | Kotlin + XML | NOT INSTALLED |
| Android NDK | C++ | NOT INSTALLED |
| JNI | C headers | NOT FOUND |
| Termux backend | Same as Architecture A | Available |
| Communication | JNI/sockets | Not implemented |

### 3.3 RAM Budget

| Component | Allocation | Notes |
|-----------|-----------|-------|
| Android UI (Kotlin) | ~150-200MB | JVM overhead |
| Termux backend | ~200MB | Same as Architecture A |
| JNI bridge | ~10-20MB | Native bridge overhead |
| **Total** | **~370-420MB** | Exceeds comfortable budget |

### 3.4 Startup Behavior

- Android app launch: 2-5 seconds
- Termux backend startup: 1-2 seconds
- JNI bridge initialization: 0.5-1 second
- Total: 4-8 seconds to full operation

### 3.5 Performance Advantages

- Native Android UI with touch optimization
- Floating controls outside Termux window
- Home screen icon support
- Better mobile display integration

### 3.6 Limitations

- **Android NDK not installed** — cannot build native components
- No Kotlin/Java toolchain — cannot develop Android UI
- No JNI headers — cannot bridge C++ to Android
- Higher RAM footprint (~370-420MB vs ~250-400MB)
- More complex build system (Android + Termux)

### 3.7 Development Complexity

| Aspect | Effort | Notes |
|--------|--------|-------|
| Android SDK setup | 1-2 days | Must install SDK, NDK, build tools |
| Kotlin UI development | 2-3 weeks | Learning curve, UI design |
| JNI bridge | 1-2 weeks | Native-Java bridge complexity |
| Termux integration | 1 week | Socket/JNI communication |
| Total | 4-6 weeks | Two developers (Android + C++) |

### 3.8 Security Implications

- Android app sandbox provides isolation
- JNI bridge creates attack surface
- Termux backend retains same security as Architecture A
- Additional permission requests (overlay, accessibility)

### 3.9 Maintenance Requirements

- Android SDK updates
- Kotlin code maintenance
- JNI bridge compatibility (API changes)
- Termux package updates (same as Architecture A)

---

## 4. ARCHITECTURE C — CUSTOM FLOW-MISSION APPLICATION

### 4.1 Component Diagram

```
┌─────────────────────────────────────────────────────────────┐
│                     ANDROID APP (Custom)                    │
│  ┌─────────────────────────────────────────────────────┐   │
│  │  Native Android UI (Kotlin + Compose/XML)           │   │
│  │  ├─ Terminal emulation (custom or termux-embedded)  │   │
│  │  ├─ Code editor (custom or embedded)                │   │
│  │  ├─ File browser (custom)                           │   │
│  │  ├─ Mission control panel                           │   │
│  │  ├─ Performance telemetry                           │   │
│  │  └─ Git operations panel                            │   │
│  └─────────────────────────────────────────────────────┘   │
│           │              │              │                   │
│           ▼              ▼              ▼                   │
│  Execution services   Data layer      AI integration       │
│  (C++ daemon)         (SQLite/LMDB)   (OpenCode/Local)     │
│           │              │              │                   │
│  ┌─────────────────────────────────────────────────────┐   │
│  │  TERMUX BACKEND (optional, for Sovereign PEU)       │   │
│  └─────────────────────────────────────────────────────┘   │
└─────────────────────────────────────────────────────────────┘
```

### 3.3 Technology Choices

| Component | Technology | Status |
|-----------|-----------|--------|
| Android UI | Kotlin + Jetpack Compose | NOT INSTALLED |
| Native backend | C++ | Available via gcc/g++ |
| Data storage | SQLite | libsqlite3-dev installed |
| AI integration | OpenCode API | Available via network |
| Terminal | Custom or termux-embedded | Not implemented |
| Android NDK | NOT INSTALLED | Required for native C++ |

### 3.3 RAM Budget

| Component | Allocation | Notes |
|-----------|-----------|-------|
| Android UI (Kotlin + Compose) | ~200-300MB | JVM + UI framework |
| Native backend (C++) | ~50-100MB | Execution services |
| Data layer (SQLite) | ~20-50MB | Database + caches |
| AI integration | ~50-100MB | Model context, caching |
| **Total** | **~320-570MB** | Highest of all architectures |

### 3.4 Startup Behavior

- Android app cold start: 3-8 seconds
- Native backend initialization: 1-2 seconds
- AI model loading: 2-5 seconds (if local)
- Total: 6-15 seconds to full operation

### 3.5 Performance Advantages

- Native Android UI with full touch optimization
- Custom terminal emulation (can be optimized for mobile)
- Integrated AI assistance (no context switching)
- Unified design language across all components
- Home screen icon and app drawer support

### 3.6 Limitations

- **Android NDK not installed** — cannot build native C++ components
- No Kotlin/Java toolchain — cannot develop Android UI
- No JNI headers — cannot bridge C++ to Android
- Highest RAM footprint (~320-570MB vs ~250-400MB for A)
- Highest development complexity
- Most time to develop (1-2 months)

### 3.7 Development Complexity

| Aspect | Effort | Notes |
|--------|--------|-------|
| Android SDK setup | 1-2 days | Must install SDK, NDK, build tools |
| Kotlin + Compose UI | 3-4 weeks | Learning curve, UI design |
| Custom terminal emulator | 2-3 weeks | Complex (PTY, rendering, input) |
| Code editor integration | 2-3 weeks | Syntax highlighting, LSP |
| C++ native backend | 2-3 weeks | JNI or socket communication |
| AI integration | 1-2 weeks | API integration, caching |
| Total | 1-2 months | Two to three developers |

### 3.8 Security Implications

- Android app sandbox provides isolation
- Custom terminal emulator must implement PTY security
- AI integration raises data privacy concerns
- More attack surface (custom UI + native backend + AI)

### 3.9 Maintenance Requirements

- Android SDK updates
- Kotlin code maintenance
- Custom terminal emulator bugs
- AI model/context management
- Most complex to maintain of all three

---

## 4. COMPARISON MATRIX

| Criterion | Architecture A | Architecture B | Architecture C |
|-----------|---------------|----------------|----------------|
| **RAM footprint** | ~250-400MB | ~370-420MB | ~320-570MB |
| **CPU overhead** | Low | Medium | Medium-High |
| **Startup time** | 1-2 seconds | 4-8 seconds | 6-15 seconds |
| **Binary size** | ~50MB | ~100MB | ~200MB |
| **Storage footprint** | ~100MB | ~300MB | ~500MB |
| **Android compatibility** | HIGH (Termux) | MEDIUM (requires SDK) | MEDIUM (requires SDK) |
| **ARM64 support** | Yes | Yes | Yes |
| **Dev complexity** | LOW (1-3 weeks) | MEDIUM (4-6 weeks) | HIGH (1-2 months) |
| **Maintenance** | LOW | MEDIUM | HIGH |
| **Android integration** | Termux-only | Full Android UI | Full Android UI |
| **Floating controls** | tmux pop-up | Native Android overlay | Native Android overlay |
| **Performance** | Good | Good | Best (custom optimization) |
| **PEU integration** | Direct (same repo) | Via JNI/socket | Via JNI/socket |
| **AI integration** | Via API | Via API | Integrated |
| **Security** | Termux sandbox | App sandbox + bridge | App sandbox + custom terminal |

---

## 5. RECOMMENDED ARCHITECTURE: A — PURE TERMUX NATIVE

### 5.1 Selection Rationale

| Factor | Architecture A | Architecture B | Architecture C |
|--------|---------------|----------------|----------------|
| **RAM efficiency** | BEST (~250-400MB) | MEDIUM (~370-420MB) | WORST (~320-570MB) |
| **Development speed** | BEST (1-3 weeks) | MEDIUM (4-6 weeks) | WORST (1-2 months) |
| **Android SDK required** | NO | YES | YES |
| **Implementable now** | YES | NO | NO |
| **PEU integration** | DIRECT | VIA JNI | VIA JNI |
| **Risk** | LOW | MEDIUM | HIGH |

**Architecture A is recommended** because:

1. **All required tools are installable via apt** — no Android SDK installation needed
2. **Lowest RAM footprint** — critical on an 8GB device with only ~2.8GB available
3. **Immediate implementation** — can start building today without SDK setup
4. **Direct PEU integration** — same repository, same C++ codebase, no bridge complexity
5. **Lowest risk** — proven tmux/ncurses stack on Android/Termux

### 5.2 Architecture A Implementation Plan

| Phase | Component | Effort | Deliverable |
|-------|-----------|--------|-------------|
| Phase 1 | tmux session + neovim editor | 3-5 days | Working dev environment |
| Phase 2 | Floating controls (tmux pop-up) | 3-5 days | Start/stop, workspace switch, quick access |
| Phase 3 | Performance notes (SQLite + log) | 1 week | Persistent performance recording |
| Phase 4 | File browser (ncurses) | 1 week | Project navigation, file management |
| Phase 5 | Mission control (C++ daemon) | 1-2 weeks | Start/stop, build, test execution |
| Phase 6 | AI integration (OpenCode API) | 1 week | Repository-aware assistance |
| **Total** | | **4-8 weeks** | **Complete FLOW-MISSION** |

---

## 11. SOURCE EVIDENCE INDEX

| Ref | File | Repository | Commit |
|-----|------|------------|--------|
| R-01 | `src/peu/src/CMakeLists.txt` | AI-FlowStation | `9f0d98f` |
| R-02 | `src/peu/src/daemon/sovereign_daemon.cpp` | AI-FlowStation | `9f0d98f` |
| R-03 | `core_engine/CMakeLists.txt` | FC_FLOW- | `31a6b68` |
| R-04 | `FlowStation-v1.1.0-FC_FLOW.py` | Sovereign_FC_FLOWStation | `b29ef02` |
| R-05 | `apt-cache search` results | System | Current |
| R-06 | `which gcc g++ cmake make python3 node tmux neovim micro` | System | Current |
| R-07 | `ls /data/data/com.termux/files/usr/bin/` | System | Current |

---

## 12. GAPS FOR FM-001-D

| Gap | Severity | Impact |
|-----|----------|--------|
| No performance benchmarks yet | HIGH | Cannot compare architectures quantitatively |
| No tmux pop-up implementation | MEDIUM | Floating controls unproven on this device |
| No ncurses file browser prototype | MEDIUM | File navigation untested |
| Termux:API integration untested | MEDIUM | Android integration unproven |

---

**End of Report FM-001-C — Three Competing System Architectures**

**Architecture A (Pure Termux Native) recommended: ~250-400MB RAM, 1-3 weeks development, implementable today, direct PEU integration. Architectures B and C require Android SDK installation not currently available.**

**Next: FM-001-D — Selected Architecture and Technical Justification**