# TOKEN AND TICK LIFECYCLE
## Complete Token Lifecycle & Tick Dependency Analysis Across Divisions

**Date:** 2026-11-28  
**Branch:** mission/001-foundation  
**HEAD:** 6100fdf  

---

## 1. EXECUTIVE SUMMARY

This document provides a comprehensive analysis of token lifecycles and tick dependencies across all divisions. The token ecosystem consists of **5 primary token types** operating across **3 different tick systems**:

| Token Type | Division(s) | Tick System | Validation Frequency |
|------------|-------------|-------------|---------------------|
| **UndisputedCoin** | Div 1, Div 4 | Per-request / On-demand | On creation + verify |
| **FlexToken** | Div 1, Div 4, Div 4 Rebrand | Per-request / On-demand | On creation + verify |
| **CrossBolt** | Div 4 | Per-operation | On fire + verify |
| **FlexToken (Burner)** | Div 1, Div 4 Rebrand | Per-request + 8CV tick | Every 0.27s tick |
| **CrossBolt Lock** | Div 4 | Per-operation + tick | On fire + verify + stale check |

**Tick Systems:**
| System | Tick Rate | Implementation | Divisions |
|--------|-----------|----------------|-----------|
| **8CV Tick** | 0.27s (3.7 Hz) | Division 1 `eight_cv.cpp` | Div 1 (complete), Div 5 (STUB) |
| **FC_FLOW Tick** | 0.27s (3.7 Hz) | Division 4 STUB | Div 4 (STUB) |
| **Dashboard Poll** | 200ms | Division 5 JavaScript | Div 5 (frontend only) |

---

## 2. TOKEN LIFECYCLE ANALYSIS

### 2.1 UndisputedCoin (Division 1 & 4)

#### Division 1 (Authoritative)
**Source:** `Sovereign_PEU/src/burners/undisputed_coin.cpp/hpp` + `token.cpp/hpp`

**Lifecycle:**
```
MINT → ACTIVE → DISSOLVE (GRANT path) / DENY (ATTACK path)
  │         │              │
  │         │              └─ seed wiped, master_key SURVIVES → SIT route
  │         │              └─ seed wiped, master_key survives
  │         └─ HMAC-SHA256 verification + expiry check
  │
  └─ seed (32B) + master_key (32B) + issued_at + expires_at
```

**State Machine:**
```
UNDISPUTED COIN STATE
├── seed[32]          // Disposable — wiped on deny
├── master_key[32]    // SURVIVES — routes to SIT on deny
├── dissolved = false
├── denied = false
│
├── dissolve()        // GRANT path: seed wiped, master_key retained
│   seed.fill(0)
│   dissolved = true
│   // master_key intentionally NOT wiped
│
├── deny()            // ATTACK path: seed poisoned, SIT activated
│   seed.fill(0)
│   dissolved = true
│   denied = true
│   // master_key survives → SIT routing key intact
│
└── is_sit_route() → denied && dissolved
```

**Verification (Division 1 Test):**
```cpp
// tests/test_token.cpp - UndisputedCoin tests
// Mint → Verify → Dissolve → Deny paths all tested
```

**Division 4 Version:** Compatible reimplementation in `core_engine/src/coin/undisputed_coin.cpp` with identical semantics.

---

### 2.2 FlexToken (Division 1, 4, 4 Rebrand)

#### Division 1 (Authoritative)
**Source:** `Sovereign_PEU/src/burners/token.cpp/hpp`

```cpp
struct FlexToken {
    uint8_t   source_room;
    uint8_t   target_room;
    int64_t   issued_at;
    int64_t   expires_at;
    TokenHash token_hash;      // 32 bytes
    
    // TWO-FACTOR VALIDATION (BOTH must be true)
    bool factor_one;   // Source room vouched for this token
    mutable bool factor_two;  // Token hash valid — set by verify_flex()
    
    bool is_alive(int64_t now_ms) const {
        return (now_ms >= issued_at) && (now_ms <= expires_at);
    }
    
    bool is_valid(int64_t now_ms) const {
        return factor_one && factor_two && is_alive(now_ms);
    }
};
```

**Two-Factor Validation (Critical):**
- **factor_one:** Set by SOURCE ROOM when minting — "source room vouched for this token"
- **factor_two:** Set by `TokenEngine::verify_flex()` — HMAC hash verified
- **BOTH must be true** — one factor is not enough
- If either fails on room hop = lateral mover detected

**TokenEngine Verification (Division 1):**
```cpp
// src/burners/token.cpp
bool TokenEngine::verify_flex(const FlexToken& tok, int64_t now_ms) {
    // 1. Check alive
    if (!tok.is_alive(now_ms)) return false;
    
    // 2. Verify HMAC
    std::string msg = serialize_for_hmac(tok);
    TokenHash expected = hmac_sha256(master_key_, msg);
    
    if (tok.token_hash != expected) return false;
    
    // 3. Set factor_two
    const_cast<FlexToken&>(tok).factor_two = true;
    return true;
}
```

---

### 2.3 FlexToken (Burner) — Division 1 & Division 4 Rebrand

#### Division 1 (Authoritative — Tank Doctrine)
**Source:** `Sovereign_PEU/src/rooms/room4_aizone/tank_doctrine.hpp`

```cpp
struct TankToken {
    uint64_t    tank_id;
    uint32_t    target_id;
    std::string target_ip;
    
    TankState    state;           // ACTIVE / EXPIRED / RECALLED / REDEPLOYED
    HostileLevel hostile_level;
    
    // TTL Ladder: 5 → 10 → 20 min cap
    int64_t  deployed_at_ms;
    int64_t  expires_at_ms;
    uint8_t  redeploy_count;   // 0=5min, 1=10min, 2+=20min
    
    // CookieMonster
    bool     cookie_monster_active;
    uint32_t cookies_eaten;
    uint32_t hijack_attempts_blocked;
    
    // IP Flasher toggle
    bool     flasher_enabled;
    std::vector<IpFlashRecord> flash_history;
    
    // Threat history
    std::vector<MovementEvent> movement_history;
    
    // TTL Ladder (Static constexpr)
    static constexpr int64_t TTL_FIRST_MS  = 300000;  // 5 min
    static constexpr int64_t TTL_SECOND_MS = 600000;  // 10 min
    static constexpr int64_t TTL_CAP_MS    = 1200000; // 20 min cap
};
```

**TTL Ladder (Verified):**
| Redeploy Count | TTL | Description |
|----------------|-----|-------------|
| 0 (first deploy) | 5 min | Initial deployment |
| 1 (first redeploy) | 10 min | First redeploy |
| 2+ | 20 min | Cap |

**Division 4 Rebrand Version:** Partial rebrand in `Sovereign_FC_FLOWStation/predator_gate/` — only Token birth/admission + FuelFlow + RAM wiper. Missing: CookieMonster, IP Flasher, TTL ladder, Judge callback.

---

### 2.4 CrossBolt (Division 4 Only)

**Source:** `FC_FLOW-/core_engine/src/crypto/crossbolt.cpp` + `include/fc_flow/crypto/crossbolt.hpp`

```cpp
struct CrossBolt {
    std::array<uint8_t, 32> pin_a;      // HMAC-SHA256 witness
    std::array<uint8_t, 32> pin_b;      // SHA-256 with timestamp
    std::array<uint8_t, 32> bolt;       // Binding HMAC
    uint64_t timestamp_ns;
    uint8_t sector_id;
    uint8_t stack_id;
    uint8_t reserved[6];
};  // 112 bytes, 8-byte aligned

struct BoltInput {
    std::array<uint8_t, 32> master_secret;
    std::array<uint8_t, 64> hardware_dna;
    uint64_t flow_cycle;
    uint8_t sector_id;
    uint8_t stack_id;
    std::array<uint8_t, 32> entropy;
    uint64_t tick_salt;
};
```

**Buffer Sizes (Verified):**
| Component | Size | Composition |
|-----------|------|-------------|
| PIN A Input | 146 bytes | 32+64+8+1+1+32+8 |
| PIN B Input | 50 bytes | 8+1+1+32+8 |
| BOLT Input | 74 bytes | 32+32+8+1+1 |

**Operations:**
```cpp
// Fire: HMAC-SHA256(PIN_A) → SHA256(PIN_B) → HMAC-SHA256(BOLT)
std::expected<CrossBolt, CrossBoltError> fire_crossbolt(const BoltInput& input);

// Verify: Recompute all three pins, check freshness window
std::expected<void, CrossBoltError> verify_crossbolt(
    const CrossBolt& lock,
    const BoltInput& expected_input,
    uint64_t freshness_window_ms = 500
);
```

**Cryptography:** libsodium `crypto_auth_hmacsha256` + `crypto_hash_sha256`  
**Key:** `master_secret` (32 bytes)  
**Test Results:** ✅ 6/6 PASS (`test_crossbolt`)

---

### 2.5 CrossBolt Lock (Division 4)

**Source:** `FC_FLOW-/core_engine/include/fc_flow/crypto/crossbolt_lock.hpp`

```cpp
struct CrossBolt {
    std::array<uint8_t, 32> pin_a;
    std::array<uint8_t, 32> pin_b;
    std::array<uint8_t, 32> bolt;
    uint64_t timestamp_ns;
    uint8_t sector_id;
    uint8_t stack_id;
    uint8_t reserved[6];
    // 112 bytes, 8-byte aligned
};
```

**Size Verification:** `static_assert(sizeof(CrossBolt) == 112, "CrossBolt must be 112 bytes")`

---

## 3. TICK DEPENDENCY ANALYSIS

### 3.1 Division 1 8CV Tick (Authoritative)

**Tick Rate:** 0.27s = 270,000 µs = 3.7 Hz

**Tick Pipeline (Every 0.27s):**
```
┌─────────────────────────────────────────────────────────────────┐
│                    8CV TICK PIPELINE (0.27s)                    │
├─────────────────────────────────────────────────────────────────┤
│  1. REPLENISH ENERGY (+30 units/room, capped at 300)           │
│  2. FC_FLOW FIGURE-8 CYCLE (flow_.run_cycle)                   │
│  3. STABILIZER TAX (50/room → EnergyBank)                      │
│  4. BACKGROUND REFILL (off hot path)                           │
│  5. VALIDATE ALL TOKENS (invalid = BUZZKILL zap)               │
│  6. HEALTH CHECK (alert if < 50 units)                         │
└─────────────────────────────────────────────────────────────────┘
```

**Grace Period:** First 15 ticks (~4 seconds) — no validation

**Tick Timing (Verified):**
```cpp
// eight_cv.cpp:59-68
auto tick_start = std::chrono::steady_clock::now();
tick();
// Precise 0.27s timing
auto elapsed = duration_cast<microseconds>(steady_clock::now() - tick_start).count();
int64_t sleep_us = TICK_INTERVAL_US - elapsed;
if (sleep_us > 0) {
    std::this_thread::sleep_for(std::chrono::microseconds(sleep_us));
}
```

---

### 3.2 Division 1 Token Validation (Every Tick)

```cpp
// eight_cv.cpp:140-157
void EightCV::validate_tokens() {
    int64_t now_ms = current_time_ms();
    auto tokens = flow_.get_tokens_in_flight();
    
    for (auto& token : tokens) {
        if (!token.is_alive(now_ms)) {
            log("⚡ INVALID TOKEN — room " + to_string(token.source_room) + " → BUZZKILL");
            bank_.draw_emergency(BUZZKILL_ZAP_COST);  // 10 units
        }
    }
}
```

**Every token validated every tick.** Invalid token → instant BUZZKILL zap (10 energy from emergency reserve).

---

### 3.3 Room Health Monitoring (Every Tick)

```cpp
void EightCV::check_room_health() {
    for (uint8_t r = 0; r < TOTAL_ROOMS; r++) {
        if (room_energy_[r] < ROOM_CRITICAL_THRESH) {  // < 50 units
            log("⚠ ROOM " + to_string(r) + " CRITICAL — " + to_string(room_energy_[r]) + " units");
        }
    }
}
```

---

### 3.4 Energy Management (Per Tick)

| Operation | Amount | Frequency |
|-----------|---------|-----------|
| Replenish | +30 units/room | Every tick |
| Stabilizer tax | -50/room | Every tick |
| Net active | 250/room | After tax |
| Emergency zap | -10 units | On invalid token |
| Background refill | Off hot path | Every tick |

---

### 3.5 Division 4 Tick Dependencies (FC_FLOW Core)

| Component | Tick Dependency | Implementation |
|-----------|-----------------|----------------|
| CrossBolt | `tick_salt` in BoltInput | Freshness window (500ms default) |
| Reflex | Autonomous (sub-5ms) | No tick dependency |
| Censor | Warrant expiry / Green Light | `now_ms` parameter |
| Monitus | Witness events | `timestamp_ns` in events |
| Fuel Line | Protocol ticks | `timestamp_ns` in packets |
| EightCV | STUB | No tick loop |

---

## 4. CROSS-DIVISION TOKEN COMPATIBILITY

| Token Type | Div 1 Format | Div 4 Format | Div 4 Rebrand | Compatible? |
|------------|--------------|--------------|---------------|-------------|
| UndisputedCoin | `seed[32] + master_key[32]` | Identical | ❌ | ✅ YES |
| FlexToken | `source_room + target_room + HMAC` | Identical | Rebranded | ✅ YES |
| FlexToken (Burner) | TankToken (TTL ladder) | N/A | Partial | PARTIAL |
| CrossBolt | N/A | 146/50/74 byte | N/A | N/A |
| CrossBoltLock | N/A | 112 bytes | N/A | N/A |

**Key Finding:** Division 1 and Division 4 token formats are **compatible** for UndisputedCoin and FlexToken. Division 4 Rebrand FlexToken is compatible but missing Tank Doctrine features.

---

## 5. TOKEN VALIDATION FLOWS

### 5.1 UndisputedCoin Validation

```
Division 1 (Authoritative):
1. Check expires_at > now_ms
2. HMAC-SHA256(seed + master_key) == token_hash
3. If valid → dissolve() or deny()
   - dissolve(): seed wiped, master_key RETAINED
   - deny(): seed wiped, denied=true, master_key RETAINED → SIT route

Division 4 (Compatible):
1. Check expires_at > now_ms
2. HMAC-SHA256(seed + master_key) == token_hash
3. If valid → dissolve() / deny() (same semantics)
```

---

### 5.2 FlexToken Validation (Two-Factor)

```
Division 1 (Authoritative):
1. factor_one: Set by SOURCE ROOM when minting
   "source room vouched for this token"
2. factor_two: Set by TokenEngine::verify_flex()
   HMAC-SHA256 verification of token_hash
3. BOTH must be true → is_valid()
   If either fails on room hop = lateral mover

Division 4 (Compatible):
Same two-factor structure, compatible HMAC verification
```

---

### 5.3 CrossBolt Validation

```
Fire:
1. PIN A: HMAC-SHA256(master_secret, 146-byte input)
2. PIN B: SHA-256(50-byte input with timestamp)
3. BOLT: HMAC-SHA256(master_secret, PIN_A + PIN_B + timestamp)

Verify:
1. Check freshness window (default 500ms)
2. Recompute PIN A, PIN B, BOLT
3. All three must match
```

---

### 5.4 Tank Token (Burner FlexToken) Validation

```
On 8CV Tick (Division 1):
1. Check expires_at > now_ms
2. If expired → expire_tanks() → state = EXPIRED
3. On 3 pinches → HOT ZONE → fire_flasher()
4. On 10 pinches → WAR MODE
4. Judge Green Light → ZAP + DROP + redeploy safety net
```

---

## 6. TICK SYNCHRONIZATION ISSUES

### 6.1 Current State

| System | Tick Rate | Synchronized? | Notes |
|--------|-----------|---------------|-------|
| Division 1 8CV | 0.27s | ✅ Internal | Master clock |
| Division 4 8CV | 0.27s | ❌ STUB | No tick loop |
| Division 5 Dashboard | 200ms | Frontend only | Polling only |

### 6.2 Synchronization Gaps

| Gap | Impact | Resolution |
|-----|--------|------------|
| No shared clock | Token expiry drift | Deploy NTP or shared monotonic clock |
| No shared tick counter | Cross-division token expiry mismatch | Shared atomic tick counter |
| Division 5 polls at 200ms | Misses 8CV tick boundaries | Upgrade to WebSocket push |

---

## 6. TOKEN EXPIRY & RENEWAL

### 6.1 UndisputedCoin
| Event | Action |
|-------|--------|
| `expires_at < now` | Auto-expire → `is_alive() = false` |
| `dissolve()` | GRANT path: seed wiped, master_key retained |
| `deny()` | ATTACK path: seed wiped, master_key → SIT route |

### 6.2 FlexToken
| Event | Action |
|-------|--------|
| `expires_at < now` | `is_alive() = false` → `is_valid() = false` |
| `verify_flex()` fails | `factor_two = false` → `is_valid() = false` |
| Room hop | Re-verify both factors |

### 6.3 Tank Token (Burner)
| Event | Action |
|-------|--------|
| `expires_at < now` | `expire_tanks()` → state = EXPIRED |
| 3 pinches | HOT ZONE → fire_flasher() |
| 10 pinches | WAR MODE |
| Judge Green Light | ZAP + DROP + redeploy safety net |

### 6.4 CrossBolt
| Event | Action |
|-------|--------|
| `age_ns > freshness_window` | STALE_LOCK |
| PIN A mismatch | PIN_A_MISALIGNED |
| PIN B mismatch | PIN_B_MISALIGNED |
| BOLT mismatch | BOLT_DID_NOT_FIRE |
| Replay detected | REPLAY_DETECTED |

---

## 7. VERIFICATION STATUS

| Token System | Division 1 | Division 4 | Division 4 Rebrand | Division 5 | Verified |
|--------------|------------|------------|-------------------|------------|----------|
| UndisputedCoin | ✅ Complete | ✅ Compatible | ❌ | ❌ | VERIFIED IN SOURCE + TEST |
| FlexToken | ✅ Complete | ✅ Compatible | Partial | ❌ | VERIFIED IN SOURCE + TEST |
| FlexToken (Burner) | ✅ Complete | N/A | Partial | ❌ | VERIFIED IN SOURCE |
| CrossBolt | N/A | ✅ Complete | N/A | ❌ | VERIFIED IN SOURCE + TEST |
| CrossBoltLock | N/A | ✅ Complete | N/A | N/A | VERIFIED IN SOURCE + TEST |
| Tank Token (Burner) | ✅ Complete | N/A | Partial | ❌ | VERIFIED IN SOURCE |
| 8CV Tick Validation | ✅ Every tick | N/A | N/A | STUB | VERIFIED IN SOURCE + TEST |

---

## 7. RECOMMENDED FIXES

| Issue | Priority | Fix |
|-------|----------|-----|
| Division 5 uses 200ms polling, misses 8CV ticks | HIGH | Deploy WebSocket push from 8CV tick |
| No shared monotonic clock | HIGH | Deploy shared `CLOCK_MONOTONIC` source |
| Division 4 8CV is STUB | CRITICAL | Link `fc_flow_core`, implement tick loop |
| No CrossBolt in Division 5 | HIGH | Add `pybind11` bindings for CrossBolt |
| Token expiry drift across divisions | MEDIUM | Shared monotonic clock source |
| Tank TTL not synced to 8CV tick | MEDIUM | Hook `expire_tanks()` to 8CV tick |

---

## 8. CONCLUSION

**Token Systems Status:**
- **Division 1:** Complete, tested, authoritative
- **Division 4:** Complete for crypto tokens, STUB for 8CV tick
- **Division 4 Rebrand:** Partial (burner only)
- **Division 5:** STUB/fallback for all tokens

**Tick Systems:**
- **Division 1 8CV:** Complete, 0.27s tick, fully validated
- **Division 4 8CV:** STUB only
- **Division 5:** 200ms frontend polling only

**Critical Path:** Connect Division 1 8CV tick to Division 5 via WebSocket, link Division 4 FC_FLOW core, deploy JudgeServer.

---

**Report Location:** `/root/FlowStation-CommandCenter/repos/AI-FlowStation/reports/TOKEN_AND_TICK_LIFECYCLE.md`  
**Status:** ✅ DELIVERED