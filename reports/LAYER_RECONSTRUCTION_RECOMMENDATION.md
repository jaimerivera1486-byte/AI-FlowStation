# LAYER_RECONSTRUCTION_RECOMMENDATION.md
## Sovereign PEU — Layer Reconstruction Recommendation

**Classification:** INTELLIGENCE — Read-Only Architectural Archaeology  
**Date:** 2026-12-03  
**Authority:** Founder — Sole Final Decision-Maker  
**Status:** COMPLETE — Evidence-based reconstruction recommendation

---

## 1. EXECUTIVE SUMMARY

Based on exhaustive forensic analysis of all 4 divisions, 7 branches, and 110+ components, this document provides the **recommended reconstruction strategy** for the Sovereign PEU architectural layers.

**Core Principle:** "Recover the architecture that existed, not design the architecture ULTRA thinks should have existed." — Founder Directive

**Recommended Strategy:** **Selective Fusion with Interface-First Reconstruction** (Option C modified)

---

## 2. RECOMMENDED RECONSTRUCTION STRATEGY

### 2.1 Core Philosophy

| Principle | Application |
|-----------|-------------|
| **Preserve First** | Archive all dangerous branches before any modification |
| **Interface First** | Freeze interfaces before implementation; fuse at boundaries |
| **Evidence-Based** | Every fusion decision backed by source evidence |
| **Minimal Viable Reconstruction** | Recover only what existed; defer enhancements |
| **Scope Discipline** | No medical device, PLC/SIL, AI factory, or MexiFLOW platform features |

---

## 3. RECOMMENDED RECONSTRUCTION ARCHITECTURE

### 3.1 Target Architecture (4-Layer + Cross-Division)

```
┌─────────────────────────────────────────────────────────────────────────────┐
│                    RECONSTRUCTED SOVEREIGN PEU ARCHITECTURE                 │
└─────────────────────────────────────────────────────────────────────────────┘

┌─────────────────────────────────────────────────────────────────────────────┐
│ LAYER 0: IGNITION (Scramble Boot)                                           │
│  ├── ScrambleBoot + Master Key Inscription + Key Distribution               │
│  └── PR_SET_DUMPABLE / ptrace hardening + SecureBuffer (mlock)              │
└─────────────────────────────────────────────────────────────────────────────┘
                                    │
                                    ▼
┌─────────────────────────────────────────────────────────────────────────────┐
│ LAYER 1: AUTHORITY (Rooms 0-2)                                              │
│  ├── Room 0: KEY VAULT / NATION                                             │
│  │   ├── Sole Token Issuer (FlexToken + UndisputedCoin)                    │
│  │   ├── Key Vault + Federal Warrants + War Mode + SOC                     │
│  │   └── Fuel Line Management (Mesh Heartbeat)                             │
│  ├── Room 1: 3FA CERT GATE                                                 │
│  │   ├── TOTP + UndisputedCoin + FlexToken Validation                     │
│  │   └── External Ingress Only (TCP + ChaCha20-Poly1305)                  │
│  └── Room 2: LAWGIC / JUDGE (SOLE GREEN LIGHT AUTHORITY)                  │
│      ├── 3FA Validation (TOTP + UndisputedCoin + FlexToken)               │
│      ├── Warrant Issuance (via ERM score ≥ 0.75)                          │
│      ├── Green Light HMAC Rulings (master_secret)                         │
│      ├── Threat Scoring + Escalation (L1-L5)                              │
│      ├── Room 3 Override (2 max, emergency)                               │
│      ├── Room Fall Protocol (2FA check → swarm R3+R5)                     │
│      ├── AVP_OUT Self-Destruct (session only, device untouched)           │
│      ├── Art.16 Verdict Archive (tamper-evident)                          │
│      └── Buzzkill Integration (zero-tolerance enforcement)                │
└─────────────────────────────────────────────────────────────────────────────┘
                                    │
                                    ▼
┌─────────────────────────────────────────────────────────────────────────────┐
│ LAYER 2: OPERATIONAL (Rooms 3-5)                                            │
│  ├── Room 3: RETRIBUTION / FIRST RESPONDER                                  │
│  │   ├── First responder on token failure                                  │
│  │   ├── UnresolvedTarget pipeline → escalates to LawGic                   │
│  │   ├── RecoveryShard holder                                              │
│  │   └── Escalates to LawGic if unresolved                                 │
│  ├── Room 4: AIZONE / THREAT RADAR                                        │
│  │   ├── Threat radar / threat location / tank doctrine                    │
│  │   ├── Threat scoring / threat assessment / threat correlation           │
│  │   └── Feeds threat scores to LawGic                                     │
│  └── Room 5: SIT / DOOM SQUAD / COIN FORGE                                 │
│      ├── Special ops / tactical execution                                  │
│      ├── SIT escalation (3+ hits)                                          │
│      ├── Process termination / Coin Forge (token rotation)                 │
│      └── Honeypot deployment on warranted targets                          │
└─────────────────────────────────────────────────────────────────────────────┘
                                    │
                                    ▼
┌─────────────────────────────────────────────────────────────────────────────┐
│ LAYER 3: TRANSPORT / CONTROL                                                │
│  ├── Unix Relay (Enhanced)                                                │
│  │   ├── Unix domain sockets + warrant/GL/alarm/war_mode broadcasts       │
│  │   ├── AEAD (ChaCha20-Poly1305) + HKDF session keys                     │
│  │   ├── NonceStore (30s TTL, 8192 entries)                                │
│  │   ├── Transfer Tokens (cross-room delegation)                          │
│  │   └── Priority Dispatcher (Authority > Emergency > Standard > Gate)    │
│  ├── Python Judge Server (Sole GL Issuer)                                 │
│  │   ├── HMAC-SHA256 rulings / Unix socket / 3FA validation               │
│  └── Python ERM Server (Evidence Scoring)                                 │
│      ├── Cumulative scoring (threshold 0.75) / Unix socket                │
└─────────────────────────────────────────────────────────────────────────────┘
                                    │
                                    ▼
┌─────────────────────────────────────────────────────────────────────────────┐
│ LAYER 4: ENFORCEMENT                                                        │
│  ├── Buzzkill ── Zero-tolerance, warrant-based zap, surgical/SCORCHED/LIVE_BURN
│  ├── HookNullifier ── MID response (25-49): isolation actions
│  ├── DoomSquad ── HIGH response (50-74): termination actions
│  ├── CommanderChannel ── MAX response (75+): human alerts + lockdown
│  ├── Room 0 SOC ── Threat radar, GL consensus, war mode, federal warrants
│  └── Censor (D4) / BlackSeal / React / Reflex / CrossBolt (D4 integration)
└─────────────────────────────────────────────────────────────────────────────┘
```

---

## 3. CRITICAL FIXES REQUIRED (Phase 0-1)

### 3.1 Critical Fixes (Phase 0-1)

| Priority | Fix | Location | Effort |
|----------|-----|----------|--------|
| **P0** | HMAC/XOR Discrepancy (D3) | `executor_node.cpp:71-91` → use HMAC | 1 day |
| **P0** | test_room2.cpp in CMakeLists | `tests/CMakeLists.txt` | 1 hour |
| **P0** | Remove TEST_MODE from Python Judge | `judge_server.py:26,150-153` | 2 hours |
| **P0** | Archive dangerous branches | `feature/rebrand`, `mesh/socket-layer`, `organize-files` | 30 min |
| **P0** | Tag authoritative baseline | `git tag PEU-AUTHORITATIVE-v1.0 6957962` | 5 min |
| **P0** | GitHub PAT/SSH for pushes | — | External |

### 3.2 Security Hardening (Phase 1)

| Item | Location | Fix |
|------|----------|-----|
| Remove TEST_MODE | `judge_server.py:26,150-153` | Remove entirely |
| SECRET_KEY from env | `judge_server.py:23`, `erm_server.py` | Environment variable |
| Socket 0666 → 0600 | `judge_server.py:47`, `erm_server.py:51` | `0o600` + service users |
| HMAC justice_log | `LawGic::log()` | Replace `std::hash` with HMAC-SHA256 chain |
| NonceStore integration | `test_nonce_store.cpp` → Unix Relay | 30s TTL, 8192 entries |
| Rate limiting | Unix Relay | Token bucket per room |
| Input validation | Python JSON parsing | `jsonschema` library |
| OpenSSL 3.0 migration | `monitus_proof_engine.cpp:74-117` | `EVP_MAC` API (ref: commit `c60795a`) |

---

## 4. PHASED RECONSTRUCTION PLAN

### Phase 0: PRESERVE & DOCUMENT (Week 1)
**Gate:** Founder approves UD-001 through UD-005

| Task | Owner | Evidence | Verification |
|------|-------|----------|--------------|
| Tag `PEU-AUTHORITATIVE-v1.0` at `6957962` | Recon | `git tag PEU-AUTHORITATIVE-v1.0 6957962` | Tag on remote |
| Archive `feature/rebrand` → `feature/rebrand-ARCHIVED-DANGEROUS-20261202` | Recon | `git branch -m`, push | Branch renamed |
| Archive `mesh/socket-layer` → `mesh/socket-layer-BROKEN-20261202` | Recon | `git branch -m`, push | Branch renamed |
| Archive D2 `organize-files` → `organize-files-ARCHIVED-DESTRUCTIVE-20261202` | Recon | `git branch -m`, push | Branch renamed |
| Extract mesh_socket enhancements | Recon | Copy to `src/transport/mesh_socket/` | Files exist |
| Extract Buzzkill fixes | Recon | Cherry-pick 4 fix files | Fixes applied |
| Extract Room 3 Retribution | Recon | Copy from archive | Files exist |
| Document branch archaeology | Recon | Reports A-F | Reports delivered |

**Exit Criteria:** All 4 dangerous branches archived, enhancements extracted, `PEU-AUTHORITATIVE-v1.0` tag on remote, Reports A-F delivered.

---

### Phase 1: VOCABULARY & CORE SECURITY (Weeks 2-3)
**Gate:** Founder approves UD-006, UD-007, UD-015

| Task | Owner | Evidence | Verification |
|------|-------|----------|--------------|
| Unify LawGic (remove orphaned 494-line) | Arch | `wc -l`: 1060 vs 494 | Single LawGic |
| Rename EvoFuse: D2→CV_Hub, D4→LawGic | Arch | Rename refs | No collisions |
| Freeze 7 interfaces | Arch | Headers marked `// FROZEN INTERFACE` | Headers in `docs/interfaces/` |
| TransportInterface freeze | Trans | `send_to()`, `broadcast()`, `on_message()` | Single abstraction |
| AuthorityInterface freeze | Auth | `issue_warrant()`, `validate_3fa()`, `issue_green_light()` | Single contract |
| EvidenceInterface freeze | Auth | `score_evidence()`, `create_warrant()`, `get_warrant()` | Single contract |
| ResponseInterface freeze | Resp | `execute(campaign)`, `escalate(failure)` | Single contract |
| Remove TEST_MODE / SECRET_KEY / 0666 sockets | Sec | 7 hardening items | All 7 verified |
| Add test_room2 to CMakeLists | QA | `tests/CMakeLists.txt` | `ctest -R test_room2` → 36/36 PASS |
| Apply Buzzkill fixes | Enf | Cherry-pick 4 fix files | Fixes applied |
| Migrate OpenSSL API | Crypto | `HMAC_CTX_*` → `EVP_MAC` | Build clean |

**Exit Criteria:** Single LawGic, frozen interfaces, test_room2 passing, 7/7 security items done.

---

### Phase 2: FUSION ARCHITECTURE (Weeks 3-5)
**Gate:** UD-006, UD-007, UD-010, UD-011, UD-012 approval

| Task | Owner | Evidence | Verification |
|------|-------|----------|--------------|
| Wire CampaignCorrelator → HookNullifier → DoomSquad → CommanderChannel | Arch | Daemon monitor loop | Campaigns trigger correct module |
| Wire ERM → LawGic warrant → 3FA → GL → Relay → Room 0 | Auth | `ErmBridge::process_scored_bundle()` | End-to-end GL broadcast |
| Room 0 Consensus | Arch | `Room0::handle_green_light()` | Multi-room quorum |
| Fix D3 HMAC/XOR (Unify to HMAC) | Crypto | `executor_node.cpp:71-91` | E2E test passes |
| Fix ProofEngine key inconsistency | Crypto | `master_secret_` for all HMAC | Consistent key |
| Port PEU ERM to D4; wire Censor | D4 | Port `src/burners/erm.cpp` | D4 Censor functional |
| Port PEU LawGic to D4; rename EvoFuse→LawGic | D4 | Port `src/rooms/room2_lawgic/` | D4 Sector 2 = LawGic |
| Add D4 Sectors S0-S6 to CMakeLists | D4 | `core_engine/CMakeLists.txt` | All 7 sectors build |

**Exit Criteria:** Response chain wired, GL chain wired, D3 HMAC/XOR fixed, D4 Censor+LawGic operational.

---

### Phase 2b: 8CV MVP + CROSS-DIVISION (Weeks 4-6)
**Gate:** UD-005, UD-008, UD-011, UD-013, UD-014 approval

| Task | Owner | Evidence | Verification |
|------|-------|----------|--------------|
| 8CV Tick Scheduler (3.7 Hz) | Core | `EightCV::tick()` | 3.7 Hz heartbeat |
| Proof-of-Life Broadcast | Core | `EightCV::broadcast_proof_of_life()` | All sectors receive |
| Configurable Tick Cadence | Core | `EightCV::set_cadence()` | Pattern matches spec |
| Pipeline Parallelism (3 threads) | Core | Thread pool (3) | 3 threads active |
| D2 PredatorGate Integration | Enf | Port D2 `predator_gate/` | PEU uses D2 PredatorGate |
| D2 Figure-8 8CV Evaluation | Arch | Prototype + benchmark | Benchmark report |
| D4 Advanced Enforcement Wiring | D4 | Wire Censor/BlackSeal/React/Reflex/CrossBolt | D4 enforcement responds to PEU |
| CrossBolt Hardware DNA (FD-005) | Crypto | TPM 2.0 / CPU ID / PUF | Hardware-bound identity |
| `WIRING_PLAN.md` | Arch | Document delivered | Document delivered |

**Exit Criteria:** 3.7 Hz heartbeat + Proof-of-Life + pipeline parallelism + D2 PredatorGate + D4 enforcement + WIRING_PLAN.

---

### Phase 3: CROSS-DIVISION FUSION (Weeks 6-7)
**Gate:** UD-005, UD-011, UD-013, UD-014 approval

| Task | Owner | Evidence | Verification |
|------|-------|----------|--------------|
| D2 PredatorGate Integration | Enf | Port D2 `predator_gate/` | PEU uses D2 PredatorGate |
| D2 Figure-8 8CV Evaluation | Arch | Benchmark report | Adopt/Reject decision |
| D4 Advanced Enforcement Wiring | D4 | Wire Censor/BlackSeal/React/Reflex/CrossBolt | D4 enforcement responds to PEU warrants/GL |
| CrossBolt Hardware DNA | Crypto | TPM 2.0 / CPU ID / PUF | Hardware-bound identity |
| `WIRING_PLAN.md` | Arch | Module connections, data flows, interface contracts, build order, test matrix | Document delivered |

**Exit Criteria:** D2 PredatorGate integrated, D2 Figure-8 evaluated, D4 enforcement wired, CrossBolt DNA selected.

---

### Phase 4: ACCEPTANCE TESTS & HARDENING (Weeks 6-7)
**Gate:** UD-017 approval

| Test Category | Tests | Target | Verification |
|---------------|-------|--------|--------------|
| **Unit Tests** | 100+ | All components | `ctest` → 100% PASS |
| **Integration Tests** | 5 E2E flows | 1) Evidence→ERM→LawGic→GL→Relay→Room0→Enforcement<br>2) Campaign→HookNullifier→DoomSquad→CommanderChannel<br>3) Room Fall→LawGic→Room0 War Mode→SIT<br>4) 3FA→Warrant→GL→Buzzkill/Censor<br>5) Python Judge/ERM clients | All 5 PASS |
| **Security Tests** | 8 properties | 1) TEST_MODE removed<br>2) SECRET_KEY env<br>3) Socket 0600<br>4) HMAC justice_log<br>5) NonceStore replay protection<br>6) Rate limiting<br>7) Input validation<br>8) HMAC log chain<br>9) Key rotation | All PASS |
| **Authority Boundary Tests** | 5 boundaries | 1) Only LawGic issues GL<br>2) No component bypasses LawGic<br>3) Enforcement requires warrant+GL<br>4) Lockdown requires CommanderChannel<br>5) Room 0 consensus only | All PASS |
| **Cross-Division Tests** | 5 integrations | 1) D2 PredatorGate in PEU<br>2) D3 HMAC unified<br>3) D4 Censor/LawGic operational<br>4) CrossBolt hardware DNA<br>5) D2 Figure-8 8CV (if adopted) | All PASS |
| **Chaos/Resilience** | 5 scenarios | 1) Room Fall recovery<br>2) Network partition<br>3) Replay attack<br>4) Malformed messages<br>5) Resource exhaustion | Graceful degradation |

**Exit Criteria:** All 5 test categories PASS.

---

### Phase 5: FOUNDER REVIEW & AUTHORIZATION (Week 7+)
**Gate:** **UD-001 FINAL AUTHORIZATION**

| Deliverable | Description |
|-------------|-------------|
| **RECONSTRUCTION_BLUEPRINT.md** | This document + all 5 reports + wiring plan |
| **TEST_RESULTS.md** | Complete test results with evidence |
| **SECURITY_AUDIT.md** | Security gap closure verification |
| **ARCHITECTURE_DIAGRAMS/** | Module, data flow, authority, transport diagrams |
| **IMPLEMENTATION_PLAN.md** | Phased implementation with effort estimates, risks, rollback |
| **DECISION_REGISTER.md** | All 23 unified decisions with status |

**Founder Must Explicitly Authorize:**
- [ ] "I have reviewed the reconstruction blueprint."
- [ ] "I approve the fused architecture."
- [ ] "I authorize Phase 6 implementation to begin."
- [ ] "I confirm all 23 unified decisions are resolved."

---

## 5. ROLLBACK & RECOVERY PROCEDURES

| Trigger | Procedure | Time |
|---------|-----------|------|
| Phase 1-5 failure | `git reset --hard PEU-AUTHORITATIVE-v1.0` | < 5 min |
| Phase 6 failure (pre-deploy) | `git reset --hard PEU-PHASE5-COMPLETE` | < 5 min |
| Phase 6 failure (post-deploy) | Systemd stop; `git reset --hard PEU-PHASE5-COMPLETE`; redeploy | < 30 min |
| Hardware failure | Spare ARM64; cloud ARM64 fallback | < 2 hours |

---

## 6. FINAL RECOMMENDATION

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

**RECONSTRUCTION RECOMMENDATION COMPLETE** — Single unified strategy, all technical claims evidence-backed, all scope boundaries enforced, explicit Founder decision gates at every phase transition.

*Prepared by: Nemotron 3 Ultra 550B A55B (ULTRA)*  
*Date: 2026-12-03*  
*Authority: Founder retains sole final authority*  
*File: `/root/FlowStation-CommandCenter/repos/AI-FlowStation/reports/LAYER_RECONSTRUCTION_RECOMMENDATION.md`*