# W3_ARBITRATOR_TOKEN_INTEGRATION.md
## Central Arbitrator Hub Token Integration — Token Roles & Authority Mapping

**Mission**: ULTRA WINDOW 3 — Complete Token Inventory, Cryptographic Strength Ranking & Best Implementation Recovery  
**Date**: 2026-12-04  
**Classification**: INDEPENDENT SECURITY INVESTIGATION — READ-ONLY  

---

## EXECUTIVE SUMMARY

This document maps how the strongest token systems (D1 C++ UNDISPUTED + FLEX) integrate with the proposed **Central Arbitrator Hub** — the architectural component that coordinates authority decisions across all divisions.

**Key Principle**: **"A token must not automatically be treated as a warrant or Green Light."** Each token type has a specific, limited role in the authority chain.

---

## TOKEN ROLE TAXONOMY

### Token Classification by Function

| Token Type | Purpose | Proves | Authorizes | Lifetime |
|------------|---------|--------|------------|----------|
| **UNDISPUTED Coin** | External identity → Room 0 entry | Identity + hardware binding | Room 0 access only | 0.27s (core) / 3hr (decoy) |
| **FLEX Token** | Internal room-to-room auth | Source room vouches + HMAC valid | Room-to-room movement | 30 seconds |
| **Warrant** | Formal accusation + authority to act | Judge signature + evidence hash | Buzzkill execution (with GL) | 24 hours |
| **Green Light** | Execution permission | Judge signature + warrant reference | Buzzkill fire (with warrant) | 5 minutes |
| **Judge Ruling** | Judicial decision | HMAC signature (Room 2) | Warrant/GL issuance | 1 hour |
| **Judge Signature** | Cryptographic authorization | Room 2 HMAC authority | Warrant/GL/ruling auth | Per-ruling |
| **Judge Signature (Python)** | HMAC-SHA256(SECRET_KEY, ruling_data) | Python Judge authority | Warrant/GL/ruling auth | Per-ruling |
| **FLEX factor_one** | Source room vouched | Set at mint | Room-to-room (with factor_two) | 30s |
| **FLEX factor_two** | HMAC verified | Set by verify_flex() | Room-to-room (with factor_one) | 30s |
| **Warrant Signature** | Judge HMAC on warrant | Links warrant to Judge | Green Light issuance | 24h |
| **GL Signature** | Judge HMAC on GL | Links GL to Judge | Buzzkill execution | 5 min |
| **PredatorGate Token** | Burner gate auth | Gate key HMAC | Burner gate admit | 30s |
| **Monitus Proof** | Dual-lock proof | HMAC-SHA256 (6-comp) | ExecutorNode execution | Flow cycle |
| **CrossBolt** | PIN A/B verification | PIN A HMAC + PIN B SHA-256 | CrossBolt verification | Freshness window |
| **Transfer Token** | Value transfer | KEK HMAC-SHA256 | Value movement | Expiry timestamp |
| **Boot Key** | Room boot auth | /dev/urandom | Room socket auth | Rotation cycle |

---

## TOKEN ROLES IN CENTRAL ARBITRATOR HUB

### Arbitrator Hub Authority Chain

```
┌─────────────────────────────────────────────────────────────────┐
│                    CENTRAL ARBITRATOR HUB                       │
│  (Proposed architectural component for cross-division coord)   │
└──────────────────────────┬──────────────────────────────────────┘
                           │
           ┌───────────────┼───────────────┐
           ▼               ▼               ▼
    ┌─────────────┐ ┌─────────────┐ ┌─────────────┐
    │  WARRANT    │ │ GREEN LIGHT │ │  JUDGE      │
    │  VALIDATION │ │  VALIDATION │ │  RULING     │
    └──────┬──────┘ └──────┬──────┘ └──────┬──────┘
           │               │               │
           ▼               ▼               ▼
    ┌─────────────────────────────────────────────────┐
    │           TOKEN VERIFICATION LAYER              │
    │  UNDISPUTED  │  FLEX  │  WARRANT  │  GL  │ JUDGE │
    └─────────────────────────────────────────────────┘
           │               │               │
           ▼               ▼               ▼
    ┌─────────────┐ ┌─────────────┐ ┌─────────────┐
    │  ENFORCEMENT│ │  EVIDENCE   │ │  RECOVERY   │
    │  (BUZZKILL) │ │  (ERM)      │ │  (SCRAMBLE) │
    └─────────────┘ └─────────────┘ └─────────────┘
```

---

## TOKEN INTEGRATION SPECIFICATIONS

### 1. WARRANT VALIDATION PATH

#### Token Flow
```
External Actor → UNDISPUTED Coin → Room 0 (Apex) → Room 2 (Judge)
                                                      │
                                                      ▼
                              ┌─────────────────────────────┐
                              │      JUDGE (Room 2)         │
                              │  • Validates UNDISPUTED     │
                              │  • Validates FLEX (3FA)     │
                              │  • Issues Warrant           │
                              │    - warrant_id: WRT_<ts>   │
                              │    - judge_signature (HMAC) │
                              │    - evidence_hash          │
                              │    - expires_at_ms (24hr)   │
                              └──────────────┬──────────────┘
                                             │
                                             ▼
                              ┌─────────────────────────────┐
                              │      GREEN LIGHT TRIGGER      │
                              │  • Validates Warrant exists   │
                              │  • Issues Green Light         │
                              │    - gl_id: GL_<ts>           │
                              │    - judge_signature (HMAC)   │
                              │    - warrant_id ref           │
                              │    - expires_at_ms (5 min)    │
                              └──────────────┬──────────────┘
                                             │
                                             ▼
                              ┌─────────────────────────────┐
                              │        BUZZKILL (ERM)        │
                              │  • Requires Warrant + GL      │
                              │  • ERM.has_warrant() +        │
                              │    ERM.has_green_light()      │
                              │  • Executes enforcement       │
                              └────────────────────────────────┘
```

#### Token Requirements for Warrant Path
| Token | Required At | Validates | Produces |
|-------|-------------|-----------|----------|
| UNDISPUTED | Room 0 → Room 2 | External identity + hardware | Warrant issuance |
| FLEX (3FA) | Room 3/4 → Room 2 | 3FA complete (coin + flex) | Warrant issuance |
| Warrant | Room 2 → All | Judge authority + evidence | Green Light basis |
| Green Light | Room 2 → Buzzkill | Judge authorization | Buzzkill execution |

---

### 2. GREEN LIGHT VALIDATION PATH

#### Green Light Trigger (D1 GreenLightTrigger)
```cpp
// green_light_trigger.cpp:52-72
bool GreenLightTrigger::issue_green_light(
    const std::string& session_id,
    const std::string& target_id,
    const std::string& action,
    const std::string& warrant_id,
    const std::string& judge_signature
) {
    if (room_id_ != 2) return false;  // Only Room 2
    if (!has_warrant(warrant_id)) return false;  // Map lookup ONLY
    // ... creates GreenLight struct, broadcasts via relay
}
```

#### Current Gap: NO SIGNATURE VERIFICATION
```cpp
// green_light_trigger.cpp:120-130
bool GreenLightTrigger::validate_green_light(const GreenLight& gl) const {
    if (!gl.valid()) return false;  // Structural only
    if (!has_warrant(gl.warrant_id)) return false;  // Map lookup ONLY
    return true;  // judge_signature NEVER VERIFIED!
}
```

#### Required Fix for Arbitrator Hub
```cpp
// Required: Add HMAC verification of judge_signature
bool GreenLightTrigger::validate_green_light(const GreenLight& gl) const {
    if (!gl.valid()) return false;
    if (!has_warrant(gl.warrant_id)) return false;
    
    // NEW: Verify judge_signature HMAC
    if (gl.judge_signature.empty()) return false;
    std::string expected = compute_expected_gl_signature(gl);
    if (!constant_time_compare(gl.judge_signature, expected)) {
        return false;
    }
    return true;
}
```

---

### 3. JUDGE RULING INTEGRATION

#### Python Judge Server → C++ JudgeBridge → LawGic
```
Python Judge Server (HMAC Authority)
        │
        │ Unix socket (/tmp/sovereign/judge_python.sock)
        ▼
C++ JudgeBridge (request_ruling)
        │
        ▼
LawGic::issue_ruling() → JudgeRuling (GRANTED/DENIED)
        │
        ▼
LawGic::issue_warrant() → Warrant
        │
        ▼
LawGic::issue_green_light() → Green Light
```

#### Current Gap: JudgeBridge Not Wired
```cpp
// sovereign_daemon.cpp:98 - JudgeBridge constructed but NEVER CALLED
mesh::JudgeBridge judge_bridge(relay, "/tmp/sovereign/judge_python.sock");
// ... never called in main loop (lines 130-200)
```

#### Required Integration
```cpp
// In LawGic::issue_ruling() or daemon main loop:
mesh::JudgeRuling ruling = judge_bridge.request_ruling(
    session_id, undisputed_token, flex_token
);

if (ruling.factors_complete && ruling.coin_verified && ruling.flex_verified) {
    // Use ruling.signature for warrant/GL issuance
    std::string warrant_id = issue_warrant(..., ruling.signature);
    bool gl_ok = issue_green_light(..., ruling.signature);
}
```

---

### 4. ENFORCEMENT TOKEN INTEGRATION (BUZZKILL/CENSOR)

#### Buzzkill (D1) — ERM-Gated Enforcement
```cpp
// buzzkill.cpp:85-105
BuzzResult Buzzkill::execute(...) {
    // VALIDATE WARRANT
    if (!erm_->has_warrant(target_id, now_ms)) return NO_WARRANT;
    
    // VALIDATE GREEN LIGHT
    if (!erm_->has_green_light(target_id, now_ms)) return NO_WARRANT;
    
    // EXECUTE ENFORCEMENT
    // ...
}
```

#### Censor (D4) — Same Pattern, BROKEN BY ERM STUB
```cpp
// censor.cpp:95-110
bool warrant_valid = (erm_ && erm_->has_warrant(target_id, now_ms));
bool green_light_valid = (erm_ && erm_->has_green_light(target_id, now_ms));
// Both ALWAYS FALSE due to erm_stub.hpp
```

#### Required Integration
1. Remove `erm_stub.hpp` from D4 CMakeLists.txt
2. Port D1 ERM to D4 namespace OR implement D4 ERM
3. Wire Censor to real ERM

---

### 5. EVIDENCE/RISK MANAGEMENT (ERM) INTEGRATION

#### ERM Bridge → Python ERM Server
```cpp
// erm_bridge.cpp:91-157
EvidenceBundle ErmBridge::score_with_erm(const EvidenceBundle& raw) {
    // JSON request to Python ERM server
    // Mock fallback: {"score":0.90,"passed":true} on connection failure
}
```

#### Critical Gap: Mock Fallback FAIL-OPEN
```cpp
// erm_bridge.cpp:157
return "{\"score\":0.90,\"passed\":true}";  // FAIL-OPEN!
```

#### Required Fix
```cpp
// Remove mock fallback; fail closed on ERM unreachable
if (connect fails) {
    return "{\"error\":\"ERM_UNREACHABLE\",\"score\":0.0,\"passed\":false}";
}
```

---

### 6. EMERGENCY RECOVERY (SCRAMBLE_BOOT) TOKEN INTEGRATION

#### Boot Key Lifecycle
```
SCRAMBLE_BOOT.init()
    → generate_boot_key() [/dev/urandom 32B]
    → create_room_socket() [abstract namespace]
    → deliver_boot_key() [Unix socket delivery]
    → RAMWiper::secure_zero(boot_key)  // Wipe after delivery

Rotation:
    rotate() → wipe_boot_keys() → destroy_all_sockets() → init()

Halt:
    halt() → wipe_boot_keys() + destroy_all_sockets() + wipe_encrypted_env()
```

#### Token Integration
- **Boot Keys**: 32 bytes from `/dev/urandom`, delivered via Unix socket, wiped after delivery
- **Room Validation**: `validate_room()` uses `PredatorGate.validate_flex()` with minted token
- **War Mode**: `force_recover()` retries until validation passes

#### Arbitrator Hub Integration
```cpp
// Emergency recovery tokens
struct RecoveryToken {
    TokenType type;  // RECOVERY, WAR_RECOVERY, ROTATION
    uint8_t target_room;
    uint8_t boot_key[32];
    int64_t issued_at;
    int64_t expires_at;
    TokenHash auth_hmac;  // HMAC-SHA256(master_secret, data)
};
```

---

### 7. SECTOR-BY-SECTOR EMERGENCY RECOVERY TOKENS

#### Recovery Token Types
| Token | Purpose | Lifetime | Authority |
|-------|---------|----------|-----------|
| **Recovery Token** | Sector recovery after fall | Rotation cycle | Room 0 (Apex) |
| **War Recovery** | Sector recovery in War mode | Until validated | Room 0 (Apex) |
| **Rotation Token** | Mesh rotation auth | Rotation cycle | ScrambleBoot |
| **Rotation Token** | Sector re-validation | Rotation cycle | ScrambleBoot |

#### Recovery Flow
```
Room Fall Detected
        │
        ▼
LawGic.handle_room_fall()
        │
        ├─► TuRF Check (FlexToken validation)
        │     ├─ Invalid FlexToken → TuRF Alert → ZAP
        │     └─ Valid FlexToken → Normal Swarm
        │
        ▼
Room 3 (Retribution) + Room 5 (SIT) deployed
        │
        ▼
Recovery Token issued by Room 0 (Apex)
        │
        ▼
Sector re-validation via Recovery Token
```

---

## TOKEN PROOF REQUIREMENTS FOR ARBITRATOR HUB

### What Each Token Proves

| Token | Proves Identity | Proves Authorization | Authenticates Message | Establishes Trusted State |
|-------|----------------|---------------------|----------------------|--------------------------|
| **UNDISPUTED** | ✅ Identity + HW binding | ✅ Room 0 entry | ✅ (via HMAC) | ✅ Hardware binding |
| **FLEX** | ✅ Room identity | ✅ Room-to-room auth | ✅ (HMAC) | ✅ Room binding |
| **WARRANT** | ✅ Judge authority | ✅ Execution auth | ✅ (Judge sig) | ✅ Evidence bound |
| **GREEN LIGHT** | ✅ Judge authority | ✅ Execution auth | ✅ (Judge sig) | ✅ Warrant bound |
| **JUDGE RULING** | ✅ Judge authority | ✅ Warrant/GL auth | ✅ (HMAC sig) | ✅ Evidence bound |
| **FLEX factor_two** | — | ✅ HMAC verified | — | — |
| **PREDATORGATE TOKEN** | ✅ Room identity | ✅ Gate auth | ✅ HMAC | ✅ Room binding |
| **MONITUS PROOF** | ✅ Authority ID | ✅ Dual-lock | ✅ HMAC | ✅ Flow cycle bound |
| **CROSSBOLT** | ✅ PIN A/B | ✅ Cross-validation | ✅ HMAC/SHA | ✅ Temporal binding |
| **WARRANT SIG** | ✅ Judge auth | ✅ Warrant auth | ✅ HMAC | ✅ Evidence bound |
| **GL SIGNATURE** | ✅ Judge auth | ✅ GL auth | ✅ HMAC | ✅ Warrant bound |

### Token → Arbitrator Hub Mapping

| Hub Function | Required Tokens | Validation |
|--------------|----------------|------------|
| **Warrant Validation** | Warrant + Judge Signature | Judge sig HMAC + warrant validity |
| **Green Light Validation** | GL + Judge Sig + Warrant | GL struct + Judge sig HMAC + warrant map |
| **Judge Referral** | UNDISPUTED + FLEX (3FA) | JudgeBridge → Python Judge |
| **Monitus Evidence** | Monitus Proof | ProofEngine HMAC + ExecutorNode verify |
| **Alarm Relay** | UNDISPUTED + FLEX | Room 0 + PredatorGate |
| **PredatorGate** | UNDISPUTED/FLEX/PredatorToken | TokenEngine/PredatorGate validate |
| **TurfControl AV IN/OUT** | FLEX (TuRF) | FlexToken factor_two |
| **Sector Recovery** | Recovery Token + Boot Key | Boot key + Recovery token HMAC |
| **Fresh Token (Post-Boot)** | Boot Key + Recovery Token | Boot key delivery + HMAC |

---

## INTEGRATION ARCHITECTURE FOR ARBITRATOR HUB

### Proposed Connector Architecture

```
┌────────────────────────────────────────────────────────────────────┐
│                    CENTRAL ARBITRATOR HUB                          │
├────────────────────────────────────────────────────────────────────┤
│  ┌─────────────┐  ┌─────────────┐  ┌─────────────┐  ┌───────────┐ │
│  │  WARRANT    │  │ GREEN LIGHT │  │  JUDGE      │  │ EVIDENCE  │ │
│  │  VALIDATOR  │  │  VALIDATOR  │  │  RULING     │  │  SCORER   │ │
│  └──────┬──────┘  └──────┬──────┘  └──────┬──────┘  └─────┬─────┘ │
│         │               │               │               │       │
│         └───────────────┼───────────────┼───────────────┘       │
│                         ▼               ▼                       │
│              ┌─────────────────────────────┐                    │
│              │      TOKEN VERIFICATION     │                    │
│              │      LAYER (Adapter Pattern)│                    │
│              └──────────────┬──────────────┘                    │
│                             │                                   │
│         ┌───────────────────┼───────────────────┐              │
│         ▼                   ▼                   ▼               │
│  ┌─────────────┐   ┌─────────────┐   ┌─────────────┐          │
│  │  ENFORCEMENT│   │  EVIDENCE   │   │  RECOVERY   │          │
│  │  (BUZZKILL) │   │  (ERM)      │   │  (SCRAMBLE) │          │
│  └─────────────┘   └─────────────┘   └─────────────┘          │
└────────────────────────────────────────────────────────────────┘
```

### Adapter Interfaces for Arbitrator Hub

```cpp
// Core adapter interface for each token system
class TokenSystemAdapter {
public:
    virtual Result<ValidationResult> validate(const Token& token) = 0;
    virtual Result<Token> mint(const MintRequest& req) = 0;
    virtual Result<void> revoke(const TokenId& id) = 0;
    virtual AdapterHealth health_check() = 0;
};

// Specific adapters needed:
class PeuAdapter : public TokenSystemAdapter {  // D5 → D1
    Result<JudgeRuling> request_ruling(...);
    Result<EvidenceBundle> score_evidence(...);
    bool judge_alive();
};

class FcFlowAdapter : public TokenSystemAdapter {  // D5 → D4
    CrossBoltResult crossbolt_verify(...);
    CensorResult censor_enforce(...);
    BlackSealResult isolate/quarantine/cut_fuel();
    ReflexResult trigger(...);
};

class TriageAdapter : public TokenSystemAdapter {  // D5 → D3
    VectorA generate_vector_a(...);
    ProofSignature generate_proof(...);
    CrossoverResult validate_crossover(...);
    ExecutionStatus execute_order(...);
};
```

---

## MISSING INTEGRATION POINTS

### Critical Missing Links

| Missing Link | Current State | Required |
|--------------|---------------|----------|
| **D5 PEU Adapter → D1 Judge/ERM** | STUB (operation-name only) | Unix socket + JSON to Judge/ERM |
| **D5 FC_FLOW Adapter → D4** | STUB (FC_FLOW_CORE_AVAILABLE=FALSE) | C++ bridge to D4 core_engine |
| **D5 Triage Adapter → D3** | STUB (simulated) | C++ bridge to D3 Monitus |
| **D5 Native AI** | STUB (all providers) | llama.cpp / OpenAI / Anthropic |
| **JudgeBridge → Daemon** | Constructed, never called | Wire in daemon main loop |
| **AuthFlow Rooms 1,3,4,5** | Not compiled in daemon | Add to CMakeLists.txt + wire callbacks |
| **ApexPredator** | Not linked in daemon | Add to CMakeLists.txt + wire in daemon |
| **ERM Bridge Mock Fallback** | Returns PASS on failure | Remove mock, fail closed |
| **ERM Stub (D4)** | Always returns false | Remove stub, wire real ERM |
| **D3 ExecutorNode XOR** | Verifies XOR not HMAC | Fix to HMAC-SHA256 |
| **D3 CrossoverNode** | Timing-only validation | Add HMAC verification |
| **Python Judge TEST_MODE** | Bypasses ALL crypto | Remove TEST_MODE |
| **Python Judge Hardcoded Key** | Hardcoded in source | Env var + rotation |
| **Python Judge Socket Perms** | 0666 | 0600 |
| **TokenEngine PLACEHOLDER** | Fallback to "PLACEHOLDER" | Require env var |
| **LawGic Placeholder Checks** | Boolean-only | Crypto validation |
| **Justice Log std::hash** | Not HMAC | HMAC-SHA256 |
| **GreenLightTrigger War Mode** | Bypasses validation | Fix war mode logic |
| **D4 ERM Stub** | Always false | Remove, wire real ERM |
| **D4 Sector Stubs** | 23-line stubs | Implement or remove |
| **D4 Module Stubs** | Duplicate stubs | Remove duplicates |

---

## TOKEN PROOF REQUIREMENTS SUMMARY

| Hub Function | Token(s) Required | Proof Required |
|--------------|-------------------|----------------|
| Warrant Issuance | UNDISPUTED + FLEX (3FA) | JudgeBridge → Python Judge → HMAC ruling |
| Green Light Issuance | Warrant + Judge Ruling | GreenLightTrigger + Judge sig verification |
| Buzzkill Execution | Warrant + Green Light | ERM.has_warrant() + has_green_light() |
| Room-to-Room | FLEX Token | PredatorGate.validate_flex() |
| External Entry | UNDISPUTED Coin | PredatorGate.validate_undisputed() |
| Judge Ruling | UNDISPUTED + FLEX | JudgeBridge → Python Judge |
| Monitus Evidence | Monitus Proof | ProofEngine HMAC + ExecutorNode verify |
| Alarm Relay | UNDISPUTED + FLEX | Room 0 Apex + PredatorGate |
| PredatorGate | UNDISPUTED/FLEX/PredatorToken | TokenEngine/PredatorGate validate |
| TUV Control | FLEX (TuRF) | FlexToken factor_two |
| Sector Recovery | Recovery Token + Boot Key | Boot key delivery + HMAC |
| Fresh Token (Post-Boot) | Boot Key + Recovery Token | Boot key delivery + HMAC |

---

## FINAL INTEGRATION RECOMMENDATION

### Token System Priority for Arbitrator Hub

| Priority | Token System | Integration Effort | Dependency |
|----------|--------------|-------------------|------------|
| 1 | **UNDISPUTED (D1 C++)** | Low (exists) | Python Judge fixes |
| 2 | **FLEX (D1 C++)** | Low (exists) | TokenEngine fixes |
| 3 | **Warrant/GL (D1 C++)** | Medium | GreenLightTrigger fixes |
| 4 | **PredatorGate (D1 C++)** | Low (exists) | None |
| 5 | **CrossBolt (D4)** | Medium | Add to CMake |
| 6 | **PEU Adapter (D5→D1)** | High | New implementation |
| 7 | **FC_FLOW Adapter (D5→D4)** | High | New implementation |
| 8 | **Triage Adapter (D5→D3)** | High | New implementation |
| 9 | **Native AI (D5)** | High | New implementation |

---

**Report Complete**: W3_ARBITRATOR_TOKEN_INTEGRATION.md  
**Classification**: INDEPENDENT SECURITY INVESTIGATION — READ-ONLY  
**Status**: ✅ COMPLETE