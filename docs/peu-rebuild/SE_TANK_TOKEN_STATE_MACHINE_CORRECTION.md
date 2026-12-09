# SE_TANK_TOKEN_STATE_MACHINE_CORRECTION.md
## Tank Token State Machine Correction — Authority Chain Enforcement

**Mission**: W3-REVIEW-001 — Independent Architecture Reconciliation & Force Secure Design Gate
**Document ID**: SE-TT-SMC-001
**Classification**: Founder-Authorized Documentation Correction
**Authority**: Founder — Sole Final Architectural Decision-Maker
**Date**: 2026-12-04
**Status**: PROPOSED — Corrected State Machine Design
**Classification**: FOUNDER EYES ONLY

---

## 1. CORRECTION PURPOSE

Resolve the **PENDING/ACTIVE activation contradiction** in prior Tank Token design. The token **cannot self-activate** — activation requires explicit authorization chain: LawGic issuance → Sector 4 request → Operator confirmation → PredatorGate validation → Force Secure execution.

---

## 2. CONTRADICTION IDENTIFIED

| Prior Design (SE_TANK_TOKEN_AUTHORITY_AND_LIFECYCLE.md) | Correction |
|--------------------------------------------------------|------------|
| "PENDING → ACTIVE on first Zap execution" | **WRONG** — Token activates BEFORE first Zap; first Zap requires ACTIVE token |
| "Sector 4 initiates request, LawGic issues" | **INCOMPLETE** — Missing Operator confirmation requirement |
| "Force Secure executes, updates token state" | **INCOMPLETE** — Missing PredatorGate validation BEFORE execution |
| Token state managed by Force Secure | **WRONG** — Token state managed by ERM/LawGic; Force Secure reports execution |

---

## 3. CORRECTED TANK TOKEN STATE MACHINE

### 3.1 States (5 States)

```
┌─────────────┐
│   DRAFT     │ ← Sector 4 builds request (not yet a token)
└──────┬──────┘
       │ Sector 4 submits TankTokenRequest to LawGic
       ▼
┌─────────────┐
│  PENDING    │ ← LawGic issues token (signed, recorded in ERM)
│             │     Token exists but NOT YET ACTIVE
└──────┬──────┘
       │ Operator confirmation (if required by spec) + LawGic activation
       ▼
┌─────────────┐
│   ACTIVE    │ ← Token valid for Zap execution
│             │     PredatorGate will validate
└──────┬──────┘
       ├──────────────────┬──────────────────┐
       ▼                  ▼                  ▼
┌─────────────┐     ┌─────────────┐     ┌─────────────┐
│  EXPIRED    │     │  REVOKED    │     │  EXHAUSTED  │
│ (TTL elapsed)│     │ (LawGic/    │     │ (max_zaps   │
│             │     │  Operator)  │     │  reached)   │
└─────────────┘     └─────────────┘     └─────────────┘
```

### 3.2 State Definitions

| State | Definition | Entry Condition | Exit Condition |
|-------|------------|-----------------|----------------|
| **DRAFT** | Sector 4 constructing request | Sector 4 creates `TankTokenRequest` | Submitted to LawGic |
| **PENDING** | LawGic issued, awaiting activation | LawGic signs + records in ERM | Operator confirmation + LawGic activation |
| **ACTIVE** | Valid for Zap execution | LawGic activates (sets `activated_at`) | Expiry, Revocation, or Exhaustion |
| **EXPIRED** | TTL elapsed | `now_ms() > expires_at` | Terminal |
| **REVOKED** | LawGic or Operator revoked | Explicit revocation command | Terminal |
| **EXHAUSTED** | Max Zaps executed | `zaps_executed >= max_zaps` | Terminal |

---

## 4. AUTHORIZATION CHAIN (MANDATORY SEQUENCE)

### 4.1 Step-by-Step Flow

```
┌─────────────────────────────────────────────────────────────────────────────────┐
                           TANK TOKEN AUTHORIZATION CHAIN
└─────────────────────────────────────────────────────────────────────────────────┘

SECTOR 4 (Interceptor)          LAWGIC (Room 2)              OPERATOR           ERM
      │                            │                            │                 │
      ├─ 1. Detect Threat ────────▶│                            │                 │
      │   Build Evidence           │                            │                 │
      │                            │                            │                 │
      ├─ 2. Submit Request ───────▶│                            │                 │
      │   TankTokenRequest         │                            │                 │
      │                            │                            │                 │
      │                     ┌──────▼──────┐                     │                 │
      │                     │ 3. Validate │                     │                 │
      │                     │   - Warrant │                     │                 │
      │                     │   - GL      │                     │                 │
      │                     │   - Evidence│                     │                 │
      │                     │   - 3FA     │                     │                 │
      │                     │   - Scope   │                     │                 │
      │                     └──────┬──────┘                     │                 │
      │                            │                            │                 │
      │                     ┌──────▼──────┐                     │                 │
      │                     │ 4. Issue    │                     │                 │
      │                     │   Token     │                     │                 │
      │                     │   (PENDING) │                     │                 │
      │                     └──────┬──────┘                     │                 │
      │                            │                            │                 │
      │                     ◀──────┤                            │                 │
      │                     Token ID                            │                 │
      │                            │                            │                 │
      │                     ┌──────▼──────┐                     │                 │
      │                     │ 5. Record   │                     │                 │
      │                     │   in ERM    │                     │                 │
      │                     └──────┬──────┘                     │                 │
      │                            │                            │                 │
      │                            │              ┌────────────▼────────────┐   │
      │                            │              │ 6. Operator Confirms  │   │
      │                            │              │    (if required)      │   │
      │                            │              └────────────┬────────────┘   │
      │                            │                           │                │
      │                            │              ┌────────────▼────────────┐   │
      │                            │              │ 7. LawGic Activates   │   │
      │                            │              │    (sets ACTIVE)      │   │
      │                            │              └────────────┬────────────┘   │
      │                            │                           │                │
      │                            │              ┌────────────▼────────────┐   │
      │                            │              │ 8. ERM Updates State  │   │
      │                            │              │    (PENDING→ACTIVE)   │   │
      │                            │              └────────────┬────────────┘   │
      │                            │                           │                │
      ▼                            ▼                           ▼                ▼
```

### 4.2 Mandatory Validation Gates

| Gate | Validator | Checks | Failure Action |
|------|-----------|--------|----------------|
| **Gate 1: Request Validity** | LawGic | Warrant valid, GL valid, Evidence ≥ 0.75, 3FA valid, Scope ⊆ Warrant | Reject request |
| **Gate 2: Issuance** | LawGic | Sign token, record in ERM, Justice Log entry | Token not created |
| **Gate 3: Operator Confirmation** | Operator | Review token spec, evidence, scope | Token stays PENDING |
| **Gate 4: Activation** | LawGic | Set `activated_at`, `expires_at`, update ERM | Token stays PENDING |
| **Gate 5: Zap Validation** | PredatorGate | Token ACTIVE, not expired/revoked/exhausted, scope match, nonce valid | Deny Zap |
| **Gate 6: Zap Execution** | Force Secure | Execute Zap, report to LawGic, update ERM counters | Zap fails |

---

## 5. TOKEN STRUCTURE (CORRECTED)

### 5.1 TankTokenSpec (Request → LawGic)

```cpp
struct TankTokenSpec {
    // Scope (IMMUTABLE after issuance)
    ZoneSpec zone_scope;              // REQUIRED: Geographic/logical zone
    TargetSpec target_scope;          // REQUIRED: Target or target class
    ZapTypeMask allowed_zaps;         // REQUIRED: Permitted Zap types
    uint32_t max_zaps;                // REQUIRED: Max executions (≤ 100)
    
    // Time Bounds (IMMUTABLE)
    Duration ttl;                     // REQUIRED: Max 24 hours
    Timestamp not_before;             // Optional: Earliest activation
    Timestamp hard_expiry;            // REQUIRED: Absolute expiry (≤ requested_at + 72h)
    
    // Constraints
    bool requires_operator_confirm;   // Default: true for HIGH/CRITICAL threat
    bool requires_lawgic_reauth;      // Default: true for NUKE-equivalent Zaps
    GeographicConstraints geo_constraints;
    NetworkConstraints net_constraints;
    
    // Evidence Binding (IMMUTABLE)
    EvidenceHash evidence_hash;       // REQUIRED: Hash of ERM evidence package
    ERMScore min_evidence_score;      // Default: 0.75
    MonitusProofId monitus_proof;     // Optional
};
```

### 5.2 TankToken (Issued by LawGic)

```cpp
struct TankToken {
    // Identity (IMMUTABLE)
    TokenId token_id;                 // UUID v4, cryptographically random
    TokenVersion version = 1;
    
    // Specification (IMMUTABLE - copied from request + LawGic mods)
    TankTokenSpec spec;
    
    // Authorization (IMMUTABLE)
    AuthorizationBundle auth;         // GL ID + Warrant ID + Operator ID + LawGic ID
    GreenLightId authorizing_gl;
    WarrantId authorizing_warrant;
    
    // Cryptographic (IMMUTABLE)
    CryptographicSignature lawgic_sig; // HMAC-SHA256 over token_id + spec + auth
    PublicKeyId lawgic_key_id;
    
    // State (MUTABLE - managed by ERM/LawGic)
    TokenState state = PENDING;       // PENDING, ACTIVE, EXPIRED, REVOKED, EXHAUSTED
    uint32_t zaps_executed = 0;
    uint32_t zaps_revoked = 0;
    
    // Timestamps (MUTABLE - managed by ERM/LawGic)
    Timestamp issued_at;              // LawGic issuance
    Timestamp activated_at;           // LawGic activation (PENDING→ACTIVE)
    Timestamp expires_at;             // issued_at + ttl
    Timestamp revoked_at;             // If revoked
    Timestamp last_zap_at;            // Last Zap execution
    
    // Audit (IMMUTABLE append-only)
    EvidenceBundle issuing_evidence;
    AuditLog audit_trail;             // All state transitions
};
```

---

## 6. ACTIVATION PROTOCOL (CORRECTED)

### 6.1 Activation is NOT Automatic

```cpp
// LawGic: Token Activation (EXPLICIT, not on first Zap)
ActivationResult LawGic::activate_tank_token(const TokenId& token_id, 
                                              const OperatorId& operator_id) {
    // 1. Retrieve token
    TankToken& token = erm_.get_tank_token_mut(token_id);
    
    // 2. Validate state
    if (token.state != TokenState::PENDING) {
        return ActivationResult::INVALID_STATE;
    }
    
    // 3. Check operator confirmation (if required)
    if (token.spec.requires_operator_confirm) {
        if (!operator_confirmation_store_.has_confirmation(token_id, operator_id)) {
            return ActivationResult::OPERATOR_CONFIRMATION_REQUIRED;
        }
    }
    
    // 4. Check LawGic re-auth (if required)
    if (token.spec.requires_lawgic_reauth) {
        if (!validate_lawgic_reauth(operator_id)) {
            return ActivationResult::LAWGIC_REAUTH_REQUIRED;
        }
    }
    
    // 5. Activate
    token.state = TokenState::ACTIVE;
    token.activated_at = now_ms();
    token.expires_at = token.issued_at + token.spec.ttl;
    erm_.update_tank_token(token);
    
    // 6. Audit
    audit_log_.record_activation(token, operator_id);
    justice_log_.record_activation(token, operator_id);
    
    // 7. Notify
    sector4_.notify_token_activated(token_id);
    predator_gate_.notify_token_activated(token_id);
    force_secure_.notify_token_activated(token_id);
    
    return ActivationResult::SUCCESS;
}
```

### 6.2 Operator Confirmation (Configurable)

```cpp
// Operator confirmation store
class OperatorConfirmationStore {
    // Required when:
    // - TankTokenSpec.requires_operator_confirm == true
    // - Threat level ≥ HIGH (L4/L5)
    // - Zap types include CONTAIN/REVOKE/HALT
    
    bool confirm(const TokenId& token_id, const OperatorId& operator_id) {
        // 1. Verify operator authority
        if (!operator_id.has_authority(CONFIRM_TANK_TOKEN)) return false;
        
        // 2. Record confirmation with timestamp
        confirmations_[token_id] = {
            .operator_id = operator_id,
            .confirmed_at = now_ms(),
            .signature = operator_sign(operator_id, token_id)
        };
        return true;
    }
    
    bool has_confirmation(const TokenId& token_id, const OperatorId& operator_id) {
        auto it = confirmations_.find(token_id);
        return it != confirmations_.end() && it->second.operator_id == operator_id;
    }
};
```

---

## 7. PREDICATEGATE VALIDATION (BEFORE EVERY ZAP)

```cpp
// PredatorGate: Tank Token Validation (MANDATORY before Zap execution)
ValidationResult PredatorGate::validate_tank_token(const TankToken& token, 
                                                    const ZapRequest& zap) {
    // 1. Token exists in ERM
    if (!erm_.has_tank_token(token.token_id)) {
        return ValidationResult::INVALID_TOKEN;
    }
    
    // 2. Token state MUST be ACTIVE
    if (token.state != TokenState::ACTIVE) {
        return ValidationResult::TOKEN_NOT_ACTIVE;  // PENDING/EXPIRED/REVOKED/EXHAUSTED
    }
    
    // 3. Token not expired
    if (now_ms() > token.expires_at) {
        // Auto-transition to EXPIRED
        erm_.transition_token_state(token.token_id, TokenState::EXPIRED);
        return ValidationResult::TOKEN_EXPIRED;
    }
    
    // 4. Token not revoked
    if (token.revoked_at > 0) {
        return ValidationResult::TOKEN_REVOKED;
    }
    
    // 5. Token not exhausted
    if (token.zaps_executed >= token.spec.max_zaps) {
        erm_.transition_token_state(token.token_id, TokenState::EXHAUSTED);
        return ValidationResult::TOKEN_EXHAUSTED;
    }
    
    // 6. Zap type permitted
    if (!(token.spec.allowed_zaps & zap.type)) {
        return ValidationResult::ZAP_TYPE_NOT_PERMITTED;
    }
    
    // 7. Zap scope within token scope
    if (!scope_contains(token.spec.zone_scope, zap.scope.zone) ||
        !scope_contains(token.spec.target_scope, zap.target)) {
        return ValidationResult::ZAP_OUT_OF_SCOPE;
    }
    
    // 8. Time bounds
    if (now_ms() < token.spec.not_before) {
        return ValidationResult::TOKEN_NOT_YET_VALID;
    }
    
    // 9. HMAC signature valid
    if (!verify_hmac(lawgic_key_, token.serialize_for_validation(), token.lawgic_sig)) {
        return ValidationResult::INVALID_SIGNATURE;
    }
    
    // 10. Replay protection (nonce)
    if (nonce_store_.contains(zap.nonce)) {
        return ValidationResult::REPLAY_ATTACK;
    }
    nonce_store_.add(zap.nonce, token.expires_at);
    
    return ValidationResult::VALID;
}
```

---

## 8. REVOCATION PROTOCOL

### 8.1 Revocation Authorities

| Authority | Can Revoke | Conditions |
|-----------|------------|------------|
| **LawGic** | Yes | Any time, any reason |
| **Operator** | Yes | Emergency, policy violation |
| **Sector 4** | No | Request only |
| **Force Secure** | No | Reports only |
| **PredatorGate** | No | Validates only |

### 8.2 Revocation Execution

```cpp
RevocationResult LawGic::revoke_tank_token(const TokenId& token_id,
                                            const RevocationReason& reason,
                                            const OperatorId& operator_id) {
    // 1. Authority check
    if (!operator_id.has_authority(REVOKE_TANK_TOKEN)) {
        return RevocationResult::UNAUTHORIZED;
    }
    
    // 2. Retrieve token
    TankToken& token = erm_.get_tank_token_mut(token_id);
    
    // 3. State check
    if (token.state == TokenState::EXPIRED || 
        token.state == TokenState::REVOKED ||
        token.state == TokenState::EXHAUSTED) {
        return RevocationResult::ALREADY_TERMINAL;
    }
    
    // 4. Revoke
    token.state = TokenState::REVOKED;
    token.revoked_at = now_ms();
    token.revocation_reason = reason;
    token.revoked_by = operator_id;
    erm_.update_tank_token(token);
    
    // 5. Immediate PredatorGate invalidation
    predator_gate_.invalidate_token_nonces(token_id);
    predator_gate_.revoke_token(token_id);
    
    // 6. Force Secure halt
    force_secure_.halt_token_operations(token_id);
    
    // 7. Notify Sector 4
    sector4_.notify_token_revoked(token_id, reason);
    
    // 8. Audit
    audit_log_.record_revocation(token, reason, operator_id);
    justice_log_.record_revocation(token, reason, operator_id);
    
    return RevocationResult::SUCCESS;
}
```

---

## 9. SCOPE ENFORCEMENT (Token Cannot Expand Beyond Authorization)

### 9.1 Scope Hierarchy (Strict Containment)

```
Authorization Scope (Warrant/GL)
       │
       ▼
Tank Token Scope (⊆ Authorization Scope)
       │
       ▼
Zap Scope (⊆ Tank Token Scope)
```

### 9.2 Scope Validation Rules

| Rule | Enforcement Point | Violation Action |
|------|-------------------|------------------|
| Token zone ⊆ Warrant zone | LawGic issuance | Reject request |
| Token target ⊆ Warrant target | LawGic issuance | Reject request |
| Token Zap types ⊆ Permitted types | LawGic issuance | Reject request |
| Token TTL ≤ Max policy TTL | LawGic issuance | Reject request |
| Zap zone ⊆ Token zone | PredatorGate validation | Deny Zap |
| Zap target ⊆ Token target | PredatorGate validation | Deny Zap |
| Zap type ⊆ Token allowed types | PredatorGate validation | Deny Zap |

### 9.3 No Scope Expansion

```cpp
// Scope containment check (used by LawGic and PredatorGate)
bool scope_contains(const Scope& parent, const Scope& child) {
    // Zone containment
    if (!zone_contains(parent.zone, child.zone)) return false;
    
    // Target containment
    if (!target_contains(parent.target, child.target)) return false;
    
    // Zap type containment
    if ((child.allowed_zaps & ~parent.allowed_zaps) != 0) return false;
    
    // Time containment
    if (child.ttl > parent.ttl) return false;
    if (child.hard_expiry > parent.hard_expiry) return false;
    
    return true;
}
```

---

## 10. ATOMIC REPLAY PREVENTION

### 10.1 Nonce Design

```cpp
struct ZapNonce {
    NonceValue value;           // 128-bit cryptographically random
    TokenId tank_token_id;      // Bound to specific token
    ZapId zap_id;               // Bound to specific Zap request
    Timestamp created_at;
    Timestamp expires_at;       // = token.expires_at (auto-cleanup)
};
```

### 10.2 Nonce Store (PredatorGate)

```cpp
class NonceStore {
    // Sharded LRU with TTL expiry
    static constexpr size_t SHARDS = 64;
    static constexpr size_t MAX_PER_SHARD = 10000;
    
    // Atomic add (returns false if replay or capacity)
    bool try_add(const ZapNonce& nonce) {
        auto& shard = shards_[hash(nonce.value) % SHARDS];
        std::lock_guard lock(shard.mutex);
        
        // Check replay
        if (shard.map.contains(nonce.value)) return false;
        
        // Check capacity
        if (shard.map.size() >= MAX_PER_SHARD) return false; // Backpressure
        
        // Add
        shard.map[nonce.value] = nonce;
        return true;
    }
    
    // Atomic check-and-mark (single operation)
    bool check_and_mark(const NonceValue& value) {
        auto& shard = shards_[hash(value) % SHARDS];
        std::lock_guard lock(shard.mutex);
        
        auto it = shard.map.find(value);
        if (it == shard.map.end()) return false;
        if (now_ms() > it->second.expires_at) {
            shard.map.erase(it);
            return false;
        }
        return true; // Valid, not replayed
    }
    
    void invalidate_token(const TokenId& token_id) {
        for (auto& shard : shards_) {
            std::lock_guard lock(shard.mutex);
            for (auto it = shard.map.begin(); it != shard.map.end();) {
                if (it->second.tank_token_id == token_id) {
                    it = shard.map.erase(it);
                } else {
                    ++it;
                }
            }
        }
    }
};
```

---

## 11. FAIL-CLOSED BEHAVIOR

| Failure Scenario | Expected Behavior | Implementation |
|------------------|-------------------|----------------|
| LawGic unavailable | Token issuance FAILS | No token created |
| ERM unavailable | Token recording FAILS | LawGic issuance rolls back |
| Operator confirmation timeout | Token stays PENDING | Auto-expire after confirmation_window |
| PredatorGate unavailable | Zap validation FAILS | Zap DENIED |
| Nonce store full | Backpressure | Zap DENIED (capacity protection) |
| Token state corrupted | ERM validation FAILS | Zap DENIED |
| Signature verification fails | PredatorGate validation FAILS | Zap DENIED |
| Replay detected | PredatorGate validation FAILS | Zap DENIED, alert |

---

## 12. CORRECTED STATE TRANSITION TABLE

| From State | To State | Trigger | Authority | Conditions |
|------------|----------|---------|-----------|------------|
| DRAFT | PENDING | LawGic issues token | LawGic | All Gate 1 validations pass |
| PENDING | ACTIVE | LawGic activates | LawGic + Operator | Operator confirmation (if required), LawGic re-auth (if required) |
| PENDING | EXPIRED | Confirmation timeout | System | `now_ms() > issued_at + confirmation_window` |
| ACTIVE | EXPIRED | TTL elapsed | System | `now_ms() > expires_at` |
| ACTIVE | REVOKED | Explicit revocation | LawGic / Operator | Authority validated |
| ACTIVE | EXHAUSTED | Max Zaps reached | System | `zaps_executed >= max_zaps` |
| * | * | Any invalid transition | System | REJECT (fail-closed) |

---

## 13. FOUNDER DECISIONS REQUIRED

| Decision | Description | Required For |
|----------|-------------|--------------|
| **FD-TT-001** | Confirm 6-state machine (DRAFT, PENDING, ACTIVE, EXPIRED, REVOKED, EXHAUSTED) | Implementation |
| **FD-TT-002** | Confirm Operator confirmation REQUIRED for HIGH/CRITICAL threats | Activation protocol |
| **FD-TT-003** | Confirm LawGic re-auth REQUIRED for HALT/EMERGENCY_HALT equivalent Zaps | Activation protocol |
| **FD-TT-004** | Confirm max TTL = 24 hours, hard expiry ≤ 72 hours | Token spec limits |
| **FD-TT-005** | Confirm max_zaps ≤ 100 | Token spec limits |
| **FD-TT-006** | Confirm PredatorGate validates BEFORE every Zap (atomic nonce) | Validation pipeline |
| **FD-TT-007** | Confirm scope strict containment (Zap ⊆ Token ⊆ Warrant/GL) | Scope enforcement |
| **FD-TT-008** | Confirm fail-closed on ALL validation failures | Security policy |

---

## 14. CONCLUSION

The Tank Token **cannot self-activate**. The corrected state machine enforces:

1. **LawGic-only issuance** — Sector 4 requests, LawGic validates and issues
2. **Explicit activation** — PENDING → ACTIVE requires Operator confirmation + LawGic action
3. **PredatorGate validation** — Every Zap validates token ACTIVE, scope, nonce, signature
4. **Strict scope containment** — Zap ⊆ Token ⊆ Warrant/GL — no expansion possible
5. **Atomic replay prevention** — Nonce store in PredatorGate
6. **Revocation authority** — LawGic/Operator only, immediate Force Secure halt
7. **Fail-closed** — Any validation failure = Zap DENIED

**No implementation begins until Founder authorizes FD-TT-001 through FD-TT-008.**

---

**Document Complete**: SE_TANK_TOKEN_STATE_MACHINE_CORRECTION.md
**Classification**: FOUNDER EYES ONLY
**Status**: PROPOSED — Corrected State Machine Design
**Authority**: Founder — Sole Final Architectural Decision-Maker