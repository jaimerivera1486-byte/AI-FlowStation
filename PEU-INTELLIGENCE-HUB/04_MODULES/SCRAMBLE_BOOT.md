# SCRAMBLE_BOOT.md

## ScrambleBoot — Boot Security & Key Rotation

**Mission**: AF-INTELLIGENCE-HUB-001  
**Repository**: AI-FlowStation  
**Branch**: rebuild/peu-evidence-baseline (e660777)  
**Date**: 2026-12-08  

---

## Overview

**ScrambleBoot** is the boot security and mesh rotation engine. It handles hardware-bound boot processes, key rotation, MDM detection, and force recovery modes.

**Location**: `src/peu/src/burners/scramble_boot.hpp/cpp`  
**Status**: ✅ COMPILES, ✅ INTEGRATED, ✅ UNIT TESTS, ✅ INTEGRATION TESTS

---

## Overview

**ScrambleBoot** manages the secure boot process and ongoing key rotation for the PEU mesh network. It provides:

- Hardware-bound boot verification
- Mesh key rotation
- MDM (Mobile Device Management) detection
- Force recovery mode
- War Mode boot behavior

---

## Boot Modes

| Mode | Description | Behavior |
|------|-------------|----------|
| **NORMAL** | Standard boot | Halt on hostile MDM |
| **WAR** | War mode boot | Force recover + loop forever |

```cpp
enum class BootMode : uint8_t {
    NORMAL = 0,
    WAR = 1
};
```

---

## Mesh States

| State | Value | Description |
|-------|-------|-------------|
| **OFFLINE** | 0 | System offline |
| **BOOTING** | 1 | Boot sequence in progress |
| **ONLINE** | 2 | Normal operation |
| **ROTATING** | 3 | Key rotation in progress |
| **WAR** | 4 | War mode active |
| **HALTED** | 5 | Halted (hostile MDM) |

---

## Mesh Rotation Engine

### Key Rotation
```
Master Secret
      │
      ▼
HKDF-SHA256 (salt="mesh-rotation")
      │
      ▼
Per-Room Keys ──▶ Room 0-5
Bridge Key ──▶ Bridge
ScrambleBoot Key ──▶ ScrambleBoot
```

### Rotation Triggers
- **Scheduled**: Periodic (configurable interval)
- **Event-driven**: MDM detection, compromise suspected
- **War Mode**: Immediate rotation on War Mode entry

---

## MDM Detection

### Detection Mechanisms
| Method | Description |
|--------|-------------|
| **Profile Check** | Detects MDM profiles on system |
| **Certificate Check** | Validates MDM certificates |
| **Config Check** | Detects MDM configuration profiles |
| **Behavioral** | Anomalous system behavior patterns |

### Response Modes
| Mode | Trigger | Behavior |
|-------|---------|----------|
| **NORMAL** | Hostile MDM detected | Halt on hostile MDM |
| **WAR** | Hostile MDM in War Mode | Force recover + loop forever |

---

## War Mode Boot

### War Mode Entry
- Threat score ≥ 75 (Court Points)
- Auto-warrant for all hostile targets
- Green Light for all hostile targets
- Buzzkill zero-tolerance mode

### War Mode Behavior
- **Force Recovery**: Auto-recover from hostile state
- **Loop Forever**: Continuous operation despite MDM
- **Key Rotation**: Immediate mesh key rotation
- **Zero Tolerance**: Buzzkill self-defense mode

---

## Room Boot Records

```cpp
struct RoomBootRecord {
    uint8_t room_id;
    BootMode boot_mode;
    MeshState mesh_state;
    int64_t boot_timestamp_ms;
    std::string boot_hash;        // Boot integrity hash
    std::string mdm_status;       // MDM detection status
    bool force_recovery;          // Force recovery flag
};
```

---

## Key Rotation Protocol

### Rotation Triggers
| Trigger | Description |
|---------|-------------|
| **Scheduled** | Periodic rotation (configurable interval) |
| **MDM Detection** | Hostile MDM detected |
| **Compromise Suspected** | Security event |
| **War Mode** | Immediate on War Mode entry |
| **Manual** | Operator-initiated |

### Rotation Process
```
1. Generate new master secret
      │
      ▼
2. Derive new per-room keys via HKDF
      │
      ▼
3. Distribute new keys via Unix Relay
      │
      ▼
4. Verify all rooms acknowledge
      │
      ▼
4. Retire old keys (secure wipe)
```

---

## Key Derivation (HKDF-SHA256)

```cpp
// HKDF-Extract
PRK = HMAC-SHA256(salt, master_secret)

// HKDF-Expand
Room_Key = HMAC-SHA256(PRK, "room<N>")
Bridge_Key = HMAC-SHA256(PRK, "bridge")
Scramble_Key = HMAC-SHA256(PRK, "scramble")
```

---

## Verification Status

| Criterion | Status | Evidence |
|-----------|--------|----------|
| PRESENT | ✅ | `src/peu/src/burners/scramble_boot.hpp/cpp` |
| COMPILES | ✅ | Build SUCCESS |
| UNIT-TESTED | ✅ | `test_scramble` |
| INTEGRATION-TESTED | ✅ | `test_integration_authority` |
| FAILURE-TESTED | ✅ | MDM detection, War Mode tested |
| INDEPENDENTLY-VERIFIED | ✅ | Independent test execution |

---

## Test Coverage

| Test | Tests | Status |
|------|-------|--------|
| `test_scramble` | MDM detection, rotation, War Mode | ✅ PASS |
| `test_integration_authority` | Boot integration | ✅ PASS |
| `test_stress_bench` | Under load | ✅ PASS |

---

## Configuration

```cpp
struct ScrambleBootConfig {
    BootMode default_mode = BootMode::NORMAL;
    std::chrono::seconds rotation_interval{3600};  // 1 hour
    bool mdm_detection_enabled = true;
    bool force_recovery_on_mdm = true;
    std::chrono::seconds mdm_check_interval{60};
    bool war_mode_enabled = true;
    int war_mode_threshold = 75;  // Court points
};
```

---

## Verification Status

| Criterion | Status | Evidence |
|-----------|--------|----------|
| PRESENT | ✅ | Files exist |
| COMPILES | ✅ | Build SUCCESS |
| UNIT-TESTED | ✅ | `test_scramble` passes |
| INTEGRATION-TESTED | ✅ | Integration tests pass |
| FAILURE-TESTED | ✅ | MDM, War Mode tested |
| INDEPENDENTLY-VERIFIED | ✅ | Independent execution |

---

## Missing / Incomplete

| Gap | Severity | Impact |
|-----|----------|--------|
| No key rotation test under load | P2 | Rotation under stress untested |
| No MDM evasion test | P2 | Evasion techniques untested |
| No rollback test | P2 | Failed rotation recovery untested |
| No hardware binding test | P3 | Hardware binding untested |

---

## Integration Points

| Component | Interface | Direction |
|-----------|-----------|-----------|
| TokenEngine | Key derivation | TokenEngine → ScrambleBoot |
| Unix Relay | Key distribution | ScrambleBoot → Relay |
| Rooms | Key delivery | Relay → Rooms |
| War Mode | War Mode trigger | LawGic → ScrambleBoot |
| MDM Detection | Detection callback | System → ScrambleBoot |

---

## Verification Status

| Criterion | Status | Evidence |
|-----------|--------|----------|
| PRESENT | ✅ | Files exist |
| COMPILES | ✅ | Build SUCCESS |
| UNIT-TESTED | ✅ | `test_scramble` passes |
| INTEGRATION-TESTED | ✅ | Integration tests pass |
| FAILURE-TESTED | ✅ | MDM, War Mode tested |
| INDEPENDENTLY-VERIFIED | ✅ | Independent execution |

---

## Missing / Incomplete

| Gap | Severity | Impact |
|-----|----------|--------|
| No key rotation under load test | P2 | Rotation under stress untested |
| No MDM evasion test | P2 | Evasion techniques untested |
| No rollback test | P2 | Failed rotation recovery untested |
| No hardware binding test | P3 | Hardware binding untested |

---

**Last Updated**: 2026-12-08  
**HEAD**: e660777  
**Branch**: rebuild/peu-evidence-baseline