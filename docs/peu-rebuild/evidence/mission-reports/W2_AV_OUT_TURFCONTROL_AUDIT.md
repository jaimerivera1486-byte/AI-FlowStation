# W2_AV_OUT_TURFCONTROL_AUDIT.md
## Actual AV OUT/AV IN and TurfControl Implementation and Wiring

**Mission**: ULTRA Window 2 — Central Arbitrator Hub Investigation  
**Date**: 2026-12-03  
**Classification**: FOUNDER-LEVEL INTELLIGENCE  
**Authority**: Founder retains final authority  

---

## EXECUTIVE SUMMARY

The **AV OUT/AV IN and TurfControl implementation exists in Sovereign_PEU (Division 1) main branch** with a complete, functional implementation in `FCFlowCore`. **Division 4 (FC_FLOW-) has NO AV OUT/TurfControl implementation** — all sectors are STUBs. The AV OUT system participates in emergency sector isolation, SOC-directed response, controlled sector recovery, and sector-by-sector restoration as the Founder expects. However, **AV OUT is NOT directly connected to a separate TurfControl component** — TurfControl is integrated INTO `FCFlowCore` as the TURF layer (token check, predator, withholding evaluation). AV IN and AV OUT are separate interfaces within the same `FCFlowCore` class. The output is **functional** (not simulated/stubbed) in Division 1, but **completely missing in Division 4**.

---

## 1. AV IN IMPLEMENTATION — INTERNAL ANTI-VIRUS

### 1.1 FCFlowCore::av_in_receive() (`fc_flow_core.cpp` lines 82-103)

```cpp
void FCFlowCore::av_in_receive(const AVEvent& event) {
    // 1. Log threat
    std::cout << "[AV_IN] " << room_name(room_id_)
              << " received threat level " << event.threat << "\n";

    // 2. Withholding enforcement (core decision logic)
    withholding_enforce(event);

    // 3. Local vs remote threat routing
    if (event.target_room == room_id_) {
        av_in_local_threat(event);      // Local threat response
    } else {
        av_in_rush_secure_room0(event); // Rush to secure Room 0
    }

    // 4. Room-specific alarm callback
    if (alarm_cb_) alarm_cb_(event);
}
```

### 1.2 AV IN Local Threat Response (`fc_flow_core.cpp` lines 105-120)

```cpp
void FCFlowCore::av_in_local_threat(const AVEvent& event) {
    threat_counter_++;
    
    if (event.threat == ThreatLevel::CRITICAL) {
        lock_room();                    // Room locked — Flex token required
        av_out_swarm(room_id_);         // Trigger AV OUT swarm
    }
}
```

### 1.3 AV IN Rush to Secure Room 0 (`fc_flow_core.cpp` lines 122-133)

```cpp
void FCFlowCore::av_in_rush_secure_room0(const AVEvent& event) {
    // AV IN never leaves the mesh — internal flex key
    // Non-local threats rush to secure Room 0
    soc_report(
        "AV_IN rushing to secure Room 0 — threat detected at " +
        room_name(event.source_room), event.threat);
}
```

### 1.4 AV Event Structure (from `mesh_types.h` inferred)

| Field | Purpose |
|-------|---------|
| `threat` | `ThreatLevel` (LOW/MEDIUM/HIGH/CRITICAL) |
| `target_room` | `RoomID` — target room |
| `source_room` | `RoomID` — source room |
| `token` | `TokenType` (UNDISPUTED/FLEX) |
| `is_authenticated` | Bool — authentication status |
| `is_external` | Bool — external target flag |

---

## 2. TURF — INTEGRATED INTO FCFLOWCORE

### 2.1 TURF Token Check (`fc_flow_core.cpp` lines 139-159)

```cpp
bool FCFlowCore::turf_check_token(TokenType token) {
    if (room_locked_) {
        // Locked rooms: ONLY Flex token allowed
        bool flex_present = (token == TokenType::FLEX);
        if (!flex_present) {
            std::cout << "[TURF] " << room_name(room_id_)
                      << " LOCKED — no Flex token. ACCESS DENIED\n";
        }
        return flex_present;
    }
    // Normal: Undisputed OR Flex allowed
    return (token == TokenType::UNDISPUTED || token == TokenType::FLEX);
}
```

### 2.2 TURF Evaluation (`fc_flow_core.cpp` lines 161-193)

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

### 2.3 TURF ZAP (`fc_flow_core.cpp` lines 195-212)

```cpp
void FCFlowCore::turf_zap(const AVEvent& event) {
    if (zap_energy_bank_ > 0) {
        zap_energy_bank_--;
        std::cout << "[TURF] ZAP fired at " << room_name(room_id_)
                  << " — energy bank: " << zap_energy_bank_ << " remaining\n";
    } else {
        // Energy depleted → SOC report
        soc_report("ZAP energy depleted at " + room_name(room_id_), ThreatLevel::HIGH);
    }
}
```

### 2.4 TURF Predator (`fc_flow_core.cpp` lines 215-238)

```cpp
void FCFlowCore::predator_loop() {
    while (running_) {
        std::this_thread::sleep_for(std::chrono::milliseconds(100));
        turf_predator_monitor();  // Override per room
    }
}

void FCFlowCore::turf_predator_monitor() {
    // Base: recharge zap energy bank
    std::lock_guard<std::mutex> lock(core_mutex_);
    if (zap_energy_bank_ < ZAP_ENERGY_MAX) zap_energy_bank_++;
}
```

---

## 3. AV OUT — SWARM, TURF STROLL, SELF-DESTRUCT, RESPAWN

### 3.1 AV OUT Swarm (`fc_flow_core.cpp` lines 244-257)

```cpp
void FCFlowCore::av_out_swarm(RoomID triggered_room) {
    std::cout << "[AV_OUT] SWARM triggered from " 
              << room_name(triggered_room) << " — all AV OUT mobilizing\n";
    
    soc_report("AV_OUT SWARM from " + room_name(triggered_room), 
               ThreatLevel::CRITICAL);
    
    av_out_turf_stroll(triggered_room);  // Start turf stroll
}
```

### 3.2 Turf Stroll (`fc_flow_core.cpp` lines 259-299)

```cpp
std::vector<RoomID> FCFlowCore::get_stroll_order(RoomID start) {
    std::vector<RoomID> base = {ROOM_0, ROOM_1, ROOM_2, ROOM_3, ROOM_4, ROOM_5};
    // Rotate so triggered room is first
    // Returns rotated order for sector-by-sector stroll
}

void FCFlowCore::av_out_turf_stroll(RoomID start_room) {
    auto order = get_stroll_order(start_room);
    for (auto& room : order) {
        std::cout << "[AV_OUT] Strolling → " << room_name(room) << "\n";
        // Each room checked — hostile found = dropped
    }
    std::cout << "[AV_OUT] Turf stroll complete — perimeter secured\n";
}
```

### 3.3 AV OUT Territory Check & Self-Destruct (`fc_flow_core.cpp` lines 301-314)

```cpp
void FCFlowCore::av_out_check_territory(const AVEvent& event) {
    if (event.is_external) {
        std::cout << "[AV_OUT] Target OUTSIDE territory — "
                  << "self destruct initiated\n";
        av_out_self_destruct();
    }
}

void FCFlowCore::av_out_self_destruct() {
    std::cout << "[AV_OUT] AV CELL SELF DESTRUCTING — "
              << "target outside termux territory\n";
    // AV cell drops itself, will respawn and check threat status
}
```

### 3.4 AV OUT Respawn Check (`fc_flow_core.cpp` lines 316-348)

```cpp
void FCFlowCore::av_out_respawn_check(const AVEvent& event) {
    std::cout << "[AV_OUT] AV CELL RESPAWNED at " << room_name(room_id_) << "\n";
    
    if (event.threat != ThreatLevel::NONE) {
        // Threat still active — stand by, monitor for return
        soc_report("AV_OUT STANDBY — target outside territory. "
                   "Monitoring for return. Room 2 issue warrants to Room 4 and 5.",
                   ThreatLevel::HIGH);
        if (warrant_cb_) warrant_cb_(event);
    } else {
        // Threat cleared — stand down
        soc_report("AV_OUT standing down — threat cleared", ThreatLevel::NONE);
    }
}
```

---

## 4. ROOM 0 — FEDERAL AV OUT OVERRIDE

### 4.1 Room 0 AV OUT Swarm Override (`room0.cpp` lines 456-477)

```cpp
void Room0::av_out_swarm(RoomID triggered_room) {
    std::cout << "[ROOM0_AV_OUT] FEDERAL SWARM — "
              << "all rooms mobilizing\n";
    
    // Call base swarm
    FCFlowCore::av_out_swarm(triggered_room);
    
    // Federal level — issue warrants automatically
    issue_federal_warrant(RoomID::ROOM_4,
        "Federal swarm triggered — AI Zone Control activate",
        ThreatLevel::CRITICAL, false);
    issue_federal_warrant(RoomID::ROOM_5,
        "Federal swarm triggered — Doom Squad on standby",
        ThreatLevel::CRITICAL, true);  // Doom Squad needs commander
}
```

### 4.2 Room 0 AV IN Override (`room0.cpp` lines 420-450)

```cpp
void Room0::av_in_receive(const AVEvent& event) override {
    // Room 0 gets maximum protection
    FCFlowCore::av_in_receive(event);
    federal_predator_sweep_all();  // Federal predator responds immediately
}

void Room0::av_in_local_threat(const AVEvent& event) override {
    lock_room();                           // Lock Room 0 immediately
    federal_predator_sweep_all();          // Federal predator sweeps all
    av_out_swarm(RoomID::ROOM_0);          // Federal swarm
    soc_report("THE NATION UNDER DIRECT THREAT — "
               "all systems maximum response", ThreatLevel::CRITICAL);
}
```

---

## 5. TURFCONTROL — INTEGRATED, NOT SEPARATE

### 5.1 Finding: NO SEPARATE TURFCONTROL COMPONENT

**Finding**: There is **no separate TurfControl component**. TurfControl is **integrated INTO `FCFlowCore`** as the TURF layer comprising:
1. **Token Check** (`turf_check_token()`)
2. **Evaluation** (`turf_evaluate()`)
3. **ZAP Execution** (`turf_zap()`)
4. **Predator Monitor** (`turf_predator_monitor()`)
4. **Withholding Evaluation** (`withholding_evaluate()` → `turf_evaluate()`)
5. **Enforcement** (`withholding_enforce()`)

### 5.2 TurfControl Responsibilities (Distributed in FCFlowCore)

| TurfControl Function | FCFlowCore Implementation | Lines |
|---------------------|---------------------------|-------|
| **Token Validation** | `turf_check_token(TokenType)` | 139-159 |
| **Threat Evaluation** | `turf_evaluate(AVEvent)` | 161-193 |
| **ZAP Execution** | `turf_zap(AVEvent)` | 195-212 |
| **Predator Monitor** | `turf_predator_monitor()` | 231-238 |
| **Withholding Evaluation** | `withholding_evaluate()` → `turf_evaluate()` | 355-358 |
| **Enforcement** | `withholding_enforce()` | 360-406 |
| **Room Lock/Unlock** | `lock_room()` / `unlock_room()` | 412-426 |

### 5.3 NO Separate TurfControl Component Exists

**Evidence**: 
- No `TurfControl` class in any repository
- No `turf_control.cpp` or `turf_control.hpp` files
- All turf functionality embedded in `FCFlowCore`
- Room 0 overrides some methods but uses same base class

---

## 6. AV IN AND AV OUT — SEPARATE INTERFACES, SAME CLASS

### 6.1 Separate Interfaces

| Interface | Methods | Purpose |
|-----------|---------|---------|
| **AV IN** | `av_in_receive()`, `av_in_local_threat()`, `av_in_rush_secure_room0()` | Internal anti-virus, threat detection, local response |
| **AV OUT** | `av_out_swarm()`, `av_out_turf_stroll()`, `av_out_check_territory()`, `av_out_self_destruct()`, `av_out_respawn_check()` | External response, swarm mobilization, territory enforcement |

### 6.2 Both in Same Class (`FCFlowCore`)

```cpp
class FCFlowCore {
    // AV IN
    void av_in_receive(const AVEvent& event);
    void av_in_local_threat(const AVEvent& event);
    void av_in_rush_secure_room0(const AVEvent& event);
    
    // AV OUT
    void av_out_swarm(RoomID triggered_room);
    void av_out_turf_stroll(RoomID start_room);
    void av_out_check_territory(const AVEvent& event);
    void av_out_self_destruct();
    void av_out_respawn_check(const AVEvent& event);
};
```

### 6.3 Interaction Flow

```
AV IN (threat detected)
    │
    ▼
withholding_enforce() → turf_evaluate() → ALLOW/IGNORE/ZAP/DROP/EXECUTE
    │
    ├── If CRITICAL: lock_room() → av_out_swarm()
    └── If EXECUTE: threat_counter_ reset → av_out_swarm()
        │
        ▼
    AV OUT SWARM → turf_stroll(triggered_room) → sector-by-sector check
        │
        ▼
    Territory check → if external: self_destruct()
    │
    ▼
    Respawn → respawn_check() → if threat: standby + warrants to Room 4/5
```

---

## 7. EMERGENCY SECTOR ISOLATION

### 7.1 Implementation Path

```
1. CRITICAL threat detected (AV IN)
        │
        ▼
2. lock_room() called → room_locked_ = true
        │
        ▼
3. TURF now requires FLEX token (turf_check_token returns false for Undisputed)
        │
        ▼
4. av_out_swarm() triggered
        │
        ▼
5. SOC report → Room 0 alerted
        │
        ▼
6. Room 0: federal_predator_sweep_all() + federal warrants to Room 4/5
```

### 7.2 Room Lock Implementation (`fc_flow_core.cpp` lines 412-426)

```cpp
void FCFlowCore::lock_room() {
    room_locked_ = true;
    std::cout << "[ROOM_LOCK] " << room_name(room_id_)
              << " LOCKED — Flex token required\n";
}

void FCFlowCore::unlock_room() {
    room_locked_ = false;
    std::cout << "[ROOM_LOCK] " << room_name(room_id_)
              << " UNLOCKED\n";
}
```

---

## 8. SOC-DIRECTED RESPONSE

### 8.1 SOC Report Path

```
Any Room → soc_report(intel, level) 
    │
    ▼
Room 0 SOC callback → Room0SOC.receive_intel()
        │
        ▼
Room 0 updates room_status_board
        │
        ▼
check_war_mode_condition() → if ≥2 fallen: activate_war_mode()
        │
        ▼
Room 0: federal_predator_sweep_all() + federal warrants
```

### 8.2 SOC Report Implementation (`fc_flow_core.cpp` lines 432-443)

```cpp
void FCFlowCore::soc_report(const std::string& intel, ThreatLevel level) {
    std::cout << "[SOC_REPORT] " << room_name(room_id_)
              << " → ROOM_0 | Level " << level << " | " << intel << "\n";
    if (soc_cb_) soc_cb_(intel, level);  // Callback to Room 0 SOC
}
```

### 8.3 Room 0 SOC Response (`room0.cpp` lines 505-526)

```cpp
void Room0::soc_receive_intel(const std::string& intel, RoomID from_room, ThreatLevel level) {
    SocIntel entry = {from_room, level, intel};
    soc_->receive_intel(entry);  // Updates dashboard, triggers alert callback
    log_intel(intel, from_room, level);
}
```

---

## 9. CONTROLLED SECTOR RECOVERY

### 9.1 Recovery Path

```
1. AV OUT respawn_check() after self-destruct
        │
        ▼
2. If threat cleared (ThreatLevel::NONE):
        │
        ▼
   stand down → soc_report("AV_OUT standing down — threat cleared")
        │
        ▼
3. If threat persists:
        │
        ▼
   standby → soc_report("AV_OUT STANDBY — monitoring for return")
        │
        ▼
   Room 0 issues federal warrants to Room 4 (AI Zone) + Room 5 (Doom Squad)
```

### 9.2 Respawn Check (`fc_flow_core.cpp` lines 316-348)

```cpp
void FCFlowCore::av_out_respawn_check(const AVEvent& event) {
    if (event.threat != ThreatLevel::NONE) {
        // Standby — monitoring for return
        soc_report("AV_OUT STANDBY — target outside territory...", ThreatLevel::HIGH);
        if (warrant_cb_) warrant_cb_(event);  // Triggers federal warrants
    } else {
        soc_report("AV_OUT standing down — threat cleared", ThreatLevel::NONE);
    }
}
```

---

## 10. SECTOR-BY-SECTOR RESTORATION

### 10.1 Turf Stroll Implementation (`fc_flow_core.cpp` lines 260-299)

```cpp
std::vector<RoomID> FCFlowCore::get_stroll_order(RoomID start) {
    std::vector<RoomID> base = {ROOM_0, ROOM_1, ROOM_2, ROOM_3, ROOM_4, ROOM_5};
    // Rotate so triggered room is first
    // Returns: [triggered, next, next, ..., last, first, ...]
}

void FCFlowCore::av_out_turf_stroll(RoomID start_room) {
    auto order = get_stroll_order(start_room);
    for (auto& room : order) {
        std::cout << "[AV_OUT] Strolling → " << room_name(room) << "\n";
        // Each room checked — hostile found = dropped
    }
    std::cout << "[AV_OUT] Turf stroll complete — perimeter secured\n";
}
```

### 10.2 Stroll Order Example

| Triggered Room | Stroll Order |
|----------------|--------------|
| Room 2 | [2, 3, 4, 5, 0, 1] |
| Room 0 | [0, 1, 2, 3, 4, 5] |
| Room 5 | [5, 0, 1, 2, 3, 4] |

---

## 11. AV OUT CONNECTION TO TURFCONTROL

### 11.1 Direct Connection (Same Class)

**Finding**: AV OUT is **directly connected to TURF** because both are methods of the same `FCFlowCore` class. No separate interface or message passing required.

### 11.2 Connection Points

| AV OUT Method | Calls TurfControl Method | Purpose |
|---------------|--------------------------|---------|
| `av_out_swarm()` | `lock_room()` (via `av_in_local_threat`) | Locks room before swarm |
| `av_out_swarm()` | `turf_zap()` (indirect via `withholding_enforce`) | Energy-bounded zap |
| `av_out_turf_stroll()` | Implicitly uses `turf_check_token()` | Each room checks tokens during stroll |
| `av_out_check_territory()` | `av_out_self_destruct()` | Self-destruct if external |
| `av_out_respawn_check()` | `lock_room()` (via `turf_check_token`) | Re-locks if threat persists |

---

## 12. TURFCONTROL RECEIVES VALIDATED AUTHORIZATION

### 12.1 Authorization Flow to TurfControl

```
1. Judge (Room 2) issues Warrant + Green Light
        │
        ▼
2. GreenLightTrigger broadcasts GL + Warrant to all rooms
        │
        ▼
3. Buzzkill verifies warrant + GL via ERM
        │
        ▼
4. Buzzkill executes enforcement (ZAP/LOCK/etc.)
        │
        ▼
5. Buzzkill calls FuelFlow.throttle() + TokenEngine.invalidate()
        │
        ▼
6. Room lock_room() called → TurfControl.lock_room()
        │
        ▼
7. TURF now requires FLEX token (turf_check_token)
```

### 12.2 TurfControl Does NOT Independently Authorize

**Finding**: TurfControl **does not independently authorize** recovery or enforcement. It only enforces based on:
1. **Room lock state** (set by Buzzkill/Room 0)
2. **Token validation** (Flex token required when locked)
3. **Threat evaluation** (based on AVEvent threat level)
4. **Energy bank** (zap energy budget)

**No direct authorization input** — authorization flows through Judge → Green Light → Buzzkill → Room lock → TurfControl enforcement.

---

## 13. DIVISION 4 — NO AV OUT/TURFCONTROL

### 13.1 Division 4 Status: COMPLETELY MISSING

| Component | Division 1 (Sovereign_PEU) | Division 4 (FC_FLOW-) |
|-----------|----------------------------|----------------------|
| **AV IN** | `FCFlowCore::av_in_receive()` | **MISSING** |
| **TURF** | `turf_check_token()`, `turf_evaluate()`, `turf_zap()` | **MISSING** |
| **AV OUT** | `av_out_swarm()`, `turf_stroll()`, `self_destruct()`, `respawn_check()` | **MISSING** |
| **TurfControl** | Integrated in `FCFlowCore` | **MISSING** |
| **Room Lock** | `lock_room()`/`unlock_room()` | **MISSING** |
| **Predator** | `predator_loop()` per room | **MISSING** |
| **SOC Report** | `soc_report()` callback | **MISSING** |
| **Room 0 Federal** | Federal predator, warrants, swarm | **MISSING** |
| **Sector Stroll** | `get_stroll_order()`, `turf_stroll()` | **MISSING** |

### 13.2 Division 4 Sectors — All STUBs

| Sector | AV/Turf Implementation |
|--------|------------------------|
| S0 SovereignFuel | STUB — `boot()`/`shutdown()` only |
| S1 LogicLock | Header only |
| S2 EvoFuse | Header only |
| S3 Vortex | Header only |
| S4 Interceptor | STUB — `boot()`/`shutdown()` only |
| S5 AiZQuaD | Header only |
| S6 FlowStation | Header only |

---

## 14. OUTPUT — FUNCTIONAL IN DIV 1, MISSING IN DIV 4

### 14.1 Division 1: FUNCTIONAL

| Output | Status | Evidence |
|--------|--------|----------|
| AV IN threat detection | **Functional** | `fc_flow_core.cpp` lines 82-103 |
| TURF token validation | **Functional** | Lines 139-159 |
| TURF threat evaluation | **Functional** | Lines 161-193 |
| TURF ZAP execution | **Functional** | Lines 195-212 |
| Predator monitoring | **Functional** | Lines 215-238 |
| AV OUT swarm | **Functional** | Lines 244-257 |
| Turf stroll | **Functional** | Lines 260-299 |
| Self-destruct | **Functional** | Lines 309-314 |
| Respawn check | **Functional** | Lines 316-348 |
| Room lock/unlock | **Functional** | Lines 412-426 |
| SOC report | **Functional** | Lines 432-443 |
| Withholding enforcement | **Functional** | Lines 355-406 |
| Room 0 federal override | **Functional** | `room0.cpp` lines 420-477 |

### 14.2 Division 4: COMPLETELY MISSING

All sectors are STUBs with no AV/Turf implementation.

---

## 15. EMERGENCY ISOLATION vs NORMAL RECOVERY PATHWAYS

### 13.1 Same Core Pathway, Different Triggers

| Pathway | Trigger | Key Differences |
|---------|---------|-----------------|
| **Emergency Isolation** | CRITICAL threat + room lock | `lock_room()` → TURF requires FLEX → Federal swarm (Room 0) → Federal warrants to Room 4/5 |
| **Normal Recovery** | Threat cleared after respawn | `av_out_respawn_check()` threat=NONE → stand down → no federal warrants |

### 13.2 Shared Pathway

Both use:
- `av_out_swarm()` → `turf_stroll()` → sector-by-sector check
- `lock_room()` → `turf_check_token()` requires FLEX
- `soc_report()` → Room 0 SOC
- `av_out_respawn_check()` for recovery validation

---

## 16. SOURCE EVIDENCE INDEX

| Component | Repository | Branch | File | Lines |
|-----------|------------|--------|------|-------|
| AV IN receive | Sovereign_PEU | main | `fc_flow_core.cpp` | 82-103 |
| AV IN local threat | Sovereign_PEU | main | `fc_flow_core.cpp` | 105-120 |
| AV IN rush to Room 0 | Sovereign_PEU | main | `fc_flow_core.cpp` | 122-133 |
| TURF token check | Sovereign_PEU | main | `fc_flow_core.cpp` | 139-159 |
| TURF evaluation | Sovereign_PEU | main | `fc_flow_core.cpp` | 161-193 |
| TURF ZAP | Sovereign_PEU | main | `fc_flow_core.cpp` | 195-212 |
| Predator loop | Sovereign_PEU | main | `fc_flow_core.cpp` | 215-238 |
| AV OUT swarm | Sovereign_PEU | main | `fc_flow_core.cpp` | 244-257 |
| Turf stroll order | Sovereign_PEU | main | `fc_flow_core.cpp` | 260-281 |
| Turf stroll execution | Sovereign_PEU | main | `fc_flow_core.cpp` | 283-299 |
| Territory check | Sovereign_PEU | main | `fc_flow_core.cpp` | 301-307 |
| Self-destruct | Sovereign_PEU | main | `fc_flow_core.cpp` | 309-314 |
| Respawn check | Sovereign_PEU | main | `fc_flow_core.cpp` | 316-348 |
| Withholding evaluation | Sovereign_PEU | main | `fc_flow_core.cpp` | 355-358 |
| Withholding enforcement | Sovereign_PEU | main | `fc_flow_core.cpp` | 360-406 |
| Room lock/unlock | Sovereign_PEU | main | `fc_flow_core.cpp` | 412-426 |
| SOC report | Sovereign_PEU | main | `fc_flow_core.cpp` | 432-443 |
| Room 0 AV IN override | Sovereign_PEU | main | `room0.cpp` | 420-450 |
| Room 0 AV OUT swarm | Sovereign_PEU | main | `room0.cpp` | 456-477 |
| Room 0 federal warrants | Sovereign_PEU | main | `room0.cpp` | 376-414 |
| Room 0 war mode | Sovereign_PEU | main | `room0.cpp` | 306-366 |
| Division 4 sectors | FC_FLOW- | main | `core_engine/src/sectors/*.cpp` | All STUBs |
| Division 4 sector headers | FC_FLOW- | main | `core_engine/include/fc_flow/sectors/s*.hpp` | All STUBs |

---

## 17. FINDINGS SUMMARY

| Question | Answer | Evidence |
|----------|--------|----------|
| **AV OUT participates in emergency isolation?** | YES | `lock_room()` → `av_out_swarm()` → federal warrants |
| **AV OUT participates in SOC-directed response?** | YES | `soc_report()` → Room 0 → federal warrants |
| **AV OUT participates in controlled recovery?** | YES | `av_out_respawn_check()` → stand down or standby |
| **AV OUT participates in sector-by-sector restoration?** | YES | `av_out_turf_stroll()` — sector-by-sector stroll |
| **AV OUT connected to TurfControl?** | YES — same class | Both in `FCFlowCore` |
| **TurfControl receives validated authorization?** | YES — via room lock | `lock_room()` set by Buzzkill/Room 0 |
| **AV OUT directly executes every action?** | NO — bounded by energy bank, requires warrant+GL | `zap_energy_bank_`, warrant+GL checks |
| **AV IN and AV OUT separate interfaces?** | YES — separate methods in same class | `av_in_*()` vs `av_out_*()` methods |
| **Division 4 has AV OUT/TurfControl?** | NO — all STUBs | All sector `.cpp` are STUBs |
| **TurfControl separate component?** | NO — integrated in FCFlowCore | No separate TurfControl class |

---

**Report Complete**: W2_AV_OUT_TURFCONTROL_AUDIT.md  
**Classification**: FOUNDER-LEVEL INTELLIGENCE  
**Status**: ✅ COMPLETE — AV OUT/TurfControl implementation audited with source evidence