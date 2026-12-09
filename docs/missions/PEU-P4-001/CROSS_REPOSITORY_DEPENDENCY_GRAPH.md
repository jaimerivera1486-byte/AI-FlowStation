# CROSS_REPOSITORY_DEPENDENCY_GRAPH.md
## PEU-P4-001 Cross-Repository Dependency Graph
**Mission**: PEU-P4-001 — Sovereign PEU Architecture Identity & Functional Reconciliation  
**Date**: 2026-12-05  
**Authority**: Founder — Juan Jaime Rivera Zamorano  
**Classification**: FOUNDER-LEVEL ARCHITECTURE INTELLIGENCE  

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
sovereign_daemon.cpp (ENTRY POINT)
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
    ├── sovereign (ALL 6 SECTORS S0-S5)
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
| **D3 (Triage)** | **D1 (PEU)** | Dual-lock crypto (HMAC vs XOR) | **MISMATCH** |
| **D4 (FC_FLOW)** | **D1 (PEU)** | ERM interface / Censor expectations | STUB breaks Censor |
| **D2 (FC_FS)** | **D1 (PEU)** | PredatorGate C++ implementation | Separate build |
| **D2 (FC_FS)** | **D1 (PEU)** | Figure-8 8CV topology | Python only |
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

### 3.3 GreenLightTrigger Interface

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
- `validate_green_light()` — structural only, **NO SIGNATURE VERIFY**
- `validate_warrant()` — structural only, **NO SIGNATURE VERIFY**
- War Mode bypass: `if (war_mode_) { on_buzzkill_(gl, empty_warrant); return; }`

### 3.4 ERMBridge Interface

```cpp
// src/integration/erm_bridge.hpp
class ErmBridge {
public:
    ErmBridge(uint8_t room_id, UnixRelay& relay, GreenLightTrigger& gl_trigger, const std::string& erm_sock_path);
    
    void submit_evidence(session_id, target_id, items);
    
private:
    EvidenceBundle score_with_erm(const EvidenceBundle& raw);
    std::string send_to_erm(const std::string& request);  // Returns MOCK PASS on failure
    void process_scored_bundle(const EvidenceBundle& bundle);
};
```

**Critical Defect**: Mock fallback returns `{"score":0.90,"passed":true}` on connection failure.

### 3.5 JudgeBridge Interface

```cpp
// src/auth/judge_bridge.hpp
class JudgeBridge {
public:
    JudgeBridge(const std::string& socket_path);
    ~JudgeBridge();
    
    std::string request_ruling(session_id, user_id, undisputed, flex);
    bool judge_alive();
};
```

**Status**: Built but **NOT WIRED** in daemon main loop.

### 3.4 UnixRelay Interface

```cpp
// src/relay/unix_relay.hpp
class UnixRelay {
public:
    UnixRelay(uint8_t room_id, const std::string& socket_dir);
    
    void start();
    void stop();
    
    // Broadcast to all rooms 0-4
    void warrant(const std::string& payload);
    void green_light(const std::string& payload);
    void alarm(const std::string& payload);
    void war_mode(const std::string& payload);
    void war_stop(const std::string& payload);
    
    // Point-to-point
    void send_to(uint8_t target_room, RelayMsgType type, const std::string& payload);
};
```

**Capabilities**: AF_UNIX abstract namespace, broadcast, point-to-point, priority dispatch
**Security Gaps**: No auth, no encryption, no replay protection

### 3.5 MeshSocket (mesh/socket-layer Branch)

```cpp
// include/mesh_socket.hpp
class MeshSocket {
    // HKDF-SHA256 session key derivation
    // ChaCha20-Poly1305 AEAD for TCP gate
    // NonceStore: 30s window, 8192 entries
    // Transfer token signing/verification (HKDF-derived KEK)
    // Priority dispatch: AUTHORITY(0) > EMERGENCY(1) > STANDARD(2) > GATE(3)
    // Per-core epoll sharding
    // Abstract namespace sockets (auto-cleanup)
    // Transfer token signing/verification (HKDF-derived KEK)
```

**Status**: Branch only, not integrated into daemon.

---

## 3. CROSS-DIVISION DEPENDENCY MATRIX

| From Division | To Division | Dependency | Status |
|---------------|-------------|------------|--------|
| **D1 (PEU)** | **D3 (Triage)** | Monitus ProofEngine HMAC reference | Reference only |
| **D1 (PEU)** | **D2 (FC_FS)** | PredatorGate C++ implementation | Separate build |
| **D1 (PEU)** | **D4 (FC_FLOW)** | Censor/ERM interface compatibility | Interface only |
| **D3 (Triage)** | **D1 (PEU)** | Dual-lock crypto (HMAC vs XOR) | **MISMATCH** |
| **D4 (FC_FLOW)** | **D1 (PEU)** | ERM interface / Censor expectations | STUB breaks Censor |
| **D2 (FC_FS)** | **D1 (PEU)** | PredatorGate C++ implementation | Separate build |
| **D2 (FC_FS)** | **D1 (PEU)** | Figure-8 8CV topology | Python only |
| **D5 (AI-FS)** | **D1 (PEU)** | Mission reports, SEU PoC | Documentation |

---

## 4. INTERFACE CONTRACTS

### 4.1 TokenEngine Interface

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

### 3.6 GreenLightTrigger Interface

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
- `validate_green_light()` — structural only, **NO SIGNATURE VERIFY**
- `validate_warrant()` — structural only, **NO SIGNATURE VERIFY**
- War Mode bypass: `if (war_mode_) { on_buzzkill_(gl, empty_warrant); return; }`

### 3.7 ERMBridge Interface

```cpp
// src/integration/erm_bridge.hpp
class ErmBridge {
public:
    ErmBridge(uint8_t room_id, UnixRelay& relay, GreenLightTrigger& gl_trigger, const std::string& erm_sock_path);
    
    void submit_evidence(session_id, target_id, items);
    
private:
    EvidenceBundle score_with_erm(const EvidenceBundle& raw);
    std::string send_to_erm(const std::string& request);  // Returns MOCK PASS on failure
    void process_scored_bundle(const EvidenceBundle& bundle);
};
```

**Critical Defect**: Mock fallback returns `{"score":0.90,"passed":true}` on connection failure.

### 3.8 JudgeBridge Interface

```cpp
// src/auth/judge_bridge.hpp
class JudgeBridge {
public:
    JudgeBridge(const std::string& socket_path);
    ~JudgeBridge();
    
    std::string request_ruling(session_id, user_id, undisputed, flex);
    bool judge_alive();
};
```

**Status**: Built but **NOT WIRED** in daemon main loop.

### 3.8 UnixRelay Interface

```cpp
// src/relay/unix_relay.hpp
class UnixRelay {
public:
    UnixRelay(uint8_t room_id, const std::string& socket_dir);
    
    void start();
    void stop();
    
    // Broadcast to rooms 0-4
    void warrant(const std::string& payload);
    void green_light(const std::string& payload);
    void alarm(const std::string& payload);
    void war_mode(const std::string& payload);
    void war_stop(const std::string& payload);
    
    // Point-to-point
    void send_to(uint8_t target_room, RelayMsgType type, const std::string& payload);
};
```

**Capabilities**: AF_UNIX abstract namespace, broadcast, point-to-point, priority dispatch
**Security Gaps**: No auth, no encryption, no replay protection

### 3.9 MeshSocket (mesh/socket-layer Branch)

```cpp
// include/mesh_socket.hpp
class MeshSocket {
    // HKDF-SHA256 session key derivation
    // ChaCha20-Poly1305 AEAD for TCP gate
    // NonceStore: 30s window, 8192 entries
    // Transfer token signing/verification (HKDF-derived KEK)
    // Priority dispatch: AUTHORITY(0) > EMERGENCY(1) > STANDARD(2) > GATE(3)
    // Per-core epoll sharding
    // Abstract namespace sockets (auto-cleanup)
    // Transfer token signing/verification (HKDF-derived KEK)
    // Decoy adapter support
```

**Status**: Branch only, not integrated into daemon.

---

## 5. DEPENDENCY CONFLICTS & RESOLUTION

| Conflict | Description | Resolution |
|----------|-------------|------------|
| **LawGic vs Evo Fuse** | Main has 1060-line LawGic; Rebrand has 93-line Evo Fuse stub | Restore LawGic from main → rebrand S2 |
| **Retribution vs Vortex** | Main has 910-line Retribution; Rebrand has 23-line Vortex stub | Restore Retribution from archive → rebrand S3 |
| **FCFlowCore.mint_token() REGRESSION** | `factor_two=true` at mint; `simple_hash()` not HMAC | Fix to TokenEngine HMAC |
| **ExecutorNode XOR vs HMAC** | ProofEngine=HMAC, ExecutorNode=XOR | Fix ExecutorNode to HMAC |
| **Python Judge TEST_MODE** | `SOVEREIGN_TEST_MODE=1` bypasses all crypto | Remove TEST_MODE entirely |
| **Python Judge hardcoded key** | `SECRET_KEY` in source | Externalize to env/vault |
| **Python sockets 0666** | World-writable Unix sockets | Change to 0700 |
| **ERM Bridge mock fallback** | Returns PASS on connection failure | Fail closed |
| **GreenLightTrigger War Mode** | Bypasses ALL GL validation | Remove bypass |
| **LawGic 3FA = boolean only** | `validate_3fa()` checks flags only | Implement crypto validation |
| **FCFlowCore.mint_token() REGRESSION** | `factor_two=true` at mint, `simple_hash()` | Fix to TokenEngine HMAC |
| **ExecutorNode XOR→HMAC** | ProofEngine=HMAC, ExecutorNode=XOR | Fix ExecutorNode to HMAC |
| **test_room2.cpp not in CMakeLists** | 36 tests never run | Add to CMakeLists |
| **5/6 Rooms Not Linked** | Only Room 2 in daemon | Link all 6 rooms |
| **Mesh Transport** | HKDF/AEAD/NonceStore in branch | Integrate into daemon |
| **FC_FLOW ERM stub** | Always returns false | Replace with real ERM |
| **Censor 4 variants** | 4 divergent implementations | Consolidate to 1 |
| **8CV Tick Scheduler** | Missing | Implement 8-core 3.7Hz |
| **AV_IN/AV_OUT** | Empty files (0 bytes) | Implement TuRF |

---

## 6. DEPENDENCY RESOLUTION ORDER

```
WP-001 (Preservation) → WP-002 (Security) → WP-003 (S2 LawGic) → WP-004 (S3 Retribution) 
    → WP-005 (Sector Architecture) → WP-006 (Transport) → WP-007 (Advanced)
```

**Critical Path**: WP-001/002 (Week 1-2) → WP-003/004 (Week 2-3) → WP-005 (Week 3-4) → WP-006 (Week 4-5) → WP-007 (Week 5-6)

---

*Prepared by: PEU-P4-001 Cross-Repository Agent*  
*Date: 2026-12-05*  
*Authority: Founder — Juan Jaime Rivera Zamorano*  
*File: `/root/FlowStation-CommandCenter/repos/AI-FlowStation/docs/missions/PEU-P4-001/CROSS_REPOSITORY_DEPENDENCY_GRAPH.md`*