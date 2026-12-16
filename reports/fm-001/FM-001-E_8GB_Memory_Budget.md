# FM-001-E: Explicit 8GB Memory Budget

**Mission**: FM-DEMON-001 — FLOW-MISSION — Master Engineering Directive  
**Report**: FM-001-E — Explicit 8GB Memory Budget  
**Classification**: FOUNDER-DIRECTED ENGINEERING MISSION — READ-ONLY RESEARCH  
**Date**: 2026-12-14  
**Authority**: Founder — Sole Final Decision-Maker  
**Execution Mode**: READ-ONLY — NO SOURCE MODIFICATIONS  

---

## 1. EXECUTIVE SUMMARY

The target device has 7,640,824 kB (~7.29 GB) total RAM. At idle, only ~2.8GB (MemAvailable) is actually available for new applications. This report establishes a detailed memory budget for FLOW-MISSION that respects this constraint while leaving headroom for Android system stability.

**Key constraint**: Only ~2.8GB is available at idle. FLOW-MISSION must target ~1.5-2.0GB maximum footprint to avoid triggering the Android OOM killer.

---

## 2. MEMORY INVENTORY (VERIFIED)

### 2.1 Total System Memory

| Metric | Value | GB |
|--------|-------|-----|
| MemTotal | 7,640,824 kB | 7.29 GB |
| MemFree | 327,208 kB | 0.31 GB |
| MemAvailable | 2,819,228 kB | 2.69 GB |
| Buffers | 5,212 kB | 0.005 GB |
| Cached | 2,699,004 kB | 2.57 GB |
| SwapTotal | 5,730,612 kB | 5.46 GB |
| SwapFree | 3,339,660 kB | 3.19 GB |

### 2.2 Memory Breakdown at Idle

| Component | Memory | % of Total |
|-----------|--------|------------|
| Active (anon) | 712,984 kB | 9.3% |
| Active (file) | 945,928 kB | 12.4% |
| Inactive (anon) | 1,385,596 kB | 18.1% |
| Inactive (file) | 1,560,496 kB | 20.4% |
| Unevictable | 190,016 kB | 2.5% |
| KernelStack | 98,096 kB | 1.3% |
| PageTables | 192,292 kB | 2.5% |
| Slab | 530,812 kB | 6.9% |
| Other/free | 2,180,000 kB | 28.5% |
| **Total** | **7,640,824 kB** | **100%** |

**Available for new allocations**: ~2,819,228 kB (~2.69 GB)

---

## 3. FLOW-MISSION MEMORY BUDGET

### 3.1 Application Memory Budget (Target: ~1.5-2.0GB)

| Component | Allocation | % of Available | Notes |
|-----------|-----------|----------------|-------|
| tmux session (4 panes) | ~15MB | 0.5% | tmux 3.5a, minimal overhead |
| bash shell (4 instances) | ~40MB | 1.4% | ~10MB each |
| neovim editor | ~30MB | 1.0% | With LSP disabled initially |
| ftui/ncurses interface | ~5MB | 0.2% | Minimal TUI framework |
| C++ daemon (FLOW-MISSION core) | ~50-100MB | 1.7-3.5% | Depends on modules loaded |
| Python scripts (mission control) | ~40MB | 1.4% | python3 3.13.5 |
| SQLite database | ~20MB | 0.7% | Performance notes storage |
| Node.js (if used for AI bridge) | ~50MB | 1.7% | Optional, can be lazy-loaded |
| **Base application total** | **~200-300MB** | **7.1-10.7%** | **Well within budget** |
| Working set (buffers, caches) | ~100-200MB | 3.6-7.1% | Depends on workload |
| **Total application footprint** | **~300-500MB** | **10.7-17.8%** | **Conservative estimate** |

### 3.2 Memory Headroom

| Metric | Value | Percentage of Available |
|--------|-------|------------------------|
| MemAvailable at idle | ~2.69GB | 100% |
| FLOW-MISSION max footprint | ~500MB | 18.6% |
| **Remaining headroom** | **~2.19GB** | **81.4%** |

### 3.3 OOM Safety Margin

| Scenario | Memory Used | Remaining | Safe? |
|----------|-------------|-----------|-------|
| Idle (no FLOW-MISSION) | ~4.82GB | ~2.69GB | Yes |
| FLOW-MISSION base | ~5.32GB | ~2.49GB | Yes |
| FLOW-MISSION + workload | ~5.82GB | ~1.99GB | Yes |
| FLOW-MISSION + heavy load | ~6.32GB | ~1.49GB | Yes |
| Android OOM threshold | ~7.0GB | ~0.6GB | **DANGER ZONE** |

**Recommendation**: Keep FLOW-MISSION under 1.5GB to maintain safe margin above Android OOM threshold.

---

## 4. MEMORY COMPONENT BREAKDOWN

### 4.1 tmux Multiplexer

| Sub-component | Allocation | Notes |
|---------------|-----------|-------|
| tmux server process | ~5MB | Base process |
| Each pane (4 panes) | ~2-3MB | Terminal buffers, scrollback |
| Status bar | ~1MB | Per window |
| **Total tmux** | **~15-20MB** | Conservative estimate |

### 4.2 neovim Editor

| Sub-component | Allocation | Notes |
|---------------|-----------|-------|
| neovim core | ~15MB | Base editor |
| LuaJIT runtime | ~5MB | Plugin runtime |
| Syntax highlighting | ~2MB | Per language |
| LSP client (if enabled) | ~5-10MB | Language server protocol |
| Undo tree | ~1-2MB | Per file |
| **Total neovim** | **~25-35MB** | With LSP enabled |

### 4.3 C++ Daemon (FLOW-MISSION Core)

| Sub-component | Allocation | Notes |
|---------------|-----------|-------|
| Base process | ~10MB | Executable + libraries |
| Thread stacks (4-8 threads) | ~2-8MB | 1-2MB each |
| Socket buffers | ~1MB | UnixRelay IPC |
| Command buffer | ~1MB | Input parsing |
| **Total C++ daemon** | **~15-25MB** | Minimal footprint |

### 4.3 Python Mission Control

| Sub-component | Allocation | Notes |
|---------------|-----------|-------|
| Python interpreter | ~15MB | Base interpreter |
| Imported modules | ~10-20MB | sqlite3, json, subprocess, etc. |
| Script runtime | ~5-10MB | Mission control logic |
| **Total Python** | **~30-40MB** | Conservative estimate |

### 4.4 SQLite Database

| Sub-component | Allocation | Notes |
|---------------|-----------|-------|
| SQLite library | ~5MB | Embedded library |
| Database file cache | ~5-10MB | Page cache |
| WAL file | ~1-5MB | Write-ahead log |
| **Total SQLite** | **~10-20MB** | Depends on database size |

### 4.5 Node.js (Optional AI Bridge)

| Sub-component | Allocation | Notes |
|---------------|-----------|-------|
| Node.js runtime | ~30MB | Base runtime |
| V8 heap | ~10-20MB | JavaScript heap |
| npm modules | ~5-10MB | Dependencies |
| **Total Node.js** | **~45-60MB** | Optional component |

---

## 6. MEMORY PROFILING PLAN

### 6.1 Baseline Measurements (Before FLOW-MISSION)

| Metric | Target Value | Measurement Method |
|--------|--------------|-------------------|
| MemAvailable at idle | ~2.69GB | `cat /proc/meminfo` |
| Process RSS (tmux) | ~15MB | `ps -o rss -p <pid>` |
| Process RSS (neovim) | ~30MB | `ps -o rss -p <pid>` |
| Process RSS (python3) | ~40MB | `ps -o rss -p <pid>` |
| Swap usage | ~0-1GB | `cat /proc/meminfo` SwapCached |

### 6.2 Post-Implementation Measurements

| Metric | Target | Acceptable Range | Alert Threshold |
|--------|--------|------------------|-----------------|
| FLOW-MISSION RSS | ~300-500MB | 200-600MB | >800MB |
| Total system RSS | ~5.0-5.5GB | 4.5-6.0GB | >6.5GB |
| Swap usage | <1GB | <2GB | >3GB |
| MemAvailable | >1.5GB | >1.0GB | <500MB |
| Page cache | <2GB | <3GB | >4GB |

### 6.3 Monitoring Frequency

| Metric | Frequency | Method |
|--------|-----------|--------|
| RSS per process | Every 30 seconds | `/proc/<pid>/status` |
| MemAvailable | Every 30 seconds | `/proc/meminfo` |
| Swap usage | Every 60 seconds | `/proc/meminfo` |
| CPU temperature | Every 60 seconds | `/sys/class/thermal/` (if accessible) |

---

## 7. MEMORY OPTIMIZATION STRATEGIES

### 7.1 Memory Pooling (Where Justified)

| Pool | Size | Use Case |
|------|------|----------|
| Command buffer pool | 64KB × 16 = 1MB | Command parsing |
| Socket buffer pool | 4KB × 256 = 1MB | IPC messages |
| Log buffer pool | 4KB × 64 = 256KB | Performance logging |
| Token buffer pool | 256 bytes × 256 = 64KB | Token processing |

**Total pooling overhead**: ~2.4MB — justified for hot paths only.

### 7.2 Buffer Reuse

| Buffer | Size | Reuse Strategy |
|--------|------|---------------|
| Command input | 4KB | Reuse across commands |
| File read buffer | 64KB | Reuse across file reads |
| Log write buffer | 4KB | Reuse across log entries |
| IPC message buffer | 4KB | Reuse across messages |

**Total buffer reuse**: ~72KB — minimal but effective.

### 7.3 Cache Sizing

| Cache | Max Size | Eviction Policy |
|-------|----------|-----------------|
| Performance notes cache | 10MB | LRU (least recently used) |
| File metadata cache | 5MB | LRU |
| Symbol index cache | 10MB | LRU |
| **Total cache budget** | **25MB** | Configurable via config file |

---

## 8. MEMORY SAFETY GUARANTEES

### 8.1 OOM Prevention

| Safeguard | Implementation |
|-----------|----------------|
| Memory budget enforcement | C++ daemon checks RSS before allocating |
| Swap monitoring | Alert if swap > 2GB |
| MemAvailable monitoring | Alert if < 500MB |
| Graceful degradation | Disable non-essential features when low on memory |
| Process restart | Restart components if RSS exceeds threshold |

### 8.2 Memory Leak Detection

| Technique | Implementation |
|-----------|----------------|
| Periodic RSS logging | Log RSS every 60 seconds |
| Growth trend analysis | Alert if RSS grows >10MB/hour without bound |
| Valgrind (if installed) | Run periodically in development |
| AddressSanitizer | Build with -fsanitize=address for testing |

---

## 9. SOURCE EVIDENCE INDEX

| Ref | Command | Output File |
|-----|---------|-------------|
| R-01 | `cat /proc/meminfo` | Memory totals, availability, swap |
| R-02 | `lscpu` | CPU count, architecture |
| R-03 | `df -h` | Storage availability |
| R-04 | `which gcc g++ cmake make python3 node tmux` | Tool availability |
| R-05 | `apt-cache search sqlite3 ncurses tmux neovim` | Package availability |

---

## 10. GAPS FOR FM-001-F THROUGH FM-001-P

| Gap | Severity | Impact |
|-----|----------|--------|
| No memory profiling tools installed | HIGH | Cannot measure actual RSS without installing valgrind/perf |
| No baseline benchmarks | HIGH | Cannot measure memory impact of changes |
| No OOM killer configuration | MEDIUM | Android OOM behavior unknown |
| No swap usage monitoring | MEDIUM | Cannot detect swap pressure |

---

**End of Report FM-001-E — Explicit 8GB Memory Budget**

**Total RAM: 7.29GB. Available at idle: ~2.69GB. FLOW-MISSION target: ~300-500MB (~10-18% of available). Headroom: ~2.19GB (81%).**

**Next: FM-001-F — Flow-Mission Interface Specification**