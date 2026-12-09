# W4_P1_002_CAH_ARCHITECTURE.md
## Central Arbitrator Hub — Architecture Specification

**Mission**: W4-P1-002 — Central Arbitrator Hub Implementation
**Document ID**: W4-P1-002-CAH-ARCH
**Classification**: Founder-Controlled Architecture Implementation
**Authority**: Founder — Sole Final Architectural Decision-Maker
**Date**: 2026-12-04
**Status**: PROPOSED — Phase 1: Hub Core and Interface Contracts
**Classification**: FOUNDER EYES ONLY

---

## 1. ARCHITECTURAL OVERVIEW

### 1.1 Design Principles

| Principle | Description |
|-----------|-------------|
| **Authority Preservation** | CAH never replaces LawGic, Room 0, or Operator authority |
| **Fail-Closed by Default** | Every failure path rejects; no permissive fallbacks |
| **Explicit Coordination** | CAH routes, tracks, correlates — never authorizes |
| **Evidence-Led** | Every decision backed by verifiable evidence chain |
| **Bounded Resources** | All queues, caches, connections have explicit limits |
| **Audit-First** | Every state transition logged with integrity protection |
| **Modular Adapters** | Each external system behind explicit adapter interface |
| **Deterministic Failure** | Failure modes explicit, tested, documented |

### 1.2 High-Level Architecture

```
┌─────────────────────────────────────────────────────────────────────────────────┐
│                        CENTRAL ARBITRATOR HUB (CAH)                              │
├─────────────────────────────────────────────────────────────────────────────────┤
│                                                                                  │
│  ┌─────────────────────────────────────────────────────────────────────────┐   │
│  │                         CAH CORE                                        │   │
│  │  ┌─────────────┐ ┌─────────────┐ ┌─────────────┐ ┌─────────────────┐  │   │
│  │  │  LIFECYCLE  │ │ CORRELATION │ │   STATE     │ │    AUDIT LOG    │  │   │
│  │  │  MANAGER    │ │   ENGINE    │ │   TRACKER   │ │  (INTEGRITY)    │  │   │
│  │  └─────────────┘ └─────────────┘ └─────────────┘ └─────────────────┘  │   │
│  └─────────────────────────────────────────────────────────────────────────┘   │
│                                    │                                            │
│        ┌──────────────────────────┼──────────────────────────┐                │
│        ▼                          ▼                          ▼                │
│ ┌───────────────┐        ┌───────────────┐        ┌───────────────┐          │
│ │ AUTH COORD    │        │ COMMAND REG   │        │ EXEC COORD    │          │
│ │ (Auth Flow)   │        │ (Cmd Registry)│        │ (Dispatch)    │          │
│ └───────┬───────┘        └───────┬───────┘        └───────┬───────┘          │
│         │                        │                        │                    │
│         ▼                        ▼                        ▼                    │
│ ┌───────────────┐        ┌───────────────┐        ┌───────────────┐          │
│ │ ADAPTER LAYER │        │  CORRELATION  │        │ OPERATOR IF   │          │
│ │               │        │   ENGINE      │        │ (Halt/Approve)│          │
│ │ • LawGic      │◄──────►│               │◄──────►│               │          │
│ │ • JudgeBridge │        │ • Event Bus   │        │ • Approve     │          │
│ │ • ERMBridge   │        │ • Causation   │        │ • Halt        │          │
│ │ • GLTrigger   │        │ • Timeline    │        │ • Revoke      │          │
│ │ • Buzzkill    │        │ • Integrity   │        │ • Status      │          │
│ │ • PredatorGate│        │               │        │               │          │
│ │ • Monitus     │        │               │        │               │          │
│ │ • Room 0      │        │               │        │               │          │
│ │ • Predator    │        │               │        │               │          │
│ │ • D5 Dashboard│        │               │        │               │          │
│ └───────────────┘        └───────────────┘        └───────────────┘          │
│                                                                                  │
└─────────────────────────────────────────────────────────────────────────────────┘
                              │
          ┌───────────────────┼───────────────────┐
          ▼                   ▼                   ▼
   ┌─────────────┐    ┌─────────────┐    ┌─────────────┐
   │ D1 SOVEREIGN│    │ D3 TRIAGE   │    │ D5 AI-FLOW  │
   │   PEU       │    │ MONITUS     │    │  STATION    │
   │             │    │             │    │             │
   │ • LawGic    │    │ • Monitus   │    │ • Dashboard │
   │ • Room 0    │    │ • Executor  │    │ • Registry  │
   │ • GLTrigger │    │   ProofEng  │    │ • Governance│
   │ • ErmBridge │    │ • Executor  │    │ • Ops Shell │
   │ • JudgeBr   │    │   Node      │    │ • Pipeline  │
   │ • AuthFlow  │    │             │    │             │
   │ • Buzzkill  │    │             │    │             │
   │ • Predator  │    │             │    │             │
   │ • Room 0    │    │             │    │             │
   └─────────────┘    └─────────────┘    └─────────────┘
```

---

## 2. CORE MODULES

### 2.1 CAH Core — Lifecycle Manager

**Responsibility**: Hub initialization, shutdown, health, configuration.

```cpp
class CAHCore {
public:
    struct Config {
        std::string hub_id;
        size_t max_concurrent_requests = 10000;
        size_t max_event_queue = 100000;
        std::chrono::milliseconds request_ttl = 24h;
        std::chrono::milliseconds correlation_ttl = 72h;
        bool enable_audit_integrity = true;
        std::string audit_key_path;
    };
    
    // Hub lifecycle
    virtual Result<void> initialize(const Config& config) = 0;
    virtual Result<void> start() = 0;
    virtual Result<void> shutdown() = 0;
    virtual HealthStatus health_check() = 0;
    
    // Adapter registration (explicit, ordered)
    virtual Result<void> register_adapter(AdapterType type, std::unique_ptr<IAdapter>) = 0;
    virtual Result<void> unregister_adapter(AdapterType type) = 0;
    
    // Metrics
    virtual HubMetrics get_metrics() = 0;
};
```

### 2.2 Correlation Engine

**Responsibility**: Event identity, causation tracking, timeline reconstruction.

```cpp
class CorrelationEngine {
public:
    struct Event {
        EventId event_id;
        CorrelationId correlation_id;
        CausationId causation_id;      // Parent event
        RequestId request_id;          // If applicable
        CommandId command_id;          // If applicable
        ExecutionId execution_id;      // If applicable
        SourceDivision source_division;
        SourceRoom source_room;
        Destination destination;
        EventType event_type;
        Timestamp event_timestamp;
        PrincipalReference principal_ref;
        AuthorizationReference auth_ref;
        IntegrityMetadata integrity;   // HMAC-SHA256 of canonical event
        PayloadSchemaVersion schema_version;
        EvidenceReference evidence_ref;
    };
    
    // Event ingestion with integrity
    virtual Result<void> ingest_event(const Event& event) = 0;
    
    // Timeline reconstruction
    virtual Result<Timeline> reconstruct_timeline(const CorrelationId& corr_id) = 0;
    virtual Result<std::vector<Event>> get_events_by_correlation(const CorrelationId& corr_id) = 0;
    virtual Result<std::vector<Event>> get_events_by_request(const RequestId& req_id) = 0;
    
    // Integrity verification
    virtual Result<bool> verify_integrity(const CorrelationId& corr_id) = 0;
    virtual Result<void> seal_correlation(const CorrelationId& corr_id) = 0;  // Immutable
};
```

**Event Types**:

| Event Type | Description | Required Fields |
|------------|-------------|-----------------|
| `AUTH_REQUEST_RECEIVED` | Authorization request entered Hub | request_id, principal, action, target |
| `IDENTITY_VALIDATION_STARTED` | 3FA flow initiated | request_id, auth_method |
| `JUDGE_RULING_REQUESTED` | JudgeBridge invoked | request_id, session_id |
| `JUDGE_RULING_RECEIVED` | Judge ruling returned | request_id, ruling (GRANTED/DENIED) |
| `AUTHORIZATION_REQUESTED` | Sent to LawGic | request_id, warrant/gl details |
| `GREEN_LIGHT_GRANTED` | LawGic issued GL | request_id, gl_id, warrant_id |
| `GREEN_LIGHT_DENIED` | LawGic rejected | request_id, reason |
| `EVIDENCE_SCORED` | ERM scored evidence | request_id, score, passed |
| `OPERATOR_APPROVAL_REQUESTED` | Queued for Operator | request_id, approval_id |
| `OPERATOR_APPROVED` | Operator approved | request_id, operator_id |
| `OPERATOR_DENIED` | Operator denied | request_id, reason |
| `COMMAND_REGISTERED` | Command entered registry | command_id, request_id |
| `COMMAND_DISPATCHED` | Sent to executor | command_id, executor |
| `EXECUTION_STARTED` | Executor began | command_id, execution_id |
| `EXECUTION_COMPLETED` | Executor finished | execution_id, result |
| `EXECUTION_FAILED` | Executor failed | execution_id, error |
| `AUTHORIZATION_REVOKED` | GL/Warrant revoked | auth_id, reason |
| `EMERGENCY_HALT` | Operator halted | correlation_id, reason |

### 2.3 State Tracker

**Responsibility**: Authorization request lifecycle, command lifecycle, execution lifecycle.

```cpp
class StateTracker {
public:
    // Authorization Request States
    enum class AuthState {
        RECEIVED,
        IDENTITY_PENDING,
        AUTHENTICATION_PENDING,
        AUTHENTICATED,
        AUTHORIZATION_PENDING,
        GREEN_LIGHT_GRANTED,
        GREEN_LIGHT_DENIED,
        OPERATOR_PENDING,
        READY_FOR_DISPATCH,
        EXECUTING,
        COMPLETED,
        REJECTED,
        EXPIRED,
        REVOKED,
        FAILED_CLOSED
    };
    
    // State transitions (validated)
    virtual Result<void> transition_auth_state(
        const RequestId& request_id, 
        AuthState new_state,
        const TransitionContext& context
    ) = 0;
    
    // Query
    virtual Result<AuthState> get_auth_state(const RequestId& request_id) = 0;
    virtual Result<std::vector<StateTransition>> get_state_history(const RequestId& request_id) = 0;
    
    // Command/Execution states similar...
};
```

**State Transition Validation** (enforced):

| From State | Valid To States | Required Context |
|------------|-----------------|------------------|
| RECEIVED | IDENTITY_PENDING, REJECTED, FAILED_CLOSED | AuthFlow initiated or validation failed |
| IDENTITY_PENDING | AUTHENTICATION_PENDING, REJECTED, FAILED_CLOSED | JudgeBridge request sent |
| AUTHENTICATION_PENDING | AUTHENTICATED, REJECTED, FAILED_CLOSED | Judge ruling received |
| AUTHENTICATED | AUTHORIZATION_PENDING, REJECTED | LawGic request sent |
| AUTHORIZATION_PENDING | GREEN_LIGHT_GRANTED, GREEN_LIGHT_DENIED, FAILED_CLOSED | LawGic decision |
| GREEN_LIGHT_GRANTED | OPERATOR_PENDING, READY_FOR_DISPATCH | Evidence/Operator check |
| GREEN_LIGHT_DENIED | REJECTED | Terminal |
| OPERATOR_PENDING | READY_FOR_DISPATCH, REJECTED | Operator decision |
| READY_FOR_DISPATCH | EXECUTING, EXPIRED, REVOKED | Dispatch or timeout |
| EXECUTING | COMPLETED, REJECTED | Executor result |
| * | FAILED_CLOSED | Any required authority unavailable |

### 2.4 Audit Log (Integrity-Protected)

**Responsibility**: Immutable, tamper-evident audit trail.

```cpp
class AuditLog {
public:
    struct AuditEntry {
        EntryId entry_id;
        Timestamp timestamp;
        CorrelationId correlation_id;
        EventType event_type;
        ActorId actor_id;           // CAH, LawGic, Judge, Operator, etc.
        Action action;
        Outcome outcome;            // SUCCESS, FAILURE, REJECTED, FAILED_CLOSED
        IntegrityHash prev_hash;    // Chain integrity
        IntegrityHash entry_hash;   // HMAC-SHA256(entry_data || prev_hash)
        std::string payload;        // Canonical JSON (no secrets)
    };
    
    // Append-only
    virtual Result<void> append(const AuditEntry& entry) = 0;
    
    // Integrity verification
    virtual Result<bool> verify_chain(EntryId start, EntryId end) = 0;
    virtual Result<bool> verify_entry(const EntryId& entry_id) = 0;
    
    // Query
    virtual Result<std::vector<AuditEntry>> get_entries(
        const CorrelationId& corr_id
    ) = 0;
    virtual Result<std::vector<AuditEntry>> get_entries_by_actor(const ActorId& actor) = 0;
    
    // Seal (immutable after)
    virtual Result<void> seal_range(EntryId start, EntryId end) = 0;
};
```

**Integrity Scheme**: Each entry contains `HMAC-SHA256(audit_key, canonical_json || prev_hash)`. Chain verified on read. Seal prevents modification.

---

## 3. COORDINATION MODULES

### 3.1 Authorization Coordinator

```cpp
class AuthCoordinator {
public:
    struct AuthRequest {
        RequestId request_id;
        CorrelationId correlation_id;
        PrincipalId principal;
        Action action;
        TargetSpec target;
        EvidenceBundle initial_evidence;
        TimeBounds bounds;
        bool requires_operator_approval;
    };
    
    struct AuthOutcome {
        RequestId request_id;
        Outcome outcome;  // GRANTED, DENIED, FAILED_CLOSED
        AuthorizationBundle auth;  // GL + Warrant + JudgeSig (if GRANTED)
        RejectionReason reason;    // If DENIED/FAILED_CLOSED
    };
    
    // Entry point for all authorization requests
    virtual Result<AuthOutcome> process_authorization_request(
        const AuthRequest& request
    ) = 0;
    
    // Internal workflow (called by coordinator)
    virtual Result<void> initiate_3fa(const AuthRequest& req) = 0;
    virtual Result<void> route_to_lawgic(const AuthRequest& req, const JudgeRuling& ruling) = 0;
    virtual Result<void> verify_evidence(const AuthRequest& req) = 0;
    virtual Result<void> request_operator_approval(const AuthRequest& req) = 0;
    virtual Result<void> verify_dispatch_prerequisites(const RequestId& req_id) = 0;
};
```

### 3.2 Command Registry

```cpp
class CommandRegistry {
public:
    struct Command {
        CommandId command_id;
        CorrelationId correlation_id;
        RequestId parent_request_id;
        OriginDivision origin_division;
        OriginRoom origin_room;
        Destination destination;
        PrincipalId authenticated_principal;
        CommandType type;
        TargetSpec target;
        Scope scope;
        AuthorizationReference auth_ref;  // GL + Warrant + JudgeSig
        ExecutionPolicy policy;           // Retry, timeout, rollback
        TimeBounds bounds;
        NonceValue nonce;                 // Replay protection
        LifecycleState state;             // REGISTERED, VALIDATED, DISPATCHED, etc.
        EvidenceReference evidence_ref;
        Timestamp created_at;
        Timestamp expires_at;
    };
    
    // Registration with validation
    virtual Result<CommandId> register_command(const Command& cmd) = 0;
    
    // Validation (structure, auth, scope, expiry, nonce)
    virtual Result<ValidationResult> validate_command(const CommandId& cmd_id) = 0;
    
    // State transitions
    virtual Result<void> transition_command_state(
        const CommandId& cmd_id, 
        LifecycleState new_state
    ) = 0;
    
    // Duplicate/replay detection
    virtual Result<bool> is_duplicate(const NonceValue& nonce) = 0;
    virtual Result<void> mark_nonce_used(const NonceValue& nonce) = 0;
    
    // Query
    virtual Result<Command> get_command(const CommandId& cmd_id) = 0;
    virtual Result<std::vector<CommandId>> get_commands_by_correlation(const CorrelationId& corr_id) = 0;
};
```

### 3.3 Execution Coordinator

```cpp
class ExecutionCoordinator {
public:
    struct DispatchRequest {
        CommandId command_id;
        CorrelationId correlation_id;
        TargetSpec target;
        ExecutorSpec executor;      // Which component executes
        AuthorizationBundle auth;   // GL + Warrant + JudgeSig
        TimeBounds bounds;
    };
    
    struct DispatchResult {
        ExecutionId execution_id;
        DispatchStatus status;      // DISPATCHED, REJECTED, FAILED_CLOSED
        RejectionReason reason;     // If rejected
    };
    
    // Verify prerequisites then dispatch
    virtual Result<DispatchResult> dispatch(const DispatchRequest& req) = 0;
    
    // Execution lifecycle
    virtual Result<void> on_execution_started(const ExecutionId& exec_id) = 0;
    virtual Result<void> on_execution_completed(
        const ExecutionId& exec_id, 
        const ExecutionResult& result
    ) = 0;
    virtual Result<void> on_execution_failed(
        const ExecutionId& exec_id, 
        const FailureReason& reason
    ) = 0;
    
    // Operator controls
    virtual Result<void> cancel_execution(const ExecutionId& exec_id) = 0;
    virtual Result<void> emergency_halt(const CorrelationId& corr_id) = 0;
};
```

### 3.4 Operator Interface

```cpp
class OperatorInterface {
public:
    struct ApprovalRequest {
        ApprovalId approval_id;
        CorrelationId correlation_id;
        RequestId request_id;
        Action action;
        PrincipalId principal;
        TargetSpec target;
        AuthorizationBundle auth;      // GL + Warrant + JudgeSig
        EvidenceBundle evidence;
        TimeBounds bounds;             // Approval timeout
    };
    
    struct ApprovalDecision {
        ApprovalId approval_id;
        Decision decision;      // APPROVED / DENIED
        OperatorId operator_id;
        Timestamp decided_at;
        std::string reason;
    };
    
    // Queue approval request
    virtual Result<void> queue_approval(const ApprovalRequest& req) = 0;
    
    // Operator decisions
    virtual Result<ApprovalDecision> submit_decision(
        const ApprovalId& approval_id,
        Decision decision,
        const OperatorId& operator_id,
        const std::string& reason
    ) = 0;
    
    // Emergency controls (immediate, no queue)
    virtual Result<void> emergency_halt(
        const CorrelationId& corr_id,
        const HaltReason& reason,
        const OperatorId& operator_id
    ) = 0;
    
    virtual Result<void> revoke_authorization(
        const AuthorizationId& auth_id,
        const RevocationReason& reason,
        const OperatorId& operator_id
    ) = 0;
    
    // Status
    virtual Result<std::vector<ApprovalRequest>> get_pending_approvals() = 0;
    virtual Result<EmergencyStatus> get_emergency_status() = 0;
};
```

---

## 4. ADAPTER LAYER — EXPLICIT INTERFACES

Each external system connects via an **explicit adapter** implementing a defined interface.

### 4.1 Adapter Registry

```cpp
enum class AdapterType {
    LAWGIC,
    JUDGE_BRIDGE,
    ERM_BRIDGE,
    GREEN_LIGHT_TRIGGER,
    BUZZKILL,
    PREDATOR_GATE,
    MONITUS_PROOF_ENGINE,
    EXECUTOR_NODE,
    ROOM_0_APEX,
    PREDATOR_GATE_D2,
    CENSOR_D4,
    CROSSBOLT_D4,
    DIVISION_REGISTRY_D5,
    GOVERNANCE_D5,
    FLOW_SERVER_D5,
    OPERATOR_SHELL_D5,
    EXECUTION_CONSOLE_D5
};

class IAdapter {
public:
    virtual AdapterType type() const = 0;
    virtual Result<void> initialize(const AdapterConfig& config) = 0;
    virtual Result<void> start() = 0;
    virtual Result<void> stop() = 0;
    virtual HealthStatus health_check() = 0;
    virtual AdapterMetrics get_metrics() = 0;
};
```

### 4.2 LawGic Adapter (Authorization Authority)

```cpp
class LawGicAdapter : public IAdapter {
public:
    // CAH → LawGic: Request authorization
    virtual Result<AuthorizationDecision> request_authorization(
        const AuthorizationRequest& request
    ) = 0;
    
    // LawGic → CAH: Callback when decision made
    virtual void on_authorization_decision(
        const RequestId& request_id,
        const AuthorizationDecision& decision
    ) = 0;
    
    // CAH → LawGic: Revoke authorization
    virtual Result<void> revoke_authorization(
        const WarrantId& warrant_id,
        const RevocationReason& reason
    ) = 0;
    
    // Health
    virtual bool lawgic_alive() = 0;
};
```

**Implementation**: Unix socket to D1 Room 2 LawGic (`/var/run/sovereign/room2.sock`)

### 4.3 JudgeBridge Adapter (3FA Arbitration)

```cpp
class JudgeBridgeAdapter : public IAdapter {
public:
    // CAH → JudgeBridge: Request 3FA ruling
    virtual Result<JudgeRuling> request_ruling(
        const RulingRequest& request
    ) = 0;
    
    // Health
    virtual bool judge_alive() = 0;
};
```

**Implementation**: Unix socket to Python Judge (`/tmp/sovereign/judge_python.sock`)

### 4.4 ERMBridge Adapter (Evidence Scoring)

```cpp
class ERMBridgeAdapter : public IAdapter {
public:
    // CAH → ERMBridge: Score evidence
    // FAIL-CLOSED: ERM unreachable → score=0.0, passed=false
    virtual Result<EvidenceScore> score_evidence(
        const EvidenceRequest& request
    ) = 0;
    
    // Callback when Python ERM returns score
    virtual void on_evidence_scored(
        const SessionId& session_id,
        const EvidenceScore& score
    ) = 0;
};
```

**Implementation**: Unix socket to Python ERM (`/tmp/sovereign/erm_python.sock`)

### 4.5 GreenLightTrigger Adapter (Broadcast)

```cpp
class GreenLightTriggerAdapter : public IAdapter {
public:
    // LawGic → GLTrigger (callback from LawGic adapter)
    virtual void on_green_light_issued(
        const GreenLightId& gl_id,
        const WarrantId& warrant_id,
        const Action& action,
        const JudgeSignature& signature
    ) = 0;
    
    virtual void on_warrant_issued(
        const WarrantId& warrant_id,
        const TargetSpec& target,
        const JudgeSignature& signature
    ) = 0;
    
    // CAH validation
    virtual bool validate_green_light(const GreenLight& gl) = 0;
    virtual bool validate_warrant(const Warrant& warrant) = 0;
};
```

### 4.6 Buzzkill Adapter (Enforcement)

```cpp
class BuzzkillAdapter : public IAdapter {
public:
    // CAH → Buzzkill: Execute enforcement
    virtual Result<ExecutionResult> execute(
        const ExecutionRequest& request
    ) = 0;
    
    // Buzzkill validates warrant+GL internally via ERM
};
```

### 4.7 MonitusProofEngine Adapter (D3)

```cpp
class MonitusProofEngineAdapter : public IAdapter {
public:
    virtual Result<VectorA> generate_vector_a(
        const FlowCycle& cycle, const Sector& sector, const Entropy& entropy
    ) = 0;
    
    virtual Result<VectorB> generate_vector_b(
        const FlowCycle& cycle, const Sector& sector, const Challenge& challenge
    ) = 0;
    
    virtual Result<ProofSignature> generate_proof_signature(
        const VectorA& vec_a, const VectorB& vec_b, const FlowCycle& cycle
    ) = 0;
    
    virtual Result<KeyMaterial> generate_key(const Sector& sector) = 0;
    
    virtual Result<CryptoProof> generate_proof(
        const Sector& sector, const HealthStatus& health, const Alert& alert
    ) = 0;
    
    virtual Result<MonitusAlert> issue_alert(
        const AlertLevel& level, const Source& source, const EventCode& code, const Message& msg
    ) = 0;
};
```

### 4.8 ExecutorNode Adapter (D3)

```cpp
class ExecutorNodeAdapter : public IAdapter {
public:
    // Order-bound execution with HMAC-SHA256 proof verification
    virtual Result<ExecutionStatus> execute_order_bound(
        const ExecutorCommand& command,
        const VectorA& witness_a,
        const VectorB& witness_b
    ) = 0;
    
    // CRITICAL: Must use HMAC-SHA256, NOT XOR
    virtual bool verify_proof_signature(
        const ExecutorCommand& command,
        const VectorA& witness_a,
        const VectorB& witness_b
    ) = 0;
    
    virtual bool is_command_fresh(const Timestamp& issued_at) = 0;
    
    virtual void register_hardware_callback(
        const HardwareType& type, 
        const HardwareCallback& callback
    ) = 0;
};
```

### 4.9 D5 Dashboard Adapter (Operator Interface)

```cpp
class DashboardAdapter : public IAdapter {
public:
    // Operator approval queue
    virtual Result<void> queue_approval(const ApprovalRequest& req) = 0;
    virtual Result<ApprovalDecision> submit_decision(
        const ApprovalId& approval_id,
        Decision decision,
        const OperatorId& operator_id,
        const std::string& reason
    ) = 0;
    
    // Emergency controls
    virtual Result<void> emergency_halt(
        const CorrelationId& corr_id,
        const HaltReason& reason,
        const OperatorId& operator_id
    ) = 0;
    
    // Status
    virtual Result<std::vector<ApprovalRequest>> get_pending_approvals() = 0;
    virtual Result<EmergencyStatus> get_emergency_status() = 0;
    
    // Governance state sync
    virtual Result<void> sync_governance_state(const GovernanceState& state) = 0;
};
```

---

## 5. DATA STRUCTURES — CORE TYPES

### 5.1 Identifiers (All UUID v4, cryptographically random)

```cpp
using CorrelationId = UUID;      // Tracks entire workflow
using CausationId = UUID;        // Parent event in chain
using RequestId = UUID;          // Authorization request
using CommandId = UUID;          // Registered command
using ExecutionId = UUID;        // Execution instance
using SessionId = UUID;          // 3FA session
using ApprovalId = UUID;         // Operator approval
using EventId = UUID;            // Audit/correlation event
using EntryId = UUID;            // Audit log entry
using WarrantId = UUID;          // LawGic warrant
using GreenLightId = UUID;       // LawGic Green Light
using CommandId = UUID;          // Registered command
using ExecutionId = UUID;        // Execution instance
using PrincipalId = UUID;        // Actor identity
using OperatorId = UUID;         // Operator identity
using SessionId = UUID;          // 3FA session
using ApprovalId = UUID;         // Operator approval
using EventId = UUID;            // Correlation event
using EntryId = UUID;            // Audit log entry
```

### 5.2 Authorization Bundle

```cpp
struct AuthorizationBundle {
    GreenLightId green_light_id;
    WarrantId warrant_id;
    JudgeSignature judge_signature;   // HMAC-SHA256 from LawGic/Judge
    Timestamp issued_at;
    Timestamp expires_at;
    bool operator_approved;           // If required
    OperatorId approving_operator;    // If operator_approved
};
```

### 5.3 Evidence Bundle

```cpp
struct EvidenceBundle {
    EvidenceHash hash;                // SHA-256 of canonical evidence
    double erm_score;                 // 0.0 - 1.0 (from Python ERM)
    bool erm_passed;                  // score >= 0.75
    JudgeRuling judge_ruling;         // 3FA ruling
    MonitusProofId monitus_proof;     // Optional Monitus proof
    Timestamp collected_at;
    std::vector<EvidenceItem> items;  // Raw evidence items
};
```

---

## 6. SECURITY ARCHITECTURE

### 6.1 Cryptographic Primitives

| Purpose | Algorithm | Implementation |
|---------|-----------|----------------|
| **Message Authentication** | HMAC-SHA256 | OpenSSL EVP_MAC (not deprecated HMAC_CTX) |
| **Key Derivation** | HKDF-SHA256 | From mesh/socket-layer `mesh_kek.hpp` |
| **AEAD Encryption** | ChaCha20-Poly1305 | From mesh/socket-layer |
| **Digital Signatures** | HMAC-SHA256 (symmetric) | LawGic/Judge keys |
| **Replay Protection** | NonceStore (deque + TTL) | From mesh/socket-layer |
| **Secure Memory** | `mlock` + `OPENSSL_cleanse` | `SecureBuffer<>` |
| **Random Generation** | `/dev/urandom` + `RAND_bytes` | OpenSSL |

### 6.2 Key Management

| Key | Purpose | Rotation | Storage |
|-----|---------|----------|---------|
| **LawGic Master** | GL/Warrant/Judge signatures | 90 days | HSM or sealed memory |
| **Judge Python** | 3FA rulings | 90 days | Env var (rotated) |
| **ERM Server** | Evidence scoring | 90 days | Env var |
| **CAH Audit** | Audit log HMAC | 30 days | Sealed memory |
| **NonceStore** | Replay protection | Per-entry TTL | In-memory (sharded) |
| **Room Boot** | ScrambleBoot keys | Per rotation | In-memory, wiped |

### 6.3 Transport Security

| Channel | Protocol | Authentication | Encryption |
|---------|----------|----------------|------------|
| **CAH ↔ LawGic** | Unix socket | HMAC per message | Optional AEAD |
| **CAH ↔ JudgeBridge** | Unix socket | HMAC per message | Optional AEAD |
| **CAH ↔ ERMBridge** | Unix socket | HMAC per message | Optional AEAD |
| **CAH ↔ GLTrigger** | In-process / socket | HMAC per message | Optional AEAD |
| **CAH ↔ Buzzkill** | In-process / socket | HMAC per message | Optional AEAD |
| **CAH ↔ D3 Monitus** | Unix socket / gRPC | HMAC per message | AEAD |
| **CAH ↔ D5 Dashboard** | HTTP/Unix socket | HMAC per message | TLS / AEAD |
| **CAH ↔ Operator** | HTTP/Unix socket | HMAC per message | TLS / AEAD |

---

## 7. RESOURCE BOUNDS (FAIL-SAFE)

| Resource | Limit | Enforcement |
|----------|-------|-------------|
| **Concurrent Auth Requests** | 10,000 | Semaphore, reject new |
| **Event Queue** | 100,000 | Bounded channel, backpressure |
| **Correlation Cache** | 1,000,000 | LRU eviction |
| **Nonce Store** | 8,192 per shard × 64 shards | TTL + LRU |
| **Command Registry** | 100,000 | TTL + LRU |
| **Audit Log** | Unbounded (disk) | Rotation + seal |
| **Request TTL** | 24 hours (config) | Auto-expire |
| **Correlation TTL** | 72 hours (config) | Auto-seal + purge |
| **Approval Timeout** | 30 minutes (config) | Auto-deny |
| **Execution Timeout** | 10 minutes (config) | Auto-fail |

---

## 8. DEPLOYMENT ARCHITECTURE

### 8.1 Process Model

```
┌─────────────────────────────────────────────────────────────┐
│                    CAH PROCESS                                │
├─────────────────────────────────────────────────────────────┤
│                                                               │
│  Main Thread: Event Loop (epoll/kqueue)                      │
│    ├─ Adapter Connections (Unix sockets, epoll)              │
│    ├─ HTTP Server (Operator/D5 Dashboard)                    │
│    ├─ Timer Wheel (TTL, timeouts)                            │
│    └─ Signal Handlers (graceful shutdown)                    │
│                                                               │
│  Worker Thread Pool (configurable, default: CPU cores)       │
│    ├─ Auth Coordinator (CPU-bound crypto)                    │
│    ├─ Correlation Engine (I/O + CPU)                         │
│    ├─ Command Registry (lock-free reads)                     │
│    ├─ Execution Coordinator (async dispatch)                 │
│    └─ Audit Log Writer (batched, fsync)                      │
│                                                               │
└─────────────────────────────────────────────────────────────┘
```

### 8.2 External Dependencies

| Dependency | Connection | Protocol |
|------------|------------|----------|
| **D1 LawGic** | Unix socket | Custom JSON+HMAC |
| **D1 JudgeBridge** | Unix socket | Custom JSON+HMAC |
| **D1 ERMBridge** | Unix socket | Custom JSON+HMAC |
| **D1 GreenLightTrigger** | In-process / socket | Function call / socket |
| **D1 Buzzkill** | In-process / socket | Function call / socket |
| **D1 Room 0** | Unix socket | Custom JSON+HMAC |
| **D1 PredatorGate** | In-process | Function call |
| **D3 Monitus** | Unix socket / gRPC | gRPC + HMAC |
| **D3 ExecutorNode** | In-process / socket | Function call |
| **D5 Dashboard** | HTTP / Unix socket | REST + HMAC |
| **D5 Operator Shell** | Unix socket | IPC |

---

## 9. TESTING ARCHITECTURE

### 9.1 Test Categories

| Category | Scope | Environment |
|----------|-------|-------------|
| **Unit** | Individual modules, adapters | Isolated, mocked dependencies |
| **Integration** | Adapter + external system | Test environment with real D1/D3 |
| **Contract** | Interface compliance | Automated schema validation |
| **Failure Injection** | FAIL_CLOSED behaviors | Chaos testing framework |
| **Concurrency** | Race conditions, limits | Stress test harness |
| **End-to-End** | Full auth → dispatch → result | Synthetic workflow |
| **Security** | Crypto, replay, FAIL_CLOSED | Red team / fuzzing |

### 9.2 Synthetic Test Identities

```cpp
// Pre-defined test principals for deterministic testing
namespace test {
    constexpr PrincipalId OPERATOR_PRINCIPAL = UUID::from_string("00000000-0000-0000-0000-000000000001");
    constexpr PrincipalId LAWGIC_PRINCIPAL = UUID::from_string("00000000-0000-0000-0000-000000000002");
    constexpr PrincipalId JUDGE_PRINCIPAL = UUID::from_string("00000000-0000-0000-0000-000000000003");
    constexpr PrincipalId TEST_PRINCIPAL = UUID::from_string("00000000-0000-0000-0000-000000000004");
}
```

---

## 10. CONFIGURATION

### 10.1 CAH Configuration Schema

```yaml
cah:
  hub_id: "cah-primary"
  
  # Resource bounds
  max_concurrent_requests: 10000
  max_event_queue: 100000
  request_ttl_seconds: 86400        # 24h
  correlation_ttl_seconds: 259200   # 72h
  
  # Security
  audit_key_path: "/etc/cah/audit.key"
  enable_audit_integrity: true
  
  # Timeouts
  approval_timeout_minutes: 30
  execution_timeout_seconds: 600
  
  # Adapters
  adapters:
    lawgic:
      socket_path: "/var/run/sovereign/room2.sock"
      timeout_ms: 5000
    judge_bridge:
      socket_path: "/tmp/sovereign/judge_python.sock"
      timeout_ms: 10000
    erm_bridge:
      socket_path: "/tmp/sovereign/erm_python.sock"
      timeout_ms: 10000
    green_light_trigger:
      in_process: true
    buzzkill:
      in_process: true
    monitus_proof_engine:
      socket_path: "/tmp/monitus/proof_engine.sock"
      timeout_ms: 5000
    executor_node:
      in_process: true
    room0_apex:
      socket_path: "/var/run/sovereign/room0.sock"
    dashboard:
      http_port: 8080
      unix_socket: "/tmp/cah/dashboard.sock"
    operator_shell:
      ipc_socket: "/tmp/operator_shell_ipc.sock"
      
  # Worker pool
  worker_threads: 0  # 0 = auto (CPU cores)
  
  # Logging
  log_level: "INFO"
  audit_log_path: "/var/log/cah/audit.log"
```

---

## 11. IMPLEMENTATION ROADMAP

### Phase 1: Core Contracts & Skeleton (Week 1-2)
- [ ] Define all interface contracts (IDL/header files)
- [ ] Implement CAH Core skeleton (lifecycle, config, adapter registry)
- [ ] Implement Correlation Engine (event ingestion, timeline, integrity)
- [ ] Implement State Tracker (auth/command/execution state machines)
- [ ] Implement Audit Log (append, verify, seal)
- [ ] Unit tests for all core modules

### Phase 2: Coordination Modules (Week 2-3)
- [ ] Authorization Coordinator (workflow orchestration)
- [ ] Command Registry (registration, validation, nonce)
- [ ] Execution Coordinator (dispatch, lifecycle, operator controls)
- [ ] Operator Interface (approval queue, emergency halt)
- [ ] Integration tests for coordination modules

### Phase 3: Adapter Implementations (Week 3-5)
- [ ] LawGic Adapter (Unix socket, auth decision protocol)
- [ ] JudgeBridge Adapter (Unix socket, 3FA ruling)
- [ ] ERMBridge Adapter (Unix socket, evidence scoring, FAIL-CLOSED)
- [ ] GreenLightTrigger Adapter (callbacks, validation)
- [ ] Buzzkill Adapter (execution dispatch)
- [ ] MonitusProofEngine Adapter (D3, gRPC/socket)
- [ ] ExecutorNode Adapter (D3, HMAC-SHA256 verification)
- [ ] Room 0 Adapter (Unix socket)
- [ ] Dashboard Adapter (HTTP + Unix socket)
- [ ] Operator Shell Adapter (IPC)
- [ ] Integration tests for each adapter

### Phase 4: End-to-End Integration (Week 5-6)
- [ ] Wire all adapters into CAH Core
- [ ] Implement Authorization Coordinator workflow
- [ ] Implement Command Registry + Execution Coordinator
- [ ] Implement Operator Interface
- [ ] Synthetic end-to-end test (full auth → dispatch → result)
- [ ] Failure injection tests (all FAIL_CLOSED scenarios)
- [ ] Concurrency/stress tests

### Phase 5: Verification & Handoff (Week 6-7)
- [ ] Security test suite (crypto, replay, FAIL_CLOSED)
- [ ] Chaos testing (hub restart, transport loss, authority loss)
- [ ] Performance benchmarks
- [ ] Evidence documentation (all 8 levels)
- [ ] Founder Handoff Report

---

## 12. CONCLUSION

This architecture specifies the Central Arbitrator Hub as a **coordination infrastructure** with:

- **Explicit authority boundaries** (CAH never authorizes)
- **Fail-closed behavior** (mandatory, tested)
- **Evidence-led coordination** (every decision traceable)
- **Modular adapters** (each external system behind explicit interface)
- **Integrity-protected audit** (tamper-evident chain)
- **Operator ultimate authority** (approval queue, emergency halt)

**Next Step**: Founder review of this architecture and Authority Boundary document before Phase 2 implementation begins.

---

**Document Complete**: W4_P1_002_CAH_ARCHITECTURE.md
**Classification**: FOUNDER EYES ONLY
**Status**: PROPOSED — Phase 1: Hub Core and Interface Contracts
**Authority**: Founder — Sole Final Architectural Decision-Maker