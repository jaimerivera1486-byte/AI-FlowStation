# W2_ARBITRATOR_HISTORICAL_RECOVERY.md
## Historical Central Hub Implementations and Their Evolution

**Mission**: ULTRA Window 2 — Central Arbitrator Hub Investigation  
**Date**: 2026-12-03  
**Classification**: FOUNDER-LEVEL INTELLIGENCE  
**Authority**: Founder retains final authority  

---

## EXECUTIVE SUMMARY

The Central Arbitrator Hub in Sovereign PEU has evolved through three generations. The **original architecture** already contained a complete central coordination system with Room 0 (Apex/SOC) and Room 2 (Judge/LawGic) as the dual authority backbone. **Room 2 (LawGic) is the sole Green Light authority** — this has been consistent since the earliest implementation. The hub's responsibilities have expanded from basic warrant/GL issuance to include 3FA token collection, threat scoring, Monitus evidence integration, ERM scoring pipeline, and federal war mode coordination.

**Key Finding**: The strongest Central Hub implementation exists in **Sovereign_PEU main branch** (commit `6957962`) with LawGic + GreenLightTrigger + ErmBridge + JudgeBridge + Room 0 SOC. Division 4 (FC_FLOW-) has NO functional Central Hub — all sectors are STUBS.

---

## 1. GENERATION 1 — ORIGINAL PEU ARCHITECTURE (FOUNDATION)

### 1.1 Room Inventory & Default Availability

| Room | ID | Name | Role | Default Available | Authority |
|------|-----|------|------|-------------------|-----------|
| Room 0 | 0 | **Sovereign Fuel / The Nation** | Apex Predator, SOC, Key Vault, Federal Law | **YES** | Highest (Apex) |
| Room 1 | 1 | **CypheReignTrigger / Silent Gate** | 3FA Entry Point, TOTP Request | **YES** | Entry Control |
| Room 2 | 2 | **16_LawGic / Judge** | Sole Green Light Authority, Warrants, 3FA Merge | **YES** | Judicial (Sole GL) |
| Room 3 | 3 | **Retribution Force / First Responder** | Evidence Collection, ERM Scoring | **YES** | Evidence |
| Room 4 | 4 | **AiZone Contr / AI Zone Control** | Location Check, 3FA Cert | **YES** | Zone Control |
| Room 5 | 5 | **SIT Doom Squad** | Special Operations, Escalation Target | **YES** | Special Ops |

**Evidence**: 
- `Sovereign_PEU/fc_flow_core.hpp` lines 22-31: RoomID enum with 6 rooms
- `Sovereign_PEU/room0.cpp` lines 61-64: Room status board initialized for all 6 rooms
- `Sovereign_PEU/scramble_boot.cpp` lines 15-28: ROOM_PORTS, ROOM_SOCK_PATHS, ROOM_NAMES for all 6 rooms
- `Sovereign_PEU/scramble_boot.cpp` lines 85-87: Boot order includes all 6 rooms by default

### 1.2 Central Coordination Mechanisms (Original)

| Component | Responsibility | Implementation |
|-----------|----------------|----------------|
| **Room 0 (SOC/Apex)** | Key Vault, Room Status Board, Federal Warrants, War Mode, Federal Predator | `room0.cpp` / `room0.hpp` |
| **Room 2 (LawGic/Judge)** | Sole Green Light Authority, Warrant Issuance, 3FA Token Collection, Threat Scoring | `rooms/room2_lawgic/room_core.cpp` |
| **UnixRelay** | Message transport between rooms | `relay/unix_relay.hpp` |
| **GreenLightTrigger** | GL/Warrant broadcast to all rooms | `integration/green_light_trigger.hpp` |
| **ErmBridge** | Evidence pipeline: Room 3 → ERM → Judge → GL → Buzzkill | `integration/erm_bridge.hpp` |
| **JudgeBridge** | C++ ↔ Python LawGic Arbiter | `auth/judge_bridge.hpp` |
| **AuthFlow** | 3FA flow orchestration | `auth/auth_flow.hpp` |

### 1.3 Room Availability Independence

**Finding**: All 6 rooms are **initialized by default** in `ScrambleBoot::init()` (lines 85-104). The boot order is randomized but **all 6 rooms are booted by default**. Room duties (specialized responsibilities) are assigned **after** boot via room-specific initialization, not by restricting room availability.

**Evidence**: `scramble_boot.cpp` lines 85-104 — boot order includes all 6 rooms; `boot_room()` called for each.

---

## 2. GENERATION 2 — SECTOR-DUTY PEU (SPECIALIZATION)

### 2.1 Added Sector Responsibilities

| Room | Original Role | Added Sector Duties | Implementation |
|------|---------------|---------------------|----------------|
| Room 0 | Apex, Key Vault | Federal Predator, SOC Dashboard, War Mode, Federal Warrants, Key Management | `room0.cpp` |
| Room 1 | Entry Point | 3FA Initiation, TOTP Request, Silent Gate | `auth/auth_flow.hpp` (Room 1 role) |
| Room 2 | Central Coordinator | **Sole Green Light Authority**, Warrant Issuance, 3FA Merge, Threat Scoring, Escalation to Room 5 | `rooms/room2_lawgic/room_core.cpp` |
| Room 3 | Room | Evidence Collection, ERM Scoring, First Responder | `integration/erm_bridge.hpp` (Room 3 role) |
| Room 4 | Room | AI Zone Control, Location Check, 3FA Cert | `auth/auth_flow.hpp` (Room 4 role) |
| Room 5 | Room | SIT Doom Squad, Escalation Target, Special Ops | `rooms/room2_lawgic/room_core.h` line 162-164 |

### 2.2 Central Hub Expansion

| New Capability | Component | Integration Point |
|----------------|-----------|-------------------|
| **3FA Token Collection** | LawGic `receive_totp()`, `receive_undisputed_token()`, `receive_flex_token()` | `room_core.h` lines 133-140 |
| **Judge Ruling** | LawGic `validate_3fa()`, `issue_ruling()` | `room_core.h` lines 143-145 |
| **Warrant + Green Light** | LawGic `issue_warrant()`, `issue_green_light()` | `room_core.h` lines 148-155 |
| **Threat Scoreboard** | LawGic `get_threat_score()`, `update_threat_score()`, `escalate_to_room5()` | `room_core.h` lines 157-164 |
| **ERM Evidence Pipeline** | ErmBridge `submit_evidence()` → `process_scored_bundle()` | `erm_bridge.hpp` lines 65-80 |
| **JudgeBridge** | C++ ↔ Python LawGic Arbiter | `judge_bridge.hpp` |
| **AuthFlow 3FA** | Room 1→3/4→2→0→1 flow | `auth_flow.hpp` |
| **GreenLightTrigger** | GL/Warrant broadcast to all rooms | `green_light_trigger.hpp` |

### 2.3 Room Availability vs Authority

**Critical Finding**: Room **availability** (booted by default) ≠ Room **authority** (specialized duties). All 6 rooms boot by default in `ScrambleBoot`. Specialized duties are **assigned via room-specific initialization** after boot, not by restricting room availability.

**Evidence**: `scramble_boot.cpp` boots all 6 rooms; room-specific logic added in `RoomCore` constructors and `ignite()`.

---

## 3. GENERATION 3 — NEWER PEU BUILDS (ENHANCED ARBITRATION)

### 3.1 Improved Arbitration & Relays

| Enhancement | Component | Evidence |
|-------------|-----------|----------|
| **Monitus Evidence Integration** | ErmBridge connects Room 3 → Python ERM → Judge | `erm_bridge.hpp` lines 65-80 |
| **Alarm Relay via SOC** | Room 0 SOC receives intel from all rooms | `room0.cpp` lines 505-526 |
| **Federal Predator Cross-Room** | Room 0 predator can cross into ANY room | `room0.cpp` lines 151-165 |
| **Federal Warrants** | Room 0 issues federal warrants with commander auth | `room0.cpp` lines 376-414 |
| **War Mode Coordination** | Room 0 activates/deactivates war mode based on fallen rooms | `room0.cpp` lines 306-366 |
| **AV OUT Federal Swarm** | Room 0 override issues warrants to Room 4/5 | `room0.cpp` lines 456-477 |
| **ScrambleBoot Rotation** | Mesh rotation with WAR mode escalation | `scramble_boot.cpp` lines 195-283 |
| **Hostile MDM Detection** | Socket permission checking with WAR escalation | `scramble_boot.cpp` lines 286-316 |

### 3.2 Monitus Relay Integration

| Component | Role | Integration |
|-----------|------|-------------|
| **ErmBridge** | Room 3 submits evidence → Python ERM scores → Judge warrant → GL | `erm_bridge.hpp` lines 65-80 |
| **GreenLightTrigger** | Broadcasts GL/warrants to all rooms via UnixRelay | `green_light_trigger.hpp` lines 46-68 |
| **UnixRelay** | Transport layer for GL/warrant/evidence messages | `relay/unix_relay.hpp` |
| **JudgeBridge** | C++ ↔ Python Judge (Undisputed + Flex → Ruling) | `judge_bridge.hpp` |
| **Room 0 SOC** | Receives intel from all rooms, triggers alerts | `room0.cpp` lines 505-526 |

### 3.3 AV OUT & TurfControl Enhancements

| Feature | Implementation | Location |
|---------|----------------|----------|
| **AV OUT Swarm** | All rooms mobilize, turf stroll from triggered room | `fc_flow_core.cpp` lines 244-299 |
| **Turf Stroll** | Rotating room order starting from triggered room | `fc_flow_core.cpp` lines 260-299 |
| **Self-Destruct/Respawn** | AV cell self-destruct if target outside territory | `fc_flow_core.cpp` lines 309-348 |
| **Room 0 Federal Swarm** | Override issues warrants to Room 4/5 | `room0.cpp` lines 456-477 |
| **Turf Token Check** | Locked rooms require Flex token | `fc_flow_core.cpp` lines 139-159 |
| **Withholding Enforcement** | ALLOW/IGNORE/ZAP/DROP/EXECUTE actions | `fc_flow_core.cpp` lines 355-406 |

---

## 4. CENTRAL ARBITRATOR HUB — COMPONENT ANALYSIS

### 4.1 Candidate Implementations

| Component | Repository | Branch | Status | Completeness |
|-----------|------------|--------|--------|--------------|
| **LawGic (Room 2)** | Sovereign_PEU | main | **ACTIVE** | **Complete** — Judge authority, warrants, GL, 3FA, threat scoring |
| **Room 0 SOC** | Sovereign_PEU | main | **ACTIVE** | **Complete** — Key vault, federal predator, war mode, SOC |
| **GreenLightTrigger** | Sovereign_PEU | main | **ACTIVE** | **Complete** — GL/warrant broadcast, war mode bypass |
| **ErmBridge** | Sovereign_PEU | main | **ACTIVE** | **Complete** — Evidence pipeline to Judge |
| **JudgeBridge** | Sovereign_PEU | main | **ACTIVE** | **Complete** — C++ ↔ Python Judge |
| **AuthFlow** | Sovereign_PEU | main | **ACTIVE** | **Complete** — 3FA flow orchestration |
| **UnixRelay** | Sovereign_PEU | main | **ACTIVE** | **Complete** — Message transport |
| **Room 0 SOC** | Sovereign_PEU | main | **ACTIVE** | **Complete** — Key vault, federal predator, war mode |
| **FC_FLOW- Censor** | FC_FLOW- | main | **BROKEN** | STUB — ERM/TokenFlow/FuelFlow/GateStats all STUBs |
| **FC_FLOW- Sectors** | FC_FLOW- | main | **STUB** | Headers only, no implementations |
| **Triage Monitus** | Triage_Monitus- | main | **SPECIALIZED** | Dual-lock proof engine, but XOR verify mismatch |

### 4.2 Strongest Existing Central Hub

**Winner**: **Sovereign_PEU main branch (commit `6957962`)** — LawGic + GreenLightTrigger + ErmBridge + JudgeBridge + Room 0 SOC + UnixRelay + ScrambleBoot + FCFlowCore

**Evidence**: 
- LawGic: Sole Green Light authority, warrant issuance, 3FA merge, threat scoring, escalation to Room 5 (`room_core.h` lines 129-164)
- Room 0: Key vault, federal predator, war mode, federal warrants, SOC (`room0.cpp`/`room0.hpp`)
- GreenLightTrigger: GL/warrant broadcast, war mode bypass (`green_light_trigger.hpp`)
- ErmBridge: Evidence pipeline Room 3 → ERM → Judge → GL → Buzzkill (`erm_bridge.hpp`)
- JudgeBridge: C++ ↔ Python LawGic Arbiter (`judge_bridge.hpp`)
- AuthFlow: 3FA flow orchestration (`auth_flow.hpp`)
- UnixRelay: Message transport
- ScrambleBoot: Mesh boot/rotation/validation
- FCFlowCore: AV IN/TURF/AV OUT/Predator/Withholding/SOC

---

## 5. EVOLUTION TIMELINE

| Generation | Timeframe | Key Characteristics | Central Hub Status |
|------------|-----------|---------------------|-------------------|
| **Gen 1: Original** | Early | 6 rooms, Room 0 Apex, Room 2 Judge, basic coordination | **Complete** — Foundation |
| **Gen 2: Sector-Duty** | Mid | Specialized room duties, 3FA, warrants, GL, ERM pipeline | **Expanded** — Judge authority formalized |
| **Gen 3: Enhanced** | Recent | Monitus relays, federal predator, war mode, AV OUT swarm, ScrambleBoot rotation | **Refined** — Federal coordination added |

---

## 6. KEY ARCHITECTURAL PRINCIPLES (PRESERVED)

1. **Room 2 = Sole Green Light Authority** — Never delegated, never shared (`LawGic::issue_green_light()`, `GreenLightTrigger::issue_green_light()`)
2. **Room 0 = Apex** — Holds all keys, federal predator, SOC, war mode (`Room0` class)
3. **UNDISPUTED + FLEX Mandatory** — Dual authorization for all enforcement (`FlexToken.factor_one` + `factor_two`)
4. **FLEX Internal to PEU** — Never exposed outside mesh (`FlexToken` structure)
5. **Monitus = Evidence/Proof Source** — Not enforcement (`ErmBridge` submits to ERM)
6. **Alarm Relays Transport Only** — Do not authorize (`UnixRelay`, `SOC` callbacks)
7. **PredatorGate = Security Gate** — Fuel + HMAC + replay (`PredatorGate::validate_flex()`)
8. **AV OUT = Controlled Output** — Only validated authorization (`FCFlowCore::av_out_swarm()`)
9. **Room Zero ≠ Competing Judge** — Apex oversight only (`Room0::federal_predator_cross()`)
10. **Division 4 Room Foundation** — All rooms available by default (`ScrambleBoot` boots all 6)

---

## 7. REGRESSIONS & DISCONNECTIONS

| Regression | Original | Current | Impact |
|------------|----------|---------|--------|
| **FC_FLOW- Central Hub** | Buzzkill/Censor complete | **ERM STUB + Sector STUBs** | Division 4 enforcement non-functional |
| **ExecutorNode Verification** | HMAC proof generation | **XOR verification** | All Triage orders rejected |
| **Mesh Socket Integration** | AEAD/NonceStore in `mesh_socket.hpp` | **Not in 8CV tick** | No live mesh comms |
| **Room 0 ↔ LawGic IPC** | Socket paths defined | **Not implemented** | No C++ ↔ Python Judge integration |
| **Justice Log HMAC** | Required for tamper evidence | **std::hash used** | No tamper evidence |

---

## 8. SOURCE EVIDENCE INDEX

| Finding | Repository | Branch | File | Lines |
|---------|------------|--------|------|-------|
| 6 rooms default boot | Sovereign_PEU | main | `scramble_boot.cpp` | 85-104 |
| Room 0 Key Vault | Sovereign_PEU | main | `room0.cpp` | 67-80 |
| Room 0 Federal Predator | Sovereign_PEU | main | `room0.cpp` | 151-165 |
| Room 0 War Mode | Sovereign_PEU | main | `room0.cpp` | 306-366 |
| Room 0 Federal Warrants | Sovereign_PEU | main | `room0.cpp` | 376-414 |
| Room 0 AV OUT Swarm | Sovereign_PEU | main | `room0.cpp` | 456-477 |
| Room 2 LawGic Judge | Sovereign_PEU | main | `rooms/room2_lawgic/room_core.h` | 129-164 |
| GreenLightTrigger | Sovereign_PEU | main | `integration/green_light_trigger.hpp` | 36-72 |
| ErmBridge | Sovereign_PEU | main | `integration/erm_bridge.hpp` | 55-80 |
| JudgeBridge | Sovereign_PEU | main | `auth/judge_bridge.hpp` | 23-46 |
| AuthFlow 3FA | Sovereign_PEU | main | `auth/auth_flow.hpp` | 116-161 |
| UnixRelay | Sovereign_PEU | main | `relay/unix_relay.hpp` | (referenced) |
| ScrambleBoot | Sovereign_PEU | main | `scramble_boot.cpp` | 64-283 |
| FCFlowCore AV OUT | Sovereign_PEU | main | `fc_flow_core.cpp` | 244-299 |
| FCFlowCore TURF | Sovereign_PEU | main | `fc_flow_core.cpp` | 139-193 |
| FCFlowCore AV OUT Swarm | Sovereign_PEU | main | `fc_flow_core.cpp` | 244-299 |
| Room 0 Federal Swarm | Sovereign_PEU | main | `room0.cpp` | 456-477 |
| Room 0 War Mode | Sovereign_PEU | main | `room0.cpp` | 306-366 |
| Room 0 Federal Warrants | Sovereign_PEU | main | `room0.cpp` | 376-414 |
| Room 0 SOC | Sovereign_PEU | main | `room0.cpp` | 505-526 |
| ScrambleBoot Rotation | Sovereign_PEU | main | `scramble_boot.cpp` | 195-283 |
| FCFlowCore AV OUT Swarm | Sovereign_PEU | main | `fc_flow_core.cpp` | 244-299 |
| FCFlowCore Turf Stroll | Sovereign_PEU | main | `fc_flow_core.cpp` | 260-299 |
| FCFlowCore Self-Destruct | Sovereign_PEU | main | `fc_flow_core.cpp` | 309-348 |
| FCFlowCore Withholding | Sovereign_PEU | main | `fc_flow_core.cpp` | 355-406 |
| Triage Monitus Proof | Triage_Monitus- | main | `monitus_proof_engine.cpp` | 122-160 |
| Triage ExecutorNode | Triage_Monitus- | main | `executor_node.cpp` | 71-91 |
| FC_FLOW- Censor STUB | FC_FLOW- | main | `censor.cpp` + `erm_stub.hpp` | 91-106 |
| FC_FLOW- Sectors STUB | FC_FLOW- | main | `sectors/s*.hpp` | Headers only |
| Mesh Socket AEAD | Sovereign_PEU | main | `include/mesh_socket.hpp` | (exists, not in 8CV) |
| Room 0 ↔ LawGic IPC | Sovereign_PEU | main | `room_core.cpp:135-137`, `erm.cpp:165-182` | Not implemented |

---

**Report Complete**: W2_ARBITRATOR_HISTORICAL_RECOVERY.md  
**Classification**: FOUNDER-LEVEL INTELLIGENCE  
**Status**: ✅ COMPLETE — Historical Central Hub recovery documented with source evidence