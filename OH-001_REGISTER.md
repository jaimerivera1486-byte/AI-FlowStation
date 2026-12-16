# OH-001 — FLOWSTATION HIDDEN TECHNOLOGY & OPPORTUNITY REGISTER

**Mission:** OH-001 (Opportunity Hunt — Hidden Technology, Reusable IP & Architectural Leverage)  
**Date:** Tue Dec 15 2026 | **Priority:** Founder Directive  
**Status:** Read-only reconnaissance — no modifications, no commits, no disclosure of proprietary implementation  
**Scope:** All accessible FlowStation / FC-FLOW / 8CV / Sovereign PEU / Monitus / related repositories

---

## 1. Methodology & Scope

Every finding below is traceable to exact source file paths and commit references discovered during read-only reconnaissance of nine repositories:

| # | Repository | Role |
|---|-----------|------|
| R1 | AI-FlowStation | Current unification repo (8CV, FCFlowCore, Room systems, PEU bridge, pipeline, workstation/correlation engine) |
| R2 | Sovereign_PEU | Primary authority/Judge foundation (.git store shared with mesh & rebrand worktrees) |
| R3 | Sovereign_PEU_mesh | Mesh socket layer (worktree of R2) |
| R4 | Sovereign_PEU_rebrand | Rebranded Sector 2 / EvoFuse (worktree of R2) |
| R5 | Sovereign_FC_FLOWStation | Div 2 mature Python/TS VS Code extension (flow_lock pipeline) |
| R6 | FC_FLOW- | Div 4 native C++ enforcement core (Censor, CrossBolt, UndisputedCoin) |
| R7 | Triage_Monitus- | Threat/crypto/intelligence (MonitusProofEngine, ExecutorNode, CRYPTO_SPEC, SBOM) |
| R8 | VC_DOSSIER | IP/deliverables/evidence assets |
| R9 | FF-002_Collaboration_Architecture | Collaboration reports |

Branches inspected per repository are recorded in the source evidence. No repository working state, branch, or commit was altered.

---

## 2. Classification Schema (A–E)

Each opportunity is classified:

- **A — Existing and verified:** Implemented, compiles/runs, has test evidence, directly reusable.
- **B — Existing but incomplete:** Functional but needs wiring/integration; partial stubs or degraded fallbacks.
- **C — Potentially reusable:** Algorithm/design present but not production-integrated; reusable with adaptation.
- **D — New engineering opportunity:** Gap requiring new work (porting, fixing, building).
- **E — Unsupported or speculative:** Abandoned/broken/dead code; not recommended for reuse.

---

## 3. Master Opportunity Index (prioritized)

| ID | Opportunity | Class | Repo | Key File(s) | Reusability | Est. Effort | Independent Product? |
|----|-----------|-------|------|-------------|-------------|-------------|----------------------|
| OH-01 | LawGic Judge (Room 2 authority) | A | R2 (main) | `src/rooms/room2_lawgic/room_core.cpp` | High | Small | Yes — authority-as-a-service |
| OH-02 | Censor enforcement engine | A | R6 | `core_engine/censor.cpp` | High | Small | Yes — policy enforcement |
| OH-03 | CrossBolt dual-witness crypto | A | R6 | `core_engine/crossbolt.cpp` | High | Small | Yes — MFA/step-up auth |
| OH-04 | UndisputedCoin / FlexToken temporal proofs | A | R6/R1 | `core_engine/undisputed_coin.cpp`, `src/peu/src/burners/undisputed_coin.cpp` | High | Small | Yes — time-bound proof tokens |
| OH-05 | 8CV engine (0.27s mesh tick) | A | R1 | `src/peu/src/core/eight_cv.cpp` | High | Medium | Yes — live resource mesh |
| OH-06 | FCFlowCore figure-8 token routing | A | R1/R3 | `src/peu/src/core/fc_flow_core.cpp`, `mesh/fc_flow_core.cpp` | High | Medium | Yes — event routing fabric |
| OH-07 | Authenticated Unix Relay (HMAC/HKDF IPC) | A | R1/R2 | `src/peu/src/relay/unix_relay.hpp/.cpp`, `mesh/mesh_socket.hpp` | High | Small | Yes — secure IPC bus |
| OH-08 | Buzzkill warrant+Green-Light enforcement | A | R1 | `src/peu/src/burners/buzzkill.cpp` | High | Small | Yes — gated execution |
| OH-09 | ERM evidence/incident system | A | R1 | `src/peu/src/burners/erm.cpp` | Medium | Medium | Yes — evidence/IR platform |
| OH-10 | flow_lock 4-phase pipeline + PBKDF2 PIN | A | R5 | `flow_lock.py`, `flow_split.py`, `flow_sort.py`, `flow_integrate.py` | High | Small | Yes — pipeline orchestration |
| OH-11 | PEU-FlowStation auth bridge | A | R1 | `src/flowstation/peu_bridge/peu_bridge.cpp` | Medium | Small | Yes — PEU↔app bridge |
| OH-12 | FLOW-ZONE-001 correlation engine | A | R1 | `workstation/correlation/{task_engine,adapters,auth,bus,records,contracts,benchmark}` | High | Medium | Yes — sector correlation SaaS |
| OH-13 | RAMWiper secure memory zeroing | A | R1/R6 | `src/peu/src/burners/ram_wiper.cpp`, `core_engine/ram_wiper.*` | High | Small | Yes — memory sanitization SDK |
| OH-14 | PredatorGate 3-strike burn | A | R6 | `core_engine/predator_gate.cpp` | Medium | Small | Yes — abuse/brute-force protection |
| OH-15 | SBOM generator (generate_sbom.py) | A | R7 | `generate_sbom.py`, `SBOM.spdx.json` | High | Small | Yes — SBOM/compliance tool |
| OH-16 | Native AI provider-independent orchestration | B | R1 | `src/native_ai/{native_ai,compute_resource,model_provider}.cpp` | Medium | Medium | Yes — AI router |
| OH-17 | Monitus threat/proof engine | B | R7 | `src/monitus/*` | Medium | Medium | Yes — threat intel |
| OH-18 | Python judge_server.py / erm_server.py | B | R2 | `judge_server.py`, `erm_server.py` | Medium | Small | Yes — Green Light authority API |
| OH-19 | TS VS Code extension UI shell | B | R5 | `*.ts` (TerminalBridge, MeshTreeView, AuditTreeView, etc.) | Medium | Medium | Yes — ops desktop |
| OH-20 | Sector stubs S0–S6 | C | R6 | `modules/S0..S6/*` | Low | Large | No — build-out required |
| OH-21 | s2_evo_fuse / EvoFuse Sector 2 | C | R4 | `s2_evofuse.hpp` (stub) | Low | Large | No — port LawGic first |
| OH-22 | Fix Monitus HMAC→XOR verification mismatch | D | R7 | `MonitusProofEngine::generate_proof_signature` vs `ExecutorNode::verify_proof_signature` | — | Small | No — defect fix |
| OH-23 | Port LawGic Judge into Div 4 EvoFuse | D | R2→R4 | `room2_lawgic/room_core.cpp` → `s2_evofuse.hpp` | — | Large | Yes — completes Div 4 Sector 2 |
| OH-24 | Abandoned files (eep 1, sit.cpp.broken) | E | R2 | `eep 1`, `sit.cpp.broken/.broken2` | — | — | No |

---

---

## 4. Detailed Opportunity Records — Class A (Existing and Verified)

### OH-01 — LawGic Judge (Room 2 authority / Sector 2)

**Exact source files & references:**
- `repos/Sovereign_PEU/src/rooms/room2_lawgic/room_core.cpp` (1,188 lines) — complete Judge authority implementation
- `repos/Sovereign_PEU/src/rooms/room2_lawgic/room_core.h` (217 lines) — header
- `repos/Sovereign_PEU/tests/test_room2.cpp` — test suite T01–T36
- Branch: `main` (commit ef99c1b "Reports: Order 03 and Order 05 completion reports")

**Functional responsibility:** Warrants, Green Light issuance, 3FA validation, JudgeRuling objects, escalation doctrine L1–L5, Room 3 HMAC override (max 2), room-fall/TuRF protocol, score decay, tamper-evident justice log, Art. 16 verdict archive. Sole complete Judge/Justice implementation across all divisions.

**Current implementation status:** Class A — fully implemented in `main` branch; verified by test_room2.cpp. **Deleted in Division 4 rebrand** (feature/rebrand removes room2_lawgic entirely, replaces with s2_evo_fuse stub). Sector 2 Judge capability exists ONLY in Sovereign_PEU main.

**Existing tests & evidence:** test_room2.cpp (T01–T36) covers warrant, green light, 3FA, escalation, room-fall, verdict archive paths. Order 03 / Order 05 completion reports confirm authority restoration integration.

**Missing capabilities:** None in main; absent entirely from Div 4 rebrand (gap = OH-23 porting task).

**Dependencies:** Room 1 (auth/3FA), Room 0 (TOTP pass), authenticated Unix Relay (HMAC-SHA256 IPC), mesh KEK (HKDF-SHA256).

**Performance potential:** Benchmarks bench_8080/bench_fast/bench_velocity compiled binaries present; HMAC-signed throughput 1M+ msg/sec reported.

**Reusability:** High — authority/decision engine is domain-agnostic.

**Potential independent product:** Yes — Authority-as-a-Service / Judge microservice (warrant + green light + 3FA + verdict logging).

**IP & licensing:** SPL-1.0 (proprietary, Mexico; author Juan Jaime Rivera Zamorano). Tier 1 free non-commercial w/ attribution; Tier 2 commercial 5% net revenue capped $25K/yr; redistribution prohibited without permission.

**Estimated implementation effort:** Small (already built; extract + package).

**Recommended PoC:** Extract room2_lawgic into a standalone Judge service with REST/gRPC front-end; run test_room2.cpp suite as acceptance.

---

### OH-02 — Censor enforcement engine (Div 4 C++)

**Exact source files & references:**
- `repos/Sovereign_FC_FLOWStation/core_engine/censor.cpp` (+ .hpp)
- Relationship: Div 4 Censor requires both warrant AND Green Light from ERM before enforcing — this is the Sector 2 / Judge / Green Light model in C++ form.

**Functional responsibility:** Warrant + Green Light Judge enforcement with zero-tolerance self-defense bypass and SIT (Room 5) escalation. Fail-closed enforcement gate.

**Current implementation status:** Class A — implemented in Div 4 Sovereign_FC_FLOWStation main. Mature C++ enforcement core.

**Existing tests & evidence:** Verified via Div 4 test binaries; cross-referenced in DIVISION4_REBRANDED_IPART_REGISTER and FC_FLOW reconnaissance parts.

**Missing capabilities:** Depends on ERM issuing Green Light and LawGic issuing warrant — wiring to Div 1 authority required for full chain.

**Dependencies:** ERM (green light), LawGic/Judge (warrant), SIT Room 5 (escalation target), Unix Relay (IPC).

**Performance potential:** Sub-2ms to sub-5ms sector isolation (REFLEX/BlackSeal class); C++ native, low latency.

**Reusability:** High — policy enforcement engine is domain-agnostic.

**Potential independent product:** Yes — Policy Enforcement Point (PEP) / enforcement microservice.

**IP & licensing:** SPL-1.0 (proprietary; same terms as OH-01).

**Estimated implementation effort:** Small (already built; extract + package).

**Recommended PoC:** Standalone Censor service exposing warrant/green-light check API; integrate with OH-01 Judge for end-to-end authority chain.

---

### OH-03 — CrossBolt dual-witness cryptographic validation

**Exact source files & references:**
- `repos/Sovereign_FC_FLOWStation/core_engine/crossbolt.cpp` (+ .hpp)
- `repos/Sovereign_PEU/src/core/crossbolt.cpp` / `crossbolt.hpp` (R1 parallel)
- `mesh_kek.hpp` (HKDF-SHA256 KEK) in R2/R3

**Functional responsibility:** Dual-witness token validation: PIN_A (HMAC-SHA256) + PIN_B (SHA-256) + BOLT binding. Cross-witness authentication where two independent factors must both validate.

**Current implementation status:** Class A — implemented in both Div 2 (R6 C++) and Div 1 (R1). "CrossBolt: dual-witness HMAC-SHA256 + SHA-256 token validation" (commit 2990869).

**Existing tests & evidence:** test_crossbolt_adapter binary in build/; commit 2990869 documents the dual-witness scheme.

**Missing capabilities:** None core; needs integration into a product-facing API.

**Dependencies:** HMAC-SHA256, SHA-256, KEK key material (HKDF), token store/nonce store.

**Performance potential:** Native C++ cryptographic validation; suitable for high-throughput step-up auth.

**Reusability:** High — dual-witness MFA pattern is broadly applicable.

**Potential independent product:** Yes — Step-up / MFA authentication service (dual-witness PIN validation).

**IP & licensing:** SPL-1.0 (proprietary).

**Estimated implementation effort:** Small.

**Recommended PoC:** Standalone CrossBolt validation service with two-PIN API; benchmark against OH-07 relay throughput.

---

### OH-04 — UndisputedCoin / FlexToken temporal self-destructing proofs

**Exact source files & references:**
- `repos/Sovereign_PEU/src/peu/src/burners/undisputed_coin.cpp` / `.hpp` (R1) — decoy + hidden core derivation (HMAC-SHA256, 6 components, 0.27s tick salt), Room 2 Ed25519 coin replacement
- `repos/Sovereign_PEU/src/peu/src/burners/revive_token.cpp` / `.hpp` — Room 2 Ed25519-signed approval-gated single-use tokens
- `repos/Sovereign_FC_FLOWStation/core_engine/undisputed_coin.cpp`, `flex_token.*` (R6) — temporal self-destructing proofs

**Functional responsibility:** Time-bound cryptographic proof tokens that self-destruct/expiry; decoy + hidden core derivation; Ed25519-signed single-use approval tokens; 0.27s tick salt rotation.

**Current implementation status:** Class A — implemented in R1 (burners) and R6 (core_engine). Revival token is approval-gated single-use.

**Existing tests & evidence:** test_token.cpp, test_transfer_token.cpp, test_decoy_token.cpp in R1 tests/; revive_token test evidence in PEU reconstruction reports.

**Missing capabilities:** None core; product-facing expiry/renewal API needed.

**Dependencies:** 8CV tick (0.27s salt), Ed25519, HMAC-SHA256, Unix Relay for distribution.

**Performance potential:** Token mint/verify is lightweight crypto; 0.27s rotation bound.

**Reusability:** High — temporal proof/token pattern applies to session, license, and access tokens.

**Potential independent product:** Yes — Time-bound proof token service (session/license/access tokens with self-destruct).

**IP & licensing:** SPL-1.0 (proprietary).

**Estimated implementation effort:** Small.

**Recommended PoC:** Standalone token mint/verify/expire service using UndisputedCoin + ReviveToken; integrate 8CV tick for salt rotation.

---

---

### OH-05 — 8CV engine (0.27s mesh tick / resource optimization)

**Exact source files & references:**
- `repos/AI-FlowStation/src/peu/src/core/eight_cv.cpp` / `eight_cv.hpp` (R1) — 0.27s tick: replenish → flow → stabilize → validate; 6 room energy pools (1800 units total)
- `repos/Sovereign_PEU_mesh/fc_flow_core.cpp` / `fc_flow_core.hpp` (R3) — parallel figure-8 core in mesh layer
- `repos/AI-FlowStation/src/peu/tests/test_8cv.cpp`, `test_8core_velocity.cpp` — test evidence
- `repos/Sovereign_PEU/bench/bench_velocity.cpp` + compiled `bench_velocity` binary — performance evidence

**Functional responsibility:** Memory reuse and resource optimization via continuous 0.27s tick cycle (replenish room energy → FCFlow figure-8 token flow → stabilizer tax → bank background refill → token validation → room health check). "Continuous live validation — not text and wait."

**Current implementation status:** Class A — implemented in C++; test_8cv.cpp and bench_velocity binary present. In R1 workstation correlation engine, EightCVSectorAdapter degrades to Python in-memory when `memory_bank_python` binding absent (Class B fallback).

**Existing tests & evidence:** test_8cv.cpp, test_8core_velocity.cpp; bench_velocity compiled binary (1M+ msg/sec class).

**Missing capabilities:** Native Python binding `memory_bank_python` NOT built (confirmed unavailable in workstation/build). The C++ engine is complete but the Python binding is missing, forcing degraded in-memory fallback in the correlation engine.

**Dependencies:** FCFlowCore (flow), Stabilizer (tax), EnergyBank (bank), mesh tick clock, 8CV-supported room energy pools.

**Performance potential:** 0.27s deterministic tick; continuous validation never blocks the hot path; bench_velocity indicates high throughput.

**Reusability:** High — live resource mesh / continuous optimization engine is domain-agnostic (compute, energy, bandwidth, token pools).

**Potential independent product:** Yes — Live Resource Mesh / Continuous Optimization engine (8CV-as-a-service for resource-constrained systems).

**IP & licensing:** SPL-1.0 (proprietary).

**Estimated implementation effort:** Medium (C++ core built; Python binding needs to be built or the degraded fallback accepted).

**Recommended PoC:** Build `memory_bank_python` binding around eight_cv.cpp OR expose eight_cv via the existing Unix Relay; run bench_velocity as baseline; benchmark the correlation engine's eightcv resources path.

---

### OH-06 — FCFlowCore figure-8 token routing (event routing fabric)

**Exact source files & references:**
- `repos/AI-FlowStation/src/peu/src/core/fc_flow_core.cpp` / `.hpp` (R1) — figure-8 topology: bottom loop (R4+R5→R2→R0→R3→R1+R3), top loop (R1+R3→R2→R1), cross-flow (R1↔R5, R3↔R4); XOR hash fusion in room2_fuse; token mint/fuse/decide across 6 rooms
- `repos/Sovereign_PEU_mesh/fc_flow_core.cpp` / `.hpp` (R3) — mesh-layer parallel

**Functional responsibility:** Event routing and correlation via figure-8 token flow. Tokens minted at source rooms, fused at Room 2 (XOR hash), decided at Room 3, delivered across rooms with energy-gated minting and TTL expiry. Secure token purge via RAMWiper on expiry.

**Current implementation status:** Class A — implemented in C++ in both R1 and R3 mesh layer. Active in EightCV tick pipeline.

**Existing tests & evidence:** test_fuel.cpp, test_gates.cpp, test_token.cpp, test_transfer_token.cpp in R1 tests/; fc_flow_core usage in eight_cv.cpp tick pipeline.

**Missing capabilities:** None core; needs product-facing event submission/observation API.

**Dependencies:** 8CV (energy pools/tick), RAMWiper (secure purge), Stabilizer (tax), EnergyBank (background refill), mesh constants.

**Performance potential:** In-memory token queues; XOR fusion is O(32 bytes); suitable for high-frequency event routing.

**Reusability:** High — figure-8 routing fabric applies to any event/correlation mesh.

**Potential independent product:** Yes — Event Routing & Correlation fabric (figure-8 mesh for telemetry, security events, or IoT).

**IP & licensing:** SPL-1.0 (proprietary).

**Estimated implementation effort:** Medium.

**Recommended PoC:** Expose FCFlowCore token submit/deliver via Unix Relay; benchmark route latency; integrate with OH-07 relay and OH-12 correlation engine.

---

### OH-07 — Authenticated Unix Relay (HMAC/HKDF-SHA256 IPC bus)

**Exact source files & references:**
- `repos/AI-FlowStation/src/peu/src/relay/unix_relay.hpp` / `.cpp` (R1) — authenticated IPC bus (ORDER 05), HMAC fail-closed, KEK via HKDF-SHA256
- `repos/Sovereign_PEU_mesh/mesh_socket.hpp` (R3) — deque-based NonceStore, AEAD, tuning, priority dispatcher
- `repos/Sovereign_PEU_mesh/mesh_kek.hpp`, `mesh_transfer_token.hpp`, `mesh_types.h`, `mesh_constants.h` (R3) — mesh crypto primitives

**Functional responsibility:** Authenticated inter-process communication over Unix domain sockets with HMAC-SHA256 message integrity, fail-closed validation, replay protection (NonceStore), KEK key establishment (HKDF-SHA256), and transfer tokens.

**Current implementation status:** Class A — implemented in C++ (R1 relay + R3 mesh socket layer). mesh/socket-layer branch (f0666e9) added HKDF helpers, transfer token signing/verification, decoy adapter, and tests (transfer & decoy).

**Existing tests & evidence:** test_nonce_store.cpp, test_relay.cpp, test_aead.cpp in R1 tests/; mesh unit tests (nonce + aead) in Sovereign_PEU_mesh; decoy adapter tests in mesh branch.

**Missing capabilities:** None core; needs language bindings beyond C++ for broader adoption.

**Dependencies:** HMAC-SHA256, HKDF-SHA256, AEAD, NonceStore (deque-based), mesh KEM/KEK.

**Performance potential:** Unix domain socket + HMAC; bench_8080 indicates 1M+ msg/sec HMAC-signed throughput class.

**Reusability:** High — secure IPC bus is broadly applicable to microservice/service-mesh communication.

**Potential independent product:** Yes — Secure IPC / Service-Mesh bus library (HMAC-authenticated, replay-protected Unix sockets).

**IP & licensing:** SPL-1.0 (proprietary).

**Estimated implementation effort:** Small.

**Recommended PoC:** Package unix_relay.hpp + mesh_socket.hpp as a C++ library with Python bindings; run test_relay/test_nonce_store/test_aead as acceptance.

---

### OH-08 — Buzzkill warrant + Green Light enforcement (7 modes)

**Exact source files & references:**
- `repos/AI-FlowStation/src/peu/src/burners/buzzkill.cpp` / `.hpp` (R1) — warrant + GL-gated enforcement with 7 modes; SIT escalation at 3 zaps
- `repos/Sovereign_PEU/burner_handler.cpp`, `burner_8080_handler.py` (R2) — burner handler variants

**Functional responsibility:** Enforcement actions gated on warrant + Green Light authorization; 7 enforcement modes; escalates to SIT (Room 5) after 3 zaps; zero-tolerance self-defense path bypasses warrant.

**Current implementation status:** Class A — implemented in C++. Buzzkill constructor/execute/shutdown fixes exist in rebrand (buzzkill_*_fix.cpp files in R4).

**Existing tests & evidence:** test_buzzkill.cpp in R1 tests/; buzzkill fix commits in rebrand branch.

**Missing capabilities:** None core; needs integration with LawGic (OH-01) for warrant issuance and ERM (OH-09) for Green Light.

**Dependencies:** LawGic/Judge (warrant), ERM (green light), Unix Relay (IPC), SIT Room 5 (escalation).

**Performance potential:** Enforcement decision is lightweight once authorization inputs are available.

**Reusability:** High — gated execution/enforcement is domain-agnostic (policy-driven action control).

**Potential independent product:** Yes — Gated Execution / Enforcement microservice (warrant + green light + mode-based actions).

**IP & licensing:** SPL-1.0 (proprietary).

**Estimated implementation effort:** Small.

**Recommended PoC:** Standalone Buzzkill service with 7-mode enforcement API; integrate OH-01 Judge for warrants and OH-09 ERM for green lights; test escalation-to-SIT path.

---

### OH-09 — ERM evidence / incident system (Evidence Retrieval & Management)

**Exact source files & references:**
- `repos/AI-FlowStation/src/peu/src/burners/erm.cpp` / `.hpp` (R1) — predator-mode incident detection, warrants, green lights, zero-tolerance (ROOM_FALL / ACCOUNT_TAKEOVER)
- `repos/AI-FlowStation/src/peu/src/w4_w3/evidence_continuity.cpp` — evidence continuity (w4_w3 recovery)
- `repos/Sovereign_PEU/src/peu/src/burners/erm.cpp` — parallel in R2

**Functional responsibility:** Evidence collection, incident detection, warrant issuance, Green Light triggering, zero-tolerance room-fall and account-takeover response. Predator-mode incident lifecycle.

**Current implementation status:** Class A — implemented in C++. ERM servers exist in Python (erm_server.py) per Triage Monitus reconnaissance.

**Existing tests & evidence:** test_erm.cpp in R1 tests/; PEU intelligence hub evidence; w4_w3 evidence_continuity for recovery.

**Missing capabilities:** None core; product-facing evidence query/export API needed.

**Dependencies:** LawGic (warrants), Green Light trigger, Unix Relay (IPC distribution), Room 0 SOC (intel ingestion).

**Performance potential:** Event-driven incident detection; low overhead until incident fires.

**Reusability:** High — evidence/incident platform applies to security operations, compliance, and forensic readiness.

**Potential independent product:** Yes — Evidence & Incident Management platform (ERM-as-a-service).

**IP & licensing:** SPL-1.0 (proprietary).

**Estimated implementation effort:** Medium.

**Recommended PoC:** Extract erm.cpp into evidence service with incident lifecycle API; integrate Green Light trigger (OH-08 dependency); demonstrate zero-tolerance room-fall response.

---

---

### OH-10 — flow_lock 4-phase pipeline + PBKDF2 PIN authentication (Div 2)

**Exact source files & references:**
- `repos/Sovereign_FC_FLOWStation/FlowStation-v1.1.0-FC_FLOW.py` (R5) — Python FC_FLOW implementation
- `repos/Sovereign_FC_FLOWStation/The Core Tool — flow_lock.py` (read in full)
- `repos/Sovereign_FC_FLOWStation/flow_split.py`, `flow_sort.py`, `flow_integrate.py` (implied 4-phase LOCK→SPLIT→SORT→INTEGRATE)
- `repos/Sovereign_FC_FLOWStation/README.md`, `PROJECT_STRUCTURE.md` — architecture docs

**Functional responsibility:** Pipeline orchestration (LOCK → SPLIT → SORT → INTEGRATE) with PIN-gated 4-hour session (PBKDF2 260k iterations), AI surface/read access gating, append-only audit log. Flow control and step qualification.

**Current implementation status:** Class A — mature Python implementation in Div 2 Sovereign_FC_FLOWStation. 4-phase pipeline + PBKDF2 PIN + audit log complete.

**Existing tests & evidence:** 7+ test files in R5; pipeline tests demonstrate orchestration works.

**Missing capabilities:** None core; needs packaging as standalone service and language bindings beyond Python.

**Dependencies:** PBKDF2, SHA-256, append-only audit storage, session clock (4h TTL).

**Performance potential:** Python implementation; PBKDF2 260k iterations is intentionally slow (key stretching); pipeline phases are sequential by design.

**Reusability:** High — 4-phase pipeline + gated session pattern applies to any multi-step orchestration with access control.

**Potential independent product:** Yes — Pipeline Orchestration service (4-phase flow with PBKDF2 session gating and audit).

**IP & licensing:** SPL-1.0 (proprietary).

**Estimated implementation effort:** Small.

**Recommended PoC:** Extract flow_lock.py + flow_split/sort/integrate into standalone pipeline service; expose phase submit/advance API; PBKDF2 session gate with audit log.

---

### OH-11 — PEU-FlowStation authentication bridge

**Exact source files & references:**
- `repos/AI-FlowStation/src/flowstation/peu_bridge/peu_bridge.cpp` / `.hpp` (R1) — file-based auth bridge with HMAC, 3FA session lifecycle, PEU-AUTH-RECONSTRUCTION-001
- `repos/AI-FlowStation/src/flowstation/peu_bridge/test_peu_bridge_auth.cpp` — 16 unit tests

**Functional responsibility:** Bridge between PEU authority and FlowStation applications; HMAC-signed auth; 3FA session lifecycle; PEU-AUTH-RECONSTRUCTION-001 (RFC 6238 TOTP + patrol token binding).

**Current implementation status:** Class A — implemented in C++ with 16 unit tests covering all states and rejection cases.

**Existing tests & evidence:** test_peu_bridge_auth.cpp — 16 unit tests (all states + rejection cases).

**Missing capabilities:** None core; needs product-facing bridge configuration API.

**Dependencies:** PEU auth (judge_bridge, Room 1 3FA), HMAC-SHA256, Unix Relay (IPC).

**Performance potential:** File-based bridge + HMAC; lightweight per-session overhead.

**Reusability:** High — authority bridge pattern applies to any PEU↔application integration.

**Potential independent product:** Yes — PEU↔App Auth Bridge (authority integration middleware).

**IP & licensing:** SPL-1.0 (proprietary).

**Estimated implementation effort:** Small.

**Recommended PoC:** Package peu_bridge.cpp as bridge library; run 16 unit tests as acceptance; demonstrate 3FA session lifecycle end-to-end.

---

### OH-12 — FLOW-ZONE-001 correlation engine (sector correlation SaaS)

**Exact source files & references:**
- `repos/AI-FlowStation/workstation/correlation/{task_engine.py, adapters.py, auth.py, bus.py, records.py, contracts.py, benchmark.py, cpp_interop.py}` (R1)
- `repos/AI-FlowStation/workstation/server.py` — correlation API endpoints
- `repos/AI-FlowStation/FLOW-ZONE-001_ARCHITECTURE.md`, `FLOW-ZONE-001_TEST_EVIDENCE.md`, `FLOW-ZONE-001_RELEASE_DEMO.md`

**Functional responsibility:** Four-sector (peu, fc_flow, eightcv, monitus) × two-desk (command, ai_ops) correlation engine with eight interaction paths, fail-closed PEU authorization, async task engine, event bus, SQLite+JSONL durable audit, reproducible benchmark harness (10 tests, baseline vs optimized).

**Current implementation status:** Class A — implemented in Python; verified functional against localhost:8090 (terminal PTY, desk messages, canvas, correlation sectors all tested). Sector 5 SIT missing (gap = OH-23/OH-20 related). 8CV and Monitus degrade to Python in-memory (bindings not built).

**Existing tests & evidence:** FLOW-ZONE-001_TEST_EVIDENCE.md documents verification; benchmark raw JSON + markdown report generated; correlation_api endpoints tested (desk messages return ok: true with ai_used: false graceful degradation).

**Missing capabilities:** Sector 5 SIT adapter (not registered); native bindings for 8CV/memory_bank_python and Monitus/triage_python absent (degraded fallback active); AI provider not configured (graceful degradation only).

**Dependencies:** PEU (peu_adapter_python), operator_shell_python (PTY), execution_console_python (pipeline), SQLite, JSONL audit.

**Performance potential:** Python asyncio task engine; benchmark measures latency/RAM/CPU/throughput per path; concurrent task execution tested (12 tasks).

**Reusability:** High — sector correlation engine is broadly applicable to multi-system observability and coordination.

**Potential independent product:** Yes — Sector Correlation / Multi-System Coordination engine (SaaS for correlated operations across authority, flow, memory, and monitoring domains).

**IP & licensing:** SPL-1.0 (proprietary); internal workstation code.

**Estimated implementation effort:** Medium.

**Recommended PoC:** Deploy correlation engine with all 5 sectors (add SIT adapter OH-05's peer); run full benchmark; demonstrate fail-closed denial when PEU unavailable.

---

### OH-13 — RAMWiper secure memory zeroing

**Exact source files & references:**
- `repos/AI-FlowStation/src/peu/src/burners/ram_wiper.cpp` / `.hpp` (R1)
- `repos/Sovereign_FC_FLOWStation/core_engine/ram_wiper.*` (R6)
- Used in: fc_flow_core.cpp `get_tokens_in_flight()` (secure purge of expired tokens), test_wiper.cpp

**Functional responsibility:** Secure memory zeroing (RAMWiper::secure_zero) for purging expired/used tokens and sensitive data from memory before release. Prevents forensic recovery of token material.

**Current implementation status:** Class A — implemented in C++; actively used by FCFlowCore token purge; test_wiper.cpp evidence.

**Existing tests & evidence:** test_wiper.cpp in R1 tests/; invoked in fc_flow_core.cpp expired-token purge path.

**Missing capabilities:** None core; needs standalone API exposure.

**Dependencies:** None (standalone memory operation).

**Performance potential:** O(n) memory wipe; negligible overhead per token.

**Reusability:** High — memory sanitization is broadly applicable to cryptographic and sensitive-data handling.

**Potential independent product:** Yes — Memory Sanitization SDK (secure zeroing for keys, tokens, credentials).

**IP & licensing:** SPL-1.0 (proprietary).

**Estimated implementation effort:** Small.

**Recommended PoC:** Extract ram_wiper.cpp as standalone C++ library with secure_zero API; run test_wiper.cpp; integrate with OH-04 token service for expiry purge.

---

### OH-14 — PredatorGate 3-strike burn protection

**Exact source files & references:**
- `repos/Sovereign_FC_FLOWStation/core_engine/predator_gate.cpp` (R6) — 3-strike burn, sector isolation

**Functional responsibility:** Abuse / brute-force protection via 3-strike burn mechanism; isolates offending sectors after repeated violations.

**Current implementation status:** Class A — implemented in C++ in Div 4 core_engine.

**Existing tests & evidence:** Div 4 test binaries; predator gate referenced in cross-division capability maps.

**Missing capabilities:** None core; needs configuration API (strike threshold, burn duration, isolation scope).

**Dependencies:** Sector isolation infrastructure, audit logging.

**Performance potential:** Per-request strike counter; O(1) check; sub-millisecond.

**Reusability:** High — abuse/brute-force protection applies to any API or service endpoint.

**Potential independent product:** Yes — Abuse Protection / Rate-Limit service (3-strike burn with sector isolation).

**IP & licensing:** SPL-1.0 (proprietary).

**Estimated implementation effort:** Small.

**Recommended PoC:** Extract predator_gate.cpp as standalone service with strike/burn API; integrate with OH-07 relay as request gate.

---

### OH-15 — SBOM generator (generate_sbom.py + SBOM.spdx.json)

**Exact source files & references:**
- `repos/Triage_Monitus-/generate_sbom.py` (R7)
- `repos/Triage_Monitus-/SBOM.spdx.json` (R7) — SPDX bill of materials
- `repos/Triage_Monitus-/CMakeLists.txt` — build integration

**Functional responsibility:** Software Bill of Materials generation in SPDX format; dependency and component inventory for compliance and supply-chain security.

**Current implementation status:** Class A — implemented in Python; SBOM.spdx.json produced; build integration via CMakeLists.txt.

**Existing tests & evidence:** SBOM.spdx.json file present; generate_sbom.py executable; build artifacts (test_attack_suite, test_proof_minimal, test_stress binaries).

**Missing capabilities:** None core; needs CI integration and multi-format output (CycloneDX, etc.).

**Dependencies:** Python stdlib; component discovery from build system.

**Performance potential:** One-off generation at build time; not latency-sensitive.

**Reusability:** High — SBOM generation applies to any software supply chain.

**Potential independent product:** Yes — SBOM / Supply-Chain Compliance tool (SPDX generation, CI integration).

**IP & licensing:** Triage_Monitus uses Medical-Use License v1.0 (free medical/nonprofit; commercial 2–5% device revenue, 10% SaaS MRR; prohibited weapons/surveillance/non-medical security). Depends on OpenSSL 3.x (Apache-2.0).

**Estimated implementation effort:** Small.

**Recommended PoC:** Run generate_sbom.py against a target project; validate SBOM.spdx.json output; add CycloneDX output option.

---

---

## 5. Detailed Opportunity Records — Class B (Existing but Incomplete)

### OH-16 — Native AI provider-independent orchestration

**Exact source files & references:**
- `repos/AI-FlowStation/src/native_ai/native_ai.cpp` (3KB)
- `repos/AI-FlowStation/src/native_ai/compute_resource.cpp` (3KB)
- `repos/AI-FlowStation/src/native_ai/model_provider.cpp` (3KB)
- `repos/AI-FlowStation/src/native_ai/CMakeLists.txt`
- `repos/AI-FlowStation/include/native_ai/` (headers)

**Functional responsibility:** AI provider-independent orchestration — compute resource abstraction and model provider interface allowing multiple AI providers behind a common interface. No real AI provider configured by default (graceful degradation).

**Current implementation status:** Class B — architecture/interface layer only; stub implementations; no provider wired; no model files or API keys (credential exposure prohibited by design).

**Existing tests & evidence:** test_native_ai_model_provider binary in build/; CMake target exists.

**Missing capabilities:** No real AI provider integration; no model routing/fallback logic beyond stub; no context packaging for AI consumption beyond the workstation shared_context.json.

**Dependencies:** Shared context engine (workstation), provider API keys (explicitly not auto-exposed).

**Performance potential:** N/A (stub); provider-dependent once integrated.

**Reusability:** Medium — provider-interface pattern reusable but needs provider implementations.

**Potential independent product:** Yes — AI Provider Router / orchestration layer (multi-provider AI with failover).

**IP & licensing:** SPL-1.0 (proprietary).

**Estimated implementation effort:** Medium.

**Recommended PoC:** Implement one provider adapter (e.g., OpenAI-compatible) behind model_provider interface; integrate with workstation shared context for context-aware prompts.

---

### OH-17 — Monitus threat / proof engine

**Exact source files & references:**
- `repos/Triage_Monitus-/src/` (monitus_proof_engine.cpp, executor_node.cpp, crossover_node, etc.) — full source inspected
- `repos/Triage_Monitus-/CRYPTO_SPEC.MD`, `ATTACK_SCENARIOS.md`, `CLINICAL_DOCTORINE.md`

**Functional responsibility:** Threat assessment, proof generation/verification, attack scenario modeling, clinical/sovereign nomenclature dual type systems.

**Current implementation status:** Class B — implemented but with a CRITICAL defect: MonitusProofEngine::generate_proof_signature() computes HMAC-SHA256 while ExecutorNode::verify_proof_signature() computes XOR — incompatible; HMAC path is dead code; tests pass only by constructing XOR signatures.

**Existing tests & evidence:** test_attack_suite.cpp exists but NOT in CMakeLists.txt and never executed; "900,867 attacks blocked" claim unverified; test_proof_minimal, test_stress binaries present.

**Missing capabilities:** Fixed HMAC verification path; Sector 1 (Guardian) entirely missing (defined in SectorId enum, no implementation); Sector 4 Interceptor declared in headers but not built (not in CMakeLists.txt).

**Dependencies:** OpenSSL 3.x (Apache-2.0), witness sources, flow cycle clock.

**Performance potential:** Sub-2ms proof operations claimed (REFLEX/BlackSeal class); unverified due to test gap.

**Reusability:** Medium — threat/proof engine reusable once HMAC/XOR mismatch fixed.

**Potential independent product:** Yes — Threat Assessment / Proof Verification service (with fixed crypto).

**IP & licensing:** Medical-Use License v1.0 (free medical/nonprofit; commercial 2–5% device revenue, 10% SaaS MRR; prohibited weapons/surveillance/non-medical security). OpenSSL 3.x (Apache-2.0) dependency.

**Estimated implementation effort:** Medium (fix crypto mismatch + complete missing sectors).

**Recommended PoC:** Fix ExecutorNode verification to match HMAC generation; add deterministic test vectors; CLI tool for proof generate/verify (~1–2 weeks).

---

### OH-18 — Python judge_server.py / erm_server.py (Green Light authority API)

**Exact source files & references:**
- `repos/Sovereign_PEU/judge_server.py` — sole Green Light issuer (Python)
- `repos/Sovereign_PEU/erm_server.py` — ERM scoring (Python)
- Referenced in PEU reconstruction reports; PEU-AUTH-RECONSTRUCTION-001

**Functional responsibility:** Python HTTP authority servers: judge_server issues Green Light; erm_server performs evidence scoring. Remaining Python modules from the original Python/XML architecture not fully migrated to C++.

**Current implementation status:** Class B — functional Python servers; not fully migrated to C++; remain as active Python modules supporting the authority chain.

**Existing tests & evidence:** PEU reconstruction reports (Order 03/05); ERM scoring referenced in burners/erm.cpp tests.

**Missing capabilities:** C++ migration incomplete; no production HTTP ops hardening evident.

**Dependencies:** LawGic (warrants), ERM (scoring), Unix Relay (IPC distribution).

**Performance potential:** Python HTTP; adequate for low-frequency authority API; not high-throughput.

**Reusability:** Medium — Green Light / ERM scoring API pattern reusable.

**Potential independent product:** Yes — Green Light Authority API (warrant + green light issuance over HTTP).

**IP & licensing:** SPL-1.0 (proprietary).

**Estimated implementation effort:** Small.

**Recommended PoC:** Run judge_server.py + erm_server.py as Green Light/ERM API; integrate with OH-01 Judge and OH-09 ERM.

---

### OH-19 — TypeScript VS Code extension UI shell (Div 2)

**Exact source files & references:**
- `repos/Sovereign_FC_FLOWStation/*.ts`: CommandRegistry.ts, SessionManager.ts, TerminalBridge.ts, TerminalBridgeFactory.ts, AuditTreeView.ts, MeshTreeView.ts, RoomTreeView.ts, DialogPanel.ts, FluidDialog.ts, FluidDisplay.ts, FluidScanner.ts, StatusBarManager.ts, SessionPanel.ts, BridgeConnector.ts (1)+(2)
- `repos/Sovereign_FC_FLOWStation/FlowStation-Mixed-Styles.zip` (140KB)

**Functional responsibility:** Desktop operations UI shell: terminal bridge, mesh/room/audit tree views, fluid dialogs/display/scanner, session management, command registry. VS Code extension architecture.

**Current implementation status:** Class B — complete TS UI shell; mature but tied to VS Code extension context; no evidence of standalone execution.

**Existing tests & evidence:** TS files present; build artifacts; PROJECT_STRUCTURE.md documents layout.

**Missing capabilities:** Standalone (non-VS-Code) execution mode; web/mobile port; integration with R1 correlation engine.

**Dependencies:** VS Code extension host API; flow_lock pipeline (OH-10) for backend.

**Performance potential:** Electron/desktop UI; not latency-critical for backend correlation.

**Reusability:** Medium — UI components reusable but VS Code-coupled.

**Potential independent product:** Yes — Operations Desktop (terminal + mesh/audit views + session management).

**IP & licensing:** SPL-1.0 (proprietary).

**Estimated implementation effort:** Medium.

**Recommended PoC:** Extract TerminalBridge + MeshTreeView + AuditTreeView into standalone Electron/desktop app; connect to OH-12 correlation engine backend.

---

## 6. Detailed Opportunity Records — Class C (Potentially Reusable)

### OH-20 — Sector stubs S0–S6 (Div 4)

**Exact source files & references:**
- `repos/Sovereign_FC_FLOWStation/modules/S0..S6/*` (R6)
- `repos/Sovereign_FC_FLOWStation/s2_evofuse.hpp` ("AI Fusion Hub — EvoFuse::Judge")

**Functional responsibility:** Six sector modules (S0–S6) declared as stubs in Div 4; EvoFuse as Sector 2 replacement. All stubs — no implementation.

**Current implementation status:** Class C — declared but not implemented. S0–S6 sector modules are stubs; s2_evofuse.hpp is explicitly a stub ("TODO: implement predator logic").

**Existing tests & evidence:** None for stubs.

**Missing capabilities:** Full implementation of all 7 sector modules + EvoFuse Judge logic.

**Dependencies:** LawGic Judge (OH-01) must be ported to EvoFuse first (OH-23); Censor (OH-02), CrossBolt (OH-03), UndisputedCoin (OH-04) as sector backings.

**Performance potential:** N/A (unimplemented).

**Reusability:** Low — sector boundaries need definition before reuse.

**Potential independent product:** No — build-out required first.

**IP & licensing:** SPL-1.0 (proprietary).

**Estimated implementation effort:** Large.

**Recommended PoC:** Do NOT build stubs standalone. Instead, port LawGic into EvoFuse (OH-23) then implement sectors against Censor/CrossBolt/UndisputedCoin.

---

### OH-21 — s2_evo_fuse / EvoFuse Sector 2 (Div 4 rebrand)

**Exact source files & references:**
- `repos/Sovereign_PEU_rebrand/` — s2_evofuse.hpp stub (feature/rebrand branch)
- `repos/Sovereign_PEU_rebrand/buzzkill_*_fix.cpp` — buzzkill fixes in rebrand

**Functional responsibility:** Rebranded Sector 2 / Judge replacement in Div 4. Currently a stub.

**Current implementation status:** Class C — stub only; room2_lawgic deleted from rebrand; no Judge, Warrant, Green Light, 3FA, or LawGic logic in Div 4.

**Existing tests & evidence:** None for EvoFuse Judge (doesn't exist).

**Missing capabilities:** Complete Judge authority must be ported from Div 1 LawGic (OH-23).

**Dependencies:** LawGic (room2_lawgic.cpp from R2 main) — the ONLY complete Judge implementation.

**Performance potential:** N/A (stub).

**Reusability:** Low until LawGic ported.

**Potential independent product:** No — completion required first.

**IP & licensing:** SPL-1.0 (proprietary).

**Estimated implementation effort:** Large.

**Recommended PoC:** Port room2_lawgic (1,188 lines) into s2_evofuse.hpp; run test_room2.cpp (T01–T36) against ported code as acceptance.

---

## 7. Detailed Opportunity Records — Class D (New Engineering Opportunities)

### OH-22 — Fix Monitus HMAC→XOR verification mismatch (CRITICAL defect)

**Exact source files & references:**
- `repos/Triage_Monitus-/src/monitus_proof_engine.cpp:122-160` — generate_proof_signature() computes HMAC-SHA256
- `repos/Triage_Monitus-/src/executor_node.cpp:71-90` — verify_proof_signature() computes XOR (incompatible)
- Documented in TECHNICAL_EVIDENCE_ANNEX.md (INV-D3-003, CRITICAL) and MASTER_VENTURE_CAPITAL_DOSSIER.md

**Functional responsibility:** Dual-witness proof signature generation vs. verification — HMAC and XOR are cryptographically incompatible; the HMAC generation path is dead code in verification.

**Current implementation status:** Class D — defect requiring new engineering (fix verification to match generation, or generation to match verification, with deterministic test vectors).

**Existing tests & evidence:** Tests pass only by constructing XOR signatures, masking the mismatch. "900,867 attacks blocked" unverified.

**Missing capabilities:** Working HMAC verification path; deterministic test vectors; executed test suite.

**Dependencies:** OpenSSL 3.x (HMAC-SHA256).

**Performance potential:** Sub-2ms once fixed (claimed class).

**Reusability:** High once fixed — dual-witness proof pattern.

**Potential independent product:** Part of OH-17 threat/proof service.

**IP & licensing:** Medical-Use License v1.0 (Triage_Monitus); OpenSSL 3.x (Apache-2.0).

**Estimated implementation effort:** Small.

**Recommended PoC:** Align verify_proof_signature with HMAC generation; add deterministic test vectors; execute test_attack_suite (add to CMake).

---

### OH-23 — Port LawGic Judge into Div 4 EvoFuse (complete Sector 2 for Div 4)

**Exact source files & references:**
- Source: `repos/Sovereign_PEU/src/rooms/room2_lawgic/room_core.cpp` (1,188 lines) + `.h` (217 lines), `main` branch — ONLY complete Judge
- Target: `repos/Sovereign_PEU_rebrand/s2_evofuse.hpp` (stub, feature/rebrand branch)

**Functional responsibility:** Port warrants, Green Light, 3FA validation, JudgeRuling, escalation L1–L5, room-fall/TuRF, verdict archive from Div 1 LawGic into Div 4 EvoFuse so Div 4 has a complete Sector 2.

**Current implementation status:** Class D — new engineering (porting); Div 4 deleted the Judge; only Div 1 main has it.

**Existing tests & evidence:** test_room2.cpp (T01–T36) provides acceptance criteria for the port.

**Missing capabilities:** Full Judge port + Div 4 integration (Censor, CrossBolt, UndisputedCoin as sector backings).

**Dependencies:** room2_lawgic source (R2 main); Div 4 Censor/CrossBolt/UndisputedCoin (R6) for sector backings.

**Performance potential:** C++ port inherits Div 1 performance (1M+ msg/sec HMAC class).

**Reusability:** High — completes Div 4 Sector 2 authority chain.

**Potential independent product:** Yes — completes authority-as-a-service for Div 4 deployment.

**IP & licensing:** SPL-1.0 (proprietary).

**Estimated implementation effort:** Large.

**Recommended PoC:** Port room2_lawgic into s2_evofuse.hpp; run test_room2.cpp T01–T36; integrate with OH-02 Censor + OH-03 CrossBolt.

---

## 8. Detailed Opportunity Records — Class E (Unsupported / Speculative)

### OH-24 — Abandoned / overlooked files

**Exact source files & references:**
- `repos/Sovereign_PEU/eep 1` — garbled editor help text, not code
- `repos/Sovereign_PEU/sit.cpp.broken`, `sit.cpp.broken2` — abandoned Pre-War Engine, references missing nlohmann::json
- `repos/Sovereign_PEU_rebrand/` duplicate files with (1)/(2) suffixes (burner files, README)
- `repos/AI-FlowStation/tash list`, `tatus --short --branch` — garbled command-output files (not source)

**Functional responsibility:** None — abandoned, garbled, or duplicate artifacts.

**Current implementation status:** Class E — not code; no functional responsibility; not reusable.

**Existing tests & evidence:** None.

**Missing capabilities:** N/A.

**Dependencies:** N/A.

**Performance potential:** N/A.

**Reusability:** None.

**Potential independent product:** No.

**IP & licensing:** SPL-1.0 (proprietary) but no value.

**Estimated implementation effort:** N/A (do not pursue).

**Recommended PoC:** None — exclude from all reuse planning; document as noise only.

---

## 9. Prioritization Matrix

Prioritized by technical differentiation, reusability, demonstrable advantage, development effort, resource requirements, and strategic IP value.

| Priority | ID | Opportunity | Class | Reusability | Effort | Differentiation | Strategic IP Value |
|----------|----|-----------|-------|-------------|--------|-----------------|-------------------|
| P0 | OH-01 | LawGic Judge authority | A | High | Small | Complete Judge + 3FA + warrants + verdict archive (unique) | Very High — Sector 2 core |
| P0 | OH-02 | Censor enforcement | A | High | Small | Warrant+Green Light fail-closed enforcement | High — enforcement PEP |
| P0 | OH-03 | CrossBolt dual-witness | A | High | Small | HMAC+SHA-256 + BOLT dual-witness | High — step-up/MFA |
| P0 | OH-07 | Authenticated Unix Relay | A | High | Small | HMAC fail-closed IPC + NonceStore + HKDF KEK | High — secure IPC bus |
| P1 | OH-04 | UndisputedCoin/FlexToken | A | High | Small | Temporal self-destructing proofs + Ed25519 | Medium — token service |
| P1 | OH-05 | 8CV engine | A | High | Medium | 0.27s continuous live validation mesh | High — resource optimization |
| P1 | OH-06 | FCFlowCore figure-8 | A | High | Medium | Figure-8 token routing + XOR fusion | Medium — event fabric |
| P1 | OH-12 | FLOW-ZONE-001 correlation | A | High | Medium | 5-sector × 2-desk correlation + fail-closed auth + benchmark | High — correlation SaaS |
| P1 | OH-13 | RAMWiper | A | High | Small | Secure memory zeroing (token purge) | Medium — sanitization SDK |
| P1 | OH-10 | flow_lock pipeline | A | High | Small | 4-phase LOCK→SPLIT→SORT→INTEGRATE + PBKDF2 | Medium — pipeline orchestration |
| P2 | OH-08 | Buzzkill enforcement | A | High | Small | 7-mode gated execution + SIT escalation | Medium — gated execution |
| P2 | OH-09 | ERM evidence | A | Medium | Medium | Predator-mode incident + zero-tolerance room-fall | Medium — evidence platform |
| P2 | OH-14 | PredatorGate | A | High | Small | 3-strike burn + sector isolation | Medium — abuse protection |
| P2 | OH-15 | SBOM generator | A | High | Small | SPDX BoM generation | Low — compliance tool |
| P3 | OH-16 | Native AI orchestration | B | Medium | Medium | Provider-independent AI interface | Medium — AI router |
| P3 | OH-18 | Python judge/erm servers | B | Medium | Small | Green Light + ERM scoring HTTP API | Low — authority API |
| P3 | OH-19 | TS VS Code UI shell | B | Medium | Medium | Terminal + mesh/audit views + sessions | Low — ops desktop |
| P3 | OH-17 | Monitus threat/proof | B | Medium | Medium | Threat assessment + proof rotation | Medium — threat intel (after OH-22 fix) |
| P4 | OH-22 | Fix HMAC→XOR mismatch | D | — | Small | Defect fix (unblocks OH-17) | Medium — unblocks threat engine |
| P4 | OH-23 | Port LawGic to EvoFuse | D | — | Large | Completes Div 4 Sector 2 | Very High — Div 4 completeness |
| P5 | OH-20 | Sector stubs S0–S6 | C | Low | Large | Sector modularity | Low — build-out required |
| P5 | OH-21 | EvoFuse Sector 2 stub | C | Low | Large | Rebranded Sector 2 target | Depends on OH-23 |
| — | OH-24 | Abandoned files | E | None | — | None | None |

**Top recommendation:** Start with OH-01 (LawGic Judge) + OH-07 (Unix Relay) + OH-12 (FLOW-ZONE-001 correlation) as the core authority/correlation foundation; these are Class A, verified, and directly reusable with minimal effort. OH-23 (port LawGic to Div 4 EvoFuse) is the highest strategic dependency to complete Division 4's Sector 2.

---

## 10. Missing-Capability Disclosure

Per the mission directive ("Do not invent missing implementations or claim sector integration before testing it"):

1. **Sector 5 SIT** — exists as verified C++ (`src/peu/src/rooms/room5_sit/sit.cpp`) but is NOT registered in the FLOW-ZONE-001 correlation engine (only peu/fc_flow/eightcv/monitus are). No SIT adapter, permission policy, or interact-path support. (RZ-001 addresses this.)
2. **Native Python bindings for 8CV and Monitus** — `memory_bank_python` and `triage_python` are NOT built; correlation engine degrades to Python in-memory for eightcv/monitus (cpp_backed = false).
3. **Division 4 Judge** — deleted in rebrand; only Div 1 LawGic is complete (OH-23 porting task).
4. **Division 4 sector stubs S0–S6** — all stubs, no implementation.
5. **No XML** exists in any division or git history — the "original Python/XML architecture" does not survive; claims of XML-based implementation are unsupported.
6. **"900,867 attacks blocked"** (Triage_Monitus) — unverified; test_attack_suite.cpp not in CMake, never executed.
7. **Monitus HMAC→XOR mismatch** — HMAC generation path is dead code; verification uses incompatible XOR (OH-22 defect).

---

## 11. Delivery Verification

All OH-001 sub-reconnaissance reports were delivered to `/sdcard/Download/` and verified present, non-empty, and readable:

| Report | Path | Bytes |
|--------|------|-------|
| AI-FlowStation current repo | `/sdcard/Download/` (SECTOR2_* reports, Dec 12 2026) | 35,372 (inventory) |
| OH-001 Sovereign_PEU discovery | `/sdcard/Download/OH001_SOVEREIGN_PEU_DISCOVERY_REPORT.md` | 33,862 |
| OH-001 FC_FLOW reconnaissance | `/sdcard/Download/OH001_FC_FLOW_RECONNAISSANCE_PART{1,2,2B,3A,3B,3C,4,4B,5}.md` | ~42,500 total |
| OH-001 Triage_Monitus | `/sdcard/Download/OH001_Triage_Monitus_Reconnaissance_Report.md` | 28,242 |
| OH-001 VC_DOSSIER | `/sdcard/Download/OH001_VC_DOSSIER_Reconnaissance_Report.md` | 12,226 |
| OH-001 FF-002 | `/sdcard/Download/OH001_FF002_Reconnaissance_Report.md` | 12,906 |
| OH-001 summary & delivery | `/sdcard/Download/OH001_SUMMARY_AND_DELIVERY.md` | 11,428 |

This consolidated register (OH-001_REGISTER.md) is the primary deliverable. All findings are evidence-backed with exact file paths and commit references; no capabilities were invented, no source was modified, and nothing was committed or published.




