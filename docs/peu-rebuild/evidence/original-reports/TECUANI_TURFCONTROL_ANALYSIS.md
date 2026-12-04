# TECUANI_TURFCONTROL_ANALYSIS.md
## Tecuani / TurfControl Analysis — Implementation, History & Relationship with Sector Enforcement

**Mission**: SOVEREIGN PEU Tactical Evaluation  
**Date**: 2026-12-03  
**Classification**: ARCHITECTURE INTELLIGENCE + AUTHORIZED PoC DEVELOPMENT  
**Authority**: Founder — Sole Final Architectural Decision-Maker

---

## EXECUTIVE SUMMARY

**TurfControl is NOT a separate component** — it is **integrated INTO FCFlowCore** as the TURF layer (token check, evaluation, zap, predator monitor). There is no separate TurfControl class or module.

**Tecuani Imperial** is a **branding/identity layer only** — external presentation/narrative ("Proudly from Mexico to the world"). No operational enforcement authority.

**Key Finding**: The architecture has **no separate TurfControl component**. TurfControl responsibilities are distributed across FCFlowCore (TURF layer), Room 0 (federal override), LawGic (authorization), and Buzzkill (enforcement).

---

## 1. TURFCONTROL — ACTUAL IMPLEMENTATION

### 1.1 Where TurfControl Lives

**Finding**: **NO separate TurfControl class exists** in any repository. TurfControl functionality is **integrated INTO `FCFlowCore`** (`Sovereign_PEU/fc_flow_core.cpp/hpp`).

### 1.2 TurfControl Responsibilities (Distributed in FCFlowCore)

| TurfControl Function | FCFlowCore Implementation | Lines |
|---------------------|---------------------------|-------|
| **Token Validation** | `turf_check_token(TokenType)` | 139-159 |
| **Threat Evaluation** | `turf_evaluate(AVEvent)` → `WithholdAction` | 161-193 |
| **ZAP Execution** | `turf_zap(AVEvent)` | 195-212 |
| **Predator Monitor** | `turf_predator_monitor()` | 231-238 |
| **Withholding Evaluation** | `withholding_evaluate()` → `turf_evaluate()` | 355-358 |
| **Enforcement** | `withholding_enforce()` | 360-406 |
| **Room Lock/Unlock** | `lock_room()` / `unlock_room()` / `is_locked()` | 412-426 |

### 1.3 TURF Token Check (`fc_flow_core.cpp:139-159`)

```cpp
bool FCFlowCore::turf_check_token(TokenType token) {
    if (room_locked_) {
        // Locked rooms: ONLY Flex token allowed
        bool flex_present = (token == TokenType::FLEX);
        if (!flex_present) {
            return false;  // ACCESS DENIED
        }
        return flex_present;
    }
    // Normal: Undisputed OR Flex allowed
    return (token == TokenType::UNDISPUTED || token == TokenType::FLEX);
}
```

**Finding**: TURF token check is **binary** — locked rooms require FLEX; unlocked rooms accept UNDISPUTED or FLEX.

### 1.4 TURF Evaluation (`turf_evaluate` — lines 161-193)

```cpp
WithholdAction FCFlowCore::turf_evaluate(const AVEvent& event) {
    // War mode: trigger happy
    if (war_mode_) {
        if (!event.is_authenticated) return WithholdAction::DROP;
    }
    
    // Root attempt
    if (event.threat == ThreatLevel::CRITICAL && !event.is_authenticated)
        return WithholdAction::DROP;
    
    // Force entry attempt
    if (!turf_check_token(event.token) && event.threat >= ThreatLevel::HIGH)
        return WithholdAction::ZAP;
    
    // Pinch situation
    if (event.threat == ThreatLevel::LOW && !event.is_authenticated)
        return WithholdAction::IGNORE;
    
    // Threshold exceeded
    if (threat_counter_ >= EXECUTE_THRESHOLD)
        return WithholdAction::EXECUTE;
    
    return WithholdAction::ALLOW;
}
```

**WithholdAction Enum**: `ALLOW`, `IGNORE`, `ZAP`, `DROP`, `EXECUTE`

### 1.5 TURF ZAP (`turf_zap` — lines 195-212)

```cpp
void FCFlowCore::turf_zap(const AVEvent& event) {
    if (zap_energy_bank_ > 0) {
        zap_energy_bank_--;
        // ZAP fired — energy bank decremented
    } else {
        // Energy depleted → SOC report
        soc_report("ZAP energy depleted at " + room_name(room_id_), ThreatLevel::HIGH);
    }
}
```

**Energy Management**: `zap_energy_bank_` starts at `ZAP_ENERGY_MAX`; recharged by `turf_predator_monitor()`.

### 1.6 TURF Predator (`turf_predator_monitor` — lines 231-238)

```cpp
void FCFlowCore::turf_predator_monitor() {
    // Base: recharge zap energy bank
    if (zap_energy_bank_ < ZAP_ENERGY_MAX) {
        zap_energy_bank_++;
    }
}
```

**Room 0 Override** (`room0.cpp:483-499`):
```cpp
void Room0::turf_predator_monitor() {
    FCFlowCore::turf_predator_monitor();  // Base recharge
    
    // Room 0 predator also checks SOC for unacknowledged critical Intel
    if (soc_->critical_count() > 0) {
        // Escalate unacked critical intel
    }
}
```

---

## 2. AV IN / AV OUT — SEPARATE INTERFACES, SAME CLASS

### 2.1 AV IN — Internal Anti-Virus (`fc_flow_core.cpp:82-103`)

```cpp
void FCFlowCore::av_in_receive(const AVEvent& event) {
    withholding_enforce(event);  // Core decision logic
    
    if (event.target_room == room_id_) {
        av_in_local_threat(event);      // Local threat response
    } else {
        av_in_rush_secure_room0(event); // Rush to secure Room 0
    }
    if (alarm_cb_) alarm_cb_(event);  // Room-specific alarm callback
}
```

**AV IN Local Threat** (`lines 105-120`):
```cpp
void FCFlowCore::av_in_local_threat(const AVEvent& event) {
    threat_counter_++;
    if (event.threat == ThreatLevel::CRITICAL) {
        lock_room();                    // Room locked — FLEX required
        av_out_swarm(room_id_);         // Trigger AV OUT swarm
    }
}
```

### 2.2 AV OUT — Swarm, Turf Stroll, Self-Destruct, Respawn

| AV OUT Function | Implementation | Lines |
|----------------|----------------|-------|
| **Swarm** | `av_out_swarm()` → `soc_report()` + `av_out_turf_stroll()` | 244-257 |
| **Turf Stroll** | `get_stroll_order()` → rotated room order | 260-299 |
| **Territory Check** | `av_out_check_territory()` → `av_out_self_destruct()` if external | 301-307 |
| **Self-Destruct** | `av_out_self_destruct()` — cell drops itself | 309-314 |
| **Respawn Check** | `av_out_respawn_check()` — standby or stand down | 316-348 |

### 2.3 Turf Stroll (`av_out_turf_stroll` — lines 283-299)

```cpp
std::vector<RoomID> FCFlowCore::get_stroll_order(RoomID start) {
    std::vector<RoomID> base = {ROOM_0, ROOM_1, ROOM_2, ROOM_3, ROOM_4, ROOM_5};
    // Rotate so triggered room is first
    // Returns: [triggered, next, next, ..., last, first, ...]
}

void FCFlowCore::av_out_turf_stroll(RoomID start_room) {
    auto order = get_stroll_order(start_room);
    for (auto& room : order) {
        // Each room checked — hostile found = dropped
    }
}
```

**Stroll Order Example**:
| Triggered Room | Stroll Order |
|----------------|--------------|
| Room 2 | [2, 3, 4, 5, 0, 1] |
| Room 0 | [0, 1, 2, 3, 4, 5] |
| Room 5 | [5, 0, 1, 2, 3, 4] |

---

## 3. ROOM 0 — FEDERAL AV OUT OVERRIDE

### 3.1 Room 0 AV OUT Swarm Override (`room0.cpp:456-477`)

```cpp
void Room0::av_out_swarm(RoomID triggered_room) {
    FCFlowCore::av_out_swarm(triggered_room);  // Base swarm
    
    // Federal level — issue warrants automatically
    issue_federal_warrant(RoomID::ROOM_4,
        "Federal swarm triggered — AI Zone Control activate",
        ThreatLevel::CRITICAL, false);
    issue_federal_warrant(RoomID::ROOM_5,
        "Federal swarm triggered — Doom Squad on standby",
        ThreatLevel::CRITICAL, true);  // Doom Squad needs commander
}
```

### 3.2 Room 0 AV IN Override (`room0.cpp:420-450`)

```cpp
void Room0::av_in_local_threat(const AVEvent& event) override {
    lock_room();                           // Lock Room 0 immediately
    federal_predator_sweep_all();          // Federal predator sweeps all
    av_out_swarm(RoomID::ROOM_0);          // Federal swarm
    soc_report("THE NATION UNDER DIRECT THREAT...", ThreatLevel::CRITICAL);
}
```

### 3.3 Federal Warrants (`room0.cpp:376-414`)

```cpp
FederalWarrant Room0::issue_federal_warrant(
    RoomID target_room,
    const std::string& intel,
    ThreatLevel level,
    bool needs_commander)
{
    FederalWarrant warrant;
    warrant.warrant_id = ++warrant_counter_;
    warrant.issued_to = target_room;
    warrant.target_intel = intel;
    warrant.threat_level = level;
    warrant.requires_commander = needs_commander;
    warrant.timestamp = r0_now_ms();
    // ... registry and SOC report
    return warrant;
}
```

**Federal Warrants Issued on Swarm**:
- Room 4 (AI Zone Control): `needs_commander=false`
- Room 5 (Doom Squad): `needs_commander=true`

---

## 4. TECUANI IMPERIAL — BRANDING ONLY

### 4.1 Tecuani Imperial — Branding Layer Only

| Aspect | Reality |
|--------|---------|
| **Operational Authority** | **NONE** — No enforcement code references "Tecuani" |
| **Enforcement Code** | No `Tecuani` class, namespace, or function in any repository |
| **Authority** | Branding/narrative only ("Proudly from Mexico to the world") |
| **Operational Role** | **NONE** — External presentation/identity layer only |

### 4.2 Tecuani in Codebase

| Search | Result |
|--------|--------|
| `grep -r "Tecuani" .` | Only in comments, docs, dashboard UI strings |
| `grep -r "tecuani" .` | Only in dashboard demo strings, branding |
| `grep -r "Imperial" .` | Only in dashboard strings, branding |

**Finding**: **Tecuani Imperial is a branding/identity layer only** — "Proudly from Mexico to the world". No operational enforcement authority. No code references in enforcement paths.

---

## 4. TURFCONTROL RELATIONSHIP WITH SECTOR ENFORCEMENT

### 5.1 TurfControl ↔ Sector Enforcement Flow

```
1. Threat Detected (AV IN)
        │
        ▼
2. withholding_enforce() → turf_evaluate() → ALLOW/IGNORE/ZAP/DROP/EXECUTE
        │
        ├── If CRITICAL: lock_room() → av_out_swarm()
        │       │
        │       ▼
        │   SOC report → Room 0
        │       │
        │       ▼
        │   Room 0: federal_predator_sweep_all() + federal warrants to Room 4/5
        │
        ├── If EXECUTE: threat_counter reset → av_out_swarm()
        │
        ▼
3. AV OUT Swarm → turf_stroll() → sector-by-sector check
        │
        ▼
4. Territory Check → if external: self_destruct()
        │
        ▼
5. Respawn Check:
   - Threat persists → standby + federal warrants to Room 4/5
   - Threat cleared → stand down
```

### 5.2 TurfControl Authorization Flow

```
Authorization Source → TurfControl Enforcement
        │
        ▼
Judge (Room 2) → Warrant + Green Light → Buzzkill
        │
        ▼
Buzzkill executes → RoomCore.lock_room() → TurfControl.lock_room()
        │
        ▼
TurfControl.lock_room() → turf_check_token() requires FLEX
        │
        ▼
AV OUT swarm → turf_stroll() → sector-by-sector check
```

**Key Finding**: **TurfControl does NOT independently authorize**. It enforces based on:
1. Room lock state (set by Buzzkill/Room 0)
2. Token validation (FLEX required when locked)
3. Threat evaluation (based on AVEvent threat level)
4. Energy bank (zap energy budget)

---

## 6. TURFCONTROL HISTORICAL EVOLUTION

| Generation | TurfControl Implementation |
|------------|----------------------------|
| **Gen 1 (Original)** | Basic TURF token check in FCFlowCore |
| **Gen 2 (Sector-Duty)** | Room lock, AV OUT swarm, turf stroll, federal override |
| **Gen 3 (Enhanced)** | Energy bank, zap cost, predator monitor, Room 0 federal override, self-destruct/respawn |

**Division 4 (FC_FLOW-)**: **No TurfControl** — All sectors are STUBs; no FCFlowCore equivalent exists.

---

## 8. TECUANI IMPERIAL — BRAND ANALYSIS

| Aspect | Reality |
|--------|---------|
| **Name** | "Tecuani Imperial" |
| **Meaning** | "Tecuani" = "Wild Beast" (Nahuatl); "Imperial" = branding |
| **Tagline** | "Proudly from Mexico to the world" |
| **Operational Code** | **ZERO** — No enforcement logic references Tecuani |
| **Dashboard** | Dashboard UI shows "Tecuani Imperial" branding |
| **Narrative** | "Proudly from Mexico to the world. AI assists; operator commands." |
| **Operational Authority** | **NONE** — Pure branding/identity layer |

**Verdict**: **Tecuani Imperial is a branding/identity layer only** — External presentation/narrative. No operational enforcement authority. Keep separate from security architecture.

---

## 9. TURFCONTROL VS BUZZKILL VS PREDATORGATE

| Component | Role | Authorization |
|-----------|------|---------------|
| **PredatorGate** | Security Gate — validates tokens before entry | Validates (PASS/FAIL) — no auth |
| **LawGic (Judge)** | Sole Green Light Authority | Issues Warrants + Green Lights |
| **Buzzkill** | Enforcement Engine | Requires Warrant + GL from ERM |
| **TurfControl (FCFlowCore)** | TURF Layer — token check, eval, zap, predator | Enforces based on room lock state |
| **Room 0 (Apex)** | Federal Override | Federal warrants, federal swarm, war mode |

**Authorization Flow**:
```
Judge (Room 2) → Warrant + Green Light
        │
        ▼
Buzzkill (verifies via ERM) → executes
        │
        ▼
RoomCore.lock_room() → TurfControl.lock_room()
        │
        ▼
TurfControl enforces FLEX-only when locked
```

---

## 9. SOURCE EVIDENCE INDEX

| Component | Repository | Branch | File | Lines |
|-----------|------------|--------|------|-------|
| TURF Token Check | Sovereign_PEU | main | `fc_flow_core.cpp` | 139-159 |
| TURF Evaluation | Sovereign_PEU | main | `fc_flow_core.cpp` | 161-193 |
| TURF ZAP | Sovereign_PEU | main | `fc_flow_core.cpp` | 195-212 |
| TURF Predator | Sovereign_PEU | main | `fc_flow_core.cpp` | 231-238 |
| AV IN | Sovereign_PEU | main | `fc_flow_core.cpp` | 82-103 |
| AV OUT Swarm | Sovereign_PEU | main | `fc_flow_core.cpp` | 244-257 |
| Turf Stroll | Sovereign_PEU | main | `fc_flow_core.cpp` | 260-299 |
| Self-Destruct | Sovereign_PEU | main | `fc_flow_core.cpp` | 309-314 |
| Respawn Check | Sovereign_PEU | main | `fc_flow_core.cpp` | 316-348 |
| Room Lock/Unlock | Sovereign_PEU | main | `fc_flow_core.cpp` | 412-426 |
| Withholding | Sovereign_PEU | main | `fc_flow_core.cpp` | 355-406 |
| Room 0 AV OUT Override | Sovereign_PEU | main | `room0.cpp` | 456-477 |
| Room 0 Federal Warrants | Sovereign_PEU | main | `room0.cpp` | 376-414 |
| Room 0 Federal Swarm | Sovereign_PEU | main | `room0.cpp` | 456-477 |
| Room 0 AV IN Override | Sovereign_PEU | main | `room0.cpp` | 420-450 |
| Room 0 War Mode | Sovereign_PEU | main | `room0.cpp` | 306-366 |
| Tecuani Search | All | main | `grep -r "Tecuani"` | Only branding |
| Division 4 Sectors | FC_FLOW- | main | `core_engine/src/sectors/*.cpp` | All STUBs |
| FC_FLOW- Censor | FC_FLOW- | main | `censor.cpp` | 91-106 (ERM STUB) |

---

**Report Complete**: TECUANI_TURFCONTROL_ANALYSIS.md  
**Classification**: ARCHITECTURE INTELLIGENCE  
**Status**: ✅ COMPLETE — TurfControl implementation analyzed; Tecuani confirmed as branding only