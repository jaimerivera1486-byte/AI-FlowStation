# COMPONENT_IDENTITY_REGISTRY.md
## PEU-P4-000 — Component Identity Registry

**Mission:** PEU-P4-000 — Reconstruction Preservation & Authority Charter  
**Date:** 2026-12-05  
**Authority:** Founder — Juan Jaime Rivera Zamorano  

---

## 1. CANONICAL COMPONENT IDENTITY REGISTRY

### 1.1 Core Authority Components

| Canonical ID | Canonical Name | Existing Names | Branch | Source Location | Evidence Class | Confidence |
|--------------|----------------|----------------|--------|-----------------|----------------|------------|
| **AUTH-001** | **Sovereign Fuel** | Room 0, Apex, Sovereign Fuel | main | `src/daemon/sovereign_daemon.cpp` | IMPLEMENTED | HIGH |
| | | | rebrand | `src/sectors/s0_sovereign_fuel/` | IMPLEMENTED | HIGH |
| **AUTH-002** | **Logic Lock** | Room 1, 3FA-CRT, CypheReignTrigger | main | `src/rooms/room1_3fa_cert/` | IMPLEMENTED | HIGH |
| | | | rebrand | `src/sectors/s1_logic_lock/` | IMPLEMENTED | HIGH |
| **AUTH-003** | **LawGic** | Room 2, LawGic, 16_LawGic, Judge | main | `src/rooms/room2_lawgic/` | IMPLEMENTED | HIGH |
| | | | rebrand | `src/sectors/s2_evo_fuse/` | STUB | LOW |
| **AUTH-004** | **Vortex** | Room 3, Retribution Force | main | `src/rooms/room3_retribution/` | IMPLEMENTED | HIGH |
| | | | rebrand | `src/sectors/s3_vortex/` | STUB | LOW |
| **AUTH-005** | **Interceptor** | Room 4, AiZone Control | main | `src/rooms/room4_aizone/` | IMPLEMENTED | HIGH |
| | | | rebrand | `src/sectors/s4_interceptor/` | IMPLEMENTED | MEDIUM |
| **AUTH-006** | **AiZQuaD** | Room 5, SIT, Doom Squad | main | `src/rooms/room5_sit/` | IMPLEMENTED | HIGH |
| | | | rebrand | `src/sectors/s5_aizquad/` | IMPLEMENTED | MEDIUM |

### 1.2 Enforcement & Security Components

| Canonical ID | Canonical Name | Existing Names | Branch | Source Location | Evidence Class | Confidence |
|--------------|----------------|----------------|--------|-----------------|----------------|------------|
| **ENF-001** | **RRR — Rapid Reactive Response** | Buzzkill | main | `src/burners/buzzkill.cpp` | IMPLEMENTED | HIGH |
| | | | rebrand | `src/burners/buzzkill.cpp` | IMPLEMENTED | HIGH |
| **ENF-002** | **Tecuani Secure Flow Enforcer** | Predator Gate | main | `src/burners/predator_gate.cpp` | IMPLEMENTED | HIGH |
| | | | rebrand | `src/burners/predator_gate.cpp` | IMPLEMENTED | HIGH |
| **ENF-003** | **Boost Secure (Provisional)** | Black Seal | main | NOT FOUND | NOT IMPLEMENTED | N/A |
| | | | rebrand | NOT FOUND | NOT IMPLEMENTED | N/A |
| | | FC_FLOW | Censor PURGE mode | NAME ONLY | N/A |
| **ENF-004** | **Green Light Trigger** | Green Light Trigger | main | `src/integration/green_light_trigger.cpp` | IMPLEMENTED | HIGH |
| | | | rebrand | `src/integration/green_light_trigger.cpp` | IMPLEMENTED | HIGH |
| **ENF-005** | **ERM** | ERM | main | `src/burners/erm.cpp` | IMPLEMENTED | HIGH |
| | | | rebrand | `src/burners/erm.cpp` | IMPLEMENTED | HIGH |
| **ENF-006** | **ERM Bridge** | ERM Bridge | main | `src/integration/erm_bridge.cpp` | IMPLEMENTED NOT WIRED | MEDIUM |
| | | | rebrand | `src/integration/erm_bridge.cpp` | IMPLEMENTED NOT WIRED | MEDIUM |
| **ENF-007** | **Judge Bridge** | Judge Bridge | main | `src/auth/judge_bridge.cpp` | IMPLEMENTED NOT WIRED | MEDIUM |
| | | | rebrand | `src/auth/judge_bridge.cpp` | IMPLEMENTED NOT WIRED | MEDIUM |

### 1.3 Cryptographic & Token Components

| Canonical ID | Canonical Name | Existing Names | Branch | Source Location | Evidence Class | Confidence |
|--------------|----------------|----------------|--------|-----------------|----------------|------------|
| **CRY-001** | **TokenEngine** | TokenEngine | main | `src/burners/token.cpp` | IMPLEMENTED | HIGH |
| | | | rebrand | `src/burners/token.cpp` | IMPLEMENTED | HIGH |
| **CRY-002** | **Undisputed Coin** | Undisputed Coin | main | `src/burners/undisputed_coin.cpp` | IMPLEMENTED | HIGH |
| | | | rebrand | `src/burners/undisputed_coin.cpp` | IMPLEMENTED | HIGH |
| **CRY-003** | **Fuel Flow** | Fuel Flow | main | `src/burners/fuel_flow.cpp` | IMPLEMENTED | HIGH |
| | | | rebrand | `src/burners/fuel_flow.cpp` | IMPLEMENTED | HIGH |
| **CRY-004** | **Scramble Boot** | Scramble Boot | main | `src/burners/scramble_boot.cpp` | IMPLEMENTED | HIGH |
| | | | rebrand | `src/burners/scramble_boot.cpp` | IMPLEMENTED | HIGH |
| **CRY-005** | **RAM Wiper** | RAM Wiper | main | `src/burners/ram_wiper.cpp` | IMPLEMENTED | HIGH |
| | | | rebrand | `src/burners/ram_wiper.cpp` | IMPLEMENTED | HIGH |
| **CRY-006** | **Predator Gate** | Tecuani Secure Flow Enforcer | main | `src/burners/predator_gate.cpp` | IMPLEMENTED | HIGH |
| | | | rebrand | `src/burners/predator_gate.cpp` | IMPLEMENTED | HIGH |

### 1.4 Transport & Infrastructure

| Canonical ID | Canonical Name | Existing Names | Branch | Source Location | Evidence Class | Confidence |
|--------------|----------------|----------------|--------|-----------------|----------------|------------|
| **INF-001** | **Unix Relay** | Unix Relay | main | `src/relay/unix_relay.cpp` | IMPLEMENTED | HIGH |
| | | | rebrand | `src/relay/unix_relay.cpp` | IMPLEMENTED | HIGH |
| **INF-002** | **Mesh Socket (Enhanced)** | Mesh Socket | mesh/socket-layer | `include/mesh_socket.hpp` | IMPLEMENTED NOT INTEGRATED | MEDIUM |
| **INF-003** | **Mesh Crypto Primitives** | HKDF / NonceStore / Transfer Tokens | mesh/socket-layer | `include/mesh_kek.hpp`, `mesh_transfer_token.hpp` | IMPLEMENTED NOT INTEGRATED | MEDIUM |
| **INF-003** | **AV In / AV Out** | AV In / AV Out | main | `src/core/av_in.cpp`, `av_out.cpp` | STUB | LOW |
| | | | rebrand | `src/core/av_in.cpp`, `av_out.cpp` | STUB | LOW |

### 1.5 Triage Monitus Components

| Canonical ID | Canonical Name | Existing Names | Branch | Source Location | Evidence Class | Confidence |
|--------------|----------------|----------------|--------|-----------------|----------------|------------|
| **TRI-001** | **Monitus Proof Engine** | Monitus Proof Engine | Triage_Monitus- | `src/sectors/s0_monitus/monitus_proof_engine.cpp` | IMPLEMENTED | HIGH |
| **TRI-002** | **Executor Node** | Executor Node | Triage_Monitus- | `src/sectors/s5_executor/executor_node.cpp` | IMPLEMENTED | HIGH |
| **TRI-003** | **Crossover Node** | Crossover Node | Triage_Monitus- | `src/sectors/s3_crossover/crossover_node.cpp` | IMPLEMENTED | MEDIUM |
| **TRI-004** | **Lock Inspect — Flow Analyzer** | Dual Lock | Triage_Monitus- | ProofEngine + ExecutorNode | IMPLEMENTED WITH DEFECT | MEDIUM |

### 1.6 FC_FLOW Components (Division 4)

| Canonical ID | Canonical Name | Existing Names | Branch | Source Location | Evidence Class | Confidence |
|--------------|----------------|----------------|--------|-----------------|----------------|------------|
| **FC4-001** | **Censor** | Censor (4 variants) | FC_FLOW- | `core_engine/src/enforcement/censor.cpp` + variants | IMPLEMENTED (4 variants) | HIGH |
| **FC4-002** | **ERM Stub** | ERM Stub | FC_FLOW- | `core_engine/include/fc_flow/enforcement/erm_stub.hpp` | IMPLEMENTED (STUB) | HIGH |
| **FC4-003** | **S0-S6 Sectors** | S0-S6 Sectors | FC_FLOW- | `core_engine/include/fc_flow/sectors/s*.hpp` | ALL STUBS | LOW |
| **FC4-004** | **CrossBolt** | CrossBolt | FC_FLOW- | `core_engine/src/crypto/crossbolt.cpp` | STUB | LOW |
| **FC4-005** | **Black Seal** | Black Seal | FC_FLOW- | `core_engine/src/enforcement/blackseal.cpp` | STUB | LOW |
| **FC4-006** | **React** | React | FC_FLOW- | `core_engine/src/enforcement/react.cpp` | STUB | LOW |
| **FC4-007** | **Reflex** | Reflex | FC_FLOW- | `core_engine/src/enforcement/reflex.cpp` | STUB | LOW |

---

## 2. NAMING COLLISION REGISTRY

The following names have **multiple conflicting meanings** across divisions and branches:

| Name | Meaning 1 | Meaning 2 | Meaning 3 | Division(s) | Resolution Required |
|------|-----------|-----------|-----------|-------------|---------------------|
| **Evo Fuse** | D1 Rebrand: LawGic stub (58 lines) | D2: 8CV Hub / Figure-8 brain | D4: Judge stub (23 lines) | D1, D2, D4 | **RENAME ALL THREE** — Document each |
| **Room 2** | D1 Main: LawGic/Judge | D1 Rebrand: Evo Fuse stub | D2: Evo Fuse Hub | D3: Crossover | D4: Evo Fuse stub | D1, D2, D3, D4 | **DOCUMENT MAPPING** — 4 meanings |
| **Room 0** | D1: Apex/Sovereign Fuel | D2: SovereignFuel | D3: Monitus | D4: SovereignFuel | D1, D2, D3, D4 | **DOCUMENT MAPPING** |
| **Room 1** | D1: 3FA-CRT | D2: LogicLock (DELETED) | D3: Guardian (STUB) | D4: LogicLock | D1, D2, D3, D4 | **DOCUMENT MAPPING** |
| **Room 3** | D1: Retribution | D2: Pass Patrol (DELETED) | D3: Crossover | D4: Vortex | D1, D2, D3, D4 | **DOCUMENT MAPPING** |
| **Room 4** | D1: AiZone | D2: FlowControl (DELETED) | D3: Monitor (STUB) | D4: Interceptor | D1, D2, D3, D4 | **DOCUMENT MAPPING** |
| **Room 5** | D1: SIT Doom Squad | D2: AiZquad (DELETED) | D3: Executor | D4: AiZQuaD | D1, D2, D3, D4 | **DOCUMENT MAPPING** |
| **8CV** | D1: Counter only | D2: Figure-8 dual-loop | D3: 8CV timing | D4: STUB | D1, D2, D3, D4 | **RECONCILE** |
| **Black Seal** | Censor PURGE mode | FC_FLOW sector name | Proposed "Boost Secure" | FC_FLOW, Proposed | **DECIDE** — Component or name? |
| **Boost Secure** | Proposed identity for Black Seal | No implementation | | Proposed | **DO NOT FINALIZE** |

---

## 3. EVIDENCE CLASSIFICATION LEGEND

| Class | Definition |
|-------|------------|
| **IMPLEMENTED** | Meaningful behavior exists beyond stub (logic, algorithms, state machines) |
| **STUB** | Header/declaration only; no meaningful implementation |
| **IMPLEMENTED NOT WIRED** | Code compiles and links but no call path reaches it from entry point |
| **NOT IMPLEMENTED** | No source file exists |
| **NAME ONLY** | Name appears in strings/enums but no component |
| **DIVERGENT** | Same name/concept has materially different implementations across branches |
| **NOT FOUND** | No trace in any branch |

---

## 4. CONFIDENCE SCORING

| Score | Criteria |
|-------|----------|
| **HIGH** | Source exists, compiles, has meaningful implementation, traceable to tests or runtime |
| **MEDIUM** | Source exists, compiles, implementation exists but gaps in wiring/testing |
| **LOW** | Source exists but is stub, or only name found in strings/enums |
| **N/A** | Not applicable (no implementation exists) |

---

*Prepared by: PEU-P4-000 Architecture Agent*  
*Date: 2026-12-05*  
*Authority: Founder — Juan Jaime Rivera Zamorano*  
*File: `/root/FlowStation-CommandCenter/repos/AI-FlowStation/docs/missions/PEU-P4-000/COMPONENT_IDENTITY_REGISTRY.md`*