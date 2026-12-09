# W4_P1_002_W3_CAH_DEPENDENCY_GRAPH.md
## Central Arbitrator Hub — Dependency Graph

**Mission**: W4-P1-002-W3-CAH-RECON — Central Arbitrator Hub Reconnaissance & Correction  
**Document ID**: W4-P1-002-W3-CAH-DEP-001  
**Classification**: Founder-Authorized Read-Only Reconnaissance  
**Authority**: Founder — Sole Final Architectural Decision-Maker  
**Date**: 2026-12-06  
**Status**: COMPLETE — Gate A Dependency Graph  
**Classification**: FOUNDER EYES ONLY

---

## 1. DEPENDENCY GRAPH PURPOSE

This document maps all dependencies required for the Central Arbitrator Hub (CAH) to function as an authority coordinator. Each dependency is traced to its source component, with verification status and blocker relationships documented.

---

## 2. AUTHORITY CHAIN DEPENDENCY GRAPH

### 2.1 Core Authority Chain (D1 Sovereign_PEU)

```
Operator
    │
    ▼
Room 2 LawGic ──┐
                │
                ▼
         GreenLightTrigger
                │
                ▼
         ERMBridge
                │
                ▼
         Buzzkill (enforcement)
                │
                ▼
         ERM (evidence store)
```

**Dependency Chain Verification:**

| Link | Component A → Component B | Status | Blocker |
|------|---------------------------|--------|---------|
| D1-01 | Operator → LawGic | CONFIRMED | None (governance.py) |
| D1-02 | LawGic → GreenLightTrigger | CONFIRMED | BLOCKER-007 (War Mode bypass) |
| D1-03 | LawGic → ERMBridge | CONFIRMED | BLOCKER-002 (mock fallback) |
| D1-04 | LawGic → Buzzkill | INDIRECT | Via GreenLightTrigger |
| D1-05 | LawGic → JudgeBridge | NOT WIRED | BLOCKER-003 |
| D1-06 | LawGic → AuthFlow | NOT WIRED | BLOCKER-004 |
| D1-07 | ERMBridge → Python ERM | CONFIRMED | BLOCKER-002 (mock fallback) |
| D1-08 | JudgeBridge → Python Judge | NOT WIRED | BLOCKER-003 |
| D1-09 | Buzzkill → ERM | CONFIRMED | BLOCKER-002 (mock fallback) |
| D1-10 | Buzzkill → PredatorGate | CONFIRMED | BLOCKER-001 (PLACEHOLDER) |

### 2.2 Cross-Division Dependency Graph

```
D5 CAH ← D1 Sovereign_PEU (LawGic, ERM, Buzzkill, PredatorGate, TokenEngine)
       ↓
D5 CAH ← D3 Triage_Monitus (MonitusProofEngine, CrossoverNode, ExecutorNode)
       ↓
D5 CAH → D4 FC_FLOW (Censor, CrossBolt, REFLEX - stubs/broken)
       ↓
D5 CAH ← D5 AI-FlowStation (Division Registry, Governance, Flow Server, adapters)
```

### 2.3 Dependency Status Matrix

| Dependency | Source | Target | Status | Blocker | Resolution |
|------------|--------|--------|--------|---------|------------|
| D1 LawGic | D1 Sovereign_PEU | D5 CAH | NOT_IMPLEMENTED | BLOCKER-005, 006 | Fix LawGic crypto |
| D1 JudgeBridge | D1 Sovereign_PEU | D5 CAH | NOT_WIRED | BLOCKER-003 | Wire in daemon |
| D1 ERMBridge | D1 Sovereign_PEU | D5 CAH | FAIL_OPEN | BLOCKER-002 | Remove mock fallback |
| D3 MonitusProofEngine | D3 Triage_Monitus | D5 CAH | NOT_CONNECTED | None | Build adapter |
| D3 ExecutorNode | D3 Triage_Monitus | D5 CAH | CRYPTO_BROKEN | BLOCKER-011 | Fix XOR→HMAC |
| D4 Censor | D4 FC_FLOW | D5 CAH | NON_FUNCTIONAL | BLOCKER-013, 014 | Wire real ERM |
| D4 CrossBolt | D4 FC_FLOW | D5 CAH | NOT_CONNECTED | None | Build adapter |
| D5 PEU Adapter | D5 AI-FlowStation | D1 Sovereign_PEU | STUB | BLOCKER-015 | Implement adapter |
| D5 Triage Adapter | D5 AI-FlowStation | D3 Triage_Monitus | STUB | BLOCKER-016 | Implement adapter |
| D5 FC_FLOW Adapter | D5 AI-FlowStation | D4 FC_FLOW | STUB | BLOCKER-017 | Implement adapter |

---

## 3. DEPENDENCY RESOLUTION ORDER

### Phase 1: Foundation (Must complete first)

| Dependency | Blocker | Effort | Prerequisite |
|------------|---------|--------|--------------|
| TokenEngine PLACEHOLDER fix | BLOCKER-001 | 1 hour | None |
| ERMBridge mock removal | BLOCKER-002 | 1 hour | None |
| JudgeBridge wiring | BLOCKER-003 | 2 hours | None |
| AuthFlow callbacks wiring | BLOCKER-004 | 2 hours | None |
| LawGic 3FA crypto fix | BLOCKER-005 | 1 week | JudgeBridge wiring |
| LawGic GL signature fix | BLOCKER-006 | 1 week | LawGic 3FA fix |
| GreenLightTrigger War Mode fix | BLOCKER-007 | 1 week | LawGic GL fix |
| Python Judge TEST_MODE removal | BLOCKER-008 | 1 week | None |
| Python Judge key rotation | BLOCKER-009 | 1 week | TEST_MODE removal |
| Python socket permissions | BLOCKER-010 | 1 hour | None |
| D3 ExecutorNode XOR→HMAC | BLOCKER-011 | 1 week | None |
| D3 CrossoverNode HMAC | BLOCKER-012 | 1 week | ExecutorNode fix |
| D4 ERM stub removal | BLOCKER-013 | 1 week | None |
| D4 Censor ERM wiring | BLOCKER-014 | 1 week | D4 ERM stub removal |

### Phase 2: Cross-Division Adapters (Requires Phase 1)

| Dependency | Blocker | Effort | Prerequisite |
|------------|---------|--------|--------------|
| D5 PEU Adapter | BLOCKER-015 | 2-3 weeks | D1 fixes complete |
| D5 Triage Adapter | BLOCKER-016 | 2-3 weeks | D3 fixes complete |
| D5 FC_FLOW Adapter | BLOCKER-017 | 2-3 weeks | D4 fixes complete |

---

## 4. PARALLELIZATION OPPORTUNITIES

| Independent Work Stream | Dependencies | Estimated Effort |
|------------------------|--------------|------------------|
| D1 Core fixes (TokenEngine, ERMBridge, JudgeBridge, AuthFlow) | None | 1 week |
| D1 LawGic crypto fixes (3FA, GL signature) | JudgeBridge wiring | 2 weeks |
| D1 Python Judge fixes (TEST_MODE, key, sockets) | None | 1 week |
| D3 ExecutorNode/CrossoverNode fixes | None | 1 week |
| D4 ERM stub removal/Censor wiring | None | 1 week |

**Total Phase 1 Effort**: ~2-3 weeks, 1-2 engineers working in parallel

---

## 5. CRITICAL PATH

```
TokenEngine PLACEHOLDER fix
    │
    ▼
ERMBridge mock removal
    │
    ▼
JudgeBridge wiring
    │
    ▼
LawGic 3FA crypto fix
    │
    ▼
LawGic GL signature fix
    │
    ▼
GreenLightTrigger War Mode fix
    │
    ▼
Python Judge fixes (TEST_MODE, key, sockets)
    │
    ▼
D3 ExecutorNode/CrossoverNode fixes
    │
    ▼
D4 ERM stub removal / Censor wiring
    │
    ▼
D5 PEU/Triage/FC_FLOW Adapters
```

**Critical Path Duration**: ~4-5 weeks, 1-2 engineers

---

## 6. PARALLELIZATION OPPORTUNITIES

| Work Stream | Dependencies | Engineers Required | Estimated Time |
|-------------|--------------|-------------------|----------------|
| D1 Core Infrastructure (TokenEngine, ERMBridge, JudgeBridge, AuthFlow) | None | 1 | 1 week |
| D1 LawGic Crypto (3FA, GL signature) | JudgeBridge wiring | 1 | 1-2 weeks |
| D1 Python Judge (TEST_MODE, key, sockets) | None | 1 | 1 week |
| D3 ExecutorNode/CrossoverNode | None | 1 | 1 week |
| D4 ERM Stub/Censor | None | 1 | 1 week |

**Total Parallel Effort**: ~2 weeks, 4-5 engineers

---

## 7. DEPENDENCY RISK ASSESSMENT

| Risk | Likelihood | Impact | Mitigation |
|------|------------|--------|------------|
| D1 fixes reveal deeper issues | High | High | Incremental integration, extensive logging |
| ERM mock removal breaks daemon | Medium | High | Feature flag, gradual rollout |
| Room 3/4/5 archive incompatibility | Medium | Medium | Archive inspection before restore |
| Force Secure parity incomplete | Medium | High | Parallel run, automated comparison |
| Cross-division adapter complexity | High | Medium | Phased implementation, contract tests |

---

## 8. CONCLUSION

**Dependency Graph Status**: All 17 blockers mapped to dependency graph. Critical path identified: TokenEngine → ERMBridge → JudgeBridge → LawGic → GreenLightTrigger → Python Judge → D3/D4 fixes → D5 adapters.

**Critical Path Duration**: ~4-5 weeks, 1-2 engineers (can be parallelized to 2 weeks with 4-5 engineers).

**Blocking Factor**: All CAH integration depends on D1 critical blocker resolution. No CAH adapter can function until D1 authority chain is repaired.

---

**Document Complete**: W4_P1_002_W3_CAH_DEPENDENCY_GRAPH.md  
**Classification**: FOUNDER EYES ONLY  
**Status**: COMPLETE — Gate A Dependency Graph  
**Authority**: Founder — Sole Final Decision-Maker