# W4_P1_002_W3_CAH_PROPOSED_INTERFACE_CONTRACTS.md
## Central Arbitrator Hub — Proposed Interface Contracts

**Mission**: W4-P1-002-W3-CAH-RECON — Central Arbitrator Hub Reconnaissance & Correction  
**Document ID**: W4-P1-002-W3-CAH-IFACE-001  
**Classification**: Founder-Authorized Read-Only Reconnaissance  
**Authority**: Founder — Sole Final Architectural Decision-Maker  
**Date**: 2026-12-06  
**Status**: PROPOSED — Gate B Correction Artifact  
**Classification**: FOUNDER EYES ONLY

---

## 1. PURPOSE

This document defines proposed interface contracts for the Central Arbitrator Hub (CAH) adapter layer. These are PROPOSED contracts — no implementation has begun. All contracts must be reviewed and approved by the Founder before implementation.

---

## 2. CONTRACT DESIGN PRINCIPLES

| Principle | Rule |
|-----------|------|
| **Authorization preservation** | Adapters validate; they do not authorize |
| **Fail-closed by default** | Any adapter failure → denial |
| **No authorization elevation** | Adapters cannot elevate permissions |
| **Cryptographic binding** | All inter-adapter communication uses HMAC-SHA256 |
| **Nonce replay protection** | All requests include single-use nonces |
| **Time-bounded** | All requests include expiration timestamps |

---

## 3. ADAPTER INTERFACE CONTRACTS

### 3.1 LawGic Adapter (D1 → CAH)

```cpp
// CAH → LawGic: Request authorization
struct AuthorizationRequest {
    CorrelationId correlation_id;
    RequestId request_id;
    PrincipalId principal;
    Action action;
    TargetSpec target;
    EvidenceBundle evidence;
    TimeBounds bounds;
    NonceValue nonce;
};

// LawGic → CAH: Authorization decision
struct AuthorizationDecision {
    Decision decision;           // GRANTED, DENIED, PENDING_OPERATOR
    std::optional<WarrantId> warrant_id;
    std::optional<GreenLightId> green_light_id;
    std::optional<JudgeSignature> lawgic_signature;  // HMAC-SHA256
    Timestamp expires_at;
    std::optional<RejectionReason> reason;
};

// Preconditions:
// - LawGic socket connected and authenticated
// - Request structure validated by CAH
// - Evidence bundle contains UNDISPUTED + FLEX tokens

// Postconditions:
// - If GRANTED: warrant_id, green_light_id, judge_signature present
// - If DENIED: reason present
// - Judge signature verifies against LawGic public key
// - FAIL_CLOSED: any failure → DENIED
```

### 3.2 JudgeBridge Adapter (D1 → CAH)

```cpp
// CAH → JudgeBridge: Request 3FA ruling
struct RulingRequest {
    SessionId session_id;
    UndisputedToken undisputed;
    FlexToken flex;
    Timestamp requested_at;
    CorrelationId correlation_id;
    NonceValue nonce;
};

// JudgeBridge → CAH: Judge ruling
struct JudgeRuling {
    SessionId session_id;
    bool coin_verified;
    bool flex_verified;
    bool factors_complete;
    std::string signature;  // HMAC-SHA256 from Python Judge
    Timestamp issued_at;
};

// Preconditions:
// - JudgeBridge socket connected and authenticated
// - UNDISPUTED token from Room 0 (hardware-bound)
// - FLEX token from Room 3/4 (minted)
// - Session ID unique per 3FA attempt

// Postconditions:
// - If factors_complete == true: both verifications passed, signature valid
// - If factors_complete == false: at least one factor failed
// - Signature verifies against current Judge secret key
// - FAIL_CLOSED: any failure → factors_complete=false
```

### 3.3 ERMBridge Adapter (D1 → CAH)

```cpp
// CAH → ERMBridge: Score evidence
struct EvidenceRequest {
    SessionId session_id;
    TargetId target_id;
    EvidenceItems items;
    Timestamp submitted_at;
    CorrelationId correlation_id;
    NonceValue nonce;
};

// ERMBridge → CAH: Evidence score
struct EvidenceScore {
    SessionId session_id;
    double score;           // 0.0 - 1.0
    bool passed;            // score >= 0.75
    EvidenceHash evidence_hash;
    Timestamp scored_at;
};

// Preconditions:
// - ERMBridge socket connected and authenticated
// - Evidence items structured per schema
// - Session ID matches 3FA session

// Postconditions:
// - If passed == true: score >= 0.75, evidence_hash valid
// - If passed == false: score < 0.75 OR ERM unreachable
// - FAIL-CLOSED: ERM unreachable → score=0.0, passed=false
// - FAIL-CLOSED: any error → score=0.0, passed=false
```

### 3.4 GreenLightTrigger Adapter (D1 → CAH)

```cpp
// LawGic → GreenLightTrigger (callback from LawGic adapter)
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

// CAH → GreenLightTrigger: Validate incoming GL/Warrant
bool validate_green_light(const GreenLight& gl);
bool validate_warrant(const Warrant& warrant);

// Preconditions:
// - Called only by LawGic adapter after GRANTED decision
// - Judge signature valid (verified by LawGic adapter)

// Postconditions:
// - Structural validity: all fields present, non-empty
// - issued_at <= now <= expires_at
// - Judge signature verified: HMAC-SHA256(lawgic_key, payload) == sig
// - For GL: has_warrant(warrant_id) in local map
// - Warrant not revoked, not expired
// - GL not revoked
// FAIL_CLOSED: any validation failure → return false
```

### 3.4 Buzzkill Adapter (D1 → CAH)

```cpp
// CAH → Buzzkill: Execute enforcement
struct ExecutionRequest {
    CorrelationId correlation_id;
    TargetId target_id;
    EnforcementMode mode;
    WarrantId warrant_id;
    GreenLightId green_light_id;
    std::string reason;
    TimeBounds bounds;
    NonceValue nonce;
};

// Buzzkill → CAH: Execution result
struct ExecutionResult {
    CorrelationId correlation_id;
    bool success;
    EnforcementAction action_taken;
    Timestamp executed_at;
    EvidenceReference evidence_ref;
    std::string details;
};

// Preconditions:
// - Valid warrant_id + green_light_id (verified by CAH before call)
// - Nonce not previously used (checked by CAH via PredatorGate nonce store)
// - Target exists in ERM with valid warrant+GL

// Postconditions:
// - If success == true: action executed, evidence_ref recorded
// - If success == false: reason in details, no partial execution
// - FAIL_CLOSED: any precondition failure → UNAUTHORIZED
```

### 3.5 PredatorGate Adapter (D1 → CAH)

```cpp
// CAH → PredatorGate: Validate token
struct ValidationRequest {
    TokenType type;  // UNDISPUTED, FLEX, PREDATOR_GATE
    std::vector<uint8_t> token;
    RoomId room_id;
    Timestamp now_ms;
    NonceValue nonce;
};

// PredatorGate → CAH: Validation result
struct ValidationResponse {
    ValidationResult result;  // PASS, FAIL_INVALID_TOKEN, FAIL_HMAC_MISMATCH, ...
    std::optional<TokenMetadata> metadata;
    std::string details;
};

// Preconditions:
// - PredatorGate initialized with master secret (no PLACEHOLDER)
// - Nonce store operational

// Postconditions:
// - If result == PASS: token valid, HMAC verified, not expired, not revoked
// - FAIL_CLOSED: any internal error → FAIL_UNAVAILABLE → validation failure
```

### 3.6 MonitusProofEngine Adapter (D3 → CAH)

```cpp
// CAH → PredatorGate: Validate token
struct ValidationRequest {
    TokenType type;  // UNDISPUTED, FLEX, PREDATOR_GATE
    std::vector<uint8_t> token;   // Raw token bytes
    RoomId room_id;               // Target room
    Timestamp now_ms;
    NonceValue nonce;             // For replay protection
};

// PredatorGate → CAH: Validation result
struct ValidationResponse {
    ValidationResult result;  // PASS, FAIL_INVALID_TOKEN, FAIL_HMAC_MISMATCH, ...
    std::optional<TokenMetadata> metadata;  // If PASS: scope, expiry, remaining_uses
    std::string details;
};

// Preconditions:
// - PredatorGate initialized with master secret (no PLACEHOLDER)
// - Nonce store operational

// Postconditions:
// - If result == PASS: token valid, HMAC verified, not expired, not revoked
// - FAIL_CLOSED: any internal error → FAIL_UNAVAILABLE → treated as validation failure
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

## 4. DATA STRUCTURES — CORE TYPES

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
using EvidenceHash = std::array<uint8_t, 32>;     // SHA-256
using IntegrityHash = std::array<uint8_t, 32>;  // HMAC-SHA256
using JudgeSignature = std::array<uint8_t, 32>; // HMAC-SHA256
using NonceValue = std::array<uint8_t, 16>;   // 128-bit random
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

## 5. MESSAGE SERIALIZATION

### 5.1 Canonical JSON Rules

All JSON messages MUST use canonical form:
- Keys sorted lexicographically (UTF-8)
- No whitespace (compact)
- Numbers: no trailing zeros, no leading zeros (except 0)
- Strings: UTF-8, escaped per RFC 8259
- Arrays: elements in order
- Null: explicit `null`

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
- `X-CAH-Nonce`: 128-bit hex (replay protection)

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

Each adapter MUST pass:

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
| LawGic Adapter | ❌ | ❌ | ❌ |
| JudgeBridge Adapter | ❌ | ❌ | ❌ |
| ERMBridge Adapter | ❌ | ❌ | ❌ |
| GLTrigger Adapter | ❌ | ❌ | ❌ |
| Buzzkill Adapter | ❌ | ❌ | ❌ |
| PredatorGate Adapter | ❌ | ❌ | ❌ |
| Monitus Adapter | ❌ | ❌ | ❌ |
| ExecutorNode Adapter | ❌ | ❌ | ❌ |
| Room 0 Adapter | ❌ | ❌ | ❌ |
| Dashboard Adapter | ❌ | ❌ | ❌ |
| Internal Contracts | ❌ | ❌ | ❌ |

### 8.2 Compliance Criteria

An interface is COMPLIANT when:
1. All methods implemented with exact signatures
2. All preconditions validated, documented
3. All postconditions guaranteed, documented
4. All FAIL_CLOSED behaviors implemented and tested
5. All error codes match specification
6. Serialization follows canonical rules
7. Transport security implemented (HMAC, replay protection)
8. Contract tests pass (100% pass rate required)

---

**Document Complete**: W4_P1_002_W3_CAH_PROPOSED_INTERFACE_CONTRACTS.md  
**Classification**: FOUNDER EYES ONLY  
**Status**: PROPOSED — Gate B Correction Artifact  
**Authority**: Founder — Sole Final Decision-Maker