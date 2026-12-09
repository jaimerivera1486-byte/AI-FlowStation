# SEU PoC — Build and Execution Instructions

**Classification:** SEU PoC — Development  
**Date:** 2026-12-04  
**Authority:** Founder — Sole Final Decision-Maker

---

## 1. PREREQUISITES

### 1.1 System Requirements
- Linux (tested on Ubuntu 22.04+, Termux/Android)
- CMake 3.16+
- GCC 10+ or Clang 12+ with C++17 support
- OpenSSL 1.1.1+ (development headers)
- pthreads

### 1.2 Install Dependencies (Ubuntu/Debian)
```bash
sudo apt-get update
sudo apt-get install -y \
    cmake \
    g++ \
    libssl-dev \
    make \
    git
```

### 1.3 Install Dependencies (Termux/Android)
```bash
pkg install cmake clang openssl-tool make git
```

---

## 2. BUILD INSTRUCTIONS

### 2.1 Clone and Prepare
```bash
# From the AI-FlowStation repository root
cd /root/FlowStation-CommandCenter/repos/AI-FlowStation/seu_poc

# Verify Sovereign_PEU is at expected location
ls -la ../Sovereign_PEU/
```

### 2.2 Configure and Build
```bash
# Create build directory
mkdir -p build
cd build

# Configure with CMake
cmake .. -DCMAKE_BUILD_TYPE=Debug

# Build (use all cores)
make -j$(nproc)

# Verify executable created
ls -la seu_poc_test
```

### 2.3 Expected Build Output
```
[ 10%] Building CXX object CMakeFiles/sovereign_burners.dir/...
[ 20%] Building CXX object CMakeFiles/sovereign_8cv.dir/...
[ 30%] Building CXX object CMakeFiles/sovereign_relay.dir/...
[ 40%] Building CXX object CMakeFiles/sovereign_integration.dir/...
[ 50%] Building CXX object CMakeFiles/room1_3fa.dir/...
[ 60%] Building CXX object CMakeFiles/room2_lawgic.dir/...
[ 70%] Building CXX object CMakeFiles/room3_retribution.dir/...
[ 80%] Building CXX object CMakeFiles/room4_aizone.dir/...
[ 90%] Building CXX object CMakeFiles/room5_sit.dir/...
[ 95%] Building CXX object CMakeFiles/sovereign_scramble.dir/...
[ 98%] Building CXX object CMakeFiles/seu_poc_test.dir/test_main.cpp.o
[100%] Linking CXX executable seu_poc_test
```

---

## 3. EXECUTION

### 3.1 Run the PoC
```bash
./seu_poc_test
```

### 3.2 Expected Output Summary
The test demonstrates:
1. **All 5 rooms constructed and ignited** — Room 1 through Room 5
2. **Synthetic 3FA authentication** — TOTP + UndisputedCoin + FlexToken
3. **Warrant + Green Light issuance** — Room 2 (Judge) authorization
4. **ERM storage across all rooms** — Warrant/GL replicated
5. **Buzzkill execution** — ZAP requires BOTH warrant + GL
6. **Zero tolerance zap** — Self-defense (ROOM_FALL, ACCOUNT_TAKEOVER)
7. **Room 3 first responder** — Token failure → solo resolve or escalate
8. **Room 5 SIT Doom Squad** — Coin forge, pinch defense, BLACKSEAL tag
9. **Rejection scenarios** — Expired, missing factor, unauthorized, replay
10. **Audit evidence** — Buzzkill log, ERM status, Room 3 metrics
11. **SCRAMBLE_BOOT recovery** — Normal + WAR mode rotation

### 3.3 Sample Output (Truncated)
```
╔══════════════════════════════════════════════════════════════╗
║     SEU PoC — SECTOR ENFORCEMENT UNIT                        ║
║     Proof of Concept Demonstration                           ║
║     Sovereign PEU Architecture                               ║
╚══════════════════════════════════════════════════════════════╝

════════════════════════════════════════════════════════════
  STEP 1: CONSTRUCT ALL ROOMS
════════════════════════════════════════════════════════════

[STEP 1] Room 1 - 3FA-CRT (CypheReignTrigger)
[STEP 2] Room 2 - LawGic (Judge)
[STEP 3] Room 3 - Retribution Force
[STEP 4] Room 4 - AiZone Control
[STEP 5] Room 5 - SIT Doom Squad

════════════════════════════════════════════════════════════
  STEP 2: IGNITE ALL ROOMS
════════════════════════════════════════════════════════════

[STEP 1] Room 1 Hardened Boot + Ignition
  Self-integrity: VERIFIED
  UID hijack: CLEAN
  Injection: CLEAN
  FD leak: CLEAN
  Room 1 ignition: SUCCESS
...
```

---

## 4. TEST SCENARIOS COVERED

| Scenario | Demonstrated | Code Location |
|----------|--------------|---------------|
| Valid authentication + authorized enforcement | ✅ | `test_main.cpp` Steps 3-6 |
| Invalid/expired certificate rejection | ✅ | Step 9.1 |
| Missing authentication factor rejection | ✅ | Step 9.2 |
| Unauthorized enforcement rejection | ✅ | Step 9.3 |
| Duplicate/replayed request rejection | ✅ | Step 9.4 |
| Sector isolation (simulated) | ✅ | Room lock_room() |
| Audit evidence & traceable decisions | ✅ | Step 10 |
| Controlled recovery after enforcement | ✅ | Step 10.4 |

---

## 5. REQUEST LIFECYCLE DISPLAY

The PoC displays the complete request lifecycle with component decisions:

```
1. WHO REQUESTED:     Synthetic Client → Room 1 (3FA-CRT)
2. SECTOR AFFECTED:   Target: attacker_192.168.1.100 (Room 3 jurisdiction)
3. AUTH REQUIRED:     3FA (TOTP + UndisputedCoin + FlexToken)
4. FACTOR VALIDATION:
   - TOTP: Room 1 TOTPDeliveryStore (XOR pad + HMAC)
   - UndisputedCoin: Python Judge HMAC-SHA256 (mock)
   - FlexToken: TokenEngine::verify_flex() HMAC-SHA256
5. AUTHORIZING COMPONENT: Room 2 LawGic (Judge) — Sole GL Authority
6. ENFORCEMENT APPLIED: Buzzkill ZAP (Room 3) — requires ERM warrant+GL
7. EVENT RECORDED:    Buzzkill zap log + ERM mark_executed + Judge receipt
8. SECTOR RECOVERY:   SCRAMBLE_BOOT rotation + fresh credentials
```

---

## 6. KNOWN LIMITATIONS (PoC Scope)

| Limitation | Status | Production Fix |
|------------|--------|----------------|
| C++ LawGic 3FA = boolean only | Known gap | Call TokenEngine::verify_flex() |
| Python Judge not wired | Known gap | Connect JudgeBridge |
| TEST_MODE bypass in Python Judge | Known gap | Remove SOVEREIGN_TEST_MODE |
| Warrant/GL signature verification | Known gap | Implement in GreenLightTrigger |
| UnixRelay not connected | Known gap | Wire AF_UNIX sockets |
| AV_IN/AV_OUT empty | Known gap | Implement TuRF AV layer |
| DOTS 3-10 rule | Not implemented | Add command counting + ghosting |
| Sector-by-sector recovery | Not implemented | Implement AV_OUT orchestration |
| Real socket communication | Mocked | Connect AF_UNIX/AF_INET |
| Real SECRET_KEY management | Hardcoded test key | Env var / vault |

---

## 7. TROUBLESHOOTING

### 7.1 OpenSSL Link Errors
```bash
# Ensure OpenSSL development headers installed
sudo apt-get install libssl-dev

# Verify pkg-config
pkg-config --cflags --libs openssl
```

### 7.2 CMake Cannot Find Sovereign_PEU
```bash
# Verify path
ls /root/FlowStation-CommandCenter/repos/Sovereign_PEU/src/burners/token.cpp

# Or set CMAKE_PREFIX_PATH
cmake .. -DCMAKE_PREFIX_PATH=/root/FlowStation-CommandCenter/repos/Sovereign_PEU
```

### 7.3 Missing 8CV Headers
```bash
# Verify files exist
ls /root/FlowStation-CommandCenter/repos/Sovereign_PEU/src/core/energy_bank.hpp
ls /root/FlowStation-CommandCenter/repos/Sovereign_PEU/src/core/fc_flow_core.hpp
```

### 7.4 Compilation Errors in Room 1 (OpenSSL EVP_MAC vs HMAC_CTX)
The codebase has two versions:
- `main` branch: Uses `HMAC_CTX` (older OpenSSL API)
- `feature/rebrand` branch: Uses `EVP_MAC` (newer OpenSSL 3.0 API)

**PoC uses main branch** — ensure OpenSSL 1.1.1 or 3.0 with legacy provider.

---

## 8. DEVELOPMENT NOTES

### 8.1 Adding New Tests
```bash
# Add test file to CMakeLists.txt
# target_sources(seu_poc_test PRIVATE new_test.cpp)

# Rebuild
cd build && make -j$(nproc)
```

### 8.2 Running Subset of Tests
Modify `test_main.cpp` to conditionally run sections:
```cpp
#define RUN_STEP_3FA 1
#define RUN_STEP_ENFORCEMENT 1
// #define RUN_STEP_SCRAMBLE 0  // Disable
```

### 8.3 Debugging
```bash
# Build with debug symbols (default)
cmake .. -DCMAKE_BUILD_TYPE=Debug

# Run with gdb
gdb ./seu_poc_test
(gdb) run
```

---

## 9. PRODUCTION READINESS CHECKLIST

Before considering production deployment:

- [ ] Fix C++ LawGic 3FA crypto validation
- [ ] Wire JudgeBridge to Python Judge Server
- [ ] Remove TEST_MODE from Python Judge
- [ ] Externalize SECRET_KEY to environment/vault
- [ ] Fix socket permissions (0666 → 0700)
- [ ] Implement Warrant/GL signature verification
- [ ] Connect UnixRelay AF_UNIX sockets
- [ ] Implement AV_IN/AV_OUT (TuRF)
- [ ] Implement DOTS 3-10 rule
- [ ] Implement sector-by-sector recovery (AV_OUT)
- [ ] Add test_room2.cpp to CMakeLists (36 tests)
- [ ] Archive dangerous branches (feature/rebrand, mesh/socket-layer, organize-files)
- [ ] Fix HMAC/XOR discrepancy in Triage Monitus
- [ ] Fix D4 ERM stub breaking Censor
- [ ] Hardware procurement (2 ARM64 + 1 GPU per FD-004)

---

*Prepared by: SEU PoC Development Agent*  
*Date: 2026-12-04*  
*Authority: Founder retains sole final authority*  
*File: `/root/FlowStation-CommandCenter/repos/AI-FlowStation/seu_poc/BUILD_AND_EXECUTE.md`*