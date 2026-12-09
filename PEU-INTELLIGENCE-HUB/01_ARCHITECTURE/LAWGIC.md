# LAWGIC.md

## LawGic (Room 2) — Sole Green Light Authority

**Mission**: AF-INTEL-HUB-001  
**Repository**: AI-FlowStation  
**Branch**: rebuild/peu-evidence-baseline (e660777)  
**Date**: 2026-12-08  

---

## Overview

**LawGic (Room 2 / 16_LawGic / The Judge)** is the **sole Green Light authority** in the Sovereign PEU architecture. It is the only component that can:
- Validate 3FA (TOTP + Undisputed Coin + Flex Token)
- Issue Warrants
- Issue Green Lights
- Authorize Buzzkill enforcement

**Location**: `src/peu/src/rooms/room2_lawgic/`

---

## Architecture

```
┌─────────────────────────────────────────────────────────────────┐
│                        LAWGIC (Room 2)                          │
├─────────────────────────────────────────────────────────────────┤
│  ┌─────────────────┐  ┌─────────────────┐  ┌─────────────────┐  │
│  │   3FA Validator │  │  Warrant Engine │  │  GL Engine      │  │
│  │                 │  │                 │  │                 │  │
│  │ • TOTP verify   │  │ • Issue warrant │  │ • Issue GL      │  │
│  │ • Undisputed    │  │ • Store warrant │  │ • Verify warrant│  │
│  │ • Flex Token    │  │ • Revoke warrant│  │ • Relay GL      │  │
│  └─────────────────┘  └─────────────────┘  └─────────────────┘  │
│          │                    │                    │             │
│          └────────────────────┼────────────────────┘             │
│                               ▼                                 │
│                    ┌─────────────────────┐                      │
│                    │   Justice Log       │  ← HMAC-chained      │
│                    │   (Audit Trail)     │    audit entries     │
│                    └─────────────────────┘                      │
└─────────────────────────────────────────────────────────────────┘
```

---

## 3FA Validation

### Three Factors (ALL Required)

| Factor | Type | Validation |
|--------|------|------------|
| **TOTP** | Time-based One-Time Password | `verify_totp(session, code)` |
| **Undisputed Coin** | 6-component HMAC token | `verify_undisputed(session, coin)` |
| **Flex Token** | Flexible token format | `verify_flex(session, token)` |

**All three must PASS** for 3FA validation to succeed.

### Validation Flow

```
Session Created
      │
      ▼
┌─────────────────────┐
│  TOTP Received?     │──NO──▶ DENY
└─────────┬───────────┘
         │ YES
         ▼
┌─────────────────────┐
│  Undisputed Received?│──NO──▶ DENY
└─────────┬───────────┘
         │ YES
         ▼
┌─────────────────────┐
│  Flex Token Received?│──NO──▶ DENY
└─────────┬───────────┘
         │ YES
         ▼
┌─────────────────────┐
│  ALL THREE VALID?   │──NO──▶ DENY
└─────────┬───────────┘
         │ YES
         ▼
    3FA PASS ✅
```

---

## Warrant Issuance

### Conditions
- 3FA validation **PASS**
- Valid target identified
- Crime/incident classified

### Warrant Structure
```cpp
struct Warrant {
    std::string warrant_id;      // UUID
    std::string target_id;       // Target component/room
    std::string crime;           // Classification
    std::string evidence_hash;   // Evidence commitment
    int64_t issued_timestamp;    // Unix ms
    std::string issued_by;       // "LAWGIC"
};
```

### Warrant Lifecycle
```
3FA PASS
    │
    ▼
WARRANT ISSUED
    │
    ├──────────────────┬──────────────────┐
    ▼                  ▼                  ▼
STORED              RELAYED TO         GREEN LIGHT
IN ERM              ROOM 0             TRIGGERED
```

---

## Green Light (GL) Issuance

### Conditions
- Valid **Warrant** exists for target
- Target requires enforcement action
- LawGic authorizes GL

### GL Structure
```cpp
struct GreenLight {
    std::string gl_id;           // UUID
    std::string warrant_id;      // Associated warrant
    std::string target_id;       // Target component
    std::string action;          // "neutralize", "seal", etc.
    int64_t issued_timestamp;    // Unix ms
    std::string authorized_by;   // "LAWGIC"
};
```

### GL Flow
```
WARRANT VALID
    │
    ▼
GREEN LIGHT ISSUED
    │
    ├──────────────────┬──────────────────┐
    ▼                  ▼                  ▼
RELAY TO         GREEN LIGHT          BUZZKILL
ROOM 0           TRIGGERED            EXECUTES
```

---

## 3FA Validation Details

### TOTP Validation
- Time-based (30-second windows)
- SHA-1 HMAC (RFC 6238)
- Window: ±1 step tolerance

### Undisputed Coin Validation
- 6-component HMAC-SHA256
- Decoy layer (plausible deniability)
- Tick salt: 0.27 seconds
- Verification: `verify_undisputed(session, coin)`

### Flex Token Validation
- Flexible token format
- `verify_flex(session, token)`
- Token hash stored in `FlexToken.token_hash`

---

## Buzzkill Enforcement

### Zero Tolerance
- **Self-Defense**: No warrant required for self-defense
- **Standard**: Requires Warrant + Green Light
- **Modes**: ZAP, HARD, NUKE

### Execution Flow
```
GREEN LIGHT RECEIVED
      │
      ▼
┌─────────────────────┐
│  VALIDATE GL + WARRANT│──INVALID──▶ DENY
└─────────┬───────────┘
         │ VALID
         ▼
    EXECUTE ZAP
         │
         ├──────────────────┐
         ▼                  ▼
   TOKEN INVALIDATE    FUEL BLOCK
   DATA WIPE            COURT LOG
```

### SIT Escalation
- 3 zaps to same target → SIT escalation
- Commander authorization required

---

## Room Fall Detection

### Detection
- Heartbeat timeout / stale / contradictory
- Court points accumulated

### Escalation Levels
| Level | Trigger | Action |
|-------|---------|--------|
| L1 | Score ≥5 | Court points recorded |
| L2 | Score ≥15 | Challenge issued |
| L3 | Score ≥25 | Engage (Room 3) |
| L4 | Score ≥50 | Green Light issued |
| L5 | Score ≥75 | War Mode + Auto-warrant |

### Lateral Mover Detection
- Invalid FlexToken on room
- TuRF alert issued
- SOC lateral intrusion alert

---

## Justice Log (Audit Trail)

### HMAC-Chained Entries
```
Entry N:  HMAC(Entry N-1 || Entry N data)
Entry N+1: HMAC(Entry N || Entry N+1 data)
```

### Entry Types
- 3FA validation (PASS/FAIL)
- Warrant issued
- Green Light issued
- Buzzkill execution
- Room Fall detected
- Escalation triggered
- Lateral mover detected
- War Mode entered/exited

### Integrity
- HMAC-SHA256 chain
- Append-only
- Tamper-evident

---

## War Mode

### Activation
- Threat score ≥ 75
- Auto-warrant issued
- Full enforcement mode

### Behavior
- Auto-warrant for all hostile targets
- Green Light for all hostile targets
- Buzzkill zero-tolerance mode
- Maximum resource allocation

### Deactivation
- Threat score < 75 sustained
- Manual operator override
- Return to normal escalation

---

## Green Light Trigger

**Location**: `src/peu/src/integration/green_light_trigger.hpp/cpp`

### Responsibilities
- Receives Green Light from LawGic
- Validates GL + Warrant
- Triggers Buzzkill execution
- Relays to Room 0

### Zero Tolerance
- Self-defense mode: No warrant required
- Full termination: tokens, fuel, data wiped
- Judge receipt generated

---

## ERM Bridge

**Location**: `src/peu/src/integration/erm_bridge.hpp/cpp`

### Responsibilities
- Receives evidence from Room 3
- Forwards to ERM for scoring
- Receives score from ERM
- If score ≥ threshold → LawGic warrant
- Stores warrant in ERM

### Evidence Pipeline
```
ROOM 3 COLLECTS
      │
      ▼
ERM BRIDGE RECEIVES
      │
      ▼
ERM SCORES EVIDENCE
      │
      ▼
SCORE ≥ THRESHOLD?
      │
      ├──── YES ────▶ LAWGIC ISSUES WARRANT
      │
      NO
      │
      ▼
EVIDENCE STORED (NO WARRANT)
```

---

## Judge Bridge

**Location**: `src/peu/src/auth/judge_bridge.hpp/cpp`

### Responsibilities
- Receives 3FA components from Room 1
- Validates 3FA with LawGic
- Issues warrant on PASS
- Issues Green Light on warrant
- Relays to Room 0

### 3FA Validation
```cpp
bool validate_3fa(SessionID sid) {
    // All three required:
    // 1. TOTP
    // 2. Undisputed Coin
    // 3. Flex Token
    return totp_valid && undisputed_valid && flex_valid;
}
```

---

## Authority Boundaries (LawGic)

| Authority | LawGic | FlowStation | Tecuani |
|-----------|--------|-------------|---------|
| **3FA Validation** | ✅ SOLE | ❌ NO | ❌ NO |
| **Warrant Issuance** | ✅ SOLE | ❌ NO | ❌ NO |
| **GL Issuance** | ✅ SOLE | ❌ NO | ❌ NO |
| **Buzzkill Execution** | ❌ EXECUTES | ❌ NO | ⚡ ZERO TOLERANCE |
| **Evidence Scoring** | ❌ NO | ❌ NO | ❌ NO (ERM) |
| **Recovery Auth** | ❌ NO | ❌ REQUESTS | ✅ LOCAL |

---

**Last Updated**: 2026-12-08  
**HEAD**: e660777  
**Branch**: rebuild/peu-evidence-baseline