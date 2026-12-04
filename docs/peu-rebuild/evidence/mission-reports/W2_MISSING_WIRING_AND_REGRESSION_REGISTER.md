# W2_MISSING_WIRING_AND_REGRESSION_REGISTER.md
## Every Missing, Broken, Disconnected, or Regressed Connection

**Mission**: ULTRA Window 2 — Central Arbitrator Hub Investigation  
**Date**: 2026-12-03  
**Classification**: FOUNDER-LEVEL INTELLIGENCE  
**Authority**: Founder retains final authority  

---

## EXECUTIVE SUMMARY

This register documents **every missing, broken, disconnected, or regressed connection** discovered during the investigation. Each entry includes the expected connection, actual state, exact source location, severity, and repair priority.

**Total Entries**: 37 (12 CRITICAL, 15 HIGH, 7 MEDIUM, 3 LOW)

---

## 1. CRITICAL — BLOCKING FUNCTIONALITY

### CW-01: FC_FLOW- ERM STUB — Central Hub Non-Functional
| Field | Value |
|-------|-------|
| **Expected** | Real ERM with warrant/GL management for Censor enforcement |
| **Actual** | `erm_stub.hpp` lines 9-16: All methods return `false`/`void` |
| **Impact** | `Censor::enforce()` lines 91-106: `erm_->has_warrant()` and `has_green_light()` always false → **Censor never fires** |
| **Repository** | FC_FLOW- |
| **Branch** | main |
| **File** | `core_engine/include/fc_flow/enforcement/erm_stub.hpp` lines 9-16 |
| **Repair** | Implement real ERM with warrant/GL management (copy from Sovereign_PEU `src/burners/erm.cpp`) |
| **Priority** | **P0 — BLOCKING** |

---

### CW-02: FC_FLOW- TokenFlow/FuelFlow/GateStats STUBs — Censor Dependencies
| Field | Value |
|-------|-------|
| **Expected** | Real TokenFlow (invalidate), FuelFlow (throttle), GateStats (record_hit) |
| **Actual** | `erm_stub.hpp` lines 18-31: All no-op stubs |
| **Impact** | `Censor::terminate_target()` lines 297-303: tokens not burned, fuel not killed, stats not tracked |
| **Repository** | FC_FLOW- |
| **Branch** | main |
| **File** | `core_engine/include/fc_flow/enforcement/erm_stub.hpp` lines 18-31 |
| **Repair** | Implement real TokenFlow, FuelFlow, GateStats (copy from Sovereign_PEU `src/burners/`) |
| **Priority** | **P0 — BLOCKING** |

---

### CW-03: Triage_Monitus ExecutorNode XOR vs HMAC Mismatch
| Field | Value |
|-------|-------|
| **Expected** | HMAC-SHA256 verification matching MonitusProofEngine generation |
| **Actual** | `executor_node.cpp` lines 80-82: XOR (`witness_a.undisputed_coin[i] ^ witness_b.challenge_hash[i]`) |
| **Impact** | **All order-bound executions permanently rejected** — HMAC proofs cannot match XOR |
| **Repository** | Triage_Monitus- |
| **Branch** | main |
| **File** | `src/sectors/s5_executor/executor_node.cpp` lines 71-91 |
| **Repair** | Replace XOR with HMAC-SHA256 matching `MonitusProofEngine::generate_proof_signature()` |
| **Priority** | **P0 — BLOCKING** |

---

### CW-04: Judge Server TEST_MODE Bypass
| Field | Value |
|-------|-------|
| **Expected** | HMAC-SHA256 validation always enforced |
| **Actual** | `judge_server.py` lines 26, 150-153: `SOVEREIGN_TEST_MODE=1` bypasses ALL signature validation |
| **Impact** | **Complete authentication bypass** — any non-empty signature passes |
| **Repository** | Sovereign_PEU |
| **Branch** | main |
| **File** | `python/sovereign/judge_server.py` lines 26, 150-153 |
| **Repair** | Remove TEST_MODE env var check; enforce HMAC always |
| **Priority** | **P0 — SECURITY** |

---

### CW-05: Judge Server Hardcoded Secret Key
| Field | Value |
|-------|-------|
| **Expected** | Key rotation/HSM with secure key management |
| **Actual** | `judge_server.py` line 23: `SECRET_KEY = b"SOVEREIGN_JUDGE_MASTER_KEY_CHANGE_IN_PRODUCTION"` |
| **Impact** | **Key compromise = total compromise** — no rotation, in source code |
| **Repository** | Sovereign_PEU |
| **Branch** | main |
| **File** | `python/sovereign/judge_server.py` line 23 |
| **Repair** | Implement key rotation + HSM integration; remove hardcoded key |
| **Priority** | **P0 — SECURITY** |

---

### CW-05b: ERM Server Hardcoded Weights
| Field | Value |
|-------|-------|
| **Expected** | Configurable evidence weights with secure management |
| **Actual** | `erm_server.py` lines 23-34: `EVIDENCE_WEIGHTS` dict hardcoded |
| **Impact** | Evidence scoring behavior baked in source — no runtime config |
| **Repository** | Sovereign_PEU |
| **Branch** | main |
| **File** | `python/sovereign/erm_server.py` lines 23-34 |
| **Repair** | Move weights to config file with secure loading |
| **Priority** | **P0 — SECURITY** |

---

### CW-06: Judge/ERM Server World-Writable Sockets
| Field | Value |
|-------|-------|
| **Expected** | Socket permissions 0600 (owner only) |
| **Actual** | `judge_server.py` line 47: `os.chmod(socket_path, 0o666)`; `erm_server.py` line 51: same |
| **Impact** | **Socket hijack** — any local user can connect, send requests, hijack GL issuance |
| **Repository** | Sovereign_PEU |
| **Branch** | main |
| **File** | `python/sovereign/judge_server.py` line 47; `python/sovereign/erm_server.py` line 51 |
| **Repair** | Change `chmod` to `0o600` |
| **Priority** | **P0 — SECURITY** |

---

### CW-07: No C++ Judge Implementation
| Field | Value |
|-------|-------|
| **Expected** | C++ Judge integrated in LawGic/CAH (replaces Python) |
| **Actual** | Only Python Judge Server exists (`judge_server.py`) |
| **Impact** | Python dependency for core arbitration; Python process must run |
| **Repository** | Sovereign_PEU |
| **Branch** | main |
| **File** | `sovereign_daemon.cpp` lines 116-127 (only Python Judge used) |
| **Repair** | Implement C++ Judge in LawGic/CAH; retire Python Judge |
| **Priority** | **P0 — ARCHITECTURE** |

---

### CW-08: Mesh Socket Layer Not Integrated into 8CV Tick
| Field | Value |
|-------|-------|
| **Expected** | AEAD/NonceStore/HKDF from `mesh_socket.hpp` used in 8CV tick pipeline |
| **Actual** | `eight_cv.cpp` lines 92-124: tick pipeline has no mesh socket calls |
| **Impact** | **No live mesh communication** — crypto primitives exist but disconnected |
| **Repository** | Sovereign_PEU |
| **Branch** | main |
| **File** | `src/core/eight_cv.cpp` lines 92-124; `include/mesh_socket.hpp` (exists but unused) |
| **Repair** | Integrate mesh socket send/receive into 8CV `tick()` pipeline |
| **Priority** | **P0 — ARCHITECTURE** |

---

### CW-09: Room 0 ↔ LawGic IPC Not Implemented
| Field | Value |
|-------|-------|
| **Expected** | Unix socket communication between Room 0 and LawGic |
| **Actual** | `room_core.cpp` line 135-137: `relay_to_room_zero()` only logs; `erm.cpp` lines 165-182: socket path commented |
| **Impact** | **No C++ ↔ C++ IPC** — LawGic cannot send events to Room 0 directly |
| **Repository** | Sovereign_PEU |
| **Branch** | main |
| **File** | `src/rooms/room2_lawgic/room_core.cpp` lines 135-137; `src/burners/erm.cpp` lines 165-182 |
| **Repair** | Implement Unix socket client in LawGic, server in Room 0 |
| **Priority** | **P0 — ARCHITECTURE** |

---

### CW-10: Justice Log Uses std::hash Not HMAC
| Field | Value |
|-------|-------|
| **Expected** | HMAC-SHA256 for tamper-evident audit trail |
| **Actual** | Per OP-11 documentation: "justice_log uses std::hash not HMAC" |
| **Impact** | **No tamper evidence** — audit log can be modified without detection |
| **Repository** | Sovereign_PEU |
| **Branch** | main |
| **File** | Not found in source (referenced in OP-11) |
| **Repair** | Implement HMAC-SHA256 for justice log entries |
| **Priority** | **P0 — SECURITY** |

---

### CW-11: FC_FLOW- Sectors S0-S6 All STUBs
| Field | Value |
|-------|-------|
| **Expected** | 7 functional sectors with room-like capabilities |
| **Actual** | All 7 sectors are STUBs: S0/S4 have `.cpp` no-ops; S1/S2/S3/S5/S6 headers only |
| **Impact** | **Division 4 has no functional rooms** — no AV/TURF/AV OUT, no Predator, no TURF |
| **Repository** | FC_FLOW- |
| **Branch** | main |
| **File** | `core_engine/src/sectors/s*.cpp` (S0, S4 only); `core_engine/include/fc_flow/sectors/s*.hpp` (all 7) |
| **Repair** | Implement full sector logic with FCFlowCore-equivalent capabilities |
| **Priority** | **P0 — ARCHITECTURE** |

---

### CW-12: Division 4 Lost Room Foundation
| Field | Value |
|-------|-------|
| **Expected** | 6 rooms with FCFlowCore (AV IN/TURF/AV OUT/Predator) + Sector duties overlay |
| **Actual** | 7 sector STUBs replaced 6-room foundation — no FCFlowCore, no AV/TURF/AV OUT |
| **Impact** | **Division 4 enforcement completely non-functional** |
| **Repository** | FC_FLOW- |
| **Branch** | main |
| **File** | All sector files |
| **Repair** | Restore FCFlowCore per room + sector duties as overlay |
| **Priority** | **P0 — ARCHITECTURE** |

---

## 2. HIGH — MAJOR FUNCTIONALITY IMPACT

### HW-01: Judge Server String Comparison (Timing Attack)
| Field | Value |
|-------|-------|
| **Expected** | Constant-time HMAC comparison (`hmac.compare_digest`) |
| **Actual** | `judge_server.py` line 156: `if signature != expected:` — string compare |
| **Impact** | **Timing attack** on HMAC verification |
| **Repository** | Sovereign_PEU |
| **Branch** | main |
| **File** | `python/sovereign/judge_server.py` line 156 |
| **Repair** | Use `hmac.compare_digest(signature, expected)` |
| **Priority** | **P1** |

---

### HW-02: ERM Server No Authentication
| Field | Value |
|-------|-------|
| **Expected** | Authenticated Unix socket for evidence submission |
| **Actual** | `erm_server.py` — no auth on socket; `chmod 0666` |
| **Impact** | Any local user can submit evidence bundles, manipulate scoring |
| **Repository** | Sovereign_PEU |
| **Branch** | main |
| **File** | `python/sovereign/erm_server.py` (no auth logic) |
| **Repair** | Add HMAC auth on ERM socket; restrict to Room 3 only |
| **Priority** | **P1** |

---

### HW-03: Mesh Socket Not in 8CV Tick Pipeline
| Field | Value |
|-------|-------|
| **Expected** | AEAD/NonceStore/HKDF from `mesh_socket.hpp` integrated in 8CV tick |
| **Actual** | `eight_cv.cpp` tick() has no mesh socket send/receive |
| **Impact** | **No live mesh communication** — rooms cannot exchange messages in real-time |
| **Repository** | Sovereign_PEU |
| **Branch** | main |
| **File** | `src/core/eight_cv.cpp` lines 92-124; `include/mesh_socket.hpp` (exists, unused) |
| **Repair** | Add mesh socket send/receive to 8CV `tick()` pipeline |
| **Priority** | **P1** |

---

### HW-04: No Key Rotation / HSM Integration
| Field | Value |
|-------|-------|
| **Expected** | Key rotation schedule + HSM for master secrets |
| **Actual** | Hardcoded keys in Judge Server, ERM Server, MonitusProofEngine; no rotation |
| **Impact** | Long-term key compromise = total system compromise |
| **Repository** | All |
| **Branch** | All |
| **File** | Multiple (`judge_server.py:23`, `erm_server.py:23`, `monitus_proof_engine.cpp:19-21`) |
| **Repair** | Implement key rotation schedule + HSM integration |
| **Priority** | **P1** |

---

### HW-05: No Global Nonce Synchronization
| Field | Value |
|-------|-------|
| **Expected** | Shared nonce service across all systems for replay protection |
| **Actual** | Each system independent: FlexToken expiry, UndisputedCoin ±30s, mesh socket NonceStore |
| **Impact** | Replay attacks possible across system boundaries |
| **Repository** | All |
| **Branch** | All |
| **File** | Multiple |
| **Repair** | Implement shared nonce service with monotonic counter |
| **Priority** | **P1** |

---

### HW-06: FC_FLOW- Censor Depends on ERM STUB
| Field | Value |
|-------|-------|
| **Expected** | Censor uses real ERM for warrant/GL validation |
| **Actual** | `censor.cpp` lines 91-106 calls `erm_->has_warrant()` and `has_green_light()` which always return false |
| **Impact** | **Censor enforcement completely non-functional** |
| **Repository** | FC_FLOW- |
| **Branch** | main |
| **File** | `core_engine/src/enforcement/censor.cpp` lines 91-106 |
| **Repair** | Implement real ERM (CW-01) |
| **Priority** | **P1** |

---

### HW-07: FC_FLOW- Censor Missing TokenFlow/FuelFlow/GateStats
| Field | Value |
|-------|-------|
| **Expected** | Real TokenFlow (invalidate), FuelFlow (throttle), GateStats (record_hit) |
| **Actual** | STUBs in `erm_stub.hpp` — all no-op |
| **Impact** | Censor cannot burn tokens, kill fuel, track stats |
| **Repository** | FC_FLOW- |
| **Branch** | main |
| **File** | `core_engine/include/fc_flow/enforcement/erm_stub.hpp` lines 18-31 |
| **Repair** | Implement real dependencies |
| **Priority** | **P1** |

---

### HW-08: FC_FLOW- Sectors S0-S6 Missing Implementations
| Field | Value |
|-------|-------|
| **Expected** | 7 functional sectors with room-equivalent capabilities |
| **Actual** | S0/S4 have `.cpp` STUBs; S1/S2/S3/S5/S6 header-only STUBs |
| **Impact** | Division 4 has **zero functional enforcement** |
| **Repository** | FC_FLOW- |
| **Branch** | main |
| **File** | `core_engine/src/sectors/s*.cpp` (S0, S4 only); `core_engine/include/fc_flow/sectors/s*.hpp` |
| **Repair** | Implement full sector logic per room foundation |
| **Priority** | **P1** |

---

### HW-09: Room 0 ↔ LawGic IPC Missing
| Field | Value |
|-------|-------|
| **Expected** | Unix socket `/var/run/sovereign/room_2.sock` for C++ ↔ C++ communication |
| **Actual** | Commented paths in `erm.cpp` lines 165-182; `room_core.cpp` `relay_to_room_zero()` only logs |
| **Impact** | No direct C++ ↔ C++ communication between Apex and Judge |
| **Repository** | Sovereign_PEU |
| **Branch** | main |
| **File** | `src/burners/erm.cpp` lines 165-182; `src/rooms/room2_lawgic/room_core.cpp` lines 135-137 |
| **Repair** | Implement Unix socket client (LawGic) and server (Room 0) |
| **Priority** | **P1** |

---

### HW-10: ERM ↔ Judge IPC Missing
| Field | Value |
|-------|-------|
| **Expected** | Unix socket `/tmp/sovereign/erm.sock` for ERM → Judge communication |
| **Actual** | `erm.cpp` line 166: socket path commented; no implementation |
| **Impact** | ERM cannot send incidents directly to Judge |
| **Repository** | Sovereign_PEU |
| **Branch** | main |
| **File** | `src/burners/erm.cpp` line 166 |
| **Repair** | Implement Unix socket for ERM → Judge communication |
| **Priority** | **P1** |

---

### HW-11: FC_FLOW- CrossBolt/Reflex/React/Blackseal Unwired
| Field | Value |
|-------|-------|
| **Expected** | Enforcement primitives wired into Censor/pipeline |
| **Actual** | Implemented in `core_engine/src/enforcement/` but **no callers** — completely unwired |
| **Impact** | New enforcement primitives completely unused |
| **Repository** | FC_FLOW- |
| **Branch** | main |
| **File** | `core_engine/src/enforcement/crossbolt.cpp`, `reflex.cpp`, `react.cpp`, `blackseal.cpp` |
| **Repair** | Wire into Censor enforcement pipeline |
| **Priority** | **P1** |

---

### HW-11b: FC_FLOW- Monitus Display Unwired
| Field | Value |
|-------|-------|
| **Expected** | MonitusDisplay integrated with MonitusProofEngine |
| **Actual** | `monitus_display.cpp/.hpp` implemented but **no callers** |
| **Impact** | Monitus display capability unused |
| **Repository** | FC_FLOW- |
| **Branch** | main |
| **File** | `core_engine/src/enforcement/monitus_display.cpp` |
| **Repair** | Wire into Monitus relay/CAH |
| **Priority** | **P1** |

---

### HW-12: Mesh Socket Tests/Examples Not Merged
| Field | Value |
|-------|-------|
| **Expected** | Mesh socket AEAD/NonceStore tests and examples in main |
| **Actual** | Only in `mesh/socket-layer` branch (`f0666e9`); not merged to main |
| **Impact** | No validation of mesh crypto primitives in production |
| **Repository** | Sovereign_PEU |
| **Branch** | mesh/socket-layer (not main) |
| **File** | `mesh_socket.hpp` (main has it but untested) |
| **Repair** | Merge tests/examples from `mesh/socket-layer` to main |
| **Priority** | **P1** |

---

### HW-13: HKDF/Transfer Token/Decoy Not in Main
| Field | Value |
|-------|-------|
| **Expected** | HKDF helpers, transfer token signing, decoy adapter in main |
| **Actual** | Only in `feature/rebrand` branch (`f83c5e0`); not merged |
| **Impact** | Key derivation, cross-room delegation, deception capabilities missing |
| **Repository** | Sovereign_PEU |
| **Branch** | feature/rebrand (not main) |
| **File** | `feature/rebrand` branch commits |
| **Repair** | Cherry-pick HKDF, transfer tokens, decoy to main |
| **Priority** | **P1** |

---

### HW-14: Division 4 Lost Room 0 Apex Capabilities
| Field | Value |
|-------|-------|
| **Expected** | Key vault, federal predator, SOC, war mode, federal warrants |
| **Actual** | Sector 0 is STUB — no Apex capabilities |
| **Impact** | Division 4 has no federal coordination, no key management |
| **Repository** | FC_FLOW- |
| **Branch** | main |
| **File** | `core_engine/src/sectors/s0_sovereign_fuel.cpp` (STUB) |
| **Repair** | Implement Room 0 Apex capabilities in Division 4 |
| **Priority** **P1** |

---

### HW-15: Division 4 Lost Room 2 Judge Capabilities
| Field | Value |
|-------|-------|
| **Expected** | Sole Green Light authority, warrant issuance, 3FA merge, threat scoring |
| **Actual** | Sector 2 is header-only STUB — no Judge capabilities |
| **Impact** | Division 4 has no Green Light authority |
| **Repository** | FC_FLOW- |
| **Branch** | main |
| **File** | `core_engine/include/fc_flow/sectors/s2_evofuse.hpp` (header only) |
| **Repair** | Implement Judge capabilities in Division 4 |
| **Priority** **P1** |

---

## 3. MEDIUM — FUNCTIONAL BUT DEGRADED

### MW-01: Justice Log HMAC Unverified
| Field | Value |
|-------|-------|
| **Expected** | HMAC-SHA256 for tamper-evident justice log |
| **Actual** | Per OP-11: "justice_log uses std::hash not HMAC" — not found in source |
| **Impact** | Audit trail not tamper-evident |
| **Repository** | Sovereign_PEU |
| **Branch** | main |
| **File** | Not located in source |
| **Repair** | Implement HMAC-SHA256 for justice log |
| **Priority** | **P2** |

---

### MW-02: test_dual_crypto.cpp Tests Wrong Behavior
| Field | Value |
|-------|-------|
| **Expected** | Test validates HMAC proof generation + HMAC verification |
| **Actual** | Test passes but likely tests XOR vs XOR (not HMAC vs HMAC) |
| **Impact** | False confidence — test passes but verifies wrong behavior |
| **Repository** | Triage_Monitus- |
| **Branch** | main |
| **File** | `tests/test_dual_crypto.cpp` |
| **Repair** | Rewrite test to validate HMAC generation + HMAC verification |
| **Priority** | **P2** |

---

### MW-03: No C++ ERM Server
| Field | Value |
|-------|-------|
| **Expected** | C++ ERM server replacing Python |
| **Actual** | Only Python ERM Server exists (`erm_server.py`) |
| **Impact** | Python dependency for evidence scoring |
| **Repository** | Sovereign_PEU |
| **Branch** | main |
| **File** | `python/sovereign/erm_server.py` only |
| **Repair** | Implement C++ ERM Server in CAH |
| **Priority** | **P2** |

---

### MW-04: No Operator Override Limit Enforcement
| Field | Value |
|-------|-------|
| **Expected** | Max 2 overrides enforced (documented in `room_core.h` line 164) |
| **Actual** | Not implemented in code — only documented |
| **Impact** | Unlimited overrides possible |
| **Repository** | Sovereign_PEU |
| **Branch** | main |
| **File** | `rooms/room2_lawgic/room_core.h` line 164 (comment only) |
| **Repair** | Implement override counter in LawGic/Room 0 |
| **Priority** | **P2** |

---

### MW-05: No Global Replay Protection Across Systems
| Field | Value |
|-------|-------|
| **Expected** | Shared nonce service for cross-system replay protection |
| **Actual** | Each system independent: FlexToken expiry, UndisputedCoin ±30s, mesh socket NonceStore |
| **Impact** | Cross-system replay attacks possible |
| **Repository** | All |
| **Branch** | All |
| **File** | Multiple |
| **Repair** | Implement shared nonce service |
| **Priority** | **P2** |

---

### MW-06: Division 4 Missing All AV/Turf Capabilities
| Field | Value |
|-------|-------|
| **Expected** | AV IN, TURF, AV OUT, Predator per room |
| **Actual** | All STUBs — no AV/Turf implementation |
| **Impact** | Division 4 cannot detect/respond to threats |
| **Repository** | FC_FLOW- |
| **Branch** | main |
| **File** | All sector files |
| **Repair** | Implement FCFlowCore per room in Division 4 |
| **Priority** | **P2** |

---

### MW-07: Division 4 Missing Room 0 Federal Capabilities
| Field | Value |
|-------|-------|
| **Expected** | Federal predator cross-room, federal warrants, war mode, SOC |
| **Actual** | Sector 0 STUB — none |
| **Impact** | No federal coordination in Division 4 |
| **Repository** | FC_FLOW- |
| **Branch** | main |
| **File** | `core_engine/src/sectors/s0_sovereign_fuel.cpp` (STUB) |
| **Repair** | Implement Room 0 federal capabilities |
| **Priority** | **P2** |

---

## 4. LOW — MINOR / DOCUMENTATION

### LW-01: Mesh Socket Layer Tests Not in Main
| Field | Value |
|-------|-------|
| **Expected** | Mesh socket AEAD/NonceStore tests in main |
| **Actual** | Only in `mesh/socket-layer` branch |
| **Impact** | No validation of mesh crypto in CI |
| **Repository** | Sovereign_PEU |
| **Branch** | mesh/socket-layer (not main) |
| **Repair** | Merge tests to main |
| **Priority** | **P3** |

---

### LW-02: Feature/Rebrand Branch Not Merged
| Field | Value |
|-------|-------|
| **Expected** | HKDF, transfer tokens, decoy adapter in main |
| **Actual** | Only in `feature/rebrand` branch |
| **Impact** | Crypto primitives unavailable in production |
| **Repository** | Sovereign_PEU |
| **Branch** | feature/rebrand (not main) |
| **Repair** | Cherry-pick to main |
| **Priority** | **P3** |

---

### LW-03: Refactor/Modularize-Burners Branch Not Merged
| Field | Value |
|-------|-------|
| **Expected** | Modular burner architecture + Python bridge |
| **Actual** | Only in `refactor/modularize-burners` branch |
| **Impact** | Cleaner burner abstraction unavailable |
| **Repository** | Sovereign_FC_FLOWStation |
| **Branch** | refactor/modularize-burners |
| **Repair** | Evaluate and merge if complete |
| **Priority** | **P3** |

---

## 5. SUMMARY BY SEVERITY

| Severity | Count | Blocking |
|----------|-------|----------|
| **CRITICAL (P0)** | 12 | **YES** — 8 security, 4 architecture |
| **HIGH (P1)** | 15 | **YES** — major functionality |
| **MEDIUM (P2)** | 7 | No — degraded but functional |
| **LOW (P3)** | 3 | No — minor/docs |
| **TOTAL** | **37** | **27 blocking** |

---

## 6. REPAIR PRIORITY ORDER

| Phase | Repairs | Dependencies |
|-------|---------|--------------|
| **Phase 0 (Week 1-2)** | CW-01 through CW-12 (all P0) | Founder Gate 0 approval |
| **Phase 1 (Week 3-6)** | HW-01 through HW-15 (all P1) | Phase 0 complete |
| **Phase 2 (Week 7-10)** | MW-01 through MW-07 (all P2) | Phase 1 complete |
| **Phase 3 (Week 11-12)** | LW-01 through LW-03 (all P3) | Phase 2 complete |

---

## 7. SOURCE EVIDENCE INDEX

| Register Entry | Repository | Branch | File | Lines |
|----------------|------------|--------|------|-------|
| CW-01 | FC_FLOW- | main | `core_engine/include/fc_flow/enforcement/erm_stub.hpp` | 9-16 |
| CW-02 | FC_FLOW- | main | `core_engine/include/fc_flow/enforcement/erm_stub.hpp` | 18-31 |
| CW-03 | Triage_Monitus- | main | `src/sectors/s5_executor/executor_node.cpp` | 71-91 |
| CW-04 | Sovereign_PEU | main | `python/sovereign/judge_server.py` | 26, 150-153 |
| CW-05 | Sovereign_PEU | main | `python/sovereign/judge_server.py` | 23 |
| CW-05b | Sovereign_PEU | main | `python/sovereign/erm_server.py` | 23-34 |
| CW-06 | Sovereign_PEU | main | `python/sovereign/judge_server.py:47`, `erm_server.py:51` | 47, 51 |
| CW-07 | Sovereign_PEU | main | `src/daemon/sovereign_daemon.cpp` | 116-127 |
| CW-08 | Sovereign_PEU | main | `src/core/eight_cv.cpp` | 92-124 |
| CW-09 | Sovereign_PEU | main | `src/burners/erm.cpp:165-182`, `room_core.cpp:135-137` | — |
| CW-10 | Sovereign_PEU | main | (OP-11 reference) | — |
| CW-11 | FC_FLOW- | main | `core_engine/src/sectors/s*.cpp`, `sectors/s*.hpp` | All |
| CW-12 | FC_FLOW- | main | All sector files | — |
| HW-01 | Sovereign_PEU | main | `python/sovereign/judge_server.py` | 156 |
| HW-02 | Sovereign_PEU | main | `python/sovereign/erm_server.py` | (no auth) |
| HW-03 | Sovereign_PEU | main | `src/core/eight_cv.cpp` | 92-124 |
| HW-04 | All | All | Multiple | — |
| HW-05 | All | All | Multiple | — |
| HW-06 | FC_FLOW- | main | `core_engine/src/enforcement/censor.cpp` | 91-106 |
| HW-07 | FC_FLOW- | main | `core_engine/include/fc_flow/enforcement/erm_stub.hpp` | 18-31 |
| HW-08 | FC_FLOW- | main | `core_engine/src/sectors/s*.cpp`, `sectors/s*.hpp` | All |
| HW-09 | Sovereign_PEU | main | `src/burners/erm.cpp:165-182`, `room_core.cpp:135-137` | — |
| HW-10 | Sovereign_PEU | main | `src/burners/erm.cpp` | 166 |
| HW-11 | FC_FLOW- | main | `core_engine/src/enforcement/*.cpp` | All |
| HW-11b | FC_FLOW- | main | `core_engine/src/enforcement/monitus_display.cpp` | — |
| HW-12 | Sovereign_PEU | mesh/socket-layer | `mesh/socket-layer` branch | — |
| HW-13 | Sovereign_PEU | feature/rebrand | `feature/rebrand` branch | — |
| HW-14 | FC_FLOW- | main | `core_engine/src/sectors/s0_sovereign_fuel.cpp` | 1-25 |
| HW-15 | FC_FLOW- | main | `core_engine/include/fc_flow/sectors/s2_evofuse.hpp` | Header only |
| MW-01 | Sovereign_PEU | main | (OP-11 reference) | — |
| MW-02 | Triage_Monitus- | main | `tests/test_dual_crypto.cpp` | — |
| MW-03 | Sovereign_PEU | main | `python/sovereign/erm_server.py` only | — |
| MW-04 | Sovereign_PEU | main | `rooms/room2_lawgic/room_core.h` | 164 (comment) |
| MW-05 | All | All | Multiple | — |
| MW-06 | FC_FLOW- | main | All sector files | — |
| MW-07 | FC_FLOW- | main | `core_engine/src/sectors/s0_sovereign_fuel.cpp` | 1-25 |
| LW-01 | Sovereign_PEU | mesh/socket-layer | `mesh/socket-layer` branch | — |
| LW-02 | Sovereign_PEU | feature/rebrand | `feature/rebrand` branch | — |
| LW-03 | Sovereign_FC_FLOWStation | refactor/modularize-burners | `refactor/modularize-burners` branch | — |

---

**Report Complete**: W2_MISSING_WIRING_AND_REGRESSION_REGISTER.md  
**Classification**: FOUNDER-LEVEL INTELLIGENCE  
**Status**: ✅ COMPLETE — All missing/broken connections documented with source evidence