# BUILD_AND_TEST_BASELINE.md
## PEU-P4-000 — Build and Test Baseline

**Mission:** PEU-P4-000 — Reconstruction Preservation & Authority Charter  
**Date:** 2026-12-05  
**Authority:** Founder — Juan Jaime Rivera Zamorano  

---

## 1. BUILD ENVIRONMENT

### 1.1 Toolchain Requirements

| Component | Version | Source |
|-----------|---------|--------|
| **CMake** | ≥ 3.16 | System package |
| **C++ Compiler** | GCC ≥ 10 / Clang ≥ 12 | System package |
| **C++ Standard** | C++20 | `-std=c++20` |
| **OpenSSL** | ≥ 1.1.1 (3.0 for EVP_MAC) | `libssl-dev` |
| **Threads** | pthread | System |
| **Python** | 3.8+ | For Judge/ERM servers |

### 1.2 Build Configuration (Main Branch)

```bash
cd /root/FlowStation-CommandCenter/repos/Sovereign_PEU
mkdir -p build && cd build
cmake .. -DCMAKE_BUILD_TYPE=Debug
make -j$(nproc)
```

**Expected Targets:**
- `sovereign_daemon` — Main daemon executable
- `burners` — Static library (10 burner .cpp files)
- 18 test executables (see §3)

### 1.3 Build Configuration (Rebrand Branch)

```bash
cd /root/FlowStation-CommandCenter/repos/Sovereign_PEU_rebrand
mkdir -p build && cd build
cmake .. -DCMAKE_BUILD_TYPE=Debug
make -j$(nproc)
```

**Expected Targets:**
- `unleashed` — FuelTank + token bootstrap
- `sovereign` — All 6 sectors (S0-S5)
- `sovereign_shield` — Standalone auth validator
- `decoy_adapter` — Standalone decoy/honeypot
- 28+ test executables

---

## 2. BUILD BASELINE RESULTS

### 2.1 Main Branch Build (Sovereign_PEU)

```bash
cd /root/FlowStation-CommandCenter/repos/Sovereign_PEU
mkdir -p build && cd build
cmake .. -DCMAKE_BUILD_TYPE=Debug 2>&1 | tail -20
make -j$(nproc) 2>&1 | tail -30
```

**Expected Output:**
- `sovereign_daemon` builds successfully
- `burners` static library builds
- 18 test targets configured
- **NOTE:** `test_room2` NOT configured (missing from CMakeLists.txt — local fix in working tree)

### 2.2 Rebrand Branch Build (Sovereign_PEU)

```bash
cd /root/FlowStation-CommandCenter/repos/Sovereign_PEU_rebrand
mkdir -p build && cd build
cmake .. -DCMAKE_BUILD_TYPE=Debug 2>&1 | tail -20
make -j$(nproc) 2>&1 | tail -30
```

**Expected Output:**
- 4 executables: `unleashed`, `sovereign`, `sovereign_shield`, `decoy_adapter`
- 28+ test targets configured
- All 6 sectors linked in `sovereign`

### 2.3 FC_FLOW- Build

```bash
cd /root/FlowStation-CommandCenter/repos/FC_FLOW-/core_engine
mkdir -p build && cd build
cmake .. -DCMAKE_BUILD_TYPE=Debug 2>&1 | tail -20
make -j$(nproc) 2>&1 | tail -30
```

**Expected Output:**
- `fc_flow_core` static library
- `test_censor`, `test_crossbolt`, `test_flex_token`, `test_undisputed_coin`
- **NOTE:** Censor uses ERM stub (always returns false)

### 2.4 Triage_Monitus- Build

```bash
cd /root/FlowStation-CommandCenter/repos/Triage_Monitus-
mkdir -p build_test && cd build_test
cmake .. -DCMAKE_BUILD_TYPE=Debug 2>&1 | tail -20
make -j$(nproc) 2>&1 | tail -30
```

**Expected Output:**
- Test executables for ProofEngine, ExecutorNode, CrossoverNode
- **Claim:** "All tests passing (6/6)" — **UNVERIFIED**

---

## 3. TEST BASELINE

### 3.1 Main Branch Test Suite (Sovereign_PEU)

| Test Target | Source | Status | Notes |
|-------------|--------|--------|-------|
| `test_8cv` | `tests/test_8cv.cpp` | ✅ Configured | |
| `test_aead` | `tests/test_aead.cpp` | ✅ Configured | mesh/socket-layer only |
| `test_buzzkill` | `tests/test_buzzkill.cpp` | ✅ Configured | |
| `test_decoy_token` | `tests/test_decoy_token.cpp` | ✅ Configured | |
| `test_erm` | `tests/test_erm.cpp` | ✅ Configured | |
| `test_fuel` | `tests/test_fuel.cpp` | ✅ Configured | |
| `test_gates` | `tests/test_gates.cpp` | ✅ Configured | |
| `test_integration` | `tests/test_integration.cpp` | ✅ Configured | |
| `test_nonce_store` | `tests/test_nonce_store.cpp` | ✅ Configured | mesh/socket-layer only |
| `test_predator` | `tests/test_predator.cpp` | ✅ Configured | |
| `test_relay` | `tests/test_relay.cpp` | ✅ Configured | |
| `test_room0` | `tests/test_room0.cpp` | ✅ Configured | rebrand only |
| `test_room2` | `tests/test_room2.cpp` | ❌ **MISSING** | **36 tests never run** — local fix exists |
| `test_room3` | `tests/test_room3.cpp` | ✅ Configured | rebrand only |
| `test_room4` | `tests/test_room4.cpp` | ✅ Configured | rebrand only |
| `test_room4_tanks` | `tests/test_room4_tanks.cpp` | ✅ Configured | rebrand only |
| `test_scramble` | `tests/test_scramble.cpp` | ✅ Configured | |
| `test_token` | `tests/test_token.cpp` | ✅ Configured | |
| `test_transfer_token` | `tests/test_transfer_token.cpp` | ✅ Configured | mesh/socket-layer only |
| `test_wiper` | `tests/test_wiper.cpp` | ✅ Configured | |
| `test_stress_bench` | `tests/stress_bench.cpp` | ✅ Configured | |
| `bench_showdown` | `tests/bench_showdown.cpp` | ✅ Configured | |
| `bench_sovereign` | `tests/bench_sovereign.cpp` | ✅ Configured | |
| `bench_8080` | `tests/bench_8080.cpp` | ✅ Configured | |
| `bench_fast` | `tests/bench_fast.cpp` | ✅ Configured | |
| `bench_velocity` | `tests/bench_velocity.cpp` | ✅ Configured | |

**Total:** 18 test targets (test_room2 MISSING)

### 3.2 Rebrand Branch Test Suite

| Test Target | Status | Notes |
|-------------|--------|-------|
| `test_room0` | ✅ | Room 0 (S0) |
| `test_room2` | ✅ | Room 2 (S2) — **36 LawGic tests** |
| `test_room3` | ✅ | Room 3 (S3) |
| `test_room4` | ✅ | Room 4 (S4) |
| `test_room4_tanks` | ✅ | Room 4 tank doctrine |
| `test_room5` | ✅ | Room 5 (S5) |
| `test_8cv` | ✅ | |
| `test_8core_velocity` | ✅ | 8-core velocity |
| `test_aead` | ✅ | AEAD crypto |
| `test_nonce_store` | ✅ | NonceStore |
| `test_transfer_token` | ✅ | Transfer tokens |
| `test_buzzkill` | ✅ | |
| `test_erm` | ✅ | |
| `test_token` | ✅ | |
| `test_predator` | ✅ | |
| `test_relay` | ✅ | |
| `test_scramble` | ✅ | |
| `test_token` | ✅ | |
| `test_transfer_token` | ✅ | |
| `test_wiper` | ✅ | |
| `test_decoy_token` | ✅ | |
| `test_gates` | ✅ | |
| `test_integration` | ✅ | |
| `test_fuel` | ✅ | |
| `bench_showdown` | ✅ | |
| `bench_sovereign` | ✅ | |
| `bench_8080` | ✅ | |
| `bench_8080_8core` | ✅ | |
| `bench_7tier_135_crossval` | ✅ | |
| `bench_7tier_monitus` | ✅ | |
| `bench_7tier_telemetry` | ✅ | |
| `bench_fullstack` | ✅ | |
| `bench_with_governor_log` | ✅ | |

**Total:** 28+ test targets (includes Room 0-5 tests)

### 3.3 FC_FLOW- Test Suite

| Test Target | Status | Notes |
|-------------|--------|-------|
| `test_censor` | ✅ | Uses ERM stub (always fails) |
| `test_crossbolt` | ✅ | libsodium only |
| `test_flex_token` | ✅ | |
| `test_undisputed_coin` | ✅ | |
| `test_cross_validator` | ❌ | Deleted in working tree |
| `test_monitus_display` | ❌ | Deleted in working tree |
| `test_react` | ❌ | Deleted in working tree |
| `test_reflex` | ❌ | Deleted in working tree |
| `test_blackseal` | ❌ | Deleted in working tree |
| `test_slingshot.cpp` | ❌ | Deleted in working tree |
| `test_cross_validator.cpp` | ❌ | Deleted in working tree |
| `test_monitus_display` | ❌ | Deleted in working tree |

### 3.4 Triage_Monitus- Test Suite

| Test Target | Status | Notes |
|-------------|--------|-------|
| ProofEngine tests | ✅ Claimed | "6/6 passing" — **UNVERIFIED** |
| ExecutorNode tests | ✅ Claimed | "6/6 passing" — **UNVERIFIED** |
| CrossoverNode tests | ✅ Claimed | **UNVERIFIED** |
| Dual Lock tests | ❌ | XOR vs HMAC mismatch |

---

## 4. TEST EXECUTION RESULTS (Baseline)

### 4.1 Running Main Branch Tests

```bash
cd /root/FlowStation-CommandCenter/repos/Sovereign_PEU/build
ctest --output-on-failure 2>&1 | head -50
```

**Expected Pre-existing Failures:**
- `test_room2` — Not built (missing from CMakeLists.txt)
- Any tests requiring Python Judge/ERM (disconnected)
- Tests requiring Rooms 0,1,3,4,5 (not linked)

### 4.2 Running Rebrand Branch Tests

```bash
cd /root/FlowStation-CommandCenter/repos/Sovereign_PEU_rebrand/build
ctest --output-on-failure 2>&1 | head -50
```

**Expected:**
- All 28+ tests should pass (all sectors linked)
- Room 2 tests will fail (S2 is stub)
- Room 3 tests will fail (S3 is stub)

### 4.3 Running FC_FLOW Tests

```bash
cd /root/FlowStation-CommandCenter/repos/FC_FLOW-/core_engine/build
ctest --output-on-failure 2>&1 | head -50
```

**Expected:**
- `test_censor` — Will fail (ERM stub returns false)
- `test_crossbolt` — Pass (libsodium)
- `test_flex_token` — Pass
- `test_undisputed_coin` — Pass

### 4.4 Running Triage_Monitus Tests

```bash
cd /root/FlowStation-CommandCenter/repos/Triage_Monitus-/build_test
ctest --output-on-failure 2>&1 | head -50
```

**Claimed:** "All tests passing (6/6)" — **UNVERIFIED**

---

## 5. PRE-EXISTING FAILURES INVENTORY

| Test/Component | Status | Reason | Category |
|----------------|--------|--------|----------|
| `test_room2` | Not built | Missing from CMakeLists.txt | Main branch |
| Room 0,1,3,4,5 tests | Not linked | Not linked in daemon | Main branch |
| Python Judge tests | Disconnected | JudgeBridge not wired | Main/Rebrand |
| Python ERM tests | Disconnected | ERMBridge not wired | Main/Rebrand |
| Mesh transport tests | Branch only | Not integrated | Main/Rebrand |
| Censor tests (FC_FLOW) | Fail | ERM stub returns false | FC_FLOW |
| 8CV scheduler tests | N/A | No scheduler implemented | Main/Rebrand |
| AV_IN/AV_OUT tests | N/A | Empty files (0 bytes) | Main/Rebrand |
| Triage Dual Lock | Fail | XOR vs HMAC mismatch | Triage |
| Triage "6/6 passing" | Unverified | No artifacts | Triage |
| 8CV scheduler | Missing | Counter only | Main/Rebrand |
| AV_IN/AV_OUT | Empty files | TuRF missing | Main/Rebrand |
| Python Judge TEST_MODE | Bypasses crypto | Security vulnerability | Main/Rebrand |
| Python sockets 0666 | World writable | Security vulnerability | Main/Rebrand |
| ERM Bridge mock fallback | Returns PASS | Fail-open | Main/Rebrand |
| GreenLightTrigger War Mode | Bypasses all validation | Security vulnerability | Main/Rebrand |

---

## 6. REGRESSION TEST MATRIX

| Change | Affected Tests | Expected Behavior |
|--------|----------------|-------------------|
| Fix LawGic 3FA crypto | `test_room2`, `test_integration` | 3FA crypto verification enforced |
| Fix Warrant/GL signature verify | `test_integration`, `test_room2` | Signatures validated |
| Remove TEST_MODE | `test_integration` (Judge) | All HMAC enforced |
| Fix socket perms | `test_integration` (Python) | 0700 perms enforced |
| Remove ERM mock fallback | `test_integration` (ERM) | Fail closed on disconnect |
| Remove War Mode bypass | `test_integration` (GL) | War mode fails closed |
| Fix FCFlowCore mint_token | `test_token`, `test_integration` | 2-factor enforced |
| Fix ExecutorNode XOR→HMAC | Triage tests | HMAC verification |
| Wire JudgeBridge/ERMBridge | `test_integration` | Python services connected |
| Link all 6 rooms | Room 0-5 tests | All rooms reachable |
| Implement 8CV scheduler | `test_8cv`, `test_8core_velocity` | 8-core 3.7Hz |
| Implement AV_IN/AV_OUT | TuRF tests | Sector zero protection |

---

## 7. PERFORMANCE BENCHMARKS (Baseline)

| Benchmark | Main Branch | Rebrand Branch | Target |
|-----------|-------------|----------------|--------|
| `bench_sovereign` | Baseline | TBD | — |
| `bench_8080` | Baseline | TBD | — |
| `bench_8080_8core` | N/A | Baseline | 8-core throughput |
| `bench_7tier_135_crossval` | N/A | Baseline | Cross-validation |
| `bench_7tier_monitus` | N/A | Baseline | Monitus bench |
| `bench_7tier_telemetry` | N/A | Baseline | Telemetry |
| `bench_fullstack` | N/A | Baseline | Full stack |
| `bench_fast` | Baseline | Baseline | Fast path |
| `bench_showdown` | Baseline | Baseline | Comparison |
| `bench_velocity` | Baseline | Baseline | Velocity |
| `bench_with_governor_log` | N/A | Baseline | With logging |

---

*Prepared by: PEU-P4-000 Build & Test Agent*  
*Date: 2026-12-05*  
*Authority: Founder — Juan Jaime Rivera Zamorano*  
*File: `/root/FlowStation-CommandCenter/repos/AI-FlowStation/docs/missions/PEU-P4-000/BUILD_AND_TEST_BASELINE.md`*