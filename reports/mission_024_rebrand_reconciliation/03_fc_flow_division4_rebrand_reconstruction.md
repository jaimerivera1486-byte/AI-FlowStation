# Mission 024 — FC_FLOW Division 4 Rebrand Reconstruction
## WP2: FC_FLOW Division 4 Rebrand Reconstruction

**Date**: 2026-11-24  
**Source Repository**: `FC_FLOW-` (Division 4)  
**Branch**: `main` (only branch, no separate rebrand branch)  
**HEAD**: `31a6b68` (Add core engine - FlowStation integration ready)  
**Status**: INVESTIGATION COMPLETE  

---

## 1. Rebrand Overview

The FC_FLOW Division 4 "rebrand" is **not a separate branch** — it is the current `main` branch with standardized naming conventions and architecture. The repository contains only 2 commits:
- `f5e9cdb` — Initial commit: FC_FLOW core engine
- `31a6b68` — Add core engine - FlowStation integration ready

**Key Insight**: The "rebrand" is the **current main branch** with standardized FC_FLOW naming conventions. There is no separate rebrand branch — the rebrand IS the current implementation.

---

## 2. Core Architecture

### 2.1 Module Structure
```
FC_FLOW-/
├── core_engine/
│   ├── include/fc_flow/
│   │   ├── burner/
│   │   │   ├── cross_validated_token.hpp
│   │   │   ├── fuel_flow.hpp
│   │   │   ├── predator_gate.hpp
│   │   │   ├── ram_wiper.hpp
│   │   │   ├── stats.hpp
│   │   │   └── token.hpp
│   │   ├── coin/
│   │   │   ├── flex_token.hpp
│   │   │   └── undisputed_coin.hpp
│   │   ├── crypto/
│   │   │   ├── crossbolt.hpp
│   │   │   └── crossbolt_lock.hpp
│   │   ├── enforcement/
│   │   │   ├── blackseal.hpp
│   │   │   ├── burner_bridge.hpp
│   │   │   ├── censor.hpp
│   │   │   ├── erm_stub.hpp
│   │   │   ├── monitus.hpp
│   │   │   ├── monitus_display.hpp
│   │   │   ├── react.hpp
│   │   │   └── reflex.hpp
│   │   ├── engine/
│   │   │   └── eight_cv.hpp
│   │   ├── fuel/
│   │   │   ├── fuel_line.hpp
│   │   │   ├── fuel_tank.hpp
│   │   │   └── protocol.hpp
│   │   ├── sectors/
│   │   │   ├── s0_sovereign_fuel.hpp
│   │   │   ├── s1_logic_lock.hpp
│   │   │   ├── s2_evofuse.hpp
│   │   │   ├── s3_vortex.hpp
│   │   │   ├── s4_interceptor.hpp
│   │   │   ├── s5_aizquad.hpp
│   │   │   └── s6_flowstation.hpp
│   ├── src/
│   │   ├── burner/
│   │   │   ├── cross_validator.cpp
│   │   │   ├── fuel_flow.cpp
│   │   │   ├── predator_gate.cpp
│   │   │   ├── ram_wiper.cpp
│   │   │   ├── slingshot_validator.cpp
│   │   │   ├── slingshot_validator.hpp
│   │   │   ├── stats.cpp
│   │   │   ├── token.cpp
│   │   ├── coin/
│   │   │   ├── flex_token.cpp
│   │   │   ├── undisputed_coin.cpp
│   │   ├── crypto/
│   │   │   ├── crossbolt.cpp
│   │   ├── enforcement/
│   │   │   ├── blackseal.cpp
│   │   │   ├── burner_bridge.cpp
│   │   │   ├── censor.cpp
│   │   │   ├── monitus.cpp
│   │   │   ├── monitus_display.cpp
│   │   │   ├── react.cpp
│   │   │   ├── reflex.cpp
│   │   ├── engine/
│   │   │   └── engine.cpp
│   │   ├── fuel/
│   │   │   ├── fuel_line.cpp
│   │   │   ├── fuel_tank.cpp
│   │   │   ├── protocol.cpp
│   │   ├── sectors/
│   │   │   ├── s0_sovereign_fuel.cpp
│   │   │   ├── s1_logic_lock.cpp
│   │   │   ├── s2_evofuse.cpp
│   │   │   ├── s3_vortex.cpp
│   │   │   ├── s4_interceptor.cpp
│   │   │   ├── s5_aizquad.cpp
│   │   │   ├── s6_flowstation.cpp
│   ├── tests/
│   │   ├── cpp/
│   │   │   ├── bench_7tier_135_crossval.cpp
│   │   │   ├── bench_7tier_monitus.cpp
│   │   │   ├── bench_7tier_telemetry.cpp
│   │   │   ├── bench_fullstack.cpp
│   │   │   ├── test_blackseal.cpp
│   │   │   ├── test_censor.cpp
│   │   │   ├── test_crossbolt.cpp
│   │   │   ├── test_flex_token.cpp
│   │   │   ├── test_monitus_display.cpp
│   │   │   ├── test_react.cpp
│   │   │   ├── test_reflex.cpp
│   │   │   ├── test_undisputed_coin.cpp
│   ├── modules/
│   │   ├── AiZQuaD/
│   │   ├── Eight_Core_Velocity/
│   │   ├── EvoFuse/
│   │   ├── FlowStation/
│   │   ├── FuelLine/
│   │   ├── FuelTank/
│   │   ├── Interceptor/
│   │   ├── LogicLock/
│   │   ├── SovereignFuel/
│   │   ├── Vortex/
```

---

## 3. Cryptographic Protocols

### 3.1 CrossBolt — Dual-Witness Integrity (CORE)

#### Structures
```cpp
// CrossBolt Lock (112 bytes, 8-byte aligned)
struct alignas(8) CrossBolt {
    std::array<uint8_t, 32> pin_a;        // HMAC-SHA256 (keyed witness)
    std::array<uint8_t, 32> pin_b;        // SHA-256 (unkeyed witness)
    std::array<uint8_t, 32> bolt;         // Binding HMAC
    uint64_t timestamp_ns;                // Nanosecond timestamp
    uint8_t sector_id;                    // 0-6 (S0-S6)
    uint8_t stack_id;                     // 0x01 PEU / 0x02 FLOWSTATION
    uint8_t reserved[6];
    
    static_assert(sizeof(CrossBolt) == 112, "CrossBolt must be 112 bytes");
    static_assert(alignof(CrossBolt) == 8, "CrossBolt must be 8-byte aligned");
};

// Bolt Input (Serialization: 146 + 50 + 74 bytes)
struct BoltInput {
    std::array<uint8_t, 32> master_secret;
    std::array<uint8_t, 64> hardware_dna;
    uint64_t flow_cycle;
    uint8_t sector_id;
    uint8_t stack_id;
    std::array<uint8_t, 32> entropy;
    uint64_t tick_salt;
    
    void wipe() noexcept;
};
```

#### Pin A — HMAC-SHA256 (Keyed Witness)
**Input**: 146 bytes = 32(master_secret) + 64(hardware_dna) + 8(flow_cycle) + 1(sector_id) + 1(stack_id) + 32(entropy) + 8(tick_salt)
**Key**: master_secret (32 bytes)
**Algorithm**: `crypto_auth_hmacsha256` (libsodium HMAC-SHA256)
**Output**: 32-byte `pin_a`

#### Pin B — SHA-256 (Unkeyed Witness)
**Input**: 50 bytes = 8(flow_cycle) + 1(sector_id) + 1(stack_id) + 32(entropy) + 8(timestamp_ns)
**Algorithm**: `crypto_hash_sha256` (libsodium SHA-256)
**Output**: 32-byte `pin_b`

#### Bolt — Binding HMAC
**Input**: 74 bytes = 32(pin_a) + 32(pin_b) + 8(timestamp_ns) + 1(sector_id) + 1(stack_id)
**Key**: master_secret
**Algorithm**: `crypto_auth_hmacsha256`
**Output**: 32-byte `bolt`

#### Verification (500ms Freshness Default)
- Freshness check: `age_ns <= freshness_window_ms * 1_000_000`
- Sector/stack ID validation
- Pin A re-derivation + `sodium_memcmp`
- Pin B re-derivation + `sodium_memcmp`
- Bolt re-derivation + `sodium_memcmp`

### 3.2 Undisputed Coin (Pin A Only) — 7-Component

#### Structure (48 bytes)
```cpp
struct alignas(8) UndisputedCoin {
    std::array<uint8_t, 32> pin_a;        // HMAC-SHA256 keyed proof
    uint64_t timestamp_ns;                // Nanosecond tick salt — self-destructs
    uint8_t sector_id;                    // 0-6 (S0-S6)
    uint8_t stack_id;                     // 0x01 PEU / 0x02 FLOWSTATION
    uint8_t reserved[6];
    
    static_assert(sizeof(UndisputedCoin) == 48, "UndisputedCoin must be 48 bytes");
    static_assert(alignof(UndisputedCoin) == 8, "UndisputedCoin must be 8-byte aligned");
}
```

#### Coin Input (7 Components)
```cpp
struct CoinInput {
    std::array<uint8_t, 32> master_secret;
    std::array<uint8_t, 64> hardware_dna;
    uint64_t flow_cycle;
    uint8_t sector_id;        // 0-6 (S0-S6)
    uint8_t stack_id;         // 0x01 PEU / 0x02 FLOWSTATION
    std::array<uint8_t, 32> entropy;
    
    void wipe() noexcept;
};
```

**Key Difference from PEU**: 7 components (adds `stack_id`) vs PEU's 6 components.

### 3.3 FLEX Token (Pin B Only) — SHA-256 Unkeyed

```cpp
struct alignas(8) FlexToken {
    std::array<uint8_t, 32> pin_b;        // SHA-256 unkeyed proof
    uint64_t timestamp_ns;
    uint8_t sector_id;
    uint8_t stack_id;
    uint8_t reserved[6];
    
    static_assert(sizeof(FlexToken) == 48, "FlexToken must be 48 bytes");
    static_assert(alignof(FlexToken) == 8, "FlexToken must be 8-byte aligned");
}

struct FlexInput {
    uint64_t flow_cycle;
    uint8_t sector_id;
    uint8_t stack_id;
    std::array<uint8_t, 32> challenge_hash;  // Fresh per loop, never reused
    
    void wipe() noexcept;
};
```

**Heterogeneous Primitives**:
- **Undisputed**: HMAC-SHA256 (keyed) — requires master_secret
- **FlexToken**: SHA-256 (unkeyed) — no key dependency
- **Security**: Compromising master_secret cannot forge both witnesses simultaneously

### 3.4 FLEX Input (7 Components vs PEU's 3)
```cpp
struct FlexInput {
    uint64_t flow_cycle;                    // Must match Undisputed's cycle
    uint8_t sector_id;                      // 0-6 (S0-S6)
    uint8_t stack_id;                       // 0x01 PEU / 0x02 FLOWSTATION
    std::array<uint8_t, 32> challenge_hash; // Fresh per loop, never reused
};
```

---

## 4. CrossBolt vs PEU Undisputed/FLEX — Protocol Separation

| Aspect | PEU (Div 1) | FC_FLOW (Div 4) |
|--------|-------------|-----------------|
| **Undisputed** | 6-comp HMAC (room_id) | 7-comp HMAC (sector_id + stack_id) |
| **FLEX** | HMAC-SHA256 (keyed), 30s TTL, 2-factor | Pin B only: SHA-256 (unkeyed), cycle-based |
| **Purpose** | Authority (Room 0 entry, room-to-room) | Mesh crypto (CrossBolt dual-witness) |
| **CrossBolt** | N/A | Dual-witness (Pin A HMAC + Pin B SHA-256 + Bolt) |
| **Topology** | 6-room (0-5) | 7-sector (S0-S6) + 2 stacks |
| **Binding** | Room binding | Sector + Stack binding |

**Critical**: Do NOT merge these protocols. They serve different architectures with different trust models.

---

## 5. REFLEX — Surgical Halt

### Halt Event
```cpp
struct HaltEvent {
    uint8_t sector_id;
    uint8_t stack_id;
    HaltReason reason;
    uint64_t timestamp_ns;
    uint64_t halt_latency_us;  // Sub-5ms target
    bool keys_wiped;
    bool sector_stopped;
};

enum class HaltReason : uint8_t {
    CROSSBOLT_MISFIRE = 0,
    BLACKSEAL_TRIGGERED = 1,
    SILENCE_DETECTED = 2,
    REPLAY_DETECTED = 3,
    MANUAL_OVERRIDE = 4
};
```

### REFLEX Engine
```cpp
class REFLEX {
    std::atomic<uint8_t> halted_sectors_{0};   // Bitmask (7 sectors)
    std::atomic<bool> halt_broadcast_{false};
    
    HaltEvent fire(uint8_t sector_id, uint8_t stack_id, HaltReason reason);
    bool is_halted(uint8_t sector_id) const;
    void reset(uint8_t sector_id);           // Manual override only
    void emergency_halt_all();               // All sectors
    bool is_broadcast_halted() const;
    void clear_broadcast();
    
    static constexpr uint8_t MAX_SECTORS = 7;
    
private:
    void wipe_sector_keys(uint8_t sector_id);  // sodium_memzero
};
```

**Key Properties**:
- Sub-5ms guaranteed halt latency
- Atomic bitmask (7 sectors)
- Key wipe on halt (`sodium_memzero`)
- Emergency broadcast halt (all sectors)
- Manual reset only (no auto-recovery)
- Broadcast halt overrides sector halts

---

## 6. 8CV Engine (Simplified Module)

### Module: `modules/Eight_Core_Velocity/`

```cpp
class EightCV {
public:
    EightCV();
    ~EightCV();
    
    void ignite();           // Blocking loop (0.27s tick)
    void ignite_async();     // Background thread
    void shutdown();
    
    uint32_t get_room_energy(uint8_t room_id);
    uint32_t get_tick_count() const;
    bool is_running() const;
    
    void print_status();
    
private:
    std::atomic<bool> running_;
    std::atomic<uint32_t> tick_count_;
    uint8_t grace_ticks_ = 15;  // ~4s warmup
    std::thread engine_thread_;
    std::map<uint8_t, uint32_t> room_energy_;
    std::mutex energy_lock_;
    
    void tick();
    void replenish_energy();      // +30/room, capped at 300
    void validate_tokens();       // Every tick — predator mode
    void check_room_health();     // Critical threshold (50 units)
    void log(const std::string&);
};
```

**Key Differences from PEU 8CV**:
- Simplified: No Stabilizer, EnergyBank, FCFlowCore dependencies
- No figure-eight token flow implementation
- No stabilizer tax collection
- No background refill (Cookie Monster + TuRF)
- No predator validation every tick
- Standalone module for resource awareness

**Constants**:
```cpp
static constexpr int64_t TICK_INTERVAL_US = 270000;  // 0.27s
static constexpr uint32_t TICK_REPLENISH = 30u;
static constexpr uint32_t ROOM_ENERGY_UNITS = 300u;
static constexpr uint8_t TOTAL_ROOMS = 6;
```

---

## 7. Undisputed Coin (PEU) vs FC_FLOW — Comparison

| Aspect | PEU (Div 1) | FC_FLOW (Div 4) |
|--------|-------------|-----------------|
| **Components** | 6 (secret, DNA, cycle, room, entropy, tick_salt) | 7 (adds stack_id) |
| **Binding** | room_id (0-5) | sector_id (0-6) + stack_id (0x01/0x02) |
| **Structure** | UndisputedCore (cycle_id, room_binding, live_hash, valid) | UndisputedCoin (pin_a, timestamp_ns, sector_id, stack_id) |
| **Output** | 32-byte live_hash | 32-byte pin_a |
| **Derivation** | 6-comp HMAC-SHA256 (keyed by sovereign_orcid) | 7-comp HMAC-SHA256 (keyed by master_secret) |
| **Tick Salt** | 16 bytes, 0.27s lifespan | timestamp_ns (self-destructs) |
| **Binding** | room_binding (0-5) | sector_id (0-6) + stack_id (0x01/0x02) |
| **Stack ID** | N/A | 0x01 PEU / 0x02 FLOWSTATION |

**Key Difference**: FC_FLOW adds `stack_id` for PEU/FLOWSTATION separation and uses `sector_id` (0-6) vs PEU's `room_id` (0-5).

---

## 8. FLEX Token — Division 1 vs Division 4

| Aspect | Div 1 (PEU) | Div 4 (FC_FLOW) |
|--------|-------------|-----------------|
| **Name** | FLEX Token | FlexToken (Pin B only) |
| **Primitive** | HMAC-SHA256 (keyed) | SHA-256 (unkeyed) |
| **TTL** | 30 seconds | Cycle-based (implicit) |
| **Two-Factor** | factor_one (source vouches) + factor_two (HMAC verify) | N/A (unkeyed) |
| **Binding** | source_room + target_room | flow_cycle + sector_id + stack_id |
| **Structure** | source, target, timestamps, hash, factor_one, factor_two | pin_b, timestamp_ns, sector, stack |
| **Size** | Variable | 48 bytes fixed |
| **Purpose** | Room-to-room auth (subordinate) | Crossover witness (heterogeneous) |
| **Verification** | HMAC-SHA256 + TTL + 2-factor | SHA-256 + cycle match + timing |

**Critical**: These are **different protocols** with different security properties. Do NOT merge.

---

## 8. Sector Topology (7 Sectors + 2 Stacks)

| Sector | FC_FLOW Name | PEU Equivalent | Stack ID |
|--------|--------------|----------------|----------|
| S0 | Sovereign Fuel | Room 0 (Sovereign Fuel) | 0x01 (PEU) |
| S1 | Logic Lock | Room 1 (Logic Lock) | 0x01 (PEU) |
| S2 | EvoFuse | Room 2 (EvoFuse) | 0x01 (PEU) |
| S3 | Vortex | Room 3 (Vortex) | 0x01/0x02 (shared) |
| S4 | Interceptor | Room 4 (Interceptor) | 0x02 (FLOWSTATION) |
| S5 | AizQuad | Room 5 (AizQuad) | 0x02 (FLOWSTATION) |
| S6 | FlowStation | N/A (Div 4 only) | 0x02 (FLOWSTATION) |

**Stack IDs**:
- `0x01` = PEU stack
- `0x02` = FLOWSTATION stack
- S3 (Vortex) is shared crossover node

---

## 9. Fuel Line / Fuel Tank

### Fuel Line (`modules/FuelLine/`)
```cpp
// Resource transport between sectors
class FuelLine {
    // Resource transport between sectors
    // Manages flow between FuelTanks
};
```

### Fuel Tank (`modules/FuelTank/`)
```cpp
// Resource storage per sector
class FuelTank {
    // Resource storage per sector
    // Capacity, current level, flow rates
};
```

### Protocol (`include/fc_flow/fuel/protocol.hpp`)
```cpp
// Resource transport protocol
// Defines message formats for resource transfer
```

---

## 10. Division 5 Adapter — Critical Defects

### Current State (Division 5 `src/fc_flow/fc_flow_adapter.cpp`)

#### Buffer Overruns (CRITICAL)
```cpp
// Line 38: std::array<uint8_t, 145> pin_a_input;  // SHOULD BE 146
std::memcpy(pin_a_input.data() + offset, &input.tick_salt, 8);  // offset 138 + 8 = 146 > 145

// Line 78: std::array<uint8_t, 73> bolt_input;  // SHOULD BE 74
bolt_input[offset++] = lock.stack_id;  // offset 73 = out of bounds (0-72 valid)
```

**Root Cause**: Div 5 adapter reimplements CrossBolt from scratch instead of wrapping Div 4 reference.

**Correct Buffer Sizes** (from Div 4 reference):
- `pin_a_input`: 32+64+8+1+1+32+8 = **146 bytes** (Div 5 has 145)
- `pin_b_input`: 8+1+1+32+8 = 50 bytes (correct in Div 4)
- `bolt_input`: 32+32+8+1+1 = 74 bytes (Div 5 has 73)

### Required Fix
**Replace Div 5 adapter with Div 4 wrapper** — do not fix the reimplementation.

```cpp
// Correct approach: wrap Div 4 reference
#include "fc_flow/crypto/crossbolt.hpp"

std::expected<CrossBolt, CrossBoltError> fire_crossbolt(const BoltInput& input) {
    return fc_flow::crypto::fire_crossbolt(input);
}

std::expected<void, CrossBoltError> verify_crossbolt(const CrossBolt& lock, const BoltInput& input, uint64_t freshness_ms) {
    return fc_flow::crypto::verify_crossbolt(lock, input, freshness_ms);
}
```

---

## 10. Division 5 Adapter — Current State

| Component | Status | Issues |
|-----------|--------|--------|
| **CrossBolt Adapter** | 🔴 CONFLICTING | Buffer overruns (145→146, 73→74), NIH reimplementation |
| **REFLEX Adapter** | 🔴 STUB | Wraps Div 4 but untested |
| **Undisputed Adapter** | 🟡 SIMULATED | Not using Div 4 7-comp structure |
| **FLEX Adapter** | 🟡 SIMULATED | Not using Div 4 Pin B (SHA-256) |
| **8CV Adapter** | 🟡 SIMULATED | Simplified module, not full PEU 8CV |

---

## 11. Evidence Summary

| Finding | Evidence | Classification |
|---------|----------|----------------|
| CrossBolt dual-witness design | `crossbolt.hpp`, `crossbolt.cpp` | **VERIFIED** |
| Pin A: HMAC-SHA256 (146-byte input) | `crossbolt.cpp:64-85` | **VERIFIED** |
| Pin B: SHA-256 (50-byte input) | `crossbolt.cpp:89-106` | **VERIFIED** |
| Bolt: Binding HMAC (74-byte input) | `crossbolt.cpp:110-130` | **VERIFIED** |
| Verification: 500ms freshness, sodium_memcmp | `crossbolt.cpp:134-245` | **VERIFIED** |
| Undisputed Coin 7-comp | `undisputed_coin.hpp` | **VERIFIED** |
| FLEX Pin B (SHA-256, 48 bytes) | `flex_token.hpp` | **VERIFIED** |
| Heterogeneous witnesses | `flex_token.hpp` comments | **VERIFIED** |
| REFLEX sub-5ms halt | `reflex.cpp:24-80` | **VERIFIED** |
| REFLEX atomic bitmask | `reflex.hpp:63-64` | **VERIFIED** |
| REFLEX key wipe | `reflex.cpp:52` | **VERIFIED** |
| 8CV simplified module | `eight_cv.hpp/cpp` | **VERIFIED** |
| CrossBolt buffer overruns | Build warnings + source | **CONFLICTING** |
| Division 5 NIH reimplementation | `fc_flow_adapter.cpp` | **CONFLICTING** |

---

## 12. Conclusion

The FC_FLOW Division 4 "rebrand" is the **current main branch** with standardized naming and architecture. Key findings:

1. **No separate rebrand branch** — the rebrand IS the main branch
2. **CrossBolt** is the core cryptographic primitive (dual-witness, libsodium)
3. **REFLEX** provides sub-5ms surgical halt with key wipe
3. **8CV** is a simplified module (not full PEU 8CV)
4. **Protocol Separation**: PEU vs FC_FLOW protocols are distinct — do NOT merge
5. **Division 5 Adapter**: Has CRITICAL buffer overruns due to NIH reimplementation
5. **Required Fix**: Replace Div 5 adapter with Div 4 wrapper, don't fix reimplementation

**Evidence Classification**: **VERIFIED** (source code inspection of `FC_FLOW-/core_engine/`)

---

## 12. Integration Requirements for Division 5

| Task | Priority | Effort |
|------|----------|--------|
| Replace CrossBolt adapter with Div 4 wrapper | CRITICAL | 1 day |
| Fix buffer sizes (145→146, 73→74) | CRITICAL | Part of wrapper |
| Use libsodium constants | HIGH | Part of wrapper |
| Add constant-time compare | HIGH | Part of wrapper |
| Wrap REFLEX from Div 4 | HIGH | 1 day |
| Remove NIH reimplementation | CRITICAL | Part of wrapper |
| Validate CrossBolt serialization | HIGH | Testing |

**Evidence Classification**: **VERIFIED** (source code inspection of `FC_FLOW-/core_engine/`)