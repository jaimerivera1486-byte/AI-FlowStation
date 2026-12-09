# PEU_CANONICAL_IDENTITY_MATRIX.md
## Phase 3 — Canonical Identity Matrix

**Mission:** PEU-P3-AIR-001 — Sovereign PEU Architecture Identity & Functional Reconciliation  
**Date:** 2026-12-05  
**Authority:** Founder — Juan Jaime Rivera Zamorano  

---

## 1. CANONICAL IDENTITY REGISTRY

This matrix establishes the canonical identity for each architectural component, mapping existing implementations to proposed identities with evidence classification.

### 1.1 Core Authority Components

| Canonical ID | Existing Name(s) | Proposed Identity | Branch | Source Location | Evidence Class | Confidence |
|--------------|------------------|-------------------|--------|-----------------|----------------|------------|
| **AUTH-001** | Room Zero, Apex, Sovereign Fuel (split) | **Sovereign Fuel** | main | `src/daemon/sovereign_daemon.cpp` | IMPLEMENTED | HIGH |
| | | | rebrand | `src/sectors/s0_sovereign_fuel/sovereign_fuel.cpp`, `soc_panel.cpp` | IMPLEMENTED | HIGH |
| **AUTH-002** | Room 1, 3FA-CRT, CypheReignTrigger | **Logic Lock** | main | `src/rooms/room1_3fa_cert/` | IMPLEMENTED | HIGH |
| | | | rebrand | `src/sectors/s1_logic_lock/logic_lock.cpp` | IMPLEMENTED | HIGH |
| **AUTH-003** | Room 2, LawGic, 16_LawGic, Judge | **LawGic (Canonical)** / **Evo Fuse (Rebrand)** | main | `src/rooms/room2_lawgic/` | IMPLEMENTED | HIGH |
| | | | rebrand | `src/sectors/s2_evo_fuse/evo_fuse.cpp` | STUB | LOW |
| **AUTH-004** | Room 3, Retribution Force | **Vortex (Rebrand)** / **Retribution (Main)** | main | `src/rooms/room3_retribution/` | IMPLEMENTED | HIGH |
| | | | rebrand | `src/sectors/s3_vortex/vortex.cpp` | STUB | LOW |
| **AUTH-005** | Room 4, AiZone Control | **Interceptor (Rebrand)** / **AiZone (Main)** | main | `src/rooms/room4_aizone/` | IMPLEMENTED | HIGH |
| | | | rebrand | `src/sectors/s4_interceptor/interceptor.cpp` | IMPLEMENTED | MEDIUM |
| **AUTH-006** | Room 5, SIT, Doom Squad | **AiZQuaD (Rebrand)** / **SIT (Main)** | main | `src/rooms/room5_sit/` | IMPLEMENTED | HIGH |
| | | | rebrand | `src/sectors/s5_aizquad/aizquad.cpp` | IMPLEMENTED | MEDIUM |

### 1.2 Enforcement & Security Components

| Canonical ID | Existing Name(s) | Proposed Identity | Branch | Source Location | Evidence Class | Confidence |
|--------------|------------------|-------------------|--------|-----------------|----------------|------------|
| **ENF-001** | Buzzkill | **RRR — Rapid Reactive Response** | main | `src/burners/buzzkill.cpp` | IMPLEMENTED | HIGH |
| | | | rebrand | `src/burners/buzzkill.cpp` | IMPLEMENTED | HIGH |
| **ENF-002** | Predator Gate | **Tecuani Secure Flow Enforcer** | main | `src/burners/predator_gate.cpp` | IMPLEMENTED | HIGH |
| | | | rebrand | `src/burners/predator_gate.cpp` | IMPLEMENTED | HIGH |
| **ENF-003** | Black Seal | **Boost Secure (Provisional)** | main | NOT FOUND | NOT IMPLEMENTED | N/A |
| | | | rebrand | NOT FOUND | NOT IMPLEMENTED | N/A |
| | | FC_FLOW | Censor mode "PURGE" | NAME ONLY | N/A |
| **ENF-004** | Green Light Trigger | Green Light Trigger (Canonical) | main | `src/integration/green_light_trigger.cpp` | IMPLEMENTED | HIGH |
| | | | rebrand | `src/integration/green_light_trigger.cpp` | IMPLEMENTED | HIGH |
| **ENF-005** | ERM | ERM (Canonical) | main | `src/burners/erm.cpp` | IMPLEMENTED | HIGH |
| | | | rebrand | `src/burners/erm.cpp` | IMPLEMENTED | HIGH |
| **ENF-006** | ERM Bridge | ERM Bridge (Canonical) | main | `src/integration/erm_bridge.cpp` | IMPLEMENTED NOT WIRED | MEDIUM |
| | | | rebrand | `src/integration/erm_bridge.cpp` | IMPLEMENTED NOT WIRED | MEDIUM |
| **ENF-007** | Judge Bridge | Judge Bridge (Canonical) | main | `src/auth/judge_bridge.cpp` | IMPLEMENTED NOT WIRED | MEDIUM |
| | | | rebrand | `src/auth/judge_bridge.cpp` | IMPLEMENTED NOT WIRED | MEDIUM |

### 1.3 Cryptographic & Token Components

| Canonical ID | Existing Name(s) | Proposed Identity | Branch | Source Location | Evidence Class | Confidence |
|--------------|------------------|-------------------|--------|-----------------|----------------|------------|
| **CRY-001** | TokenEngine | TokenEngine (Canonical) | main | `src/burners/token.cpp` | IMPLEMENTED | HIGH |
| | | | rebrand | `src/burners/token.cpp` | IMPLEMENTED | HIGH |
| **CRY-002** | Undisputed Coin | Undisputed Coin (Canonical) | main | `src/burners/undisputed_coin.cpp` | IMPLEMENTED | HIGH |
| | | | rebrand | `src/burners/undisputed_coin.cpp` | IMPLEMENTED | HIGH |
| **CRY-003** | Fuel Flow | Fuel Flow (Canonical) | main | `src/burners/fuel_flow.cpp` | IMPLEMENTED | HIGH |
| | | | rebrand | `src/burners/fuel_flow.cpp` | IMPLEMENTED | HIGH |
| **CRY-004** | Scramble Boot | Scramble Boot (Canonical) | main | `src/burners/scramble_boot.cpp` | IMPLEMENTED | HIGH |
| | | | rebrand | `src/burners/scramble_boot.cpp` | IMPLEMENTED | HIGH |
| **CRY-005** | RAM Wiper | RAM Wiper (Canonical) | main | `src/burners/ram_wiper.cpp` | IMPLEMENTED | HIGH |
| | | | rebrand | `src/burners/ram_wiper.cpp` | IMPLEMENTED | HIGH |
| **CRY-006** | Predator Gate | Tecuani Secure Flow Enforcer | main | `src/burners/predator_gate.cpp` | IMPLEMENTED | HIGH |
| | | | rebrand | `src/burners/predator_gate.cpp` | IMPLEMENTED | HIGH |

### 1.4 Transport & Infrastructure

| Canonical ID | Existing Name(s) | Proposed Identity | Branch | Source Location | Evidence Class | Confidence |
|--------------|------------------|-------------------|--------|-----------------|----------------|------------|
| **INF-001** | Unix Relay | Unix Relay (Canonical) | main | `src/relay/unix_relay.cpp` | IMPLEMENTED | HIGH |
| | | | rebrand | `src/relay/unix_relay.cpp` | IMPLEMENTED | HIGH |
| **INF-002** | War Mode | War Mode (Canonical) | main | `src/relay/war_mode.cpp` | IMPLEMENTED | HIGH |
| | | | rebrand | `src/relay/war_mode.cpp` | IMPLEMENTED | HIGH |
| **INF-003** | Mesh Socket (Enhanced) | Mesh Socket (Enhanced) | mesh/socket-layer | `include/mesh_socket.hpp` | IMPLEMENTED NOT INTEGRATED | MEDIUM |
| **INF-004** | HKDF / NonceStore / Transfer Tokens | Mesh Crypto Primitives | mesh/socket-layer | `include/mesh_kek.hpp`, `mesh_transfer_token.hpp` | IMPLEMENTED NOT INTEGRATED | MEDIUM |
| **INF-005** | AV In / AV Out | AV In / AV Out (Canonical) | main | `src/core/av_in.cpp` (0 bytes) | STUB | LOW |
| | | | rebrand | `src/core/av_in.cpp` (0 bytes) | STUB | LOW |

### 1.5 Triage Monitus Components

| Canonical ID | Existing Name(s) | Proposed Identity | Branch | Source Location | Evidence Class | Confidence |
|--------------|------------------|-------------------|--------|-----------------|----------------|------------|
| **TRI-001** | Monitus Proof Engine | Monitus Proof Engine (Canonical) | Triage_Monitus | `src/sectors/s0_monitus/monitus_proof_engine.cpp` | IMPLEMENTED | HIGH |
| **TRI-002** | Executor Node | Executor Node (Canonical) | Triage_Monitus | `src/sectors/s5_executor/executor_node.cpp` | IMPLEMENTED | HIGH |
| **TRI-003** | Crossover Node | Crossover Node (Canonical) | Triage_Monitus | `src/sectors/s3_crossover/crossover_node.cpp` | IMPLEMENTED | MEDIUM |
| **TRI-004** | Dual Lock | Lock Inspect — Flow Analyzer | Triage_Monitus | ProofEngine + ExecutorNode | IMPLEMENTED WITH DEFECT | MEDIUM |

### 1.6 FC_FLOW Components (Division 4)

| Canonical ID | Existing Name(s) | Proposed Identity | Branch | Source Location | Evidence Class | Confidence |
|--------------|------------------|-------------------|--------|-----------------|----------------|------------|
| **FC4-001** | Censor (4 variants) | Censor (Canonical) | FC_FLOW | `core_engine/src/enforcement/censor.cpp` + variants | IMPLEMENTED (4 variants) | HIGH |
| **FC4-002** | ERM Stub | ERM Stub (Canonical) | FC_FLOW | `core_engine/include/fc_flow/enforcement/erm_stub.hpp` | IMPLEMENTED (STUB) | HIGH |
| **FC4-003** | S0-S6 Sectors | S0-S6 Sectors (Canonical) | FC_FLOW | `core_engine/include/fc_flow/sectors/s*.hpp` | ALL STUBS | LOW |
| **FC4-004** | CrossBolt | CrossBolt (Canonical) | FC_FLOW | `core_engine/src/crypto/crossbolt.cpp` | STUB | LOW |
| **FC4-005** | Black Seal | Black Seal (Canonical) | FC_FLOW | `core_engine/src/enforcement/blackseal.cpp` | STUB | LOW |
| **FC4-006** | React | React (Canonical) | FC_FLOW | `core_engine/src/enforcement/react.cpp` | STUB | LOW |
| **FC4-007** | Reflex | Reflex (Canonical) | FC_FLOW | `core_engine/src/enforcement/reflex.cpp` | STUB | LOW |

---

## 2. NAMING COLLISION REGISTRY

The following names have **multiple conflicting meanings** across divisions and branches:

| Name | Meaning 1 | Meaning 2 | Meaning 3 | Divisions | Resolution Required |
|------|-----------|-----------|-----------|-----------|---------------------|
| **Evo Fuse** | D1 rebrand: LawGic stub (93 lines) | D2: 8CV Hub (Figure-8 brain) | D4: Judge stub (23 lines) | D1, D2, D4 | **RENAME ALL THREE** — Document each |
| **Room 2** | D1 main: LawGic/Judge | D1 rebrand: Evo Fuse stub | D2: Evo Fuse Hub (8CV) | D3: Crossover | D4: Evo Fuse stub | D1, D2, D3, D4 | **DOCUMENT MAPPING** — 4 meanings |
| **Room 0** | D1: Apex/Sovereign Fuel | D2: SovereignFuel | D3: Monitus | D4: SovereignFuel | D1, D2, D3, D4 | **DOCUMENT MAPPING** |
| **Room 1** | D1: 3FA-CRT | D2: LogicLock (DELETED) | D3: Guardian (STUB) | D4: LogicLock | D1, D2, D3, D4 | **DOCUMENT MAPPING** |
| **Room 3** | D1: Retribution | D2: Pass Patrol (DELETED) | D3: Crossover | D4: Vortex | D1, D2, D3, D4 | **DOCUMENT MAPPING** |
| **Room 4** | D1: AiZone | D2: FlowControl (DELETED) | D3: Monitor (STUB) | D4: Interceptor | D1, D2, D3, D4 | **DOCUMENT MAPPING** |
| **Room 5** | D1: SIT Doom Squad | D2: AiZquad (DELETED) | D3: Executor | D4: AiZQuaD | D1, D2, D3, D4 | **DOCUMENT MAPPING** |
| **8CV** | D1: Counter only | D2: Figure-8 dual-loop | D3: 8CV timing | D4: STUB | D1, D2, D3, D4 | **RECONCILE** |
| **Black Seal** | Censor mode "PURGE" | FC_FLOW sector name | Proposed "Boost Secure" | FC_FLOW, Proposed | **DECIDE** — Component or name? |
| **Boost Secure** | Proposed identity for Black Seal | No implementation | | Proposed | **DO NOT FINALIZE** |

---

## 3. ROOM/SECTOR MAPPING MATRIX

| Canonical Sector | Main Branch (Room) | Rebrand Branch (Sector) | Triage Monitus | FC_FLOW | Implementation Status |
|------------------|-------------------|-------------------------|----------------|---------|----------------------|
| **S0** | Room 0 (implicit in daemon) | S0 `sovereign_fuel` + `soc_panel` | S0 Monitus | S0 SovereignFuel | D1: Implicit; Rebrand: Explicit; D3/D4: Stubs |
| **S1** | Room 1 (3FA-CRT) | S1 `logic_lock` | S1 Guardian (STUB) | S1 LogicLock | D1/Rebrand: Complete; D3/D4: Stubs |
| **S2** | Room 2 LawGic (38KB) | S2 `evo_fuse` (STUB 1.5KB) | S2 Crossover | S2 EvoFuse (STUB) | **DIVERGENT** — Main complete, others stubs |
| **S3** | Room 3 Retribution (37KB) | S3 `vortex` (STUB 527B) | S3 Crossover | S3 Vortex (STUB) | **DIVERGENT** — Main complete, others stubs |
| **S4** | Room 4 AiZone (58KB) | S4 `interceptor` (26KB) | S4 Monitor (STUB) | S4 Interceptor | D1/Rebrand: Complete; D3/D4: Stubs |
| **S5** | Room 5 SIT (37KB) | S5 `aizquad` (26KB) | S5 Executor | S5 AiZQuaD | D1/Rebrand: Complete; D3/D4: Stubs |

---

## 4. EVIDENCE CLASSIFICATION LEGEND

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

## 5. CONFIDENCE SCORING

| Score | Criteria |
|-------|----------|
| **HIGH** | Source exists, compiles, has meaningful implementation, traceable to tests or runtime |
| **MEDIUM** | Source exists, compiles, implementation exists but gaps in wiring/testing |
| **LOW** | Source exists but is stub, or only name found in strings/enums |
| **N/A** | Not applicable (no implementation exists) |

---

*Prepared by: Phase 3 Architecture Investigation Agent*  
*Date: 2026-12-05*  
*Authority: Founder — Juan Jaime Rivera Zamorano*  
*File: `/root/FlowStation-CommandCenter/repos/AI-FlowStation/phase3_reports/PEU_CANONICAL_IDENTITY_MATRIX.md`*