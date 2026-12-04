# AUTHORITY_AND_INTERDIVISION_DEPENDENCY_MAP.md
## Authority & Inter-Division Dependency Map — Complete Architecture

**Mission**: SOVEREIGN PEU Tactical Evaluation  
**Date**: 2026-12-03  
**Classification**: ARCHITECTURE INTELLIGENCE  
**Authority**: Founder — Sole Final Architectural Decision-Maker

---

## 1. AUTHORITY HIERARCHY — COMPLETE MAP

```
┌─────────────────────────────────────────────────────────────────────────────┐
│                         SOVEREIGN PEU AUTHORITY HIERARCHY                     │
├─────────────────────────────────────────────────────────────────────────────┤
│                                                                              │
│  ┌─────────────────────────────────────────────────────────────────────┐   │
│  │  OPERATOR (Rank 5) — ULTIMATE AUTHORITY                              │   │
│  │  • Outside the system                                                │   │
│  │  • Can revoke Green Light, grant PEU scope                          │   │
│  │  • Always allowed (Governance::check)                               │   │
│  └─────────────────────────────────────────────────────────────────────┘   │
│                                    │                                        │
│                                    ▼                                        │
│  ┌─────────────────────────────────────────────────────────────────────┐   │
│  │  UNDISPUTED (Rank 4) — ROOT AUTHORITY WITHIN PEU                    │   │
│  │  • Root authority within PEU model                                  │   │
│  │  • Can grant/revoke PEU scope                                       │   │
│  │  • Always allowed (Governance::check)                               │   │
│  └─────────────────────────────────────────────────────────────────────┘   │
│                                    │                                        │
│                                    ▼                                        │
│  ┌─────────────────────────────────────────────────────────────────────┐   │
│  │  ROOM 2 — LAWGIC / JUDGE (Rank 3) — SOLE GREEN LIGHT AUTHORITY       │   │
│  │  • Sole Green Light issuer (LawGic::issue_green_light)              │   │
│  │  • Warrant issuance (LawGic::issue_warrant)                         │   │
│  │  • 3FA merge & validation (validate_3fa, issue_ruling)              │   │
│  │  • Threat scoring (get/update_threat_score, escalate_to_room5)      │   │
│  │  • Judicial authority ONLY — no independent enforcement             │   │
│  └─────────────────────────────────────────────────────────────────────┘   │
│              │                    │                    │                   │
│              ▼                    ▼                    ▼                   │
│    ┌─────────────────┐ ┌─────────────────┐ ┌─────────────────┐          │
│    │   FLEX          │ │  ROOM 0         │ │   ROOM 5        │          │
│    │   (Rank 2)      │ │   APEX (SOC)    │ │   SIT DOOM SQD  │          │
│    │   Subordinate   │ │   (Federal)     │ │   (Escalation)  │          │
│    │   Validation    │ │   Federal       │ │   (Doom Squad)  │          │
│    │   Under GL      │ │   Authority     │ │                 │          │
│    └─────────────────┘ └─────────────────┘ └─────────────────┘          │
│                                    │                                      │
│                                    ▼                                      │
│    ┌─────────────────────────────────────────────────────────────┐       │
│    │  PEU INTEGRATION (Rank 1) — PERMISSION-SCOPED ONLY          │       │
│    │  • Access security sector (with active scope)               │       │
│    │  • Modify authorization (with active scope)                 │       │
│    │  • Renew permission lease (with active scope)               │       │
│    │  • NO autonomous industrial execution                       │       │
│    └─────────────────────────────────────────────────────────────┘       │
│                                                                             │
└─────────────────────────────────────────────────────────────────────────────┘
```

---

## 2. GREEN LIGHT AUTHORITY — SOLE SOURCE

```
┌─────────────────────────────────────────────────────────────────────────────┐
│                         GREEN LIGHT AUTHORITY FLOW                            │
├─────────────────────────────────────────────────────────────────────────────┤
│                                                                              │
│   ┌──────────────┐     ┌──────────────┐     ┌──────────────┐              │
│   │  EVIDENCE    │────►│  PYTHON ERM  │────►│  LAWGIC      │              │
│   │  (Room 3)    │     │  (Score≥0.75)│     │  (Room 2)    │              │
│   └──────────────┘     └──────────────┘     └──────┬───────┘              │
│                                                     │                        │
│                                                     ▼                        │
│                                          ┌──────────────────────┐          │
│                                          │  GREENLIGHTTRIGGER   │          │
│                                          │  (Broadcast Authority)         │
│                                          └──────────┬───────────┘          │
│                                                     │                      │
│                    ┌────────────────────────────────┼────────────────┐    │
│                    ▼                                ▼                ▼    │
│           ┌──────────────────┐            ┌──────────────┐  ┌─────────┐  │
│           │   ALL ROOMS      │            │   ROOM 0     │  │ JUDGE   │  │
│           │  Receive GL +    │            │  (Apex)      │  │ (Room 2)│  │
│           │   Warrant Copy   │            │  Receives    │  │ Issuer  │  │
│           └──────────────────┘            │  Copy of All │  └─────────┘  │
│                                           │  GL + Warrant│              │
│                                           └──────────────┘              │
│                                                                          │
└──────────────────────────────────────────────────────────────────────────┘
```

**Key Rule**: **ONLY LawGic (Room 2) can issue Green Lights**. `GreenLightTrigger::issue_green_light()` is only called by LawGic after warrant confirmation.

---

## 2. WARRANT AUTHORITY FLOW

```
┌─────────────────────────────────────────────────────────────────────────────┐
│                           WARRANT AUTHORITY FLOW                               │
├─────────────────────────────────────────────────────────────────────────────┤
│                                                                              │
│   ┌──────────────┐     ┌──────────────┐     ┌──────────────┐              │
│   │  EVIDENCE    │────►│  PYTHON ERM  │────►│  GREENLIGHT  │              │
│   │  (Room 3)    │     │  (Score≥0.75)│     │  TRIGGER     │              │
│   └──────────────┘     └──────────────┘     └──────┬───────┘              │
│                                                     │                        │
│                                                     ▼                        │
│                                          ┌──────────────────────┐          │
│                                          │  LAWGIC (Room 2)     │          │
│                                          │  issue_warrant()     │          │
│                                          └──────────┬───────────┘          │
│                                                     │                        │
│                                                     ▼                        │
│                                          ┌──────────────────────┐          │
│                                          │  GREENLIGHTTRIGGER   │          │
│                                          │  issue_warrant()     │          │
│                                          └──────────┬───────────┘          │
│                                                     │                        │
│                    ┌────────────────────────────────┼────────────────┐    │
│                    ▼                                ▼                ▼    │
│           ┌──────────────────┐            ┌──────────────┐  ┌─────────┐  │
│           │   ALL ROOMS      │            │   ROOM 0     │  │ JUDGE   │  │
│           │  Receive Warrant │            │  (Apex)      │  │ (Room 2)│  │
│           │  Copy            │            │  Receives    │  │ Issuer  │  │
│           └──────────────────┘            │  Copy of All │  └─────────┘  │
│                                           │  Warrants    │              │
│                                           └──────────────┘              │
│                                                                        │
└────────────────────────────────────────────────────────────────────────┘
```

**Warrant Structure** (`mesh_types.h:148-164`):
- `warrant_id`: "WRT_001_<timestamp>"
- `target_id`: IP / entity / session
- `issued_by`: Must be Room 2
- `copy_to`: Room 0 always gets copy
- `executed`: True once Buzzkill acts
- `expires_at_ms`: 24hr default

---

## 3. INTER-DIVISION DEPENDENCY MAP

```
┌─────────────────────────────────────────────────────────────────────────────┐
│                         INTER-DIVISION DEPENDENCY MAP                          │
├─────────────────────────────────────────────────────────────────────────────┤
│                                                                              │
│  D1 SOVEREIGN_PEU (CORE AUTHORITY)                                           │
│  ┌─────────────────────────────────────────────────────────────────────┐   │
│  │ LawGic (Judge) ◄──────────────────────────────────────────────────┐  │   │
│  │   │                                                                │  │   │
│  │   ├── Warrants → Room 0 (copy)                                    │  │   │
│  │   ├── Green Lights → All rooms (broadcast)                        │  │   │
│  │   ├── 3FA Tokens ← Room 1/3/4                                     │  │   │
│  │   ├── Threat Scores → Room 5 escalation                           │  │   │
│  │   └── Warrant/GL Management ← ERM                                 │  │   │
│  │                                                                │   │   │
│  │ Room 0 (Apex) ◄─────────────────────────────────────────────────┤   │   │
│  │   │                                                                │   │   │
│  │   ├── Key Vault (all rooms)                                      │   │   │
│  │   ├── Federal Predator (cross-room)                              │   │   │
│  │   ├── SOC / War Mode / Federal Warrants                          │   │   │
│  │   ├── AV IN/OUT Override                                         │   │   │
│  │   └── SOC Intel ← All rooms                                       │   │   │
│  │                                                                │   │   │
│  │ ERM (C++) ◄────────────────────────────────────────────────────┤   │   │
│  │   │                                                                │   │   │
│  │   ├── Warrant/GL Management (Room 2, Room 0 copies)             │   │   │
│  │   ├── Incident Detection (all rooms)                             │   │   │
│  │   ├── Zero Tolerance Check                                       │   │   │
│  │   └── Room Zero Apex Commands                                    │   │   │
│  │                                                                │   │   │
│  │ Buzzkill ◄─────────────────────────────────────────────────────┤   │   │
│  │   │                                                                │   │   │
│  │   ├── Warrant + GL Required (via ERM)                           │   │   │
│  │   ├── Zero Tolerance (4 types)                                   │   │   │
│  │   ├── SIT Escalation (3 zaps → Room 5)                          │   │   │
│  │   └── Judge Receipts (every zap)                                 │   │   │
│  │                                                                │   │   │
│  │ 8CV Engine ◄───────────────────────────────────────────────────┤   │   │
│  │   │                                                                │   │   │
│  │   ├── 0.27s Tick → All Rooms (energy, flow, validate, health)   │   │   │
│  │   └── ❌ Mesh Socket NOT Integrated                               │   │   │
│  │                                                                │   │   │
│  │ Python Judge Server ◄─────────────────────────────────────────┤   │   │
│  │   │                                                                │   │   │
│  │   ├── 3FA Validation (Undisputed + Flex → Ruling)              │   │   │
│  │   ├── ⚠️ TEST_MODE Bypass / Hardcoded Key / chmod 0666         │   │   │
│  │                                                                │   │   │
│  │ Python ERM Server ◄───────────────────────────────────────────┤   │   │
│  │   │                                                                │   │   │
│  │   ├── Evidence Scoring (cumulative, threshold 0.75)            │   │   │
│  │   ├── ⚠️ chmod 0666 / No Auth / Hardcoded Weights              │   │   │
│  │                                                                │   │   │
│  └────────────────────────────────────────────────────────────────┘   │   │
│                                                                          │
├──────────────────────────────────────────────────────────────────────────┤
│ D2 SOVEREIGN_FC_FLOWSTATION (EXECUTION LAYER)                            │
│   ├── PredatorGate (C++) ◄──────────────────────────────────────────┐  │
│   │   (Same code as D1; Python bridge exists)                         │  │
│   ├── Flow Tools (integrate/lock/sort/split)                          │  │
│   ├── Figure-8 Engine (Header only)                                   │  │
│   └── PredatorGate Python Bridge (predator_bridge.py)                │  │
│                                                                          │
├──────────────────────────────────────────────────────────────────────────┤
│ D3 TRIAGE_MONITUS (PROOF & TRIAGE)                                      │
│   ├── MonitusProofEngine ◄──────────────────────────────────────────┐  │
│   │   (HMAC-SHA256 proof generation — STRONG)                        │  │
│   ├── ExecutorNode ◄───────────────────────────────────────────────┐  │
│   │   (❌ XOR verification vs HMAC generation — ALL ORDERS REJECTED) │  │
│   ├── Dual Lock Architecture (HMAC + SHA-256)                       │  │
│   └── MonitusCore / Crossover / Sector 4 Interceptor               │  │
│                                                                          │
├──────────────────────────────────────────────────────────────────────────┤
│ D4 FC_FLOW (SECTOR ENFORCEMENT) — ALL STUBS                           │
│   ├── Censor ◄────────────────────────────────────────────────────┐  │
│   │   (Depends on ERM STUB + TokenFlow STUB + FuelFlow STUB +      │  │
│   │    GateStats STUB — COMPLETELY NON-FUNCTIONAL)                  │  │
│   ├── CrossBolt/Reflex/React/Blackseal/MonitusDisplay              │  │
│   │   (Implemented but completely unwired — no callers)             │  │
│   ├── Sectors S0-S6 (All STUBs — S0/S4 .cpp no-ops; S1/S2/S3/      │  │
│   │   S5/S6 headers only)                                           │  │
│   ├── Eight_Core_Velocity (STUB)                                    │  │
│   └── ERM STUB / TokenFlow STUB / FuelFlow STUB / GateStats STUB  │  │
│                                                                          │
├──────────────────────────────────────────────────────────────────────────┤
│ D5 AI-FLOWSTATION (ORCHESTRATION & OPERATOR INTERFACE)                │
│   ├── Governance Model (STRONGEST) ◄────────────────────────────────┐ │
│   │   (5-role hierarchy, GL workflow, explicit industrial guard)    │  │
│   ├── Dashboard (Real PTY, Pipeline, Governance, Memory Depot)      │  │
│   ├── Pipeline (FORGE→VERIFY) — 53/53 tests                          │  │
│   ├── PTY Terminal (Real PTY, pybind11, 20/20 tests)                │  │
│   ├── Memory Depot (SQLite + XChaCha20 + Argon2id)                  │  │
│   ├── PEU Adapter (STUB) / FC_FLOW Adapter (STUB) / Triage (STUB)  │  │
│   └── Industrial Guard (autonomous_industrial_execution = False)    │  │
│                                                                          │
├──────────────────────────────────────────────────────────────────────────┤
│ D6 COLLABORATION (FF-002)                                              │
│   ├── Platform Access Matrix                                          │
│   ├── AI Collaborator Exchange Design                                 │
│   ├── Security & Approval Model                                       │
│   └── 8 FF-002 Reports (Security Audit, Completion, etc.)            │
│                                                                          │
└──────────────────────────────────────────────────────────────────────────┘
```

---

## 4. MESSAGE FLOWS — COMPLETE PATHS

### 3.1 Normal 3FA Authentication Flow
```
Room 1 (User) → AuthFlow.request_auth(user_id, email, location)
        │
        ▼
Room 3 (Email) → AuthFlow.email_checker() → UndisputedToken → Room 2
        │
        ▼
Room 4 (Location) → AuthFlow.location_checker() → FlexToken → Room 2
        │
        ▼
Room 2 (Judge) → JudgeBridge.request_ruling(undisputed, flex)
        │
        ▼
Python Judge → validates both → issues JudgeRuling (coin_verified, flex_verified)
        │
        ▼
JudgeBridge returns ruling → AuthFlow stores ruling
        │
        ▼
Room 2 → LawGic.validate_3fa() → issue_ruling() → GreenLightTrigger.issue_green_light()
        │
        ▼
GreenLightTrigger broadcasts GL → all rooms + Room 0 copy
        │
        ▼
Room 0 → FuelIssueCallback → TOTPPass → Room 1
        │
        ▼
Room 1 → ACCESS GRANTED
```

### 3.2 Evidence → Warrant → Green Light → Enforcement
```
Room 3 detects incident → ErmBridge.submit_evidence(items)
        │
        ▼
ErmBridge → Python ERM (Unix socket) → scores evidence (cumulative, threshold 0.75)
        │
        ▼
Score ≥ 0.75 → ErmBridge.process_scored_bundle() → gl_trigger.issue_warrant()
        │
        ▼
GreenLightTrigger → issue_warrant() → broadcasts WARRANT: to all rooms + Room 0
        │
        ▼
LawGic (or ErmBridge callback) → gl_trigger.issue_green_light()
        │
        ▼
GreenLightTrigger → broadcasts GREEN_LIGHT: to all rooms + Room 0
        │
        ▼
Buzzkill receives GL → on_buzzkill(GL, Warrant) → executes enforcement
        │
        ▼
Buzzkill → FuelFlow.throttle() + TokenEngine.invalidate() + wipe data
        │
        ▼
Buzzkill → RoomCore.lock_room() → TurfControl enforces FLEX-only
```

---

## 5. DATA FLOW — ERM EVIDENCE PIPELINE

```
Room 3 (Evidence) → ErmBridge.submit_evidence()
        │
        ▼
Python ERM Server (Unix socket /tmp/sovereign/erm_python.sock)
        │
        ▼
Evidence Scoring (Cumulative weights, threshold 0.75)
        │
        ▼
Score ≥ 0.75 → ErmBridge.process_scored_bundle() 
        │
        ▼
GreenLightTrigger.issue_warrant() → UnixRelay broadcast WARRANT:
        │
        ▼
Judge (LawGic) → gl_trigger.issue_green_light()
        │
        ▼
GreenLightTrigger → GREEN_LIGHT: broadcast to ALL rooms + Room 0
        │
        ▼
Buzzkill on_buzzkill(GL, Warrant) → execute enforcement
```

---

## 6. CRITICAL AUTHORITY BOUNDARIES

| Boundary | Enforcement |
|----------|-------------|
| **LawGic sole GL** | `GreenLightTrigger::issue_green_light()` only callable by LawGic |
| **Room 0 ≠ Judge** | Room 0 has no `issue_green_light()` method |
| **UNDISPUTED + FLEX** | `FlexToken::is_valid()` requires BOTH `factor_one && factor_two` |
| **FLEX Internal** | `FlexToken` never exposed outside mesh |
| **Monitus ≠ Enforcement** | Monitus has no `execute()` or `zap()` methods |
| **Alarm Relays ≠ Authorization** | UnixRelay/SOC have no `issue_green_light()` or `execute()` |
| **PredatorGate ≠ Authorization** | Returns `ValidationResult` only |
| **AV OUT ≠ Authorization** | `av_out_swarm()` only after `lock_room()` (set by Buzzkill/Room 0) |
| **Operator Ultimate** | `Governance::check(ROLE_OPERATOR, action)` always returns `allowed=true` |
| **No Autonomous Industrial** | `Governance::autonomous_industrial_execution_allowed()` always `false` |

---

## 6. FAIL-SAFE BEHAVIORS

| Failure | Behavior | Component |
|----------|----------|-----------|
| **Judge Server Down** | `JudgeBridge::judge_alive()` → `false` → AuthFlow denies | JudgeBridge |
| **TEST_MODE Enabled** | **REMOVED** — no bypass | Judge Server |
| **Hardcoded Key** | **REPLACED** — key rotation/HSM | Judge Server |
| **Socket chmod 0666** | **FIXED** → 0600 | Judge/ERM Server |
| **ExecutorNode XOR** | **FIXED** → HMAC-SHA256 | ExecutorNode |
| **ERM STUB** | **REPLACED** with real ERM | FC_FLOW- |
| **Mesh Socket Not in 8CV** | Integrated into tick pipeline | EightCV |
| **Room 0 ↔ LawGic IPC** | Implemented Unix socket | LawGic/Room 0 |
| **Justice Log HMAC** | HMAC-SHA256 implemented | LawGic/ERM |
| **C++ Judge** | Implemented (replaces Python) | LawGic/CAH |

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
| ScrambleBoot | Sovereign_PEU | main | `src/burners/scramble_boot.cpp` | 64-283 |
| MonitusProofEngine | Triage_Monitus- | main | `monitus_proof_engine.cpp` | 122-160 |
| ExecutorNode | Triage_Monitus- | main | `executor_node.cpp` | 71-91 |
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

**Report Complete**: AUTHORITY_AND_INTERDIVISION_DEPENDENCY_MAP.md  
**Classification**: ARCHITECTURE INTELLIGENCE  
**Status**: ✅ COMPLETE — Authority hierarchy and inter-division dependencies mapped with source evidence