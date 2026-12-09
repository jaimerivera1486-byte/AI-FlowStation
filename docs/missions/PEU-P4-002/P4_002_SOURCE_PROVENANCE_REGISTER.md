# P4_002_SOURCE_PROVENANCE_REGISTER.md
## PEU-P4-002 Source Provenance Register
**Mission**: PEU-P4-002 — Strategic Reconstruction, Corrective Integration & Build Verification  
**Phase**: Phase Zero — Preservation and Source Validation  
**Date**: 2026-12-05  
**Authority**: Founder — Juan Jaime Rivera Zamorano  
**Classification**: FOUNDER-AUTHORIZED RECONSTRUCTION  

---

## 1. COMPONENT SOURCE PROVENANCE MATRIX

### 1.1 Sovereign_PEU (Division 1) — Core Authority Components

| Component | Canonical Source | Repository | Branch | Path | SHA-256 (Source) | Status |
|-----------|------------------|------------|--------|------|------------------|--------|
| **Room 0 — Apex** | Sovereign_PEU | Sovereign_PEU | main | `src/daemon/sovereign_daemon.cpp` (implicit), `src/rooms/room0_*/` | `76af82f4b0dcaa8860e75425c606700c61368cdf99ec64927137308365bcd248` (room0.cpp) | ✅ Preserved |
| **Room 1 — 3FA-CRT** | Sovereign_PEU | Sovereign_PEU | main | `src/rooms/room1_3fa_cert/` | `e374d5edff7e5c0651a3a22bedc1ad0e397dcfaf1f55b6cac69032d379387346` (room_core.cpp) | ✅ Preserved |
| **Room 2 — LawGic** | Sovereign_PEU | Sovereign_PEU | main | `src/rooms/room2_lawgic/` | `ef97e8298d4b961316724ac75e0a92420680e785532c8c5c4bb710d5a7a1dd5a` (room_core.cpp) | ✅ **STRONGEST** |
| **Room 3 — Retribution** | Sovereign_PEU | Sovereign_PEU | main | `src/rooms/room3_retribution/` | `e02d8fc5dc3694d2b50b70f05d203be6db4a62b82489eca4aad4449db54d37a3` | ✅ **STRONGEST** |
| **Room 4 — AiZone** | Sovereign_PEU | Sovereign_PEU | main | `src/rooms/room4_aizone/` | `e374d5edff7e5c0651a3a22bedc1ad0e397dcfaf1f55b6cac69032d379387346` | ✅ Preserved |
| **Room 5 — SIT** | Sovereign_PEU | Sovereign_PEU | main | `src/rooms/room5_sit/` | `e374d5edff7e5c0651a3a22bedc1ad0e397dcfaf1f55b6cac69032d379387346` | ✅ Preserved |
| **Room 0 (Explicit S0)** | Sovereign_PEU | Sovereign_PEU | feature/rebrand | `src/sectors/s0_sovereign_fuel/` | `76af82f4b0dcaa8860e75425c606700c61368cdf99ec64927137308365bcd248` | ✅ **REBRAND ONLY** |

### 1.2 Burner Implementations (Shared Infrastructure)

| Component | Source | Branch | Path | SHA-256 (Source) | Status |
|-----------|--------|--------|------|------------------|--------|
| **TokenEngine** | Sovereign_PEU | main | `src/burners/token.cpp` | `f27d1e8c0f34cdc4888729dcae524722eb39274b12d5ca46204eb5514aa48f14` | ✅ Preserved |
| **ERM** | Sovereign_PEU | main | `src/burners/erm.cpp` | `e03f00550e5ae2dd5e847905275ba562493cf1781356a6be102615e1ef87df7d` | ✅ Preserved |
| **Buzzkill** | Sovereign_PEU | main | `src/burners/buzzkill.cpp` | `e1692eebb6c53b4f2259bd35bb3bf06f5bb5cc46e0e52e9b16599eedb3a282fc` | ✅ Preserved |
| **PredatorGate** | Sovereign_PEU | main | `src/burners/predator_gate.cpp` | `232d4fc341b6cf72dcba8a3cc9f70b68ca0986bc8b4a06d562d76de88c8fb71b` | ✅ Preserved |
| **FuelFlow** | Sovereign_PEU | main | `src/burners/fuel_flow.cpp` | `46a6dec5ed486154187076a6ad0d804faf8a9161fda395954a4259cea9f4af0c` | ✅ Preserved |
| **GateStats** | Sovereign_PEU | main | `src/burners/gate_stats.cpp` | `b4eef243d8619c6d8a95d76c6bdad3d3e6da8d93c34c80887b6098671bc3ec3d` | ✅ Preserved |
| **RAMWiper** | Sovereign_PEU | main | `src/burners/ram_wiper.cpp` | `c0e5ad833964d6218d7878231b3db9749c5e9a28ff8fe882ef26768e87924014` | ✅ Preserved |
| **UndisputedCoin** | Sovereign_PEU | main | `src/burners/undisputed_coin.cpp` | `b54ec18062f3ab4146d214569f1811c87dc48a0a3111d5a711e5114e78862fe8` | ✅ Preserved |
| **ScrambleBoot** | Sovereign_PEU | main | `src/burners/scramble_boot.cpp` | `75ff0f9f785757b0308d3d5f3cf3bc73f05a5cfb556db4ddaaa594d0e5e31664` | ✅ Preserved |
| **RAMWiper** | Sovereign_PEU | main | `src/burners/ram_wiper.cpp` | `c0e5ad833964d6218d7878231b3db9749c5e9a28ff8fe882ef26768e87924014` | ✅ Preserved |
| **GateStats** | Sovereign_PEU | main | `src/burners/gate_stats.cpp` | `b4eef243d8619c6d8a95d76c6bdad3d3e6da8d93c34c80887b6098671bc3ec3d` | ✅ Preserved |
| **FuelFlow** | Sovereign_PEU | main | `src/burners/fuel_flow.cpp` | `46a6dec5ed486154187076a6ad0d804faf8a9161fda395954a4259cea9f4af0c` | ✅ Preserved |
| **PredatorGate** | Sovereign_PEU | main | `src/burners/predator_gate.cpp` | `232d4fc341b6cf72dcba8a3cc9f70b68ca0986bc8b4a06d562d76de88c8fb71b` | ✅ Preserved |

### 1.3 Integration & Authority Layer

| Component | Source | Branch | Path | SHA-256 | Status |
|-----------|--------|--------|------|---------|--------|
| **GreenLightTrigger** | Sovereign_PEU | main | `src/integration/green_light_trigger.cpp` | `9a49b3f76550152309e1bb58da0d54e260d621329d640fe2d46118251b6abf0e` | ✅ Preserved |
| **ERMBridge** | Sovereign_PEU | main | `src/integration/erm_bridge.cpp` | `a59cf8b1800050fbb5bec568cc06eb5cf6462fa44625e51dd7990a6ab5411859` | ✅ Preserved |
| **JudgeBridge** | Sovereign_PEU | main | `src/auth/judge_bridge.cpp` | `05d3acc535d8c89f6aaf919e85ca55f2c0593df5738fc82de626647e701b2dad` | ✅ Preserved |
| **AuthFlow** | Sovereign_PEU | main | `src/auth/auth_flow.cpp` | `8713b0a1955338d58287434c3be3c029146ff91ba90880c2ec4805a905d07742` | ✅ Preserved |
| **SovereignShield** | Sovereign_PEU | main | `src/auth/sovereign_shield.cpp` | `3048a40cb42bd633c10829bc79422e9605b706486869c98026818177a5ea0bc2` | ✅ Preserved |
| **UnixRelay** | Sovereign_PEU | main | `src/relay/unix_relay.cpp` | (referenced) | ✅ Preserved |
| **MeshSocket (Enhanced)** | Sovereign_PEU | mesh/socket-layer | `include/mesh_socket.hpp` | `f4bcd31449e750e79c7d51f512cfc75568977bb0f3be6a51c1984b648b6baec5` | **BRANCH ONLY** |
| **HKDF/Transfer/Decoy** | Sovereign_PEU | mesh/socket-layer | `include/mesh_kek.hpp`, `mesh_transfer_token.hpp` | `c92170db0b7c0d8836598515af3e81b5a035ccf307d2f9b5c28ae133c73d711d` | **BRANCH ONLY** |
| **ScrambleBoot** | Sovereign_PEU | main | `src/burners/scramble_boot.cpp` | `75ff0f9f785757b0308d3d5f3cf3bc73f05a5cfb556db4ddaaa594d0e5e31664` | ✅ Preserved |
| **8CV Engine** | Sovereign_PEU | main | `src/core/eight_cv.cpp` | (counter only) | ⚠️ **NO SCHEDULER** |
| **AV_IN / AV_OUT** | Sovereign_PEU | main | `src/core/av_in.cpp`, `av_out.cpp` | (0 bytes) | ❌ **MISSING** |

### 1.4 Python Services

| Component | Source | Branch | Path | SHA-256 | Status |
|-----------|--------|--------|------|---------|--------|
| **Python Judge Server** | Sovereign_PEU | main | `python/sovereign/judge_server.py` | `77d955b31a10786f33b5c0af9e7a95e3707ccc9fcf25107f55019317a9d115c3` | ✅ Preserved |
| **Python ERM Server** | Sovereign_PEU | main | `python/sovereign/erm_server.py` | `2b87e82537a84634e0f53c542c0efc3df38aa3a3862e47fb1acd535716808e26` | ✅ Preserved |
| **Run Servers Script** | Sovereign_PEU | main | `python/sovereign/run_servers.py` | `45d77f15aa6ac10fc39557bcab44f4c7f72cd798726f2fa2a2d5098ee31581d5` | ✅ Preserved |

---

## 2. DIVISION 2 — SOVEREIGN_FC_FLOWSTATION

### 2.1 Component Provenance

| Component | Source | Branch | Path | Status |
|-----------|--------|--------|------|---------|
| **PredatorGate C++** | Sovereign_FC_FLOWStation | main | `predator_gate/src/predator_gate.cpp` | ✅ Preserved |
| **PredatorGate Python** | Sovereign_FC_FLOWStation | main | `burner/burner_gate.py` | ⚠️ **DEFECTIVE** (no HMAC verify) |
| **Burner Modules** | Sovereign_FC_FLOWStation | main | `burner_modules/` | ⚠️ Python only |
| **FlowStation Python** | Sovereign_FC_FLOWStation | main | `FlowStation-v1.1.0-FC_FLOW.py` | ✅ Preserved |
| **PredatorGate C++ (worktree)** | Sovereign_FC_FLOWStation | w4-reconstruction | `predator_gate/` | ✅ Preserved |

**Critical Finding**: D2 PredatorGate Python implementation **admits tokens without HMAC verification** (set membership only).

---

## 3. DIVISION 3 — TRIAGE_MONITUS-

### 3.1 Component Provenance

| Component | Source | Branch | Path | Status |
|-----------|--------|--------|------|--------|
| **MonitusProofEngine** | Triage_Monitus- | main | `src/sectors/s0_monitus/monitus_proof_engine.cpp` | ✅ Preserved (HMAC-SHA256) |
| **ExecutorNode** | Triage_Monitus- | main | `src/sectors/s5_executor/executor_node.cpp` | ⚠️ **XOR verify** (not HMAC) |
| **CrossoverNode** | Triage_Monitus- | main | `src/sectors/s3_crossover/crossover_node.cpp` | ✅ Preserved |
| **Sector4Interceptor** | Triage_Monitus- | main | `src/sectors/s3_crossover/sector4_interceptor.cpp` | 📋 Reference only |
| **DialysisPump** | Triage_Monitus- | main | `src/hardware/dialysis_pump.cpp` | 📋 Hardware reference |

**Critical Finding**: Triage Dual Lock **XOR vs HMAC mismatch** — ProofEngine uses HMAC-SHA256, ExecutorNode uses XOR. Tests pass only because they construct XOR signatures.

---

## 4. DIVISION 4 — FC_FLOW-

### 4.1 Censor Variants (4 Divergent Implementations)

| Variant | Path | Lines | Status | Key Characteristics |
|---------|------|-------|--------|---------------------|
| **Current** | `core_engine/src/enforcement/censor.cpp` | 517 | Active + local changes | Full ERM integration; 7 zero-tolerance incidents |
| **`.bak`** | `core_engine/src/enforcement/censor.cpp.bak` | 512 | Backup | Pre-local-changes |
| **`.simple`** | `core_engine/src/enforcement/censor.cpp.simple` | 278 | Minimal | No ERM; time-based; `std::map` records |
| **`.backup`** | `core_engine/src/enforcement/censor.cpp.backup` | 512 | Backup | Identical to `.bak` |

### 4.2 Sector Stubs (All Non-Functional)

| Sector | Header | Status |
|--------|--------|--------|
| S0 SovereignFuel | `core_engine/include/fc_flow/sectors/s0_sovereign_fuel.hpp` | **STUB** |
| S1 LogicLock | `core_engine/include/fc_flow/sectors/s1_logic_lock.hpp` | **STUB** |
| S2 EvoFuse | `core_engine/include/fc_flow/sectors/s2_evofuse.hpp` | **STUB** |
| S3 Vortex | `core_engine/include/fc_flow/sectors/s3_vortex.hpp` | **STUB** |
| S4 Interceptor | `core_engine/include/fc_flow/sectors/s4_interceptor.hpp` | **STUB** |
| S5 AiZQuaD | `core_engine/include/fc_flow/sectors/s5_aizquad.hpp` | **STUB** |
| S6 FlowStation | `core_engine/include/fc_flow/sectors/s6_flowstation.hpp` | **STUB** |

### 4.3 Critical: ERM Stub Breaks Censor

```cpp
// core_engine/include/fc_flow/enforcement/erm_stub.hpp
bool has_warrant(...) const { return false; }
bool has_green_light(...) const { return false; }
```

**Impact**: Censor **always denies** enforcement — ERM stub always returns false.

---

## 5. DIVISION 5 — AI-FLOWSTATION

### 3.1 Report Preservation (100+ Reports)

| Category | Count | Status |
|----------|-------|--------|
| Mission Reports (W2/W4) | 12 | ✅ Preserved |
| Architecture Reports | 12 | ✅ Preserved |
| Security/Audit Reports | 8 | ✅ Preserved |
| Component/Capability Reports | 8 | ✅ Preserved |
| Branch/Commit/History | 5 | ✅ Preserved |
| Test/Build/Benchmark | 7 | ✅ Preserved |
| Cross-Division/Dependency | 6 | ✅ Preserved |
| Operational/Funding | 10 | ✅ Preserved |
| Triage/Monitus Reports | 7 | ✅ Preserved |
| Connector/Integration | 7 | ✅ Preserved |
| Security/Audit | 8 | ✅ Preserved |
| Operational/Funding | 10 | ✅ Preserved |
| **Total Reports** | **78+** | ✅ **PRESERVED** |

---

## 6. HISTORICAL PRESERVATION STATUS

### 6.1 Archived/Recoverable Implementations

| Artifact | Location | Recovery Command | Priority |
|-----------|----------|------------------|----------|
| LawGic (pre-rebrand, 1,060 lines) | `origin/feature/rebrand:src/rooms/room2_lawgic/` | `git show origin/feature/rebrand:src/rooms/room2_lawgic/` | **CRITICAL** |
| Room 3 Retribution (archive) | `origin/feature/rebrand:archive/room_core_reference/` | `git show origin/feature/rebrand:archive/room_core_reference/` | **CRITICAL** |
| Buzzkill Fixes (4 files) | `origin/feature/rebrand:src/burners/buzzkill_*_fix.cpp` | `git show origin/feature/rebrand:src/burners/buzzkill_*_fix.cpp` | HIGH |
| Mesh Socket Enhancements | `origin/mesh/socket-layer:` | `git show origin/mesh/socket-layer:include/mesh_socket.hpp` | HIGH |
| D2 Deleted Build System | Parent of `45f5972` (organize-files merge) | `git show 45f5972^:path` | MEDIUM |
| D2 Deleted AiZQuad Lab | Parent of `45f5972` | `git show 45f5972^:path` | MEDIUM |
| Buzzkill Fixes (4 files) | `origin/feature/rebrand:src/burners/buzzkill_*_fix.cpp` | `git show origin/feature/rebrand:src/burners/buzzkill_*_fix.cpp` | HIGH |

---

## 7. DELETED/LOST IMPLEMENTATIONS

### 7.1 Deleted on `feature/rebrand`

| Component | Main Branch | Rebrand Branch | Status |
|-----------|-------------|----------------|--------|
| LawGic (Room 2) | 1,060 lines | 58-line stub | **DELETED** |
| Retribution (Room 3) | 910 lines | 23-line stub | **DELETED** (archived) |
| Room 4 AiZone | 58 KB | 26 KB | **REDUCED** |
| Room 5 SIT | 37 KB | 26 KB | **REDUCED** |

### 7.2 Deleted on `organize-files` (D2)

| Component | Commit | Status |
|-----------|--------|--------|
| FLOWSTATION Build System | `c77b834` | **DELETED** |
| AiZQuad Lab | `b991f18` | **DELETED** |

### 7.3 Unrecoverable (No Trace)

| Component | Last Known Location | Status |
|-----------|---------------------|--------|
| Original Python/XML Architecture | Pre-Git history | **UNRECOVERABLE** |
| Early 8CV Python Implementation | Pre-C++ migration | **UNRECOVERABLE** |

---

## 7. PRESERVATION PRIORITY MATRIX

| Priority | Artifacts | Action Required |
|----------|-----------|-----------------|
| **P0 — CRITICAL** | LawGic (main), Retribution (main), Room 1/4/5 (main), TokenEngine, ERM, Buzzkill, PredatorGate, ScrambleBoot, UndisputedCoin, Mesh transport (mesh/socket-layer), Archived Room 3 | **MUST PRESERVE** |
| **P1 — HIGH** | Rebrand Room 1/4/5 (equivalent), Mesh transport enhancements, Buzzkill fixes (4 files), Deleted D2 build system, Deleted D2 AiZQuad Lab | **PRESERVE & DOCUMENT** |
| **P2 — MEDIUM** | Rebrand S4/S5 (equivalent), D2 PredatorGate C++, D2 Figure-8 8CV topology, FC_FLOW Censor variants, Triage Monitus ProofEngine | **PRESERVE & DOCUMENT** |
| **P3 — LOW** | FC_FLOW stubs (S0-S6, Censor variants, ERM stub), D4 advanced enforcement stubs, AI-FlowStation operational logs | **DOCUMENT** |

---

*Prepared by: PEU-P4-002 Phase Zero Agent*  
*Date: 2026-12-05*  
*Authority: Founder — Juan Jaime Rivera Zamorano*  
*File: `/root/FlowStation-CommandCenter/repos/AI-FlowStation/docs/missions/PEU-P4-002/P4_002_SOURCE_PROVENANCE_REGISTER.md`*