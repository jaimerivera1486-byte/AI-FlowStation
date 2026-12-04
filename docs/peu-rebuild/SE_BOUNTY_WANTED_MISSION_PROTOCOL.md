# SE_BOUNTY_WANTED_MISSION_PROTOCOL.md
## Bounty & Wanted Mission Protocol — Internal Security Operations

**Mission**: W3-SE-ARCH-001 — Sovereign PEU Reconstruction & Sector Enforcement Architecture
**Document ID**: SE-BW-PROTOCOL-001
**Classification**: Founder-Authorized Architecture Investigation
**Authority**: Founder — Sole Final Architectural Decision-Maker
**Date**: 2026-12-04
**Status**: PROPOSED — Awaiting Founder Approval
**Classification**: FOUNDER EYES ONLY

---

## 1. PROTOCOL PURPOSE & SCOPE

This protocol defines the **exclusive** framework for internal Bounty and Wanted security missions within the Sovereign PEU architecture.

**Scope**: 
- ✅ Authorized test assets (simulated adversaries, red team infrastructure)
- ✅ Explicitly scoped security assessments (penetration tests, purple team exercises)
- ✅ Internal threat simulation and validation
- ❌ **NO real persons, organizations, or external systems**
- ❌ **NO vigilantism, retaliation, harassment, doxxing**
- ❌ **NO unauthorized surveillance or data collection**

**Authority**: Sector 5 (SIT) initiates; LawGic (Room 2) authorizes; Force Secure enforces; Operator oversees.

---

## 2. MISSION CLASSIFICATION TAXONOMY

### 2.1 Classification Hierarchy

```
INTERNAL_SECURITY_MISSION
├── BOUNTY_MISSION
│   ├── THREAT_VALIDATION     // Validate detection/response capabilities
│   ├── PENETRATION_TEST      // Authorized pen test against test assets
│   ├── PURPLE_TEAM_EXERCISE  // Collaborative red/blue exercise
│   └── RED_TEAM_ASSESSMENT   // Adversary emulation (scoped)
└── WANTED_MISSION
    ├── TOKEN_TRACKING        // Track compromised/suspicious tokens
    ├── ASSET_MONITORING      // Monitor test asset behavior
    ├── BEHAVIORAL_ANALYSIS   // Analyze simulated adversary patterns
    └── CONTAINMENT_VERIFY    // Verify isolation/containment effectiveness
```

### 2.2 Classification Rules

| Rule | Enforcement |
|------|-------------|
| **Every mission MUST have a classification** | Spec validation rejects unclassified |
| **Classification determines ROE** | ROE template per classification |
| **Classification determines max duration** | Validation enforces limits |
| **Classification determines evidence req** | Evidence spec per classification |

---

## 3. MISSION SPECIFICATION (MANDATORY FIELDS)

### 3.1 Base Mission Specification

```cpp
struct MissionSpec {
    // Identity (IMMUTABLE after creation)
    MissionId mission_id;              // UUID v4, generated at creation
    MissionClassification classification; // From taxonomy above
    Timestamp created_at;              // Wall clock + monotonic
    MissionVersion version = 1;        // Increment on amendment
    
    // Authority (REQUIRED)
    MissionOwner owner;                // Operator ID + Sector 5 Commander ID
    AuthorizationBundle auth;          // LawGic Green Light ID + Operator approval
    
    // Objective (REQUIRED, SPECIFIC, MEASURABLE)
    Objective objective;               // Single sentence, testable outcome
    SuccessCriteria success;           // Boolean-evaluable conditions
    FailureCriteria failure;           // Boolean-evaluable conditions
    
    // Scope (REQUIRED, EXPLICIT, BOUNDED)
    Scope scope;                       // Assets, zones, networks, time windows
    AssetRegistry assets;              // Explicit asset list (test assets only)
    NetworkSegments networks;          // Explicit CIDR ranges (test only)
    TimeWindows windows;               // Explicit start/end per activity
    
    // Lifecycle (REQUIRED)
    ExpiryTimestamp expiry;            // Hard deadline (max 30 days)
    TerminationConditions conditions;  // Auto-terminate triggers
    MaxDuration max_duration;          // Max 30 days, enforced by system
    
    // Evidence (REQUIRED)
    EvidenceRequirements evidence;     // Required proof types + thresholds
    EvidenceChain custody;             // Chain of custody requirements
    
    // Safety (REQUIRED)
    RulesOfEngagement roe;             // Classification-specific ROE
    SafetyBounds safety;               // Isolation, data, retention bounds
    EscalationPath escalation;         // Sector 4 → Force Secure → LawGic
    
    // Status (SYSTEM MANAGED)
    MissionState state = DRAFT;        // DRAFT → PENDING_AUTH → ACTIVE → TERMINATED
    Timestamp authorized_at;           // When LawGic + Operator approved
    Timestamp activated_at;            // When mission went ACTIVE
    Timestamp terminated_at;           // When mission TERMINATED
    TerminationReason term_reason;     // Why terminated
};
```

### 3.2 Bounty Mission Extensions

```cpp
struct BountyMissionSpec : MissionSpec {
    // Target (SIMULATED ONLY)
    TargetProfile target_profile;      // Behavioral/technical profile of SIMULATED adversary
    TargetRegistry targets;            // Explicit test target list
    
    // Rewards (INTERNAL ONLY)
    RewardStructure rewards;           // Internal credits/tokens only
    RewardConditions reward_conditions; // Evidence-based payout triggers
    
    // Rules of Engagement (BOUNTY-SPECIFIC)
    BountyROE bounty_roe;              // Extends base ROE
    // - NO vigilantism
    // - NO retaliation
    // - NO doxxing
    // - NO unauthorized access
    // - Test assets ONLY
    // - Evidence required for all claims
    
    // Attribution
    AttributionRequirements attribution; // Evidence chain for attribution
    AttributionThresholds thresholds;    // Confidence thresholds
};
```

### 3.3 Wanted Mission Extensions

```cpp
struct WantedMissionSpec : MissionSpec {
    // Subject (TOKEN/ASSET IDENTIFIER ONLY)
    SubjectIdentity subject;           // Token ID, asset ID, behavioral fingerprint
    SubjectRegistry subjects;          // Explicit list (tokens/assets only)
    
    // Tracking
    TrackingParameters tracking;       // Zone, telemetry, behavioral indicators
    TrackingMethods methods;           // Passive monitoring, token analysis, correlation
    
    // Containment
    ContainmentObjective containment;  // Isolate, monitor, revoke, validate
    ContainmentMethods methods;        // Force Secure Zaps, token revocation, zone isolation
    
    // Rules of Engagement (WANTED-SPECIFIC)
    WantedROE wanted_roe;              // Extends base ROE
    // - NO direct confrontation
    // - Monitoring ONLY
    // - Token/asset scope ONLY
    // - De-escalation mandatory
    // - Evidence for all actions
    
    // Notification
    NotificationProtocol notify;       // Sector 4, LawGic, Operator
    NotificationTriggers triggers;     // On detection, containment, escalation
};
```

---

## 4. RULES OF ENGAGEMENT (NON-NEGOTIABLE)

### 4.1 Universal ROE (All Missions)

| Rule | Description | Enforcement |
|------|-------------|-------------|
| **R1: Internal Assets Only** | All targets/assets MUST be in AssetRegistry | Spec validation + runtime check |
| **R2: No Real Persons** | Subject/Target MUST NOT resolve to real identity | Identity validation at creation |
| **R3: Explicit Scope** | All activities bounded by Scope/TimeWindows | Runtime boundary enforcement |
| **R4: Evidence Required** | Every action requires evidence package | Evidence gate before execution |
| **R5: Chain of Custody** | All evidence tracked with immutable log | Cryptographic evidence chain |
| **R6: Operator Oversight** | Operator can terminate at any time | Emergency halt integration |
| **R7: LawGic Authorization** | Green Light required for ACTIVE state | State machine enforcement |
| **R8: Auto-Expiry** | Mission auto-terminates at ExpiryTimestamp | System-enforced termination |
| **R9: No Retaliation** | Responses proportional to simulated threat | ROE validation engine |
| **R10: De-escalation Path** | Mandatory de-escalation in Wanted missions | Protocol enforcement |

### 4.2 Bounty-Specific ROE

| Rule | Description | Violation Action |
|------|-------------|------------------|
| **B1: No Vigilantism** | No unauthorized pursuit/enforcement | Immediate termination |
| **B2: No Retaliation** | No offensive action beyond scope | Immediate termination |
| **B3: Evidence for Rewards** | Rewards ONLY on validated evidence | Reward denied + audit |
| **B4: Attribution Chain** | Full evidence chain for attribution | Attribution rejected |
| **B5: Simulated Adversary Only** | Targets MUST be test assets | Mission scope violation |

### 4.3 Wanted-Specific ROE

| Rule | Description | Violation Action |
|------|-------------|------------------|
| **W1: Monitoring Only** | No active engagement, observation only | Immediate termination |
| **W2: Token/Asset Scope** | Subject MUST be token/asset identifier | Scope violation alert |
| **W3: Mandatory De-escalation** | Containment → monitoring → termination | Escalation blocked |
| **W4: No Confrontation** | No direct interaction with subject | Termination |
| **W5: Notification Required** | All detections reported per protocol | Alert + LawGic notification |

---

## 5. MISSION LIFECYCLE STATE MACHINE

```
                    ┌─────────────┐
                    │    DRAFT    │ ← Creator (Sector 5 Commander)
                    └──────┬──────┘
                           │ submit_for_authorization()
                           ▼
                    ┌─────────────┐
                    │ PENDING_AUTH│ ← LawGic validates + Operator approves
                    └──────┬──────┘
                           │ authorize() / reject()
              ┌────────────┴────────────┐
              ▼                         ▼
       ┌─────────────┐           ┌─────────────┐
       │   ACTIVE    │           │   REJECTED  │
       └──────┬──────┘           └─────────────┘
              │
    ┌─────────┼─────────┬─────────────┐
    │         │         │             │
    ▼         ▼         ▼             ▼
┌───────┐ ┌───────┐ ┌────────┐ ┌────────────┐
│EXPIRED│ │COMPLETED│ │TERMINATED│ │SUSPENDED  │
└───────┘ └───────┘ └────────┘ └────────────┘
    │         │         │             │
    └─────────┴─────────┴─────────────┘
                   │
                   ▼
            ┌─────────────┐
            │  ARCHIVED   │ ← Evidence package sealed
            └─────────────┘
```

### 5.2 State Transitions (Guarded)

| Transition | Trigger | Guards | Authority |
|------------|---------|--------|-----------|
| DRAFT → PENDING_AUTH | `submit_for_authorization()` | Spec complete, owner valid | Sector 5 Commander |
| PENDING_AUTH → ACTIVE | `authorize()` | LawGic GL valid, Operator approved, Scope valid | LawGic + Operator |
| PENDING_AUTH → REJECTED | `reject()` | Reason required | LawGic or Operator |
| ACTIVE → EXPIRED | `expiry_timestamp` reached | Automatic | System |
| ACTIVE → COMPLETED | `complete()` | Success criteria met, evidence package complete | Sector 5 Commander |
| ACTIVE → TERMINATED | `terminate(reason)` | Any reason, evidence preserved | Operator, LawGic, Sector 5 |
| ACTIVE → SUSPENDED | `suspend(reason)` | Safety violation, Operator order | Operator, LawGic |
| SUSPENDED → ACTIVE | `resume()` | Issue resolved, Operator approval | Operator |
| * → ARCHIVED | `archive()` | Evidence sealed, immutable | System (auto) |

---

## 6. EVIDENCE REQUIREMENTS

### 6.1 Evidence Types

| Evidence Type | Description | Required For |
|---------------|-------------|--------------|
| **TELEMETRY** | Network, system, application logs | All missions |
| **BEHAVIORAL** | Pattern matches, anomaly scores | Bounty validation |
| **TOKEN_ANALYSIS** | Token state, HMAC validation, lifecycle | Wanted tracking |
| **ENVIRONMENTAL** | Honeypot captures, drop artifacts | Deception ops |
| **ATTRIBUTION** | Correlation chain, confidence scores | Bounty attribution |
| **CONTAINMENT** | Zap records, token revocations, zone seals | Wanted verification |

### 6.2 Evidence Package Structure

```cpp
struct EvidencePackage {
    MissionId mission_id;
    Timestamp collected_at;
    EvidenceType type;
    EvidenceBlob data;           // Encrypted, signed
    EvidenceMetadata meta;       // Source, method, chain of custody
    CryptographicSignature sig;  // Collector signature
    EvidenceHash hash;           // SHA-256 for integrity
    ValidationResult validation; // LawGic/ERM validation result
};
```

### 6.3 Evidence Validation Gates

| Gate | Trigger | Validator | Outcome |
|------|---------|-----------|---------|
| **Collection Gate** | Evidence submitted | Sector 5 auto-validate | Accept/Reject |
| **Correlation Gate** | Package complete | Sector 5 correlate | Correlated/Insufficient |
| **Authorization Gate** | Mission action requested | LawGic validate evidence | Authorized/Denied |
| **Completion Gate** | Mission completion claimed | LawGic + Operator review | Verified/Rejected |
| **Archive Gate** | Mission archived | Immutable seal | Sealed/Failed |

---

## 7. AUTHORIZATION FLOW

```
┌─────────────────────────────────────────────────────────────────────────────┐
                         BOUNTY/WANTED MISSION AUTHORIZATION
└─────────────────────────────────────────────────────────────────────────────┘

SECTOR 5 (SIT)                    LAWGIC (ROOM 2)                    OPERATOR
     │                                 │                                 │
     ├─ 1. Create MissionSpec ────────▶│                                 │
     │   (DRAFT state)                 │                                 │
     │                                 │                                 │
     │                        ┌────────▼────────┐                       │
     │                        │ 2. Validate     │                       │
     │                        │    - Spec complete                       │
     │                        │    - Scope valid                         │
     │                        │    - Assets registered                   │
     │                        │    - ROE compliant                       │
     │                        │    - Evidence req defined                │
     │                        └────────┬────────┘                       │
     │                                 │                                 │
     │                        ┌────────▼────────┐                       │
     │                        │ 3. Issue GL     │                       │
     │                        │    (if valid)   │                       │
     │                        └────────┬────────┘                       │
     │                                 │                                 │
     │                        ◀────────┤                                 │
     │                        GL ID    │                                 │
     │                                 │                                 │
     ├─ 4. Submit for ───────────────▶│                                 │
     │    Operator Approval            │                                 │
     │                                 │                                 │
     │                                 │                    ┌────────▼────────┐
     │                                 │                    │ 5. Review &     │
     │                                 │                    │    Approve/Reject│
     │                                 │                    └────────┬────────┘
     │                                 │                                 │
     │                                 │                    ◀────────┤
     │                                 │                    Approval   │
     │                                 │                                 │
     │                        ┌────────▼────────┐                       │
     ├───────────────────────▶│ 6. Final Auth   │                       │
     │   ACTIVATE MISSION     │    (GL + Op)    │                       │
     │   (ACTIVE state)       └─────────────────┘                       │
     │                                 │                                 │
     ▼                                 ▼                                 ▼
```

---

## 8. TERMINATION PROTOCOL

### 8.1 Termination Triggers

| Trigger | Type | Auto/Manual | Evidence Preservation |
|---------|------|-------------|----------------------|
| Expiry timestamp reached | Time | Auto | Full |
| Success criteria met | Completion | Manual (Commander) | Full |
| Failure criteria met | Failure | Auto | Full |
| Operator emergency halt | Emergency | Manual (Operator) | Full |
| LawGic revocation | Authority | Manual (LawGic) | Full |
| Safety bounds violation | Safety | Auto | Full |
| Scope violation detected | Violation | Auto | Full |
| Evidence insufficient | Evidence | Manual (Commander) | Partial |

### 8.2 Termination Procedure

```cpp
TerminationResult Sector5SIT::terminate_mission(const MissionId& id, 
                                                 const TerminationReason& reason) {
    // 1. Freeze mission state
    mission_.state = TERMINATING;
    
    // 2. Collect final evidence
    EvidencePackage final_evidence = collect_final_evidence(id);
    
    // 3. Execute termination actions per mission type
    if (mission_.classification == BOUNTY) {
        execute_bounty_termination(id, reason);
    } else {
        execute_wanted_termination(id, reason);
    }
    
    // 4. Notify all stakeholders
    notify_stakeholders(id, reason, final_evidence);
    
    // 5. Generate AAR
    AfterActionReport aar = generate_aar(id, final_evidence, reason);
    
    // 6. Seal evidence package
    seal_evidence_package(id, final_evidence, aar);
    
    // 7. Archive mission
    archive_mission(id);
    
    return TerminationResult{id, reason, final_evidence, aar, now_ms()};
}
```

---

## 9. AFTER-ACTION REVIEW (AAR) PROTOCOL

### 9.1 AAR Structure

```cpp
struct AfterActionReport {
    MissionId mission_id;
    MissionClassification classification;
    Timeline timeline;                    // Event timeline with timestamps
    Objectives objectives;                // Planned vs achieved
    EvidenceSummary evidence;             // Collected, validated, gaps
    Effectiveness effectiveness;          // Quantitative metrics
    LessonsLearned lessons;               // Actionable improvements
    Recommendations recommendations;      // Architecture, process, tooling
    Signatures signatures;                // Commander, LawGic, Operator
    Classification classification;        // INTERNAL_SECURITY
    Timestamp completed_at;
};
```

### 9.2 AAR Mandatory Reviews

| Reviewer | Focus | Authority |
|----------|-------|-----------|
| **Sector 5 Commander** | Tactical execution, intelligence quality | Approve/Request revision |
| **LawGic (Room 2)** | Authorization compliance, evidence validity | Approve/Reject |
| **Operator** | Strategic alignment, safety, policy | Final approval |
| **Force Secure** | Enforcement action review | Technical validation |

---

## 10. COMPLIANCE & AUDIT

### 10.1 Continuous Compliance Checks

| Check | Frequency | Method | Failure Action |
|-------|-----------|--------|----------------|
| Asset registry validation | Per action | Runtime lookup | Action blocked |
| Scope boundary enforcement | Per action | Zone/network check | Action blocked + alert |
| Evidence chain integrity | Per submission | Cryptographic verify | Rejected + audit |
| ROE compliance | Per action | Rule engine evaluate | Action blocked + alert |
| Expiry monitoring | Continuous | Timer | Auto-terminate |
| Operator oversight | Continuous | Dashboard + alerts | Operator notified |

### 10.2 Audit Trail Requirements

Every mission action MUST log:
- Timestamp (wall + monotonic)
- Actor (Operator, Commander, System, LawGic)
- Action (create, authorize, execute, terminate, etc.)
- Mission ID + Version
- Evidence reference (hash)
- Result (success/failure/blocked)
- Cryptographic signature

---

## 11. IMPLEMENTATION STATUS

| Component | Status | Location | Notes |
|-----------|--------|----------|-------|
| MissionSpec base | ❌ Not implemented | New | Core data structure |
| BountyMissionSpec | ❌ Not implemented | New | Extends base |
| WantedMissionSpec | ❌ Not implemented | New | Extends base |
| State machine | ❌ Not implemented | New | Guarded transitions |
| ROE engine | ❌ Not implemented | New | Rule evaluation |
| Evidence package | ❌ Not implemented | New | Crypto-signed |
| Authorization flow | ❌ Not implemented | New | LawGic + Operator |
| Termination protocol | ❌ Not implemented | New | Evidence preservation |
| AAR generator | ❌ Not implemented | New | Multi-party review |
| Compliance checks | ❌ Not implemented | New | Continuous |
| Audit trail | ❌ Not implemented | New | Immutable |

---

## 12. EVIDENCE INDEX

| Evidence | Source | Commit | Verified |
|----------|--------|--------|----------|
| Room 5 Bounty | `src/rooms/room5_sit/room_core.cpp:450-520` | `6957962b` | ✅ |
| Room 5 Wanted | `src/rooms/room5_sit/room_core.cpp:520-580` | `6957962b` | ✅ |
| Room 5 AAR | `src/rooms/room5_sit/room_core.cpp:580-620` | `6957962b` | ✅ |
| SIT Escalation | `src/rooms/room5_sit/room_core.cpp:380-450` | `6957962b` | ✅ |
| Commander Auth | `src/rooms/room5_sit/room_core.cpp:300-380` | `6957962b` | ✅ |

---

## 13. DECISION REQUEST

**Founder Approval Required** for:

1. ☐ **Mission Classification Taxonomy** — Internal security only, 7 sub-types
2. ☐ **Mandatory Mission Specification** — All fields required, immutable identity
3. ☐ **Universal Rules of Engagement** — 10 non-negotiable rules (R1-R10)
4. ☐ **Bounty-Specific ROE** — 5 additional rules (B1-B5)
5. ☐ **Wanted-Specific ROE** — 5 additional rules (W1-W5)
6. ☐ **Mission Lifecycle State Machine** — 9 states, guarded transitions
7. ☐ **Evidence Requirements** — 6 types, 5 validation gates
8. ☐ **Authorization Flow** — LawGic GL + Operator approval mandatory
9. ☐ **Termination Protocol** — 8 triggers, evidence preservation mandatory
10. ☐ **AAR Protocol** — 4 mandatory reviewers, structured format
11. ☐ **Compliance & Audit** — Continuous checks, immutable audit trail

---

**Document Complete**: SE_BOUNTY_WANTED_MISSION_PROTOCOL.md
**Classification**: FOUNDER EYES ONLY
**Status**: PROPOSED — Awaiting Founder Approval
**Authority**: Founder — Sole Final Architectural Decision-Maker