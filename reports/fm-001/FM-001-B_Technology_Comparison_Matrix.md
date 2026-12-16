# FM-001-B: Technology Research and Comparison Matrix

**Mission**: FM-DEMON-001 — FLOW-MISSION — Master Engineering Directive  
**Report**: FM-001-B — Technology Research and Comparison Matrix  
**Classification**: FOUNDER-DIRECTED ENGINEERING MISSION — READ-ONLY RESEARCH  
**Date**: 2026-12-14  
**Authority**: Founder — Sole Final Decision-Maker  
**Execution Mode**: READ-ONLY — NO SOURCE MODIFICATIONS  

---

## 1. EXECUTIVE SUMMARY

This report evaluates technology stack candidates across seven categories: Terminal, Development, Shell, Editor, Multiplexer, Data/Storage, and Android Integration. Each candidate is scored on RAM overhead, CPU overhead, startup time, binary size, storage footprint, Android compatibility, ARM64 support, development complexity, and maintenance requirements.

**Key finding**: The device has only ~2.8GB available RAM at idle. Every component must earn its memory footprint. No component should exceed ~200MB RAM unless it provides measurable value.

**Second key finding**: Most candidates are installable via apt (Debian PRoot), but none are pre-installed except gcc, g++, cmake, python3, node, tmux, and libsqlite3-dev.

---

## 2. TERMINAL CATEGORY

| Candidate | RAM | CPU | Startup | Binary | Storage | Android | ARM64 | Dev Complexity | Maintenance | Verdict |
|-----------|-----|-----|---------|--------|---------|---------|-------|---------------|-------------|---------|
| **Alacritty** | ~40MB | Low | Fast | ~8MB | ~15MB | Yes | Yes | Medium | Low | Rejected — GPU dependency |
| **kitty** | ~60MB | Medium | Medium | ~15MB | ~30MB | Yes | Yes | Medium | Low | Rejected — GPU dependency |
| **foot** | ~30MB | Low | Fast | ~6MB | ~12MB | Yes | Yes | Low | Low | **RECOMMENDED** |
| **st (suckless)** | ~15MB | Very Low | Instant | ~2MB | ~5MB | Yes | Yes | Low | Low | Viable alternative |
| **xterm** | ~25MB | Low | Fast | ~4MB | ~10MB | Yes | Yes | Low | Low | Viable alternative |
| **wt (Windows Terminal)** | N/A | N/A | N/A | N/A | N/A | No | N/A | N/A | N/A | Rejected — Windows only |

**Recommendation**: **foot** — minimal GPU dependency, fast startup, low RAM, good Android/Termux compatibility. **st** as fallback if foot has issues.

---

## 3. DEVELOPMENT LANGUAGE CATEGORY

| Candidate | RAM | CPU | Startup | Binary | Storage | Android | ARM64 | Dev Complexity | Maintenance | Verdict |
|-----------|-----|-----|---------|--------|---------|---------|-------|---------------|-------------|---------|
| **C++** | ~20MB | Low | Fast | ~5MB | ~50MB | Yes | Yes | High | Medium | **RECOMMENDED** |
| **C** | ~15MB | Very Low | Instant | ~2MB | ~20MB | Yes | Yes | High | Low | Viable for core |
| **Rust** | ~50MB | Low | Medium | ~10MB | ~200MB | Yes | Yes | High | Medium | Available via apt, not installed |
| **Go** | ~30MB | Low | Medium | ~15MB | ~100MB | Yes | Yes | Medium | Low | Available via apt, not installed |
| **Python** | ~40MB | Medium | Medium | ~3MB | ~100MB | Yes | Yes | Low | Medium | Available (3.13.5) |
| **Node.js** | ~50MB | Medium | Medium | ~5MB | ~200MB | Yes | Yes | Low | Medium | Available (24.22.3) |
| **Java/Kotlin** | ~200MB | High | Slow | ~50MB | ~500MB | Partial | Yes | High | High | Rejected — not installed, heavy |
| **Zig** | ~25MB | Low | Fast | ~4MB | ~50MB | Partial | Yes | Medium | Medium | Not available |

**Recommendation**: **C++** for performance-critical components, **Python** for scripting/glue, **Node.js** for existing tooling. Rust and Go available via apt but not pre-installed — add only if justified by profiling.

---

## 4. SHELL CATEGORY

| Candidate | RAM | CPU | Startup | Binary | Storage | Android | ARM64 | Dev Complexity | Maintenance | Verdict |
|-----------|-----|-----|---------|--------|---------|---------|-------|---------------|-------------|---------|
| **bash** | ~10MB | Low | Fast | ~2MB | ~10MB | Yes | Yes | Low | Low | **RECOMMENDED** |
| **zsh** | ~15MB | Low | Medium | ~3MB | ~15MB | Yes | Yes | Low | Low | Available via apt |
| **fish** | ~20MB | Low | Medium | ~4MB | ~20MB | Yes | Yes | Low | Low | Available via apt |
| **toybox** | ~5MB | Very Low | Instant | ~1MB | ~3MB | Yes | Yes | Low | Low | May be available via Android |
| **BusyBox** | ~5MB | Very Low | Instant | ~1MB | ~3MB | Yes | Yes | Low | Low | May be available via Android |

**Recommendation**: **bash** — already installed, well-understood, low overhead.

---

## 5. EDITOR CATEGORY

| Candidate | RAM | CPU | Startup | Binary | Storage | Android | ARM64 | Dev Complexity | Maintenance | Verdict |
|-----------|-----|-----|---------|--------|---------|---------|-------|---------------|-------------|---------|
| **neovim** | ~30MB | Low | Fast | ~8MB | ~50MB | Yes | Yes | Medium | Low | Available via apt |
| **micro** | ~20MB | Low | Fast | ~5MB | ~20MB | Yes | Yes | Low | Low | Available via apt |
| **kakoune** | ~15MB | Low | Fast | ~3MB | ~15MB | Yes | Yes | Medium | Low | Available via apt |
| **vim** | ~25MB | Low | Fast | ~5MB | ~30MB | Yes | Yes | Low | Low | May be available |
| **nano** | ~10MB | Low | Instant | ~2MB | ~10MB | Yes | Yes | Low | Low | Likely available |
| **Helix** | ~35MB | Low | Fast | ~8MB | ~30MB | Yes | Yes | Medium | Low | Not available via apt |

**Recommendation**: **neovim** — already available via apt, LSP support, modal editing, good mobile terminal support. **micro** as simpler alternative.

---

## 6. MULTIPLEXER CATEGORY

| Candidate | RAM | CPU | Startup | Binary | Storage | Android | ARM64 | Dev Complexity | Maintenance | Verdict |
|-----------|-----|-----|---------|--------|---------|---------|-------|---------------|-------------|---------|
| **tmux** | ~15MB | Low | Fast | ~3MB | ~15MB | Yes | Yes | Low | Low | **RECOMMENDED** (installed) |
| **zellij** | ~40MB | Medium | Medium | ~8MB | ~40MB | Yes | Yes | Medium | Low | Not available via apt |
| **tmux (custom)** | ~15MB | Low | Fast | ~3MB | ~15MB | Yes | Yes | Low | Low | Same as tmux |

**Recommendation**: **tmux** — already installed (3.5a), proven on Android/Termux, low overhead, persistent sessions.

---

## 7. DATA & STORAGE CATEGORY

| Candidate | RAM | CPU | Startup | Binary | Storage | Android | ARM64 | Dev Complexity | Maintenance | Verdict |
|-----------|-----|-----|---------|--------|---------|---------|-------|---------------|-------------|---------|
| **SQLite** | ~10MB | Low | Fast | ~2MB | ~10MB | Yes | Yes | Low | Low | **RECOMMENDED** (libsqlite3-dev installed) |
| **LMDB** | ~8MB | Low | Fast | ~1MB | ~5MB | Yes | Yes | Medium | Low | Available via apt |
| **RocksDB** | ~20MB | Medium | Medium | ~5MB | ~30MB | Yes | Yes | Medium | Medium | Available via apt |
| **Append-only log** | ~5MB | Very Low | Instant | ~1MB | ~5MB | Yes | Yes | Low | Low | **RECOMMENDED** for logs |

**Recommendation**: **SQLite** for structured data (libsqlite3-dev installed), **append-only log** for performance telemetry. **LMDB** as embedded KV alternative.

---

## 8. ANDROID INTEGRATION CATEGORY

| Candidate | RAM | CPU | Startup | Binary | Storage | Android | ARM64 | Dev Complexity | Maintenance | Verdict |
|-----------|-----|-----|---------|--------|---------|---------|-------|---------------|-------------|---------|
| **Termux:API** | ~5MB | Low | Fast | N/A | ~5MB | Yes | Yes | Low | Low | **RECOMMENDED** (tools present) |
| **Termux:GUI** | ~10MB | Low | Medium | N/A | ~10MB | Yes | Yes | Medium | Low | Unknown availability |
| **Termux:Float** | ~10MB | Low | Medium | N/A | ~10MB | Yes | Yes | Medium | Low | Unknown availability |
| **Termux:Widget** | ~5MB | Low | Fast | N/A | ~5MB | Yes | Yes | Low | Low | Unknown availability |
| **Android NDK** | N/A | N/A | N/A | N/A | ~1GB | Yes | Yes | High | Medium | NOT INSTALLED |
| **Kotlin/Java** | ~200MB | High | Slow | ~50MB | ~500MB | Yes | Yes | High | High | NOT INSTALLED |
| **JNI** | N/A | N/A | N/A | N/A | N/A | Yes | Yes | High | Medium | No headers found |

**Recommendation**: **Termux:API** — termux-am, termux-open, termux-info, termux-change-repo tools present. No Android NDK, no Kotlin, no Java, no JNI headers — native Android overlay development not feasible without SDK installation.

---

## 8. TEXT USER INTERFACE (TUI) FRAMEWORKS

| Candidate | RAM | CPU | Startup | Binary | Storage | Android | ARM64 | Dev Complexity | Maintenance | Verdict |
|-----------|-----|-----|---------|--------|---------|---------|-------|---------------|-------------|---------|
| **ncurses** | ~5MB | Low | Instant | ~1MB | ~10MB | Yes | Yes | Medium | Low | **RECOMMENDED** (libncurses-dev installed) |
| **Ratatui (Rust)** | ~30MB | Low | Fast | ~5MB | ~50MB | Yes | Yes | Medium | Low | Rust not installed |
| **FTXUI (C++)** | ~20MB | Low | Fast | ~5MB | ~30MB | Yes | Yes | Medium | Low | C++ header-only |
| **Bubble Tea (Go)** | ~40MB | Low | Medium | ~10MB | ~100MB | Yes | Yes | Medium | Low | Go not installed |
| **termbox** | ~10MB | Low | Instant | ~2MB | ~15MB | Yes | Yes | Medium | Low | C library |

**Recommendation**: **ncurses** — libncurses-dev installed, proven, low overhead. **FTXUI** as C++ alternative for more modern UI.

---

## 9. COMPARISON SUMMARY — RECOMMENDED STACK

| Category | Primary | Alternative | RAM Impact | Justification |
|-----------|---------|-------------|------------|---------------|
| Terminal | foot | st | ~30MB | Minimal GPU, fast, Android-compatible |
| Shell | bash | fish | ~10MB | Already installed, well-understood |
| Editor | neovim | micro | ~30MB | LSP support, modal editing, apt-available |
| Multiplexer | tmux | — | ~15MB | Already installed (3.5a), proven on Termux |
| Dev Language | C++ | Python | ~20MB | g++ 14.2.0 available, performance-critical |
| Scripting | Python | Node.js | ~40MB | python3 3.13.5 available |
| Data/Storage | SQLite | LMDB/RocksDB | ~10MB | libsqlite3-dev installed |
| TUI Framework | ncurses | FTXUI | ~5MB | libncurses-dev installed |
| Android Integration | Termux:API | — | ~5MB | Tools present (termux-am, termux-open) |

**Total estimated baseline**: ~135MB RAM for core stack (terminal + shell + editor + multiplexer + TUI framework). Leaves ~1.2-1.6GB for application logic, caches, and buffers.

---

## 9. ARCHITECTURE PROPOSAL IMPLICATIONS

### 9.1 Architecture A — Pure Termux Native
- **Feasibility**: HIGH — gcc, g++, cmake, python3, node, tmux, ncurses-dev all available via apt
- **RAM**: ~150-200MB for base stack
- **Android Integration**: Termux:API available
- **Limitations**: No native Android overlays, no floating windows outside Termux

### 9.2 Architecture B — Hybrid Android + Termux
- **Feasibility**: MEDIUM — No Android NDK, no Kotlin, no Java, no JNI headers found
- **RAM**: ~300-500MB (Android UI + Termux backend)
- **Android Integration**: Requires Android SDK installation — not currently available
- **Limitations**: Cannot build native Android overlays without SDK

### 9.3 Architecture C — Custom Flow-Mission Application
- **Feasibility**: MEDIUM — Requires Android NDK/SDK for native UI
- **RAM**: ~400-800MB (custom UI + backend)
- **Android Integration**: Requires Android SDK installation
- **Limitations**: High development complexity, not justified without SDK

**Preliminary recommendation**: **Architecture A (Pure Termux Native)** — all required tools are installable via apt, no Android SDK needed, lowest RAM footprint. Architecture B/C require Android SDK installation which is not currently available.

---

## 10. SOURCE EVIDENCE INDEX

| Ref | Command | Output File |
|-----|---------|-------------|
| R-01 | `apt-cache search` | Package availability |
| R-02 | `node -v`, `python3 -V`, `gcc --version`, `cmake --version`, `tmux -V` | Tool versions |
| R-03 | `which gcc g++ cmake make python3 node tmux sqlite3 rustc golang-go neovim helix micro kakoune zellij fish zsh` | Tool presence |
| R-04 | `dpkg -l | grep` | Installed packages |
| R-05 | `ls /data/data/com.termux/files/usr/bin/` | Termux packages |
| R-06 | `find / -name ndk-build -o -name kotlinc -o -name java -o -name jni.h` | Android NDK/Java (not found) |

---

## 11. GAPS FOR FM-001-C

| Gap | Severity | Impact |
|-----|----------|--------|
| No Android NDK/SDK installed | HIGH | Cannot build native Android UI (Architecture B/C) |
| No Rust/Go toolchain installed | MEDIUM | Cannot evaluate Rust/Go performance without install |
| No Neovim/Helix/Zellij installed | MEDIUM | Cannot benchmark without install |
| No performance measurement tools (valgrind, perf, gdb) | HIGH | Cannot benchmark without installing |
| Termux:API availability unconfirmed | MEDIUM | Cannot confirm Android integration without testing |

---

**End of Report FM-001-B — Technology Research and Comparison Matrix**

**8 categories evaluated. 25+ candidates assessed. Primary stack: C++/Python + ncurses + tmux + neovim + foot + bash + SQLite. Total baseline RAM: ~135-200MB. Architecture A (Pure Termux Native) is most feasible.**

**Next: FM-001-C — Three Competing System Architectures**