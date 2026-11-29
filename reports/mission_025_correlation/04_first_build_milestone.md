# Mission 025 — First Build Milestone
## Stage 0: Baseline & Critical Defects (Week 1-2)

**Date**: 2026-11-24  
**Scope**: AI-FlowStation Division 5 — Secure Baseline  
**Authorization**: NONE REQUIRED  

---

## Milestone Objective

Establish a secure, reproducible build baseline by fixing critical security defects and code quality issues before any feature development.

---

## Exact Files to Modify

### 1. CrossBolt Buffer Overruns (CRITICAL)

| File | Lines | Current (Bug) | Fix |
|------|-------|---------------|-----|
| `src/fc_flow/fc_flow_adapter.cpp` | 38 | `::std::array<uint8_t, 145> pin_a_input;` | `::std::array<uint8_t, 146> pin_a_input;` |
| `src/fc_flow/fc_flow_adapter.cpp` | 50 | `::memcpy(pin_a_input.data() + offset, &input.tick_salt, 8);` (offset 138) | Offset 138 + 8 = 146 → requires 146-byte buffer |
| `src/fc_flow/fc_flow_adapter.cpp` | 78 | `::std::array<uint8_t, 73> bolt_input;` | `::std::array<uint8_t, 74> bolt_input;` |
| `src/fc_flow/fc_flow_adapter.cpp` | 87 | `bolt_input[offset++] = lock.stack_id;` (offset 73) | Offset 73 requires 74-byte buffer |
| `src/fc_flow/fc_flow_adapter.cpp` | 135 | Same pin_a_input bug in verify() | Same fix |
| `src/fc_flow/fc_flow_adapter.cpp` | 182 | Same bolt_input bug in verify() | Same fix |

### 2. Replace CrossBolt Adapter with Division 4 Wrapper

**File**: `src/fc_flow/fc_flow_adapter.cpp` (entire `CrossBoltValidatorImpl` class)

**Replace**: Entire `CrossBoltValidatorImpl::fire()` and `verify()` methods with thin wrappers:

```cpp
// In CrossBoltValidatorImpl::fire()
::std::expected<CrossBolt, CrossBoltError> fire(const BoltInput& input) override {
    if (!available_) {
        return ::std::unexpected(CrossBoltError::CRYPTO_ENGINE_FAILURE);
    }
    
    // Delegate to Division 4 reference implementation
    auto lock = fc_flow::crypto::fire_crossbolt(input);
    if (!lock) {
        return ::std::unexpected(lock.error());
    }
    return lock;
}

// In CrossBoltValidatorImpl::verify()
::std::expected<void, CrossBoltError> verify(const CrossBolt& lock,
                                             const BoltInput& expected_input,
                                             uint64_t freshness_window_ms) override {
    if (!available_) {
        return ::std::unexpected(CrossBoltError::CRYPTO_ENGINE_FAILURE);
    }
    
    // Delegate to Division 4 reference implementation
    return fc_flow::crypto::verify_crossbolt(lock, expected_input, freshness_window_ms);
}
```

**Remove**: All manual buffer management, manual `memcpy` operations, manual HMAC/SHA-256 calls
**Add**: Include `"fc_flow/crypto/crossbolt.hpp"` and link against `fc_flow` target

### 3. Clean Compiler Warnings (40+)

| Category | Count | Action |
|----------|-------|--------|
| Unused parameters | ~20 | Add `[[maybe_unused]]` or remove |
| Missing field initializers | ~10 | Add default initializers |
| Format specifier mismatch | 1 | Fix `%lld` → `%ld` in `compute_resource.cpp:684` |
| Unused variables | ~15 | Remove or mark `[[maybe_unused]]` |
| Array bounds warnings | 4 | Fixed by CrossBolt wrapper |

### 4. Audit PEU Adapter Stub Behavior

**File**: `src/peu/peu_adapter.cpp`

**Document**: Create `docs/peu_adapter_stub_limitations.md`

```markdown
# PEU Adapter Stub Limitations (Mission 025 Baseline)

## Current Behavior
All methods return success based on operation-name matching only.

## Methods Implemented as Stubs:
- authenticate_operator(): Returns true if credentials non-empty
- validate_undisputed_token(): Returns true if token length >= 32
- validate_flex_token(): Returns true if token length >= 16
- request_green_light(): Returns true for allow-listed operations only
- check_fuel_level(): Returns true for sector 0-5
- consume_fuel(): Returns true
- get_fuel_level(): Returns static 300
- report_incident(): Logs and returns true
- request_warrant(): Returns true if target/evidence non-empty
- verify_warrant(): Returns true if warrant_id non-empty
- trigger_buzzkill(): Logs and returns true
- check_buzzkill_status(): Returns false
- send_to_room(): Logs and returns true
- broadcast_alarm(): Logs and returns true
- get_sector_status(): Returns "SECURE"
- is_sector_healthy(): Returns true
- initiate_scramble_boot(): Returns true
- verify_boot_integrity(): Returns true
- shutdown(): Logs only

## NOT Implemented (Required for Production):
- Ed25519 signature verification for Green Light grants
- Warrant validation (evidence hash, judge signature, Room 0 copy)
- Undisputed Coin 6-component HMAC verification
- FLEX Token HMAC-SHA256 + TTL + two-factor verification
- Cryptographic grant verification (scope, expiry, nonce, revocation)
- Room 2 Ed25519 key management
- Nonce/sequence replay protection
- Revocation API
```

---

## Acceptance Tests for Milestone 0

### Build Verification

```bash
# Clean build
cd /root/FlowStation-CommandCenter/repos/AI-FlowStation
rm -rf build && mkdir build && cd build
cmake .. -DCMAKE_BUILD_TYPE=Release
make -j$(nproc)

# Expected: Zero errors, zero warnings
```

### Test Execution

```bash
cd /root/FlowStation-CommandCenter/repos/AI-FlowStation/build

# Run all 10 test suites
for test in test_peu_governance test_turf_control test_crossbolt_adapter \
            test_reflex_adapter test_triage_adapter test_integration \
            test_native_ai_model_provider test_compute_resource \
            test_operator_shell test_execution_console; do
    echo "=== $test ==="
    ./$test
done

# Expected: 111/111 tests passing (135 assertions)
```

### Specific CrossBolt Validation

```bash
# Test CrossBolt adapter with corrected buffers
./test_crossbolt_adapter

# Expected output:
# === CrossBolt Adapter Tests ===
# [PASS] CrossBolt validator available
# [PASS] CrossBolt fired successfully
# [PASS] CrossBolt verified successfully
# [INFO] Stale lock test completed (result: STALE/ERROR)
# [PASS] Wrong sector rejected
# All CrossBolt Adapter tests PASSED
```

### Warning Verification

```bash
# Build with warnings as errors to verify zero warnings
cmake .. -DCMAKE_BUILD_TYPE=Release -DCMAKE_CXX_FLAGS="-Wall -Wextra -Werror -Wpedantic"
make -j$(nproc)

# Expected: Zero warnings, clean build
```

---

## Exact Files Modified

| File | Changes |
|------|---------|
| `src/fc_flow/fc_flow_adapter.cpp` | CrossBolt buffer fixes + Div 4 wrapper replacement |
| `src/peu/peu_adapter.cpp` | No code changes (audit only) |
| `docs/peu_adapter_stub_limitations.md` | New file (audit documentation) |
| `CMakeLists.txt` | Link `fc_flow` target for CrossBolt wrapper |
| `src/fc_flow/fc_flow_adapter.hpp` | Update includes for Div 4 CrossBolt headers |

---

## CMakeLists.txt Changes

```cmake
# In AI-FlowStation/CMakeLists.txt
# Add dependency on fc_flow for CrossBolt wrapper

target_link_libraries(fc_flow_adapter PRIVATE
    fc_flow  # Links to Division 4 CrossBolt implementation
    ${SODIUM_LIBRARIES}
    Threads::Threads
)
```

---

## Acceptance Criteria Checklist

| Criterion | Verification Method | Pass/Fail |
|-----------|---------------------|-----------|
| Clean build (zero errors) | `cmake && make` | ☐ |
| Zero compiler warnings | `-Wall -Wextra -Werror` | ☐ |
| 111/111 tests pass | `ctest` or manual test run | ☐ |
| CrossBolt buffer overruns fixed | `test_crossbolt_adapter` | ☐ |
| CrossBolt uses Div 4 reference | Code review `fc_flow_adapter.cpp` | ☐ |
| PEU stub documented | `docs/peu_adapter_stub_limitations.md` exists | ☐ |
| All 111/111 tests pass | Full test suite | ☐ |
| Zero compiler warnings | Clean build log | ☐ |

---

## Stage 0 Exit Criteria

| Criterion | Status |
|-----------|--------|
| Clean build (zero errors) | ☐ |
| Zero compiler warnings | ☐ |
| 111/111 tests pass | ☐ |
| CrossBolt buffer overruns eliminated | ☐ |
| CrossBolt uses Div 4 reference | ☐ |
| PEU stub behavior documented | ☐ |
| All 111/111 tests pass | ☐ |
| Zero compiler warnings | ☐ |

---

## Next Step Authorization

**Stage 0 Complete** → Ready for **Stage 1 Authorization**

**Stage 1 Request**: Operator authorization for C++ Authorization Primitives (Week 3-6)
- PIN/TTL Auth (PBKDF2-SHA256, 260K iter)
- AI Memory Bank (SQLite + encryption)
- AI Access Control (interactive approval)
- Pipeline Auth Wrappers for Python tools

**Artifacts Ready for Stage 1 Review**:
- [ ] Clean build with zero warnings
- [ ] 111/111 tests passing
- [ ] CrossBolt buffer overruns fixed
- [ ] PEU Adapter stub limitations documented
- [ ] CrossBolt using Division 4 reference implementation

---

## Risk Mitigation

| Risk | Mitigation |
|------|------------|
| llama.cpp ARM64 build issues | Test early (Stage 0), have x86 fallback |
| libsodium version mismatch | Pin version in CMake |
| Division 2 Python deps conflict | Use virtualenv, pin versions |
| TypeScript compilation failures | Defer browser terminal (Phase 8+) |

---

**Milestone 0 Status**: READY FOR EXECUTION  
**Authorization Required**: NONE (Stage 0 is pre-authorization)  
**Next Authorization Gate**: Stage 1 — Operator Authorization Required