# W4_P1_002_CAH_INTERFACE_CONTRACTS.md
## Central Arbitrator Hub — Interface Contracts Specification

**Mission**: W4-P1-002 — Central Arbitrator Hub Implementation
**Document ID**: W4-P1-002-CAH-INTERFACES
**Classification**: Founder-Controlled Architecture Implementation
**Authority**: Founder — Sole Final Architectural Decision-Maker
**Date**: 2026-12-04
**Status**: PROPOSED — Phase 1: Hub Core and Interface Contracts
**Classification**: FOUNDER EYES ONLY

---

## 1. CONTRACT PURPOSE

Define the **exact interface contracts** between the Central Arbitrator Hub (CAH) and all external systems. Each contract specifies:

- **Method signatures** with exact parameter/return types
- **Preconditions** (what must be true before call)
- **Postconditions** (what is guaranteed after call)
- **Error semantics** (failure modes, FAIL_CLOSED behaviors)
- **Authority boundaries** (who decides what)
- **Security requirements** (authentication, encryption, replay protection)

These contracts are **binding** — implementations must conform exactly. Changes require Founder approval.

---

## 2. COMMON TYPES & CONVENTIONS

### 2.1 Result Type (All Fallible Operations)

```cpp
template<typename T>
class Result {
public:
    // Success construction
    static Result<T> ok(T value);
    
    // Error construction
    static Result<T> err(ErrorCode code, std::string message);
    static Result<T> err(ErrorCode code, std::string message, std::exception_ptr cause);
    
    // Query
    bool is_ok() const;
    bool is_err() const;
    
    // Access (precondition: is_ok())
    T& value();
    const T& value() const;
    
    // Error access (precondition: is_err())
    ErrorCode error_code() const;
    const std::string& error_message() const;
    std::exception_ptr error_cause() const;
    
    // Monadic operations
    template<typename F>
    auto and_then(F&& f) -> Result<decltype(f(std::declval<T>()))>;
    
    template<typename F>
    auto or_else(F&& f) -> Result<T>;
};
```

**Standard Error Codes**:

| Code | Meaning | FAIL_CLOSED? |
|------|---------|--------------|
| `OK` | Success | No |
| `INVALID_ARGUMENT` | Invalid input parameters | Yes (reject request) |
| `UNAUTHORIZED` | Missing/invalid credentials | Yes |
| `FORBIDDEN` | Insufficient authority | Yes |
| `NOT_FOUND` | Resource not found | Yes |
| `ALREADY_EXISTS` | Duplicate resource | Yes |
| `RESOURCE_EXHAUSTED` | Quota/limit exceeded | Yes |
| `FAILED_PRECONDITION` | Precondition failed | Yes |
| `ABORTED` | Operation aborted (conflict) | Yes |
| `INTERNAL` | Internal system error | Yes |
| `UNAVAILABLE` | Service unavailable | **Yes (FAIL_CLOSED)** |
| `DEADLINE_EXCEEDED` | Timeout | **Yes (FAIL_CLOSED)** |
| `FAILED_CLOSED` | Explicit fail-closed | **Yes** |

### 2.2 Identifier Types (All UUID v4)

```cpp
// All identifiers are UUID v4 (128-bit, cryptographically random)
// Type-safe wrappers prevent mixing
struct CorrelationId { UUID value; };
struct CausationId { UUID value; };
struct RequestId { UUID value; };
struct CommandId { UUID value; };
struct ExecutionId { UUID value; };
struct SessionId { UUID value; };
struct ApprovalId { UUID value; };
struct EventId { UUID value; };
struct EntryId { UUID value; };
struct WarrantId { UUID value; };
struct GreenLightId { UUID value; };
struct PrincipalId { UUID value; };
struct OperatorId { UUID value; };
struct SessionId { UUID value; };
struct ApprovalId { UUID value; };
struct EvidenceHash { std::array<uint8_t, 32> value; }; // SHA-256
struct IntegrityHash { std::array<uint8_t, 32> value; }; // HMAC-SHA256
struct JudgeSignature { std::array<uint8_t, 32> value; }; // HMAC-SHA256
struct NonceValue { std::array<uint8_t, 16> value; }; // 128-bit random
```

### 2.3 Time & Duration

```cpp
using Timestamp = int64_t;  // Milliseconds since Unix epoch (UTC)
using Duration = int64_t;   // Milliseconds

struct TimeBounds {
    Timestamp not_before;    // Earliest valid time (0 = no limit)
    Timestamp expires_at;    // Hard expiry (0 = no limit)
    Duration ttl;            // Time-to-live from issuance
};
```

---

## 3. ADAPTER INTERFACE CONTRACTS

### 3.1 LawGic Adapter — Authorization Authority

**Transport**: Unix Domain Socket (`/var/run/sovereign/room2.sock`)
**Protocol**: JSON over framed messages with HMAC-SHA256 per message
**Authentication**: Mutual HMAC-SHA256 (shared LawGic master key)

#### 3.1.1 Request Authorization

```cpp
// CAH → LawGic
struct AuthorizationRequest {
    RequestId request_id;
    CorrelationId correlation_id;
    PrincipalId principal;
    Action action;                    // Enum: EXECUTE_MISSION, DEPLOY_FOUNDATION, etc.
    TargetSpec target;                // Room, sector, zone, token, asset
    EvidenceBundle evidence;          // UNDISPUTED + FLEX + raw evidence
    TimeBounds bounds;
    bool requires_operator_approval;  // From policy
    
    // Serialization: canonical JSON (sorted keys, no whitespace)
};

// LawGic → CAH
struct AuthorizationDecision {
    RequestId request_id;
    Decision decision;                // GRANTED, DENIED, PENDING_OPERATOR
    
    // If GRANTED:
    std::optional<WarrantId> warrant_id;
    std::optional<GreenLightId> green_light_id;
    std::optional<JudgeSignature> judge_signature;  // HMAC-SHA256 over decision
    std::optional<Timestamp> expires_at;
    
    // If DENIED or PENDING_OPERATOR:
    std::optional<RejectionReason> reason;
    
    Timestamp decided_at;
};
```

**Preconditions**:
- CAH has valid LawGic session (mutual auth established)
- Request structure valid (validated by CAH before send)
- Evidence bundle contains UNDISPUTED + FLEX (3FA complete)

**Postconditions**:
- If `GRANTED`: warrant_id, green_light_id, judge_signature present and valid
- If `DENIED`: reason present
- If `PENDING_OPERATOR`: reason indicates operator approval required
- Judge signature verifies against LawGic public key

**FAIL_CLOSED Scenarios**:
| Scenario | Response |
|----------|----------|
| LawGic socket disconnected | `UNAVAILABLE` → FAIL_CLOSED |
| LawGic returns malformed response | `INTERNAL` → FAIL_CLOSED |
| Judge signature verification fails | `FAILED_PRECONDITION` → FAIL_CLOSED |
| Request TTL expired | `DEADLINE_EXCEEDED` → FAIL_CLOSED |

#### 3.1.2 Revoke Authorization

```cpp
// CAH → LawGic
struct RevocationRequest {
    WarrantId warrant_id;
    RevocationReason reason;  // OPERATOR_REVOKE, EVIDENCE_INVALIDATED, POLICY_CHANGE, etc.
    OperatorId revoked_by;    // Operator or LawGic internal
};

// LawGic → CAH
struct RevocationResponse {
    WarrantId warrant_id;
    bool success;
    Timestamp revoked_at;
};
```

**FAIL_CLOSED**: Any failure → `UNAVAILABLE` → CAH treats as revocation failed, logs alert

---

### 3.2 JudgeBridge Adapter — 3FA Arbitration

**Transport**: Unix Domain Socket (`/tmp/sovereign/judge_python.sock`)
**Protocol**: JSON over framed messages with HMAC-SHA256 per message
**Authentication**: Shared Judge secret key (rotated via env var)

#### 3.2.1 Request Ruling

```cpp
// CAH → JudgeBridge
struct RulingRequest {
    SessionId session_id;
    UndisputedToken undisputed;   // 32-byte hardware-bound identity
    FlexToken flex;               // 2-factor room-to-room token
    Timestamp requested_at;
    CorrelationId correlation_id; // For audit trail
};

// JudgeBridge → CAH
struct JudgeRuling {
    SessionId session_id;
    bool coin_verified;           // UNDISPUTED valid
    bool flex_verified;           // FLEX HMAC valid + factor_one + factor_two
    std::string signature;        // HMAC-SHA256(secret, ruling_data) from Python Judge
    Timestamp issued_at;
    bool factors_complete;        // coin_verified && flex_verified
};
```

**Preconditions**:
- JudgeBridge socket connected
- UNDISPUTED token from Room 0 (hardware-bound)
- FLEX token from Room 3/4 (Room 3/4 minted)
- Session ID unique per 3FA attempt

**Postconditions**:
- If `factors_complete == true`: both verifications passed, signature valid
- If `factors_complete == false`: at least one factor failed, signature valid
- Signature verifies against current Judge secret key

**FAIL_CLOSED Scenarios**:
| Scenario | Response |
|----------|----------|
| JudgeBridge socket disconnected | `UNAVAILABLE` → FAIL_CLOSED |
| Python Judge TEST_MODE enabled | `FAILED_PRECONDITION` → FAIL_CLOSED (reject) |
| Hardcoded Judge key detected | `FAILED_PRECONDITION` → FAIL_CLOSED |
| Signature verification fails | `FAILED_PRECONDITION` → FAIL_CLOSED |
| Socket permissions != 0600 | `FAILED_PRECONDITION` → FAIL_CLOSED |

---

### 3.3 ERMBridge Adapter — Evidence Scoring

**Transport**: Unix Domain Socket (`/tmp/sovereign/erm_python.sock`)
**Protocol**: JSON over framed messages with HMAC-SHA256 per message
**Authentication**: Shared ERM secret key

#### 3.3.1 Score Evidence

```cpp
// CAH → ERMBridge
struct EvidenceRequest {
    SessionId session_id;
    TargetId target_id;
    EvidenceItems items;          // Structured evidence (logs, metrics, anomalies)
    Timestamp submitted_at;
    CorrelationId correlation_id;
};

// ERMBridge → CAH
struct EvidenceScore {
    SessionId session_id;
    double score;                 // 0.0 - 1.0 (cumulative)
    bool passed;                  // score >= 0.75
    EvidenceHash evidence_hash;   // SHA-256 of canonical evidence bundle
    Timestamp scored_at;
    std::string details;          // Scoring breakdown (optional)
};
```

**Preconditions**:
- ERMBridge socket connected
- Evidence items structured per schema
- Session ID matches 3FA session

**Postconditions**:
- If `passed == true`: `score >= 0.75`, evidence_hash valid
- If `passed == false`: `score < 0.75` OR ERM unreachable
- **CRITICAL**: If ERM unreachable → `score = 0.0`, `passed = false` (FAIL-CLOSED)

**FAIL_CLOSED Scenarios**:
| Scenario | Response |
|----------|----------|
| ERMBridge socket disconnected | `UNAVAILABLE` → return `{score: 0.0, passed: false}` |
| Python ERM returns error | `INTERNAL` → return `{score: 0.0, passed: false}` |
| Mock fallback detected | `FAILED_PRECONDITION` → return `{score: 0.0, passed: false}` |
| Score returned > 1.0 or < 0.0 | `FAILED_PRECONDITION` → clamp + FAIL_CLOSED |

---

### 3.4 GreenLightTrigger Adapter — Broadcast Authority

**Transport**: In-process (function calls) or Unix socket
**Authentication**: None (trusted component within CAH process)

#### 3.4.1 Callbacks (LawGic → GLTrigger → CAH)

```cpp
// LawGic → GLTrigger (called by LawGic adapter after decision)
void on_green_light_issued(
    const GreenLightId& gl_id,
    const WarrantId& warrant_id,
    const Action& action,
    const JudgeSignature& signature,
    Timestamp issued_at
);

void on_warrant_issued(
    const WarrantId& warrant_id,
    const TargetSpec& target,
    const JudgeSignature& signature,
    Timestamp issued_at
);
```

**Preconditions**:
- Called only by LawGic adapter after GRANTED decision
- Judge signature valid (verified by LawGic adapter)

**Postconditions**:
- CAH receives callback, updates authorization state
- GL/Warrant broadcast to all rooms via UnixRelay (handled by GLTrigger)

#### 3.4.2 Validation (CAH → GLTrigger)

```cpp
// CAH → GLTrigger: Validate incoming GL/Warrant
bool validate_green_light(const GreenLight& gl);  // Returns true if valid
bool validate_warrant(const Warrant& warrant);    // Returns true if valid

struct GreenLight {
    GreenLightId gl_id;
    WarrantId warrant_id;
    Action action;
    JudgeSignature judge_signature;
    Timestamp issued_at;
    Timestamp expires_at;    // 5 minutes from issuance
    std::string payload;     // Canonical JSON for signature
};

struct Warrant {
    WarrantId warrant_id;
    TargetSpec target;
    std::string crime;
    EvidenceHash evidence_hash;
    JudgeSignature judge_signature;
    Timestamp issued_at;
    Timestamp expires_at;    // 24 hours from issuance
    std::string payload;     // Canonical JSON for signature
};
```

**Validation Logic** (MUST implement exactly):
1. Structural validity (all fields present, non-empty)
2. `issued_at <= now <= expires_at`
3. Judge signature verified: `HMAC-SHA256(lawgic_key, payload) == judge_signature`
4. For GL: `has_warrant(warrant_id)` in local map
4. Warrant not revoked, not expired
5. GL not revoked

**FAIL_CLOSED**: Any validation failure → return `false`

---

### 3.5 Buzzkill Adapter — Enforcement Execution

**Transport**: In-process (function calls)
**Authentication**: None (trusted component)

#### 3.5.1 Execute Enforcement

```cpp
// CAH → Buzzkill
struct ExecutionRequest {
    CorrelationId correlation_id;
    TargetId target_id;
    EnforcementMode mode;     // ADVISE, REPRIMAND, SUSPEND, STRIKE, STUN, ZAP, NUKE
    WarrantId warrant_id;
    GreenLightId green_light_id;
    std::string reason;
    Timestamp requested_at;
    TimeBounds bounds;
    NonceValue nonce;         // Replay protection
};

// Buzzkill → CAH
struct ExecutionResult {
    CorrelationId correlation_id;
    bool success;
    EnforcementAction action_taken;  // What actually happened
    Timestamp executed_at;
    EvidenceReference evidence_ref;  // For audit
    std::string details;            // Human-readable result
};
```

**Preconditions**:
- Valid warrant_id + green_light_id (verified by CAH before call)
- Nonce not previously used (checked by CAH via PredatorGate nonce store)
- Target exists in ERM with valid warrant+GL

**Postconditions**:
- If `success == true`: action executed, evidence_ref recorded
- If `success == false`: reason in details, no partial execution

**FAIL_CLOSED Scenarios**:
| Scenario | Response |
|----------|----------|
| Warrant not in ERM | `FAILED_PRECONDITION` → execution rejected |
| Green Light not in ERM | `FAILED_PRECONDITION` → execution rejected |
| Nonce already used | `ALREADY_EXISTS` → replay rejected |
| Target not found | `NOT_FOUND` → execution rejected |

---

### 3.6 PredatorGate Adapter — Security Gate

**Transport**: In-process (function calls)
**Authentication**: None (trusted component)

#### 3.6.1 Token Validation

```cpp
// CAH → PredatorGate
enum class TokenType { UNDISPUTED, FLEX, PREDATOR_GATE };

struct ValidationRequest {
    TokenType type;
    std::vector<uint8_t> token;   // Raw token bytes
    RoomId room_id;               // Target room
    Timestamp now_ms;
    NonceValue nonce;             // For replay protection
};

// PredatorGate → CAH
enum class ValidationResult {
    PASS,                         // Token valid, HMAC verified, not expired, not revoked
    FAIL_INVALID_TOKEN,           // Token not found or malformed
    FAIL_HMAC_MISMATCH,           // HMAC verification failed
    FAIL_EXPIRED,                 // Token past expiry/hard_expiry
    FAIL_REVOKED,                 // Token explicitly revoked
    FAIL_EXHAUSTED,               // Max uses reached (Tank Token)
    FAIL_REPLAY,                  // Nonce already consumed
    FAIL_SCOPE_VIOLATION,         // Token scope doesn't match request
    FAIL_UNAVAILABLE              // PredatorGate internal error
};

struct ValidationResponse {
    ValidationResult result;
    std::optional<TokenMetadata> metadata;  // If PASS: scope, expiry, remaining_uses
    std::string details;
};
```

**Preconditions**:
- PredatorGate initialized with master secret (no PLACEHOLDER)
- Nonce store operational

**FAIL_CLOSED**: Any internal error → `FAIL_UNAVAILABLE` → treated as validation failure

---

### 3.7 MonitusProofEngine Adapter (D3)

**Transport**: Unix socket or gRPC to D3 Triage_Monitus-
**Authentication**: Mutual TLS + HMAC per message

```cpp
class MonitusProofEngineAdapter {
public:
    virtual Result<VectorA> generate_vector_a(
        const FlowCycle& cycle, 
        const Sector& sector, 
        const Entropy& entropy
    ) = 0;
    
    virtual Result<VectorB> generate_vector_b(
        const FlowCycle& cycle, 
        const Sector& sector, 
        const Challenge& challenge
    ) = 0;
    
    virtual Result<ProofSignature> generate_proof_signature(
        const VectorA& vec_a, 
        const VectorB& vec_b, 
        const FlowCycle& cycle
    ) = 0;
    
    virtual Result<KeyMaterial> generate_key(const Sector& sector) = 0;
    
    virtual Result<CryptoProof> generate_proof(
        const Sector& sector, 
        const HealthStatus& health, 
        const Alert& alert
    ) = 0;
    
    virtual Result<MonitusAlert> issue_alert(
        const AlertLevel& level, 
        const Source& source, 
        const EventCode& code, 
        const Message& msg
    ) = 0;
};
```

**Critical**: All HMAC operations **must use HMAC-SHA256** (OpenSSL EVP_MAC). NO XOR.

---

### 3.8 ExecutorNode Adapter (D3)

**Transport**: In-process (D3 linked) or Unix socket
**Authentication**: None (trusted component)

```cpp
class ExecutorNodeAdapter {
public:
    // CRITICAL: Must use HMAC-SHA256, NOT XOR
    virtual Result<ExecutionStatus> execute_order_bound(
        const ExecutorCommand& command,
        const VectorA& witness_a,
        const VectorB& witness_b
    ) = 0;
    
    // HMAC-SHA256 verification (NOT XOR)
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

**CRITICAL REQUIREMENT**: `verify_proof_signature` **MUST** use HMAC-SHA256 matching MonitusProofEngine. The historical XOR implementation is **PROHIBITED**.

---

### 3.9 Room 0 Apex Adapter (D1)

**Transport**: Unix Domain Socket (`/var/run/sovereign/room0.sock`)
**Protocol**: JSON+HMAC over framed messages

```cpp
class Room0Adapter {
public:
    // Key management
    virtual Result<FlexToken> get_flex_token(const RoomId& room) = 0;
    virtual Result<void> issue_key(const RoomId& room, const KeyMaterial& key) = 0;
    virtual Result<bool> validate_key(const RoomId& room, const KeyMaterial& key) = 0;
    virtual Result<void> revoke_key(const RoomId& room) = 0;
    
    // Federal operations
    virtual Result<void> federal_predator_cross(const RoomId& target_room) = 0;
    virtual Result<void> federal_predator_sweep_all() = 0;
    
    // War mode
    virtual Result<void> activate_war_mode(const WarModeReason& reason) = 0;
    virtual Result<void> deactivate_war_mode() = 0;
    virtual bool is_war_mode() = 0;
    
    // Federal warrants
    virtual Result<FederalWarrant> issue_federal_warrant(
        const TargetRoom& target,
        const Intel& intel,
        const WarrantLevel& level,
        bool needs_commander
    ) = 0;
    
    // SOC
    virtual Result<void> soc_report(const Intel& intel, const AlertLevel& level) = 0;
    virtual Result<SOCStatus> get_soc() = 0;
    
    // AV IN/OUT
    virtual Result<void> av_in_receive(const AVEvent& event) = 0;
    virtual Result<void> av_out_swarm(const TriggeredRoom& room) = 0;
};
```

---

### 3.10 Dashboard Adapter (D5 — Operator Interface)

**Transport**: HTTP/REST + Unix socket (`/tmp/cah/dashboard.sock`)
**Authentication**: Mutual HMAC per request (shared dashboard key)

```cpp
class DashboardAdapter {
public:
    // Operator approval queue
    virtual Result<void> queue_approval(const ApprovalRequest& req) = 0;
    
    virtual Result<ApprovalDecision> submit_decision(
        const ApprovalId& approval_id,
        Decision decision,        // APPROVED / DENIED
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
    
    // Status queries
    virtual Result<std::vector<ApprovalRequest>> get_pending_approvals() = 0;
    virtual Result<EmergencyStatus> get_emergency_status() = 0;
    
    // Governance state sync
    virtual Result<void> sync_governance_state(const GovernanceState& state) = 0;
};
```

**ApprovalRequest**:
```cpp
struct ApprovalRequest {
    ApprovalId approval_id;
    CorrelationId correlation_id;
    RequestId request_id;
    Action action;
    PrincipalId principal;
    TargetSpec target;
    AuthorizationBundle auth;      // GL + Warrant + JudgeSig
    EvidenceBundle evidence;
    TimeBounds bounds;             // Approval timeout (default 30 min)
    std::string description;       // Human-readable
};
```

**ApprovalDecision**:
```cpp
struct ApprovalDecision {
    ApprovalId approval_id;
    Decision decision;        // APPROVED / DENIED
    OperatorId operator_id;
    Timestamp decided_at;
    std::string reason;
};
```

---

## 4. INTERNAL CAH CONTRACTS

### 4.1 Authorization Coordinator

```cpp
class IAuthCoordinator {
public:
    virtual Result<AuthOutcome> process_authorization_request(
        const AuthRequest& request
    ) = 0;
    
    // Callbacks from adapters
    virtual void on_judge_ruling(const RequestId& req_id, const JudgeRuling& ruling) = 0;
    virtual void on_lawgic_decision(const RequestId& req_id, const AuthorizationDecision& decision) = 0;
    virtual void on_evidence_scored(const RequestId& req_id, const EvidenceScore& score) = 0;
    virtual void on_operator_decision(const RequestId& req_id, const ApprovalDecision& decision) = 0;
    virtual void on_authorization_revoked(const AuthorizationId& auth_id) = 0;
};
```

### 4.2 Command Registry

```cpp
class ICommandRegistry {
public:
    virtual Result<CommandId> register_command(const Command& cmd) = 0;
    virtual Result<ValidationResult> validate_command(const CommandId& cmd_id) = 0;
    virtual Result<void> transition_state(const CommandId& cmd_id, LifecycleState state) = 0;
    virtual Result<bool> check_nonce(const NonceValue& nonce) = 0;
    virtual Result<void> mark_nonce_used(const NonceValue& nonce) = 0;
    virtual Result<Command> get_command(const CommandId& cmd_id) = 0;
};
```

### 4.3 Execution Coordinator

```cpp
class IExecutionCoordinator {
public:
    virtual Result<DispatchResult> dispatch(const DispatchRequest& req) = 0;
    virtual Result<void> on_execution_started(const ExecutionId& exec_id) = 0;
    virtual Result<void> on_execution_completed(const ExecutionId& exec_id, const ExecutionResult& result) = 0;
    virtual Result<void> on_execution_failed(const ExecutionId& exec_id, const FailureReason& reason) = 0;
    virtual Result<void> cancel_execution(const ExecutionId& exec_id) = 0;
    virtual Result<void> emergency_halt(const CorrelationId& corr_id) = 0;
};
```

### 4.4 Correlation Engine

```cpp
class ICorrelationEngine {
public:
    virtual Result<void> ingest_event(const CorrelationEvent& event) = 0;
    virtual Result<Timeline> reconstruct(const CorrelationId& corr_id) = 0;
    virtual Result<bool> verify_integrity(const CorrelationId& corr_id) = 0;
    virtual Result<void> seal(const CorrelationId& corr_id) = 0;
};
```

### 4.5 Audit Log

```cpp
class IAuditLog {
public:
    virtual Result<void> append(const AuditEntry& entry) = 0;
    virtual Result<bool> verify_chain(EntryId start, EntryId end) = 0;
    virtual Result<std::vector<AuditEntry>> query(const CorrelationId& corr_id) = 0;
    virtual Result<void> seal_range(EntryId start, EntryId end) = 0;
};
```

---

## 5. MESSAGE SERIALIZATION

### 5.1 Canonical JSON Rules

All JSON messages **must** use canonical form:
- Keys sorted lexicographically (UTF-8)
- No whitespace (compact)
- Numbers: no trailing zeros, no leading zeros (except 0)
- Strings: UTF-8, escaped per RFC 8259
- Arrays: elements in order
- Null: explicit `null`
- No trailing commas

### 5.2 Framing Protocol (Unix Sockets)

```
[4-byte length (big-endian)][JSON payload][32-byte HMAC-SHA256]
```

- Length: uint32_t big-endian, payload length only
- HMAC: HMAC-SHA256(session_key, length || payload)
- Session key: derived from shared master via HKDF-SHA256

### 5.3 HTTP Transport (Dashboard/Operator)

- REST over HTTP/1.1 or HTTP/2
- HMAC-SHA256 in `X-CAH-Signature` header
- `X-CAH-Timestamp`: Unix ms (prevents replay > 5 min)
- `X-CAH-Nonce`: 16-byte hex (replay protection)

---

## 6. VERSIONING & COMPATIBILITY

### 6.1 Schema Versioning

All messages include `schema_version` field (semver: MAJOR.MINOR.PATCH).

| Change Type | Version Bump | Compatibility |
|-------------|--------------|---------------|
| Add optional field | PATCH | Forward/backward compatible |
| Add new enum value | MINOR | Forward compatible |
| Remove field | MAJOR | Breaking |
| Change field type | MAJOR | Breaking |
| Change validation rules | MINOR/MAJOR | Depends |

### 6.2 Adapter Version Negotiation

On connection, adapters exchange:
```
HELLO { hub_id, protocol_version, supported_schemas[] }
```

Highest common schema version used.

---

## 7. TESTING CONTRACTS

### 7.1 Contract Tests (Per Adapter)

Each adapter **must** pass:

| Test | Description |
|------|-------------|
| `test_valid_request_success` | Valid input → expected output |
| `test_invalid_argument` | Invalid input → `INVALID_ARGUMENT` |
| `test_unavailable` | Service down → `UNAVAILABLE` (FAIL_CLOSED) |
| `test_timeout` | Slow response → `DEADLINE_EXCEEDED` (FAIL_CLOSED) |
| `test_malformed_response` | Invalid JSON → `INTERNAL` (FAIL_CLOSED) |
| `test_auth_failure` | Bad HMAC → `UNAUTHORIZED` (FAIL_CLOSED) |
| `test_replay_attack` | Duplicate nonce → `ALREADY_EXISTS` (FAIL_CLOSED) |
| `test_concurrent_requests` | N parallel → all succeed/fail correctly |
| `test_state_transitions` | All valid state transitions work |
| `test_invalid_transitions` | Invalid transitions → rejected |

### 7.2 Integration Contract Tests

| Test | Description |
|------|-------------|
| `test_full_auth_flow` | Request → 3FA → LawGic → GL → Dispatch → Result |
| `test_denied_flow` | Request → 3FA → LawGic DENIED → REJECTED |
| `test_operator_approval` | Request → Operator APPROVED → Dispatch |
| `test_operator_denial` | Request → Operator DENIED → REJECTED |
| `test_emergency_halt` | Dispatch → Operator HALT → Execution cancelled |
| `test_authorization_revocation` | Active auth → Revoke → Future dispatches blocked |
| `test_failed_closed_lawgic_down` | LawGic down → all requests FAIL_CLOSED |
| `test_failed_closed_judge_down` | Judge down → 3FA FAIL_CLOSED |
| `test_failed_closed_erm_down` | ERM down → evidence FAIL_CLOSED |
| `test_replay_protection` | Duplicate request → rejected |

---

## 8. CONTRACT COMPLIANCE

### 8.1 Verification Checklist

| Contract | Implemented | Tested | Verified |
|----------|-------------|--------|----------|
| LawGic Adapter | ⏳ | ⏳ | ⏳ |
| JudgeBridge Adapter | ⏳ | ⏳ | ⏳ |
| ERMBridge Adapter | ⏳ | ⏳ | ⏳ |
| GLTrigger Adapter | ⏳ | ⏳ | ⏳ |
| Buzzkill Adapter | ⏳ | ⏳ | ⏳ |
| PredatorGate Adapter | ⏳ | ⏳ | ⏳ |
| Monitus Adapter | ⏳ | ⏳ | ⏳ |
| ExecutorNode Adapter | ⏳ | ⏳ | ⏳ |
| Room 0 Adapter | ⏳ | ⏳ | ⏳ |
| Dashboard Adapter | ⏳ | ⏳ | ⏳ |
| Internal Contracts | ⏳ | ⏳ | ⏳ |

### 8.2 Compliance Criteria

**An interface is COMPLIANT when**:
1. All methods implemented with exact signatures
2. All preconditions validated, documented
3. All postconditions guaranteed, documented
4. All FAIL_CLOSED behaviors implemented and tested
5. All error codes match specification
6. Serialization follows canonical rules
7. Transport security implemented (HMAC, replay protection)
8. Contract tests pass (100% pass rate required)

---

## 9. CONCLUSION

These interface contracts define the **exact boundaries** between the CAH and all external systems. They enforce:

- **Authority preservation** (CAH never authorizes)
- **Fail-closed behavior** (mandatory, tested)
- **Evidence-led coordination** (every decision traceable)
- **Integrity protection** (HMAC, canonical serialization, replay protection)
- **Explicit authority boundaries** (who decides what)

**All implementations must conform exactly**. Deviations require Founder approval via Architecture Decision Record.

---

**Document Complete**: W4_P1_002_CAH_INTERFACE_CONTRACTS.md
**Classification**: FOUNDER EYES ONLY
**Status**: PROPOSED — Phase 1: Hub Core and Interface Contracts
**Authority**: Founder — Sole Final Architectural Decision-Maker