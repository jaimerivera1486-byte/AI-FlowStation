# UNIFIED_RECONSTRUCTION_SEQUENCE.md
## Sovereign PEU / Triage Monitus — Unified Reconstruction Sequence

**Classification:** INTELLIGENCE — Read-Only Investigation & Reconstruction Plan  
**Date:** 2026-12-03  
**Authority:** Founder — Sole Final Decision-Maker  
**Status:** COMPLETE — Unified sequence with gates, dependencies, and Founder decisions

---

## 1. UNIFIED PHASE OVERVIEW

| Phase | Weeks | Focus | Founder Gate | Prerequisite Decisions |
|-------|-------|-------|--------------|------------------------|
| **Phase 0** | 1 | Preserve & Document | Preservation Gate | UD-001, UD-002, UD-003, UD-004, UD-004b, UD-005 |
| **Phase 1** | 2-3 | Vocabulary & Core Security | Security Gate | UD-006, UD-007, UD-015 |
| **Phase 2** | 3-5 | Fusion Architecture | Fusion Gate | UD-006, UD-007, UD-010, UD-011, UD-012 |
| **Phase 2b** | 4-6 | 8CV MVP + Cross-Division | Cross-Division Gate | UD-005, UD-008, UD-011, UD-013, UD-014 |
| **Phase 3** | 6-7 | Cross-Division Fusion | Fusion Gate | UD-005, UD-011, UD-013, UD-014 |
| **Phase 4** | 6-7 | Acceptance Tests & Hardening | Test Gate | UD-017 |
| **Phase 5** | 7+ | Founder Review & Authorization | **Final Gate** | **UD-001 FINAL** |

---

## 2. DETAILED PHASE SPECIFICATIONS

---

### PHASE 0: PRESERVE & DOCUMENT (Week 1)
**Objective:** Secure all historical work; establish authoritative baseline; extract valuable enhancements from dangerous branches.

**Entry Criteria:** Founder approves UD-001 through UD-005

#### Tasks

| Task ID | Task | Owner | Evidence Source | Verification |
|---------|------|-------|-----------------|--------------|
| P0.1 | Tag authoritative baseline | Recon | `git tag PEU-AUTHORITATIVE-v1.0 6957962` | Tag exists on remote |
| P0.2 | Archive `feature/rebrand` → `feature/rebrand-ARCHIVED-DANGEROUS-20261202` | Recon | `git branch -m`, `git push origin :feature/rebrand` | Branch renamed; old remote deleted |
| P0.3 | Archive `mesh/socket-layer` → `mesh/socket-layer-BROKEN-20261202` | Recon | `git branch -m`, `git push origin :mesh/socket-layer` | Branch renamed; old remote deleted |
| P0.4 | Archive D2 `organize-files` → `organize-files-ARCHIVED-DESTRUCTIVE-20261202` | Recon | `git branch -m`, `git push origin :organize-files` | Branch renamed; old remote deleted |
| P0.5 | Extract mesh_socket enhancements to `src/transport/mesh_socket/` | Recon | Copy from `feature/rebrand:include/mesh_socket.hpp`, `mesh_kek.hpp`, `mesh_transfer_token.hpp` | Files exist in main |
| P0.6 | Extract Buzzkill fixes to `src/burners/` | Recon | Copy `buzzkill_constructor_fix.cpp`, `buzzkill_execute_fix.cpp`, `buzzkill_shutdown_fix.cpp`, `buzzkill_hpp_additions.hpp` | Files exist in main |
| P0.7 | Extract Room 3 Retribution to `src/rooms/room3_retribution/historical/` | Recon | Copy from `feature/rebrand:archive/room_core_reference/` | Files exist in main |
| P0.8 | Document branch archaeology | Recon | Complete Reports A-F | Reports delivered |

**Exit Criteria (Preservation Gate):**
- [ ] All 4 dangerous branches archived and pushed
- [ ] Enhancements extracted to main
- [ ] `PEU-AUTHORITATIVE-v1.0` tag on remote
- [ ] Reports A-F delivered to Founder
- [ ] **Founder confirms:** "Preservation complete. Authorize Phase 1."

---

### PHASE 1: VOCABULARY & CORE SECURITY (Weeks 2-3)
**Objective:** Establish single authoritative vocabulary; freeze interfaces; harden security.

**Entry Criteria:** Preservation Gate passed

#### Tasks

| Task ID | Task | Owner | Evidence Source | Verification |
|---------|------|-------|-----------------|--------------|
| P1.1 | Unify LawGic: remove orphaned `rooms/room2_lawgic/` (494 lines); keep only `src/rooms/room2_lawgic/` (1060 lines) | Arch | `wc -l` both | Single LawGic implementation |
| P1.2 | Rename EvoFuse: D2 `EvoFuse` → `CV_Hub`; D4 `EvoFuse` → `LawGic`; archive D1 stub | Arch | Rename refs | No naming collisions |
| P1.3 | Freeze 7 interfaces: `IAuthority`, `IEvidence`, `ITransport`, `IEnforcement`, `I8CV`, `ISector`, `IRecovery` | Arch | Header files marked `// FROZEN INTERFACE` | Headers in `docs/interfaces/` |
| P1.4 | Define `TransportInterface` with `send_to()`, `broadcast()`, `on_message()`, `start()`, `stop()` | Trans | Single transport abstraction | Single transport abstraction |
| P1.5 | Define `AuthorityInterface` for LawGic: `issue_warrant()`, `validate_3fa()`, `issue_green_light()`, `receive_warrant()` | Auth | Single authority contract | Auth |
| P1.6 | Define `EvidenceInterface` for ERM: `score_evidence()`, `create_warrant()`, `get_warrant()` | Auth | Single evidence contract | Auth |
| P1.7 | Define `ResponseInterface` for HookNullifier/DoomSquad/CommanderChannel: `execute(campaign)`, `escalate(failure)` | Resp | Single response contract | Resp |
| P1.7 | Remove TEST_MODE from Python Judge/ERM servers | Sec | `judge_server.py:26,150-153`, `erm_server.py` | TEST_MODE removed |
| P1.8 | Move SECRET_KEY to environment variable | Sec | `judge_server.py:23`, `erm_server.py` | Env var used |
| P1.9 | Socket permissions 0600 + service users | Sec | `judge_server.py:47`, `erm_server.py:51` | `0o600` |
| P1.10 | Replace justice_log `std::hash` with HMAC-SHA256 chain | Sec | `LawGic::log()` | HMAC chain |
| P1.11 | Integrate NonceStore (30s TTL) into Unix Relay | Sec | `test_nonce_store.cpp` | Replay protection |
| P1.12 | Add rate limiting to Unix Relay | Sec | Token bucket per room | Rate limiter active |
| P1.13 | Add input validation to Python JSON parsing | Sec | `jsonschema` library | Schema validation |
| P1.14 | Add test_room2 to CMakeLists.txt (fix includes) | QA | `tests/CMakeLists.txt` | `ctest -R test_room2` → 36/36 PASS |
| P1.15 | Apply Buzzkill fixes from feature/rebrand | Enf | Cherry-pick 4 fix files | Fixes applied |
| P1.16 | Migrate OpenSSL API: `HMAC_CTX_*` → `EVP_MAC`/`EVP_MAC_CTX` | Crypto | `monitus_proof_engine.cpp:74-117` | Build clean, no deprecation warnings |

**Exit Criteria (Security Gate):**
- [ ] Single LawGic (1060 lines) only
- [ ] EvoFuse renamed: D2→CV_Hub, D4→LawGic
- [ ] 7 frozen interfaces documented
- [ ] test_room2: 36/36 PASS
- [ ] All 7 security hardening items complete
- [ ] **Founder confirms:** "Vocabulary reconciled. Interfaces frozen. Authorize Phase 2."

---

### PHASE 2: FUSION ARCHITECTURE (Weeks 3-5)
**Objective:** Wire core operational chains; resolve cross-division crypto discrepancies.

**Entry Criteria:** Security Gate passed

#### Tasks

| Task ID | Task | Owner | Evidence Source | Verification |
|---------|------|-------|-----------------|--------------|
| P2.1 | Wire CampaignCorrelator → HookNullifier (MID) → DoomSquad (HIGH) → CommanderChannel (MAX) in daemon monitor loop | Arch | `CampaignCorrelator::getCampaignsByResponse()` | Campaigns trigger correct response module |
| P2.2 | Wire ERM → LawGic warrant → 3FA → Green Light → Unix Relay broadcast → Room 0 consensus | Auth | `ErmBridge::process_scored_bundle()`, `LawGic::issue_green_light()` | End-to-end: Evidence → GL broadcast → Room 0 consensus |
| P2.3 | Implement Room 0 Green Light consensus (multi-room quorum) | Arch | `Room0::handle_green_light()` | Room 0 achieves consensus → triggers enforcement |
| P2.4 | Fix D3 HMAC/XOR: Unify ExecutorNode to HMAC-SHA256 (match ProofEngine) | Crypto | `executor_node.cpp:71-91` | E2E test passes |
| P2.4b | Fix ProofEngine internal key inconsistency: use `master_secret_` for all HMAC | Crypto | `monitus_proof_engine.cpp:77,152` | Consistent key usage |
| P2.5 | Port PEU C++ ERM to D4 `core_engine/`; replace `erm_stub.hpp`; wire Censor to real ERM | D4 | Port `src/burners/erm.cpp` to D4 | D4 Censor functional; warrant+GL required |
| P2.6 | Port PEU LawGic to D4 `core_engine/src/sectors/s2_lawgic/`; rename EvoFuse→LawGic | D4 | Port `src/rooms/room2_lawgic/` to D4 | D4 Sector 2 = LawGic authority |
| P2.7 | Add D4 Sectors S0-S6 to CMakeLists.txt | D4 | `core_engine/CMakeLists.txt` | All 7 sectors build |

**Exit Criteria (Fusion Gate):**
- [ ] Response chain wired: Campaign → HookNullifier → DoomSquad → CommanderChannel
- [ ] Green Light chain: Evidence → ERM → LawGic → Relay → Room 0 → Enforcement
- [ ] D3 HMAC/XOR unified to HMAC
- [ ] D4 Censor + LawGic operational
- [ ] **Founder confirms:** "Fusion architecture designed. Authorize Phase 2b."

---

### PHASE 2b: 8CV MVP + CROSS-DIVISION (Weeks 4-6)
**Objective:** Recover 8CV timing engine; integrate cross-division capabilities.

**Entry Criteria:** Fusion Gate passed

#### Tasks

| Task ID | Task | Owner | Evidence Source | Verification |
|---------|------|-------|-----------------|--------------|
| P2b.1 | Implement 8CV tick scheduler with configurable rate (default 3.7 Hz / 0.27s) | Core | `EightCV::tick()` | 3.7 Hz heartbeat observed |
| P2b.2 | Implement Proof-of-Life broadcast to all sectors | Core | `EightCV::broadcast_proof_of_life()` | Broadcast received by all sectors |
| P2b.3 | Implement configurable tick cadence (support Founder-specified pattern) | Core | `EightCV::set_cadence()` | Pattern matches Founder spec |
| P2b.4 | Pipeline parallelism: Proof Gen / Crossover / Executor on 3 threads | Core | Thread pool (3) | 3 threads active |
| P2b.5 | D2 PredatorGate integration: port D2 `predator_gate/` to PEU `src/burners/` | Enf | Replace PEU PredatorGate | PEU uses D2 PredatorGate; tests pass |
| P2b.6 | D2 Figure-8 8CV evaluation: prototype dual-loop topology; benchmark vs current | Arch | Prototype in `src/core/eight_cv_figure8.cpp` | Benchmark report |
| P2b.7 | D4 Advanced Enforcement wiring: Censor + BlackSeal + React + Reflex + CrossBolt | D4 | Wire to real ERM + LawGic | D4 enforcement modules respond to PEU warrants/GL |
| P2b.8 | CrossBolt hardware DNA integration (FD-005 decision) | Crypto | TPM 2.0 / CPU ID / PUF | Hardware-bound identity functional |
| P2b.9 | Produce `WIRING_PLAN.md` with module connections, data flows, interface contracts, build order, test matrix | Arch | Document delivered to Founder | Document delivered |

**Exit Criteria (Cross-Division Gate):**
- [ ] 8CV tick scheduler + Proof-of-Life broadcast operational
- [ ] Pipeline parallelism (3 threads) active
- [ ] D2 PredatorGate integrated
- [ ] D4 advanced enforcement wired
- [ ] CrossBolt hardware DNA selected (FD-005)
- [ ] `WIRING_PLAN.md` delivered
- [ ] **Founder confirms:** "Wiring plan approved. Authorize Phase 3."

---

### PHASE 3: CROSS-DIVISION FUSION (Weeks 6-7)
**Objective:** Complete cross-division fusion; complete sector implementations.

**Entry Criteria:** Cross-Division Gate passed

#### Tasks

| Task ID | Task | Owner | Evidence Source | Verification |
|---------|------|-------|-----------------|--------------|
| P3.1 | D2 PredatorGate integration (production C++) | Enf | Port D2 `predator_gate/` | PEU uses D2 PredatorGate |
| P3.2 | D2 Figure-8 8CV evaluation: entropy gates + HealthScorer | Arch | Prototype + benchmark | Benchmark report |
| P3.3 | D4 Censor + BlackSeal + React + Reflex + CrossBolt wiring | D4 | Wire to PEU LawGic/ERM | D4 enforcement responds to PEU warrants/GL |
| P3.4 | D3 Monitus HMAC ProofEngine integration (fix XOR→HMAC) | Crypto | Unify to HMAC | D3 HMAC path works |
| P3.5 | Sector 1 (Guardian) minimal: key rotation API | Security | `Guardian::rotate_keys()` | Key rotation works |
| P3.6 | Sector 4 (Monitor) link + vitals ingestion | Backend | Link in CMake, vitals from pump | Vitals ingested |
| P3.7 | Mutual sector authentication (sector-to-sector) | Security | `SectorAuth::verify()` | Sector-to-sector auth |
| P3.8 | Rate limiting on Executor | Enf | Token bucket per room | DoS mitigated |

**Exit Criteria (Phase 3 Gate):**
- [ ] D2 PredatorGate integrated
- [ ] D2 Figure-8 8CV evaluated (benchmark report)
- [ ] D4 enforcement stack wired
- [ ] D3 HMAC ProofEngine integrated
- [ ] Sector 1/4 minimal implementations
- [ ] Mutual sector auth + rate limiting active
- [ ] **Founder confirms:** "Cross-division fusion complete. Authorize Phase 4."

---

### PHASE 4: ACCEPTANCE TESTS & HARDENING (Weeks 6-7)
**Objective:** Comprehensive test suite; security hardening; chaos testing.

**Entry Criteria:** Phase 3 Gate passed

#### Test Categories

| Category | Tests | Target | Verification |
|----------|-------|--------|--------------|
| **Unit Tests** | 100+ tests | All components | `ctest` → 100% PASS |
| **Integration Tests** | 5 E2E flows | 1) Evidence→ERM→LawGic→GL→Relay→Room0→Enforcement<br>2) Campaign→HookNullifier→DoomSquad→CommanderChannel<br>3) Room Fall→LawGic→Room0 War Mode→SIT<br>4) 3FA→Warrant→GL→Buzzkill/Censor<br>5) Python Judge/ERM clients | All 5 PASS |
| **Security Tests** | 8 properties | 1) TEST_MODE removed<br>2) SECRET_KEY env<br>3) Socket 0600<br>4) HMAC justice_log<br>5) NonceStore replay protection<br>6) Rate limiting<br>7) Input validation<br>8) HMAC log chain<br>9) Key rotation | All PASS |
| **Authority Boundary Tests** | 5 boundaries | 1) Only LawGic issues GL<br>2) No component bypasses LawGic<br>3) Enforcement requires warrant+GL<br>4) Lockdown requires CommanderChannel<br>5) Room 0 consensus only | All PASS |
| **Cross-Division Tests** | 5 integrations | 1) D2 PredatorGate in PEU<br>2) D3 HMAC unified<br>3) D4 Censor/LawGic operational<br>4) CrossBolt hardware DNA<br>5) D2 Figure-8 8CV (if adopted) | All PASS |
| **Chaos/Resilience** | 5 scenarios | 1) Room Fall recovery<br>2) Network partition<br>3) Replay attack<br>4) Malformed messages<br>5) Resource exhaustion | Graceful degradation |

**Exit Criteria (Test Gate):**
- [ ] All 100+ unit tests PASS
- [ ] 5 E2E integration tests PASS
- [ ] 8 security properties verified
- [ ] 5 authority boundaries verified
- [ ] 5 cross-division integrations PASS
- [ ] Chaos tests: graceful degradation
- [ ] **Founder confirms:** "Acceptance tests defined and passing. Authorize Phase 5."

---

### PHASE 5: FOUNDER REVIEW & AUTHORIZATION (Week 7+)
**Objective:** Present complete reconstruction blueprint; obtain explicit implementation authorization.

**Entry Criteria:** Test Gate passed

#### Deliverables to Founder

| Deliverable | Description |
|-------------|-------------|
| **RECONSTRUCTION_BLUEPRINT.md** | This document + all 5 reports + wiring plan |
| **TEST_RESULTS.md** | Complete test results with evidence |
| **SECURITY_AUDIT.md** | Security gap closure verification |
| **ARCHITECTURE_DIAGRAMS/** | Module, data flow, authority, transport diagrams |
| **IMPLEMENTATION_PLAN.md** | Phased implementation with effort estimates, risks, rollback |
| **DECISION_REGISTER.md** | All 23 unified decisions with status |

#### Founder Review Gate (Phase 5 Gate — **FD-001 FINAL AUTHORIZATION**)

**Founder must explicitly authorize:**
- [ ] "I have reviewed the reconstruction blueprint."
- [ ] "I approve the fused architecture."
- [ ] "I authorize Phase 6 implementation to begin."
- [ ] "I confirm all 23 unified decisions are resolved."

---

### PHASE 6: IMPLEMENTATION (Week 8+) — **REQUIRES EXPLICIT FD-001 FINAL AUTHORIZATION**

**Scope (Per Wiring Plan):**
- Deploy fused PEU daemon with all 6 rooms
- Deploy Python Judge/ERM servers as systemd services
- Deploy D4 sectors with CrossBolt/BlackSeal/React/Reflex
- Deploy D2 PredatorGate + Figure-8 8CV (if adopted)
- Configure hardware (FD-004): 2 ARM64 dev units + 1 GPU
- Configure CrossBolt hardware DNA (FD-005)
- Deploy monitoring, logging, alerting

**Safety Boundaries (Non-Negotiable):**
- No autonomous PLC/SIL/emergency control (FD-011: INTELLIGENCE ONLY)
- Operator retains ultimate authority (CommanderChannel human interface)
- Green Light ONLY from LawGic (no competing authorities)
- TEST_MODE permanently removed
- All secrets in environment/key management

### Rollback Procedure

| Trigger | Procedure | Time |
|---------|-----------|------|
| Phase 1-5 failure | `git reset --hard PEU-AUTHORITATIVE-v1.0` | < 5 min |
| Phase 6 failure (pre-deploy) | `git reset --hard PEU-PHASE5-COMPLETE` | < 5 min |
| Phase 6 failure (post-deploy) | Systemd service stop; `git reset --hard PEU-PHASE5-COMPLETE`; redeploy baseline | < 30 min |
| Hardware failure | Spare ARM64 unit; cloud ARM64 fallback | < 2 hours |

---

## 3. GATE SUMMARY

| Gate | Phase | Required Decisions | Evidence Required |
|------|-------|-------------------|-------------------|
| **Preservation Gate** | Phase 0 | UD-001, UD-002, UD-003, UD-004, UD-004b, UD-005 | Branches archived, tag pushed, enhancements extracted |
| **Security Gate** | Phase 1 | UD-006, UD-007, UD-015 | E2E test passes, 7 hardening items done |
| **Fusion Gate** | Phase 2 | UD-006, UD-007, UD-010, UD-011, UD-012 | GL chain wired, D3 HMAC fixed, D4 ERM wired |
| **Cross-Division Gate** | Phase 2b | UD-005, UD-011 | 8CV heartbeat + pipeline parallelism |
| **Cross-Division Fusion Gate** | Phase 3 | UD-011, UD-013, UD-014 | D2 PredatorGate, D4 enforcement wired |
| **Test Gate** | Phase 4 | UD-017 | All test categories PASS |
| **Final Authorization** | Phase 5 | **UD-001 FINAL** | Founder explicit authorization |

---

## 4. ROLLBACK & RECOVERY

| Trigger | Procedure | Time |
|---------|-----------|------|
| Phase 1-5 failure | `git reset --hard PEU-AUTHORITATIVE-v1.0` | < 5 min |
| Phase 6 failure (pre-deploy) | `git reset --hard PEU-PHASE5-COMPLETE` | < 5 min |
| Phase 6 failure (post-deploy) | Systemd service stop; `git reset --hard PEU-PHASE5-COMPLETE`; redeploy baseline | < 30 min |
| Hardware failure | Spare ARM64 unit; cloud ARM64 fallback | < 2 hours |

---

## 5. FINAL RECOMMENDATION

**Proceed with unified 6-phase sequence (Phase 0-5) as defined above.**

This sequence:
- ✅ Reconciles PEU Report 6 (7 phases) and Triage Report 07 (6 phases) into single critical path
- ✅ Resolves all 23 unified Founder decisions with clear gate mapping
- ✅ Addresses all 18 security gaps (4 critical, 6 high, 5 medium, 3 low)
- ✅ Fixes both blocking discrepancies: HMAC/XOR (D3) and dual LawGic (D1)
- ✅ Recovers 8CV timing engine (minimal MVP) and cross-division capabilities
- ✅ Maintains scope boundaries (no PLC/SIL, no medical device scope)
- ✅ Provides explicit Founder gates at every phase transition
- ✅ Includes rollback procedures at every phase

**No implementation begins until Founder provides explicit decisions on all 23 unified decisions and explicit Phase 0 authorization.**

---

*Prepared by: Nemotron 3 Ultra 550B A55B (ULTRA)*  
*Date: 2026-12-03*  
*Authority: Founder retains sole final authority*  
*File: `/root/FlowStation-CommandCenter/repos/AI-FlowStation/reports/UNIFIED_RECONSTRUCTION_SEQUENCE.md`*