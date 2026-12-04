# W2_CENTRAL_HUB_PROPOSED_ARCHITECTURE.md
## Proposed Central Arbitrator Hub with Explicit Authority and Interface Boundaries

**Mission**: ULTRA Window 2 — Central Arbitrator Hub Investigation  
**Date**: 2026-12-03  
**Classification**: FOUNDER-LEVEL INTELLIGENCE  
**Authority**: Founder retains final authority  

---

## EXECUTIVE SUMMARY

This document proposes a **Central Arbitrator Hub (CAH)** architecture that consolidates the strongest existing implementations into a unified, secure, and auditable arbitration system. The proposal preserves the **proven strongest implementations** (Sovereign_PEU LawGic, Room 0, GreenLightTrigger, ErmBridge, Buzzkill, PredatorGate, EightCV, ScrambleBoot, AI-FlowStation Governance, Triage MonitusProofEngine) while **replacing critical failures** (FC_FLOW- STUBs, Judge Server TEST_MODE/hardcoded key, ExecutorNode XOR verify, mesh socket integration, C++ Judge missing).

**Core Principle**: *One authoritative arbitration path. LawGic/Room 2 remains sole Green Light authority. Room 0 remains Apex. UNDISPUTED + FLEX mandatory. Monitus supplies evidence. Alarm relays transport only. PredatorGate gates. AV OUT executes validated authorization only.*

---

## 1. ARCHITECTURAL PRINCIPLES (NON-NEGOTIABLE)

| Principle | Enforcement |
|-----------|-------------|
| **LawGic/Room 2 = Sole Green Light Authority** | Enforced by `GreenLightTrigger::issue_green_light()` — only Room 2 calls |
| **Room 0 = Apex** | Holds all keys, federal predator, SOC, war mode, federal warrants |
| **UNDISPUTED + FLEX Mandatory** | `FlexToken.factor_one` + `factor_two` both required for validation |
| **FLEX Internal to PEU** | `FlexToken` never exposed outside mesh |
| **Monitus = Evidence/Proof Source** | Generates HMAC-SHA256 proofs, supplies Vector A/B — no enforcement |
| **Alarm Relays Transport Only** | UnixRelay/SOC transport events — no authorization |
| **PredatorGate = Security Gate** | Fuel cost + HMAC-SHA256 + replay protection + secure zero |
| **AV OUT = Controlled Output** | Only executes validated authorization (warrant + GL verified) |
| **Room Zero ≠ Competing Judge** | Apex oversight only — federal predator, warrants, war mode |
| **Division 4 Room Foundation** | All 6 rooms boot by default via ScrambleBoot |
| **Operator Authority** | Rank 5 (highest) — explicit industrial execution guard |
| **Failures ≠ Authorization** | Failures → surgical halt / drop / lock — never implicit grant |

---

## 2. CENTRAL ARBITRATOR HUB ARCHITECTURE

```
┌─────────────────────────────────────────────────────────────────────────────────┐
│                        CENTRAL ARBITRATOR HUB (CAH)                              │
├─────────────────────────────────────────────────────────────────────────────────┤
│                                                                                  │
│  ┌──────────────────────────────────────────────────────────────────────────┐  │
│  │                    LAWGIC — ROOM 2 (SOLE GL AUTHORITY)                    │  │
│  │  • Warrant Issuance (issue_warrant)                                      │  │
│  │  • Green Light Issuance (issue_green_light)                              │  │
│  │  • 3FA Token Collection (receive_totp/undisputed/flex)                   │  │
│  │  • Judge Ruling (validate_3fa, issue_ruling)                             │  │
│  │  • Threat Scoring (get/update_threat_score, escalate_to_room5)           │  │
│  │  • AV Detect, Lock Room, Drop Hostile, Self-Destruct, Recovery Shards   │  │
│  └──────────────────────────────────────────────────────────────────────────┘  │
│                                    │                                            │
│                    ┌───────────────┼───────────────┐                           │
│                    ▼               ▼               ▼                           │
│         ┌─────────────────┐ ┌─────────────────┐ ┌─────────────────┐          │
│         │  GREENLIGHT     │  │    ERM BRIDGE   │  │   JUDGE BRIDGE  │          │
│         │  TRIGGER        │  │  (EVIDENCE PIPE)│  │  (C++↔PYTHON)   │          │
│         │                 │  │                 │  │                 │          │
│         │ • Broadcast GL/ │  │ • Room 3 submits│  │ • C++ forwards  │          │
│         │   Warrant       │  │   evidence      │  │   Undisputed+   │          │
│         │ • War mode      │  │ • Python ERM    │  │   Flex to Python│          │
│         │   bypass        │  │   scoring       │  │   Judge         │          │
│         │ • Room 0 copy   │  │   (threshold    │  │ • Receives      │          │
│         │ • Validation    │  │    0.75)        │  │   Ruling        │          │
│         └────────┬────────┘ └────────┬────────┘ └────────┬────────┘          │
│                  │                   │                   │                    │
│                  └───────────────────┼───────────────────┘                    │
│                                      ▼                                        │
│         ┌─────────────────────────────────────────────────────────────────┐   │
│         │                      BUZZKILL (ENFORCEMENT)                     │   │
│         │  • Warrant + GL required (via ERM)                              │   │
│         │  • Zero tolerance (room fall, account takeover)                │   │
│         │  • SIT escalation at 3 zaps                                     │   │
│         │  • Judge receipts for every zap                                 │   │
│         │  • FuelFlow.throttle() + TokenEngine.invalidate() + wipe data  │   │
│         │  • Calls RoomCore.lock_room() → TurfControl enforces           │   │
│         └─────────────────────────────────────────────────────────────────┘   │
│                                      │                                        │
└──────────────────────────────────────┼────────────────────────────────────────┘
                                       │
                    ┌──────────────────┼──────────────────┐
                    ▼                  ▼                  ▼
          ┌─────────────────┐ ┌─────────────────┐ ┌─────────────────┐
          │   ROOM 0        │  │   MONITUS       │  │   PREDATOR    │
          │   (APEX/SOC)    │  │  (EVIDENCE/     │  │  GATE         │
          │                 │  │   PROOF SOURCE) │  │               │
          │ • Key Vault     │  │                 │  │ • Fuel cost   │
          │ • Federal       │  │ • HMAC-SHA256   │  │ • HMAC-SHA256 │
          │   Predator      │  │   proof gen     │  │   const-time  │
          │ • SOC Dashboard │  │ • Vector A/B    │  │ • Replay prot │
          │ • War Mode      │  │   for Executor  │  │ • Secure zero │
          │ • Federal       │  │ • Key gen       │  │ • Should zap  │
          │   Warrants      │  │ • Alert issuance│  │ • Should zap  │
          │ • AV IN/OUT     │  │                 │  │               │
          │   Federal       │  │                 │  │               │
          └─────────────────┘ └─────────────────┘ └─────────────────┘
                    │                  │                  │
                    └──────────────────┼──────────────────┘
                                       ▼
          ┌─────────────────────────────────────────────────────────────────┐
          │                    ALL ROOMS (0-5) — FCFLOWCORE                 │
          │  Each room: AV IN → TURF (token check, evaluation, zap)        │
          │              → AV OUT (swarm, turf stroll, self-destruct,      │
          │                         respawn check, respawn check)          │
          │              → Predator loop (100ms) → SOC report → Room 0     │
          │              → Withholding enforcement (ALLOW/IGNORE/ZAP/      │
          │              DROP/EXECUTE) → Room lock/unlock → TURF enforces  │
          └─────────────────────────────────────────────────────────────────┘
```

---

## 2.1 Component Responsibilities & Interfaces

### 2.1.1 LawGic (Room 2) — Sole Green Light Authority

| Interface | Method | Authority | Called By |
|-----------|--------|-----------|-----------|
| **Warrant Issuance** | `issue_warrant(session_id, target_id, crime, evidence_hash, now_ms)` | **Sole** | ErmBridge (after ERM score ≥ 0.75) |
| **Green Light Issuance** | `issue_green_light(warrant_id, action, now_ms)` | **Sole** | ErmBridge (after warrant confirmed) |
| **3FA Token Collection** | `receive_totp()`, `receive_undisputed_token()`, `receive_flex_token()` | **Sole** | AuthFlow (Room 0/3/4) |
| **Judge Ruling** | `validate_3fa()`, `issue_ruling()` | **Sole** | AuthFlow / JudgeBridge |
| **Threat Scoring** | `get_threat_score()`, `update_threat_score()`, `escalate_to_room5()` | **Sole** | Buzzkill, PredatorGate, AV OUT |
| **Enforcement** | `zap_with_warrant()`, `zap_zero_tolerance()`, `av_detect()`, `lock_room()`, `drop_hostile()` | **Sole** | AV IN, AV OUT, PredatorGate |

**Authority Boundary**: **Only LawGic issues warrants and Green Lights**. No other component may issue.

---

### 2.1.2 Room 0 (Apex/SOC) — Federal Authority

| Interface | Method | Authority | Called By |
|-----------|--------|-----------|-----------|
| **Key Management** | `issue_key()`, `validate_key()`, `revoke_key()`, `get_flex_token()` | **Sole** | All rooms (via ScrambleBoot/AuthFlow) |
| **Federal Predator** | `federal_predator_cross()`, `federal_predator_sweep_all()` | **Sole** | Room 0 internal, AV OUT swarm |
| **Room Status** | `update_room_status()`, `get_room_status()`, `count_fallen_rooms()` | **Sole** | All rooms (via `soc_report()`) |
| **War Mode** | `activate_war_mode()`, `deactivate_war_mode()`, `is_war_mode()` | **Sole** | Room 0 internal (triggered by fallen rooms) |
| **Federal Warrants** | `issue_federal_warrant(target_room, intel, level, needs_commander)` | **Sole** | Room 0 internal (AV OUT swarm, SOC) |
| **SOC** | `soc_receive_intel()`, `soc_report()`, `get_soc()` | **Sole** | All rooms (via `soc_report()` callback) |
| **AV IN/OUT Override** | `av_in_receive()`, `av_in_local_threat()`, `av_out_swarm()` | **Federal** | AV IN/OUT events |
| **Key Vault** | `issue_key()`, `validate_key()`, `revoke_key()`, `get_flex_token()` | **Sole** | ScrambleBoot, AuthFlow |

**Authority Boundary**: **Room 0 is Apex** — holds all keys, federal predator, SOC, war mode. **Not a Judge** — does not issue Green Lights.

---

### 2.1.3 GreenLightTrigger — Broadcast Authority

| Interface | Method | Authority | Called By |
|-----------|--------|-----------|-----------|
| **Broadcast GL** | `issue_green_light(session_id, target_id, action, warrant_id, judge_signature)` | **Sole** | LawGic (after warrant) |
| **Broadcast Warrant** | `issue_warrant(session_id, target_id, target_room, crime, evidence_hash, judge_signature)` | **Sole** | LawGic (after ERM score ≥ 0.75) |
| **Receive GL/Warrant** | `on_green_light(RelayMsg)`, `on_warrant(RelayMsg)` | **Transport** | UnixRelay |
| **War Mode Bypass** | `set_war_mode(bool)`, `in_war_mode()` | **Control** | LawGic/Room 0 |
| **Validation** | `validate_green_light()`, `validate_warrant()` | **Internal** | `on_green_light()`, `on_warrant()` |

**Authority Boundary**: **Only LawGic calls `issue_green_light()` and `issue_warrant()`**. GreenLightTrigger only broadcasts.

---

### 2.1.4 ErmBridge — Evidence Pipeline

| Interface | Method | Authority | Called By |
|-----------|--------|-----------|-----------|
| **Submit Evidence** | `submit_evidence(session_id, target_id, items)` | **Transport** | Room 3 (Retribution) |
| **Receive Evidence** | `on_evidence_received(RelayMsg)` | **Transport** | UnixRelay |
| **Python ERM Scoring** | `score_with_erm(bundle)` → `send_to_erm()` | **Scoring** | Internal |
| **Process Scored Bundle** | `process_scored_bundle(bundle)` → if score ≥ 0.75 → `gl_trigger.issue_warrant()` | **Pipeline** | Internal (callback from Python ERM) |
| **Score Callback** | `set_scored_callback(cb)` | **Config** | LawGic/CAH init |

**Authority Boundary**: **ErmBridge transports and scores — does not authorize**. Authorization flows through LawGic → GreenLightTrigger → Buzzkill.

---

### 2.1.5 JudgeBridge — C++ ↔ Python Arbitration

| Interface | Method | Authority | Called By |
|-----------|--------|-----------|-----------|
| **Request Ruling** | `request_ruling(session_id, undisputed, flex)` → `JudgeRuling` | **Arbitration** | AuthFlow / LawGic |
| **Judge Alive Check** | `judge_alive()` | **Health** | CAH init |
| **Python Judge Socket** | `/tmp/sovereign/judge_python.sock` | **Transport** | Internal |

**Authority Boundary**: **JudgeBridge transports — Python Judge issues ruling**. LawGic validates ruling via `validate_3fa()`.

---

### 2.1.6 Buzzkill — Enforcement Engine

| Interface | Method | Authority | Called By |
|-----------|--------|-----------|-----------|
| **Execute (Warrant+GL)** | `execute(target_id, mode, reason, now_ms)` | **Enforcement** | GreenLightTrigger callback |
| **Zero Tolerance** | `execute_zero_tolerance(target_id, incident, evidence, now_ms)` | **Self-Defense** | LawGic `zap_zero_tolerance()` |
| **SIT Escalation** | `escalate_to_sit(target_id, zap_id, now_ms)` | **Escalation** | Internal (at 3 zaps) |
| **Report to Judge** | `report_zap_to_judge(zap_id, now_ms)` | **Reporting** | Internal (after every zap) |

**Authority Boundary**: **Buzzkill executes ONLY with valid warrant + GL from ERM**. No independent authorization.

---

### 2.1.6 PredatorGate — Security Gate

| Interface | Method | Authority | Called By |
|-----------|--------|-----------|-----------|
| **Validate Flex** | `validate_flex(token, room_id, now_ms)` → `ValidationResult` | **Gate** | LawGic `verify_incoming_token()`, `open_door()`, FCFlowCore TURF |
| **Validate Undisputed** | `validate_undisputed(seed, seed_len, expected, timestamp, room_id, now_ms)` | **Gate** | LawGic, AuthFlow |
| **Should Zap** | `should_zap()` → `gate_stats_->has_criticals()` | **Trigger** | Buzzkill/CAH |

**Authority Boundary**: **PredatorGate validates — does not authorize**. Returns `ValidationResult` (PASS/FAIL_*).

---

### 2.1.7 MonitusProofEngine — Evidence/Proof Source

| Interface | Method | Authority | Called By |
|-----------|--------|-----------|-----------|
| **Generate Vector A** | `generate_vector_a(flow_cycle, sector, entropy)` → `MSF_VectorA` | **Proof Gen** | ExecutorNode (via CAH) |
| **Generate Proof Signature** | `generate_proof_signature(VectorA, VectorB, flow_cycle)` → `array[32]` | **Proof Gen** | CAH / ExecutorNode |
| **Generate Key** | `generate_key(sector)` → `KeyMaterial` | **Key Gen** | CAH init |
| **Generate Proof** | `generate_proof(sector, health, alert)` → `CryptoProof` | **Evidence** | MonitusCore |
| **Issue Alert** | `issue_alert(level, source, event_code, message)` → `MonitusAlert` | **Alert** | SOC/CAH |

**Authority Boundary**: **Monitus generates proofs/evidence — does not enforce or authorize**.

---

### 2.1.8 ExecutorNode — Order-Bound Execution (FIXED)

| Interface | Method | Authority | Called By |
|-----------|--------|-----------|-----------|
| **Execute Order** | `execute_order_bound(command, witness_a, witness_b)` → `ExecutionStatus` | **Execution** | CAH / Order source |
| **Verify Proof (FIXED)** | `verify_proof_signature(command, witness_a, witness_b)` → **HMAC-SHA256** | **Verification** | Internal |
| **Command Freshness** | `is_command_fresh(issued_at_ms)` | **Replay Protection** | Internal |
| **Hardware Callback** | `register_hardware_callback(type, callback)` | **Execution** | CAH init |

**Critical Fix**: `verify_proof_signature()` **must use HMAC-SHA256** matching MonitusProofEngine, not XOR.

---

### 2.1.9 FCFlowCore (Per Room) — AV IN/TURF/AV OUT

| Interface | Method | Authority | Called By |
|-----------|--------|-----------|-----------|
| **AV IN** | `av_in_receive(event)`, `av_in_local_threat()`, `av_in_rush_secure_room0()` | **Detection** | External / Internal |
| **TURF Token Check** | `turf_check_token(token)` → `bool` | **Gate** | Internal (`withholding_enforce`) |
| **TURF Evaluation** | `turf_evaluate(event)` → `WithholdAction` | **Evaluation** | `withholding_enforce()` |
| **TURF ZAP** | `turf_zap(event)` | **Enforcement** | `withholding_enforce()` |
| **AV OUT Swarm** | `av_out_swarm(triggered_room)` | **Response** | `av_in_local_threat()`, `withholding_enforce()` (EXECUTE) |
| **Turf Stroll** | `av_out_turf_stroll(start_room)` | **Recovery** | `av_out_swarm()` |
| **Self-Destruct/Respawn** | `av_out_self_destruct()`, `av_out_respawn_check()` | **Recovery** | Territory check, respawn |
| **Room Lock** | `lock_room()`, `unlock_room()`, `is_locked()` | **Enforcement** | Buzzkill, AV IN, AV OUT |
| **SOC Report** | `soc_report(intel, level)` | **Reporting** | Internal (all events) |
| **Predator Loop** | `predator_loop()`, `turf_predator_monitor()` | **Monitoring** | Internal (100ms cycle) |

---

## 3. MESSAGE FLOWS & SEQUENCES

### 3.1 Normal 3FA Authentication Flow

```
1. Room 1 (User) → AuthFlow.request_auth(user_id, email, location)
        │
        ▼
2. Room 3 (Email) → AuthFlow.email_checker() → UndisputedToken → Room 2
        │
        ▼
3. Room 4 (Location) → AuthFlow.location_checker() → FlexToken → Room 2
        │
        ▼
4. Room 2 (Judge) → JudgeBridge.request_ruling(undisputed, flex)
        │
        ▼
3. Python Judge → validates both → issues JudgeRuling (coin_verified, flex_verified)
        │
        ▼
4. JudgeBridge returns ruling → AuthFlow stores ruling
        │
        ▼
5. Room 2 → LawGic.validate_3fa() → issue_ruling() → GreenLightTrigger.issue_green_light()
        │
        ▼
6. GreenLightTrigger broadcasts GL → all rooms + Room 0 copy
        │
        ▼
7. Room 0 → FuelIssueCallback → TOTPPass → Room 1
        │
        ▼
8. Room 1 → ACCESS GRANTED
```

---

### 3.2 Evidence → Warrant → Green Light → Enforcement

```
1. Room 3 detects incident → ErmBridge.submit_evidence(items)
        │
        ▼
2. ErmBridge → Python ERM (Unix socket) → scores evidence (cumulative, threshold 0.75)
        │
        ▼
3. Score ≥ 0.75 → ErmBridge.process_scored_bundle() → gl_trigger.issue_warrant()
        │
        ▼
3. GreenLightTrigger → issue_warrant() → broadcasts WARRANT: to all rooms + Room 0
        │
        ▼
4. LawGic (or ErmBridge callback) → gl_trigger.issue_green_light()
        │
        ▼
5. GreenLightTrigger → broadcasts GREEN_LIGHT: to all rooms + Room 0
        │
        ▼
6. Buzzkill receives GL → on_buzzkill(GL, Warrant) → executes enforcement
        │
        ▼
7. Buzzkill → FuelFlow.throttle() + TokenEngine.invalidate() + wipe data
        │
        ▼
8. Buzzkill → RoomCore.lock_room() → TurfControl enforces FLEX-only
```

---

### 3.3 AV OUT Swarm → Federal Response → Recovery

```
1. CRITICAL threat detected (AV IN)
        │
        ▼
2. Room locks (lock_room()) → TURF requires FLEX
        │
        ▼
3. av_out_swarm() → soc_report() → Room 0 SOC
        │
        ▼
3. Room 0: federal_predator_sweep_all() + federal warrants to Room 4/5
        │
        ▼
4. AV OUT turf_stroll() → sector-by-sector check (rotated order)
        │
        ▼
5. If target external → av_out_self_destruct() → respawn
        │
        ▼
6. Respawn check:
   - Threat persists → standby + federal warrants to Room 4/5
   - Threat cleared → stand down
```

---

### 3.4 Monitus Proof → Order-Bound Execution (FIXED)

```
1. CAH → MonitusProofEngine.generate_vector_a(flow_cycle, sector, entropy)
        │
        ▼
2. MonitusProofEngine → HMAC-SHA256 6-component derivation → Vector A (undisputed_coin)
        │
        ▼
3. CAH → MonitusProofEngine.generate_proof_signature(VectorA, VectorB, flow_cycle)
        │
        ▼
3. MonitusProofEngine → HMAC-SHA256(master_secret, VectorA || VectorB || flow_cycle) → ProofSig
        │
        ▼
4. CAH → ExecutorNode.execute_order_bound(command, VectorA, VectorB)
        │
        ▼
5. ExecutorNode.verify_proof_signature() → HMAC-SHA256(master_secret, VectorA || VectorB || flow_cycle)
        │
        ▼
6. If HMAC matches → execute hardware callback → SUCCESS
   If HMAC fails → REJECTED_NO_PROOF → surgical halt
```

---

## 4. AUTHORITY BOUNDARIES — EXPLICIT

| Authority | Holder | Scope | Cannot Be Delegated |
|-----------|--------|-------|---------------------|
| **Green Light Issuance** | LawGic (Room 2) | All enforcement authorization | Never |
| **Warrant Issuance** | LawGic (Room 2) | All enforcement authorization | Never |
| **Green Light Broadcast** | GreenLightTrigger | Transport only | Never issues |
| **Federal Warrants** | Room 0 (Apex) | Cross-room, federal response | Never |
| **Key Issuance** | Room 0 (Apex) | All room keys, Flex tokens | Never |
| **War Mode** | Room 0 (Apex) | Mesh-wide emergency state | Never |
| **Federal Predator** | Room 0 (Apex) | Cross-room enforcement | Never |
| **Key Issuance** | Room 0 (Apex) | All room keys | Never |
| **Evidence Scoring** | Python ERM | Scoring only (threshold 0.75) | Never |
| **Proof Generation** | MonitusProofEngine | HMAC-SHA256 proofs | Never |
| **Proof Verification** | ExecutorNode (FIXED) | HMAC-SHA256 verification | Never |
| **Enforcement Execution** | Buzzkill | Warrant+GL required | Never without both |
| **Token Validation** | PredatorGate | Validation only (PASS/FAIL) | Never |
| **Operator Authority** | Operator (Rank 5) | Ultimate authority | Never |

---

## 4. INTERFACE CONTRACTS

### 4.1 LawGic → GreenLightTrigger

```cpp
// LawGic calls after ERM score ≥ 0.75
std::string warrant_id = gl_trigger.issue_warrant(
    session_id, target_id, target_room, crime, evidence_hash, judge_signature
);

// LawGic calls after warrant confirmed
bool gl_issued = gl_trigger.issue_green_light(
    warrant_id, action, now_ms
);
```

### 4.2 GreenLightTrigger → Buzzkill

```cpp
// Callback registered at init
BuzzkillCallback on_buzzkill = [](const GreenLight& gl, const Warrant& w) {
    buzzkill.execute(target_id, mode, reason, now_ms);
};
```

### 4.3 LawGic → JudgeBridge

```cpp
// LawGic validates 3FA via JudgeBridge
JudgeRuling ruling = judge_bridge.request_ruling(session_id, undisputed_token, flex_token);
if (ruling.coin_verified && ruling.flex_verified) {
    // 3FA complete
}
```

### 4.4 CAH → MonitusProofEngine → ExecutorNode (FIXED)

```cpp
// Proof generation
MSF_VectorA vec_a = monitus_proof_engine.generate_vector_a(flow_cycle, sector, entropy);
MSF_VectorB vec_b = monitus_proof_engine.generate_vector_b(flow_cycle, sector, challenge);
array<uint8_t, 32> proof_sig = monitus_proof_engine.generate_proof_signature(vec_a, vec_b, flow_cycle);

// Order-bound execution
ExecutorCommand cmd = {flow_cycle, type, proof_sig, issued_at_ms};
ExecutionStatus status = executor_node.execute_order_bound(cmd, vec_a, vec_b);
```

### 4.4 Buzzkill → RoomCore.lock_room()

```cpp
// Buzzkill executes enforcement
buzzkill.execute(target_id, mode, reason, now_ms);
// Internally calls:
room_core.lock_room();  // Sets room_locked_ = true → TURF requires FLEX
```

---

## 5. SECURITY BOUNDARIES

| Boundary | Enforcement |
|----------|-------------|
| **LawGic sole GL** | `GreenLightTrigger::issue_green_light()` only callable by LawGic (enforced by architecture) |
| **Room 0 ≠ Judge** | Room 0 has no `issue_green_light()` method |
| **UNDISPUTED + FLEX** | `FlexToken::is_valid()` requires BOTH `factor_one && factor_two` |
| **FLEX Internal** | `FlexToken` never exposed outside mesh (no public API) |
| **Monitus ≠ Enforcement** | Monitus has no `execute()` or `zap()` methods |
| **Alarm Relays ≠ Authorization** | UnixRelay/SOC have no `issue_green_light()` or `execute()` |
| **PredatorGate ≠ Authorization** | Returns `ValidationResult` only |
| **AV OUT ≠ Authorization** | `av_out_swarm()` only triggers after `lock_room()` (set by Buzzkill/Room 0) |
| **Operator Ultimate** | `Governance::check(ROLE_OPERATOR, action)` always returns `allowed=true` |
| **No Autonomous Industrial** | `Governance::autonomous_industrial_execution_allowed()` always returns `false` |

---

## 6. FAIL-SAFE BEHAVIORS

| Failure | Behavior | Component |
|---------|----------|-----------|
| **Judge Server down** | `JudgeBridge::judge_alive()` → `false` → AuthFlow denies | JudgeBridge |
| **TEST_MODE enabled** | **REMOVED** — no bypass | Judge Server |
| **Hardcoded key** | **REPLACED** — key rotation/HSM | Judge Server |
| **Socket chmod 0666** | **FIXED** → 0600 | Judge/ERM Server |
| **ExecutorNode XOR** | **FIXED** → HMAC-SHA256 | ExecutorNode |
| **ERM STUB** | **REPLACED** with real ERM | FC_FLOW- |
| **Mesh socket not in 8CV** | Integrated into tick pipeline | EightCV |
| **Room 0 ↔ LawGic IPC** | Implemented Unix socket | LawGic/Room 0 |
| **Justice Log HMAC** | HMAC-SHA256 implemented | LawGic/ERM |
| **C++ Judge** | Implemented (replaces Python) | LawGic/CAH |

---

## 5. DEPLOYMENT TOPOLOGY

```
┌─────────────────────────────────────────────────────────────────┐
│                      SOVEREIGN PEU MESH                          │
├─────────────────────────────────────────────────────────────────┤
│                                                                  │
│  ┌─────────┐  ┌─────────┐  ┌─────────┐  ┌─────────┐  ┌─────────┐│
│  │ Room 0  │  │ Room 1  │  │ Room 2  │  │ Room 3  │  │ Room 4  ││
│  │ APEX    │  │ GATE    │  │ JUDGE   │  │ EVIDENCE│  │ ZONE    ││
│  │         │  │         │  │         │  │         │  │         ││
│  │ FCFlow  │  │ FCFlow  │  │ FCFlow  │  │ FCFlow  │  │ FCFlow  ││
│  │ +LawGic │  │         │  │ +LawGic │  │         │  │         ││
│  │ +SOC    │  │         │  │         │  │         │  │         ││
│  └────┬────┘ └────┬────┘ └────┬────┘ └────┬────┘ └────┬────┘│
│       │           │           │           │           │      │
│       └───────────┴───────────┼───────────┴───────────┘      │
│                               │                                │
│        ┌──────────────────────┼────────────────────────────┐  │
│        │     UNIX RELAY LAYER │                              │  │
│        │  /var/run/sovereign/ │                              │  │
│        │   room_0.sock        │                              │  │
│        │   room_1.sock        │                              │  │
│        │   room_2.sock        │                              │  │
│        │   room_3.sock        │                              │  │
│        │   room_4.sock        │                              │  │
│        │   room_5.sock        │                              │  │
│        └──────────────────────┼────────────────────────────┘  │
│                               │                                │
│        ┌──────────────────────┼────────────────────────────┐  │
│        │   PYTHON SERVICES    │                              │  │
│        │  /tmp/sovereign/     │                              │  │
│        │   judge_python.sock  │                              │  │
│        │   erm_python.sock    │                              │  │
│        └──────────────────────┼────────────────────────────┘  │
│                               │                                │
│        ┌──────────────────────┼────────────────────────────┐  │
│        │   TRIAGE MONITUS     │                              │  │
│        │  (External Process)  │                              │  │
│        │  MonitusProofEngine  │                              │  │
│        │  ExecutorNode        │                              │  │
│        └──────────────────────┴────────────────────────────┘  │
│                                                                  │
└─────────────────────────────────────────────────────────────────┘
```

---

## 6. SOURCE EVIDENCE INDEX

| Component | Repository | Branch | File | Lines |
|-----------|------------|--------|------|-------|
| LawGic Judge | Sovereign_PEU | main | `rooms/room2_lawgic/room_core.h` | 129-164 |
| Room 0 Apex | Sovereign_PEU | main | `room0.cpp`/`room0.hpp` | Full |
| GreenLightTrigger | Sovereign_PEU | main | `integration/green_light_trigger.hpp` | 36-72 |
| ErmBridge | Sovereign_PEU | main | `integration/erm_bridge.hpp` | 55-80 |
| JudgeBridge | Sovereign_PEU | main | `auth/judge_bridge.hpp` | 23-46 |
| AuthFlow | Sovereign_PEU | main | `auth/auth_flow.hpp` | 116-161 |
| Governance | AI-FlowStation | main | `governance/authority.py` | 1-248 |
| UnixRelay | Sovereign_PEU | main | `relay/unix_relay.hpp` | (referenced) |
| MonitusProofEngine | Triage_Monitus- | main | `monitus_proof_engine.cpp` | 122-160 |
| ERM | Sovereign_PEU | main | `src/burners/erm.cpp` | 1-509 |
| Buzzkill | Sovereign_PEU | main | `src/burners/buzzkill.cpp` | 82-177 |
| PredatorGate | Sovereign_PEU | main | `src/burners/predator_gate.cpp` | 49-108 |
| EightCV | Sovereign_PEU | main | `src/core/eight_cv.cpp` | 1-200 |
| ScrambleBoot | Sovereign_PEU | main | `scramble_boot.cpp` | 64-283 |
| MonitusProofEngine | Triage_Monitus- | main | `monitus_proof_engine.cpp` | 122-160 |
| ExecutorNode (FIXED) | Triage_Monitus- | main | `executor_node.cpp` | 71-91 |
| Governance | AI-FlowStation | main | `governance/authority.py` | 1-248 |
| Mesh Socket | Sovereign_PEU | main | `include/mesh_socket.hpp` | (full) |
| HKDF/Transfer/Decoy | Sovereign_PEU | feature/rebrand | `f83c5e0` | (commit) |
| ScrambleBoot | Sovereign_PEU | main | `scramble_boot.cpp` | 64-283 |
| FCFlowCore AV IN/OUT | Sovereign_PEU | main | `fc_flow_core.cpp` | 82-348 |
| Room 0 Apex | Sovereign_PEU | main | `room0.cpp`/`room0.hpp` | Full |
| PredatorGate | Sovereign_PEU | main | `predator_gate.cpp` | 49-108 |
| Buzzkill | Sovereign_PEU | main | `buzzkill.cpp` | 82-177 |
| ErmBridge | Sovereign_PEU | main | `erm_bridge.hpp` | 55-80 |
| GreenLightTrigger | Sovereign_PEU | main | `green_light_trigger.hpp` | 36-72 |
| JudgeBridge | Sovereign_PEU | main | `judge_bridge.hpp` | 23-46 |
| AuthFlow | Sovereign_PEU | main | `auth_flow.hpp` | 116-161 |
| Governance | AI-FlowStation | main | `authority.py` | 1-248 |
| Mesh Socket | Sovereign_PEU | main | `mesh_socket.hpp` | (full) |
| HKDF/Transfer/Decoy | Sovereign_PEU | feature/rebrand | `f83c5e0` | (commit) |
| MonitusProofEngine | Triage_Monitus- | main | `monitus_proof_engine.cpp` | 122-160 |
| ExecutorNode (FIXED) | Triage_Monitus- | main | `executor_node.cpp` | 71-91 |
| Python Judge Server | Sovereign_PEU | main | `judge_server.py` | 1-182 |
| Python ERM Server | Sovereign_PEU | main | `erm_server.py` | 1-148 |
| ScrambleBoot | Sovereign_PEU | main | `scramble_boot.cpp` | 64-283 |

---

**Report Complete**: W2_CENTRAL_HUB_PROPOSED_ARCHITECTURE.md  
**Classification**: FOUNDER-LEVEL INTELLIGENCE  
**Status**: ✅ COMPLETE — Proposed Central Arbitrator Hub with explicit authority boundaries  
**Next**: W2_MISSING_WIRING_AND_REGRESSION_REGISTER.md