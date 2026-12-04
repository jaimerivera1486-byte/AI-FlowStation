# S2-E04_GREENLIGHT_BYPASS_REGISTER.md
## Green Light Bypass Register — All Identified Bypass Vectors

**Mission**: S2-E04 — PEU Authority & Green Light Integrity Audit  
**Date**: 2026-12-02  
**Classification**: INDEPENDENT AUDIT — READ-ONLY  

---

## BYPASS REGISTER — COMPLETE INVENTORY

| ID | Bypass Vector | Component | File:Line | Trigger Condition | Impact | Classification |
|----|---------------|-----------|-----------|-------------------|--------|----------------|
| **BP-001** | TEST_MODE environment variable | Python JudgeServer | `judge_server.py:17,68-73` | `export SOVEREIGN_TEST_MODE=1` | **ALL** token signatures accepted — any client can get GRANTED ruling | **VERIFIED** |
| **BP-002** | Hardcoded SECRET_KEY | Python JudgeServer | `judge_server.py:13` | Key visible in source: `SOVEREIGN_JUDGE_MASTER_KEY_CHANGE_IN_PRODUCTION` | HMAC signatures forgeable by anyone with source access | **VERIFIED** |
| **BP-003** | World-writable Judge socket | Python JudgeServer | `judge_server.py:52` | `chmod 0666` on `/tmp/sovereign/judge_python.sock` | Any local user can connect, spoof rulings, DoS | **VERIFIED** |
| **BP-004** | World-writable ERM socket | Python ERM Server | `erm_server.py:45` | `chmod 0666` on `/tmp/sovereign/erm_python.sock` | Any local user can spoof evidence scores | **VERIFIED** |
| **BP-005** | JudgeBridge not wired in daemon | C++ Daemon | `sovereign_daemon.cpp:98-200` | `JudgeBridge` created but never called in main loop | C++ LawGic cannot issue Python-backed rulings | **VERIFIED** |
| **BP-006** | GreenLightTrigger only checks warrant_id non-empty | GreenLightTrigger | `green_light_trigger.cpp:88` | `if (warrant_id.empty()) return false;` — no signature/crypto validation | Any non-empty warrant_id string passes | **VERIFIED** |
| **BP-007** | GreenLightTrigger validate_green_light() no signature check | GreenLightTrigger | `green_light_trigger.cpp:120-130` | `gl.valid()` only checks structural fields + map lookup | Forged GreenLight with valid warrant_id passes | **VERIFIED** |
| **BP-008** | War Mode bypasses ALL GL validation | GreenLightTrigger | `green_light_trigger.cpp:142-148` | `if (war_mode_) { on_buzzkill_(gl, empty_warrant); return; }` | Buzzkill fires WITHOUT warrant or Green Light | **VERIFIED** |
| **BP-009** | ERM Bridge mock fallback returns PASS | ErmBridge | `erm_bridge.cpp:157` | Python ERM unreachable (down, crash, network) | Returns `{"score":0.90,"passed":true}` → warrant/GL issued | **VERIFIED** |
| **BP-010** | Python ERM Server no auth/validation | Python ERM Server | `erm_server.py` | Any connection accepted, no token validation | Evidence scores spoofable | **VERIFIED** |
| **BP-011** | LawGic validate_3fa() boolean-only | LawGic | `room_core.cpp:405-420` | `s.totp_passed && s.undisputed_received && s.flex_received` | No cryptographic verification of 3FA factors | **VERIFIED** |
| **BP-012** | LawGic issue_green_light() no warrant validation | LawGic | `room_core.cpp:460-472` | Only `warrant_id.empty()` check | Warrant not verified to exist, be valid, or be signed | **VERIFIED** |
| **BP-013** | LawGic process_room3_override() no token validation | LawGic | `room_core.cpp:655` | Only `auth_token.empty()` check | Override accepted with any non-empty string | **VERIFIED** |
| **BP-014** | LawGic handle_room_fall() pointer check only | LawGic | `room_core.cpp:710` | `two_fa_valid = (fuel_flow_ != nullptr) && (token_engine_ != nullptr)` | No actual FlexToken validation — pointer non-null = valid | **VERIFIED** |
| **BP-015** | Justice log uses std::hash not HMAC | LawGic | `room_core.cpp:850-870` | `std::hash<std::string>` for tamper evidence | Log tampering undetectable — not cryptographically bound | **VERIFIED** |
| **BP-016** | No replay protection in JudgeServer | Python JudgeServer | `judge_server.py` | No nonce store, no sequence tracking | Replay attacks on rulings possible | **VERIFIED** |
| **BP-017** | No replay protection in ERM Server | Python ERM Server | `erm_server.py` | No nonce store, no sequence tracking | Replay attacks on evidence scoring possible | **VERIFIED** |
| **BP-018** | No replay protection in GreenLightTrigger | GreenLightTrigger | `green_light_trigger.cpp` | No nonce store for warrants/GLs | Replay of warrants/GLs possible | **VERIFIED** |
| **BP-019** | Python burner_gate admits without HMAC verify | D2 Burner Gate | `burner_gate.py:45-55` | `if token not in bucket` — set membership only | Tokens accepted without signature verification | **VERIFIED** |
| **BP-020** | D4 Censor wired to ERM stub (always false) | D4 Censor | `censor.cpp:95`, `erm_stub.hpp` | `erm_stub.hpp` returns `false` for all `has_warrant()`/`has_green_light()` | Enforcement **non-functional** — but this is fail-closed | **VERIFIED** |
| **BP-021** | D3 ExecutorNode verifies XOR not HMAC | D3 ExecutorNode | `executor_node.cpp:60-75` | `expected_signature[i] = witness_a[i] ^ witness_b[i]` | Dual Lock verification cryptographically broken | **VERIFIED** |
| **BP-022** | D1 Room 3/4/5 not compiled in daemon | Daemon CMakeLists | `src/daemon/CMakeLists.txt` | Only `room2_lawgic/room_core.cpp` in add_executable | No cross-room validation, no Room 0 SOC, no Room 1 3FA | **VERIFIED** |
| **BP-023** | GreenLightTrigger warrant validation map-only | GreenLightTrigger | `green_light_trigger.cpp:130` | `has_warrant()` only checks `warrants_` map | Warrant struct not cryptographically validated | **VERIFIED** |
| **BP-024** | GreenLightTrigger GL struct no signature validation | GreenLightTrigger | `green_light_trigger.cpp:125` | `gl.valid()` checks `judge_signature` non-empty only | No HMAC verification of judge_signature | **VERIFIED** |
| **BP-025** | LawGic justice_log no session key binding | LawGic | `room_core.cpp:850` | `std::hash(core + room_name_)` — no secret key | Anyone can recompute hash — not tamper-evident | **VERIFIED** |

---

## BYPASS CATEGORIZATION

### CRITICAL — Direct Authority Bypass (Production Impact)

| ID | Vector | Why Critical |
|----|--------|--------------|
| BP-001 | TEST_MODE bypass | Single env var disables ALL crypto in JudgeServer |
| BP-005 | JudgeBridge not wired | Sole Python JudgeServer path disconnected from C++ daemon |
| BP-006 | GL only checks warrant_id | No crypto on Green Light issuance |
| BP-008 | War Mode bypass | Explicit code path skipping all validation |
| BP-009 | ERM mock fallback | Evidence scoring bypassed → warrant/GL issued automatically |

### HIGH — Structural Validation Only

| ID | Vector | Why High |
|----|--------|----------|
| BP-011 | 3FA boolean-only | No crypto verification of factors |
| BP-012 | GL no warrant validation | Warrant not checked for validity/expiry/signature |
| BP-013 | Override no token validation | Emergency override with any string |
| BP-014 | Room Fall pointer check | No actual FlexToken verification |
| BP-023 | Warrant map-only lookup | No cryptographic warrant validation |
| BP-024 | GL signature not verified | `judge_signature` field ignored |

### MEDIUM — Tamper Evidence / Replay

| ID | Vector | Why Medium |
|----|--------|------------|
| BP-002 | Hardcoded key | Key rotation impossible, forgeable signatures |
| BP-003 | Socket 0666 | Local privilege escalation / spoofing |
| BP-004 | ERM socket 0666 | Local evidence score spoofing |
| BP-015 | Justice log std::hash | Tamper evidence broken |
| BP-016 | No JudgeServer replay | Ruling replay possible |
| BP-017 | No ERM replay | Evidence replay possible |
| BP-018 | No GL replay | Warrant/GL replay possible |
| BP-025 | Justice log no session key | Hash recomputable |

### LOW — Separate Authority / Fail-Closed

| ID | Vector | Why Low |
|----|--------|---------|
| BP-019 | D2 Python burner_gate | Separate authority, not PEU Green Light path |
| BP-020 | D4 Censor ERM stub | Fail-closed (denies enforcement) |
| BP-021 | D3 XOR mismatch | Separate Dual Lock system, not PEU Green Light |
| BP-022 | Rooms 3/4/5 not compiled | Architectural incompleteness, not bypass |

---

## BYPASS CHAIN ANALYSIS — COMPOSITE ATTACKS

### Attack Chain 1: Full Green Light Forgery (No TEST_MODE)

```
1. Attacker connects to /tmp/sovereign/judge_python.sock (0666) → BP-003
2. Sends RULING_REQUEST with forged UndisputedToken + FlexToken
3. JudgeServer validates with hardcoded key → BP-002
4. Returns GRANTED ruling with HMAC signature
5. C++ LawGic receives ruling via JudgeBridge (if wired) → BP-005 (not wired)
6. OR: Attacker directly calls LawGic.issue_green_light("ANY_WARRANT_ID", "ZAP", ts) → BP-006
7. GreenLightTrigger validates only warrant_id non-empty → BP-007
8. Buzzkill executes with warrant+GL from ERM (if populated) → BP-009 mock fallback
```

**Result**: Green Light obtained without valid 3FA, warrant, or evidence.

### Attack Chain 2: ERM Compromise → Warrant Pipeline

```
1. Python ERM Server down / unreachable → BP-009
2. ErmBridge.send_to_erm() returns mock `{"score":0.90,"passed":true}`
3. ErmBridge.process_scored_bundle() sends EVIDENCE_REQUEST to Room 2 via relay
4. Room 2 LawGic receives evidence → auto-warrant at 75 threshold
5. LawGic.issue_warrant() → LawGic.issue_green_light() → BP-006, BP-012
4. GreenLightTrigger fires Buzzkill → enforcement without real evidence
```

**Result**: Warrant and Green Light issued based on mock evidence score.

### Attack Chain 3: War Mode Escalation

```
1. Hostile MDM detected → ScrambleBoot escalates to WAR mode
2. Daemon sets war_mode_=true in GreenLightTrigger
3. Any incoming GreenLight triggers on_green_light() → BP-008
4. Buzzkill fires WITHOUT warrant or Green Light validation
5. Zero-tolerance zap on target
```

**Result**: By-design bypass — but War Mode entry criteria may be manipulated.

### Attack Chain 4: Local Socket Spoofing

```
1. Attacker has local shell access (any user)
2. Connects to /tmp/sovereign/judge_python.sock (0666) → BP-003
3. Sends PING → gets alive response
4. Sends forged RULING_REQUEST → gets GRANTED ruling (TEST_MODE or hardcoded key)
5. Connects to /tmp/sovereign/erm.sock (0666) → BP-004
6. Sends forged SCORE_EVIDENCE → gets passing score
```

**Result**: Complete local bypass of both Judge and ERM authorities.

---

## REPRODUCTION METHODS

### BP-001 TEST_MODE Bypass
```bash
export SOVEREIGN_TEST_MODE=1
python3 python/sovereign/judge_server.py &
# Any token now passes validation
```

### BP-003/004 Socket Access
```bash
# As any user:
echo '{"type":"PING"}' | nc -U /tmp/sovereign/judge_python.sock
echo '{"type":"SCORE_EVIDENCE","items":["ACCOUNT_TAKEOVER"]}' | nc -U /tmp/sovereign/erm.sock
```

### BP-006/007 Green Light Forgery
```cpp
// In C++ code with LawGic instance:
lawgic.issue_green_light("FORGED_WARRANT_123", "ZAP", now_ms());
// Returns true — only checks non-empty warrant_id
```

### BP-009 ERM Mock Fallback
```bash
# Stop Python ERM server
pkill -f erm_server.py
# Submit evidence via ErmBridge — returns 0.90 PASS
```

### BP-019 D2 Python Burner Gate
```python
gate = GateLock(state_mgr, wiper, master_key)
token = gate.birth_token(room_id=1)  # HMAC minted
# Admit WITHOUT HMAC verify:
gate.admit(token, room_id=1)  # Returns True if token in set (no sig check)
```

---

## EVIDENCE INDEX

| Bypass ID | Repository | Branch | Commit | File | Function | Lines |
|-----------|------------|--------|--------|------|----------|-------|
| BP-001 | Sovereign_PEU | main | 6957962b | python/sovereign/judge_server.py | `_validate_token()` | 17, 68-73 |
| BP-002 | Sovereign_PEU | main | 6957962b | python/sovereign/judge_server.py | `SECRET_KEY` | 13 |
| BP-003 | Sovereign_PEU | main | 6957962b | python/sovereign/judge_server.py | `start()` | 52 |
| BP-004 | Sovereign_PEU | main | 6957962b | python/sovereign/erm_server.py | `start()` | 45 |
| BP-005 | Sovereign_PEU | main | 6957962b | src/daemon/sovereign_daemon.cpp | `main()` | 98-200 |
| BP-006 | Sovereign_PEU | main | 6957962b | src/integration/green_light_trigger.cpp | `issue_green_light()` | 88 |
| BP-007 | Sovereign_PEU | main | 6957962b | src/integration/green_light_trigger.cpp | `validate_green_light()` | 120-130 |
| BP-008 | Sovereign_PEU | main | 6957962b | src/integration/green_light_trigger.cpp | `on_green_light()` | 142-148 |
| BP-009 | Sovereign_PEU | main | 6957962b | src/integration/erm_bridge.cpp | `send_to_erm()` | 157 |
| BP-010 | Sovereign_PEU | main | 6957962b | python/sovereign/erm_server.py | `_handle_client()` | 55-85 |
| BP-011 | Sovereign_PEU | main | 6957962b | src/rooms/room2_lawgic/room_core.cpp | `validate_3fa()` | 405-420 |
| BP-012 | Sovereign_PEU | main | 6957962b | src/rooms/room2_lawgic/room_core.cpp | `issue_green_light()` | 460-472 |
| BP-013 | Sovereign_PEU | main | 6957962b | src/rooms/room2_lawgic/room_core.cpp | `process_room3_override()` | 655 |
| BP-014 | Sovereign_PEU | main | 6957962b | src/rooms/room2_lawgic/room_core.cpp | `handle_room_fall()` | 710 |
| BP-015 | Sovereign_PEU | main | 6957962b | src/rooms/room2_lawgic/room_core.cpp | `justice_log()` | 850-870 |
| BP-016 | Sovereign_PEU | main | 6957962b | python/sovereign/judge_server.py | `_validate_token()` | 68-73 |
| BP-017 | Sovereign_PEU | main | 6957962b | python/sovereign/erm_server.py | `_handle_client()` | 55-85 |
| BP-018 | Sovereign_PEU | main | 6957962b | src/integration/green_light_trigger.cpp | — | — |
| BP-019 | Sovereign_FC_FLOWStation | main | b29ef02 | burner/burner_gate.py | `admit()` | 45-55 |
| BP-020 | FC_FLOW- | main | 31a6b68 | core_engine/src/enforcement/censor.cpp, include/fc_flow/enforcement/erm_stub.hpp | `enforce()`, stub | 95, all |
| BP-021 | Triage_Monitus- | main | b43483d | src/sectors/s5_executor/executor_node.cpp | `verify_proof_signature()` | 60-75 |
| BP-022 | Sovereign_PEU | main | 6957962b | src/daemon/CMakeLists.txt | `add_executable` | 10 |
| BP-023 | Sovereign_PEU | main | 6957962b | src/integration/green_light_trigger.cpp | `has_warrant()` | 130 |
| BP-024 | Sovereign_PEU | main | 6957962b | src/integration/green_light_trigger.cpp | `validate_green_light()` | 125 |
| BP-025 | Sovereign_PEU | main | 6957962b | src/rooms/room2_lawgic/room_core.cpp | `justice_log()` | 850 |

---

**Report Complete**: S2-E04_GREENLIGHT_BYPASS_REGISTER.md  
**Total Bypass Vectors**: 25 (5 CRITICAL, 7 HIGH, 9 MEDIUM, 4 LOW)  
**Classification**: INDEPENDENT AUDIT — READ-ONLY  
**Status**: ✅ COMPLETE