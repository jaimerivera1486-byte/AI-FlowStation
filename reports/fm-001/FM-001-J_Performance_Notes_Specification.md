# FM-001-J: Performance Notes Specification

**Mission**: FM-DEMON-001 — FLOW-MISSION — Master Engineering Directive  
**Report**: FM-001-J — Performance Notes Specification  
**Classification**: FOUNDER-DIRECTED ENGINEERING MISSION — READ-ONLY RESEARCH  
**Date**: 2026-12-14  
**Authority**: Founder — Sole Final Decision-Maker  
**Execution Mode**: READ-ONLY — NO SOURCE MODIFICATIONS  

---

## 1. EXECUTIVE SUMMARY

This report specifies the performance notes engine — a persistent, local performance-recording system for FLOW-MISSION. The system records system memory, CPU utilization, process RSS, build times, test durations, startup latency, command latency, I/O activity, cache effectiveness, thermal state, benchmark history, and per-mission resource consumption.

**Key constraints**: Monitoring system must consume minimal resources (<50MB RAM, <2% CPU). No Android SDK required. Data stored locally in SQLite + append-only logs.

---

## 2. DATA MODEL

### 2.1 Core Tables (SQLite)

#### 2.1.1 sessions — Monitoring session records

| Column | Type | Description |
|--------|------|-------------|
| id | INTEGER PRIMARY KEY | Session identifier |
| started_at | INTEGER | Session start time (epoch ms) |
| ended_at | INTEGER | Session end time (epoch ms) |
| duration_ms | INTEGER | Session duration (ms) |
| device_model | TEXT | Device model string |
| cpu_cores | INTEGER | Number of CPU cores |
| ram_total_kb | INTEGER | Total RAM (KB) |
| kernel_version | TEXT | Kernel version string |
| build_type | TEXT | Release or Debug |
| notes | TEXT | Free-text notes |

#### 2.1.2 snapshots — Point-in-time performance samples

| Column | Type | Description |
|--------|------|-------------|
| id | INTEGER PRIMARY KEY | Snapshot identifier |
| session_id | INTEGER | Foreign key to sessions |
| timestamp_ms | INTEGER | Sample timestamp (epoch ms) |
| cpu_percent | REAL | CPU utilization (0-100) |
| mem_total_kb | INTEGER | Total RAM (KB) |
| mem_available_kb | INTEGER | Available RAM (KB) |
| mem_used_kb | INTEGER | Used RAM (KB) |
| proc_rss_kb | INTEGER | Process RSS (KB) |
| proc_cpu_percent | REAL | Process CPU (0-100) |
| swap_used_kb | INTEGER | Swap used (KB) |
| io_read_kb | INTEGER | Disk read since last sample (KB) |
| io_write_kb | INTEGER | Disk write since last sample (KB) |
| thermal_celsius | REAL | Device temperature (if available) |

#### 2.1.3 benchmarks — Benchmark run records

| Column | Type | Description |
|--------|------|-------------|
| id | INTEGER PRIMARY KEY | Benchmark identifier |
| session_id | INTEGER | Foreign key to sessions |
| name | TEXT | Benchmark name |
| category | TEXT | Benchmark category (startup, command, build, test, etc.) |
| iterations | INTEGER | Number of iterations |
| min_ms | INTEGER | Minimum duration (ms) |
| p50_ms | INTEGER | 50th percentile (ms) |
| p95_ms | INTEGER | 95th percentile (ms) |
| p99_ms | INTEGER | 99th percentile (ms) |
| max_ms | INTEGER | Maximum duration (ms) |
| mean_ms | REAL | Mean duration (ms) |
| stddev_ms | REAL | Standard deviation (ms) |
| created_at | INTEGER | Benchmark creation time (epoch ms) |

#### 2.1.4 commands — Command execution records

| Column | Type | Description |
|--------|------|-------------|
| id | INTEGER PRIMARY KEY | Command identifier |
| session_id | INTEGER | Foreign key to sessions |
| command | TEXT | Command string |
| duration_ms | INTEGER | Command duration (ms) |
| exit_code | INTEGER | Exit code |
| stdout_bytes | INTEGER | Stdout size (bytes) |
| stderr_bytes | INTEGER | Stderr size (bytes) |
| peak_rss_kb | INTEGER | Peak RSS during command (KB) |
| peak_cpu_percent | REAL | Peak CPU during command (0-100) |
| timestamp_ms | INTEGER | Command start time (epoch ms) |

#### 2.1.5 cache_stats — Cache effectiveness records

| Column | Type | Description |
|--------|------|-------------|
| id | INTEGER PRIMARY KEY | Cache stat identifier |
| session_id | INTEGER | Foreign key to sessions |
| cache_name | TEXT | Cache name |
| hits | INTEGER | Cache hits |
| misses | INTEGER | Cache misses |
| evictions | INTEGER | Cache evictions |
| hit_ratio | REAL | Hit ratio (0-1) |
| timestamp_ms | INTEGER | Timestamp (epoch ms) |

#### 2.1.6 regressions — Performance regression records

| Column | Type | Description |
|--------|------|-------------|
| id | INTEGER PRIMARY KEY | Regression identifier |
| benchmark_id | INTEGER | Foreign key to benchmarks |
| metric | TEXT | Metric name (p50_ms, p95_ms, etc.) |
| baseline_ms | INTEGER | Baseline value (ms) |
| current_ms | INTEGER | Current value (ms) |
| change_percent | REAL | Percentage change |
| severity | TEXT | Severity (low, medium, high, critical) |
| detected_at | INTEGER | Detection time (epoch ms) |
| acknowledged | INTEGER | Acknowledged (0/1) |

---

## 2.2 Append-Only Log Format

```
[timestamp] [LEVEL] [component] message [key=value ...]

Example:
[2026-12-14T10:30:00.123Z] [INFO] [perf-monitor] sample cpu=12.5 mem_available=2819228 proc_rss=245760 swap_used=0
[2026-12-14T10:30:01.456Z] [INFO] [build] start command="cmake --build build" 
[2026-12-14T10:30:15.789Z] [INFO] [build] end command="cmake --build build" duration_ms=14332 exit_code=0 peak_rss_kb=145920
[2026-12-14T10:30:16.001Z] [INFO] [test] start command="ctest --output-on-failure"
[2026-12-14T10:30:32.456Z] [INFO] [test] end command="ctest --output-on-failure" duration_ms=16455 exit_code=1 peak_rss_kb=189440
[2026-12-14T10:30:33.123Z] [WARN] [regression] benchmark=test_room2 metric=p50_ms baseline=30 current=45 change=50.0 severity=medium
```

---

## 3. MONITORING SPECIFICATIONS

### 3.1 Collected Metrics

| Metric | Source | Frequency | Storage |
|--------|--------|-----------|---------|
| CPU utilization | /proc/stat | 1 second | snapshots table |
| Memory total | /proc/meminfo | 1 second | snapshots table |
| Memory available | /proc/meminfo | 1 second | snapshots table |
| Memory used | /proc/meminfo | 1 second | snapshots table |
| Process RSS | /proc/<pid>/status | 1 second | snapshots table |
| Process CPU | /proc/<pid>/stat | 1 second | snapshots table |
| Swap used | /proc/meminfo | 1 second | snapshots table |
| Disk read | /proc/diskstats | 5 seconds | snapshots table |
| Disk write | /proc/diskstats | 5 seconds | snapshots table |
| Temperature | /sys/class/thermal/ | 30 seconds | snapshots table |
| Build duration | Command wrapper | On build | benchmarks table |
| Test duration | Command wrapper | On test | benchmarks table |
| Command duration | Command wrapper | On command | commands table |
| Cache hit/miss | Application code | On access | cache_stats table |

### 3.2 Sampling Rates

| Metric Type | Sampling Rate | Rationale |
|-------------|---------------|-----------|
| CPU/Memory | 1 second | Fast enough for UI responsiveness |
| Disk I/O | 5 seconds | Less frequent, lower overhead |
| Temperature | 30 seconds | Slow-changing metric |
| Build/Test | On command completion | Event-driven |
| Command execution | On command completion | Event-driven |
| Cache stats | On cache access | Event-driven |

---

## 4. STORAGE SPECIFICATIONS

### 4.1 Database Files

| File | Purpose | Max Size | Rotation |
|------|---------|----------|----------|
| perf.db | Main SQLite database | 100MB | Rotate at 100MB |
| perf.db-wal | SQLite WAL file | 10MB | Auto-checkpoint |
| perf.db-shm | SQLite shared memory | 1MB | Auto-checkpoint |

### 4.2 Log Files

| File | Purpose | Max Size | Rotation |
|------|---------|----------|----------|
| perf.log | Append-only performance log | 50MB | Rotate at 50MB |
| perf.log.1 | Previous log | 50MB | Keep 3 rotations |
| perf.log.2 | Older log | 50MB | Keep 3 rotations |
| perf.log.3 | Oldest log | 50MB | Delete on rotation |

### 4.3 Retention Policy

| Data Type | Retention | Rationale |
|-----------|-----------|-----------|
| Snapshots | 7 days | High-frequency data, short retention |
| Benchmarks | 90 days | Longer-term trend analysis |
| Commands | 30 days | Command history, medium retention |
| Cache stats | 7 days | High-frequency, short retention |
| Regressions | 90 days | Long-term regression tracking |
| Logs | 30 days | Standard log retention |

---

## 5. MONITORING OVERHEAD BUDGET

| Component | RAM | CPU | Justification |
|-----------|-----|-----|---------------|
| Monitoring process | ~10MB | <1% | Lightweight C++ process |
| SQLite database | ~5MB | <0.5% | Embedded, minimal overhead |
| Log file I/O | ~2MB | <0.5% | Append-only, buffered |
| Total monitoring overhead | ~17MB | <2% | Within budget |

### 5.1 Sampling Overhead Calculation

| Operation | Frequency | Cost per op | Daily cost |
|-----------|-----------|-------------|------------|
| CPU/Memory sample | 1 Hz | ~0.1ms | 8.6 seconds/day |
| Disk I/O sample | 0.2 Hz | ~0.2ms | 17 seconds/day |
| Temperature sample | 0.03 Hz | ~0.5ms | 13 seconds/day |
| SQLite write | 1.2 Hz | ~1ms | 103 seconds/day |
| Total daily monitoring overhead | | | ~2 minutes |

**Conclusion**: Monitoring overhead is negligible (<0.1% of CPU time).

---

## 6. REGRESSION DETECTION

### 6.1 Regression Criteria

| Metric | Threshold | Severity |
|--------|-----------|----------|
| p50_ms increase | >20% | Medium |
| p95_ms increase | >30% | High |
| p99_ms increase | >50% | Critical |
| RSS increase | >25% | High |
| Build time increase | >20% | Medium |
| Test duration increase | >30% | Medium |

### 6.2 Detection Algorithm

```
For each benchmark:
  1. Retrieve last 5 baseline runs (median)
  2. Compare current run to baseline
  3. If change > threshold for any metric:
     a. Create regression record
     b. Set severity based on metric and magnitude
     c. Log warning to perf.log
     d. Notify user (if UI active)
```

### 6.3 Regression Severity Levels

| Severity | Criteria | Action |
|----------|----------|--------|
| Critical | p99_ms +50% or RSS +50% | Immediate investigation required |
| High | p95_ms +30% or RSS +25% | Investigate within 24 hours |
| Medium | p50_ms +20% or build +20% | Investigate within 1 week |
| Low | Any change >10% | Monitor, no immediate action |

---

## 7. EXPORT FORMATS

### 7.1 JSON Export

```json
{
  "session_id": 1,
  "exported_at": "2026-12-14T10:30:00Z",
  "snapshots": [
    {
      "timestamp_ms": 1734189000000,
      "cpu_percent": 12.5,
      "mem_available_kb": 2819228,
      "proc_rss_kb": 245760,
      "swap_used_kb": 0
    }
  ],
  "benchmarks": [
    {
      "name": "test_room2",
      "category": "test",
      "iterations": 10,
      "p50_ms": 30,
      "p95_ms": 45,
      "p99_ms": 60,
      "mean_ms": 35.2
    }
  ],
  "regressions": [
    {
      "benchmark": "test_room2",
      "metric": "p50_ms",
      "baseline_ms": 30,
      "current_ms": 45,
      "change_percent": 50.0,
      "severity": "medium"
    }
  ]
}
```

### 7.2 CSV Export

| Column | Description |
|--------|-------------|
| timestamp_ms | Sample timestamp |
| cpu_percent | CPU utilization |
| mem_available_kb | Available RAM |
| proc_rss_kb | Process RSS |
| swap_used_kb | Swap used |
| io_read_kb | Disk read |
| io_write_kb | Disk write |
| thermal_celsius | Temperature |

---

## 8. API SPECIFICATION (Internal)

### 8.1 Monitoring API (Internal C++ API)

| Function | Signature | Description |
|----------|-----------|-------------|
| `record_snapshot()` | `void record_snapshot()` | Record current system snapshot |
| `record_benchmark()` | `void record_benchmark(const BenchmarkResult&)` | Record benchmark result |
| `record_command()` | `void record_command(const CommandResult&)` | Record command execution |
| `record_cache_stat()` | `void record_cache_stat(const CacheStat&)` | Record cache statistics |
| `detect_regressions()` | `std::vector<Regression> detect_regressions()` | Detect performance regressions |
| `export_json()` | `std::string export_json(int session_id)` | Export session data as JSON |
| `export_csv()` | `std::string export_csv(int session_id)` | Export session data as CSV |

### 8.2 CLI Interface (External)

| Command | Description |
|---------|-------------|
| `fm-perf status` | Show current performance status |
| `fm-perf bench <name>` | Run named benchmark |
| `fm-perf report [session_id]` | Generate performance report |
| `fm-perf regressions` | List detected regressions |
| `fm-perf export [format]` | Export data (json/csv) |
| `fm-perf cleanup [days]` | Clean up old data |

---

## 9. SOURCE EVIDENCE INDEX

| Ref | File | Repository | Commit |
|-----|------|------------|--------|
| R-01 | `/proc/meminfo` | System | Current |
| R-02 | `/proc/stat` | System | Current |
| R-03 | `/proc/<pid>/status` | System | Current |
| R-04 | `sqlite3` library | libsqlite3-dev | Installed |
| R-05 | `rimraf` or similar | System | Available |

---

## 10. GAPS FOR FM-001-K

| Gap | Severity | Impact |
|-----|----------|--------|
| No monitoring daemon implementation | HIGH | Cannot collect performance data |
| No SQLite schema implementation | HIGH | Cannot store performance data |
| No benchmark harness | MEDIUM | Cannot run reproducible benchmarks |
| No regression detection algorithm | MEDIUM | Cannot detect performance regressions |
| No export implementation | LOW | Cannot export data for analysis |

---

**End of Report FM-001-J — Performance Notes Specification**

**Performance notes: SQLite database + append-only log, 1-second CPU/memory sampling, event-driven benchmark/command recording, regression detection with severity levels, JSON/CSV export, <2% monitoring overhead.**

**Next: FM-001-K — AI Integration Architecture**