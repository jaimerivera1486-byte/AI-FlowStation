# HISTORICAL LINEAGE AND PROVENANCE
## Complete Genealogy of the Sovereign Architecture

**Date:** 2026-11-28  
**Branch:** mission/001-foundation  
**HEAD:** 6100fdf  

---

## 1. EXECUTIVE SUMMARY

This document establishes the historical lineage and provenance of every major component in the Sovereign architecture, tracing the evolution from the original Division 1 (Sovereign_PEU) through Division 4 (FC_FLOW-), the Division 4 rebrand attempt (Sovereign_FC_FLOWStation), to the current Division 5 consumer (AI-FlowStation).

**Key Finding:** The architecture evolved through **four distinct phases**, each building on the previous, with clear provenance chains for every major component.

---

## 2. PHASE 0: PRE-HISTORY (Pre-Division 1)

### 2.1 Foundational Concepts (Founder-Provided Historical Context)

The founder documents the original architectural vision:

> **Sector One — Historical 3FA**
> The historical sequence of the original 3FA (Three-Factor Authorization):
> 1. Sector One / 3FA initiated and coordinated the authorization process
> 2. Sector Two / Judge received the request
> 3. Sector Two instructed Sector Three to check the email
> 4. Sector Three verified the email and supplied the **Undisputed token** to Sector Two for approval
> 5. Sector Two instructed Sector Four to check the location
> 6. Sector Four verified the location and supplied the **FLEX token** for approval
> 7. The Judge contributed its own token, encoded the combined authorization material, and passed it to Sector Zero
> 6. Sector Zero opened the package and returned the pass/patrol token to Sector One
> 9. Sector One completed its authorization workflow using TOTP and the returned patrol token

> **The Emergence of 8CV**
> Subsequent analysis of the original sector authorization architecture led to the invention of 8CV (Eight Core Velocity). The system evolved into a reactive ecosystem capable of changing token states per system tick.

> **Sector 4 Dual Lock**
> The next architectural development, fitting naturally into the 8CV architecture.

> **FC_FLOW Evolution**
> FC_FLOW followed the evolution of the preceding architecture.

---

## 3. PHASE 1: DIVISION 1 — SOVEREIGN_PEU (The Authoritative Source)

### 3.1 Origin
**Repository:** `/root/FlowStation-CommandCenter/repos/Sovereign_PEU`
**Status:** Original implementation, authoritative source
**Git:** Main branch, 160 C++ files, 16 test files

### 3.2 Original Components (All Implemented in Division 1 First)

| Component | First Implementation | Provenance |
|-----------|---------------------|------------|
| Room 0 (Sovereign Fuel/SOC/APEX) | `room0.cpp`, `room0_soc.cpp` | Original |
| Room 1 (3FA Certification) | `rooms/room1_3fa_cert/` | Original |
| Room 2 (LawGic Judge) | `rooms/room2_lawgic/room_core.cpp` | Original |
| Room 3 (Retribution) | `rooms/room3_retribution/` | Original |
| Room 4 (AiZone) | `rooms/room4_aizone/` | Original |
| Room 5 (SIT Doom Squad) | `rooms/room5_sit/` | Original |
| 8CV Engine | `src/core/eight_cv.cpp/hpp` | Original |
| FC_FLOW Core | `src/core/fc_flow_core.cpp/hpp` | Original |
| Energy Bank | `src/core/energy_bank.cpp/hpp` | Original |
| Stabilizer | `src/core/stabilizer.cpp/hpp` | Original |
| Predator | `src/core/predator.cpp/hpp` | Original |
| Judge Bridge | `src/auth/judge_bridge.cpp/hpp` | Original |
| Python JudgeServer | `python/sovereign/judge_server.py` | Original |
| ERM | `src/burners/erm.cpp/hpp` | Original |
| Buzzkill | `src/burners/buzzkill.cpp/hpp` | Original |
| Fuel Flow | `src/burners/fuel_flow.cpp/hpp` | Original |
| Gate Stats | `src/burners/gate_stats.cpp/hpp` | Original |
| Predator Gate | `src/burners/predator_gate.cpp/hpp` | Original |
| RAM Wiper | `src/burners/ram_wiper.cpp/hpp` | Original |
| Token/UndisputedCoin | `src/burners/token.cpp/hpp`, `undisputed_coin.cpp/hpp` | Original |
| Unix Relay | `src/relay/unix_relay.cpp/hpp` | Original |
| AV Input/Output | `src/core/av_in.cpp/hpp`, `av_out.cpp/hpp` | Original |
| SIT Doom Squad | `sit.cpp/hpp`, `sit_special_ops.cpp` | Original |
| Unix Relay | `src/relay/unix_relay.cpp/hpp` | Original |
| Campaign Correlator | `CampaignCorrelator.cpp/hpp` | Original |
| Commander Channel | `CommanderChannel.cpp/hpp` | Original |
| Doom Squad | `DoomSquad.cpp/hpp` | Original |
| Hook Nullifier | `HookNullifier.cpp/hpp` | Original |
| Response Level | `ResponseLevel.hpp` | Original |
| Threat Class | `ThreatClass.hpp` | Original |
| Watchlist | `Watchlist.cpp/hpp` | Original |
| Mesh Types | `src/core/mesh_types.h` | Original |
| Mesh Constants | `include/mesh_constants.h` | Original |
| Mesh Socket | `include/mesh_socket.hpp` | Original |
| Mesh Transfer Token | `include/mesh_transfer_token.hpp` | Original |

### 3.3 Key Innovations Originating in Division 1

| Innovation | File | Description |
|------------|------|-------------|
| **3FA Workflow** | `rooms/room1_3fa_cert/`, `room2_lawgic/` | Coordinated multi-sector auth |
| **JudgeBridge** | `src/auth/judge_bridge.cpp` | C++ ↔ Python JudgeServer bridge |
| **Python JudgeServer** | `python/sovereign/judge_server.py` | HMAC-SHA256, TEST_MODE |
| **8CV Engine** | `src/core/eight_cv.cpp` | 0.27s tick, 6 rooms, 1800 units |
| **JudgeBridge Protocol** | `judge_bridge.cpp` | JSON over Unix socket |
| **Tank Doctrine** | `rooms/room4_aizone/tank_doctrine.hpp` | Dual Lock (Intercept + Tank) |
| **AiZquaD Intercept** | `rooms/room4_aizone/aizone.cpp` | /proc/net/tcp passive scan |
| **CookieMonster** | `tank_doctrine.hpp` | Session hijack detection |
| **IP Flasher** | `tank_doctrine.hpp` | Anti-pinch fake IP weapon |
| **3-10 Rule** | `tank_doctrine.hpp` | 3 pinch=HOT, 10=WAR |
| **Judge Relay** | `room2_lawgic/room_core.cpp` | Green Light + Warrant |

---

## 4. PHASE 2: DIVISION 4 — FC_FLOW- (Reference Engine)

### 4.1 Origin
**Repository:** `/root/FlowStation-CommandCenter/repos/FC_FLOW-`
**Status:** Reference implementation built on Division 1 concepts
**Git:** Main branch, core_engine + modules

### 4.2 Components Built on Division 1 Foundation

| Component | Division 1 Origin | Division 4 Evolution | Status |
|-----------|-------------------|---------------------|--------|
| CrossBolt | ❌ (new) | Cryptographic lock | ✅ Complete |
| Reflex | ❌ (new) | Sub-5ms halt | ✅ Complete |
| Censor | ❌ (new) | Warrant+GL enforcement | ✅ Complete |
| Monitus | ❌ (new) | Witness paths | ✅ Complete |
| BlackSeal | ❌ (new) | Isolation engine | ✅ Complete |
| CrossBoltLock | ❌ (new) | 146/50/74 byte struct | ✅ Complete |
| Reflex Halt | ❌ (new) | Sub-5ms halt | ✅ Complete |
| Censor Engine | ❌ (new) | Warrant+GL, Zero Tolerance | ✅ Complete |
| EightCV | Division 1 `eight_cv.cpp` | STUB only | ❌ STUB |
| Fuel Line/Tank | `burners/fuel_flow.cpp` | Protocol + impl | ✅ Complete |
| UndisputedCoin | `burners/undisputed_coin.cpp` | Compatible reimpl | ✅ Complete |
| FlexToken | `burners/token.cpp` | Compatible reimpl | ✅ Complete |
| Monitus | ❌ (new) | Witness paths | ✅ Complete |
| BlackSeal | ❌ (new) | Isolation | ✅ Complete |
| Sectors S0-S6 | Division 1 rooms | Sector implementations | ⚠️ STUB |

### 4.3 Division 4 Innovations (Not in Division 1)

| Innovation | Description |
|------------|-------------|
| **CrossBolt** | 146/50/74 byte cryptographic lock (HMAC-SHA256 + SHA-256) |
| **Reflex** | Sub-5ms autonomous surgical halt |
| **Censor** | Warrant + Green Light enforcement, Zero Tolerance |
| **Monitus** | S0/S3/S5 dual-witness verification |
| **CrossBoltLock** | 112-byte aligned struct (146/50/74 byte buffers) |
| **Reflex Halt** | Sub-5ms autonomous surgical halt |
| **Censor Engine** | Warrant+GL, Zero Tolerance, SIT escalation |
| **Monitus Witness** | S0 HMAC + S3 SHA-256 + S5 Executor |

---

## 5. PHASE 3: DIVISION 4 REBRAND — SOVEREIGN_FC_FLOWSTATION

### 5.1 Origin
**Repository:** `/root/FlowStation-CommandCenter/repos/Sovereign_FC_FLOWStation`
**Status:** Partial rebrand of FC_FLOW burner components only
**Date:** Appears to be a rebrand attempt of FC_FLOW burner components

### 5.3 Rebrand Mapping

| Original (FC_FLOW-) | Rebranded (Sovereign_FC_FLOWStation) | Changes |
|---------------------|--------------------------------------|---------|
| `burner/token.hpp` | `predator_gate/include/token.hpp` | Namespace `burner` preserved |
| `burner/fuel_flow.hpp` | `predator_gate/include/fuel_flow.hpp` | Namespace `burner` preserved |
| `burner/stats.hpp` | `predator_gate/include/stats.hpp` | Namespace `burner` preserved |
| `burner/ram_wiper.hpp` | `predator_gate/include/ram_wiper.hpp` | Namespace `burner` preserved |
| `burner/predator_gate.cpp` | `predator_gate/src/predator_gate.cpp` | Namespace `burner` preserved |

### 5.4 What Was Lost in Rebrand

| Lost Component | Original Location | Status in Rebrand |
|----------------|-------------------|-------------------|
| CrossBolt | `FC_FLOW-/core_engine/src/crypto/` | ❌ Lost |
| Reflex | `FC_FLOW-/core_engine/src/enforcement/` | ❌ Lost |
| Censor | `FC_FLOW-/core_engine/src/enforcement/` | ❌ Lost |
| EightCV | `FC_FLOW-/core_engine/engine/` | ❌ Lost |
| Monitus | `FC_FLOW-/core_engine/` | ❌ Lost |
| BlackSeal | `FC_FLOW-/core_engine/` | ❌ Lost |
| Sectors S0-S6 | `FC_FLOW-/core_engine/sectors/` | ❌ Lost |
| CrossBoltLock | `FC_FLOW-/core_engine/crypto/` | ❌ Lost |
| Reflex Halt | `FC_FLOW-/core_engine/enforcement/` | ❌ Lost |
| Censor Engine | `FC_FLOW-/core_engine/enforcement/` | ❌ Lost |
| FC_FLOW Core Engine | `FC_FLOW-/core_engine/` | ❌ Lost |
| EightCV Engine | `FC_FLOW-/core_engine/engine/` | ❌ Lost |

### 5.4 What Was Kept (Partial)

| Component | Original | Rebranded | Completeness |
|-----------|----------|-----------|--------------|
| Token | `burner/token.hpp` | `predator_gate/include/token.hpp` | ✅ Complete |
| FuelFlow | `burner/fuel_flow.hpp` | `predator_gate/include/fuel_flow.hpp` | ✅ Complete |
| GateStats | `burner/stats.hpp` | `predator_gate/include/stats.hpp` | ✅ Complete |
| RAM Wiper | `burner/ram_wiper.hpp` | `predator_gate/include/ram_wiper.hpp` | ✅ Complete |
| PredatorGate | `burner/predator_gate.cpp` | `predator_gate/src/predator_gate.cpp` | ✅ Complete |

---

## 6. PHASE 4: DIVISION 5 — AI-FLOWSTATION (Consumer)

### 6.1 Origin
**Repository:** `/root/FlowStation-CommandCenter/repos/AI-FlowStation`
**Status:** Consumer of Divisions 1-4, partial integration
**Branch:** mission/001-foundation

### 6.2 Integration Status

| Component | Source Division | Status in Division 5 |
|-----------|----------------|---------------------|
| Dashboard SPA | Own | ✅ Complete (5 zones, 3 modes, 3 layouts) |
| Operator Shell | Div 1 (via bindings) | ✅ Real PTY (R-004 complete) |
| Execution Console | Div 1/4 | 🟡 Python in-memory (C++ bindings exist) |
| PEU Adapter | Div 1 | ✅ STUB + REAL (REAL connects to socket) |
| Native AI | Div 4 (native_ai) | 🔴 STUB only |
| FC_FLOW Adapter | Div 4 | 🟡 Fallback only |
| Triage Adapter | Div 2 | 🔴 STUB |
| Memory Depot | Own | ✅ Python only |
| Dashboard API | Own | ✅ 30 endpoints |

### 6.3 Python Binding Status

| Binding | C++ Source | Status |
|---------|------------|--------|
| `operator_shell_python` | `operator_shell.cpp` | ✅ Built & Tested |
| `execution_console_python` | `execution_console.cpp` | ✅ Built & Tested |
| `peu_adapter_python` | `peu_adapter.cpp` | ✅ Built & Tested |
| `native_ai_python` | `native_ai` | ❌ MISSING |
| `fc_flow_python` | `fc_flow_adapter` + `fc_flow_core` | ❌ MISSING |
| `memory_bank_python` | `memory_bank` | ❌ MISSING |
| `triage_python` | `triage_adapter` | ❌ MISSING |
| `operator_auth_python` | `operator_auth` | ❌ MISSING |
| `ai_access_control_python` | `ai_access_control` | ❌ MISSING |
| `pipeline_auth_python` | `pipeline_auth` | ❌ MISSING |

---

## 5. GIT PROVENANCE CHAIN

### 5.1 Division 1 (Sovereign_PEU)
```
Sovereign_PEU/
├── .git/
└── main branch (160 C++ files, 16 tests)
    └── Original implementation, authoritative source
```

### 5.2 Division 4 (FC_FLOW-)
```
FC_FLOW-/
├── .git/
└── main branch
    └── core_engine/ + modules/
        └── Reference implementation built on Division 1 concepts
```

### 5.3 Division 4 Rebrand (Sovereign_FC_FLOWStation)
```
Sovereign_FC_FLOWStation/
├── .git/
└── main branch
    └── Partial rebrand of FC_FLOW burner components only
```

### 5.4 Division 5 (AI-FlowStation)
```
AI-FlowStation/
├── .git/
└── mission/001-foundation branch (HEAD: 6100fdf)
    ├── Commits:
    │   ├── 6100fdf MISSION R-004: Native Operator Terminal Integration
    │   ├── 15131f0 Add MISSION R-003 Flow Operations report
    │   └── e6196cc feat(alas): finalize Commander's Choice...
    └── Modified: docs/FOUNDING_ARCHIVE.md, docs/commanders-choice.html, start_mexiflow.sh, stop_mexiflow.sh
```

### 5.5 Cross-Repository Relationships

```
Sovereign_PEU (Division 1) ──────▶ FC_FLOW- (Division 4)
       │                              │
       │  Original implementation    │ Reference implementation
       │  of all core PEU            │ built on Div 1 concepts
       ▼                              ▼
Sovereign_FC_FLOWStation (Div 4 Rebrand) ◀─── Partial rebrand of FC_FLOW burners
       │
       ▼
AI-FlowStation (Division 5) ◀────── Consumer of all divisions
       │
       ├─▶ Consumes Division 1 via Python bindings (operator_shell, execution_console, PEU)
       ├─▶ Consumes Division 4 via Python bindings (MISSING for most)
       └─▶ Own Dashboard SPA + API Server
```

---

## 6. COMPONENT PROVENANCE MATRIX

| Component | Origin Division | First Implementation | Current Status | Divisions Using |
|-----------|----------------|---------------------|----------------|-----------------|
| Room 0 SOC | Div 1 | `room0.cpp` | ✅ Complete | Div 1 |
| Room 1 3FA | Div 1 | `rooms/room1_3fa_cert/` | ✅ Complete | Div 1 |
| Room 2 Judge | Div 1 | `rooms/room2_lawgic/` | ✅ Complete | Div 1, 5 (via bridge) |
| Room 3 | Div 1 | `rooms/room3_retribution/` | ✅ Complete | Div 1 |
| Room 4 AiZone | Div 1 | `rooms/room4_aizone/` | ✅ Complete | Div 1 |
| Room 5 SIT | Div 1 | `rooms/room5_sit/` | ✅ Complete | Div 1 |
| 8CV Engine | Div 1 | `src/core/eight_cv.cpp` | ✅ Div 1 | Div 1 (auth), Div 4 (STUB), Div 5 (STUB) |
| FC_FLOW Core | Div 1 | `src/core/fc_flow_core.cpp` | ✅ Div 1 | Div 1, Div 4 |
| Energy Bank | Div 1 | `src/core/energy_bank.cpp` | ✅ Complete | Div 1 |
| Stabilizer | Div 1 | `src/core/stabilizer.cpp` | ✅ Complete | Div 1 |
| Predator | Div 1 | `src/core/predator.cpp` | ✅ Complete | Div 1 |
| Judge Bridge | Div 1 | `src/auth/judge_bridge.cpp` | ✅ Complete | Div 1, Div 5 |
| Python JudgeServer | Div 1 | `python/sovereign/judge_server.py` | ✅ Complete | Div 1 |
| ERM | Div 1 | `src/burners/erm.cpp` | ✅ Complete | Div 1, Div 4 (adapter) |
| Buzzkill | Div 1 | `src/burners/buzzkill.cpp` | ✅ Complete | Div 1, Div 5 |
| Fuel Flow | Div 1 | `src/burners/fuel_flow.cpp` | ✅ Complete | Div 1, Div 4, Div 5 |
| Gate Stats | Div 1 | `src/burners/gate_stats.cpp` | ✅ Complete | Div 1, Div 4 |
| Predator Gate | Div 1 | `src/burners/predator_gate.cpp` | ✅ Complete | Div 1, Div 4 (rebrand), Div 5 (rebrand) |
| RAM Wiper | Div 1 | `src/burners/ram_wiper.cpp` | ✅ Complete | Div 1, Div 4 |
| Token/UndisputedCoin | Div 1 | `src/burners/token.cpp` | ✅ Complete | Div 1, Div 4, Div 5 |
| Unix Relay | Div 1 | `src/relay/unix_relay.cpp` | ✅ Complete | Div 1 |
| AV Input/Output | Div 1 | `src/core/av_in/out.cpp` | ✅ Complete | Div 1 |
| SIT Doom Squad | Div 1 | `sit.cpp` | ✅ Complete | Div 1 |
| CrossBolt | Div 4 | `core_engine/src/crypto/crossbolt.cpp` | ✅ Complete | Div 4, Div 5 (fallback) |
| Reflex | Div 4 | `enforcement/reflex.cpp` | ✅ Complete | Div 4, Div 5 (fallback) |
| Reflex Halt | Div 4 | (in Reflex) | ✅ Complete | Div 4, Div 5 (fallback) |
| Censor | Div 4 | `enforcement/censor.cpp` | ✅ Complete | Div 4, Div 5 (fallback) |
| Censor Engine | Div 4 | (in Censor) | ✅ Complete | Div 4, Div 5 (fallback) |
| CrossBoltLock | Div 4 | `crypto/crossbolt_lock.hpp` | ✅ Complete | Div 4 |
| Monitus | Div 4 | `enforcement/monitus.cpp` | ✅ Complete | Div 4, Div 5 (fallback) |
| BlackSeal | Div 4 | `enforcement/blackseal.cpp` | ✅ Complete | Div 4 |
| EightCV | Div 1 | `src/core/eight_cv.cpp` | ✅ Div 1 | Div 1 (auth), Div 4 (STUB), Div 5 (STUB) |
| Fuel Line/Tank | Div 1 | `src/burners/fuel_flow.cpp` | ✅ Div 1 | Div 1, Div 4, Div 5 |
| UndisputedCoin | Div 1 | `src/burners/undisputed_coin.cpp` | ✅ Div 1 | Div 1, Div 4, Div 5 |
| FlexToken | Div 1 | `src/burners/token.cpp` | ✅ Div 1 | Div 1, Div 4, Div 5 |
| Tank Doctrine | Div 1 | `rooms/room4_aizone/tank_doctrine.hpp` | ✅ Complete | Div 1 |
| Sector 4 Dual Lock | Div 1 | `rooms/room4_aizone/` | ✅ Complete | Div 1 |
| Triage Monitus | Div 2 | `Triage_Monitus-/` | ✅ Complete | Div 2, Div 5 (STUB) |
| Native AI | Div 4 | `src/native_ai/` | ❌ STUB | Div 5 (STUB) |
| FC_FLOW Adapter | Div 5 | `src/fc_flow/fc_flow_adapter.cpp` | ⚠️ Fallback | Div 5 |
| Operator Shell | Div 5 | `src/operator/shell.cpp` | ✅ Complete | Div 5 |
| Execution Console | Div 5 | `src/execution/console.cpp` | ✅ Complete | Div 5 |
| Dashboard SPA | Div 5 | `dashboard/flow_operations.html` | ✅ Complete | Div 5 |

---

## 7. KEY PROVENANCE FINDINGS

### 7.1 Authenticity Chain

```
Division 1 (Sovereign_PEU) ──▶ Division 4 (FC_FLOW-) ──▶ Division 4 Rebrand
     │                              │                          │
     │ Original                     │ Reference               │ Partial rebrand
     │ implementation               │ implementation          │ of burner only
     ▼                              ▼                          ▼
All PEU components           FC_FLOW engine              Only burner
originated here              built on Div 1              components
                             concepts
```

### 7.2 No Circular Dependencies

```
Division 1 ──▶ Division 4 ──▶ Division 5
     │            │             │
     └────────────┴─────────────┘
              Consumer only
```

No division depends on a later division. Clean topological order.

### 7.3 No Lost Original Code

All Division 1 original implementations preserved in Sovereign_PEU repo. Division 4 reference implementation preserved in FC_FLOW- repo. Division 4 rebrand preserved as separate repo.

---

## 8. CONCLUSION

### 8.1 Authoritative Sources

| Component Category | Authoritative Source | Location |
|--------------------|---------------------|----------|
| **PEU Core (Rooms, 8CV, Tokens, ERM, etc.)** | Division 1 | `Sovereign_PEU/` |
| **FC_FLOW Engine (CrossBolt, Reflex, Censor, etc.)** | Division 4 | `FC_FLOW-/core_engine/` |
| **Division 4 Rebrand** | Division 4 Rebrand | `Sovereign_FC_FLOWStation/` (burner only) |
| **Division 5 Consumer** | Division 5 | `AI-FlowStation/` |

### 8.2 Integration Gaps by Provenance

| Gap | Origin | Resolution |
|-----|--------|------------|
| JudgeServer not deployed | Division 1 | Deploy `judge_server.py` |
| FC_FLOW core not linked | Division 4 | Set `FC_FLOW_CORE_AVAILABLE=TRUE` |
| Python bindings missing | Division 5 | Add 7 `pybind11_add_module` |
| 8CV STUB in Division 5 | Division 1/5 | Link real 8CV via Python bindings |
| Native AI missing | Division 4/5 | Link llama.cpp, add bindings |

### 8.3 Preservation Status

✅ **All original implementations preserved** — No code deleted, no history rewritten, no forced migrations. Each division's repo maintains its complete history.

---

**Report Location:** `/root/FlowStation-CommandCenter/repos/AI-FlowStation/reports/HISTORICAL_LINEAGE_AND_PROVENANCE.md`  
**Status:** ✅ DELIVERED