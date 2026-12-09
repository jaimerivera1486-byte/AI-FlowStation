# W3_TOKEN_KEY_LIFECYCLE_AUDIT.md
## Token Key Lifecycle Audit — Generation, Distribution, Validation, Revocation, Recovery

**Mission**: ULTRA WINDOW 3 — Complete Token Inventory, Cryptographic Strength Ranking & Best Implementation Recovery  
**Date**: 2026-12-03  
**Classification**: INDEPENDENT SECURITY INVESTIGATION — READ-ONLY  

---

## EXECUTIVE SUMMARY

This audit examines the complete lifecycle of all cryptographic keys and tokens across the Sovereign architecture. The audit covers 23 token implementations across 6 divisions.

**Critical Finding**: The **D1 C++ implementations** have the most robust key lifecycle management with SecureBuffer, mlock, rotation, and secure wipe. **Critical gaps** exist in Python implementations (hardcoded keys, no rotation, world-writable sockets) and D4 (ERM stub breaks key lifecycle for Censor).

---

## KEY LIFECYCLE PHASES

For each token system, the lifecycle comprises:
1. **Generation** — Key/token creation with entropy
2. **Distribution** — Secure delivery to authorized parties
3. **Validation** — Cryptographic verification at use
4. **Expiration** — Automatic expiry based on time/usage
5. **Revocation** — Explicit invalidation before expiry
7. **Emergency Invalidation** — SCRAMBLE_BOOT / compromise response
8. **Recovery** — Fresh token generation after emergency

---

## TOKEN KEY LIFECYCLE BY IMPLEMENTATION

---

### 1. D1 UNDISPUTED COIN (C++ Primary)

#### Generation
- **Master Secret**: Loaded from `SOVEREIGN_MASTER_KEY` env var into `SecureBuffer<64>` (mlock'd)
- **Hardware DNA**: `termux_dna` from hardware source (SD card)
- **ORCID**: `sovereign_orcid_` as HMAC signing key
- **Decoy Key**: `mint_decoy()` — SHA-256 of master_secret + termux_dna + timestamp (3hr rotation)
- **Core Derivation**: `derive()` — 6-component HMAC-SHA256 per 8CV cycle (0.27s)
- **Tick Salt**: 16 bytes from `RAND_bytes()` + fallback, 0.27s lifespan, self-destructing

#### Distribution
- **Decoy**: Visible on wire (bait), delivered via mesh
- **Core**: Never transmitted raw — lives inside mesh cycle only (0.27s)
- **Boot Keys**: 32 bytes from `/dev/urandom` per room, delivered via Unix socket, wiped after delivery

#### Validation
- **Core Validation**: `validate()` checks cycle_id, room_binding, valid flag, non-empty hash
- **Decoy Validation**: Decoy rotated every 3 hours; visible on wire as bait
- **Tick Salt**: Self-destructs after 0.27s — cannot be replayed

#### Expiration
- **Core**: 0.27s per 8CV cycle (auto-expires with cycle)
- **Decoy**: 3-hour rotation (10800 seconds)
- **Boot Keys**: Wiped on rotation/halt

#### Revocation
- **Dissolve**: `dissolve()` — wipes `live_hash`, keeps `cycle_id`/`room_binding` for audit
- **Deny**: `deny()` — wipes `live_hash`, activates SIT ops, routes to Room 5
- **Decoy Rotation**: `rotate_decoy()` every 3 hours or `force_rotate()` on command

#### Emergency Invalidation (SCRAMBLE_BOOT)
- **Rotation**: `rotate()` wipes all boot keys, destroys sockets, regenerates keys
- **Halt**: `halt()` wipes boot keys, encrypted env, destroys sockets
- **War Mode**: `force_recover()` retries until room validated
- **Key Wipe**: `wipe_boot_keys()` uses `RAMWiper::secure_zero`

#### Recovery
- **Post-Rotation**: `init()` regenerates boot keys, recreates sockets, re-validates rooms
- **Force Recover**: `force_recover()` retries until room validates (War mode)
- **Boot Key Regeneration**: `generate_boot_key()` from `/dev/urandom`

#### Key Management Score: **95/100**
- ✅ Secure generation (/dev/urandom, RAND_bytes)
- ✅ Locked memory (mlock, SecureBuffer)
- ✅ Rotation (decoy 3hr, tick 0.27s, boot key rotation)
- ✅ Secure wipe (RAMWiper, sodium_memzero)
- ✅ Hardware binding (termux_dna, ORCID)
- ✅ Fail-closed validation
- ✅ Audit trail (cycle_id, room_binding preserved)
- ⚠️ No automated master secret rotation (manual env var)

---

### 2. D1 FLEX TOKEN + TOKEN ENGINE

#### Generation
- **Master Secret**: `SOVEREIGN_MASTER_KEY` env var → `SecureBuffer<64>` (mlock'd)
- **Mint**: `mint_flex(source_room, target_room, timestamp)` — HMAC-SHA256
- **Token Structure**: `source_room(1) | target_room(1) | timestamp(8) | HMAC(32)` + factor flags

#### Distribution
- **Mint**: Source room calls `mint_flex()` → token sent to target room via mesh
- **PredatorGate**: Validates on receipt via `validate_flex()`

#### Validation
- **Two-Factor**: 
  - `factor_one`: Set at mint (source room vouches)
  - `factor_two`: Set on successful `verify_flex()` (HMAC matches)
- **Validation**: `is_valid(now)` = `factor_one && factor_two && is_alive(now)`

#### Expiration
- **TTL**: 30 seconds (`FLEX_TTL_SECONDS = 30`)
- **Expiry Check**: `is_alive(now)` checks `issued_at <= now <= expires_at`

#### Revocation
- **Invalidate**: `invalidate(target_id)` — burns all tokens for target
- **Consumption**: `verify_flex()` sets `factor_two=true` but token consumed by PredatorGate
- **Burn**: `PredatorGate::burn_all_tokens()` wipes all tokens, strikes, fuel

#### Emergency Invalidation
- **SCRAMBLE_BOOT**: `PredatorGate::burn_all_tokens()` wipes all tokens, zeroizes gate_key
- **Burn All**: `trigger_burn()` → `burn_all_tokens()` → zeroizes gate_key, wipes tokens

#### Recovery
- **Post-Rotation**: New `TokenEngine` instantiated with fresh master secret
- **Key Rotation**: Not implemented for master secret (manual env var update)

#### Key Management Score: **85/100**
- ✅ Secure generation (HMAC-SHA256)
- ✅ Short TTL (30s) limits exposure
- ✅ Secure wipe on consumption
- ⚠️ No master key rotation (manual only)
- ⚠️ PLACEHOLDER fallback in daemon

---

### 2. D1 PREDATOR GATE TOKENS

#### Generation
- **Gate Key**: `RAND_bytes(32)`, `mlock()` if `lock_memory=true`
- **Token**: 32-byte value + 16-byte nonce + room_id + born_at_ns + sequence
- **Sequence**: Per-room monotonically increasing sequence numbers

#### Distribution
- **Birth**: `birth_token(room_id)` → returns token via `GateResult`
- **Delivery**: Application-level (not specified in PredatorGate)

#### Validation
1. **Fuel Check**: `COST_FLEX_VERIFY` fuel cost
2. **Expiry**: `token.is_alive(now_ms)` (30s TTL)
3. **Room Match**: `token.target_room == room_id`
4. **HMAC Verify**: `TokenEngine::verify_flex()` — constant-time compare
5. **Replay Protection**: Sequence set per room (`seen_sequences_[room_id]`)

#### Expiration
- **TTL**: 30 seconds (`TOKEN_MAX_AGE_NS = 30,000,000,000`)
- **Sequence Expiry**: Implicit via max age

#### Revocation
- **Consumption**: Token marked `CONSUMED`, removed from `tokens_`, secure wiped
- **Strike System**: 3 failed admits → `trigger_burn()` → `burn_all_tokens()`
- **Burn**: `burn_all_tokens()` → zeroize all tokens, gate_key, fuel, wipe caches

#### Emergency Invalidation
- **Burn All**: `trigger_burn()` → `burn_all_tokens()` → full wipe
- **SCRAMBLE_BOOT**: Gate key zeroized, tokens wiped

#### Key Management Score: **88/100**

---

### 3. D4 UNDISPUTED COIN (LIBSODIUM)

#### Generation
- **Input**: `CoinInput` { master_secret(32), hardware_dna(64), flow_cycle, sector_id, stack_id, entropy(32) }
- **Tick Salt**: `randombytes_buf(16)` XOR nanosecond timestamp (self-destructing)
- **PIN A**: `crypto_auth_hmacsha256` with master_secret (7 components)

#### Distribution
- **Mint**: `mint_undisputed(CoinInput)` → returns `UndisputedCoin` with `pin_a`, `timestamp_ns`, `sector_id`, `stack_id`
- **Tick Salt**: Self-destructs (cannot be regenerated) — temporal uniqueness

#### Validation
- **Freshness**: Configurable window (ms) → nanosecond comparison
- **Sector/Stack**: Must match expected input
- **PIN A**: Regenerated from input (without tick salt) and compared

#### Expiration
- **Freshness Window**: Configurable milliseconds
- **Tick Salt**: Self-destructs — cannot be replayed

#### Revocation
- **Wipe**: `wipe()` → `sodium_memzero` entire object
- **CoinInput::wipe()**: `sodium_memzero` on input

#### Emergency Invalidation
- **Wipe**: `wipe()` on compromise
- **CoinInput::wipe()**: Secure zeroization

#### Key Management Score: **85/100**

---

### 4. D4 FLEX TOKEN (LIBSODIUM PIN B)

#### Generation
- **Challenge Hash**: Fresh per loop, never reused
- **Tick Salt**: `randombytes_buf(16)` XOR timestamp (self-destructing)
- **PIN B**: SHA-256 (unkeyed) of flow_cycle + sector + stack + challenge_hash + tick_salt

#### Validation
- **Freshness**: Configurable window
- **Sector/Stack**: Must match expected input
- **PIN B**: Cannot regenerate tick salt → relies on correctness at mint

#### Key Management Score: **82/100**

---

### 5. D4 CROSSBOLT

#### Generation
- **PIN A**: HMAC-SHA256 (libsodium) — 7 components + 8-byte tick_salt
- **PIN B**: SHA-256 with timestamp binding (8 bytes timestamp)
- **BOLT**: Binding HMAC (PIN_A || PIN_B || timestamp + sector + stack)

#### Validation
- Freshness window check
- PIN A verification (recompute + sodium_memcmp)
- PIN B verification (with timestamp binding)
- BOLT verification (binding HMAC)

#### Key Management Score: **87/100**

---

### 5. D3 MONITUS PROOF ENGINE

#### Generation
- **Master Secret**: Configurable string
- **Hardware DNA**: Configurable string
- **Authority ID**: HMAC key for proof signature
- **Tick Salt**: `RAND_bytes(32)`

#### Derivation (6-Component HMAC)
```
HMAC-SHA256(authority_id, 
  master_secret || 0xFF,0xFE || 
  hardware_dna || 0xFF,0xFE || 
  flow_cycle || 0xFF,0xFE || 
  sector || 0xFF,0xFE || 
  entropy || 0xFF,0xFE || 
  tick_salt)
```

#### Proof Signature
```
HMAC-SHA256(master_secret, witness_a.undisputed_coin || witness_b.challenge_hash || flow_cycle_be)
```

#### Key Management Score: **82/100**

---

### 6. D3 EXECUTOR NODE — CRYPTO MISMATCH

#### CRITICAL: XOR INSTEAD OF HMAC
```cpp
// ProofEngine generates HMAC-SHA256
// ExecutorNode verifies XOR!

for (size_t i = 0; i < 32; ++i) {
    expected_signature[i] = witness_a.undisputed_coin[i] ^ witness_b.challenge_hash[i];
}
```

**This breaks the Dual Lock proof system** — HMAC generated, XOR verified.

#### Key Management Score: **45/100** — CRYPTO MISMATCH

---

### 6. PYTHON JUDGE SERVER

#### Key Lifecycle
- **Key**: Hardcoded `SECRET_KEY = b"SOVEREIGN_JUDGE_MASTER_KEY_CHANGE_IN_PRODUCTION"`
- **Generation**: Static in source code
- **Rotation**: None
- **Rotation**: None
- **TEST_MODE**: Bypasses ALL crypto when `SOVEREIGN_TEST_MODE=1`
- **Socket**: World-writable (0666)

#### Score: 42/100 — CRITICAL GAPS

---

### 6. SCRAMBLE_BOOT TOKEN LIFECYCLE (D1)

#### Boot Key Generation
```cpp
int fd = open("/dev/urandom", O_RDONLY);
read(fd, rooms_[room_id].boot_key, 32);
```

#### Delivery
- Unix socket delivery to room
- `RAMWiper::secure_zero(boot_key, 32)` after delivery

#### Rotation
- `rotate()` → `wipe_boot_keys()` → `destroy_all_sockets()` → `init()`
- `wipe_boot_keys()`: `RAMWiper::secure_zero(boot_key, 32)`

#### Halt
- `halt()`: `wipe_boot_keys()`, `destroy_all_sockets()`, `wipe_encrypted_env()`

#### Key Management Score: **76/100**

---

## KEY MANAGEMENT COMPARISON MATRIX

| Aspect | D1 C++ | D4 libsodium | D2 C++ | D2 Python | D3 Monitus | Python Judge |
|--------|--------|--------------|--------|-----------|------------|--------------|
| **Generation** | RAND_bytes + HW DNA | randombytes_buf + HW DNA | RAND_bytes | os.urandom | RAND_bytes | Hardcoded |
| **Storage** | SecureBuffer + mlock | Stack (wiped) | RAND_bytes + mlock | bytearray | String | Hardcoded |
| **Rotation** | Decoy (3hr) + Tick (0.27s) | Tick salt self-destruct | None | None | None | None |
| **Secure Wipe** | RAMWiper::secure_zero | sodium_memzero | wiper_.secure_zero | bytearray.clear() | wipe() | None |
| **Key Rotation** | Decoy (3hr) + Tick (0.27s) | Tick salt self-destruct | None | None | None | None |
| **Hardware Binding** | termux_dna (32B) | hardware_dna (64B) | None | None | hardware_dna | None |
| **Secure Memory** | SecureBuffer + mlock | Stack (wiped) | mlock optional | bytearray | String | None |
| **Replay Protection** | Tick salt (0.27s) + Cycle | Tick salt self-destruct | Sequence numbers | Slot-based | Flow cycle + timing | None |
| **Secure Wipe** | RAMWiper::secure_zero | sodium_memzero | wiper_.secure_zero | bytearray.clear() | wipe() | None |
| **Fail-Closed** | Yes | Yes | Yes | No (set membership) | Yes | No (TEST_MODE) |

---

## SCRAMBLE_BOOT KEY RECOVERY ANALYSIS

### Normal Rotation
1. `rotate()` called (periodic or on hostile MDM)
2. `wipe_boot_keys()` → `RAMWiper::secure_zero(boot_key, 32)`
3. `destroy_all_sockets()` → unlinks all room sockets
4. `init()` → `generate_boot_key()` from `/dev/urandom` → new keys
5. `create_room_socket()` → new sockets
6. `deliver_boot_key()` → new keys delivered via Unix socket

### Emergency Halt
1. `halt()` called
2. `wipe_boot_keys()` → `RAMWiper::secure_zero(boot_key, 32)`
3. `destroy_all_sockets()` → unlink all sockets
4. `wipe_encrypted_env()` → unsetenv all SOVEREIGN_ROOM_N
5. State → HALTED

### Force Recovery (War Mode)
```cpp
while (true) {
    destroy_room_socket(room_id);
    create_room_socket(room_id);
    generate_boot_key(room_id);
    deliver_boot_key(room_id);
    if (validate_room(room_id, now_ms)) break;
    usleep(WAR_MODE_RETRY_MS);
}
```

### Key Recovery Guarantees
| Property | Guarantee |
|----------|-----------|
| Forward Secrecy | Old boot keys wiped before new generated |
| No Key Reuse | `/dev/urandom` fresh each rotation |
| No Persistence | Boot keys only in memory, wiped on rotation |
| Forward Secrecy | Old keys unrecoverable after wipe |
| Compromise Recovery | Force recover retries until clean |

---

## TOKEN EXPIRATION & REVOCATION SUMMARY

| Token System | TTL | Revocation Mechanism | Emergency Invalidation |
|--------------|-----|---------------------|------------------------|
| UNDISPUTED Core | 0.27s (cycle) | dissolve()/deny() | SCRAMBLE_BOOT rotate |
| UNDISPUTED Decoy | 3 hours | rotate_decoy() | force_rotate() |
| FLEX Token | 30 seconds | invalidate(target_id) | burn_all_tokens() |
| PredatorGate Token | 30 seconds | consume → wipe | burn_all_tokens() |
| D4 UndisputedCoin | Freshness window | wipe() | wipe() |
| D4 FlexToken | Freshness window | wipe() | wipe() |
| D4 CrossBolt | Freshness window | wipe() | wipe() |
| D3 Monitus Proof | Flow cycle | wipe() | wipe() |
| ScrambleBoot Boot Keys | Rotation | wipe_boot_keys() | halt() → wipe |

---

## REVOCATION MECHANISMS COMPARISON

| System | Graceful Revocation | Emergency Invalidation | Audit Trail |
|--------|---------------------|------------------------|-------------|
| D1 UNDISPUTED | dissolve() / deny() | SCRAMBLE_BOOT rotate | cycle_id, room_binding preserved |
| D1 FLEX | invalidate(target_id) | burn_all_tokens() | GateStats records |
| D1 PredatorGate | Consumption → wipe | trigger_burn() → burn_all() | GateStats + strikes |
| D4 UndisputedCoin | wipe() | wipe() | None |
| D4 FlexToken | wipe() | wipe() | None |
| D4 CrossBolt | wipe() | wipe() | None |
| D3 Monitus | wipe() | wipe() | None |
| Python Judge | None | None | Logs only |
| Python ERM | None | None | Logs only |

---

## KEY RECOVERY AFTER COMPROMISE

| Scenario | D1 C++ | D4 libsodium | D2 C++ | Python |
|----------|--------|--------------|--------|--------|
| Master Key Compromise | Rotate env var + restart | Rotate env var + restart | Rotate gate_key + restart | Impossible (hardcoded) |
| Token Compromise | burn_all_tokens() | wipe() | burn_all_tokens() | trigger_burn() |
| Hardware Compromise | termux_dna rotation | hardware_dna rotation | N/A | N/A |
| SCRAMBLE_BOOT | Full mesh rotation | N/A | N/A | N/A |
| War Mode Recovery | force_recover() retries | N/A | N/A | N/A |

---

## RECOMMENDED KEY LIFECYCLE IMPROVEMENTS

### Immediate (P0)
1. **Remove Python Judge TEST_MODE** — eliminates FAIL-OPEN
2. **Rotate Python Judge SECRET_KEY** — hardcoded in source
3. **Fix Socket Permissions** — 0666 → 0600
4. **Remove TokenEngine PLACEHOLDER Fallback** — require env var
5. **Remove ERM Bridge Mock Fallback** — FAIL-OPEN vulnerability
6. **Fix D3 ExecutorNode XOR→HMAC** — crypto mismatch
7. **Wire JudgeBridge in Daemon** — currently disconnected
7. **Remove ERM Stub from D4** — breaks Censor

### Short Term (P1)
8. **Implement Master Key Rotation** for TokenEngine (HKDF-based)
8. **Add Key Rotation API** to TokenEngine/UndisputedCoin
9. **Implement Nonce Store** for replay protection (Judge, ERM, GL)
10. **Fix D3 ExecutorNode XOR→HMAC** — crypto mismatch
11. **Fix D3 CrossoverNode Timing-Only** — add HMAC verification
12. **Wire JudgeBridge in Daemon** — currently disconnected
13. **Remove ERM Stub from D4** — breaks Censor enforcement

### Medium Term (P2)
13. **Implement Key Rotation API** for all token systems
14. **Add Persistent Nonce Store** (RocksDB/Redis) for replay protection
15. **Implement Key Escrow** for disaster recovery
16. **Add HSM Support** for master secret storage
16. **Implement Automated Key Rotation** (cron + env var update)

---

## KEY LIFECYCLE COMPLIANCE CHECKLIST

| Requirement | D1 C++ | D4 libsodium | D2 C++ | D2 Python | D3 | Python Judge |
|-------------|--------|--------------|--------|-----------|----|--------------|
| ✅ Secure Generation | ✅ | ✅ | ✅ | ✅ | ✅ | ❌ (hardcoded) |
| ✅ Secure Storage | ✅ (mlock) | ✅ (stack) | ✅ (mlock) | ❌ (bytearray) | ✅ | ❌ (hardcoded) |
| ✅ Rotation | ✅ (decoy+tick) | ✅ (tick self-destruct) | ❌ | ❌ | ❌ | ❌ |
| ✅ Secure Wipe | ✅ (RAMWiper) | ✅ (sodium_memzero) | ✅ (wiper) | ❌ (clear) | ✅ | ❌ |
| ✅ Replay Protection | ✅ (tick+cycle) | ✅ (tick self-destruct) | ✅ (sequence) | ❌ | ❌ (timing) | ❌ |
| ✅ Fail-Closed | ✅ | ✅ | ✅ | ❌ | ✅ | ❌ (TEST_MODE) |
| ✅ Hardware Binding | ✅ (termux_dna) | ✅ (hardware_dna) | ❌ | ❌ | ✅ | ❌ |
| ✅ Key Rotation | ✅ (decoy+tick) | ✅ (tick self-destruct) | ❌ | ❌ | ❌ | ❌ |
| ✅ Revocation | ✅ (dissolve/deny) | ✅ (wipe) | ✅ (burn) | ❌ | ✅ (wipe) | ❌ |
| ✅ Emergency Invalidation | ✅ (SCRAMBLE_BOOT) | ✅ (wipe) | ✅ (burn) | ❌ | ✅ (wipe) | ❌ |
| ✅ Recovery | ✅ (rotate+reboot) | ✅ (re-mint) | ✅ (re-init) | ❌ | ✅ (wipe) | ❌ |

---

**Report Complete**: W3_TOKEN_KEY_LIFECYCLE_AUDIT.md  
**Classification**: INDEPENDENT SECURITY INVESTIGATION — READ-ONLY  
**Status**: ✅ COMPLETE