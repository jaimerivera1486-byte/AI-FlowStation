# CAH.md

## CAH — Coordinated Arbitration Hub

**Mission**: AF-INTELLIGENCE-HUB-001  
**Repository**: AI-FlowStation  
**Branch**: rebuild/peu-evidence-baseline (e660777)  
**Date**: 2026-12-08  

---

## Overview

**CAH (Coordinated Arbitration Hub)** is the multi-party arbitration and consensus coordinator. It manages incident evaluation, arbitration decisions, and coordination between PEU rooms and external coordinators.

**Location**: `src/peu/src/cah/cah_coordinator.hpp/cpp`  
**Status**: ✅ COMPILES, ✅ INTEGRATED, ✅ 7 INTEGRATION TESTS PASS

---

## Overview

**CAH (Coordinated Arbitration Hub)** manages the arbitration and consensus process for incidents that require multi-party coordination. It evaluates incidents, coordinates with LawGic and Tecuani, and ensures arbitration decisions follow proper authority boundaries.

```
┌─────────────────────────────────────────────────────────────────┐
│                      CAH COORDINATOR                            │
├─────────────────────────────────────────────────────────────────┤
│  ┌─────────────────┐  ┌─────────────────┐  ┌─────────────────┐  │
│  │ Incident Eval   │  │ Arbitration     │  │ Last Stand      │  │
│  │                 │  │                 │  │ Protocol        │  │
│  │ • Threat score  │  │ • Multi-party   │  │ • Final resort  │  │
│  │ • Court points  │  │   consensus     │  │ • Operator auth │  │
│  │ • Escalation    │  │ • Evidence      │  │ • Audit trail   │  │
│  └─────────────────┘  └─────────────────┘  └─────────────────┘  │
└─────────────────────────────────────────────────────────────────┘
```

---

## Responsibilities

1. **Incident Evaluation** — Assess threat severity, assign court points
2. **Arbitration Coordination** — Multi-party consensus on incidents
3. **Last Stand Protocol** — Final resort for operator-authorized actions
4. **Evidence Coordination** — Coordinate with ERM for evidence
4. **Authority Boundary Enforcement** — Ensures CAH doesn't authorize

---

## Incident Lifecycle

```
INCIDENT CREATED
      │
      ▼
INCIDENT EVALUATED
      │
      ▼
┌────────────────────────────────────────┐
│        THREAT SCORE                    │
│  0-25  → L1 (Court points)             │
│  25-50 → L2 (Challenge)                │
│  50-75 → L3 (Engage)                   │
│  75+   → L4 (Green Light) / L5 (War)   │
└────────────────────────────────────────┘
      │
      ▼
CAH EVALUATES
      │
      ▼
┌────────────────────────────────────────┐
│         ARBITRATION                    │
│  • Multi-party consensus              │
│  • Evidence evaluation                │
│  • Authority boundary check           │
└────────────────────────────────────────┘
      │
      ▼
   AUTHORIZATION?
      │
      ├──── YES ────▶ WARRANT + GREEN LIGHT
      │
      NO
      │
      ▼
   DENIED / ESCALATED
```

---

## CAH Authority Boundaries

| Authority | CAH | LawGic | Tecuani |
|-----------|-----|--------|---------|
| **Incident Evaluation** | ✅ COORDINATES | ❌ NO | ❌ NO |
| **Arbitration Decision** | ✅ COORDINATES | ❌ NO | ❌ NO |
| **Authorization** | ❌ NO | ✅ SOLE | ❌ NO |
| **Warrant Issuance** | ❌ NO | ✅ SOLE | ❌ NO |
| **Green Light** | ❌ NO | ✅ SOLE | ❌ NO |
| **Buzzkill Execution** | ❌ NO | ✅ SOLE | ⚡ ZERO TOL |
| **Local Ops** | ❌ NO | ❌ NO | ✅ LOCAL |

**Key Principle**: CAH coordinates and evaluates; LawGic authorizes. CAH never grants authorization.

---

## Last Stand Protocol

**Last Resort** — Operator-authorized final resort when normal arbitration fails.

### Activation Conditions
- All normal arbitration paths exhausted
- Operator explicit authorization required
- Critical threat requiring immediate action

### Protocol Steps
```
1. Operator declares LAST STAND
      │
      ▼
2. CAH validates operator auth (3FA + PIN)
      │
      ▼
3. CAH issues LAST STAND WARRANT
      │
      ▼
4. LawGic issues EMERGENCY GREEN LIGHT
      │
      ▼
4. Buzzkill executes ZERO TOLERANCE
      │
      ▼
5. Audit log: LAST_STAND entry
```

### Safeguards
- Operator 3FA required (TOTP + Undisputed + Flex + PIN)
- Dual authorization (Operator + CAH)
- Full audit trail in `audit.log`
- Post-action review mandatory

---

## Integration Points

| Component | Interface | Direction |
|-----------|-----------|-----------|
| **LawGic** | Warrant/GL coordination | CAH → LawGic |
| **ERM Bridge** | Evidence submission | CAH → ERM Bridge |
| **Tecuani** | Local ops coordination | CAH ↔ Tecuani |
| **Unix Relay** | Communication | CAH ↔ Relay |
| **Buzzkill** | Enforcement trigger | CAH → GL Trigger → Buzzkill |

---

## Verification Status

| Criterion | Status | Evidence |
|-----------|--------|----------|
| PRESENT | ✅ | `src/peu/src/cah/cah_coordinator.hpp/cpp` |
| COMPILES | ✅ | Build SUCCESS |
| UNIT-TESTED | ❌ | No dedicated unit tests |
| INTEGRATION-TESTED | ✅ | 7 CAH integration tests PASS |
| FAILURE-TESTED | ✅ | Fail-closed, zero-tolerance tested |
| INDEPENDENTLY-VERIFIED | ✅ | Independent test execution |

---

## Test Coverage (7 CAH Integration Tests)

| Test | Description | Status |
|------|-------------|--------|
| `FullLifecycleAuthorizedEnforcement` | Full authorized enforcement lifecycle | ✅ PASS |
| `FailClosedNoAuthorizationWithoutEvidence` | Fail-closed without evidence | ✅ PASS |
| `ZeroToleranceEnforcement` | Zero-tolerance self-defense | ✅ PASS |
| `IncidentTracking` | Incident tracking lifecycle | ✅ PASS |
| `MetricsTracked` | Metrics collection | ✅ PASS |
| `RelayMessageHandling` | Relay message handling | ✅ PASS |
| `LawGicAccessors` | LawGic accessor methods | ✅ PASS |

**All 7 tests PASS** ✅

---

## CAH Authority Boundary Enforcement

### What CAH CAN Do
- ✅ Evaluate incidents
- ✅ Coordinate arbitration
- ✅ Assess threat scores
- ✅ Coordinate multi-party consensus
- ✅ Initiate Last Stand (with operator auth)

### What CAH CANNOT Do
- ❌ Issue warrants (LawGic only)
- ❌ Issue Green Lights (LawGic only)
- ❌ Execute enforcement (Buzzkill only)
- ❌ Override LawGic decisions
- ❌ Grant enforcement authority

**Key Principle**: CAH coordinates; LawGic authorizes.

---

## Verification Status

| Criterion | Status | Evidence |
|-----------|--------|----------|
| PRESENT | ✅ | Files exist |
| COMPILES | ✅ | Build SUCCESS |
| UNIT-TESTED | ❌ | No dedicated unit tests |
| INTEGRATION-TESTED | ✅ | 7/7 CAH tests PASS |
| FAILURE-TESTED | ✅ | Fail-closed, zero-tolerance tested |
| INDEPENDENTLY-VERIFIED | ✅ | Independent test execution |

---

## Configuration

```cpp
struct CAHConfig {
    int threat_threshold_l1 = 5;    // Court points
    int threat_threshold_l2 = 15;   // Escalation L2
    int threat_threshold_l3 = 25;   // Escalation L3
    int threat_threshold_l4 = 50;   // Green Light threshold
    int threat_threshold_l5 = 75;   // War Mode / Auto-warrant
    
    bool last_stand_enabled = true;
    bool operator_auth_required = true;  // 3FA + PIN
    std::chrono::seconds arbitration_timeout{30};
};
```

---

## Verification Status

| Criterion | Status | Evidence |
|-----------|--------|----------|
| PRESENT | ✅ | Files exist |
| COMPILES | ✅ | Build SUCCESS |
| UNIT-TESTED | ❌ | No dedicated unit tests |
| INTEGRATION-TESTED | ✅ | 7/7 CAH tests PASS |
| FAILURE-TESTED | ✅ | Fail-closed, zero-tolerance tested |
| INDEPENDENTLY-VERIFIED | ✅ | Independent test execution |

---

## Missing / Incomplete

| Gap | Severity | Impact |
|-----|----------|--------|
| No unit tests | P1 | Core logic untested in isolation |
| No arbitration stress test | P2 | Concurrency untested |
| No Last Stand stress test | P2 | Edge cases untested |
| No operator auth bypass test | P1 | Security boundary untested |

---

## Configuration

```cpp
struct CAHConfig {
    int threat_threshold_l1 = 5;
    int threat_threshold_l2 = 15;
    int threat_threshold_l3 = 25;
    int threat_threshold_l4 = 50;
    int threat_threshold_l5 = 75;
    
    bool last_stand_enabled = true;
    bool operator_auth_required = true;
    std::chrono::seconds arbitration_timeout{30};
};
```

---

**Last Updated**: 2026-12-08  
**HEAD**: e660777  
**Branch**: rebuild/peu-evidence-baseline