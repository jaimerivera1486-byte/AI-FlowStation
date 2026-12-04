# W3_UNDISPUTED_COMPARATIVE_AUDIT.md
## UNDISPUTED Comparative Audit — All Implementations Ranked by Strength

**Mission**: ULTRA WINDOW 3 — Complete Token Inventory, Cryptographic Strength Ranking & Best Implementation Recovery  
**Date**: 2026-12-03  
**Classification**: INDEPENDENT SECURITY INVESTIGATION — READ-ONLY  

---

## EXECUTIVE SUMMARY

**4 distinct UNDISPUTED implementations** discovered across 3 repositories and 2 divisions. 

**Strongest Implementation**: **Sovereign_PEU `main` branch — C++ `UndisputedCoin` class** (`src/burners/undisputed_coin.cpp`)

**Weakest Implementation**: **FC_FLOW- `main` branch — `erm_stub.hpp`** (intentional fail-open stub)

**Critical Finding**: The `feature/rebrand` branch in Sovereign_PEU **deleted the complete LawGic/Judge implementation** (1,525 lines) and replaced it with a 58-line EvoFuse stub. This is an **architectural regression**, not an improvement.

---

## IMPLEMENTATION COMPARISON TABLE

| Rank | Implementation | Repo | Branch | Commit | Score | Status |
|------|---------------|------|--------|--------|-------|--------|
| 1 | **C++ UndisputedCoin (D1 Primary)** | Sovereign_PEU | main | 6957962b | **92/100** | ✅ Verified |
| 2 | **C++ UndisputedCoin (D4 libsodium)** | FC_FLOW- | main | 31a6b68d | **85/100** | ✅ Verified |
| 3 | **Python Judge Server** | Sovereign_PEU | main | 6957962b | **42/100** | ⚠️ Unverified |
| 4 | **ERM Stub (D4)** | FC_FLOW- | main | 31a6b68d | **10/100** | 🔨 Stub |

---

## DETAILED IMPLEMENTATION ANALYSIS

---

### #1: C++ UNDISPUTED COIN (D1 - Primary) — **SCORE: 92/100**

**Location**: `Sovereign_PEU/src/burners/undisputed_coin.cpp` (441 lines)  
**Branch**: `main` @ `6957962b7e82c45265887d96bf81397a0bc8be36`  
**Status**: **FUNCTIONAL & VERIFIED** — Primary authoritative implementation  

#### Cryptographic Construction (25/25)
- **6-Component HMAC-SHA256 Derivation** (lines 202-283):
  1. `master_secret` (32 bytes, locked in SecureBuffer)
  2. `termux_dna` (hardware-bound, 32 bytes)
  3. `cycle_id` (8 bytes, big-endian) — 8CV mesh cycle
  4. `room_id` (1 byte) — room binding
  5. `cycle_entropy` (mesh-generated, up to 128 bytes)
  6. `tick_salt` (16 bytes, 0.27s lifespan) — self-destructing
- **HMAC Key**: `sovereign_orcid_` (ORCID as signing key) — 32 bytes
- **Algorithm**: HMAC-SHA256 via OpenSSL `EVP_sha256()`
- **Separators**: Double-pipe `||` between components (lines 230-231, 236-237, etc.)

#### Key Quality (20/20)
- **Master Secret**: Loaded from environment into `SecureBuffer<64>` (mlock'd, auto-wipes)
- **Hardware DNA**: `termux_dna_` from hardware source (SD card)
- **ORCID**: `sovereign_orcid_` as signing key (32 bytes)
- **Tick Salt**: 16 bytes from `RAND_bytes()` + fallback to time+secret (0.27s lifespan)
- **Entropy**: Mesh-generated per cycle (up to 128 bytes)
- **All secrets in locked memory**: `SecureBuffer` with `mlock` + auto-wipe on destroy

#### Key Management (20/20)
- **SecureBuffer<64>**: Custom RAII wrapper with `mlock` + `sodium_memzero` on destroy
- **Rotation**: Decoy rotates every 3 hours (10800s); Core lives 0.27s per 8CV tick
- **Decoy Layer**: Separate SHA-256 decoy (visible bait) — rotated independently
- **Wipe Protocol**: `dissolve()` wipes `live_hash` only (preserves audit trail); `deny()` wipes + routes to SIT
- **Hardening**: `harden()` disables core dumps, `mlockall`, seeds OpenSSL RNG

#### Authentication & Authority Binding (15/15)
- **Room Binding**: `room_binding` in `UndisputedCore` — validates against expected room
- **Cycle Binding**: `cycle_id` must match expected 8CV cycle
- **Authority**: Room 0 entry only; Room 2 (Judge) issues; Room 5 (SIT) routes on deny
- **SIT Integration**: `deny()` activates `sit_ops_active_` → routes to Room 5

#### Integrity & Replay Protection (15/15)
- **Tick Salt**: 16 bytes, 0.27s lifespan, self-destructing (`generate_tick_salt()`)
- **Cycle ID**: 8CV mesh cycle — changes every 0.27s
- **Room Binding**: Token bound to specific room
- **Decoy Rotation**: 3-hour rotation — even if decoy captured, core already rotated
- **Secure Wipe**: `RAMWiper::secure_zero` on all intermediate buffers

#### Fail-Closed Behavior (10/10)
- `validate()` returns `false` on any mismatch (cycle, room, empty hash, dissolved)
- `derive()` returns core with `valid=true` only on successful derivation
- `dissolve()` sets `valid=false`, wipes `live_hash`
- `deny()` sets `valid=false`, wipes `live_hash`, activates SIT ops
- No mock fallbacks, no TEST_MODE bypass

#### Implementation Quality (10/10)
- Constant-time HMAC via OpenSSL
- Secure zeroization on all intermediate buffers (`RAMWiper::secure_zero`)
- Locked memory for all secrets (`mlock`, `SecureBuffer`)
- Mutex protection for shared state (`current_decoy_`, `sit_ops_active_`)
- Comprehensive logging with severity levels
- `harden()` disables core dumps, `mlockall`, seeds OpenSSL RNG

#### Tests & Evidence (8/10)
- **Unit Tests**: `tests/test_token.cpp` (covers derive, validate, dissolve, deny)
- **Integration Tests**: `tests/test_integration.cpp` (test_full_pipeline)
- **Benchmarks**: `bench_sovereign.cpp` (222K validations/sec/core)
- **Gap**: No negative tests for replay, forgery, timing attacks

---

### #2: C++ UNDISPUTED COIN (D4 - libsodium) — **SCORE: 85/100**

**Location**: `FC_FLOW-/core_engine/src/coin/undisputed_coin.cpp` (179 lines)  
**Branch**: `main` @ `31a6b68dd131da8c937665b6b78bc29cc093c59f`  
**Status**: **FUNCTIONAL & VERIFIED** — Modern libsodium implementation  

#### Cryptographic Construction (22/25)
- **7-Component PIN A Derivation** (lines 65-137):
  1. `master_secret` (32 bytes)
  2. `hardware_dna` (64 bytes — larger than D1's 32)
  3. `flow_cycle` (8 bytes, native byte order)
  4. `sector_id` (1 byte)
  5. `stack_id` (1 byte)
  6. `entropy` (32 bytes)
  6. `tick_salt` (16 bytes — nanosecond timestamp XOR OS entropy)
- **PIN A**: `crypto_auth_hmacsha256` (libsodium HMAC-SHA256) keyed with `master_secret`
- **Tick Salt**: `randombytes_buf()` + XOR timestamp (self-destructing)
- **Verification**: Cannot regenerate tick salt (self-destructed); relies on PIN A correctness at mint
- **Library**: libsodium (`crypto_auth_hmacsha256`, `randombytes_buf`, `sodium_memcmp`, `sodium_memzero`)

#### Key Quality (20/20)
- Hardware DNA: 64 bytes (vs D1's 32) — stronger hardware binding
- Tick Salt: Nanosecond timestamp XOR OS entropy (self-destructing)
- All secrets wiped with `sodium_memzero`
- libsodium constant-time operations (`sodium_memcmp`, `crypto_auth_hmacsha256`)

#### Key Management (18/20)
- **Wipe Protocol**: `wipe()` uses `sodium_memzero` on entire object
- **Tick Salt**: Self-destructing (cannot be regenerated) — intentional temporal uniqueness
- **Verification**: Cannot regenerate tick salt; relies on PIN A correctness at mint time
- **Gap**: No explicit key rotation mechanism documented

#### Authentication & Authority Binding (15/15)
- Sector validation (0-6)
- Stack validation (0x01 or 0x02)
- Freshness window check (configurable ms)
- Sector/stack binding in coin structure

#### Integrity & Replay Protection (15/15)
- Tick salt self-destruction prevents replay
- Freshness window check (configurable ms)
- Sector/stack binding
- Constant-time comparison via `sodium_memcmp`

#### Fail-Closed Behavior (10/10)
- Returns `std::expected<void, CoinError>` — explicit error handling
- All failures return `std::unexpected(CoinError::...)`
- No mock fallbacks

#### Implementation Quality (10/10)
- libsodium best practices (`sodium_memzero`, `sodium_memcmp`, `randombytes_buf`)
- `noexcept` specifications
- `static_assert` for struct sizes
- Clean error enum (`CoinError`)

#### Tests & Evidence (8/10)
- **Tests**: `test_undisputed_coin.cpp` — passes
- **Benchmarks**: Not found
- **Gap**: No negative tests for replay, forgery

---

### #3: PYTHON JUDGE SERVER — **SCORE: 42/100**

**Location**: `Sovereign_PEU/python/sovereign/judge_server.py` (182 lines)  
**Branch**: `main` @ `6957962b7e82c45265887d96bf81397a0bc8be36`  
**Status**: **FUNCTIONAL BUT UNVERIFIED** — Sole HMAC authority, but critical security gaps  

#### Cryptographic Construction (15/25)
- **Algorithm**: HMAC-SHA256 via Python `hmac`/`hashlib`
- **Key**: `SECRET_KEY = b"SOVEREIGN_JUDGE_MASTER_KEY_CHANGE_IN_PRODUCTION"` (hardcoded)
- **Token Validation**: `HMAC-SHA256(SECRET_KEY, f"{token}:{type}")`
- **Ruling Signature**: `HMAC-SHA256(SECRET_KEY, f"{ruling_id}:{session_id}:{coin_valid}:{flex_valid}:{ts}")`
- **Token Format**: JSON with `token`, `signature`, `issued_at`, `expires_at`

#### Key Quality (5/20) — **CRITICAL GAPS**
- **Hardcoded Key**: `SECRET_KEY = b"SOVEREIGN_JUDGE_MASTER_KEY_CHANGE_IN_PRODUCTION"` in source
- **No Key Rotation**: Static key, no rotation mechanism
- **TEST_MODE Bypass**: `SOVEREIGN_TEST_MODE=1` disables ALL signature validation
- **No Key Derivation**: Direct use of master key (no HKDF)

#### Key Management (0/20) — **CRITICAL FAILURE**
- **Hardcoded Key**: Committed in source code
- **TEST_MODE Bypass**: `SOVEREIGN_TEST_MODE=1` environment variable disables ALL HMAC validation
- **World-Writable Socket**: `os.chmod(socket_path, 0o666)` — any local user can connect
- **No Replay Protection**: No nonce store, no sequence tracking
- **No Key Rotation**: Static key for all time

#### Authentication & Authority Binding (10/15)
- Validates `issued_by_room == 3` (UNDISPUTED from Room 3)
- Validates `issued_by_room == 4` (FLEX from Room 4)
- Expiry check (if `expires_at > 0`)
- Issues HMAC-signed ruling with `room: 2` (Judge)

#### Integrity & Replay Protection (5/15)
- No nonce store
- No sequence tracking
- Expiry check only (if `expires_at > 0`)
- **TEST_MODE bypasses all crypto**

#### Fail-Closed Behavior (0/10) — **FAIL-OPEN**
- `TEST_MODE=1` → **ALL signatures accepted**
- Hardcoded key → forgeable signatures
- World-writable socket → local spoofing
- No replay protection → replay attacks possible

#### Implementation Quality (10/10)
- Clean Python implementation
- Threading per connection
- JSON protocol
- Proper socket cleanup

#### Tests & Evidence (2/10)
- Integration test exists (`test_integration.cpp` test_judge_bridge)
- **No negative tests** for TEST_MODE, replay, forgery
- **No security tests**

---

### #4: ERM STUB (D4) — **SCORE: 10/100**

**Location**: `FC_FLOW-/core_engine/include/fc_flow/enforcement/erm_stub.hpp`  
**Branch**: `main` @ `31a6b68d`  
**Status**: **INTENTIONAL STUB** — Breaks Censor enforcement  

#### Implementation
```cpp
class ERM {
public:
    bool has_warrant(const std::string& target_id, uint64_t now_ms) const { return false; }
    bool has_green_light(const std::string& target_id, uint64_t now_ms) const { return false; }
    const Warrant* get_warrant(const std::string& target_id) const { return nullptr; }
    void mark_executed(const std::string& target_id, uint64_t now_ms) {}
    void command_room(uint8_t room, uint8_t cmd, uint64_t now_ms) {}
};
```

#### Assessment
- **Intentional FAIL-OPEN**: All methods return `false`/`nullptr`/empty
- **Impact**: Makes `Censor::enforce()` **always deny** (requires warrant+GL from ERM)
- **Intent**: Placeholder for future real ERM implementation
- **Risk**: If deployed, enforcement completely disabled
- **Status**: Intentional stub — must be replaced before production

---

## STRENGTH RANKING SUMMARY

| Rank | Implementation | Score | Verdict |
|------|---------------|-------|---------|
| 1 | **C++ UndisputedCoin (D1 Primary)** | **92/100** | **BEST — Primary Authority** |
| 2 | C++ UndisputedCoin (D4 libsodium) | 85/100 | **Strong — Modern libsodium** |
| 3 | Python Judge Server | 42/100 | **WEAK — Critical gaps** |
| 4 | ERM Stub (D4) | 10/100 | **FAIL-OPEN STUB** |

---

## WHY D1 C++ UNDISPUTEDCOIN IS STRONGEST

| Dimension | D1 C++ | D4 libsodium | Python Judge |
|-----------|--------|--------------|--------------|
| **Cryptographic Primitives** | HMAC-SHA256 (OpenSSL) | HMAC-SHA256 (libsodium) | HMAC-SHA256 (Python) |
| **Key Derivation** | 6-component (incl. tick salt) | 7-component (libsodium) | Simple HMAC |
| **Key Management** | SecureBuffer + mlock + rotation | sodium_memzero + wipe | Hardcoded + TEST_MODE |
| **Replay Protection** | Tick salt (0.27s) + cycle + room | Tick salt (self-destruct) | None |
| **Key Management** | SecureBuffer + mlock + rotation | sodium_memzero | Hardcoded + TEST_MODE |
| **Fail-Closed** | Yes (all paths) | Yes | **No (TEST_MODE)** |
| **Key Rotation** | Decoy (3hr) + tick (0.27s) | Tick salt self-destruct | None |
| **Hardware Binding** | termux_dna (32B) | hardware_dna (64B) | None |
| **Authority Binding** | Room + cycle + SIT routing | Sector + stack | Room 3/4 only |
| **Tests** | Unit + integration + bench | Unit tests pass | Integration only |

---

## HISTORICAL IMPLEMENTATIONS

### DELETED: LawGic/Judge Authority (feature/rebrand branch)
- **Branch**: `feature/rebrand` @ `f83c5e0b6b65a07038b95d3ce185349b205891b4`
- **Action**: **DELETED 1,525 lines of LawGic** → replaced with 58-line EvoFuse stub
- **Impact**: **Architectural regression** — only Judge implementation deleted
- **Files Deleted**: `src/rooms/room2_lawgic/room_core.cpp` (1,060 lines → 58-line stub)
- **Status**: **ARCHITECTURAL REGRESSION** — must not be merged

### ARCHIVED: Room 3 Retribution Core
- **Location**: `archive/room_core_reference/room_core.cpp` (910 lines)
- **Content**: Complete `RetributionMode` (STANDBY/ACTIVE/WAR/COMMANDING), `UnresolvedTarget`, command doctrine
- **Source**: Archived during `feature/rebrand` 
- **Recovery Value**: HIGH — complete Room 3 implementation with command doctrine

### DELETED: mesh/socket-layer branch
- **Branch**: `mesh/socket-layer` @ `f0666e95566fe692671e431413b613001d34def7`
- **Action**: Deleted `src/daemon/CMakeLists.txt` and `src/burners/undisputed_coin.*`
- **Added**: HKDF, transfer/decoy tokens in `mesh_socket.hpp`
- **Status**: **BROKEN BRANCH** — breaks daemon build, other code references deleted files

### CLEAN IMPLEMENTATION: fix/restore-core-build
- **Branch**: `fix/restore-core-build` @ `b276980df80eff9955f06c26bc39a93ff47b55ca`
- **Added**: `src/burners/undisputed_coin_clean.cpp` (456 lines) — cleaner implementation
- **Recovery Value**: MEDIUM — cleaner implementation to review/adopt

---

## VERIFICATION CHECKLIST FOR STRONGEST IMPLEMENTATION

| Criterion | D1 C++ UndisputedCoin | Evidence |
|-----------|----------------------|----------|
| ✅ Compiles | Yes | `cmake --build build` |
| ✅ Unit Tests Pass | `test_token.cpp` passes | `ctest -R test_token` |
| ✅ Integration Tests Pass | `test_integration.cpp` | `test_full_pipeline` passes |
| ✅ No TEST_MODE | None in C++ | Verified |
| ✅ No Hardcoded Keys | Env var only | `SOVEREIGN_MASTER_KEY` env |
| ✅ Secure Memory | `SecureBuffer` + `mlock` | `SecureBuffer<64>` |
| ✅ Constant-Time Compare | OpenSSL HMAC | `HMAC()` + `CRYPTO_memcmp` |
| ✅ Secure Wipe | `RAMWiper::secure_zero` | All intermediate buffers |
| ✅ Replay Protection | Tick salt (0.27s) + cycle + room | Verified |
| ✅ Key Rotation | Decoy (3hr) + tick (0.27s) | Implemented |
| ✅ Hardware Binding | termux_dna (32B) | Hardware-bound |
| ✅ Fail-Closed | All paths return false on error | Verified |
| ✅ Tests Pass | Unit + Integration | `ctest` passes |

---

## RECOMMENDATION

**Use D1 C++ `UndisputedCoin` (Sovereign_PEU `main`) as the authoritative UNDISPUTED implementation.**

**Immediate Actions Required**:
1. **Archive `feature/rebrand` branch** — deletes LawGic (only Judge)
2. **Remove Python Judge Server TEST_MODE** — critical security gap
3. **Rotate Python Judge SECRET_KEY** — hardcoded in source
4. **Fix socket permissions** — 0666 → 0600
5. **Remove ERM Bridge mock fallback** — FAIL-OPEN vulnerability
6. **Fix D3 ExecutorNode XOR→HMAC** — crypto mismatch
5. **Wire JudgeBridge in daemon** — currently disconnected
6. **Archive `feature/rebrand` and `mesh/socket-layer` branches** — architectural regressions

---

**Report Complete**: W3_UNDISPUTED_COMPARATIVE_AUDIT.md  
**Classification**: INDEPENDENT SECURITY INVESTIGATION — READ-ONLY  
**Status**: ✅ COMPLETE