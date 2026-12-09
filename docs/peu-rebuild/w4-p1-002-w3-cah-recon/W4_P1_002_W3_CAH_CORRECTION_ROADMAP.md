# W4_P1_002_W3_CAH_CORRECTION_ROADMAP.md
## Central Arbitrator Hub — Correction Roadmap

**Mission**: W4-P1-002-W3-CAH-RECON — Central Arbitrator Hub Reconnaissance & Correction  
**Document ID**: W4-P1-002-W3-CAH-ROADMAP-001  
**Classification**: Founder-Authorized Read-Only Reconnaissance  
**Authority**: Founder — Sole Final Architectural Decision-Maker  
**Date**: 2026-12-06  
**Status**: COMPLETE — Gate B Correction Roadmap  
**Classification**: FOUNDER EYES ONLY

---

## 1. ROADMAP PURPOSE

This document defines the correction roadmap for all 17 verified blockers. It defines the order of work, dependencies, effort estimates, and acceptance criteria for each correction. No implementation shall begin until the Founder authorizes each blocker resolution.

---

## 2. CORRECTION ROADMAP

### Phase 1: D1 Authority Restoration (Weeks 1-2)

| # | Blocker | Component | Effort | Dependencies | Deliverable |
|---|---------|-----------|--------|--------------|-------------|
| 1 | BLOCKER-001 | TokenEngine PLACEHOLDER | 1 hour | None | `daemon.cpp` requires env var; fails closed if missing |
| 2 | BLOCKER-002 | ERMBridge mock fallback | 1 hour | None | `erm_bridge.cpp` returns `passed:false` on failure |
| 3 | BLOCKER-003 | JudgeBridge wiring | 2 hours | None | `sovereign_daemon.cpp` wires JudgeBridge in main loop |
| 4 | BLOCKER-004 | AuthFlow callbacks | 2 hours | None | `auth_flow.cpp` wires callbacks for Rooms 1,3,4,5 |
| 5 | BLOCKER-005 | LawGic 3FA crypto | 1 week | BLOCKER-003 | `room_core.cpp` implements HMAC validation |
| 6 | BLOCKER-006 | LawGic GL signature | 1 week | BLOCKER-005 | `room_core.cpp` adds HMAC signature to GL |
| 7 | BLOCKER-007 | GLTrigger War Mode | 1 week | BLOCKER-006 | `green_light_trigger.cpp` removes bypass |
| 8 | BLOCKER-008 | Python Judge TEST_MODE | 1 week | None | `judge_server.py` removes TEST_MODE |
| 9 | BLOCKER-009 | Python Judge key rotation | 1 week | BLOCKER-008 | `judge_server.py` requires env var |
| 10 | BLOCKER-010 | Python socket perms | 1 hour | None | `judge_server.py`, `erm_server.py` fix 0666→0600 |

**Phase 1 Total**: ~2-3 weeks, 1-2 engineers

### Phase 2: D3/D4 Crypto Fixes (Weeks 2-3)

| # | Blocker | Component | Effort | Dependencies | Deliverable |
|---|---------|-----------|--------|--------------|-------------|
| 11 | BLOCKER-011 | D3 ExecutorNode XOR→HMAC | 1 week | None | `executor_node.cpp` uses HMAC-SHA256 |
| 12 | BLOCKER-012 | D3 CrossoverNode HMAC | 1 week | BLOCKER-011 | `crossover_node.cpp` adds HMAC verification |
| 13 | BLOCKER-013 | D4 ERM stub removal | 1 week | None | `erm_stub.hpp` removed; real ERM wired |
| 14 | BLOCKER-014 | D4 Censor ERM wiring | 1 week | BLOCKER-013 | `censor.cpp` wired to real ERM |

**Phase 2 Total**: ~2 weeks, 1-2 engineers

### Phase 3: D5 Adapters (Weeks 3-5)

| # | Blocker | Component | Effort | Dependencies | Deliverable |
|---|---------|-----------|--------|--------------|-------------|
| 15 | BLOCKER-015 | D5 PEU Adapter | 2-3 weeks | D1 fixes complete | `peu_adapter.cpp` real D1 integration |
| 16 | BLOCKER-016 | D5 Triage Adapter | 2-3 weeks | D3 fixes complete | `triage_adapter.cpp` real D3 integration |
| 16 | BLOCKER-017 | D5 FC_FLOW Adapter | 2-3 weeks | D4 fixes complete | `fc_flow_adapter.cpp` real D4 integration |

**Phase 3 Total**: ~3-4 weeks, 1-2 engineers

---

## 3. CRITICAL PATH

```
TokenEngine PLACEHOLDER fix (BLOCKER-001, 1 hr)
    │
    ▼
ERMBridge mock removal (BLOCKER-002, 1 hr)
    │
    ▼
JudgeBridge wiring (BLOCKER-003, 2 hrs)
    │
    ▼
AuthFlow callbacks wiring (BLOCKER-004, 2 hrs)
    │
    ▼
LawGic 3FA crypto fix (BLOCKER-005, 1 week)
    │
    ▼
LawGic GL signature fix (BLOCKER-006, 1 week)
    │
    ▼
GreenLightTrigger War Mode fix (BLOCKER-007, 1 week)
    │
    ▼
Python Judge fixes (BLOCKER-008, 009, 010, 1 week)
    │
    ▼
D3 ExecutorNode/CrossoverNode fixes (BLOCKER-011, 012, 1 week)
    │
    ▼
D4 ERM stub removal/Censor wiring (BLOCKER-013, 014, 1 week)
    │
    ▼
D5 PEU/Triage/FC_FLOW Adapters (BLOCKER-015, 016, 017, 2-3 weeks)
```

**Critical Path Duration**: ~4-5 weeks, 1-2 engineers (parallelizable to 2 weeks with 4-5 engineers)

---

## 4. PARALLELIZATION OPPORTUNITIES

| Work Stream | Dependencies | Engineers | Estimated Time |
|-------------|--------------|-----------|----------------|
| D1 Core Infrastructure (BLOCKER-001 through 004) | None | 1 | 1 week |
| D1 LawGic Crypto (BLOCKER-005, 006) | BLOCKER-003 | 1 | 1-2 weeks |
| D1 Python Judge (BLOCKER-008, 009, 010) | None | 1 | 1 week |
| D3 ExecutorNode/CrossoverNode (BLOCKER-011, 012) | None | 1 | 1 week |
| D4 ERM Stub/Censor (BLOCKER-013, 014) | None | 1 | 1 week |

**Parallel Execution**: 2 weeks, 4-5 engineers

---

## 5. ACCEPTANCE CRITERIA PER BLOCKER

| Blocker | Acceptance Criteria | Verification Method |
|---------|--------------------|---------------------|
| BLOCKER-001 | `master_secret` requires env var; fails closed if missing | Unit test: `TEST_MODE=1` denied; missing env var denied |
| BLOCKER-002 | ERM unreachable returns `passed:false` | Unit test: connection failure → `passed:false` |
| BLOCKER-003 | JudgeBridge created and called in daemon main loop | Integration test: daemon calls JudgeBridge |
| BLOCKER-004 | AuthFlow callbacks registered for Rooms 1,3,4,5 | Integration test: 3FA flow completes through daemon |
| BLOCKER-005 | `validate_3fa()` uses HMAC verification | Unit test: boolean-only rejected; HMAC required |
| BLOCKER-006 | `issue_green_light()` signs with HMAC-SHA256 | Unit test: unsigned GL rejected |
| BLOCKER-007 | War Mode does not bypass validation | Unit test: `war_mode=true` still requires valid GL |
| BLOCKER-008 | `SOVEREIGN_TEST_MODE=1` does not bypass crypto | Unit test: TEST_MODE=1 still requires HMAC |
| BLOCKER-009 | `SECRET_KEY` required from env var; fails if missing | Unit test: missing env var → daemon refuses to start |
| BLOCKER-010 | Socket permissions 0600 | Unit test: socket permissions verified |
| BLOCKER-011 | `validate_proof_signature()` uses HMAC-SHA256 | Unit test: XOR verification rejected; HMAC required |
| BLOCKER-012 | `validate_tank_token()` uses HMAC-SHA256 | Unit test: XOR verification rejected |
| BLOCKER-013 | `erm_stub.hpp` removed; real ERM wired | Integration test: ERM returns real scores |
| BLOCKER-014 | Censor wired to real ERM | Integration test: Censor uses real ERM responses |
| BLOCKER-015 | PEU Adapter connects to D1 LawGic, ERMBridge, JudgeBridge | Integration test: D1 calls succeed through adapter |
| BLOCKER-016 | Triage Adapter connects to D3 MonitusProofEngine, ExecutorNode | Integration test: D3 calls succeed through adapter |
| BLOCKER-017 | FC_FLOW Adapter connects to D4 Censor, CrossBolt | Integration test: D4 calls succeed through adapter |

---

## 4. RISK ASSESSMENT

| Risk | Likelihood | Impact | Mitigation |
|------|------------|--------|------------|
| D1 fixes reveal deeper issues | High | High | Incremental integration; extensive logging |
| ERM mock removal breaks daemon | Medium | High | Feature flag; gradual rollout |
| Room 3/4/5 archive incompatibility | Medium | Medium | Archive inspection before restore |
| Force Secure parity incomplete | Medium | High | Parallel run; automated comparison |
| Cross-division adapter complexity | High | Medium | Phased implementation, contract tests |

---

## 5. FOUNDER DECISIONS REQUIRED

| Decision ID | Decision | Status |
|-------------|----------|--------|
| FD-W3-01 through FD-W3-12 | All 12 architectural decisions | PENDING |

---

**Document Complete**: W4_P1_002_W3_CAH_CORRECTION_ROADMAP.md  
**Classification**: FOUNDER EYES ONLY  
**Status**: COMPLETE — Gate B Correction Roadmap  
**Authority**: Founder — Sole Final Decision-Maker