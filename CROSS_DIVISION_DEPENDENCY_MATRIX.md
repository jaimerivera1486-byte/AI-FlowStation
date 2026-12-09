# CROSS_DIVISION_DEPENDENCY_MATRIX.md
## ULTRA — Component Ownership and Integration Map

**Mission**: ULTRA — Six-Division Report Intelligence & Architecture Review  
**Date**: 2026-12-05  
**Classification**: FOUNDER-LEVEL ARCHITECTURE INTELLIGENCE  
**Authority**: Founder — Sole Final Decision-Maker  

---

## 1. EXECUTIVE SUMMARY

This document maps the cross-division dependencies, component ownership, and integration interfaces across all six divisions. It identifies which division owns each capability, which divisions consume it, the interface used, implementation status, and failure behavior.

---

## 2. COMPONENT OWNERSHIP REGISTRY

### 2.1 Capability Ownership Matrix

| Capability | Owning Division | Repository | Primary File | Status |
|------------|-----------------|------------|--------------|--------|
| **LawGic Judge (Green Light)** | **D1** | `Sovereign_PEU` | `rooms/room2_lawgic/room_core.cpp` | ✅ **BUILT** |
| **Python Judge Server** | **D1** | `Sovereign_PEU` | `python/sovereign/judge_server.py` | ✅ **BUILT** |
| **Python ERM Server** | **D1** | `Sovereign_PEU` | `python/sovereign/erm_server.py` | ✅ **BUILT** |
| **8CV Engine** | **D1** | `Sovereign_PEU` | `src/core/eight_cv.hpp` | ✅ **BUILT** |
| **Buzzkill Enforcement** | **D1** | `Sovereign_PEU` | `src/burners/buzzkill.cpp` | ✅ **BUILT** |
| **PredatorGate** | **D1** | `Sovereign_PEU` | `src/burners/predator_gate.cpp` | ✅ **BUILT** |
| **Room 0 Apex SOC** | **D1** | `Sovereign_PEU` | `room0.cpp/.hpp` | ✅ **BUILT** |
| **ScrambleBoot** | **D1** | `Sovereign_PEU` | `src/burners/scramble_boot.cpp` | ✅ **BUILT** |
| **Mesh Socket** | **D1** | `Sovereign_PEU` | `include/mesh_socket.hpp` | ✅ **BUILT** |
| **Mesh KEK** | **D1** | `Sovereign_PEU` | `include/mesh_kek.hpp` | ✅ **BUILT** |
| **Mesh Transfer Token** | **D1** | `Sovereign_PEU` | `include/mesh_transfer_token.hpp` | ✅ **BUILT** |
| **GreenLightTrigger** | **D1** | `Sovereign_PEU` | `rooms/room1_cypher_reign/greenlight_trigger.cpp` | ✅ **BUILT** |
| **Campaign Correlator** | **D1** | `Sovereign_PEU` | `CampaignCorrelator.cpp/.hpp` | ✅ **BUILT** |
| **Doom Squad** | **D1** | `Sovereign_PEU` | `DoomSquad.cpp/.hpp` | ✅ **BUILT** |
| **Commander Channel** | **D1** | `Sovereign_PEU` | `CommanderChannel.cpp/.hpp` | ✅ **BUILT** |
| **Hook Nullifier** | **D1** | `Sovereign_PEU` | `HookNullifier.cpp/.hpp` | ✅ **BUILT** |
| **Watchlist** | **D1** | `Sovereign_PEU` | `Watchlist.cpp/.hpp` | ✅ **BUILT** |

| Capability | Owning Division | Repository | Primary File | Status |
|------------|-----------------|------------|--------------|--------|
| **FlowStation Core** | **D2** | `Sovereign_FC_FLOWStation` | `FlowStation-v1.1.0-FC_FLOW.py` | ✅ **BUILT** |
| **Flow Lock** | **D2** | `Sovereign_FC_FLOWStation` | `flow_lock.py` | ✅ **BUILT** |
| **Flow Integrate** | **D2** | `Sovereign_FC_FLOWStation` | `flow_integrate.py` | ✅ **BUILT** |
| **Flow Sort** | **D2** | `Sovereign_FC_FLOWStation` | `flow_sort.py` | ✅ **BUILT** |
| **Flow Split** | **D2** | `Sovereign_FC_FLOWStation` | `flow_split.py` | ✅ **BUILT** |
| **Pipeline Tests** | **D2** | `Sovereign_FC_FLOWStation` | `src/pipeline/tests/` | ✅ **BUILT** |
| **Flow Lock (C++)** | **D2** | `Sovereign_FC_FLOWStation` | `src/pipeline/flow_lock.cpp` | ✅ **BUILT** |
| **PTY Terminal** | **D2** | `Sovereign_FC_FLOWStation` | `src/operator/shell.cpp` | ✅ **BUILT** |
| **Memory Depot** | **D2** | `AI-FlowStation` | `memory_depot/depot.py` | ✅ **BUILT** |
| **Governance/Authority** | **D2** | `AI-FlowStation` | `governance/authority.py` | ✅ **BUILT** |
| **Logic Lock (Python)** | **D2** | `AI-FlowStation` | `src/pipeline/flow_lock.py` | ✅ **BUILT** |
| **Logic Lock (C++)** | **D2** | `AI-FlowStation` | `src/pipeline/flow_lock.cpp` | ✅ **BUILT** |
| **PTY Terminal (C++)** | **D2** | `AI-FlowStation` | `src/operator/shell.cpp` | ✅ **BUILT** |
| **Memory Depot** | **D2** | `AI-FlowStation` | `memory_depot/depot.py` | ✅ **BUILT** |
| **Governance/Authority** | **D2** | `AI-FlowStation` | `governance/authority.py` | ✅ **BUILT** |
| **Pipeline Phases** | **D2** | `AI-FlowStation` | `src/pipeline/flow_*.py` | ✅ **BUILT** |
| **AI Providers** | **D2** | `AI-FlowStation` | `src/pipeline/agents/` | 🔄 **STUB** |
| **PEU Adapter** | **D2** | `AI-FlowStation` | `src/pipeline/adapters/peu_adapter.py` | 🔄 **STUB** |
| **FC_FLOW Adapter** | **D2** | `AI-FlowStation` | `src/pipeline/adapters/fc_flow_adapter.py` | 🔄 **STUB** |
| **Triage Adapter** | **D2** | `AI-FlowStation` | `src/pipeline/adapters/triage_adapter.py` | 🔄 **STUB** |

| Capability | Owning Division | Repository | Primary File | Status |
|------------|-----------------|------------|--------------|--------|
| **Monitus Proof Engine** | **D3** | `Triage_Monitus-` | `src/sectors/s0_monitus/monitus_proof_engine.cpp` | ✅ **BUILT** |
| **Crossover Node** | **D3** | `Triage_Monitus-` | `src/sectors/s3_crossover/crossover_node.cpp` | ✅ **BUILT** |
| **Executor Node** | **D3** | `Triage_Monitus-` | `src/sectors/s5_executor/executor_node.cpp` | ⚠️ **BLOCKED** |
| **Sector 4 Interceptor** | **D3** | `Triage_Monitus-` | `src/sectors/s0_monitus/sector4_interceptor.cpp` | 🔄 **PROPOSED** |
| **Dialysis Pump** | **D3** | `Triage_Monitus-` | `src/hardware/dialysis_pump.cpp` | ✅ **BUILT** |
| **Mesh Types** | **D3** | `Triage_Monitus-` | `src/core/mesh_types.hpp` | ✅ **BUILT** |
| **Triage Types** | **D3** | `Triage_Monitus-` | `src/core/triage_types.hpp` | ✅ **BUILT** |

| Capability | Owning Division | Repository | Primary File | Status |
|------------|-----------------|------------|--------------|--------|
| **Censor** | **D4** | `FC_FLOW-` | `core_engine/src/enforcement/censor.cpp` | ⚠️ **REAL, UNWIRED** |
| **CrossBolt / CrossBoltLock** | **D4** | `FC_FLOW-` | `core_engine/src/crypto/crossbolt.cpp` | ✅ **REAL, UNWIRED** |
| **BlackSeal** | **D4** | `FC_FLOW-` | `core_engine/src/enforcement/blackseal.cpp` | ✅ **REAL, UNWIRED** |
| **React** | **D4** | `FC_FLOW-` | `core_engine/src/enforcement/react.cpp` | ✅ **REAL, UNWIRED** |
| **Reflex** | **D4** | `FC_FLOW-` | `core_engine/src/enforcement/reflex.cpp` | ✅ **REAL, UNWIRED** |
| **Monitus (port)** | **D4** | `FC_FLOW-` | `core_engine/src/enforcement/monitus.cpp` | ⚠️ **REAL, UNWIRED** |
| **PredatorGate / CrossValidator** | **D4** | `FC_FLOW-` | `core_engine/src/burner/predator_gate.cpp` | ⚠️ **REAL, UNWIRED** |
| **CrossBolt / CrossBoltLock** | **D4** | `FC_FLOW-` | `core_engine/src/crypto/crossbolt.cpp` | ✅ **REAL, UNWIRED** |
| **BlackSeal / React / Reflex** | **D4** | `FC_FLOW-` | `core_engine/src/enforcement/` | ✅ **REAL, UNWIRED** |
| **Monitus (port)** | **D4** | `FC_FLOW-` | `core_engine/src/enforcement/monitus.cpp` | ⚠️ **REAL, UNWIRED** |
| **PredatorGate / CrossValidator** | **D4** | `FC_FLOW-` | `core_engine/src/burner/predator_gate.cpp` | ⚠️ **REAL, UNWIRED** |
| **Sectors S0–S6** | **D4** | `FC_FLOW-` | `core_engine/include/fc_flow/sectors/` | 🔄 **STUB** |
| **ERM Stub** | **D4** | `FC_FLOW-` | `core_engine/include/fc_flow/enforcement/erm_stub.hpp` | 🔄 **STUB** |

| Capability | Owning Division | Repository | Primary File | Status |
|------------|-----------------|------------|--------------|--------|
| **Pipeline Dashboard** | **D5** | `AI-FlowStation` | `src/pipeline/mexiflow_dashboard.py` | ✅ **BUILT** |
| **Pipeline FORGE** | **D5** | `AI-FlowStation` | `src/pipeline/flow_forge.py` | ✅ **BUILT** |
| **Pipeline LOCK** | **D5** | `AI-FlowStation` | `src/pipeline/flow_lock.py` | ✅ **BUILT** |
| **Pipeline SPLIT** | **D5** | `AI-FlowStation` | `src/pipeline/flow_split.py` | ✅ **BUILT** |
| **Pipeline SORT** | **D5** | `AI-FlowStation` | `src/pipeline/flow_sort.py` | ✅ **BUILT** |
| **Pipeline INTEGRATE** | **D5** | **D5** | `AI-FlowStation` | `src/pipeline/flow_integrate.py` | ✅ **BUILT** |
| **Pipeline VERIFY** | **D5** | `AI-FlowStation` | `src/pipeline/flow_verify.py` | ✅ **BUILT** |
| **Logic Lock (Python)** | **D5** | `AI-FlowStation` | `src/pipeline/flow_lock.py` | ✅ **BUILT** |
| **Logic Lock (C++)** | **D5** | `AI-FlowStation` | `src/pipeline/flow_lock.cpp` | ✅ **BUILT** |
| **PTY Terminal (C++)** | **D5** | `AI-FlowStation` | `src/operator/shell.cpp` | ✅ **BUILT** |
| **Memory Depot** | **D5** | `AI-FlowStation` | `memory_depot/depot.py` | ✅ **BUILT** |
| **Governance/Authority** | **D5** | `AI-FlowStation` | `governance/authority.py` | ✅ **BUILT** |
| **Pipeline Phases** | **D5** | `AI-FlowStation` | `src/pipeline/flow_*.py` | ✅ **BUILT** |
| **AI Providers** | **D5** | `AI-FlowStation` | `src/pipeline/agents/` | 🔄 **STUB** |
| **PEU Adapter** | **D5** | `AI-FlowStation` | `src/pipeline/adapters/peu_adapter.py` | 🔄 **STUB** |
| **FC_FLOW Adapter** | **D5** | `AI-FlowStation` | `src/pipeline/adapters/fc_flow_adapter.py` | 🔄 **STUB** |
| **Triage Adapter** | **D5** | `AI-FlowStation` | `src/pipeline/adapters/triage_adapter.py` | 🔄 **STUB** |
| **Native AI Providers** | **D5** | `AI-FlowStation` | `src/pipeline/agents/` | 🔄 **STUB** |

| Capability | Owning Division | Repository | Status |
|------------|-----------------|------------|--------|
| **MexiFLOW Industrial Vision** | **D6** | `AI-FlowStation` (reports) | 📋 **PROJECTED** |
| **Industrial Monitoring** | **D6** | `AI-FlowStation` (reports) | 📋 **PROJECTED** |
| **Predictive Maintenance** | **D6** | `AI-FlowStation` (reports) | 📋 **PROJECTED** |
| **Digital Twins** | **D6** | `AI-FlowStation` (reports) | 📋 **PROJECTED** |
| **Energy Optimization** | **D6** | `AI-FlowStation` (reports) | 📋 **PROJECTED** |
| **Quality Intelligence** | **D6** | `AI-FlowStation` (reports) | 📋 **PROJECTED** |
| **Supply Chain Intelligence** | **D6** | `AI-FlowStation` (reports) | 📋 **PROJECTED** |

---

## 2. CROSS-DIVISION DEPENDENCY MATRIX

### 2.1 Dependency Map — Producer → Consumer

| Producer Division | Capability | Consumer Division(s) | Interface | Status | Tested | Failure Behavior |
|-------------------|------------|----------------------|-----------|--------|--------|------------------|
| **D1 → D2** | LawGic Judge (Green Light) | D2 (AI-FlowStation) | Unix socket `/tmp/sovereign/judge_python.sock` | 🔄 **STUB** | ❌ No | Adapter returns error |
| **D1 → D2** | Python ERM Server | D2 (AI-FlowStation) | Unix socket `/tmp/sovereign/erm_python.sock` | 🔄 **STUB** | ❌ No | Adapter returns error |
| **D1 → D2** | 8CV Engine / Token Authority | D2 (AI-FlowStation) | Mesh socket / token validation | 🔄 **STUB** | ❌ No | Adapter returns error |
| **D1 → D3** | LawGic Judge (Green Light) | D3 (Triage Monitus) | Unix socket `/tmp/sovereign/judge_python.sock` | 🔄 **STUB** | ❌ No | Simulated witnesses |
| **D1 → D3** | Python ERM Server | D3 (Triage Monitus) | Unix socket `/tmp/sovereign/erm_python.sock` | 🔄 **STUB** | ❌ No | Simulated witnesses |
| **D1 → D4** | Buzzkill (Censor source) | D4 (FC_FLOW) | C++ header/include | ⚠️ **REAL, UNWIRED** | ❌ No | Censor non-functional |
| **D1 → D4** | Buzzkill (Censor source) | D4 (FC_FLOW) | C++ header/include | ⚠️ **REAL, UNWIRED** | ❌ No | Censor non-functional |
| **D1 → D4** | PredatorGate | D4 (FC_FLOW) | C++ header/include | ⚠️ **REAL, UNWIRED** | ❌ No | Unwired |
| **D1 → D4** | Buzzkill (Censor source) | D4 (FC_FLOW) | C++ header/include | ⚠️ **REAL, UNWIRED** | ❌ No | Censor non-functional |
| **D1 → D5** | LawGic Judge (Green Light) | D5 (AI-FlowStation) | Unix socket `/tmp/sovereign/judge_python.sock` | 🔄 **STUB** | ❌ No | Adapter returns error |
| **D1 → D5** | Python ERM Server | D5 (AI-FlowStation) | Unix socket `/tmp/sovereign/erm_python.sock` | 🔄 **STUB** | ❌ No | Adapter returns error |
| **D1 → D5** | 8CV Engine / Token Authority | D5 (AI-FlowStation) | Mesh socket / token validation | 🔄 **STUB** | ❌ No | Adapter returns error |
| **D1 → D6** | LawGic Judge (Green Light) | D6 (MexiFLOW Industrial) | Warrant/GL workflow | 📋 **PROJECTED** | ❌ No | N/A |
| **D1 → D6** | 8CV Engine / Token Authority | D6 (MexiFLOW Industrial) | Mesh socket / token validation | 📋 **PROJECTED** | ❌ No | N/A |
| **D2 → D1** | FlowStation Core | D1 (Sovereign PEU) | N/A (D1 is foundation) | N/A | N/A | N/A |
| **D2 → D3** | FlowStation Core | D3 (Triage Monitus) | N/A | N/A | N/A | N/A |
| **D2 → D4** | FlowStation Core | D4 (FC_FLOW) | N/A | N/A | N/A | N/A |
| **D2 → D5** | Pipeline, Logic Lock, PTY, Memory Depot | D5 (AI-FlowStation) | **SAME REPO** — Direct calls | ✅ **BUILT** | ✅ **TESTED** | Direct call failure |
| **D2 → D6** | Pipeline, Logic Lock, PTY, Memory Depot | D6 (MexiFLOW Industrial) | API / Library | 📋 **PROJECTED** | ❌ No | N/A |
| **D3 → D1** | Dual Lock Proof | D1 (Sovereign PEU) | Unix socket / HMAC | ⚠️ **BLOCKED** | ❌ No | Dual Lock broken |
| **D3 → D4** | Monitus Proof Engine (port) | D4 (FC_FLOW) | C++ header/include | ⚠️ **REAL, UNWIRED** | ❌ No | Unwired |
| **D3 → D5** | Dual Lock Proof | D5 (AI-FlowStation) | Adapter interface | 🔄 **STUB** | ❌ No | Simulated witnesses |
| **D3 → D6** | Dual Lock Proof | D6 (MexiFLOW Industrial) | Warrant/GL workflow | 📋 **PROJECTED** | ❌ No | N/A |
| **D4 → D1** | Censor, CrossBolt, Reflex | D1 (Sovereign PEU) | N/A (D1 is foundation) | N/A | N/A | N/A |
| **D4 → D2** | Censor, CrossBolt, Reflex | D2 (FlowStation) | C++ header/include | ⚠️ **REAL, UNWIRED** | ❌ No | Unwired |
| **D4 → D3** | Monitus (port), CrossBolt | D3 (Triage Monitus) | C++ header/include | ⚠️ **REAL, UNWIRED** | ❌ No | Unwired |
| **D4 → D5** | Censor, CrossBolt, Reflex | D5 (AI-FlowStation) | Adapter interface | 🔄 **STUB** | ❌ No | Adapter returns error |
| **D4 → D6** | Censor, CrossBolt, Reflex | D6 (MexiFLOW Industrial) | API / Library | 📋 **PROJECTED** | ❌ No | N/A |
| **D5 → D1** | Pipeline, Logic Lock, Memory Depot | D1 (Sovereign PEU) | N/A (D1 is foundation) | N/A | N/A | N/A |
| **D5 → D3** | Pipeline, Logic Lock | D3 (Triage Monitus) | Adapter interface | 🔄 **STUB** | ❌ No | Simulated witnesses |
| **D5 → D4** | Pipeline, Logic Lock | D4 (FC_FLOW) | Adapter interface | 🔄 **STUB** | ❌ No | Adapter returns error |
| **D5 → D6** | Pipeline, Logic Lock, PTY, Memory Depot | D6 (MexiFLOW Industrial) | API / Library | 📋 **PROJECTED** | ❌ No | N/A |
| **D6 → D1** | Industrial telemetry | D1 (Sovereign PEU) | Warrant/GL workflow | 📋 **PROJECTED** | ❌ No | N/A |
| **D6 → D5** | Industrial telemetry | D5 (AI-FlowStation) | API / Library | 📋 **PROJECTED** | ❌ No | N/A |

---

## 3. INTERFACE SPECIFICATIONS

### 3.1 D1 → All Divisions: Python Judge Server Interface

| Aspect | Specification |
|--------|---------------|
| **Interface** | Unix Domain Socket |
| **Socket Path** | `/tmp/sovereign/judge_python.sock` |
| **Protocol** | Custom binary protocol over Unix socket |
| **Authentication** | HMAC-SHA256 (bypassed in TEST_MODE) |
| **Operations** | `REQUEST_GREEN_LIGHT`, `VALIDATE_TOKEN`, `GET_STATUS` |
| **Current Status** | 🔄 **STUB** — Not deployed in D2, D5 adapters |
| **Failure Behavior** | Adapter returns error / simulated response |

### 3.2 D1 → All Divisions: Python ERM Server Interface

| Aspect | Specification |
|--------|---------------|
| **Interface** | Unix Domain Socket |
| **Socket Path** | `/tmp/sovereign/erm_python.sock` |
| **Protocol** | Custom binary protocol over Unix socket |
| **Authentication** | HMAC-SHA256 (bypassed in TEST_MODE) |
| **Operations** | `SUBMIT_EVIDENCE`, `GET_SCORE`, `GET_THRESHOLD` |
| **Threshold** | 0.75 cumulative for Green Light |
| **Current Status** | 🔄 **STUB** — Not deployed in D2, D5 adapters |
| **Failure Behavior** | Adapter returns error / simulated response |

### 3.3 D1 → D2/D5: 8CV Engine / Token Authority

| Aspect | Specification |
|--------|---------------|
| **Interface** | Mesh Socket (Unix Domain Socket) |
| **Socket Path** | `/tmp/sovereign/mesh_*` (via mesh socket layer) |
| **Protocol** | Custom mesh protocol |
| **Authentication** | HMAC-SHA256 token validation |
| **Token Types** | UNDISPUTED (root), FLEX (subordinate) |
| **Validation Rate** | 222K/sec/core (UNVERIFIED) |
| **Current Status** | 🔄 **STUB** — Mesh socket layer in `mesh/socket-layer` branch |
| **Failure Behavior** | Adapter returns error / simulated response |

### 3.4 D1 → D4: Buzzkill → Censor

| Aspect | Specification |
|--------|---------------|
| **Interface** | C++ Header/Include |
| **Source** | `Sovereign_PEU/src/burners/buzzkill.cpp` |
| **Target** | `FC_FLOW-/core_engine/src/enforcement/censor.cpp` |
| **Current Status** | ⚠️ **REAL, UNWIRED** — ERM stub blocks Censor |
| **Dependency** | Requires ERM for warrant check |
| **Gap** | ERM stub in D4 (`erm_stub.hpp`) makes Censor non-functional |

### 3.5 D3 → D1/D4/D5: Dual Lock Proof

| Aspect | Specification |
|--------|---------------|
| **Interface** | Unix Socket / HMAC |
| **Proof Engine** | `Triage_Monitus-/src/sectors/s0_monitus/monitus_proof_engine.cpp` |
| **Algorithm** | HMAC-SHA256 (6 components) |
| **Crossover Node** | SHA-256 orthogonal witness |
| **Executor Node** | ⚠️ **BLOCKED** — XOR verify vs HMAC generate mismatch |
| **Current Status** | ⚠️ **BLOCKED** — Executor Node XOR mismatch |
| **Failure Behavior** | Dual Lock proof path completely broken |

---

## 4. INTERFACE IMPLEMENTATION STATUS SUMMARY

| Interface | Producer | Consumer | Status | Tested | Auth Preserved | Failure Mode |
|-----------|----------|----------|--------|--------|----------------|--------------|
| **Judge Server Socket** | D1 | D2, D5 | 🔄 STUB | ❌ No | ⚠️ TEST_MODE bypass | Adapter error |
| **ERM Server Socket** | D1 | D2, D5 | 🔄 STUB | ❌ No | ⚠️ TEST_MODE bypass | Adapter error |
| **Mesh Socket / Token** | D1 | D2, D5 | 🔄 STUB | ❌ No | ⚠️ TEST_MODE bypass | Adapter error |
| **Buzzkill → Censor** | D1 | D4 | ⚠️ UNWIRED | ❌ No | ✅ Preserved | Censor non-functional |
| **PredatorGate → D4** | D1 | D4 | ⚠️ UNWIRED | ❌ No | ✅ Preserved | Unwired |
| **Dual Lock Proof** | D3 | D1, D4, D5 | ⚠️ BLOCKED | ❌ No | ❌ HMAC→XOR | Proof path broken |
| **D2 → D5 (Internal)** | D2 | D5 | ✅ BUILT | ✅ Yes | ✅ Preserved | Direct call fail |
| **D2 → D6** | D2 | D6 | 📋 PROJECTED | ❌ No | N/A | N/A |
| **D5 → D6** | D5 | D6 | 📋 PROJECTED | ❌ No | N/A | N/A |

---

## 5. DUPLICATE FUNCTIONALITY & CONFLICTS

| Duplicate Capability | Divisions | Primary Owner | Conflict | Resolution |
|----------------------|-----------|---------------|----------|------------|
| **8CV Engine** | D1, D2, D4 | **D1** (authoritative) | D2, D4 have copies/includes | D1 is authoritative; D2, D4 should consume via interface |
| **Buzzkill/Censor** | D1, D4 | **D1** (authoritative) | D4 rebrands as Censor | D4 should consume D1 via interface |
| **PredatorGate** | D1, D2, D4 | **D1** (authoritative) | D2, D4 have copies/includes | D1 authoritative; D2, D4 should consume |
| **Monitus Proof Engine** | D3, D4 | **D3** (authoritative) | D4 ports Monitus | D4 should consume D3 via interface |
| **CrossBolt** | D2, D4 | **D4** (libsodium native) | D2 references | D4 owns libsodium implementation |
| **Logic Lock** | D2, D5 | **D2/D5** (both maintained) | Both have implementations | Both maintained — clarify ownership |
| **Memory Depot** | D2, D5 | **D5** (AI-FlowStation) | D2 references | D5 owns; D2 should consume |
| **Governance/Authority** | D2, D5 | **D5** (AI-FlowStation) | D2 references | D5 owns; D2 should consume |
| **Mesh Socket** | D1, D2 | **D1** (authoritative) | D2 references | D1 owns mesh layer |

---

## 6. FAILURE MODE ANALYSIS

| Dependency | Failure Scenario | Impact | Current Mitigation | Recommended Mitigation |
|------------|------------------|--------|-------------------|------------------------|
| **D1 Judge Server → D2/D5** | Judge Server down | No Green Light issuance possible | Adapter returns error | Circuit breaker, cached GL, degraded mode |
| **D1 ERM Server → D2/D5** | ERM Server down | No evidence scoring | Adapter returns error | Cached scores, degraded mode |
| **D1 Mesh/Token → D2/D5** | Mesh down | No token validation | Adapter returns error | Local token cache, degraded mode |
| **D1 Buzzkill → D4 Censor** | Buzzkill down | Censor non-functional | Censor non-functional | Censor-native warrant check |
| **D3 Dual Lock → D1/D4/D5** | Dual Lock broken | No verification possible | Proof path broken | Fix HMAC→XOR mismatch |
| **D2 → D5 (Internal)** | D2 core down | D5 pipeline fails | Direct call failure | Process isolation, health checks |
| **D2 → D6** | D2 core down | D6 cannot build pipelines | N/A (projected) | Service isolation |
| **D5 → D6** | D5 core down | D6 cannot orchestrate | N/A (projected) | Service isolation |

---

## 7. AUTHORITY PRESERVATION ACROSS BOUNDARIES

| Boundary | Authority Preserved? | Mechanism | Risk |
|----------|---------------------|-----------|------|
| **D1 → D2** | ⚠️ PARTIAL | Socket + HMAC (bypassed in TEST_MODE) | TEST_MODE bypass |
| **D1 → D5** | ⚠️ PARTIAL | Socket + HMAC (bypassed in TEST_MODE) | TEST_MODE bypass |
| **D1 → D4** | ✅ PRESERVED | C++ headers, no auth bypass | None |
| **D1 → D3** | ⚠️ PARTIAL | Socket + HMAC (bypassed in TEST_MODE) | TEST_MODE bypass |
| **D3 → D1** | ❌ BROKEN | HMAC→XOR mismatch | Proof path broken |
| **D3 → D4** | ⚠️ UNWIRED | C++ headers, no auth | Not connected |
| **D2 → D5** | ✅ PRESERVED | Direct calls, same repo | None |
| **D2 → D1** | N/A | D1 is foundation | None |
| **D5 → D1** | ⚠️ PARTIAL | Socket + HMAC (bypassed in TEST_MODE) | TEST_MODE bypass |
| **D5 → D4** | ⚠️ PARTIAL | Socket + HMAC (bypassed in TEST_MODE) | TEST_MODE bypass |
| **D5 → D3** | ⚠️ PARTIAL | Socket + HMAC (bypassed in TEST_MODE) | TEST_MODE bypass |

---

## 8. INTEGRATION PRIORITIES

| Priority | Integration | Blockers | Effort | Value |
|----------|-------------|----------|--------|-------|
| **P0** | D1 Judge/ERM → D2, D5 adapters | TEST_MODE, hardcoded keys, socket perms | 2-3 weeks | Enable live mesh |
| **P0** | D3 HMAC→XOR fix | Executor Node XOR verify | 2-4 weeks | Restore Dual Lock |
| **P0** | D4 ERM stub → real ERM | ERM stub in Censor | 3-4 weeks | Enable Censor |
| **P1** | D4 Sectors S0-S6 | 23-line stubs only | 6-8 weeks | Complete D4 |
| **P1** | Cross-repo adapters (PEU, FC_FLOW, Triage) | All STUBs | 6-8 weeks | Live mesh |
| **P1** | Mesh socket layer integration | `mesh/socket-layer` branch | 4-6 weeks | Live mesh comms |
| **P2** | Native AI providers (llama.cpp) | All STUB | 4-6 weeks | Local inference |
| **P2** | D6 MexiFLOW Industrial integration | All projected | 12+ weeks | Industrial product |
| **P3** | Historical XML/8CC archive | Lab notes only | 2-4 weeks | Knowledge preservation |

---

## 7. INTERFACE CONTRACTS — SPECIFICATIONS

### 7.1 D1 Judge Server Interface Contract

```python
# Interface: Unix Domain Socket
# Path: /tmp/sovereign/judge_python.sock
# Protocol: Custom binary
# Auth: HMAC-SHA256 (bypassed in TEST_MODE)
# Operations:
#   REQUEST_GREEN_LIGHT(warrant, evidence) -> GreenLightResponse
#   VALIDATE_TOKEN(token) -> ValidationResult
#   GET_STATUS() -> JudgeStatus
```

### 7.2 D1 ERM Server Interface Contract

```python
# Interface: Unix Domain Socket
# Path: /tmp/sovereign/erm_python.sock
# Protocol: Custom binary
# Auth: HMAC-SHA256 (bypassed in TEST_MODE)
# Operations:
#   SUBMIT_EVIDENCE(evidence) -> EvidenceReceipt
#   GET_SCORE(evidence_id) -> Score (0.0-1.0)
#   GET_THRESHOLD() -> 0.75
```

### 7.3 D1 Mesh/Token Interface Contract

```cpp
// Interface: Unix Domain Socket (Mesh Socket Layer)
// Path: /tmp/sovereign/mesh_*
// Protocol: Custom mesh protocol
// Auth: HMAC-SHA256 token validation
// Operations:
//   VALIDATE_TOKEN(token) -> ValidationResult
//   GENERATE_TOKEN(type, params) -> Token
//   REVOKE_TOKEN(token_id) -> RevocationResult
```

### 7.4 D2 → D5 Internal Interface Contract

```python
# Interface: Direct Python/C++ calls (same repository)
// Components:
//   Pipeline Phases: flow_forge, flow_lock, flow_split, flow_sort, flow_integrate, flow_verify
//   Logic Lock: flow_lock.py / flow_lock.cpp
//   PTY Terminal: shell.cpp (C++) + pybind11 bindings
//   Memory Depot: depot.py (Python) + C++ (XChaCha20 + Argon2id)
//   Governance: authority.py
// All direct calls, no network boundary
```

### 7.5 D5 → D6 Projected Interface Contract

```python
# Interface: REST/gRPC API (projected)
// Base URL: https://api.mexiflow-industrial.local/v1
// Auth: UNDISPUTED/FLEX token + HMAC
// Endpoints:
//   POST /telemetry/ingest
//   POST /diagnostics/analyze
//   POST /twins/sync
//   POST /actions/authorize (requires GL)
//   GET /evidence/{id}
//   GET /health
```

---

## 8. CONCLUSION

The cross-division dependency matrix reveals a **hub-and-spoke architecture** centered on **D1 (Sovereign PEU)** as the authoritative foundation, with **D5 (AI-FlowStation)** as the primary consumer and integrator.

**Critical Integration Gaps:**
1. **All D1→D2/D5 adapters are STUBs** — no live mesh integration
2. **D3 Dual Lock is BLOCKED** — HMAC→XOR mismatch
3. **D4 Censor non-functional** — ERM stub blocks warrant checks
4. **All cross-repo adapters are STUBs** — no live mesh integration

**Immediate Integration Priorities (P0):**
1. Fix D1 Judge/ERM adapters (remove TEST_MODE, rotate keys, fix sockets)
2. Fix D3 HMAC→XOR mismatch (Executor Node)
3. Wire real ERM to D4 Censor (or implement Censor-native check)
4. Implement D4 sectors S0–S6

**Architectural Integrity**: The hub-and-spoke model is sound. D1 remains the authoritative foundation. All other divisions correctly consume D1 services (when wired). The authority doctrine is preserved across boundaries — no division usurps LawGic's sole Green Light authority.

---

**Matrix Complete** — Cross-division dependencies mapped, interfaces specified, failure modes analyzed.

**Report Generated**: 2026-12-05  
**Authority**: Founder — Sole Final Decision-Maker  
**Classification**: FOUNDER-LEVEL ARCHITECTURE INTELLIGENCE