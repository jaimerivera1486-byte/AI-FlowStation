# 3FA & Certificate Inventory

**Classification:** SEU PoC — Development Investigation  
**Date:** 2026-12-04  
**Authority:** Founder — Sole Final Decision-Maker  
**Status:** COMPLETE — Evidence-based credential system inventory

---

## 1. EXECUTIVE SUMMARY

The Sovereign PEU architecture implements a **Three-Factor Authentication (3FA)** system with distinct cryptographic primitives for each factor. This inventory documents all factors, certificate/credential types, validation logic, expiration, revocation, and replay protection.

**Critical Finding:** The C++ LawGic (Room 2) **only checks boolean flags** for 3FA validation — no cryptographic verification. The **only proper HMAC-SHA256 validation** exists in:
1. `TokenEngine::verify_flex()` — FlexToken HMAC verification
2. Python `JudgeServer._validate_token()` — UndisputedCoin + FlexToken HMAC verification (but not wired into daemon)
3. `PredatorGate::validate_flex()` / `validate_undisputed()` — Full HMAC verification with fuel cost

---

## 2. THREE FACTORS — DEFINITION & IMPLEMENTATION

### 2.1 Factor 1: TOTP (Time-based One-Time Password)

| Aspect | Implementation |
|--------|----------------|
| **Source** | Room 1 (3FA-CRT) — `TOTPDeliveryStore` |
| **Delivery** | Room 0 → Room 1 encrypted delivery (XOR pad derived from ruling_id) |
| **Validation** | Room 1 `TOTPDeliveryStore::validate_presented_code()` |
| **Cryptography** | XOR pad (HMAC-SHA256 derived) — NOT HMAC on TOTP itself |
| **Expiry** | `expires_at_ms` per delivery (typically ~5 min) |
| **Replay Protection** | `presented` flag — one-time use only |
| **Storage** | Encrypted in Room 1 `TOTPDeliveryStore::store_` map |

**Code Evidence:** `room1.cpp` lines 586-731 (`TOTPDeliveryStore` class)

**Validation Flow:**
```cpp
// Room 1 receives encrypted TOTP from Room 0
TOTPDeliveryStore::receive_delivery(user_id, ruling_id, totp_code_enc, expires_at_ms, session_id, signature, raw_packet)
// → Verifies packet signature (HMAC-SHA256 with delivery_key)
// → Decrypts via XOR pad (HMAC-SHA256 derived)
// → Stores code_mac (HMAC-SHA256 of ruling_id:code)

// Later: User presents TOTP
TOTPDeliveryStore::validate_presented_code(user_id, ruling_id, presented)
// → Re-derives code_mac from presented code
// → Constant-time compare with stored code_mac
// → Marks presented=true, erases entry
```

### 2.2 Factor 2: UndisputedCoin (Master Credential)

| Aspect | Implementation |
|--------|----------------|
| **Source** | Room 0 (Sovereign Fuel) → Room 1 on fuel acquisition |
| **Algorithm** | HMAC-SHA256(master_secret, seed + timestamp) |
| **Seed** | Disposable — wiped on GRANT (dissolve) or DENY (deny) |
| **Master Key** | Survives deny → routes to SIT (Room 5) |
| **Delivery** | Room 0 includes in fuel response JSON |
| **Validation** | Python Judge Server `_validate_token(token, 'UNDISPUTED')` |
| **C++ Validation** | **NONE** — only boolean flag `undisputed_received` in LawGic |

**Code Evidence:** 
- `token.cpp` lines 184-220 (`mint_undisputed()`)
- `room1.cpp` lines 351-428 (`acquire_fuel()` — extracts coin from Room 0 response)
- `judge_server.py` lines 130-161 (`_validate_token()`)

**UndisputedCoin State Machine:**
```cpp
struct UndisputedCoinState {
    std::array<uint8_t, 32> seed;        // Disposable — wiped
    std::array<uint8_t, 32> master_key;  // SURVIVES — SIT routing
    bool dissolved = false;   // GRANT path
    bool denied    = false;   // DENY path → SIT
    
    void dissolve() { seed.fill(0); dissolved = true; }
    void deny()     { seed.fill(0); dissolved = true; denied = true; }
    bool is_sit_route() const { return denied && dissolved; }
};
```

### 2.3 Factor 3: FlexToken (Internal Room-to-Room Credential)

| Aspect | Implementation |
|--------|----------------|
| **Algorithm** | HMAC-SHA256(master_secret, [source_room(1)][target_room(1)][timestamp(8)]) |
| **TTL** | 30 seconds (`FLEX_TTL_SECONDS` in token.hpp) |
| **Two-Factor Design** | `factor_one` (source vouched at mint) + `factor_two` (HMAC verified) |
| **Minting** | `TokenEngine::mint_flex(source, target, timestamp)` |
| **Verification** | `TokenEngine::verify_flex(token, now)` → sets `factor_two=true` |
| **Validation** | `FlexToken::is_valid(now)` → `factor_one && factor_two && is_alive(now)` |
| **Replay Protection** | Timestamp window + constant-time HMAC compare |

**Code Evidence:** `token.cpp` lines 84-182 (`mint_flex()` + `verify_flex()`)

**FlexToken Structure:**
```cpp
struct FlexToken {
    uint8_t   source_room;
    uint8_t   target_room;
    int64_t   issued_at;
    int64_t   expires_at;      // issued_at + 30s
    TokenHash token_hash;      // HMAC-SHA256
    bool factor_one;   // Set at mint by source room
    mutable bool factor_two;  // Set by verify_flex() on success
    
    bool is_alive(int64_t now_ms) const {
        return (now_ms >= issued_at) && (now_ms <= expires_at);
    }
    bool is_valid(int64_t now_ms) const {
        return factor_one && factor_two && is_alive(now_ms);
    }
};
```

---

## 3. CERTIFICATE & CREDENTIAL TYPES

### 3.1 Credential Inventory

| Credential | Type | Issuer | Verifier | Lifetime | Revocation |
|------------|------|--------|----------|----------|------------|
| **TOTP** | 6-digit code | Room 0 → Room 1 | Room 1 `TOTPDeliveryStore` | ~5 min (per delivery) | Auto-expire + `presented` flag |
| **UndisputedCoin** | 32-byte HMAC | Room 0 (master) | Python Judge (HMAC) | Per session | Seed wiped on use |
| **FlexToken** | 32-byte HMAC | Any room (mint) | `TokenEngine::verify_flex()` | 30 seconds | Timestamp expiry |
| **Warrant** | Struct + signature | Room 2 (Judge) | `Warrant::valid()` + ERM | 24 hours | `executed` flag |
| **Green Light** | Struct + signature | Room 2 (Judge) | `GreenLight::valid()` + ERM | 5 minutes | `mark_executed()` |
| **Coin (SIT)** | 68-char string | Room 5 SIT | Rooms fetch via port 7778 | Until rotation | Rotation invalidates old |

### 3.2 Certificate Validation Points

| Validation Point | Component | Crypto | Status |
|------------------|-----------|--------|--------|
| TOTP delivery signature | Room 1 `TOTPDeliveryStore` | HMAC-SHA256 | ✅ Implemented |
| TOTP code verification | Room 1 `TOTPDeliveryStore` | HMAC-SHA256 (code_mac) | ✅ Implemented |
| UndisputedCoin verification | Python Judge Server | HMAC-SHA256 | ✅ Implemented (not wired) |
| UndisputedCoin verification | C++ LawGic | **NONE** | ❌ Boolean flag only |
| FlexToken mint | `TokenEngine::mint_flex()` | HMAC-SHA256 | ✅ Implemented |
| FlexToken verify | `TokenEngine::verify_flex()` | HMAC-SHA256 (const-time) | ✅ Implemented |
| FlexToken verify (PredatorGate) | `PredatorGate::validate_flex()` | HMAC-SHA256 + fuel | ✅ Implemented |
| UndisputedCoin verify (PredatorGate) | `PredatorGate::validate_undisputed()` | HMAC-SHA256 + fuel | ✅ Implemented |
| Warrant validation | `Warrant::valid()` | Structural + signature field | ⚠️ No crypto verify |
| Green Light validation | `GreenLight::valid()` | Structural + signature field | ⚠️ No crypto verify |
| 3FA validation (LawGic) | `LawGic::validate_3fa()` | **NONE** | ❌ Boolean flags only |

---

## 4. EXPIRATION & REVOCATION

### 4.1 Expiration Policies

| Credential | Expiry Mechanism | Max Lifetime |
|------------|------------------|--------------|
| TOTP | `expires_at_ms` in delivery | ~5 minutes |
| UndisputedCoin | Session-bound (no explicit expiry) | Until dissolve/deny |
| FlexToken | `issued_at + 30s` | 30 seconds |
| Warrant | `issued_at_ms + 86400000` (24h) | 24 hours |
| Green Light | `issued_at_ms + 300000` (5min) | 5 minutes |
| SIT Coin | Until `rotate_coin()` called | Indefinite |

### 4.2 Revocation Mechanisms

| Credential | Revocation Method |
|------------|-------------------|
| TOTP | `presented=true` → entry erased on validation |
| UndisputedCoin | `dissolve()` (GRANT) or `deny()` (DENY) → seed wiped |
| FlexToken | Timestamp expiry (no active revocation) |
| Warrant | `executed=true` → ERM `mark_executed()` removes Green Light |
| Green Light | `mark_executed(target_id)` → shifts array, decrements count |
| SIT Coin | `rotate_coin()` → archives old, mints new |

### 4.3 Replay Protection

| Credential | Replay Protection |
|------------|-------------------|
| TOTP | `presented` flag + `expires_at_ms` + constant-time MAC compare |
| UndisputedCoin | Seed disposable (wiped on use) + timestamp in HMAC |
| FlexToken | 30s window + constant-time HMAC compare + timestamp in message |
| Warrant | `executed` flag + `expires_at_ms` + `warrant_id` uniqueness |
| Green Light | `expires_at_ms` (5 min) + `gl_id` uniqueness + warrant linkage |
| SIT Coin | Rotation counter + active flag |

---

## 5. CRITICAL GAPS

### 5.1 C++ LawGic 3FA Validation — NO CRYPTOGRAPHIC VERIFICATION

```cpp
// room_core.cpp (LawGic) lines 405-420
bool LawGic::validate_3fa(const std::string& session_id) {
    auto& s = sessions_3fa_[session_id];
    bool ok = s.totp_passed 
           && s.undisputed_received 
           && s.flex_received;  // ← BOOLEAN FLAGS ONLY
    return ok;
}
```

**Impact:** LawGic issues Warrants/Green Lights based on boolean flags only. No HMAC verification of UndisputedCoin or FlexToken signatures occurs in the C++ path.

### 5.2 Python Judge Server — ONLY PROPER VALIDATION BUT NOT WIRED

```python
# judge_server.py lines 130-161
def _validate_token(self, token_data, token_type):
    if TEST_MODE:  # ← BYPASSES ALL CRYPTO
        return True
    expected = self._compute_sig(token, token_type)
    if signature != expected:
        return False
    return True
```

**Impact:** Only component with proper HMAC-SHA256 validation for UndisputedCoin + FlexToken, but:
1. `TEST_MODE` bypasses all crypto (`SOVEREIGN_TEST_MODE=1`)
2. Not wired into daemon (`JudgeBridge` created but never called)
3. Hardcoded `SECRET_KEY` in source
4. Socket permissions 0666 (world-writable)

### 5.3 Warrant/Green Light Structural Validation Only

```cpp
// green_light_trigger.cpp lines 236-249
bool GreenLightTrigger::validate_green_light(const GreenLight& gl) const {
    if (!gl.valid()) return false;  // Structural only
    if (!has_warrant(gl.warrant_id)) return false;  // Map lookup only
    return true;  // NO SIGNATURE VERIFICATION
}
```

**GreenLight::valid()** (mesh_types.h) only checks:
- Non-empty fields
- `issued_by == 2` (Room 2)
- Not expired
- **NO CRYPTOGRAPHIC VERIFICATION** of `judge_signature`

---

## 6. PRODUCTION REQUIREMENTS

### 6.1 Must Fix Before Production
1. **C++ LawGic 3FA validation** → Call `TokenEngine::verify_flex()` and proper UndisputedCoin verification
2. **Wire JudgeBridge** → Connect C++ LawGic to Python Judge Server
3. **Remove TEST_MODE** → Delete `SOVEREIGN_TEST_MODE` bypass
4. **Externalize SECRET_KEY** → Environment variable / secure vault
5. **Fix socket permissions** → 0700 not 0666
6. **Add Warrant/GL signature verification** → Verify `judge_signature` in `validate_green_light()` and `validate_warrant()`

### 6.2 Certificate Authority Model
| Role | Responsibility |
|------|----------------|
| **Room 0 (Sovereign Fuel)** | Root CA — holds master secret, issues UndisputedCoin |
| **Room 1 (3FA-CRT)** | Registration Authority — TOTP delivery, Flex minting |
| **Room 2 (LawGic/Judge)** | Validation Authority — verifies 3FA, issues Warrant/GL |
| **TokenEngine** | Crypto Engine — HMAC-SHA256 for all token operations |
| **PredatorGate** | Enforcement Gate — validates tokens with fuel cost |

---

## 7. SYNTHETIC CREDENTIALS FOR PoC

### 7.1 Test Master Secret
```cpp
// Test-only — never use in production
constexpr uint8_t TEST_MASTER_SECRET[32] = {
    0x01,0x02,0x03,0x04,0x05,0x06,0x07,0x08,
    0x09,0x0A,0x0B,0x0C,0x0D,0x0E,0x0F,0x10,
    0x11,0x12,0x13,0x14,0x15,0x16,0x17,0x18,
    0x19,0x1A,0x1B,0x1C,0x1D,0x1E,0x1F,0x20
};
```

### 7.2 Test TERMUX_DNA
```cpp
constexpr char TEST_TERMUX_DNA[] = "TEST_DNA_CHANGE_IN_PRODUCTION";
```

### 7.3 Test Credential Generation
```python
# Python helper for PoC synthetic credentials
import hmac, hashlib, time, json

TEST_SECRET = b"TEST_MASTER_SECRET_32_BYTES_KEY!!"

def mint_flex(source, target, ts):
    msg = bytes([source, target]) + ts.to_bytes(8, 'big')
    return hmac.new(TEST_SECRET, msg, hashlib.sha256).digest()

def mint_undisputed(seed, ts):
    msg = seed + ts.to_bytes(8, 'big')
    return hmac.new(TEST_SECRET, msg, hashlib.sha256).digest()

def sign_judge_ruling(ruling_id, session_id, coin_ok, flex_ok, ts):
    msg = f"{ruling_id}:{session_id}:{coin_ok}:{flex_ok}:{ts}"
    return hmac.new(TEST_SECRET, msg.encode(), hashlib.sha256).hexdigest()
```

---

## 8. CONCLUSION

**The 3FA system is architecturally sound but cryptographically hollow in the C++ enforcement path.** The Python Judge Server implements proper HMAC-SHA256 validation but is disconnected. The C++ LawGic only checks boolean flags.

**For SEU PoC:** Use real `TokenEngine` HMAC-SHA256 for FlexToken mint/verify. Mock Python Judge with proper crypto. Demonstrate the gap between boolean-only (current C++) and HMAC-verified (required).

---

*Prepared by: SEU PoC Development Agent*  
*Date: 2026-12-04*  
*Authority: Founder retains sole final authority*  
*File: `/root/FlowStation-CommandCenter/repos/AI-FlowStation/seu_poc/3FA_CERTIFICATE_INVENTORY.md`*