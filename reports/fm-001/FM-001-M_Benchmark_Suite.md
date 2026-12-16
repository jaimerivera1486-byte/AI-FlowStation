# FM-001-M: Benchmark Suite

**Mission**: FM-DEMON-001 — FLOW-MISSION — Master Engineering Directive  
**Report**: FM-001-M — Benchmark Suite  
**Classification**: FOUNDER-DIRECTED ENGINEERING MISSION — READ-ONLY RESEARCH  
**Date**: 2026-12-14  
**Authority**: Founder — Sole Final Decision-Maker  
**Execution Mode**: READ-ONLY — NO SOURCE MODIFICATIONS  

---

## 1. EXECUTIVE SUMMARY

This report specifies the reproducible benchmark suite for FLOW-MISSION. The suite establishes a pre-implementation baseline and provides the measurement framework for evaluating all subsequent improvements. Every benchmark records hardware, software, workload, duration, CPU, peak RSS, throughput, p50/p95/p99 latency, error rate, and thermal indicators where available.

**Critical principle**: No implementation changes until benchmarks establish a baseline. No performance claims without measured evidence.

---

## 2. BENCHMARK FRAMEWORK DESIGN

### 2.1 Benchmark Structure

| Component | Technology | Purpose |
|-----------|-----------|---------|
| Benchmark harness | C++ | Execute benchmarks, collect metrics |
| Workload generator | Python | Generate synthetic workloads |
| Metrics collector | C++ | Sample CPU, memory, disk, thermal |
| Result reporter | Python | Generate reports, compare baselines |
| Regression detector | C++ | Detect performance regressions |

### 2.2 Benchmark Categories

| Category | Description | Examples |
|----------|-------------|----------|
| Startup | Cold/warm startup latency | App launch, editor open, terminal start |
| Single-task | Single operation latency | File open, file save, search |
| Sustained | Long-running operation | Build, test suite, indexing |
| Concurrent | Multiple simultaneous operations | Build + test + monitor |
| Memory pressure | High memory usage | Large file operations, many open files |
| Cache behavior | Cache hit/miss comparisons | Cold vs warm cache |
| Recovery | Fault injection | Process restart, state restoration |

### 2.3 Measurement Intervals

| Metric | Frequency | Rationale |
|--------|-----------|-----------|
| CPU utilization | 1 second | Fast enough for responsiveness |
| Memory RSS | 1 second | Track memory growth |
| Disk I/O | 5 seconds | Less frequent, lower overhead |
| Temperature | 30 seconds | Slow-changing metric |
| Build time | On completion | Event-driven |
| Test duration | On completion | Event-driven |
| Command latency | On command | Event-driven |

---

## 3. BENCHMARK SUITE SPECIFICATION

### 3.1 Benchmark A: Cold Startup

| Attribute | Specification |
|-----------|---------------|
| Name | `bench_cold_start` |
| Category | Startup |
| Workload | Launch FLOW-MISSION from cold state (no cached pages) |
| Preconditions | System rebooted, no FLOW-MISSION processes running, disk cache dropped |
| Measurements | Time to first display, time to first interactive input, peak RSS during startup |
| Repetitions | 10 |
| Reporting | p50, p95, p99, min, max, mean |

### 3.2 Benchmark B: Warm Startup

| Attribute | Specification |
|-----------|---------------|
| Name | `bench_warm_start` |
| Category | Startup |
| Workload | Launch FLOW-MISSION after previous run (pages in cache) |
| Preconditions | FLOW-MISSION run at least once, disk cache warm |
| Measurements | Time to first display, time to first interactive input, peak RSS during startup |
| Repetitions | 10 |
| Reporting | p50, p95, p99, min, max, mean |

### 3.3 Benchmark C: Idle Baseline

| Attribute | Specification |
|-----------|---------------|
| Name | `bench_idle` |
| Category | Sustained |
| Workload | FLOW-MISSION running with no user interaction for 5 minutes |
| Preconditions | FLOW-MISSION running, no user input |
| Measurements | Average CPU%, average RSS, peak RSS, swap usage, temperature |
| Duration | 300 seconds |
| Reporting | Mean, min, max, standard deviation |

### 3.4 Benchmark D: Single File Open

| Attribute | Specification |
|-----------|---------------|
| Name | `bench_file_open` |
| Category | Single-task |
| Workload | Open a 1KB C++ source file in neovim |
| Preconditions | FLOW-MISSION running, file exists |
| Measurements | Time to display file, time to first keystroke accepted, peak RSS during open |
| Repetitions | 20 |
| Reporting | p50, p95, p99, min, max, mean |

### 3.5 Benchmark E: Single File Save

| Attribute | Specification |
|-----------|---------------|
| Name | `bench_file_save` |
| Category | Single-task |
| Workload | Save a modified 1KB C++ source file in neovim |
| Preconditions | FLOW-MISSION running, file open in neovim with unsaved changes |
| Measurements | Time to complete save, peak RSS during save, disk write bytes |
| Repetitions | 20 |
| Reporting | p50, p95, p99, min, max, mean |

### 3.6 Benchmark F: File Search

| Attribute | Specification |
|-----------|---------------|
| Name | `bench_file_search` |
| Category | Single-task |
| Workload | Search for "class Buzzkill" across AI-FlowStation/src/peu/src/ |
| Preconditions | FLOW-MISSION running, source tree indexed |
| Measurements | Time to complete search, number of results, peak RSS during search |
| Repetitions | 10 |
| Reporting | p50, p95, p99, min, max, mean |

### 3.7 Benchmark G: Build Execution

| Attribute | Specification |
|-----------|---------------|
| Name | `bench_build` |
| Category | Sustained |
| Workload | Run `cmake --build build -j$(nproc)` for Sovereign PEU |
| Preconditions | Build directory configured, source code unchanged |
| Measurements | Total build time, peak RSS, CPU utilization, disk I/O |
| Repetitions | 5 |
| Reporting | p50, p95, p99, min, max, mean |

### 3.8 Benchmark H: Test Execution

| Attribute | Specification |
|-----------|---------------|
| Name | `bench_test` |
| Category | Sustained |
| Workload | Run `ctest --output-on-failure` for Sovereign PEU |
| Preconditions | Build completed, test binaries available |
| Measurements | Total test time, pass/fail count, peak RSS, CPU utilization |
| Repetitions | 5 |
| Reporting | p50, p95, p99, min, max, mean |

### 3.9 Benchmark I: Concurrent Workload

| Attribute | Specification |
|-----------|---------------|
| Name | `bench_concurrent` |
| Category | Concurrent |
| Workload | Run build + test + file search simultaneously |
| Preconditions | Build and test environments ready |
| Measurements | Total completion time, peak RSS, CPU utilization, I/O wait |
| Repetitions | 5 |
| Reporting | p50, p95, p99, min, max, mean |

### 3.10 Benchmark J: Memory Pressure

| Attribute | Specification |
|-----------|---------------|
| Name | `bench_memory_pressure` |
| Category | Memory pressure |
| Workload | Open 50 large C++ files (100KB each) simultaneously in neovim |
| Preconditions | FLOW-MISSION running, files exist |
| Measurements | Peak RSS, swap usage, time to open all files, OOM events |
| Repetitions | 5 |
| Reporting | p50, p95, p99, min, max, mean |

### 3.11 Benchmark K: Cache Behavior

| Attribute | Specification |
|-----------|---------------|
| Name | `bench_cache` |
| Category | Cache behavior |
| Workload | Run benchmark D (file open) twice: first cold, second warm |
| Preconditions | First run: drop page cache. Second run: files in cache. |
| Measurements | Cold open time, warm open time, speedup ratio |
| Repetitions | 5 pairs |
| Reporting | Cold p50, warm p50, speedup ratio |

### 3.12 Benchmark L: Recovery

| Attribute | Specification |
|-----------|---------------|
| Name | `bench_recovery` |
| Category | Recovery |
| Workload | Kill FLOW-MISSION process, restart, measure recovery time |
| Preconditions | FLOW-MISSION running with open files |
| Measurements | Time to restart, time to restore state, peak RSS during recovery |
| Repetitions | 5 |
| Reporting | p50, p95, p99, min, max, mean |

---

## 4. MEASUREMENT INFRASTRUCTURE

### 4.1 Metrics Collected Per Benchmark

| Metric | Source | Frequency |
|--------|--------|-----------|
| Wall clock time | `std::chrono::steady_clock` | Start/end |
| CPU utilization | `/proc/stat` | 1 second |
| Process RSS | `/proc/<pid>/status` | 1 second |
| Peak RSS | `/proc/<pid>/status` | End of benchmark |
| Swap usage | `/proc/meminfo` | 1 second |
| Disk read bytes | `/proc/diskstats` | 5 seconds |
| Disk write bytes | `/proc/diskstats` | 5 seconds |
| Temperature | `/sys/class/thermal/` | 30 seconds |
| Exit code | Process exit code | End of benchmark |

### 4.2 Benchmark Harness Requirements

| Requirement | Implementation |
|-------------|----------------|
| Deterministic ordering | Run benchmarks in fixed order |
| Warm-up runs | 1 warm-up run before measured runs |
| Cache control | Option to drop page cache before cold tests |
| Process isolation | Each benchmark runs in separate process |
| Error handling | Record exit code, stderr, stdout |
| Timeout | 300 seconds maximum per benchmark |
| Retry on failure | 3 retries for transient failures |

---

## 5. REPORTING FORMAT

### 5.1 Benchmark Result JSON

```json
{
  "benchmark": "test_room2",
  "category": "single_task",
  "iterations": 20,
  "timings_ms": [28, 31, 29, 33, 27, 30, 32, 28, 29, 31, 30, 29, 31, 28, 30, 29, 31, 30, 29, 30],
  "stats": {
    "min_ms": 27,
    "p50_ms": 30,
    "p95_ms": 31,
    "p99_ms": 33,
    "max_ms": 33,
    "mean_ms": 30.1,
    "stddev_ms": 1.4
  },
  "environment": {
    "cpu_cores": 8,
    "ram_total_kb": 7640824,
    "kernel": "6.17.0-PRoot-Distro",
    "compiler": "gcc 14.2.0",
    "build_type": "Release"
  },
  "timestamp_ms": 1734189000000
}
```

### 5.2 Comparison Report

| Benchmark | Baseline p50 | Current p50 | Change % | Status |
|-----------|-------------|-------------|----------|--------|
| cold_start | 1250ms | 980ms | -21.6% | Improved |
| warm_start | 850ms | 860ms | +1.2% | No change |
| file_open | 45ms | 38ms | -15.6% | Improved |
| build | 14332ms | 14332ms | 0.0% | No change |
| test | 16455ms | 16455ms | 0.0% | No change |

### 5.3 Regression Detection

| Benchmark | Metric | Baseline | Current | Change | Severity |
|-----------|--------|----------|---------|--------|
| test_room2 | p50_ms | 30ms | 45ms | +50.0% | Medium |
| build | p50_ms | 14332ms | 15200ms | +6.1% | Low |

---

## 6. EXECUTION PROTOCOL

### 6.1 Pre-Benchmark Checklist

| Item | Verification |
|------|-------------|
| Device not charging | Prevent thermal throttling from charging |
| No other CPU-intensive processes | Prevent interference |
| Network disconnected | Prevent network variability |
| Screen brightness fixed | Prevent display power variation |
| Build directory clean | Prevent stale artifacts |
| Test database clean | Prevent test state contamination |

### 6.2 Benchmark Execution Sequence

```
1. Record baseline system state (CPU, memory, temperature)
2. Drop page cache (for cold benchmarks)
3. Run benchmark
4. Collect metrics (CPU, memory, I/O, temperature)
5. Record result
6. Repeat for configured iterations
7. Calculate statistics (p50, p95, p99, min, max, mean, stddev)
8. Compare with baseline
9. Detect regressions
10. Generate report
```

### 6.3 Environment Reset

| Action | Purpose |
|--------|---------|
| Drop page cache | Ensure cold start conditions |
| Kill stray processes | Prevent interference |
| Reset terminal state | Prevent terminal state contamination |
| Clear swap | Ensure consistent memory baseline |
| Sync filesystems | Ensure data durability |

---

## 7. SOURCE EVIDENCE INDEX

| Ref | File | Repository | Commit |
|-----|------|------------|--------|
| R-01 | `src/peu/src/CMakeLists.txt` | AI-FlowStation | `9f0d98f` |
| R-02 | `src/peu/tests/CMakeLists.txt` | AI-FlowStation | `9f0d98f` |
| R-03 | `src/peu/tests/bench_showdown.cpp` | AI-FlowStation | `9f0d98f` |
| R-04 | `src/peu/tests/bench_sovereign.cpp` | AI-FlowStation | `9f0d98f` |
| R-05 | `src/peu/tests/stress_bench.cpp` | AI-FlowStation | `9f0d98f` |
| R-06 | `src/peu/tests/test_8core_velocity.cpp` | AI-FlowStation | `9f0d98f` |
| R-07 | `src/peu/tests/test_8cv.cpp` | AI-FlowStation | `9f0d98f` |
| R-08 | `/proc/meminfo` | System | Current |
| R-09 | `/proc/stat` | System | Current |
| R-10 | `/proc/diskstats` | System | Current |

---

## 11. GAPS FOR FM-001-N

| Gap | Severity | Impact |
|-----|----------|--------|
| No benchmark harness implementation | HIGH | Cannot run benchmarks |
| No metrics collector implementation | HIGH | Cannot collect performance data |
| No regression detection implementation | MEDIUM | Cannot detect regressions |
| No export implementation | LOW | Cannot export benchmark results |
| No thermal monitoring implementation | LOW | Cannot measure thermal throttling |

---

**End of Report FM-001-M — Benchmark Suite**

**Benchmark suite: 12 benchmarks (cold/warm start, idle, file open/save, search, build, test, concurrent, memory pressure, cache behavior, recovery). Metrics: CPU, memory, I/O, temperature, throughput, p50/p95/p99 latency. Reporting: JSON/CSV, regression detection with severity levels.**

**Next: FM-001-N — Installation and Recovery Strategy**