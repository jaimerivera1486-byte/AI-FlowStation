# Division 1, 3, 4 Source Attribution Mapping
## Mission 020 — Cross-Division Source Attribution Analysis

**Date**: 2026-11-24  
**Repository**: jaimerivera1486-byte/AI-FlowStation  
**Branch**: mission/001-foundation  
**HEAD**: d69936e (Mission 001: checkpoint 2)  
**Status**: ✅ **SOURCE ATTRIBUTION MAPPED**

---

## Executive Summary

This report maps every Division 5 (AI-FlowStation) component to its original source division, establishing clear provenance for the unified architecture.

---

## Division 1 — Sovereign PEU (Security Foundation)

### Core Security Components

| Component | Source File | Division 5 Target | Status |
|-----------|-------------|-------------------|--------|
| **Undisputed Coin** | `src/burners/undisputed_coin.cpp` (441 lines) | `src/security/undisputed_coin.cpp` | ✅ Ported via adapter |
| **Flex Token** | `src/burners/token.cpp` (229 lines) | `src/security/flex_token.cpp` | ✅ Ported via adapter |
| **CrossBolt** | `src/burners/...` (in burners) | `src/fc_flow/fc_flow_adapter.cpp` | ✅ Wrapped via FC_FLOW adapter |
| **REFLEX** | `src/burners/...` (in burners) | `src/fc_flow/fc_flow_adapter.cpp` | ✅ Wrapped via FC_FLOW adapter |
| **8CV Engine** | `src/core/eight_cv.cpp/hpp` | `src/engine/eight_core_engine.cpp` | ⚠️ Port needed |
| **6-Room Mesh** | `src/rooms/room*_*/` | `src/integration/` | ⚠️ Partial port |
| **Burner Subsystem (12 modules)** | `src/burners/*.cpp/hpp` | `src/security/burner/` | ⚠️ Port needed |

### Key Division 1 Components

| Component | Source File | Lines | Key Feature |
|-----------|-------------|-------|-------------|
| Undisputed Coin | `src/burners/undisputed_coin.cpp` | 441 | 6-component HMAC, decoy layer, tick salt |
| Flex Token | `src/burners/token.cpp` | 229 | 2-factor (factor_one + factor_two) |
| CrossBolt | In burners | N/A | Dual-witness HMAC-SHA256 + SHA-256 |
| REFLEX | In burners | N/A | Sub-5ms halt, atomic bitmask |
| 8CV Engine | `src/core/eight_cv.cpp/hpp` | 8 cores @ 3.7Hz | 1.8 units/tick/core |
| Fuel Flow | `src/burners/fuel_flow.cpp` | Mesh heartbeat |
| ERM | `src/burners/erm.cpp` | Ecosystem Reactive Mesh |
| Buzzkill | `src/burners/buzzkill.cpp` | 3-tier escalation |
| Predator Gate | `src/burners/predator_gate.cpp` | Hardware gate |
| Unix Relay | `src/relay/unix_relay.cpp` | AF_UNIX sockets |

---

## Division 2 — Sovereign_FC_FLOWStation (Version One)

### Original Architecture (FlowStationLab_Notes)

| Component | Source | Division 5 Status |
|-----------|--------|-------------------|
| **Python Pipeline Tools** | 5 tools | ✅ Ported to C++ in `src/pipeline/` |
| **TypeScript Extension** | 15+ files | ⚠️ Partial (Room 3/4, LayoutManager missing) |
| **Python Server** | `FlowStation-v1.1.0-FC_FLOW.py` | ✅ Copied to `src/version_one/` |
| **TerminalBridge.ts** | TypeScript bridge | ❌ NOT in Division 5 |
| **Room 1-4 HTML/JS** | 4 HTML files | **MISSING** |
| **LayoutManager.ts** | 2x2 grid layout | **MISSING** |
| **Room 3/4 Panels** | TypeScript | **MISSING** |
| **PipelineState.ts** | Inline in TerminalBridge | **INLINE** in TerminalBridge.ts |
| **Room HTML files (4)** | HTML/JS | **MISSING** |
| **build_ui.py** | Build script | **MISSING** |

### Division 2 Architecture (FlowStationLab_Notes)

| Phase | Description | Division 5 Status |
|-------|-------------|-------------------|
| **FORGE** | You + AI build logic, versions compete | ✅ C++ Execution Console |
| **LOCK** | Room Zero signs off, Room LOCKED | ✅ Execution Console |
| **SPLIT** | Locked logic → modules | ✅ C++ pipeline |
| **SORT** | Unix file structure | ✅ C++ pipeline |
| **INTEGRATE** | Python → C++ compilation | ⚠️ Partial |

### Division 2 Key Files

| File | Lines | Purpose |
|------|-------|---------|
| `FlowStation-v1.1.0-FC_FLOW.py` | 1527 | Main Python server (HTTP 8080 + WS 8081) |
| `TerminalBridge.ts` | 1109 | WebSocket/HTTP bridge |
| `TerminalBridgeFactory.ts` | ~100 | Factory pattern |
| `SessionManager.ts` | ~200 | PIN/TTL auth (PBKDF2-SHA256, 260k iter) |
| `SessionPanel.ts` | ~450 | Session UI panel |
| `Room1Panel.ts` | ~250 | Command Post webview |
| `Room2Panel.ts` | ~200 | File Status webview |
| `LayoutManager.ts` | ❌ MISSING | 2x2 grid layout |
| `Room3Panel.ts` | **MISSING** | Terminal webview |
| `Room4Panel.ts` | ❌ **MISSING** | AI Chat webview |
| `build_ui.py` | ~200 | Compiles 4 rooms → compiled.html |

---

## Division 3 — Triage Monitus (Dual-Lock)

### Core Architecture

| Component | File | Lines | Status |
|-----------|------|-------|--------|
| **Monitus Proof Engine** | `src/sectors/s0_monitus/monitus_proof_engine.cpp/hpp` | ~170 | ✅ FULL |
| **Crossover Node (S3)** | `src/sectors/s3_crossover/crossover_node.cpp/hpp` | ~80 | ✅ FULL |
| **Executor Node (S5)** | `src/sectors/s5_executor/executor_node.cpp/hpp` | ~126 | ✅ FULL |
| **Types** | `src/core/triage_types.hpp` | 121 | ✅ Complete |

### Dual-Lock Architecture

| Witness | Algorithm | Sector | Purpose |
|---------|-----------|--------|---------|
| **Witness A (Vector A)** | HMAC-SHA256 | S0 Monitus | Authority Proof |
| **Witness B (Vector B)** | SHA-256 | S3 Crossover | Challenge Response |
| **Crossover Node (S3)** | Heterogeneous validation | S3 Crossover | Timing + cycle sync |
| **Executor Node (S5)** | Order-bound relay | S5 Executor | Proof verification + hardware exec |

### Dual-Lock Verification Flow

```
1. MonitusProofEngine.generate_vector_a() → MSF_VectorA (HMAC-SHA256)
2. CrossoverNode.generate_vector_b() → MSF_VectorB (SHA-256)
3. CrossoverNode.validate_crossover() → Timing + cycle sync
4. ExecutorNode.verify_proof_signature() → XOR(A⊕B) + constant-time
5. execute_order_bound() → Hardware callback if valid
```

### Battle-Tested Results

| Metric | Value |
|--------|-------|
| Total Attacks Blocked | 900,867 |
| Success Rate | 100% |
| Attack Scenarios | 9 (Replay, Forged, Corrupted, Compromise, Desync, Stale, MITM, Timing, Rapid Fire) |
| Throughput | 50,018 proofs/sec |
| Avg Latency | 19 μs |
| Proof Verification | < 100μs (constant-time) |

### Division 5 Integration

| Component | Division 5 Status | Integration Method |
|-----------|-------------------|-------------------|
| MonitusProofEngine | ✅ Adapter (`src/triage/triage_adapter.cpp`) | STUB witnesses |
| CrossoverNode | ⚠️ STUB | Port needed |
| ExecutorNode | ⚠️ STUB | Port needed |
| Dual-Lock Types | ✅ In `src/triage/triage_adapter.hpp` | Defined |
| Triage Adapter Tests | 16/16 PASS | STUB witnesses |

---

## Division 4 — FC_FLOW (Fuel Command Flow)

### Module Inventory (12 Modules)

| Module | Status | Implementation |
|--------|--------|----------------|
| **CrossBolt** | ✅ **FULL** | `crypto/crossbolt.cpp` (248 lines) |
| **REFLEX** | ✅ **FULL** | `enforcement/reflex.cpp` (138 lines) |
| **BlackSeal** | ⚠️ **STUB** | `enforcement/blackseal.hpp` |
| **Censor** | ⚠️ **STUB** | `enforcement/censor.hpp` |
| **Monitus** | ⚠️ **STUB** | `enforcement/monitus.hpp` |
| **REACT** | ⚠️ **STUB** | `enforcement/react.hpp` |
| **Slingshot** | ⚠️ **STUB** | `burner/slingshot_validator.hpp` |
| **FuelLine** | ⚠️ **STUB** | `fuel/fuel_line.hpp` |
| **FuelTank** | ⚠️ **STUB** | `fuel/fuel_tank.hpp` |
| **8CV Engine** | ⚠️ **STUB** | `engine/eight_cv.hpp` (header only) |
| **Slingshot Validator** | ⚠️ **STUB** | `burner/slingshot_validator.hpp` |
| **Cross Validator** | ⚠️ **PARTIAL** | `burner/cross_validator.cpp` |

### CrossBolt (FULL — Division 4 Source)

**Files**: `core_engine/src/crypto/crossbolt.cpp` (248 lines), `include/fc_flow/crypto/crossbolt.hpp`

**Dual-Witness Architecture**:
- **PIN A**: HMAC-SHA256 (keyed witness) — 6 components
- **PIN B**: SHA-256 (challenge-response) — 5 components
- **BOLT**: Binding HMAC binding PIN A + PIN B + timestamp

**Verification**: Constant-time comparison via `sodium_memcmp`

### REFLEX (FULL — Division 4 Source)

**Files**: `enforcement/reflex.cpp` (138 lines), `include/fc_flow/enforcement/reflex.hpp`

**Specifications**:
- Sub-5ms guaranteed (atomic bitmask)
- 7 sectors (bitmask)
- Emergency broadcast halt
- Manual override only (`reset()`)

### 8CV Engine (Division 4 — STUB)

**Header Only**: `include/fc_flow/engine/eight_cv.hpp` (50 lines)

```cpp
constexpr uint8_t  CORE_COUNT       = 8;
constexpr uint32_t TICK_INTERVAL_US = 270000; // 3.7Hz
constexpr float    UNITS_PER_TICK   = 1.8f;
```

**Implementation**: STUB only (`engine/eight_cv.cpp` not found in core_engine/src/)

### CrossBolt Dual-Witness Details

| Component | Algorithm | Input Components |
|-----------|-----------|------------------|
| **PIN A** | HMAC-SHA256 | master_secret(32) + hardware_dna(64) + flow_cycle(8) + sector_id(1) + stack_id(1) + entropy(32) + tick_salt(8) = 145 bytes |
| **PIN B** | SHA-256 | flow_cycle(8) + sector_id(1) + stack_id(1) + entropy(32) + timestamp_ns(8) = 50 bytes |
| **BOLT** | HMAC-SHA256 | pin_a(32) + pin_b(32) + timestamp_ns(8) + sector_id(1) + stack_id(1) = 74 bytes |

**Freshness Window**: 500ms default

---

## Source Attribution Summary Matrix

| Capability | Original Division | Best Implementation | Division 5 Status |
|------------|-------------------|---------------------|-------------------|
| Undisputed Coin | Div 1 | Div 1 (C++) | Adapter wraps Div 1 |
| Flex Token | Div 1 | Div 1 (C++) | Adapter wraps Div 1 |
| CrossBolt | Div 4 | Div 4 (C++) | Adapter wraps Div 4 |
| REFLEX | Div 4 | Div 4 (C++) | Adapter wraps Div 4 |
| 8CV Engine | Div 1 | Div 1 (C++) | Div 4 STUB; Div 5 needs port |
| 6-Room Mesh | Div 1 | Div 1 (C++) | Div 5 adapter partial |
| Triage Dual-Lock | Div 3 | Div 3 (C++) | Adapter wraps Div 3 |
| 4-Room UI | Div 2 | Div 2 (TypeScript) | MISSING in Div 5 |
| TerminalBridge | Div 2 | Div 2 (TypeScript) | MISSING |
| PIN/TTL Auth | Div 2 | Div 2 (Python) | Not ported |
| AI Memory Bank | Div 2 | Div 2 (Python) | Not ported |
| Pipeline Tools | Div 2 | Div 2 (Python) | Ported to C++ |
| Pipeline Tools (C++) | Div 5 | Div 5 (C++) | ✅ Complete |
| 8CV Engine | Div 1 | Div 1 (C++) | Div 4 STUB; Div 5 needs port |
| 8CV Engine (Div 4) | Div 4 | STUB only | Div 4 STUB |
| Triage Dual-Lock | Div 3 | Div 3 (C++) | Adapter wraps Div 3 |
| CrossBolt | Div 4 | Div 4 (C++) | ✅ Adapter wraps |
| REFLEX | Div 4 | Div 4 (C++) | ✅ Adapter wraps |
| BlackSeal/Censor/Monitus/REACT/Slingshot | Div 4 | STUB | STUB in Div 5 |
| FuelLine/FuelTank/8CV | Div 1/4 | STUB | STUB in Div 5 |

---

## Source Provenance Summary

| Capability | Best Source Division | Division 5 Integration |
|------------|---------------------|------------------------|
| Undisputed Coin | **Div 1** | Adapter wraps Div 1 |
| Flex Token | **Div 1** | Adapter wraps Div 1 |
| CrossBolt | **Div 4** | FC_FLOW Adapter |
| REFLEX | **Div 4** | FC_FLOW Adapter |
| 8CV Engine | **Div 1** | Port needed from Div 1 |
| 6-Room Mesh | Div 1 | Partial adapter |
| Triage Dual-Lock | Div 3 | Triage Adapter |
| 4-Room UI | **Div 2** | **MISSING** — recover Div 2 |
| TerminalBridge | **Div 2** | **MISSING** — recover Div 2 |
| PIN/TTL Auth | Div 2 | Port to C++ |
| AI Memory Bank | Div 2 | Port Python → C++ |
| Pipeline Tools | Div 2 | Ported to C++ ✅ |
| Burner Subsystem | Div 1 | Port C++ |

---

**Report Location**: `reports/mission_020_reconciliation/06_division1_3_4_source_attribution.md`  
**Android Downloads**: `/storage/emulated/0/Download/06_division1_3_4_source_attribution_2026-11-24.md`