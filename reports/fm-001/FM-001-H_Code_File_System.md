# FM-001-H: Code-File System Architecture

**Mission**: FM-DEMON-001 — FLOW-MISSION — Master Engineering Directive  
**Report**: FM-001-H — Code-File System Architecture  
**Classification**: FOUNDER-DIRECTED ENGINEERING MISSION — READ-ONLY RESEARCH  
**Date**: 2026-12-14  
**Authority**: Founder — Sole Final Decision-Maker  
**Execution Mode**: READ-ONLY — NO SOURCE MODIFICATIONS  

---

## 1. EXECUTIVE SUMMARY

This report specifies the code-file system for FLOW-MISSION — a unified project navigation and editing experience running inside Termux/Debian PRoot. The system provides project tree navigation, file preview, syntax highlighting, multi-file editing, search across repositories, fast file switching, Git status indicators, file creation/management, LSP support, lightweight indexing, and persistent editor state.

**Key constraint**: Do not duplicate mature functionality unnecessarily. Use existing editors (neovim) as the foundation rather than building a custom editor from scratch.

---

## 2. DESIGN PRINCIPLES

| Principle | Requirement |
|-----------|-------------|
| Preserve existing tools | Use neovim as the editor foundation, don't rebuild |
| Lightweight indexing | Simple file scanner, not full language server |
| Fast file switching | <100ms to open any file in project |
| Cross-repository search | grep/ripgrep across multiple repos |
| Git integration | Show status indicators in file tree |
| Persistent state | Remember open files, cursor position, scroll |
| Mobile-optimized | Touch-friendly file selection, keyboard-first editing |

---

## 3. COMPONENT ARCHITECTURE

### 3.1 Component Diagram

```
┌─────────────────────────────────────────────────────────────┐
│                    CODE-FILE SYSTEM                         │
│  ┌─────────────────────────────────────────────────────┐   │
│  │  FILE TREE (ncurses)                                │   │
│  │  ├─ AI-FlowStation/                                 │   │
│  │  │  ├─ src/                                        │   │
│  │  │  │  ├─ peu/                                      │   │
│  │  │  │  │  ├─ burners/  ● (modified)                │   │
│  │  │  │  │  ├─ rooms/                                │   │
│  │  │  │  │  └─ relay/                                │   │
│  │  │  └─ tests/                                      │   │
│  │  │     └─ test_room2.cpp  ●                        │   │
│  │  └─ Sovereign_PEU/                                  │   │
│  │     └─ src/                                         │   │
│  │  └─ FC_FLOW-/                                       │   │
│  │     └─ core_engine/                                 │   │
│  │                                                     │   │
│  │  [Search]  [Switch File]  [Git Status]  [New File]  │   │
│  └─────────────────────────────────────────────────────┘   │
│  │                                                          │   │
│  │  FILE PREVIEW (read-only)                                │   │
│  │  ├─── src/peu/src/burners/buzzkill.cpp                  │   │
│  │  │                                                       │   │
│  │  │  #include "buzzkill.hpp"                              │   │
│  │  │  #include <cstdio>                                    │   │
│  │  │  ...                                                  │   │   │
│  │  │                                                       │   │
│  │  └─────────────────────────────────────────────────────┘   │
│  │                                                          │   │
│  └─────────────────────────────────────────────────────────┘   │
│  └─────────────────────────────────────────────────────────────┘   │
│  EDITOR PANE (neovim) - active file in edit mode              │   │
└─────────────────────────────────────────────────────────────┘
```

### 3.2 Component Breakdown

| Component | Technology | Location | Responsibility |
|-----------|-----------|----------|----------------|
| File Tree | ncurses | Left pane (25% width) | Directory navigation, file selection, Git status |
| File Preview | ncurses read-only | Right pane top (40% height) | Read-only file preview, syntax highlighting |
| Editor | neovim | Right pane bottom (60% height) | Full editing, LSP, macros |
| File Index | Custom C++ indexer | Background process | Fast file switching, search |
| Git Integration | libgit2 or shell git | Background process | Status indicators, diff |
| Search Engine | ripgrep or grep | Background process | Cross-repository search |

---

## 4. FILE TREE SPECIFICATION

### 4.1 Tree Structure

```
AI-FlowStation/                          [root]
├─ src/                                  [directory, 45 files]
│  ├─ peu/                               [directory, 120 files]
│  │  ├─ burners/                        [directory, 25 files ●]
│  │  │  ├─ buzzkill.cpp    ● ●        [modified, unsaved]
│  │  │  ├─ erm.cpp                  ● [modified]
│  │  │  └─ predator_gate.cpp          [unmodified]
│  │  ├─ core/                           [directory, 30 files]
│  │  │  └─ eight_cv.cpp               [unmodified]
│  │  └─ daemon/                        [directory, 15 files]
│  │     └─ sovereign_daemon.cpp       ● [modified]
│  └─ flowstation/                     [directory, 5 files]
│     └─ peu_bridge/                   [directory, 5 files]
├─ Sovereign_PEU/                      [directory, 200 files]
│  └─ src/                             [directory, 180 files]
│     └─ burners/                      [directory, 20 files]
│        └─ buzzkill.cpp               ● [modified, differs from AI-FlowStation]
└─ FC_FLOW-/                           [directory, 80 files]
   └─ core_engine/                     [directory, 60 files]
      └─ src/                           [directory, 40 files]
         └─ enforcement/               [directory, 8 files]
            └─ censor.cpp              [modified, local changes]
```

**Symbols**:
- `●` = file has unsaved changes (Git modified)
- `●` after directory = directory contains modified files
- No symbol = unmodified file

### 4.2 File Tree Operations

| Action | Key | Description |
|--------|-----|-------------|
| Arrow keys | Navigate tree | Move between files/directories |
| Enter | Open file | Open in preview pane, then editor |
| Space | Toggle expand/collapse | Expand/collapse directory |
| `s` | Sort by | Name, date, size, type |
| `f` | Filter | Filter files by name pattern |
| `g` | Git status | Toggle Git status display |
| `n` | New file | Create new file in current directory |
| `d` | Delete file | Delete selected file (with confirmation) |
| `r` | Rename file | Rename selected file |

### 4.3 Git Status Indicators

| Symbol | Meaning | Color |
|--------|---------|-------|
| ` ` (space) | Unmodified | Default |
| `M` | Modified | Imperial Gold (#C9A34A) |
| `A` | Added | Turquoise (#28C7C0) |
| `D` | Deleted | Neon Magenta (#FF2D9B) |
| `?` | Untracked | Silver (#C4C8CF) |
| `!` | Conflict | Red (#FF0000) |

---

## 5. FILE PREVIEW SPECIFICATION

### 5.1 Preview Modes

| Mode | Description | File Types |
|------|-------------|------------|
| Syntax highlighted | Syntax-colored source code | .cpp, .hpp, .h, .c, .py, .js, .ts, .md, .json |
| Plain text | Unformatted text | .txt, .log, .csv, .json (fallback) |
| Hex view | Hexadecimal display | Binary files, unknown types |
| Image info | File metadata only | .png, .jpg, .svg (no rendering) |
| Directory listing | File listing | Directories |

### 5.2 Preview Features

| Feature | Implementation |
|---------|---------------|
| Line numbers | Display line numbers on left |
| Syntax highlighting | Tree-sitter or simple regex highlighting |
| Line wrapping | Wrap long lines |
| Search within preview | `/` to search within current file |
| Copy to editor | Press Enter to open in neovim |
| Read-only | No editing in preview pane |

### 5.3 Performance

| Metric | Target | Implementation |
|--------|--------|----------------|
| File open time | <100ms | Read-only, no parsing overhead |
| Syntax highlight | <50ms | Simple regex, not full parser |
| Large file (>1MB) | Stream read | Don't load entire file into memory |
| Binary detection | <10ms | Check first 256 bytes for null bytes |

---

## 6. EDITOR SPECIFICATION (NEOVIM)

### 6.1 Editor Configuration

| Setting | Value | Justification |
|---------|-------|---------------|
| Editor | neovim | Available via apt, modal editing, LSP support |
| Syntax highlighting | tree-sitter | Fast, accurate highlighting |
| LSP client | built-in | clangd for C++, pyright for Python |
| File encoding | UTF-8 | Universal encoding |
| Line endings | LF | Unix standard |
| Tab width | 4 spaces | C++ standard |
| Auto-indent | Enabled | Consistent formatting |
| Line numbers | Enabled | Easy navigation |
| Relative line numbers | Enabled | Easy relative movement |
| Syntax highlighting | Enabled | Visual code structure |
| Auto-save | Disabled | Manual control (`:w`) |
| Swap files | Enabled | Crash recovery |
| Undo levels | 1000 | Reasonable undo history |

### 6.2 Key Mappings

| Key | Action | Context |
|-----|--------|---------|
| `Ctrl+A, e` | Open file in editor | From file tree |
| `Ctrl+A, n` | New file | Create new file |
| `Ctrl+A, s` | Save file | Write current buffer |
| `Ctrl+A, q` | Quit editor | Return to file tree |
| `Ctrl+A, g` | Git diff | Show diff for current file |
| `Ctrl+A, r` | Reload file | Reload from disk |
| `Esc` | Normal mode | Exit insert mode |
| `i` | Insert mode | Start inserting text |
| `dd` | Delete line | Remove current line |
| `yy` | Yank line | Copy current line |
| `p` | Paste | Paste yanked text |
| `/` | Search | Search within file |
| `:%s/` | Replace | Replace all occurrences |

### 6.3 Language Support

| Language | Syntax Highlighting | LSP | Auto-complete |
|----------|-------------------|-----|---------------|
| C++ | tree-sitter | clangd | Yes |
| C | tree-sitter | clangd | Yes |
| Python | tree-sitter | pyright | Yes |
| Markdown | tree-sitter | nil | No |
| JSON | tree-sitter | nil | No |
| Shell | tree-sitter | nil | No |
| CMake | tree-sitter | nil | No |

---

## 7. FILE INDEXING SPECIFICATION

### 7.1 Index Structure

| Field | Type | Description |
|-------|------|-------------|
| path | TEXT | Absolute file path |
| name | TEXT | File name (basename) |
| extension | TEXT | File extension (.cpp, .py, etc.) |
| size | INTEGER | File size in bytes |
| mtime | INTEGER | Last modification time (epoch) |
| git_status | TEXT | Git status (M, A, D, ?, !) |
| language | TEXT | Detected language |
| line_count | INTEGER | Number of lines |

### 7.2 Index Operations

| Operation | Trigger | Frequency |
|-----------|---------|-----------|
| Initial index | Startup | Once per session |
| Incremental update | File change | On file save/create/delete |
| Full reindex | Manual | User-triggered |
| Search index update | Search query | On each search |

### 7.3 Search Capabilities

| Search Type | Implementation | Performance |
|-------------|---------------|-------------|
| File name search | SQLite LIKE | <50ms for 10K files |
| Content search | ripgrep/grep | <500ms for 10K files |
| Git status filter | SQLite WHERE | <10ms |
| Language filter | SQLite WHERE | <10ms |

---

## 8. GIT INTEGRATION

### 8.1 Git Operations

| Operation | Implementation | Frequency |
|-----------|---------------|-----------|
| Status check | `git status --porcelain` | Every 30 seconds |
| Diff | `git diff -- <file>` | On demand |
| Log | `git log --oneline -10` | On demand |
| Blame | `git blame <file>` | On demand |
| Status indicators | Parse `git status --porcelain` | Every 30 seconds |

### 8.2 Git Status Display

| Indicator | Symbol | Color | Meaning |
|-----------|--------|-------|---------|
| Clean | (none) | Default | File matches HEAD |
| Modified | M | Imperial Gold | File has unstaged changes |
| Added | A | Turquoise | File staged for addition |
| Deleted | D | Neon Magenta | File staged for deletion |
| Untracked | ? | Silver | File not in Git |
| Conflict | ! | Red | Merge conflict |

---

## 9. PERSISTENT STATE

### 9.1 State File Format (JSON)

```json
{
  "version": 1,
  "last_opened": "2026-12-14T10:30:00Z",
  "open_files": [
    {
      "path": "src/peu/src/burners/buzzkill.cpp",
      "cursor": {"line": 84, "column": 12},
      "scroll": 80,
      "selection": {"start": [84, 12], "end": [84, 45]}
    },
    {
      "path": "src/peu/src/daemon/sovereign_daemon.cpp",
      "cursor": {"line": 240, "column": 5},
      "scroll": 120,
      "selection": null
    }
  ],
  "bookmarks": [
    "src/peu/src/daemon/sovereign_daemon.cpp",
    "src/peu/src/burners/buzzkill.cpp"
  ],
  "recent_files": [
    "src/peu/src/burners/buzzkill.cpp",
    "src/peu/src/daemon/sovereign_daemon.cpp",
    "src/peu/src/integration/green_light_trigger.cpp"
  ],
  "workspace": "Main",
  "window_layout": {
    "pane_widths": [25, 35, 40],
    "pane_heights": [100, 40, 60]
  }
}
```

### 9.2 State Persistence

| Event | Action | Timing |
|-------|--------|--------|
| File opened | Add to recent files | Immediate |
| File saved | Update cursor position | On save (`:w`) |
| Editor closed | Save state to disk | On neovim exit |
| Session start | Load state from disk | On neovim start |
| Workspace switch | Save/restore layout | On workspace change |

---

## 10. SOURCE EVIDENCE INDEX

| Ref | File | Repository | Commit |
|-----|------|------------|--------|
| R-01 | `src/peu/src/CMakeLists.txt` | AI-FlowStation | `9f0d98f` |
| R-02 | `src/peu/src/burners/buzzkill.cpp` | AI-FlowStation | `9f0d98f` |
| R-03 | `src/peu/src/daemon/sovereign_daemon.cpp` | AI-FlowStation | `9f0d98f` |
| R-04 | `neovim` documentation | apt | Available |
| R-05 | `libncurses-dev` documentation | apt | Available |
| R-06 | `sqlite3` documentation | libsqlite3-dev | Available |

---

## 11. GAPS FOR FM-001-I

| Gap | Severity | Impact |
|-----|----------|--------|
| No ncurses file tree implementation | HIGH | Cannot verify navigation performance |
| No SQLite file index implementation | MEDIUM | Cannot verify search performance |
| No neovim integration testing | MEDIUM | Cannot verify LSP performance on ARM64 |
| No Git integration testing | MEDIUM | Cannot verify status indicator accuracy |

---

**End of Report FM-001-H — Code-File System Architecture**

**File system: ncurses file tree + file preview + neovim editor + SQLite index + Git integration. Target: <100ms file open, <500ms search, persistent state.**

**Next: FM-001-I — Multiplexer Architecture**