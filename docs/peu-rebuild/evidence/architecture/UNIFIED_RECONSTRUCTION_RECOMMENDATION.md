# UNIFIED_RECONSTRUCTION_RECOMMENDATION.md
## Unified Reconstruction Recommendation — Evidence-Backed Architecture

**Mission**: SOVEREIGN PEU Tactical Evaluation  
**Date**: 2026-12-03  
**Classification**: ARCHITECTURE INTELLIGENCE  
**Authority**: Founder — Sole Final Architectural Decision-Maker

---

## EXECUTIVE SUMMARY

Based on comprehensive tactical evaluation of all six divisions, historical branches, and special units, this document presents a **unified reconstruction recommendation** for Sovereign PEU.

**Core Recommendation**: **Adopt a Federated Core with Unified Crypto Primitives** — Preserve the strongest implementations (D1 Sovereign_PEU, D5 AI-FlowStation, D3 MonitusProofEngine) while replacing critical failures (D4 FC_FLOW- STUBs, D3 ExecutorNode XOR bug, D1 Python Judge/ERM servers) and wiring disconnected components (Mesh socket, HKDF, Transfer Tokens).

**Architectural Principle**: *Preserve the proven; replace the broken; wire the disconnected; recover the valuable.*

---

## 1. ARCHITECTURAL DECISION: FEDERATED CORE WITH UNIFIED CRYPTO

### 1.1 Rationale
- **No single division has complete capability** — D1 has enforcement, D5 has governance, D3 has proofs
- **Forced unification would lose specialized strengths** (FDA compliance, governance model, PTY terminal)
- **Shared crypto primitives** (HKDF, AEAD, HMAC) provide interoperability without forced unification
- **Federated model** preserves division autonomy while enforcing unified security primitives

### 1.2 Proposed Architecture

```
┌─────────────────────────────────────────────────────────────────────────────────┐
│                    UNIFIED CRYPTO PRIMITIVES LAYER                               │
│  HKDF • AEAD/NonceStore • HMAC-SHA256 • Constant-Time Compare • Key Rotation    │
└─────────────────────────────────────────────────────────────────────────────────┘
          │                    │                    │                    │
    ┌─────▼─────┐        ┌─────▼─────┐        ┌─────▼─────┐        ┌─────▼─────┐
    │ SOVEREIGN │        │  TRIAGE   │        │ AI-FLOW   │        │ FC_FLOW-  │
    │   PEU     │        │  MONITUS  │        │  STATION  │        │ (REBUILT) │
    │ Enforcement│        │ Intelligence│       │ Governance│        │ Primitives │
    │  Engine   │        │  & Proofs │        │  & Dev    │        │  Layer    │
    └───────────┘        └───────────┘        └───────────┘        └───────────┘
          │                    │                    │                    │
    ┌─────▼────────────────────▼────────────────────▼────────────────────▼─────┐
    │                        UNIFIED MESH TRANSPORT (AEAD/NonceStore)            │
    └────────────────────────────────────────────────────────────────────────────┘
```

---

## 2. COMPONENT PRESERVATION MATRIX

| Component | Status | Action | Rationale |
|-----------|--------|--------|-----------|
| **Sovereign_PEU LawGic** | Active, Strong | **PRESERVE** | Authoritative enforcement engine (~1,060 lines) |
| **Sovereign_PEU 8CV** | Active, Proven | **PRESERVE** | 0.27s tick; benchmarks documented |
| **Sovereign_PEU ERM** | Active, Complete | **PRESERVE** | Only complete warrant/GL management |
| **Sovereign_PEU Buzzkill** | Active, Complete | **PRESERVE** | Complete enforcement with real ERM integration |
| **Sovereign_PEU PredatorGate** | Active, Secure | **PRESERVE** | HMAC validation with fuel cost, const-time |
| **Sovereign_PEU Mesh Socket** | Available, Unused | **INTEGRATE** | AEAD/NonceStore/HKDF in `mesh_socket.hpp` |
| **Sovereign_PEU Python Judge** | Active, Vulnerable | **REPLACE (C++)** | Critical vulnerabilities (TEST_MODE, hardcoded key, chmod 0666) |
| **Sovereign_PEU Python ERM** | Active, Limited | **REPLACE (C++)** | No auth; chmod 0666; hardcoded weights |
| **Triage MonitusProofEngine** | Active, Strong | **PRESERVE** | Cryptographically sound HMAC proof generation |
| **Triage ExecutorNode** | Active, **Broken** | **FIX (HMAC)** | XOR vs HMAC mismatch — all orders rejected |
| **Triage FDA Compliance** | Active, Valuable | **PRESERVE + ADOPT** | Audit logging, SBOM, CVD process |
| **FC_FLOW- Censor** | Broken (STUBs) | **REBUILD** | Rebrand of Buzzkill; needs real ERM/deps |
| **FC_FLOW- CrossBolt/Reflex/React/Blackseal** | Available, Unwired | **WIRE** | Enforcement primitives |
| **FC_FLOW- Sectors S0-S6** | STUBs | **IMPLEMENT** | Replace STUBs with real sector logic |
| **AI-FlowStation Governance** | Active, Clean | **PRESERVE** | Cleanest authority model; highest test coverage |
| **AI-FlowStation Pipeline** | Active, Tested | **PRESERVE** | 53/53 tests passing |
| **AI-FlowStation PTY Terminal** | Active, Unique | **PRESERVE** | Native operator terminal |
| **AI-FlowStation Memory Depot** | Active, Secure | **PRESERVE** | XChaCha20+Argon2id encrypted storage |

---

## 3. PHASED RECONSTRUCTION PLAN

### Phase 0: Critical Fixes (Week 1-2) — **GATE 0 REQUIRED**

| # | Fix | Location | Effort | Dependencies |
|---|-----|----------|--------|--------------|
| 0.1 | Remove Judge Server TEST_MODE bypass | `judge_server.py:26,150-153` | 4 hrs | None |
| 0.2 | Replace hardcoded Judge SECRET_KEY | `judge_server.py:23` | 8 hrs | Key rotation design |
| 0.3 | Fix socket permissions (0666→0600) | `judge_server.py:47`, `erm_server.py:51` | 1 hr | None |
| 0.4 | Fix Judge Server timing attack | `judge_server.py:156` | 2 hrs | None |
| 0.4 | Replace ExecutorNode XOR with HMAC | `executor_node.cpp:80-82` | 16 hrs | MonitusProofEngine HMAC verified |
| 0.5 | Implement FC_FLOW- ERM (replace STUB) | `erm_stub.hpp` → real impl | 80 hrs | Copy from Sovereign_PEU ERM |
| 0.6 | Fix Judge Server constant-time compare | `judge_server.py:156` | 2 hrs | None |

**Gate 1 Criteria**: All Phase 0 fixes verified; test suites passing (116/117 tests); no regressions.

---

### Phase 1: Missing Relay Integration (Week 3-6)

| # | Integration | Source → Target | Effort | Dependencies |
|---|-------------|-----------------|--------|--------------|
| 1.1 | Mesh Socket → 8CV Tick | `mesh_socket.hpp` → `eight_cv.cpp tick()` | 80 hrs | Phase 0 complete |
| 1.2 | HKDF for All Key Derivation | `mesh_socket.hpp` HKDF → TokenEngine, Judge, ERM | 40 hrs | Phase 0 complete |
| 1.3 | Transfer Tokens | Recover from `feature/rebrand`/`mesh/socket-layer` → TokenEngine | 80 hrs | 1.2 complete |
| 1.4 | Wire CrossBolt/Reflex/React/Blackseal | FC_FLOW- primitives → Censor pipeline | 80 hrs | Phase 0.5 (ERM) |
| 1.5 | Implement FC_FLOW- Sectors S0-S6 | Headers → implementations | 120 hrs | 1.4 complete |
| 1.6 | Integrate Decoy Adapter | Recover from `feature/rebrand` → Mesh Socket | 40 hrs | 1.1 complete |
| 1.7 | C++ Judge Implementation | New C++ Judge in LawGic/CAH | 120 hrs | Phase 0.1-0.4 |
| 1.8 | C++ ERM Server | New C++ ERM in CAH | 80 hrs | Phase 0 complete |

---

### Phase 2: Architectural Consolidation (Week 7-10)

| # | Consolidation | Decision | Preserved | Replaced |
|---|---------------|----------|-----------|----------|
| 2.1 | LawGic vs Censor vs Governance | **Federated**: Governance for authority; LawGic for enforcement; Censor rebuilt | All three | None |
| 2.2 | EightCV vs Eight_Core_Velocity | **Preserve Sovereign_PEU EightCV** | Sovereign_PEU | FC_FLOW- |
| 2.3 | ERM vs MonitusCore | **Federated**: ERM for enforcement; MonitusCore for proof gen | Both | None |
| 2.4 | Buzzkill vs Censor | **Preserve Buzzkill**; Rebuild Censor with real deps | Buzzkill | Censor (rebuild) |
| 2.5 | PredatorGate vs TokenFlow | **Preserve PredatorGate**; TokenFlow as wrapper | PredatorGate | TokenFlow STUB |
| 2.6 | Dual Lock | **Fix ExecutorNode** → HMAC; Adopt MonitusProofEngine | MonitusProofEngine | ExecutorNode XOR |
| 2.7 | Judge Server | **C++ Implementation** (replace Python) | New C++ | Python (legacy) |
| 2.8 | Mesh Transport | **Integrate AEAD/NonceStore** into 8CV | Sovereign_PEU mesh_socket | None |

---

### Phase 3: Historical Capability Recovery (Week 11-12)

| # | Recovery | Source Branch | Effort | Value |
|---|----------|---------------|--------|-------|
| 3.1 | HKDF Key Derivation | `feature/rebrand` + `mesh/socket-layer` | 40 hrs | Standardized derivation |
| 3.2 | Transfer Token Signing | `feature/rebrand` + `mesh/socket-layer` | 80 hrs | Cross-room delegation |
| 3.3 | Decoy Adapter | `feature/rebrand` | 40 hrs | Intrusion detection |
| 3.4 | FDA 2026 Compliance | Triage_Monitus- history | 80 hrs | Audit/SBOM/CVD |
| 3.5 | Modular Burner Architecture | `refactor/modularize-burners` | 80 hrs | Cleaner burner abstraction |
| 3.6 | Predator Gate Python Bridge | `refactor/modularize-burners` | 80 hrs | Language interop |
| 3.6 | Sovereign Tune Script | `mesh/socket-layer` | 16 hrs | Mesh runtime tuning |

---

### Phase 4: Regulatory & Operational Hardening (Week 13-16)

| # | Hardening | Effort | Value |
|---|-----------|--------|-------|
| 4.1 | Key Rotation / HSM Integration | 3 weeks | Long-term key security |
| 4.2 | Global Nonce Synchronization | 2 weeks | Cross-system replay protection |
| 4.3 | Operator Override Limit (max 2) | 1 week | Enforced override policy |
| 4.3 | Justice Log HMAC-SHA256 | 1 week | Tamper-evident audit |
| 4.4 | Global Replay Protection | 2 weeks | Cross-system replay prevention |
| 4.4 | C++ Judge Implementation | 3 weeks | Remove Python dependency |
| 4.5 | C++ ERM Server | 2 weeks | Remove Python dependency |

---

## 4. RESOURCE ESTIMATES

| Phase | Duration | Engineering Effort | Critical Path |
|-------|----------|-------------------|---------------|
| **Phase 0: Critical Fixes** | 2 weeks | 1-2 engineers | **Blocking** — Must complete first |
| **Phase 1: Integration** | 4 weeks | 2-3 engineers | Depends on Phase 0 |
| **Phase 2: Consolidation** | 4 weeks | 3-4 engineers | Depends on Phase 1 |
| **Phase 3: Recovery** | 2 weeks | 2 engineers | Parallel with Phase 2 |
| **Phase 3: Hardening** | 2 weeks | 2 engineers | Depends on Phase 2 |

**Total Estimated Duration**: **16 weeks (4 months)** with 3-4 engineers

**Critical Path**: Phase 0 → Phase 1.1 (Mesh integration) → Phase 1.7 (C++ Judge) → Phase 2

---

## 5. SUCCESS CRITERIA

| Criterion | Metric | Target |
|-----------|--------|--------|
| **Authentication** | Zero TEST_MODE; HMAC always enforced | 100% |
| **Authorization** | Warrant+GL required for all enforcement | 100% |
| **Mesh Communication** | AEAD + NonceStore in 8CV tick | Integrated |
| **Cross-Division** | Unified crypto primitives | Single implementation |
| **Test Coverage** | Critical paths covered | >90% |
| **Security** | Zero critical vulnerabilities | 0 |
| **Key Management** | Rotation + HSM | Implemented |
| **Operator Authority** | Override limit enforced | Max 2 |
| **Audit Trail** | HMAC-SHA256 justice log | Tamper-evident |

---

## 5. GO/NO-GO DECISION POINTS

| Gate | Phase | Criteria | Authority |
|------|-------|----------|-----------|
| **Gate 0** | Pre-Phase 0 | Founder approves budget, resources, timeline | **Founder** |
| **Gate 1** | End Phase 0 | All Phase 0 fixes verified; tests passing | **Founder** |
| **Gate 2** | End Phase 1 | Mesh integrated; C++ Judge functional; FC_FLOW- ERM working | **Founder** |
| **Gate 3** | End Phase 2 | Consolidation complete; tests passing | **Founder** |
| **Gate 4** | End Phase 3 | Recovery complete; regulatory features adopted | **Founder** |
| **Gate 5** | Production Ready | All success criteria met; Founder sign-off | **Founder** |

---

## 6. RISK MITIGATION

| Risk | Likelihood | Impact | Mitigation |
|------|------------|--------|------------|
| **Phase 0 fixes break existing tests** | Medium | High | Run full test suite after each fix; maintain test baseline |
| **Mesh integration breaks 8CV timing** | Medium | High | Benchmark before/after; graceful degradation |
| **C++ Judge introduces new bugs** | Medium | High | Incremental replacement; run parallel with Python |
| **FC_FLOW- ERM implementation incomplete** | High | Critical | Implement incrementally; test with Censor at each step |
| **Historical capability recovery conflicts** | Low | Medium | Isolate recovery branches; merge via PR review |
| **Key rotation breaks existing tokens** | Medium | High | Blue-green rotation; backward compatibility window |

---

## 6. FINAL RECOMMENDATION

**Proceed with Phased Reconstruction** using **Federated Core with Unified Crypto** architecture.

**Immediate Next Step**: **Founder Gate 0 approval** to begin Phase 0 Critical Fixes (Week 1-2).

**Most Critical Single Action**: **Remove Judge Server TEST_MODE bypass** — eliminates the most severe production vulnerability.

**Longest Pole**: **FC_FLOW- ERM Implementation + Sector Implementations** — 3-4 weeks for real implementation to unblock Censor.

**Highest Value Recovery**: **Mesh Socket AEAD/NonceStore Integration** — enables secure inter-division communication for first time.

---

**Report Complete**: UNIFIED_RECONSTRUCTION_RECOMMENDATION.md  
**Classification**: ARCHITECTURE INTELLIGENCE  
**Status**: ✅ COMPLETE — Unified reconstruction recommendation with phased plan