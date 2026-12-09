# CROSS_REPOSITORY_DEPENDENCY_MAP.md
## PEU-P4-000 — Cross-Repository Dependency Map

**Mission:** PEU-P4-000 — Reconstruction Preservation & Authority Charter  
**Date:** 2026-12-05  
**Authority:** Founder — Juan Jaime Rivera Zamorano  

---

## 1. REPOSITORY OVERVIEW

| Repository | Division | Purpose | HEAD Commit | Status |
|------------|----------|---------|-------------|--------|
| **Sovereign_PEU** | 1 (Primary) | Core PEU architecture — 6 rooms, daemons, burners | `6957962` | Baseline |
| **Sovereign_FC_FLOWStation** | 2 | Parallel PEU evolution — Python burners, Figure-8 8CV | `b29ef02` | Divergent |
| **Triage_Monitus-** | 3 | Dual-lock, proof engine, executor, crossover | `b43483d` | Crypto reference |
| **FC_FLOW-** | 4 | Rebranded enforcement — Censor, sectors S0-S6 | `31a6b68` | Stub-heavy |
| **AI-FlowStation** | 5 | Mission reports, SEU PoC, docs | `e660777` | Documentation |

---

## 2. COMPONENT DEPENDENCY GRAPH

### 2.1 Sovereign_PEU Internal Dependencies

```
┌─────────────────────────────────────────────────────────────────────────────┐
│                         SOVEREIGN_PEU INTERNAL DEPENDENCIES                 │
└─────────────────────────────────────────────────────────────────────────────┘

src/daemon/sovereign_daemon.cpp (ENTRY POINT)
    │
    ├── ScrambleBoot (src/burners/scramble_boot.cpp)
    │       ├── TokenEngine (src/burners/token.cpp)
    │       ├── FuelFlow (src/burners/fuel_flow.cpp)
    │       ├── GateStats (src/burners/gate_stats.cpp)
    │       └── PredatorGate (src/burners/predator_gate.cpp)
    │
    ├── UnixRelay (src/relay/unix_relay.cpp)
    │       ├── WarMode (src/relay/war_mode.cpp)
    │
    ├── Room 2 LawGic (src/rooms/room2_lawgic/room_core.cpp)
    │       ├── TokenEngine
    │       ├── FuelFlow
    │       ├── GateStats
    │       ├── PredatorGate
    │       ├── ERM (src/burners/erm.cpp)
    │       ├── Buzzkill (src/burners/buzzkill.cpp)
    │       ├── 8CV Engine (src/core/eight_cv.cpp)
    │       ├── FCFlowCore (src/core/fc_flow_core.cpp)
    │       ├── EnergyBank (src/core/energy_bank.cpp)
    │       └── Stabilizer (src/core/stabilizer.cpp)
    │
    ├── GreenLightTrigger (src/integration/green_light_trigger.cpp)
    │       ├── UnixRelay
    │       ├── ERM
    │       └── Buzzkill
    │
    ├── ERMBridge (src/integration/erm_bridge.cpp)
    │       ├── UnixRelay
    │       └── Python ERM Server (external)
    │
    ├── JudgeBridge (src/auth/judge_bridge.cpp)
    │       └── Python Judge Server (external)
    │
    ├── Room 1 (3FA-CRT) — NOT LINKED
    ├── Room 3 (Retribution) — NOT LINKED
    ├── Room 4 (AiZone) — NOT LINKED
    └── Room 5 (SIT) — NOT LINKED
```

### 2.2 Rebrand Branch Dependencies

```
src/CMakeLists.txt (MONOLITHIC — 4 EXECUTABLES)
    │
    ├── unleashed (src/daemon/unleashed.cpp)
    │       ├── FuelFlow, TokenEngine, RAMWiper, UnixRelay
    │
    ├── sovereign (ALL 6 SECTORS)
    │       ├── S0 Sovereign Fuel (src/sectors/s0_sovereign_fuel/)
    │       ├── S1 Logic Lock (src/sectors/s1_logic_lock/)
    │       ├── S2 Evo Fuse (src/sectors/s2_evo_fuse/) — STUB
    │       ├── S3 Vortex (src/sectors/s3_vortex/) — STUB
    │       ├── S4 Interceptor (src/sectors/s4_interceptor/)
    │       ├── S5 AiZQuaD (src/sectors/s5_aizquad/)
    │       ├── Shared: burners, core, relay, integration, auth
    │
    ├── sovereign_shield (src/auth/sovereign_shield.cpp)
    │       ├── AuthFlow, JudgeBridge, TokenEngine, RAMWiper, UnixRelay
    │
    └── decoy_adapter (src/decoy_adapter.cpp)
            └── Standalone decoy
```

### 2.3 Cross-Division Dependencies

| From Division | To Division | Dependency | Status |
|---------------|-------------|------------|--------|
| **D1 (PEU)** | **D3 (Triage)** | Monitus ProofEngine HMAC reference | Reference only |
| **D1 (PEU)** | **D2 (FC_FS)** | PredatorGate C++ implementation | Separate build |
| **D1 (PEU)** | **D4 (FC_FLOW)** | Censor/ERM interface compatibility | Interface only |
| **D3 (Triage)** | **D1 (PEU)** | Dual-lock crypto (HMAC vs XOR) | MISMATCH |
| **D4 (FC_FLOW)** | **D1 (PEU)** | ERM interface / Censor expectations | STUB breaks Censor |
| **D2 (FC_FS)** | **D1 (PEU)** | PredatorGate C++ port | Separate build |
| **D5 (AI-FS)** | **D1 (PEU)** | Mission reports, SEU PoC | Documentation |

---

## 3. INTERFACE CONTRACTS

### 3.1 TokenEngine Interface

```cpp
// src/burners/token.hpp
class TokenEngine {
public:
    TokenEngine(const uint8_t* secret, size_t secret_len);
    ~TokenEngine();
    
    // FlexToken mint/verify (HMAC-SHA256)
    FlexToken mint_flex(uint8_t source_room, uint8_t target_room, int64_t timestamp) const;
    bool verify_flex(const FlexToken& token, int64_t now) const;  // Sets factor_two=true on success
    
    // UndisputedCoin mint (6-component HMAC)
    TokenHash mint_undisputed(const uint8_t* seed, size_t seed_len, int64_t timestamp) const;
    
    // Invalidation
    void invalidate(uint32_t target_id);
};
```

**Used by:** Room 1 (3FA), Room 2 (LawGic), Room 3 (Retribution), Room 4, Room 5, FCFlowCore, PredatorGate, GreenLightTrigger, Buzzkill, ScrambleBoot

### 3.2 ERM Interface

```cpp
// src/burners/erm.hpp
class ERM {
public:
    ERM(uint8_t room_id, TokenEngine* token_engine, FuelFlow* fuel_flow, GateStats* gate_stats);
    ~ERM();
    
    bool init(int64_t now_ms);
    void shutdown();
    
    // Incident detection
    uint32_t detect(IncidentType type, uint32_t target_id, ThreatLevel threat, const char* evidence, int64_t now_ms);
    bool report_to_judge(uint32_t incident_id, int64_t now_ms);
    
    // Zero tolerance (self-defense)
    VerdictLevel zero_tolerance_check(IncidentType type, uint32_t target_id, int64_t now_ms);
    
    // Warrant management
    bool receive_warrant(const Warrant& w, int64_t now_ms);
    bool has_warrant(const std::string& target_id, int64_t now_ms) const;
    const Warrant* get_warrant(const std::string& target_id) const;
    
    // Green Light management
    bool receive_green_light(const GreenLight& gl, int64_t now_ms);
    bool has_green_light(const std::string& target_id, int64_t now_ms) const;
    void mark_executed(const std::string& target_id, int64_t now_ms);
    
    // Watchlist
    void add_to_watchlist(uint32_t target_id, int64_t now_ms);
    bool is_on_watchlist(uint32_t target_id) const;
    
    // Room Zero (Apex) only
    bool command_room(uint8_t target_room, uint8_t command, int64_t now_ms);
    bool trigger_av_alarm(uint8_t room_id, int64_t now_ms);
    bool push_update(uint8_t target_rooms, const uint8_t* payload, size_t payload_len, int64_t now_ms);
    bool receive_update(const PredatorUpdate& update, int64_t now_ms);
    bool receive_warrant_copy(const Warrant& w, int64_t now_ms);
    bool receive_gl_copy(const GreenLight& gl, int64_t now_ms);
};
```

**Used by:** All rooms (via RoomCore base), GreenLightTrigger, Buzzkill, Censor (FC_FLOW)

### 3.3 Buzzkill Interface

```cpp
// src/burners/buzzkill.hpp
class Buzzkill {
public:
    Buzzkill(uint8_t room_id, ERM* erm, TokenEngine* token_engine, FuelFlow* fuel_flow, GateStats* gate_stats);
    ~Buzzkill();
    
    bool init(int64_t now_ms);
    void shutdown();
    
    // Main fire — needs warrant + green light from Judge
    BuzzResult execute(const std::string& target_id, BuzzMode mode, const char* reason, int64_t now_ms);
    
    // Zero tolerance — self defense — no warrant needed
    BuzzResult execute_zero_tolerance(const std::string& target_id, IncidentType incident, const char* evidence, int64_t now_ms);
    
    // Nuke — Room Zero only
    BuzzResult execute_nuke(const std::string& target_id, const char* reason, int64_t now_ms);
    
    // Reporting
    bool report_to_judge(uint32_t zap_id, int64_t now_ms);
    
    // SIT escalation
    bool escalate_to_sit(const std::string& target_id, uint32_t zap_id, int64_t now_ms);
    
    // Queries
    const ZapRecord* get_zap_record(const std::string& target_id) const;
    uint8_t get_zap_count(const std::string& target_id) const;
    bool is_escalated(const std::string& target_id) const;
};
```

**Used by:** GreenLightTrigger (on_buzzkill callback), LawGic, Room 3 Retribution, Censor (FC_FLOW)

### 3.4 GreenLightTrigger Interface

```cpp
// src/integration/green_light_trigger.hpp
class GreenLightTrigger {
public:
    GreenLightTrigger(uint8_t room_id, UnixRelay& relay, BuzzkillCallback on_buzzkill, WarrantCallback on_warrant);
    
    // Room 2 (Judge) only
    std::string issue_warrant(session_id, target_id, target_room, crime, evidence_hash, judge_signature);
    bool issue_green_light(session_id, target_id, action, warrant_id, judge_signature);
    
    // Callbacks from relay
    void on_green_light(const RelayMsg& msg);
    void on_warrant(const RelayMsg& msg);
    
    // Validation
    bool validate_green_light(const GreenLight& gl) const;
    bool validate_warrant(const Warrant& w) const;
    bool has_warrant(const std::string& warrant_id) const;
    Warrant get_warrant(const std::string& warrant_id) const;
    
    // War mode
    bool war_mode() const { return war_mode_; }
    void set_war_mode(bool enabled) { war_mode_ = enabled; }
};
```

**Critical Defects:**
- `validate_green_light()` — structural only, **NO SIGNATURE VERIFICATION**
- `validate_warrant()` — structural only, **NO SIGNATURE VERIFICATION**
- War Mode bypass: `if (war_mode_) { on_buzzkill_(gl, empty_warrant); return; }`

---

## 3. CROSS-REPOSITORY INTERFACE COMPATIBILITY

### 3.1 Python Services Interface

| Service | Socket Path | Protocol | Auth | Crypto | Status |
|---------|-------------|----------|------|--------|--------|
| **Judge Server** | `/tmp/sovereign/judge_python.sock` | JSON/Unix | ❌ None | HMAC-SHA256 (TEST_MODE bypass) | DISCONNECTED |
| **ERM Server** | `/tmp/sovereign/erm_python.sock` | JSON/Unix | ❌ None | Mock fallback = PASS | DISCONNECTED |

### 3.2 FC_FLOW Censor Expectations

```cpp
// Censor expects ERM with:
bool has_warrant(const std::string& target_id, uint64_t now_ms) const;
bool has_green_light(const std::string& target_id, uint64_t now_ms) const;
const Warrant* get_warrant(const std::string& target_id) const;
void mark_executed(const std::string& target_id, uint64_t now_ms);
void command_room(uint8_t room, uint8_t cmd, uint64_t now_ms);
```

**Reality:** FC_FLOW `erm_stub.hpp` returns `false` for all → **Censor non-functional**

### 3.3 Triage Monitus Dual Lock

| Component | Algorithm | Status |
|-----------|-----------|--------|
| ProofEngine | HMAC-SHA256 (6-component) | ✅ Correct |
| ExecutorNode | XOR of witnesses | ❌ **MISMATCH** |

**Impact:** Dual Lock broken — ProofEngine generates HMAC, ExecutorNode verifies with XOR

---

## 5. BUILD SYSTEM DEPENDENCIES

### 5.1 Main Branch CMake Structure

```
CMakeLists.txt (root)
    ├── add_subdirectory(src)
    ├── add_subdirectory(tests)
    ├── add_subdirectory(examples)
    └── add_subdirectory(transport)

src/CMakeLists.txt
    ├── add_library(burners STATIC ...)          ← TokenEngine, ERM, Buzzkill, etc.
    ├── add_subdirectory(daemon)                 ← sovereign_daemon
    │       └── target_link_libraries(sovereign_daemon burners OpenSSL::Crypto pthread)
    │
    ├── add_subdirectory(rooms/room1_3fa_cert)   ← Room 1 (NOT linked to daemon)
    ├── add_subdirectory(rooms/room2_lawgic)     ← Room 2 (LINKED in daemon)
    ├── add_subdirectory(rooms/room3_retribution) ← Room 3 (NOT linked)
    ├── add_subdirectory(rooms/room4_aizone)     ← Room 4 (NOT linked)
    ├── add_subdirectory(rooms/room5_sit)        ← Room 5 (NOT linked)
    ├── add_subdirectory(core)                   ← 8CV, EnergyBank, etc.
    ├── add_subdirectory(relay)                  ← UnixRelay, WarMode
    ├── add_subdirectory(integration)            ← GreenLightTrigger, ERMBridge
    ├── add_subdirectory(auth)                   ← JudgeBridge, AuthFlow
    └── add_subdirectory(burners)                ← Already added above (redundant?)

tests/CMakeLists.txt
    ├── test_room2.cpp — MISSING from CMakeLists.txt (local fix adds it)
    ├── test_buzzkill.cpp
    ├── test_erm.cpp
    ├── test_token.cpp
    ├── test_predator.cpp
    ├── test_relay.cpp
    ├── test_scramble.cpp
    ├── test_token.cpp
    ├── test_8cv.cpp
    ├── test_nonce_store.cpp (mesh/socket-layer only)
    ├── test_transfer_token.cpp (mesh/socket-layer only)
    ├── test_aead.cpp (mesh/socket-layer only)
    └── ... 18 total test targets
```

### 5.2 Rebrand Branch CMake Structure

```
CMakeLists.txt (MONOLITHIC)
    ├── Stage 1: unleashed (FuelTank + tokens)
    ├── Stage 2: sovereign (ALL 6 sectors linked)
    ├── Stage 3: sovereign_shield (standalone auth)
    └── Stage 4: decoy_adapter (standalone decoy)
```

---

## 6. DEPENDENCY CONFLICTS & RESOLUTION

| Conflict | Description | Resolution |
|----------|-------------|------------|
| **LawGic vs Evo Fuse** | Main has 1060-line LawGic; Rebrand has 58-line Evo Fuse stub | Restore LawGic from main → rebrand S2 |
| **Retribution vs Vortex** | Main has 910-line Retribution; Rebrand has 23-line Vortex stub | Restore Retribution from archive → rebrand S3 |
| **FCFlowCore.mint_token() REGRESSION** | `factor_two=true` at mint, `simple_hash()` | Fix to use `TokenEngine::mint_flex()` |
| **ExecutorNode XOR vs HMAC** | ProofEngine=HMAC, ExecutorNode=XOR | Fix ExecutorNode to use HMAC |
| **Python Judge TEST_MODE** | `SOVEREIGN_TEST_MODE=1` bypasses all crypto | Remove TEST_MODE entirely |
| **Python Judge Hardcoded Key** | `SECRET_KEY` in source | Externalize to env var |
| **Python Sockets 0666** | World-writable Unix sockets | Change to 0700 |
| **ERM Bridge Mock Fallback** | Returns PASS on connection failure | Fail closed |
| **GreenLightTrigger War Mode** | Bypasses ALL validation | Remove bypass |
| **LawGic 3FA** | Boolean only | Call `TokenEngine::verify_flex()` + UndisputedCoin HMAC |
| **Warrant/GL Signature Verify** | Not implemented | Implement HMAC verification |
| **JudgeBridge/ERMBridge** | Not wired in daemon | Wire in daemon main loop |
| **UnixRelay** | No auth/encrypt/replay | Integrate mesh/socket-layer |
| **FCFlowCore.mint_token() REGRESSION** | `factor_two=true` at mint, `simple_hash()` | Fix to use TokenEngine |
| **ExecutorNode XOR→HMAC** | ProofEngine=HMAC, ExecutorNode=XOR | Align to HMAC |
| **test_room2.cpp** | Not in CMakeLists.txt | Add to CMakeLists.txt |
| **5/6 Rooms Not Linked** | Only Room 2 in daemon | Link all 6 sectors |
| **Mesh Transport** | HKDF/AEAD/NonceStore in branch | Integrate into daemon |
| **FC_FLOW ERM Stub** | Always returns false | Replace with real ERM |
| **Censor 4 Variants** | No canonical version | Consolidate to 1 |
| **8CV Tick Scheduler** | Missing | Implement 8-core 3.7Hz |
| **AV_IN/AV_OUT** | Empty files | Implement TuRF |

---

*Prepared by: PEU-P4-000 Cross-Repository Agent*  
*Date: 2026-12-05*  
*Authority: Founder — Juan Jaime Rivera Zamorano*  
*File: `/root/FlowStation-CommandCenter/repos/AI-FlowStation/docs/missions/PEU-P4-000/CROSS_REPOSITORY_DEPENDENCY_MAP.md`*