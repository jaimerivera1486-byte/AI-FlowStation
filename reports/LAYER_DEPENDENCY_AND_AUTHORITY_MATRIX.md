# LAYER_DEPENDENCY_AND_AUTHORITY_MATRIX.md
## Sovereign PEU — Layer Dependency & Authority Matrix

**Classification:** INTELLIGENCE — Read-Only Architectural Archaeology  
**Date:** 2026-12-03  
**Authority:** Founder — Sole Final Decision-Maker  
**Status:** COMPLETE — Evidence-based dependency and authority mapping

---

## 1. EXECUTIVE SUMMARY

This document maps the dependency relationships and authority boundaries between all architectural layers and components in the Sovereign PEU system, based on forensic analysis of source code across all divisions and branches.

**Key Finding:** The architecture enforces a strict **hierarchical authority model** with Room 2 (LawGic) as the **sole Green Light authority**, and a strict **escalation ladder** from CampaignCorrelator → HookNullifier → DoomSquad → CommanderChannel.

---

## 2. LAYER DEPENDENCY MATRIX

### 2.1 Layer Dependency Graph (Directed Acyclic Graph)

```
┌─────────────────────────────────────────────────────────────────────────────┐
│                        LAYER DEPENDENCY DAG                                 │
└─────────────────────────────────────────────────────────────────────────────┘

LAYER 0: IGNITION (Scramble Boot)
    │
    ├── Provides: Master key distribution, key distribution to all rooms
    ├── Consumes: Nothing (root)
    └── Required by: ALL LAYERS
            │
            ▼
LAYER 1: AUTHORITY (Rooms 0-2)
    ├── Room 0 (Key Vault) ──┐
    │                         ├── Provides: Tokens (Flex + Undisputed), Keys, War Mode, Federal Warrants
    │                         ├── Consumes: Scramble Boot keys
    │                         └── Required by: Layer 2, 3, 4
    │
    ├── Room 1 (3FA Cert) ───┤
    │                         ├── Provides: 3FA validation, TOTP/Undisputed/Flex verification
    │                         ├── Consumes: Room 0 tokens
    │                         └── Required by: Room 2 (3FA validation)
    │
    └── Room 2 (LawGic) ─────┤
                              ├── Provides: Warrants, Green Lights, 3FA validation, Threat scoring
                              ├── Consumes: Room 0 tokens, Room 1 3FA, ERM scores, 8CV threat scores
                              └── Required by: Layer 2, 3, 4 (ALL enforcement)
                                   │
                                   ▼
LAYER 2: OPERATIONAL (Rooms 3-5)
    ├── Room 3 (Retribution) ──┐
    │                            ├── Provides: First response, UnresolvedTarget pipeline, RecoveryShards
    │                            ├── Consumes: Room 2 warrants/GL, Room 0 tokens
    │                            └── Required by: Layer 4 (Room Fall protocol)
    │
    ├── Room 4 (AiZone) ───────┤
    │                            ├── Provides: Threat scores, threat radar, tank doctrine
    │                            ├── Consumes: Room 2 threat scores, Room 0 tokens
    │                            └── Required by: Layer 1 (LawGic threat scores)
    │
    └── Room 5 (SIT) ──────────┤
                                 ├── Provides: Special ops, Coin Forge, Honeypot routing
                                 ├── Consumes: Room 2 warrants/GL, Room 3 escalation
                                 └── Required by: Layer 1 (LawGic escalation)
                                     │
                                     ▼
LAYER 3: TRANSPORT / CONTROL
    ├── Unix Relay (basic) ─────┐
    │                            ├── Provides: Warrant/GL/alarm/war_mode broadcasts
    │                            ├── Consumes: Layer 1-2 messages
    │                            └── Required by: ALL LAYERS (communication)
    │
    ├── Enhanced Mesh Socket ───┤  (feature/rebrand + mesh/socket-layer)
    │                            ├── Provides: AEAD, HKDF, NonceStore, Transfer Tokens, Priority dispatch
    │                            ├── Consumes: Layer 0 keys, Layer 1 authority
    │                            └── Required by: ALL LAYERS (secure transport)
    │
    ├── Python Judge Server ────┤
    │                            ├── Provides: Green Light rulings (HMAC-SHA256)
    │                            ├── Consumes: Undisputed + Flex tokens from LawGic
    │                            └── Required by: LawGic (Green Light issuance)
    │
    └── Python ERM Server ──────┤
                                 ├── Provides: Evidence scoring (threshold 0.75)
                                 ├── Consumes: Evidence bundles from CampaignCorrelator
                                 └── Required by: LawGic (warrant issuance)
                                     │
                                     ▼
LAYER 4: ENFORCEMENT
    ├── Buzzkill ◄──────────────┤ (requires warrant + GL from LawGic)
    ├── HookNullifier ◄─────────┤ (CampaignCorrelator MID)
    ├── DoomSquad ◄─────────────┤ (CampaignCorrelator HIGH + HookNullifier failure)
    ├── CommanderChannel ◄──────┤ (MAX campaigns + DoomSquad failure)
    ├── Room 0 War Mode ◄───────┤ (2+ rooms fallen)
    └── Room 0 Lockdown ◄───────┤ (CommanderChannel lockdown)
             │
             ▼
LAYER 5: 8CV / TIMING (Cross-cutting)
    ├── EightCV Engine ◄────────┤ (Room 2 owns instance)
    ├── 8CV Figure-8 (D2) ──────┤ (D2 only)
    └── Tick Scheduler (MISSING)─┤ (NOT IMPLEMENTED)
```

---

## 2.2 COMPONENT-TO-COMPONENT DEPENDENCY MATRIX

| Consumer (Row) → Provider (Column) | Scramble Boot | Room 0 | Room 1 | Room 2 (LawGic) | Room 3 | Room 4 | Room 5 | Unix Relay | Python Judge | Python ERM | Buzzkill | HookNullifier | DoomSquad | CommanderChannel | 8CV |
|---|---|---|---|---|---|---|---|---|---|---|---|---|---|---|
| **Scramble Boot** | | | | | | | | | | | | | | |
| Room 0 (Key Vault) | ✅ | | | | | | | ✅ | | | | | | |
| Room 1 (3FA) | | ✅ | | | | | | ✅ | | | | | | |
| Room 2 (LawGic) | | ✅ | ✅ | | ✅ | ✅ | | ✅ | ✅ | ✅ | ✅ | | | ✅ |
| Room 3 (Retribution) | | ✅ | | ✅ | | ✅ | ✅ | ✅ | | | | | | ✅ |
| Room 4 (AiZone) | | ✅ | | ✅ | | | | ✅ | | | | | | ✅ |
| Room 5 (SIT) | | ✅ | | ✅ | ✅ | | | ✅ | | | | | | ✅ |
| Unix Relay | | ✅ | ✅ | ✅ | ✅ | ✅ | ✅ | | | | | | | |
| Python Judge | | ✅ | | ✅ | | | | ✅ | | | | | | |
| Python ERM | | ✅ | | ✅ | | | | ✅ | | | | | | |
| Buzzkill | | ✅ | | ✅ | ✅ | | | ✅ | | | | | | |
| HookNullifier | | ✅ | | ✅ | ✅ | | | ✅ | | | | | | |
| DoomSquad | | ✅ | | ✅ | ✅ | | | ✅ | | | | | | |
| CommanderChannel | | ✅ | | ✅ | ✅ | | | ✅ | | | | | | |
| 8CV Engine | | ✅ | | ✅ | | | | ✅ | | | | | | |
| CampaignCorrelator | | ✅ | | ✅ | ✅ | ✅ | | ✅ | | | | | | |

---

## 3. AUTHORITY MATRIX

### 3.1 Authority Hierarchy (Enforced by Architecture)

| Authority | Sole Holder | Can Issue | Can Execute | Can Override | Enforcement |
|-----------|-------------|-----------|-------------|--------------|-------------|
| **Green Light** | **LawGic (Room 2) ONLY** | ✅ | ❌ | ❌ | Architectural (no other module has `issue_green_light`) |
| **Warrant** | LawGic (via ERM ≥ 0.75) | ✅ | ❌ | ❌ | ERM score ≥ 0.75 required |
| **3FA Validation** | LawGic | ✅ | ❌ | ❌ | `validate_3fa()` only in LawGic |
| **Enforcement (Buzzkill)** | Buzzkill | ❌ | ✅ (requires warrant+GL) | ❌ | `zap_with_warrant()` requires warrant |
| **Isolation (MID)** | HookNullifier | ❌ | ✅ (MID only) | ❌ | CampaignCorrelator MID only |
| **Termination (HIGH)** | DoomSquad | ❌ | ✅ (HIGH only) | ❌ | CampaignCorrelator HIGH or HookNullifier failure |
| **Lockdown** | CommanderChannel | ❌ | ✅ (MAX only) | ❌ | CampaignCorrelator MAX or DoomSquad failure |
| **War Mode** | Room 0 (threshold) / CommanderChannel | ✅ (trigger) | ❌ | ❌ | 2+ rooms fallen or CommanderChannel |
| **Human Override** | Operator (CommanderChannel) | ❌ | ❌ | ✅ | Explicit human action |

### 3.2 Authority Boundary Enforcement (Code-Level)

| Boundary | Enforcement Mechanism | Code Location |
|----------|----------------------|---------------|
| **Only LawGic issues GL** | Only `LawGic::issue_green_light()` exists | `src/rooms/room2_lawgic/room_core.cpp:307` |
| **Only LawGic issues Warrant** | Only `LawGic::issue_warrant()` exists | `src/rooms/room2_lawgic/room_core.cpp:302` |
| **Enforcement requires warrant+GL** | `Buzzkill::zap_with_warrant()`, `Censor::enforce()` | `buzzkill.cpp:165`, `censor.cpp:131` |
| **Lockdown only via CommanderChannel** | `CommanderChannel::engageLockdown()` | `commander_channel.cpp:223` |
| **War Mode only via Room 0/Commander** | `Room0::check_war_mode_condition()`, `CommanderChannel::engageLockdown()` | `room0.cpp:129`, `commander_channel.cpp:223` |
| **Python Judge TEST_MODE removed** | `TEST_MODE` env var check | `judge_server.py:26,150-153` |
| **Room 0 consensus for GL** | `Room0::handle_green_light()` | `room0.cpp` (not fully implemented) |
| **Sector 1/4 missing** | No implementation | `triage_types.hpp:14,18` |

### 3.3 Prohibited Authority Paths (Architecture-Enforced)

| Prohibited Path | Why Forbidden | Enforcement |
|-----------------|---------------|-------------|
| Room 0 → Green Light issuance | Sole authority = LawGic | No `issue_green_light()` in Room 0 |
| Room 3 → Green Light issuance | First responder only | No `issue_green_light()` in Room 3 |
| Room 4/5 → Green Light issuance | Intelligence/Execution only | No `issue_green_light()` in Rooms 4/5 |
| ERM → Green Light | ERM only scores evidence | No `issue_green_light()` in ERM |
| HookNullifier → Green Light | Isolation only | No `issue_green_light()` in HookNullifier |
| DoomSquad → Green Light | Termination only | No `issue_green_light()` in DoomSquad |
| CommanderChannel → Green Light | Human interface only | No `issue_green_light()` in CommanderChannel |
| Python Judge → bypass LawGic | TEST_MODE bypass | TEST_MODE removed (required) |
| Any component → direct process kill | Requires warrant+GL | Buzzkill/Censor require warrant+GL |

---

## 3.3 AUTHORIZATION CHAINS (Verified)

### Chain 1: Evidence → Warrant → Green Light → Enforcement
```
Evidence → ERM (score ≥ 0.75) → Warrant → LawGic
    → 3FA Validation (TOTP + Undisputed + Flex)
    → Green Light (HMAC-SHA256)
    → Unix Relay Broadcast
    → Room 0 Consensus
    → Buzzkill/Censor Execution (warrant+GL required)
```

### Chain 2: Campaign → Response Escalation
```
CampaignCorrelator (Intake)
    │
    ├── LOW (1-24) → Watchlist (Track PID/UID/IP)
    ├── MID (25-49) → HookNullifier (Isolation)
    ├── HIGH (50-74) → DoomSquad (Termination)
    └── MAX (75+) → CommanderChannel (Human Alert + Lockdown)
            │
            ├── HookNullifier failure → DoomSquad (auto-escalate)
            └── DoomSquad failure → CommanderChannel (auto-escalate)
```

### Chain 3: Room Fall Protocol
```
Room Fall Detected (Room N status → FALLEN)
    │
    ├── LawGic.handle_room_fall(room_id, ts)
    │   ├── metrics.room_falls_handled++
    │   ├── court_score += ROOM_FALL (25 pts)
    │   ├── RecoveryShard contributed (if held)
    │   └── Room 0: activate_war_mode() if fallen ≥ threshold
    │
    └── UnresolvedTarget pipeline (Room 3)
        ├── LawGic.escalate_to_room5() → SIT deployment
        └── Swarm R3+R5 deployment
```

### Chain 4: 3FA → Warrant → Green Light
```
Room 1 (3FA Cert) ──► TOTP + UndisputedCoin + FlexToken
    │
    ▼
Room 2 (LawGic) ──► validate_3fa(session_id)
    │
    ├── All 3 factors present ──► issue_warrant() ──► issue_green_light()
    │
    └── Any factor missing ──► DENIED (no warrant, no GL)
```

---

## 4. TRANSPORT AUTHORIZATION BOUNDARIES

### Authorized Message Types & Sources

| Message Type | Authorized Source | Target | Validation Required |
|--------------|-------------------|--------|---------------------|
| `WARRANT` | LawGic (Room 2) | All rooms | LawGic authority + HMAC |
| `GREEN_LIGHT` | LawGic (Room 2) | All rooms | LawGic authority + HMAC |
| `ALARM` | Any room (status=ALERT/WAR) | All rooms | Room status verification |
| `WAR_MODE` | Room 0 / Commander | All rooms | War mode active |
| `WAR_STOP` | Room 0 / Commander | All rooms | War mode ended |
| `RULING_REQUEST` | Room 1/3/4/5 | Python Judge | Valid 3FA tokens |
| `SCORE_EVIDENCE` | Any room | Python ERM | Valid evidence bundle |
| `TOKEN_PASS` | Room 1/3/4/5 | Room 2 (Judge) | Valid token data |

### Transport Security Boundaries

| Layer | Mechanism | Boundary |
|-------|-----------|----------|
| **Unix Relay** | Unix domain sockets (abstract namespace) | Local machine only |
| **Enhanced Mesh Socket** | AEAD (ChaCha20-Poly1305) + HKDF + NonceStore | Encrypted, replay-protected |
| **Python Judge/ERM Sockets** | Unix domain sockets (0600) | Local machine, service users only |
| **Room-to-Room (via Relay)** | Warrant, GL, Alarm, War Mode | Authorized messages only |

---

## 4. CONTAINMENT & RESPONSE BOUNDARIES

### 4.1 Containment Boundaries (Non-Negotiable)

| Boundary | Enforced By | Mechanism |
|----------|-------------|-----------|
| **Process isolation** | HookNullifier | namespace jail, capability drop |
| **Network isolation** | HookNullifier / DoomSquad | revoke network, socket teardown |
| **Memory containment** | HookNullifier / DoomSquad | memory scrub / memory wipe |
| **Credential containment** | DoomSquad / Censor | credential revoke |
| **Process termination** | DoomSquad / Buzzkill | SIGKILL, process tree kill |
| **System lockdown** | CommanderChannel | buzzkill lockdown (PARTIAL/FULL) |
| **Green Light issuance** | LawGic ONLY | HMAC-SHA256 ruling, 3FA validation |

### 4.2 Response Escalation Boundaries

| Level | Trigger | Module | Action | Authorization |
|-------|---------|--------|--------|---------------|
| **NONE** | 0 | — | Monitor | — |
| **LOW** | 1-24 | Watchlist | Track PID/UID/IP | CampaignCorrelator |
| **MID** | 25-49 | HookNullifier | Isolation (drop caps, revoke net, namespace jail, SIGSTOP, memory scrub, close sockets) | CampaignCorrelator MID campaign |
| **HIGH** | 50-74 | DoomSquad | Termination (kill, memory wipe, cred revoke, socket teardown, full termination) | CampaignCorrelator HIGH campaign OR HookNullifier failure |
| **MAX** | 75+ | CommanderChannel | Human alert + Lockdown (PARTIAL/FULL via buzzkill) | CampaignCorrelator MAX campaign OR DoomSquad failure |

### 4.3 Escalation Auto-Triggers (Code-Enforced)

| Trigger | Source | Target | Action |
|---------|--------|--------|--------|
| HookNullifier failure | HookNullifier | DoomSquad | `escalateFromNullifier()` → FULL_TERMINATION |
| DoomSquad failure | DoomSquad | CommanderChannel | `alertDoomFailure()` → Lockdown |
| Campaign MAX | CampaignCorrelator | CommanderChannel | `alertMAXCampaign()` → Lockdown |
| 2+ Rooms Fallen | Room 0 | All Rooms | `activate_war_mode()` |
| Room Fall | LawGic | Room 3/5 | `handle_room_fall()` → Swarm R3+R5 |

---

## 5. CROSS-DIVISION AUTHORITY BOUNDARIES

| Division | Authority Scope | Can Issue GL | Can Issue Warrant | Can Execute Enforcement |
|----------|-----------------|--------------|-------------------|------------------------|
| **D1 (Sovereign_PEU)** | Full PEU authority | ✅ LawGic | ✅ LawGic | ✅ Buzzkill/DoomSquad |
| **D2 (Sovereign_FC_FLOWStation)** | Workstation + 8CV | ❌ (EvoFuse = 8CV Hub) | ❌ | ❌ (K9 AI suggests only) |
| **D3 (Triage_Monitus)** | Medical device control | ❌ (Crossover validates) | ❌ | ❌ (Executor verifies HMAC) |
| **D4 (FC_FLOW-)** | Advanced enforcement | ❌ (EvoFuse stub) | ❌ (ERM stub) | ✅ (Censor/BlackSeal/React/Reflex) |

### Cross-Division Authority Rules

| Rule | Enforcement |
|-----|-------------|
| **Only D1 LawGic issues Green Light** | Architectural (no other module has `issue_green_light`) |
| **D2 EvoFuse = 8CV Hub only** | No `issue_green_light()` in D2 EvoFuse |
| **D3 Executor verifies HMAC** | But currently uses XOR (BROKEN) |
| **D4 Censor requires real ERM** | ERM stub always returns false → Censor non-functional |
| **D4 CrossBolt requires TPM 2.0** | Hardware DNA provisioning required (FD-005) |

---

## 6. DEPENDENCY VIOLATIONS (Current State)

| Violation | Current State | Required Fix |
|-----------|---------------|--------------|
| **D3 Executor uses XOR** | ExecutorNode verifies via XOR | Unify to HMAC (FD-006) |
| **D3 ProofEngine uses HMAC** | Generates HMAC but Executor expects XOR | Unify algorithm (FD-006) |
| **D4 Censor uses ERM stub** | ERM stub always returns false | Port real ERM (FD-007) |
| **D4 EvoFuse is stub** | 23-line stub for Judge | Port LawGic (FD-014) |
| **D4 CMake missing sectors** | Only 5/7 sectors build | Add S0-S6 to CMakeLists |
| **mesh/socket-layer broken daemon** | Missing CMakeLists + UndisputedCoin | Extract enhancements, fix daemon |
| **feature/rebrand deletes LawGic** | 1,524 lines deleted for 93-line stub | Archive branch (FD-003) |
| **test_room2 not in CMakeLists** | 36 tests never run | Add to CMakeLists.txt |
| **Python Judge TEST_MODE** | Bypasses HMAC in test mode | Remove TEST_MODE |
| **Python Judge hardcoded key** | SECRET_KEY hardcoded | Environment variable |
| **Socket 0666 permissions** | World-writable sockets | 0600 + service users |

---

## 6. AUTHORITY MATRIX SUMMARY

| Authority | Holder | Scope | Can Delegate | Can Be Overridden |
|-----------|--------|-------|--------------|-------------------|
| **Green Light** | LawGic (Room 2) | Global | ❌ | ❌ (Operator via CommanderChannel lockdown) |
| **Warrant** | LawGic (via ERM) | Global | ❌ | ❌ |
| **3FA Validation** | LawGic | Global | ❌ | ❌ |
| **Enforcement** | Buzzkill/Censor | Per-room | ❌ | ❌ |
| **Isolation (MID)** | HookNullifier | Per-target | ❌ | ❌ |
| **Termination (HIGH)** | DoomSquad | Per-target | ❌ | ❌ |
| **Lockdown** | CommanderChannel | Global | ❌ | ✅ (Operator release) |
| **War Mode** | Room 0 (threshold) / Commander | Global | ❌ | ✅ (Operator release) |
| **Human Override** | Operator | Global | ❌ | ✅ (Only override) |

---

**AUTHORITY MATRIX COMPLETE** — All dependencies, authority boundaries, and enforcement mechanisms mapped with source evidence.

*Prepared by: Nemotron 3 Ultra 550B A55B (ULTRA)*  
*Date: 2026-12-03*  
*Authority: Founder retains sole final authority*  
*File: `/root/FlowStation-CommandCenter/repos/AI-FlowStation/reports/LAYER_DEPENDENCY_AND_AUTHORITY_MATRIX.md`*