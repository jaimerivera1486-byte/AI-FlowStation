# PEU_REPORT6_RECONSTRUCTION_SEQUENCE.md
## Sovereign PEU — Phased Reconstruction Sequence & Founder Decision Gates

**Classification:** CRITICAL INTELLIGENCE — Implementation Roadmap  
**Date:** 2026-12-03  
**Authority:** Founder — Sole Final Decision-Maker  
**Status:** COMPLETE — Phased plan ready for Founder approval

---

## EXECUTIVE SUMMARY

This document proposes a **7-phase reconstruction sequence** to recover the intended PEU architecture from its scattered implementations. Each phase has explicit entry/exit criteria, verification methods, and **Founder decision gates** where explicit authorization is required.

**Core Principle:** Precision before speed. Evidence before assumptions. Founder authority above automation.

---

## PHASE 0: PRESERVE & DOCUMENT (Week 1) — PRE-PHASE 1
**Objective:** Secure all historical work; archive dangerous branches; establish authoritative baseline.

### 0.1 Entry Criteria
- Founder authorizes Phase 0 (FD-001 CONDITIONAL: "Authorize preservation actions only")
- GitHub PAT/SSH available (FD-002) for branch operations

### 0.2 Actions

| Action | Command | Verification | Owner |
|--------|---------|--------------|-------|
| **Tag authoritative baseline** | `git checkout main && git tag PEU-AUTHORITATIVE-v1.0 6957962 && git push origin PEU-AUTHORITATIVE-v1.0` | Tag exists on remote | Recon |
| **Archive feature/rebrand** | `git branch -m feature/rebrand feature/rebrand-ARCHIVED-DANGEROUS-20261202 && git push origin :feature/rebrand && git push origin feature/rebrand-ARCHIVED-DANGEROUS-20261202` | Branch renamed; remote old deleted | Recon |
| **Archive mesh/socket-layer** | `git branch -m mesh/socket-layer mesh/socket-layer-BROKEN-20261202 && git push origin :mesh/socket-layer && git push origin mesh/socket-layer-BROKEN-20261202` | Branch renamed; remote old deleted | Recon |
| **Archive D2 organize-files** | `cd ../Sovereign_FC_FLOWStation && git branch -m organize-files organize-files-ARCHIVED-DESTRUCTIVE-20261202 && git push origin :organize-files && git push origin organize-files-ARCHIVED-DESTRUCTIVE-20261202` | Branch renamed; remote old deleted | Recon |
| **Extract mesh_socket enhancements** | Copy `include/mesh_socket.hpp`, `mesh_kek.hpp`, `mesh_transfer_token.hpp` from feature/rebrand to main (new directory `src/transport/mesh_socket/`) | Files exist in main | Recon |
| **Extract Buzzkill fixes** | Copy `buzzkill_constructor_fix.cpp`, `buzzkill_execute_fix.cpp`, `buzzkill_shutdown_fix.cpp`, `buzzkill_hpp_additions.hpp` from feature/rebrand to main `src/burners/` | Files exist in main | Recon |
| **Extract Room 3 Retribution** | Copy `archive/room_core_reference/room_core.cpp/h` from feature/rebrand to main `src/rooms/room3_retribution/historical/` | Files exist in main | Recon |
| **Document branch archaeology** | Complete PEU_REPORT1-6 | Reports delivered | Recon |

### 0.3 Exit Criteria (Phase 0 Gate — **Founder Decision FD-003, FD-008, FD-009**)
- [ ] All 3 dangerous branches archived and pushed
- [ ] Enhancements extracted to main
- [ ] `PEU-AUTHORITATIVE-v1.0` tag on remote
- [ ] Reports 1-6 delivered to Founder
- [ ] **Founder confirms:** "Preservation complete. Authorize Phase 1."

---

## PHASE 1: RECONCILE VOCABULARY & INTERFACES (Weeks 2-3)
**Objective:** Establish single authoritative vocabulary; define frozen interfaces; remove ambiguity.

### 1.1 Entry Criteria
- Phase 0 Gate passed
- Founder authorizes Phase 1 (FD-001 APPROVE)

### 1.2 Actions

| Task | Description | Verification | Owner |
|------|-------------|--------------|-------|
| **1.2.1 LawGic Unification** | Remove orphaned `rooms/room2_lawgic/` (494 lines); keep only `src/rooms/room2_lawgic/` (1060 lines) | Single LawGic implementation | Arch |
| **1.2.2 EvoFuse Renaming** | Rename D2 `EvoFuse` → `CV_Hub` (8CV hub); D4 `EvoFuse` → `LawGic` (port from D1); archive D1 stub | No naming collisions | Arch |
| **1.2.3 Interface Freeze** | Define frozen C++ interfaces for: `LawGic`, `ERM`, `UnixRelay`, `CampaignCorrelator`, `HookNullifier`, `DoomSquad`, `CommanderChannel`, `Room0`, `Buzzkill`, `Censor` | Header files marked `// FROZEN INTERFACE` | Arch |
| **1.2.4 Transport Interface** | Define `TransportInterface` with: `send_to()`, `broadcast()`, `on_message()`, `start()`, `stop()`; implement for Unix Relay + Mesh Socket | Single transport abstraction | Trans |
| **1.2.5 Authority Interface** | Define `AuthorityInterface` for LawGic: `issue_warrant()`, `validate_3fa()`, `issue_green_light()`, `receive_warrant()` | Single authority contract | Auth |
| **1.2.6 Evidence Interface** | Define `EvidenceInterface` for ERM: `score_evidence()`, `create_warrant()`, `get_warrant()` | Single evidence contract | Auth |
| **1.2.7 Response Interface** | Define `ResponseInterface` for HookNullifier/DoomSquad/CommanderChannel: `execute(campaign)`, `escalate(failure)` | Single response contract | Resp |

### 1.3 Exit Criteria (Phase 1 Gate — **Founder Decision FD-014**)
- [ ] Single LawGic (1060 lines) only
- [ ] EvoFuse renamed: D2→CV_Hub, D4→LawGic
- [ ] 7 frozen interfaces documented in `docs/interfaces/`
- [ ] **Founder confirms:** "Vocabulary reconciled. Interfaces frozen. Authorize Phase 2."

---

## PHASE 2: RECOVER COMPLEMENTARY CAPABILITIES (Weeks 4-6)
**Objective:** Cherry-pick and integrate enhancements from branches; wire Python services; add tests.

### 2.1 Entry Criteria
- Phase 1 Gate passed

### 2.2 Actions

| Task | Description | Verification | Owner |
|------|-------------|--------------|-------|
| **2.2.1 Mesh Socket Integration** | Integrate `src/transport/mesh_socket/` into Unix Relay: AEAD (ChaCha20-Poly1305), NonceStore (30s), HKDF session keys, tiered priority, abstract sockets | `UnixRelay` uses AEAD/NonceStore/HKDF; abstract sockets work | Trans |
| **2.2.2 Buzzkill Fixes** | Apply 4 fix files to `src/burners/buzzkill.cpp/hpp` | Constructor/execute/shutdown fixes applied; no regressions | Enf |
| **2.2.3 test_room2 Integration** | Add `test_room2` to `tests/CMakeLists.txt`; fix includes; build | `ctest -R test_room2` → 36/36 PASS | QA |
| **2.2.4 Python Judge Client** | Implement `src/auth/judge_bridge.cpp` (Unix socket client to `/tmp/sovereign/judge_python.sock`) | LawGic calls `judge_bridge.request_ruling()` → HMAC ruling returned | Auth |
| **2.2.5 Python ERM Client** | Complete `src/integration/erm_bridge.cpp` (Unix socket client to `/tmp/sovereign/erm_python.sock`) | LawGic/ERM calls `erm_bridge.score_evidence()` → score returned | Auth |
| **2.2.6 Security Hardening (7 items)** | 1) Remove TEST_MODE 2) SECRET_KEY→env var 3) Socket 0600 4) HMAC justice_log 5) NonceStore integration 6) Rate limiting 7) Input validation | All 7 items verified; no TEST_MODE; env keys; 0600 sockets; HMAC logs | Sec |
| **2.2.7 Daemon Room Wiring** | Instantiate Rooms 0,1,3,4,5 in `sovereign_daemon.cpp`; connect to Unix Relay | All 6 rooms `is_running()==true` in daemon | Arch |

### 2.3 Exit Criteria (Phase 2 Gate — **Founder Decision FD-006, FD-007, FD-015**)
- [ ] Mesh socket enhancements integrated (AEAD, NonceStore, HKDF, priority)
- [ ] test_room2: 36/36 PASS
- [ ] Python Judge/ERM clients operational
- [ ] All 6 rooms running in daemon
- [ ] Security hardening 7/7 complete
- [ ] **Founder confirms:** "Complementary capabilities recovered. Authorize Phase 3."

---

## PHASE 3: DESIGN FUSION ARCHITECTURE (Weeks 7-8)
**Objective:** Finalize fusion architecture; resolve cross-division integrations; define acceptance tests.

### 3.1 Entry Criteria
- Phase 2 Gate passed

### 3.2 Actions

| Task | Description | Verification | Owner |
|------|-------------|--------------|-------|
| **3.2.1 Response Chain Wiring** | Wire CampaignCorrelator → HookNullifier (MID) → DoomSquad (HIGH) → CommanderChannel (MAX) in daemon monitor loop | Campaigns trigger correct response module per threat_points | Arch |
| **3.2.2 Green Light Chain** | Wire ERM → LawGic warrant → 3FA → Green Light → Unix Relay broadcast → Room 0 consensus | End-to-end: Evidence → GL broadcast → Room 0 consensus | Auth |
| **3.2.3 Room 0 Consensus** | Implement multi-room quorum in Room 0; trigger on Green Light broadcast | Room 0 achieves consensus → triggers enforcement | Arch |
| **3.2.4 D3 HMAC/XOR Resolution** | Unify D3 ExecutorNode to HMAC-SHA256 (match ProofEngine); add compatibility test | `test_dual_crypto` validates HMAC path; XOR removed | Crypto |
| **3.2.5 D4 ERM Port** | Port PEU C++ ERM to D4 `core_engine/`; replace `erm_stub.hpp`; wire Censor to real ERM | D4 Censor functional; warrant+GL required | D4 |
| **3.2.6 D4 LawGic Port** | Port PEU LawGic to D4 `core_engine/src/sectors/s2_lawgic/`; rename EvoFuse→LawGic | D4 Sector 2 = LawGic authority | D4 |
| **3.2.7 D4 Sector CMake** | Add Sectors S0-S6 to D4 `core_engine/CMakeLists.txt` | All 7 sectors build in D4 | D4 |

### 3.3 Exit Criteria (Phase 3 Gate — **Founder Decision FD-010, FD-016**)
- [ ] Response chain wired: Campaign → HookNullifier → DoomSquad → CommanderChannel
- [ ] Green Light chain: Evidence → ERM → LawGic → Relay → Room 0 → Enforcement
- [ ] D3 HMAC/XOR unified to HMAC
- [ ] D4 Censor + LawGic operational
- [ ] **Founder confirms:** "Fusion architecture designed. Authorize Phase 4."

---

## PHASE 4: PREPARE WIRING PLAN (Weeks 9-10)
**Objective:** Detailed implementation plan for cross-division fusion; D2/D3/D4 integration.

### 4.1 Entry Criteria
- Phase 3 Gate passed

### 4.2 Actions

| Task | Description | Verification | Owner |
|------|-------------|--------------|-------|
| **4.2.1 D2 PredatorGate Integration** | Port D2 `predator_gate/` to PEU `src/burners/`; replace PEU PredatorGate | PEU uses D2 PredatorGate; tests pass | Enf |
| **4.2.2 D2 Figure-8 8CV Evaluation** | Prototype D2 Figure-8 topology in PEU; benchmark vs current 8CV | Benchmark report: latency, throughput, health scoring | Arch |
| **4.2.3 D4 Advanced Enforcement Wiring** | Wire D4 Censor + BlackSeal + React + Reflex + CrossBolt into PEU enforcement chain | D4 enforcement modules respond to PEU warrants/GL | D4 |
| **4.2.4 CrossBolt Hardware DNA** | Integrate D4 CrossBolt PIN A/B with HKDF/Transfer Tokens; select hardware DNA (FD-005) | Hardware-bound identity functional | Crypto |
| **4.2.5 Wiring Plan Document** | Produce `WIRING_PLAN.md` with: module connections, data flows, interface contracts, build order, test matrix | Document delivered to Founder | Arch |

### 4.3 Exit Criteria (Phase 4 Gate — **Founder Decision FD-005, FD-011**)
- [ ] D2 PredatorGate integrated
- [ ] D2 Figure-8 8CV evaluated (benchmark report)
- [ ] D4 advanced enforcement wired
- [ ] CrossBolt hardware DNA selected (FD-005)
- [ ] `WIRING_PLAN.md` delivered
- [ ] **Founder confirms:** "Wiring plan approved. Authorize Phase 5."

---

## PHASE 5: DEFINE ACCEPTANCE TESTS (Weeks 11-12)
**Objective:** Comprehensive test suite covering all authority paths, security boundaries, and operational chains.

### 5.1 Entry Criteria
- Phase 4 Gate passed

### 5.2 Actions

| Test Category | Tests | Target | Verification |
|---------------|-------|--------|--------------|
| **5.2.1 Unit Tests** | All existing + new: LawGic (36), ERM, CampaignCorrelator, HookNullifier, DoomSquad, CommanderChannel, Rooms 0-5, Buzzkill, Censor, Unix Relay, Mesh Socket | 100+ tests | `ctest` → 100% PASS |
| **5.2.2 Integration Tests** | 1) Evidence→ERM→LawGic→GL→Relay→Room0→Enforcement 2) Campaign→HookNullifier→DoomSquad→CommanderChannel 3) Room Fall→LawGic→Room0 War Mode→SIT 4) 3FA→Warrant→GL→Buzzkill/Censor 5) Python Judge/ERM clients | 5 E2E flows | All 5 PASS |
| **5.2.3 Security Tests** | 1) TEST_MODE removed 2) SECRET_KEY env 3) Socket 0600 4) HMAC justice_log 5) NonceStore replay protection 6) Rate limiting 6) Input validation 7) HMAC log chain 8) Key rotation | 8 security properties | All PASS |
| **5.2.4 Authority Boundary Tests** | 1) Only LawGic issues GL 2) No component bypasses LawGic 3) Enforcement requires warrant+GL 4) Lockdown requires CommanderChannel 5) Room 0 consensus only | 5 boundaries | All PASS |
| **5.2.5 Cross-Division Tests** | 1) D2 PredatorGate in PEU 2) D3 HMAC unified 3) D4 Censor/LawGic operational 4) CrossBolt hardware DNA 5) D2 Figure-8 8CV (if adopted) | 5 integrations | All PASS |
| **5.2.6 Chaos/Resilience Tests** | 1) Room Fall recovery 2) Network partition 3) Replay attack 4) Malformed messages 5) Resource exhaustion | 5 scenarios | Graceful degradation |

### 5.3 Exit Criteria (Phase 5 Gate — **Founder Decision FD-017**)
- [ ] All 100+ unit tests PASS
- [ ] 5 E2E integration tests PASS
- [ ] 8 security properties verified
- [ ] 5 authority boundaries verified
- [ ] 5 cross-division integrations PASS
- [ ] Chaos tests: graceful degradation
- [ ] **Founder confirms:** "Acceptance tests defined and passing. Authorize Phase 6."

---

## PHASE 6: FOUNDER REVIEW & AUTHORIZATION (Week 13)
**Objective:** Present complete reconstruction blueprint to Founder for implementation authorization.

### 6.1 Entry Criteria
- Phase 5 Gate passed

### 6.2 Deliverables to Founder

| Deliverable | Description |
|-------------|-------------|
| **6.2.1 RECONSTRUCTION_BLUEPRINT.md** | This document + all 6 reports + wiring plan |
| **6.2.2 TEST_RESULTS.md** | Complete test results with evidence |
| **6.2.3 SECURITY_AUDIT.md** | Security gap closure verification |
| **6.2.4 ARCHITECTURE_DIAGRAMS/** | Module, data flow, authority, transport diagrams |
| **6.2.5 IMPLEMENTATION_PLAN.md** | Phased implementation with effort estimates, risks, rollback |
| **6.2.6 DECISION_REGISTER.md** | All 17 Founder decisions with status |

### 6.3 Founder Review Gate (Phase 6 Gate — **FD-001 FINAL AUTHORIZATION**)

**Founder must explicitly authorize:**
- [ ] "I have reviewed the reconstruction blueprint."
- [ ] "I approve the fused architecture."
- [ ] "I authorize Phase 7 implementation to begin."
- [ ] "I confirm all 17 decisions are resolved."

---

## PHASE 7: IMPLEMENTATION (Weeks 14+) — **REQUIRES EXPLICIT FOUNDER AUTHORIZATION**
**Objective:** Execute the wiring plan; deploy fused PEU.

### 7.1 Scope (Per Wiring Plan)
- Deploy fused PEU daemon with all 6 rooms
- Deploy Python Judge/ERM servers as systemd services
- Deploy D4 sectors with CrossBolt/BlackSeal/React/Reflex
- Deploy D2 PredatorGate + Figure-8 8CV (if adopted)
- Configure hardware (FD-004): 2 ARM64 dev units + 1 GPU
- Configure CrossBolt hardware DNA (FD-005)
- Deploy monitoring, logging, alerting

### 7.2 Safety Boundaries (Non-Negotiable)
- **No autonomous PLC/SIL/emergency control** (FD-011: INTELLIGENCE ONLY)
- **Operator retains ultimate authority** (CommanderChannel human interface)
- **Green Light ONLY from LawGic** (no competing authorities)
- **TEST_MODE permanently removed**
- **All secrets in environment/key management**

### 7.4 Rollback Procedure
- Git tag `PEU-AUTHORITATIVE-v1.0` always available
- Each phase tagged: `PEU-PHASE1-COMPLETE`, `PEU-PHASE2-COMPLETE`, etc.
- `git reset --hard PEU-AUTHORITATIVE-v1.0` restores baseline in <5 min

---

## FOUNDER DECISION REGISTER (All 17 Decisions)

| Decision | Description | Required By | Status |
|----------|-------------|-------------|--------|
| **FD-001** | Phase 1 Authorization | Phase 0 Gate | PENDING |
| **FD-002** | GitHub PAT/SSH Key | Phase 0 Gate | PENDING |
| **FD-003** | D1 feature/rebrand Archive | Phase 0 Gate | PENDING |
| **FD-004** | Hardware Procurement (2 ARM64 + 1 GPU) | Phase 0 Gate | PENDING |
| **FD-005** | CrossBolt Hardware DNA (TPM 2.0 / CPU ID / PUF) | Phase 4 Gate | PENDING |
| **FD-006** | D3 HMAC/XOR Resolution | Phase 3 Gate | PENDING |
| **FD-007** | D4 ERM Stub Resolution | Phase 3 Gate | PENDING |
| **FD-008** | D1 mesh/socket-layer Archive | Phase 0 Gate | PENDING |
| **FD-009** | D2 organize-files Archive | Phase 0 Gate | PENDING |
| **FD-010** | D3 HMAC/XOR Detailed | Phase 3 Gate | PENDING |
| **FD-011** | MexiFLOW Scope (Intelligence Only) | Phase 3 Gate | PENDING |
| **FD-012** | GitLab Adoption | Phase 2 Gate | PENDING |
| **FD-013** | Native AI Provider (llama.cpp) | Phase 2 Gate | PENDING |
| **FD-014** | D4 EvoFuse Naming (→ LawGic) | Phase 1 Gate | PENDING |
| **FD-015** | Website Reconstruction Deploy | Phase 2 Gate | PENDING |
| **FD-016** | D4 Sector Order | Phase 3 Gate | PENDING |
| **FD-017** | Public Demo Format | Phase 5 Gate | PENDING |

---

## TIMELINE SUMMARY

| Phase | Weeks | Focus | Founder Gate |
|-------|-------|-------|--------------|
| **0** | 1 | Preserve & Document | FD-001, FD-002, FD-003, FD-004, FD-008, FD-009 |
| **1** | 2-3 | Reconcile Vocabulary & Interfaces | FD-014 |
| **2** | 4-6 | Recover Complementary Capabilities | FD-006, FD-007, FD-015 |
| **3** | 7-8 | Design Fusion Architecture | FD-010, FD-016 |
| **4** | 9-10 | Prepare Wiring Plan | FD-005, FD-011 |
| **5** | 11-12 | Define Acceptance Tests | FD-017 |
| **6** | 13 | Founder Review & Authorization | **FD-001 FINAL** |
| **7** | 14+ | Implementation | **EXPLICIT FD-001 FINAL** |

**Total Pre-Implementation: 13 weeks | Implementation: TBD per wiring plan**

---

## ROLLBACK & RECOVERY PROCEDURES

| Trigger | Procedure | Time |
|---------|-----------|------|
| Phase 1-6 failure | `git reset --hard PEU-AUTHORITATIVE-v1.0` | < 5 min |
| Phase 7 failure (pre-deploy) | `git reset --hard PEU-PHASE6-COMPLETE` | < 5 min |
| Phase 7 failure (post-deploy) | Systemd service stop; `git reset --hard PEU-PHASE6-COMPLETE`; redeploy baseline | < 30 min |
| Hardware failure | Spare ARM64 unit; cloud ARM64 fallback | < 2 hours |

---

**SEQUENCE COMPLETE** — 7-phase reconstruction sequence with 6 Founder gates, explicit entry/exit criteria, verification methods, and 17 Founder decisions mapped to gates. **No implementation begins without explicit Founder authorization at Phase 6 Gate.**

*Prepared by: OpenCode (Nemotron 3 Ultra)*  
*Date: 2026-12-03*  
*Authority: Founder retains sole final authority*  
*File: `/root/FlowStation-CommandCenter/repos/AI-FlowStation/reports/PEU_REPORT6_RECONSTRUCTION_SEQUENCE.md`*