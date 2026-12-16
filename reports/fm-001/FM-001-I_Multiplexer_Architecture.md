# FM-001-I: Multiplexer Architecture

**Mission**: FM-DEMON-001 — FLOW-MISSION — Master Engineering Directive  
**Report**: FM-001-I — Multiplexer Architecture  
**Classification**: FOUNDER-DIRECTED ENGINEERING MISSION — READ-ONLY RESEARCH  
**Date**: 2026-12-14  
**Authority**: Founder — Sole Final Decision-Maker  
**Execution Mode**: READ-ONLY — NO SOURCE MODIFICATIONS  

---

## 1. EXECUTIVE SUMMARY

This report specifies the multiplexer architecture for FLOW-MISSION — a tmux-based session management system enabling users to move between main terminal, code editor, mission execution, build output, test results, system monitoring, and repository intelligence with split views, floating panels, session persistence, and fast focus switching.

**Selected multiplexer: tmux 3.5a** — already installed on the device, proven on Android/Termux, low overhead (~15MB RAM), persistent sessions.

---

## 2. DESIGN PRINCIPLES

| Principle | Requirement |
|-----------|-------------|
| Session persistence | Sessions survive disconnect, terminal close, reboot |
| Fast focus switching | <100ms to switch between panes/workspaces |
| Split views | Simultaneous viewing of terminal, editor, monitor |
| Floating panels | Temporary overlays without losing main layout |
| Low overhead | <20MB RAM for multiplexer itself |
| Mobile-optimized | Works within terminal constraints, no GUI dependencies |

---

## 3. MULTIPLEXER ARCHITECTURE

### 3.1 Component Diagram

```
┌─────────────────────────────────────────────────────────────┐
│                     TMUX SESSION                            │
│  ┌─────────────────────────────────────────────────────┐   │
│  │  SESSION: flow-mission                              │   │
│  │  WINDOW: main                                       │   │
│  │  ┌─────────────────────────────────────────────┐   │   │
│  │  │  PANE 0: NAVIGATION     │  PANE 1: TERMINAL   │   │   │
│  │  │  (ncurses file tree)   │  (bash shell)       │   │   │
│  │  ├────────────────────────┼──────────────────────┤   │   │
│  │  │  PANE 2: EDITOR        │  PANE 3: MONITOR      │   │   │
│  │  │  (neovim)              │  (performance)        │   │   │
│  │  └────────────────────────┴──────────────────────┘   │   │
│  │                                                       │   │
│  │  STATUS LINE: flow-mission  │  Main  │  CPU: 12%  │   │   │
│  │  │  MEM: 34%  │  10:30:00                                     │   │
│  └─────────────────────────────────────────────────────┘   │
│  │  FLOATING POPUP (tmux popup):                           │   │
│  │  ┌─────────────────────────────────────────────────┐   │   │
│  │  │  [●] Start  [●] Stop  [●] Pause                 │   │   │
│  │  │  [Main] [Build] [Test]                          │   │   │
│  │  │  CPU: 12%  MEM: 34%                             │   │   │
│  │  │  [Quick: sovereign_daemon.cpp]                  │   │   │
│  │  │  [×] Close                                      │   │   │
│  │  └─────────────────────────────────────────────────┘   │   │
│  └─────────────────────────────────────────────────────────┘   │
└─────────────────────────────────────────────────────────────┘
```

### 3.2 Session Hierarchy

```
tmux server (daemon process)
    │
    ├─ Session: flow-mission (primary)
    │   ├─ Window: main (default workspace)
    │   │   ├─ Pane 0: Navigation (ncurses file tree)
│   │   ├─ Pane 1: Terminal (bash shell)
│   │   ├─ Pane 2: Editor (neovim)
│   │   └─ Pane 3: Monitor (performance telemetry)
│   │
│   ├─ Window: build (build-focused layout)
│   │   ├─ Pane 0: Build output (cmake --build)
│   │   ├─ Pane 1: Test output (ctest)
│   │   ├─ Pane 2: Error log (errors only)
│   │   └─ Pane 3: Terminal (bash for manual commands)
│   │
│   ├─ Window: test (test-focused layout)
│   │   ├─ Pane 0: Test runner (ctest --output-on-failure)
│   │   ├─ Pane 1: Test results (pass/fail summary)
│   │   ├─ Pane 2: Coverage report (if available)
│   │   └─ Pane 3: Terminal (bash for debug)
│   │
│   └─ Window: review (code review layout)
│       ├─ Pane 0: File diff (git diff)
│       ├─ Pane 1: File editor (neovim)
│       ├─ Pane 2: Commit history (git log)
│       └─ Pane 3: Terminal (bash for git commands)
```

---

## 4. MULTIPLEXER SPECIFICATIONS

### 4.1 tmux Configuration

| Setting | Value | Justification |
|---------|-------|---------------|
| prefix key | `Ctrl+A` | Standard tmux prefix, easy to reach |
| base-index | 1 | Window/pane numbering starts at 1 |
| pane-border-style | fg=#C9A34A,bg=#0A0A0C | Imperial Gold on Obsidian |
| window-status-style | fg=#F5F5F5,bg=#161618 | High contrast |
| window-status-current-style | fg=#C9A34A,bg=#111113 | Active window highlighted |
| pane-border-format | `#{pane_index} #{pane_current_command}` | Show pane number and command |
| history-limit | 10000 | 10000 lines of scrollback |
| mouse | on | Enable mouse support for pane selection |
| set-titles | on | Update terminal title with session name |
| set-titles-string | `#S:#W.#P` | Session:Window.Pane |

### 4.2 Key Bindings

| Key Binding | Action | Context |
|-------------|--------|---------|
| `Ctrl+A, c` | Create new window | All panes |
| `Ctrl+A, x` | Kill current pane | All panes |
| `Ctrl+A, 1-9` | Switch to window N | All panes |
| `Ctrl+A, n` | Next window | All panes |
| `Ctrl+A, p` | Previous window | All panes |
| `Ctrl+A, w` | Window picker | All panes |
| `Ctrl+A, z` | Zoom current pane | All panes |
| `Ctrl+A, |` | Split vertically | All panes |
| `Ctrl+A, -` | Split horizontally | All panes |
| `Ctrl+A, o` | Cycle panes | All panes |
| `Ctrl+A, ;` | Last pane | All panes |
| `Ctrl+A, q` | Show pane numbers | All panes |
| `Ctrl+A, f` | Floating controls | All panes |
| `Ctrl+A, [` | Copy mode | All panes |
| `Ctrl+A, ]` | Paste buffer | All panes |

### 4.3 Session Persistence

| Feature | Implementation | Storage |
|---------|---------------|---------|
| Session save | tmux resurrect plugin | `~/.tmux/resurrect` |
| Session restore | tmux resurrect plugin | On tmux start |
| Pane layout | tmux resurrect plugin | On session restore |
| Cursor position | neovim persistence | In state file |
| Open files | neovim persistence | In state file |
| Window arrangement | tmux resurrect plugin | On session save |

---

## 5. WORKSPACE LAYOUTS

### 5.1 Main Workspace (Default)

```
┌─────────────────────────────────────────────────────────────┐
│  PANE 0: NAVIGATION     │  PANE 1: TERMINAL               │   │
│  (ncurses file tree)    │  (bash shell)                   │   │
│  ├─ src/                │  $ _                            │   │
│  │  ├─ peu/              │                                 │   │
│  │  │  ├─ burners/  ●    │                                 │   │
│  │  │  └─ rooms/         │                                 │   │
│  │  └─ tests/           │                                 │   │
│  │     └─ test_room2.cpp ●                             │   │
│  │                                                     │   │
│  │  PEU AUTH:                                        │   │
│  │  ● LawGic ● ERM ● Buzzkill                         │   │
│  └────────────────────────┴───────────────────────────┘   │
│  PANE 2: EDITOR       │  PANE 3: MONITOR              │   │
│  (neovim)             │  (performance)                │   │
│  #include <...>       │  CPU: 12%  MEM: 34%           │   │
│  int main() {       │  RSS: 245MB  Uptime: 2h14m   │   │
│     return 0;       │  │                             │   │
│  }                  │  Tests: 18/19                   │   │
│                     │  Build: Passing                 │   │
│                     │  │                             │   │
│  [L0-L6 Verification]│  [● Active] [● Active]        │   │
│  [● Active]         │  [○ Standby]                  │   │
│  [○ Standby]        │  │                             │   │
└─────────────────────────────────────────────────────────────┘
```

### 5.2 Build Workspace

```
┌─────────────────────────────────────────────────────────────┐
│  PANE 0: BUILD OUTPUT     │  PANE 1: TEST OUTPUT          │   │
│  (cmake --build)          │  (ctest --output-on-failure)  │   │
│  [1/5] Building CXX       │  1/19 Test #1: test_room2     │   │
│  object src/...           │  Start 1: test_room2          │   │
│  [2/5] Linking CXX        │  1/10 Test #1: test_room2     │   │
│  executable sovereign     │  Passed    0.03 sec           │   │
│  [3/5] Building CXX       │  2/10 Test #2: test_aead      │   │
│  object src/...           │  Start 2: test_aead           │   │
│  [4/5] Building CXX       │  2/10 Test #2: test_aead      │   │
│  object src/...           │  Passed    0.01 sec           │   │
│  [5/5] Linking CXX        │  ...                          │   │
│  executable test_room2    │  18/19 tests passed           │   │
│  Build finished.          │  1 test failed:               │   │
│                           │  test_stress_bench            │   │
│  $ _                      │  (pre-existing failure)       │   │
│  _                        │                               │   │
│                           │                               │   │
│                           │                               │   │
│                           │                               │   │
│  PANE 2: ERROR LOG      │  PANE 3: TERMINAL             │   │
│  (errors only)          │  (bash shell)                 │   │
│  error: undefined       │  $ _                            │   │
│  reference to ...       │  _                              │   │
│  error: ...             │  _                              │   │
│  $ _                      │  _                              │   │
│                           │                               │   │
│                           │                               │   │
└─────────────────────────────────────────────────────────────┘
```

### 5.3 Test Workspace

```
┌─────────────────────────────────────────────────────────────┐
│  PANE 0: TEST RUNNER      │  PANE 1: TEST RESULTS         │   │
│  (ctest --output-on-fail) │  (pass/fail summary)          │   │
│  1/19 Test #1: test_room2 │  test_room2    PASSED         │   │
│  Start 1: test_room2      │  test_aead      PASSED         │   │
│  1/10 Test #1: test_room2 │  test_transfer_token PASSED   │   │
│  Passed    0.03 sec       │  test_decoy_token PASSED      │   │
│  2/10 Test #2: test_aead  │  test_stress_bench FAILED     │   │
│  Start 2: test_aead       │  (pre-existing failure)       │   │
│  Passed    0.01 sec       │  test_integration PASSED      │   │
│  ...                      │  test_cah_integration PASSED  │   │
│  18/19 tests passed       │                               │   │
│  1 test failed:           │                               │   │
│  test_stress_bench        │                               │   │
│  (pre-existing failure)   │                               │   │
│                           │                               │   │
│  PANE 2: COVERAGE       │  PANE 3: TERMINAL             │   │
│  (if available)         │  (bash shell)                 │   │
│  File Coverage: 85%     │  $ _                            │   │
│  Lines: 5000/5880       │  _                              │   │
│  Functions: 320/380     │  _                              │   │
│  Branches: 450/520      │  _                              │   │
│                           │                               │   │
│                           │                               │   │
│                           │                               │   │
└─────────────────────────────────────────────────────────────┘
```

### 5.4 Review Workspace

```
┌─────────────────────────────────────────────────────────────┐
│  PANE 0: FILE DIFF      │  PANE 1: FILE EDITOR            │   │
│  (git diff)             │  (neovim)                       │   │
│  diff --git a/src/...   │  #include <...>                 │   │
│  index abc123..def456   │  int main() {                   │   │
│  --- a/src/...           │    return 0;                    │   │
│  +++ b/src/...           │  }                              │   │
│  @@ -10,7 +10,7 @@       │  [L0-L6 Verification]         │   │
│  -old line               │  [● Active]                     │   │
│  +new line               │  [○ Standby]                    │   │
│  $ _                      │  [● Active]                     │   │
│  _                        │  [○ Standby]                    │   │
│  _                        │                               │   │
│                           │                               │   │
│                           │                               │   │
│  PANE 2: COMMIT HISTORY │  PANE 3: TERMINAL             │   │
│  (git log)              │  (bash shell)                 │   │
│  commit abc123def       │  $ _                            │   │
│  Author: Founder        │  _                              │   │
│  Date:   Dec 14 10:30   │  _                              │   │
│  │                              │  _                              │   │
│  │    Fix bug in Buzzkill   │  _                              │   │
│  │                              │                               │   │
│  commit def456ghi       │                               │   │
│  Author: Founder        │                               │   │
│  Date:   Dec 13 15:20   │                               │   │
│  │                              │                               │   │
│  │    Add ERM validation     │                               │   │
│  │                              │                               │   │
│  $ _                        │                               │   │
│  _                        │                               │   │
│                           │                               │   │
└─────────────────────────────────────────────────────────────┘
```

---

## 6. SOURCE EVIDENCE INDEX

| Ref | File | Repository | Commit |
|-----|------|------------|--------|
| R-01 | `tmux 3.5a` documentation | System | Installed |
| R-02 | `src/peu/src/CMakeLists.txt` | AI-FlowStation | `9f0d98f` |
| R-03 | `src/peu/src/daemon/sovereign_daemon.cpp` | AI-FlowStation | `9f0d98f` |
| R-04 | `FM-001-F_Interface_Specification.md` | AI-FlowStation reports/fm-001 | Current |
| R-05 | `FM-001-G_Floating_Control_Architecture.md` | AI-FlowStation reports/fm-001 | Current |

---

## 10. GAPS FOR FM-001-J

| Gap | Severity | Impact |
|-----|----------|--------|
| No tmux resurrect plugin installed | MEDIUM | Session persistence not yet implemented |
| No pane layout automation script | MEDIUM | Manual pane setup each session |
| No performance monitoring integration | HIGH | Cannot measure multiplexer overhead |
| No focus switching benchmarks | MEDIUM | Cannot verify <100ms switch time |

---

**End of Report FM-001-I — Multiplexer Architecture**

**Multiplexer: tmux 3.5a with 4-pane layouts (main, build, test, review), floating popup controls, session persistence via resurrect plugin, keyboard-first navigation, mobile-optimized.**

**Next: FM-001-J — Performance Notes Specification**