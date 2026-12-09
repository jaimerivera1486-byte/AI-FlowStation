# Enforcement Authority & Dependency Diagram

**Classification:** SEU PoC — Development Investigation  
**Date:** 2026-12-04  
**Authority:** Founder — Sole Final Decision-Maker  
**Status:** COMPLETE — Evidence-based authority mapping

---

## 1. EXECUTIVE SUMMARY

This document maps the complete enforcement authority chain and component dependencies in the Sovereign PEU architecture. The architecture enforces **separation of powers** — no single component can both authorize and execute enforcement.

**Core Principle:** Authorization precedes enforcement. LawGic (Room 2) authorizes; ERM stores; Buzzkill executes.

---

## 2. AUTHORITY HIERARCHY

```
┌─────────────────────────────────────────────────────────────────────┐
│                    SOVEREIGN PEU AUTHORITY HIERARCHY                │
└─────────────────────────────────────────────────────────────────────┘

┌──────────────────────┐
│    OPERATOR (Human)  │  ← Ultimate authority
└──────────┬───────────┘
           │
           ▼
┌──────────────────────┐
│    ROOM 0 — APEX     │  ← Sovereign Fuel / Federal Command
│  (Sovereign Fuel)    │     • Owns master secret
│                      │     • Issues UndisputedCoin
│                      │     • Receives all warrant/GL copies
│                      │     • Commands room evolution
└──────────┬───────────┘
           │
     ┌─────┴─────┐
     ▼           ▼
┌─────────┐ ┌─────────┐
│ ROOM 1  │ │ ROOM 2  │
│ 3FA-CRT │ │ LAWGIC  │  ← SOLE GREEN LIGHT AUTHORITY
│         │ │ (Judge) │     • Validates 3FA
│         │ │         │     • Issues Warrant
│         │ │         │     • Issues Green Light
└────┬────┘ └────┬────┘
     │           │
     │    ┌──────┴──────┐
     │    ▼             ▼
     │ ┌─────────┐ ┌─────────┐
     │ │ WARRANT │ │ GREEN   │
     │ │ (ERM)   │ │ LIGHT   │
     │ │         │ │ (ERM)   │
     │ └────┬────┘ └────┬────┘
     │      │           │
     ▼      ▼           ▼
┌─────────────────────────────┐
│      ROOM 3 — RETRIBUTION   │  ← FIRST RESPONDER
│  (Retribution Force)        │     • Token failure response
│                             │     • Zero tolerance zap
│                             │     • Escalates to Judge
└──────────────┬──────────────┘
               │
      ┌────────┴────────┐
      ▼                 ▼
┌─────────┐       ┌─────────┐
│ ROOM 4  │       │ ROOM 5  │
│ AIZONE  │       │ SIT     │
│ (Radar) │──────►│ DOOM    │  ← Escalation chain
│         │       │ SQUAD   │
└─────────┘       └─────────┘
```

---

## 3. ENFORCEMENT CHAIN — STEP BY STEP

### 3.1 Normal Enforcement Flow (Warrant + Green Light Required)

```
┌─────────────────────────────────────────────────────────────────────┐
│  STEP 1: AUTHENTICATION (Room 1)                                    │
├─────────────────────────────────────────────────────────────────────┤
│  Client → Room 1 (3FA-CRT)                                          │
│    ├─ TOTP presented → Room 1 TOTPDeliveryStore validates          │
│    ├─ UndisputedCoin presented → Room 1 stores                     │
│    └─ FlexToken presented → Room 1 verifies via TokenEngine        │
│                                                                     │
│  Room 1 → Room 2 (LawGic): 3FA session established                 │
└─────────────────────────────────────────────────────────────────────┘
                              │
                              ▼
┌─────────────────────────────────────────────────────────────────────┐
│  STEP 2: AUTHORIZATION (Room 2 — LawGic/Judge)                     │
├─────────────────────────────────────────────────────────────────────┤
│  LawGic.validate_3fa(session_id)                                    │
│    ├─ Checks: s.totp_passed && s.undisputed_received && s.flex_received │
│    │   ⚠ CURRENT: Boolean flags only — NO CRYPTO VERIFICATION      │
│    │   REQUIRED: TokenEngine.verify_flex() + UndisputedCoin verify │
│    │                                                                    │
│  IF 3FA valid:                                                       │
│    ├─ LawGic.issue_warrant() → Warrant struct + judge_signature   │
│    ├─ LawGic.issue_green_light() → GreenLight struct + signature  │
│    │                                                                    │
│    ├─ GreenLightTrigger.issue_warrant() → broadcasts via relay    │
│    ├─ GreenLightTrigger.issue_green_light() → broadcasts via relay│
│    │                                                                    │
│    ├─ Room 0 ERM receives copies (command_room)                    │
│    └─ Target room ERM receives warrant/GL                          │
└─────────────────────────────────────────────────────────────────────┘
                              │
                              ▼
┌─────────────────────────────────────────────────────────────────────┐
│  STEP 3: VALIDATION (GreenLightTrigger + ERM)                      │
├─────────────────────────────────────────────────────────────────────┤
│  GreenLightTrigger.on_green_light()                                 │
│    ├─ parse_gl() → GreenLight struct                               │
│    ├─ validate_green_light() → Structural only (NO crypto)        │
│    │   ⚠ Checks: gl.valid() + has_warrant(gl.warrant_id)          │
│    │   REQUIRED: Verify judge_signature on both GL and Warrant    │
│    │                                                                    │
│    ├─ get_warrant() → Warrant struct                               │
│    ├─ validate_warrant() → Structural only                        │
│    │                                                                    │
│    ├─ Marks warrant executed                                       │
│    └─ Fires Buzzkill callback                                      │
└─────────────────────────────────────────────────────────────────────┘
                              │
                              ▼
┌─────────────────────────────────────────────────────────────────────┐
│  STEP 4: EXECUTION (Buzzkill)                                       │
├─────────────────────────────────────────────────────────────────────┤
│  Buzzkill.execute(target_id, mode, reason, now_ms)                 │
│    ├─ erm_->has_warrant(target_id, now_ms) → MUST be true         │
│    ├─ erm_->has_green_light(target_id, now_ms) → MUST be true     │
│    │                                                                    │
│    ├─ Mode execution:                                               │
│    │   SOFT → strike_target()    (throttle)                        │
│    │   FIRM → strike_target()    (throttle)                        │
│    │   HARD → strike_target()    (throttle)                        │
│    │   STRIKE → strike_target()  (throttle)                        │
│    │   STUN → stun_target()      (throttle + invalidate tokens)   │
│    │   ZAP → zap_target()        (burn tokens + kill fuel + wipe) │
│    │   NUKE → nuke_target()       (ZAP + cascade to all rooms)    │
│    │       ⚠ NUKE requires Room 0                                 │
│    │                                                                    │
│    ├─ Updates zap record (zap_count, gl_state, escalated)         │
│    ├─ erm_->mark_executed(target_id, now_ms)                      │
│    ├─ Reports to Judge (receipt)                                   │
│    └─ Checks SIT escalation (zap_count >= 3)                       │
└─────────────────────────────────────────────────────────────────────┘
```

### 3.2 Zero Tolerance Flow (Self-Defense — No Warrant Needed)

```
┌─────────────────────────────────────────────────────────────────────┐
│  TRIGGERS: ROOM_FALL, ACCOUNT_TAKEOVER, HOSTILE_CONNECT, MESH_PROBE │
├─────────────────────────────────────────────────────────────────────┤
│                                                                     │
│  RoomCore (any room) detects incident                              │
│    ├─ erm_->detect(IncidentType::ROOM_FALL, ...)                  │
│    ├─ erm_->zero_tolerance_check() → returns VerdictLevel::ZAP    │
│    │                                                                    │
│    ├─ RoomCore.zap_zero_tolerance()                               │
│    │   ├─ buzzkill_->execute_zero_tolerance()                     │
│    │   │   ├─ Validates incident type is zero-tolerance           │
│    │   │   ├─ Creates zap record (zero_tolerance=true)            │
│    │   │   ├─ zap_target() — burns tokens, kills fuel, wipes data │
│    │   │   ├─ Reports to Judge (receipt)                          │
│    │   │   └─ Returns OK                                          │
│    │   └─ lock_room() — defensive posture                         │
│    │                                                                    │
│    └─ relay_to_room_zero("ZAP_ZERO_TOLERANCE:...")               │
│                                                                     │
└─────────────────────────────────────────────────────────────────────┘
```

### 3.3 Room 3 First Responder Flow

```
┌─────────────────────────────────────────────────────────────────────┐
│  Room 3 — Retribution Force (First Responder on Token Failure)     │
├─────────────────────────────────────────────────────────────────────┤
│                                                                     │
│  Token failure detected in mesh                                    │
│    │                                                                    │
│    ▼                                                                    │
│  Room3.respond_to_token_failure(flex_token, now_ms)               │
│    ├─ predator_hunt(now_ms) — passive scan                         │
│    ├─ zap_with_warrant(target, ZAP, "TOKEN_FAILURE", now_ms)     │
│    │   └─ If OK → resolved_solo++, record_action, return true     │
│    │                                                                    │
│    └─ If NOT resolved:                                             │
│        ├─ mark_unresolved(target, "TOKEN_FAILURE", now_ms)        │
│        ├─ notify_judge(target, now_ms)                             │
│        │   └─ relay_to_room_zero("UNRESOLVED_TARGET:...:WARRANT_R4_R5")│
│        │                                                                    │
│        └─ Returns false                                            │
│                                                                     │
│  Judge (Room 2) receives → issues warrant for Rooms 4+5           │
│    │                                                                    │
│    ▼                                                                    │
│  Room 0 notifies Room 3 → on_judge_deployed(target, now_ms)       │
│    │                                                                    │
│    ▼                                                                    │
│  Room 4+5 execute under warrant                                    │
│    │                                                                    │
│    ▼                                                                    │
│  Target resolved → Room 0 notifies Room 3 → on_target_resolved()  │
│                                                                     │
└─────────────────────────────────────────────────────────────────────┘
```

### 3.4 Judge Probation → Room 3 Command Flow

```
┌─────────────────────────────────────────────────────────────────────┐
│  JUDGE PROBATION → ROOM 3 COMMANDING                                │
├─────────────────────────────────────────────────────────────────────┤
│                                                                     │
│  Room 0 detects Judge underperformance                             │
│    │                                                                    │
│    ▼                                                                    │
│  Room 0 → Room 3: on_judge_probation(now_ms)                       │
│    ├─ set_mode(COMMANDING)                                         │
│    ├─ war_mode_ = true                                             │
│    ├─ relay_to_room_zero("JUDGE_PROBATION:R3_COMMANDING:R4_R5_UNDER_R3")│
│    ├─ command_room4("THREAT_SCAN:full_sweep:priority=HIGH")       │
│    ├─ command_room5("SPECIAL_OPS:standby=READY:await_r3_directive")│
│    └─ record_action(0, "JUDGE_PROBATION", "R3_COMMANDING")        │
│                                                                     │
│  Room 3 NOW COMMANDS Rooms 4+5 directly                            │
│    ├─ command_room4(directive) — only in COMMANDING mode          │
│    └─ command_room5(directive) — only in COMMANDING mode          │
│                                                                     │
│  Judge restored → Room 0 → Room 3: on_judge_restored(now_ms)      │
│    ├─ set_mode(ACTIVE)                                             │
│    ├─ war_mode_ = false                                            │
│    ├─ relay_to_room_zero("JUDGE_RESTORED:R3_STANDDOWN")           │
│    ├─ command_room4("STANDDOWN:return_authority=JUDGE")           │
│    └─ command_room5("STANDDOWN:return_authority=JUDGE")           │
│                                                                     │
└─────────────────────────────────────────────────────────────────────┘
```

---

## 4. COMPONENT DEPENDENCY MATRIX

| Component | Depends On | Provides To | Authority |
|-----------|------------|-------------|-----------|
| **Room 0 (Apex)** | — | Master secret, UndisputedCoin, evolution updates | Root |
| **Room 1 (3FA-CRT)** | Room 0 (fuel), TokenEngine | TOTP delivery, Flex minting, coin storage | Registration |
| **Room 2 (LawGic)** | Room 1 (3FA), TokenEngine, Python Judge | Warrant, Green Light | **Sole GL Authority** |
| **Python Judge** | SECRET_KEY (env) | Ruling (HMAC-signed) | Validation only |
| **JudgeBridge** | Python Judge socket | C++ ↔ Python bridge | Transport only |
| **GreenLightTrigger** | UnixRelay, LawGic (callbacks) | Warrant/GL lifecycle, Buzzkill trigger | Orchestration |
| **ERM (per room)** | TokenEngine, FuelFlow, GateStats | Warrant/GL storage, incident tracking | Evidence |
| **Buzzkill (per room)** | ERM, TokenEngine, FuelFlow, GateStats | Enforcement execution | Execution |
| **PredatorGate** | TokenEngine, FuelFlow, GateStats | Token validation with fuel cost | Gate |
| **Room 3 (Retribution)** | All shared + own ERM/Buzzkill | First response, escalation, command | Tactical |
| **Room 4 (AiZone)** | All shared + own ERM/Buzzkill | Threat radar, escalation to Room 5 | Intelligence |
| **Room 5 (SIT)** | All shared + own ERM/Buzzkill | Honeypot, coin forge, pinch, BLACKSEAL | Special ops |
| **UnixRelay** | — | Message transport (AF_UNIX) | Transport |
| **ScrambleBoot** | TokenEngine, FuelFlow, GateStats, PredatorGate | Mesh boot/rotation | Infrastructure |

---

## 5. CRITICAL AUTHORITY BOUNDARIES

### 5.1 What Each Component CANNOT Do

| Component | Cannot Do | Enforced By |
|-----------|-----------|-------------|
| **Room 1** | Issue Warrant/GL | Not Room 2; no authority |
| **Room 2 (LawGic)** | Execute enforcement | No Buzzkill; only issues auth |
| **Python Judge** | Execute enforcement | No ERM/Buzzkill access |
| **GreenLightTrigger** | Issue Warrant/GL | Only Room 2 can call issue_*() |
| **ERM** | Execute enforcement | No Buzzkill; only stores auth |
| **Buzzkill** | Issue Warrant/GL | Requires ERM has_warrant + has_green_light |
| **PredatorGate** | Issue Warrant/GL | Only validates tokens |
| **Room 3** | Issue Warrant/GL | Only requests via notify_judge() |
| **Room 4** | Issue Warrant/GL | Only escalates to Room 5 |
| **Room 5** | Issue Warrant/GL | Only tags Room 3, feeds Judge |
| **Room 0** | Issue Warrant/GL | Only commands evolution, receives copies |

### 5.2 Separation of Powers — Verified

```
AUTHORIZATION (Room 2)  →  STORAGE (ERM)  →  EXECUTION (Buzzkill)
        │                      │                   │
        │   Warrant + GL       │   has_warrant()   │   execute()
        │   issued_by=2        │   has_green_light()│   requires BOTH
        ▼                      ▼                   ▼
   LawGic.issue_*()      ERM.receive_*()      Buzzkill.execute()
   JudgeServer._sign_    ERM.has_*()          Buzzkill.execute_zero_tolerance()
```

**No component spans authorization → storage → execution.**

---

## 6. RELAY TRANSPORT — NO AUTHORITY CREATION

### 6.1 UnixRelay Role
```cpp
// relay/unix_relay.cpp — Transport only
// Broadcasts: WARRANT, GREEN_LIGHT, ALARM, WAR_MODE, WAR_STOP
// Point-to-point: send_to(room, type, payload)
// NO authentication, NO encryption, NO replay protection
// NO authorization decisions
```

### 6.2 Message Types (RelayMsgType)
| Type | Source | Target | Authority |
|------|--------|--------|-----------|
| WARRANT | Room 2 | All rooms | Transport only |
| GREEN_LIGHT | Room 2 | All rooms | Transport only |
| ALARM | Any | All | Transport only |
| WAR_MODE | Room 0 | All | Transport only |
| WAR_STOP | Room 0 | All | Transport only |

---

## 7. PoC AUTHORITY FLOW — SYNTHETIC DEMONSTRATION

### 7.1 Test Scenario: Valid Enforcement Request
```
1. Synthetic Client → Room 1: TOTP + UndisputedCoin + FlexToken
2. Room 1 → Room 2: 3FA session
3. Room 2 (LawGic): validate_3fa() [boolean in PoC, crypto in demo]
4. Room 2: issue_warrant() + issue_green_light()
5. GreenLightTrigger: on_green_light() → validate → Buzzkill
6. Buzzkill: has_warrant() + has_green_light() → ZAP
7. ERM: mark_executed()
8. Judge: receipt logged
9. Room 0: audit trail complete
```

### 7.2 Test Scenario: Missing Factor Rejection
```
1. Client → Room 1: TOTP + FlexToken (NO UndisputedCoin)
2. Room 2: validate_3fa() → false (undisputed_received = false)
3. No warrant/GL issued
4. Request rejected at authorization
```

### 7.3 Test Scenario: Invalid Certificate Rejection
```
1. Client → Room 1: Valid TOTP + Invalid UndisputedCoin (bad HMAC)
2. Room 2 (Python Judge): _validate_token() → false
3. Ruling: coin_verified=false → factors_complete=false
4. No warrant/GL issued
```

### 7.4 Test Scenario: Unauthorized Enforcement Rejection
```
1. Attacker calls Buzzkill.execute() directly
2. Buzzkill: erm_->has_warrant() → false
3. Returns NO_WARRANT
4. No enforcement executed
```

### 7.5 Test Scenario: Replay Rejection
```
1. Client → Room 1: Valid FlexToken (captured from earlier)
2. TokenEngine.verify_flex() → token.expires_at < now → false
3. Room 1: verify_incoming_token() → false
4. ERM detects TOKEN_REPLAY incident
5. Request rejected
```

---

## 8. RECOVERY AUTHORITY

### 8.1 Sector Recovery Chain
```
Room Failure Detected
        │
        ▼
Room 0 (Apex) → Triggers SCRAMBLE_BOOT
        │
        ▼
SCRAMBLE_BOOT.rotate() → Drops ports, wipes keys, regenerates
        │
        ▼
All rooms re-ignite → New boot keys, new Flex tokens
        │
        ▼
Room 0 → AV IN secures Sector Zero
        │
        ▼
Room 0 → AV OUT coordinates sector-by-sector restoration
        │    (Order, dependencies, ACKs, timeouts)
        ▼
Full mesh online → Fresh credentials, stale auth invalidated
```

### 8.2 Recovery Shards
- Each room holds shards for other rooms
- On failure: Room 3 (primary) + others contribute shards
- Room 0 coordinates reconstruction

---

## 9. CONCLUSION

**Authority is properly separated:** No component creates its own authorization. The chain is:
1. **Room 1** collects 3FA
2. **Room 2 (LawGic/Judge)** validates → issues Warrant + Green Light
3. **ERM** stores authorization state
4. **GreenLightTrigger** validates lifecycle
5. **Buzzkill** executes (requires BOTH warrant + GL from ERM)
6. **Room 0** receives audit copies, coordinates recovery

**Relays transport only** — no authority creation.

**Gap:** C++ LawGic 3FA validation uses boolean flags, not crypto. Python Judge has crypto but is unwired.

---

*Prepared by: SEU PoC Development Agent*  
*Date: 2026-12-04*  
*Authority: Founder retains sole final authority*  
*File: `/root/FlowStation-CommandCenter/repos/AI-FlowStation/seu_poc/ENFORCEMENT_AUTHORITY_DEPENDENCY_DIAGRAM.md`*