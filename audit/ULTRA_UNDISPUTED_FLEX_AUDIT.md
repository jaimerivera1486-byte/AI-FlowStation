# ULTRA_UNDISPUTED_FLEX_AUDIT.md
## ULTRA Mission — UNDISPUTED/FLEX Dual-Lock Audit

**Classification:** ULTRA — Read-Only Architecture Investigation  
**Date:** 2026-12-03  
**Authority:** Founder — Sole Final Decision-Maker  
**Status:** COMPLETE — Evidence-based dual-lock audit

---

## 1. EXECUTIVE SUMMARY

This audit examines the **UNDISPUTED/FLEX dual-lock authorization system** — the core dual-lock mechanism that the Founder's doctrine requires for all recovery operations, reset authorization, lateral movement prevention, and restoration of trusted authority.

**Finding:** The dual-lock mechanism is **architecturally designed but cryptographically broken**. The UNDISPUTED/FLEX two-factor validation exists structurally (boolean flags) but **lacks cryptographic verification in the critical path** (LawGic C++). The Python Judge Server implements proper HMAC-SHA256 validation but is not wired into the daemon.

---

## 2. UNDISPUTED TOKEN — DESIGN VS IMPLEMENTATION

### 2.1 Design Specification (Recovered from Source)

**UndisputedCoin** — Master Credential
- **Algorithm:** HMAC-SHA256 with 6-component derivation
- **Components:** Master Secret, Hardware DNA, Flow Cycle, Sector ID, Entropy, Tick Salt
- **Output:** 32-byte `undisputed_coin` (HMAC-SHA256)
- **Tick Salt:** 16 bytes, 0.27s lifetime, `RAND_bytes()`
- **Decoy Layer:** SHA256(master_secret|termux_dna|timestamp), 3hr rotation
- **Dissolve/Deny:** Seed wiped, master_key survives for SIT routing

### 2.2 Implementation — UNDISPUTED COIN

| Component | Source | Status | Evidence |
|-----------|--------|--------|----------|
| **C++ UndisputedCoin** | `src/burners/undisputed_coin.cpp/hpp` | ✅ Complete | 6-component HMAC derivation |
| **Feature/rebrand version** | `feature/rebrand` branch | ✅ EVP_MAC | Modern OpenSSL API |
| **Clean version** | `fix/restore-core-build` | ✅ HMAC_CTX | Historical |
| **Python Judge** | `judge_server.py` | ✅ HMAC-SHA256 | `_validate_token()` |
| **Python ERM** | `erm_server.py` | ❌ Not used | Only scores evidence |
| **Triage Monitus** | `monitus_proof_engine.cpp` | ✅ HMAC-SHA256 | 6-component derivation |

### 2.3 UndisputedCoin Derivation (6-Component HMAC)

```cpp
// monitus_proof_engine.cpp:57-120 (Triage Monitus) — HMAC-SHA256
// src/burners/undisputed_coin.cpp:202-282 (Sovereign_PEU) — HMAC-SHA256

Components:
1. Master Secret
2. Hardware DNA (termux_dna)  
3. Flow Cycle (8 bytes, big-endian)
4. Sector ID (1 byte)
5. Entropy (user-provided)
6. Tick Salt (16 bytes, 0.27s lifetime, RAND_bytes)

Separator: 0xFF, 0xFE between components
HMAC Key: authority_id (Triage) / sovereign_orcid (Sovereign_PEU)
Algorithm: HMAC-SHA256
Output: 32-byte undisputed_coin
```

### 2.4 Decoy Layer
- **Algorithm:** SHA256(master_secret | termux_dna | timestamp)
- **Rotation:** 3 hours (COIN_ROTATION_SECONDS)
- **Purpose:** Honeypot — attackers get decoy, real UndisputedCoin hidden
- **Tag:** "SOVEREIGN:" + first 16 bytes of ORCID (hex)

---

## 3. FLEX TOKEN — DESIGN VS IMPLEMENTATION

### 3.1 Design Specification

**FlexToken** — Room-to-Room Working Credential
- **Algorithm:** HMAC-SHA256 (master secret)
- **Message Format:** `[source_room(1)][target_room(1)][timestamp(8 bytes BE)]` = 10 bytes
- **TTL:** 30 seconds (TokenEngine) / 60 seconds (FCFlowCore)
- **Two-Factor Design:**
  - `factor_one`: Source room vouched (set at mint by minting room)
  - `factor_two`: HMAC hash verified (set by `TokenEngine::verify_flex()`)
- **Requirement:** BOTH factors must be true — one factor is not enough

### 3.2 Implementation — TokenEngine (Sovereign_PEU)

```cpp
// token.cpp:85-130 — mint_flex()
FlexToken TokenEngine::mint_flex(uint8_t source_room, uint8_t target_room, int64_t timestamp) {
    FlexToken token{};
    token.source_room = source_room;
    token.target_room = target_room;
    token.issued_at   = timestamp;
    token.expires_at  = timestamp + FLEX_TTL_SECONDS;  // 30 seconds
    token.factor_one = true;   // Source room vouched at mint
    token.factor_two = false;  // Set by verify_flex() on successful HMAC verify
    
    // HMAC-SHA256(master_secret, [source|target|timestamp])
    hmac_sha256(secret_, secret_len_, message, message_len, token.token_hash.data());
    return token;
}

// token.cpp:135-182 — verify_flex() — PROPER HMAC VALIDATION
bool TokenEngine::verify_flex(const FlexToken& token, int64_t now) {
    // 1. Check time window
    if (!token.is_alive(now)) return false;
    
    // 2. Re-derive expected HMAC
    // 3. Constant-time compare (XOR + diff == 0)
    // 4. Set factor_two = true on success
    if (diff == 0) {
        token.factor_two = true;  // ← ONLY SET HERE ON SUCCESS
        return true;
    }
    return false;
}
```

### 3.3 Implementation — FCFlowCore (REGRESSION)

```cpp
// fc_flow_core.cpp:97-120 — MINT TOKEN (REGRESSION)
FlexToken FCFlowCore::mint_token(uint8_t room_id, uint32_t energy) {
    FlexToken token{};
    token.source_room = room_id;
    token.target_room = 2;           // Always routes to R2 first
    token.issued_at   = ts;
    token.expires_at  = ts + TOKEN_TTL_SECONDS;  // 60 seconds
    token.factor_one = true;   // ← SET AT MINT
    token.factor_two = true;   // ← SET AT MINT (REGRESSION!)
    token.token_hash  = simple_hash(room_id, ts);  // DETERMINISTIC, NOT HMAC!
    return token;
}
```

**REGRESSION FOUND:** FCFlowCore `mint_token()`:
- Sets `factor_two = true` at mint time (bypasses verification)
- Uses `simple_hash()` — deterministic `(room_id * 17 + ts + i) & 0xFF` — **NOT HMAC**
- **Bypasses entire two-factor design**

---

## 4. DUAL-LOCK ENFORCEMENT — CRITICAL GAPS

### 4.1 LawGic 3FA Validation (Room 2 — Judge)

```cpp
// room_core.cpp:405-420
bool LawGic::validate_3fa(const std::string& session_id) {
    auto& s = sessions_3fa_[session_id];
    bool ok = s.totp_passed 
           && s.undisputed_received 
           && s.flex_received;  // ← BOOLEAN FLAGS ONLY
    return ok;
}
```

**CRITICAL GAP:** `validate_3fa()` only checks **boolean flags** — no cryptographic verification of UndisputedCoin or FlexToken signatures.

### 4.2 Green Light Issuance (LawGic)

```cpp
// room_core.cpp:420-434
bool LawGic::issue_green_light(const std::string& warrant_id, const std::string& action, int64_t now_ms) {
    if (warrant_id.empty()) return false;  // ONLY CHECK
    log("GREEN LIGHT — warrant=" + warrant_id + " action=" + action);
    relay_to_room_zero("GREEN_LIGHT:warrant=" + warrant_id + ":action=" + action);
    return true;
}
```

**CRITICAL GAP:** `issue_green_light()` only checks `warrant_id.empty()` — **NO CRYPTOGRAPHIC VALIDATION** of UNDISPUTED or FLEX tokens.

### 4.3 GreenLightTrigger Validation

```cpp
// green_light_trigger.cpp:182-188
bool GreenLightTrigger::validate_green_light(const GreenLight& gl) const {
    if (!gl.valid()) return false;  // Structural only
    if (!has_warrant(gl.warrant_id)) return false;  // Map lookup only
    return true;  // NO SIGNATURE VERIFICATION
}
```

**GreenLight::valid()** (mesh_types.h:10-20) only checks:
- Non-empty fields
- `issued_by == 2` (Room 2)
- Not expired

**NO CRYPTOGRAPHIC VERIFICATION** of judge_signature or token signatures.

---

## 4.4 Python Judge Server — ONLY PROPER VALIDATION (BUT NOT WIRED)

```python
# judge_server.py:130-161
def _validate_token(self, token_data, token_type):
    if TEST_MODE:  # ← BYPASSES ALL CRYPTO
        return True
    
    # HMAC-SHA256 verification
    expected = self._compute_sig(token, token_type)
    if signature != expected:
        return False
    return True
```

**Python Judge Server is the ONLY component with proper HMAC-SHA256 validation** — but:
1. **TEST_MODE bypasses all crypto** (`SOVEREIGN_TEST_MODE=1`)
2. **Not wired into daemon** — JudgeBridge created but never called
3. **Hardcoded SECRET_KEY** in source code
4. **Socket 0666** — world writable

---

## 4. Triage Monitus — D3 HMAC/XOR DISCREPANCY

### 6.1 ProofEngine (HMAC-SHA256) — CORRECT
```cpp
// monitus_proof_engine.cpp:122-160
std::array<uint8_t, 32> MonitusProofEngine::generate_proof_signature(...) {
    // HMAC-SHA256 using master_secret
    HMAC(EVP_sha256(), master_secret_, ..., proof_signature);
}
```

### 6.2 ExecutorNode Verification — XOR (BROKEN)

```cpp
// executor_node.cpp:71-91
bool ExecutorNode::verify_proof_signature(...) {
    // XOR the two witness outputs (simple but effective)
    for (size_t i = 0; i < 32; ++i) {
        expected_signature[i] = witness_a.undisputed_coin[i] ^ witness_b.challenge_hash[i];
    }
    // Constant-time comparison of XOR result
    return (diff == 0);
}
```

**CRITICAL MISMATCH:** ProofEngine generates **HMAC-SHA256**, ExecutorNode verifies with **XOR**. 

**Tests pass only because test_dual_crypto.cpp constructs XOR signatures.**

---

## 4. UNDISPUTED/FLEX INTEGRATION — THE DUAL-LOCK REALITY

### 6.1 Intended Dual-Lock Flow (Founder Doctrine)

```
┌─────────────────────────────────────────────────────────────────────────────┐
│                         INTENDED DUAL-LOCK FLOW                             │
└─────────────────────────────────────────────────────────────────────────────┘

┌─────────────┐     ┌─────────────┐     ┌─────────────┐     ┌─────────────┐
│   Client    │────►│   Room 1    │────►│   Room 2    │────►│   Room 2    │
│  (Operator) │ 3FA │  (3FA Cert) │ TOTP│  LawGic     │ GL  │ GreenLight  │
│             │────►│             │────►│  (Judge)    │────►│ Trigger     │
└─────────────┘     └─────────────┘     └─────────────┘     └─────────────┘
       │                   │                   │                   │
       ▼                   ▼                   ▼                   ▼
  TOTP +              Session            validate_3fa()        issue_warrant()
  Undisputed-        3FA state           issue_ruling()        issue_green_light()
  Coin +                                           HMAC-SHA256    HMAC-SHA256
  FlexToken                                                         HMAC-SHA256
                                                                  │
                                                                  ▼
                                                        ┌─────────────────┐
                                                        │   GreenLight    │
                                                        │   Trigger       │
                                                        │                 │
                                                        │ validate_green_ │
                                                        │   light()       │
                                                        │   (structural)  │
                                                        │   → Buzzkill    │
                                                        └─────────────────┘
```

### 6.2 Actual Implementation (What Exists)

| Step | Component | Validation | Status |
|------|-----------|------------|--------|
| 1. TOTP | Room 1 → Room 2 | Boolean flag stored | ✅ Stored |
| 2. UndisputedCoin | Room 1 → Room 2 | Boolean flag stored | ✅ Stored |
| 3. FlexToken | Room 1 → Room 2 | Boolean flag stored | ✅ Stored |
| 4. **validate_3fa()** | LawGic | **Boolean AND only** | ❌ **NO CRYPTO** |
| 5. **issue_warrant()** | LawGic | **Only warrant_id.empty()** | ❌ **NO CRYPTO** |
| 6. **issue_green_light()** | LawGic | **Only warrant_id.empty()** | ❌ **NO CRYPTO** |
| 7. **validate_green_light()** | GreenLightTrigger | **Structural only** | ❌ **NO CRYPTO** |
| 8. **Buzzkill.execute()** | Buzzkill | `erm_->has_warrant() && has_green_light()` | Depends on ERM |

**VERDICT:** The dual-lock is **structurally present but cryptographically hollow**. The UNDISPUTED/FLEX tokens are collected and stored, but **never cryptographically verified** in the C++ LawGic path.

---

## 7. UNDISPUTED/FLEX IN ENFORCEMENT CHAIN

### 7.1 Buzzkill Enforcement (Requires ERM)

```cpp
// buzzkill.cpp:82-105
BuzzResult Buzzkill::execute(...) {
    // VALIDATE WARRANT
    if (!erm_->has_warrant(target_id, now_ms)) return NO_WARRANT;
    
    // VALIDATE GREEN LIGHT
    if (!erm_->has_green_light(target_id, now_ms)) return NO_WARRANT;
    
    // ... execute zap
}
```

**Dependency Chain:** Buzzkill → ERM (warrant + GL) → LawGic (issued warrant/GL) → 3FA validation

**Broken Link:** If ERM stub returns false (D4), enforcement never fires.

---

## 8. FCFlowCore — REGRESSION IN DUAL-LOCK

### 7.1 FCFlowCore::mint_token() — REGRESSION

```cpp
// fc_flow_core.cpp:97-120
FlexToken FCFlowCore::mint_token(uint8_t room_id, uint32_t energy) {
    FlexToken token{};
    token.source_room = room_id;
    token.target_room = 2;           // Always routes to R2 first
    token.issued_at   = ts;
    token.expires_at  = ts + TOKEN_TTL_SECONDS;  // 60 seconds
    token.factor_one = true;   // ← SET AT MINT
    token.factor_two = true;   // ← SET AT MINT (REGRESSION!)
    token.token_hash  = simple_hash(room_id, ts);  // DETERMINISTIC, NOT HMAC!
    return token;
}
```

**REGRESSION:** 
- `factor_two = true` at mint (bypasses verification)
- `simple_hash()` — deterministic `(room_id * 17 + ts + i) & 0xFF` — **NOT HMAC**
- **Bypasses entire two-factor design**

---

## 8. UNDISPUTED/FLEX IN CROSS-DIVISION CONTEXT

| Division | UNDISPUTED Implementation | FLEX Implementation | Dual-Lock Status |
|----------|---------------------------|---------------------|------------------|
| **D1 (Sovereign_PEU)** | Full HMAC-SHA256 (6-component) | TokenEngine HMAC-SHA256 | **Broken** — boolean only in LawGic |
| **D2 (Sovereign_FC_FLOWStation)** | ❌ Not implemented | Python burner_gate.py (no HMAC) | **BROKEN** |
| **D3 (Triage_Monitus)** | ProofEngine HMAC-SHA256 | SHA-256 challenge | **BROKEN** — XOR vs HMAC |
| **D4 (FC_FLOW-)** | ❌ Not implemented | FlexToken (libsodium) | **BROKEN** — ERM stub |

---

## 9. UNDISPUTED/FLEX DUAL-LOCK AUDIT SUMMARY

| Requirement | Intended | Implemented | Status |
|-------------|----------|-------------|--------|
| **UNDISPUTED HMAC-SHA256** | 6-component HMAC | ✅ ProofEngine, TokenEngine, UndisputedCoin | ✅ IMPLEMENTED |
| **FLEX HMAC-SHA256** | HMAC-SHA256 | ✅ TokenEngine | ✅ IMPLEMENTED |
| **Dual-lock on recovery** | Both required | ❌ Boolean only in LawGic | **BROKEN** |
| **Dual-lock on lateral movement** | Both required | ❌ Only FLEX validated in PredatorGate | **BROKEN** |
| **Dual-lock on restoration** | Both required | ❌ Not enforced | **BROKEN** |
| **3FA Validation** | TOTP+Undisputed+Flex | Boolean flags only | **BROKEN** |
| **Warrant Issuance** | Requires 3FA | Only warrant_id check | **BROKEN** |
| **Green Light Issuance** | Requires Warrant | Only warrant_id.empty() | **BROKEN** |
| **GL Validation** | Crypto verification | Structural only | **BROKEN** |
| **Buzzkill Enforcement** | Warrant+GL from ERM | Works if ERM works | **DEPENDS ON ERM** |
| **FCFlowCore mint_token** | Two-factor + HMAC | Regression: factor_two=true, simple_hash | **REGRESSION** |
| **Triage D3 Executor** | HMAC verification | XOR verification | **BROKEN** |

---

## 10. VERIFICATION MATRIX

| Component | UNDISPUTED HMAC | FLEX HMAC | Dual-Lock Enforced | Crypto Verified |
|-----------|-----------------|-----------|-------------------|-----------------|
| LawGic (C++) | ✅ Collected | ✅ Collected | ❌ Boolean only | ❌ NO |
| Python Judge Server | ✅ HMAC-SHA256 | ✅ HMAC-SHA256 | ✅ Proper | ⚠️ NOT WIRED |
| TokenEngine | ✅ HMAC-SHA256 | ✅ HMAC-SHA256 | ✅ factor_two on verify | ✅ PROPER |
| FCFlowCore | ❌ simple_hash | ❌ simple_hash | ❌ factor_two at mint | **REGRESSION** |
| Triage ProofEngine | ✅ HMAC-SHA256 | ✅ SHA-256 | ❌ XOR verify | **BROKEN** |
| Triage Executor | N/A | N/A | ❌ XOR verify | **BROKEN** |
| FCFlowCore mint_token | ❌ simple_hash | ❌ simple_hash | ❌ factor_two=true | **REGRESSION** |
| Triage ProofEngine | ✅ HMAC-SHA256 | ✅ SHA-256 | ❌ XOR verify | **BROKEN** |

---

## 11. VERDICT

**The UNDISPUTED/FLEX dual-lock mechanism is ARCHITECTURALLY DESIGNED but CRYPTOGRAPHICALLY HOLLOW in the critical enforcement path.**

| Layer | Dual-Lock Status |
|-------|------------------|
| **Token Generation** | ✅ Proper HMAC-SHA256 (TokenEngine, UndisputedCoin, ProofEngine) |
| **Token Collection** | ✅ Stored in LawGic sessions |
| **Validation (LawGic)** | ❌ **Boolean flags only — NO CRYPTO** |
| **Warrant Issuance** | ❌ Only `warrant_id.empty()` check |
| **Green Light Issuance** | ❌ Only `warrant_id.empty()` check |
| **GL Validation** | ❌ Structural only, no signature verify |
| **Buzzkill Enforcement** | Depends on ERM (works if ERM functional) |
| **FCFlowCore** | **REGRESSION** — factor_two=true at mint, simple_hash |
| **Triage D3** | **BROKEN** — HMAC vs XOR mismatch |
| **D4 FC_FLOW-** | **BROKEN** — ERM stub, EvoFuse stub |

**VERDICT:** The dual-lock mechanism is **architecturally designed but cryptographically hollow** in the critical enforcement path. The only proper HMAC validation exists in:
1. TokenEngine (mint/verify)
2. Python Judge Server (but not wired)
2. Triage ProofEngine (but Executor uses XOR)

**The dual-lock is effectively bypassed in the critical path: LawGic → GreenLightTrigger → Buzzkill.**

---

*Prepared by: Nemotron 3 Ultra 550B A55B (ULTRA)*  
*Date: 2026-12-03*  
*Authority: Founder retains sole final authority*  
*Classification: ULTRA — Read-Only Architecture Investigation*  
*File: `/root/FlowStation-CommandCenter/repos/AI-FlowStation/audit/ULTRA_UNDISPUTED_FLEX_AUDIT.md`*