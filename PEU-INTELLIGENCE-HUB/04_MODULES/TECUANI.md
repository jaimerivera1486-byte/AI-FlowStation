# TECUANI.md

## Tecuani — Independence Coordinator

**Mission**: AF-INTELLIGENCE-HUB-001  
**Repository**: AI-FlowStation  
**Branch**: rebuild/peu-evidence-baseline (e660777)  
**Date**: 2026-12-08  

---

## Overview

**Tecuani** is the independence coordinator that ensures PEU local operation survives FlowStation disconnection. It maintains local evidence storage, component registry, recovery coordination, and decision-making capabilities when FlowStation is unavailable.

**Location**: 
- Coordinator: `src/peu/src/tecuani/tecuani_coordinator.hpp/cpp`
- Independence Engine: `src/peu/src/w4_w3/tecuani_independence.hpp/cpp`

**Status**: ✅ COMPILES, ✅ INTEGRATED, ❌ NO UNIT TESTS, ❌ NO INTEGRATION TESTS, ⚠️ LOCAL OPS STUBBED

---

## Overview

**Tecuani** ensures PEU's sovereign independence by preserving defined local operation when FlowStation is unavailable. It maintains:

- Local evidence storage
- Local component registry  
- Local recovery coordination
- Local verification
- Local authority validation
- Local decision making

---

## Architecture

```
┌─────────────────────────────────────────────────────────────────┐
│                      TECUANI COORDINATOR                        │
├─────────────────────────────────────────────────────────────────┤
│  ┌─────────────────┐  ┌─────────────────┐  ┌─────────────────┐  │
│  │ Local Evidence  │  │ Local Registry  │  │ Local Recovery  │  │
│  │ Storage         │  │                 │  │ Coordination    │  │
│  └─────────────────┘  └─────────────────┘  └─────────────────┘  │
│  ┌─────────────────┐  ┌─────────────────┐  ┌─────────────────┐  │
│  │ Local Verify    │  │ Local Auth      │  │ Local Decisions │  │
│  │                 │  │ Validation      │  │                 │  │
│  └─────────────────┘  └─────────────────┘  └─────────────────┘  │
│                              │                                    │
│                              ▼                                    │
│  ┌─────────────────────────────────────────────────────────┐    │
│  │              FLOWSTATION SYNC                           │    │
│  │  • Push local changes (evidence, registry, recovery)   │    │
│  │  • Pull remote changes                                 │    │
│  │  • Heartbeat monitoring (5s interval)                  │    │
│  │  • Auto-reconnect with sync                            │    │
│  └─────────────────────────────────────────────────────────┘    │
└─────────────────────────────────────────────────────────────────┘
```

---

## Tecuani Coordinator

**Location**: `src/peu/src/tecuani/tecuani_coordinator.hpp/cpp`

### Responsibilities
- Coordinates Tecuani subsystems
- Manages FlowStation connection state
- Coordinates local operations during disconnect
- Handles sync on reconnect

### FlowStation Connection State Machine
```
CONNECTED ◀──────────────────────────▶ DISCONNECTED
      │                                        │
      │ heartbeat (5s)                         │ reconnect
      ▼                                        │
      │         DEGRADED (15s no heartbeat)    │
      │               │                        │
      │               │ 30s no heartbeat       │
      ▼               ▼                        │
   DISCONNECTED ◀────────────────────────────┘
```

---

## Tecuani Independence Engine (W3 Target F)

**Location**: `src/peu/src/w4_w3/tecuani_independence.hpp/cpp`

### Local Capabilities

| Capability | Status | Implementation |
|------------|--------|----------------|
| **Local Evidence Storage** | ⚠️ STUBBED | `local_evidence_` map + `store_evidence_locally()` |
| **Local Registry** | ⚠️ STUBBED | `local_registry_` map + `register_component_locally()` |
| **Local Recovery Coordination** | ⚠️ STUBBED | `local_recoveries_` map + `initiate_local_recovery()` |
| **Local Verification** | ⚠️ STUBBED | `run_local_verification()` returns `true` |
| **Local Authority Validation** | ⚠️ STUBBED | `validate_authority_locally()` returns `true` |
| **Local Decision Making** | ⚠️ STUBBED | `make_local_decision()` returns `"LOCAL_DECISION_MADE"` |

### FlowStation Connection Management

| Feature | Implementation |
|---------|----------------|
| Heartbeat Monitoring | 5s interval, 15s degraded, 30s disconnected |
| Auto-Reconnect | Sync on reconnect |
| Local Evidence | `local_evidence_` map (stub) |
| Local Registry | `local_registry_` map (stub) |
| Local Recovery | `local_recoveries_` map (stub) |
| Sync on Reconnect | Push local + pull remote (stub) |

### FlowStation Connection States

| State | Condition | Behavior |
|-------|-----------|----------|
| **CONNECTED** | Heartbeat < 15s ago | Normal operation |
| **DEGRADED** | 15s < heartbeat < 30s | Local ops active, sync paused |
| **DISCONNECTED** | Heartbeat > 30s | Full local ops, no sync |
| **RECONNECTING** | Connection restored | Sync local→remote, pull remote |

---

## FlowStation Independence (W3 Target F)

### Independence Requirements
1. **Local Evidence Storage** — Evidence persists during disconnect
2. **Local Registry** — Component registry available offline
3. **Local Recovery** — Recovery coordination works offline
4. **Local Verification** — Component verification works offline
5. **Local Authority Validation** — Authority checks work offline
6. **Local Decisions** — Autonomous decisions during disconnect

### Current Implementation Status

| Requirement | Status | Evidence |
|-------------|--------|----------|
| Local Evidence Storage | ⚠️ STUBBED | Map + stub methods |
| Local Registry | ⚠️ STUBBED | Map + stub methods |
| Local Recovery | ⚠️ STUBBED | Map + stub methods |
| Local Verification | ⚠️ STUBBED | Stub returns `true` |
| Local Authority Validation | ⚠️ STUBBED | Stub returns `true` |
| Local Decisions | ⚠️ STUBBED | Stub returns `"LOCAL_DECISION_MADE"` |
| Auto-Reconnect | ⚠️ STUBBED | Sync stubs |
| Sync on Reconnect | ⚠️ STUBBED | Push/pull stubs |

---

## Integration Points

| Component | Interface | Direction |
|-----------|-----------|-----------|
| **PEU Core** | Local evidence/registry access | PEU ↔ Tecuani |
| **FlowStation Bridge** | Heartbeat, sync | Bridge ↔ Tecuani |
| **Evidence Engine** | Local evidence storage | Tecuani → Evidence |
| **Recovery Engine** | Local recovery coord | Tecuani → Recovery |
| **Verification Engine** | Local verification | Tecuani → Verification |
| **Authority** | Local auth validation | Tecuani → Authority |

---

## Verification Status

| Criterion | Status | Evidence |
|-----------|--------|----------|
| PRESENT | ✅ | Files exist |
| COMPILES | ✅ | Build SUCCESS |
| UNIT-TESTED | ❌ | No dedicated tests |
| INTEGRATION-TESTED | ❌ | No integration tests |
| FAILURE-TESTED | ❌ | No disconnect tests |
| INDEPENDENTLY-VERIFIED | ❌ | No independent verification |

---

## Critical Gaps

| Gap | Severity | Impact |
|-----|----------|--------|
| All local capabilities stubbed | P0 | No real independence |
| No disconnect/reconnect tests | P1 | Independence unproven |
| No sync reconciliation test | P1 | Data consistency unproven |
| No crash during disconnect test | P1 | State recovery unproven |
| No concurrent disconnect test | P1 | Race conditions untested |

---

## Integration Points

| Component | Interface | Direction |
|-----------|-----------|-----------|
| **Evidence Engine** | Local evidence storage | Tecuani → Evidence |
| **Recovery Engine** | Local recovery coordination | Tecuani → Recovery |
| **Verification Engine** | Local verification | Tecuani → Verification |
| **Authority Engine** | Local authority validation | Tecuani → Authority |
| **FlowStation Bridge** | Heartbeat, sync | Bridge ↔ Tecuani |
| **PEU Core** | Local registry access | PEU ↔ Tecuani |

---

## Verification Status

| Criterion | Status | Evidence |
|-----------|--------|----------|
| PRESENT | ✅ | Files exist |
| COMPILES | ✅ | Build SUCCESS |
| UNIT-TESTED | ❌ | No dedicated tests |
| INTEGRATION-TESTED | ❌ | No integration tests |
| FAILURE-TESTED | ❌ | No disconnect tests |
| INDEPENDENTLY-VERIFIED | ❌ | No independent verification |

---

## Configuration

```cpp
struct TecuaniConfig {
    std::chrono::milliseconds heartbeat_interval{5000};
    std::chrono::milliseconds degraded_threshold{15000};
    std::chrono::milliseconds disconnected_threshold{30000};
    std::chrono::milliseconds capability_check_interval{10000};
    bool auto_recover = true;
    std::string flowstation_endpoint = "tcp://flowstation:8080";
    std::string local_storage_path = "/var/lib/sovereign/tecuani";
};
```

---

## Missing / Incomplete

| Gap | Severity | Impact |
|-----|----------|--------|
| Local ops stubbed | P0 | No real independence |
| No disconnect tests | P1 | Independence unproven |
| No sync reconciliation test | P1 | Data consistency unproven |
| No crash during disconnect test | P1 | State recovery unproven |
| No concurrent disconnect test | P1 | Race conditions untested |

---

## Configuration

```cpp
struct TecuaniConfig {
    std::chrono::milliseconds heartbeat_interval{5000};
    std::chrono::milliseconds degraded_threshold{15000};
    std::chrono::milliseconds disconnected_threshold{30000};
    std::chrono::milliseconds capability_check_interval{10000};
    bool auto_recover = true;
    std::string flowstation_endpoint = "tcp://flowstation:8080";
    std::string local_storage_path = "/var/lib/sovereign/tecuani";
};
```

---

## Verification Status

| Criterion | Status | Evidence |
|-----------|--------|----------|
| PRESENT | ✅ | Files exist |
| COMPILES | ✅ | Build SUCCESS |
| UNIT-TESTED | ❌ | No dedicated tests |
| INTEGRATION-TESTED | ❌ | No integration tests |
| FAILURE-TESTED | ❌ | No disconnect tests |
| INDEPENDENTLY-VERIFIED | ❌ | No independent verification |

---

## Missing / Incomplete

| Gap | Severity | Impact |
|-----|----------|--------|
| Local ops stubbed | P0 | No real independence |
| No disconnect tests | P1 | Independence unproven |
| No sync reconciliation test | P1 | Data consistency unproven |
| No crash during disconnect test | P1 | State recovery unproven |
| No concurrent disconnect test | P1 | Race conditions untested |

---

## Configuration

```cpp
struct TecuaniConfig {
    std::chrono::milliseconds heartbeat_interval{5000};
    std::chrono::milliseconds degraded_threshold{15000};
    std::chrono::milliseconds disconnected_threshold{30000};
    std::chrono::milliseconds capability_check_interval{10000};
    bool auto_recover = true;
    std::string flowstation_endpoint = "tcp://flowstation:8080";
    std::string local_storage_path = "/var/lib/sovereign/tecuani";
};
```

---

**Last Updated**: 2026-12-08  
**HEAD**: e660777  
**Branch**: rebuild/peu-evidence-baseline