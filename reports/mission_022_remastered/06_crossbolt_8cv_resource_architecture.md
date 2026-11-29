# Mission 022 — CrossBolt and 8CV Resource Architecture
## WP3: Cryptographic Integrity and Resource Management

**Date**: 2026-11-24  
**Repositories**: `FC_FLOW-` (Division 4), `Sovereign_PEU` (Division 1)  
**Evidence Classification**: VERIFIED / CONFLICTING  

---

## Executive Summary

This report covers the **CrossBolt dual-witness cryptographic protocol** and the **8CV (8-Core-Velocity) resource management engine** — the two pillars of FC_FLOW's runtime integrity and resource scheduling.

**Critical Finding**: Division 5's CrossBolt adapter (`fc_flow_adapter.cpp`) has **buffer overrun vulnerabilities** (array bounds violations) that do not exist in the Division 4 reference implementation.

---

## CrossBolt — Dual-Witness Cryptographic Protocol

### Division 4 Reference Implementation (VERIFIED — CLEAN)

**Files**: `FC_FLOW-/core_engine/include/fc_flow/crypto/crossbolt.hpp`, `crossbolt_lock.hpp`, `src/crypto/crossbolt.cpp`

### Structure Definitions
```cpp
// crossbolt_lock.hpp
struct alignas(8) CrossBolt {
    std::array<uint8_t, 32> pin_a;
    std::array<uint8_t, 32> pin_b;
    std::array<uint8_t, 32> bolt;
    uint64_t timestamp_ns;
    uint8_t sector_id;
    uint8_t stack_id;
    uint8_t reserved[6];
}; // 112 bytes total (static_assert verified)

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

// Buffer sizes calculated from actual components:
// pin_a_input: 32+64+8+1+1+32+8 = 146 bytes
// pin_b_input: 8+1+1+32+8 = 50 bytes  
// bolt_input: 32+32+8+1+1 = 74 bytes
```

### Fire Process (libsodium)
```cpp
// PIN A: HMAC-SHA256 (keyed witness)
// Input: master_secret(32) + hardware_dna(64) + flow_cycle(8) + sector_id(1) + stack_id(1) + entropy(32) + tick_salt(8)
// Key: master_secret
crypto_auth_hmacsha256(lock.pin_a.data(), pin_a_input.data(), pin_a_input_size, input.master_secret.data())

// PIN B: SHA-256 (unkeyed witness)  
// Input: flow_cycle(8) + sector_id(1) + stack_id(1) + entropy(32) + timestamp_ns(8)
crypto_hash_sha256(lock.pin_b.data(), pin_b_input.data(), pin_b_input_size)

// BOLT: Binding HMAC
// Input: pin_a(32) + pin_b(32) + timestamp_ns(8) + sector_id(1) + stack_id(1)
// Key: master_secret
crypto_auth_hmacsha256(lock.bolt.data(), bolt_input.data(), bolt_input_size, input.master_secret.data())
```

### Verification
- Freshness window: 500ms default (configurable)
- Re-derives both pins + bolt
- Constant-time compare via `sodium_memcmp`
- Sector/stack ID validation
- Returns `CrossBoltError` enum for precise failure modes

---

## Division 5 CrossBolt Adapter — BUFFER OVERRUNS (CONFLICTING)

### File: `AI-FlowStation/src/fc_flow/fc_flow_adapter.cpp`

### Reported Violations (Mission 021 Build Warnings)
```cpp
// Line 50: pin_a_input[145] but offset 138 + 8 = 146 > 145
std::memcpy(pin_a_input.data() + offset, &input.tick_salt, 8);

// Line 87: bolt_input[73] but offset 73 = out of bounds (0-72 valid)
bolt_input[offset++] = lock.stack_id;

// Line 135: Same pin_a_input overrun in verify
std::memcpy(pin_a_input.data() + offset, &expected_input.tick_salt, 8);

// Line 182: Same bolt_input overrun in verify
bolt_input[offset++] = lock.stack_id;
```

### Root Cause Analysis
| Buffer | Div 4 Size | Div 5 Size | Div 5 Max Offset | Overrun |
|--------|------------|------------|------------------|---------|
| `pin_a_input` | 146 bytes | 145 bytes | 145 (0-indexed) | **1 byte** at tick_salt copy |
| `bolt_input` | 74 bytes | 73 bytes | 73 (0-indexed) | **1 byte** at stack_id write |

### Div 4 Correct Calculations
```cpp
// pin_a_input: 32(master_secret) + 64(hardware_dna) + 8(flow_cycle) + 1(sector) + 1(stack) + 32(entropy) + 8(tick_salt) = 146
constexpr size_t pin_a_input_size = 32 + 64 + 8 + 1 + 1 + 32 + 8;  // 146

// bolt_input: 32(pin_a) + 32(pin_b) + 8(timestamp) + 1(sector) + 1(stack) = 74
constexpr size_t bolt_input_size = 32 + 32 + 8 + 1 + 1;  // 74
```

### Div 5 Incorrect Declarations
```cpp
// Line 38: std::array<uint8_t, 145> pin_a_input;  // SHOULD BE 146
// Line 78: std::array<uint8_t, 73> bolt_input;    // SHOULD BE 74
```

### Impact
- **Memory corruption** in cryptographic code
- **Undefined behavior** — adjacent memory overwritten
- **Security vulnerability** — potential exploit vector
- **Test passes** because overrun is 1 byte into padding/reserved

### Fix Required
```cpp
// In fc_flow_adapter.cpp:
std::array<uint8_t, 146> pin_a_input;  // Was 145
std::array<uint8_t, 74> bolt_input;    // Was 73
```

---

## 8CV — 8-Core-Velocity Resource Engine

### Division 1 Implementation (VERIFIED)

**Files**: `Sovereign_PEU/src/core/eight_cv.hpp/.cpp`, `Sovereign_PEU/src/core/energy_bank.hpp/.cpp`, `Sovereign_PEU/src/core/stabilizer.hpp/.cpp`, `Sovereign_PEU/src/core/fc_flow_core.hpp/.cpp`

### Architecture
```
┌─────────────────────────────────────────────────────────────┐
│                    8CV ENGINE (0.27s tick)                   │
├─────────────────────────────────────────────────────────────┤
│  EnergyBank (6 rooms × 300 units = 1800 total)              │
│  Stabilizer (tax collector → feeds bank → feeds AI)         │
│  FCFlowCore (figure-8 token flow: top loop ↔ bottom loop)   │
└─────────────────────────────────────────────────────────────┘
```

### Tick Constants
```cpp
static constexpr int64_t TICK_INTERVAL_US = 270000;  // 0.27s = 3.7 Hz
static constexpr uint32_t TICK_REPLENISH = 30u;      // per room per tick
static constexpr uint32_t ROOM_ENERGY_UNITS = 300u;  // max per room
static constexpr uint32_t ROOM_CRITICAL_THRESH = 50; // alert threshold
static constexpr uint32_t BUZZKILL_ZAP_COST = 10;    // emergency reserve
static constexpr uint8_t TOTAL_ROOMS = 6;
```

### Tick Pipeline (Every 0.27s)
```cpp
void tick() {
    tick_count_++;
    
    // Grace period: 15 ticks (~4 seconds) warmup
    if (tick_count_ <= grace_ticks_) return;
    
    // 1. Replenish room energy pools
    replenish_energy();  // +30/room, capped at 300
    
    // 2. Run figure-8 token flow
    flow_.run_cycle(room_energy_);  // Top↔Bottom loop token passing
    
    // 3. Stabilizer taxes rooms → feeds bank → feeds AI
    stabilizer_.stabilize(room_energy_, bank_);
    
    // 4. Background refill (Cookie Monster + TuRF) — OFF hot path
    bank_.background_refill();
    
    // 5. Validate ALL tokens in flight (predator mode)
    validate_tokens();
    
    // 6. Health check — critical energy rooms
    check_room_health();
}
```

### Energy Flow
```
Room Energy (300 max) 
    → Stabilizer tax (50/room/tick) 
        → Energy Bank (reservoir) 
            → AI Fuel (background refill)
            → Emergency reserve (Buzzkill zap = 10 units)
```

### Figure-8 Token Flow (FCFlowCore)
```cpp
// Top Loop: S0(Fuel) → S1(Lock) → S2(Fuse) → S3(Vortex) → back to S0
// Bottom Loop: S3(Vortex) → S4(Interceptor) → S5(Quad) → S6(FlowStation) → back to S3
// S3 (Vortex) = Shared crossover node between loops
```

---

## Division 4 8CV Module (VERIFIED)

**Files**: `FC_FLOW-/modules/Eight_Core_Velocity/eight_cv.hpp/.cpp`

### Simplified Implementation
```cpp
class EightCV {
public:
    EightCV() : running_(false), tick_count_(0) {
        for (int i = 0; i < 6; ++i) room_energy_[i] = 300;
    }
    
    void ignite() { running_ = true; while(running_) { tick(); sleep(270ms); } }
    void ignite_async() { thread_ = std::thread(&EightCV::ignite, this); }
    void shutdown() { running_ = false; }
    
    uint32_t get_room_energy(uint8_t room_id);
    void print_status();
    
private:
    void tick() { /* replenish → flow → stabilize → validate → health */ }
    std::map<uint8_t, uint32_t> room_energy_;
    std::atomic<bool> running_;
    std::atomic<uint32_t> tick_count_;
    std::thread engine_thread_;
};
```

### Status Output
```
╔═══════════════════════════════════╗
║     8CV ENGINE STATUS            ║
╚═══════════════════════════════════╝
  Tick count : 1523
  Running    : YES
  Room 0 energy: 280 / 300
  Room 1 energy: 300 / 300
  Room 2 energy: 265 / 300
  Room 3 energy: 290 / 300
  Room 4 energy: 275 / 300
  Room 5 energy: 300 / 300
```

---

## Division 5 Compute Resource Manager (PARTIALLY VERIFIED)

**File**: `AI-FlowStation/src/native_ai/compute_resource.cpp`

### Detection Capabilities (Real)
- ✅ Architecture (ARM64 detected)
- ✅ CPU cores/threads (8 detected)
- ✅ Memory (7GB total, ~2GB available)
- ✅ OS (Linux 13)
- ✅ GPU detection (none → CPU fallback)
- ✅ Android/Termux/PRoot/Container detection
- ✅ Storage (statvfs)

### Model Compatibility (Static Database)
```cpp
// 6 known models with hardcoded requirements
"llama-3-8b-q4_k_m":    {ram: 6GB,  vram: 0,  gpu: false}
"mistral-7b-q4_k_m":    {ram: 5GB,  vram: 0,  gpu: false}
"phi-3-mini-q4_k_m":    {ram: 3GB,  vram: 0,  gpu: false}
"gemma-2b-q4_k_m":      {ram: 2GB,  vram: 0,  gpu: false}
"gemma-7b-q4_k_m":      {ram: 5GB,  vram: 0,  gpu: false}
"llama-3-70b-q4_k_m":   {ram: 40GB, vram: 24GB, gpu: true}
```

### Resource Limits
- ✅ RAM limit enforcement
- ✅ VRAM limit enforcement
- ✅ Session management (create/list/end)
- ✅ Background monitoring thread (stub)

### Missing (Stub)
- ❌ Real GPU detection (no nvidia-smi/lspci parsing)
- ❌ Thermal throttling awareness
- ❌ Battery/power monitoring
- ❌ Real-time resource pressure feedback to InferenceEngine
- ❌ WP3↔WP4 integration (InferenceEngine never queries ComputeResourceManager)

---

## Division 5 vs Division 1/4 — Resource Architecture Comparison

| Aspect | Div 1 (8CV) | Div 4 (8CV) | Div 5 (ComputeResource) | Status |
|--------|-------------|-------------|-------------------------|--------|
| **Tick Rate** | 0.27s (3.7 Hz) | Not specified | N/A (no tick) | **DIVERGENT** |
| **Energy Model** | 6 rooms × 300 units | 6 rooms × 300 units | RAM/VRAM/CPU only | **PARTIAL** |
| **Stabilizer Tax** | 50/room/tick | Not implemented | Not implemented | **MISSING** |
| **Figure-8 Flow** | Top↔Bottom loops | Not implemented | Not implemented | **MISSING** |
| **Background Refill** | Cookie Monster + TuRF | Not implemented | Not implemented | **MISSING** |
| **Token Validation** | Every tick (predator) | Not implemented | Not implemented | **MISSING** |
| **Buzzkill Integration** | Emergency reserve draw | Not implemented | Not implemented | **MISSING** |
| **Hardware Detection** | Not in 8CV | Not in 8CV | Real (CPU/RAM/GPU) | **DIV 5 ADVANTAGE** |
| **Model Database** | Not in 8CV | Not in 8CV | 6 models static | **DIV 5 ADVANTAGE** |
| **Session Management** | Not in 8CV | Not in 8CV | Full (create/list/end) | **DIV 5 ADVANTAGE** |

---

## WP3↔WP4 Integration Gap (CRITICAL)

### Current State
```cpp
// InferenceEngine::execute() — NEVER queries ComputeResourceManager
std::expected<InferenceResponse, std::string> InferenceEngine::execute(...) {
    // Selects model from registry
    // Loads via provider
    // Runs inference
    // NO resource check before loading
    // NO session resource tracking
}

// ComputeResourceManager — completely isolated
class ComputeResourceManager {
    // Detects hardware
    // Manages model compatibility DB
    // Manages sessions
    // NEVER consulted by InferenceEngine
}
```

### Required Integration
1. **Pre-load check**: InferenceEngine → ComputeResourceManager.can_load_model(model)
2. **Session binding**: Inference session → ComputeResource session
3. **Resource-aware fallback**: On OOM → auto-select smaller model
4. **Token budget enforcement**: Track tokens against session limits
5. **Background pressure**: ComputeResource monitoring → InferenceEngine backpressure

---

## Evidence Summary

| Finding | Classification | Evidence |
|---------|----------------|----------|
| CrossBolt Div 4 correct buffer sizes | **VERIFIED** | `crossbolt.cpp` constexpr calculations (146, 50, 74) |
| CrossBolt Div 5 buffer overruns | **VERIFIED** | Build warnings lines 50, 87, 135, 182; array sizes 145/73 vs needed 146/74 |
| 8CV Div 1 0.27s tick pipeline | **VERIFIED** | `eight_cv.cpp` lines 92-124 |
| 8CV Div 1 Energy/Stabilizer/Flow | **VERIFIED** | `eight_cv.cpp` lines 104-123 |
| 8CV Div 4 simplified module | **VERIFIED** | `modules/Eight_Core_Velocity/eight_cv.cpp` |
| Div 5 ComputeResource detection | **VERIFIED** | `compute_resource.cpp` lines 42-100 |
| Div 5 Model compatibility DB | **VERIFIED** | `compute_resource.cpp` lines 200-280 |
| Div 5 WP3↔WP4 disconnected | **VERIFIED** | `model_provider.cpp` + `compute_resource.cpp` no cross-calls |
| Stabilizer tax (50/room/tick) | **VERIFIED** | `eight_cv.cpp` line 112, `stabilizer.hpp` |
| Figure-8 token flow | **VERIFIED** | `fc_flow_core.hpp` comments |
| Buzzkill zap cost (10 units) | **VERIFIED** | `eight_cv.cpp` line 154 |

---

## Critical Action Items

1. **IMMEDIATE**: Fix CrossBolt buffer sizes in Div 5 `fc_flow_adapter.cpp` (145→146, 73→74)
2. **HIGH**: Implement WP3↔WP4 integration (InferenceEngine ↔ ComputeResourceManager)
3. **MEDIUM**: Port 8CV energy model if mesh resource scheduling needed
4. **MEDIUM**: Implement real GPU detection in ComputeResourceManager
5. **LOW**: Port Stabilizer/Background refill if AI fuel management needed

---

## Conclusion

The **CrossBolt protocol is cryptographically sound in Division 4** but **dangerously broken in Division 5** due to 1-byte buffer overruns in both `fire` and `verify` paths. This must be fixed before any production use.

The **8CV resource architecture is sophisticated in Division 1** (live reactive mesh with figure-8 flow, stabilizer tax, background refill, predator-mode token validation) but **absent in Division 5**. Division 5's ComputeResourceManager provides good hardware detection but operates in isolation from the inference pipeline.

**Division 5 must either**: (a) Port the full 8CV engine from Division 1, or (b) Implement a simplified WP3↔WP4 integration using its existing ComputeResourceManager. Option (b) is recommended for Phase 5.