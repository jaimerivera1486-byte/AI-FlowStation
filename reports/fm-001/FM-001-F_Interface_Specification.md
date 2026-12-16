# FM-001-F: Flow-Mission Interface Specification

**Mission**: FM-DEMON-001 — FLOW-MISSION — Master Engineering Directive  
**Report**: FM-001-F — Flow-Mission Interface Specification  
**Classification**: FOUNDER-DIRECTED ENGINEERING MISSION — READ-ONLY RESEARCH  
**Date**: 2026-12-14  
**Authority**: Founder — Sole Final Decision-Maker  
**Execution Mode**: READ-ONLY — NO SOURCE MODIFICATIONS  

---

## 1. EXECUTIVE SUMMARY

This report specifies the Flow-Mission user interface — a mobile-first, terminal-based command center running inside Termux/Debian PRoot. The interface combines a real interactive terminal, code editor, file browser, mission control, performance telemetry, and Git operations into a single tmux-based workspace.

**Key constraint**: Interface must be optimized for mobile display and touch interaction — not a shrunken desktop interface.

---

## 2. INTERFACE DESIGN PRINCIPLES

| Principle | Requirement |
|-----------|-------------|
| Mobile-first | Designed for phone screens, not shrunken desktop |
| Touch-optimized | Large touch targets, gesture-friendly |
| Keyboard-first | Keyboard shortcuts as primary input (terminal constraint) |
| High information density | Maximize information per screen inch |
| Minimal visual latency | Instant response to input |
| Industrial aesthetic | Obsidian-black, gold, turquoise, magenta color scheme |
| Fail-closed | Interface never bypasses PEU authority boundaries |

---

## 3. VISUAL IDENTITY SYSTEM

### 3.1 Color Palette

| Color | Hex | Usage |
|-------|-----|-------|
| Obsidian | #0A0A0C | Primary background |
| Obsidian Elevated | #111113 | Raised surfaces, cards |
| Obsidian Card | #161618 | Component containers |
| Border | #2A2A2C | Dividers, subtle separation |
| Border Bright | #3A3A3C | Active borders, focus |
| Text | #F5F5F5 | Primary text |
| Text Dim | #A0A0A0 | Secondary text |
| Text Muted | #707070 | Disabled, inactive text |
| Imperial Gold | #C9A34A | Primary accent, command hierarchy |
| Imperial Gold Bright | #E8C56D | Active state, highlights |
| Imperial Gold Dim | #A8873D | Inactive gold elements |
| Neon Magenta | #FF2D9B | Secondary accent, enforcement alerts |
| Neon Magenta Dim | #FF2D9B33 | Dimmed magenta |
| Neon Magenta Glow | #FF2D9B66 | Active glow effects |
| Turquoise | #28C7C0 | Operational indicators, status |
| Turquoise Dim | #28C7C033 | Dimmed turquoise |
| Turquoise Glow | #28C7C066 | Active glow effects |
| Silver | #C4C8CF | Metallic accents, refinement |
| Silver Dim | #C4C8CF33 | Dimmed silver |

### 3.2 Typography

| Font | Weights | Usage |
|------|---------|-------|
| Cinzel | 400, 600, 700, 900 | Display, headings, titles |
| Inter | 300, 400, 500, 600, 700 | UI, body text |
| JetBrains Mono | 400, 500 | Code, terminal, technical data |

**Note**: All fonts available via Google Fonts (SIL OFL). Terminal fonts use system monospace.

### 3.3 Visual Motifs

| Motif | Description | Usage |
|-------|-------------|-------|
| Jaguar geometry | Geometric predator silhouette | Logo, branding elements |
| Obsidian surfaces | Volcanic glass (#0A0A0C) | Primary background |
| Imperial gold borders | Engraved medallion detailing (#C9A34A) | Borders, accents |
| Neon magenta illumination | Cyberpunk predator gaze (#FF2D9B) | Active states, alerts |
| Turquoise circuitry | Industrial technology motifs (#28C7C0) | Operational indicators, status lines |

---

## 4. SCREEN LAYOUTS

### 4.1 Main Workspace (4-Pane tmux Layout)

```
┌─────────────────────────────────────────────────────────────┐
│  FLOW-MISSION  │  Mission: ACTIVE  │  CPU: 12%  │  MEM: 34% │
├────────────────┬──────────────────┬────────────────────────┤
│  NAVIGATION    │  TERMINAL        │  CODE EDITOR           │
│  (File tree)   │  (bash)          │  (neovim)              │
│  ├─ src/       │  $ _             │  #include <...>        │   │
│  │  ├─ peu/     │                 │  int main() {          │   │
│  │  │  └─ burners/│                 │     return 0;        │   │
│  │  └─ rooms/   │                 │  }                     │   │
│  │              │                 │                        │   │
│  │  PEU AUTH    │                 │  [L0-L6 Verification]  │   │
│  │  ● LawGic    │                 │  [● Active]            │   │
│  │  ● ERM       │                 │  [● Active]            │   │
│  │  ● Buzzkill  │                 │  [○ Standby]           │   │
│  └────────────┴──────────────────┴────────────────────────┘
│  STATUS BAR:  Mission: Active  │  Build: Passing  │  Tests: 18/19  │
└─────────────────────────────────────────────────────────────┘
```

**Pane allocation**:
- Navigation (25% width): File tree, PEU authority status, quick access
- Terminal (35% width): Interactive bash shell, build output, command execution
- Code Editor (40% width): neovim with syntax highlighting, LSP

### 4.2 Floating Control Overlay (tmux pop-up)

```
┌─────────────────────────────────────────────────────────────┐
│  FLOATING CONTROLS                                          │
├─────────────────────────────────────────────────────────────┤
│  [●] Start Mission    [●] Stop Mission    [●] Pause         │
│                                                             │
│  [Workspace: Main]  [Workspace: Build]  [Workspace: Test]   │
│                                                             │
│  CPU: 12%  │  MEM: 34%  │  RSS: 245MB  │  Uptime: 2h14m     │
│                                                             │
│  [Quick File: src/peu/daemon/sovereign_daemon.cpp]          │
│  [Quick File: src/peu/src/burners/buzzkill.cpp]             │
│                                                             │
│  [×] Close                                                  │
└─────────────────────────────────────────────────────────────┘
```

**Floating controls**:
- Start/Stop mission execution
- Workspace switching (Main, Build, Test, Review)
- Performance monitor toggle (CPU, MEM, RSS, Uptime)
- Quick file access (recently opened files)
- Close button (returns to full workspace)

### 4.3 Mission Control Panel

```
┌─────────────────────────────────────────────────────────────┐
│  MISSION CONTROL                                            │
├─────────────────────────────────────────────────────────────┤
│  Active Mission: FM-DEMON-001                               │
│  Status: RUNNING                                            │
│  Started: 2026-12-14 10:30:00                               │
│  Elapsed: 2h 14m                                            │
│                                                             │
│  Components:                                                │
│  ├─ LawGic Authority: ACTIVE                                │
│  ├─ ERM Evidence Store: ACTIVE                              │
│  ├─ Buzzkill Enforcement: STANDBY                           │
│  ├─ UnixRelay IPC: ACTIVE                                   │
│  └─ Tecuani Coordinator: STANDBY                            │
│                                                             │
│  Recent Commands:                                           │
│  > ./build/fm-daemon --status                               │
│  OK: All components operational                             │
│  > ./build/fm-daemon --verify                               │
│  OK: 18/19 tests passing                                    │
│                                                             │
│  [Start]  [Stop]  [Pause]  [Restart]  [View Logs]           │
└─────────────────────────────────────────────────────────────┘
```

---

## 5. INTERACTION MODEL

### 5.1 Input Methods

| Input Method | Usage | Priority |
|--------------|-------|----------|
| Keyboard (terminal) | Primary input for commands, navigation, editing | HIGH |
| Touch (mobile screen) | Secondary input for floating controls, menu selection | MEDIUM |
| Touch (code editor) | Text selection, cursor placement, scroll | MEDIUM |
| Gesture (swipe) | Pane switching, workspace switching | LOW (optional) |

### 5.2 Keyboard Shortcuts

| Shortcut | Action |
|----------|--------|
| `Ctrl+A, c` | Create new tmux pane |
| `Ctrl+A, x` | Close current pane |
| `Ctrl+A, 1-4` | Switch to pane 1-4 |
| `Ctrl+A, z` | Zoom current pane |
| `Ctrl+A, f` | Open floating controls |
| `Ctrl+A, w` | Switch workspace |
| `Ctrl+A, n` | New file in editor |
| `Ctrl+A, o` | Open file |
| `Ctrl+A, s` | Save current file |
| `Ctrl+A, g` | Git status |
| `Ctrl+A, p` | Performance monitor |
| `Ctrl+A, q` | Quit FLOW-MISSION |

### 5.3 Touch Gestures

| Gesture | Action |
|---------|--------|
| Tap | Select item, activate button |
| Double-tap | Open file, expand item |
| Swipe left/right | Switch tmux pane |
| Swipe up/down | Scroll content |
| Pinch | Zoom (if supported by terminal) |
| Long-press | Context menu (copy, paste, etc.) |

---

## 6. COMPONENT SPECIFICATIONS

### 6.1 Navigation Panel (ncurses)

| Feature | Implementation |
|---------|---------------|
| File tree | Recursive directory display with indentation |
| File icons | Unicode symbols for file types (.cpp, .h, .py, .md) |
| Git status | Modified (+), Added (+), Deleted (-), Untracked (?) |
| PEU authority | Status indicators for LawGic, ERM, Buzzkill |
| Quick access | Recent files, bookmarked directories |
| Search | / to search files by name |

### 6.2 Terminal Pane

| Feature | Implementation |
|---------|---------------|
| Shell | bash (default) |
| Scrollback | 1000 lines |
| Search | Ctrl+R for reverse search |
| Copy/Paste | tmux copy mode (Ctrl+A, [) |
| Split | Ctrl+A, | for vertical split; Ctrl+A, - for horizontal |
| Resize | Ctrl+A, : then resize-pane |

### 6.3 Code Editor (neovim)

| Feature | Implementation |
|---------|---------------|
| Syntax highlighting | C++, Python, Markdown, JSON, Shell |
| LSP | clangd for C++, pyright for Python (optional) |
| File explorer | Built-in netrw or nvim-tree |
| Git integration | Built-in git signs, diff view |
| Search | / for search, ? for reverse search |
| Replace | :%s/old/new/g |
| Macros | qa...q to record, @a to replay |

### 6.4 Performance Monitor

| Metric | Update Frequency | Display |
|--------|-----------------|---------|
| CPU utilization | Every 1 second | Percentage bar |
| Memory RSS | Every 1 second | MB value + bar |
| Swap usage | Every 5 seconds | MB value |
| Build time | On build completion | Seconds |
| Test duration | On test completion | Seconds |
| Cache hit rate | Every 5 seconds | Percentage |

---

## 7. USER FLOWS

### 7.1 Starting FLOW-MISSION

```
User launches tmux session
    │
    ▼
tmux loads 4-pane layout
    │
    ▼
Pane 1: File navigation (ncurses)
Pane 2: Bash terminal
Pane 3: Code editor (neovim)
Pane 4: Performance monitor
    │
    ▼
User presses Ctrl+A, f to open floating controls
    │
    ▼
User selects mission to run
    │
    ▼
Mission executes in Pane 3
    │
    ▼
Results displayed in Pane 4
```

### 7.2 Editing a Source File

```
User opens neovim in Pane 3
    │
    ▼
User navigates to file with :e or file browser
    │
    ▼
User edits file with modal commands
    │
    ▼
User saves with :w
    │
    ▼
User runs build in Pane 2: cmake --build build
    │
    ▼
Build results appear in Pane 2
    │
    ▼
User runs tests in Pane 2: ctest --output-on-failure
    │
    ▼>
Test results appear in Pane 2
    │
    ▼
User updates performance notes in Pane 4
```

### 7.3 Monitoring Performance

```
User opens floating controls (Ctrl+A, f)
    │
    ▼
User selects Performance Monitor
    │
    ▼
Pane 4 switches to performance view
    │
    ▼
Real-time CPU, MEM, RSS displayed
    │
    ▼
User observes build/test impact on resources
    │
    ▼
User closes floating controls (Ctrl+A, f)
```

---

## 8. ACCESSIBILITY

| Feature | Implementation |
|---------|---------------|
| High contrast | Obsidian background + light text (WCAG AAA contrast) |
| Font scaling | Terminal font size adjustable |
| Keyboard navigation | All functions accessible via keyboard |
| Screen reader | tmux + terminal applications are screen-reader friendly |
| Color blindness | Color not sole indicator; symbols + text used |

---

## 9. SOURCE EVIDENCE INDEX

| Ref | File | Repository | Commit |
|-----|------|------------|--------|
| R-01 | `src/peu/src/daemon/sovereign_daemon.cpp` | AI-FlowStation | `9f0d98f` |
| R-02 | `src/peu/src/relay/unix_relay.cpp` | AI-FlowStation | `9f0d98f` |
| R-03 | `src/peu/src/burners/buzzkill.cpp` | AI-FlowStation | `9f0d98f` |
| R-04 | `src/peu/src/burners/erm.cpp` | AI-FlowStation | `9f0d98f` |
| R-05 | `tmux 3.5a` | System | Installed |
| R-06 | `neovim` | apt | Available |
| R-07 | `libncurses-dev` | apt | Available |

---

**End of Report FM-001-F — Flow-Mission Interface Specification**

**Interface: tmux-based 4-pane layout with floating controls, ncurses file browser, neovim editor, performance monitor. Color palette: Obsidian/Imperial Gold/Turquoise/Neon Magenta. Mobile-first, keyboard-first, touch-capable.**

**Next: FM-001-G — Floating Control Architecture**