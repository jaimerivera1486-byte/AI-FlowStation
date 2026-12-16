# FM-001-G: Floating Control Architecture

**Mission**: FM-DEMON-001 — FLOW-MISSION — Master Engineering Directive  
**Report**: FM-001-G — Floating Control Architecture  
**Classification**: FOUNDER-DIRECTED ENGINEERING MISSION — READ-ONLY RESEARCH  
**Date**: 2026-12-14  
**Authority**: Founder — Sole Final Decision-Maker  
**Execution Mode**: READ-ONLY — NO SOURCE MODIFICATIONS  

---

## 1. EXECUTIVE SUMMARY

This report specifies the floating control system for FLOW-MISSION — a tmux-based popup overlay that provides mission control, performance monitoring, and quick access without obstructing the active terminal or editor.

**Key constraint**: Floating controls must never obstruct the active editor or terminal unnecessarily. They appear on demand and dismiss when done.

---

## 2. DESIGN PRINCIPLES

| Principle | Requirement |
|-----------|-------------|
| Non-obstructive | Controls appear on demand, dismiss when done |
| Keyboard-first | All functions accessible via keyboard shortcuts |
| Touch-friendly | Large touch targets for mobile interaction |
| Minimal footprint | ~5-10% of screen when open |
| Persistent state | Remembers last position and open state |
| Fail-closed | Never bypasses PEU authority boundaries |

---

## 3. FLOATING CONTROL ARCHITECTURE

### 3.1 Component Diagram

```
┌─────────────────────────────────────────────────────────────┐
│                     TMUX SESSION                            │
│  ┌─────────────────────────────────────────────────────┐   │
│  │  PANE 1: NAVIGATION     │  PANE 2: TERMINAL         │   │
│  │  PANE 3: EDITOR         │  PANE 4: MONITOR          │   │
│  │                                                       │   │
│  │  ┌─────────────────────────────────────────────┐   │   │
│  │  │  FLOATING CONTROL POPUP                     │   │   │
│  │  │  ┌─────────────────────────────────────┐   │   │   │
│  │  │  │  [●] Start Mission                  │   │   │   │
│  │  │  │  [●] Stop Mission                   │   │   │   │
│  │  │  │  [●] Pause Mission                  │   │   │   │   │
│  │  │  │                                     │   │   │   │
│  │  │  │  [Workspace: Main] [Build] [Test]   │   │   │   │
│  │  │  │                                     │   │   │   │
│  │  │  │  CPU: 12%  MEM: 34%  RSS: 245MB     │   │   │   │
│  │  │  │                                     │   │   │   │
│  │  │  │  [Quick: sovereign_daemon.cpp]      │   │   │   │
│  │  │  │  [Quick: buzzkill.cpp]              │   │   │   │
│  │  │  │                                     │   │   │   │
│  │  │  │  [×] Close                          │   │   │   │
│  │  │  └─────────────────────────────────────┘   │   │   │
│  │  └─────────────────────────────────────────────┘   │   │
│  └─────────────────────────────────────────────────────┘   │
└─────────────────────────────────────────────────────────────┘
```

### 3.2 Component Breakdown

| Component | Technology | Location | Trigger |
|-----------|-----------|----------|---------|
| Popup container | tmux pop-up window | Center of tmux session | Ctrl+A, f |
| Button grid | ncurses menu | Inside popup | Touch or keyboard |
| Status display | ncurses status line | Inside popup | Auto-updating |
| Quick file list | ncurses list | Inside popup | Keyboard navigation |
| Close button | ncurses button | Bottom-right of popup | Touch or keyboard |

---

## 4. CONTROL SPECIFICATIONS

### 4.1 Mission Control Buttons

| Button | Label | Action | State Indicator |
|--------|-------|--------|-----------------|
| Start Mission | ▶ Start | Launch FLOW-MISSION daemon | Green when stopped, red when running |
| Stop Mission | ■ Stop | Stop FLOW-MISSION daemon | Red when running, gray when stopped |
| Pause Mission | ⏸ Pause | Pause mission execution | Yellow when paused, gray when running |

### 4.2 Workspace Switcher

| Button | Label | Action |
|--------|-------|--------|
| Workspace: Main | Main | Switch to main workspace |
| Workspace: Build | Build | Switch to build workspace |
| Workspace: Test | Test | Switch to test workspace |
| Workspace: Review | Review | Switch to review workspace |

### 4.3 Performance Monitor

| Metric | Label | Update Frequency |
|--------|-------|-----------------|
| CPU | CPU: XX% | Every 1 second |
| Memory | MEM: XX% | Every 1 second |
| RSS | RSS: XXXMB | Every 1 second |
| Uptime | Uptime: Xh Xm | Every 10 seconds |

### 4.4 Quick File Access

| Item | Format | Action |
|------|--------|--------|
| Recent file 1 | [Quick: filename.cpp] | Open in neovim pane |
| Recent file 2 | [Quick: filename.h] | Open in neovim pane |
| Recent file 3 | [Quick: filename.py] | Open in neovim pane |
| Recent file N | [Quick: filename] | Open in neovim pane |

---

## 5. USER INTERACTION

### 5.1 Opening Floating Controls

| Method | Action |
|--------|--------|
| Keyboard | Ctrl+A, f |
| Touch | Tap floating control button (if visible) |
| Command line | `:fm-float` in neovim command mode |

### 5.2 Closing Floating Controls

| Method | Action |
|--------|--------|
| Keyboard | Escape, or Ctrl+A, f again |
| Touch | Tap [×] Close button |
| Touch | Tap outside popup (dismiss) |

### 5.3 Button Activation

| Method | Action |
|--------|--------|
| Keyboard | Arrow keys to navigate, Enter to activate |
| Touch | Tap button |
| Hotkey | Direct hotkey (e.g., 's' for Start, 'p' for Pause) |

---

## 6. STATE MANAGEMENT

### 6.1 Popup State

| State | Description | Persistence |
|-------|-------------|-------------|
| Closed | Popup not visible | Not stored |
| Open | Popup visible, last position remembered | Stored in tmux session |
| Minimized | Popup collapsed to header | Stored in tmux session |

### 6.2 Mission State

| State | Description | Persistence |
|-------|-------------|-------------|
| Stopped | No mission running | Not stored |
| Running | Mission executing | Stored in state file |
| Paused | Mission paused | Stored in state file |
| Error | Mission encountered error | Stored with error message |

### 6.3 Workspace State

| State | Description | Persistence |
|-------|-------------|-------------|
| Main | Default workspace | Stored in tmux session |
| Build | Build-focused workspace | Stored in tmux session |
| Test | Test-focused workspace | Stored in tmux session |
| Review | Code review workspace | Stored in tmux session |

---

## 7. INTEGRATION WITH PEU AUTHORITY

### 7.1 Authority Boundaries

| Action | Authority Required | Enforcement Point |
|--------|-------------------|-------------------|
| Start Mission | Operator authorization | FLOW-MISSION daemon checks LawGic |
| Stop Mission | Operator authorization | FLOW-MISSION daemon checks LawGic |
| Pause Mission | Operator authorization | FLOW-MISSION daemon checks LawGic |
| Switch Workspace | No authority | Local UI only |
| View Performance | No authority | Local UI only |
| Open File | File read permission | Filesystem permissions |

### 7.2 Fail-Closed Behavior

| Scenario | Behavior |
|----------|----------|
| PEU unavailable | Floating controls show "PEU OFFLINE" in red |
| Warrant expired | Start Mission button disabled, reason shown |
| Green Light missing | Enforcement-related actions disabled |
| Operator not authorized | All enforcement buttons disabled |
| Communication failure | Fallback to local-only mode, warning shown |

---

## 8. IMPLEMENTATION DETAILS

### 8.1 tmux Popup Configuration

| Parameter | Value | Justification |
|-----------|-------|---------------|
| Popup width | 60 columns | Fits most phone screens in portrait |
| Popup height | 20 rows | Enough for all controls |
| Popup position | center | Centered on screen |
| Popup border | single | Clear visual separation |
| Popup style | fg=#C9A34A,bg=#0A0A0C | Imperial Gold on Obsidian |

### 8.2 ncurses Menu Configuration

| Parameter | Value | Justification |
|-----------|-------|---------------|
| Button height | 1 row | Compact |
| Button width | 20 columns | Fits button text |
| Button spacing | 1 column | Clear separation |
| Button colors | fg=#F5F5F5, bg=#C9A34A (active) | High contrast |
| Button colors | fg=#707070, bg=#161618 (inactive) | Dimmed for inactive |

### 8.3 Status Update Frequency

| Metric | Update Method | Frequency |
|--------|---------------|-----------|
| CPU usage | tmux refresh-client | Every 1 second |
| Memory usage | tmux refresh-client | Every 1 second |
| RSS usage | tmux refresh-client | Every 1 second |
| Uptime | tmux refresh-client | Every 10 seconds |
| Mission status | File watcher | On change |

---

## 9. SOURCE EVIDENCE INDEX

| Ref | File | Repository | Commit |
|-----|------|------------|--------|
| R-01 | `tmux 3.5a` documentation | System | Installed |
| R-02 | `libncurses-dev` documentation | apt | Available |
| R-03 | `src/peu/src/daemon/sovereign_daemon.cpp` | AI-FlowStation | `9f0d98f` |
| R-04 | `src/peu/src/relay/unix_relay.cpp` | AI-FlowStation | `9f0d98f` |
| R-05 | `FM-001-F_Interface_Specification.md` | AI-FlowStation reports/fm-001 | Current |

---

## 10. GAPS FOR FM-001-H

| Gap | Severity | Impact |
|-----|----------|--------|
| No tmux popup implementation yet | HIGH | Cannot verify touch/keyboard interaction |
| No ncurses menu implementation | MEDIUM | Cannot verify button layout |
| No performance data on popup rendering | LOW | Unknown impact on terminal responsiveness |

---

**End of Report FM-001-G — Floating Control Architecture**

**Floating control: tmux popup window with mission control buttons, workspace switcher, performance monitor, quick file access. Keyboard-first with touch support. Fail-closed PEU integration.**

**Next: FM-001-H — Code-File System Architecture**