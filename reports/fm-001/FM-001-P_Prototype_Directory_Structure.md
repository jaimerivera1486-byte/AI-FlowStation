# FM-001-P: Prototype Directory Structure and Initial Technical Specification

**Mission**: FM-DEMON-001 — FLOW-MISSION — Master Engineering Directive  
**Report**: FM-001-P — Prototype Directory Structure and Initial Technical Specification  
**Classification**: FOUNDER-DIRECTED ENGINEERING MISSION — READ-ONLY RESEARCH  
**Date**: 2026-12-14  
**Authority**: Founder — Sole Final Decision-Maker  
**Execution Mode**: READ-ONLY — NO SOURCE MODIFICATIONS  

---

## 1. EXECUTIVE SUMMARY

This report specifies the prototype directory structure and initial technical specification for FLOW-MISSION. It defines the file layout, module boundaries, build configuration, and initial code organization for the prototype implementation. All paths and structures are designed for the Android + Termux + Debian PRoot environment (Motorola Moto G Stylus 5G, 8GB RAM, aarch64).

**No implementation has been performed.** This is a specification document only.

---

## 2. DIRECTORY STRUCTURE

### 2.1 Top-Level Layout

```
flow-mission/                          # Project root (~$HOME/flow-mission)
├── CMakeLists.txt                     # Root build configuration
├── README.md                          # Project documentation
├── LICENSE                            # License file
├── start-flow-mission                 # Launch script (shell)
├── stop-flow-mission                  # Shutdown script (shell)
├── build/                             # CMake build output (gitignored)
├── src/                               # Source code
│   ├── CMakeLists.txt                 # Subdirectory build config
│   ├── main.cpp                       # FLOW-MISSION daemon entry point
│   ├── authority/                     # Sovereign PEU authority integration
│   │   ├── CMakeLists.txt
│   │   ├── authority_gate.cpp         # Authority enforcement gate
│   │   ├── authority_gate.hpp
│   │   ├── nonce_manager.cpp          # Nonce handling and replay protection
│   │   ├── nonce_manager.hpp
│   │   ├── audit_logger.cpp           # Audit integrity logging
│   │   ├── audit_logger.hpp
│   │   └── recovery.cpp               # Recovery state machine
│   │       └── recovery.hpp
│   ├── relay/                         # UnixRelay IPC integration
│   │   ├── CMakeLists.txt
│   │   ├── ipc_client.cpp             # UnixRelay client wrapper
│   │   └── ipc_client.hpp
│   ├── monitor/                       # Performance monitoring
│   │   ├── CMakeLists.txt
│   │   ├── collector.cpp              # Metrics collector (CPU, memory, I/O)
│   │   ├── collector.hpp
│   │   ├── database.cpp               # SQLite storage
│   │   └── database.hpp
│   ├── ai/                            # AI integration layer
│   │   ├── CMakeLists.txt
│   │   ├── client.cpp                 # OpenCode API client
│   │   ├── client.hpp
│   │   ├── context.cpp                # Context manager (repository-aware)
│   │   ├── context.hpp
│   │   ├── cache.cpp                  # Result cache store
│   │   ├── cache.hpp
│   │   ├── router.cpp                 # Model router
│   │   ├── router.hpp
│   │   └── retrieval.cpp              # Repository-aware retrieval
│   │       └── retrieval.hpp
│   ├── ui/                            # Terminal UI components
│   │   ├── CMakeLists.txt
│   │   ├── layout.cpp                 # tmux layout management
│   │   ├── layout.hpp
│   │   ├── popup.cpp                  # Floating control popup
│   │   └── popup.hpp
│   ├── file/                          # Code-file system
│   │   ├── CMakeLists.txt
│   │   ├── indexer.cpp                # File indexer (SQLite)
│   │   ├── indexer.hpp
│   │   ├── search.cpp                 # ripgrep-based search
│   │   └── search.hpp
│   └── utils/                         # Utility libraries
│       ├── CMakeLists.txt
│       ├── strings.cpp                # String utilities
│       ├── strings.hpp
│       ├── filesystem.cpp             # Filesystem utilities
│       └── filesystem.hpp
├── include/                           # Public headers (installed)
│   ├── flowmission/
│   │   ├── authority_gate.hpp
│   │   ├── ipc_client.hpp
│   │   ├── collector.hpp
│   │   ├── client.hpp
│   │   ├── context.hpp
│   │   ├── cache.hpp
│   │   ├── router.hpp
│   │   ├── retrieval.hpp
│   │   ├── layout.hpp
│   │   ├── popup.hpp
│   │   ├── indexer.hpp
│   │   ├── search.hpp
│   │   └── strings.hpp
├── tests/                             # Test executables
│   ├── CMakeLists.txt
│   ├── test_authority_gate.cpp
│   ├── test_ipc_client.cpp
│   ├── test_collector.cpp
│   ├── test_client.cpp
│   ├── test_context.cpp
│   ├── test_cache.cpp
│   ├── test_router.cpp
│   ├── test_retrieval.cpp
│   ├── test_layout.cpp
│   ├── test_popup.cpp
│   ├── test_indexer.cpp
│   └── test_search.cpp
├── benchmarks/                        # Benchmark executables
│   ├── CMakeLists.txt
│   ├── bench_cold_start.cpp
│   ├── bench_warm_start.cpp
│   ├── bench_file_open.cpp
│   ├── bench_file_save.cpp
│   ├── bench_file_search.cpp
│   ├── bench_build.cpp
│   ├── bench_test.cpp
│   ├── bench_concurrent.cpp
│   ├── bench_memory_pressure.cpp
│   ├── bench_cache.cpp
│   └── bench_recovery.cpp
├── config/                            # Configuration files
│   ├── flow-mission.conf              # Main configuration
│   ├── tmux.conf                      # tmux session configuration
│   ├── neovim/
│   │   └── init.lua                   # neovim configuration
│   └── keymap.json                    # Keyboard shortcut mappings
├── schema.sql                         # SQLite database schema
├── schema_migrations/                 # Database migration scripts
│   ├── 001_initial.sql
│   └── 002_add_regressions.sql
├── scripts/                           # Utility scripts
│   ├── build.sh                       # Build script
│   ├── install.sh                     # Installation script
│   ├── start-flow-mission             # Launch script
│   ├── stop-flow-mission              # Shutdown script
│   ├── restore-state.sh               # State restoration script
│   └── cleanup.sh                     # Cleanup old logs/backups
├── backups/                           # Backup directory (gitignored)
│   ├── perf.db                        # SQLite database backups
│   └── config/                        # Configuration backups
├── logs/                              # Log directory (gitignored)
│   ├── perf.log                       # Append-only performance log
│   └── flow-mission.log               # Daemon log
├── state/                             # State directory (gitignored)
│   ├── state.json                     # Persistent state
│   └── tmux/                          # tmux session state
│       └── flow-mission.session
└── docs/                              # Documentation
    ├── ARCHITECTURE.md                # Architecture overview
    ├── API.md                         # API documentation
    ├── USER_GUIDE.md                  # User guide
    ├── TROUBLESHOOTING.md             # Troubleshooting guide
    └── CHANGELOG.md                   # Changelog
```

---

## 3. BUILD SYSTEM SPECIFICATION

### 3.1 Root CMakeLists.txt

```cmake
cmake_minimum_required(VERSION 3.16)
project(FLOW-MISSION VERSION 1.0 LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_POSITION_INDEPENDENT_CODE ON)

if(NOT CMAKE_BUILD_TYPE)
  set(CMAKE_BUILD_TYPE Release CACHE STRING "Build type" FORCE)
endif()

# Dependencies
find_package(OpenSSL REQUIRED)
find_package(Threads REQUIRED)
find_package(GTest REQUIRED)
find_package(SQLite3 REQUIRED)

# Enable testing
enable_testing()

# Global include path
include_directories(${CMAKE_SOURCE_DIR}/include)

# Perf macro
macro(enable_perf target)
  target_compile_options(${target} PRIVATE -O2)
endmacro()

# Subdirectories
add_subdirectory(src)
add_subdirectory(tests)
add_subdirectory(benchmarks)

# Daemon executable
add_executable(fm-daemon src/main.cpp)
target_link_libraries(fm-daemon PRIVATE 
    flow-mission-authority
    flow-mission-monitor
    flow-mission-ai
    flow-mission-ui
    flow-mission-file
    flow-mission-utils
    OpenSSL::Crypto
    Threads::Threads
    sqlite3
)

enable_perf(fm-daemon)

# Custom targets
add_custom_target(fm-build DEPENDS fm-daemon)
add_custom_target(fm-tests DEPENDS 
    test_authority_gate
    test_ipc_client
    test_collector
    test_client
    test_context
    test_cache
    test_router
    test_retrieval
    test_layout
    test_popup
    test_indexer
    test_search
)
add_custom_target(fm-benchmarks DEPENDS
    bench_cold_start
    bench_warm_start
    bench_file_open
    bench_file_save
    bench_file_search
    bench_build
    bench_test
    bench_concurrent
    bench_memory_pressure
    bench_cache
    bench_recovery
)
```

### 3.2 Library Targets

Each subdirectory contains its own CMakeLists.txt defining a static library:

| Library | Source Directory | Purpose |
|---------|-----------------|---------|
| flow-mission-authority | src/authority/ | Authority gate, nonce management, audit logging, recovery |
| flow-mission-monitor | src/monitor/ | Performance metrics collection |
| flow-mission-ai | src/ai/ | AI integration (OpenCode client, context, cache, router, retrieval) |
| flow-mission-ui | src/ui/ | tmux layout management, floating control popup |
| flow-mission-file | src/file/ | File indexing, search |
| flow-mission-utils | src/utils/ | String utilities, filesystem utilities |

---

## 4. INITIAL TECHNICAL SPECIFICATION

### 4.1 Main Daemon (src/main.cpp)

The daemon is the central process of FLOW-MISSION. It:

1. **Initializes** all subsystems (authority, monitoring, AI, UI, file, utils)
2. **Spawns** tmux session with 4-pane layout
3. **Runs** main event loop processing IPC messages
4. **Handles** signals (SIGINT, SIGTERM) for graceful shutdown
5. **Persists** state on shutdown

```cpp
// Key components:
int main(int argc, char** argv) {
    // 1. Initialize hardening (UndisputedCoin::harden())
    // 2. Load configuration from config/flow-mission.conf
    // 3. Initialize all subsystems
    // 4. Create tmux session with 4-pane layout
    // 5. Start main event loop
    // 6. Handle signals for graceful shutdown
    // 7. Persist state on exit
}
```

### 4.2 Authority Gate (src/authority/)

The authority gate enforces Sovereign PEU authority boundaries:

```cpp
// authority_gate.hpp
class AuthorityGate {
public:
    bool can_execute_enforcement(const std::string& target, int64_t now_ms);
    bool can_issue_warrant(const std::string& target, int64_t now_ms);
    bool can_issue_green_light(const std::string& target, int64_t now_ms);
    bool can_read_file(const std::string& path);
    bool can_ai_suggest(const std::string& suggestion, double confidence);
    bool is_fail_closed() const;
private:
    ERM* erm_;
    TokenEngine* token_engine_;
    PredatorGate* predator_gate_;
};
```

### 4.3 Monitoring Collector (src/monitor/)

The monitoring collector samples system metrics:

```cpp
// collector.hpp
class MetricsCollector {
public:
    Snapshot collect_snapshot();
    void start_collection(int interval_ms);
    void stop_collection();
    std::vector<Snapshot> get_snapshots() const;
private:
    std::atomic<bool> running_{false};
    std::thread collector_thread_;
    std::mutex snapshot_mutex_;
    std::vector<Snapshot> snapshots_;
};
```

### 4.4 AI Integration Client (src/ai/)

The AI integration layer communicates with OpenCode API:

```cpp
// client.hpp
class AIClient {
public:
    AuthJudgeRuling request_ruling(const std::string& session_id,
                                   const std::string& user_id,
                                   const AuthUndisputedToken& undisputed,
                                   const AuthFlexToken& flex);
    std::string request_completion(const std::string& prompt,
                                   const std::string& context);
    bool is_available() const;
private:
    std::string api_endpoint_;
    std::string api_key_;
    bool available_{false};
};
```

### 4.5 File Indexer (src/file/)

The file indexer builds a SQLite index for fast file switching:

```cpp
// indexer.hpp
class FileIndexer {
public:
    void index_directory(const std::string& path);
    std::vector<FileItem> search_by_name(const std::string& pattern);
    std::vector<FileItem> search_by_content(const std::string& pattern);
    FileItem get_file_info(const std::string& path);
private:
    sqlite3* db_;
    void index_file(const std::string& path);
};
```

---

## 5. CONFIGURATION SPECIFICATION

### 5.1 flow-mission.conf

```ini
# FLOW-MISSION Configuration
[daemon]
rss_limit_mb = 500
max_open_files = 50
log_level = info

[monitoring]
cpu_sample_interval_ms = 1000
memory_sample_interval_ms = 1000
io_sample_interval_ms = 5000
thermal_sample_interval_ms = 30000

[ai]
provider = opencode
api_endpoint = http://localhost:8080
api_key = ${AICODE_API_KEY}
max_context_tokens = 4096
cache_ttl_seconds = 86400

[tmux]
session_name = flow-mission
pane_layout = 4-pane
prefix_key = C-a
```

### 5.2 neovim Configuration (init.lua)

```lua
-- Basic settings
vim.opt.number = true
vim.opt.relativenumber = true
vim.opt.expandtab = true
vim.opt.shiftwidth = 4
vim.opt.tabstop = 4
vim.opt.termguicolors = true

-- Key mappings
vim.api.nvim_set_keymap('n', '<C-a>e', ':e<Space>', { noremap = true })
vim.api.nvim_set_keymap('n', '<C-a>s', ':w<CR>', { noremap = true })
vim.api.nvim_set_keymap('n', '<C-a>q', ':q<CR>', { noremap = true })
vim.api.nvim_set_keymap('n', '<C-a>g', ':Git<CR>', { noremap = true })

-- LSP configuration (optional, if clangd available)
local lspconfig = require('lspconfig')
lspconfig.clangd.setup({})
```

---

## 6. STATE PERSISTENCE

### 6.1 State File (state/state.json)

```json
{
  "version": 1,
  "last_session": "2026-12-14T10:30:00Z",
  "open_files": [
    "src/peu/src/burners/buzzkill.cpp",
    "src/peu/src/daemon/sovereign_daemon.cpp"
  ],
  "cursor_positions": {
    "src/peu/src/burners/buzzkill.cpp": {"line": 84, "column": 12},
    "src/peu/src/daemon/sovereign_daemon.cpp": {"line": 240, "column": 5}
  },
  "scroll_positions": {
    "src/peu/src/burners/buzzkill.cpp": 80,
    "src/peu/src/daemon/sovereign_daemon.cpp": 120
  },
  "window_layout": {
    "pane_widths": [25, 35, 40],
    "pane_heights": [100, 40, 60]
  },
  "workspace": "main",
  "mission_state": "idle",
  "last_command": "cmake --build build -j$(nproc)"
}
```

### 6.2 State Persistence Triggers

| Event | Action | Timing |
|-------|--------|--------|
| File opened | Add to recent files | Immediate |
| File saved | Update cursor position | On save (`:w`) |
| Editor closed | Save state to disk | On neovim exit |
| Session start | Load state from disk | On neovim start |
| Workspace switch | Save/restore layout | On workspace change |
| Daemon shutdown | Save daemon state | On daemon exit |
| System suspend | Save all state | On suspend signal |

---

## 7. BUILD AND INSTALLATION

### 7.1 Build Commands

```bash
# Configure
cmake -S . -B build -DCMAKE_BUILD_TYPE=Release

# Build
cmake --build build -j$(nproc)

# Run tests
cd build && ctest --output-on-failure

# Run benchmarks
./build/benchmarks/bench_cold_start
./build/benchmarks/bench_warm_start
./build/benchmarks/bench_file_open
```

### 4.2 Installation

```bash
# Install to ~/.local
cmake --install build --prefix ~/.local

# Or run directly from build directory
./build/fm-daemon
```

### 7.3 Launch Script (start-flow-mission)

```bash
#!/bin/bash
cd "$(dirname "$0")"
cd ..

# Create tmux session
tmux new-session -d -s flow-mission

# Pane 0: Navigation (ncurses file tree)
tmux send-keys -t flow-mission:0.0 './build/fm-file-browser' Enter

# Pane 1: Terminal (bash shell)
tmux send-keys -t flow-mission:0.1 'bash' Enter

# Pane 2: Editor (neovim)
tmux send-keys -t flow-mission:0.2 'neovim' Enter

# Pane 3: Monitor (performance)
tmux send-keys -t flow-mission:0.3 './build/fm-monitor' Enter

# Attach to session
tmux attach -t flow-mission
```

---

## 8. SOURCE EVIDENCE INDEX

| Ref | File | Repository | Commit |
|-----|------|------------|--------|
| R-01 | `FM-001-A_Repository_Inventory.md` | AI-FlowStation reports/fm-001 | Current |
| R-02 | `FM-001-B_Architecture_Dependency_Map.md` | AI-FlowStation reports/fm-001 | Current |
| R-03 | `FM-001-C_Three_Architectures.md` | AI-FlowStation reports/fm-001 | Current |
| R-04 | `FM-001-D_Selected_Architecture.md` | AI-FlowStation reports/fm-001 | Current |
| R-05 | `FM-001-E_8GB_Memory_Budget.md` | AI-FlowStation reports/fm-001 | Current |
| R-06 | `FM-001-F_Interface_Specification.md` | AI-FlowStation reports/fm-001 | Current |
| R-07 | `FM-001-G_Floating_Control_Architecture.md` | AI-FlowStation reports/fm-001 | Current |
| R-08 | `FM-001-H_Code_File_System.md` | AI-FlowStation reports/fm-001 | Current |
| R-09 | `FM-001-I_Multiplexer_Architecture.md` | AI-FlowStation reports/fm-001 | Current |
| R-10 | `FM-001-J_Performance_Notes_Specification.md` | AI-FlowStation reports/fm-001 | Current |
| R-11 | `FM-001-K_AI_Integration_Architecture.md` | AI-FlowStation reports/fm-001 | Current |
| R-12 | `FM-001-L_Sovereign_Authority_Integration.md` | AI-FlowStation reports/fm-001 | Current |
| R-13 | `FM-001-M_Benchmark_Suite.md` | AI-FlowStation reports/fm-001 | Current |
| R-14 | `FM-001-N_Installation_Recovery.md` | AI-FlowStation reports/fm-001 | Current |
| R-15 | `FM-001-O_Implementation_Roadmap.md` | AI-FlowStation reports/fm-001 | Current |

---

**End of Report FM-001-P — Prototype Directory Structure and Initial Technical Specification**

**Directory structure: 4-pane tmux layout with ncurses file tree, neovim editor, performance monitor, and floating control popup. Build system: CMake with static libraries per subsystem. State persistence: SQLite + JSON state file. All paths and configurations specified for Android + Termux + Debian PRoot environment.**

**FM-001 Mission Complete: All 16 reports (A-P) produced. Read-only investigation complete. No source code modified. No commits or pushes. Ready for Founder approval to proceed to implementation.**