# W3_IMPLEMENTATION_DEPENDENCY_AND_RECOVERY_PLAN.md
## Implementation Dependency & Recovery Plan — Window 3

**Mission**: W3-SE-ARCH-001 — Sovereign PEU Reconstruction & Sector Enforcement Architecture
**Document ID**: W3-IDRP-001
**Classification**: Founder-Authorized Architecture Investigation
**Authority**: Founder — Sole Final Architectural Decision-Maker
**Date**: 2026-12-04
**Status**: PROPOSED — Awaiting Founder Approval
**Classification**: FOUNDER EYES ONLY

---

## 1. PLAN PURPOSE

This plan defines the implementation dependency graph, critical path, and phased recovery sequence to restore Sovereign PEU authority chain and implement Sector Enforcement architecture. Based on evidence from 39 cross-referenced investigation reports.

**Guiding Principle**: D1 C++ `main` branch is the authoritative architecture. All recovery builds from this foundation.

---

## 2. DEPENDENCY GRAPH

### 2.1 Core Authority Chain Dependencies

```
┌─────────────────────────────────────────────────────────────────────────────┐
                         CORE AUTHORITY CHAIN (D1 C++ main)
└─────────────────────────────────────────────────────────────────────────────┘

SCRAMBLE BOOT (Verified) ← Hardware entropy, boot keys
       │
       ▼
PREDATOR GATE (Verified) ← HMAC-SHA256, replay protection, strike/burn
       │
       ▼
TOKEN ENGINE (Critical: PLACEHOLDER) ← HMAC-SHA256, FLEX 2-factor, UNDISPUTED 6-comp
       │
       ▼
ERM (Verified) ← Warrant/GL store, linear validation
       │
       ▼
LAWGIC / ROOM 2 (Critical: weak checks) ← 3FA, Warrant, GL, Threat L1-L5, Justice log
       │
       ▼
GREEN LIGHT TRIGGER (Critical: War Mode bypass) ← Broadcast, validation, Buzzkill callback
       │
       ▼
BUZZKILL (Verified: ERM-gated) ← 7 modes, SIT escalation, Judge reporting
       │
       ▼
FORCE SECURE (PROPOSED) ← Zap engine, Tank Token, Sector 4/5 integration
```

### 2.2 Room Integration Dependencies

```
DAEMON MAIN LOOP
       │
       ├─▶ SCRAMBLE BOOT (wired) ✅
       ├─▶ PREDATOR GATE (wired) ✅
       ├─▶ TOKEN ENGINE (wired, PLACEHOLDER) ⚠️
       ├─▶ ERM BRIDGE (wired, MOCK FALLBACK) ⚠️
       ├─▶ JUDGE BRIDGE (built, NOT WIRED) ❌
       ├─▶ AUTH FLOW (built, CALLBACKS UNWIRED) ❌
       ├─▶ GREEN LIGHT TRIGGER (wired, WAR BYPASS) ⚠️
       ├─▶ BUZZKILL (wired) ✅
       │
       ├─▶ ROOM 0 APEX (compiled, NOT LINKED) ❌
       ├─▶ ROOM 1 3FA (compiled, NOT LINKED) ❌
       ├─▶ ROOM 2 LAWGIC (wired via ERM/GLT) ⚠️
       ├─▶ ROOM 3 RETRIBUTION (archived, NOT LINKED) ❌
       ├─▶ ROOM 4 AIZONE (compiled, NOT LINKED) ❌
       └─▶ ROOM 5 SIT (compiled, NOT LINKED) ❌
```

### 2.3 Cross-Division Dependencies

```
D1 (Sovereign_PEU) ← AUTHORITATIVE FOUNDATION
       │
       ├─▶ D2 (Sovereign_FC_FLOWStation) ← C++ PredatorGate OK, Python BurnerGate BROKEN
       │       └─▶ Depends on: D1 PredatorGate C API
       │
       ├─▶ D3 (Triage_Monitus-) ← ProofEngine OK, ExecutorNode XOR mismatch
       │       └─▶ Depends on: D1 ERM, LawGic verdicts, 8CV
       │
       ├─▶ D4 (FC_FLOW-) ← 90% STUBS, ERM stub breaks Censor
       │       └─▶ Depends on: D1 ERM, Buzzkill, PredatorGate
       │
       └─▶ D5 (AI-FlowStation) ← ALL ADAPTERS STUB
               └─▶ Depends on: D1, D2, D3, D4 adapters
```

---

## 3. CRITICAL PATH ANALYSIS

### 3.1 Critical Path (Must Complete First)

```
CP-1: Wire JudgeBridge in daemon main loop
  └─▶ CP-2: Remove ERMBridge mock fallback
        └─▶ CP-3: Fix LawGic Green Light issuance (evidence validation)
              └─▶ CP-4: Fix LawGic 3FA validation (cryptographic)
                    └─▶ CP-5: Fix GreenLightTrigger War Mode bypass
                          └─▶ CP-6: Remove TokenEngine PLACEHOLDER fallback
                                └─▶ CP-7: Fix socket permissions (0666→0600)
                                      └─▶ CP-8: Rotate Python Judge SECRET_KEY
                                            └─▶ CP-9: Remove Python Judge TEST_MODE
                                                  └─▶ CP-10: Add Rooms 0,1,3,4,5 to CMakeLists
                                                        └─▶ CP-11: Wire AuthFlow callbacks
```

**Critical Path Duration**: ~80 hours (2 weeks, 1 engineer)

### 3.2 Secondary Paths (Parallel After CP-1)

| Path | Dependencies | Duration | Parallel |
|------|--------------|----------|----------|
| **SP-1: D4 Enforcement Activation** | CP-1, CP-2, CP-3 | 40 hours | After CP-3 |
| **SP-2: Sector 4 Restoration** | CP-10 (Room 4) | 32 hours | After CP-10 |
| **SP-3: Sector 5 Restoration** | CP-10 (Room 5) | 40 hours | After CP-10 |
| **SP-3: Cross-Division Adapters** | CP-1 through CP-11 | 48 hours | After CP-11 |
| **SP-4: Force Secure Implementation** | CP-1 through CP-11 | 80 hours | After CP-11 |

---

## 4. PHASED RECOVERY PLAN

### 4.1 Phase 1: D1 Authority Restoration (Week 1-2) — **CRITICAL PATH**

**Goal**: Restore complete, cryptographically sound authority chain in D1 daemon

| Task | ID | Owner | Hours | Dependencies | Acceptance Criteria |
|------|----|-------|-------|--------------|---------------------|
| Add Rooms 0,1,3,4,5 to daemon CMakeLists | P1-01 | Build Eng | 4 | None | All 6 rooms compile & link |
| Wire JudgeBridge in daemon main loop | P1-02 | Core Eng | 8 | P1-01 | JudgeBridge called per message |
| Remove ERMBridge mock fallback | P1-03 | Core Eng | 4 | None | ERM down = fail-closed |
| Fix LawGic `issue_green_light()` evidence validation | P1-04 | Security | 8 | P1-02 | ERM score ≥ 0.75 required |
| Fix LawGic `validate_3fa()` cryptographic | P1-05 | Security | 8 | P1-02 | Returns HMAC receipt |
| Fix LawGic `process_room3_override()` HMAC | P1-06 | Security | 4 | P1-05 | Validates auth_token HMAC |
| Fix LawGic `handle_room_fall()` 3FA validation | P1-07 | Security | 4 | P1-05 | Actual 3FA check |
| Fix Justice Log HMAC-SHA256 | P1-08 | Security | 4 | P1-05 | `std::hash` → HMAC |
| Fix GreenLightTrigger War Mode bypass | P1-09 | Security | 8 | P1-03 | War Mode = enhanced Zaps only |
| Remove TokenEngine PLACEHOLDER fallback | P1-10 | Security | 2 | None | Requires env var, fails if missing |
| Fix socket permissions (0666→0600) | P1-11 | Security | 2 | None | Judge/ERM sockets 0600 |
| Rotate Python Judge SECRET_KEY | P1-12 | Security | 2 | P1-11 | New key deployed, old revoked |
| Remove Python Judge TEST_MODE | P1-13 | Security | 2 | P1-12 | Env var ignored, HMAC enforced |
| Wire AuthFlow callbacks for Rooms 1,3,4,5 | P1-14 | Core Eng | 8 | P1-01 | 3FA flow completes end-to-end |
| Add replay protection (nonce stores) | P1-15 | Security | 16 | P1-02 | All token/GL/warrant validation |
| Implement key rotation API | P1-16 | Security | 16 | P1-10 | Rotate master secrets |

**Phase 1 Total**: ~100 hours | **Critical Path**: ~80 hours

### 4.2 Phase 2: D4 Enforcement Activation (Week 2-3)

**Goal**: Activate D4 enforcement components with real ERM integration

| Task | ID | Owner | Hours | Dependencies | Acceptance Criteria |
|------|----|-------|-------|--------------|---------------------|
| Remove ERM stub from D4 CMake | P2-01 | Build Eng | 2 | P1-03 | `erm_stub` not in build |
| Add all 9 D4 components to CMakeLists | P2-02 | Build Eng | 4 | P2-01 | All components compile |
| Wire D4 Censor to real ERM | P2-03 | Integration | 8 | P1-03, P2-02 | Censor validates via ERM |
| Wire D4 BurnerBridge to BurnerIPC socket | P2-04 | Integration | 8 | P2-02 | IPC communication functional |
| Activate CrossBolt (verified) | P2-05 | Integration | 4 | P2-02 | CrossBolt functional |
| Activate SlingshotValidator | P2-06 | Integration | 8 | P2-02 | Validation functional |
| Activate BlackSeal | P2-07 | Integration | 8 | P2-02 | Sealing functional |
| Activate React | P2-08 | Integration | 8 | P2-02 | Reaction functional |
| Activate Reflex | P2-09 | Integration | 8 | P2-02 | Reflex functional |
| Activate Monitus | P2-10 | Integration | 8 | P2-02, D3 | Monitus integration |
| D4 Integration Testing | P2-11 | QA | 16 | P2-03 through P2-10 | All components pass |

**Phase 2 Total**: ~84 hours

### 4.3 Phase 3: Sector 4 & 5 Restoration (Week 3-4)

**Goal**: Restore Sector 4 (Interceptor) and Sector 5 (SIT) with full integration

#### 3.1 Sector 4 (Room 4 / AiZone)

| Task | ID | Owner | Hours | Dependencies | Acceptance Criteria |
|------|----|-------|-------|--------------|---------------------|
| Restore Room 4 from archive | P3-01 | Core Eng | 8 | P1-01 | Room 4 compiles & links |
| Wire Room 4 UnixRelay socket | P3-02 | Core Eng | 4 | P3-01 | Socket `/var/run/sovereign/room4.sock` |
| Implement Threat Locator core | P3-03 | Core Eng | 16 | P3-01 | Network flow analysis functional |
| Implement Zone Monitor | P3-04 | Core Eng | 16 | P3-01 | Zone threat classification |
| Implement Tank Token Manager | P3-05 | Core Eng | 24 | P1-04, P1-05 | Request lifecycle functional |
| Implement Interception Coordinator | P3-06 | Core Eng | 16 | P3-05 | Force Secure Zap tasking |
| Sector 4 Integration Testing | P3-07 | QA | 16 | P3-01 through P3-06 | All Sector 4 functions pass |

#### 3.2 Sector 5 (Room 5 / SIT)

| Task | ID | Owner | Hours | Dependencies | Acceptance Criteria |
|------|----|-------|-------|--------------|---------------------|
| Restore Room 5 from archive | P3-08 | Core Eng | 8 | P1-01 | Room 5 compiles & links |
| Wire Room 5 UnixRelay socket | P3-09 | Core Eng | 4 | P3-08 | Socket `/var/run/sovereign/room5.sock` |
| Restore Honeypot Deployment | P3-10 | Core Eng | 16 | P3-08 | Isolated deployment functional |
| Restore Active Drop Operations | P3-11 | Core Eng | 16 | P3-08 | Controlled delivery functional |
| Restore Commander Authorization | P3-12 | Security | 8 | P1-05 | 3FA + Operator approval |
| Implement Bounty Mission Protocol | P3-13 | Core Eng | 24 | P3-12 | Full protocol with restrictions |
| Implement Wanted Mission Protocol | P3-14 | Core Eng | 16 | P3-12 | Full protocol with restrictions |
| Implement Deception Engine | P3-15 | Core Eng | 24 | P3-10 | Safety bounds enforced |
| Implement AAR Generation | P3-16 | Core Eng | 8 | P3-13, P3-14 | Evidence-based AARs |
| Sector 5 Integration Testing | P3-17 | QA | 16 | P3-08 through P3-16 | All Sector 5 functions pass |

**Phase 3 Total**: ~200 hours (Sector 4: 90h, Sector 5: 110h) | **Parallelizable**

### 4.4 Phase 4: Cross-Division Adapters (Week 4)

**Goal**: Implement real adapters for D5 (AI-FlowStation) to connect all divisions

| Task | ID | Owner | Hours | Dependencies | Acceptance Criteria |
|------|----|-------|-------|--------------|---------------------|
| Implement PEU Adapter (D5→D1) | P4-01 | Integration | 16 | P1-11, P1-14 | D5 ↔ D1 communication |
| Implement FC_FLOW Adapter (D5→D4) | P4-02 | Integration | 16 | P2-11 | D5 ↔ D4 communication |
| Implement Triage Adapter (D5→D3) | P4-03 | Integration | 16 | D3 ready | D5 ↔ D3 communication |
| Implement Native AI Provider (llama.cpp) | P4-04 | AI Eng | 24 | P4-01 | Local LLM integration |
| D5 Integration Testing | P4-05 | QA | 16 | P4-01 through P4-04 | All adapters functional |

**Phase 4 Total**: ~88 hours

### 4.5 Phase 5: Force Secure Implementation (Week 4-6)

**Goal**: Implement Force Secure as Buzzkill replacement

| Task | ID | Owner | Hours | Dependencies | Acceptance Criteria |
|------|----|-------|-------|--------------|---------------------|
| Implement Force Secure Core Engine | P5-01 | Engine Team | 24 | P1-11 | Compiles, unit tests pass |
| Implement Zap Engine (6 types) | P5-02 | Engine Team | 32 | P5-01 | All Zap types functional |
| Implement Authorization Gate | P5-03 | Security | 24 | P1-04, P1-05 | GL+Warrant+Tank+Operator validation |
| Port Buzzkill Enforcement Logic | P5-04 | Engine Team | 16 | P5-02 | Behavior parity verified |
| Implement Zap Scoping | P5-05 | Engine Team | 16 | P5-02 | Global/Sector/Zone/Target/Token |
| Implement Zap TTL & Rollback | P5-06 | Engine Team | 16 | P5-02 | TTL enforcement, rollback functional |
| Implement Structured Zap Logging | P5-07 | Security | 16 | P5-02 | Evidence-backed audit trail |
| Parallel Run: Buzzkill + Force Secure | P5-08 | Ops | 24 | P5-07 | Zero divergence |
| Gradual Traffic Shift | P5-09 | Ops | 16 | P5-08 | Zero regression |
| Buzzkill Deprecation | P5-10 | Engine | 8 | P5-09 | Zero Buzzkill executions |

**Phase 5 Total**: ~168 hours

### 4.6 Phase 6: Hardening (Week 6+)

**Goal**: Production hardening, chaos testing, security audit

| Task | ID | Owner | Hours | Dependencies | Acceptance Criteria |
|------|----|-------|-------|--------------|---------------------|
| Fix D3 ExecutorNode XOR→HMAC | P6-01 | Security | 16 | D3 ready | HMAC-SHA256 verification |
| Fix D3 CrossoverNode timing | P6-02 | Core Eng | 16 | D3 ready | Full implementation |
| Distributed Tracing Integration | P6-03 | Observability | 24 | All phases | Trace propagation |
| Chaos Testing | P6-04 | QA | 40 | All phases | Zero data loss |
| Security Audit | P6-05 | Security | 40 | All phases | Zero critical findings |
| Performance Benchmarking | P6-06 | Perf Eng | 16 | All phases | Meet/exceed 222K ops/sec |
| Documentation & Runbooks | P6-07 | Tech Writers | 24 | All phases | Complete ops docs |

**Phase 6 Total**: ~176 hours

---

## 5. RESOURCE REQUIREMENTS

### 5.1 Engineering Team (Minimum)

| Role | Phase 1 | Phase 2 | Phase 3 | Phase 4 | Phase 5 | Phase 6 |
|------|---------|---------|---------|---------|---------|---------|
| **Core Engineer** | 1 (100h) | 1 (40h) | 1 (100h) | 1 (40h) | 1 (80h) | 1 (40h) |
| **Security Engineer** | 1 (60h) | 0 | 0 | 0 | 1 (40h) | 1 (40h) |
| **Integration Engineer** | 0 | 1 (40h) | 0 | 1 (40h) | 0 | 0 |
| **Engine Team (Force Secure)** | 0 | 0 | 0 | 0 | 2 (120h) | 0 |
| **QA Engineer** | 0 | 1 (16h) | 1 (32h) | 1 (16h) | 1 (24h) | 1 (40h) |
| **Observability Engineer** | 0 | 0 | 0 | 0 | 0 | 1 (24h) |
| **Tech Writer** | 0 | 0 | 0 | 0 | 0 | 1 (24h) |

**Total Engineering Hours**: ~816 hours over 6 weeks
**Recommended Team**: 3-4 engineers (2 core, 1 security, 1 integration) + Force Secure team (2)

### 5.2 Infrastructure

| Resource | Specification | Purpose |
|----------|---------------|---------|
| **Build Server** | 32-core, 128GB RAM, NVMe | Parallel builds, testing |
| **Test Cluster** | 6 nodes (1 per room/sector) | Integration testing |
| **Honeypot Lab** | Isolated VLAN, dedicated hardware | Sector 5 honeypot testing |
| **HSM/Key Store** | FIPS 140-2 Level 3 | Key management, rotation |
| **Monitoring Stack** | Prometheus, Grafana, Jaeger | Observability, tracing |

---

## 6. RISK MITIGATION

### 6.1 Technical Risks

| Risk | Probability | Impact | Mitigation |
|------|-------------|--------|------------|
| JudgeBridge integration reveals deeper issues | HIGH | HIGH | Incremental integration, extensive logging |
| ERM mock fallback removal breaks daemon | MEDIUM | HIGH | Feature flag, gradual rollout |
| Room 3/4/5 archive code incompatible | MEDIUM | MEDIUM | Archive inspection before restore |
| Force Secure parity with Buzzkill incomplete | MEDIUM | HIGH | Parallel run, automated comparison |
| Cross-division adapter complexity | HIGH | MEDIUM | Phased implementation, contract tests |

### 6.2 Schedule Risks

| Risk | Probability | Impact | Mitigation |
|------|-------------|--------|------------|
| Phase 1 critical path delays | MEDIUM | CRITICAL | 2-engineer parallel on independent tasks |
| Sector 4/5 archive restoration issues | MEDIUM | HIGH | Pre-phase archive inspection |
| Force Secure scope creep | HIGH | MEDIUM | Strict scope, Founder approval for changes |
| D3/D4 integration complexity | HIGH | MEDIUM | Defer non-critical to Phase 6 |

---

## 7. MILESTONES & DELIVERABLES

| Milestone | Target | Deliverable | Acceptance |
|-----------|--------|-------------|------------|
| **M1: Authority Chain Restored** | End Week 2 | D1 daemon with all 6 rooms, JudgeBridge wired, fail-closed | Integration tests pass |
| **M2: D4 Enforcement Active** | End Week 3 | D4 all 9 components functional, Censor wired to ERM | D4 integration tests pass |
| **M3: Sector 4/5 Operational** | End Week 4 | Sector 4 Tank Tokens, Sector 5 Bounty/Wanted/Honeypots | SE integration tests pass |
| **M4: Cross-Division Connected** | End Week 4 | D5 adapters functional for D1, D2, D3, D4 | D5 integration tests pass |
| **M5: Force Secure Parallel** | End Week 5 | Force Secure shadow mode, zero divergence | Comparison report |
| **M6: Force Secure Production** | End Week 6 | Buzzkill deprecated, Force Secure 100% traffic | Zero regression |
| **M7: Production Ready** | End Week 7 | Security audit clean, chaos testing passed | Audit report, chaos report |

---

## 8. TOTAL EFFORT SUMMARY

| Phase | Hours | Weeks | Engineers |
|-------|-------|-------|-----------|
| Phase 1: D1 Authority | 100 | 2 | 2 |
| Phase 2: D4 Enforcement | 84 | 1 | 2 |
| Phase 3: Sector 4/5 | 200 | 2 | 2-3 |
| Phase 4: Cross-Division | 88 | 1 | 2 |
| Phase 5: Force Secure | 168 | 2 | 3 |
| Phase 6: Hardening | 176 | 2 | 3 |
| **TOTAL** | **816** | **10** | **3-4 core + 2 Force Secure** |

**Minimal Improvement Plan (Phases 1-3 only)**: ~384 hours, 4 weeks, 2-3 engineers
**Full Sector Enforcement (Phases 1-6)**: ~816 hours, 10 weeks, 4-5 engineers

---

## 9. FOUNDER DECISIONS REQUIRED TO START

| Decision | Required For | Options |
|----------|--------------|---------|
| **D1: Architecture Authority** | All phases | D1 C++ `main` = authoritative |
| **D2: Dual-Lock Adoption** | Phase 1 | UNDISPUTED + FLEX (D1 C++) |
| **D3: Branch Archival** | Phase 1 | Archive 4 dangerous branches |
| **D4: Legal Entity** | Phase 1+ | Dual US DE C-Corp + MX S.A. de C.V. |
| **D5: IP Protection** | Phase 1+ | 3 provisional patents |
| **D6: Budget Approval** | All phases | $28K + 816 engineering hours |
| **D7: Hardware Procurement** | Phase 1 | Dell Precision 7960 + RTX A5000 |
| **D8: Cloud Credits** | Phase 1+ | Pursue 7+ programs |
| **D9: Pilot Outreach** | Phase 6+ | 5 Tier-1 partners |

---

## 10. EVIDENCE INDEX

| Evidence | Source | Commit | Verified |
|----------|--------|--------|----------|
| Daemon CMakeLists | `src/daemon/CMakeLists.txt` | `6957962b` | ✅ |
| Sovereign Daemon | `src/daemon/sovereign_daemon.cpp` | `6957962b` | ✅ |
| JudgeBridge | `src/auth/judge_bridge.cpp` | `6957962b` | ✅ |
| ERMBridge | `src/integration/erm_bridge.cpp` | `6957962b` | ✅ |
| AuthFlow | `src/auth/auth_flow.cpp` | `6957962b` | ✅ |
| GreenLightTrigger | `src/integration/green_light_trigger.cpp` | `6957962b` | ✅ |
| LawGic Room Core | `src/rooms/room2_lawgic/room_core.cpp` | `6957962b` | ✅ |
| Room 4 Archive | `archive/room_core_reference/` | `6957962b` | ✅ |
| Room 5 Archive | `archive/room_core_reference/` | `6957962b` | ✅ |
| Buzzkill | `src/burners/buzzkill.cpp` | `6957962b` | ✅ |
| Master Assessment | `MASTER_INTELLIGENCE_ASSESSMENT_W3.md` | N/A | ✅ |

---

**Document Complete**: W3_IMPLEMENTATION_DEPENDENCY_AND_RECOVERY_PLAN.md
**Classification**: FOUNDER EYES ONLY
**Status**: PROPOSED — Awaiting Founder Approval
**Authority**: Founder — Sole Final Architectural Decision-Maker