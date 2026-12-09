# W3-P0 Division 4 Censor Variant Comparison

**Mission:** W3-P0 — Baseline Preservation & Repository Archaeology  
**Date:** 2026-12-04  
**Authority:** Founder — Sole Final Decision-Maker  
**Classification:** READ-ONLY INSPECTION / PRESERVATION / DOCUMENTATION

**SPECIAL PRESERVATION TARGET:** Division 4 — FC_FLOW-  
**Preserve all three Censor variants as separate evidence. Never choose a winner or overwrite one with another.**

---

## 1. EXECUTIVE SUMMARY

Division 4 (FC_FLOW-) contains **four distinct Censor implementation variants** in the enforcement directory. All must be preserved as separate evidence artifacts. This report provides a detailed comparison.

| Variant | File | Lines | Status | Key Characteristics |
|---------|------|-------|--------|---------------------|
| **Current (HEAD)** | `core_engine/src/enforcement/censor.cpp` | 517 | Active + local changes | Full ERM integration; warrant/GL validation; TOKEN_FORGE/FUEL_DRAIN/REPLAY_ATTACK in zero-tolerance |
| **`.bak`** | `core_engine/src/enforcement/censor.cpp.bak` | 512 | Backup | Nearly identical to current; minor formatting |
| **`.simple`** | `core_engine/src/enforcement/censor.cpp.simple` | 278 | Minimal implementation | No ERM; time-based; `std::map` records; `time(nullptr)` |
| **`.backup`** | `core_engine/src/enforcement/censor.cpp.backup` | 512 | Backup | Identical to `.bak` |

**Preservation Requirement:** All four files must be preserved separately. Never overwrite or choose a winner.

---

## 2. DETAILED VARIANT COMPARISON

### 2.1 Current (HEAD) — `censor.cpp` (517 lines)

**Key Features:**
- Full ERM integration (`ERM*` pointer for warrant/GL validation)
- Warrant + Green Light validation with named boolean variables (local change)
- Zero-tolerance incidents: ROOM_FALL, ACCOUNT_TAKEOVER, HOSTILE_CONNECT, MESH_PROBE, **TOKEN_FORGE, FUEL_DRAIN, REPLAY_ATTACK** (local change adds 3)
- Case records: `std::array<CensorRecord, MAX_CASE_RECORDS>` (fixed 128)
- SIT operations: `std::array<SITOperation, MAX_SIT_OPS>` (fixed 32)
- Sector names: 6-room mapping (Sovereign Fuel through SIT Doom Squad)
- Judge reporting with case receipts
- SIT escalation at 3 enforcements (`CASE_ESCALATE_AT = 3`)
- Sector Zero purge capability (cascade)

**Local Changes vs Commit 31a6b68:**
```diff
// Warrant validation extracted to variable
-    if (erm_ && !erm_->has_warrant(target_id, now_ms)) {
+    bool warrant_valid = (erm_ && erm_->has_warrant(target_id, now_ms));
+    if (!warrant_valid) {

// Green Light validation extracted to variable  
-    if (erm_ && !erm_->has_green_light(target_id, now_ms)) {
+    bool green_light_valid = (erm_ && erm_->has_green_light(target_id, now_ms));
+    if (!green_light_valid) {

// Zero-tolerance incidents expanded
         incident != IncidentType::MESH_PROBE &&
+        incident != IncidentType::TOKEN_FORGE &&
+        incident != IncidentType::FUEL_DRAIN &&
+        incident != IncidentType::REPLAY_ATTACK) {
```

### 2.2 `.bak` — `censor.cpp.bak` (512 lines)

**Key Features:**
- Nearly identical to current (pre-local-changes)
- Warrant/GL validation inline (not extracted to variables)
- Zero-tolerance incidents: ROOM_FALL, ACCOUNT_TAKEOVER, HOSTILE_CONNECT, MESH_PROBE (only 4)
- Same ERM integration, case records, SIT operations
- Same sector names and Judge reporting

**Differences from Current:**
1. No local variable extraction for warrant/GL validation
2. Missing TOKEN_FORGE, FUEL_DRAIN, REPLAY_ATTACK in zero-tolerance
3. Minor formatting differences

### 2.3 `.simple` — `censor.cpp.simple` (278 lines)

**Key Features - MINIMAL IMPLEMENTATION:**
- **NO ERM INTEGRATION** - no warrant/GL validation at all
- Time-based: uses `time(nullptr)` and `uint64_t` milliseconds
- Records: `std::map<uint64_t, CensorRecord>` (dynamic, not fixed array)
- SIT operations: `std::map<uint64_t, SITOperation>` (dynamic)
- `initialized_` boolean flag for init state
- No sector names array
- No Judge reporting (stubbed)
- No sector zero purge
- Uses `case_records_.clear()` and `sit_operations_.clear()` on shutdown

**Constructor Signature:**
```cpp
Censor(uint8_t sector_id, ERM* erm, TokenFlow* token_flow_ptr,
       FuelFlow* fuel_flow, GateStats* gate_stats)
```
(ERM, TokenFlow, FuelFlow, GateStats accepted but **not used**)

**Enforce Method:**
```cpp
CensorResult enforce(uint64_t peu_id, CensorMode mode, const std::string& reason)
```
- No timestamp parameter (uses `time(nullptr)`)
- No warrant/GL validation
- Direct mode execution

**Zero Tolerance:**
```cpp
CensorResult enforce_zero_tolerance(uint64_t peu_id, const std::string& reason)
```
- Always calls `terminate_target()` - no incident type checking

### 2.4 `.backup` — `censor.cpp.backup` (512 lines)

**Status:** **IDENTICAL to `.bak`** (verified by line count and content inspection)

---

## 3. STRUCTURAL COMPARISON MATRIX

| Feature | Current | `.bak` / `.backup` | `.simple` |
|---------|---------|-------------------|-----------|
| **Lines** | 517 | 512 | 278 |
| **ERM Integration** | ✅ Full | ✅ Full | ❌ None |
| **Warrant Validation** | ✅ (named var) | ✅ (inline) | ❌ None |
| **Green Light Validation** | ✅ (named var) | ✅ (inline) | ❌ None |
| **Zero-Tolerance Incidents** | 7 types | 4 types | 0 (always terminates) |
| **Case Records** | Fixed array[128] | Fixed array[128] | `std::map` (dynamic) |
| **SIT Operations** | Fixed array[32] | Fixed array[32] | `std::map` (dynamic) |
| **Sector Names** | 6-room array | 6-room array | ❌ None |
| **Judge Reporting** | ✅ Case receipts | ✅ Case receipts | ❌ Stub |
| **SIT Escalation** | ✅ At 3 enforcements | ✅ At 3 enforcements | ✅ At 3 enforcements |
| **Sector Zero Purge** | ✅ Cascade | ✅ Cascade | ❌ None |
| **Time Source** | Parameter `now_ms` | Parameter `now_ms` | `time(nullptr)` |
| **Record Cleanup** | `memset` (secure) | `memset` (secure) | `clear()` |
| **Init Flag** | Implicit (init_ms_) | Implicit (init_ms_) | Explicit `initialized_` |

---

## 4. HEADER COMPARISON (censor.hpp)

The header `core_engine/include/fc_flow/enforcement/censor.hpp` defines the interface used by all variants. Key definitions:

### 4.1 Censor Modes (7 modes)
```cpp
enum class CensorMode : uint8_t {
    ADVISE    = 0,  // Warning only
    REPRIMAND = 1,  // Logged reprimand
    SUSPEND   = 2,  // Temporary suspension
    STRIKE    = 3,  // Formal strike
    STUN      = 4,  // Temporary incapacitation
    TERMINATE = 5,  // Permanent termination
    PURGE     = 6   // Complete removal + blacklist
};
```

### 4.2 Censor Results (7 results)
```cpp
enum class CensorResult : uint8_t {
    CLEAR              = 0,
    DENIED             = 1,
    NO_TARGET          = 2,
    ALREADY_TERMINATED = 3,
    ESCALATED          = 4,
    SELF_DEFENSE       = 5,
    NO_WARRANT         = 6
};
```

### 4.3 Green Light States (4 states)
```cpp
enum class GLState : uint8_t {
    ACTIVE     = 0,
    EXECUTED   = 1,
    RE_ENGAGED = 2,
    ESCALATED  = 3
};
```

### 4.4 Incident Types (7 types)
```cpp
enum class IncidentType : uint8_t {
    ROOM_FALL          = 0,
    ACCOUNT_TAKEOVER   = 1,
    HOSTILE_CONNECT    = 2,
    MESH_PROBE         = 3,
    TOKEN_FORGE        = 4,  // Only in current
    FUEL_DRAIN         = 5,  // Only in current
    REPLAY_ATTACK      = 6,  // Only in current
    OTHER              = 255
};
```

### 4.5 Key Constants
```cpp
static constexpr uint8_t  MAX_CASE_RECORDS     = 128;
static constexpr uint8_t  MAX_SIT_OPS          = 32;
static constexpr uint8_t  SIT_SECTOR           = 5;
static constexpr uint8_t  SECTOR_ZERO          = 0;
static constexpr uint8_t  CASE_ESCALATE_AT     = 3;
```

---

## 5. ERM STUB IMPACT

**Critical Finding:** The ERM stub at `core_engine/include/fc_flow/enforcement/erm_stub.hpp` **breaks Censor completely**:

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

**Impact:** 
- Current and `.bak` variants **always deny** enforcement (warrant/GL always false)
- Only `.simple` variant works (no ERM validation)
- This is a **known architectural gap** in Division 4

---

## 6. LOCAL CHANGES SIGNIFICANCE

The uncommitted changes in `censor.cpp` represent **functional improvements**:

| Change | Security Impact |
|--------|-----------------|
| Named boolean variables for warrant/GL | Improves debuggability; clearer logic flow |
| TOKEN_FORGE in zero-tolerance | Prevents token forgery attacks |
| FUEL_DRAIN in zero-tolerance | Prevents resource exhaustion |
| REPLAY_ATTACK in zero-tolerance | Prevents replay-based bypass |

**These changes should be committed but have not been.**

---

## 7. PRESERVATION REQUIREMENTS

| Variant | Preservation Priority | Reason |
|---------|----------------------|--------|
| **Current** | CRITICAL | Active development head + local improvements |
| **`.bak`** | CRITICAL | Pre-improvement baseline; nearly identical to `.backup` |
| **`.simple`** | CRITICAL | Minimal implementation; no ERM dependency; different architecture |
| **`.backup`** | CRITICAL | Duplicate of `.bak`; confirms backup integrity |

**All four files must be preserved in their current state.** No merging, no winner selection, no deletion.

---

## 8. DEPENDENCY MAP

```
censor.cpp (current) 
    → censor.hpp (interface)
    → erm_stub.hpp (BROKEN - always returns false)
    → cross_validated_token.hpp
    → fuel_flow.hpp
    → predator_gate.hpp
    → stats.hpp
    → ram_wiper.hpp
    → crossbolt.hpp (libsodium)
    → blackseal.hpp (STUB)
    → react.hpp (STUB)
    → reflex.hpp (STUB)
    → monitus.hpp (STUB)
    → monitus_display.hpp (STUB)
    → eight_cv.hpp (STUB)
    → fuel_line.hpp, fuel_tank.hpp, protocol.hpp
    → s0-s6 sector headers (ALL STUBS)
```

---

## 9. CONCLUSION

Division 4's Censor implementation exists in **four distinct variants** representing different architectural approaches:

1. **Current** — Full-featured with ERM integration and local security hardening
2. **`.bak`/`.backup`** — Pre-hardening baseline with full ERM integration
3. **`.simple`** — Minimal standalone implementation without ERM dependency

**The ERM stub renders Current and `.bak` non-functional for enforcement.** Only `.simple` can execute enforcement without external dependencies.

**All variants must be preserved.** The architectural decision between "ERM-integrated" vs "standalone" enforcement remains unresolved.

---

*Prepared by: W3-P0 Baseline Preservation Agent*  
*Date: 2026-12-04*  
*Authority: Founder retains sole final authority*  
*File: `/root/FlowStation-CommandCenter/repos/AI-FlowStation/w3_p0_reports/W3_P0_DIVISION4_CENSOR_VARIANT_COMPARISON.md`*