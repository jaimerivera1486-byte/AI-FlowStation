# BUILD_TEST_AND_BENCHMARK_EVIDENCE_MATRIX.md
## PEU-P4-001 Build, Test and Benchmark Evidence Matrix
**Mission**: PEU-P4-001 — Sovereign PEU Architecture Identity & Functional Reconciliation  
**Date**: 2026-12-05  
**Authority**: Founder — Juan Jaime Rivera Zamorano  
**Classification**: FOUNDER-LEVEL ARCHITECTURE INTELLIGENCE  

---

## 1. BUILD ENVIRONMENT & TOOLCHAIN

### 1.1 Toolchain Requirements

| Component | Version | Source | Status |
|-----------|---------|--------|--------|
| **CMake** | ≥ 3.16 | System package | ✅ Available |
| **C++ Compiler** | GCC ≥ 10 / Clang ≥ 12 | System package | ✅ Available |
| **C++ Standard** | C++20 | `-std=c++20` | ✅ Configured |
| **OpenSSL** | ≥ 1.1.1 (3.0 for EVP_MAC) | `libssl-dev` | ✅ Available |
| **pthread** | System | `Threads` package | ✅ Available |
| **Python** | 3.8+ | For Judge/ERM servers | ✅ Available |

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
- 18 test executables (see §3.1)

### 2.3 Build Configuration (Rebrand Branch)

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
| `test_room2` | `tests/test_room2.cpp` | ❌ **MISSING** | **36 tests never run** |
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

**Total**: 18 test targets (test_room2 MISSING from CMakeLists.txt)

**Local Fix Available**: Working tree has `tests/CMakeLists.txt` modified to add `test_room2` target.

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
| `test_predator` | ✅ | |
| `test_relay` | ✅ | |
| `test_scramble` | ✅ | |
| `test_token` | ✅ | |
| `test_transfer_token` | ✅ | |
| `test_wiper` | ✅ | |
| `bench_showdown` | ✅ | |
| `bench_sovereign` | ✅ | |
| `bench_8080` | ✅ | |
| `bench_8080_8core` | ✅ | 8-core throughput |
| `bench_7tier_135_crossval` | ✅ | Cross-validation |
| `bench_7tier_monitus` | ✅ | Monitus bench |
| `bench_7tier_telemetry` | ✅ | Telemetry |
| `bench_fullstack` | ✅ | Full stack |
| `bench_with_governor_log` | ✅ | With logging |

**Total**: 28+ test targets (includes Room 0-5 tests)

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
| ExecutorNode tests | ✅ Claimed | **UNVERIFIED** — No artifacts found |
| CrossoverNode tests | ✅ Claimed | **UNVERIFIED** |
| Dual Lock tests | ❌ | XOR vs HMAC mismatch |

**Claimed**: "All tests passing (6/6)" — **UNVERIFIED** — No test artifacts found to verify.

---

## 4. BUILD BASELINE RESULTS

### 4.1 Main Branch Build (Sovereign_PEU)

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
- **NOTE**: `test_room2` NOT configured (missing from CMakeLists.txt)

### 4.2 Rebrand Branch Build (Sovereign_PEU)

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

### 4.3 FC_FLOW- Build

```bash
cd /root/FlowStation-CommandCenter/repos/FC_FLOW-/core_engine
mkdir -p build && cd build
cmake .. -DCMAKE_BUILD_TYPE=Debug 2>&1 | tail -20
make -j$(nproc) 2>&1 | tail -30
```

**Expected Output:**
- `fc_flow_core` static library
- `test_censor`, `test_crossbolt`, `test_flex_token`, `test_undisputed_coin`
- **NOTE**: Censor uses ERM stub (always returns false)

### 4.4 Triage_Monitus- Build

```bash
cd /root/FlowStation-CommandCenter/repos/Triage_Monitus-
mkdir -p build_test && cd build_test
cmake .. -DCMAKE_BUILD_TYPE=Debug 2>&1 | tail -20
make -j$(nproc) 2>&1 | tail -30
```

**Expected Output:**
- Test executables for ProofEngine, ExecutorNode, CrossoverNode
- **Claimed**: "All tests passing (6/6)" — **UNVERIFIED**

---

## 5. TEST EXECUTION BASELINE

### 5.1 Running Main Branch Tests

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

**Claimed**: "All tests passing (6/6)" — **UNVERIFIED** — No test artifacts found to verify.

---

## 5. TEST SCENARIOS COVERED

| Scenario | Main Branch | Rebrand Branch | FC_FLOW | Triage |
|----------|-------------|----------------|---------|--------|
| Valid 3FA authentication | ❌ Boolean only | ⚠️ Stub | N/A | ✅ HMAC |
| Invalid/expired certificate | ✅ Rejected | ⚠️ Stub | N/A | ⚠️ |
| Missing auth factor | ❌ Boolean only | ⚠️ Stub | N/A | ✅ HMAC |
| Unauthorized enforcement | ✅ Rejected | ⚠️ Stub | ✅ Denied | ⚠️ |
| Duplicate/replayed request | ❌ No replay | ⚠️ Stub | ❌ No replay | ❌ |
| Sector isolation (simulated) | ❌ Not linked | ✅ Sectors | ❌ Stub | N/A |
| Audit evidence | ⚠️ std::hash | ✅ Ring buffer | ❌ N/A | ❌ |
| Controlled recovery | ❌ Not implemented | ❌ Stub | ❌ N/A | ❌ |

---

## 6. REQUEST LIFECYCLE DISPLAY (Per Mission Requirement)

### 6.1 Valid Authentication + Authorized Enforcement
```
1. Client → Room 1 (3FA): TOTP + UndisputedCoin + FlexToken
2. Room 1 → Room 2 (LawGic): 3FA session established
3. Room 2 (LawGic): validate_3fa() [BOOLEAN ONLY] → issue_warrant() + issue_green_light()
4. GreenLightTrigger: on_green_light() → validate_green_light() [STRUCTURAL ONLY] → Buzzkill
5. Buzzkill: has_warrant() + has_green_light() [from ERM] → ZAP
6. ERM: mark_executed() → Judge receipt
7. Room 0: Audit trail complete
```

### 6.2 Invalid/Expired Certificate Rejection
```
1. Client → Room 1: Expired TOTP / Invalid UndisputedCoin / Expired FlexToken
2. Room 2 (LawGic): validate_3fa() → FALSE [boolean flags]
3. No warrant/GL issued → Request rejected at authorization
```

### 6.3 Missing Authentication Factor Rejection
```
1. Client → Room 1: TOTP + FlexToken (NO UndisputedCoin)
2. Room 2 (LawGic): validate_3fa() → s.undisputed_received = FALSE → FALSE
3. No warrant/GL issued → Enforcement blocked
```

### 6.4 Unauthorized Enforcement Rejection
```
1. Attacker calls Buzzkill.execute() directly
2. Buzzkill: erm_->has_warrant() → FALSE
3. Returns NO_WARRANT
4. No enforcement executed
```

### 6.5 Duplicate/Replayed Request Rejection
```
1. Client → Room 1: Valid FlexToken (captured from earlier)
2. TokenEngine.verify_flex() → token.expires_at < now → FALSE
4. Room 1: verify_incoming_token() → FALSE
5. ERM detects TOKEN_REPLAY incident
5. Request rejected
```

### 6.6 Sector Isolation (Simulated)
```
1. Room 3 detects threat → ErmBridge.submit_evidence()
2. Python ERM scores → threshold 0.75
3. Score ≥ 0.75 → ErmBridge requests warrant from LawGic
4. LawGic issues warrant → GreenLightTrigger broadcasts
4. Buzzkill executes in Room 3 context only
5. Other rooms unaffected (sector isolation)
```

### 6.7 Audit Evidence & Traceable Decisions
```
1. LawGic.justice_log() → std::hash (NOT HMAC) → entries stored in ring buffer
2. Buzzkill zap log → case_id, target, mode, count, GL state, judge_notified
3. ERM → warrant/GL storage with timestamps, judge_notified flag
4. JudgeServer → ruling_id, session_id, coin/flex verified, HMAC signature
5. Python ERM → score, passed, threshold, evidence hash
```

### 6.8 Controlled Recovery After Enforcement
```
1. ScrambleBoot.detect_hostile_mdm() → WAR mode
4. ScrambleBoot.rotate() → drops ports, wipes keys, regenerates
5. All rooms re-ignite → fresh boot keys, fresh Flex tokens
6. Room 0 → AV IN secures Sector Zero
6. Room 0 → AV OUT coordinates sector-by-sector restoration
7. Full mesh online → fresh credentials, stale auth invalidated
```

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

## 8. KNOWN LIMITATIONS

| Limitation | Impact | Workaround |
|------------|--------|------------|
| test_room2 not in CMakeLists | 36 LawGic tests never run | Apply local fix |
| Python Judge disconnected | No crypto validation in daemon | Wire JudgeBridge |
| Python ERM disconnected | Evidence scoring bypassed | Wire ERMBridge |
| 5/6 rooms not linked | Architecture incomplete | Link all rooms |
| Mesh transport not integrated | Transport naked | Integrate mesh/socket-layer |
| Python Judge TEST_MODE | Crypto bypass in production | Remove TEST_MODE |
| Python Judge hardcoded key | Key compromise risk | Externalize key |
| Python sockets 0666 | Local privilege escalation | Change to 0700 |
| ERM mock fallback | Evidence scoring bypassed | Remove mock, fail closed |
| GreenLightTrigger War Mode | Enforcement bypass | Remove bypass |
| LawGic 3FA boolean-only | No crypto validation | Implement crypto |
| Warrant/GL no signature verify | Forgery possible | Implement HMAC verify |
| FCFlowCore mint_token() regression | 2-factor bypassed | Fix to TokenEngine |
| ExecutorNode XOR vs HMAC | Crypto mismatch | Fix to HMAC |
| test_room2.cpp missing | 36 tests never run | Add to CMakeLists |
| 8CV tick scheduler missing | Architecture claim false | Implement scheduler |
| AV_IN/AV_OUT empty | TuRF missing | Implement |
| FC_FLOW ERM stub | Censor non-functional | Replace stub |
| Censor 4 variants | No canonical version | Consolidate |

---

*Prepared by: PEU-P4-001 Build & Test Agent*  
*Date: 2026-12-05*  
*Authority: Founder — Juan Jaime Rivera Zamorano*  
*File: `/root/FlowStation-CommandCenter/repos/AI-FlowStation/docs/missions/PEU-P4-001/BUILD_TEST_AND_BENCHMARK_EVIDENCE_MATRIX.md`*