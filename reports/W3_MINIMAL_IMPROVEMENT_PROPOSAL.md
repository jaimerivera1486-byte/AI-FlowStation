# W3_MINIMAL_IMPROVEMENT_PROPOSAL.md
## Minimal Improvement Proposal — Smallest Safe Repair Path

**Mission**: ULTRA WINDOW 3 — Complete Token Inventory, Cryptographic Strength Ranking & Best Implementation Recovery  
**Date**: 2026-12-04  
**Classification**: INDEPENDENT SECURITY INVESTIGATION — READ-ONLY  

---

## EXECUTIVE SUMMARY

This proposal defines the **minimum viable improvements** to transform the current fragmented, vulnerability-ridden token architecture into a functional, secure, cross-division authority system. The approach prioritizes **reusing strongest existing implementations** over building new ones.

**Core Principle**: **"Preserve the strongest existing work. Expose the weakest work. Do not implement anything until the Founder reviews the evidence."**

**Total Estimated Effort**: ~130 hours over 4 weeks (1 engineer)
**Risk Reduction**: Eliminates 12 CRITICAL vulnerabilities, enables cross-division authority

---

## PHASE 1: D1 AUTHORITY RESTORATION (Week 1-2) — **CRITICAL PATH**

### Objective
Restore D1 (Sovereign_PEU) as the **sole authoritative Green Light authority** with all 6 rooms operational and Python Judge HMAC authority connected.

### P0 Fixes (Must Complete First)

| # | Fix | File | Effort | Risk if Deferred |
|-----|-----|------|--------|------------------|
| 1 | **Wire JudgeBridge in daemon main loop** | `src/daemon/sovereign_daemon.cpp` | 2 hrs | Python HMAC authority disconnected |
| 2 | **Remove ERMBridge mock fallback** | `src/integration/erm_bridge.cpp:157` | 30 min | FAIL-OPEN on ERM failure |
| 3 | **Remove Python Judge TEST_MODE** | `python/sovereign/judge_server.py:26,150-153` | 30 min | FAIL-OPEN bypasses ALL crypto |
| 4 | **Rotate Python Judge SECRET_KEY** | `python/sovereign/judge_server.py:23` | 30 min | Hardcoded key in source |
| 5 | **Fix socket permissions (0666→0600)** | `judge_server.py:47`, `erm_server.py:45` | 15 min | Local privilege escalation |
| 6 | **Remove TokenEngine PLACEHOLDER fallback** | `sovereign_daemon.cpp:68` | 15 min | "PLACEHOLDER" master key |
| 7 | **Wire JudgeBridge in daemon main loop** | `sovereign_daemon.cpp:98-200` | 2 hrs | Python HMAC authority disconnected |
| 8 | **Remove ERMBridge mock fallback** | `erm_bridge.cpp:157` | 30 min | FAIL-OPEN on ERM failure |
| 9 | **Wire Rooms 1,3,4,5 in daemon** | `src/daemon/CMakeLists.txt` + `sovereign_daemon.cpp` | 2 hrs | Only Room 2 compiled |
| 10 | **Wire ApexPredator in daemon** | `src/daemon/CMakeLists.txt` + `sovereign_daemon.cpp` | 1 hr | Room 0 SOC missing |

### P1 Fixes (Week 1-2)

| # | Fix | File | Effort | Impact |
|-----|-----|------|--------|--------|
| 11 | **Fix TokenEngine PLACEHOLDER fallback** | `sovereign_daemon.cpp:68` | 15 min | Require env var |
| 12 | **Remove GreenLightTrigger War Mode Bypass** | `green_light_trigger.cpp:142-148` | 2 hrs | War mode bypasses validation |
| 12 | **Add HMAC Verification to GreenLightTrigger** | `green_light_trigger.cpp:120-130` | 3 hrs | No signature verification |
| 13 | **Fix LawGic Placeholder Checks** | `room_core.cpp` (multiple) | 1 week | Boolean-only checks |
| 14 | **Replace std::hash with HMAC-SHA256** | `room_core.cpp:850` | 3 hrs | Justice log tamper-evident |
| 15 | **Wire AuthFlow Callbacks** | `auth_flow.cpp` + daemon | 4 hrs | Enable 3FA flow |
| 16 | **Wire JudgeBridge in Daemon Loop** | `sovereign_daemon.cpp` | 2 hrs | Connect Python HMAC authority |

### Acceptance Criteria (Phase 1 Complete)
- [ ] All 6 rooms compiled in daemon (`CMakeLists.txt`)
- [ ] JudgeBridge called in daemon main loop
- [ ] Python Judge Server: TEST_MODE removed, key rotated, socket 0600
- [ ] ERMBridge mock fallback removed (fail closed)
- [ ] GreenLightTrigger: war mode fixed, sig verify added
- [ ] LawGic placeholder checks → crypto validation
- [ ] Justice log: std::hash → HMAC-SHA256
- [ ] AuthFlow callbacks wired for Rooms 1,3,4,5
- [ ] All 6 rooms operational in daemon
- [ ] Integration tests pass: `test_full_pipeline`

---

## PHASE 2: D4 ENFORCEMENT ACTIVATION (Week 2-3) — **ENABLES D4**

### Objective
Activate D4 (FC_FLOW-) enforcement capabilities by removing stubs and wiring real components.

### P0 Fixes (Week 2-3)

| # | Fix | File | Effort | Impact |
|-----|-----|------|--------|--------|
| 1 | **Remove ERM Stub from D4 CMake** | `FC_FLOW-/core_engine/CMakeLists.txt` | 30 min | Enables Censor |
| 2 | **Add D4 Real Components to CMake** | `core_engine/CMakeLists.txt` | 2 hrs | Activates 9 components |
| 3 | **Wire D4 Censor to Real ERM** | `censor.cpp` + ERM port | 2 hrs | Enables enforcement |
| 4 | **Wire D4 BurnerBridge to BurnerIPC** | `burner_bridge.cpp` + socket | 1 hr | Enables D2↔D4 burner |
| 14 | **Activate CrossBolt** | `core_engine/CMakeLists.txt` | 30 min | PIN A/B crypto |
| 15 | **Activate SlingshotValidator** | `core_engine/CMakeLists.txt` | 30 min | CPU-pinned validation |
| 16 | **Activate BlackSeal/React/Reflex** | `core_engine/CMakeLists.txt` | 1 hr | Isolation/response |
| 17 | **Activate Monitus (D3 Port)** | `core_engine/CMakeLists.txt` | 1 hr | Threat correlation |
| 18 | **Activate FuelLine/FuelTank** | `core_engine/CMakeLists.txt` | 1 hr | Energy accounting |
| 18 | **Remove ERM Stub from CMake** | `core_engine/CMakeLists.txt` | 30 min | Enables Censor |

### D4 Components to Add to CMakeLists.txt
```cmake
# core_engine/CMakeLists.txt additions
add_library(fc_flow_core
    # ... existing ...
    src/burner/cross_validator.cpp
    src/burner/slingshot_validator.cpp
    src/enforcement/blackseal.cpp
    src/enforcement/react.cpp
    src/enforcement/reflex.cpp
    src/enforcement/monitus.cpp
    src/enforcement/burner_bridge.cpp
    src/fuel/fuel_line.cpp
    src/fuel/fuel_tank.cpp
    src/fuel/protocol.cpp
    src/burner/burner_bridge.cpp
    src/burner/predator_gate.cpp
    src/burner/ram_wiper.cpp
    src/burner/token.cpp
    src/burner/cross_validator.cpp
)
```

### Acceptance Criteria (Phase 2 Complete)
- [ ] ERM stub removed from CMakeLists.txt
- [ ] All 9 D4 components compile and link
- [ ] Censor enforcement works with real ERM
- [ ] CrossBolt tests pass (`test_crossbolt.cpp`)
- [ ] All D4 tests pass (`test_crossbolt`, `test_undisputed_coin`, `test_flex_token`)
- [ ] D4 Censor enforces with real ERM (warrant+GL required)
- [ ] D4 BurnerBridge connects to BurnerIPC socket

---

## PHASE 3: CROSS-DIVISION ADAPTERS (Week 3-4) — **CONNECTS D5**

### Objective
Implement real cross-division adapters for D5 (AI-FlowStation) to consume D1, D3, D4 authority.

### P0 Adapters (Week 3-4)

| # | Adapter | Target | Effort | Dependencies |
|-----|---------|--------|--------|--------------|
| 1 | **PEU Adapter (D5→D1)** | D1 Judge/ERM | 1 week | D1 Judge/ERM functional |
| 2 | **FC_FLOW Adapter (D5→D4)** | D4 CrossBolt/Censor/Reflex | 1 week | D4 components active |
| 3 | **Triage Adapter (D5→D3)** | D3 Monitus/Executor | 1 week | D3 Monitus functional |
| 4 | **Native AI Provider** | llama.cpp local | 1 week | llama.cpp linked |

### Adapter Specifications

#### PEU Adapter (D5→D1)
```python
# Protocol: Unix socket + JSON (matching JudgeBridge/ERMBridge)
# Endpoints:
#   /tmp/sovereign/judge_python.sock — RULING_REQUEST/PING
#   /tmp/sovereign/erm_python.sock — SCORE_EVIDENCE

class PeuAdapter:
    def request_ruling(self, session_id, undisputed_token, flex_token) -> JudgeRuling
    def judge_alive(self) -> bool
    def score_evidence(self, bundle_id, session_id, target_id, items) -> EvidenceBundle
    def health_check(self) -> AdapterHealth
```

#### FC_FLOW Adapter (D5→D4)
```cpp
// C++ shared library + pybind11 bindings
// Dependencies: D4 core_engine library built

class FcFlowAdapter {
    CrossBoltResult crossbolt_verify(pin_a, pin_b, lock, timestamp);
    CensorResult censor_enforce(target_id, mode, reason);
    BlackSealResult isolate(sector_mask), quarantine(), cut_fuel(), restore();
    ReflexResult trigger(target, evidence);
    FuelResult deposit/withdraw/get_balance/promote/demote();
}
```

#### Triage Adapter (D5→D3)
```python
# Protocol: C++ shared library + pybind11 bindings
# Dependencies: D3 triage library built

class TriageAdapter:
    def generate_vector_a(cycle, sector, entropy) -> VectorA
    def generate_proof(witness_a, witness_b, cycle) -> ProofSignature
    def crossover_ingest(vector_a), generate_vector_b(), validate_crossover()
    def execute_order(command, witness_a, witness_b) -> ExecutionStatus
```

#### Native AI Provider (Priority: llama.cpp)
```python
class NativeAiProvider:
    def generate(prompt, model, params) -> str
    async def stream_generate(prompt, model, params) -> AsyncIterator[str]
    def embed(text, model) -> List[float]
    def health_check() -> ProviderHealth
```

### Acceptance Criteria (Phase 3 Complete)
- [ ] PEU Adapter: Real Unix socket + JSON to D1 Judge/ERM
- [ ] FC_FLOW Adapter: Real C++ bridge to D4 CrossBolt/Censor/Reflex
- [ ] Triage Adapter: Real C++ bridge to D3 Monitus/Executor
- [ ] Native AI: llama.cpp local inference operational
- [ ] D5 Dashboard shows real adapter status (not STUB)
- [ ] Cross-division integration tests pass

---

## PHASE 4: HARDENING & HARDENING (Week 4+) — **PRODUCTION READY**

### Objective
Eliminate remaining vulnerabilities and harden for production deployment.

### P1 Fixes (Week 4+)

| # | Fix | File | Effort | Impact |
|-----|-----|------|--------|--------|
| 1 | **Fix D3 ExecutorNode XOR→HMAC** | `executor_node.cpp:79-82` | 2 days | Fixes crypto mismatch |
| 2 | **Fix D3 CrossoverNode Timing-Only** | `crossover_node.cpp` | 2 hrs | Add HMAC verification |
| 3 | **Add Replay Protection** | `green_light_trigger.cpp`, `erm_bridge.cpp`, `judge_bridge.cpp` | 1 week | Nonce stores with TTL |
| 4 | **Implement Key Rotation API** | `token.cpp`, `undisputed_coin.cpp` | 1 week | Master key rotation |
| 5 | **Implement Nonce Store** | New component | 1 week | Replay protection |
| 6 | **Fix D3 CrossoverNode Timing-Only** | `crossover_node.cpp` | 2 hrs | Add HMAC verify |
| 7 | **Implement D5 Real Adapters** | PEU, FC_FLOW, Triage, AI | 2 weeks | Cross-division ops |
| 8 | **Add Audit Logging** | All authority decisions | 1 week | Audit trail |
| 9 | **Add Distributed Tracing** | Correlation ID propagation | 1 week | Observability |

### Acceptance Criteria (Phase 4 Complete)
- [ ] D3 ExecutorNode verifies HMAC-SHA256 (not XOR)
- [ ] D3 CrossoverNode verifies HMAC of witness A
- [ ] All connectors have replay protection (nonce stores)
- [ ] Master key rotation implemented and tested
- [ ] All D5 adapters operational with health checks
- [ ] Audit logging for all authority decisions
- [ ] Distributed tracing (correlation_id) operational
- [ ] Chaos testing passes (network partition, crash, exhaustion)

---

## DEPENDENCY ORDER (Critical Path)

```
PHASE 1 (D1 Authority) → PHASE 2 (D4 Enforcement) → PHASE 3 (D5 Adapters) → PHASE 4 (Hardening)
      │                        │                        │                        │
      ▼                        ▼                        ▼                        ▼
  D1 Authority              D4 Enforcement           D5 Cross-Division      Production
  Restored                  Active                   Adapters Live          Ready
```

### Critical Path Dependencies
```
Phase 1 (D1) MUST complete before Phase 2 (D4)
  → D4 Censor needs real ERM (from D1 or ported)
  → D4 BurnerBridge needs BurnerIPC (from D2)

Phase 2 (D4) MUST complete before Phase 3 (D5)
  → D5 FC_FLOW Adapter needs D4 core_engine library
  → D5 Triage Adapter needs D3 Monitus library

Phase 1 (D1) MUST complete before Phase 3 (D5)
  → D5 PEU Adapter needs D1 Judge/ERM functional
  → D5 Triage Adapter needs D3 Monitus functional
```

---

## RESOURCE ALLOCATION

### Team Allocation (1 Engineer)
| Phase | Focus | Hours | Calendar |
|-------|-------|-------|----------|
| Phase 1 | D1 Authority | 20 hrs | Week 1-2 |
| Phase 2 | D4 Enforcement | 10 hrs | Week 2-3 |
| Phase 3 | D5 Adapters | 80 hrs | Week 3-4 |
| Phase 4 | Hardening | 20 hrs | Week 4+ |
| **Total** | | **~130 hrs** | **4 weeks** |

### Parallelization Opportunities
- Phase 1 & 2 can overlap (different repos)
- Phase 3 adapters can be developed in parallel (different targets)
- Phase 4 hardening can begin after Phase 1 complete

---

## RISK MITIGATION

| Risk | Trigger | Contingency |
|------|---------|-------------|
| D1 incorporation delays | Notary backlog | US DE C-Corp first; parallel filing |
| Patent agent unavailable | No response 48h | Backup agent identified |
| Bank KYC rejection | Document issues | Lawyer's bank relationships |
| Gateway meeting no-shows | <3 meetings Week 2 | Parallel outreach to 10+ contacts |
| MassChallenge rejection | Decision negative | Intel Ignite, Google Accelerator, EU-LAC as backup |
| Workstation delivery >2 weeks | Supply chain | Refurbished local stock + cloud-only interim |
| No pilot LOIs by Day 21 | <1 LOI | Escalate to Sec. Economía for direct intro |
| Cloud credit applications rejected | <2 approved | Emphasize local-first + pilot traction in appeals |
| Founder burnout | >80h/week sustained | Mandatory weekend rest, delegate legal/admin |

---

## SUCCESS METRICS

| Metric | Target | Measurement |
|--------|--------|-------------|
| **Critical Vulnerabilities Fixed** | 12/12 | All P0 fixes deployed |
| **D1 Rooms Operational** | 6/6 | All rooms compiled + wired |
| **D4 Components Active** | 9/9 | All in CMake + tests pass |
| **D5 Adapters Operational** | 4/4 | PEU, FC_FLOW, Triage, AI |
| **Cross-Division Integration** | 3/3 | D5→D1, D5→D4, D5→D3 |
| **Critical Vulns Fixed** | 12/12 | All P0 fixed |
| **Integration Tests Pass** | 100% | All test suites green |
| **Security Audit Clean** | 0 Critical | No CRITICAL vulns remain |

---

## BUDGET ESTIMATE

| Category | Cost (USD) | Notes |
|----------|------------|-------|
| Engineer (130 hrs @ $100/hr) | $13,000 | Primary cost |
| Legal Incorporation (MX + US) | $2,000 | Lawyer fees + filing |
| Patent Filing (3 provisionals) | $3,000 | USPTO + IMPI fees |
| Hardware (Workstation + GPU) | $5,000 | Dell Precision + RTX A5000 |
| Cloud Credits (fallback) | $0 | Covered by grants |
| Legal/Compliance Reserve | $5,000 | Contingency |
| **TOTAL** | **~$28,000** | |

**Note**: Cloud credits ($850K+ value) secured via grants — $0 cash cost.

---

## GO/NO-GO DECISION POINTS

| Gate | Criteria | Decision |
|------|----------|----------|
| **Phase 1 Complete** | All 6 D1 rooms operational; JudgeBridge wired; Python Judge secured | GO / HOLD |
| **Phase 2 Complete** | D4 Censor enforcing; all 9 components active; tests pass | GO / HOLD |
| **Phase 3 Complete** | 4 D5 adapters operational; cross-division tests pass | GO / HOLD |
| **Phase 4 Complete** | Zero CRITICAL vulns; hardening complete; chaos tests pass | GO / PRODUCTION |

---

**Report Complete**: W3_MINIMAL_IMPROVEMENT_PROPOSAL.md  
**Classification**: INDEPENDENT SECURITY INVESTIGATION — READ-ONLY  
**Status**: ✅ COMPLETE