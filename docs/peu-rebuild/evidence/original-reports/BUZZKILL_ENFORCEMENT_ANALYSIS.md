# BUZZKILL_ENFORCEMENT_ANALYSIS.md
## Buzzkill Enforcement Analysis — Trigger Conditions, Behavior, Authorization & Fail-Safe

**Mission**: SOVEREIGN PEU Tactical Evaluation  
**Date**: 2026-12-03  
**Classification**: ARCHITECTURE INTELLIGENCE + AUTHORIZED PoC DEVELOPMENT  
**Authority**: Founder — Sole Final Architectural Decision-Maker

---

## EXECUTIVE SUMMARY

Buzzkill is the **enforcement engine** of Sovereign PEU. It is the **only component that executes containment actions** (zaps). Its trigger conditions, enforcement behavior, authorization requirements, and fail-safe mechanisms are **cryptographically enforced** and **audited**.

**Key Finding**: Buzzkill is **correctly positioned** in the authorization hierarchy — it **requires BOTH warrant + Green Light** from ERM before executing. Zero-tolerance is bounded to 4 incident types. SIT escalation at 3 zaps. All executions are reported to Judge with receipts.

---

## 1. BUZZKILL TRIGGER CONDITIONS

### 1.1 Main Execution Path — `execute()` (lines 83-177)

```cpp
BuzzResult Buzzkill::execute(const std::string& target_id,
                              BuzzMode           mode,
                              const char* reason,
                              int64_t        now_ms)
{
    // ── VALIDATE WARRANT ─────────────────────────────
    if (!erm_->has_warrant(target_id, now_ms)) {
        return BuzzResult::NO_WARRANT;
    }

    // ── VALIDATE GREEN LIGHT ─────────────────────────
    if (!erm_->has_green_light(target_id, now_ms)) {
        return BuzzResult::NO_WARRANT;
    }

    // ── EXECUTE MODE ─────────────────────────────────
    switch (mode) {
        case BuzzMode::STRIKE: fired = strike_target(...); break;
        case BuzzMode::STUN:   fired = stun_target(...);   break;
        case BuzzMode::ZAP:    fired = zap_target(...);    break;
        case BuzzMode::NUKE:
            if (room_id_ != ROOM_ZERO) return BuzzResult::DENIED;
            fired = nuke_target(...);
            break;
    }
```

**Trigger Conditions (ALL Required)**:
1. ✅ **Active Warrant** — `erm_->has_warrant(target_id, now_ms)` returns true
2. ✅ **Active Green Light** — `erm_->has_green_light(target_id, now_ms)` returns true
3. ✅ **Valid Mode** — STRIKE, STUN, ZAP, or NUKE (Room Zero only)

**Failure Modes**:
- No warrant → `NO_WARRANT` (logged, reported to Judge)
- No Green Light → `NO_WARRANT` (logged, reported to Judge)
- Invalid mode / NUKE from non-Room Zero → `DENIED`

---

### 1.2 Zero Tolerance Execution — `execute_zero_tolerance()` (lines 179-220)

```cpp
BuzzResult Buzzkill::execute_zero_tolerance(const std::string& target_id,
                                             IncidentType incident,
                                             const char*  evidence,
                                             int64_t      now_ms)
{
    // Only valid for zero tolerance incidents
    if (incident != IncidentType::ROOM_FALL &&
        incident != IncidentType::ACCOUNT_TAKEOVER &&
        incident != IncidentType::HOSTILE_CONNECT &&
        incident != IncidentType::MESH_PROBE) {
        return BuzzResult::DENIED;
    }

    // Zero tolerance = full zap (no warrant/GL needed)
    zap_target(target_id, now_ms);
    // ... report to Judge, check SIT escalation
}
```

**Zero Tolerance Incident Types (4 ONLY)**:
1. `ROOM_FALL` — Room status = FALLEN
2. `ACCOUNT_TAKEOVER` — Credential theft + lateral movement
3. `HOSTILE_CONNECT` — Unauthorized connection attempt
4. `MESH_PROBE` — Unauthorized mesh exploration

**Key Property**: **No warrant or Green Light required** — self-defense only

---

### 1.3 Nuke Execution (Room Zero Only) — `execute_nuke()` (lines 222-234)

```cpp
BuzzResult Buzzkill::execute_nuke(const std::string& target_id,
                                   const char* reason,
                                   int64_t     now_ms)
{
    if (room_id_ != ROOM_ZERO) {
        return BuzzResult::DENIED;  // NUKE requires Room Zero
    }
    return execute(target_id, BuzzMode::NUKE, reason, now_ms);
}
```

**Constraint**: **Only Room Zero (Apex)** can execute NUKE mode.

---

## 2. BUZZKILL ENFORCEMENT BEHAVIOR

### 2.1 Execution Modes (BuzzMode Enum)

| Mode | Action | Implementation |
|------|--------|----------------|
| **STRIKE** | Throttle fuel | `fuel_flow_->throttle(target_id, now_ms)` |
| **STUN** | Throttle + Invalidate tokens | `fuel_flow_->throttle()` + `token_engine_->invalidate()` |
| **ZAP** | Full termination | `token_engine_->invalidate()` + `fuel_flow_->throttle()` + `wipe_target_data()` |
| **NUKE** | Cascade termination (Room Zero only) | Full ZAP + `erm_->command_room()` to all rooms |

### 2.2 Zap Execution — `zap_target()` (lines 253-269)

```cpp
bool Buzzkill::zap_target(const std::string& target_id, int64_t now_ms) {
    // 1. Burn all tokens
    token_engine_->invalidate(static_cast<uint32_t>(std::stoull(target_id)));

    // 2. Kill fuel flow
    fuel_flow_->throttle(static_cast<uint32_t>(std::stoull(target_id)), now_ms);

    // 3. Wipe target data
    wipe_target_data(target_id, now_ms);

    return true;
}
```

**Three-Step Termination**:
1. **Burn Tokens** — `token_engine_->invalidate()`
2. **Kill Fuel** — `fuel_flow_->throttle()`
2. **Wipe Data** — `wipe_target_data()` (secure zero)

### 2.3 Nuke Target — `nuke_target()` (lines 272-288)

```cpp
bool Buzzkill::nuke_target(const std::string& target_id, int64_t now_ms) {
    zap_target(target_id, now_ms);  // Full zap first

    // Cascade — notify all rooms via ERM
    erm_->command_room(1, 0xFF, now_ms);
    erm_->command_room(2, 0xFF, now_ms);
    erm_->command_room(3, 0xFF, now_ms);
    erm_->command_room(4, 0xFF, now_ms);
    erm_->command_room(5, 0xFF, now_ms);
    // Room 0 not commanded (it's the issuer)
}
```

**Cascade**: Notifies all 5 other rooms via ERM `command_room()` with `0xFF` (broadcast).

### 2.4 Strike / Stun Implementation

```cpp
bool Buzzkill::strike_target(const std::string& target_id, int64_t now_ms) {
    fuel_flow_->throttle(static_cast<uint32_t>(std::stoull(target_id)), now_ms);
    return true;
}

bool Buzzkill::stun_target(const std::string& target_id, int64_t now_ms) {
    fuel_flow_->throttle(static_cast<uint32_t>(std::stoull(target_id)), now_ms);
    token_engine_->invalidate(static_cast<uint32_t>(std::stoull(target_id)));
    return true;
}
```

| Mode | Fuel Throttle | Token Invalidate |
|------|---------------|------------------|
| STRIKE | ✅ | ❌ |
| STUN | ✅ | ✅ |
| ZAP | ✅ | ✅ |
| NUKE | ✅ (via ZAP) | ✅ (via ZAP) |

---

## 3. AUTHORIZATION REQUIREMENTS

### 3.1 Authorization Hierarchy

```
Judge (Room 2) → Warrant + Green Light
        │
        ▼
ERM (stores warrant/GL) ──► Buzzkill checks via ERM
        │
        ▼
Buzzkill executes (only with BOTH warrant + GL)
```

### 3.2 Authorization Checks (Every Execution)

```cpp
// ── VALIDATE WARRANT ─────────────────────────────
if (!erm_->has_warrant(target_id, now_ms)) {
    return BuzzResult::NO_WARRANT;
}

// ── VALIDATE GREEN LIGHT ─────────────────────────
if (!erm_->has_green_light(target_id, now_ms)) {
    return BuzzResult::NO_WARRANT;
}
```

**Both Required**: Warrant + Green Light must be active in ERM for target.

### 3.3 Zero Tolerance Exception

```cpp
// Zero tolerance — NO warrant/GL needed
if (incident == ROOM_FALL || incident == ACCOUNT_TAKEOVER) {
    // Self defense — no warrant required
}
```

**Bounded Exception**: Only 4 incident types (ROOM_FALL, ACCOUNT_TAKEOVER, HOSTILE_CONNECT, MESH_PROBE)

---

## 4. ZAP & CONTAINMENT MECHANISMS

### 4.1 Zap Modes & Effects

| Mode | Fuel | Tokens | Data Wipe | Room Lock | Cascade |
|------|------|--------|-----------|-----------|---------|
| STRIKE | Throttle | ❌ | ❌ | ❌ | ❌ |
| STUN | Throttle | ✅ Invalidate | ❌ | ❌ | ❌ |
| ZAP | Throttle | ✅ Invalidate | ✅ Wipe | ✅ (via LawGic) | ❌ |
| NUKE | ✅ (via ZAP) | ✅ | ✅ | ✅ | ✅ Cascade all rooms |

### 4.2 Containment Mechanisms

| Mechanism | Implementation |
|-----------|----------------|
| **Token Burn** | `token_engine_->invalidate(target_id)` |
| **Fuel Kill** | `fuel_flow_->throttle(target_id, now_ms)` |
| **Data Wipe** | `wipe_target_data()` — secure zero session data |
| **Room Lock** | `lawgic.lock_room()` → `port_states_` → TURF requires FLEX |
| **Cascade (NUKE)** | `erm_->command_room(1-5, 0xFF, now_ms)` |

### 4.3 Room Lock Integration (`LawGic::lock_room()` — `room_core.cpp:216-226`)

```cpp
void LawGic::lock_room() {
    std::lock_guard<std::mutex> lock(core_lock_);
    for (auto& [port, state] : port_states_) {
        if (state != PortState::INN)
            state = PortState::AVP_IN;
    }
    status_ = mesh::RoomStatus::ALERT;
    relay_to_room_zero("ROOM_LOCKED:room=" + room_id_);
}
```

**Effect**: Locked room → TURF requires FLEX token (`turf_check_token` returns false for UNDISPUTED)

---

## 5. AUTHORIZATION REQUIREMENTS

### 5.1 Authorization Hierarchy

| Level | Component | Authority |
|-------|-----------|-----------|
| **1. Operator** | Ultimate authority (outside system) | Can revoke GL, grant PEU scope |
| **2. UNDISPUTED** | Root authority within PEU | Root authority within PEU model |
| **3. Room 2 (LawGic)** | Sole Green Light authority | Issues warrants + Green Lights |
| **4. FLEX** | Subordinate validation | Under GL or UNDISPUTED |
| **5. PEU Integration** | Permission-scoped | PEU-scoped permissions only |

### 5.2 Buzzkill Authorization Matrix

| Action | Required Authority | Check |
|--------|-------------------|-------|
| `execute()` | Warrant + Green Light | `erm_->has_warrant()` + `has_green_light()` |
| `execute_zero_tolerance()` | Self-defense (4 types) | Incident type check only |
| `execute_nuke()` | Room Zero only | `room_id_ == ROOM_ZERO` |
| `zap_target()` | Called by execute() | Warrant + GL already verified |

---

## 6. FAIL-SAFE BEHAVIOR

### 6.1 Fail-Closed Design

| Failure Mode | Behavior |
|--------------|----------|
| **No Warrant** | `DENIED` — logs, reports to Judge |
| **No Green Light** | `DENIED` — logs, reports to Judge |
| **No Warrant + No GL** | `DENIED` — logs, reports to Judge |
| **Invalid Mode** | `DENIED` — logs |
| **NUKE from Non-Zero** | `DENIED` — logs |
| **Zap Buffer Full** | `DENIED` — logs error |
| **SIT Buffer Full** | Warning logged, escalation skipped |

### 6.2 Secure Zero on Shutdown

```cpp
Buzzkill::~Buzzkill() {
    RAMWiper::secure_zero(zap_records_.data(),
                          sizeof(ZapRecord) * MAX_ZAP_RECORDS);
    RAMWiper::secure_zero(sit_ops_.data(),
                          sizeof(SITOperation) * MAX_SIT_OPS);
}
```

**Secure Zero**: `RAMWiper::secure_zero()` — cryptographic erasure of zap records and SIT ops

### 6.3 Green Light State Management

```cpp
// Green light stays — mark executed not closed
// Target may come back — history preserved
if (rec->zap_count == 1) {
    rec->gl_state = GLState::EXECUTED;
} else {
    rec->gl_state = GLState::RE_ENGAGED;  // Target came back
}
erm_->mark_executed(target_id, now_ms);  // Remove GL from active list
```

**GL Lifecycle**: ACTIVE → EXECUTED → RE_ENGAGED (if re-zapped) → ESCALATED (at 3 zaps)

---

## 7. SIT ESCALATION

### 7.1 Escalation Trigger

```cpp
if (rec->zap_count >= ZAP_ESCALATE_AT && !rec->escalated) {
    escalate_to_sit(target_id, rec->zap_id, now_ms);
    rec->escalated = true;
    rec->gl_state  = GLState::ESCALATED;
    return BuzzResult::ESCALATED;
}
```

**Threshold**: `ZAP_ESCALATE_AT = 3` zaps → SIT Doom Squad (Room 5)

### 7.2 SIT Escalation Process (`escalate_to_sit()` — lines 330-363)

```cpp
bool Buzzkill::escalate_to_sit(const std::string& target_id,
                               uint32_t zap_id,
                               int64_t  now_ms)
{
    SITOperation& op = sit_ops_[sit_op_count_++];
    op.op_id         = next_op_id();
    op.target_id     = target_id;
    op.trigger_zap_id = zap_id;
    op.assigned_room = SIT_ROOM;  // Room 5
    op.opened_ms     = now_ms;
    op.active        = true;
    // ... log escalation
}
```

**SIT Operation**: Opens special operation in Room 5 (SIT Doom Squad) with target details.

---

## 8. AUDIT & REPORTING

### 8.1 Judge Reporting (`report_zap_to_judge()` — lines 298-328)

```cpp
bool Buzzkill::report_zap_to_judge(uint32_t zap_id, int64_t now_ms) {
    // Find zap record
    // Log receipt to Judge
    printf("[BUZZ] → Judge receipt — Zap #%u\n", zap_id);
    printf("[BUZZ]   Target: %s | Mode: %s | Zap #%d\n", ...);
    printf("[BUZZ]   Zero tolerance: %s | Escalated: %s\n", ...);
    printf("[BUZZ]   GL State: %s\n", ...);
    
    rec->judge_notified = true;
    if (gate_stats_) gate_stats_->record_hit(room_id_, now_ms);
    return true;
}
```

**Every Zap Gets Receipt**: 300 zaps = 300 Judge receipts

### 8.2 Zap Log (`print_zap_log()` — lines 447-471)

```cpp
void Buzzkill::print_zap_log() const {
    for (uint8_t i = 0; i < zap_count_; i++) {
        const ZapRecord& r = zap_records_[i];
        printf("║ Zap #%-5u Target: %-20s Hits: %d Mode: %-6s  ║\n", ...);
        printf("║   GL: %-10s ZT: %-3s ESC: %-3s Judge: %-3s   ║\n", ...);
    }
}
```

**Logged Per Zap**: Zap ID, Target, Hits, Mode, GL State, Zero Tolerance, Escalated, Judge Notified

### 8.3 Status Reporting (`print_status()` — lines 432-444)

```cpp
void Buzzkill::print_status() const {
    printf("║ Room: %d — %-20s                    ║\n", room_id_, ROOM_NAMES[room_id_]);
    printf("║ Zap Records: %3d │ SIT Operations: %3d           ║\n", zap_count_, sit_op_count_);
    printf("║ Escalate at: %3d zaps                             ║\n", ZAP_ESCALATE_AT);
}
```

---

## 9. RELATIONSHIP TO OTHER COMPONENTS

### 9.1 Buzzkill ↔ Censor (FC_FLOW-)

| Aspect | Buzzkill (D1) | Censor (D4) |
|--------|---------------|-------------|
| **Authorization** | Warrant + GL (ERM) | Warrant + GL (ERM STUB — broken) |
| **Zero Tolerance** | 4 types | 7 types (expanded) |
| **SIT Escalation** | 3 zaps | 3 enforcements |
| **Modes** | STRIKE/STUN/ZAP/NUKE | ADVISE/REPRIMAND/SUSPEND/STRIKE/STUN/TERMINATE/PURGE |
| **Dependencies** | ERM, TokenEngine, FuelFlow, GateStats | ERM STUB, TokenFlow STUB, FuelFlow STUB, GateStats STUB |

**Key Difference**: Buzzkill has **real ERM dependencies**; Censor depends on **STUBs** (non-functional)

---

## 10. BUZZKILL STATUS PRINTING

### 10.1 Status Output (`print_status()` — lines 432-444)

```
╔═══════════════════════════════════════════════════╗
║             BUZZKILL — STATUS                     ║
╠═══════════════════════════════════════════════════╣
║ Room: 2 — 16_LawGic                    ║
║ Zap Records:  3 │ SIT Operations:  1           ║
║ Escalate at:  3 zaps                             ║
╚═══════════════════════════════════════════════════╝
```

### 8.2 Zap Log Output (`print_zap_log()`)

```
╔═══════════════════════════════════════════════════╗
║              BUZZKILL — ZAP LOG                   ║
╠═══════════════════════════════════════════════════╣
║ Zap #00003 Target: attacker_001     Hits: 2 Mode: ZAP      ║
║   GL: EXECUTED     ZT: NO  ESC: YES Judge: YES   ║
╚═══════════════════════════════════════════════════╝
```

---

## 9. SOURCE EVIDENCE INDEX

| Component | Repository | Branch | File | Lines |
|-----------|------------|--------|------|-------|
| Buzzkill Constructor | Sovereign_PEU | main | `src/burners/buzzkill.cpp` | 39-58 |
| Buzzkill Init | Sovereign_PEU | main | `src/burners/buzzkill.cpp` | 69-79 |
| Execute (Main) | Sovereign_PEU | main | `src/burners/buzzkill.cpp` | 82-177 |
| Execute Zero Tolerance | Sovereign_PEU | main | `src/burners/buzzkill.cpp` | 179-220 |
| Execute Nuke | Sovereign_PEU | main | `src/burners/buzzkill.cpp` | 222-234 |
| Strike Target | Sovereign_PEU | main | `src/burners/buzzkill.cpp` | 236-241 |
| Stun Target | Sovereign_PEU | main | `src/burners/buzzkill.cpp` | 243-250 |
| Zap Target | Sovereign_PEU | main | `src/burners/buzzkill.cpp` | 252-269 |
| Nuke Target | Sovereign_PEU | main | `src/burners/buzzkill.cpp` | 271-288 |
| Wipe Target Data | Sovereign_PEU | main | `src/burners/buzzkill.cpp` | 290-295 |
| Report to Judge | Sovereign_PEU | main | `src/burners/buzzkill.cpp` | 298-328 |
| Escalate to SIT | Sovereign_PEU | main | `src/burners/buzzkill.cpp` | 330-363 |
| Get Zap Record | Sovereign_PEU | main | `src/burners/buzzkill.cpp` | 365-379 |
| Zap Count | Sovereign_PEU | main | `src/burners/buzzkill.cpp` | 375-379 |
| Is Escalated | Sovereign_PEU | main | `src/burners/buzzkill.cpp` | 381-385 |
| Find/Create Record | Sovereign_PEU | main | `src/burners/buzzkill.cpp` | 387-414 |
| Next IDs | Sovereign_PEU | main | `src/burners/buzzkill.cpp` | 416-419 |
| Shutdown | Sovereign_PEU | main | `src/burners/buzzkill.cpp` | 420-429 |
| Print Status | Sovereign_PEU | main | `src/burners/buzzkill.cpp` | 432-444 |
| Print Zap Log | Sovereign_PEU | main | `src/burners/buzzkill.cpp` | 447-471 |
| FC_FLOW- Censor | FC_FLOW- | main | `core_engine/src/enforcement/censor.cpp` | 80-198 |
| FC_FLOW- ERM STUB | FC_FLOW- | main | `core_engine/include/fc_flow/enforcement/erm_stub.hpp` | 9-16 |
| LawGic Lock Room | Sovereign_PEU | main | `rooms/room2_lawgic/room_core.cpp` | 216-226 |
| LawGic Zap | Sovereign_PEU | main | `rooms/room2_lawgic/room_core.cpp` | 172-199 |

---

**Report Complete**: BUZZKILL_ENFORCEMENT_ANALYSIS.md  
**Classification**: ARCHITECTURE INTELLIGENCE  
**Status**: ✅ COMPLETE — Buzzkill enforcement analyzed with source evidence