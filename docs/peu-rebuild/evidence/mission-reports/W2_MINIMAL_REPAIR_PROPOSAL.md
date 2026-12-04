# W2_MINIMAL_REPAIR_PROPOSAL.md
## Smallest Safe Repair — Prerequisites, Dependencies, Risks, Acceptance Criteria

**Mission**: ULTRA Window 2 — Central Arbitrator Hub Investigation  
**Date**: 2026-12-03  
**Classification**: FOUNDER-LEVEL INTELLIGENCE  
**Authority**: Founder retains final authority  

---

## EXECUTIVE SUMMARY

This proposal defines the **smallest safe repair** that restores the intended Central Arbitrator Hub architecture. The repair is organized in **4 phases** over **12 weeks** with explicit gates, dependencies, and rollback plans.

**Core Philosophy**: *Preserve the proven; replace the broken; wire the disconnected; recover the valuable.*

---

## 1. REPAIR STRATEGY: OPTION C — PRESERVE + ADD MISSING RELAYS

**Selected Option**: **C. Preserve the existing arbitration authority and add missing relay interfaces.**

**Rationale**: 
- Sovereign_PEU main branch has the **strongest complete implementation** (LawGic, Room 0, GreenLightTrigger, ErmBridge, Buzzkill, PredatorGate, EightCV, ScrambleBoot)
- FC_FLOW- has **zero functional enforcement** — all STUBs
- Triage_Monitus has **critical XOR bug** but strong proof generation
- AI-FlowStation has **cleanest authority model** (Governance)
- **Minimal repair** = Fix critical bugs + wire missing relays + recover historical capabilities

**Rejected Options**:
- A. Reconnect existing Central Hub — FC_FLOW- has no hub to reconnect
- B. Restore historical implementation — No single historical version is complete
- D. Reconcile through compatibility layer — Adds complexity without fixing root causes
- E. Build new component — Unnecessary; strongest components exist

---

## 2. REPAIR PHASES

### PHASE 0: CRITICAL SECURITY FIXES (Week 1-2) — **GATE 0 REQUIRED**

| # | Fix | Location | Effort | Dependencies | Rollback |
|---|-----|----------|--------|--------------|----------|
| **0.1** | Remove Judge Server TEST_MODE bypass | `judge_server.py:26,150-153` | 4 hrs | None | Revert commit |
| **0.2** | Replace hardcoded Judge SECRET_KEY | `judge_server.py:23` | 8 hrs | Key rotation design | Revert commit |
| **0.3** | Fix socket permissions (0666→0600) | `judge_server.py:47`, `erm_server.py:51` | 1 hr | None | Revert commit |
| **0.4** | Fix Judge Server timing attack | `judge_server.py:156` | 2 hrs | None | Revert commit |
| **0.5** | Replace ExecutorNode XOR with HMAC | `executor_node.cpp:80-82` | 16 hrs | MonitusProofEngine HMAC verified | Revert commit |
| **0.6** | Implement FC_FLOW- ERM (replace STUB) | `erm_stub.hpp` → real impl | 80 hrs | Copy from Sovereign_PEU ERM | Feature flag |
| **0.7** | Fix Judge Server constant-time compare | `judge_server.py:156` | 2 hrs | None | Revert commit |

**Gate 0 Criteria**: All Phase 0 fixes verified; test suites passing (116/117 tests); no regressions.

---

### PHASE 1: MISSING RELAY INTEGRATION (Week 3-6)

| # | Integration | Source → Target | Effort | Dependencies | Rollback |
|---|-------------|-----------------|--------|--------------|----------|
| **1.1** | Mesh Socket → 8CV Tick | `mesh_socket.hpp` → `eight_cv.cpp tick()` | 80 hrs | Phase 0 complete | Feature flag |
| **1.2** | HKDF for Key Derivation | `mesh_socket.hpp` HKDF → TokenEngine, Judge, ERM | 40 hrs | Phase 0 complete | Feature flag |
| **1.3** | Transfer Tokens | Recover from `feature/rebrand`/`mesh/socket-layer` → TokenEngine | 80 hrs | 1.2 complete | Feature flag |
| **1.4** | Wire CrossBolt/Reflex/React/Blackseal | FC_FLOW- primitives → Censor pipeline | 80 hrs | Phase 0.6 (ERM) | Feature flag |
| **1.5** | Implement FC_FLOW- Sectors S0-S6 | Headers → implementations | 120 hrs | 1.4 complete | Feature flag |
| **1.6** | Integrate Decoy Adapter | Recover from `feature/rebrand` → Mesh Socket | 40 hrs | 1.1 complete | Feature flag |
| **1.7** | C++ Judge Implementation | New C++ Judge in LawGic/CAH | 120 hrs | Phase 0.1-0.4 | Feature flag |
| **1.8** | C++ ERM Server | New C++ ERM in CAH | 80 hrs | Phase 0 complete | Feature flag |

---

### PHASE 2: ARCHITECTURAL CONSOLIDATION (Week 7-10)

| # | Consolidation | Decision | Preserved | Replaced |
|---|---------------|----------|-----------|----------|
| **2.1** | LawGic vs Censor vs Governance | **Federated**: Governance for authority; LawGic for enforcement; Censor rebuilt | All three | None |
| **2.2** | EightCV vs Eight_Core_Velocity | **Preserve Sovereign_PEU EightCV** | Sovereign_PEU | FC_FLOW- |
| **2.3** | ERM vs MonitusCore | **Federated**: ERM for enforcement; MonitusCore for proof gen | Both | None |
| **2.4** | Buzzkill vs Censor | **Preserve Buzzkill**; Rebuild Censor with real deps | Buzzkill | Censor (rebuild) |
| **2.5** | PredatorGate vs TokenFlow | **Preserve PredatorGate**; TokenFlow as wrapper | PredatorGate | TokenFlow STUB |
| **2.6** | Dual Lock | **Fix ExecutorNode** → HMAC; Adopt MonitusProofEngine | MonitusProofEngine | ExecutorNode XOR |
| **2.7** | Judge Server | **C++ Implementation** (replace Python) | New C++ | Python (legacy) |
| **2.8** | Mesh Transport | **Integrate AEAD/NonceStore** into 8CV | Sovereign_PEU mesh_socket | None |

---

### PHASE 3: HISTORICAL CAPABILITY RECOVERY (Week 11-12)

| # | Recovery | Source Branch | Effort | Value |
|---|----------|---------------|--------|-------|
| **3.1** | HKDF Key Derivation | `feature/rebrand` + `mesh/socket-layer` | 40 hrs | Standardized derivation |
| **3.2** | Transfer Token Signing | `feature/rebrand` + `mesh/socket-layer` | 80 hrs | Cross-room delegation |
| **3.3** | Decoy Adapter | `feature/rebrand` | 40 hrs | Intrusion detection |
| **3.4** | FDA 2026 Compliance | Triage_Monitus- history | 80 hrs | Audit/SBOM/CVD |
| **3.5** | Modular Burner Architecture | `refactor/modularize-burners` | 80 hrs | Cleaner burner abstraction |
| **3.6** | Predator Gate Python Bridge | `refactor/modularize-burners` | 80 hrs | Language interop |
| **3.7** | Sovereign Tune Script | `mesh/socket-layer` | 16 hrs | Mesh runtime tuning |

---

## 3. DEPENDENCY GRAPH

```
PHASE 0 (Critical Fixes)
    │
    ├── 0.1 TEST_MODE removal
    ├── 0.2 Hardcoded key removal
    ├── 0.3 Socket permissions
    ├── 0.4 Timing attack fix
    ├── 0.5 ExecutorNode XOR→HMAC  ◄── Requires MonitusProofEngine HMAC verified
    ├── 0.6 FC_FLOW- ERM impl      ◄── Requires Sovereign_PEU ERM as reference
    └── 0.7 Judge constant-time
            │
            ▼
PHASE 1 (Integration)
    │
    ├── 1.1 Mesh Socket → 8CV        ◄── Requires Phase 0 complete
    ├── 1.2 HKDF adoption            ◄── Requires 0.2, 0.5
    ├── 1.3 Transfer Tokens          ◄── Requires 1.2
    ├── 1.4 CrossBolt wiring         ◄── Requires 0.6 (ERM), 0.7
    ├── 1.5 FC_FLOW- Sectors         ◄── Requires 1.4
    ├── 1.6 Decoy Adapter            ◄── Requires 1.1
    ├── 1.7 C++ Judge                ◄── Requires 0.1-0.4, 0.7
    └── 1.8 C++ ERM Server           ◄── Requires Phase 0
            │
            ▼
PHASE 2 (Consolidation)
    │
    ├── 2.1 Federated Authority
    ├── 2.2 EightCV preservation
    ├── 2.3 Federated ERM/Monitus
    ├── 2.4 Buzzkill preservation + Censor rebuild
    ├── 2.5 PredatorGate preservation
    ├── 2.6 Dual Lock fix
    ├── 2.7 C++ Judge
    └── 2.8 Mesh Transport
            │
            ▼
PHASE 3 (Recovery)
    │
    ├── 3.1 HKDF
    ├── 3.2 Transfer Tokens
    ├── 3.3 Decoy Adapter
    ├── 3.4 FDA Compliance
    ├── 3.5 Modular Burners
    ├── 3.6 Python Bridge
    └── 3.7 Tune Script
```

---

## 4. RISK ASSESSMENT & MITIGATION

| Risk | Likelihood | Impact | Mitigation |
|------|------------|--------|------------|
| **Phase 0 fixes break existing tests** | Medium | High | Run full test suite after each fix; maintain test baseline |
| **Mesh integration breaks 8CV timing** | Medium | High | Benchmark before/after; graceful degradation if tick > 270ms |
| **C++ Judge introduces new bugs** | Medium | High | Incremental replacement; run parallel with Python for 2 weeks |
| **FC_FLOW- ERM implementation incomplete** | High | Critical | Implement incrementally; test Censor at each step |
| **ExecutorNode HMAC breaks Triage tests** | Medium | High | Update `test_dual_crypto.cpp` to test HMAC vs HMAC |
| **Mesh integration breaks 8CV timing** | Medium | High | Benchmark before/after; graceful degradation |
| **C++ Judge introduces new bugs** | Medium | High | Incremental replacement; run parallel with Python |
| **FC_FLOW- ERM implementation incomplete** | High | Critical | Implement incrementally; test Censor at each step |
| **Historical capability recovery conflicts** | Low | Medium | Isolate recovery branches; merge via PR review |
| **Key rotation breaks existing tokens** | Medium | High | Blue-green rotation; backward compatibility window |

---

## 5. ACCEPTANCE CRITERIA PER PHASE

### Phase 0 Acceptance (Gate 1)
- [ ] All 7 Phase 0 fixes implemented and verified
- [ ] Full test suite passing (116/117 tests minimum)
- [ ] No TEST_MODE bypass possible
- [ ] Judge Server uses rotated keys (not hardcoded)
- [ ] Socket permissions 0600
- [ ] Judge Server uses `hmac.compare_digest()`
- [ ] ExecutorNode verifies HMAC-SHA256 (not XOR)
- [ ] FC_FLOW- ERM implements warrant/GL management
- [ ] Judge Server constant-time comparison verified

### Phase 1 Acceptance (Gate 2)
- [ ] Mesh socket send/receive integrated in 8CV tick
- [ ] HKDF used for all key derivation (TokenEngine, Judge, ERM)
- [ ] Transfer tokens functional for cross-room delegation
- [ ] CrossBolt/Reflex/React/Blackseal wired into Censor
- [ ] FC_FLOW- Sectors S0-S6 functional (boot/shutdown/is_live + sector logic)
- [ ] Decoy adapter integrated in mesh socket layer
- [ ] C++ Judge operational (replaces Python Judge)
- [ ] C++ ERM Server operational (replaces Python ERM)

### Phase 2 Acceptance (Gate 3)
- [ ] Federated authority model documented and implemented
- [ ] EightCV preserved; Eight_Core_Velocity deprecated
- [ ] ERM (enforcement) + MonitusCore (proof) federated
- [ ] Buzzkill preserved; Censor rebuilt with real dependencies
- [ ] PredatorGate preserved; TokenFlow as wrapper
- [ ] ExecutorNode uses HMAC-SHA256 (MonitusProofEngine compatible)
- [ ] C++ Judge replaces Python Judge completely
- [ ] Mesh AEAD/NonceStore/HKDF integrated in 8CV tick

### Phase 3 Acceptance (Gate 4)
- [ ] HKDF adopted as universal key derivation
- [ ] Transfer tokens functional for cross-room delegation
- [ ] Decoy adapter deployed in mesh for intrusion detection
- [ ] FDA 2026 compliance features adopted (audit logging, SBOM, CVD)
- [ ] Modular burner architecture adopted
- [ ] Predator Gate Python bridge functional
- [ ] Sovereign Tune Script available for mesh tuning

### Final Acceptance (Gate 4)
- [ ] All Phase 0-3 criteria met
- [ ] Full test suite passing (>95% coverage on critical paths)
- [ ] Zero critical vulnerabilities
- [ ] Key rotation + HSM operational
- [ ] Operator override limit (max 2) enforced
- [ ] Justice log HMAC-SHA256 tamper-evident
- [ ] Cross-system nonce synchronization operational
- [ ] Founder sign-off on production readiness

---

## 6. ROLLBACK PLANS

| Phase | Rollback Trigger | Rollback Action | Time to Rollback |
|-------|------------------|-----------------|------------------|
| **Phase 0** | Test suite failure > 5% | `git revert` Phase 0 commits; restart Python services | < 1 hour |
| **Phase 1.1** | 8CV tick > 300ms | Disable mesh socket in 8CV; revert `eight_cv.cpp` | < 30 min |
| **Phase 1.2** | Key derivation failures | Disable HKDF; revert to previous derivation | < 30 min |
| **Phase 1.7** | C++ Judge bugs | Re-enable Python Judge; disable C++ Judge | < 1 hour |
| **Phase 2.4** | Censor regressions | Revert to Buzzkill-only; disable Censor | < 1 hour |
| **Phase 2.7** | C++ Judge production issues | Full revert to Python Judge | < 1 hour |
| **Any Phase** | Critical security regression | Full `git revert` to last known good tag | < 2 hours |

---

## 7. RESOURCE REQUIREMENTS

| Role | Phase 0 | Phase 1 | Phase 2 | Phase 3 | Total |
|------|---------|---------|---------|---------|-------|
| **C++ Engineer** | 1 | 2 | 2 | 1 | 6 engineer-weeks |
| **Python Engineer** | 1 | 1 | 1 | 0 | 2 engineer-weeks |
| **Security Engineer** | 1 | 0.5 | 0.5 | 0.5 | 2.5 engineer-weeks |
| **Test Engineer** | 1 | 1 | 1 | 1 | 4 engineer-weeks |
| **Total** | **4** | **4.5** | **4.5** | **2.5** | **15.5 engineer-weeks** |

---

## 8. TESTING STRATEGY

| Test Layer | Phase 0 | Phase 1 | Phase 2 | Phase 3 |
|------------|---------|---------|---------|---------|
| **Unit Tests** | All existing + new for fixes | + Mesh socket, HKDF, Transfer | + C++ Judge, C++ ERM | + HKDF, Transfer, Decoy |
| **Integration Tests** | Judge Server, ExecutorNode | 8CV+Mesh, Transfer tokens | C++ Judge+LawGic, Censor | Decoy, FDA compliance |
| **Security Tests** | TEST_MODE bypass, timing, sockets | Mesh crypto, key rotation | C++ Judge auth, key rotation | FDA audit, key rotation |
| **Performance Tests** | Benchmarks baseline | 8CV tick + mesh latency | C++ Judge latency | Mesh tuning, FDA benchmarks |
| **Regression Tests** | Full suite (116/117) | Full suite + new | Full suite + new | Full suite + new |

---

## 9. DOCUMENTATION DELIVERABLES

| Document | Phase | Owner |
|----------|-------|-------|
| Phase 0 Fix Summary | 0 | Security Engineer |
| Mesh Integration Design Doc | 1 | C++ Engineer |
| HKDF Adoption Guide | 1 | Security Engineer |
| Transfer Token Protocol Spec | 1 | C++ Engineer |
| C++ Judge API Spec | 1 | C++ Engineer |
| C++ ERM Server API Spec | 1 | C++ Engineer |
| Federated Authority Architecture Doc | 2 | Lead Architect |
| Dual Lock Fix Verification Report | 2 | Security Engineer |
| FDA Compliance Adoption Report | 3 | Compliance Engineer |
| Final Acceptance Test Report | 4 | Test Engineer |
| **Final Architecture Decision Record** | **4** | **Lead Architect** |

---

## 10. GO/NO-GO GATES

| Gate | Phase | Criteria | Authority |
|------|-------|----------|-----------|
| **Gate 0** | Pre-Phase 0 | Founder approves budget, resources, timeline | **Founder** |
| **Gate 1** | End Phase 0 | All Phase 0 acceptance criteria met | **Founder** |
| **Gate 2** | End Phase 1 | All Phase 1 acceptance criteria met | **Founder** |
| **Gate 3** | End Phase 2 | All Phase 2 acceptance criteria met | **Founder** |
| **Gate 4** | End Phase 3 | All Phase 3 acceptance criteria met | **Founder** |
| **Gate 5** | Production Ready | All Phase 0-3 criteria + Founder sign-off | **Founder** |

---

## 10. FINAL RECOMMENDATION

**Proceed with Option C (Preserve + Add Missing Relays) in 4 phases over 12 weeks.**

**Immediate Next Step**: **Founder Gate 0 approval** to begin Phase 0 Critical Fixes.

**Most Critical Single Action**: **Remove Judge Server TEST_MODE bypass** — eliminates the most severe production vulnerability.

**Longest Pole**: **FC_FLOW- ERM Implementation + Sector Implementations** — 3-4 weeks for real implementation to unblock Censor.

**Highest Value Recovery**: **Mesh Socket AEAD/NonceStore Integration** — enables secure inter-division communication for first time.

---

**Report Complete**: W2_MINIMAL_REPAIR_PROPOSAL.md  
**Classification**: FOUNDER-LEVEL INTELLIGENCE  
**Status**: ✅ COMPLETE — Minimal repair proposal with phases, dependencies, risks, acceptance criteria  
**Next**: W2_FOUNDER_DECISION_REQUEST.md