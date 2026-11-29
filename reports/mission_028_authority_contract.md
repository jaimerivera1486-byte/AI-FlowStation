# MISSION 028 — REAL PEU AUTHORITY BOUNDARY & GOVERNED EXECUTION INTEGRATION
## Authority Contract — Real Room 2 / Justice Py Grant Specification

**Version:** 1.0  
**Date:** 2026-11-26  
**Status:** AUTHORITATIVE — This contract defines the ONLY valid production authorization mechanism for protected operations in AI-FlowStation.

---

## 1. Authority Hierarchy (Non-Negotiable)

```
OPERATOR (Level 5) — Ultimate human authority
    ↓
UNDISPUTED (Level 4) — Single root authority, validates identity tokens
    ↓
ROOM 2 / JUSTICE PY (Level 3) — SOLE Green Light issuer (JudgeServer)
    ↓
FLEX (Level 2) — Subordinate cross-room access, requires Green Light for execute_mission
    ↓
PEU_INTEGRATION (Level 1) — Permission-scoped access only
    ↓
AI / AUTOMATION — Proposes and assists; NEVER authorizes
```

**Invariants:**
- AI NEVER self-authorizes
- Operator approval ≠ Green Light (both required for protected ops)
- Room 2 / Justice Py is the SOLE Green Light issuer
- No simulated/test grant may become production authorization
- If real PEU authorization cannot be verified → FAIL CLOSED

---

## 2. Real Green Light Grant — JudgeServer Ruling

### 2.1 Issuer Identity
- **Issuer:** Room 2 / Justice Py (JudgeServer)
- **Socket:** `/tmp/sovereign/judge_python.sock` (Unix domain socket)
- **Process:** Python judge_server.py (must be running)
- **Authority Level:** 3 (sole Green Light issuer)

### 2.2 Grant Format (Ruling)

```json
{
  "ruling_id": "RUL_<timestamp_ms>",        // Unique grant identifier
  "session_id": "string",                    // Bound to original request
  "user_id": "string",                       // Operator identity
  "coin_verified": true,                     // UNDISPUTED token valid
  "flex_verified": true,                     // FLEX token valid
  "factors_complete": true,                  // BOTH must be true
  "signature": "hmac_sha256_hex",            // Ruling signature
  "issued_at": "unix_ms",                    // Issuance timestamp
  "expires_at": "unix_ms + 3600000",         // 1 hour TTL
  "issued_by": "Judge",                      // Issuer identity
  "room": 2                                  // Room 2 / Justice Py
}
```

### 2.3 Cryptographic Verification

| Element | Algorithm | Key | Input |
|---------|-----------|-----|-------|
| Token Signature | HMAC-SHA256 | `SECRET_KEY` | `token + ":" + token_type` |
| Ruling Signature | HMAC-SHA256 | `SECRET_KEY` | `ruling_id:session_id:coin_valid:flex_valid:issued_at` |

**Secret Key:** `SOVEREIGN_JUDGE_MASTER_KEY_CHANGE_IN_PRODUCTION` (MUST be rotated in production)

### 2.4 Token Prerequisites (Both Required)

**UNDISPUTED Token (Identity):**
```json
{
  "token": "string (min 32 chars)",
  "signature": "hmac_sha256_hex",
  "expires_at": "unix_ms (0 = no expiry in test mode)"
}
```

**FLEX Token (Cross-Room Access):**
```json
{
  "token": "string (min 16 chars)",
  "signature": "hmac_sha256_hex",
  "expires_at": "unix_ms"
}
```

**Token Signature:** `HMAC(token + ":" + token_type, SECRET_KEY)` where token_type ∈ {"UNDISPUTED", "FLEX"}

---

## 3. Protected Operations Requiring Real Green Light

| Operation | Pipeline Phase | Green Light Required |
|-----------|----------------|---------------------|
| `PIPELINE_LOCK` | LOCK | ✅ YES |
| `PIPELINE_INTEGRATE` | INTEGRATE | ✅ YES |
| `PIPELINE_VERIFY` | VERIFY | ✅ YES |
| `SHELL_COMMAND` | SHELL_EXECUTE | ✅ YES |
| `MEMORY_WRITE_TRUSTED` | MEMORY_WRITE | ✅ YES |
| `MEMORY_APPROVE` | MEMORY_APPROVE | ✅ YES |
| `AI_INFERENCE_PROTECTED` | AI_INFERENCE | ✅ YES |
| `CROSSBOLT_SIGN` | CROSSBOLT_SIGN | ✅ YES |
| `REFLEX_HALT` | REFLEX_HALT | ✅ YES |
| `CENSOR_ENFORCE` | CENSOR_ENFORCE | ✅ YES |

**Operations NOT requiring Green Light (operator session only):**
- `PIPELINE_FORGE` — Code preparation
- `PIPELINE_SPLIT` — Logic decomposition
- `PIPELINE_SORT` — Organization/validation

---

## 4. Authorization Contract — Request/Response

### 4.1 Request (AI-FlowStation → JudgeServer)

```json
{
  "type": "RULING_REQUEST",
  "session_id": "string",           // AI-FlowStation session ID
  "user_id": "string",              // Operator identity
  "operation": "PIPELINE_LOCK",     // Protected operation identifier
  "payload_hash": "sha256_hex",     // SHA-256 of operation payload
  "request_id": "string",           // Unique request ID (nonce)
  "undisputed": {
    "token": "string",
    "signature": "hmac_sha256_hex",
    "expires_at": "unix_ms"
  },
  "flex": {
    "token": "string",
    "signature": "hmac_sha256_hex",
    "expires_at": "unix_ms"
  }
}
```

### 4.2 Response — Ruling (JudgeServer → AI-FlowStation)

```json
{
  "ruling_id": "RUL_<timestamp_ms>",
  "session_id": "string",
  "user_id": "string",
  "coin_verified": true,
  "flex_verified": true,
  "factors_complete": true,
  "signature": "hmac_sha256_hex",
  "issued_at": "unix_ms",
  "expires_at": "unix_ms + 3600000",
  "issued_by": "Judge",
  "room": 2
}
```

### 4.3 Verification Steps (AI-FlowStation MUST Perform)

1. **Socket Connection** — Connect to `/tmp/sovereign/judge_python.sock`
2. **Send Request** — Transmit RULING_REQUEST with tokens
3. **Receive Ruling** — Parse JSON response
4. **Verify Ruling Signature** — `HMAC(ruling_id:session_id:coin_valid:flex_valid:issued_at, SECRET_KEY) == signature`
5. **Check Factors Complete** — `coin_verified AND flex_verified AND factors_complete` all true
6. **Check Expiry** — `now < expires_at`
7. **Check Replay** — `ruling_id` not previously used (track in local store)
8. **Bind to Operation** — Verify `session_id` matches, `payload_hash` matches original request
9. **Result** — AUTHORIZED only if ALL checks pass

---

## 5. Result Enum (Explicit — No Ambiguity)

```cpp
enum class PEUResult : uint8_t {
    AUTHORIZED      = 0,  // Real Green Light verified, proceed
    DENIED          = 1,  // Explicitly denied by Room 2
    UNAVAILABLE     = 2,  // JudgeServer unreachable / socket missing
    INVALID         = 3,  // Malformed request/response, bad signature
    EXPIRED         = 4,  // Token or ruling expired
    REPLAYED        = 5,  // Ruling ID already used
    UNSUPPORTED     = 6,  // Operation not supported / mock adapter
    UNINITIALIZED   = 7   // PEU adapter not initialized
};
```

**Production Rule:** Only `AUTHORIZED` proceeds. All others → FAIL CLOSED.

---

## 6. Token Provisioning (Required for Production)

### 6.1 UNDISPUTED Token Source
- **Issuer:** Room 1 (Logic Lock) or Room 0 (Sovereign Fuel) — identity provider
- **Flow:** Operator authenticates → Room 1 issues UNDISPUTED token → stored in operator session
- **Current Gap:** Need identity provider integration in AI-FlowStation

### 6.2 FLEX Token Source
- **Issuer:** Room 0 (The Nation) — `Room0::get_flex_token(RoomID)`
- **Prerequisite:** Room must have active key issued by Room 0
- **Flow:** Room requests FLEX from Room 0 → Room 0 validates key → issues FLEX
- **Current Gap:** Need Room 0 integration in AI-FlowStation

### 6.3 Minimum Viable Production Tokens (For Testing)
For initial integration testing, tokens can be generated with:
```cpp
// Test helper — NOT for production
std::string generate_test_undisputed(const std::string& user_id) {
    std::string token = "UNDISPUTED_" + user_id + "_" + generate_nonce();
    std::string sig = hmac_sha256(token + ":UNDISPUTED", SECRET_KEY);
    return token + "." + sig;
}
```

---

## 7. Production vs Test Mode

| Mode | Environment Variable | Behavior |
|------|---------------------|----------|
| **PRODUCTION** | `SOVEREIGN_TEST_MODE=0` (default) | Full HMAC-SHA256 verification required |
| **TEST** | `SOVEREIGN_TEST_MODE=1` | Signature validation BYPASSED — any non-empty signature passes |

**CRITICAL:** Production deployments MUST run with `SOVEREIGN_TEST_MODE=0`. Test mode is for development only and MUST NEVER be used in production.

---

## 7. Failure Modes & Fail-Closed Behavior

| Failure | Detection | Result | Action |
|---------|-----------|--------|--------|
| JudgeServer socket missing | `connect()` fails | UNAVAILABLE | Block protected execution |
| Connection timeout | `connect()`/`recv()` timeout | UNAVAILABLE | Block |
| Malformed JSON response | Parse error | INVALID | Block |
| Ruling signature mismatch | HMAC verification fails | INVALID | Block |
| `factors_complete == false` | Either token invalid | DENIED | Block |
| Ruling expired | `now >= expires_at` | EXPIRED | Block |
| Ruling ID replayed | Local store contains ID | REPLAYED | Block |
| Token expired | `now >= token.expires_at` | EXPIRED | Block |
| Operation/payload mismatch | Hash mismatch | INVALID | Block |
| Wrong issuer | `issued_by != "Judge"` or `room != 2` | INVALID | Block |
| Mock adapter selected | Adapter type = STUB | UNSUPPORTED | Block |

---

## 8. Revocation

- **Room 2 / Justice Py** can revoke active rulings by:
  1. Maintaining revoked ruling_id list in JudgeServer
  2. Returning `DENIED` for revoked ruling_ids
  3. Broadcasting revocation via Room 0 SOC

- **Operator** can revoke by:
  1. Requesting Room 2 revocation via Room 0 federal warrant
  2. Invalidating local tokens

- **Automatic expiry** — Rulings expire after 1 hour (3600000 ms)

---

## 9. Audit Requirements

Every protected operation authorization attempt MUST log:

```json
{
  "timestamp": "unix_ms",
  "operation": "PIPELINE_LOCK",
  "request_id": "string",
  "session_id": "string",
  "operator_id": "string",
  "peu_result": "AUTHORIZED|DENIED|...",
  "ruling_id": "string|null",
  "payload_hash": "sha256_hex",
  "tokens_present": {"undisputed": true, "flex": true}
}
```

**No secrets in logs** — tokens, signatures, ruling signatures must NOT be logged.

---

## 10. Contract Compliance Checklist

For production deployment, ALL must be verified:

- [ ] JudgeServer running and accessible at `/tmp/sovereign/judge_python.sock`
- [ ] `SOVEREIGN_TEST_MODE=0` (production mode)
- [ ] Secret key rotated from default
- [ ] UNDISPUTED token provisioning flow implemented
- [ ] FLEX token provisioning flow implemented  
- [ ] Real PEU adapter integrated (not STUB)
- [ ] Mock adapter returns UNSUPPORTED for production paths
- [ ] All negative test cases pass (fail-closed verified)
- [ ] Audit logging implemented (no secrets)
- [ ] Token/ruling expiry enforced
- [ ] Replay protection implemented
- [ ] Revocation mechanism tested
- [ ] Operator approval + Green Light both required for protected ops

---

## 11. Version History

| Version | Date | Author | Changes |
|---------|------|--------|---------|
| 1.0 | 2026-11-26 | Mission 028 | Initial authoritative contract |

---

**END OF AUTHORITY CONTRACT**

This document is the single source of truth for real PEU authorization in AI-FlowStation. Any deviation requires explicit operator approval and contract revision.