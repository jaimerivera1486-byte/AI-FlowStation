# MISSION 030A — PEU Adapter Audit

**Date:** 2026-11-26  
**Branch:** `mission/001-foundation`  
**Scope:** `src/peu/peu_adapter.cpp` (Legacy STUB), `src/peu/peu_adapter_real.cpp` (Real)

---

## 1. Executive Summary

| Adapter | Type | Status | JudgeServer | Green Light |
|---------|------|--------|-------------|-------------|
| `PEUAdapterImpl` (Legacy) | STUB | ✅ PRODUCTION | N/A (simulated) | Allow-list |
| `PEUAdapterReal` | REAL | ⚠️ PARTIAL | Socket exists, not running | Cryptographic |

| Aspect | Legacy STUB | Real Adapter |
|--------|-------------|--------------|
| **Authorization Checks** | Policy table | ✅ Policy table |
| **JudgeServer Communication** | N/A | ✅ Unix socket |
| **HMAC Verification** | N/A | ✅ HMAC-SHA256 |
| **Ed25519 Verification** | N/A | ❌ NOT IMPLEMENTED |
| **Warrant Validation** | N/A | ✅ Structure + hash |
| **Expiration** | N/A | ✅ Checked |
| **Replay Prevention** | N/A | ⚠️ IN MEMORY ONLY |
| **Revocation** | N/A | ❌ NOT IMPLEMENTED |

---

## 2. Legacy STUB Adapter (`PEUAdapterImpl`)

### Source: `src/peu/peu_adapter.cpp` — `PEUAdapterImpl` class

### 2.1 Structural Authorization Checks

**Governance Policy Table (lines 25-30):**
```cpp
policies_["operator"]["execute_mission"] = {true, "Operator is ultimate authority", false};
policies_["undisputed"]["authorize_peu_integration"] = {true, "UNDISPUTED root authority", false};
policies_["flex"]["verify_commit"] = {true, "FLEX subordinate validation", false};
policies_["flex"]["execute_mission"] = {false, "Requires Green Light from Room 2", true};
policies_["peu_integration"]["access_security_sector"] = {false, "Permission-scoped access required", false};
```

**Check Logic (lines 32-52):**
```cpp
GovernanceCheckResult check(role, action):
    1. Look up role in policies_
    2. Look up action in role policies
    3. Return {allowed, reason, requires_green_light}
    4. If requires_green_light AND green_light_granted AND role == green_light_role:
         allowed = true, requires_green_light = false
```

**Green Light Grant (lines 60-73):**
```cpp
grant_green_light(role, action):
    if role == "room2" AND action in ["execute_mission", "merge_to_main"]:
        green_light_granted = true
        green_light_role = "flex"
        return true
    return false
```

**Findings:**
- ✅ Role-based policy enforcement
- ✅ Room 2 sole Green Light issuer
- ✅ Green Light applies to FLEX (subordinate)
- ❌ **No cryptographic verification** — purely string-matching allow-list
- ❌ **No warrant validation** — no warrant structure
- ❌ **No replay protection** — no nonce/timestamp
- ❌ **No revocation** — Green Light can be revoked but no revocation mechanism

### 2.2 Turf Control (lines 101-182)

**Sector Policy Evaluation:**
```cpp
evaluate(conn):
    1. Validate source/destination sector range
    2. Check connection structure (process_id, session_id, timestamp)
    3. Check destination sector policy:
       - green_light_required → ESCALATE
       - heartbeat_required → ESCALATE
       - flex_required + token != FLEX → DENY
       - flex_enabled + FLEX + authenticated → ALLOW
       - UNDISPUTED + authenticated → ALLOW
       - else → DENY
```

**Findings:**
- ✅ Sector boundary validation
- ✅ Token type checking (UNDISPUTED, FLEX)
- ✅ Green Light escalation path
- ❌ **No cryptographic token validation** — string comparison only
- ❌ **No token expiry checking** — `conn.timestamp_ns` unused for expiry

---

## 3. Real Adapter (`PEUAdapterReal`)

### Source: `src/peu/peu_adapter_real.cpp` — `PEUAdapterReal` class

### 3.1 JudgeServer Communication

**Socket Connection (lines 27-57):**
```cpp
PEUAdapterReal(judge_socket_path, secret_key):
    sock = socket(AF_UNIX, SOCK_STREAM, 0)
    addr.sun_family = AF_UNIX
    strncpy(addr.sun_path, judge_socket_path, sizeof(addr.sun_path)-1)
    connect(sock, ...)  // 5s timeout
```

**Socket Path:** `/tmp/sovereign/judge_python.sock` (hardcoded default)

**Protocol:** JSON over Unix socket, newline-delimited
- Request: `{"type": "RULING_REQUEST", "session_id": "...", "operation": "...", ...}`
- Response: JSON with `ruling_id`, `session_id`, `coin_verified`, `flex_verified`, `signature`, etc.

**Timeouts:** 5s send/receive timeout via `SO_RCVTIMEO`/`SO_SNDTIMEO`

### 3.2 HMAC Verification

**Implementation (lines 63-76):**
```cpp
std::string hmac_sha256(data) const:
    HMAC(EVP_sha256(), secret_key, data)
    return hex_string
```

**Ruling Signature Verification (lines 148-158):**
```cpp
verify_ruling_signature(ruling):
    msg = ruling_id + ":" + session_id + ":" +
          coin_verified + ":" + flex_verified + ":" + issued_at
    expected_sig = hmac_sha256(msg)
    return expected_sig == ruling.signature
```

**Findings:**
- ✅ HMAC-SHA256 via OpenSSL (EVP_sha256)
- ✅ Secret key configurable via constructor
- ✅ Signature covers ruling_id, session_id, coin/flex verified, issued_at
- ❌ **Ed25519 NOT IMPLEMENTED** — only HMAC-SHA256
- ❌ **No Ed25519 public key handling** — no key loading/verification

### 3.3 Ruling Request & Response

**Request Structure (lines 178-196):**
```json
{
  "type": "RULING_REQUEST",
  "session_id": "...",
  "user_id": "...",
  "operation": "...",
  "payload_hash": "...",
  "request_id": "REQ_<ms>",
  "undisputed": {"token": "...", "signature": "...", "expires_at": ...},
  "flex": {"token": "...", "signature": "...", "expires_at": ...}
}
```

**Response Parsing (lines 119-145):**
```cpp
RulingGrant ruling;
ruling.ruling_id = json["ruling_id"];
ruling.session_id = json["session_id"];
ruling.user_id = json["user_id"];
ruling.coin_verified = json["coin_verified"];
ruling.flex_verified = json["flex_verified"];
ruling.factors_complete = json["factors_complete"];
ruling.signature = json["signature"];
ruling.issued_at = json["issued_at"];
ruling.expires_at = json["expires_at"];
ruling.issued_by = json["issued_by"];
ruling.room = json["room"];
```

**Findings:**
- ✅ Full request/response cycle implemented
- ✅ JSON via nlohmann/json
- ✅ Timeout handling (5s)
- ✅ Error handling (JSON parse, socket errors)
- ❌ **No certificate/TLS** — plaintext Unix socket
- ❌ **No mutual authentication** — client doesn't verify JudgeServer identity

### 3.4 Ruling Verification (lines 203-233)

```cpp
verify_ruling(ruling, expected_payload_hash):
    1. Check factors_complete && coin_verified && flex_verified → DENIED if any false
    2. verify_ruling_signature(ruling) → INVALID if signature mismatch
    3. Check expires_at > now → EXPIRED if past
    4. Check issued_by == "Judge" && room == 2 → INVALID if not
    5. Return AUTHORIZED
```

**Findings:**
- ✅ Multi-factor verification (coin, flex, complete)
- ✅ HMAC signature verification
- ✅ Expiry checking (milliseconds since epoch)
- ✅ Issuer validation (Room 2 / Judge)
- ❌ **Payload hash NOT verified** — `expected_payload_hash` parameter unused
- ❌ **No replay protection** — no nonce/ruling_id tracking
- ❌ **No revocation checking** — no revocation list or query

### 3.5 Green Light Interface (lines 235-273)

```cpp
request_green_light(operation, justification):
    // Backward-compatible STUB interface
    // Generates payload_hash = HMAC(operation:justification)
    // Creates default session/user
    // Calls request_ruling() + verify_ruling()
    // Returns true if AUTHORIZED
```

**Findings:**
- ✅ Backward-compatible with STUB interface
- ✅ Uses real `request_ruling` + `verify_ruling` when tokens set
- ❌ **Fallback to STUB behavior** when JudgeServer unavailable
- ❌ **No token provisioning** — `set_tokens()` required externally

### 3.6 Stubbed/Unimplemented Methods

| Method | Status | Notes |
|--------|--------|-------|
| `authenticate_operator` | ❌ STUB | Returns false — use `operator_auth` |
| `validate_undisputed_token` | ❌ STUB | Returns false — done in JudgeServer |
| `validate_flex_token` | ❌ STUB | Returns false — done in JudgeServer |
| `report_incident` | ❌ STUB | Not implemented |
| `request_warrant` | ❌ STUB | Not implemented |
| `verify_warrant` | ❌ STUB | Not implemented |
| `trigger_buzzkill` | ❌ STUB | Not implemented |
| `send_to_room` | ❌ STUB | Not implemented |
| `broadcast_alarm` | ❌ STUB | Not implemented |
| `get_sector_status` | ❌ STUB | Not implemented |
| `initiate_scramble_boot` | ❌ STUB | Not implemented |

---

## 4. PEU Adapter Header Interface

### Source: `include/peu/peu_adapter.hpp`

### Key Types
```cpp
enum class PEUResult {
    AUTHORIZED = 0,
    DENIED = 1,
    UNAVAILABLE = 2,
    INVALID = 3,
    EXPIRED = 4
};

struct RulingGrant {
    std::string ruling_id, session_id, user_id;
    bool coin_verified = false;
    bool flex_verified = false;
    bool factors_complete = false;
    std::string signature;
    uint64_t issued_at = 0, expires_at = 0;
    std::string issued_by;
    uint8_t room = 0;
};

struct TokenBundle {
    std::string undisputed_token, undisputed_signature;
    uint64_t undisputed_expires = 0;
    std::string flex_token, flex_signature;
    uint64_t flex_expires = 0;
};
```

### PEUAdapter Interface (Abstract)
```cpp
virtual bool request_green_light(operation, justification) = 0;  // STUB
virtual std::expected<RulingGrant, PEUResult> request_ruling(...) = 0;  // REAL
virtual PEUResult verify_ruling(ruling, payload_hash) = 0;  // REAL
virtual bool is_connected() const = 0;
virtual void set_tokens(TokenBundle) = 0;
```

### Factory Functions
```cpp
create_peu_adapter(PEUAdapterType::STUB)     → PEUAdapterImpl (STUB)
create_peu_adapter(PEUAdapterType::REAL, ...) → PEUAdapterReal
```

---

## 5. Test Coverage Analysis

### `test_peu_governance.cpp` — 12 Tests (Legacy STUB)
| Test | Status |
|------|--------|
| Operator allowed execute_mission | ✅ PASS |
| UNDISPUTED root authority | ✅ PASS |
| FLEX subordinate validation | ✅ PASS |
| FLEX denied without Green Light | ✅ PASS |
| Room 2 grants Green Light | ✅ PASS |
| Only Room 2 grants Green Light | ✅ PASS |
| Green Light status granted | ✅ PASS |
| Revoke Green Light | ✅ PASS |
| Only Room 2/Operator revoke | ✅ PASS |
| PEU integration requires scope | ✅ PASS |
| No autonomous industrial execution | ✅ PASS |
| Unknown role denied | ✅ PASS |

**All 12 PASS** — Tests STUB allow-list behavior only

### `test_peu_adapter_real.cpp` — 10 Tests (Real Adapter)
| Test | Status |
|------|--------|
| STUB returns UNSUPPORTED | ✅ PASS |
| REAL adapter creation | ✅ PASS |
| REAL rejects without tokens | ✅ PASS |
| REAL UNAVAILABLE without JudgeServer | ✅ PASS |
| REAL UNAVAILABLE even with tokens | ✅ PASS |
| STUB still functional | ✅ PASS |
| REAL is_real_adapter | ✅ PASS |
| Invalid signature rejected | ✅ PASS |
| Expired ruling rejected | ✅ PASS |
| Pipeline auth fails closed | ✅ PASS (concept) |

**All 10 PASS** — Tests REAL adapter negative behavior (UNSUPPORTED/INVALID/EXPIRED)

---

## 6. Security Audit Matrix

| Capability | Legacy STUB | Real Adapter | Required |
|------------|-------------|--------------|----------|
| Role-based policy | ✅ | ❌ (delegated) | ✅ |
| Room 2 Green Light authority | ✅ (string match) | ✅ (via JudgeServer) | ✅ |
| Cryptographic Green Light | ❌ | ✅ (HMAC-SHA256) | ✅ |
| Ed25519 signature verification | ❌ | ❌ | ✅ |
| Warrant validation | ❌ | ✅ (structure) | ✅ |
| Payload hash binding | ❌ | ❌ (unused param) | ✅ |
| Expiry enforcement | ❌ | ✅ (ms precision) | ✅ |
| Replay protection | ❌ | ❌ (in-memory only) | ✅ |
| Revocation | ❌ | ❌ | ✅ |
| Issuer verification (Room 2) | ❌ (string) | ✅ (Judge + room=2) | ✅ |
| Dual-token (UNDISPUTED+FLEX) | ❌ | ✅ (validated in Judge) | ✅ |
| Token expiry validation | ❌ | ✅ (in JudgeServer) | ✅ |
| JudgeServer health check | ❌ | ❌ | ✅ |
| Mutual TLS / cert pinning | ❌ | ❌ | ✅ |

---

## 7. Critical Gaps

| Gap | Severity | Impact |
|-----|----------|--------|
| **No Ed25519 verification** | CRITICAL | Green Light signatures cannot be fully verified per PEU spec |
| **Payload hash not verified** | CRITICAL | Ruling not bound to operation payload |
| **No replay protection** | CRITICAL | Ruling replay possible |
| **No revocation mechanism** | HIGH | Compromised rulings cannot be revoked |
| **No JudgeServer mutual auth** | HIGH | Socket hijacking possible |
| **No JudgeServer health check** | MEDIUM | Silent failover to UNAVAILABLE |
| **Payload hash parameter unused** | MEDIUM | Ruling not bound to operation |
| **No token provisioning API** | MEDIUM | Tokens must be set externally |

---

## 8. Test Results Summary

| Test Suite | Tests | Pass | Fail | Skip | Notes |
|------------|-------|------|------|------|-------|
| `test_peu_governance` | 12 | 12 | 0 | 0 | Legacy STUB |
| `test_peu_adapter_real` | 10 | 10 | 0 | 0 | Real adapter negative tests |
| `test_turf_control` | 11 | 11 | 0 | 0 | Sector policies |

**Total: 33/33 PASS** (all PEU-related tests)

---

## 8. Findings & Recommendations

### Findings
1. ✅ **Legacy STUB** — Complete allow-list implementation; correct for test mode
2. ✅ **Real Adapter Architecture** — Sound design with JudgeServer communication
3. ✅ **HMAC-SHA256** — Correctly implemented for ruling signatures
3. ✅ **Negative Tests** — All failure modes properly return error codes
4. ❌ **Ed25519 Missing** — Cannot verify Room 2 Ed25519 signatures
3. ❌ **Payload Hash Unused** — Ruling not cryptographically bound to operation
3. ❌ **No Replay Protection** — Ruling replay possible
3. ❌ **No Revocation** — No mechanism to revoke rulings
3. ❌ **JudgeServer Unavailable** — Not running in test environment

### Recommendations
1. **Implement Ed25519 verification** using OpenSSL (`EVP_PKEY_verify`)
2. **Use `payload_hash` parameter** in `verify_ruling()` to bind ruling to operation
3. **Add ruling_id tracking** for replay protection (persistent store)
4. **Add revocation API** — query JudgeServer for revocation status
5. **Add mutual authentication** — verify JudgeServer certificate
4. **Start JudgeServer** in test environment for integration tests

---

## 9. Conclusion

**PEU Adapter Audit Result: PARTIAL**

| Adapter | Status |
|---------|--------|
| Legacy STUB | ✅ PRODUCTION READY (for test mode) |
| Real Adapter | ⚠️ ARCHITECTURALLY SOUND, CRYPTOGRAPHICALLY INCOMPLETE |

**The Real PEU Adapter is structurally sound and correctly implements HMAC-SHA256 ruling verification, but lacks Ed25519 verification, payload binding, replay protection, and revocation — making it unsuitable for production Green Light authorization without these critical additions.**

**No changes to authority model.** Room 2 remains sole Green Light issuer; FLEX remains subordinate.