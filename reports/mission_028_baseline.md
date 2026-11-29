# MISSION 028 — REAL PEU AUTHORITY BOUNDARY & GOVERNED EXECUTION INTEGRATION
## Baseline Report

**Date:** 2026-11-26  
**Mission Status:** INITIATED  
**Branch:** mission/001-foundation  
**Parent Commit:** ff6c44f (Mission 025)  

---

## Current Architecture Summary

### AI-FlowStation (Division 5) - Protected Execution Path

| Component | Status | Description |
|-----------|--------|-------------|
| `operator_auth` | REAL | PBKDF2-HMAC-SHA256, sessions, lockout |
| `memory_bank` | REAL | SQLite + libsodium XChaCha20-Poly1305 |
| `ai_access_control` | REAL | Operator approval governance, execution tokens |
| `pipeline_auth` | REAL | Authorization wrappers integrating all components |
| `execution_console` | REAL | Pipeline orchestration with approval gates |
| `peu_adapter` | **STUB** | Hardcoded Green Light allow-list — **NOT REAL** |

### Sovereign PEU (Division 1) - Real Authority

| Component | Location | Description |
|-----------|----------|-------------|
| **Room 2 / Justice Py (JudgeServer)** | `python/sovereign/judge_server.py` | Unix socket `/tmp/sovereign/judge_python.sock` — validates UNDISPUTED + FLEX tokens, issues HMAC-SHA256 signed rulings |
| **ERM Server** | `python/sovereign/erm_server.py` | Unix socket `/tmp/sovereign/erm_python.sock` — cumulative evidence scoring |
| **Room 0 (The Nation)** | `room0.hpp/cpp` | Holds all keys, issues FLEX tokens, federal warrants |
| **FC_FLOW Core** | `fc_flow_core.hpp/cpp` | Base class for all rooms — TURF, AV, withholding |

---

## Real Room 2 / Justice Py Grant Mechanism (Discovered)

### JudgeServer Protocol

**Socket:** `/tmp/sovereign/judge_python.sock` (Unix domain socket)

**Request Format:**
```json
{
  "type": "RULING_REQUEST",
  "session_id": "string",
  "user_id": "string",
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

**Response Format (Ruling):**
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

### Cryptographic Verification

- **Algorithm:** HMAC-SHA256
- **Secret Key:** `SOVEREIGN_JUDGE_MASTER_KEY_CHANGE_IN_PRODUCTION` (must be rotated in production)
- **Token Signature:** `HMAC(token + ":" + token_type, SECRET_KEY)`
- **Ruling Signature:** `HMAC(ruling_id:session_id:coin_valid:flex_valid:timestamp, SECRET_KEY)`

### Token Requirements

**UNDISPUTED Token:**
- Minimum 32 chars
- HMAC-SHA256 signature with SECRET_KEY
- Expiry timestamp (0 = no expiry in test mode)

**FLEX Token:**
- Minimum 16 chars  
- HMAC-SHA256 signature with SECRET_KEY
- Expiry timestamp

### Production vs Test Mode

- **Test Mode:** `SOVEREIGN_TEST_MODE=1` — bypasses signature validation (any non-empty signature passes)
- **Production Mode:** Requires valid HMAC-SHA256 signatures on both tokens and ruling

---

## Current AI-FlowStation PEU Adapter (STUB)

**File:** `src/peu/peu_adapter.cpp` — `PEUAdapterImpl::request_green_light()`

**Current Behavior (STUB):**
```cpp
// Hardcoded allow-list — NO cryptographic verification
if (operation == "pipeline_lock" || operation == "pipeline_integrate" || 
    operation == "reflex_halt" || operation == "censor_enforce" ||
    operation == "crossbolt_sign" || operation == "shell_execute" ||
    operation.rfind("pipeline_lock:", 0) == 0 ||
    operation.rfind("pipeline_integrate:", 0) == 0) {
    return true; // ALWAYS GRANTS
}
return false;
```

**Problems:**
1. No connection to real JudgeServer
2. No token validation (UNDISPUTED/FLEX)
3. No cryptographic ruling verification
4. No expiry/replay/revocation checking
5. Hardcoded allow-list = simulated authorization

---

## Protected Operations Requiring Real Green Light

| Operation | Pipeline Phase | Current STUB Grant |
|-----------|----------------|-------------------|
| `PIPELINE_LOCK` | LOCK | ✅ Hardcoded |
| `PIPELINE_INTEGRATE` | INTEGRATE | ✅ Hardcoded |
| `PIPELINE_VERIFY` | VERIFY | ✅ Hardcoded |
| `SHELL_COMMAND` | SHELL_EXECUTE | ✅ Hardcoded |
| `MEMORY_WRITE_TRUSTED` | MEMORY_WRITE | ✅ Hardcoded |
| `MEMORY_APPROVE` | MEMORY_APPROVE | ✅ Hardcoded |
| `AI_INFERENCE_PROTECTED` | AI_INFERENCE | ✅ Hardcoded |
| `CROSSBOLT_SIGN` | CROSSBOLT_SIGN | ✅ Hardcoded |
| `REFLEX_HALT` | REFLEX_HALT | ✅ Hardcoded |
| `CENSOR_ENFORCE` | CENSOR_ENFORCE | ✅ Hardcoded |

---

## Mission 028 Objectives

### WP1: Authority Discovery & Baseline ✅ COMPLETE (this report)

### WP2: Define Real Authorization Contract
- [ ] Issuer identity: Room 2 / Justice Py (JudgeServer)
- [ ] Operation identifiers matching pipeline phases
- [ ] Request/execution ID binding
- [ ] Payload hash binding (SHA-256)
- [ ] Grant identifier (ruling_id) + nonce
- [ ] Expiration (1 hour from issuance)
- [ ] Replay protection (ruling_id tracking)
- [ ] Revocation behavior (Room 2 can revoke)
- [ ] Cryptographic authenticity (HMAC-SHA256 verification)

### WP3: Eliminate Simulated Production Authorization
- [ ] Separate `PEUAdapterReal` from `PEUAdapterStub`
- [ ] Mock adapter must return UNAVAILABLE for production paths
- [ ] Fail closed when JudgeServer unavailable
- [ ] Explicit result enum: AUTHORIZED, DENIED, UNAVAILABLE, INVALID, EXPIRED, REPLAYED, UNSUPPORTED

### WP4: Governed Execution Integration
- [ ] Update `pipeline_auth` to use real PEU adapter
- [ ] Preserve operator auth + approval checks
- [ ] Enforce at actual protected execution boundary
- [ ] Real Green Light = valid JudgeServer ruling with verified signature

### WP5: Negative Security Testing
- [ ] PEU/JudgeServer unavailable → DENIED/UNAVAILABLE
- [ ] Forged signature → INVALID
- [ ] Wrong issuer → DENIED
- [ ] Operation/payload hash mismatch → INVALID
- [ ] Expired/revoked/replayed grant → EXPIRED/REPLAYED
- [ ] Missing/invalid operator → DENIED
- [ ] AI self-approval attempt → DENIED
- [ ] FLEX verification fails → DENIED
- [ ] Uninitialized dependencies → FAIL-CLOSED
- [ ] Mock adapter selected → UNSUPPORTED

### WP6: Regression & Build
- [ ] All existing tests pass
- [ ] New real PEU integration tests pass
- [ ] Strict compilation warnings
- [ ] Sanitizer checks where feasible

### WP7: Documentation
- [ ] `mission_028_authority_contract.md`
- [ ] `mission_028_implementation.md`
- [ ] `mission_028_validation.md`
- [ ] `MISSION_028_FINAL_REPORT.md`

---

## Known Blockers / Risks

1. **JudgeServer must be running** — Unix socket `/tmp/sovereign/judge_python.sock` must exist
2. **Secret key management** — Production key must be rotated from default
3. **Token provisioning** — Need real UNDISPUTED/FLEX token generation flow
3. **Test vs Production mode** — Must enforce production mode (no test bypass)
4. **FLEX token source** — Currently Room 0 issues FLEX tokens; need integration path
5. **UNDISPUTED token source** — Need identity provider integration

---

## Test Results Baseline (Mission 027-C Closeout)

| Test Suite | CTest Result | Individual Tests |
|------------|--------------|------------------|
| test_operator_auth | ✅ PASS | 25/25 |
| test_memory_bank | ✅ PASS | 25/25 |
| test_ai_access_control | ✅ PASS | 25/25 |
| test_pipeline_auth | ✅ PASS | 25/25 |
| test_execution_console | ✅ PASS | 14/14 |
| test_peu_governance | ✅ PASS | 12/12 |
| test_turf_control | ✅ PASS | 11/11 |
| test_crossbolt_adapter | ✅ PASS | 5/5 |
| test_reflex_adapter | ✅ PASS | 7/7 |
| test_integration | ✅ PASS | 6/6 |
| test_triage_adapter | ✅ PASS | 18/18 |
| test_native_ai_model_provider | ✅ PASS | 15/15 |
| test_compute_resource | ❌ FAIL | Assertion (non-blocking) |
| test_operator_shell | ❌ FAIL | Assertion (non-blocking) |

---

## Git Status

```
Branch: mission/001-foundation
HEAD: ff6c44f (Mission 025)
Status: Clean — no tracked modifications
New files from Mission 026/027: 4 WP libraries + 4 tests + 3 reports
No commits or pushes performed without operator approval
```

---

## Next Steps

1. **Create authority contract document** — formal specification of real Room 2 grant
2. **Implement real PEU adapter** — Unix socket client for JudgeServer
3. **Integrate with pipeline_auth** — replace STUB allow-list with real ruling verification
4. **Add production/test adapter separation** — mock returns UNSUPPORTED for production
5. **Write negative tests** — prove fail-closed behavior
6. **Run full regression** — all existing tests must pass
7. **Produce final reports** — including delivery to Android Downloads