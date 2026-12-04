# W2_FOUNDER_DECISION_REQUEST.md
## Decisions Requiring Founder Approval

**Mission**: ULTRA Window 2 — Central Arbitrator Hub Investigation  
**Date**: 2026-12-03  
**Classification**: FOUNDER-LEVEL INTELLIGENCE  
**Authority**: Founder retains final authority  

---

## EXECUTIVE SUMMARY

This document presents **15 decisions requiring explicit Founder approval** before any implementation, repair, or architectural change can proceed. Each decision includes the context, options, recommendation, and impact.

**No implementation, merge, cherry-pick, deletion, or external action is authorized without explicit Founder approval for each decision below.**

---

## DECISIONS REQUIRING FOUNDER APPROVAL

---

### DECISION 1: AUTHORIZE PHASE 0 CRITICAL FIXES
**Context**: 12 critical vulnerabilities/blockers identified (TEST_MODE bypass, hardcoded keys, socket permissions, XOR mismatch, ERM STUB, etc.)

| Option | Description | Impact |
|--------|-------------|--------|
| **APPROVE** (Recommended) | Authorize Phase 0 fixes (Week 1-2) per W2_MINIMAL_REPAIR_PROPOSAL | Eliminates 12 critical vulnerabilities; unblocks all subsequent phases |
| **PARTIAL** | Approve only security fixes (0.1-0.4, 0.7); defer 0.5 (ExecutorNode) and 0.6 (ERM) | Leaves critical enforcement broken; Triage orders rejected; FC_FLOW- non-functional |
| **DEFER** | Delay all fixes pending further review | All critical vulnerabilities remain in production |

**Recommendation**: **APPROVE** — 12 critical issues block all progress; security fixes are non-negotiable.

**Founder Decision**: ☐ APPROVE / ☐ PARTIAL / ☐ DEFER

---

### DECISION 2: REPAIR STRATEGY SELECTION
**Context**: Four repair strategies identified; must choose one before Phase 1.

| Option | Description | Pros | Cons |
|--------|-------------|------|------|
| **C. PRESERVE + ADD MISSING** (Recommended) | Keep strongest implementations (LawGic, Room 0, Buzzkill, etc.); fix bugs; wire missing relays | Lowest risk; preserves proven code; incremental | Requires careful wiring |
| **A. RECONNECT EXISTING HUB** | Attempt to make FC_FLOW- Censor functional | Uses Division 4 investment | FC_FLOW- has no functional hub; all STUBs |
| **B. RESTORE HISTORICAL** | Revert to older complete implementation | Clean slate | No single historical version complete |
| **D. COMPATIBILITY LAYER** | Build abstraction over all divisions | Unified interface | Adds complexity; doesn't fix root causes |
| **E. BUILD NEW** | New Central Hub from scratch | Clean architecture | 6-12 months; discards proven code |

**Recommendation**: **OPTION C** — Lowest risk, preserves 90% of proven code, 12-week timeline.

**Founder Decision**: ☐ C / ☐ A / ☐ B / ☐ D / ☐ E

---

### DECISION 3: ARCHITECTURAL AUTHORITY MODEL
**Context**: Two strong authority models exist — must choose primary or federate.

| Option | Description | Impact |
|--------|-------------|--------|
| **FEDERATED** (Recommended) | AI-FlowStation Governance for authority model (cleanest); LawGic for enforcement; Room 0 for Apex | Preserves both strengths; clear boundaries |
| **LAWGIC PRIMARY** | LawGic as sole authority (Room 2 = Judge, Room 0 = Apex only) | Simpler; loses Governance's clean hierarchy |
| **GOVERNANCE PRIMARY** | AI-FlowStation Governance as sole authority model | Cleanest model; loses LawGic enforcement integration |

**Recommendation**: **FEDERATED** — Governance for authority model (Rank 5 Operator, GL workflow); LawGic for enforcement engine (warrants, GL, 3FA, threat scoring).

**Founder Decision**: ☐ FEDERATED / ☐ LAWGIC PRIMARY / ☐ GOVERNANCE PRIMARY

---

### DECISION 4: C++ JUDGE IMPLEMENTATION
**Context**: Python Judge Server has critical vulnerabilities (TEST_MODE, hardcoded key, chmod 0666, timing attack). Must replace with C++.

| Option | Description | Timeline | Risk |
|--------|-------------|----------|------|
| **C++ REPLACEMENT** (Recommended) | Implement C++ Judge in LawGic/CAH; retire Python Judge | 3 weeks (Phase 1.7) | Medium — new code |
| **PYTHON HARDENING** | Fix TEST_MODE, rotate key, chmod 0600, constant-time compare; keep Python | 1 week | Low — but Python remains |
| **HYBRID** | C++ Judge for production; Python for development/testing | 4 weeks | High — dual maintenance |

**Recommendation**: **C++ REPLACEMENT** — Eliminates Python dependency for core arbitration; enables full C++ mesh.

**Founder Decision**: ☐ C++ REPLACEMENT / ☐ PYTHON HARDENING / ☐ HYBRID

---

### DECISION 4b: KEY ROTATION & HSM INTEGRATION
**Context**: All systems use hardcoded keys (Judge Server, ERM Server, MonitusProofEngine). No rotation, no HSM.

| Option | Description | Effort | Security Gain |
|--------|-------------|--------|---------------|
| **FULL ROTATION + HSM** (Recommended) | Key rotation schedule + HSM for master secrets | 3 weeks (Phase 4.1) | Maximum |
| **ROTATION ONLY** | Software key rotation without HSM | 1 week | High |
| **NO CHANGE** | Keep hardcoded keys | 0 | None |

**Recommendation**: **FULL ROTATION + HSM** — Required for production; hardcoded keys are critical vulnerability.

**Founder Decision**: ☐ FULL ROTATION + HSM / ☐ ROTATION ONLY / ☐ NO CHANGE

---

### DECISION 5: FC_FLOW- ENFORCEMENT STRATEGY
**Context**: FC_FLOW- Censor depends on ERM STUB + 3 other STUBs — completely non-functional.

| Option | Description | Timeline | Result |
|--------|-------------|----------|--------|
| **REBUILD CENSOR** (Recommended) | Implement real ERM, TokenFlow, FuelFlow, GateStats; wire CrossBolt/Reflex/React/Blackseal | 4 weeks (Phase 0.6 + 1.4 + 1.5) | Functional Division 4 enforcement |
| **DEPRECATE FC_FLOW-** | Use Sovereign_PEU Buzzkill only; FC_FLOW- for primitives only | 1 week | Division 4 enforcement lost |
| **MINIMAL CENSOR** | Only wire ERM + TokenFlow; defer CrossBolt/etc. | 2 weeks | Partial enforcement |

**Recommendation**: **REBUILD CENSOR** — Division 4 represents significant investment; CrossBolt/Reflex/React/Blackseal are valuable primitives.

**Founder Decision**: ☐ REBUILD CENSOR / ☐ DEPRECATE FC_FLOW- / ☐ MINIMAL CENSOR

---

### DECISION 6: EXECUTOR NODE XOR → HMAC FIX
**Context**: Triage_Monitus ExecutorNode uses XOR verification but MonitusProofEngine generates HMAC-SHA256 proofs — all orders rejected.

| Option | Description | Risk |
|--------|-------------|------|
| **REPLACE XOR WITH HMAC** (Recommended) | Implement HMAC-SHA256 verification matching MonitusProofEngine | Low — direct fix |
| **CHANGE PROOF ENGINE TO XOR** | Modify MonitusProofEngine to generate XOR-compatible proofs | High — breaks crypto |
| **DUAL VERIFICATION** | Support both XOR and HMAC | Medium — complexity |

**Recommendation**: **REPLACE XOR WITH HMAC** — Only correct fix; MonitusProofEngine HMAC is cryptographically sound.

**Founder Decision**: ☐ REPLACE XOR WITH HMAC / ☐ CHANGE PROOF ENGINE / ☐ DUAL

---

### DECISION 7: MESH SOCKET INTEGRATION INTO 8CV
**Context**: `mesh_socket.hpp` has AEAD/NonceStore/HKDF/priority dispatcher but not integrated into 8CV tick pipeline.

| Option | Description | Timeline | Impact |
|--------|-------------|----------|--------|
| **INTEGRATE INTO 8CV TICK** (Recommended) | Add mesh socket send/receive to `eight_cv.cpp tick()` | 2 weeks (Phase 1.1) | Live mesh comms |
| **DEFER** | Keep mesh socket as library only | 0 | No live mesh comms |
| **SEPARATE MESH DAEMON** | Separate process for mesh transport | 4 weeks | Complex |

**Recommendation**: **INTEGRATE INTO 8CV TICK** — Enables live mesh communication; 270ms tick supports it.

**Founder Decision**: ☐ INTEGRATE / ☐ DEFER / ☐ SEPARATE DAEMON

---

### DECISION 8: HISTORICAL CAPABILITY RECOVERY SCOPE
**Context**: 23 historical capabilities identified in inactive branches; must prioritize.

| Priority | Capability | Source | Effort | Recommendation |
|----------|------------|--------|--------|----------------|
| **P1** | HKDF Key Derivation | `feature/rebrand` + `mesh/socket-layer` | 40 hrs | **RECOVER** — universal derivation |
| **P1** | Transfer Token Signing | `feature/rebrand` + `mesh/socket-layer` | 80 hrs | **RECOVER** — cross-room delegation |
| **P1** | Decoy Adapter | `feature/rebrand` | 40 hrs | **RECOVER** — intrusion detection |
| **P2** | FDA 2026 Compliance | Triage_Monitus- history | 80 hrs | **RECOVER** — audit/SBOM/CVD |
| **P2** | Modular Burner Architecture | `refactor/modularize-burners` | 80 hrs | **EVALUATE** — if cleaner |
| **P2** | Predator Gate Python Bridge | `refactor/modularize-burners` | 80 hrs | **DEFER** — if mesh integration done |
| **P3** | Sovereign Tune Script | `mesh/socket-layer` | 16 hrs | **RECOVER** — mesh tuning |

**Recommendation**: **RECOVER P1 items (HKDF, Transfer Tokens, Decoy); EVALUATE P2; RECOVER P3**

**Founder Decision**: ☐ APPROVE PRIORITY LIST / ☐ MODIFY PRIORITIES

---

### DECISION 9: KEY ROTATION & HSM SCOPE
**Context**: All master secrets hardcoded; no rotation; no HSM.

| Scope | Systems | Timeline | Cost |
|-------|---------|----------|------|
| **FULL** (Recommended) | Judge Server, ERM Server, MonitusProofEngine, TokenEngine, all mesh keys | 3 weeks (Phase 4.1) | HSM hardware + dev time |
| **CORE ONLY** | Judge Server, ERM Server, MonitusProofEngine only | 2 weeks | Lower |
| **JUDGE ONLY** | Judge Server only (highest risk) | 1 week | Minimal |

**Recommendation**: **FULL** — All master secrets need rotation; HSM required for production.

**Founder Decision**: ☐ FULL / ☐ CORE ONLY / ☐ JUDGE ONLY

---

### DECISION 10: OPERATOR OVERRIDE LIMIT ENFORCEMENT
**Context**: Documented "max 2 overrides" in `room_core.h` line 164 but not implemented.

| Option | Description | Effort |
|--------|-------------|--------|
| **ENFORCE LIMIT** (Recommended) | Implement override counter in LawGic/Room 0; enforce max 2 | 1 week |
| **DOCUMENT ONLY** | Keep as documentation; no enforcement | 0 |
| **CONFIGURABLE LIMIT** | Make limit configurable via config | 1 week |

**Recommendation**: **ENFORCE LIMIT** — Documented security control must be implemented.

**Founder Decision**: ☐ ENFORCE / ☐ DOCUMENT ONLY / ☐ CONFIGURABLE

---

### DECISION 11: DIVISION 4 ROOM FOUNDATION RESTORATION
**Context**: Division 4 replaced 6-room foundation with 7 sector STUBs — no AV/TURF/AV OUT.

| Option | Description | Timeline | Result |
|--------|-------------|----------|--------|
| **FULL RESTORATION** (Recommended) | Implement FCFlowCore per room (AV IN/TURF/AV OUT/Predator) + sector duties overlay | 4 weeks (Phase 1.5) | Division 4 functional |
| **SECTOR-ONLY** | Keep STUB sectors; implement minimal room logic | 2 weeks | Partial |
| **DEPRECATE DIV 4** | Use Sovereign_PEU for enforcement; FC_FLOW- for primitives only | 0 | Division 4 lost |

**Recommendation**: **FULL RESTORATION** — Division 4 has valuable primitives (CrossBolt, Reflex, etc.) that need room foundation.

**Founder Decision**: ☐ FULL RESTORATION / ☐ SECTOR-ONLY / ☐ DEPRECATE

---

### DECISION 12: C++ ERM SERVER IMPLEMENTATION
**Context**: Python ERM Server has no auth, chmod 0666, hardcoded weights. Need C++ replacement.

| Option | Description | Timeline |
|--------|-------------|----------|
| **C++ ERM SERVER** (Recommended) | Implement C++ ERM in CAH; retire Python ERM | 2 weeks (Phase 1.8) |
| **HARDEN PYTHON** | Add auth, chmod 0600, config weights; keep Python | 1 week |
| **BOTH** | C++ for production; Python for dev | 3 weeks |

**Recommendation**: **C++ ERM SERVER** — Removes Python dependency for evidence scoring.

**Founder Decision**: ☐ C++ ERM SERVER / ☐ HARDEN PYTHON / ☐ BOTH

---

### DECISION 13: TEST DUAL CRYPTO CORRECTION
**Context**: `test_dual_crypto.cpp` passes but likely validates XOR vs XOR (not HMAC vs HMAC).

| Option | Description | Effort |
|--------|-------------|--------|
| **REWRITE TEST** (Recommended) | Rewrite to validate HMAC generation + HMAC verification | 2 days |
| **KEEP AS-IS** | Document that test validates wrong behavior | 0 |
| **DELETE TEST** | Remove misleading test | 1 day |

**Recommendation**: **REWRITE TEST** — False confidence is dangerous; test must validate correct behavior.

**Founder Decision**: ☐ REWRITE / ☐ KEEP / ☐ DELETE

---

### DECISION 14: BRANCH MERGE STRATEGY
**Context**: Valuable work in inactive branches not merged to main.

| Branch | Capabilities | Recommendation |
|--------|--------------|----------------|
| `mesh/socket-layer` | Mesh socket tests, examples, AEAD/NonceStore tests | **MERGE TESTS/EXAMPLES** |
| `feature/rebrand` | HKDF, Transfer Tokens, Decoy Adapter | **CHERRY-PICK CAPABILITIES** |
| `refactor/modularize-burners` | Modular burners, Python bridge | **EVALUATE FIRST** |
| `organize-files` | File organization | **ALREADY MERGED** |
| `layout-improvements-20260720` | Old layout changes | **IGNORE** |

**Recommendation**: **MERGE mesh/socket-layer tests; CHERRY-PICK feature/rebrand capabilities; EVALUATE refactor/modularize-burners**

**Founder Decision**: ☐ APPROVE STRATEGY / ☐ MODIFY

---

### DECISION 15: RESOURCE AUTHORIZATION & TIMELINE
**Context**: 15.5 engineer-weeks over 12 weeks; requires team allocation.

| Resource | Phase 0 | Phase 1 | Phase 2 | Phase 3 | Total |
|----------|---------|---------|---------|---------|-------|
| C++ Engineer | 1 | 2 | 2 | 1 | 6 eng-weeks |
| Python Engineer | 1 | 1 | 1 | 0 | 2 eng-weeks |
| Security Engineer | 1 | 0.5 | 0.5 | 0.5 | 2.5 eng-weeks |
| Test Engineer | 1 | 1 | 1 | 1 | 4 eng-weeks |
| **Total** | **4** | **4.5** | **4.5** | **2.5** | **15.5 eng-weeks** |

**Timeline**: 12 weeks (Phase 0: 2w, Phase 1: 4w, Phase 2: 4w, Phase 3: 2w)

**Founder Decision**: ☐ AUTHORIZE RESOURCES & TIMELINE / ☐ REDUCE SCOPE / ☐ EXTEND TIMELINE

---

## SUMMARY OF DECISIONS REQUIRING APPROVAL

| # | Decision | Recommendation | Urgency |
|-----|----------|----------------|---------|
| 1 | Phase 0 Critical Fixes | **APPROVE** | **IMMEDIATE** |
| 2 | Repair Strategy | **OPTION C** | **IMMEDIATE** |
| 3 | Authority Model | **FEDERATED** | **IMMEDIATE** |
| 4 | C++ Judge | **C++ REPLACEMENT** | **GATE 1** |
| 4b | Key Rotation + HSM | **FULL** | **GATE 1** |
| 5 | FC_FLOW- Censor | **REBUILD** | **GATE 1** |
| 6 | ExecutorNode XOR→HMAC | **REPLACE** | **PHASE 0** |
| 7 | Mesh Socket Integration | **INTEGRATE** | **PHASE 1** |
| 8 | Historical Recovery Scope | **APPROVE P1 LIST** | **PHASE 1** |
| 9 | Key Rotation Scope | **FULL** | **PHASE 1** |
| 10 | Operator Override Limit | **ENFORCE** | **PHASE 2** |
| 11 | Division 4 Restoration | **FULL** | **PHASE 1** |
| 11 | C++ ERM Server | **C++ REPLACEMENT** | **PHASE 1** |
| 13 | Test Dual Crypto Rewrite | **REWRITE** | **PHASE 0** |
| 14 | Branch Merge Strategy | **APPROVE** | **PHASE 1** |
| 15 | Resources & Timeline | **AUTHORIZE** | **IMMEDIATE** |

---

## FOUNDER SIGNATURE BLOCK

**I, [FOUNDER NAME], have reviewed all 15 decisions and provide the following authorization:**

| Decision | Approved (✓) | Modified (✓) | Denied (✓) | Notes |
|----------|--------------|--------------|------------|-------|
| 1. Phase 0 Critical Fixes | | | | |
| 2. Repair Strategy | | | | |
| 3. Authority Model | | | | |
| 4. C++ Judge | | | | |
| 4b. Key Rotation + HSM | | | | |
| 5. FC_FLOW- Censor | | | | |
| 6. ExecutorNode Fix | | | | |
| 7. Mesh Integration | | | | |
| 8. Historical Recovery | | | | |
| 9. Key Rotation Scope | | | | |
| 10. Override Limit | | | | |
| 11. Div 4 Restoration | | | | |
| 12. C++ ERM Server | | | | |
| 13. Test Rewrite | | | | |
| 14. Branch Strategy | | | | |
| 15. Resources & Timeline | | | | |

**Founder Signature**: _______________ **Date**: _______________

---

**Document**: W2_FOUNDER_DECISION_REQUEST.md  
**Version**: 1.0  
**Date**: 2026-12-03  
**Classification**: FOUNDER-LEVEL INTELLIGENCE  
**Status**: ✅ COMPLETE — All 15 decisions documented awaiting Founder approval