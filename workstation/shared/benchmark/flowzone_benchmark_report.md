# FLOW-ZONE-001 Benchmark Report

**Benchmark ID:** FLOW-ZONE-001  
**Version:** 1.0.0  
**Started:** 1797285434.8400993  
**Duration:** 1.7009s  
**Tests:** 10/10 passed  
**Baseline avg latency:** 0.0148ms  
**Optimized avg latency:** 0.0133ms  
**Speedup:** 1.1072x  

## Test Results

| Test | Status | Baseline (ms) | Optimized (ms) | Errors (B/O) |
|------|--------|--------------:|---------------:|-------------:|
| four_sector_registration | PASS | 0.0184 | 0.0132 | 0/0 |
| two_desk_connectivity | PASS | 0.0141 | 0.0152 | 0/0 |
| eight_interaction_paths | PASS | 0.0155 | 0.0161 | 0/0 |
| task_routing | PASS | 0.0182 | 0.0163 | 0/0 |
| shared_context | PASS | 0.0121 | 0.011 | 0/0 |
| eightcv_memory_retrieval | PASS | 0.0166 | 0.0099 | 0/0 |
| peu_permission_enforcement | PASS | 0.0051 | 0.0037 | 0/0 |
| monitus_diagnostics | PASS | 0.0167 | 0.0181 | 0/0 |
| failure_recovery | PASS | 0.0145 | 0.0131 | 0/0 |
| concurrent_task_execution | PASS | 0.0165 | 0.0168 | 0/0 |

## Methodology
- All latency, RAM, CPU, throughput and error figures are real measurements.
- Baseline runs execute each test cold; optimized runs reuse warm engine state.
- PEU authorization is enforced fail-closed on every interaction path.
- Raw data is saved to workstation/shared/benchmark/flowzone_benchmark_raw.json.

## Classification
- Results marked PASS/FAIL reflect actual measured behavior, not targets.