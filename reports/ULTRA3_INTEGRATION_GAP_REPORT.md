# ULTRA3_INTEGRATION_GAP_REPORT.md
## Integration Gap Report — Missing Interfaces, Incompatible Protocols, Broken Paths

**Mission**: ULTRA 3 — Connector Archaeology & Integration Discovery  
**Date**: 2026-12-03  
**Classification**: INDEPENDENT INVESTIGATION — READ-ONLY  

---

## EXECUTIVE SUMMARY

This report documents **all identified integration gaps** across the six divisions (D1–D6) that prevent a unified, functional architecture. Gaps are categorized by severity and include missing interfaces, incompatible protocols, broken paths, and missing integration dependencies.

**Total Gaps Identified**: 42  
- **CRITICAL** (blocks authority chain): 12
- **HIGH** (breaks major capability): 14
- **MEDIUM** (limits functionality): 10
- **LOW** (minor inconvenience): 6

---

## CRITICAL GAPS (Block Authority Chain)

### GAP-C1: JudgeBridge Not Wired in Daemon Main Loop
- **Severity**: CRITICAL
- **Divisions**: D1 (Sovereign_PEU)
- **Component**: `mesh::JudgeBridge` (C++) ↔ Python Judge Server
- **Gap**: `JudgeBridge` constructed in `sovereign_daemon.cpp` but **never called** in main loop
- **Impact**: C++ LawGic uses local `issue_ruling()` stub (boolean-only). Python Judge Server (sole HMAC authority) **disconnected**.
- **Evidence**: `src/daemon/sovereign_daemon.cpp:98-200` — `judge_bridge` created at line 98, never used in loop (lines 130-200)
- **Required Fix**: Call `judge_bridge.request_ruling()` from `LawGic::issue_ruling()` or daemon loop
- **Dependencies**: Python Judge Server running at `/tmp/sovereign/judge_python.sock`
- **Effort**: 2 hours
- **Blocking**: All Green Light authority flows

---

### GAP-C2: ERMBridge Mock Fallback Returns PASSING Score (FAIL-OPEN)
- **Severity**: CRITICAL
- **Divisions**: D1 (Sovereign_PEU)
- **Component**: `mesh::ErmBridge::send_to_erm()`
- **Gap**: On Python ERM Server connection failure, returns `{"score":0.90,"passed":true}` — **mock passing score**
- **Impact**: Evidence scoring **bypassed** when ERM Server down → warrant/GL issued without real evidence scoring
- **Evidence**: `src/integration/erm_bridge.cpp:140-157` — lines 150-157 return mock PASS on connect failure
- **Required Fix**: Remove mock fallback; return error on connection failure; fail closed
- **Dependencies**: Python ERM Server must be reliable
- **Effort**: 30 minutes
- **Blocking**: Evidence → Warrant → Green Light pipeline integrity

---

### GAP-C3: ERM Stub in D4 Makes Censor Non-Functional
- **Severity**: CRITICAL
- **Divisions**: D4 (FC_FLOW-)
- **Component**: `mesh::ERM` (stub in `core_engine/include/fc_flow/enforcement/erm_stub.hpp`)
- **Gap**: All ERM methods return `false`/`nullptr` — `has_warrant()`, `has_green_light()` always return `false`
- **Impact**: `Censor::enforce()` **always denied** — enforcement non-functional as built
- **Evidence**: `core_engine/src/enforcement/censor.cpp:95-110` checks `erm_->has_warrant()` and `has_green_light()`; both always false via stub
- **Required Fix**: Remove `erm_stub.hpp` from CMakeLists.txt; wire Censor to real ERM (port D1 ERM or implement)
- **Dependencies**: Real ERM implementation available in D1
- **Effort**: 30 minutes (remove stub) + 2 hours (wire real ERM)
- **Blocking**: All D4 enforcement capability

---

### GAP-C4: Python Judge Server TEST_MODE Bypasses ALL Crypto
- **Severity**: CRITICAL
- **Divisions**: D1 (Sovereign_PEU)
- **Component**: `JudgeServer` (`python/sovereign/judge_server.py`)
- **Gap**: `SOVEREIGN_TEST_MODE=1` environment variable **disables ALL HMAC signature validation**
- **Impact**: Any client gets GRANTED ruling with valid HMAC signature when TEST_MODE enabled
- **Evidence**: `judge_server.py:17,26,68-73` — `TEST_MODE` bypasses `_validate_token()` entirely
- **Required Fix**: Remove `TEST_MODE` entirely; use separate test harness for testing
- **Dependencies**: Production deployment must not have TEST_MODE
- **Effort**: 30 minutes
- **Blocking**: All HMAC authority integrity

---

### GAP-C5: Python Judge Server Hardcoded Secret Key
- **Severity**: CRITICAL
- **Divisions**: D1 (Sovereign_PEU)
- **Component**: `JudgeServer` (`python/sovereign/judge_server.py:13`)
- **Gap**: `SECRET_KEY = b"SOVEREIGN_JUDGE_MASTER_KEY_CHANGE_IN_PRODUCTION"` hardcoded in source
- **Impact**: Anyone with source access can forge valid HMAC signatures; key rotation impossible without code change
- **Required Fix**: Load from environment variable `SOVEREIGN_JUDGE_SECRET_KEY`; fail startup if not set
- **Effort**: 30 minutes
- **Blocking**: Production HMAC authority integrity

---

### GAP-C5: World-Writable Judge/ERM Sockets (0666)
- **Severity**: CRITICAL
- **Divisions**: D1 (Sovereign_PEU)
- **Components**: Python Judge Server (`judge_server.py:47`), Python ERM Server (`erm_server.py:45`)
- **Gap**: `os.chmod(socket_path, 0o666)` — world-writable Unix sockets
- **Impact**: Any local user can connect, forge requests, spoof rulings, DoS services
- **Required Fix**: Change to `0o600` (owner read/write only); use abstract namespace sockets if cross-user needed
- **Effort**: 15 minutes
- **Blocking**: Local privilege escalation, spoofing

---

### GAP-C7: D1 Daemon Only Compiles Room 2 (LawGic) — 5 Rooms Missing
- **Severity**: CRITICAL
- **Divisions**: D1 (Sovereign_PEU)
- **Component**: `src/daemon/CMakeLists.txt` / `sovereign_daemon.cpp`
- **Gap**: Only `src/rooms/room2_lawgic/room_core.cpp` in `add_executable`; Rooms 0,1,3,4,5 **not compiled**
- **Impact**: No Room 0 SOC/ApexPredator, no Room 1 3FA Cert, no Room 3 Retribution, no Room 4 AiZone, no Room 5 SIT
- **Evidence**: `src/daemon/CMakeLists.txt:10` — only `room2_lawgic/room_core.cpp` listed
- **Required Fix**: Add all 5 missing room `.cpp` files to `src/daemon/CMakeLists.txt`; wire in `sovereign_daemon.cpp`
- **Dependencies**: All room `.cpp` files exist in `src/rooms/`
- **Effort**: 2 hours (CMake + daemon wiring)
- **Blocking**: Complete 6-room mesh authority

---

### GAP-C8: JudgeBridge Not Wired in Daemon — Python HMAC Authority Disconnected
- **Severity**: CRITICAL
- **Divisions**: D1 (Sovereign_PEU)
- **Component**: `mesh::JudgeBridge` ↔ Python Judge Server
- **Gap**: `JudgeBridge` constructed in daemon but **never invoked** in main loop
- **Impact**: C++ LawGic uses local `issue_ruling()` stub (boolean 3FA only); Python HMAC authority **disconnected**
- **Evidence**: `sovereign_daemon.cpp:98` constructs `judge_bridge`; lines 130-200 never call it
- **Required Fix**: Call `judge_bridge.request_ruling()` from `LawGic::issue_ruling()` or daemon loop
- **Dependencies**: Python Judge Server running
- **Effort**: 2 hours
- **Blocking**: HMAC authority chain

---

### GAP-C9: AuthFlow 3FA Orchestration Incomplete — Rooms 1,3,4,5 Missing
- **Severity**: CRITICAL
- **Divisions**: D1 (Sovereign_PEU)
- **Component**: `mesh::AuthFlow`
- **Gap**: Callbacks for Rooms 1,3,4,5 not implemented; rooms not compiled in daemon
- **Impact**: 3FA flow cannot complete — Room 1→3→4→2→0→1 path broken
- **Evidence**: `auth_flow.hpp` defines callbacks for all rooms; `auth_flow.cpp` implements handlers but rooms not in daemon
- **Required Fix**: Compile Rooms 1,3,4,5; implement `EmailCheckCallback`, `LocationCheckCallback`, `CertCheckCallback`, `SitCheckCallback`, `FuelIssueCallback`
- **Dependencies**: Rooms 1,3,4,5 compiled in daemon
- **Effort**: 4 hours (wiring + callbacks)
- **Blocking**: 3FA authentication flow

---

### GAP-C10: D4 Censor Wired to ERM Stub — Enforcement Non-Functional
- **Severity**: CRITICAL
- **Divisions**: D4 (FC_FLOW-)
- **Component**: `mesh::Censor` + `erm_stub.hpp`
- **Gap**: Censor requires warrant+GL from ERM; ERM stub always returns false
- **Impact**: `Censor::enforce()` **always returns NO_WARRANT** — enforcement completely disabled
- **Evidence**: `censor.cpp:95-110` checks `erm_->has_warrant()` and `has_green_light()`; `erm_stub.hpp` returns false
- **Required Fix**: Remove `erm_stub.hpp` from CMakeLists.txt; wire Censor to real ERM
- **Dependencies**: Real ERM (port from D1 or implement)
- **Effort**: 2 hours (remove stub + wire real ERM)
- **Blocking**: All D4 enforcement

---

### GAP-C11: D3 ExecutorNode Verifies XOR Instead of HMAC (Crypto Mismatch)
- **Severity**: CRITICAL
- **Divisions**: D3 (Triage_Monitus-)
- **Component**: `ExecutorNode::verify_proof_signature()`
- **Gap**: Verifies **XOR of witness_a ⊕ witness_b** instead of HMAC-SHA256
- **Impact**: MonitusProofEngine generates HMAC-SHA256; ExecutorNode verifies XOR — **cryptographically incompatible**
- **Evidence**: `executor_node.cpp:60-75` — XOR verification; tests construct XOR signatures to pass
- **Required Fix**: Change `verify_proof_signature()` to use HMAC-SHA256 matching ProofEngine
- **Dependencies**: OpenSSL available; MonitusProofEngine uses HMAC-SHA256
- **Effort**: 2 days (fix + test)
- **Blocking**: Dual Lock proof verification integrity

---

### GAP-C12: D5 All Cross-Division Adapters Are STUBs
- **Severity**: CRITICAL
- **Divisions**: D5 (AI-FlowStation)
- **Components**: `peu_adapter_python`, `fc_flow_adapter.cpp`, `triage_adapter.cpp`, `native_ai` providers
- **Gap**: All cross-division adapters are **STUBs** — no functional connection to D1, D3, D4
- **Impact**: D5 cannot access D1 Judge/GL/ERM, D4 CrossBolt/Censor/Reflex, D3 Dual Lock, or real AI providers
- **Evidence**: `dashboard/flow_server.py:59` — `PEUAdapterType.STUB`; `FC_FLOW_CORE_AVAILABLE=FALSE`
- **Required Fix**: Implement real adapters for PEU, FC_FLOW, Triage, Native AI
- **Dependencies**: D1/D3/D4 functional endpoints
- **Effort**: 2 weeks (4 adapters)
- **Blocking**: D5 cross-division integration

---

## HIGH GAPS (Break Major Capability)

### GAP-H1: GreenLightTrigger War Mode Bypasses ALL Validation
- **Severity**: HIGH
- **Divisions**: D1
- **Component**: `GreenLightTrigger::on_green_light()`
- **Gap**: `if (war_mode_) { on_buzzkill_(gl, empty_warrant); return; }` — bypasses ALL warrant/GL validation
- **Impact**: War mode executes Buzzkill with **empty warrant** — no authorization check
- **Evidence**: `green_light_trigger.cpp:142-148`
- **Required Fix**: War mode should still require warrant/GL; only escalate response tier
- **Effort**: 2 hours

---

### GAP-H2: GreenLightTrigger No Signature Verification
- **Severity**: HIGH
- **Divisions**: D1
- **Component**: `GreenLightTrigger::validate_green_light()`
- **Gap**: `judge_signature` field passed through but **never cryptographically verified**
- **Impact**: Forged Green Lights accepted if warrant_id exists in map
- **Evidence**: `green_light_trigger.cpp:120-130` — only structural validation + map lookup
- **Required Fix**: Add HMAC verification of `judge_signature` using TokenEngine
- **Effort**: 3 hours

---

### GAP-H3: LawGic Placeholder Checks Throughout
- **Severity**: HIGH
- **Divisions**: D1
- **Component**: `LawGic` (multiple methods)
- **Gaps**:
  - `validate_3fa()`: boolean flags only, no crypto verification
  - `issue_green_light()`: only `warrant_id.empty()` check
  - `process_room3_override()`: only `auth_token.empty()` check
  - `handle_room_fall()`: `two_fa_valid = (fuel_flow_ != nullptr) && (token_engine_ != nullptr)` — pointer check only
- **Impact**: All authorization checks are structural/placeholder only
- **Required Fix**: Implement crypto validation for each check
- **Effort**: 1 week

---

### GAP-H4: LawGic Justice Log Uses std::hash (Not HMAC)
- **Severity**: HIGH
- **Divisions**: D1
- **Component**: `LawGic::justice_log()`
- **Gap**: Uses `std::hash<std::string>` for tamper evidence — **not cryptographically secure**
- **Impact**: Justice log tampering undetectable; anyone can recompute hash
- **Evidence**: `room_core.cpp:850-870` — `std::hash<std::string> hasher; size_t h = hasher(core + room_name_)`
- **Required Fix**: Replace with HMAC-SHA256 using session key
- **Effort**: 3 hours

---

### GAP-H5: TokenEngine PLACEHOLDER Secret Fallback
- **Severity**: HIGH
- **Divisions**: D1
- **Component**: `TokenEngine` constructor (`src/daemon/sovereign_daemon.cpp:68`)
- **Gap**: `if (!master_secret) master_secret = "PLACEHOLDER"` — insecure fallback
- **Impact**: If `SOVEREIGN_MASTER_KEY` env var not set, all HMAC derivations use "PLACEHOLDER"
- **Required Fix**: Fail startup if env var not set; remove fallback
- **Effort**: 15 minutes

---

### GAP-H6: Python BurnerGate `admit()` No HMAC Verification
- **Severity**: HIGH
- **Divisions**: D2 (Sovereign_FC_FLOWStation)
- **Component**: `BurnerGate.admit()` (`burner/burner_gate.py:45-55`)
- **Gap**: `if token not in bucket` — **set membership only, NO HMAC verification**
- **Impact**: Tokens accepted without signature verification
- **Evidence**: `burner_gate.py:45-55` — only set membership check
- **Required Fix**: Add HMAC verification before set membership check
- **Effort**: 2 hours

---

### GAP-H6: D3 CrossoverNode Timing-Only Validation
- **Severity**: HIGH
- **Divisions**: D3
- **Component**: `CrossoverNode::validate_crossover()`
- **Gap**: Checks flow cycle match + timing only — **NO cryptographic verification of witness A**
- **Impact**: No cryptographic proof of witness A integrity
- **Evidence**: `crossover_node.cpp:24` — `validate_crossover()` checks cycle match + timing only
- **Required Fix**: Add HMAC verification of witness A
- **Effort**: 2 hours

---

### GAP-H7: D4 Real Components Not in CMake Build (9 Components)
- **Severity**: HIGH
- **Divisions**: D4
- **Components**: CrossValidator, SlingshotValidator, BlackSeal, React, Reflex, Monitus, BurnerBridge, FuelLine, FuelTank, PredatorGate, BurnerBridge
- **Gap**: All implemented but **not in CMakeLists.txt** — not built
- **Impact**: 90% of D4 functionality unavailable
- **Evidence**: `core_engine/CMakeLists.txt` only builds crypto + censor + coin + token
- **Required Fix**: Add all components to `core_engine/CMakeLists.txt`
- **Effort**: 2 hours

---

### GAP-H8: D5 PEU Adapter STUB — No D1 Connection
- **Severity**: HIGH
- **Divisions**: D5
- **Component**: `peu_adapter_python` (STUB)
- **Gap**: `PEUAdapterType.STUB` — operation-name matching only, no Unix socket connection
- **Impact**: D5 cannot reach D1 Judge/GL/ERM
- **Required Fix**: Implement real Unix socket + JSON client to D1 JudgeBridge/ERMBridge
- **Effort**: 1 week

---

### GAP-H9: D5 FC_FLOW Adapter STUB — No D4 Connection
- **Severity**: HIGH
- **Divisions**: D5
- **Component**: `fc_flow_adapter.cpp` (STUB)
- **Gap**: `FC_FLOW_CORE_AVAILABLE=FALSE` — no access to CrossBolt, Censor, Reflex, BlackSeal, Reflex
- **Impact**: D5 cannot use D4 crypto/enforcement/isolation
- **Required Fix**: Implement real C++↔Python bridge to D4 core_engine
- **Effort**: 1 week

---

### GAP-H10: D5 Triage Adapter STUB — No D3 Dual Lock
- **Severity**: HIGH
- **Divisions**: D5
- **Component**: `triage_adapter.cpp` (STUB)
- **Gap**: Simulated witnesses only — no real Dual Lock verification
- **Impact**: No Dual Lock proof verification in D5
- **Required Fix**: Implement real C++↔Python bridge to D3 MonitusProofEngine/ExecutorNode
- **Effort**: 1 week

---

### GAP-H11: D5 Native AI Providers STUB — No Real Inference
- **Severity**: HIGH
- **Divisions**: D5
- **Components**: llama.cpp, OpenAI, Anthropic — all STUB
- **Gap**: All providers return simulated responses
- **Impact**: No real AI inference in D5
- **Required Fix**: Implement real providers (llama.cpp first via pybind11)
- **Effort**: 1 week

---

### GAP-H12: D4 EightCV Stub — No 8CV Engine
- **Severity**: HIGH
- **Divisions**: D4
- **Component**: `fc_flow::engine::EightCV` (25-line header stub)
- **Gap**: Only `boot()/shutdown()/is_live()` — no 8CV engine
- **Impact**: No 8CV mesh timing in D4
- **Required Fix**: Port D1 EightCV to D4 namespace or implement
- **Effort**: 1 week

---

### GAP-H13: D4 All Sector Stubs (S0-S6) — No Sector Implementations
- **Severity**: HIGH
- **Divisions**: D4
- **Components**: S0 SovereignFuel, S1 LogicLock, S2 EvoFuse, S3 Vortex, S4 Interceptor, S5 AiZQuaD, S6 FlowStation
- **Gap**: All 7 sectors are 23-line stubs (`boot()/shutdown()/is_live()` only)
- **Impact**: No sector implementations in D4
- **Required Fix**: Implement all 7 sectors or remove stubs
- **Effort**: 4 weeks

---

### GAP-H14: D4 Module Stubs (10 Duplicates) — Redundant Placeholders
- **Severity**: HIGH
- **Divisions**: D4
- **Components**: 10 module directories with duplicate stubs
- **Gap**: Redundant with sector stubs; code duplication
- **Impact**: Code confusion, build bloat
- **Required Fix**: Remove module stubs; keep only sector stubs
- **Effort**: 1 hour (cleanup)

---

## MEDIUM GAPS (Limit Functionality)

### GAP-M1: D1 UnixRelay Socket Paths Hardcoded
- **Severity**: MEDIUM
- **Gap**: Socket directory hardcoded to `/var/run/sovereign` — not configurable
- **Impact**: Deployment rigidity, permission issues
- **Fix**: Make socket directory configurable via env var

### GAP-M2: D1 TokenEngine No Key Rotation
- **Severity**: MEDIUM
- **Gap**: Master secret loaded once at startup; no rotation mechanism
- **Impact**: Long-term key compromise risk
- **Fix**: Add key rotation API and periodic rotation

### GAP-M3: D1 No Replay Protection for Warrants/GLs
- **Severity**: MEDIUM
- **Gap**: No nonce stores or sequence tracking for warrants/Green Lights
- **Impact**: Replay attacks possible on warrant/GL broadcasts
- **Fix**: Add nonce stores with TTL to GreenLightTrigger, ERMBridge, JudgeBridge

### GAP-M4: D2 BurnerGate Python IPC Different Socket Path
- **Severity**: MEDIUM
- **Gap**: D1 uses `/var/run/sovereign/room<N>.sock`; D2 uses `/tmp/burner_gate.sock`
- **Impact**: Cannot directly connect D1 relay to D2 burner IPC
- **Fix**: Configurable socket paths or adapter

### GAP-M5: D3 Duplicate Headers (triage_types.hpp / mesh_types.hpp)
- **Severity**: MEDIUM
- **Gap**: `include/triage_types.hpp` and `src/core/triage_types.hpp` duplicated; same for `mesh_types.hpp`
- **Impact**: Build confusion, potential inconsistency
- **Fix**: Consolidate to single location

### GAP-M6: D3 Unregistered Tests (3 Test Files)
- **Severity**: MEDIUM
- **Gap**: `test_audit_logging.cpp`, `test_sbom_validation.cpp`, `test_version_metadata.cpp` not in CMakeLists.txt
- **Impact**: Tests not run, functionality unverified
- **Fix**: Add to CMakeLists.txt

### GAP-M6: D4 BurnerBridge IPC Socket Path Hardcoded
- **Severity**: MEDIUM
- **Gap**: `/tmp/burner_gate.sock` hardcoded in `BurnerBridge` and `BurnerIPC`
- **Impact**: Deployment rigidity
- **Fix**: Configurable via constructor

### GAP-M7: D5 Dashboard No Real PEU/FC_FLOW/Triage Connection
- **Severity**: MEDIUM
- **Gap**: Dashboard shows "STUB" for all adapters; no real connection status
- **Impact**: Operators cannot verify cross-division connectivity
- **Fix**: Implement real adapter health checks

### GAP-M8: D5 No Real Green Light Connection to D1
- **Severity**: MEDIUM
- **Gap**: D5 `governance/authority.py` has local Green Light model but no D1 connection
- **Impact**: Green Light authority not enforced across divisions
- **Fix**: Implement PEU Adapter Green Light protocol

### GAP-M9: D5 No Real Triage Dual Lock Integration
- **Severity**: MEDIUM
- **Gap**: Triage Adapter STUB — no Dual Lock verification in pipeline
- **Impact**: VERIFY phase cannot use Dual Lock proof verification
- **Fix**: Implement Triage Adapter to D3 MonitusProofEngine/ExecutorNode

### GAP-M10: D5 No Real FC_FLOW Integration
- **Severity**: MEDIUM
- **Gap**: FC_FLOW Adapter STUB — no CrossBolt, Censor, Reflex, BlackSeal access
- **Impact**: VERIFY phase cannot use D4 crypto/enforcement/isolation
- **Fix**: Implement FC_FLOW Adapter to D4 core_engine

---

## LOW GAPS (Minor Inconvenience)

### GAP-L1: D1 Socket Paths Hardcoded in Multiple Places
- **Severity**: LOW
- **Locations**: JudgeBridge (`/tmp/sovereign/judge_python.sock`), ERMBridge (`/tmp/sovereign/erm_python.sock`), Daemon (`/var/run/sovereign`)
- **Fix**: Centralized config

### GAP-L2: D2 BurnerGate Python Duplicate Files
- **Severity**: LOW
- **Gap**: `burner/burner_gate.py` duplicated at `predator_gate/python/burner_gate.py`
- **Fix**: Remove duplicate

### GAP-L3: D3 Duplicate Headers
- **Severity**: LOW
- **Gap**: `include/triage_types.hpp` vs `src/core/triage_types.hpp` duplicated; same for `mesh_types.hpp`
- **Fix**: Consolidate to single location

### GAP-L4: D4 Module Stubs Duplicate Sector Stubs
- **Severity**: LOW
- **Gap**: 10 module directories duplicate 7 sector stubs
- **Fix**: Remove module stubs

### GAP-L5: D6 No Architectural Connectors to D1-D5
- **Severity**: LOW
- **Gap**: D6 only has operational tooling (OpenCode, GitHub CLI, Mission Registry)
- **Fix**: Not required — D6 is orchestration layer

### GAP-L6: Archived Branch Artifacts in Repos
- **Severity**: LOW
- **Gap**: `archive/` directories with old implementations
- **Fix**: Clean up or document

---

## INTEGRATION DEPENDENCY CHAIN (Critical Path)

```
D1 AUTHORITY CHAIN (must work first):
┌─────────────────────────────────────────────────────────────┐
│ 1. Rooms 0,1,3,4,5 compiled in daemon CMakeLists.txt        │
│    ↓                                                         │
│ 2. ApexPredator wired in daemon main loop                    │
│    ↓                                                         │
│ 3. AuthFlow callbacks wired for Rooms 1,3,4,5               │
│    ↓                                                         │
│ 4. JudgeBridge called in daemon main loop (or from LawGic)  │
│    ↓                                                         │
│ 5. ERMBridge mock fallback removed → fail closed            │
│    ↓                                                         │
│ 6. Python Judge Server: TEST_MODE removed, key rotated,     │
│    socket perms 0600                                        │
│    ↓                                                         │
│ 7. Python ERM Server: socket perms 0600, auth added         │
│    ↓                                                         │
│ 8. GreenLightTrigger: war mode fixed, sig verify added      │
│    ↓                                                         │
│ 9. LawGic: placeholder checks → crypto, std::hash → HMAC    │
│    ↓                                                         │
│ 10. TokenEngine PLACEHOLDER removed → require env var       │
└─────────────────────────────────────────────────────────────┘
                            ↓
D4 ENFORCEMENT (depends on D1 ERM):
┌─────────────────────────────────────────────────────────────┐
│ 1. Remove ERM stub from D4 CMakeLists.txt                   │
│ 2. Wire D4 Censor to real ERM (port D1 ERM or implement)   │
│ 3. Add all D4 real components to CMakeLists.txt             │
│ 4. Wire D4 BurnerBridge to BurnerIPC socket                 │
└─────────────────────────────────────────────────────────────┘
                            ↓
D5 CROSS-DIVISION ADAPTERS (depends on D1/D3/D4 functional):
┌─────────────────────────────────────────────────────────────┐
│ 1. Implement real PEU Adapter (Unix socket + JSON to D1)    │
│ 2. Implement real FC_FLOW Adapter (C++ bridge to D4)        │
│ 3. Implement real Triage Adapter (Dual Lock to D3)          │
│ 4. Implement real Native AI providers (llama.cpp first)     │
└─────────────────────────────────────────────────────────────┘
```

---

## MISSING ADAPTER SPECIFICATIONS

### Missing Adapter: PEU Adapter (D5 → D1)
- **Protocol**: Unix socket + JSON (matching JudgeBridge/ERMBridge)
- **Endpoints**: 
  - `/tmp/sovereign/judge_python.sock` (RULING_REQUEST/PING)
  - `/tmp/sovereign/erm_python.sock` (SCORE_EVIDENCE)
- **Methods Needed**:
  - `request_ruling(session_id, undisputed_token, flex_token)` → `JudgeRuling`
  - `judge_alive()` → bool
  - `score_evidence(bundle_id, session_id, target_id, items[])` → `EvidenceBundle`
- **Auth**: Must use same HMAC keys as D1

### Missing Adapter: FC_FLOW Adapter (D5 → D4)
- **Protocol**: C++ shared library + Python pybind11 bindings
- **Dependencies**: D4 `core_engine` library built
- **Methods Needed**:
  - `crossbolt_verify(pin_a, pin_b, lock, timestamp)` → `CrossBoltError`
  - `censor_enforce(target_id, mode, reason)` → `CensorResult`
  - `blackseal_isolate(sector_mask)`, `quarantine()`, `cut_fuel()`, `restore()`
  - `react_escalate(target_id, current_mode, threat_level)` → next mode
  - `reflex_trigger(target_id, evidence)` → immediate action
  - `fuel_line_deposit/withdraw/get_balance/promote/demote()`
  - `crossbolt_lock_verify(pin_a, pin_b, lock, timestamp)` → bool

### Missing Adapter: Triage Adapter (D5 → D3)
- **Protocol**: C++ shared library + Python pybind11 bindings
- **Dependencies**: D3 `triage` library built
- **Methods Needed**:
  - `monitus_generate_vector_a(flow_cycle, sector, entropy)` → `MSF_VectorA`
  - `monitus_generate_proof_signature(witness_a, witness_b, flow_cycle)` → HMAC signature
  - `crossover_ingest_vector_a(vector_a)`, `generate_vector_b()`, `validate_crossover()`
  - `executor_execute_order(command, witness_a, witness_b)` → `ExecutionStatus`
  - `executor_register_callback(command_type, callback)`

### Missing Adapter: Native AI Providers (D5)
- **Priority Order**: 
  1. **llama.cpp** (local, privacy, cost) — pybind11 to llama.cpp C API
  2. **OpenAI** — REST API, requires API key management
  3. **Anthropic** — REST API, requires API key management
- **Interface**: 
  - `generate(prompt, model, params)` → response
  - `stream_generate(prompt, model, params)` → async iterator
  - `embed(text, model)` → vector

---

## PROTOCOL INCOMPATIBILITY MATRIX

| Protocol | D1 | D2 | D3 | D4 | D5 | Compatible? |
|----------|----|----|----|----|----|-------------|
| **Unix Socket (Relay)** | `/var/run/sovereign/room<N>.sock` | `/tmp/burner_gate.sock` | N/A | `/tmp/burner_gate.sock` | STUB | **NO** |
| **Unix Socket (Judge)** | `/tmp/sovereign/judge_python.sock` | N/A | N/A | N/A | STUB | **NO** |
| **Unix Socket (ERM)** | `/tmp/sovereign/erm_python.sock` | N/A | N/A | N/A | STUB | **NO** |
| **Unix Socket (Operator)** | N/A | N/A | N/A | N/A | `/tmp/operator_shell_ipc.sock` | **NO** |
| **Unix Socket (Burner IPC)** | N/A | `/tmp/burner_gate.sock` | N/A | `/tmp/burner_gate.sock` | STUB | **PARTIAL** (D2↔D4 same) |
| **HTTP/REST** | N/A | N/A | N/A | N/A | `/api/*` | **NO** |
| **C API (PredatorGate)** | N/A | ✅ C API | N/A | N/A | STUB | **NO** |
| **JSON (Judge)** | `RULING_REQUEST`/`PING` | N/A | N/A | N/A | STUB | **NO** |
| **JSON (ERM)** | `SCORE_EVIDENCE` | N/A | N/A | N/A | STUB | **NO** |
| **JSON (Burner IPC)** | N/A | Framed (opcode+len) | N/A | Framed | STUB | **PARTIAL** |
| **C++ Class (PredatorGate)** | `mesh::` | `burner::` | N/A | `fc_flow::burner::` | STUB | **YES** (same API) |
| **C++ Class (ERM)** | `mesh::ERM` | N/A | N/A | `mesh::ERM` (stub) | STUB | **NO** (stub) |

---

## DEPENDENCY ORDER FOR FIXES

```
PHASE 1 (Week 1): D1 Authority Restoration
├── Fix GAP-C7 (compile Rooms 0,1,3,4,5)
├── Fix GAP-C8 (wire JudgeBridge)
├── Fix GAP-C2 (remove ERMBridge mock)
├── Fix GAP-C9 (wire AuthFlow rooms)
├── Fix GAP-C4 (remove TEST_MODE)
├── Fix GAP-C5 (rotate key, fix perms)
├── Fix GAP-C1 (wire JudgeBridge in loop)
├── Fix GAP-H5 (remove PLACEHOLDER)
├── Fix GAP-H4 (std::hash → HMAC)
├── Fix GAP-H3 (placeholder checks → crypto)

PHASE 2 (Week 2): D4 Enforcement Activation
├── Fix GAP-C3 (remove ERM stub)
├── Fix GAP-H7 (add 9 D4 components to CMake)
├── Fix GAP-H1 (war mode fix)
├── Fix GAP-H2 (GL sig verify)
├── Fix GAP-C10 (Censor → real ERM)
├── Fix GAP-H12 (EightCV stub)
├── Fix GAP-H13 (Sector stubs)
├── Fix GAP-H14 (Module stubs)

PHASE 3 (Week 3-4): Cross-Division Adapters
├── Fix GAP-C12 (D5 PEU Adapter)
├── Fix GAP-H8 (D5 PEU Adapter)
├── Fix GAP-H9 (D5 FC_FLOW Adapter)
├── Fix GAP-H10 (D5 Triage Adapter)
├── Fix GAP-H11 (D5 Native AI)
├── Fix GAP-H6 (D3 XOR→HMAC)
├── Fix GAP-H3 (LawGic crypto)
├── Fix GAP-M3 (replay protection)

PHASE 4 (Ongoing): Medium/Low Gaps
├── Configurable socket paths (GAP-M1, M4, M6)
├── Key rotation (GAP-M2)
├── Replay protection (GAP-M3)
├── Duplicate cleanup (GAP-L2, L3, L4)
├── Config consolidation (GAP-L1)
```

---

## EFFORT ESTIMATE SUMMARY

| Phase | Gaps Fixed | Estimated Effort | Risk if Deferred |
|-------|------------|------------------|------------------|
| Phase 1 (D1 Authority) | 12 Critical/High | ~20 hours | **Complete authority failure** |
| Phase 2 (D4 Enforcement) | 8 High/Critical | ~10 hours | **D4 enforcement dead** |
| Phase 3 (Cross-Division) | 5 Critical/High | ~80 hours | **D5 isolated** |
| Phase 4 (Medium/Low) | 10 Medium/Low | ~20 hours | **Operational friction** |
| **TOTAL** | **35 gaps** | **~130 hours** | **System non-functional** |

---

**Report Complete**: ULTRA3_INTEGRATION_GAP_REPORT.md  
**Classification**: INDEPENDENT INVESTIGATION — READ-ONLY  
**Status**: ✅ COMPLETE