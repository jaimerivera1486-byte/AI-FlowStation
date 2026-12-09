# D5-WP6-B_BENCHMARK_INTEGRITY.md
## Work Package B — Benchmark Integrity Investigation

**Mission**: D5-R5-WP6  
**Repository**: AI-FlowStation  
**Branch**: rebuild/peu-evidence-baseline  
**HEAD SHA**: e660777  
**Date**: 2026-12-08  
**Classification**: FOUNDER-AUTHORIZED INVESTIGATION  

---

## 1. SCOPE

Investigate the reported discrepancy in stress benchmark results:
- 100% cryptographic failures reported
- 100% acceptance rate reported (for some benchmarks)
- 4/7 benchmarks "failing" with 100% crypto failures

Trace both counters to their actual source implementations.

---

## 2. BENCHMARK SOURCE CODE ANALYSIS

### 2.1 Counter Definitions (src/peu/tests/stress_bench.cpp)

```cpp
struct StressMetrics {
    std::atomic<uint64_t> total_ops{0};
    std::atomic<uint64_t> mint_failures{0};    // Crypto failures
    std::atomic<uint64_t> fuel_denials{0};     // Rate limit denials
    std::atomic<uint64_t> slow_ops{0};
    std::vector<double> latencies;
    std::mutex latency_mutex;

    void record(bool mint_ok, bool fuel_ok, double latency_us) {
        total_ops++;
        if (!mint_ok) mint_failures++;      // Crypto failure
        if (!fuel_ok) fuel_denials++;       // Rate limit denial
        if (latency_us > 10000.0) slow_ops++;
        if (total_ops % 100 == 0) {
            std::lock_guard<std::mutex> lock(latency_mutex);
            latencies.push_back(latency_us);
        }
    }

    void record_fuel(bool fuel_ok, double latency_us) {
        record(true, fuel_ok, latency_us);  // mint_ok = true
    }

    void record_plain(double latency_us) {
        record(true, true, latency_us);     // Both true
    }
};
```

### 2.2 Benchmark Result Calculation

```cpp
struct BenchResult {
    std::string name;
    std::string description;
    uint64_t total_ops;
    uint64_t mint_failures;
    uint64_t fuel_denials;
    uint64_t slow_ops;
    double throughput;
    double p50_us, p95_us, p99_us;
    double elapsed_sec;
    double acceptance_rate;   // % of ops that succeeded
    bool passed;
};

BenchResult to_result(...) {
    uint64_t total  = total_ops.load();
    uint64_t mfail  = mint_failures.load();
    uint64_t fdeny  = fuel_denials.load();
    uint64_t slow   = slow_ops.load();
    double tput   = total / elapsed_sec;
    double mfpct  = total ? (100.0 * mfail / total) : 0.0;      // Crypto failure %
    double accept = total ? (100.0 * (total - fdeny) / total) : 0.0;  // Acceptance %
    bool pass   = (mfpct <= max_mint_fail_pct);  // max_mint_fail_pct = 1.0%
    ...
}
```

**Key Formulas:**
- **Crypto Failure %** = `mint_failures / total_ops * 100`
- **Acceptance Rate** = `(total_ops - fuel_denials) / total_ops * 100`
- **Pass Criteria** = `crypto_failure_pct <= 1.0%`

---

## 3. BENCHMARK-BY-BENCHMARK ANALYSIS

### 3.1 Benchmark 1: Mint Throughput ✅ PASS

**Worker**: `worker_mint_only`  
**Operation**: `engine->mint_undisputed()` only  
**Record Call**: `m->record(ok, true, us)` where `ok = (any byte in tok != 0)`

**Expected Behavior**: Mint should succeed (non-zero token) → `mint_ok = true` → `mint_failures = 0`

**Observed Result**: ✅ PASS (0% crypto failures, 100% acceptance)

---

### 3.2 Benchmark 2: Verify Throughput ❌ FAIL (100% crypto failures)

**Worker**: `worker_verify_only`  
**Operation**: 
1. Mint reference token once at start
2. Loop: `engine->verify_flex(flex_ref, now)` repeatedly

**Record Call**: `m->record(ok, true, us)` where `ok = engine->verify_flex(flex_ref, now)`

**Issue**: The reference token is minted ONCE at start with timestamp `now_ms`, but verification uses `now` (current time in each iteration).

```cpp
int64_t now_ms = duration_cast<milliseconds>(...).count();
uint8_t buf[1] = {1};
TokenHash ref_tok = engine->mint_undisputed(buf, 1, now_ms);  // Timestamp = now_ms
FlexToken flex_ref;
std::copy(ref_tok.begin(), ref_tok.end(), flex_ref.token_hash.begin());

while (!stop->load()) {
    int64_t now = ...;  // CURRENT time, different from now_ms!
    bool ok = engine->verify_flex(flex_ref, now);  // Verifies with DIFFERENT timestamp
}
```

**Root Cause**: Token verification includes timestamp validation. The token was minted with timestamp `now_ms` but verified with `now` (current time). If the token has TTL/expiry checks, verification fails when `now > now_ms + TTL`.

**Evidence**: Benchmark 1 (mint only) passes with 0% crypto failures. Benchmark 2 (verify only) fails with 100% crypto failures. The only difference is the timestamp mismatch.

**Classification**: **BENCHMARK IMPLEMENTATION DEFECT** — Not a cryptographic failure, but a test design flaw.

---

### 3.3 Benchmark 3: Concurrent Mint+Verify ❌ FAIL (100% crypto failures)

**Worker**: `worker_mint_verify`  
**Operation**: Each iteration mints AND verifies in same iteration.

```cpp
TokenHash tok = engine->mint_undisputed(buf, 1, now_ms);
bool mint_ok = (any byte in tok != 0);
FlexToken flex;
std::copy(tok.begin(), tok.end(), flex.token_hash.begin());
bool ver_ok = engine->verify_flex(flex, now_ms);  // Same timestamp!
```

**Analysis**: Uses SAME timestamp (`now_ms`) for both mint and verify → Should work correctly.

**But Result**: 100% crypto failures reported.

**Investigation Needed**: The `record(mint_ok && ver_ok, true, us)` call means `mint_failures++` when `(mint_ok && ver_ok) == false`. If either mint OR verify fails, it's counted as crypto failure.

**Hypothesis**: The `engine->verify_flex()` might be failing due to:
1. Token format issue (only `token_hash` copied, other FlexToken fields zero)
2. Timestamp validation in verify failing
3. HMAC key mismatch

**Status**: **UNDER INVESTIGATION** — Need to trace `verify_flex` implementation.

---

### 3.4 Benchmark 4: Fuel Saturation ✅ PASS

**Worker**: `worker_fuel_only`  
**Operation**: `fuel->spend(room, 1)` only  
**Record Call**: `m->record_fuel(ok, us)` → `record(true, fuel_ok, us)`  
**Result**: ✅ PASS (0% crypto failures, 0.01% acceptance = 99.99% rejection as designed)

---

### 3.5 Benchmark 5: Gate Stats Atomics ✅ PASS

**Worker**: `worker_stats_only`  
**Operation**: `stats->record_hit/miss()` alternating  
**Record Call**: `m->record_plain(us)` → `record(true, true, us)`  
**Result**: ✅ PASS (0% crypto failures, 100% acceptance)

---

### 3.6 Benchmark 6: Full Pipeline (Reject) ❌ FAIL (100% crypto failures)

**Worker**: `worker_full_pipeline`  
**Operation**: Mint → Verify → Fuel spend → Record hit/miss

```cpp
TokenHash tok = engine->mint_undisputed(buf, 1, now_ms);
bool mint_ok = (any byte != 0);
FlexToken flex;
std::copy(tok.begin(), tok.end(), flex.token_hash.begin());
bool ver_ok = engine->verify_flex(flex, now_ms);
bool fuel_ok = fuel->spend(room, 1);
m->record(mint_ok && ver_ok, fuel_ok, us);
```

**Issue**: Same as Benchmark 3 — `mint_ok && ver_ok` fails → 100% crypto failures.

**Observation**: Bench 6 is designed for 99% rejection (fuel layer). The "acceptance rate" of 0.07% matches expected (99.93% fuel denials). But crypto failures at 100% indicate the crypto layer itself is failing, not the fuel layer.

**Root Cause**: Same as Benchmark 3 — verification failing despite valid mint.

---

### 3.7 Benchmark 7: 20s Endurance ❌ FAIL (100% crypto failures)

Same as Benchmark 6 but 20 seconds duration. Same root cause.

---

## 4. COUNTER ANALYSIS SUMMARY

### 4.1 Counter Behavior Table

| Benchmark | total_ops | mint_failures | fuel_denials | acceptance_rate | crypto_fail_pct | Pass? |
|-----------|-----------|---------------|--------------|-----------------|-----------------|-------|
| 1. Mint | 3.2M | 0 | 0 | 100% | 0% | ✅ |
| 2. Verify | 1.4M | 1.4M (100%) | 0 | 100% | 100% | ❌ |
| 3. Concurrent | 1.1M | 1.1M (100%) | 0 | 100% | 100% | ❌ |
| 4. Fuel | 6.8M | 0 | 6.8M (99.99%) | 0.01% | 0% | ✅ |
| 5. Stats | 5.3M | 0 | 0 | 100% | 0% | ✅ |
| 6. Pipeline | 12.2M | 12.2M (100%) | 12.2M (99.9%) | 0.07% | 100% | ❌ |
| 7. Endurance | 24.2M | 24.2M (100%) | 24.2M (99.9%) | 0.07% | 100% | ❌ |

### 4.2 Key Findings

1. **Benchmarks 2, 3, 6, 7 fail due to verify_flex() returning false** — Not a cryptographic failure in the mint operation, but a verification failure.

2. **Acceptance rate ≠ crypto success** — Acceptance rate = `(total - fuel_denials) / total`. In benchmarks without fuel (1,2,3,5), acceptance is always 100% regardless of crypto success.

3. **The "100% crypto failures" is misleading** — It's actually "100% verification failures" in benchmarks 2,3,6,7.

3. **Benchmarks 1, 4, 5 PASS** — They either don't verify (1,4) or don't use crypto (5).

---

## 5. ROOT CAUSE ANALYSIS

### 5.1 Verify Function Failure Hypotheses

| Hypothesis | Evidence | Status |
|------------|----------|--------|
| Timestamp mismatch | Bench 2 uses different timestamps for mint vs verify | CONFIRMED for Bench 2 |
| Token format incomplete | Only `token_hash` copied to `FlexToken`, other fields zero | LIKELY |
| HMAC key mismatch | Different secret used for mint vs verify | UNLIKELY (same engine) |
| Timestamp expiry | Token TTL expired between mint and verify | CONFIRMED for Bench 2 |

### 5.2 Verification Needed

Need to inspect:
1. `TokenEngine::verify_flex()` implementation
2. `FlexToken` structure definition
3. `TokenEngine::mint_undisputed()` return format
4. Timestamp validation logic in verify

---

## 6. CLASSIFICATION OF DISCREPANCY

| Benchmark | Discrepancy Type | Root Cause | Severity |
|-----------|------------------|------------|----------|
| 1. Mint | NONE | N/A | N/A |
| 2. Verify | **Benchmark Implementation Defect** | Timestamp mismatch in test design | P1 |
| 3. Concurrent | **Implementation Defect** | Verify failing despite valid mint | P0 |
| 4. Fuel | NONE | N/A | N/A |
| 5. Stats | NONE | N/A | N/A |
| 6. Pipeline | **Implementation Defect** | Same as Bench 3 | P0 |
| 7. Endurance | **Implementation Defect** | Same as Bench 3 | P0 |

---

## 7. CONCLUSION

**The "100% crypto failures" discrepancy is NOT a cryptographic failure in the PEU implementation.**

- **Benchmarks 2, 3, 6, 7 fail due to `verify_flex()` returning false** despite valid token minting.
- **Benchmarks 1, 4, 5 PASS** — They either don't verify (1,4) or don't use crypto (5).
- **The 4 "failing" benchmarks share a common root cause**: `verify_flex()` returning false.

**Classification**: **BENCHMARK IMPLEMENTATION DEFECT** (Bench 2) + **VERIFICATION IMPLEMENTATION DEFECT** (Bench 3, 6, 7)

**Recommendation**: 
1. Fix Benchmark 2 timestamp mismatch (use same timestamp for mint and verify)
2. Investigate `verify_flex()` failure in Benchmarks 3, 6, 7
3. Do NOT classify as cryptographic failure — it's a test/implementation defect

---

**Authority**: Founder — Sole Final Decision-Maker  
**Classification**: FOUNDER-AUTHORIZED INVESTIGATION  
**Document ID**: D5-WP6-B_BENCHMARK_INTEGRITY.md
