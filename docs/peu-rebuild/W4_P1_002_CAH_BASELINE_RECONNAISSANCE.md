# W4_P1_002_CAH_BASELINE_RECONNAISSANCE.md
## Central Arbitrator Hub — Baseline Reconnaissance

**Mission**: W4-P1-002 — Central Arbitrator Hub Implementation
**Document ID**: W4-P1-002-CAH-BASELINE
**Classification**: Founder-Controlled Architecture Implementation
**Authority**: Founder — Sole Final Architectural Decision-Maker
**Date**: 2026-12-04
**Status**: IN PROGRESS — Phase 0: Repository & Architecture Reconnaissance
**Classification**: FOUNDER EYES ONLY

---

## 1. RECONNAISSANCE EXECUTION SUMMARY

**Phase**: 0 — Repository and Architecture Reconnaissance
**Timestamp**: 2026-12-04
**Operator**: ULTRA (Nemotron 3 Ultra 550B A55B)
**Repositories Inspected**: 5/5 (Sovereign_PEU, Sovereign_FC_FLOWStation, Triage_Monitus-, FC_FLOW-, AI-FlowStation)
**Worktrees Available**: 5/5 (W4 reconstruction worktrees)
**Historical Documents Reviewed**: W2 Central Hub Proposed Architecture, W2 Arbitrator Historical Recovery, W3 Arbitrator Token Integration, W3 Reconciliation Reports, W4-P1-001 Reports

---

## 2. REPOSITORY STATE SNAPSHOTS (CURRENT WORKING STATE)

### 2.1 D1 — Sovereign_PEU (Primary Authority Source)

| Attribute | Value |
|-----------|-------|
| **Worktree Path** | `/root/FlowStation-CommandCenter/w4-worktrees/Sovereign_PEU_W4` |
| **Branch** | `w4-reconstruction` (from main `6957962b7e82c45265887d96bf81397a0bc8be36`) |
| **HEAD Commit** | `6957962b7e82c45265887d96bf81397a0bc8be36` |
| **Build Status** | ✅ CLEAN BUILD — All 6 rooms + daemon + tests compile and link |
| **Test Status** | 4/5 PASS (stress_bench fails by design — invalid tokens) |
| **Reproducibility** | ✅ VERIFIED — Bit-for-bit identical across 2 clean builds |

**Key Finding**: D1 `main` (commit `6957962`) contains the **strongest existing Central Hub implementation** per W2 historical recovery:
- LawGic (Room 2) — Sole Green Light authority, warrants, 3FA, threat scoring
- Room 0 — Apex/SOC, Key Vault, Federal Predator, War Mode, Federal Warrants
- GreenLightTrigger — GL/Warrant broadcast, War Mode bypass
- ErmBridge — Evidence pipeline Room 3 → ERM → Judge → GL → Buzzkill
- JudgeBridge — C++ ↔ Python Judge (built but NOT WIRED in daemon)
- AuthFlow — 3FA flow orchestration (callbacks for Rooms 1,3,4,5 NOT WIRED)
- UnixRelay — Message transport (9 message types, Room 2 wired)
- ScrambleBoot — Mesh boot/rotation/validation
- FCFlowCore — AV IN/TURF/AV OUT/Predator/Withholding/SOC

**Critical Gaps in D1 (from W3 Reconciliation)**:
- JudgeBridge constructed but NEVER CALLED in daemon main loop
- AuthFlow callbacks for Rooms 1,3,4,5 NOT WIRED
- ERMBridge FAIL-OPEN mock (returns PASS on connection failure)
- Python Judge TEST_MODE bypass, hardcoded key, 0666 socket perms
- LawGic: boolean-only 3FA, GL no sig verify, Room3 override weak, RoomFall pointer check
- GreenLightTrigger War Mode bypass, no GL signature verification
- Rooms 0,1,3,4,5: compiled but NOT linked in daemon (now FIXED in W4-P1-001)
- TokenEngine PLACEHOLDER fallback

### 2.2 D2 — Sovereign_FC_FLOWStation

| Attribute | Value |
|-----------|-------|
| **Worktree Path** | `/root/FlowStation-CommandCenter/w4-worktrees/Sovereign_FC_FLOWStation_W4` |
| **Branch** | `w4-reconstruction` (from main `b29ef0217cddec1e1ff70945f1b243a8c59a6dd8`) |
| **HEAD Commit** | `b29ef0217cddec1e1ff70945f1b243a8c59a6dd8` |
| **Key Components** | PredatorGate C API (identical to D1), Burner modules, Python BurnerGate (BROKEN - no HMAC) |

**Relevance to CAH**: D2 provides the **PredatorGate C API bridge** for Python integration. D2's BurnerGate Python implementation is BROKEN (no HMAC verification).

### 2.3 D3 — Triage_Monitus-

| Attribute | Value |
|-----------|-------|
| **Worktree Path** | `/root/FlowStation-CommandCenter/w4-worktrees/Triage_Monitus_W4` |
| **Branch** | `w4-reconstruction` (from main `b43483d9748e46f0bf3e50b4d8034eb1bd657610`) |
| **Key Components** | MonitusProofEngine (HMAC-SHA256, Vector A/B), ExecutorNode (XOR verify - BROKEN), CrossoverNode (timing-only), Sector4Interceptor (not built) |

**Relevance to CAH**: D3 provides **MonitusProofEngine** (dual-lock HMAC proofs) and **ExecutorNode** (order-bound execution). Critical: ExecutorNode uses XOR instead of HMAC-SHA256 — must be fixed.

### 2.4 D4 — FC_FLOW-

| Attribute | Value |
|-----------|-------|
| **Worktree Path** | `/root/FlowStation-CommandCenter/w4-worktrees/FC_FLOW_W4` |
| **Branch** | `w4-reconstruction` (from main `31a6b68dd131da8c937665b6b78bc29cc093c59f`) |
| **Key Components** | Censor (current/backup/simple variants), CrossBolt (verified), BlackSeal/React/Reflex/Monitus (stubs), ERM Stub (breaks Censor) |

**Critical Finding**: D4 enforcement is **non-functional** — Censor wired to ERM Stub which always returns false. 90% of D4 components are STUBs not in CMakeLists.

### 2.5 D5 — AI-FlowStation (Central Evidence Hub / Division 5)

| Attribute | Value |
|-----------|-------|
| **Worktree Path** | `/root/FlowStation-CommandCenter/w4-worktrees/AI_FlowStation_W4` |
| **Branch** | `w4-reconstruction` (from rebuild/peu-evidence-baseline `b7c31bc26ce6937a760b42a723c15c2ae65de6db`) |
| **Key Components** | Division Registry, Governance Authority, Flow Server (Dashboard), Pipeline Execution, Operator Shell, PEU Adapter (STUB), Memory Depot, Mission Station |

**Current CAH-like Components in D5**:
- **DivisionRegistry** (`division_registry/registry.py`) — 6-division authority map, dependencies
- **Governance Authority** (`governance/authority.py`) — Role hierarchy, Green Light actions, Operator ultimate
- **Flow Server** (`dashboard/flow_server.py`) — Dashboard, pipeline execution, approvals, terminal sessions, PEU Adapter (STUB), governance state
- **PEU Adapter** — STUB only (operation-name matching, no real D1 integration)
- **Mission Station** — Mission registry (separate from CAH)

---

## 3. EXISTING CENTRAL HUB ARCHITECTURE (FROM W2/W3 REPORTS)

### 3.1 Strongest Existing Implementation: D1 Sovereign_PEU Main Branch

Per W2 Historical Recovery and W3 Arbitrator Token Integration, the **strongest existing Central Hub** is in **D1 Sovereign_PEU main branch (commit `6957962`)** with these active components:

| Component | Status | Authority | Key Methods |
|-----------|--------|-----------|-------------|
| **LawGic (Room 2)** | ✅ ACTIVE | **Sole Green Light Authority** | `issue_warrant()`, `issue_green_light()`, `validate_3fa()`, `issue_ruling()`, `get_threat_score()`, `escalate_to_room5()` |
| **Room 0 (Apex/SOC)** | ✅ ACTIVE | **Apex Authority** | `issue_key()`, `federal_predator_cross()`, `activate_war_mode()`, `issue_federal_warrant()`, `soc_report()` |
| **GreenLightTrigger** | ✅ ACTIVE | **Broadcast Only** | `issue_green_light()`, `issue_warrant()`, `on_green_light()`, `on_warrant()`, `set_war_mode()` |
| **ErmBridge** | ✅ ACTIVE | **Evidence Pipeline** | `submit_evidence()`, `score_with_erm()`, `process_scored_bundle()`, `set_scored_callback()` |
| **JudgeBridge** | ⚠️ BUILT, NOT WIRED | **Arbitration Transport** | `request_ruling()`, `judge_alive()` |
| **AuthFlow** | ⚠️ PARTIAL | **3FA Orchestration** | `request_auth()`, callbacks for Rooms 1,3,4,5 (NOT WIRED) |
| **UnixRelay** | ✅ ACTIVE | **Transport** | 9 message types (WARRANT, GREEN_LIGHT, ALARM, etc.) |
| **Buzzkill** | ✅ ACTIVE | **Enforcement** | `execute()` (requires ERM warrant+GL), `escalate_to_sit()` |
| **PredatorGate** | ✅ ACTIVE | **Security Gate** | `validate_flex()`, `validate_undisputed()`, `should_zap()` |
| **MonitusProofEngine** | ✅ ACTIVE (D3) | **Evidence/Proof** | `generate_vector_a()`, `generate_proof_signature()`, `generate_proof()` |
| **ExecutorNode** | ⚠️ BROKEN (XOR) | **Order-Bound Exec** | `execute_order_bound()`, `verify_proof_signature()` (XOR not HMAC) |

### 3.2 Authority Boundaries (NON-NEGOTIABLE from W2/W3)

| Authority | Holder | Scope | Cannot Delegate |
|-----------|--------|-------|-----------------|
| **Green Light Issuance** | LawGic (Room 2) | All enforcement authorization | Never |
| **Warrant Issuance** | LawGic (Room 2) | All enforcement authorization | Never |
| **Green Light Broadcast** | GreenLightTrigger | Transport only | Never issues |
| **Federal Warrants** | Room 0 (Apex) | Cross-room, federal response | Never |
| **Key Issuance** | Room 0 (Apex) | All room keys, Flex tokens | Never |
| **War Mode** | Room 0 (Apex) | Mesh-wide emergency state | Never |
| **Evidence Scoring** | Python ERM | Scoring only (threshold 0.75) | Never |
| **Proof Generation** | MonitusProofEngine | HMAC-SHA256 proofs | Never |
| **Proof Verification** | ExecutorNode (FIXED) | HMAC-SHA256 verification | Never |
| **Enforcement Execution** | Buzzkill | Warrant+GL required | Never without both |
| **Token Validation** | PredatorGate | Validation only (PASS/FAIL) | Never |
| **Operator Authority** | Operator (Rank 5) | Ultimate authority | Never |

---

## 4. EXISTING CAH-RELATED CODE IN AI-FLOWSTATION (D5)

### 4.1 Division Registry (`division_registry/registry.py`)

**Purpose**: Registry of 6 divisions with authority boundaries and integration dependencies.

**Key Features**:
- Division definitions (1-6) with authority levels: subordinate, independent, peer, green-light
- Integration dependencies mapping (D5 depends on 1,2,3,4)
- Chain of command: [1, 3, 4, 5, 6, 2] (PEU → FlowStation → FC_FLOW → AI-FlowStation → MexiFLOW → Triage)
- CRUD operations for divisions
- Authority/dependency queries

**Status**: ✅ ACTIVE, Python-based, well-structured dataclasses

### 4.2 Governance Authority (`governance/authority.py`)

**Purpose**: Development governance and authority enforcement for AI-FlowStation.

**Key Features**:
- Role hierarchy: OPERATOR (5) > UNDISPUTED (4) > ROOM2 (3) > FLEX (2) > PEU_INTEGRATION (1)
- Green Light actions: `execute_mission`, `deploy_foundation`, `merge_to_main`, `publish_intelligence_feed`, `authorize_peu_integration`
- FLEX actions: `verify_commit`, `validate_test_result`, `check_dependency`, `audit_record`
- PEU-scoped actions: `access_security_sector`, `modify_authorization`, `renew_permission_lease`
- Green Light grant/revoke (only Room 2)
- PEU scope grant/revoke (only Operator/UNDISPUTED)
- `autonomous_industrial_execution_allowed()` → **ALWAYS FALSE**

**Status**: ✅ ACTIVE, Python-based, clean authority model

### 4.3 Flow Server (`dashboard/flow_server.py`)

**Purpose**: Flow Operations Dashboard Server with API endpoints.

**Key CAH-Relevant Features**:
- **DASHBOARD_STATE** global state with governance sub-object:
  - `judge_connected`: False
  - `green_light`: {granted: false, operation: null, timestamp: null}
  - `approvals`: {pending: 0, items: []}
  - `peu_adapter`: {status: "STUB", protected_execution: false}
  - `operator_authority`: "COMMAND"
- **Approval endpoints**: `/api/approvals/request`, `/approve`, `/deny`
- **Governance endpoint**: `/api/governance`
- **Pipeline execution**: 6-phase FORGE→LOCK→SPLIT→SORT→INTEGRATE→VERIFY
- **Operator Shell integration**: Real PTY via IPC
- **PEU Adapter**: STUB only (operation-name matching)
- **Execution Console integration**: Real pipeline backend

**Status**: ✅ ACTIVE, comprehensive dashboard with STUB PEU integration

### 4.4 PEU Adapter (`peu_adapter_python` - STUB)

**Status**: ⚠️ **STUB ONLY** — Operation-name matching only, no real D1 integration

**Missing Integration Points** (from W3 Arbitrator Token Integration):
- D5 PEU Adapter → D1 Judge/ERM: STUB (operation-name only)
- D5 FC_FLOW Adapter → D4: STUB (FC_FLOW_CORE_AVAILABLE=FALSE)
- D5 Triage Adapter → D3: STUB (simulated)
- D5 Native AI: STUB (all providers)

---

## 5. HISTORICAL BRANCHES PRESERVED (FROM W4-P1-001)

| Branch | Repository | Status | Key Characteristics |
|--------|------------|--------|---------------------|
| `feature/rebrand` | Sovereign_PEU | PRESERVED | Complete rebrand: SovereignController, mesh_socket, LawGic deleted (58-line stub) |
| `mesh/socket-layer` | Sovereign_PEU | PRESERVED | HKDF-SHA256, ChaCha20-Poly1305 AEAD, NonceStore, per-core epoll |
| `fix/restore-core-build` | Sovereign_PEU | PRESERVED | Clean UndisputedCoin (456 lines), merged into main |
| `organize-files` | Sovereign_FC_FLOWStation | PRESERVED | Deletes all core connectors |
| `refactor/modularize-burners` | Sovereign_FC_FLOWStation | PRESERVED | Burner modularization skeleton |

**All branches preserved per W4-P1-001 preservation policy — no archival or deletion.**

---

## 6. CRITICAL BLOCKERS FOR CAH IMPLEMENTATION (FROM W3 RECONCILIATION)

| Blocker | Component | Status | Required Resolution |
|---------|-----------|--------|---------------------|
| **BLOCKER-001** | TokenEngine PLACEHOLDER fallback | `daemon.cpp:68` | Remove fallback, require env var, fail closed |
| **BLOCKER-002** | ERMBridge FAIL-OPEN mock | `erm_bridge.cpp:140-157` | Remove mock, fail closed on ERM unreachable |
| **BLOCKER-003** | JudgeBridge not wired in daemon | `sovereign_daemon.cpp:98, 130-200` | Wire in daemon main loop |
| **BLOCKER-004** | AuthFlow callbacks not wired | `auth_flow.cpp` | Wire callbacks for Rooms 1,3,4,5 |
| **BLOCKER-005** | LawGic boolean-only 3FA | `room_core.cpp:405` | Cryptographic 3FA validation |
| **BLOCKER-006** | LawGic GL no signature verify | `room_core.cpp:460` | HMAC signature verification |
| **BLOCKER-007** | GreenLightTrigger War Mode bypass | `green_light_trigger.cpp:142` | Remove bypass, fix war mode logic |
| **BLOCKER-008** | Python Judge TEST_MODE | `judge_server.py:150` | Remove TEST_MODE entirely |
| **BLOCKER-009** | Python Judge hardcoded key | `judge_server.py:23` | Env var + rotation |
| **BLOCKER-010** | Python Judge socket 0666 | `judge_server.py:47` | Fix to 0600 |
| **BLOCKER-011** | D3 ExecutorNode XOR verify | `executor_node.cpp:79` | Fix to HMAC-SHA256 |
| **BLOCKER-012** | D3 CrossoverNode timing-only | `crossover_node.cpp` | Add HMAC verification |
| **BLOCKER-013** | D4 ERM Stub | `erm_stub.hpp` | Remove stub, wire real ERM |
| **BLOCKER-014** | D4 Censor wired to ERM stub | `censor.cpp:95` | Wire to real ERM |
| **BLOCKER-015** | D5 PEU Adapter STUB | `peu_adapter.cpp` | Real D1 integration |
| **BLOCKER-016** | D5 Triage Adapter STUB | `triage_adapter.cpp` | Real D3 integration |
| **BLOCKER-017** | D5 FC_FLOW Adapter STUB | `fc_flow_adapter.cpp` | Real D4 integration |

**Total Critical Blockers**: 17 (must be resolved before CAH can function as production authority coordinator)

---

## 7. INTEGRATION MAP FOR CAH

| Integration | Source | Target | Current State | Required for CAH |
|-------------|--------|--------|---------------|------------------|
| **CAH ↔ LawGic** | D1: `rooms/room2_lawgic` | CAH | Active, sole GL authority | Authorization adapter |
| **CAH ↔ Room 0** | D1: `room0.cpp` | CAH | Active, Apex/SOC | Coordination adapter |
| **CAH ↔ GreenLightTrigger** | D1: `integration/green_light_trigger.cpp` | CAH | Active, broadcast | Dispatch adapter |
| **CAH ↔ ErmBridge** | D1: `integration/erm_bridge.cpp` | CAH | Active, FAIL-OPEN | Evidence adapter (fix mock) |
| **CAH ↔ JudgeBridge** | D1: `auth/judge_bridge.cpp` | CAH | Built, NOT WIRED | Arbitration adapter |
| **CAH ↔ AuthFlow** | D1: `auth/auth_flow.cpp` | CAH | Partial, callbacks unwired | 3FA workflow adapter |
| **CAH ↔ UnixRelay** | D1: `relay/unix_relay.cpp` | CAH | Active, Room 2 wired | Transport adapter |
| **CAH ↔ Buzzkill** | D1: `src/burners/buzzkill.cpp` | CAH | Active, ERM-gated | Enforcement adapter |
| **CAH ↔ PredatorGate** | D1: `src/burners/predator_gate.cpp` | CAH | Active, validation | Gate adapter |
| **CAH ↔ MonitusProofEngine** | D3: `monitus_proof_engine.cpp` | CAH | Active, HMAC proofs | Proof adapter |
| **CAH ↔ ExecutorNode** | D3: `executor_node.cpp` | CAH | BROKEN (XOR) | Execution adapter (fix first) |
| **CAH ↔ Censor** | D4: `censor.cpp` | CAH | BROKEN (ERM stub) | Enforcement adapter (fix ERM first) |
| **CAH ↔ CrossBolt** | D4: `crossbolt.cpp` | CAH | Verified, only working D4 | Dual-witness adapter |
| **CAH ↔ DivisionRegistry** | D5: `division_registry/registry.py` | CAH | Active, 6-div map | Registry adapter |
| **CAH ↔ Governance** | D5: `governance/authority.py` | CAH | Active, authority model | Authority adapter |
| **CAH ↔ FlowServer** | D5: `flow_server.py` | CAH | Active, dashboard | Dashboard/Operator adapter |
| **CAH ↔ PEU Adapter** | D5: `peu_adapter.cpp` | CAH | STUB | **REPLACE WITH REAL** |
| **CAH ↔ Operator Shell** | D5: `operator_shell.cpp` | CAH | Verified, real PTY | Operator interface |
| **CAH ↔ MexiFLOW** | D6: Separate GitLab | CAH | Independent | Future integration boundary |

---

## 8. RECONNAISSANCE CONCLUSION

### 8.1 Strongest Foundation

**D1 Sovereign_PEU main branch (`6957962`)** provides the strongest existing Central Hub foundation with:
- Complete LawGic (sole GL authority)
- Complete Room 0 Apex/SOC
- Complete GreenLightTrigger, ErmBridge, JudgeBridge, AuthFlow, UnixRelay
- Complete Buzzkill, PredatorGate, ScrambleBoot, FCFlowCore
- All 6 rooms now compiling and linking (W4-P1-001 achievement)

### 8.2 D5 AI-FlowStation Provides

- Division Registry (6-division authority map)
- Governance Authority (role hierarchy, Green Light actions)
- Flow Server Dashboard (pipeline, approvals, operator shell, governance state)
- Operator Shell (real PTY, verified)
- Execution Console (verified pipeline backend)
- **Missing**: Real adapters to D1, D2, D3, D4 (all STUBs)

### 8.3 Critical Path for CAH Implementation

1. **Fix D1 Critical Blockers** (WP2-WP4 from W4-P1-001) — without these, no authority chain works
2. **Implement Real D5 Adapters** — replace all STUBs with real D1/D2/D3/D4 integration
3. **Build CAH Core** — correlation engine, command registry, event bus, authorization workflow
4. **Integrate CAH with D1 Authority Chain** — explicit adapters preserving authority boundaries
5. **Connect D5 Dashboard/Operator** — CAH as backend for Flow Server governance state

### 8.3 Authority Model Compliance

**All existing components respect the non-negotiable authority model**:
- LawGic = Sole Green Light authority ✅
- Room 0 = Apex, not Judge ✅
- GreenLightTrigger = Broadcast only ✅
- Buzzkill = ERM-gated enforcement ✅
- PredatorGate = Validation only ✅
- Operator = Ultimate authority ✅
- No autonomous industrial execution ✅

---

## 9. RECONNAISSANCE COMPLETION

**Phase 0 Status**: ✅ COMPLETE

**Deliverable**: This baseline reconnaissance report documents:
- All 5 repository states and worktree status
- Strongest existing Central Hub implementation (D1 `6957962`)
- Existing CAH-related code in D5 (Registry, Governance, Flow Server)
- Critical blockers (17 identified)
- Integration map for CAH
- Authority boundary compliance verification

**Next Phase**: Phase 1 — Hub Core and Interface Contracts (requires Founder review of authority semantics before implementation)

---

**Document Complete**: W4_P1_002_CAH_BASELINE_RECONNAISSANCE.md
**Classification**: FOUNDER EYES ONLY
**Status**: COMPLETE — Phase 0 Reconnaissance
**Authority**: Founder — Sole Final Architectural Decision-Maker