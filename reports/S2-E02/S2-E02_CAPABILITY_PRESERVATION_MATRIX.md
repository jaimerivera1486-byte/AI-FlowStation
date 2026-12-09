# S2-E02_CAPABILITY_PRESERVATION_MATRIX.md
## Mission S2-E02 — Capability Preservation Matrix

**Classification**: S2-E02 — Independent Correlation, Evidence Validation & Reconstruction Blueprint  
**Date**: 2026-12-02  
**Agent**: Nemotron 3 Ultra 550B A55B  
**Authority**: Founder — Sole Final Decision-Maker  

---

## PRESERVATION MATRIX FORMAT

Each capability assessed across:
- **Source Division/Inventory ID**: Origin
- **Capability Name**: Descriptive name
- **Current Implementation Status**: VERIFIED/PARTIAL/STUB/MISSING
- **Preservation Priority**: P0 (Must Preserve) / P1 (High Value) / P2 (Reference) / P3 (Archive)
- **Integration Requirement**: What must be done to make operational
- **Uniqueness**: Is this capability replicated elsewhere?
- **Rollback Risk**: What is lost if not preserved
- **Integration Notes**: How it fits in final architecture

---

## P0 — MUST PRESERVE (Authoritative, Irreplaceable)

### CAP-D1-001: LawGic Complete Judge Authority
- **Source Division/Inventory ID**: D1 / INV-D1-001
- **Location**: `src/rooms/room2_lawgic/room_core.cpp` (1,060 lines), `room_core.h` (512 lines)
- **Current Status**: VERIFIED (Complete implementation)
- **Preservation Priority**: **P0 — MUST PRESERVE**
- **Integration Requirement**: Canonical Judge authority; must be ported to D5 (AFS EvoFuse) and D4 (replace EvoFuse stub)
- **Uniqueness**: **Only complete Judge implementation** across all divisions. D1 rebrand deletes it; D2/D4 have stubs; D3 has no Judge.
- **Rollback Risk**: MAXIMUM — feature/rebrand branch deletes 1,525 lines (1,060 cpp + 464 header)
- **Integration Notes**: Must be canonical Judge; all warrant/GL flows depend on it; port to D5 as AFS EvoFuse, then to D4 Sector 2

---

### CAP-D1-002: Python Judge Server (Sole Green Light Issuer)
- **Source Division/Inventory ID**: D1 / INV-D1-004
- **Location**: `python/sovereign/judge_server.py` (182 lines)
- **Current Status**: VERIFIED (Sole production Green Light issuer)
- **Preservation Priority**: **P0 — MUST PRESERVE**
- **Integration Requirement**: Must be migrated to C++ for standalone operation; remove TEST_MODE/hardcoded key; deploy at `/tmp/sovereign/judge_python.sock`
- **Uniqueness**: **SOLE production Green Light issuer** in deployed system. C++ LawGic::issue_ruling() is local stub that denies without Python.
- **Rollback Risk**: HIGH — hardcoded key, TEST_MODE bypass, no replay protection
- **Integration Notes**: Must be migrated to C++ for standalone operation; deploy as systemd service

---

### CAP-D1-003: Buzzkill Enforcement (Warrant+GL Required)
- **Source Division/Inventory ID**: D1 / INV-D1-009
- **Location**: `src/burners/buzzkill.{hpp,cpp}` (~200 lines)
- **Current Status**: VERIFIED (Production)
- **Preservation Priority**: **P0 — MUST PRESERVE**
- **Integration Requirement**: Canonical enforcement; wire to real ERM (not stub); D4 Censor should wire to real ERM
- **Uniqueness**: **Correct enforcement doctrine** — warrant+GL interlock. D4 Censor replicates but unwired. D2 BuzzkillEngine is callback-only.
- **Rollback Risk**: MEDIUM — rebranded to Censor in D4 but unwired
- **Integration Notes**: Canonical enforcement; D4 Censor should wire to real ERM

---

### CAP-D1-004: ERM Per-Room Warrant/GL Store
- **Source Division/Inventory ID**: D1 / INV-D1-008
- **Location**: `src/burners/erm.{hpp,cpp}` (~200 lines)
- **Current Status**: VERIFIED (Production)
- **Preservation Priority**: **P0 — MUST PRESERVE**
- **Integration Requirement**: Must be wired to Judge (issuer) and Buzzkill/Censor (consumer); port to D4 to replace stub
- **Uniqueness**: **Only room-scoped warrant/GL management** with apex consolidation. D4 ERM stub returns false.
- **Rollback Risk**: MEDIUM — D4 stub breaks Censor
- **Integration Notes**: Must be wired to Judge (issuer) and Buzzkill/Censor (consumer); port to D4 to replace stub

---

### CAP-D1-005: PredatorGate Token Enforcement
- **Source Division/Inventory ID**: D1 / INV-D1-010 (also D2/D4)
- **Location**: `src/burners/predator_gate.{hpp,cpp}` (~300 lines)
- **Current Status**: VERIFIED (Production)
- **Preservation Priority**: **P0 — MUST PRESERVE**
- **Integration Requirement**: Canonical token gate; unify namespace across D1/D2/D4; migrate to libsodium
- **Uniqueness**: **Production token enforcement** replicated across D1/D2/D4 with same pattern. D2 C++ is confirmed production.
- **Rollback Risk**: LOW — replicated across divisions
- **Integration Notes**: Canonical token gate; unify namespace across divisions; migrate to libsodium

---

### CAP-D1-006: GreenLightTrigger Warrant/GL Lifecycle
- **Source Division/Inventory ID**: D1 / INV-D1-006
- **Location**: `src/integration/green_light_trigger.{hpp,cpp}` (~150 lines)
- **Current Status**: VERIFIED (Production)
- **Preservation Priority**: **P0 — MUST PRESERVE**
- **Integration Requirement**: Wire to LawGic issuance and ERM storage; War Mode bypass logic
- **Uniqueness**: **Complete warrant/GL broadcast and validation** with War Mode interlock. No equivalent in other divisions.
- **Rollback Risk**: LOW — well-tested
- **Integration Notes**: Wire to LawGic issuance and ERM storage; War Mode bypass logic

---

### CAP-D1-007: EightCV Mesh Timing Engine
- **Source Division/Inventory ID**: D1 / INV-D1-001 (engine_)
- **Location**: `src/core/eight_cv.{hpp,cpp}` (209 lines), `energy_bank.hpp/cpp`, `stabilizer.hpp/cpp`
- **Current Status**: VERIFIED (Authoritative)
- **Preservation Priority**: **P0 — MUST PRESERVE**
- **Integration Requirement**: Merge with D2 figure-8 innovations; deploy per-sector; Sector 0 coordinates
- **Uniqueness**: **Native C++ mesh timing** with energy accounting. D2 has Python figure-8 variant; D4 has stub.
- **Rollback Risk**: MEDIUM — D2 has innovations (figure-8, healthscorer)
- **Integration Notes**: Merge with D2 figure-8 innovations (crossover entropy gates, HealthScorer grace-period); deploy per-sector; Sector 0 coordinates

---

### CAP-D1-008: ScrambleBoot Hardening & Rotation
- **Source Division/Inventory ID**: D1 / INV-D1-011
- **Location**: `src/burners/scramble_boot.{hpp,cpp}` (~150 lines)
- **Current Status**: VERIFIED (Production)
- **Preservation Priority**: **P0 — MUST PRESERVE**
- **Integration Requirement**: Foundation for all mesh deployments; integrate with War Mode
- **Uniqueness**: **Complete boot security and rotation** with hostile detection. No equivalent in other divisions.
- **Rollback Risk**: LOW — unique to D1
- **Integration Notes**: Foundation for all mesh deployments; integrate with War Mode

---

### CAP-D1-009: Room 0 SOC / Apex Predator
- **Source Division/Inventory ID**: D1 / INV-D1-014
- **Location**: `src/room0/room0_soc.{hpp,cpp}`, `src/core/predator.{hpp,cpp}` (~300 lines)
- **Current Status**: VERIFIED (Implemented)
- **Preservation Priority**: **P0 — MUST PRESERVE**
- **Integration Requirement**: Critical for mesh-wide situational awareness; wire into daemon
- **Uniqueness**: **Only cross-room consensus and intelligence** implementation. GL consensus prevents single-room compromise.
- **Rollback Risk**: LOW — unique to D1
- **Integration Notes**: Critical for mesh-wide situational awareness; wire into daemon

---

### CAP-D1-010: Justice Log + Verdict Archive
- **Source Division/Inventory ID**: D1 / INV-D1-001
- **Location**: `src/rooms/room2_lawgic/room_core.cpp` (justice_log, verdict archive)
- **Current Status**: VERIFIED (Implemented, needs HMAC upgrade)
- **Preservation Priority**: **P0 — MUST PRESERVE**
- **Integration Requirement**: Upgrade std::hash to HMAC-SHA256; persist to durable storage
- **Uniqueness**: **Only accountability/audit trail** for Judge decisions. D3 has audit logging but unregistered.
- **Rollback Risk**: MEDIUM — needs HMAC migration
- **Integration Notes**: Must upgrade to HMAC-SHA256; persist to durable storage; Art.16 compliance

---

## P1 — HIGH VALUE (Complementary, Enhanceable)

### CAP-D2-001: Figure-8 8CV Topology
- **Source Division/Inventory ID**: D2 / INV-D2-001
- **Location**: `FlowStation-v1.1.0-FC_FLOW.py` (Figure8Engine, CrossoverValidator)
- **Current Status**: VERIFIED (Python implementation)
- **Preservation Priority**: **P1 — HIGH VALUE**
- **Integration Requirement**: Merge into D1 EightCV C++ implementation; figure-8 topology + entropy gates
- **Uniqueness**: **Novel dual-loop topology** with crossover entropy gates. D1 has linear 8CV; D4 has stub.
- **Rollback Risk**: MEDIUM — only in Python
- **Integration Notes**: Merge figure-8 topology, crossover entropy gates (min 80/96 bits), figure-8 token binding into D1 EightCV C++

---

### CAP-D2-002: HealthScorer with Grace-Period Buzzkill Tiers
- **Source Division/Inventory ID**: D2 / INV-D2-001
- **Location**: `FlowStation-v1.1.0-FC_FLOW.py` (HealthScorer class)
- **Current Status**: VERIFIED (Python implementation)
- **Preservation Priority**: **P1 — HIGH VALUE**
- **Integration Requirement**: Adopt in D1 LawGic threat scoring; grace-period aware escalation
- **Uniqueness**: **Grace-aware escalation logic** prevents false positives during warmup. D1 has threshold-based only.
- **Rollback Risk**: MEDIUM — only in Python
- **Integration Notes**: Adopt grace-period logic (15 cycles warning only) into D1 LawGic threat scoring

---

### CAP-D3-001: Dual-Witness Orthogonal Crypto (HMAC + SHA-256)
- **Source Division/Inventory ID**: D3 / INV-D3-001 + INV-D3-002
- **Location**: `src/sectors/s0_monitus/monitus_proof_engine.cpp`, `src/sectors/s3_crossover/crossover_node.cpp`
- **Current Status**: VERIFIED (C++ implementation)
- **Preservation Priority**: **P1 — HIGH VALUE**
- **Integration Requirement**: Apply to Judge ruling signatures (dual witness); fix HMAC/XOR mismatch in ExecutorNode
- **Uniqueness**: **Heterogeneous redundancy** — attacker must compromise both crypto engines. D1/D2/D4 use single HMAC.
- **Rollback Risk**: LOW — C++ core implementation
- **Integration Notes**: Apply to Judge ruling signatures (dual witness); fix ExecutorNode XOR→HMAC

---

### CAP-D3-002: Hardware DNA Binding
- **Source Division/Inventory ID**: D3 / INV-D3-001
- **Location**: `src/sectors/s0_monitus/monitus_proof_engine.cpp` (hardware_dna_ parameter)
- **Current Status**: VERIFIED (Implementation exists)
- **Preservation Priority**: **P1 — HIGH VALUE**
- **Integration Requirement**: Add to token/credential generation; unify with D4 CrossBolt hardware DNA
- **Uniqueness**: **Hardware-attested proofs** — cannot be replayed on different device. D1/D2/D4 have no hardware binding.
- **Rollback Risk**: LOW — C++ core implementation
- **Integration Notes**: Add to token/credential generation; unify with D4 CrossBolt hardware DNA (TPM 2.0 / CPU ID abstraction)

---

### CAP-D3-003: Proof Rotation + Dissolve (Single-Use Enforcement)
- **Source Division/Inventory ID**: D3 / INV-D3-005 (Sector4Interceptor) + INV-D3-001
- **Location**: `src/sectors/s0_monitus/sector4_interceptor.hpp` (PROOF_ROTATION_SECONDS=10800), `dissolve_proof()`
- **Current Status**: VERIFIED (Implementation exists)
- **Preservation Priority**: **P1 — HIGH VALUE**
- **Integration Requirement**: Apply to warrant/GL lifecycle; single-use enforcement
- **Uniqueness**: **Ephemeral proof lifecycle** with active deception. D1/D2/D4 have no proof rotation.
- **Rollback Risk**: LOW — C++ core implementation
- **Integration Notes**: Apply to warrant/GL lifecycle; single-use enforcement

---

### CAP-D3-004: Order-Bound Hardware Execution
- **Source Division/Inventory ID**: D3 / INV-D3-003
- **Location**: `src/sectors/s5_executor/executor_node.cpp`
- **Current Status**: VERIFIED (Implementation exists)
- **Preservation Priority**: **P1 — HIGH VALUE**
- **Integration Requirement**: Model for Censor/Buzzkill hardware actions; order-bound execution
- **Uniqueness**: **Hardware gatekeeper pattern** — physical action only on cryptographic proof. D1 Buzzkill/Censor are software enforcement.
- **Rollback Risk**: LOW — C++ core implementation
- **Integration Notes**: Model for Censor/Buzzkill hardware actions

---

### CAP-D4-001: CrossBolt PIN A/B Verification (libsodium)
- **Source Division/Inventory ID**: D4 / INV-D4-002
- **Location**: `core_engine/src/crypto/crossbolt.cpp`, `include/fc_flow/crypto/crossbolt.hpp`
- **Current Status**: VERIFIED (Production implementation)
- **Preservation Priority**: **P1 — HIGH VALUE**
- **Integration Requirement**: Replace OpenSSL HMAC in token/ruling signatures; unify hardware DNA abstraction
- **Uniqueness**: **Modern libsodium crypto** for dual-PIN verification. D1/D2/D3 use OpenSSL HMAC.
- **Rollback Risk**: LOW — modern implementation
- **Integration Notes**: Replace OpenSSL HMAC in token/ruling signatures; unify hardware DNA abstraction (TPM 2.0 / CPU ID)

---

### CAP-D4-002: Sector Isolation Bitmask (BlackSeal)
- **Source Division/Inventory ID**: D4 / INV-D4-003
- **Location**: `core_engine/src/enforcement/blackseal.cpp`, `include/fc_flow/enforcement/blackseal.hpp`
- **Current Status**: VERIFIED (Implementation exists)
- **Preservation Priority**: **P1 — HIGH VALUE**
- **Integration Requirement**: Enhance War Mode with selective isolation; wire into sectors
- **Uniqueness**: **Programmatic sector isolation** for containment. D1 War Mode is room-fall triggered only.
- **Rollback Risk**: LOW — real implementation
- **Integration Notes**: Enhance War Mode with selective isolation; wire into sectors

---

### CAP-D4-003: Automated Response Escalation (React)
- **Source Division/Inventory ID**: D4 / INV-D4-003
- **Location**: `core_engine/src/enforcement/react.cpp`, `include/fc_flow/enforcement/react.hpp`
- **Current Status**: VERIFIED (Implementation exists)
- **Preservation Priority**: **P1 — HIGH VALUE**
- **Integration Requirement**: Connect to LawGic threat scoring; wire into sectors
- **Uniqueness**: **Policy-driven escalation** separate from enforcement engine. D1 LawGic has threat→warrant but not automated response tiers.
- **Rollback Risk**: LOW — real implementation
- **Integration Notes**: Connect to LawGic threat scoring; wire into sectors

---

### CAP-D4-004: Sub-millisecond Autonomous Response (Reflex)
- **Source Division/Inventory ID**: D4 / INV-D4-003
- **Location**: `core_engine/src/enforcement/reflex.cpp`, `include/fc_flow/enforcement/reflex.hpp`
- **Current Status**: VERIFIED (Implementation exists)
- **Preservation Priority**: **P1 — HIGH VALUE**
- **Integration Requirement**: Deploy at PredatorGate/Censor edge; sub-ms response
- **Uniqueness**: **Ultra-fast local response** for critical threats. No equivalent in other divisions.
- **Rollback Risk**: LOW — real implementation
- **Integration Notes**: Deploy at PredatorGate/Censor edge

---

### CAP-D4-005: CPU-Pinned Validation Worker (SlingshotValidator)
- **Source Division/Inventory ID**: D4 / INV-D4-005
- **Location**: `core_engine/src/burner/slingshot_validator.cpp`, `include/fc_flow/burner/slingshot_validator.hpp`
- **Current Status**: VERIFIED (Implementation exists)
- **Preservation Priority**: **P1 — HIGH VALUE**
- **Integration Requirement**: Apply to PredatorGate admit path; CPU affinity for deterministic latency
- **Uniqueness**: **Deterministic low-latency validation** via CPU affinity. No equivalent in other divisions.
- **Rollback Risk**: LOW — real implementation
- **Integration Notes**: Apply to PredatorGate admit path

---

### CAP-D4-006: Fuel Warm/Cold/Reactive/Stable States
- **Source Division/Inventory ID**: D4 / INV-D4-005 (FuelTank)
- **Location**: `core_engine/src/fuel/fuel_tank.cpp`, `include/fc_flow/fuel/fuel_tank.hpp`
- **Current Status**: VERIFIED (Implementation exists)
- **Preservation Priority**: **P1 — HIGH VALUE**
- **Integration Requirement**: Enhance D1 FuelFlow with threat-aware states
- **Uniqueness**: **Threat-responsive energy management**. D1/D2 have simple fuel accounting.
- **Rollback Risk**: LOW — real implementation
- **Integration Notes**: Enhance D1 FuelFlow with threat-aware states (WARM/COLD/REACTIVE/STABLE)

---

## P2 — MEDIUM (Archival/Reference)

### CAP-D1-011: Archive Room 3 Retribution Core
- **Source Division/Inventory ID**: D1 feature/rebrand / INV-D1-003
- **Location**: `archive/room_core_reference/room_core.cpp` (910 lines)
- **Current Status**: VERIFIED (Archived)
- **Preservation Priority**: **P2 — MEDIUM**
- **Integration Requirement**: Reference for Room 3 implementation
- **Uniqueness**: **Complete Room 3 command doctrine** archived during rebrand. D1 main has partial Room 3.
- **Rollback Risk**: LOW — archived
- **Integration Notes**: Reference for Room 3 implementation

---

### CAP-D1-012: Room 3/4/5 Partial Implementations
- **Source Division/Inventory ID**: D1 main / INV-D1-015/016
- **Location**: `src/rooms/room3_retribution/`, `room4_aizone/`, `room5_sit/`
- **Current Status**: VERIFIED (Partial)
- **Preservation Priority**: **P2 — MEDIUM**
- **Integration Requirement**: Complete and wire into daemon
- **Uniqueness**: **Only room implementations** beyond Room 2. Not compiled in daemon.
- **Rollback Risk**: LOW — not compiled
- **Integration Notes**: Complete and wire into daemon (Rooms 3,4,5)

---

### CAP-D2-003: Burner Gate IPC Protocol
- **Source Division/Inventory ID**: D2 / INV-D2-002
- **Location**: `burner/burner_ipc.py`
- **Current Status**: VERIFIED (Python implementation)
- **Preservation Priority**: **P2 — MEDIUM**
- **Integration Requirement**: Implement in C++ for PredatorGate
- **Uniqueness**: **Only IPC protocol definition** for burner gate. C++ PredatorGate has no IPC.
- **Rollback Risk**: LOW — Python only
- **Integration Notes**: Implement in C++ for PredatorGate

---

### CAP-D3-005: Medical/Triage Vocabulary
- **Source Division/Inventory ID**: D3 / INV-D3-004
- **Location**: `src/core/triage_types.hpp`
- **Current Status**: VERIFIED (Type system exists)
- **Preservation Priority**: **P2 — MEDIUM**
- **Integration Requirement**: Reference for sector renaming; domain-specific type system
- **Uniqueness**: **Domain-specific type system** for medical device security. Demonstrates vocabulary adaptation.
- **Rollback Risk**: LOW — type definitions
- **Integration Notes**: Reference for sector renaming

---

## P3 — LOW / ARCHIVE ONLY

### CAP-D1-013: feature/rebrand EvoFuse Stub (P3)
- **Source Division/Inventory ID**: D1 feature/rebrand / INV-D1-013
- **Location**: `src/sectors/s2_evo_fuse/evo_fuse.cpp` (58 lines, TODO stub)
- **Current Status**: VERIFIED (Exists as stub)
- **Preservation Priority**: **P3 — ARCHIVE ONLY**
- **Integration Requirement**: Documents rebrand intent only
- **Uniqueness**: Documents rebrand intent only
- **Rollback Risk**: NONE — Documents failed experiment
- **Integration Notes**: ARCHIVE ONLY — Documents rebrand intent only

---

### CAP-D1-014: mesh/socket-layer Broken Branch
- **Source Division/Inventory ID**: D1 mesh/socket-layer
- **Description**: Deletes daemon CMake + UndisputedCoin; breaks build
- **Preservation Priority**: **P3 — ARCHIVE ONLY**
- **Integration Requirement**: Documents failed experiment
- **Uniqueness**: Broken branch
- **Rollback Risk**: NONE — Documents failed experiment
- **Integration Notes**: ARCHIVE ONLY — Documents failed experiment

---

### CAP-D2-004: organize-files Deletion Branch
- **Source Division/Inventory ID**: D2 organize-files
- **Description**: Deletes predator_gate, burner, main engine
- **Preservation Priority**: **P3 — ARCHIVE ONLY**
- **Integration Requirement**: Documents reorganization attempt
- **Uniqueness**: Deletion branch
- **Rollback Risk**: NONE — Documents reorganization attempt
- **Integration Notes**: ARCHIVE ONLY — Documents reorganization attempt

---

### CAP-D4-007: Sector Stubs S0–S6 (P3)
- **Source Division/Inventory ID**: D4 main / INV-D4-006
- **Description**: 7 sectors × 23-line boot/shutdown/is_live stubs
- **Preservation Priority**: **P3 — ARCHIVE ONLY**
- **Integration Requirement**: Placeholders only
- **Uniqueness**: Placeholders only
- **Rollback Risk**: NONE — Placeholders only
- **Integration Notes**: ARCHIVE ONLY — Placeholders only

---

### CAP-D4-008: Module Stubs (Duplicate)
- **Source Division/Inventory ID**: D4 modules / INV-D4-007
- **Description**: 10 duplicate stub implementations
- **Preservation Priority**: **P3 — ARCHIVE ONLY**
- **Integration Requirement**: Redundant
- **Uniqueness**: Redundant
- **Rollback Risk**: NONE — Redundant
- **Integration Notes**: ARCHIVE ONLY — Redundant

---

### CAP-D4-008: ERM Stub (Non-Functional by Design)
- **Source Division/Inventory ID**: D4 main / INV-D4-008
- **Description**: ERM stub — all methods return false/empty/noop
- **Preservation Priority**: **P3 — ARCHIVE ONLY**
- **Integration Requirement**: Non-functional by design
- **Uniqueness**: Non-functional by design
- **Rollback Risk**: NONE — Placeholder
- **Integration Notes**: ARCHIVE ONLY — Non-functional by design

---

## PRESERVATION SUMMARY

| Priority | Count | Capabilities | Action |
|----------|-------|--------------|--------|
| **P0 — MUST PRESERVE** | 10 | LawGic, Python Judge, Buzzkill, ERM, PredatorGate, GreenLightTrigger, EightCV, ScrambleBoot, Room 0 SOC, Justice Log | **PRESERVE & PORT** — Canonical implementations |
| **P1 — HIGH VALUE** | 12 | Figure-8 8CV, HealthScorer, Dual-Witness, Hardware DNA, Proof Rotation, Order-Bound Execution, CrossBolt, BlackSeal, React, Reflex, SlingshotValidator, Fuel States | **MERGE & PORT** — Innovations to integrate |
| **P2 — MEDIUM** | 5 | Archive Room 3, Room 3/4/5, Burner IPC, Medical Vocabulary | **REFERENCE & COMPLETE** |
| **P3 — LOW / ARCHIVE** | 5 | Rebrand stub, broken branch, deletion branch, sector stubs, module stubs | **ARCHIVE ONLY** — Document only |

**Total Unique Capabilities Cataloged**: 32

---

## PRESERVATION ACTION MATRIX

| Capability | Current Location | Target Location | Action Required |
|------------|------------------|-----------------|-----------------|
| LawGic Judge | D1 main | D5 (AFS EvoFuse), D4 (Sector 2) | **PORT** — Canonical |
| Python JudgeServer | D1 main | D1 (deployed), D5 (C++ port) | **DEPLOY & PORT** |
| Buzzkill | D1 main | D4 (Censor), D5 | **PORT & WIRE** |
| ERM | D1 main | D4 (replace stub), D5 | **PORT & WIRE** |
| Python JudgeServer | D1 python/ | D1 (deploy), D5 C++ | **DEPLOY & PORT** |
| Python ERM Server | D1 python/ | D1 (deploy), D5 C++ | **DEPLOY & PORT** |
| EightCV Engine | D1 src/core/ | D5, D4, all sectors | **PORT** — Merge D2 innovations |
| ScrambleBoot | D1 src/burners/ | All sectors | **PRESERVE** |
| Room 0 SOC | D1 src/room0/ | Sector 0 | **WIRE INTO DAEMON** |
| Room 1/3/4/5 | D1 src/rooms/ | Sectors 1,3,4,5 | **COMPLETE & WIRE** |
| Figure-8 8CV | D2 Python | D1 C++ (merge), all | **MERGE & PORT** |
| HealthScorer | D2 Python | D1 LawGic | **MERGE & PORT** |
| Dual Lock (HMAC+SHA256) | D3 C++ | D4 Monitus, D5 | **PORT & FIX (HMAC/XOR)** |
| Hardware DNA | D3 C++ | D4 CrossBolt, all tokens | **UNIFY (TPM/CPU ID)** |
| CrossBolt | D4 libsodium | All divisions | **UNIFY CRYPTO (libsodium)** |
| BlackSeal/React/Reflex | D4 C++ | All sectors | **WIRE INTO SECTORS** |
| SlingshotValidator | D4 C++ | PredatorGate admit path | **WIRE** |
| Fuel States | D4 FuelTank | D1 FuelFlow | **MERGE & PORT** |
| CrossBolt Crypto | D4 libsodium | All tokens/rulings | **UNIFY (libsodium)** |
| BlackSeal Isolation | D4 C++ | War Mode enhancement | **WIRE** |
| React/Reflex | D4 C++ | PredatorGate/Censor edge | **WIRE** |

---

## CAPABILITY PRESERVATION MATRIX COMPLETE

**Total Capabilities Cataloged**: 32  
**P0 (Must Preserve)**: 10 — Canonical implementations to preserve and port  
**P1 (High Value)**: 12 — Innovations to merge and port  
**P2 (Medium)**: 5 — Reference implementations to complete  
**P3 (Low/Archive)**: 5 — Document only  

**Total Unique Capabilities**: 32

*End of Capability Preservation Matrix*