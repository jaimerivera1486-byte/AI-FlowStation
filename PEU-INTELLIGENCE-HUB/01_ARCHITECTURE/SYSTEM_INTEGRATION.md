# SYSTEM_INTEGRATION.md

## System Integration — Cross-Component Flows

**Mission**: AF-INTEL-HUB-001  
**Repository**: AI-FlowStation  
**Branch**: rebuild/peu-evidence-baseline (e660777)  
**Date**: 2026-12-08  

---

## Integration Overview

```
┌─────────────────────────────────────────────────────────────────────────────┐
│                         SOVEREIGN PEU INTEGRATION                           │
├─────────────────────────────────────────────────────────────────────────────┤
│                                                                             │
│  ┌──────────┐  ┌──────────┐  ┌──────────┐  ┌──────────┐  ┌──────────┐    │
│  │ Room 0   │  │ Room 1   │  │ Room 2   │  │ Room 3   │  │ Room 4   │    │
│  │ (Apex)   │  │ (3FA)    │  │ (LawGic) │  │ (Retrib) │  │ (AiZone) │    │
│  └────┬─────┘  └────┬─────┘  └────┬─────┘  └────┬─────┘  └────┬─────┘    │
│       │             │             │             │             │           │
│       └─────────────┴─────────────┼─────────────┼─────────────┘           │
│                                   ▼                                 │
│                        ┌───────────────────┐                         │
│                        │   UNIX RELAY      │                         │
│                        │ (Secure Sockets)  │                         │
│                        └─────────┬─────────┘                         │
│                                 │                                     │
│        ┌────────────────────────┼────────────────────────┐          │
│        ▼                        ▼                        ▼          │
│ ┌──────────────┐        ┌───────────────┐        ┌──────────────┐  │
│ │ ERM Bridge   │        │ GreenLight     │        │ Judge Bridge │  │
│ │ (Evidence)   │        │ Trigger        │        │ (Auth Flow)  │  │
│ └──────────────┘        └───────────────┘        └──────────────┘  │
└─────────────────────────────────────────────────────────────────────┘
                              │
                              │ shared/ directory interface
                              ▼
┌─────────────────────────────────────────────────────────────────┐
│                     AI-FLOWSTATION                              │
│  Pipeline Orchestration │ Dashboard (MexiFlow) │ Governance    │
└─────────────────────────────────────────────────────────────────┘
```

---

## Data Flow Matrix

| Flow | Source | Destination | Interface | Frequency |
|------|--------|-------------|-----------|-----------|
| **Verification Request** | FlowStation | PEU | `shared/verification_req_*.json` | On-demand |
| **Recovery Request** | FlowStation | PEU | `shared/recovery_req_*.json` | On-demand |
| **Status Query** | FlowStation | PEU | `shared/.session` | Polling |
| **Audit Log** | PEU | FlowStation | `shared/audit.log` | Continuous |
| **PIN Management** | Operator | PEU | `shared/.pin` | On-demand |
| **Pipeline State** | FlowStation | FlowStation | `shared/pipeline_state.json` | Continuous |
| **Session State** | PEU | Bridge | `shared/.session` | On change |
| **Bridge Requests** | Bridge | PEU | `*_req_*.json` | On-demand |

---

## Component Integration Matrix

| Component | Integrates With | Interface | Status |
|-----------|-----------------|-----------|--------|
| **LawGic (Room 2)** | ERM Bridge, GL Trigger, Judge Bridge, Unix Relay | Direct calls + Relay | ✅ INTEGRATED |
| **ERM** | LawGic, Room 3, ERM Bridge | Direct calls | ✅ INTEGRATED |
| **Buzzkill** | LawGic, GL Trigger, Unix Relay | GL Trigger + Relay | ✅ INTEGRATED |
| **ERM Bridge** | LawGic, ERM, Unix Relay | Relay messages | ✅ INTEGRATED |
| **GL Trigger** | LawGic, Buzzkill, Unix Relay | Relay messages | ✅ INTEGRATED |
| **Judge Bridge** | LawGic, Unix Relay, Room 1 | Direct + Relay | ✅ INTEGRATED |
| **Unix Relay** | All Rooms, FlowStation | Abstract ns sockets | ✅ INTEGRATED |
| **Auth Flow** | Room 1, LawGic, Judge Bridge | Direct calls | ✅ INTEGRATED |
| **Tecuani** | CAH, PEU Bridge | Direct calls | ⚠️ PARTIAL (stubs) |
| **CAH** | LawGic, ERM, Tecuani | Direct calls | ✅ INTEGRATED |

---

## Request/Response Patterns

### 1. Verification Request Flow

```
FlowStation                          PEU
┌─────────────┐                     ┌──────────────┐
│             │                     │              │
│request_verify("room2", "L4")     │              │
│         │                           │              │
│         ▼                           │              │
│  [writes] verification_req_        │              │
│  1234567890.json ─────────────────▶│              │
│                                   │              │
│                              [PEU polls/consumes] │
│                                   │              │
│                              [validates 3FA]       │
│                                   │              │
│                              [issues warrant/GL]   │
│                                   │              │
│                              [writes audit.log]    │
│                                   │              │
│                              [relays response]     │
```

### 2. Recovery Request Flow

```
FlowStation                          PEU
┌─────────────┐                     ┌──────────────────┐
│             │                     │                  │
│request_recovery("room3", "CAH incident")            │
│         │                           │                  │
│         ▼                           │                  │
│  [writes] recovery_req_           │                  │
│  1234567890.json ────────────────▶│                  │
│                                   │                  │
│                            [PEU consumes]           │
│                                   │                  │
│                            [Recovery Lifecycle]     │
│                            RECOVERY_REQUESTED       │
│                                   │                  │
│                            [Authorization Check]    │
│                                   │                  │
│                            RECOVERY_AUTHORIZED      │
│                                   │                  │
│                            RECOVERY_IN_PROGRESS     │
│                                   │                  │
│                            POST_RECOVERY_VALIDATION │
│                                   │                  │
│                            RECOVERED/FAILED         │
```

### 3. Evidence Flow (Room 3 → ERM → LawGic)

```
Room 3 (Retribution)              ERM Bridge              LawGic
┌─────────────────┐               ┌─────────────┐        ┌──────────┐
│ Collects        │               │             │        │          │
│ Evidence        │               │             │        │          │
│         │       │               │             │        │          │
│         ▼       │               │             │        │          │
│ [Submits to]    │               │             │        │          │
│ ERM Bridge ─────▶               │             │        │          │
│                     │  [Scores Evidence]        │        │          │
│                     │         │        │        │          │
│                     │         ▼        │        │          │
│                     │  SCORE ≥ THRESHOLD?      │          │
│                     │         │               │          │
│                     │    YES  │  NO         │          │
│                     │         ▼    ▼         │          │
│                     │ [Issues Warrant] [Store] │       │
│                     │         │    │          │          │
│                     │         ▼    ▼         │          │
│                     │         └──────────────┘          │
```

---

## Data Structures

### Verification Request
```json
{
  "type": "verification_request",
  "component": "room2",
  "level": "L4",
  "requested_by": "flowstation",
  "timestamp": 1702000000000
}
```

### Recovery Request
```json
{
  "type": "recovery_request",
  "target": "room3",
  "reason": "CAH incident",
  "requested_by": "flowstation",
  "timestamp": 1702000000000
}
```

### Session File (`.session`)
```json
{
  "active": true,
  "expires_at": 1702086400,
  "session_id": "sess_abc123",
  "permissions": ["verify", "recovery", "audit"]
}
```

### Audit Log Entry
```
1702000000000|WARRANT_ISSUED|{"warrant_id":"W2-target_1-1000","target":"target_1","crime":"hostile_activity","hash":"abc123"}
1702000000001|GREEN_LIGHT|{"warrant":"W2-target_1-1000","action":"neutralize"}
1702000000002|BUZZKILL_EXEC|{"target":"target_1","mode":"ZAP","result":"OK"}
```

### Pipeline State
```json
{
  "version": "1.0",
  "rooms": {
    "room0": {"status": "ACTIVE", "fuel": 1000},
    "room1": {"status": "ACTIVE", "fuel": 1000},
    "room2": {"status": "ACTIVE", "fuel": 1000},
    "room3": {"status": "ACTIVE", "fuel": 1000},
    "room4": {"status": "ACTIVE", "fuel": 1000},
    "room5": {"status": "ACTIVE", "fuel": 1000}
  },
  "last_updated": 1702000000000
}
```

---

## Shared Directory Structure

```
shared/
├── .pin                          # Operator PIN (Operator controlled)
├── .session                      # PEU session state (PEU managed)
├── audit.log                     # PEU audit log (append-only)
├── pipeline_state.json           # FlowStation pipeline state
├── verification_req_1234567890.json
├── verification_req_1234567891.json
├── recovery_req_1234567890.json
└── ...
```

---

## Build Integration

### CMake Targets
```cmake
# PEU Foundation Library
add_library(burners STATIC
    burners/token.cpp
    burners/fuel_flow.cpp
    burners/gate_stats.cpp
    burners/predator_gate.cpp
    burners/buzzkill.cpp
    burners/erm.cpp
    burners/scramble_boot.cpp
    burners/undisputed_coin.cpp
    rooms/room2_lawgic/room_core.cpp
    core/eight_cv.cpp
    core/energy_bank.cpp
    core/stabilizer.cpp
    core/fc_flow_core.cpp
    core/predator.cpp
    integration/green_light_trigger.cpp
    integration/erm_bridge.cpp
    relay/unix_relay.cpp
    relay/war_mode.cpp
    auth/judge_bridge.cpp
    auth/auth_flow.cpp
    crypto/crossbolt.cpp
    cah/cah_coordinator.cpp
    tecuani/tecuani_coordinator.cpp
    w4_w3/evidence_continuity.cpp
    w4_w3/recovery_lifecycle.cpp
    w4_w3/verification_engine.cpp
    w4_w3/synthetic_failure_framework.cpp
    w4_w3/independent_assurance.cpp
    w4_w3/tecuani_independence.cpp
)

# Bridge Library
add_library(peu_bridge STATIC
    peu_bridge.cpp
)

# Test Executables (8 total)
add_executable(test_room2 test_room2.cpp)
add_executable(test_aead test_aead.cpp)
add_executable(test_integration_authority test_integration_authority.cpp)
add_executable(test_cah_integration test_cah_integration.cpp)
add_executable(test_nonce_store test_nonce_store.cpp)
add_executable(test_transfer_token test_transfer_token.cpp)
add_executable(test_decoy_token test_decoy_token.cpp)
add_executable(test_stress_bench stress_bench.cpp)
```

### Include Directories
```cmake
target_include_directories(burners PUBLIC
    ${CMAKE_SOURCE_DIR}/src/peu/src
    ${CMAKE_SOURCE_DIR}/src/peu/src/core
    ${CMAKE_SOURCE_DIR}/src/peu/src/burners
    ${CMAKE_SOURCE_DIR}/src/peu/src/rooms/room2_lawgic
    ${CMAKE_SOURCE_DIR}/src/peu/src/integration
    ${CMAKE_SOURCE_DIR}/src/peu/src/relay
    ${CMAKE_SOURCE_DIR}/src/peu/src/auth
    ${CMAKE_SOURCE_DIR}/src/peu/src/cah
    ${CMAKE_SOURCE_DIR}/src/peu/src/tecuani
    ${CMAKE_SOURCE_DIR}/src/peu/src/w4_w3
)
```

---

## Runtime Integration Points

### 1. Daemon Startup Sequence
```
1. TokenEngine init (master secret from env)
2. FuelFlow init
3. GateStats init
4. PredatorGate init
5. Buzzkill init
6. ERM init
7. ScrambleBoot init
8. UndisputedCoin init
9. Room 0 (Apex) init
10. Unix Relay init
11. Room 1 (3FA) init
11. Room 2 (LawGic) init
12. Room 3 (Retribution) init
12. Room 4 (AiZone) init
13. Room 5 (SIT) init
14. GreenLightTrigger init
14. ERM Bridge init
15. Judge Bridge init
16. Auth Flow init
17. CAH Coordinator init
18. Tecuani Coordinator init
19. Tecuani Independence init
20. CrossBolt init
21. Sovereign Shield init
```

### 2. Signal Handling
- SIGTERM/SIGINT → Graceful shutdown
- SIGUSR1 → Dump state
- SIGUSR2 → Rotate logs

---

## Integration Test Coverage

| Integration Point | Test | Status |
|-------------------|------|--------|
| LawGic ↔ ERM Bridge | `test_integration_authority` | ✅ PASS |
| LawGic ↔ GreenLight Trigger | `test_integration_authority` | ✅ PASS |
| LawGic ↔ Judge Bridge | `test_integration_authority` | ✅ PASS |
| LawGic ↔ Buzzkill | `test_integration_authority` | ✅ PASS |
| LawGic ↔ Unix Relay | `test_room2` | ✅ PASS |
| CAH ↔ LawGic | `test_cah_integration` | ✅ PASS |
| CAH ↔ ERM | `test_cah_integration` | ✅ PASS |
| CAH ↔ Tecuani | `test_cah_integration` | ✅ PASS |
| ERM Bridge ↔ ERM | `test_integration_authority` | ✅ PASS |
| GL Trigger ↔ Buzzkill | `test_integration_authority` | ✅ PASS |
| Judge Bridge ↔ LawGic | `test_integration_authority` | ✅ PASS |

---

## Missing Integrations

| Integration | Status | Blocking |
|-------------|--------|----------|
| Room 0 daemon wiring | ❌ MISSING | Room 0 not in daemon |
| Room 1 daemon wiring | ❌ MISSING | Room 1 not in daemon |
| Room 3 daemon wiring | ❌ MISSING | Room 3 not in daemon |
| Room 4 daemon wiring | ❌ MISSING | Room 4 not in daemon |
| Room 5 daemon wiring | ❌ MISSING | Room 5 not in daemon |
| Reflex module | ⚠️ IN PROGRESS | Not integrated |
| Tecuani local ops | ⚠️ STUBBED | No real implementation |
| W3 module daemon integration | ❌ MISSING | 0/6 modules wired |

---

**Last Updated**: 2026-12-08  
**HEAD**: e660777  
**Branch**: rebuild/peu-evidence-baseline