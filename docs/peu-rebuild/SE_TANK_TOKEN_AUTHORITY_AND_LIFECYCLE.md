# SE_TANK_TOKEN_AUTHORITY_AND_LIFECYCLE.md
## Tank Token Authority & Lifecycle — Sector 4 Interceptor

**Mission**: W3-SE-ARCH-001 — Sovereign PEU Reconstruction & Sector Enforcement Architecture
**Document ID**: SE-TT-LIFECYCLE-001
**Classification**: Founder-Authorized Architecture Investigation
**Authority**: Founder — Sole Final Architectural Decision-Maker
**Date**: 2026-12-04
**Status**: PROPOSED — Awaiting Founder Approval
**Classification**: FOUNDER EYES ONLY

---

## 1. TANK TOKEN PURPOSE & DOCTRINE

### 1.1 Definition

A **Tank Token** is a time-bounded, scope-limited authorization credential that grants Sector 4 (Interceptor) the authority to request Force Secure enforcement actions (Zaps) within a defined zone/sector against a specific threat target.

### 1.2 Core Doctrine

| Principle | Rule |
|-----------|------|
| **Single Purpose** | Tank Tokens authorize interception/containment ONLY |
| **Scoped Authority** | Zone, target, time, and Zap-type bounded |
| **LawGic Issuance** | ONLY Room 2 (LawGic) can issue Tank Tokens |
| **Sector 4 Initiation** | Sector 4 requests; LawGic authorizes |
| **PredatorGate Validation** | Every Zap validates token via PredatorGate |
| **Force Secure Execution** | Only Force Secure executes Zaps |
| **No Self-Authorization** | Sector 4 cannot issue/validate its own tokens |
| **Evidence-Backed** | Every token tied to ERM evidence score ≥ 0.75 |

### 1.3 Token Separation (Critical)

**Tank Tokens are DISTINCT from and NOT merged with:**
- Green Lights (LawGic authorization for any action)
- Warrants (LawGic authorization for evidence collection)
- Monitus Proofs (D3 evidence correlation)
- Room Identity Tokens (ScrambleBoot boot keys)
- PredatorGate Authorization Tokens (FLEX/UNDISPUTED)
- 3FA Certifications (Room 1)

**Rationale**: Conflating token types creates authorization confusion, audit gaps, and privilege escalation paths. Each token type has distinct issuance authority, validation path, and lifecycle.

---

## 2. TANK TOKEN STRUCTURE

### 2.1 Token Specification (Request → LawGic)

```cpp
struct TankTokenSpec {
    // Scope Definition
    ZoneSpec zone_scope;              // Geographic/logical zone (REQUIRED)
    TargetSpec target_scope;          // Specific target or target class (REQUIRED)
    ZapTypeMask allowed_zaps;         // Bitmask of permitted Zap types (REQUIRED)
    uint32_t max_zaps;                // Maximum Zap executions (REQUIRED, ≤ 100)
    
    // Time Bounds
    Duration ttl;                     // Time-to-live (REQUIRED, max 24 hours)
    Timestamp not_before;             // Earliest activation (optional)
    Timestamp hard_expiry;            // Absolute expiry (REQUIRED, ≤ requested_at + 72h)
    
    // Constraints
    bool requires_operator_confirm;   // Operator confirm per Zap (default: false)
    bool requires_lawgic_reauth;      // Re-auth for high-impact Zaps (default: true for NUKE)
    GeographicConstraints geo_constraints; // Geographic boundaries (optional)
    NetworkConstraints net_constraints;    // CIDR ranges, protocols (optional)
    
    // Evidence Binding
    EvidenceHash evidence_hash;       // Hash of ERM evidence package (REQUIRED)
    ERMScore min_evidence_score;      // Minimum ERM score (default: 0.75)
    MonitusProofId monitus_proof;     // Optional Monitus correlation proof
};
```

### 2.2 Issued Tank Token (LawGic → Sector 4)

```cpp
struct TankToken {
    // Identity
    TokenId token_id;                 // UUID v4, cryptographically random
    TokenVersion version = 1;         // Increment on amendment
    
    // Specification (IMMUTABLE after issuance)
    TankTokenSpec spec;               // Copied from request + LawGic modifications
    
    // Authorization
    AuthorizationBundle auth;         // GL ID + Warrant ID + Operator ID + LawGic ID
    GreenLightId authorizing_gl;      // Specific Green Light that authorized this token
    WarrantId authorizing_warrant;    // Specific Warrant that authorized this token
    
    // Cryptographic
    CryptographicSignature lawgic_sig; // LawGic HMAC-SHA256 over token_id + spec + auth
    PublicKeyId lawgic_key_id;        // LawGic signing key identifier
    
    // State
    TokenState state = PENDING;       // PENDING, ACTIVE, EXPIRED, REVOKED, EXHAUSTED
    uint32_t zaps_executed = 0;       // Counter (incremented by Force Secure)
    uint32_t zaps_revoked = 0;        // Counter (revoked Zaps)
    
    // Timestamps
    Timestamp issued_at;              // LawGic issuance time
    Timestamp activated_at;           // First Zap execution (set by Force Secure)
    Timestamp expires_at;             // spec.ttl from issued_at
    Timestamp revoked_at;             // If revoked (LawGic or Operator)
    Timestamp last_zap_at;            // Last Zap execution
    
    // Audit
    EvidenceBundle issuing_evidence;  // Evidence package at issuance
    AuditLog audit_trail;             // Immutable log of all state changes
};
```

### 2.3 Token State Machine

```
┌─────────┐
│ PENDING │ ← LawGic issues, not yet activated
└────┬────┘
     │ Force Secure executes first valid Zap
     ▼
┌─────────┐     ┌──────────┐     ┌──────────┐
│ ACTIVE  │────▶│ EXPIRED  │     │ REVOKED  │
│         │     │ (TTL)    │     │ (LawGic/ │
│ zaps <  │     │          │     │ Operator)│
│ max_zaps│     └──────────┘     └──────────┘
└────┬────┘
     │ zaps_executed == max_zaps
     ▼
┌─────────────┐
│  EXHAUSTED  │ ← Max Zaps reached
└─────────────┘
```

---

## 3. AUTHORITY & VALIDATION CHAIN

### 3.1 Issuance Authority (LawGic — Room 2 ONLY)

```cpp
// LawGic Tank Token Issuance (NEW METHOD)
TankToken LawGic::issue_tank_token(const TankTokenRequest& request) {
    // 1. Validate requestor authority
    assert(request.sector_id == SECTOR_4);
    assert(request.operator_id.is_valid());
    
    // 2. Validate prerequisites (MANDATORY)
    assert(erm_.has_warrant(request.prerequisite_warrant, now_ms()));
    assert(erm_.has_green_light(request.prerequisite_gl, now_ms()));
    
    // 3. Validate evidence threshold
    assert(request.evidence.score >= 0.75);
    
    // 4. Validate 3FA
    assert(validate_3fa(request.operator_id, request.totp, request.undisputed, request.flex));
    
    // 5. Validate scope against warrant
    assert(request.spec.zone_scope ⊆ warrant.zone_scope);
    assert(request.spec.target_scope ⊆ warrant.target_scope);
    
    // 6. Validate TTL limits
    assert(request.spec.ttl <= MAX_TANK_TOKEN_TTL); // 24 hours
    assert(request.spec.hard_expiry <= now_ms() + 72_hours);
    
    // 7. Validate Zap type mask
    assert(request.spec.allowed_zaps ⊆ PERMITTED_TANK_ZAP_TYPES);
    // PERMITTED: ISOLATE, CONTAIN, REVOKE, SUSPEND
    // NOT PERMITTED: HALT, EMERGENCY_HALT (Operator only)
    
    // 8. Check Room 3 override limit
    assert(room3_override_count_ < 2);
    
    // 9. Check Room Fall
    assert(!check_room_fall());
    
    // 10. Construct token
    TankToken token = construct_token(request);
    
    // 11. Sign with LawGic key
    token.lawgic_sig = hmac_sha256(lawgic_key_, token.serialize());
    
    // 12. Record in ERM
    erm_.record_tank_token(token);
    
    // 13. Report to Judge (Justice Log)
    justice_log_.record_tank_token_issued(token);
    
    return token;
}
```

### 3.2 Validation Authority (PredatorGate)

```cpp
// PredatorGate Tank Token Validation
ValidationResult PredatorGate::validate_tank_token(const TankToken& token, 
                                                    const ZapRequest& zap) {
    // 1. Token exists in ERM
    if (!erm_.has_tank_token(token.token_id)) {
        return ValidationResult::INVALID_TOKEN;
    }
    
    // 2. Token state ACTIVE
    if (token.state != TokenState::ACTIVE) {
        return ValidationResult::TOKEN_NOT_ACTIVE;
    }
    
    // 3. Token not expired
    if (now_ms() > token.expires_at) {
        return ValidationResult::TOKEN_EXPIRED;
    }
    
    // 4. Token not revoked
    if (token.revoked_at > 0) {
        return ValidationResult::TOKEN_REVOKED;
    }
    
    // 5. Zap count not exhausted
    if (token.zaps_executed >= token.spec.max_zaps) {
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
    if (!verify_hmac(lawgic_key_, token.serialize(), token.lawgic_sig)) {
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

### 3.3 Execution Authority (Force Secure)

```cpp
// Force Secure Zap Execution with Tank Token
ZapResult ForceSecure::execute_zap(const ZapRequest& request) {
    // 1. Authorization Gate (MANDATORY)
    AuthorizationResult auth = auth_gate_.validate(request);
    if (!auth.valid) return ZapResult::UNAUTHORIZED;
    
    // 2. Tank Token Validation (if Tank Token scoped)
    if (request.auth.tank_token_id) {
        TankToken token = erm_.get_tank_token(request.auth.tank_token_id);
        ValidationResult valid = predator_gate_.validate_tank_token(token, request);
        if (!valid) return ZapResult::INVALID_TANK_TOKEN;
    }
    
    // 3. Execute Zap
    ZapResult result = zap_engine_.execute(request);
    
    // 4. Update Tank Token state (if applicable)
    if (request.auth.tank_token_id && result.success) {
        TankToken& token = erm_.get_tank_token_mut(request.auth.tank_token_id);
        token.zaps_executed++;
        token.last_zap_at = now_ms();
        if (token.zaps_executed >= token.spec.max_zaps) {
            token.state = TokenState::EXHAUSTED;
        }
        erm_.update_tank_token(token);
    }
    
    // 5. Audit log
    audit_log_.record_zap(request, result, token);
    
    // 6. Report to LawGic
    lawgic_.report_zap_execution(request, result, token);
    
    return result;
}
```

---

## 4. TANK TOKEN LIFECYCLE MANAGEMENT

### 4.1 Request Phase (Sector 4 → LawGic)

```cpp
// Sector 4 Tank Token Request
TankTokenRequest Sector4Interceptor::request_tank_token(const ThreatAssessment& threat) {
    // 1. Build evidence package
    EvidenceBundle evidence = package_evidence(threat);
    
    // 2. Verify evidence threshold
    if (evidence.erm_score < 0.75) {
        throw InsufficientEvidenceException();
    }
    
    // 3. Check prerequisite warrant + GL
    if (!erm_.has_warrant(threat.target_id, now_ms()) ||
        !erm_.has_green_light(threat.target_id, now_ms())) {
        throw PrerequisiteMissingException();
    }
    
    // 4. Construct request
    return TankTokenRequest{
        .sector_id = SECTOR_4,
        .operator_id = current_operator_,
        .requested_at = now_ms(),
        .threat = threat.assessment,
        .target = threat.target,
        .zone_scope = threat.zone,
        .spec = TankTokenSpec{
            .zone_scope = threat.zone,
            .target_scope = threat.target,
            .allowed_zaps = ZapTypeMask::ISOLATE | ZapTypeMask::CONTAIN | ZapTypeMask::REVOKE,
            .max_zaps = calculate_max_zaps(threat),
            .ttl = calculate_ttl(threat),
            .evidence_hash = hash(evidence),
            .min_evidence_score = 0.75
        },
        .evidence = evidence,
        .prerequisite_warrant = threat.warrant_id,
        .prerequisite_gl = threat.green_light_id
    };
}
```

### 4.2 Activation Phase (Force Secure First Zap)

```cpp
// Tank Token Activation (First Zap Execution)
void ForceSecure::activate_tank_token(const TokenId& token_id) {
    TankToken& token = erm_.get_tank_token_mut(token_id);
    
    if (token.state == TokenState::PENDING) {
        token.state = TokenState::ACTIVE;
        token.activated_at = now_ms();
        token.expires_at = token.issued_at + token.spec.ttl;
        erm_.update_tank_token(token);
        
        // Notify LawGic
        lawgic_.notify_tank_token_activated(token_id);
        
        // Notify Sector 4
        sector4_.notify_tank_token_activated(token_id);
    }
}
```

### 4.3 Revocation (LawGic or Operator)

```cpp
// Tank Token Revocation
RevocationResult LawGic::revoke_tank_token(const TokenId& token_id, 
                                            const RevocationReason& reason,
                                            const OperatorId& operator_id) {
    TankToken& token = erm_.get_tank_token_mut(token_id);
    
    // Authority check
    if (!operator_id.has_authority(REVOKE_TANK_TOKEN)) {
        return RevocationResult::UNAUTHORIZED;
    }
    
    // State check
    if (token.state == TokenState::EXPIRED || 
        token.state == TokenState::REVOKED ||
        token.state == TokenState::EXHAUSTED) {
        return RevocationResult::ALREADY_TERMINAL;
    }
    
    // Revoke
    token.state = TokenState::REVOKED;
    token.revoked_at = now_ms();
    token.revocation_reason = reason;
    token.revoked_by = operator_id;
    
    // Invalidate in PredatorGate nonce store
    predator_gate_.invalidate_token_nonces(token_id);
    
    // Notify Force Secure (immediate halt)
    force_secure_.halt_token_operations(token_id);
    
    // Notify Sector 4
    sector4_.notify_tank_token_revoked(token_id, reason);
    
    // Audit
    audit_log_.record_revocation(token, reason, operator_id);
    justice_log_.record_revocation(token, reason, operator_id);
    
    return RevocationResult::SUCCESS;
}
```

### 4.4 Expiry & Cleanup

```cpp
// Automatic Expiry Handling (System Timer)
void TankTokenManager::handle_expiry() {
    auto expired_tokens = erm_.get_tokens_by_state(TokenState::ACTIVE);
    
    for (auto& token : expired_tokens) {
        if (now_ms() > token.expires_at) {
            token.state = TokenState::EXPIRED;
            erm_.update_tank_token(token);
            
            // Notify
            lawgic_.notify_tank_token_expired(token.token_id);
            sector4_.notify_tank_token_expired(token.token_id);
            force_secure_.halt_token_operations(token.token_id);
            
            // Audit
            audit_log_.record_expiry(token);
        }
    }
}
```

---

## 5. SCOPE & CONSTRAINT TAXONOMY

### 5.1 Zone Scope

| Zone Type | Definition | Example |
|-----------|------------|---------|
| **SECTOR** | Entire sector (0-5) | Sector 3 |
| **ZONE** | Sub-sector zone | DMZ-East |
| **SEGMENT** | Network segment | 10.0.1.0/24 |
| **ROOM** | Specific room | Room 3 |
| **ASSET** | Specific asset | Tank-042 |

### 5.2 Target Scope

| Target Type | Definition | Example |
|-------------|------------|---------|
| **SPECIFIC** | Single target ID | Target-42 |
| **CLASS** | Target class | All tanks in zone |
| **BEHAVIORAL** | Behavioral fingerprint | "Lateral mover" pattern |
| **TOKEN** | Specific token | FLEX-token-xyz |

### 5.3 Zap Type Permissions (Tank Token)

| Zap Type | Tank Token Permitted | Notes |
|----------|---------------------|-------|
| **ISOLATE** | ✅ | Network/process isolation |
| **CONTAIN** | ✅ | Zone/sector containment |
| **REVOKE** | ✅ | Token revocation (UNDISPUTED/FLEX/PG) |
| **SUSPEND** | ✅ | Suspend permitted operations |
| **HALT** | ❌ | Operator + LawGic only |
| **EMERGENCY_HALT** | ❌ | Operator only |

### 5.4 Default Constraints

| Constraint | Default | Maximum |
|------------|---------|---------|
| **TTL** | 4 hours | 24 hours |
| **Max Zaps** | 10 | 100 |
| **Hard Expiry** | 24 hours | 72 hours |
| **Zone Scope** | Request zone | Warrant zone |
| **Target Scope** | Request target | Warrant target |
| **Re-auth** | High-impact Zaps | All Zaps |

---

## 6. REPLAY PROTECTION & NONCE MANAGEMENT

### 6.1 Nonce Structure

```cpp
struct ZapNonce {
    NonceValue value;           // 128-bit cryptographically random
    TokenId tank_token_id;      // Bound to token
    ZapId zap_id;               // Bound to Zap request
    Timestamp created_at;       // Creation time
    Timestamp expires_at;       // Token expiry (auto-cleanup)
};
```

### 6.2 Nonce Store (PredatorGate)

```cpp
class NonceStore {
    // Sharded LRU with TTL expiry
    static constexpr size_t SHARDS = 64;
    static constexpr size_t MAX_PER_SHARD = 10000;
    
    bool add(const ZapNonce& nonce) {
        auto& shard = shards_[hash(nonce.value) % SHARDS];
        if (shard.size() >= MAX_PER_SHARD) return false; // Backpressure
        shard[nonce.value] = nonce;
        return true;
    }
    
    bool contains(const NonceValue& value) {
        auto& shard = shards_[hash(value) % SHARDS];
        auto it = shard.find(value);
        if (it == shard.end()) return false;
        if (now_ms() > it->second.expires_at) {
            shard.erase(it);
            return false;
        }
        return true;
    }
    
    void invalidate_token(const TokenId& token_id) {
        for (auto& shard : shards_) {
            for (auto it = shard.begin(); it != shard.end();) {
                if (it->second.tank_token_id == token_id) {
                    it = shard.erase(it);
                } else {
                    ++it;
                }
            }
        }
    }
};
```

---

## 7. INTEGRATION WITH EXISTING TOKEN SYSTEMS

### 7.1 Token Type Separation (Enforced)

| Token Type | Issuer | Validator | Purpose | Tank Token Relation |
|------------|--------|-----------|---------|---------------------|
| **Green Light** | LawGic | GreenLightTrigger | General authorization | Prerequisite for Tank Token |
| **Warrant** | LawGic | ERM/Buzzkill | Evidence authorization | Prerequisite for Tank Token |
| **Tank Token** | LawGic | PredatorGate | Interception authorization | **New, distinct** |
| **FLEX Token** | TokenEngine | PredatorGate | 2-factor access | Revocable via Tank Token REVOKE |
| **UNDISPUTED Coin** | TokenEngine | PredatorGate | 6-component auth | Revocable via Tank Token REVOKE |
| **PredatorGate Token** | PredatorGate | PredatorGate | Gate admission | Revocable via Tank Token REVOKE |
| **Room Identity** | ScrambleBoot | PredatorGate | Boot authentication | Separate lifecycle |
| **3FA Cert** | Room 1 | LawGic | Identity proof | Prerequisite for Tank Token |
| **Monitus Proof** | D3 Monitus | LawGic | Evidence correlation | Optional evidence for Tank Token |

### 7.2 No Universal Credential

**EXPLICITLY PROHIBITED**: Merging Tank Tokens, Green Lights, Warrants, Monitus Proofs, Room Identity Tokens, PredatorGate Tokens, FLEX, UNDISPUTED, or 3FA Certs into a single universal credential.

**Rationale**: Each has distinct:
- Issuance authority
- Validation path
- Lifecycle
- Revocation authority
- Audit requirements
- Security properties

Conflation creates:
- Privilege escalation paths
- Audit ambiguity
- Revocation gaps
- Single point of failure
- Architectural confusion

---

## 8. IMPLEMENTATION STATUS

| Component | Status | Location | Notes |
|-----------|--------|----------|-------|
| TankTokenSpec | ❌ Not implemented | New | Core data structure |
| TankToken | ❌ Not implemented | New | Issued token |
| TankTokenRequest | ❌ Not implemented | New | Sector 4 → LawGic |
| LawGic issue_tank_token() | ❌ Not implemented | New | Room 2 method |
| PredatorGate validate_tank_token() | ❌ Not implemented | New | Validation method |
| ForceSecure Tank Token integration | ❌ Not implemented | New | Zap execution |
| ERM Tank Token storage | ❌ Not implemented | New | Record/update/query |
| NonceStore | ❌ Not implemented | New | Replay protection |
| Sector4 request_tank_token() | ❌ Not implemented | New | Request builder |
| TankTokenManager | ❌ Not implemented | New | Lifecycle manager |
| Audit integration | ❌ Not implemented | New | Justice log + audit log |

---

## 9. EVIDENCE INDEX

| Evidence | Source | Commit | Verified |
|----------|--------|--------|----------|
| Room 4 Tank Doctrine | `src/rooms/room4_aizone/room_core.cpp:45-80` | `6957962b` | ✅ |
| Room 4 Tank Token Request | `src/rooms/room4_aizone/room_core.cpp:420-480` | `6957962b` | ✅ |
| LawGic issue_ruling() | `src/rooms/room2_lawgic/room_core.cpp:422-438` | `6957962b` | ✅ |
| LawGic issue_warrant() | `src/rooms/room2_lawgic/room_core.cpp:440-458` | `6957962b` | ✅ |
| LawGic issue_green_light() | `src/rooms/room2_lawgic/room_core.cpp:460-472` | `6957962b` | ✅ |
| PredatorGate validate_flex() | `src/burners/predator_gate.cpp` | `6957962b` | ✅ |
| ERM has_warrant/has_gl | `src/burners/erm.cpp` | `6957962b` | ✅ |
| Buzzkill ERM-gated | `src/burners/buzzkill.cpp:200-240` | `6957962b` | ✅ |

---

## 10. DECISION REQUEST

**Founder Approval Required** for:

1. ☐ **Tank Token Definition** — Time-bounded, scope-limited interception authorization
2. ☐ **Token Separation Doctrine** — Tank Tokens distinct from ALL other token types
3. ☐ **Issuance Authority** — LawGic (Room 2) ONLY
4. ☐ **Initiation Authority** — Sector 4 (Interceptor) requests only
5. ☐ **Validation Authority** — PredatorGate validates every Zap
6. ☐ **Execution Authority** — Force Secure executes Zaps only
6. ☐ **Token Structure** — Spec (request) + Token (issued) with cryptographic binding
7. ☐ **Lifecycle States** — PENDING → ACTIVE → EXPIRED/REVOKED/EXHAUSTED
8. ☐ **Scope Taxonomy** — Zone, target, Zap-type, time, count bounds
9. ☐ **Replay Protection** — Nonce store in PredatorGate
10. ☐ **Revocation** — LawGic or Operator, immediate Force Secure halt
11. ☐ **No Universal Credential** — Explicit prohibition on token merging

---

**Document Complete**: SE_TANK_TOKEN_AUTHORITY_AND_LIFECYCLE.md
**Classification**: FOUNDER EYES ONLY
**Status**: PROPOSED — Awaiting Founder Approval
**Authority**: Founder — Sole Final Architectural Decision-Maker