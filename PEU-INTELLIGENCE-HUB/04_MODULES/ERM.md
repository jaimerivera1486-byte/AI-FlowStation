# ERM.md

## ERM — Evidence & Ruling Manager

**Mission**: AF-INTEL-HUB-001  
**Repository**: AI-FlowStation  
**Branch**: rebuild/peu-evidence-baseline (e660777)  
**Date**: 2026-12-08  

---

## Overview

**ERM (Evidence & Ruling Manager)** is the evidence scoring and warrant management component. It receives evidence from Room 3 (Retribution), scores it, and if the score meets threshold, triggers LawGic warrant issuance.

**Location**: `src/peu/src/burners/erm.hpp/cpp`  
**Status**: ✅ COMPILES, ✅ INTEGRATED, ❌ NO UNIT TESTS

---

## Responsibilities

1. **Evidence Scoring** — Score incoming evidence (0-100 scale)
2. **Warrant Management** — Store, retrieve, revoke warrants
3. **Provenance Tracking** — Chain of custody for evidence
3. **Threshold Enforcement** — Auto-warrant at score threshold

---

## Interface

```cpp
class ERM {
public:
    // Evidence scoring (0-100)
    int score_evidence(const Evidence& evidence);
    
    // Warrant management
    bool store_warrant(const Warrant& warrant);
    std::optional<Warrant> get_warrant(const std::string& warrant_id);
    bool revoke_warrant(const std::string& warrant_id);
    
    // Provenance
    EvidenceProvenance get_provenance(const std::string& evidence_id);
    
    // Threshold
    static constexpr int WARRANT_THRESHOLD = 75;  // Score ≥ 75 = auto-warrant
};
```

---

## Evidence Pipeline

```
Room 3 (Retribution)          ERM Bridge          LawGic (Room 2)
┌─────────────────┐           ┌─────────────┐    ┌──────────┐
│ Collects        │           │             │    │          │
│ Evidence        │           │             │    │          │
│         │       │           │             │    │          │
│         ▼       │           │             │    │          │
│ [Submits to]    │           │             │    │          │
│ ERM Bridge ─────▶           │             │    │          │
│                     │  [Scores Evidence]  │    │          │
│                     │         │           │    │          │
│                     │         ▼           │    │          │
│                     │  SCORE ≥ 75?        │    │          │
│                     │         │           │    │          │
│                     │    YES  │  NO       │    │          │
│                     │         ▼    ▼       │    │          │
│                     │  [Issues Warrant] [Store]  │    │
│                     │         │    │          │    │          │
│                     │         ▼    ▼         │    │          │
│                     │         └──────────────┘       │
```

---

## Evidence Structure

```cpp
struct Evidence {
    std::string evidence_id;        // UUID
    std::string source_room;        // "room3"
    std::string target_id;          // Target component/room
    int score;                      // 0-100
    std::string evidence_hash;      // SHA-256 of evidence
    int64_t timestamp_ms;           // Collection time
    std::string provenance;         // Chain of custody
    std::vector<std::string> tags;  // Classification tags
};
```

---

## Warrant Structure

```cpp
struct Warrant {
    std::string warrant_id;         // UUID (e.g., "W2-target_1-1000")
    std::string target_id;          // Target component/room
    std::string crime;              // Classification (e.g., "hostile_activity")
    std::string evidence_hash;      // Evidence commitment hash
    int64_t issued_timestamp;       // Unix ms
    std::string issued_by;          // "LAWGIC"
    bool active;                    // Active/revoked status
};
```

---

## Integration Points

### ERM Bridge (`src/peu/src/integration/erm_bridge.hpp/cpp`)
- Receives evidence from Room 3 via Unix Relay
- Forwards to ERM for scoring
- If score ≥ 75 → triggers LawGic warrant issuance
- Stores warrant in ERM

### LawGic Integration
- Receives warrant from ERM Bridge
- Validates warrant
- Issues Green Light if authorized

### ERM → ERM Bridge → LawGic Flow
```
Room 3 collects evidence
        │
        ▼
ERM Bridge receives
        │
        ▼
ERM scores evidence (0-100)
        │
        ▼
    Score ≥ 75?
        │
        ├──── YES ────▶ LawGic issues Warrant
        │
        NO
        │
        ▼
Evidence stored (no warrant)
```

---

## Verification Status

| Aspect | Status | Evidence |
|--------|--------|----------|
| Source Present | ✅ | `src/peu/src/burners/erm.hpp/cpp` |
| Compiles | ✅ | Build SUCCESS |
| Integration Tests | ✅ | `test_integration_authority` passes |
| Unit Tests | ❌ | NO dedicated tests |
| Failure Tests | ❌ | NO crash recovery tests |
| Evidence Chain | ⚠️ PARTIAL | Provenance tracked but untested |

---

## Known Gaps

| Gap | Severity | Impact |
|-----|----------|--------|
| No unit tests | P1 | Cannot verify scoring logic |
| No crash recovery test | P1 | Evidence continuity unproven |
| No evidence tampering test | P1 | Integrity unproven |
| Mock fallback in ERM Bridge | P0 | Returns 0.90 on connect failure |

---

## Integration Test Coverage

**Test**: `test_integration_authority` (11 tests)
- ✅ ThreeFACompletePasses
- ✅ ThreeFADeniesMissingTOTP
- ✅ ThreeFADeniesMissingUndisputedCoin
- ✅ ThreeFADeniesMissingFlexToken
- ✅ WarrantRequires3FA
- ✅ WarrantIssuedWithComplete3FA
- ✅ GreenLightRequiresWarrant
- ✅ GreenLightIssuedForValidWarrant
- ✅ BuzzkillEnforcementRequiresWarrant
- ✅ RoomFallRecorded
- ✅ ThreeFABooleanOnlyGap

**ERM Coverage**: Indirect via LawGic integration tests

---

## Configuration

```cpp
struct ERMConfig {
    int warrant_threshold = 75;           // Score for auto-warrant
    size_t max_evidence_store = 10000;    // Max evidence entries
    size_t max_warrant_store = 1000;      // Max warrant entries
    std::chrono::hours evidence_ttl{24};  // Evidence TTL
    bool enable_provenance = true;        // Track provenance
};
```

---

## Verification Status

| Criterion | Status | Evidence |
|-----------|--------|----------|
| PRESENT | ✅ | Files exist |
| COMPILES | ✅ | Build SUCCESS |
| UNIT-TESTED | ❌ | No dedicated tests |
| INTEGRATION-TESTED | ✅ | Indirect via authority tests |
| FAILURE-TESTED | ❌ | No crash/recovery tests |
| INDEPENDENTLY-VERIFIED | ❌ | No independent verification |

---

## Open Questions

| Question | Priority |
|----------|----------|
| What is the exact scoring algorithm? | P1 |
| How is evidence provenance cryptographically verified? | P1 |
| What happens on ERM crash during scoring? | P1 |
| How is warrant revocation propagated? | P1 |
| What is the evidence TTL policy? | P2 |

---

**Last Updated**: 2026-12-08  
**HEAD**: e660777  
**Branch**: rebuild/peu-evidence-baseline