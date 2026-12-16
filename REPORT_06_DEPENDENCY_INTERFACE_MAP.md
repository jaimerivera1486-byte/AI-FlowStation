# REPORT 06 — DEPENDENCY AND INTERFACE MAP

**Mission:** PEU-FLEX-ARCH-ARCHAEOLOGY-001  
**Date:** 2026-12-13  
**Authority:** Founder — Sole Final Decision-Maker  

---

## 1. REPOSITORY-LEVEL DEPENDENCY GRAPH

### 1.1 Repository Dependencies

```
┌─────────────────────────────────────────────────────────────────────────────┐
│                        REPOSITORY DEPENDENCY GRAPH                          │
├─────────────────────────────────────────────────────────────────────────────┤
│                                                                             │
│  AI-FlowStation (PRIMARY)                                                   │
│  ├── src/peu/ (PEU Core) ──────────────────────────────────────────────┐   │
│  │   ├── burners/ (TokenEngine, PredatorGate, FuelFlow, etc.)           │   │
│  │   ├── auth/ (AuthFlow, JudgeBridge)                                   │   │
│  │   ├── rooms/room2_lawgic/ (LawGic)                                    │   │
│  │   ├── room0/ (Room0 SOC/Fuel)                                         │   │
│  │   ├── relay/ (UnixRelay)                                              │   │
│  │   ├── integration/ (GreenLightTrigger, ErmBridge)                     │   │
│  │   ├── core/ (FCFlowCore, EightCV, mesh_types.h)                      │   │
│  │   └── tests/                                                          │   │
│  │                                                                       │   │
│  │   DEPENDS ON: Sovereign_PEU (for Python Judge/ERM interfaces)        │   │
│  └──────────────────────────────────────────────────────────────────────┘   │
│                                                                             │
│  FC_FLOW- (PARALLEL)                                                        │
│  ├── core_engine/ (FlexToken, UndisputedCoin, FCFlowCore, EightCV)       │   │
│  ├── modules/ (AiZQuaD, Eight_Core_Velocity, EvoFuse, etc.)              │   │
│  └── tests/                                                               │   │
│                                                                             │
│  Sovereign_PEU (ROOT)                                                       │
│  ├── python/sovereign/ (judge_server.py, erm_server.py, run_servers.py)  │   │
│  ├── src/ (mirrors AI-FlowStation/src/peu/)                              │   │
│  ├── rooms/room2_lawgic/ (LawGic original)                               │   │
│  └── python/ (judge_server.py, erm_server.py)                            │   │
│                                                                             │
│  Sovereign_FC_FLOWStation, Sovereign_PEU_mesh, etc.                      │
│  → Additional divisions/branches, not directly in core dependency chain   │
│                                                                             │
└─────────────────────────────────────────────────────────────────────────────┘
```

---

## 2. COMPONENT-LEVEL DEPENDENCY MAP (AI-FlowStation/src/peu/)

### 2.1 Core Infrastructure Layer

```
┌─────────────────────────────────────────────────────────────────┐
│                    INFRASTRUCTURE LAYER                          │
├─────────────────────────────────────────────────────────────────┤
│                                                                  │
│  ┌─────────────┐  ┌─────────────┐  ┌─────────────┐             │
│  │  TokenEngine │  │  FuelFlow    │  │  GateStats   │             │
│  │  (HMAC-SHA256)│  │  (3/10 rule) │  │  (Atomic)    │             │
│  └──────┬───────┘  └──────┬───────┘  └──────┬───────┘             │
│         │                │                │                      │
│         └────────────────┼────────────────┘                       │
│                          ▼                                       │
│              ┌───────────────────────┐                           │
│              │      PredatorGate     │                           │
│              │  (Fuel-gated validation)│                          │
│              └───────────┬───────────┘                           │
│                          │                                       │
└──────────────────────────┼──────────────────────────────────────┘
                           │
              ┌────────────┼────────────┐
              ▼            ▼            ▼
        ┌──────────┐ ┌──────────┐ ┌──────────┐
        │  LawGic  │ │  Room 0  │ │ ScrambleBoot│
        │ (Room 2) │ │ (Room 0) │ │  (Keys)    │
        └────┬─────┘ └────┬─────┘ └────┬─────┘
             │            │            │
             └────────────┼────────────┘
                          ▼
                   ┌───────────────┐
                   │  UnixRelay    │
                   │  (Central Bus)│
                   └───────┬───────┘
                           │
              ┌────────────┼────────────┐
              ▼            ▼            ▼
        ┌──────────┐ ┌──────────┐ ┌──────────┐
        │ JudgeBrdg│ │ ErmBridge│ │GreenLight│
        │ (Python) │ │ (Python) │ │ Trigger  │
        └──────────┘ └──────────┘ └──────────┘
                           │
                           ▼
                    ┌───────────────┐
                    │ Python Judge  │
                    │  (Wrong Auth) │
                    └───────────────┘
```

---

### 2.2 Detailed Dependency Matrix

| Component | Depends On (Direct) | Provides To | Interface Type |
|-----------|---------------------|-------------|----------------|
| **TokenEngine** | OpenSSL, RAMWiper | FlexToken mint/verify, UndisputedCoin mint/verify, HMAC-SHA256 | Direct calls |
| **FuelFlow** | None (standalone) | PredatorGate, LawGic, ScrambleBoot, Room0 | Direct calls |
| **GateStats** | std::atomic | PredatorGate, LawGic, Buzzkill | Direct calls |
| **PredatorGate** | TokenEngine, FuelFlow, GateStats | LawGic (verify_incoming_token), AuthFlow (indirect) | Direct calls |
| **RAMWiper** | mlock/munlock | TokenEngine, PredatorGate, TokenEngine, ScrambleBoot | Static methods |
| **SecureBuffer** | RAMWiper | TokenEngine (secret_), Room0 (not used), LawGic (not used) | RAII template |
| **ScrambleBoot** | TokenEngine, FuelFlow, GateStats, PredatorGate | Room0 (key rotation - NOT CONNECTED), LawGic (indirect) | Direct calls |
| **LawGic** | TokenEngine, FuelFlow, GateStats, PredatorGate, FCFlowCore, EightCV, ERM, Buzzkill | AuthFlow (via JudgeBridge), GreenLightTrigger, ERMBridge, CAHCoordinator, TecuaniCoordinator, UnixRelay | Direct calls + UnixRelay callbacks |
| **Room0** | TokenEngine, UnixRelay | LawGic (via relay_to_room_zero), AuthFlow (fuel_issuer), ScrambleBoot (NOT CONNECTED) | Direct calls + UnixRelay callbacks |
| **UnixRelay** | None (POSIX sockets) | LawGic, AuthFlow, GreenLightTrigger, ERMBridge, CAHCoordinator, TecuaniCoordinator, JudgeBridge | Callback + send_to/broadcast |
| **AuthFlow** | UnixRelay | Bridge (PEUBridge), LawGic (via JudgeBridge), Room0 (fuel_issuer) | Direct calls + UnixRelay callbacks |
| **JudgeBridge** | UnixRelay, Python Judge socket | AuthFlow (judge_ruling callback) | Direct calls + Unix socket |
| **GreenLightTrigger** | UnixRelay, LawGic, Buzzkill, ERMBridge | LawGic (issue_green_light), Buzzkill | Direct calls + UnixRelay callbacks |
| **ERMBridge** | UnixRelay, GreenLightTrigger, Python ERM | LawGic (receive_warrant) | Direct calls + Unix socket |
| **Buzzkill** | ERM, TokenEngine, FuelFlow, GateStats | LawGic (execute_buzzkill), GreenLightTrigger | Direct calls |
| **FCFlowCore** | None (owns EnergyBank, Stabilizer, EightCV) | LawGic (owned) | Direct calls |
| **ERM** | TokenEngine, FuelFlow, GateStats | LawGic (owned), ERMBridge (via bridge) | Direct calls |
| **Buzzkill** | ERM, TokenEngine, FuelFlow, GateStats | LawGic, GreenLightTrigger | Direct calls |
| **PEUBridge** | nlohmann_json, filesystem | FlowStation (external) | File-based (shared dir) |
| **Python Judge** | Unix socket, libsodium | JudgeBridge (request_ruling) | Unix socket (JSON) |
| **Python ERM** | Unix socket, libsodium | ERMBridge | Unix socket (JSON) |
| **CAHCoordinator** | LawGic, UnixRelay, GreenLightTrigger, ERMBridge, Buzzkill, ERM | LawGic (coordination) | Direct calls |
| **TecuaniCoordinator** | LawGic, UnixRelay, GreenLightTrigger, ERMBridge, Buzzkill, ERM | LawGic (coordination) | Direct calls |

---

## 3. INTERFACE SPECIFICATIONS

### 3.1 UnixRelay Message Types

**File:** `src/peu/src/relay/unix_relay.hpp` lines 30-42

```cpp
enum class RelayMsgType : uint8_t {
    WARRANT      = 1,
    GREEN_LIGHT  = 2,
    ALARM        = 3,     // Broadcast to all rooms
    LAST_STAND   = 4,
    TOKEN_PASS   = 7,
    AUTH_REQUEST = 8,
    CERTIFY_REQ  = 9,
    WAR_MODE     = 5,
    WAR_STOP     = 6,
    TOTP_PASS    = 10,    // Room 0 → Room 1 TOTP pass + patrol token
    CUSTOM       = 255
};
```

**Missing for Secretary Architecture:**
- `SECRETARY_REGISTER` — Room registration with Secretary
- `SECRETARY_HEARTBEAT` — Room health → Secretary → SOC
- `SECRETARY_ALARM` — Room alarm → Secretary (centralized recording)
- `SECRETARY_DISTRIBUTE` — Secretary → Room (GL/Warrant/ALARM)
- `DELIVERY_ACK` — Room → Secretary (delivery confirmation)

---

### 3.2 LawGic ↔ UnixRelay Callback

**File:** `sovereign_daemon.cpp` lines 147-185

```cpp
mesh::UnixRelay relay(
    2,  // Room 2 = Judge
    "/var/run/sovereign",
    [&auth_flow_ptr, &judge_bridge_ptr, &cah_ptr, &room0_ptr](const mesh::RelayMsg& msg) {
        // WARRANT broadcast
        if (p.rfind("WARRANT:", 0) == 0) { ... }
        // GREEN_LIGHT broadcast
        else if (p.rfind("GREEN_LIGHT:", 0) == 0) { ... }
        
        // Route AUTH_REQUEST and TOKEN_PASS to AuthFlow (Room 2 = Judge)
        if (auth_flow_ptr &&
            (msg.type == mesh::RelayMsgType::AUTH_REQUEST ||
             msg.type == mesh::RelayMsgType::TOKEN_PASS)) {
            auth_flow_ptr->handle_auth_request(msg);
        }
        // Route TOTP_PASS from Room 0 to AuthFlow (Room 1)
        if (auth_flow_ptr && msg.type == mesh::RelayMsgType::TOTP_PASS) {
            auth_flow_ptr->handle_auth_request(msg);
        }
        // Route ALARM messages to CAH (Room 3 incident detection)
        if (cah_ptr && msg.type == mesh::RelayMsgType::ALARM) {
            cah_ptr->handle_relay_message(msg);
        }
    }
);
```

**Missing Routes:**
- No route for Secretary messages
- No route for DELIVERY_ACK
- No route for SECRETARY_REGISTER/HEARTBEAT

---

### 3.3 AuthFlow ↔ JudgeBridge Interface

**File:** `src/peu/src/auth/auth_flow.hpp` lines 156-158

```cpp
using JudgeRulingCallback = std::function<AuthJudgeRuling(
    const std::string&, const std::string&, 
    const AuthUndisputedToken&, const AuthFlexToken&)>;
    
void set_judge_ruling(std::function<AuthJudgeRuling(
    const std::string&, const std::string&, 
    const AuthUndisputedToken&, const AuthFlexToken&)> cb) {
    judge_ruling_ = cb;
}
```

**Current Wiring** (`sovereign_daemon.cpp` lines 259-266):
```cpp
auth_flow.set_judge_ruling([&judge_bridge](
    const std::string& session_id,
    const std::string& user_id,
    const mesh::AuthUndisputedToken& undisputed,
    const mesh::AuthFlexToken& flex
) -> mesh::AuthJudgeRuling {
    return judge_bridge.request_ruling(session_id, user_id, undisputed, flex);
});
```

**Current Flow:** AuthFlow → JudgeBridge → Python Judge  
**Correct Flow:** AuthFlow → LawGic (direct) → SecretaryAdapter → Python Secretary

---

### 3.4 JudgeBridge ↔ Python Judge Protocol

**Request (C++ → Python):**
```json
{
  "type": "RULING_REQUEST",
  "session_id": "...",
  "user_id": "...",
  "undisputed": { "token": "...", "signature": "...", "issued_at": ..., "expires_at": ... },
  "flex": { "token": "...", "signature": "...", "issued_at": ..., "expires_at": ... },
  "request_hmac": "HMAC-SHA256(judge_hmac_key, canonical_request)"
}
```

**Response (Python → C++):**
```json
{
  "ruling_id": "RUL_...",
  "session_id": "...",
  "user_id": "...",
  "coin_verified": true/false,
  "flex_verified": true/false,
  "factors_complete": true/false,
  "signature": "HMAC-SHA256(judge_hmac_key, ruling_content)",
  "issued_at": 1234567890000,
  "expires_at": 1234567890000 + 3600000,
  "response_hmac": "HMAC-SHA256(judge_hmac_key, response_without_hmac)"
}
```

**Python Judge Endpoint:** `/tmp/sovereign/judge_python.sock`

---

### 3.5 Python ERM Protocol

**Socket:** `/tmp/sovereign/erm_python.sock`

**Request (ERMBridge → Python):**
```json
{
  "type": "SCORE_EVIDENCE",
  "bundle_id": "...",
  "session_id": "...",
  "target_id": "...",
  "evidence_hash": "...",
  "items": ["FAILED_AUTH_ATTEMPT", "SUSPICIOUS_IP:1.2.3.4", ...]
}
```

**Response (Python → ERMBridge):**
```json
{
  "bundle_id": "...",
  "score": 0.85,
  "passed": true,
  "threshold": 0.75,
  "item_count": 4,
  "timestamp": 1234567890000
}
```

**Correct Flow:** Evidence → LawGic → LawGic scores → LawGic issues warrant  
**Current:** Evidence → ERMBridge → Python ERM → (nowhere)

---

### 3.6 PEUBridge ↔ Daemon File Protocol

**Shared Directory:** `/tmp/flowstation_peu_shared/` (or repo_root/shared/)

**Bridge → Daemon (Request):**
```
auth_req_<session_id>.json
{
  "type": "authentication_request",
  "session_id": "auth_<timestamp>_<random>",
  "user_id": "...",
  "email": "...",
  "location_hint": "...",
  "requested_by": "flowstation",
  "timestamp": 1234567890
}
```

**Daemon → Bridge (Response):**
```
auth_resp_<session_id>.json
{
  "session_id": "auth_...",
  "state": "PENDING|GRANTED|DENIED|TIMEOUT|CANCELLED",
  "timestamp": 1234567890,
  "totp_code": "123456",
  "patrol_token": "patrol_abc123",
  "expires_at_ms": 1234567890000,
  "response_signature": "HMAC-SHA256(shared_key, canonical_response)",
  "error_message": "..."
}
```

**Cancellation:**
```
auth_cancel_<session_id>.json
{
  "type": "authentication_cancel",
  "session_id": "...",
  "cancellation_token": "cancel_<random>",
  "requested_by": "flowstation",
  "timestamp": 1234567890
}
```

---

## 4. CRYPTOGRAPHIC KEY DERIVATION MAP

### 4.1 Master Secret → Derived Keys

**File:** `sovereign_daemon.cpp` lines 92-119

| Key | Derivation Context | Domain Separation | Epoch | Used By |
|-----|-------------------|-------------------|-------|---------|
| **KEK** | `derive_kek(master_secret, "sovereign-relay-kek", 0)` | `sovereign-relay-kek` | 0 | UnixRelay (IPC auth) |
| **Judge HMAC** | `derive_kek(master_secret, "sovereign-judge-hmac", 0)` | `sovereign-judge-hmac` | 0 | JudgeBridge ↔ Python Judge |
| **TOTP Secret** | `derive_kek(master_secret, "sovereign-totp-secret", 0)` | `sovereign-totp-secret` | 0 | Room 0 TOTP generation |

**Function:** `mesh::derive_kek()` — HKDF-SHA256

---

### 4.2 Key Usage Matrix

| Key | Length | Algorithm | Used By | Rotation |
|-----|--------|-----------|---------|----------|
| **Master Secret** | 32+ bytes | Source | All derivations | Never (env var) |
| **KEK** | 32 bytes | HKDF-SHA256 | UnixRelay (HMAC-SHA256 IPC) | Epoch 0 (restart) |
| **Judge HMAC** | 32 bytes | HKDF-SHA256 | JudgeBridge ↔ Python Judge | Epoch 0 (restart) |
| **TOTP Secret** | 32 bytes | HKDF-SHA256 | Room 0 TOTP generation | Epoch 0 (restart) |
| **TokenEngine Secret** | 32+ bytes | Direct | TokenEngine (HMAC-SHA256 FlexToken) | Never (master) |
| **Room0 TOTP Signing Key** | 32 bytes | Derived from context | Room0 TOTP signature | Static (context-derived) |
| **Judge HMAC (Python)** | 32 bytes | From env var | Python Judge signing | Manual |

---

## 5. DATA FLOW MAPS

### 5.1 3FA Authentication Flow (Current - Broken)

```
┌─────────┐     ┌─────────┐     ┌─────────┐     ┌─────────┐
│ Bridge  │────►│ Daemon  │────►│ AuthFlow│────►│JudgeBrdg│
│ (File)  │     │ (Poll)  │     │         │     │(Python) │
└─────────┘     └─────────┘     └─────────┘     └────┬────┘
                                                      │
                                                      ▼
                                               ┌──────────┐
                                               │ Python   │
                                               │  Judge   │
                                               │(Judgment)│
                                               └────┬─────┘
                                                    │
                                                    ▼
                                               ┌──────────┐
                                               │ JudgeBrdg│
                                               │(Verify)  │
                                               └────┬─────┘
                                                    │
                                                    ▼
                                               ┌──────────┐
                                               │ AuthFlow │
                                               │(Callback)│
                                               └────┬─────┘
                                                    │
                                                    ▼
                                               ┌──────────┐
                                               │  Room 0  │
                                               │(Fuel/TOTP)│
                                               └────┬─────┘
                                                    │
                                                    ▼
                                               ┌──────────┐
                                               │  Bridge  │
                                               │ (File)   │
                                               └──────────┘
```

### 5.2 Correct 3FA Flow (Intended)

```
┌─────────┐     ┌─────────┐     ┌─────────┐     ┌─────────┐
│ Bridge  │────►│ Daemon  │────►│ AuthFlow│────►│  LawGic │
│ (File)  │     │ (Poll)  │     │         │     │ (Judge) │
└─────────┘     └─────────┘     └─────────┘     └────┬────┘
                                                      │
                    ┌─────────────────────────────────┘
                    ▼
            ┌───────────────┐
            │ SecretaryAdptr│  (C++)
            └───────┬───────┘
                    │
                    ▼
            ┌──────────────┐
            │ Python Secretary│  (Records, Distributes, ACKs)
            └───────┬────────┘
                    │
         ┌──────────┼──────────┐
         ▼          ▼          ▼
      ┌──────┐ ┌──────┐ ┌──────┐
      │Room 0│ │Room 1│ │Room 3│
      │(SOC) │ │(Gate)│ │(Arm) │
      └──────┘ └──────┘ └──────┘
```

---

## 6. MISSING INTERFACES (Secretary Architecture)

### 6.1 Required UnixRelay Extensions

```cpp
enum class RelayMsgType : uint8_t {
    // ... existing ...
    SECRETARY_REGISTER    = 11,  // Room → Secretary: register presence
    SECRETARY_HEARTBEAT   = 12,  // Room → Secretary: health/status
    SECRETARY_ALARM       = 13,  // Room → Secretary: alarm/event
    SECRETARY_DISTRIBUTE  = 14,  // Secretary → Room: GL/Warrant/ALARM
    DELIVERY_ACK          = 15,  // Room → Secretary: delivery confirmed
    SECRETARY_SYNC        = 16,  // Secretary ↔ Room: state sync
};
```

### 6.2 SecretaryAdapter Interface (C++)

```cpp
class SecretaryAdapter {
public:
    SecretaryAdapter(UnixRelay& relay, const std::string& secretary_sock);
    
    // LawGic → Secretary
    void notify_green_light(const GreenLight& gl, const Warrant& warrant);
    void notify_warrant(const Warrant& warrant);
    void notify_alarm(const AlarmEvent& alarm);
    
    // Room → Secretary
    void register_room(uint8_t room_id, const RoomCapabilities& caps);
    void receive_heartbeat(uint8_t room_id, const HeartbeatData& hb);
    void receive_alarm(uint8_t room_id, const AlarmEvent& alarm);
    void receive_delivery_ack(uint8_t room_id, const DeliveryAck& ack);
    
    // Secretary → Room (broadcast/point-to-point)
    void distribute_green_light(const GreenLight& gl, const std::vector<uint8_t>& target_rooms);
    void distribute_warrant(const Warrant& warrant, const std::vector<uint8_t>& target_rooms);
    void distribute_alarm(const AlarmEvent& alarm, const std::vector<uint8_t>& target_rooms);
    
    // Status
    bool is_secretary_alive();
    std::vector<uint8_t> get_registered_rooms();
};
```

### 6.3 Python Secretary Message Protocol

**Socket:** `/tmp/sovereign/secretary.sock`

**LawGic → Secretary:**
```json
{
  "type": "GREEN_LIGHT_NOTIFICATION",
  "green_light": { "gl_id": "...", "warrant_id": "...", "action": "...", ... },
  "warrant": { "warrant_id": "...", "target_id": "...", "crime": "...", ... },
  "issued_at": 1234567890000,
  "hmac": "HMAC-SHA256(secretary_key, canonical)"
}
```

**Room → Secretary (Registration):**
```json
{
  "type": "ROOM_REGISTER",
  "room_id": 3,
  "capabilities": ["EVIDENCE_COLLECTION", "WARRANT_EXECUTION"],
  "socket_path": "/var/run/sovereign/room3.sock"
}
```

**Secretary → Room (Distribution):**
```json
{
  "type": "GREEN_LIGHT_DISTRIBUTE",
  "green_light": { ... },
  "warrant": { ... },
  "target_rooms": [1, 3, 5],
  "sequence": 12345,
  "hmac": "HMAC-SHA256(secretary_key, canonical)"
}
```

**Room → Secretary (ACK):**
```json
{
  "type": "DELIVERY_ACK",
  "sequence": 12345,
  "room_id": 3,
  "status": "DELIVERED",
  "timestamp": 1234567890000
}
```

---

## 6. CROSS-REPOSITORY INTERFACES

### 6.1 AI-FlowStation ↔ FC_FLOW-

| Interface | AI-FlowStation | FC_FLOW- | Status |
|-----------|----------------|----------|--------|
| **FlexToken struct** | `mesh::FlexToken` (94 bytes) | `fc_flow::coin::FlexToken` (48 bytes) | **INCOMPATIBLE** |
| **UndisputedCoin** | `mesh::UndisputedCoinState` | `fc_flow::coin::UndisputedCoin` | **INCOMPATIBLE** |
| **TokenEngine** | `mesh::TokenEngine` (HMAC-SHA256) | `fc_flow::coin::mint_flex/verify_flex` (SHA-256) | **INCOMPATIBLE** |
| **FCFlowCore** | Owned by LawGic | Standalone in FC_FLOW- | **SEPARATE** |

### 6.2 AI-FlowStation ↔ Sovereign_PEU (Python)

| Interface | AI-FlowStation (C++) | Sovereign_PEU (Python) | Status |
|-----------|---------------------|------------------------|--------|
| JudgeBridge → Judge | `judge_bridge.cpp` → `/tmp/sovereign/judge_python.sock` | `judge_server.py` | **BROKEN** (HMAC mismatch) |
| ERMBridge → ERM | `erm_bridge.cpp` → `/tmp/sovereign/erm_python.sock` | `erm_server.py` | **BROKEN** (wrong target) |
| Secretary (missing) | SecretaryAdapter (C++) | `judge_server.py` (as Secretary) | **MISSING** |

---

## 7. BUILD-TIME DEPENDENCIES

### 7.1 CMake Targets (AI-FlowStation)

| Target | Type | Dependencies | Provides |
|--------|------|--------------|----------|
| `burners` | Static lib | OpenSSL, Threads, RAMWiper | TokenEngine, PredatorGate, FuelFlow, etc. |
| `peu_bridge` | Static lib | nlohmann_json, Threads, burners, OpenSSL | PEUBridge |
| `sovereign_daemon` | Executable | burners, LawGic, AuthFlow, JudgeBridge, Room0, Relay, etc. | Main daemon |
| `test_peu_bridge_auth` | Executable | peu_bridge, GTest | Bridge auth tests |
| `test_room2` | Executable | burners, GTest | LawGic tests |
| `test_integration_authority` | Executable | burners, LawGic, JudgeBridge, Relay, etc. | Integration tests |
| `test_recovery_lifecycle` | Executable | burners, w4_w3 | Recovery tests |

---

## 8. CONFIDENCE ASSESSMENT

| Mapping | Confidence | Evidence |
|---------|------------|----------|
| UnixRelay message types | CONFIRMED | `unix_relay.hpp` lines 30-42 |
| LawGic ↔ Relay callback | CONFIRMED | `sovereign_daemon.cpp` 147-185 |
| AuthFlow → JudgeBridge callback | CONFIRMED | `auth_flow.hpp` 156-158 + `sovereign_daemon.cpp` 259-266 |
| JudgeBridge ↔ Python Judge protocol | CONFIRMED | `judge_bridge.cpp` + `judge_server.py` |
| ERMBridge → Python ERM | CONFIRMED | `erm_bridge.cpp` + `erm_server.py` |
| Key derivation (KEK, Judge HMAC, TOTP) | CONFIRMED | `sovereign_daemon.cpp` 92-119 |
| PEUBridge file protocol | CONFIRMED | `peu_bridge.cpp` 260-406 |
| Missing Secretary message types | CONFIRMED | `unix_relay.hpp` enum only has 10 types |
| Missing SecretaryAdapter | CONFIRMED | Not implemented |
| FC_FLOW FLEX incompatibility | CONFIRMED | Different structs, crypto, protocols |

---

**Report Generated:** 2026-12-13  
**Mission:** PEU-FLEX-ARCH-ARCHAEOLOGY-001  
**Authority:** Founder — Sole Final Decision-Maker