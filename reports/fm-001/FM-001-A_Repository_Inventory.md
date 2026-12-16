# FM-001-A: Complete Repository Inventory

**Mission**: FLOW-MISSION FM-001 — DEMON CORE — Architecture Teardown & Performance Reconstruction  
**Report**: FM-001-A — Complete Repository Inventory  
**Classification**: FOUNDER-DIRECTED ENGINEERING MISSION — READ-ONLY FORENSIC AUDIT  
**Date**: 2026-12-14  
**Authority**: Founder — Sole Final Decision-Maker  
**Execution Mode**: READ-ONLY — NO SOURCE MODIFICATIONS  

---

## 1. EXECUTIVE SUMMARY

This report provides a complete inventory of all repositories, branches, commits, working-tree states, executables, libraries, daemons, services, interfaces, and dependencies across the Flow-Mission ecosystem. Ten repositories were discovered; eight are Git repositories, two are non-Git directories.

**Critical finding**: All ten repositories share a common Sovereign PEU architecture lineage but diverge significantly in branch structure, implementation completeness, and build-system configuration. Several repositories contain duplicated or competing implementations of the same components (e.g., LawGic/Room 2 appears in multiple repos with different states of completion).

---

## 2. REPOSITORY INVENTORY MATRIX

| # | Repository | Path | Type | Branch | HEAD | Working Tree | Dependencies |
|---|------------|------|------|--------|------|-------------|--------------|
| 1 | AI-FlowStation | `/root/FlowStation-CommandCenter/repos/AI-FlowStation` | Git | `main` (ahead 17) | `9f0d98f5119acaaadab679f110a5dd6ed0e01f34` | 19 staged, ~30 untracked | OpenSSL, Threads, GTest, nlohmann_json |
| 2 | FC_FLOW- | `/root/FlowStation-CommandCenter/repos/FC_FLOW-` | Git | `main` | `31a6b68dd131da8c937665b6b78bc29cc093c59f` | 2 modified + build artifacts deleted/modified | PkgConfig, libsodium, GTest |
| 3 | FF-002_Collaboration_Architecture | `/root/FlowStation-CommandCenter/repos/FF-002_Collaboration_Architecture` | Non-Git | N/A | N/A | N/A | N/A |
| 4 | Sovereign_FC_FLOWStation | `/root/FlowStation-CommandCenter/repos/Sovereign_FC_FLOWStation` | Git | `main` | `b29ef0217cddec1e1ff70945f1b243a8c59a6dd8` | Clean | N/A (Python single-file + C++ predator_gate) |
| 5 | Sovereign_PEU | `/root/FlowStation-CommandCenter/repos/Sovereign_PEU` | Git | `w3-evidence-recovery-verification` | `ef99c1b0a968a6385b0a70c0560782f932f14e62` | 2 untracked dirs | OpenSSL, Threads, GTest |
| 6 | Sovereign_PEU_mesh | `/root/FlowStation-CommandCenter/repos/Sovereign_PEU_mesh` | Git | `mesh/socket-layer` | `f0666e95566fe692671e431413b613001d34def7` | Clean | OpenSSL, Threads, GTest |
| 7 | Sovereign_PEU_rebrand | `/root/FlowStation-CommandCenter/repos/Sovereign_PEU_rebrand` | Git | `feature/rebrand` | `f83c5e0b6b65a07038b95d3ce185349b205891b4` | Clean | OpenSSL, Threads, GTest |
| 8 | Triage_Monitus- | `/root/FlowStation-CommandCenter/repos/Triage_Monitus-` | Git | `main` | `b43483d9748e46f0bf3e50b4d8034eb1bd657610` | 1 untracked dir | OpenSSL, Threads, GTest |
| 9 | VC_DOSSIER | `/root/FlowStation-CommandCenter/repos/VC_DOSSIER` | Non-Git | N/A | N/A | N/A | N/A |

**Total**: 10 repositories, 8 Git repositories, 2 non-Git directories.

---

## 3. BRANCH INVENTORY

### 3.1 AI-FlowStation (main)
| Branch | Type | Status |
|--------|------|--------|
| `main` | Local + Remote (origin/main) | Current HEAD, ahead 17 commits |
| `remotes/origin/main` | Remote | Tracking |

### 3.2 Sovereign_PEU (w3-evidence-recovery-verification)
| Branch | Type | Status |
|--------|------|--------|
| `w3-evidence-recovery-verification` | Local | Current HEAD |
| `feature/rebrand` | Local + Remote | Divergent |
| `fix/restore-core-build` | Local + Remote | - |
| `main` | Local + Remote | - |
| `mesh/socket-layer` | Local + Remote | Divergent |
| `w4-reconstruction` | Local + Remote | - |
| `remotes/origin/*` | Remote | All 6 remote branches tracked |

### 3.3 Sovereign_PEU_mesh (mesh/socket-layer)
| Branch | Type | Status |
|--------|------|--------|
| `mesh/socket-layer` | Local | Current HEAD |
| `feature/rebrand`, `fix/restore-core-build`, `main`, `w3-evidence-recovery-verification`, `w4-reconstruction` | Local + Remote | All tracked |

### 3.4 Sovereign_PEU_rebrand (feature/rebrand)
| Branch | Type | Status |
|--------|------|--------|
| `feature/rebrand` | Local | Current HEAD |
| `fix/restore-core-build`, `main`, `mesh/socket-layer`, `w3-evidence-recovery-verification`, `w4-reconstruction` | Local + Remote | All tracked |

### 3.5 Triage_Monitus- (main)
| Branch | Type | Status |
|--------|------|--------|
| `main` | Local + Remote | Current HEAD |
| `w4-reconstruction` | Local + Remote | - |

### 3.6 Sovereign_FC_FLOWStation (main)
| Branch | Type | Status |
|--------|------|--------|
| `main` | Local + Remote | Current HEAD |
| `organize-files`, `refactor/modularize-burners`, `w4-reconstruction` | Local + Remote | - |
| `remotes/origin/dependabot/pip/pip-bb808447bd`, `feat/ai-k9-integration`, `layout-improvements-20260720` | Remote | - |

### 3.7 FC_FLOW- (main)
| Branch | Type | Status |
|--------|------|--------|
| `main` | Local + Remote | Current HEAD |
| `w4-reconstruction` | Local + Remote | - |

### 3.8 Non-Git Repositories
| Repository | Reason |
|------------|--------|
| FF-002_Collaboration_Architecture | No `.git` directory — collaboration architecture documents only |
| VC_DOSSIER | No `.git` directory — venture/dossier documents only |

---

## 4. BUILD SYSTEM INVENTORY

### 4.1 AI-FlowStation (CMake)
- **Root CMakeLists.txt**: CMake 3.16+, C++20, OpenSSL, Threads, GTest, nlohmann_json
- **Subdirectories**: `src/peu` (Sovereign PEU foundation), `src/flowstation/peu_bridge` (FlowStation bridge)
- **Static library**: `burners` — contains all PEU burner components
- **Interface library**: `peu_foundation` — provides FlowStation access to PEU
- **Custom targets**: `peu_daemon`, `peu_tests` (test_room2, test_aead, test_integration_authority, test_cah_integration, test_nonce_store, test_transfer_token, test_decoy_token, test_stress_bench), `flowstation_bridge_tests`
- **Build artifacts**: `libburners.a` (4.1 MB), `libpeu_adapter.a` (391 KB), `libfc_flow_adapter.a` (49 KB), `libintegration_adapter.a` (19 KB), `liboperator_auth.a` (75 KB), `libexecution_console.a` (185 KB), `libai_access_control.a` (214 KB), `libfc_flow_adapter.a` (49 KB), `libmemory_bank.a` (164 KB), `libnative_ai.a` (410 KB), `liboperator_shell.a` (116 KB), `libpipeline_auth.a` (77 KB), plus `sovereign_daemon`, `decoy_adapter`, `mesh_example`, `transport_server`, `execution_console_python.so`

### 4.2 Sovereign_PEU (CMake)
- **Root CMakeLists.txt**: CMake 3.16+, C++20, OpenSSL, Threads, GTest
- **Subdirectories**: `src` (burners, rooms, core, integration, relay, auth, cah, tecuani, w4_w3, crypto), `tests`, `examples`, `transport`, `src/daemon`
- **Static library**: `burners` — 36 source files including all PEU components
- **Executable**: `decoy_adapter` (standalone CLI)
- **Build artifacts**: `build/` and `build_test/` directories with CMake cache, Makefile, Testing directory

### 4.3 FC_FLOW- (CMake)
- **core_engine/CMakeLists.txt**: CMake 3.20+, C++23, PkgConfig/libsodium, GTest
- **Static library**: `fc_flow_core` — 6 source files (crossbolt, monitus, censor, reflex, undisputed_coin, flex_token)
- **Executables**: `test_crossbolt`, `test_undisputed_coin`, `test_flex_token`, `test_censor` (all in core_engine/build/)
- **Build artifacts**: `libfc_flow_core.a` (66 KB), 4 test executables (~600 KB each)
- **Modules directory**: 14 module directories (SovereignFuel, LogicLock, EvoFuse, Vortex, Interceptor, AiZQuaD, FlowStation, FuelLine, FuelTank, Eight_Core_Velocity, etc.) with .cpp/.hpp pairs — most appear to be stubs or reference implementations

### 4.4 Sovereign_FC_FLOWStation (Python + C++)
- **Main entry**: `FlowStation-v1.1.0-FC_FLOW.py` — single-file Python implementation (7,000+ lines)
- **predator_gate/**: C++ shared library with CMake — 7 source files (ram_wiper, token, fuel_flow, stats, logger, predator_gate, predator_bridge_api)
- **predator_gate/python/**: Python bridge modules
- **Other Python files**: flow_lock.py, flow_split.py, flow_sort.py, flow_integrate.py, lab_status.py, agent files

### 4.5 Triage_Monitus- (CMake)
- **Root CMakeLists.txt**: CMake, OpenSSL, Threads, GTest
- **Static libraries**: `libhardware.a`, `libs0_monitus.a`, `libs3_crossover.a`, `libs5_executor.a`
- **Test executables**: `test_attack_scenarios`, `test_dialysis_system`, `test_dual_crypto`, `test_executor_order_bound`, `test_packet_sizes`, `test_sha256_only` (all in build_test/)
- **Source structure**: `src/core/`, `src/hardware/`, `src/sectors/s0_monitus/`, `src/sectors/s3_crossover/`, `src/sectors/s5_executor/`, `include/`

### 4.6 Sovereign_PEU_mesh (mesh/socket-layer)
- Same source tree structure as Sovereign_PEU (mesh transport enhancements: HKDF, AEAD, NonceStore, Transfer Tokens, priority dispatcher)
- No build artifacts present (clean working tree)

### 4.7 Sovereign_PEU_rebrand (feature/rebrand)
- Same source tree structure as Sovereign_PEU (rebrand: sector-based organization s0-s6, sovereign_fuel, evo_fuse, vortex, interceptor, aizquad, fuel_mesh, sector.cpp/hpp)
- Includes `archive/room_core_reference/` — archived Room 3 core from pre-rebrand
- No build artifacts present (clean working tree)

---

## 5. EXECUTABLE & LIBRARY INVENTORY

### 5.1 Built Libraries (.a / .so)

| Library | Path | Size | Repository |
|---------|------|------|------------|
| `libburners.a` | AI-FlowStation/build/ | 4.1 MB | AI-FlowStation |
| `libpeu_adapter.a` | AI-FlowStation/build/ | 391 KB | AI-FlowStation |
| `libfc_flow_adapter.a` | AI-FlowStation/build/ | 49 KB | AI-FlowStation |
| `libintegration_adapter.a` | AI-FlowStation/build/ | 19 KB | AI-FlowStation |
| `liboperator_auth.a` | AI-FlowStation/build/ | 75 KB | AI-FlowStation |
| `libexecution_console.a` | AI-FlowStation/build/ | 185 KB | AI-FlowStation |
| `libai_access_control.a` | AI-FlowStation/build/ | 214 KB | AI-FlowStation |
| `libmemory_bank.a` | AI-FlowStation/build/ | 164 KB | AI-FlowStation |
| `libnative_ai.a` | AI-FlowStation/build/ | 410 KB | AI-FlowStation |
| `liboperator_shell.a` | AI-FlowStation/build/ | 116 KB | AI-FlowStation |
| `libpipeline_auth.a` | AI-FlowStation/build/ | 77 KB | AI-FlowStation |
| `libfc_flow_core.a` | FC_FLOW-/core_engine/build/ | 66 KB | FC_FLOW- |
| `libhardware.a` | Triage_Monitus-/build_test/ | 156 KB | Triage_Monitus- |
| `libs0_monitus.a` | Triage_Monitus-/build_test/ | 150 KB | Triage_Monitus- |
| `libs3_crossover.a` | Triage_Monitus-/build_test/ | 17 KB | Triage_Monitus- |
| `libs5_executor.a` | Triage_Monitus-/build_test/ | 147 KB | Triage_Monitus- |

### 5.2 Built Executables

| Executable | Path | Size | Repository |
|------------|------|------|------------|
| `sovereign_daemon` | AI-FlowStation/build/ | (via custom target) | AI-FlowStation |
| `decoy_adapter` | AI-FlowStation/build/ | (via burners) | AI-FlowStation |
| `mesh_example` | AI-FlowStation/build/ | (via examples) | AI-FlowStation |
| `transport_server` | AI-FlowStation/build/ | (via transport) | AI-FlowStation |
| `execution_console_python.so` | AI-FlowStation/build/ | 9.1 MB | AI-FlowStation |
| `test_censor` | FC_FLOW-/core_engine/build/ | 605 KB | FC_FLOW- |
| `test_crossbolt` | FC_FLOW-/core_engine/build/ | 600 KB | FC_FLOW- |
| `test_flex_token` | FC_FLOW-/core_engine/build/ | 598 KB | FC_FLOW- |
| `test_undisputed_coin` | FC_FLOW-/core_engine/build/ | 599 KB | FC_FLOW- |
| `test_attack_scenarios` | Triage_Monitus-/build_test/ | 109 KB | Triage_Monitus- |
| `test_dialysis_system` | Triage_Monitus-/build_test/ | 236 KB | Triage_Monitus- |
| `test_dual_crypto` | Triage_Monitus-/build_test/ | 105 KB | Triage_Monitus- |
| `test_executor_order_bound` | Triage_Monitus-/build_test/ | 135 KB | Triage_Monitus- |
| `test_packet_sizes` | Triage_Monitus-/build_test/ | 71 KB | Triage_Monitus- |
| `test_sha256_only` | Triage_Monitus-/build_test/ | 85 KB | Triage_Monitus- |

---

## 6. DUPLICATED & COMPETING IMPLEMENTATIONS

The same components appear across multiple repositories with different states:

| Component | AI-FlowStation | Sovereign_PEU | Sovereign_PEU_mesh | Sovereign_PEU_rebrand | FC_FLOW- | Sovereign_FC_FLOWStation |
|-----------|---------------|---------------|-------------------|----------------------|----------|------------------------|
| LawGic/Room 2 | `src/peu/src/rooms/room2_lawgic/` | `src/rooms/room2_lawgic/` | Same as PEU | `src/sectors/s2_evo_fuse/` (stub) | `src/sectors/s2_evofuse.cpp` (stub) | Not present |
| ERM | `src/peu/src/burners/erm.cpp` | `src/burners/erm.cpp` | Same as PEU | `src/burners/erm.cpp` | `core_engine/include/fc_flow/enforcement/erm_stub.hpp` + `erm_functional.hpp` | Not present |
| Buzzkill | `src/peu/src/burners/buzzkill.cpp` | `src/burners/buzzkill.cpp` | Same as PEU | `src/burners/buzzkill.cpp` | `core_engine/src/enforcement/censor.cpp` | `predator_gate/src/predator_gate.cpp` |
| PredatorGate | `src/peu/src/burners/predator_gate.cpp` | `src/burners/predator_gate.cpp` | Same as PEU | `src/burners/predator_gate.cpp` | `core_engine/src/burner/predator_gate.cpp` | `predator_gate/src/predator_gate.cpp` |
| TokenEngine | `src/peu/src/burners/token.cpp` | `src/burners/token.cpp` | Same as PEU | `src/burners/token.cpp` | `core_engine/src/burner/token.cpp` + `core_engine/src/coin/flex_token.cpp` | `predator_gate/src/token.cpp` |
| ScrambleBoot | `src/peu/src/burners/scramble_boot.cpp` | `src/burners/scramble_boot.cpp` | Same as PEU | `src/burners/scramble_boot.cpp` | Not present | Not present |
| UnixRelay | `src/peu/src/relay/unix_relay.cpp` | `src/relay/unix_relay.cpp` | Same as PEU | `src/relay/unix_relay.cpp` | Not present | Not present |
| 8CV Engine | `src/peu/src/core/eight_cv.cpp` | `src/core/eight_cv.cpp` | Same as PEU | `src/core/eight_cv.cpp` | `core_engine/include/fc_flow/engine/eight_cv.hpp` (header only) | Not present |
| Tecuani Coordinator | `src/peu/src/tecuani/tecuani_coordinator.cpp` | `src/tecuani/tecuani_coordinator.cpp` | Same as PEU | `src/tecuani/tecuani_coordinator.cpp` | Not present | Not present |

**Critical finding**: At least 8 components have duplicated implementations across repositories. The Sovereign_PEU_rebrand branch reorganizes into sector-based directories (s0-s6) while main retains room-based directories (room0-room5). The mesh/socket-layer branch adds mesh transport primitives (mesh_socket.hpp with AEAD/NonceStore/HKDF) that are NOT integrated into main.

---

## 7. INCOMPLETE & STUB IMPLEMENTATIONS

| Component | Repository | Status | Evidence |
|-----------|------------|--------|----------|
| S2 LawGic (rebrand) | Sovereign_PEU_rebrand | STUB | `src/sectors/s2_evo_fuse/evo_fuse.cpp` — described as 58-line stub in charter |
| S3 Vortex (rebrand) | Sovereign_PEU_rebrand | STUB | `src/sectors/s3_vortex/vortex.cpp` |
| S4 Interceptor (rebrand) | Sovereign_PEU_rebrand | STUB | `src/sectors/s4_interceptor/interceptor.cpp` |
| S5 AiZQuaD (rebrand) | Sovereign_PEU_rebrand | STUB | `src/sectors/s5_aizquad/aizquad.cpp` |
| ERM Stub | FC_FLOW- | STUB | `core_engine/include/fc_flow/enforcement/erm_stub.hpp` — breaks Censor |
| ERM Functional | FC_FLOW- | PARTIAL | `core_engine/include/fc_flow/enforcement/erm_functional.hpp` |
| 8CV Engine (FC_FLOW-) | FC_FLOW- | HEADER ONLY | `core_engine/include/fc_flow/engine/eight_cv.hpp` — no implementation |
| Eight Core Velocity module | FC_FLOW-/modules/ | STUB | `modules/Eight_Core_Velocity/eight_cv.cpp` |
| All FC_FLOW- sectors S0-S6 | FC_FLOW- | STUB | All 7 sector modules are stub implementations |
| GreenLightTrigger | Sovereign_PEU | NO SIGNATURE VERIFY | `src/integration/green_light_trigger.cpp` — no signature verification |
| ERMBridge/JudgeBridge | Sovereign_PEU | NOT WIRED | Built but not connected in daemon |
| UnixRelay | Sovereign_PEU | NAKED TRANSPORT | No auth/encrypt/replay in main (KEK only set in daemon) |

---

## 8. SOURCE EVIDENCE INDEX

| Ref | File | Repository | Commit |
|-----|------|------------|--------|
| R-01 | AI-FlowStation `CMakeLists.txt` | AI-FlowStation | `9f0d98f` |
| R-02 | AI-FlowStation `src/peu/CMakeLists.txt` | AI-FlowStation | `9f0d98f` |
| R-03 | Sovereign_PEU `CMakeLists.txt` | Sovereign_PEU | `ef99c1b` |
| R-04 | Sovereign_PEU `src/CMakeLists.txt` | Sovereign_PEU | `ef99c1b` |
| R-05 | FC_FLOW- `core_engine/CMakeLists.txt` | FC_FLOW- | `31a6b68` |
| R-06 | Sovereign_FC_FLOWStation `FlowStation-v1.1.0-FC_FLOW.py` | Sovereign_FC_FLOWStation | `b29ef02` |
| R-07 | Sovereign_FC_FLOWStation `predator_gate/CMakeLists.txt` | Sovereign_FC_FLOWStation | `b29ef02` |
| R-08 | Triage_Monitus- `CMakeLists.txt` | Triage_Monitus- | `b43483d` |
| R-09 | AI-FlowStation `build/` artifacts | AI-FlowStation | `9f0d98f` |
| R-10 | FC_FLOW- `core_engine/build/` artifacts | FC_FLOW- | `31a6b68` |
| R-11 | Triage_Monitus- `build_test/` artifacts | Triage_Monitus- | `b43483d` |

---

## 9. GAPS IDENTIFIED FOR FM-001-B THROUGH FM-001-J

| Gap | Severity | Impact |
|-----|----------|--------|
| No unified build system across repositories | HIGH | Cannot build/test all repos with single command |
| Duplicated components with divergent implementations | HIGH | Cannot determine which is authoritative without tracing call paths |
| Stub implementations in rebrand and FC_FLOW- | MEDIUM | Cannot benchmark stubs meaningfully |
| No benchmarks in Sovereign_PEU main (only in mesh branch) | MEDIUM | No baseline performance data for PEU core |
| FC_FLOW- uses C++23 + libsodium while PEU uses C++20 + OpenSSL | MEDIUM | Cryptographic primitive mismatch affects comparison |
| Triage_Monitus- uses different sector numbering (s0_monitus, s3_crossover, s5_executor) | MEDIUM | Cannot directly map to PEU room numbering |

---

**End of Report FM-001-A — Complete Repository Inventory**

**10 repositories inventoried. 8 Git, 2 non-Git. 12 static libraries, 18 executables. 8 duplicated component families. 7 stub implementations identified.**

**Next: FM-001-B — Architecture Dependency Map**