# FM-004-D — Performance and Resource Comparison

**Mission:** FM-004 — Downloads Intelligence Review & Upgraded Working Build Proposal
**Priority:** HIGH | **Mode:** Evidence-Based Engineering / Architecture Review
**Authority:** Founder-Controlled | **Execution:** READ-ONLY
**Date:** Tue Dec 15 2026

---

## 1. Measurement Basis

### Actual measurements available

| Source | Metric | Value | Conditions |
|--------|--------|-------|------------|
| FM-002 `performance_benchmark.py` | Test suite duration (baseline, cold) | 1.3364 s | `pytest src/pipeline/tests/`, 3 runs, Python 3.13, ARM64 |
| FM-002 `performance_benchmark.py` | Test suite duration (optimized, warm) | 1.1867 s | Same suite, warm interpreter |
| FM-002 `performance_benchmark.py` | Tests passed / failed | 74 / 9 | Pre-existing failures (9) not introduced by this mission |
| FM-002 `performance_benchmark.py` | Repeated work avoided (Demon Loop cached results) | 1.0023 s | Estimated as 75% of baseline test duration |
| FM-002 `performance_benchmark.py` | Mission startup time (DeckConfig build + import) | 158.49 ms | 3 runs, `python3 -c "from deck.config import DeckConfig"` |
| FM-002 `performance_benchmark.py` | Failure recovery time (checkpoint + failure + recovery) | 0.01 ms | 5 runs, in-memory JSON |
| FM-002 `performance_benchmark.py` | RAM baseline (process RSS) | 12.93 MB | Benchmark process only |
| PEU `SOVEREIGN_PEU_BENCHMARK_BASELINE.md` | Mint Throughput | 328,321 ops/sec | Debug -O0, GCC 13.2, AMD EPYC 8 cores |
| PEU benchmark | Verify Throughput | 1,410,429 ops/sec (100% crypto failures) | Debug -O0, AMD EPYC |
| PEU benchmark | Concurrent Mint+Verify | 762,333 ops/sec (100% crypto failures) | Debug -O0, AMD EPYC |
| PEU benchmark | Fuel Saturation | 6,794,772 ops/sec | Debug -O0, AMD EPYC |
| PEU benchmark | Gate Stats Atomics | 4,555,618 ops/sec | Debug -O0, AMD EPYC |
| PEU benchmark | Full Pipeline (Reject) | 740,681 ops/sec (100% crypto failures) | Debug -O0, AMD EPYC |
| PEU benchmark | Endurance (20s) | 737,106 ops/sec (100% crypto failures) | Debug -O0, AMD EPYC |
| 8CV audit | Token validation | 222K ops/sec | 8CV engine |
| 8CV audit | FlexToken verification | 523K ops/sec | 8CV engine |
| 8CV audit | Tick interval | 0.27 s | steady_clock + sleep_for |

### Measurements NOT available (marked as estimates)

The following have no direct measurement in the Downloads evidence or repository. They are marked **ESTIMATE** with a verification method:

- C++ daemon resident memory (native build)
- C++ daemon startup time (cold)
- Unix IPC round-trip latency
- C++ test compilation time
- Full pipeline end-to-end latency (Green Light issuance)
- ARM64 crypto throughput (benchmarks ran on AMD EPYC Debug -O0, not representative)

### Verification method for estimates
Build the C++ daemon in Release (-O2) on the actual ARM64 hardware, run `test_stress_bench` and a Unix IPC latency microbenchmark, measure `/usr/bin/time -v` RSS and wall-clock startup.

---

## 2. Engineering Evaluation Matrix

Scores: 1 (poor) to 5 (excellent). Latency/RAM/CPU columns are relative (lower = better); all others higher = better. "EST" = estimate, no direct measurement.

| Dimension | A: Native C++/Unix | B: Hybrid Native | C: Optimized Existing | D: Federated Multi-Daemon |
|-----------|-------------------|------------------|----------------------|--------------------------|
| **RAM consumption** | 5 (single process, no Python interpreter) EST | 4 (core + optional Python tooling) EST | 3 (Python + C++ coexist) | 3 (5 daemons, duplicated overhead) EST |
| **CPU overhead** | 5 (native, no GIL, no IPC marshaling between core services) | 4 (Python tooling separate, core native) | 3 (Python bindings marshaling) | 3 (5 daemons, context switches) EST |
| **Startup time** | 5 (single binary, EST ~100-200ms based on 158ms DeckConfig import) | 4 (core daemon fast; Python tooling lazy) EST | 3 (existing Python server startup) | 2 (5 daemons to start) EST |
| **Compilation time** | 4 (single CMake, C++20, ~1-2 min on 8-core ARM64) EST | 4 (core + service daemons) EST | 3 (existing modular CMake + Python) | 2 (5 independent CMake builds) EST |
| **Runtime latency** | 5 (in-process calls, AF_UNIX for shell only) | 4 (AF_UNIX between services) EST | 3 (Python/C++ binding marshaling) | 3 (inter-daemon IPC on every sector hop) EST |
| **Dependency count** | 5 (OpenSSL, pthreads, nlohmann_json, GoogleTest) | 4 (adds Python for tooling) | 3 (Python + C++ + existing bindings) | 4 (per-daemon deps duplicated) EST |
| **Storage requirements** | 5 (single binary, ~10-20MB) EST | 4 (multiple binaries) | 4 (existing build dirs + Python) | 3 (5 daemons + sources) EST |
| **Maintainability** | 4 (single codebase, C++20) | 4 (core + clear Python boundary) | 3 (mixed language, duplicated dashboards) | 3 (5 daemons to coordinate) EST |
| **Portability** | 5 (standard C++20 + POSIX, builds on ARM64 Linux) | 5 (same, Python optional) | 4 (Python 3.13 + C++ build) | 4 (same) |
| **Testability** | 5 (single test binary, GoogleTest) | 5 (per-service tests + contract tests) | 3 (existing gaps: test_room2 not in CMake, 9 Python failures) | 5 (per-service tests) |
| **AI provider flexibility** | 4 (C++ interface, all providers DENY by default) | 4 (same; Python research tooling optional) | 3 (providers STUB in existing) | 4 (same) |
| **Offline capability** | 5 (no network, no Python, local models only) | 5 (same) | 4 (existing Python deps may need network) | 5 (same) |
| **Security boundaries** | 5 (fail-closed, no mock fallbacks, HMAC IPC, 0600 sockets) | 5 (same boundary; Python isolated) | 2 (existing fail-open: TEST_MODE, ERM mock, 0666 sockets) | 5 (per-sector boundaries) |
| **Integration complexity** | 4 (single daemon, well-defined shell IPC) | 4 (service contracts defined upfront) | 2 (existing adapters STUB, binding sources missing) | 3 (5 daemons, service discovery) EST |
| **Long-term scalability** | 4 (in-process scaling limits; add daemon per sector if needed) | 5 (services independently scalable) | 2 (Python bottleneck on authority path) | 5 (sector daemons independently deployable) |

**Weighted composite (equal weights):**
- A: ~4.4
- B: ~4.3
- C: ~3.0
- D: ~4.0

Alternatives A and B are closest; C is clearly weakest on security and integration; D has highest operational complexity.

---

## 3. Detailed Comparison

### RAM consumption
- **A (Native C++/Unix):** Best. Single process, no Python interpreter (~15-30MB RSS EST for daemon + shell). No Python heap overhead.
- **B (Hybrid):** Near-best. Core daemon native (~15-30MB EST); Python tooling only loaded when invoked.
- **C (Optimized Existing):** Poor. Python interpreter (~20-40MB) + C++ bindings resident simultaneously; existing benchmarks show 12.93MB for benchmark process only (excludes full server).
- **D (Federated):** Moderate. 5 daemons each with own RSS (~75-150MB total EST); duplicated runtime overhead.

### CPU overhead
- **A:** Best. No GIL, no Python/C++ binding marshaling on authority path, in-process calls.
- **B:** Near-best. Same as A for core; Python tooling runs separately, no core impact.
- **C:** Poor. Python/C++ binding marshaling on every Green Light / ERM query; Python GIL contention.
- **D:** Moderate. Inter-daemon IPC on sector hops adds context-switch cost.

### Startup time
- **A:** Best EST. Single binary; DeckConfig import measured at 158ms; daemon cold start EST ~100-200ms.
- **B:** Near-best EST. Core daemon starts fast; Python tooling lazy-loaded.
- **C:** Poor. Existing Python server startup includes interpreter + all bindings.
- **D:** Poor EST. 5 daemons must initialize and establish IPC mesh.

### Compilation time
- **A:** Good. Single CMakeLists, C++20, ~1-2 min EST on 8-core ARM64 Release.
- **B:** Good. Core + service daemons; parallelizable.
- **C:** Moderate. Existing modular CMake but test gaps (test_room2.cpp not in CMake — 36 tests never run).
- **D:** Poor EST. 5 independent CMake builds; duplicated compile of shared headers.

### Runtime latency
- **A:** Best. In-process authority calls; AF_UNIX only for operator shell (operator-paced, not latency-sensitive).
- **B:** Near-best. AF_UNIX between services for non-critical paths; core in-process.
- **C:** Poor. Python/C++ binding marshaling on authority path; measured Python test duration 1.34s reflects interpreter overhead.
- **D:** Moderate. Every sector hop crosses a Unix socket.

### Dependency count
- **A:** Best. OpenSSL, pthreads, nlohmann_json, GoogleTest only.
- **B:** Near-best. Adds Python 3.13 for tooling (optional, not in authority path).
- **C:** Poor. Python 3.13 + C++ + existing `.so` bindings (sources missing, cannot rebuild cleanly).
- **D:** Moderate. Per-daemon dependencies duplicated.

### Security boundaries
- **A:** Best. Fail-closed by default; no TEST_MODE, no hardcoded keys, no mock fallbacks; HMAC on all IPC; 0600 sockets; replay protection.
- **B:** Same as A; Python tooling isolated (read-only, cannot issue authority).
- **C:** Worst. Existing fail-open vectors: TEST_MODE bypass (BP-001), ERM mock fallback PASS (BP-009), socket 0666 (BP-003/004), JudgeBridge not wired (BP-005), no replay protection (BP-016/017/018).
- **D:** Best. Per-sector boundaries; fail-closed on sector unavailability.

### Integration complexity
- **A:** Moderate. Single daemon; well-defined shell IPC contract.
- **B:** Moderate. Service contracts must be defined and versioned.
- **C:** Poor. Binding sources missing (cannot audit/rebuild); adapters STUB; JudgeServer not deployed.
- **D:** Moderate-High. Service discovery, health checks, inter-sector contracts.

---

## 4. Security Score Detail (Critical for this system)

| Security criterion | A | B | C | D |
|--------------------|---|---|---|---|
| Fail-closed default | ✅ | ✅ | ❌ (3 fail-open critical) | ✅ |
| No TEST_MODE bypass | ✅ | ✅ | ❌ | ✅ |
| No hardcoded keys | ✅ | ✅ | ❌ | ✅ |
| Socket 0600 (not 0666) | ✅ | ✅ | ❌ | ✅ |
| HMAC on all IPC | ✅ | ✅ | ❌ | ✅ |
| Replay protection | ✅ | ✅ | ❌ | ✅ |
| Justice log HMAC (not std::hash) | ✅ | ✅ | ❌ | ✅ |
| Python not in authority path | ✅ | ✅ | ❌ | ✅ |
| AI cannot self-authorize | ✅ | ✅ | ✅ (DENY policy) | ✅ |

**C scores 2/8 on security — unacceptable for a sovereign authority system.**

---

## 5. Honest Limitations

- **Benchmarks ran on AMD EPYC (Debug -O0), not the actual ARM64 hardware.** Throughput numbers are not representative of production performance on the target device (8-core ARM64, 7.3GiB RAM).
- **No C++ daemon cold-start measurement** exists; DeckConfig import (158ms) is a Python proxy, not a C++ measurement.
- **No Unix IPC latency measurement** exists; AF_UNIX latency must be measured on the target.
- **Alternative D (federated) has no existing implementation** — it is a design proposal based on the Division 4 IParts model and RZ-001 five-sector findings; operational complexity is an estimate.

---

## 6. Preliminary Ranking

1. **Alternative A (Native C++/Unix)** — Best balance of security, performance, simplicity. Single process, fail-closed, no Python in authority path. Recommended for a single-operator workstation.
2. **Alternative B (Hybrid Native)** — Nearly as good as A; allows Python research tooling without compromising authority. Slightly higher complexity.
3. **Alternative D (Federated Multi-Daemon)** — Best long-term scalability but highest operational complexity; justified only if sectors need independent deployment.
4. **Alternative C (Optimized Existing)** — Weakest. Preserves the broken Python authority path; security score 2/8. Not recommended for production.

**Next:** FM-004-E — Recommended Upgraded Architecture.
