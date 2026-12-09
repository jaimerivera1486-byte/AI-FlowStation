# PEU_RENAME_AND_MIGRATION_DEPENDENCY_MAP.md
## Phase 3 — Rename and Migration Dependency Map

**Mission:** PEU-P3-AIR-001 — Sovereign PEU Architecture Identity & Functional Reconciliation  
**Date:** 2026-12-05  
**Authority:** Founder — Juan Jaime Rivera Zamorano  

---

## 1. RENAME MAPPING — ROOM TO SECTOR

### 1.1 Canonical Room → Sector Mapping

| Current (Main) | Proposed (Rebrand) | Canonical ID | Status |
|----------------|-------------------|--------------|--------|
| Room 0 (implicit) | **S0 — Sovereign Fuel** | AUTH-001 | Main: implicit; Rebrand: explicit |
| Room 1 — 3FA-CRT | **S1 — Logic Lock** | AUTH-002 | Equivalent implementations |
| Room 2 — LawGic | **S2 — Evo Fuse** | AUTH-003 | **DIVERGENT** — Main complete, Rebrand stub |
| Room 3 — Retribution | **S3 — Vortex** | AUTH-004 | **DIVERGENT** — Main complete, Rebrand stub |
| Room 4 — AiZone | **S4 — Interceptor** | AUTH-005 | Equivalent implementations |
| Room 5 — SIT/Doom Squad | **S5 — AiZQuaD** | AUTH-006 | Equivalent implementations |

### 1.2 Component Renames

| Current Name | Proposed Identity | Canonical ID | Notes |
|--------------|-------------------|--------------|-------|
| **Buzzkill** | **RRR — Rapid Reactive Response** | ENF-001 | Name change only; implementation preserved |
| **Predator Gate** | **Tecuani Secure Flow Enforcer** | ENF-002 | Name change only; implementation preserved |
| **Black Seal** | **Boost Secure (Provisional)** | ENF-003 | **NO IMPLEMENTATION** — Do not finalize |
| **Room Zero** | **Sovereign Fuel** | AUTH-001 | Architectural restructure |
| **Rooms** | **Sectors** | — | Architectural restructure |
| **Triage Dual Lock** | **Lock Inspect — Flow Analyzer** | TRI-004 | Name change; investigate crypto mismatch |

---

## 2. FILE-LEVEL MIGRATION MAP

### 2.1 Room → Sector File Migration (Main → Rebrand)

| Main Branch (Room) | Rebrand Branch (Sector) | Action Required |
|--------------------|-------------------------|-----------------|
| `src/rooms/room1_3fa_cert/room1.cpp` (51KB) | `src/sectors/s1_logic_lock/logic_lock.cpp` (51KB) | **RENAME + MOVE** — Nearly identical |
| `src/rooms/room1_3fa_cert/room1.hpp` | `src/sectors/s1_logic_lock/logic_lock.hpp` | **RENAME + MOVE** |
| `src/rooms/room1_3fa_cert/room_core.cpp` | `src/core/sector.cpp` (new base) | **REFactor** — Extract base class |
| `src/rooms/room1_3fa_cert/room_core.h` | `src/core/sector.hpp` | **REFactor** — Extract base class |
| `src/rooms/room2_lawgic/room_core.cpp` (38KB) | `src/sectors/s2_evo_fuse/evo_fuse.cpp` (1.5KB) | **CRITICAL** — Complete → Stub |
| `src/rooms/room2_lawgic/room_core.h` | `src/sectors/s2_evo_fuse/evo_fuse.hpp` | **CRITICAL** — Complete → Stub |
| `src/rooms/room3_retribution/room_core.cpp` (37KB) | `src/sectors/s3_vortex/vortex.cpp` (527B) | **CRITICAL** — Complete → Stub |
| `src/rooms/room3_retribution/room_core.h` | `src/sectors/s3_vortex/vortex.hpp` | **CRITICAL** — Complete → Stub |
| `src/rooms/room4_aizone/room_core.cpp` | `src/core/sector.cpp` (base) | **REFactor** |
| `src/rooms/room4_aizone/aizone.cpp` (26KB) | `src/sectors/s4_interceptor/interceptor.cpp` (26KB) | **RENAME + MOVE** — Equivalent |
| `src/rooms/room4_aizone/tank_doctrine.cpp` (20KB) | → Integrated into interceptor | **MERGE** |
| `src/rooms/room5_sit/sit.cpp` (26KB) | `src/sectors/s5_aizquad/aizquad.cpp` (26KB) | **RENAME + MOVE** — Equivalent |

### 2.2 Infrastructure File Changes

| Current (Main) | Rebrand | Action |
|----------------|---------|---------|
| `src/core/room_core.cpp/h` | `src/core/sector.cpp/h` | **RENAME + REFACTOR** — New base class |
| `src/core/fc_flow_core.cpp/h` | **REMOVED** | **DELETE** — Replaced by sector model |
| `src/core/sector.cpp/h` | **NEW** | **CREATE** — New base class |
| `src/core/fuel_mesh.cpp/h` | **NEW** | **CREATE** — Mesh fuel distribution |
| `src/burners/scramble_boot.cpp` | Same | Preserve |
| `src/burners/undisputed_coin.cpp` | Larger on rebrand | Preserve rebrand version |

### 2.3 New Files in Rebrand (Not in Main)

| File | Purpose |
|------|---------|
| `src/core/sector.cpp/h` | Sector base class |
| `src/core/fuel_mesh.cpp/h` | Mesh fuel distribution |
| `src/core/sector.cpp/h` | Sector base class |
| `src/sectors/s2_evo_fuse/evo_fuse.cpp/h` | S2 stub (Judge) |
| `src/sectors/s3_vortex/vortex.cpp/h` | S3 stub (Retribution) |
| `src/daemon/unleashed.cpp` | FuelTank + tokens executable |
| `src/auth/sovereign_shield.cpp` | Standalone auth executable |
| `src/decoy_adapter.cpp` | Standalone decoy executable |
| `include/mesh_socket.hpp` | Enhanced transport (HKDF, AEAD, NonceStore) |
| `include/mesh_kek.hpp` | HKDF key derivation |
| `include/mesh_transfer_token.hpp` | Transfer token signing/verification |
| `src/auth/sovereign_shield.cpp` | Standalone auth |

### 2.4 Deleted in Rebrand (Present in Main)

| File | Reason |
|------|--------|
| `src/core/fc_flow_core.cpp/h` | Replaced by sector model |
| `src/core/room_core.cpp/h` | Replaced by `sector.cpp/h` |
| `src/rooms/room2_lawgic/` (full 38KB) | Replaced by S2 stub |
| `src/rooms/room3_retribution/` (full 37KB) | Replaced by S3 stub |
| `src/rooms/room0_*/` (if existed) | Replaced by S0 sector |

---

## 3. BUILD SYSTEM MIGRATION

### 3.1 CMake Structure Comparison

| Aspect | Main Branch | Rebrand Branch |
|--------|-------------|----------------|
| **Structure** | Modular `add_subdirectory()` | Monolithic `CMakeLists.txt` |
| **Targets** | `burners` (static lib) + `sovereign_daemon` + tests | `unleashed`, `sovereign`, `sovereign_shield`, `decoy_adapter` |
| **Room/Sector Linking** | Only Room 2 linked in daemon | All 6 sectors linked in `sovereign` |
| **Sector Build** | N/A (rooms in `src/rooms/`) | Each sector has own `CMakeLists.txt` |
| **Test Integration** | `add_subdirectory(tests)` | Tests in monolithic `tests/CMakeLists.txt` |

### 3.2 Required CMake Changes for Migration

| Change | Files Affected | Effort |
|--------|----------------|--------|
| Adopt sector-based CMakeLists | Each sector dir + root `CMakeLists.txt` | HIGH |
| Link all 6 sectors in main executable | Root `CMakeLists.txt` | MEDIUM |
| Preserve `burners` static library | `src/burners/CMakeLists.txt` | LOW |
| Migrate test structure | `tests/CMakeLists.txt` | MEDIUM |
| Integrate `unleashed`, `sovereign_shield`, `decoy_adapter` | Root `CMakeLists.txt` | LOW |

---

## 4. SYMBOL-LEVEL DEPENDENCY MAP

### 4.1 Critical Symbols — LawGic (Room 2 → S2)

| Symbol | Main (Room 2) | Rebrand (S2) | Migration Action |
|--------|---------------|--------------|------------------|
| `LawGic::validate_3fa()` | ✅ Boolean only | **STUB** | **RESTORE** from main |
| `LawGic::issue_warrant()` | ✅ Complete | **STUB** | **RESTORE** |
| `LawGic::issue_green_light()` | ✅ Complete | **STUB** | **RESTORE** |
| `LawGic::validate_3fa()` crypto | **MISSING** | **STUB** | **IMPLEMENT** |
| `LawGic::process_room3_override()` | ✅ (weak) | **STUB** | **RESTORE + HARDEN** |
| `LawGic::on_room_failed()` | ✅ Complete | **STUB** | **RESTORE** |

### 4.2 Critical Symbols — Retribution (Room 3 → S3)

| Symbol | Main (Room 3) | Rebrand (S3) | Migration Action |
|--------|---------------|--------------|------------------|
| `Retribution::respond_to_token_failure()` | ✅ Complete | **STUB** | **RESTORE** from archive |
| `Retribution::mark_unresolved()` | ✅ Complete | **STUB** | **RESTORE** |
| `Retribution::notify_judge()` | ✅ Complete | **STUB** | **RESTORE** |
| `Retribution::on_judge_probation()` | ✅ Complete | **STUB** | **RESTORE** |
| `Retribution::command_room4/5()` | ✅ Complete | **STUB** | **RESTORE** |
| `Retribution::zap_with_warrant()` | ✅ Complete | **STUB** | **RESTORE** |
| `Retribution::zap_zero_tolerance()` | ✅ Complete | **STUB** | **RESTORE** |

### 4.3 Shared Infrastructure Symbols (Preserved)

| Symbol | Status | Notes |
|--------|--------|-------|
| `TokenEngine::mint_flex()` | ✅ Identical | Preserve |
| `TokenEngine::verify_flex()` | ✅ Identical | Preserve |
| `ERM::receive_warrant()` | ✅ Identical | Preserve |
| `ERM::has_warrant()` | ✅ Identical | Preserve |
| `Buzzkill::execute()` | ✅ Identical | Preserve |
| `Buzzkill::execute_zero_tolerance()` | ✅ Identical | Preserve |
| `PredatorGate::validate_flex()` | ✅ Identical | Preserve |
| `ScrambleBoot::init/rotate/halt()` | ✅ Identical | Preserve |
| `UnixRelay::broadcast/send_to()` | ✅ Identical | Preserve |

---

## 5. PUBLIC INTERFACE CHANGES

### 5.1 Room Base Class → Sector Base Class

| Current (RoomCore) | Proposed (Sector) | Changes |
|--------------------|-------------------|---------|
| `RoomCore::ignite()` | `Sector::ignite()` | Rename |
| `RoomCore::shutdown()` | `Sector::shutdown()` | Rename |
| `RoomCore::verify_incoming_token()` | `Sector::verify_incoming_token()` | Rename |
| `RoomCore::relay_to_room_zero()` | `Sector::relay_to_apex()` | Rename + semantic |
| `RoomCore::open_door()` | `Sector::open_door()` | Rename |
| `RoomCore::predator_hunt()` | `Sector::predator_hunt()` | Rename |
| `RoomCore::zap_with_warrant()` | `Sector::zap_with_warrant()` | Rename |
| `RoomCore::receive_warrant()` | `Sector::receive_warrant()` | Rename |
| `RoomCore::av_detect()` | `Sector::av_detect()` | Rename |
| `RoomCore::lock_room()` | `Sector::lock_sector()` | Rename |
| `RoomCore::avp_out_selfdestruct()` | `Sector::avp_out_selfdestruct()` | Rename |

### 5.2 Room-Specific Interfaces (Not in Base)

| Room | Unique Interfaces | Migration |
|------|-------------------|-----------|
| **Room 1 (3FA)** | `hardened_boot()`, `acquire_fuel()`, `send_pulse()`, `scorched_earth()`, `lazarus_recovery()` | Move to S1 Logic Lock |
| **Room 2 (LawGic)** | `issue_ruling()`, `issue_warrant()`, `issue_green_light()`, `validate_3fa()`, `process_room3_override()` | Move to S2 (restore from main) |
| **Room 3 (Retribution)** | `respond_to_token_failure()`, `mark_unresolved()`, `notify_judge()`, `on_judge_probation()`, `command_room4/5()` | Move to S3 (restore from archive) |
| **Room 4 (AiZone)** | Threat radar, tank doctrine, escalation | Move to S4 Interceptor |
| **Room 5 (SIT)** | Phantom terminal, coin forge, pinch defense, Room 3 tag | Move to S5 AiZQuaD |

---

## 6. BUILD SYSTEM DEPENDENCIES

### 6.1 Link Dependencies (Main → Rebrand)

| Target | Main Dependencies | Rebrand Dependencies | Change |
|--------|-------------------|----------------------|--------|
| `sovereign_daemon` | `burners`, Room 2, core, relay, integration | N/A (replaced) | **REPLACE** |
| `sovereign` (new) | N/A | `burners` + all 6 sectors + core + relay + integration + auth | **NEW** |
| `unleashed` | N/A | `fuel_flow`, `token`, `ram_wiper`, `unix_relay` | **NEW** |
| `sovereign_shield` | N/A | `auth_flow`, `judge_bridge`, `token`, `ram_wiper`, `unix_relay` | **NEW** |
| `decoy_adapter` | N/A | standalone | **NEW** |

### 6.2 Sector Link Dependencies

| Sector | Dependencies (Rebrand) |
|--------|------------------------|
| S0 Sovereign Fuel | burners, core (sector, fuel_mesh, energy_bank, stabilizer, eight_cv), relay |
| S1 Logic Lock | burners, core, relay |
| S2 Evo Fuse | burners, core, relay, integration (erm_bridge, green_light_trigger), auth (auth_flow, judge_bridge) |
| S3 Vortex | burners, core, relay |
| S4 Interceptor | burners, core, relay |
| S5 AiZQuaD | burners, core, relay, integration |

---

## 6. CONFIGURATION & PROTOCOL COMPATIBILITY

### 6.1 Socket Paths

| Service | Main | Rebrand | Compatibility |
|---------|------|---------|---------------|
| Room 0 / S0 | `/var/run/sovereign/room_0.sock` | Same | ✅ Compatible |
| Room 1 / S1 | `/var/run/sovereign/room_1.sock` | Same | ✅ Compatible |
| Room 2 / S2 | `/var/run/sovereign/room_2.sock` | Same | ✅ Compatible |
| Room 3 / S3 | `/var/run/sovereign/room_3.sock` | Same | ✅ Compatible |
| Room 4 / S4 | `/var/run/sovereign/room_4.sock` | Same | ✅ Compatible |
| Room 5 / S5 | `/var/run/sovereign/room_5.sock` | Same | ✅ Compatible |
| Python Judge | `/tmp/sovereign/judge_python.sock` | Same | ✅ Compatible |
| Python ERM | `/tmp/sovereign/erm_python.sock` | Same | ✅ Compatible |

### 6.2 Message Protocols

| Protocol | Main | Rebrand | Compatibility |
|----------|------|---------|---------------|
| FlexToken Format | `[src(1)][tgt(1)][ts(8)]` = 10 bytes | Same | ✅ Compatible |
| Warrant Struct | `warrant_id`, `target_id`, `judge_signature`, etc. | Same | ✅ Compatible |
| GreenLight Struct | `gl_id`, `target_id`, `action`, `warrant_id`, etc. | Same | ✅ Compatible |
| UnixRelay Wire Format | `[from][to][type][payload]` | Same | ✅ Compatible |
| War Mode Messages | `WAR_MODE`, `WAR_STOP` | Same | ✅ Compatible |

---

## 7. TEST MIGRATION REQUIREMENTS

### 7.1 Test File Mapping

| Main Test | Rebrand Test | Action |
|-----------|--------------|--------|
| `test_room2.cpp` | `test_room2.cpp` + `test_room0.cpp` + `test_room3.cpp` + `test_room4.cpp` | **ADD** missing room tests |
| `test_8cv.cpp` | `test_8cv.cpp` + `test_8core_velocity.cpp` | **ADD** |
| `test_buzzkill.cpp` | `test_buzzkill.cpp` | Preserve |
| `test_erm.cpp` | `test_erm.cpp` | Preserve |
| `test_token.cpp` | `test_token.cpp` | Preserve |
| `test_predator.cpp` | `test_predator.cpp` | Preserve |
| `test_relay.cpp` | `test_relay.cpp` | Preserve |
| `test_scramble.cpp` | `test_scramble.cpp` | Preserve |
| `test_aead.cpp` | `test_aead.cpp` | Preserve |
| `test_nonce_store.cpp` | `test_nonce_store.cpp` | Preserve |
| `test_transfer_token.cpp` | `test_transfer_token.cpp` | Preserve |
| `test_buzzkill.cpp` (rebrand) | **NEW** — buzzkill-specific tests | **ADD** |

### 7.2 New Tests Required (Rebrand)

| Test | Purpose |
|------|---------|
| `test_sector_base.cpp` | Sector base class functionality |
| `test_s0_sovereign_fuel.cpp` | S0 fuel/energy management |
| `test_s1_logic_lock.cpp` | S1 3FA authentication |
| `test_s2_evo_fuse.cpp` | S2 Judge authority (once implemented) |
| `test_s3_vortex.cpp` | S3 First responder |
| `test_s4_interceptor.cpp` | S4 Threat radar |
| `test_s5_aizquad.cpp` | S5 Honeypot/Coin Forge |
| `test_unleashed.cpp` | FuelTank + tokens executable |
| `test_sovereign_shield.cpp` | Standalone auth |
| `test_decoy_adapter.cpp` | Standalone decoy |

---

## 8. HISTORICAL COMPATIBILITY REQUIREMENTS

### 8.1 Archived Implementations (Must Preserve)

| Archive | Location | Recovery Priority |
|---------|----------|-------------------|
| Room 3 Retribution (pre-rebrand) | `archive/room_core_reference/` | **CRITICAL** — Restore S3 |
| LawGic (pre-rebrand) | `origin/feature/rebrand:src/rooms/room2_lawgic/` | **CRITICAL** — Restore S2 |
| Buzzkill Fixes (4 files) | `origin/feature/rebrand:src/burners/buzzkill_*_fix.cpp` | HIGH — Stability |
| Mesh Socket Enhancements | `origin/mesh/socket-layer:` | HIGH — Transport |
| D2 Deleted Build System | Parent of `45f5972` | MEDIUM — Reference |

### 8.2 Forward Compatibility

| Requirement | Implementation |
|-------------|----------------|
| Room 0-5 socket paths unchanged | Preserve existing paths |
| FlexToken wire format unchanged | 10-byte format preserved |
| Warrant/GreenLight structs unchanged | Preserve field layout |
| UnixRelay message format unchanged | Preserve wire format |
| Python Judge/ERM socket paths unchanged | Preserve paths |

---

## 9. MIGRATION SEQUENCE (Dependency Order)

### Phase 1: Preservation & Preparation
1. ✅ Archive `feature/rebrand`, `mesh/socket-layer`, `organize-files` branches
2. ✅ Commit `tests/CMakeLists.txt` (adds test_room2)
3. ✅ Commit `censor.cpp` local changes (FC_FLOW)
4. ✅ Remove Python Judge `TEST_MODE`, externalize `SECRET_KEY`, fix socket perms

### Phase 2: Core Restoration (Dependency Order)
1. **Restore S2 LawGic** from main → rebrand S2 (depends on: TokenEngine, ERM, Buzzkill, UnixRelay)
2. **Restore S3 Retribution** from archive → rebrand S3 (depends on: TokenEngine, ERM, Buzzkill, UnixRelay, S2)
3. **Restore S3 Metrics/Command** from archive (depends on: S3 base)
4. **Wire JudgeBridge + ERMBridge** into daemon (depends on: Python services fixed)

### Phase 3: Architecture Migration
4. **Adopt Sector Base Class** (`src/core/sector.cpp/h`) — all sectors inherit
5. **Migrate Rooms 1,4,5** to S1, S4, S5 (equivalent implementations)
6. **Adopt Rebrand CMake Structure** — monolithic with 4 executables
6. **Link All 6 Sectors** in `sovereign` executable
7. **Add New Executables** — `unleashed`, `sovereign_shield`, `decoy_adapter`

### Phase 4: Transport & Security
8. **Integrate mesh/socket-layer** — HKDF, AEAD, NonceStore, transfer tokens
9. **Remove TEST_MODE** from Python Judge
10. **Externalize SECRET_KEY** from Python Judge
11. **Fix Socket Permissions** — 0700 not 0666
12. **Remove War Mode Bypass** from GreenLightTrigger
13. **Implement Warrant/GL Signature Verification** in GreenLightTrigger
14. **Fix LawGic 3FA Crypto** — call `TokenEngine::verify_flex()` + UndisputedCoin HMAC

### Phase 5: Advanced Features
15. **Implement AV_IN / AV_OUT** (TuRF)
16. **Implement 8CV Tick Scheduler** — 8-core loops at 3.7Hz
17. **Fix ExecutorNode XOR→HMAC** (Triage Monitus)
18. **Replace D4 ERM Stub** with real ERM
19. **Implement S2 Evo Fuse** — Full Judge authority
20. **Implement S3 Vortex** — Full first responder

---

## 10. BREAKING CHANGES SUMMARY

| Change | Type | Impact | Mitigation |
|--------|------|--------|------------|
| Room → Sector rename | Source rename | All room code | Automated rename + manual review |
| RoomCore → Sector base class | API change | All room/sector code | Base class extraction |
| `fc_flow_core.cpp/h` removed | Removal | Any FCFlowCore users | Replace with sector model |
| Room 0 implicit → S0 explicit | Architecture | Daemon entry, S0 sector | Explicit S0 sector |
| 4 executables vs 1 daemon | Build/Deploy | Deployment scripts | Update deployment |
| Python services fixed | Security | No interface change | TEST_MODE removal |
| Warrant/GL signature verify | Security | GreenLightTrigger callers | Add verification calls |

---

*Prepared by: Phase 3 Architecture Investigation Agent*  
*Date: 2026-12-05*  
*Authority: Founder — Juan Jaime Rivera Zamorano*  
*File: `/root/FlowStation-CommandCenter/repos/AI-FlowStation/phase3_reports/PEU_RENAME_AND_MIGRATION_DEPENDENCY_MAP.md`*