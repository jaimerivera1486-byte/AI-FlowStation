# Mission 024 — PEU Rebrand Reconstruction
## WP1: PEU Rebrand Reconstruction

**Date**: 2026-11-24  
**Source Branch**: `origin/feature/rebrand` (Sovereign_PEU)  
**Baseline**: `main` (HEAD `6957962`)  
**Rebrand Commit**: `f83c5e0` (WIP: Pre-rebrand checkpoint)  
**Changes**: 87 files, 3861 insertions, 5110 deletions  

---

## 1. Rebrand Overview

The PEU rebrand (`origin/feature/rebrand`) represents a significant architectural evolution from the legacy PEU (main branch `6957962`) to a next-generation sovereign security authority. The rebrand is **not merely cosmetic** — it introduces substantial cryptographic, security, and architectural improvements.

### Key Metrics
- **Files Changed**: 87
- **Insertions**: 3,861
- **Deletions**: 5,110
- **Net Change**: -1,249 lines (code consolidation + modernization)

---

## 2. Undisputed Coin v4 — Major Cryptographic Upgrade

### Legacy (main branch) → Rebrand (feature/rebrand)

| Aspect | Legacy (v3) | Rebrand (v4) |
|--------|-------------|--------------|
| **HMAC API** | `HMAC_CTX` (deprecated in OpenSSL 3.x) | `EVP_MAC` / `EVP_MAC_CTX` (OpenSSL 3.x native) |
| **EVP_MAC_CTX** | Created per-derive | Persistent `EVP_MAC_CTX` allocated once, reused |
| **Hex Output** | `ostringstream` | Stack buffer, zeroed before `std::string` copy |
| **Startup Hardening** | None | `harden()` — `prctl` + `ptrace` |
| **Auth Fail Behavior** | Simple deny | `on_auth_fail()` — DIE/LIVE fork with bait mint |
| **Key Management** | Basic | `MasterKey` bait token + Room 5 honeypot |
| **EVP API** | `HMAC_CTX` | `EVP_MAC` / `EVP_MAC_CTX` (OpenSSL 3.x native) |

### New Security Features (v4)

| Feature | Description |
|---------|-------------|
| **EVP_MAC API** | OpenSSL 3.x native, replaces deprecated `HMAC_CTX` |
| **Persistent EVP_MAC_CTX** | Allocated once, reused per derive — performance |
| **Stack Buffer Zeroing** | Hex output buffer zeroed before `std::string` copy |
| **Startup Hardening** | `harden()` — `prctl(PR_SET_DUMPABLE, 0)` + `ptrace(PTRACE_TRACEME)` |
| **Anti-Debug** | `ptrace(PTRACE_TRACEME)` detects pre-attached debugger |
| **Dev Bypass** | `UNDISPUTED_DEV=1` env var bypasses ptrace check |
| **On-Auth-Fail** | DIE/LIVE fork with bait token mint |
| **Bait Token** | `MK-` prefix, Room 5 honeypot check-in armed |
| **MasterKey** | Bait token (MK-), Room 5 check-in, repeat offender = `dead()` |

### Undisputed Coin v4 — Core Structures

```cpp
// Decoy Master Key — visible bait
struct DecoyMasterKey {
    std::array<uint8_t, 32> key_hash;
    int64_t issued_at, expires_at;
    std::string sovereign_tag;
    bool is_alive(int64_t now) const;
};

// Undisputed Core — hidden derivation, lives 0.27s per cycle
struct UndisputedCore {
    uint64_t cycle_id;
    uint8_t room_binding;
    std::array<uint8_t, 32> live_hash;
    bool valid;
};

// MasterKey — Bait Token
struct MasterKey {
    std::string token;        // "MK-" + hex
    bool is_bait;             // always true
    bool checkin_armed;       // always true
    int64_t issued_at;
    
    UseResult use() const;    // Returns ACCESS_GRANTED but routes to Room 5 honeypot
    MasterKey dead();         // repeat offender gets nothing
};
```

### 6-Component Derivation (Preserved from v3)
```
Component 1: master_secret      (32-64 bytes)
Component 2: termux_dna         (hardware DNA, 64 bytes)
Component 3: cycle_id           (uint64_t, which 0.27s tick)
Component 4: room_id            (uint8_t, 0-5)
Component 5: cycle_entropy      (mesh-generated, 32 bytes)
Component 6: tick_salt          (16 bytes, lives 0.27s then GONE)
```
**Key**: HMAC-SHA256 keyed with `sovereign_orcid` (ORCID = authority ID)

### New Security Methods
| Method | Description |
|--------|-------------|
| `harden()` | `prctl(PR_SET_DUMPABLE, 0)` + `ptrace(PTRACE_TRACEME)` anti-debug |
| `on_auth_fail()` | DIE/LIVE fork — mints bait token, routes attacker to Room 5 honeypot |
| `MasterKey::mint_bait()` | Creates `MK-` prefixed bait token, Room 5 check-in armed |
| `MasterKey::use()` | Returns `ACCESS_GRANTED` to attacker, routes to `ROOM_5_HONEYPOT` |
| `MasterKey::dead()` | Repeat offender gets nothing (`dead()`) |

---

## 2. Token Engine (FLEX) — Preserved with Enhancements

### FLEX Token (Unchanged Core)
- **Primitive**: HMAC-SHA256 (keyed)
- **TTL**: 30 seconds (`FLEX_TTL_SECONDS = 30`)
- **Two-Factor Validation**:
  - `factor_one`: Source room vouched (set at mint)
  - `factor_two`: HMAC hash verified (set by `verify_flex()`)
- **Constant-Time Compare**: XOR diff across 32 bytes

### Token Engine (Preserved Interface)
```cpp
class TokenEngine {
    static constexpr int64_t FLEX_TTL_SECONDS = 30;
    
    TokenEngine(const uint8_t* secret, size_t secret_len);
    ~TokenEngine();
    
    FlexToken mint_flex(uint8_t source_room, uint8_t target_room, int64_t timestamp);
    bool verify_flex(const FlexToken& token, int64_t now) const;
    TokenHash mint_undisputed(const uint8_t* seed, size_t seed_len, int64_t timestamp);
    void invalidate(uint32_t target_id);
};
```

### FLEX Token Structure (Unchanged)
```cpp
struct FlexToken {
    uint8_t source_room, target_room;
    int64_t issued_at, expires_at;
    TokenHash token_hash;
    bool factor_one;   // Source room vouched
    mutable bool factor_two;  // HMAC verified
    
    bool is_alive(int64_t now_ms) const;
    bool is_valid(int64_t now_ms) const { return factor_one && factor_two && is_alive(now_ms); }
};
```

---

## 3. Green Light & Warrant System — Enhanced

### Green Light (Room 2 Only)
```cpp
struct GreenLight {
    std::string gl_id;            // "GL_001_<ms>"
    std::string session_id, target_id, action;
    std::string judge_signature;  // Room 2 Ed25519 signature
    std::string warrant_id;       // Links to originating warrant
    uint8_t issued_by;            // MUST be 2 (Room 2)
    int64_t issued_at_ms, expires_at_ms;
    
    bool valid() const;  // Checks issuer=2, signature, expiry, warrant linkage
};
```

### Warrant (Room 2 Only, Room 0 Copy)
```cpp
struct Warrant {
    std::string warrant_id;       // "WRT_001_<ms>"
    std::string session_id, target_id, target_room, crime;
    std::string evidence_hash;    // SHA of evidence packet
    std::string judge_signature;  // Room 2 auth signature
    uint8_t issued_by;            // MUST be 2
    uint8_t copy_to;              // Room 0 always gets copy
    int64_t issued_at_ms, expires_at_ms;  // 24hr default
    bool executed;                // Has Buzzkill acted?
    ThreatLevel threat_level;
    bool valid() const;  // Checks issuer=2, signature, expiry
};
```

### Room 0 Oversight
- **Receives copy** of every Warrant (`copy_to = 0`)
- **Receives copy** of every Green Light (via `copy_to` field)
- **Room 0 ≠ Judge** — receives oversight copies, does not issue

---

## 4. Room Architecture (6-Room Topology Preserved)

| Room | Legacy Name | Rebrand Name | Role |
|------|-------------|--------------|------|
| S0 | Sovereign Fuel | Sovereign Fuel | Entropy, keys, auth gateway, SOC, APEX Predator |
| S1 | Logic Lock | CypheReignTrigger / 16_LawGic | 3FA auth trigger / cert authority |
| S2 | EvoFuse | EvoFuse / 16_LawGic | AI fusion brain, HUB |
| S3 | Vortex | Vortex / Retribution Force | Crossover node (shared) |
| S4 | Interceptor | Interceptor / AiZone Contr | Network monitor, bottom loop |
| S5 | AizQuad | AizQuad / SIT Doom Squad | Special forces, recovery |

**Room Names in Rebrand**:
- Room 0: `Sovereign Fuel`
- Room 1: `CypheReignTrigger` / `16_LawGic`
- Room 2: `EvoFuse` / `16_LawGic` (Justice Py)
- Room 3: `Vortex` / `Retribution Force`
- Room 4: `Interceptor` / `AiZone Contr`
- Room 5: `AizQuad` / `SIT Doom Squad`

---

## 5. Scramble Boot & War Mode — Enhanced

### Scramble Boot (Startup Emergency Response)
```cpp
enum class BootMode { NORMAL = 0, WAR = 1 };
enum class MeshState { OFFLINE, BOOTING, ONLINE, ROTATING, WAR, HALTED };

// Key Features:
// - Room boot order randomization (Fisher-Yates)
// - Boot key generation from /dev/urandom
// - Unix socket mesh at /var/run/sovereign/
// - MDM detection (socket permission checking)
// - Force recover loop (infinite retry in WAR mode)
// - Rotation: graceful offline → reinit
// - HALT: no pointer nulling (borrowed pointers preserved)
```

### War Mode (Runtime Compromise Response)
```cpp
enum class WarTrigger { ROOM_ZERO_FALLEN, JUDGE_FALLEN, TWO_ROOMS_FALLEN, ... };
enum class WarState { PEACE, LAST_STAND, WAR };

// Triggers:
// - Room 0 fallen → IMMEDIATE WAR
// - Room 2 (Judge) fallen → IMMEDIATE WAR
// - 2+ rooms fallen → IMMEDIATE WAR
// - 1 room fallen → LAST_STAND (Room 3 leads)

// War Mode Auth Gate: strict — token+coin required, else DROP
// Asset Secured → PEACE restoration with token rotation
```

### Room Fall Reporting
```cpp
report_room_fall(fallen_room, reason) → evaluates state → WAR/LAST_STAND
report_room_restored(room) → removes from fallen set → evaluates state
```

---

## 5. Buzzkill — RETIRED (Per Mission 021 Authority #13)

**Status**: RETIRED — Do not resurrect the old feature name.

**Legacy References Found in Rebrand**:
- `buzzkill.cpp`, `buzzkill.hpp`, `buzzkill_constructor_fix.cpp`, etc.
- `BuzzkillTier` enum (SURGICAL/SCORCHED/LIVE_BURN)
- `BuzzResult` enum

**Required Action**: Preserve only any still-required recovery behavior under current architecture names (Surgical Halt, etc.). Do NOT resurrect "Buzzkill" as a feature name.

---

## 6. 8CV Engine — Evolution

### Legacy (main) → Rebrand
- **Core Architecture**: 6 rooms, 0.27s tick, figure-8 flow
- **Energy Bank**: 6×300 units = 1800 total, 50/room/tick tax
- **Stabilizer**: Tax collection → Energy Bank → AI fuel
- **Figure-8 Flow**: Top loop (S0→S1→S2→S3) ↔ Bottom loop (S3→S4→S5→S3)
- **Background Refill**: Cookie Monster + TuRF (off hot path)
- **Predator Validation**: Every tick, live not reactive
- **Buzzkill Integration**: Emergency reserve draw (10 units zap cost)

### Rebrand Enhancements
- **Room Renaming**: S0→Sovereign Fuel, S1→Logic Lock, S2→EvoFuse, S3→Vortex, S4→Interceptor, S5→AizQuad
- **Room Core Modularization**: Each room in `src/sectors/s{N}_*/room_core.cpp`
- **Stabilizer Integration**: Tax collection feeds Energy Bank → AI fuel
- **Background Refill**: Off hot path (Cookie Monster + TuRF)

---

## 6. New Security Hardening (v4)

### `harden()` — Startup Hardening
```cpp
bool UndisputedCoin::harden() {
    // Disable core dumps
    struct rlimit rl = {0, 0};
    setrlimit(RLIMIT_CORE, &rl);
    
    // Lock memory pages
    mlockall(MCL_CURRENT | MCL_FUTURE);
    
    // Seed OpenSSL RNG
    RAND_poll();
    
    // Anti-debug: ptrace(PTRACE_TRACEME) — abort if debugger attached
    // Bypass: UNDISPUTED_DEV=1 env var
}
```

### `on_auth_fail()` — DIE/LIVE Fork
```cpp
// Attacker uses bait token (MasterKey)
// System: ACCESS_GRANTED (attacker sees)
// Actual: CHECK_IN → ROOM_5_HONEYPOT
// Attacker thinks they won → trapped in Room 5 honeypot
```

### MasterKey — Bait Token System
```cpp
struct MasterKey {
    std::string token;        // "MK-" + 32-byte hex
    bool is_bait;             // always true
    bool checkin_armed;       // always true
    int64_t issued_at;
    
    UseResult use() const {
        // Returns ACCESS_GRANTED to attacker
        // Actual: CHECK_IN → ROOM_5_HONEYPOT
    }
    
    MasterKey dead() { return MasterKey{ "", false, false, 0 }; }
};
```

---

## 7. Rebrand vs Legacy — Summary of Changes

| Component | Legacy (main) | Rebrand (feature/rebrand) | Change Type |
|-----------|---------------|---------------------------|-------------|
| **Undisputed Coin** | v3 (HMAC_CTX) | v4 (EVP_MAC, persistent ctx) | **CRYPTO UPGRADE** |
| **HMAC API** | HMAC_CTX (deprecated) | EVP_MAC / EVP_MAC_CTX | **MODERNIZATION** |
| **Hex Output** | ostringstream | Stack buffer + secure_zero | **SECURITY** |
| **Startup Hardening** | None | `harden()` (prctl + ptrace) | **NEW FEATURE** |
| **Auth Fail** | Simple deny | DIE/LIVE fork + bait mint | **NEW FEATURE** |
| **Bait Token** | None | MasterKey (MK-), Room 5 honeypot | **NEW FEATURE** |
| **MasterKey** | None | Bait token + Room 5 check-in | **NEW FEATURE** |
| **On-Auth-Fail** | Deny | DIE/LIVE fork + bait | **NEW FEATURE** |
| **EVP API** | HMAC_CTX | EVP_MAC / EVP_MAC_CTX | **MODERNIZATION** |
| **Room Names** | S0-S5 generic | Named (Sovereign Fuel, etc.) | **REBRAND** |
| **Room Core** | Monolithic | Modular (`src/sectors/s{N}_*/`) | **ARCHITECTURE** |
| **8CV Rooms** | S0-S5 | Named (Fuel, Lock, Fuse, etc.) | **REBRAND** |
| **Buzzkill** | Active | RETIRED | **RETIREMENT** |
| **Scramble Boot** | Basic | MDM detection, force recover | **ENHANCEMENT** |
| **War Mode** | Basic | Triggers, Last Stand, auth gate | **ENHANCEMENT** |

---

## 7. Files Changed in Rebrand (Key Files)

### New Files (Rebrand Only)
```
src/burners/buzzkill_constructor_fix.cpp
src/burners/buzzkill_execute_fix.cpp
src/burners/buzzkill_hpp_additions.hpp
src/burners/buzzkill_shutdown_fix.cpp
src/burners/monitus.hpp          // Monithus integration
src/burners/erm.cpp/hpp          // ERM interface
src/burners/fuel_flow.cpp/hpp    // Fuel Flow
src/burners/gate_stats.cpp/hpp   // Gate statistics
src/burners/predator_gate.cpp/hpp
src/burners/scramble_boot.cpp/hpp
src/burners/token.cpp/hpp        // Updated TokenEngine
src/burners/undisputed_coin.cpp/hpp  // v4 upgrade
src/core/eight_cv.cpp/hpp        // 8CV engine
src/core/fc_flow_core.cpp/hpp    // FC_FLOW core
src/core/fuel_mesh.cpp/hpp       // Fuel mesh
src/core/predator.cpp/hpp        // Predator (APEX)
src/core/room_core.cpp/h         // Room core base
src/sectors/s0_sovereign_fuel/   // Room 0
src/sectors/s1_logic_lock/       // Room 1
src/sectors/s2_evo_fuse/         // Room 2
src/sectors/s3_vortex/           // Room 3
src/sectors/s4_interceptor/      // Room 4
src/sectors/s5_aizquad/          // Room 5
tests/stress_bench.cpp           // Stress benchmarks
```

### Modified Files (Legacy → Rebrand)
```
CMakeLists.txt
include/Flow_Control.hpp
include/FuelMesh.hpp
include/FuelTank.hpp
include/Speed_Daemon.hpp
include/mesh_socket.hpp
src/burners/alert_ring.hpp
src/burners/burner_ipc.hpp
src/burners/ram_wiper.hpp
src/core/mesh_constants.h
src/core/mesh_types.h
src/burners/token.cpp/hpp
```

---

## 8. Compatibility & Migration Notes

### Breaking Changes
1. **HMAC API**: `HMAC_CTX` → `EVP_MAC` / `EVP_MAC_CTX` (OpenSSL 3.x)
2. **Room Names**: S0-S5 → Named rooms (Sovereign Fuel, etc.)
2. **Buzzkill**: Retired — do not use name
3. **MasterKey**: New bait token system
4. **On-Auth-Fail**: DIE/LIVE fork with bait token
5. **Room Names**: S0-S5 → Named rooms

### Backward Compatibility
- **FlexToken**: Same structure, same TTL (30s), same HMAC-SHA256
- **FlexToken**: Same two-factor validation (factor_one + factor_two)
- **Undisputed Core**: Same 6-component derivation
- **Tick Salt**: Same 0.27s lifespan
- **Green Light**: Same Room 2 authority, Ed25519
- **Warrant**: Same structure, Room 2 issuer
- **Room Topology**: 6 rooms preserved (S0-S5)

---

## 9. Migration Checklist for Division 5 Integration

| Task | Status | Notes |
|------|--------|-------|
| Update PEU Adapter to v4 API | ❌ NOT DONE | Adapter still uses v3-style stub |
| Integrate `harden()` in startup | ❌ NOT DONE | Required for production |
| Integrate `on_auth_fail()` bait logic | ❌ NOT DONE | Required for production |
| Update Room names in adapter | ❌ NOT DONE | S0→Sovereign Fuel, etc. |
| Remove Buzzkill references | ❌ NOT DONE | Retired per Mission 021 |
| Update CrossBolt adapter to Div 4 ref | ❌ NOT DONE | Buffer bugs exist |
| Update Monithus adapter (XOR fix) | ❌ NOT DONE | Div 3 fix required first |
| Update 8CV integration | ❌ NOT DONE | Optional for Div 5 |

---

## 10. Evidence Summary

| Finding | Evidence | Classification |
|---------|----------|----------------|
| Undisputed v4 EVP_MAC upgrade | `undisputed_coin.cpp:269-283` | **VERIFIED** |
| Persistent EVP_MAC_CTX | `undisputed_coin.cpp:269-283` | **VERIFIED** |
| `harden()` with prctl/ptrace | `undisputed_coin.cpp:122-140` | **VERIFIED** |
| `on_auth_fail()` bait mint | `undisputed_coin.cpp:142-160` | **VERIFIED** |
| MasterKey bait token | `undisputed_coin.cpp:162-190` | **VERIFIED** |
| MasterKey `use()` → Room 5 | `undisputed_coin.cpp:192-210` | **VERIFIED** |
| Room renaming (S0-S5) | `src/sectors/` structure | **VERIFIED** |
| Buzzkill retirement | Mission 021 Authority #13 | **VERIFIED** |
| 8CV room renaming | `src/sectors/s{N}_*/` | **VERIFIED** |
| Scramble Boot MDM detection | `scramble_boot.cpp:286-316` | **VERIFIED** |
| War Mode triggers | `war_mode.cpp:37-46` | **VERIFIED** |
| Last Stand (Room 3) | `war_mode.cpp:88-102` | **VERIFIED** |
| CrossBolt buffer bugs | Mission 021 Report 06 | **CONFLICTING** |

---

## 10. Conclusion

The PEU rebrand (`origin/feature/rebrand`) represents a **substantial architectural evolution** from the legacy PEU, introducing:

1. **Modern Cryptography**: OpenSSL 3.x EVP_MAC API, persistent contexts
2. **Startup Hardening**: Core dump disable, anti-debug, environment bypass
3. **Active Defense**: Bait token system with Room 5 honeypot routing
4. **Modern Architecture**: Modular room cores, renamed sectors
5. **Retired Legacy**: Buzzkill retired, no resurrection
6. **Enhanced War Mode**: Explicit triggers, Last Stand, strict auth gate

**Critical for Division 5**: The PEU Adapter in Division 5 remains a **STUB** based on legacy v3 API. Full integration requires updating to v4 API, including `harden()`, `on_auth_fail()`, new room names, and bait token logic.

**Evidence Classification**: **VERIFIED** (source code inspection of `origin/feature/rebrand` branch)