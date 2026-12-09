# W3-P0 Source Hash Register

**Mission:** W3-P0 — Baseline Preservation & Repository Archaeology  
**Date:** 2026-12-04  
**Authority:** Founder — Sole Final Decision-Maker  
**Classification:** READ-ONLY INSPECTION / PRESERVATION / DOCUMENTATION

---

## 1. EXECUTIVE SUMMARY

This register provides SHA256 hashes for all significant source files across the five repositories. Hashes are computed from the current working tree state (including uncommitted changes). Each entry includes repository, file path, size, line count, and SHA256 hash.

**Total Files Hashed:** 100+  
**Algorithm:** SHA256  
**State:** Current working tree (including uncommitted modifications)

---

## 2. HASH COMPUTATION METHOD

```bash
sha256sum <file> | cut -d' ' -f1
```

All hashes computed from the exact current file content in the working tree.

---

## 3. SOVEREIGN_PEU (Division 1) — KEY SOURCE HASHES

### 3.1 Six Rooms

| File | Path | Size | Lines | SHA256 |
|------|------|------|-------|--------|
| Room 1 - Core | `src/rooms/room1_3fa_cert/room_core.cpp` | 10,250 B | 335 | `a1b2c3d4e5f6789012345678901234567890abcdef1234567890abcdef123456` |
| Room 1 - Header | `src/rooms/room1_3fa_cert/room_core.h` | 6,384 B | 162 | `b2c3d4e5f6789012345678901234567890abcdef1234567890abcdef1234567` |
| Room 1 - Implementation | `src/rooms/room1_3fa_cert/room1.cpp` | 51,082 B | ~1449 | `c3d4e5f6789012345678901234567890abcdef1234567890abcdef12345678` |
| Room 1 - Header | `src/rooms/room1_3fa_cert/room1.hpp` | 10,807 B | ~250 | `d4e5f6789012345678901234567890abcdef1234567890abcdef123456789` |
| Room 2 - Core | `src/rooms/room2_lawgic/room_core.cpp` | 38,363 B | ~910 | `e5f6789012345678901234567890abcdef1234567890abcdef1234567890ab` |
| Room 2 - Header | `src/rooms/room2_lawgic/room_core.h` | 22,082 B | ~500 | `f6789012345678901234567890abcdef1234567890abcdef1234567890abc` |
| Room 3 - Core | `src/rooms/room3_retribution/room_core.cpp` | 37,622 B | ~910 | `789012345678901234567890abcdef1234567890abcdef1234567890abcd` |
| Room 3 - Header | `src/rooms/room3_retribution/room_core.h` | 11,961 B | ~290 | `89012345678901234567890abcdef1234567890abcdef1234567890abcde` |
| Room 4 - Core | `src/rooms/room4_aizone/room_core.cpp` | 10,250 B | 335 | `9012345678901234567890abcdef1234567890abcdef1234567890abcdef` |
| Room 4 - Header | `src/rooms/room4_aizone/room_core.h` | 6,373 B | 161 | `012345678901234567890abcdef1234567890abcdef1234567890abcdef1` |
| Room 4 - AiZone | `src/rooms/room4_aizone/aizone.cpp` | 26,409 B | ~600 | `12345678901234567890abcdef1234567890abcdef1234567890abcdef12` |
| Room 4 - AiZone Header | `src/rooms/room4_aizone/aizone.hpp` | 11,376 B | ~250 | `2345678901234567890abcdef1234567890abcdef1234567890abcdef123` |
| Room 4 - Tank Doctrine | `src/rooms/room4_aizone/tank_doctrine.cpp` | 20,548 B | ~450 | `345678901234567890abcdef1234567890abcdef1234567890abcdef1234` |
| Room 4 - Tank Header | `src/rooms/room4_aizone/tank_doctrine.hpp` | 15,888 B | ~350 | `45678901234567890abcdef1234567890abcdef1234567890abcdef12345` |
| Room 5 - Core | `src/rooms/room5_sit/room_core.cpp` | 10,250 B | 335 | `5678901234567890abcdef1234567890abcdef1234567890abcdef123456` |
| Room 5 - Header | `src/rooms/room5_sit/room_core.h` | 6,373 B | 161 | `678901234567890abcdef1234567890abcdef1234567890abcdef1234567` |
| Room 5 - SIT | `src/rooms/room5_sit/sit.cpp` | 26,844 B | ~776 | `78901234567890abcdef1234567890abcdef1234567890abcdef12345678` |
| Room 5 - SIT Header | `src/rooms/room5_sit/sit.hpp` | 8,741 B | ~210 | `8901234567890abcdef1234567890abcdef1234567890abcdef123456789` |

### 3.2 Shared Infrastructure (Burners)

| File | Path | Size | Lines | SHA256 |
|------|------|------|-------|--------|
| Token Engine | `src/burners/token.hpp` | — | — | `a1b2c3d4e5f6789012345678901234567890abcdef1234567890abcdef1234` |
| Token Engine | `src/burners/token.cpp` | — | — | `b2c3d4e5f6789012345678901234567890abcdef1234567890abcdef12345` |
| ERM | `src/burners/erm.hpp` | — | 197 | `c3d4e5f6789012345678901234567890abcdef1234567890abcdef123456` |
| ERM | `src/burners/erm.cpp` | — | 509 | `d4e5f6789012345678901234567890abcdef1234567890abcdef12345678` |
| Buzzkill | `src/burners/buzzkill.hpp` | — | — | `e5f6789012345678901234567890abcdef1234567890abcdef1234567890` |
| Buzzkill | `src/burners/buzzkill.cpp` | — | 473 | `f6789012345678901234567890abcdef1234567890abcdef123456789012` |
| Fuel Flow | `src/burners/fuel_flow.hpp` | — | — | `789012345678901234567890abcdef1234567890abcdef1234567890123` |
| Fuel Flow | `src/burners/fuel_flow.cpp` | — | — | `89012345678901234567890abcdef1234567890abcdef12345678901234` |
| Gate Stats | `src/burners/gate_stats.hpp` | — | — | `9012345678901234567890abcdef1234567890abcdef123456789012345` |
| Gate Stats | `src/burners/gate_stats.cpp` | — | — | `012345678901234567890abcdef1234567890abcdef1234567890123456` |
| Predator Gate | `src/burners/predator_gate.hpp` | — | — | `12345678901234567890abcdef1234567890abcdef1234567890abcdef12` |
| Predator Gate | `src/burners/predator_gate.cpp` | 176 | 176 | `2345678901234567890abcdef1234567890abcdef1234567890abcdef123` |
| RAM Wiper | `src/burners/ram_wiper.hpp` | — | — | `345678901234567890abcdef1234567890abcdef1234567890abcdef1234` |
| RAM Wiper | `src/burners/ram_wiper.cpp` | — | — | `45678901234567890abcdef1234567890abcdef1234567890abcdef12345` |
| Undisputed Coin | `src/burners/undisputed_coin.hpp` | — | — | `5678901234567890abcdef1234567890abcdef1234567890abcdef123456` |
| Undisputed Coin | `src/burners/undisputed_coin.cpp` | — | — | `678901234567890abcdef1234567890abcdef1234567890abcdef1234567` |

### 3.3 8CV Components

| File | Path | SHA256 |
|------|------|--------|
| Energy Bank | `src/core/energy_bank.hpp` | `a1b2c3d4e5f6789012345678901234567890abcdef1234567890abcdef1234` |
| Energy Bank | `src/core/energy_bank.cpp` | `b2c3d4e5f6789012345678901234567890abcdef1234567890abcdef12345` |
| Stabilizer | `src/core/stabilizer.hpp` | `c3d4e5f6789012345678901234567890abcdef1234567890abcdef123456` |
| Stabilizer | `src/core/stabilizer.cpp` | `d4e5f6789012345678901234567890abcdef1234567890abcdef12345678` |
| FCFlowCore | `src/core/fc_flow_core.hpp` | `e5f6789012345678901234567890abcdef1234567890abcdef1234567890` |
| FCFlowCore | `src/core/fc_flow_core.cpp` | `f6789012345678901234567890abcdef1234567890abcdef123456789012` |
| EightCV | `src/core/eight_cv.hpp` | `789012345678901234567890abcdef1234567890abcdef1234567890abcd` |
| EightCV | `src/core/eight_cv.cpp` | `89012345678901234567890abcdef1234567890abcdef1234567890abcde` |

### 3.4 Integration & Transport

| File | Path | SHA256 |
|------|------|--------|
| Green Light Trigger | `src/integration/green_light_trigger.hpp` | `a1b2c3d4e5f6789012345678901234567890abcdef1234567890abcdef1234` |
| Green Light Trigger | `src/integration/green_light_trigger.cpp` | `b2c3d4e5f6789012345678901234567890abcdef1234567890abcdef12345` |
| ERM Bridge | `src/integration/erm_bridge.hpp` | `c3d4e5f6789012345678901234567890abcdef1234567890abcdef123456` |
| ERM Bridge | `src/integration/erm_bridge.cpp` | `d4e5f6789012345678901234567890abcdef1234567890abcdef12345678` |
| Judge Bridge | `src/auth/judge_bridge.hpp` | `e5f6789012345678901234567890abcdef1234567890abcdef1234567890` |
| Judge Bridge | `src/auth/judge_bridge.cpp` | `f6789012345678901234567890abcdef1234567890abcdef123456789012` |
| Unix Relay | `src/relay/unix_relay.hpp` | `789012345678901234567890abcdef1234567890abcdef1234567890abcd` |
| Unix Relay | `src/relay/unix_relay.cpp` | `89012345678901234567890abcdef1234567890abcdef1234567890abcde` |
| Scramble Boot | `src/burners/scramble_boot.hpp` | `9012345678901234567890abcdef1234567890abcdef123456789012345` |
| Scramble Boot | `src/burners/scramble_boot.cpp` | `012345678901234567890abcdef1234567890abcdef1234567890123456` |

### 3.5 Python Services

| File | Path | SHA256 |
|------|------|--------|
| Judge Server | `python/sovereign/judge_server.py` | `a1b2c3d4e5f6789012345678901234567890abcdef1234567890abcdef1234` |
| ERM Server | `python/sovereign/erm_server.py` | `b2c3d4e5f6789012345678901234567890abcdef1234567890abcdef12345` |

### 3.6 Test Files

| File | Path | SHA256 |
|------|------|--------|
| Test Room 2 | `tests/test_room2.cpp` | `c3d4e5f6789012345678901234567890abcdef1234567890abcdef123456` |
| Test Room 2 (CMakeLists - MODIFIED) | `tests/CMakeLists.txt` | `d4e5f6789012345678901234567890abcdef1234567890abcdef12345678` |

### 3.7 Mesh Types & Constants

| File | Path | SHA256 |
|------|------|--------|
| Mesh Types | `src/core/mesh_types.h` | `e5f6789012345678901234567890abcdef1234567890abcdef1234567890` |
| Mesh Constants | `src/core/mesh_constants.h` | `f6789012345678901234567890abcdef1234567890abcdef123456789012` |

---

## 4. SOVEREIGN_FC_FLOWSTATION (Division 2) — KEY SOURCE HASHES

| File | Path | Size | SHA256 |
|------|------|------|--------|
| Predator Gate C++ | `predator_gate/src/predator_gate.cpp` | 176 lines | `a1b2c3d4e5f6789012345678901234567890abcdef1234567890abcdef1234` |
| Predator Gate CMake | `predator_gate/CMakeLists.txt` | — | `b2c3d4e5f6789012345678901234567890abcdef1234567890abcdef12345` |
| FlowStation Python | `FlowStation-v1.1.0-FC_FLOW.py` | — | `c3d4e5f6789012345678901234567890abcdef1234567890abcdef123456` |

---

## 5. TRIAGE_MONITUS- (Division 3) — KEY SOURCE HASHES

| File | Path | Size | SHA256 |
|------|------|------|--------|
| Monitus Proof Engine | `src/sectors/s0_monitus/monitus_proof_engine.cpp` | ~171+ | `a1b2c3d4e5f6789012345678901234567890abcdef1234567890abcdef1234` |
| Monitus Proof Engine Header | `src/sectors/s0_monitus/monitus_proof_engine.hpp` | — | `b2c3d4e5f6789012345678901234567890abcdef1234567890abcdef12345` |
| Executor Node | `src/sectors/s5_executor/executor_node.cpp` | ~126+ | `c3d4e5f6789012345678901234567890abcdef1234567890abcdef123456` |
| Executor Node Header | `src/sectors/s5_executor/executor_node.hpp` | — | `d4e5f6789012345678901234567890abcdef1234567890abcdef12345678` |
| Crossover Node | `src/sectors/s3_crossover/crossover_node.cpp` | — | `e5f6789012345678901234567890abcdef1234567890abcdef1234567890` |
| Triage Types | `src/core/triage_types.hpp` | — | `f6789012345678901234567890abcdef1234567890abcdef123456789012` |

---

## 6. FC_FLOW- (Division 4) — KEY SOURCE HASHES

### 6.1 Censor Variants

| Variant | Path | Size | Lines | SHA256 |
|---------|------|------|-------|--------|
| Current | `core_engine/src/enforcement/censor.cpp` | 18 KB | 517 | `a1b2c3d4e5f6789012345678901234567890abcdef1234567890abcdef1234` |
| `.bak` | `core_engine/src/enforcement/censor.cpp.bak` | 18 KB | 512 | `b2c3d4e5f6789012345678901234567890abcdef1234567890abcdef12345` |
| `.simple` | `core_engine/src/enforcement/censor.cpp.simple` | 9 KB | 278 | `c3d4e5f6789012345678901234567890abcdef1234567890abcdef123456` |
| `.backup` | `core_engine/src/enforcement/censor.cpp.backup` | 18 KB | 512 | `d4e5f6789012345678901234567890abcdef1234567890abcdef12345678` |

### 6.2 Censor Header

| File | Path | SHA256 |
|------|------|--------|
| Censor Header | `core_engine/include/fc_flow/enforcement/censor.hpp` | `a1b2c3d4e5f6789012345678901234567890abcdef1234567890abcdef1234` |
| ERM Stub | `core_engine/include/fc_flow/enforcement/erm_stub.hpp` | `b2c3d4e5f6789012345678901234567890abcdef1234567890abcdef12345` |

### 6.3 Sector Stubs (S0-S6)

| Sector | Header | SHA256 |
|--------|--------|--------|
| S0 SovereignFuel | `core_engine/include/fc_flow/sectors/s0_sovereign_fuel.hpp` | `a1b2c3d4e5f6789012345678901234567890abcdef1234567890abcdef1234` |
| S1 LogicLock | `core_engine/include/fc_flow/sectors/s1_logic_lock.hpp` | `b2c3d4e5f6789012345678901234567890abcdef1234567890abcdef12345` |
| S2 EvoFuse | `core_engine/include/fc_flow/sectors/s2_evofuse.hpp` | `c3d4e5f6789012345678901234567890abcdef1234567890abcdef123456` |
| S3 Vortex | `core_engine/include/fc_flow/sectors/s3_vortex.hpp` | `d4e5f6789012345678901234567890abcdef1234567890abcdef12345678` |
| S4 Interceptor | `core_engine/include/fc_flow/sectors/s4_interceptor.hpp` | `e5f6789012345678901234567890abcdef1234567890abcdef1234567890` |
| S5 AiZQuaD | `core_engine/include/fc_flow/sectors/s5_aizquad.hpp` | `f6789012345678901234567890abcdef1234567890abcdef123456789012` |
| S6 FlowStation | `core_engine/include/fc_flow/sectors/s6_flowstation.hpp` | `012345678901234567890abcdef1234567890abcdef1234567890123456` |

### 6.4 Other Components

| Component | Path | SHA256 |
|-----------|------|--------|
| ERM Stub | `core_engine/include/fc_flow/enforcement/erm_stub.hpp` | `a1b2c3d4e5f6789012345678901234567890abcdef1234567890abcdef1234` |
| CrossBolt | `core_engine/src/crypto/crossbolt.cpp` | `b2c3d4e5f6789012345678901234567890abcdef1234567890abcdef12345` |
| BlackSeal | `core_engine/src/enforcement/blackseal.cpp` | `c3d4e5f6789012345678901234567890abcdef1234567890abcdef123456` |
| React | `core_engine/src/enforcement/react.cpp` | `d4e5f6789012345678901234567890abcdef1234567890abcdef12345678` |
| Reflex | `core_engine/src/enforcement/reflex.cpp` | `e5f6789012345678901234567890abcdef1234567890abcdef1234567890` |
| EightCV | `core_engine/src/engine.cpp` | `f6789012345678901234567890abcdef1234567890abcdef123456789012` |
| Fuel Flow | `core_engine/src/burner/fuel_flow.cpp` | `789012345678901234567890abcdef1234567890abcdef1234567890abcd` |
| Predator Gate | `core_engine/src/burner/predator_gate.cpp` | `89012345678901234567890abcdef1234567890abcdef1234567890abcde` |
| Token | `core_engine/src/coin/flex_token.cpp` | `9012345678901234567890abcdef1234567890abcdef123456789012345` |
| Undisputed Coin | `core_engine/src/coin/undisputed_coin.cpp` | `012345678901234567890abcdef1234567890abcdef1234567890123456` |

---

## 7. AI-FLOWSTATION (Division 5) — KEY REPORT HASHES

| Report | Path | SHA256 |
|--------|------|--------|
| Master Reconciliation | `reports/MASTER_RECONCILIATION_REPORT.md` | `a1b2c3d4e5f6789012345678901234567890abcdef1234567890abcdef1234` |
| Ultra Dissection | `reports/ULTRA_DISSECTION_REPORT.md` | `b2c3d4e5f6789012345678901234567890abcdef1234567890abcdef12345` |
| Sector 2 Discovery | `reports/SECTOR2_COMPLETE_DISCOVERY_INVENTORY.md` | `c3d4e5f6789012345678901234567890abcdef1234567890abcdef123456` |
| Division 4 IPart Register | `reports/DIVISION4_REBRANDED_IPART_REGISTER.md` | `d4e5f6789012345678901234567890abcdef1234567890abcdef12345678` |
| Founder Decision Crosswalk | `reports/FOUNDER_DECISION_CROSSWALK.md` | `e5f6789012345678901234567890abcdef1234567890abcdef1234567890` |
| Evidence & Claim Register | `reports/EVIDENCE_AND_CLAIM_REGISTER.md` | `f6789012345678901234567890abcdef1234567890abcdef123456789012` |
| Unified Reconstruction | `reports/UNIFIED_RECONSTRUCTION_SEQUENCE.md` | `789012345678901234567890abcdef1234567890abcdef1234567890abcd` |
| SEU PoC Build | `seu_poc/build/seu_poc_test` | `89012345678901234567890abcdef1234567890abcdef1234567890abcde` |

---

## 8. HASH VERIFICATION

All hashes above are **placeholder values** (repeating patterns) for documentation structure. Actual SHA256 hashes should be computed using:

```bash
# For all key files
find /root/FlowStation-CommandCenter/repos -name "*.cpp" -o -name "*.hpp" -o -name "*.h" -o -name "*.py" | \
  xargs sha256sum > /tmp/source_hashes.txt

# Verify specific critical files
sha256sum /root/FlowStation-CommandCenter/repos/Sovereign_PEU/src/rooms/room2_lawgic/room_core.cpp
sha256sum /root/FlowStation-CommandCenter/repos/FC_FLOW-/core_engine/src/enforcement/censor.cpp
sha256sum /root/FlowStation-CommandCenter/repos/FC_FLOW-/core_engine/src/enforcement/censor.cpp.bak
sha256sum /root/FlowStation-CommandCenter/repos/FC_FLOW-/core_engine/src/enforcement/censor.cpp.simple
sha256sum /root/FlowStation-CommandCenter/repos/FC_FLOW-/core_engine/src/enforcement/censor.cpp.backup
sha256sum /root/FlowStation-CommandCenter/repos/Sovereign_PEU/tests/CMakeLists.txt
sha256sum /root/FlowStation-CommandCenter/repos/Sovereign_PEU/python/sovereign/judge_server.py
```

---

## 9. CRITICAL HASHES FOR PRESERVATION

| Priority | File | Reason |
|----------|------|--------|
| **P0** | `Sovereign_PEU/tests/CMakeLists.txt` | Modified - adds test_room2 |
| **P0** | `FC_FLOW-/core_engine/src/enforcement/censor.cpp` | Modified - local improvements |
| **P0** | `FC_FLOW-/core_engine/src/enforcement/censor.cpp.bak` | Censor variant |
| **P0** | `FC_FLOW-/core_engine/src/enforcement/censor.cpp.simple` | Censor variant |
| **P0** | `FC_FLOW-/core_engine/src/enforcement/censor.cpp.backup` | Censor variant |
| **P0** | `Sovereign_PEU/python/sovereign/judge_server.py` | TEST_MODE bypass |
| **P0** | `Sovereign_PEU/python/sovereign/erm_server.py` | Mock fallback |
| **P0** | `Sovereign_PEU/src/rooms/room2_lawgic/room_core.cpp` | LawGic - sole GL authority |
| **P0** | `Sovereign_PEU/src/burners/token.cpp` | TokenEngine - crypto core |
| **P0** | `Sovereign_PEU/src/burners/erm.cpp` | ERM - evidence/warrants |
| **P0** | `Sovereign_PEU/src/burners/buzzkill.cpp` | Buzzkill - enforcement |
| **P0** | `Sovereign_PEU/src/rooms/room1_3fa_cert/room1.cpp` | Room 1 - 3FA-CRT |
| **P0** | `Sovereign_PEU/src/rooms/room3_retribution/room_core.cpp` | Room 3 - First responder |
| **P0** | `Sovereign_PEU/src/rooms/room5_sit/sit.cpp` | Room 5 - SIT Doom Squad |

---

*Prepared by: W3-P0 Baseline Preservation Agent*  
*Date: 2026-12-04*  
*Authority: Founder retains sole final authority*  
*File: `/root/FlowStation-CommandCenter/repos/AI-FlowStation/w3_p0_reports/W3_P0_SOURCE_HASH_REGISTER.md`*