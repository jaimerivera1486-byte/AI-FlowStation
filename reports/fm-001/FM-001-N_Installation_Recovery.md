# FM-001-N: Installation and Recovery Strategy

**Mission**: FM-DEMON-001 — FLOW-MISSION — Master Engineering Directive  
**Report**: FM-001-N — Installation and Recovery Strategy  
**Classification**: FOUNDER-DIRECTED ENGINEERING MISSION — READ-ONLY RESEARCH  
**Date**: 2026-12-14  
**Authority**: Founder — Sole Final Decision-Maker  
**Execution Mode**: READ-ONLY — NO SOURCE MODIFICATIONS  

---

## 1. EXECUTIVE SUMMARY

This report specifies the installation strategy for FLOW-MISSION on the Android device (Motorola Moto G Stylus 5G, Termux + Debian PRoot) and the recovery strategy for system failures, configuration corruption, and data loss.

**Key constraint**: No Android SDK, no Kotlin, no Java, no JNI headers available. Installation must use apt packages and source compilation within the Debian PRoot environment.

---

## 2. INSTALLATION STRATEGY

### 2.1 Prerequisites Verification

| Component | Status | Action Required |
|-----------|--------|-----------------|
| Debian PRoot | Installed | None |
| apt package manager | Available | None |
| gcc/g++ 14.2.0 | Installed | None |
| cmake 3.31.6 | Installed | None |
| python3 3.13.5 | Installed | None |
| node 24.22.3 | Installed | None |
| tmux 3.5a | Installed | None |
| libncurses-dev | Installed | None |
| libsqlite3-dev | Installed | None |
| liblmdb-dev | Available via apt | Install if needed |
| librocksdb-dev | Available via apt | Install if needed |
| neovim | Available via apt | Install |
| rustc | Available via apt | Optional, not required |
| golang-go | Available via apt | Optional, not required |

### 2.2 Installation Steps

#### Step 1: Update Package Lists

```bash
apt update
```

#### Step 2: Install Core Dependencies

```bash
apt install -y \
    neovim \
    libncurses-dev \
    libsqlite3-dev \
    liblmdb-dev \
    librocksdb-dev \
    rustc \
    golang-go \
    ripgrep \
    fd-find \
    jq \
    curl \
    wget \
    git
```

#### Step 3: Clone FLOW-MISSION Repository

```bash
cd ~
git clone <flow-mission-repo-url> flow-mission
cd flow-mission
```

#### Step 4: Build C++ Components

```bash
cmake -S . -B build -DCMAKE_BUILD_TYPE=Release
cmake --build build -j$(nproc)
```

#### Step 5: Initialize SQLite Database

```bash
sqlite3 perf.db < schema.sql
```

#### Step 6: Configure tmux

```bash
cp tmux.conf ~/.tmux.conf
```

#### Step 7: Configure neovim

```bash
cp init.lua ~/.config/nvim/init.lua
```

#### Step 8: Create Launch Script

```bash
cat > start-flow-mission << 'EOF'
#!/bin/bash
cd ~/flow-mission
tmux new-session -d -s flow-mission
tmux send-keys -t flow-mission:0.0 'neovim' Enter
tmux send-keys -t flow-mission:0.1 'bash' Enter
tmux send-keys -t flow-mission:0.2 './build/fm-daemon' Enter
tmux send-keys -t flow-mission:0.3 './build/fm-monitor' Enter
tmux attach -t flow-mission
EOF
chmod +x start-flow-mission
```

#### Step 7: Verify Installation

```bash
./start-flow-mission
# Verify all panes load correctly
# Verify performance monitoring is active
# Verify AI integration is functional
```

---

## 3. DIRECTORY STRUCTURE

```
flow-mission/
├── CMakeLists.txt              # Build configuration
├── src/                        # C++ source code
│   ├── daemon/                 # FLOW-MISSION daemon
│   │   ├── main.cpp            # Daemon entry point
│   │   ├── authority.cpp       # Authority gate
│   │   ├── monitor.cpp         # Performance monitoring
│   │   └── ipc.cpp             # IPC communication
│   ├── monitor/                # Performance monitoring
│   │   ├── collector.cpp       # Metrics collection
│   │   └── database.cpp        # SQLite storage
│   ├── ai/                     # AI integration
│   │   ├── client.cpp          # OpenCode API client
│   │   ├── context.cpp         # Context management
│   │   └── cache.cpp           # Result caching
│   └── ui/                     # Terminal UI
│       ├── layout.cpp          # tmux layout management
│       └── popup.cpp           # Floating control popup
├── include/                    # C++ headers
├── tests/                      # Test executables
├── benchmarks/                 # Benchmark executables
├── config/                     # Configuration files
│   ├── tmux.conf
│   ├── neovim/
│   │   └── init.lua
│   └── flow-mission.conf
├── schema.sql                  # SQLite schema
├── start-flow-mission          # Launch script
├── stop-flow-mission           # Shutdown script
└── README.md                   # Documentation
```

---

## 4. RECOVERY STRATEGY

### 4.1 Recovery Scenarios

| Scenario | Detection | Recovery Action | Data Loss Risk |
|----------|-----------|-----------------|----------------|
| Process crash | Process not running | Restart daemon, restore state from SQLite | Minimal (last checkpoint) |
| tmux session lost | tmux session not found | Recreate tmux session, restore state | Minimal |
| Database corruption | SQLite integrity check fails | Restore from backup, replay WAL | Possible (since last backup) |
| Config corruption | Config file parse fails | Restore from backup, use defaults | Low |
| Storage full | Disk space < 1GB | Clean old logs, warn user | Medium |
| Battery critical | Battery < 10% | Save state, suspend non-essential | Minimal |
| Android OOM kill | Process killed by Android | Restart on next launch, restore state | Minimal |

### 4.2 Backup Strategy

| Item | Location | Backup Frequency | Retention |
|------|----------|------------------|-----------|
| Configuration | ~/.config/flow-mission/ | On change | Keep 5 versions |
| SQLite database | ~/.flow-mission/perf.db | Daily | Keep 7 days |
| WAL file | ~/.flow-mission/perf.db-wal | Continuous | Keep 1 day |
| Log files | ~/.flow-mission/logs/ | Daily | Keep 7 days |
| User data | ~/flow-mission/ | Continuous | Keep indefinitely |
| tmux session | ~/.tmux/resurrect/ | On session save | Keep 5 versions |

### 4.3 Backup Implementation

```bash
# Backup script (run daily via cron)
#!/bin/bash
BACKUP_DIR=~/.flow-mission/backups
DATE=$(date +%Y%m%d_%H%M%S)

# Backup SQLite database
cp ~/.flow-mission/perf.db $BACKUP_DIR/perf_$DATE.db
cp ~/.flow-mission/perf.db-wal $BACKUP_DIR/perf_$DATE.db-wal

# Backup configuration
cp -r ~/.config/flow-mission $BACKUP_DIR/config_$DATE

# Backup tmux session
tmux save-session -t flow-mission > $BACKUP_DIR/tmux_$DATE.session

# Clean old backups (keep 7 days)
find $BACKUP_DIR -name "*.db" -mtime +7 -delete
find $BACKUP_DIR -name "config_*" -mtime +7 -exec rm -rf {} +
find $BACKUP_DIR -name "*.session" -mtime +7 -delete
```

### 4.4 Recovery Procedures

#### Recovery Scenario 1: Process Crash

```bash
# Detect: Process not running
pgrep -f fm-daemon || {
    # Restart daemon
    cd ~/flow-mission
    ./build/fm-daemon &
    # Restore state from SQLite
    ./build/fm-restore-state
}
```

#### Recovery Scenario 2: tmux Session Lost

```bash
# Detect: tmux session not found
tmux has-session -t flow-mission 2>/dev/null || {
    # Recreate session
    ./start-flow-mission
    # Restore state
    ./build/fm-restore-state
}
```

#### Recovery Scenario 3: Database Corruption

```bash
# Detect: SQLite integrity check fails
sqlite3 ~/.flow-mission/perf.db "PRAGMA integrity_check;" | grep -q "ok" || {
    # Restore from backup
    LATEST_BACKUP=$(ls -t ~/.flow-mission/backups/perf_*.db | head -1)
    cp $LATEST_BACKUP ~/.flow-mission/perf.db
    # Verify integrity
    sqlite3 ~/.flow-mission/perf.db "PRAGMA integrity_check;"
}
```

#### Recovery Scenario 4: Configuration Corruption

```bash
# Detect: Config file parse fails
python3 -c "import json; json.load(open('~/.config/flow-mission/config.json'))" 2>/dev/null || {
    # Restore from backup
    LATEST_BACKUP=$(ls -t ~/.flow-mission/backups/config_* | head -1)
    cp -r $LATEST_BACKUP ~/.config/flow-mission
}
```

#### Recovery Scenario 5: Storage Full

```bash
# Detect: Disk space < 1GB
DF_OUTPUT=$(df -h / | tail -1)
AVAILABLE=$(echo $DF_OUTPUT | awk '{print $4}' | sed 's/G//')
if [ "$AVAILABLE" -lt 1 ]; then
    # Clean old logs
    find ~/.flow-mission/logs/ -name "*.log" -mtime +7 -delete
    # Clean old backups
    find ~/.flow-mission/backups/ -name "*.db" -mtime +3 -delete
    # Warn user
    echo "WARNING: Low disk space. Cleaned old logs and backups."
fi
```

#### Recovery Scenario 6: Android OOM Kill

```bash
# Detect: Process killed by Android
# On next launch, check for previous state
if [ -f ~/.flow-mission/state.json ]; then
    # Restore state
    ./build/fm-restore-state
fi
# Restart FLOW-MISSION
./start-flow-mission
```

---

## 5. STATE PERSISTENCE

### 5.1 State File Format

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

### 5.2 State Persistence Triggers

| Event | Action | Timing |
|-------|--------|--------|
| File opened | Add to recent files | Immediate |
| File saved | Update cursor position | On save |
| Editor closed | Save state to disk | On neovim exit |
| Session start | Load state from disk | On neovim start |
| Workspace switch | Save/restore layout | On workspace change |
| Daemon shutdown | Save daemon state | On daemon exit |
| System suspend | Save all state | On suspend signal |

---

## 6. SOURCE EVIDENCE INDEX

| Ref | File | Repository | Commit |
|-----|------|------------|--------|
| R-01 | `src/peu/src/CMakeLists.txt` | AI-FlowStation | `9f0d98f` |
| R-02 | `src/peu/src/daemon/sovereign_daemon.cpp` | AI-FlowStation | `9f0d98f` |
| R-03 | `src/peu/src/burners/erm.cpp` | AI-FlowStation | `9f0d98f` |
| R-04 | `src/peu/src/burners/ram_wiper.cpp` | AI-FlowStation | `9f0d98f` |
| R-05 | `tmux 3.5a` documentation | System | Installed |
| R-06 | `neovim` documentation | apt | Available |
| R-07 | `sqlite3` library | libsqlite3-dev | Available |

---

## 10. GAPS FOR FM-001-O

| Gap | Severity | Impact |
|-----|----------|--------|
| No installation script | HIGH | Cannot install FLOW-MISSION |
| No backup script | MEDIUM | Cannot recover from data loss |
| No state persistence implementation | HIGH | Cannot restore state after crash |
| No recovery procedure documentation | MEDIUM | Cannot recover from failures |
| No OOM kill handling | MEDIUM | Cannot recover from Android OOM |

---

**End of Report FM-001-N — Installation and Recovery Strategy**

**Installation: apt packages + source compilation via CMake. Recovery: SQLite backup + WAL + tmux session state + state file. Recovery scenarios: process crash, session loss, database corruption, config corruption, storage full, Android OOM kill.**

**Next: FM-001-O — Implementation Roadmap**