# SECTOR2_SOURCE_EVIDENCE_INDEX.md
## Sector 2 — Source Evidence Index

**Mission**: S2-E01-L
**Date**: 2026-12-01
**Agent**: Nemotron 3.5 Lightning

---

## PURPOSE

Every claim in the intelligence report is traceable to specific source files, line numbers, and commit hashes. This index provides the evidence backbone.

---

## DIVISION 1: SOVEREIGN_PEU — KEY EVIDENCE

### LawGic Judge (Authoritative)
| Claim | File | Lines | Commit |
|-------|------|-------|--------|
| 1,060-line complete Judge | `src/rooms/room2_lawgic/room_core.cpp` | 1-1060 | `6957962` |
| Judge header with enums | `src/rooms/room2_lawgic/room_core.h` | 1-512 | `6957962` |
| `validate_3fa()` boolean only | `src/rooms/room2_lawgic/room_core.cpp` | 357-373 | `6957962` |
| `issue_warrant()` requires 3FA | `src/rooms/room2_lawgic/room_core.cpp` | 394-419 | `6957962` |
| `issue_green_light()` non-empty warrant only | `src/rooms/room2_lawgic/room_core.cpp` | 420-440 | `6957962` |
| Threat scoring L1–L5 | `src/rooms/room2_lawgic/room_core.cpp` | 443-560 | `6957962` |
| `process_room3_override()` token non-empty | `src/rooms/room2_lawgic/room_core.cpp` | 665-724 | `6957962` |
| `handle_room_fall()` two_fa = ptr check | `src/rooms/room2_lawgic/room_core.cpp` | 726-800 | `6957962` |
| `justice_log()` std::hash | `src/rooms/room2_lawgic/room_core.cpp` | 931-1000 | `6957962` |
| Judge status machine | `src/rooms/room2_lawgic/room_core.h` | 60-80 | `6957962` |
| Court score decay | `src/rooms/room2_lawgic/room_core.cpp` | 560-660 | `6957962` |
| AVP self-destruct | `src/rooms/room2_lawgic/room_core.cpp` | 253-261 | `6957962` |

### feature/rebrand Deletes LawGic
| Claim | Evidence |
|-------|----------|
| 1,525 lines deleted | `git diff --stat main..feature/rebrand` shows `src/rooms/room2_lawgic/room_core.cpp` -1060, `room_core.h` -464 |
| EvoFuse stub added | `git show feature/rebrand:src/sectors/s2_evo_fuse/evo_fuse.cpp` (58 lines, TODO) |
| sector.hpp "formerly RoomCore" | `git show feature/rebrand:src/core/sector.hpp` line 48 |

### Python Judge Server
| Claim | File | Lines |
|-------|------|-------|
| Hardcoded SECRET_KEY | `python/sovereign/judge_server.py` | 23 |
| TEST_MODE bypass | `python/sovereign/judge_server.py` | 25-26, 150 |
| Socket chmod 0666 | `python/sovereign/judge_server.py` | 47 |
| HMAC-SHA256 ruling sig | `python/sovereign/judge_server.py` | 165-178 |
| _validate_token() TEST_MODE | `python/sovereign/judge_server.py` | 148-155 |

### ERM Bridge Mock Fallback
| Claim | File | Lines |
|-------|------|-------|
| Mock `{"score":0.90,"passed":true}` | `src/integration/erm_bridge.cpp` | 154-158 |

### GreenLightTrigger
| Claim | File | Lines |
|-------|------|-------|
| War Mode bypass | `src/integration/green_light_trigger.cpp` | 172-179 |
| `validate_green_light()` structural | `src/integration/green_light_trigger.cpp` | 236-249 |
| `Warrant::valid()` / `GreenLight::valid()` | `src/core/mesh_types.h` | 22-32, 10-20 |

### Buzzkill
| Claim | File | Lines |
|-------|------|-------|
| Requires warrant+GL | `src/burners/buzzkill.cpp` | 83-110 |
| Zero-tolerance IncidentType | `src/burners/buzzkill.cpp` | 182-222 |
| SIT escalation at 3 | `src/burners/buzzkill.cpp` | 332-365 |

### PredatorGate
| Claim | File | Lines |
|-------|------|-------|
| HMAC birth | `src/burners/predator_gate.cpp` | 44-61 |
| HMAC verify on admit | `src/burners/predator_gate.cpp` | 107-109 |
| Replay (sequence set) | `src/burners/predator_gate.cpp` | 120-125 |
| Strike 3→burn | `src/burners/predator_gate.cpp` | 125-131 |

### Daemon Only Compiles Room 2
| Claim | File | Lines |
|-------|------|-------|
| CMakeLists.txt only room2_lawgic | `src/daemon/CMakeLists.txt` | 8 |
| GL/ERM callbacks log-only | `src/daemon/sovereign_daemon.cpp` | 116-135 |

---

## DIVISION 2: SOVEREIGN_FC_FLOWSTATION — KEY EVIDENCE

### 8CV Engine (Python)
| Claim | File | Lines |
|-------|------|-------|
| R2 = EvoFuse hub | `FlowStation-v1.1.0-FC_FLOW.py` | 92, 105 |
| Figure-8 topology | `FlowStation-v1.1.0-FC_FLOW.py` | 99-101 |
| CrossoverValidator entropy gates | `FlowStation-v1.1.0-FC_FLOW.py` | 405-480 |
| HealthScorer grace + tiers | `FlowStation-v1.1.0-FC_FLOW.py` | 491-598 |

### Burner Gate (Python Incomplete)
| Claim | File | Lines |
|-------|------|-------|
| `admit()` set membership only | `burner/burner_gate.py` | 51 |
| `hmac_key` stored unused | `burner/burner_ipc.py` | 74 |

### PredatorGate (C++ Production)
| Claim | File | Lines |
|-------|------|-------|
| HMAC verify on admit | `predator_gate/src/predator_gate.cpp` | 107-109 |
| Replay detection | `predator_gate/src/predator_gate.cpp` | 120-125 |
| Strike 3→burn | `predator_gate/src/predator_gate.cpp` | 125-131 |

### Organize-Files Deletes Core
| Claim | Evidence |
|-------|----------|
| Deletes predator_gate/ | `git diff --name-status main..organize-files \| grep '^D'` |
| Deletes burner/ | Same |
| Deletes main engine | Same |

---

## DIVISION 3: TRIAGE_MONITUS — KEY EVIDENCE

### HMAC vs XOR Mismatch
| Claim | File | Lines |
|-------|------|-------|
| `generate_proof_signature()` HMAC | `src/sectors/s0_monitus/monitus_proof_engine.cpp` | 122-159 |
| `verify_proof_signature()` XOR | `src/sectors/s5_executor/executor_node.cpp` | 71-90 |
| Tests construct XOR signatures | `tests/test_dialysis_system.cpp` | 131, 167, 226 |
| Tests construct XOR signatures | `tests/test_executor_order_bound.cpp` | 42 |

### Dual Witness Architecture
| Claim | File | Lines |
|-------|------|-------|
| 6-component HMAC derivation | `src/sectors/s0_monitus/monitus_proof_engine.cpp` | 57-120 |
| SHA-256 Witness B | `src/sectors/s3_crossover/crossover_node.cpp` | 25-55 |
| Crossover validation (cycle + timing) | `src/sectors/s3_crossover/crossover_node.cpp` | 57-80 |

### Sector 4 Interceptor (Unbuilt)
| Claim | File | Lines |
|-------|------|-------|
| Honeypot tokens, proof rotation | `src/sectors/s0_monitus/sector4_interceptor.hpp` | 1-120 |
| Not in CMakeLists.txt | `CMakeLists.txt` | — |

### Attack Claims vs Tests
| Claim | Evidence |
|-------|----------|
| "900,867 attacks blocked" | `README.md` lines 17, 124-125, 148, 319, 400, 535 |
| Actual test scenarios | `tests/test_attack_scenarios.cpp` — only 3 tests (replay, desync, valid) |

### Rebrand Commit
| Claim | Evidence |
|-------|----------|
| Sovereign Mesh → Triage Monitus | `git show 5dcbe7b` — commit message + stats |
| Namespace sovereign → triage | `git show 5dcbe7b -- src/core/triage_types.hpp` |

---

## DIVISION 4: FC_FLOW- — KEY EVIDENCE

### Sector Stubs (All 23 Lines)
| Claim | File | Lines |
|-------|------|-------|
| S2 EvoFuse stub | `core_engine/src/sectors/s2_evofuse.cpp` | 1-23 |
| Module EvoFuse stub | `modules/EvoFuse/evofuse.cpp` | 1-23 |
| README "Status: STUB" | `modules/EvoFuse/README.md` | 6 |

### Censor (Real, Unwired)
| Claim | File | Lines |
|-------|------|-------|
| 1,087-line implementation | `core_engine/src/enforcement/censor.cpp` | 1-1087 |
| Requires warrant+GL | `core_engine/src/enforcement/censor.cpp` | 88-110 |
| SECTOR_NAMES[2] = "16_LawGic" | `core_engine/src/enforcement/censor.cpp` | 34 |
| ERM stub wired in CMake | `core_engine/CMakeLists.txt` + `erm_stub.hpp` | — |

### ERM Stub (Non-Functional)
| Claim | File | Lines |
|-------|------|-------|
| All methods return false/empty | `core_engine/include/fc_flow/enforcement/erm_stub.hpp` | 1-40 |

### CrossBolt (libsodium)
| Claim | File | Lines |
|-------|------|-------|
| `crypto_auth_hmacsha256` PIN A/B | `core_engine/src/crypto/crossbolt.cpp` | 1-220 |
| Replay/stale protection | `core_engine/src/crypto/crossbolt.cpp` | 60-120 |

### CMake Builds Only Subset
| Claim | File | Lines |
|-------|------|-------|
| `fc_flow_core` sources | `core_engine/CMakeLists.txt` | 18-22 |
| Tests built | `core_engine/CMakeLists.txt` | 40-80 |
| Sectors/engine/predator/fuel NOT built | `core_engine/CMakeLists.txt` | — |

### Test Failures (Censor)
| Claim | Evidence |
|-------|----------|
| 3/10 Censor tests FAIL | `core_engine/build/Testing/Temporary/LastTest.log` lines 157, 233, 314 |
| Expect NO_WARRANT, get EXECUTED | Same log lines 142-150, 223-231 |

### Git History
| Claim | Evidence |
|-------|----------|
| Initial commit `f5e9cdb` → current | `git diff --stat f5e9cdb..31a6b68` |
| All sectors/modules added in one commit | Same diff shows all sector/module files |

---

## CROSS-DIVISION EVIDENCE

### Buzzkill → Censor Rebrand
| Claim | Evidence |
|-------|----------|
| Header comment "SOVEREIGN PEU — CENSOR" | `core_engine/src/enforcement/censor.cpp` line 5 |
| Mode mapping identical | `censor.cpp` MODE_NAMES vs `buzzkill.cpp` MODE_NAMES |
| Escalation at 3 | `censor.cpp` CASE_ESCALATE_AT=3 vs `buzzkill.cpp` ZAP_ESCALATE_AT=3 |
| SIT sector 5 | `censor.cpp` SIT_SECTOR=5 vs `buzzkill.cpp` SIT_ROOM=5 |

### PredatorGate Pattern Consistency
| Division | File | Namespace |
|----------|------|-----------|
| D1 | `src/burners/predator_gate.cpp` | `mesh::` |
| D2 | `predator_gate/src/predator_gate.cpp` | `burner::` |
| D4 | `core_engine/src/burner/predator_gate.cpp` | `fc_flow::burner::` |

### EvoFuse Name Origin Uncertain
| Division | Usage | File |
|----------|-------|------|
| D2 main | "R2 EvoFuse — HUB, encodes both loops" | `FlowStation-v1.1.0-FC_FLOW.py` line 105 |
| D1 rebrand | Deletes LawGic, adds EvoFuse stub | `git diff main..feature/rebrand` |
| D4 main | Sector 2 EvoFuse stub | `core_engine/src/sectors/s2_evofuse.cpp` |

---

## VERIFICATION CHECKLIST

- [ ] All line numbers verified against current HEAD of each branch
- [ ] All commit hashes match inspected branches
- [ ] All file paths exist in repositories
- [ ] No fabricated evidence — all claims traceable to source
- [ ] Uncertain mappings explicitly marked

---

**END OF SOURCE EVIDENCE INDEX**