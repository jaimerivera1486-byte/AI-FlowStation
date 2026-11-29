# Unified Room Authority and Mesh Map
## Mission 019 Scout — Cross-Division Room Architecture Reconstruction

**Date**: 2026-11-24  
**Source**: Cross-division source analysis (Div 1-5)  
**Status**: 🔍 **RECONSTRUCTED FROM SOURCE EVIDENCE**

---

## Executive Summary

This report reconstructs the **authoritative room architecture** from source code evidence across all five divisions. The room model has evolved through four divisions, with the latest authoritative definition in Division 1 (Sovereign_PEU) and Division 2 (Sovereign_FC_FLOWStation) Lab Notes.

### Key Principle
> **Room 2 is the Judge and sole Green Light issuer. Room 0 is authentication/SOC/APEX Predator — NOT the Judge.**

---

## Unified Room Model (Authoritative)

### Division 1 (Sovereign_PEU) — 6-Room Zero-Trust Mesh

| Room | ID | Name | Role | Authority | Source |
|------|----|------|------|-----------|--------|
| **Room 0** | 0 | **Sovereign** | Zero Authority. Sole token issuer. Detects hijack, escalates to Room 2. Manages fuel line. | Authentication, SOC, APEX Predator | `src/room0/room0.cpp`, README.md |
| **Room 1** | 1 | **LogicLock / CypheReign** | 3FA Cert Gate. Auth & access control. Top loop giver. | Auth & Access Control | `src/rooms/room1_3fa_cert/` |
| **Room 2** | 2 | **LawGic / EvoFuse** | **THE JUDGE**. Central arbitration. Scores threats. Issues warrants to Room 4. Receives reports from Room 3. **SOLE GREEN LIGHT ISSUER**. | Central Arbitration, Green Light | `src/rooms/room2_lawgic/`, README.md |
| **Room 3** | 3 | **PassPatrol / Retribution** | Shared node, crossover. First responder. Emergency protocol. Credential monitoring. | First Responder, Crossover | `src/rooms/room3_retribution/` |
| **Room 4** | 4 | **FlowControl / Sniper** | Threat Locator. Target acquisition. Receives warrants from Room 2. Paints targets for Room 5. | Threat Location, Bottom Loop Giver | `src/rooms/room4_aizone/` |
| **Room 5** | 5 | **AiZquad / The Forge** | Special Intel & Tactics (SIT). Doom Squad. Honeypot deployment. Active drop ops. | Special Intel, Bottom Loop Giver | `src/rooms/room5_sit/` |

### Division 2 (Sovereign_FC_FLOWStation) — 4-Room Browser UI

| Room | ID | Name | Purpose | Source |
|------|----|------|---------|--------|
| **Room 1** | 1 | **Command Post** | Pipeline control, engine status, room selection, FORGE/LOCK/SPLIT/SORT/INTEGRATE buttons | `srcroomsRoom1Panel.ts`, Lab Notes |
| **Room 2** | 2 | **File Center** | Dual-mode: MiXplorer grid + Code View. Current file, pipeline position, AI pending actions, approve/reject | `srcroomsRoom2Panel.ts`, Lab Notes |
| **Room 3** | 3 | **Execution Terminal** | Direct command execution, real-time output streaming, Lock/Verify/Status controls | **MISSING** (Lab Notes only) |
| **Room 4** | 4 | **AI Chat** | AI Partner (K9 Soldier). Copilot chat, suggestions, code review, [Apply]/[Explain]/[Reject] | **MISSING** (Lab Notes only) |

**Critical Difference**: Division 2 has **4 rooms** (UI), Division 1 has **6 rooms** (mesh). The mapping:
- Div 2 Room 1 → Div 1 Room 2 (Command)
- Div 2 Room 2 → Div 1 Room 1 (Files/Status)  
- Div 2 Room 3 → Div 1 Room 3 (Terminal)
- Div 2 Room 4 → Div 1 Room 4 (AI/Intel)
- **Div 1 Room 0 (Sovereign) and Room 5 (AiZquad) have no Div 2 UI equivalent**

---

## Unified Room Authority Map

| Authority Level | Room | Role | Key Powers |
|----------------|------|------|------------|
| **ULTIMATE** | **OPERATOR** | Human commander | Direct Shell access, Green Light grant/revoke, Session control |
| **ROOT** | **UNDISPUTED** (Room 0) | Root authority within PEU | Token issuance, Fuel line, Master key |
| **JUDGE** | **ROOM 2** | Sole Green Light issuer | Green Light grant/revoke, Warrant issuance, Threat scoring |
| **POLICE** | **ROOM 3** | First responder / Police | Emergency protocol, Surgical halt trigger, Crossover validation |
| **SNIPER** | **ROOM 4** | Threat locator / Intelligence | Target acquisition, Warrant execution, Intel delivery |
| **SPECIAL FORCES** | **ROOM 5** | Special Intel / SIT | Honeypot deployment, Active drop ops, Doom Squad |
| **SUBORDINATE** | **FLEX** | Subordinate validator | Room-to-room tokens, Cross-validation |
| **INTEGRATION** | **PEU INTEGRATION** | Permission-scoped | Scoped access, No autonomous execution |

---

## Authority Hierarchy (Enforced)

```
OPERATOR (Ultimate)
    ↓
UNDISPUTED (Root Authority within PEU)
    ↓
ROOM 2 — JUDGE (Sole Green Light Authority)
    ↓
FLEX (Subordinate Validator)
    ↓
PEU INTEGRATION (Permission-Scoped)
```

### Enforcement Rules (Code-Enforced)

| Rule | Enforcement Point | Source |
|------|-------------------|--------|
| Room 2 sole Green Light issuer | `ExecutionConsole::approve_step()` checks role == "room2_judge" | `execution/console.cpp:127` |
| Operator can revoke Green Light | `ExecutionConsole::deny_step()` checks role in ["room2", "operator"] | `execution/console.cpp:137` |
| FLEX cannot execute without Green Light | `Governance::check("flex", "execute_mission")` returns false | `peu_adapter.cpp:39` |
| No autonomous industrial execution | `autonomous_industrial_execution_allowed()` always returns false | `peu_adapter.cpp:46` |
| Room 0 ≠ Judge | Room 0 = Authentication/SOC/APEX | `README.md`, `room0.cpp` |
| AI never executes silently | `OperatorShell` requires explicit command | `operator/shell.cpp` |
| AI proposals require approval | `ExecutionConsole::execute_step()` checks `requires_operator_approval` | `execution/console.cpp` |

---

## Mesh Architecture (Figure-8 Dual Loop)

### Division 1 (Sovereign_PEU) — 6-Room Mesh

```
BOTTOM LOOP:  R4(FlowControl) + R5(AiZquad) 
                     ↓
              R2(EvoFuse) ENCODES
                     ↓
              R3(PassPatrol) DECODES+ADDS
                     ↓
              back to R4/R5

TOP LOOP:     R1(LogicLock) + R3(PassPatrol)
                     ↓
              R2(EvoFuse) ENCODES
                     ↓
              R1(LogicLock) DECODES
                     ↓
              back to R1/R3

HUB: R2 EvoFuse — AI Fusion Brain, encodes BOTH loops
POWER: R0 Sovereign Fuel — feeds key entropy into every room
```

**Source**: Sovereign_PEU README.md, `fc_flow_core.cpp`, `src/core/eight_cv.cpp`

### Division 2 (Version One) — 8CV Engine

```python
# FlowStation-v1.1.0-FC_FLOW.py constants
CORE_COUNT = 8
CYCLE_INTERVAL = 0.27          # 3.7Hz = 270ms
GRACE_CYCLES = 15              # boot grace for 8CV warmup
HEALTHY_CYCLES = 222           # healthy run threshold
UNITS_PER_TICK = 1.8           # 1.8 units/tick/core = 14.4 total
```

**8CV Module**: `src/core/eight_cv.hpp` (Division 1) — Full C++ implementation  
**Division 4**: `include/fc_flow/engine/eight_cv.hpp` — STUB only

---

## Token System (Cross-Division)

### Two-Layer Token System

| Token | Purpose | Algorithm | Source |
|-------|---------|-----------|--------|
| **Undisputed Token** | Master credential. Full HMAC-SHA256 round trip. | HMAC-SHA256 | Div 1: `undisputed_coin.cpp` / Div 4: `coin/undisputed_coin.cpp` |
| **Flex Token** | Room-to-room working credential. SHA-256. | HMAC-SHA256 | Div 1: `token.cpp` / Div 4: `coin/flex_token.cpp` |
| **Fuel Line** | Mesh heartbeat/presence signal. Not computation — signal. | Signal | Div 1: `fuel_flow.cpp` |

### Token Security Properties
- Encrypted, timestamp-validated, single-use
- Burned after consumption (burner wipes evidence trail)
- HKDF-derived KEKs — master key never exposed at runtime
- Nonce replay protection (deque + map, flood-capped at 8192 entries)
- Cross-validation: Undisputed backs Flex, Flex backs Fuel
- Break one: the chain reports it

---

## Cross-Division Token Flow

```
┌─────────────────────────────────────────────────────────────────┐
│                    TOKEN VALIDATION FLOW                        │
├─────────────────────────────────────────────────────────────────┤
│                                                                 │
│  1. Operator → Room 0 (Sovereign)                              │
│     Requests Undisputed Token                                  │
│     ↓                                                           │
│  2. Room 0 → Issues Undisputed Token (HMAC-SHA256)             │
│     Master secret + Hardware DNA + Cycle + Room + Entropy      │
│     ↓                                                           │
│  3. Room 1 (LogicLock) → Validates Undisputed                  │
│     Issues Flex Token (SHA-256) for Room-to-Room               │
│     ↓                                                           │
│  4. Room 2 (Judge) → Sole Green Light Authority                │
│     Grants/Revokes Green Light for LOCK phase                  │
│     ↓                                                           │
│  5. Room 3 (Police) → First Response                           │
│     Validates Flex Tokens on Room-to-Room comms                │
│     ↓                                                           │
│  6. Room 4 (Sniper) → Threat Location                          │
│     Receives Warrants from Room 2                              │
│     ↓                                                           │
│  7. Room 5 (Special Forces) → Active Operations                │
│     Executes Warrants, Deploys Honeypots                       │
└─────────────────────────────────────────────────────────────────┘
```

---

## Green Light Protocol (Room 2 Sole Authority)

### Green Light Rules (Code-Enforced)

| Rule | Enforcement | Code Location |
|------|-------------|---------------|
| Only Room 2 can grant Green Light | `approve_step()` checks `role == "room2_judge"` | `execution/console.cpp:127` |
| Only Room 2 or Operator can revoke | `revoke_step()` checks `role in ["room2", "operator"]` | `execution/console.cpp:137` |
| FLEX cannot execute without Green Light | `check("flex", "execute_mission")` returns false | `peu_adapter.cpp:39` |
| Green Light required for LOCK phase | `ExecutionConsole::advance_phase()` validates | `execution/console.cpp:376` |

### Green Light Flow

```
Operator requests Green Light (via Room 2 UI or Shell)
    ↓
Room 2 (Judge) evaluates request
    ↓
If approved: Green Light granted for specific operation
    ↓
FLEX token gets factor_two = true (Green Light granted)
    ↓
Operation proceeds through LOCK phase
    ↓
Green Light can be revoked by Room 2 or Operator
```

---

## Fuel Line / Energy Mesh

### Fuel Line (Mesh Heartbeat)
- **Not computation — a signal**
- "Attacker touches it: reactive defense fires, line drops, brought back in C++ speed. They get nothing. We lose nothing."
- Source: `fuel_flow.cpp` (Div 1), `fuel_line.hpp/cpp` (Div 4 STUB)

### Fuel Tank (Energy Storage)
- Division 1: `energy_bank.cpp` (full)
- Division 4: `fuel_tank.hpp/cpp` (STUB)

---

## Cross-Division Component Map

| Capability | Div 1 (Sovereign_PEU) | Div 2 (Version One) | Div 3 (Triage) | Div 4 (FC_FLOW) | Div 5 (AI-FlowStation) |
|------------|----------------------|---------------------|----------------|-----------------|------------------------|
| Room 0 (Sovereign) | ✅ C++ | Python | N/A | STUB | Adapter |
| Room 1 (LogicLock) | ✅ C++ | Python | N/A | STUB | Adapter |
| Room 2 (Judge/EvoFuse) | ✅ C++ | Python | N/A | STUB | Adapter + Execution Console |
| Room 3 (Police/PassPatrol) | ✅ C++ | Python | N/A | STUB | Adapter |
| Room 4 (Sniper/FlowControl) | ✅ C++ | Python | N/A | STUB | Adapter |
| Room 5 (AiZquad) | ✅ C++ | Python | N/A | STUB | N/A |
| Room 1 UI (Command) | N/A | ✅ TypeScript | N/A | N/A | Missing |
| Room 2 UI (Files) | N/A | ✅ TypeScript | N/A | N/A | Missing |
| Room 3 UI (Terminal) | N/A | **MISSING** | N/A | N/A | Missing |
| Room 4 UI (AI Chat) | N/A | **MISSING** | N/A | N/A | Missing |
| CrossBolt | In burners | N/A | N/A | ✅ C++ (full) | Adapter |
| REFLEX | In burners | N/A | N/A | ✅ C++ (full) | Adapter |
| 8CV Engine | ✅ C++ (full) | Python impl | N/A | ⚠️ STUB | Adapter |
| Undisputed/Flex | ✅ C++ (full) | Python impl | N/A | ✅ Mirrored | Adapter |
| Triage Monitus | N/A | N/A | ✅ C++ (full) | STUB | Adapter |
| 4-Room UI | N/A | ✅ TypeScript/HTML | N/A | N/A | Missing |
| PIN/TTL Auth | N/A | ✅ Python (PBKDF2) | N/A | N/A | Missing |
| WebSocket Server | N/A | ✅ Custom stdlib | N/A | N/A | Missing |
| HTTP Server | N/A | ✅ Custom stdlib | N/A | N/A | Missing |

---

## Command/Control Flow Summary

```
┌─────────────────────────────────────────────────────────────────┐
│                      OPERATOR COMMAND                           │
└─────────────────────────────────────────────────────────────────┘
                              │
                              ▼
┌─────────────────────────────────────────────────────────────────┐
│  MF OPERATOR SHELL (C++ PTY)                                    │
│  • Direct command execution                                     │
│  • Session ownership, PTY management                            │
│  • NO autonomous execution                                      │
└─────────────────────────────────────────────────────────────────┘
                              │
                              ▼ (IPC)
┌─────────────────────────────────────────────────────────────────┐
│  FLOWSTATION EXECUTION CONSOLE                                  │
│  FORGE → LOCK → SPLIT → SORT → INTEGRATE → VERIFY              │
│  • Room 2 Green Light for LOCK phase                           │
│  • Room 2 sole Green Light authority                           │
│  • Validation hooks: CrossBolt, Reflex, PEU, Triage, Memory    │
└─────────────────────────────────────────────────────────────────┘
                              │
                              ▼ (IPC)
┌─────────────────────────────────────────────────────────────────┐
│  DIVISION 5 ADAPTERS                                            │
│  • PEU Adapter → PEU Governance/Turf                            │
│  • FC_FLOW Adapter → CrossBolt, REFLEX                          │
│  • Triage Adapter → Monitus Proof Engine                        │
│  • Native AI → Model Providers, Inference Engine                │
│  • Compute Resource → Hardware Detection                        │
└─────────────────────────────────────────────────────────────────┘
```

---

## Division 5 Integration Checklist

| Component | Status | Integration Point |
|-----------|--------|-------------------|
| Room 0 (Sovereign) | ✅ Adapter | PEU Adapter |
| Room 1 (LogicLock) | ✅ Adapter | PEU Adapter |
| Room 2 (Judge/EvoFuse) | ✅ Adapter + Execution Console | PEU Adapter + Execution Console |
| Room 3 (Police) | ✅ Adapter | PEU Adapter |
| Room 4 (Sniper) | ✅ Adapter | PEU Adapter |
| Room 5 (AiZquad) | ⚠️ STUB | Not integrated |
| CrossBolt | ✅ Adapter | FC_FLOW Adapter |
| REFLEX | ✅ Adapter | FC_FLOW Adapter |
| 8CV Engine | ⚠️ STUB (Div 4) / Full (Div 1) | Need Div 1 port |
| Triage Monitus | ✅ Adapter | Triage Adapter |
| 4-Room UI | ❌ Missing | Need recovery |
| PIN/TTL Auth | ⚠️ Partial (C++) | Need Div 2 port |
| WebSocket/HTTP | ❌ Missing | Need Div 2 port |

---

**Report Location**: `reports/mission_019_scout/08_room_authority_and_mesh_map.md`  
**Android Downloads**: `/storage/emulated/0/Download/08_room_authority_and_mesh_map_2026-11-24.md`