# S2-E04_FAIL_CLOSED_ASSESSMENT.md
## Fail-Closed Assessment — PEU Authority Chain Failure Mode Analysis

**Mission**: S2-E04 — PEU Authority & Green Light Integrity Audit  
**Date**: 2026-12-02  
**Classification**: INDEPENDENT AUDIT — READ-ONLY  

---

## EXECUTIVE SUMMARY

**Overall Assessment**: The PEU authority chain **does not consistently fail closed**. Multiple failure modes result in **fail-open behavior** (allowing execution without valid authorization), while others correctly fail closed (deny execution).

| Failure Scenario | Current Behavior | Fail-Closed? | Risk |
|------------------|------------------|--------------|------|
| JudgeServer down | Bridge returns empty → DENIED | ✅ Yes | LOW |
| ERM Server down | **Mock fallback returns PASS** | ❌ **FAIL-OPEN** | CRITICAL |
| JudgeBridge not wired | C++ stub uses boolean 3FA | ❌ **FAIL-OPEN** | CRITICAL |
| TEST_MODE=1 | All signatures bypassed | ❌ **FAIL-OPEN** | CRITICAL |
| War Mode activated | Bypasses GL validation | ⚠️ BY DESIGN | HIGH |
| Socket permissions 0666 | Local spoofing possible | ❌ **FAIL-OPEN** | HIGH |
| No replay protection | Replay attacks possible | ❌ **FAIL-OPEN** | MEDIUM |
| Justice log tampered | std::hash not HMAC | ❌ **FAIL-OPEN** | MEDIUM |
| Buzzkill ERM checks | Requires warrant+GL from ERM | ✅ Yes (if ERM works) | LOW |

---

## 1. FAILURE MODE TAXONOMY

### 1.1 Service Unavailability Failures

| Service | Failure Mode | Current Behavior | Expected (Fail-Closed) | Gap |
|---------|--------------|------------------|------------------------|-----|
| **Python JudgeServer** | Process crash / down | `JudgeBridge::send_to_python()` returns `"{}"` → `request_ruling()` returns invalid ruling → `DENIED` | Deny | ✅ OK (but JudgeBridge not wired) |
| **Python JudgeServer** | Network partition | Same as above — connect fails → `"{}"` | Deny | ✅ OK |
| **Python ERM Server** | Process crash / down | `ErmBridge::send_to_erm()` returns `"{\"score\":0.90,\"passed\":true}"` | Deny | ❌ **FAIL-OPEN** |
| **Python ERM Server** | Network partition | Same mock fallback → PASS | Deny | ❌ **FAIL-OPEN** |
| **Unix Relay** | Socket failure | Relay callbacks not invoked | Deny (no GL broadcast) | ✅ OK |
| **C++ Daemon** | Process crash | All authority stops | Deny | ✅ OK |

### 1.2 Configuration/Environment Failures

| Config Failure | Current Behavior | Expected | Gap |
|----------------|------------------|----------|-----|
| `SOVEREIGN_TEST_MODE=1` | **All signature validation bypassed** | Deny (or require explicit test harness) | ❌ **FAIL-OPEN** |
| `SOVEREIGN_MASTER_KEY` not set | Daemon uses `"PLACEHOLDER"` secret | Deny / fail startup | ❌ **FAIL-OPEN** |
| Judge socket missing | `judge_alive()` returns false | Deny | ✅ OK |
| ERM socket missing | Mock fallback → PASS | Deny | ❌ **FAIL-OPEN** |
| Socket permissions 0666 | Local spoofing possible | 0600 or abstract namespace | ❌ **FAIL-OPEN** |

### 1.3 Cryptographic Failures

| Crypto Failure | Current Behavior | Expected | Gap |
|----------------|------------------|----------|-----|
| HMAC key compromised | All signatures forgeable | Key rotation, HSM | ❌ **FAIL-OPEN** |
| Token replay | No nonce store → accepted | Reject replayed | ❌ **FAIL-OPEN** |
| Warrant replay | No sequence tracking → accepted | Reject replayed | ❌ **FAIL-OPEN** |
| Green Light replay | No sequence tracking → accepted | Reject replayed | ❌ **FAIL-OPEN** |
| Justice log tampering | `std::hash` recomputable → undetected | HMAC with session key | ❌ **FAIL-OPEN** |
| Override token forgery | Only empty check → accepted | HMAC verification | ❌ **FAIL-OPEN** |

### 1.4 Logic/State Failures

| Logic Failure | Current Behavior | Expected | Gap |
|---------------|------------------|----------|-----|
| War Mode activated | Bypasses ALL GL validation | Require explicit override | ⚠️ BY DESIGN |
| Room Fall TuRF | Pointer check only → TuRF triggers | Actual FlexToken validation | ❌ **FAIL-OPEN** |
| 3FA validation | Boolean flags only | Cryptographic verification | ❌ **FAIL-OPEN** |
| Warrant validation | Map lookup only | Signature + expiry + authority | ❌ **FAIL-OPEN** |
| GL validation | Structural + map only | Signature + warrant binding | ❌ **FAIL-OPEN** |

---

## 2. COMPONENT-BY-COMPONENT FAIL-CLOSED ANALYSIS

### 2.1 Python JudgeServer

| Failure | Behavior | Closed? |
|---------|----------|---------|
| Process down | `connect()` fails → `"{}"` → DENIED | ✅ |
| Network partition | Same | ✅ |
| `TEST_MODE=1` | **All signatures bypassed** | ❌ |
| Hardcoded key | Forgeable signatures | ❌ |
| Socket 0666 | Local spoofing | ❌ |
| No rate limit | DoS possible | ❌ |
| No replay protection | Replay accepted | ❌ |
| Key rotation | Not supported | ❌ |

**Overall**: **NOT FAIL-CLOSED** — TEST_MODE, hardcoded key, socket perms, no replay protection.

### 2.2 Python ERM Server

| Failure | Behavior | Closed? |
|---------|----------|---------|
| Process down | **Mock fallback PASS** | ❌ |
| Network partition | **Mock fallback PASS** | ❌ |
| Socket 0666 | Local spoofing | ❌ |
| No rate limit | DoS possible | ❌ |
| No replay protection | Replay accepted | ❌ |
| No auth | Any client accepted | ❌ |

**Overall**: **NOT FAIL-CLOSED** — Mock fallback is explicit fail-open.

### 2.3 C++ LawGic (Room 2)

| Failure | Behavior | Closed? |
|---------|----------|---------|
| 3FA incomplete | `validate_3fa()` → false → DENIED | ✅ |
| `issue_ruling()` local stub | Boolean 3FA only → GRANTED/DENIED | ⚠️ (no crypto) |
| `issue_warrant()` | 3FA check → warrant_id string | ⚠️ (no crypto) |
| `issue_green_light()` | **Only warrant_id.empty()** | ❌ |
| `process_room3_override()` | **Only auth_token.empty()** | ❌ |
| `handle_room_fall()` | **Pointer check only** | ❌ |
| Justice log | `std::hash` not HMAC | ❌ |
| Score decay | Works correctly | ✅ |

**Overall**: **NOT FAIL-CLOSED** — Multiple validation gaps, no crypto on GL/warrant/override/roomfall.

### 2.4 GreenLightTrigger

| Failure | Behavior | Closed? |
|---------|----------|---------|
| War Mode | **Bypasses all validation** | ❌ |
| `issue_green_light()` | Only warrant_id.empty() | ❌ |
| `validate_green_light()` | Structural + map only | ❌ |
| `validate_warrant()` | Structural only | ❌ |
| Warrant replay | No sequence tracking | ❌ |
| GL replay | No sequence tracking | ❌ |
| No rate limit | Flood possible | ❌ |

**Overall**: **NOT FAIL-CLOSED** — War Mode bypass, no crypto validation, no replay protection.

### 2.5 ErmBridge

| Failure | Behavior | Closed? |
|---------|----------|---------|
| ERM Server down | **Mock fallback PASS** | ❌ |
| ERM Server slow | Timeout → mock PASS | ❌ |
| Network partition | Mock fallback PASS | ❌ |
| JSON parse error | Returns empty → FAIL | ✅ |

**Overall**: **NOT FAIL-CLOSED** — Mock fallback on any connection failure.

### 2.6 Buzzkill Enforcement

| Failure | Behavior | Closed? |
|---------|----------|---------|
| ERM not initialized | `has_warrant()` → false → DENIED | ✅ |
| ERM warrant missing | `has_warrant()` → false → DENIED | ✅ |
| ERM GL missing | `has_green_light()` → false → DENIED | ✅ |
| Warrant expired | `Warrant::valid()` → false → DENIED | ✅ |
| GL expired | `GreenLight::valid()` → false → DENIED | ✅ |
| Zero-tolerance incident | Bypasses warrant/GL → EXECUTES | ⚠️ BY DESIGN |

**Overall**: **FAIL-CLOSED** (when ERM functional) — correctly denies without warrant+GL. Zero-tolerance is explicit design.

### 2.7 D2 PredatorGate (C++)

| Failure | Behavior | Closed? |
|---------|----------|---------|
| HMAC verify fail | `admit()` → REJECTED | ✅ |
| Replay detected | Sequence set → REJECTED | ✅ |
| Rate limit | REJECTED | ✅ |
| Strike limit | BURN → REJECTED | ✅ |
| Token expired | REJECTED | ✅ |
| Wrong room | REJECTED | ✅ |
| Burning state | REJECTED | ✅ |

**Overall**: **FAIL-CLOSED** — Production-grade token enforcement.

### 2.8 D2 Python Burner Gate

| Failure | Behavior | Closed? |
|---------|----------|---------|
| HMAC verify | **NOT IMPLEMENTED** — set membership only | ❌ |
| Burning state | REJECTED | ✅ |
| Rate limit | REJECTED | ✅ |
| Strike limit | BURN → REJECTED | ✅ |

**Overall**: **NOT FAIL-CLOSED** — Missing HMAC verification on admit.

### 2.9 D3 ExecutorNode

| Failure | Behavior | Closed? |
|---------|----------|---------|
| Proof verify fail (XOR) | REJECTED | ✅ (but XOR is wrong crypto) |
| Command stale | REJECTED | ✅ |
| Flow cycle desync | REJECTED + surgical halt | ✅ |
| Hardware callback fail | REJECTED + surgical halt | ✅ |

**Overall**: **FAIL-CLOSED** (but crypto mismatch — HMAC generated, XOR verified).

### 2.10 D4 Censor

| Failure | Behavior | Closed? |
|---------|----------|---------|
| ERM stub → no warrant | `has_warrant()` → false → DENIED | ✅ |
| ERM stub → no GL | `has_green_light()` → false → DENIED | ✅ |
| Zero-tolerance | Bypasses warrant/GL → EXECUTES | ⚠️ BY DESIGN |

**Overall**: **FAIL-CLOSED** (due to ERM stub) — but non-functional by design.

---

## 3. CRITICAL FAIL-OPEN PATHS — ATTACK SCENARIOS

### Scenario 1: ERM Server Restart During Operation
```
1. Python ERM Server crashes (OOM, segfault, deploy)
2. Room 3 submits evidence → ErmBridge.send_to_erm()
3. connect() fails → returns mock {"score":0.90,"passed":true}
4. ErmBridge.process_scored_bundle() → sends EVIDENCE_REQUEST to Room 2
5. Room 2 LawGic → issue_warrant() + issue_green_light() (no crypto)
6. GreenLightTrigger fires Buzzkill → EXECUTION WITHOUT REAL EVIDENCE
```
**Mitigation**: Remove mock fallback. Fail closed on ERM unavailability.

### Scenario 2: TEST_MODE in Production
```
1. Operator accidentally sets SOVEREIGN_TEST_MODE=1
2. All JudgeServer token validation bypassed
3. Any client gets GRANTED ruling with HMAC signature
4. Ruling flows through (if JudgeBridge wired) or C++ stub grants
5. Warrant + GL issued → Buzzkill executes
```
**Mitigation**: Remove TEST_MODE. Use separate test harness.

### Scenario 3: Local Privilege Escalation via Sockets
```
1. Attacker gains local shell (any user)
2. Connects to /tmp/sovereign/judge_python.sock (0666)
3. Sends forged RULING_REQUEST → gets GRANTED (TEST_MODE or hardcoded key)
4. Connects to /tmp/sovereign/erm_python.sock (0666)
5. Sends forged SCORE_EVIDENCE → gets PASS
6. Full authority chain compromised locally
```
**Mitigation**: Socket permissions 0600, abstract namespace, or credential passing.

### Scenario 4: War Mode Manipulation
```
1. Attacker triggers hostile MDM detection (or spoofs it)
2. ScrambleBoot escalates to WAR mode
3. GreenLightTrigger.war_mode_ = true
4. Any incoming GL → on_green_light() bypasses validation
5. Buzzkill fires WITHOUT warrant or GL
```
**Mitigation**: War Mode should still require warrant/GL, only escalate response tier.

### Scenario 5: Room Fall TuRF Bypass
```
1. Attacker compromises Room 4 (or simulates fall)
2. LawGic.handle_room_fall(4, now_ms) called
3. two_fa_valid = (fuel_flow_ != nullptr) && (token_engine_ != nullptr) → TRUE
4. TuRF NOT triggered (valid FlexToken assumed)
5. Normal swarm response only — no zap
6. Attacker moves laterally through mesh
```
**Mitigation**: Actual FlexToken validation in handle_room_fall().

---

## 4. SAFE FAILURE MODES (CORRECTLY FAIL-CLOSED)

| Component | Failure | Behavior | Why Safe |
|-----------|---------|----------|----------|
| Buzzkill | ERM missing warrant | DENIED | Requires both warrant+GL |
| Buzzkill | ERM missing GL | DENIED | Requires both warrant+GL |
| Buzzkill | Warrant expired | DENIED | `Warrant::valid()` checks expiry |
| Buzzkill | GL expired | DENIED | `GreenLight::valid()` checks expiry |
| PredatorGate (C++) | HMAC fail | REJECTED | Proper crypto verification |
| PredatorGate (C++) | Replay | REJECTED | Sequence set tracking |
| PredatorGate (C++) | Rate limit | REJECTED | Token bucket |
| PredatorGate (C++) | Strike limit | BURN | Escalating denial |
| ExecutorNode | Proof fail | REJECTED | XOR verification (wrong but closed) |
| ExecutorNode | Stale command | REJECTED | 500ms freshness window |
| Censor | ERM stub | DENIED | Stub returns false |

---

## 5. FAIL-CLOSED COMPLIANCE MATRIX

| Requirement | Standard | PEU Status | Gap |
|-------------|----------|------------|-----|
| Auth service down → deny | Fail-closed | ❌ ERM mock PASS | Remove mock fallback |
| Crypto bypass env var → deny | Fail-closed | ❌ TEST_MODE | Remove TEST_MODE |
| Hardcoded key → rotate | Key management | ❌ Hardcoded | Env var + rotation |
| World-writable sockets → deny | Least privilege | ❌ 0666 | 0600 / abstract ns |
| Replay attacks → deny | Replay protection | ❌ None | Nonce stores |
| Tamper evidence → detect | Integrity | ❌ std::hash | HMAC-SHA256 |
| Auth service partition → deny | Partition tolerance | ❌ ERM mock PASS | Fail closed on timeout |
| War Mode → bypass | Controlled bypass | ⚠️ BY DESIGN | Require warrant+GL in War |

---

## 6. REMEDIATION PRIORITY FOR FAIL-CLOSED

### P0 — Immediate (Blocks All Fail-Open)

1. **Remove ERM Bridge mock fallback** — `erm_bridge.cpp:157` return error on connection failure
2. **Remove TEST_MODE from JudgeServer** — `judge_server.py:17,68-73`
3. **Rotate SECRET_KEY to environment variable** — `judge_server.py:13`
4. **Set socket permissions to 0600** — `judge_server.py:52`, `erm_server.py:45`
5. **Wire JudgeBridge in daemon** — Call `request_ruling()` from LawGic

### P1 — Short Term (Cryptographic Integrity)

6. **Add HMAC verification to `GreenLightTrigger::validate_green_light()`**
7. **Add HMAC verification to `LawGic::issue_green_light()` (warrant validation)**
8. **Add HMAC verification to `LawGic::process_room3_override()`**
9. **Add FlexToken validation to `LawGic::handle_room_fall()`**
10. **Replace `std::hash` justice log with HMAC-SHA256**
11. **Add nonce stores for replay protection (Judge, ERM, GL)**

### P2 — Medium Term (Operational Hardening)

12. **Add rate limiting to JudgeServer, ERM Server, GreenLightTrigger, LawGic**
13. **Implement key rotation for SECRET_KEY**
14. **Add persistent storage for justice log and verdict archive**
15. **Wire Room 1 (3FA Cert) into daemon for real 3FA collection**
16. **Wire Room 0 (SOC/Apex) into daemon for cross-room consensus**

---

## 7. CONCLUSION

**The PEU authority chain is NOT fail-closed in production configuration.**

| Metric | Result |
|--------|--------|
| Services down → deny | ❌ ERM mock PASS |
| Crypto bypass → deny | ❌ TEST_MODE |
| Key management → rotate | ❌ Hardcoded |
| Least privilege sockets | ❌ 0666 |
| Replay protection | ❌ None |
| Tamper evidence | ❌ std::hash |
| Partition tolerance | ❌ ERM mock PASS |
| War Mode controlled | ⚠️ Bypasses validation |

**5 of 8 critical fail-closed requirements FAIL**. The system allows execution without valid authorization under multiple realistic failure conditions.

**Recommendation**: **Do not authorize production deployment** until P0 remediations complete and verified by independent test.

---

**Report Complete**: S2-E04_FAIL_CLOSED_ASSESSMENT.md  
**Classification**: INDEPENDENT AUDIT — READ-ONLY  
**Status**: ✅ COMPLETE