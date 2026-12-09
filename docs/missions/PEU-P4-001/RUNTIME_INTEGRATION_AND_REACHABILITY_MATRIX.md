# RUNTIME_INTEGRATION_AND_REACHABILITY_MATRIX.md
## PEU-P4-001 Runtime Integration and Reachability Matrix
**Mission**: PEU-P4-001 — Sovereign PEU Architecture Identity & Functional Reconciliation  
**Date**: 2026-12-05  
**Authority**: Founder — Juan Jaime Rivera Zamorano  
**Classification**: FOUNDER-LEVEL ARCHITECTURE INTELLIGENCE  

---

## 1. DAEMON STARTUP SEQUENCE (Main Branch)

### 1.1 Startup Sequence (sovereign_daemon.cpp)

```
1. ScrambleBoot init (boot keys, socket dir, room boot order)
2. TokenEngine, FuelFlow, GateStats, PredatorGate construction
3. Room 2 LawGic construction
4. ScrambleBoot.init() → boot all rooms
5. LawGic.ignite() → ERM.init() + Buzzkill.init()
6. GreenLightTrigger construction (with UnixRelay, callbacks)
7. JudgeBridge construction (NOT CALLED)
8. ERMBridge construction (NOT CALLED)
9. UnixRelay construction + start
9. Main loop: relay.run() + LawGic heartbeat + ScrambleBoot rotation check
```

### 1.2 Component Initialization Order

| Order | Component | Init Function | Dependencies | Status |
|-------|-----------|---------------|--------------|--------|
| 1 | ScrambleBoot | `init()` | TokenEngine, FuelFlow, GateStats, PredatorGate | ✅ |
| 2 | TokenEngine | Constructor | Master secret | ✅ |
| 3 | FuelFlow | Constructor | — | ✅ |
| 4 | GateStats | Constructor | — | ✅ |
| 5 | PredatorGate | Constructor | TokenEngine, FuelFlow, GateStats | ✅ |
| 6 | UnixRelay | `start()` | Socket directory | ✅ |
| 7 | Room 2 LawGic | `ignite()` | ERM, Buzzkill, 8CV | ✅ |
| 8 | ERM | `init()` | TokenEngine, FuelFlow, GateStats | ✅ |
| 9 | Buzzkill | `init()` | ERM, TokenEngine, FuelFlow, GateStats | ✅ |
| 10 | 8CV Engine | Constructor | EnergyBank, Stabilizer, FCFlowCore | ✅ |
| 11 | FCFlowCore | Constructor | Flow, Stabilizer, EnergyBank | ✅ |
| 11 | GreenLightTrigger | Constructor | UnixRelay, callbacks | ✅ |
| 12 | ERMBridge | Constructor | UnixRelay, GreenLightTrigger, Python ERM | ❌ **NOT CALLED** |
| 12 | JudgeBridge | Constructor | UnixRelay, socket path | ❌ **NOT CALLED** |
| 13 | UnixRelay | `start()` | Socket directory | ✅ |
| 14 | Main Loop | `relay.run()` + LawGic heartbeat + ScrambleBoot rotation | All above | ✅ RUNNING |

---

## 2. COMPONENT REACHABILITY MATRIX

| Component | Compiles | Links | Reachable from Daemon | Called in Main Loop | Runtime Verified |
|-----------|----------|-------|----------------------|---------------------|------------------|
| **ScrambleBoot** | ✅ | ✅ | ✅ (daemon entry) | ✅ (rotation check) | ⚠️ Not tested |
| **TokenEngine** | ✅ | ✅ | ✅ (via LawGic) | ✅ (via LawGic) | ⚠️ Not tested |
| **ERM** | ✅ | ✅ | ✅ (via LawGic) | ✅ (via LawGic) | ⚠️ Not tested |
| **Buzzkill** | ✅ | ✅ | ✅ (via LawGic) | ✅ (via GL Trigger) | ⚠️ Not tested |
| **PredatorGate** | ✅ | ✅ | ✅ (via LawGic) | ❌ Not directly called | ⚠️ Not tested |
| **UnixRelay** | ✅ | ✅ | ✅ (daemon start) | ✅ (main loop) | ⚠️ Not tested |
| **LawGic (Room 2)** | ✅ | ✅ | ✅ **ONLY ROOM** | ✅ (main loop) | ⚠️ Not tested |
| **GreenLightTrigger** | ✅ | ✅ | ✅ (via LawGic) | ✅ (callbacks) | ⚠️ Not tested |
| **ERMBridge** | ✅ | ✅ | ✅ (constructed) | ❌ **NOT CALLED** | ❌ NOT REACHABLE |
| **JudgeBridge** | ✅ | ✅ | ✅ (constructed) | ❌ **NOT CALLED** | ❌ NOT REACHABLE |
| **JudgeBridge (Python)** | ✅ | ❌ (external) | ❌ **NOT REACHABLE** | ❌ **NOT REACHABLE** | ❌ NOT REACHABLE |
| **Python Judge** | ✅ | ✅ (external) | ✅ (standalone) | ❌ NOT REACHABLE | ❌ NOT REACHABLE |
| **Python ERM** | ✅ | ✅ (external) | ✅ (standalone) | ❌ NOT REACHABLE | ❌ NOT REACHABLE |
| **MeshSocket** | ✅ | ❌ (branch only) | ❌ NOT REACHABLE | ❌ NOT REACHABLE | ❌ NOT REACHABLE |
| **Room 0 (Apex)** | ❌ Not compiled | ❌ | ❌ NOT REACHABLE | ❌ NOT REACHABLE | ❌ NOT REACHABLE |
| **Room 1 (3FA)** | ✅ | ❌ | ❌ NOT REACHABLE | ❌ NOT REACHABLE | ❌ NOT REACHABLE |
| **Room 3 (Retribution)** | ✅ | ❌ | ❌ NOT REACHABLE | ❌ NOT REACHABLE | ❌ NOT REACHABLE |
| **Room 4 (AiZone)** | ✅ | ❌ | ❌ NOT REACHABLE | ❌ NOT REACHABLE | ❌ NOT REACHABLE |
| **Room 5 (SIT)** | ✅ | ❌ | ❌ NOT REACHABLE | ❌ NOT REACHABLE | ❌ NOT REACHABLE |
| **MeshSocket** | ✅ | ❌ (branch only) | ❌ NOT REACHABLE | ❌ NOT REACHABLE | ❌ NOT REACHABLE |
| **AV_IN / AV_OUT** | ❌ (0 bytes) | ❌ | ❌ NOT REACHABLE | ❌ NOT REACHABLE | ❌ NOT REACHABLE |
| **8CV Tick Scheduler** | ❌ (counter only) | ✅ | ❌ NOT REACHABLE | ❌ NOT REACHABLE | ❌ NOT REACHABLE |

---

## 2. REACHABILITY SUMMARY

| Status | Count | Components |
|--------|-------|------------|
| **Reachable & Operational** | 4 | ScrambleBoot, TokenEngine, ERM, Buzzkill, UnixRelay, LawGic (Room 2) |
| **Linked but Not Called** | 3 | ERMBridge, JudgeBridge, GreenLightTrigger (partially) |
| **Not Wired** | 2 | JudgeBridge, ERMBridge (constructed but not called) |
| **Compiled but Not Linked** | 5 | Room 0, Room 1, Room 3, Room 4, Room 5 |
| **External/Disconnected** | 3 | Python Judge, Python ERM, MeshSocket |
| **Missing/Empty** | 2 | AV_IN, AV_OUT (0 bytes) |

---

## 3. RUNTIME DISPATCH ANALYSIS

### 3.1 Main Loop (sovereign_daemon.cpp)

```cpp
// Main loop (simplified from sovereign_daemon.cpp:130-200)
while (g_running) {
    // ScrambleBoot rotation check
    if (scramble.detect_hostile_mdm()) {
        if (!scramble.rotate(ts)) break;
    }
    
    // Relay message processing
    relay.run();  // Handles UnixRelay message dispatch
    
    // LawGic heartbeat
    lawgic.heartbeat_check();
    
    // Sleep
    usleep(MAIN_LOOP_SLEEP_US);
}
```

### 3.2 Message Dispatch Flow

```
External Event / Internal Timer
         │
         ▼
    UnixRelay.run() ◄── AF_UNIX socket events
         │
         ├──► RelayMsgType::WARRANT ──► GreenLightTrigger::on_warrant()
         ├──► RelayMsgType::GREEN_LIGHT ──► GreenLightTrigger::on_green_light()
         ├──► RelayMsgType::ALARM ──► LawGic::on_room_failed() / other
         ├──► RelayMsgType::WAR_MODE ──► GreenLightTrigger.war_mode_ = true
         └──► RelayMsgType::WAR_STOP ──► GreenLightTrigger.war_mode_ = false
```

### 3.3 GreenLightTrigger Callback Flow

```
GreenLightTrigger::on_green_light(msg)
    │
    ├──► parse_gl(payload) → GreenLight struct
    │
    ├──► if (war_mode_) 
    │       └──► on_buzzkill_(gl, empty_warrant) → BYPASSES ALL VALIDATION
    │
    ├──► validate_green_light(gl) → structural only (NO SIGNATURE VERIFY)
    │
    ├──► get_warrant(gl.warrant_id) → map lookup
    │
    ├──► validate_warrant(w) → structural only (NO SIGNATURE VERIFY)
    │
    └──► on_buzzkill_(gl, warrant) → Buzzkill.execute()
```

---

## 4. INTER-SECTOR COMMUNICATION

### 4.1 Message Flow Map

| From | To | Transport | Message Types | Auth |
|------|----|-----------|---------------|------|
| Room 1 (3FA) | Room 2 (LawGic) | UnixRelay | TOTP, Undisputed, Flex | ❌ None |
| Room 2 (LawGic) | All Rooms | UnixRelay | WARRANT, GREEN_LIGHT, WAR_MODE | ❌ None |
| Room 2 (LawGic) | Room 0 (Apex) | UnixRelay | WARRANT, GL copies | ❌ None |
| Room 3 (Retribution) | Room 2 (LawGic) | UnixRelay | ESCALATE_R5, EVIDENCE_REQUEST | ❌ None |
| Room 3 (Retribution) | Room 0 (Apex) | UnixRelay | ROOM_FALL, SHARD_SENT | ❌ None |
| Room 4 (AiZone) | Room 5 (SIT) | UnixRelay | ESCALATION | ❌ None |
| Room 5 (SIT) | Room 2 (LawGic) | UnixRelay | LOG_RAT, FORGE_TARGET | ❌ None |
| Room 5 (SIT) | Room 3 (Retribution) | UnixRelay | FORCE_PURGE | ❌ None |
| Room 5 (SIT) | Room 0 (Apex) | TCP (port 5555) | FLEX_BEACON | ❌ None |
| Room 0 (Apex) | All Rooms | UnixRelay | WARRANT, GREEN_LIGHT, WAR_MODE, AV ALARM | ❌ None |
| Python Judge | Room 2 (LawGic) | AF_UNIX | RULING_REQUEST, RULING_RESPONSE | ❌ None |
| Python ERM | Room 3 (Retribution) | AF_UNIX | SCORE_EVIDENCE, SCORE_RESPONSE | ❌ None |

### 3.2 UnixRelay Message Types

```cpp
enum class RelayMsgType : uint8_t {
    WARRANT      = 0,
    GREEN_LIGHT  = 1,
    ALARM        = 2,
    WAR_MODE     = 3,
    WAR_STOP     = 4,
    // ... additional types
};
```

**Wire Format:**
```
[1 byte: from_room][1 byte: to_room][1 byte: msg_type][payload...]
```

---

## 4. REACHABILITY ANALYSIS

### 5.1 Component Reachability from Daemon Entry

```
sovereign_daemon.cpp (ENTRY)
    │
    ├──► ScrambleBoot.init() ✅ REACHABLE
    ├──► TokenEngine ✅ REACHABLE (via LawGic)
    ├──► FuelFlow ✅ REACHABLE (via LawGic)
    ├──► GateStats ✅ REACHABLE (via LawGic)
    ├──► PredatorGate ✅ REACHABLE (via LawGic)
    ├──► UnixRelay.start() ✅ REACHABLE
    ├──► Room 2 LawGic.ignite() ✅ REACHABLE
    │       ├──► ERM.init() ✅ REACHABLE
    │       ├──► Buzzkill.init() ✅ REACHABLE
    │       ├──► 8CV Engine ✅ REACHABLE
    │       ├──► FCFlowCore ✅ REACHABLE
    │       ├──► EnergyBank ✅ REACHABLE
    │       └──► Stabilizer ✅ REACHABLE
    ├──► GreenLightTrigger ✅ REACHABLE (callbacks only)
    ├──► ERMBridge ❌ NOT REACHABLE (constructed, not called)
    ├──► JudgeBridge ❌ NOT REACHABLE (constructed, never called)
    ├──► UnixRelay.run() ✅ REACHABLE (main loop)
    └──► Main loop ✅ RUNNING
```

### 5.2 Room Reachability

| Room | Compiled | Linked in Daemon | Reachable | Runtime Active |
|------|----------|------------------|-----------|----------------|
| Room 0 (Apex) | ✅ (implicit) | ❌ | ❌ | ❌ |
| Room 1 (3FA) | ✅ | ❌ | ❌ | ❌ |
| Room 2 (LawGic) | ✅ | ✅ | ✅ | ✅ |
| Room 3 (Retribution) | ✅ | ❌ | ❌ | ❌ |
| Room 4 (AiZone) | ✅ | ❌ | ❌ | ❌ |
| Room 5 (SIT) | ✅ | ❌ | ❌ | ❌ |

---

## 5. PYTHON SERVICES REACHABILITY

| Service | Transport | Socket | Daemon Wired | Reachable |
|---------|-----------|--------|--------------|-----------|
| **Python Judge** | AF_UNIX `/tmp/sovereign/judge_python.sock` | ❌ JudgeBridge not called | ❌ |
| **Python ERM** | AF_UNIX `/tmp/sovereign/erm_python.sock` | ❌ ERMBridge not called | ❌ |

**Socket Permissions**: Both 0666 (world-writable) — **CRITICAL VULNERABILITY**

---

## 6. MESH TRANSPORT REACHABILITY

| Transport | Branch | Integrated | Reachable |
|-----------|--------|------------|-----------|
| UnixRelay | main, rebrand | ✅ | ✅ |
| MeshSocket | mesh/socket-layer | ❌ | ❌ |
| Python Judge | main, rebrand | ❌ (Bridge not wired) | ❌ |
| Python ERM | main, rebrand | ❌ (Bridge not called) | ❌ |

---

## 6. REACHABILITY SUMMARY

| Status | Count | Components |
|--------|-------|------------|
| **Fully Reachable & Operational** | 6 | ScrambleBoot, TokenEngine, ERM, Buzzkill, UnixRelay, LawGic |
| **Linked but Not Called** | 3 | ERMBridge, JudgeBridge, GreenLightTrigger (partially) |
| **Compiled but Not Linked** | 5 | Room 0, Room 1, Room 3, Room 4, Room 5 |
| **External/Disconnected** | 3 | Python Judge, Python ERM, MeshSocket |
| **Missing/Empty** | 2 | AV_IN, AV_OUT |

---

## 7. RECOMMENDATIONS FOR REACHABILITY

| Priority | Action | Components Affected |
|----------|--------|---------------------|
| P0 | Link Rooms 0,1,3,4,5 in daemon CMakeLists.txt | Rooms 0-5 |
| P0 | Wire JudgeBridge in daemon main loop | JudgeBridge, Python Judge |
| P0 | Wire ERMBridge in daemon main loop | ERMBridge, Python ERM |
| P0 | Call GreenLightTrigger callbacks from relay | GreenLightTrigger |
| P1 | Integrate MeshSocket transport | UnixRelay, all mesh comms |
| P1 | Implement Room 0 (Apex) explicit sector | Room 0 |
| P1 | Implement AV_IN / AV_OUT | AV_IN, AV_OUT |
| P2 | Implement 8CV tick scheduler | 8CV Engine |
| P2 | Connect Python services (Judge, ERM) | Python Judge, Python ERM |

---

*Prepared by: PEU-P4-001 Runtime Integration Agent*  
*Date: 2026-12-05*  
*Authority: Founder — Juan Jaime Rivera Zamorano*  
*File: `/root/FlowStation-CommandCenter/repos/AI-FlowStation/docs/missions/PEU-P4-001/RUNTIME_INTEGRATION_AND_REACHABILITY_MATRIX.md`*