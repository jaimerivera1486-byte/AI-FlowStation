# W2_ALARM_MONITUS_RELAY_MAP.md
## Unix Alarm, Monitus, SOC, PredatorGate, and Arbitration Connections

**Mission**: ULTRA Window 2 — Central Arbitrator Hub Investigation  
**Date**: 2026-12-03  
**Classification**: FOUNDER-LEVEL INTELLIGENCE  
**Authority**: Founder retains final authority  

---

## EXECUTIVE SUMMARY

The alarm and Monitus relay architecture consists of **four interconnected relay layers**: (1) **UnixRelay** — message transport layer, (2) **Room 0 SOC** — intel command center receiving from all rooms, (3) **ErmBridge** — evidence pipeline (Room 3 → Python ERM → Judge warrant → GL → Buzzkill), (4) **GreenLightTrigger** — GL/warrant broadcast to all rooms. **Monitus (Division 3)** provides evidence/proof generation (HMAC-SHA256) but **ExecutorNode verification uses XOR instead of HMAC** — a critical mismatch causing all order-bound executions to fail. **No single component independently authorizes recovery** — alarm relays transport events; authorization flows through Judge (Room 2) → Green Light → Buzzkill.

---

## 1. RELAY ARCHITECTURE OVERVIEW

```
┌─────────────────────────────────────────────────────────────────────────────┐
│                         ALARM & MONITUS RELAY ARCHITECTURE                    │
├─────────────────────────────────────────────────────────────────────────────┤
│                                                                              │
│  SECTOR ALARM GENERATION                                                     │
│  ┌─────────────┐    AVEvent     ┌──────────────────┐                        │
│  │   Room N    │ ─────────────► │   FCFlowCore     │                        │
│  │  (Any)      │  (threat)      │  av_in_receive() │                        │
│  └─────────────┘                └────────┬─────────┘                        │
│                                           │                                   │
│                                           ▼                                   │
│  ┌─────────────────────────────────────────────────────────────────────────┐  │
│  │                    FCFlowCore INTERNAL RELAY                            │  │
│  │  1. withholding_enforce() → turf_evaluate() → ALLOW/IGNORE/ZAP/DROP    │  │
│  │  2. If CRITICAL threat → lock_room() → av_out_swarm()                  │  │
│  │  3. soc_report() → Room 0 SOC (ALL rooms)                              │  │
│  │  4. alarm_cb_() → room-specific alarm handler                          │  │
│  └─────────────────────────────────────────────────────────────────────────┘  │
│                                           │                                   │
│                     ┌───────────────────────┼───────────────────────┐        │
│                     ▼                       ▼                       ▼        │
│         ┌─────────────────┐      ┌─────────────────┐      ┌─────────────────┐│
│         │   ROOM 0 SOC    │      │   ERM BRIDGE    │      │ GREENLIGHT      ││
│         │   (INTEL HUB)   │      │  (EVIDENCE PIPE)│      │ TRIGGER         ││
│         └────────┬────────┘      └────────┬────────┘      └────────┬────────┘│
│                  │                        │                        │          │
│                  ▼                        ▼                        ▼          │
│         ┌─────────────────┐      ┌─────────────────┐      ┌─────────────────┐│
│         │  Room Status    │      │  Python ERM     │      │  Broadcast GL/  ││
│         │  Board + War    │      │  Scoring (0.75) │      │  Warrant to All ││
│         │  Mode + Federal │      │  → Judge → GL   │      │  Rooms + Room 0 ││
│         │  Warrants       │      │  → Buzzkill     │      │                 ││
│         └─────────────────┘      └─────────────────┘      └─────────────────┘│
│                  │                        │                        │          │
│                  └────────────────────────┼────────────────────────┘          │
│                                           ▼                                   │
│                              ┌─────────────────────────────────────────────┐  │
│                              │           UNIX RELAY LAYER                   │  │
│                              │  UnixRelay: /var/run/sovereign/room_*.sock   │  │
│                              │  Transports: GL, Warrant, Evidence, SOC msg  │  │
│                              └─────────────────────────────────────────────┘  │
│                                                                              │
└─────────────────────────────────────────────────────────────────────────────┘
```

---

## 2. UNIX RELAY LAYER — TRANSPORT FOUNDATION

### 2.1 UnixRelay Implementation

| Component | File | Responsibility |
|-----------|------|----------------|
| **UnixRelay** | `relay/unix_relay.hpp` (referenced in `sovereign_daemon.cpp`) | Message transport via Unix domain sockets |
| **Socket Path** | `sovereign_daemon.cpp` line 105 | `/var/run/sovereign/room_*.sock` |
| **RelayMsg** | Transport payload | Carries GL, Warrant, Evidence, SOC messages |
| **Room 2 Relay** | `sovereign_daemon.cpp` lines 103-114 | Room 2 (LawGic) relay with callbacks for WARRANT/GREEN_LIGHT |

### 2.2 Relay Message Types

| Message Prefix | Handler | Action |
|----------------|---------|--------|
| `WARRANT:` | `UnixRelay` callback (line 108-109) | Log warrant broadcast |
| `GREEN_LIGHT:` | `UnixRelay` callback (line 110-111) | Log Green Light broadcast |
| Evidence bundles | `ErmBridge::on_evidence_received()` | Forward to Python ERM |
| SOC messages | `Room0::soc_receive_intel()` | Update SOC dashboard |

### 2.3 Socket Paths (from `scramble_boot.cpp` lines 20-23)

| Room | Socket Path | Purpose |
|------|-------------|---------|
| Room 0 | `SOVEREIGN_SOCK_ROOM_0` | Apex/SOC |
| Room 1 | `SOVEREIGN_SOCK_ROOM_1` | Silent Gate |
| Room 2 | `SOVEREIGN_SOCK_ROOM_2` | Judge/LawGic |
| Room 3 | `SOVEREIGN_SOCK_ROOM_3` | Retribution/First Responder |
| Room 4 | `SOVEREIGN_SOCK_ROOM_4` | AI Zone Control |
| Room 5 | `SOVEREIGN_SOCK_ROOM_5` | SIT Doom Squad |

---

## 3. ROOM 0 SOC — INTEL COMMAND CENTER

### 3.1 SOC Implementation (`room0.cpp` lines 505-526, `room0_soc.hpp`)

| Capability | Implementation | Evidence |
|------------|----------------|----------|
| **Intel Reception** | `soc_receive_intel(intel, from_room, level)` | Line 505-515 |
| **SOC Report** | `soc_report(intel, level)` → `soc_->receive_intel()` | Line 517-526 |
| **Alert Callback** | `soc_->set_alert_callback()` → `check_war_mode_condition()` | `room0.cpp` lines 33-38 |
| **Room Status Board** | `room_status_board_[6]` tracking all rooms | Line 61-64 |
| **Critical Alert Handling** | `check_war_mode_condition()` triggered | Line 37-38 |
| **Room Panel Updates** | `soc_->update_room_panel()` | Line 276 |
| **Intel Logging** | `intel_log_` vector with timestamp/source/level | Line 528-537 |

### 3.2 SOC Callback Chain

```
Room N detects threat
    │
    ▼
FCFlowCore::av_in_receive() → soc_report()
    │
    ▼
Room0::soc_report() → Room0SOC::receive_intel()
    │
    ▼
Room0SOC alert callback → Room0::check_war_mode_condition()
    │
    ▼
If fallen rooms ≥ 2 → Room0::activate_war_mode()
```

### 3.3 SOC Dashboard (`room0_soc.hpp`)

| Feature | Implementation |
|---------|----------------|
| **Room Panels** | `update_room_panel(panel)` with room_id, status, timestamp |
| **Critical Count** | `critical_count()` / `get_unacknowledged()` |
| **Dashboard Print** | `print_dashboard()` called at Room 0 start |

---

## 4. ERM BRIDGE — EVIDENCE PIPELINE

### 4.1 ErmBridge Implementation (`integration/erm_bridge.hpp`)

| Stage | Component | Function | Evidence |
|-------|-----------|----------|----------|
| **1. Evidence Collection** | Room 3 (Retribution) | `submit_evidence(session_id, target_id, items)` | Line 65-69 |
| **2. Relay Receive** | Any room via UnixRelay | `on_evidence_received(RelayMsg)` | Line 72 |
| **3. Python ERM Scoring** | Python ERM Server | `score_with_erm(bundle)` → `send_to_erm()` | Lines 92-101 |
| **4. Score Evaluation** | ErmBridge | `process_scored_bundle()` → if score ≥ 0.75 → warrant | Lines 80, 51 |
| **3. Judge Warrant** | GreenLightTrigger | `issue_warrant()` → broadcasts warrant | `green_light_trigger.hpp` lines 61-68 |
| **4. Green Light** | GreenLightTrigger | `issue_green_light()` → broadcasts GL | `green_light_trigger.hpp` lines 52-58 |
| **5. Buzzkill Execution** | GreenLightTrigger callback | `on_buzzkill(GL, Warrant)` → Buzzkill executes | `green_light_trigger.hpp` lines 28-31 |

### 4.2 Evidence Bundle Structure (`erm_bridge.hpp` lines 37-48)

```cpp
struct EvidenceBundle {
    std::string bundle_id;
    std::string session_id;
    std::string target_id;
    std::string collected_by;        // Room name
    uint8_t     collected_by_room;   // Room ID
    std::vector<std::string> evidence_items;
    std::string evidence_hash;       // SHA of items
    int64_t     collected_at_ms;
    float       score;               // ERM score 0.0 - 1.0
    bool        score_passed;        // >= 0.75 threshold
};
```

### 4.3 Python ERM Server (`python/sovereign/erm_server.py`)

| Feature | Implementation |
|---------|----------------|
| **Socket** | `/tmp/sovereign/erm_python.sock` (chmod 0666) |
| **Scoring** | Cumulative weights per evidence type |
| **Weights** | `FAILED_AUTH_ATTEMPT:0.10` ... `ACCOUNT_TAKEOVER:0.45` |
| **Threshold** | `WARRANT_THRESHOLD = 0.75` |
| **Multiplier** | `MULTIPLE_FAILED_LOGINS:N` scales 0.20 + N*0.02 (cap 0.50) |

---

## 5. GREENLIGHT TRIGGER — WARRANT/GL BROADCAST

### 5.1 GreenLightTrigger (`integration/green_light_trigger.hpp`)

| Responsibility | Implementation |
|----------------|----------------|
| **Receive GL/Warrant** | `on_green_light(RelayMsg)`, `on_warrant(RelayMsg)` | Lines 46-49 |
| **Judge Issues GL** | `issue_green_light(session_id, target_id, action, warrant_id, judge_signature)` | Lines 52-58 |
| **Judge Issues Warrant** | `issue_warrant(session_id, target_id, target_room, crime, evidence_hash, judge_signature)` | Lines 61-68 |
| **War Mode Bypass** | `set_war_mode(bool)` → `in_war_mode()` | Lines 71-72 |
| **Broadcast** | Via UnixRelay to all rooms | `relay_` member |
| **Room 0 Copy** | Room 0 always receives copy of warrant/GL | `Warrant.copy_to = 0` |

### 5.2 Warrant Structure (`mesh_types.h` lines 148-164)

```cpp
struct Warrant {
    std::string warrant_id;       // "WRT_001_<ms>"
    std::string session_id;
    std::string target_id;        // IP / entity / session
    std::string target_room;      // Which room acts
    std::string crime;            // What they did
    std::string evidence_hash;    // SHA of evidence packet
    std::string judge_signature;  // Room 2 auth signature
    uint8_t     issued_by;        // Must be Room 2
    uint8_t     copy_to;          // Room 0 always gets copy
    int64_t     issued_at_ms;
    int64_t     expires_at_ms;    // 24hr default
    bool        executed;         // Has Buzzkill acted?
    ThreatLevel threat_level;
};
```

### 5.3 Green Light Structure (`mesh_types.h` lines 173-185)

```cpp
struct GreenLight {
    std::string gl_id;            // "GL_001_<ms>"
    std::string session_id;
    std::string target_id;
    std::string action;           // ZAP / LOCK / HONEYPOT / CERTIFY
    std::string judge_signature;  // Room 2 auth signature
    std::string warrant_id;       // Links to originating warrant
    uint8_t     issued_by;        // Must be Room 2
    int64_t     issued_at_ms;
    int64_t     expires_at_ms;
};
```

---

## 6. MONITUS (DIVISION 3) — EVIDENCE/PROOF GENERATION

### 6.1 Monitus Proof Engine (`src/sectors/s0_monitus/monitus_proof_engine.cpp`)

| Capability | Implementation | Evidence |
|------------|----------------|----------|
| **Vector A Generation** | `generate_vector_a(flow_cycle, sector, entropy)` → HMAC-SHA256 6-component | Lines 26-55 |
| **Hidden Core Derivation** | `derive_hidden_core()` — 6-component HMAC (master_secret, hardware_dna, flow_cycle, sector, entropy, tick_salt) | Lines 57-120 |
| **Proof Signature** | `generate_proof_signature(VectorA, VectorB, flow_cycle)` → HMAC-SHA256 with master_secret | Lines 122-160 |
| **Key Generation** | `generate_key(sector)` → OpenSSL RAND for seed/split | Lines 15-29 |
| **Proof Generation** | `generate_proof(sector, health, alert)` → Random proof | Lines 31-46 |
| **Alert Issuance** | `issue_alert(level, source, event_code, message)` | Lines 48-73 |

### 6.2 MSF Vectors (`triage_types.hpp`)

| Vector | Composition | Purpose |
|--------|-------------|---------|
| **MSF_VectorA** | `flow_cycle + sector + tick_salt + undisputed_coin (HMAC-SHA256)` | Top Loop — HMAC-SHA256 |
| **MSF_VectorB** | `flow_cycle + sector + challenge_hash (SHA-256)` | Bottom Loop — SHA-256 |
| **Proof Signature** | `HMAC(master_secret, VectorA.undisputed_coin || VectorB.challenge_hash || flow_cycle)` | Order-bound execution proof |

### 6.3 CRITICAL MISMATCH — HMAC Generation vs XOR Verification

| Component | Algorithm | Location | Status |
|-----------|-----------|----------|--------|
| **MonitusProofEngine** | **HMAC-SHA256** proof generation | `monitus_proof_engine.cpp:122-160` | **VERIFIED** |
| **ExecutorNode** | **XOR** verification (`witness_a.undisputed_coin[i] ^ witness_b.challenge_hash[i]`) | `executor_node.cpp:80-82` | **CRITICAL BUG** |

**Impact**: **All order-bound executions permanently rejected** — HMAC-generated proofs cannot match XOR verification.

**Evidence**: 
- `monitus_proof_engine.cpp:149-155` — `HMAC(EVP_sha256(), master_secret, proof_message, proof_signature)`
- `executor_node.cpp:80-82` — `expected_signature[i] = witness_a.undisputed_coin[i] ^ witness_b.challenge_hash[i]`

---

## 7. PREDATORGATE — SECURITY GATE IN RELAY CHAIN

### 7.1 PredatorGate Role in Relay Chain

| Position | Function | Evidence |
|----------|----------|----------|
| **Token Validation** | Every FlexToken validated before room entry | `predator_gate.cpp` lines 49-108 |
| **Fuel Cost** | `check_fuel(room_id)` before validation | Lines 25-32 |
| **Replay Protection** | `token.is_alive(now_ms)` expiry check | Lines 59-69 |
| **Target Room Match** | `token.target_room == room_id` | Lines 72-83 |
| **HMAC Verification** | `token_engine_->verify_flex()` with constant-time compare | Lines 86-98 |
| **Secure Zero** | Token wiped after validation (pass or fail) | Lines 65-66, 79-80, 94-95, 105-106 |
| **UndisputedCoin Validation** | Timestamp ±30s + HMAC const-time compare | Lines 112-159 |
| **Should Zap** | `gate_stats_->has_criticals()` triggers zap | Line 164 |

### 7.2 PredatorGate in Relay Chain

```
External Request → PredatorGate (HMAC+fuel+replay) → LawGic (door/zap) 
  → ERM (warrant/GL) → Buzzkill (enforcement) → Judge Server (GL issuance)
```

---

## 8. ALARM RELAY FLOW — COMPLETE PATH

### 8.1 Sector Alarm Generation → Arbitration

```
1. SECTOR ALARM GENERATION
   Room N detects threat (AVEvent)
        │
        ▼
2. FCFlowCore::av_in_receive(event)
   ├── withholding_enforce() → turf_evaluate() → ALLOW/IGNORE/ZAP/DROP/EXECUTE
   ├── If CRITICAL: lock_room() → av_out_swarm()
   ├── soc_report() → Room 0 SOC (ALL rooms)
   └── alarm_cb_() → room-specific handler
        │
        ▼
3. ROOM 0 SOC (INTEL HUB)
   ├── soc_report() → Room0SOC.receive_intel()
   ├── Room status board update
   ├── check_war_mode_condition() → activate_war_mode() if ≥2 fallen
   ├── Federal predator cross-room if needed
   └── Federal warrants issued if needed
        │
        ▼
4. EVIDENCE PIPELINE (if Room 3)
   Room 3 → ErmBridge.submit_evidence()
        │
        ▼
   Python ERM scoring (cumulative weights, threshold 0.75)
        │
        ▼
   Score ≥ 0.75 → GreenLightTrigger.issue_warrant() → broadcast
        │
        ▼
   Judge issues Green Light → GreenLightTrigger.issue_green_light()
        │
        ▼
5. GREEN LIGHT TRIGGER
   ├── on_green_light() → BuzzkillCallback(GL, Warrant)
   ├── Broadcast GL + Warrant to ALL rooms via UnixRelay
   ├── Room 0 receives copy (copy_to = 0)
   └── Buzzkill executes enforcement
        │
        ▼
6. BUZZKILL EXECUTION
   ├── Verify warrant + GL via ERM
   ├── Execute mode (STRIKE/STUN/ZAP/NUKE)
   ├── Update zap count, GL state (EXECUTED/RE_ENGAGED/ESCALATED)
   ├── Report to Judge (receipt)
   └── Check SIT escalation at 3 zaps
```

---

## 9. MONITUS RELAY ROLES — CLARIFIED

| Role | Monitus Implementation | In Relay Chain |
|------|------------------------|----------------|
| **Evidence/Proof Source** | Generates HMAC-SHA256 proofs, crypto proofs, alerts | Provides Vector A/B to ExecutorNode |
| **Proof Generator** | `generate_proof_signature()` — HMAC-SHA256 | Supplies proof to order-bound executor |
| **Key Generator** | `generate_key()` — OpenSSL RAND | Supplies key material for sectors |
| **Alert Issuer** | `issue_alert()` — MonitusAlert packets | Feeds SOC/intel |
| **Relay Coordinator** | **NOT** — Monitus does not relay alarms | Alarm relay via UnixRelay/SOC |
| **Enforcement** | **NOT** — Monitus does not enforce | Enforcement via Buzzkill/Censor |
| **Authorization** | **NOT** — Monitus does not authorize | Authorization via Judge → GL → Buzzkill |

---

## 10. PREDICATEGATE PARTICIPATION IN RELAY

| PredatorGate Function | Relay Participation |
|----------------------|---------------------|
| **Token Gate** | Every cross-room FlexToken validated before relay delivery |
| **Fuel Cost** | Each validation consumes fuel — rate limiting |
| **Replay Protection** | Expiry + nonce prevents replayed relay messages |
| **HMAC Verification** | Constant-time HMAC-SHA256 — cryptographic integrity |
| **Reject Reasons** | EXPIRED/REPLAYED/RATE_LIMIT/INVALID_HMAC/MAX_STRIKES → reported via GateStats |
| **Should Zap** | `gate_stats_->has_criticals()` → triggers Buzzkill zap |

---

## 11. CENTRAL ARBITRATOR RECEPTION & JUDGE REFERRAL

### 11.1 Judge Referral Path

```
Room 3 Evidence → ErmBridge → Python ERM (score ≥ 0.75) 
    → GreenLightTrigger.issue_warrant() → UnixRelay broadcast
    → Judge (Room 2) issues Green Light via GreenLightTrigger.issue_green_light()
    → GreenLightTrigger.on_green_light() → BuzzkillCallback
    → Buzzkill executes (warrant + GL verified via ERM)
```

### 11.2 Judge Bridge (C++ ↔ Python)

| Component | Role | Evidence |
|-----------|------|----------|
| **JudgeBridge** | C++ forwards Undisputed+Flex to Python Judge | `judge_bridge.hpp` lines 31-35 |
| **Python Judge** | Validates tokens → issues ruling | `judge_server.py` lines 94-128 |
| **Ruling** | Includes GL signature, expires_at, factors_complete | `auth_flow.hpp` lines 67-78 |

---

## 12. SECTOR-SPECIFIC RESPONSE ROUTING

| Sector/Room | Response Route | Implementation |
|-------------|----------------|----------------|
| **Room 0 (Apex)** | Federal predator cross-room, federal warrants, war mode | `room0.cpp` lines 151-165, 376-414, 306-366 |
| **Room 2 (Judge)** | Warrant/GL issuance, 3FA merge, threat scoring, Room 5 escalation | `room_core.h` lines 129-164 |
| **Room 3 (Evidence)** | Evidence collection → ErmBridge → ERM scoring | `erm_bridge.hpp` lines 65-69 |
| **Room 4 (Zone)** | Location check for 3FA | `auth_flow.hpp` line 136 |
| **Room 5 (SIT)** | Escalation target, special ops | `room_core.h` lines 162-164 |
| **All Rooms** | AV OUT swarm participation, turf stroll | `fc_flow_core.cpp` lines 244-299 |

---

## 13. ACKNOWLEDGEMENT & RECOVERY REPORTING

| Report Type | Path | Implementation |
|-------------|------|----------------|
| **Zap Receipt** | Buzzkill → `report_zap_to_judge()` → UnixRelay | `buzzkill.cpp` lines 299-328 |
| **SOC Report** | Any room → `soc_report()` → Room 0 SOC | `fc_flow_core.cpp` lines 432-443 |
| **Room Status** | Room 0 updates board | `room0.cpp` lines 259-291 |
| **Recovery Shards** | LawGic `hold_shard()` / `contribute_shard()` | `room_core.cpp` lines 287-315 |
| **AV OUT Respawn** | `av_out_respawn_check()` → stand by or stand down | `fc_flow_core.cpp` lines 316-348 |
| **Recovery Report** | Room 0 federal warrants for Room 4/5 | `room0.cpp` lines 456-477 |

---

## 14. MISSING/BROKEN RELAY CONNECTIONS

| Connection | Expected | Actual | Status |
|------------|----------|--------|--------|
| **C++ Judge** | LawGic calls C++ Judge | **Only Python Judge exists** | **MISSING** |
| **Mesh Socket in 8CV** | AEAD/NonceStore in tick | **Not integrated** | **MISSING** |
| **Room 0 ↔ LawGic IPC** | Unix socket `/var/run/sovereign/room_2.sock` | **Commented, not implemented** | **MISSING** |
| **ERM ↔ Judge IPC** | Unix socket `/tmp/sovereign/erm.sock` | **Commented, not implemented** | **MISSING** |
| **ExecutorNode HMAC Verify** | HMAC verify matching MonitusProofEngine | **XOR instead of HMAC** | **BROKEN** |
| **FC_FLOW- ERM** | Real ERM for Censor | **STUB (always false)** | **BROKEN** |
| **FC_FLOW- Sectors** | Sector implementations | **All STUBs** | **MISSING** |
| **Justice Log HMAC** | HMAC-SHA256 for tamper evidence | **std::hash used** | **MISSING** |

---

## 15. SOURCE EVIDENCE INDEX

| Connection | Repository | Branch | File | Lines |
|------------|------------|--------|------|-------|
| UnixRelay transport | Sovereign_PEU | main | `relay/unix_relay.hpp` (referenced) | — |
| Room 0 SOC intel hub | Sovereign_PEU | main | `room0.cpp` | 505-526 |
| SOC alert callback | Sovereign_PEU | main | `room0.cpp` | 33-38 |
| SOC room status board | Sovereign_PEU | main | `room0.cpp` | 61-64 |
| SOC war mode trigger | Sovereign_PEU | main | `room0.cpp` | 306-366 |
| ERM Bridge evidence pipeline | Sovereign_PEU | main | `integration/erm_bridge.hpp` | 55-80 |
| Python ERM scoring | Sovereign_PEU | main | `python/sovereign/erm_server.py` | 96-124 |
| GreenLightTrigger broadcast | Sovereign_PEU | main | `integration/green_light_trigger.hpp` | 46-68 |
| GreenLightTrigger war mode | Sovereign_PEU | main | `integration/green_light_trigger.hpp` | 71-72 |
| JudgeBridge C++↔Python | Sovereign_PEU | main | `auth/judge_bridge.hpp` | 23-46 |
| Python Judge Server | Sovereign_PEU | main | `python/sovereign/judge_server.py` | 94-128 |
| AuthFlow 3FA flow | Sovereign_PEU | main | `auth/auth_flow.hpp` | 116-161 |
| PredatorGate validation | Sovereign_PEU | main | `predator_gate.cpp` | 49-108 |
| PredatorGate fuel cost | Sovereign_PEU | main | `predator_gate.cpp` | 25-32 |
| PredatorGate replay protection | Sovereign_PEU | main | `predator_gate.cpp` | 59-69 |
| PredatorGate HMAC verify | Sovereign_PEU | main | `predator_gate.cpp` | 86-98 |
| MonitusProofEngine HMAC gen | Triage_Monitus- | main | `monitus_proof_engine.cpp` | 122-160 |
| ExecutorNode XOR verify | Triage_Monitus- | main | `executor_node.cpp` | 80-82 |
| FCFlowCore AV IN | Sovereign_PEU | main | `fc_flow_core.cpp` | 82-103 |
| FCFlowCore AV OUT swarm | Sovereign_PEU | main | `fc_flow_core.cpp` | 244-299 |
| FCFlowCore TURF token check | Sovereign_PEU | main | `fc_flow_core.cpp` | 139-159 |
| FCFlowCore turf stroll | Sovereign_PEU | main | `fc_flow_core.cpp` | 260-299 |
| Room 0 SOC report | Sovereign_PEU | main | `room0.cpp` | 517-526 |
| Room 0 federal warrants | Sovereign_PEU | main | `room0.cpp` | 376-414 |
| Room 0 war mode | Sovereign_PEU | main | `room0.cpp` | 306-366 |
| Room 0 federal swarm | Sovereign_PEU | main | `room0.cpp` | 456-477 |
| Room 0 AV OUT swarm | Sovereign_PEU | main | `room0.cpp` | 456-477 |
| Buzzkill execution | Sovereign_PEU | main | `buzzkill.cpp` | 82-177 |
| Buzzkill GL/warrant check | Sovereign_PEU | main | `buzzkill.cpp` | 92-106 |
| Buzzkill SIT escalation | Sovereign_PEU | main | `buzzkill.cpp` | 166-173 |
| FC_FLOW- ERM STUB | FC_FLOW- | main | `core_engine/include/fc_flow/enforcement/erm_stub.hpp` | 9-16 |
| FC_FLOW- Censor depends on STUB | FC_FLOW- | main | `censor.cpp` | 91-106 |

---

**Report Complete**: W2_ALARM_MONITUS_RELAY_MAP.md  
**Classification**: FOUNDER-LEVEL INTELLIGENCE  
**Status**: ✅ COMPLETE — Alarm and Monitus relay architecture mapped with source evidence