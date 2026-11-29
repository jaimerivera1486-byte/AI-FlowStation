# Mission 022 — FC_FLOW Undisputed/FLEX Protocol Reconstruction
## WP3: Cryptographic Authority and Token Architecture

**Date**: 2026-11-24  
**Repositories**: `Sovereign_PEU` (Division 1), `FC_FLOW-` (Division 4)  
**Evidence Classification**: VERIFIED / CONFLICTING / PROPOSED  

---

## Executive Summary

The FC_FLOW cryptographic architecture defines **two distinct token hierarchies** with fundamentally different cryptographic primitives:

| Token | Authority | Primitive | Purpose | Lifetime |
|-------|-----------|-----------|---------|----------|
| **Undisputed Coin** | **ROOT** (Single Authority) | HMAC-SHA256 (keyed) | External → Room 0 entry, mesh derivation | 0.27s per cycle (tick-salt) |
| **FLEX Token** | Subordinate | HMAC-SHA256 (keyed) | Internal room-to-room hops | 30 seconds (TTL) |

**Critical Rule**: **UNDISPUTED IS THE SINGLE AUTHORITY. FLEX IS SUBORDINATE.** Never peer bosses.

---

## Undisputed Coin — Division 1 Implementation (VERIFIED)

### File: `Sovereign_PEU/src/burners/undisputed_coin.hpp/.cpp`

### 6-Component Hidden Derivation
```cpp
// Components (ALL SIX required simultaneously):
// 1. master_secret        — 32-64 bytes (decoy visible, real hidden)
// 2. termux_dna           — Hardware DNA (SD card, 64 bytes)
// 3. cycle_id             — uint64_t (which 0.27s tick)
// 4. room_id              — uint8_t (0-5, room binding)
// 5. cycle_entropy        — Mesh-generated entropy (32 bytes)
// 6. tick_salt            — 16 bytes, lives 0.27s then GONE
//
// HMAC-SHA256 keyed with sovereign_orcid (ORCID = authority ID)
// Result: 32-byte live_hash (UndisputedCore.live_hash)
```

### Decoy Layer (Visible Bait)
```cpp
// DecoyMasterKey — looks like full access
// SHA256(master_secret | termux_dna | timestamp)
// 3-hour rotation
// Using it = check-in to Room 5 (SIT) — TRAP
```

### Key Structures
```cpp
struct DecoyMasterKey {
    std::array<uint8_t, 32> key_hash;
    int64_t issued_at;
    int64_t expires_at;      // +3 hours
    std::string sovereign_tag;
    bool is_alive(int64_t now) const;
};

struct UndisputedCore {
    uint64_t cycle_id;
    uint8_t room_binding;    // Room binding enforced
    std::array<uint8_t, 32> live_hash;
    bool valid;
};
```

### Validation Rules (VERIFIED)
1. **Wrong cycle = invalid** — already gone (0.27s lifetime)
2. **Wrong room = invalid** — token is room-bound
3. **Already dissolved = invalid** — `valid == false`
4. **Empty hash = invalid** — never derived properly

### Dissolve vs Deny
```cpp
void dissolve(UndisputedCore& core) {
    core.valid = false;
    core.live_hash.fill(0);  // Wipe live hash
    // cycle_id, room_binding stay for audit
    // DECOY SURVIVES — bait still live
}

void deny(UndisputedCore& core, bool route_to_sit = true) {
    core.valid = false;
    core.live_hash.fill(0);
    if (route_to_sit) set_sit_ops(true);  // ATTACKER PATH → Room 5
}
```

### Tick Salt — The Time Machine Component
```cpp
// Lives EXACTLY 0.27 seconds
// Generated from OS entropy (RAND_bytes)
// Never stored
// Wiped IMMEDIATELY after derivation
// This is the component they can NEVER get in time
```

---

## FLEX Token — Division 1 Implementation (VERIFIED)

### File: `Sovereign_PEU/src/burners/token.hpp/.cpp`

### Structure
```cpp
struct FlexToken {
    uint8_t source_room;
    uint8_t target_room;
    int64_t issued_at;
    int64_t expires_at;      // +30 seconds (FLEX_TTL_SECONDS)
    TokenHash token_hash;    // 32-byte HMAC-SHA256
    
    // TWO-FACTOR VALIDATION:
    bool factor_one;   // Source room vouched (set at mint)
    mutable bool factor_two;  // Hash verified (set by verify_flex())
    
    bool is_alive(int64_t now_ms) const;
    bool is_valid(int64_t now_ms) const {
        return factor_one && factor_two && is_alive(now_ms);
    }
};
```

### Mint Process
```cpp
FlexToken mint_flex(uint8_t source_room, uint8_t target_room, int64_t timestamp) {
    FlexToken token{};
    token.source_room = source_room;
    token.target_room = target_room;
    token.issued_at = timestamp;
    token.expires_at = timestamp + 30;  // 30 second TTL
    token.factor_one = true;   // Source room vouches
    token.factor_two = false;  // Set by verify_flex()
    
    // Message: [source(1)] [target(1)] [timestamp(8)] = 10 bytes
    // HMAC-SHA256(master_secret, message) → token_hash
    return token;
}
```

### Verify Process (Constant-Time)
```cpp
bool verify_flex(const FlexToken& token, int64_t now) {
    // 1. Time window check
    if (!token.is_alive(now)) return false;
    
    // 2. Re-derive expected hash
    // Message: [source] [target] [issued_at]
    // HMAC-SHA256(master_secret, message) → expected
    
    // 3. Constant-time compare (XOR all bytes)
    uint8_t diff = 0;
    for (int i = 0; i < 32; i++) diff |= (token.token_hash[i] ^ expected[i]);
    
    // 4. Set factor_two on success
    if (diff == 0) token.factor_two = true;
    return diff == 0;
}
```

### Key Properties
- **30-second TTL** — Short-lived, auto-expiring
- **Two-factor** — Source vouches (factor_one) + HMAC verifies (factor_two)
- **Room-to-room binding** — Source and target encoded in hash
- **Constant-time compare** — Timing attack resistant
- **SecureBuffer** — mlock'd, auto-wipes on destroy

---

## Division 4 FC_FLOW — Protocol Evolution (VERIFIED)

### File: `FC_FLOW-/core_engine/include/fc_flow/coin/undisputed_coin.hpp`

### Undisputed Coin (Pin A Only)
```cpp
// PIN A ONLY — HMAC-SHA256 keyed proof
// Bound to: master_secret (32) + hardware_dna (64) + flow_cycle + sector_id + stack_id + entropy (32) + tick_salt
// Output: 32-byte HMAC-SHA256 proof (Pin A)
// Timestamp salt expires — proof cannot be replicated after window closes

struct alignas(8) UndisputedCoin {
    std::array<uint8_t, 32> pin_a;       // HMAC-SHA256 keyed proof
    uint64_t timestamp_ns;               // nanosecond tick salt — self-destructs
    uint8_t sector_id;                   // 0-6 (S0-S6)
    uint8_t stack_id;                    // 0x01 PEU / 0x02 FLOWSTATION
    uint8_t reserved[6];
};
static_assert(sizeof(UndisputedCoin) == 48, "UndisputedCoin must be 48 bytes");
```

### FLEX Token (Pin B Only)
```cpp
// PIN B ONLY — SHA-256 unkeyed challenge/response
// Flows OPPOSITE direction from Undisputed Coin
// Cross-validates at every loop (default: every 3 loops)
// Heterogeneous primitives:
//   Undisputed: HMAC-SHA256 (keyed) — requires master_secret
//   FlexToken:  SHA-256 (unkeyed) — no key dependency
// Compromising master_secret CANNOT forge both witnesses simultaneously

struct alignas(8) FlexToken {
    std::array<uint8_t, 32> pin_b;       // SHA-256 unkeyed proof
    uint64_t timestamp_ns;               // nanosecond tick salt — self-destructs
    uint8_t sector_id;                   // 0-6 (S0-S6)
    uint8_t stack_id;                    // 0x01 PEU / 0x02 FLOWSTATION
    uint8_t reserved[6];
};
static_assert(sizeof(FlexToken) == 48, "FlexToken must be 48 bytes");
```

### Cross-Validation Protocol
```
Top Loop (S0→S1→S2):     Undisputed Coin (HMAC-SHA256, keyed)
Bottom Loop (S3→S4→S5):  FlexToken (SHA-256, unkeyed)
Crossover (S3):          BOTH must validate — heterogeneous redundancy
```

**Security Property**: Compromising `master_secret` allows forging Pin A but NOT Pin B (different primitive, no key).

---

## Protocol Generations — Contradictions (CONFLICTING)

| Aspect | Division 1 (PEU) | Division 4 (FC_FLOW) | Division 5 (Adapter) | Status |
|--------|------------------|----------------------|---------------------|--------|
| **Undisputed Components** | 6 (secret, dna, cycle, room, entropy, tick_salt) | 7 (secret, dna, cycle, sector, stack, entropy, tick_salt) | 6 (matches Div 1) | **CONFLICTING** |
| **FLEX Primitive** | HMAC-SHA256 (keyed) | SHA-256 (unkeyed) | HMAC-SHA256 (matches Div 1) | **CONFLICTING** |
| **FLEX TTL** | 30 seconds | Not specified (cycle-based) | 30 seconds | **CONFLICTING** |
| **Structure Size** | FlexToken = variable | FlexToken = 48 bytes (Pin B only) | Variable | **CONFLICTING** |
| **Room/Sector Mapping** | 6 rooms (0-5) | 7 sectors (S0-S6) | 6 rooms | **CONFLICTING** |
| **Stack ID** | Not present | 0x01 PEU / 0x02 FLOWSTATION | Not present | **CONFLICTING** |

---

## FLEX Specializations — PROPOSED (Not Implemented)

### Headers Reference (Division 1 `mesh_types.h` / Division 4 headers)
```cpp
// Possible categories mentioned but NOT implemented:
enum class FlexType {
    FLEX_BASE = 0,      // Standard room-to-room
    FLEX_LOCK = 1,      // LogicLock integration
    FLEX_MESH = 2,      // Mesh-wide broadcast
    FLEX_FUEL = 3,      // Fuel/energy operations
    FLEX_SHARD = 4,     // Composable authorization shards
};
```

### Evidence Status
| Specialization | Header Reference | Implementation | Tests | Status |
|----------------|------------------|----------------|-------|--------|
| FLEX_BASE | ✅ | ✅ (standard mint/verify) | ✅ | **VERIFIED** |
| FLEX_LOCK | ✅ (mentioned) | ❌ | ❌ | **PROPOSED** |
| FLEX_MESH | ✅ (mentioned) | ❌ | ❌ | **PROPOSED** |
| FLEX_FUEL | ✅ (mentioned) | ❌ | ❌ | **PROPOSED** |
| FLEX_SHARD | ✅ (mentioned) | ❌ | ❌ | **PROPOSED** |

**Conclusion**: FLEX specializations are **design intentions only** — no implementation evidence exists in any division.

---

## CrossBolt — Dual-Witness Protocol (VERIFIED)

### File: `FC_FLOW-/core_engine/src/crypto/crossbolt.cpp`

### Structure
```cpp
struct CrossBolt {
    std::array<uint8_t, 32> pin_a;       // HMAC-SHA256 (keyed)
    std::array<uint8_t, 32> pin_b;       // SHA-256 (unkeyed)
    std::array<uint8_t, 32> bolt;        // Binding HMAC
    uint64_t timestamp_ns;
    uint8_t sector_id;
    uint8_t stack_id;
    uint8_t reserved[6];
}; // 112 bytes total
```

### Fire Process (libsodium)
```cpp
// PIN A: HMAC-SHA256
// Input: master_secret(32) + hardware_dna(64) + flow_cycle(8) + sector_id(1) + stack_id(1) + entropy(32) + tick_salt(8) = 146 bytes
// Key: master_secret
crypto_auth_hmacsha256(pin_a, pin_a_input, pin_a_input_size, master_secret)

// PIN B: SHA-256
// Input: flow_cycle(8) + sector_id(1) + stack_id(1) + entropy(32) + timestamp_ns(8) = 50 bytes
crypto_hash_sha256(pin_b, pin_b_input, pin_b_input_size)

// BOLT: Binding HMAC
// Input: pin_a(32) + pin_b(32) + timestamp_ns(8) + sector_id(1) + stack_id(1) = 74 bytes
// Key: master_secret
crypto_auth_hmacsha256(bolt, bolt_input, bolt_input_size, master_secret)
```

### Verification
- Freshness window: 500ms default
- Re-derives both pins + bolt
- Constant-time compare (sodium_memcmp)
- Sector/stack ID validation

---

## 8CV Engine — Resource Architecture (VERIFIED)

### File: `Sovereign_PEU/src/core/eight_cv.hpp/.cpp`

### Tick Constants
```cpp
static constexpr int64_t TICK_INTERVAL_US = 270000;  // 0.27s
static constexpr uint32_t TICK_REPLENISH = 30u;      // per room per tick
static constexpr uint32_t ROOM_ENERGY_UNITS = 300u;  // per room
static constexpr uint8_t TOTAL_ROOMS = 6;
```

### Tick Pipeline (Every 0.27s)
```
1. Replenish room energy (+30, max 300)
2. Run figure-8 token flow (FCFlowCore)
3. Stabilizer taxes rooms → feeds bank → feeds AI
4. Background refill (Cookie Monster + TuRF) — OFF hot path
5. Validate ALL tokens in flight (predator mode — live not reactive)
6. Health check — critical energy rooms
```

### Energy System
- **Total mesh capacity**: 1,800 units (6 × 300)
- **Stabilizer tax**: 50/room/tick → reserves for AI
- **Net active per room**: 250 units
- **Buzzkill zap cost**: 10 units (emergency reserve)

---

## Division 5 Adapter — Current State

### File: `AI-FlowStation/include/peu/peu_adapter.hpp`

```cpp
class PEUAdapter {
    // Authentication & Authorization
    virtual bool authenticate_operator(const std::string& credentials) = 0;
    virtual bool validate_undisputed_token(const std::string& token) = 0;
    virtual bool validate_flex_token(const std::string& token) = 0;
    virtual bool request_green_light(const std::string& operation, const std::string& justification) = 0;
    // ... fuel, ERM, Buzzkill, Unix Relay, Status, Scramble Boot, Shutdown
};
```

### Implementation: `AI-FlowStation/src/peu/peu_adapter.cpp`
```cpp
bool request_green_light(const std::string& operation, const std::string& justification) override {
    if (operation.empty() || justification.empty()) return false;
    if (operation == "execute_mission" || operation == "deploy_foundation" || 
        operation.rfind("ai_inference:", 0) == 0 ||
        operation == "pipeline_lock" || operation == "pipeline_integrate" || 
        operation == "pipeline_verify" || operation == "shell_execute_privileged") {
        return true;  // STUB: grants based on operation name pattern
    }
    return false;  // STUB: denies everything else
}
```

**Status**: **STUB** — Operation-name matching only, no cryptographic grant verification.

---

## Evidence Summary

| Finding | Classification | Evidence |
|---------|----------------|----------|
| Undisputed 6-component derivation | **VERIFIED** | `undisputed_coin.cpp` lines 202-283 |
| Decoy layer (3hr rotation) | **VERIFIED** | `undisputed_coin.cpp` lines 66-99 |
| Tick salt (0.27s lifespan) | **VERIFIED** | `undisputed_coin.cpp` lines 378-418 |
| Dissolve vs Deny (SIT routing) | **VERIFIED** | `undisputed_coin.cpp` lines 331-360 |
| FLEX 30s TTL + two-factor | **VERIFIED** | `token.cpp` lines 84-182 |
| Constant-time HMAC verify | **VERIFIED** | `token.cpp` lines 162-168 |
| Div 4 Pin A (HMAC) vs Pin B (SHA-256) | **VERIFIED** | `crossbolt.cpp` lines 64-130 |
| Div 4 Heterogeneous primitives | **VERIFIED** | `flex_token.hpp` comments |
| 8CV 0.27s tick pipeline | **VERIFIED** | `eight_cv.cpp` lines 92-124 |
| CrossBolt libsodium implementation | **VERIFIED** | `crossbolt.cpp` lines 49-246 |
| Div 1 vs Div 4 protocol conflicts | **CONFLICTING** | Component count, primitive, TTL, structure differ |
| FLEX specializations | **PROPOSED** | Headers only, no implementation |
| Div 5 PEU adapter | **SIMULATED** | Operation-name matching only |

---

## Critical Contradictions Requiring Resolution

1. **FLEX Primitive Mismatch**: Div 1 = HMAC-SHA256 (keyed), Div 4 = SHA-256 (unkeyed). Which is correct for room-to-room?
2. **Undisputed Components**: Div 1 = 6 (room_id), Div 4 = 7 (sector_id + stack_id). Different binding semantics.
3. **Structure Sizes**: Div 1 FlexToken variable, Div 4 = 48 bytes fixed. Serialization incompatible.
4. **Sector vs Room Mapping**: Div 1 6 rooms, Div 4 7 sectors (S0-S6). Different topologies.
5. **Stack ID**: Div 4 adds stack_id (PEU/FLOWSTATION), Div 1 has no equivalent.

**Recommendation**: Adopt Division 1 as authoritative for PEU governance (Undisputed/FLEX), Division 4 for FC_FLOW mesh crypto (CrossBolt/8CV). Do not merge protocols.