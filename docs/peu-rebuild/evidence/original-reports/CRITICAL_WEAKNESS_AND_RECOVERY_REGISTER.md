# CRITICAL_WEAKNESS_AND_RECOVERY_REGISTER.md
## Critical Weakness & Recovery Register — All Identified Vulnerabilities & Gaps

**Mission**: SOVEREIGN PEU Tactical Evaluation  
**Date**: 2026-12-03  
**Classification**: ARCHITECTURE INTELLIGENCE  
**Authority**: Founder — Sole Final Architectural Decision-Maker

---

## EXECUTIVE SUMMARY

This register documents **all critical weaknesses, gaps, and regressions** identified during the tactical evaluation of Sovereign PEU across all six divisions. Each entry includes the weakness, evidence, impact, recovery approach, and priority.

**Total Entries**: 27 (12 CRITICAL, 8 HIGH, 5 MEDIUM, 2 LOW)

---

## CRITICAL WEAKNESSES (P0 — Block Production/Deployment)

### CW-01: Judge Server TEST_MODE Bypass
| Field | Detail |
|-------|--------|
| **Location** | `Sovereign_PEU/python/sovereign/judge_server.py:26,150-153` |
| **Weakness** | `SOVEREIGN_TEST_MODE=1` environment variable bypasses ALL HMAC signature validation |
| **Impact** | **Complete authentication bypass** — any non-empty signature passes validation |
| **Evidence** | Lines 26, 150-153: `if TEST_MODE: return True` |
| **Recovery** | Remove TEST_MODE env var check; enforce HMAC always |
| **Priority** | **P0 — IMMEDIATE** |
| **Dependencies** | None |

---

### CW-02: Judge Server Hardcoded Secret Key
| Field | Detail |
|-------|--------|
| **Location** | `Sovereign_PEU/python/sovereign/judge_server.py:23` |
| **Weakness** | `SECRET_KEY = b"SOVEREIGN_JUDGE_MASTER_KEY_CHANGE_IN_PRODUCTION"` hardcoded in source |
| **Impact** | **Key compromise = total system compromise** — no rotation, in source code |
| **Evidence** | Line 23: hardcoded key with "CHANGE_IN_PRODUCTION" comment |
| **Recovery** | Implement key rotation + HSM integration; remove hardcoded key |
| **Priority** | **P0 — IMMEDIATE** |
| **Dependencies** | Key rotation infrastructure |

---

### CW-03: Judge/ERM Server World-Writable Sockets
| Field | Detail |
|-------|--------|
| **Location** | `judge_server.py:47`, `erm_server.py:51` |
| **Weakness** | `os.chmod(socket_path, 0o666)` — world-writable Unix domain sockets |
| **Impact** | **Socket hijack** — any local user can connect, send requests, hijack GL issuance |
| **Evidence** | `judge_server.py:47`: `os.chmod(socket_path, 0o666)`; `erm_server.py:51`: same |
| **Recovery** | Change `chmod` to `0o600` |
| **Priority** | **P0 — IMMEDIATE** |
| **Dependencies** | None |

---

### CW-04: Judge Server Timing Attack Vulnerability
| Field | Detail |
|-------|--------|
| **Location** | `judge_server.py:156` |
| **Weakness** | String comparison for HMAC verification: `if signature != expected:` |
| **Impact** | **Timing attack** on HMAC verification — can extract key via timing |
| **Evidence** | Line 156: `if signature != expected:` — string compare |
| **Recovery** | Use `hmac.compare_digest(signature, expected)` |
| **Priority** | **P0 — IMMEDIATE** |
| **Dependencies** | None |

---

### CW-05: Triage_Monitus ExecutorNode XOR vs HMAC Mismatch
| Field | Detail |
|-------|--------|
| **Location** | `Triage_Monitus-/src/sectors/s5_executor/executor_node.cpp:80-82` |
| **Weakness** | `ExecutorNode::verify_proof_signature()` uses XOR (`witness_a.undisputed_coin[i] ^ witness_b.challenge_hash[i]`) but `MonitusProofEngine::generate_proof_signature()` generates HMAC-SHA256 |
| **Impact** | **All order-bound executions permanently rejected** — HMAC proofs cannot match XOR verification |
| **Evidence** | `monitus_proof_engine.cpp:122-160` (HMAC gen) vs `executor_node.cpp:80-82` (XOR verify) |
| **Recovery** | Replace XOR with HMAC-SHA256 matching `MonitusProofEngine::generate_proof_signature()` |
| **Priority** | **P0 — IMMEDIATE** |
| **Dependencies** | MonitusProofEngine HMAC verified |

---

### CW-06: FC_FLOW- ERM STUB — Central Hub Non-Functional
| Field | Detail |
|-------|--------|
| **Location** | `FC_FLOW-/core_engine/include/fc_flow/enforcement/erm_stub.hpp:9-16` |
| **Weakness** | `erm_stub.hpp` lines 9-16: All methods return `false`/`void` |
| **Impact** | **Censor enforcement completely non-functional** — `Censor::enforce()` calls `erm_->has_warrant()` and `has_green_light()` which always return false |
| **Evidence** | `erm_stub.hpp:9-16` (all return false); `censor.cpp:91-106` calls STUB |
| **Recovery** | Implement real ERM with warrant/GL management (copy from Sovereign_PEU `src/burners/erm.cpp`) |
| **Priority** | **P0 — BLOCKING** |
| **Dependencies** | Sovereign_PEU ERM as reference |

---

### CW-07: FC_FLOW- TokenFlow/FuelFlow/GateStats STUBs
| Field | Detail |
|-------|--------|
| **Location** | `FC_FLOW-/core_engine/include/fc_flow/enforcement/erm_stub.hpp:18-31` |
| **Weakness** | TokenFlow, FuelFlow, GateStats all no-op stubs in `erm_stub.hpp` |
| **Impact** | Censor cannot burn tokens, kill fuel, track stats |
| **Evidence** | `erm_stub.hpp:18-31` — all no-op; `censor.cpp:297-303, 345-373` calls STUBs |
| **Recovery** | Implement real TokenFlow, FuelFlow, GateStats (copy from Sovereign_PEU `src/burners/`) |
| **Priority** | **P0 — BLOCKING** |
| **Dependencies** | CW-06 (ERM) |

---

### CW-08: FC_FLOW- Sectors S0-S6 All STUBs
| Field | Detail |
|-------|--------|
| **Location** | `FC_FLOW-/core_engine/src/sectors/s*.cpp` (S0, S4 only); `core_engine/include/fc_flow/sectors/s*.hpp` (all 7) |
| **Weakness** | All 7 sectors are STUBs: S0/S4 have `.cpp` no-ops; S1/S2/S3/S5/S6 headers only |
| **Impact** | **Division 4 has zero functional enforcement** — no AV/TURF/AV OUT, no Predator, no TURF |
| **Evidence** | All sector `.cpp` files are STUBs; headers only for S1/S2/S3/S5/S6 |
| **Recovery** | Implement full sector logic with FCFlowCore-equivalent capabilities per room |
| **Priority** | **P0 — BLOCKING** |
| **Dependencies** | CW-06, CW-07 |

---

### CW-09: Mesh Socket Layer Not Integrated into 8CV Tick
| Field | Detail |
|-------|--------|
| **Location** | `Sovereign_PEU/include/mesh_socket.hpp` (exists) vs `src/core/eight_cv.cpp:92-124` (tick pipeline) |
| **Weakness** | `mesh_socket.hpp` has AEAD/NonceStore/HKDF/priority dispatcher but **not integrated into 8CV tick pipeline** |
| **Impact** | **No live mesh communication** — crypto primitives exist but disconnected |
| **Evidence** | `eight_cv.cpp:92-124` tick pipeline has no mesh socket calls; `mesh_socket.hpp` exists |
| **Recovery** | Integrate mesh socket send/receive into 8CV `tick()` pipeline |
| **Priority** | **P0 — ARCHITECTURE** |
| **Dependencies** | Mesh socket crypto verified |

---

### CW-10: Room 0 ↔ LawGic IPC Not Implemented
| Field | Detail |
|-------|--------|
| **Location** | `Sovereign_PEU/src/rooms/room2_lawgic/room_core.cpp:135-137`; `src/burners/erm.cpp:165-182` |
| **Weakness** | Unix socket IPC paths commented; `relay_to_room_zero()` only logs; socket paths in `erm.cpp` commented |
| **Impact** | **No C++ ↔ C++ IPC** between Apex (Room 0) and Judge (Room 2) |
| **Evidence** | `room_core.cpp:135-137` (logs only); `erm.cpp:165-182` (commented socket paths) |
| **Recovery** | Implement Unix socket client in LawGic, server in Room 0 |
| **Priority** | **P0 — ARCHITECTURE** |
| **Dependencies** | Unix socket infrastructure |

---

### CW-10: Justice Log Uses std::hash Not HMAC
| Field | Detail |
|-------|--------|
| **Location** | Referenced in OP-11; not found in source |
| **Weakness** | Justice log uses `std::hash` instead of HMAC-SHA256 for tamper evidence |
| **Impact** | **No tamper-evident audit trail** — log entries can be modified without detection |
| **Evidence** | OP-11 documentation; not found in source code search |
| **Recovery** | Implement HMAC-SHA256 for justice log entries |
| **Priority** | **P0 — SECURITY** |
| **Dependencies** | HMAC infrastructure |

---

### CW-11: No C++ Judge Implementation
| Field | Detail |
|-------|--------|
| **Location** | `Sovereign_PEU/src/daemon/sovereign_daemon.cpp:116-127` |
| **Weakness** | Only Python Judge Server exists (`judge_server.py`); no C++ Judge in LawGic/CAH |
| **Impact** | Python dependency for core arbitration; Python process must run |
| **Evidence** | `sovereign_daemon.cpp` lines 116-127 (only Python Judge used) |
| **Recovery** | Implement C++ Judge in LawGic/CAH; retire Python Judge |
| **Priority** | **P0 — ARCHITECTURE** |
| **Dependencies** | C++ HMAC/JWT library |

---

### CW-12: No Key Rotation / HSM Integration
| Field | Detail |
|-------|--------|
| **Location** | All systems (Judge Server, ERM Server, MonitusProofEngine, TokenEngine) |
| **Weakness** | Hardcoded keys; no rotation; no HSM integration |
| **Impact** | Long-term key compromise = total system compromise |
| **Evidence** | `judge_server.py:23`, `erm_server.py:23`, `monitus_proof_engine.cpp:19-21` |
| **Recovery** | Implement key rotation schedule + HSM integration |
| **Priority** | **P0 — SECURITY** |
| **Dependencies** | HSM hardware / cloud KMS |

---

## HIGH WEAKNESSES (P1 — Major Functionality Impact)

### HW-01: ERM Server No Authentication
| Field | Detail |
|-------|--------|
| **Location** | `Sovereign_PEU/python/sovereign/erm_server.py` |
| **Weakness** | No authentication on Unix socket; `chmod 0666` |
| **Impact** | Any local user can submit evidence bundles, manipulate scoring |
| **Recovery** | Add HMAC auth on ERM socket; restrict to Room 3 only |
| **Priority** | **P1** |

---

### HW-02: No C++ ERM Server
| Field | Detail |
|-------|--------|
| **Location** | Only Python ERM Server exists (`erm_server.py`) |
| **Weakness** | Python dependency for evidence scoring |
| **Impact** | Python dependency for evidence scoring pipeline |
| **Recovery** | Implement C++ ERM Server in CAH |
| **Priority** | **P1** |

---

### HW-03: FC_FLOW- Censor Depends on ERM STUB
| Field | Detail |
|-------|--------|
| **Location** | `FC_FLOW-/core_engine/src/enforcement/censor.cpp:91-106` |
| **Weakness** | Calls `erm_->has_warrant()` and `has_green_light()` which always return false |
| **Impact** | **Censor enforcement completely non-functional** |
| **Recovery** | Implement real ERM (CW-01) |
| **Priority** | **P1** |

---

### HW-03: FC_FLOW- TokenFlow/FuelFlow/GateStats STUBs
| Field | Detail |
|-------|--------|
| **Location** | `erm_stub.hpp:18-31` |
| **Weakness** | All no-op stubs |
| **Impact** | Censor cannot burn tokens, kill fuel, track stats |
| **Recovery** | Implement real dependencies |
| **Priority** | **P1** |

---

### HW-04: FC_FLOW- Sectors S0-S6 Missing Implementations
| Field | Detail |
|-------|--------|
| **Location** | `core_engine/src/sectors/s*.cpp` (S0, S4 only); `sectors/s*.hpp` (all 7) |
| **Weakness** | All sectors are STUBs |
| **Impact** | Division 4 has **zero functional enforcement** |
| **Recovery** | Implement full sector logic per room foundation |
| **Priority** | **P1** |

---

### HW-04: FC_FLOW- CrossBolt/Reflex/React/Blackseal Unwired
| Field | Detail |
|-------|--------|
| **Location** | `core_engine/src/enforcement/crossbolt.cpp`, `reflex.cpp`, `react.cpp`, `blackseal.cpp` |
| **Weakness** | Implemented but **no callers** — completely unwired |
| **Impact** | New enforcement primitives completely unused |
| **Recovery** | Wire into Censor enforcement pipeline |
| **Priority** | **P1** |

---

### HW-05: FC_FLOW- Monitus Display Unwired
| Field | Detail |
|-------|--------|
| **Location** | `core_engine/src/enforcement/monitus_display.cpp/.hpp` |
| **Weakness** | Implemented but **no callers** |
| **Impact** | Monitus display capability unused |
| **Recovery** | Wire into Monitus relay/CAH |
| **Priority** | **P1** |

---

### HW-05: Mesh Socket Tests/Examples Not in Main
| Field | Detail |
|-------|--------|
| **Location** | `mesh/socket-layer` branch (`f0666e9`) |
| **Weakness** | Tests/examples only in branch; not merged to main |
| **Impact** | No validation of mesh crypto in CI |
| **Recovery** | Merge tests/examples from `mesh/socket-layer` to main |
| **Priority** | **P1** |

---

### HW-06: HKDF/Transfer Token/Decoy Not in Main
| Field | Detail |
|-------|--------|
| **Location** | `feature/rebrand` branch (`f83c5e0`) |
| **Weakness** | HKDF, Transfer Tokens, Decoy Adapter only in branch |
| **Impact** | Crypto primitives unavailable in production |
| **Recovery** | Cherry-pick to main |
| **Priority** | **P1** |

---

### HW-06: Division 4 Lost Room 0 Apex Capabilities
| Field | Detail |
|-------|--------|
| **Location** | `FC_FLOW-/core_engine/src/sectors/s0_sovereign_fuel.cpp` (STUB) |
| **Weakness** | Sector 0 is STUB — no Apex capabilities |
| **Impact** | Division 4 has no federal coordination, no key management |
| **Recovery** | Implement Room 0 Apex capabilities in Division 4 |
| **Priority** | **P1** |

---

### HW-06: Division 4 Lost Room 2 Judge Capabilities
| Field | Detail |
|-------|--------|
| **Location** | `core_engine/include/fc_flow/sectors/s2_evofuse.hpp` (header only) |
| **Weakness** | Sector 2 is header-only STUB — no Judge capabilities |
| **Impact** | Division 4 has no Green Light authority |
| **Recovery** | Implement Judge capabilities in Division 4 |
| **Priority** | **P1** |

---

## MEDIUM WEAKNESSES (P2 — Degraded but Functional)

### MW-01: Justice Log HMAC Unverified
| Field | Detail |
|-------|--------|
| **Location** | Not found in source (OP-11 reference) |
| **Weakness** | Justice log uses `std::hash` not HMAC |
| **Impact** | Audit trail not tamper-evident |
| **Recovery** | Implement HMAC-SHA256 for justice log |
| **Priority** | **P2** |

---

### MW-02: test_dual_crypto.cpp Tests Wrong Behavior
| Field | Detail |
|-------|--------|
| **Location** | `Triage_Monitus-/tests/test_dual_crypto.cpp` |
| **Weakness** | Test passes but likely validates XOR vs XOR (not HMAC vs HMAC) |
| **Impact** | False confidence — test passes but verifies wrong behavior |
| **Recovery** | Rewrite test to validate HMAC generation + HMAC verification |
| **Priority** | **P2** |

---

### MW-03: No C++ ERM Server
| Field | Detail |
|-------|--------|
| **Location** | Only Python ERM Server exists (`erm_server.py`) |
| **Weakness** | Python dependency for evidence scoring |
| **Recovery** | Implement C++ ERM Server in CAH |
| **Priority** | **P2** |

---

### MW-04: No Operator Override Limit Enforcement
| Field | Detail |
|-------|--------|
| **Location** | `Sovereign_PEU/rooms/room2_lawgic/room_core.h:164` (comment only) |
| **Weakness** | Documented "max 2 overrides" not implemented |
| **Impact** | Unlimited overrides possible |
| **Recovery** | Implement override counter in LawGic/Room 0 |
| **Priority** | **P2** |

---

### MW-04: Division 4 Missing All AV/Turf Capabilities
| Field | Detail |
|-------|--------|
| **Location** | All sector files in FC_FLOW- |
| **Weakness** | All STUBs — no AV/Turf implementation |
| **Recovery** | Implement FCFlowCore per room in Division 4 |
| **Priority** | **P2** |

---

### MW-05: Division 4 Missing Room 0 Federal Capabilities
| Field | Detail |
|-------|--------|
| **Location** | `core_engine/src/sectors/s0_sovereign_fuel.cpp` (STUB) |
| **Weakness** | Sector 0 STUB — none |
| **Recovery** | Implement Room 0 federal capabilities |
| **Priority** | **P2** |

---

### MW-05: Division 4 Missing Room 2 Judge Capabilities
| Field | Detail |
|-------|--------|
| **Location** | `core_engine/include/fc_flow/sectors/s2_evofuse.hpp` (header only) |
| **Weakness** | Sector 2 STUB — no Judge capabilities |
| **Recovery** | Implement Judge capabilities in Division 4 |
| **Priority** | **P2** |

---

### MW-05: Division 4 Missing All AV/Turf Capabilities
| Field | Detail |
|-------|--------|
| **Location** | All sector files |
| **Weakness** | All STUBs — no AV/Turf implementation |
| **Recovery** | Implement FCFlowCore per room in Division 4 |
| **Priority** | **P2** |

---

## LOW WEAKNESSES (P3 — Minor / Documentation)

### LW-01: Mesh Socket Layer Tests Not in Main
| Field | Detail |
|-------|--------|
| **Location** | `mesh/socket-layer` branch only |
| **Weakness** | Tests/examples only in branch |
| **Recovery** | Merge tests to main |
| **Priority** | **P3** |

---

### LW-01: Feature/Rebrand Branch Not Merged
| Field | Detail |
|-------|--------|
| **Location** | `feature/rebrand` branch |
| **Weakness** | HKDF, Transfer Tokens, Decoy Adapter only in branch |
| **Recovery** | Cherry-pick to main |
| **Priority** | **P3** |

---

### LW-02: Refactor/Modularize-Burners Branch Not Merged
| Field | Detail |
|-------|--------|
| **Location** | `refactor/modularize-burners` branch |
| **Weakness** | Modular burner architecture + Python bridge |
| **Recovery** | Evaluate and merge if complete |
| **Priority** | **P3** |

---

## RECOVERY PRIORITY MATRIX

| Phase | Repairs | Dependencies | Timeline |
|-------|---------|--------------|----------|
| **Phase 0** | CW-01 through CW-12 (all P0) | Founder Gate 0 approval | Week 1-2 |
| **Phase 1** | HW-01 through HW-06 (all P1) | Phase 0 complete | Week 3-6 |
| **Phase 2** | MW-01 through MW-05 (all P2) | Phase 1 complete | Week 7-10 |
| **Phase 3** | LW-01 through LW-03 (all P3) | Phase 2 complete | Week 11-12 |

---

## RECOVERY TRACKING

| ID | Weakness | Status | Owner | Target Date | Verification |
|----|----------|--------|-------|-------------|--------------|
| CW-01 | TEST_MODE bypass | OPEN | | | Remove env var check |
| CW-02 | Hardcoded key | OPEN | | | Key rotation + HSM |
| CW-03 | Socket 0666 | OPEN | | | chmod 0600 |
| CW-04 | Timing attack | OPEN | | | hmac.compare_digest |
| CW-05 | XOR vs HMAC | OPEN | | | Replace with HMAC |
| CW-06 | ERM STUB | OPEN | | | Implement real ERM |
| CW-07 | TokenFlow/FuelFlow/GateStats STUBs | OPEN | | | Implement real deps |
| CW-08 | Sectors STUBs | OPEN | | | Implement sector logic |
| CW-09 | Mesh socket integration | OPEN | | | Integrate into 8CV |
| CW-10 | Room 0 ↔ LawGic IPC | OPEN | | | Implement Unix socket |
| CW-10 | Justice log HMAC | OPEN | | | Implement HMAC-SHA256 |
| CW-11 | C++ Judge | OPEN | | | Implement C++ Judge |
| CW-12 | Key rotation/HSM | OPEN | | | HSM + rotation |
| HW-01 | ERM Server auth | OPEN | | | Add HMAC auth |
| HW-02 | C++ ERM Server | OPEN | | | Implement C++ ERM |
| HW-03 | Censor ERM STUB | OPEN | | | Requires CW-06 |
| HW-03 | Censor STUB deps | OPEN | | | Requires CW-06, CW-07 |
| HW-04 | Sectors STUBs | OPEN | | | Requires CW-06, CW-07 |
| HW-04 | CrossBolt/Reflex/React/Blackseal unwired | OPEN | | | Wire into Censor |
| HW-05 | Monitus Display unwired | OPEN | | | Wire into Monitus relay |
| HW-05 | Mesh tests not in main | OPEN | | | Merge to main |
| HW-06 | HKDF/Transfer/Decoy | OPEN | | | Cherry-pick to main |
| HW-06 | Div 4 Room 0 Apex | OPEN | | | Implement Apex |
| HW-06 | Div 4 Room 2 Judge | OPEN | | | Implement Judge |
| MW-01 | Justice log HMAC | OPEN | | | Implement HMAC-SHA256 |
| MW-02 | test_dual_crypto fix | OPEN | | | Rewrite test |
| MW-03 | C++ ERM Server | OPEN | | | Implement C++ ERM |
| MW-04 | Override limit | OPEN | | | Implement counter |
| MW-04 | Div 4 AV/Turf | OPEN | | | Implement per room |
| MW-05 | Div 4 Room 0 federal | OPEN | | | Implement federal |
| MW-05 | Div 4 Room 2 Judge | OPEN | | | Implement Judge |
| MW-05 | Div 4 AV/Turf | OPEN | | | Implement per room |
| LW-01 | Mesh tests to main | OPEN | | | Merge |
| LW-01 | Feature/rebrand | OPEN | | | Cherry-pick |
| LW-02 | Refactor/modularize | OPEN | | | Evaluate |

---

**Report Complete**: CRITICAL_WEAKNESS_AND_RECOVERY_REGISTER.md  
**Classification**: ARCHITECTURE INTELLIGENCE  
**Status**: ✅ COMPLETE — All weaknesses documented with recovery tracking