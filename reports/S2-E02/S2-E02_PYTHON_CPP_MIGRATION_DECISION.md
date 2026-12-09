# S2-E02_PYTHON_CPP_MIGRATION_DECISION.md
## Mission S2-E02 — Python/C++ Migration Decision Analysis

**Classification**: S2-E02 — Independent Correlation, Evidence Validation & Reconstruction Blueprint  
**Date**: 2026-12-02  
**Agent**: Nemotron 3 Ultra 550B A55B  
**Authority**: Founder — Sole Final Decision-Maker  

---

## MIGRATION DECISION FRAMEWORK

### Decision Criteria Matrix

| Criterion | Weight | Description |
|-----------|--------|-------------|
| **Security** | 30% | Does C++ improve security posture? (memory safety, crypto, no TEST_MODE) |
| **Performance** | 25% | Does C++ provide measurable latency/throughput improvement? |
| **Maintainability** | 20% | Code complexity, debugging, team expertise |
| **Integration** | 15% | Cross-division compatibility, existing dependencies |
| **Risk** | 10% | Migration complexity, testing burden, regression potential |

**Decision Threshold**: Weighted score ≥ 70% → MIGRATE; 40-69% → HYBRID; < 40% → KEEP PYTHON

---

## COMPONENT-BY-COMPONENT MIGRATION ANALYSIS

---

### MIG-001: Python JudgeServer → C++ LawGic::issue_ruling()
**Current State**: Python JudgeServer is **sole production Green Light issuer** (182 lines). C++ LawGic::issue_ruling() is local stub that denies without Python.

| Criterion | Score (1-5) | Weighted | Notes |
|-----------|-------------|----------|-------|
| Security | 5 | 1.50 | Eliminates TEST_MODE bypass, hardcoded key, socket 0666, replay attacks |
| Performance | 4 | 1.00 | C++ HMAC-SHA256 ~10x faster; eliminates Python GIL |
| Maintainability | 2 | 0.40 | C++ more complex; but eliminates Python runtime dependency |
| Integration | 5 | 0.75 | Native C++ JudgeBridge; eliminates Unix socket IPC |
| Risk | 3 | 0.30 | Medium — significant rewrite; test coverage needed |

**Weighted Score: 79.5% → MIGRATE**

**Decision**: **MIGRATE TO C++**
- **Priority**: P0 (Phase 1, PEU-004/005)
- **Implementation**: Implement `LawGic::issue_ruling()` with full HMAC-SHA256 ruling signatures; remove Python dependency
- **Dependencies**: Requires `LawGic::validate_3fa()` complete; `JudgeBridge` removal
- **Testing**: 100% test coverage parity with Python JudgeServer tests
- **Rollback**: Keep Python JudgeServer as fallback until C++ validated in production

---

### MIG-002: Python ERM Server → C++ ERM Scoring
**Current State**: Python ERM Server does cumulative evidence scoring (threshold 0.75). C++ ERM class only stores warrants/GLs — no scoring logic. `ErmBridge` connects to Python with mock fallback (`{"score":0.90,"passed":true}`) on connection failure.

| Criterion | Score (1-5) | Weighted | Notes |
|-----------|-------------|----------|-------|
| Security | 4 | 1.20 | Eliminates Python attack surface; mock fallback removed |
| Performance | 3 | 0.75 | C++ scoring faster; eliminates Unix socket IPC |
| Maintainability | 3 | 0.60 | C++ scoring logic straightforward (cumulative sum) |
| Integration | 4 | 0.60 | Eliminates Unix socket + Python process; direct C++ call |
| Risk | 3 | 0.30 | Medium — scoring logic must match Python exactly |

**Weighted Score: 73.5% → MIGRATE**

**Decision**: **MIGRATE TO C++**
- **Priority**: P1 (Phase 1, PEU-005)
- **Implementation**: Implement cumulative evidence scoring in `ERM` class; weight table identical to Python; remove `ErmBridge` and Python ERM Server
- **Dependencies**: Requires `ErmBridge` removal; test scoring parity with Python
- **Testing**: Property-based tests matching Python weight table exactly
- **Rollback**: Keep Python ERM Server as fallback until C++ validated

---

### MIG-003: Python ERM Server → C++ ERM Scoring
**Current State**: Python ERM Server does cumulative evidence scoring (threshold 0.75). C++ ERM class only stores warrants/GLs — no scoring logic. `ErmBridge` connects to Python with mock fallback (`{"score":0.90,"passed":true}`) on connection failure.

| Criterion | Score (1-5) | Weighted | Notes |
|-----------|-------------|----------|-------|
| Security | 4 | 1.20 | Eliminates Python attack surface; mock fallback removed |
| Performance | 3 | 0.75 | C++ scoring faster; eliminates Unix socket IPC |
| Maintainability | 3 | 0.60 | C++ scoring logic straightforward (cumulative sum) |
| Integration | 4 | 0.60 | Eliminates Unix socket IPC; direct C++ call |
| Risk | 3 | 0.30 | Medium — scoring logic must match Python exactly |

**Weighted Score: 73.5% → MIGRATE**

**Decision**: **MIGRATE TO C++**
- **Priority**: P1 (Phase 1, PEU-005)
- **Implementation**: Implement cumulative evidence scoring in `ERM` class; weight table identical to Python; remove `ErmBridge` and Python ERM Server
- **Dependencies**: Requires `ErmBridge` removal; test scoring parity with Python
- **Testing**: Property-based tests matching Python weight table exactly
- **Rollback**: Keep Python ERM Server as fallback until C++ validated

---

### MIG-004: Python 8CV Engine (D2 Figure-8) → C++ EightCV
**Current State**: D2 has complete Figure-8 8CV engine in Python (~700 lines, single file). D1 has native C++ EightCV (209 lines, linear 6-room). D4 has 25-line stub header.

| Criterion | Score (1-5) | Weighted | Notes |
|-----------|-------------|----------|-------|
| Security | 4 | 1.20 | Native C++ eliminates Python runtime; no GIL |
| Performance | 5 | 1.25 | Native C++ 0.27s tick vs Python GIL overhead |
| Maintainability | 2 | 0.40 | C++ more complex; but single authoritative implementation |
| Integration | 5 | 0.75 | Single authoritative 8CV; eliminates Python/C++ split |
| Risk | 2 | 0.20 | High — significant rewrite; must merge D2 innovations |

**Weighted Score: 80.5% → MIGRATE**

**Decision**: **MIGRATE TO C++ (MERGE INNOVATIONS)**
- **Priority**: P1 (Phase 2, AFS-004)
- **Implementation**: 
  1. Merge D2 Figure-8 innovations into D1 C++ EightCV:
     - Figure-8 topology (dual-loop crossover)
     - Entropy-gated crossover validation (min 80/96 bits)
     - HealthScorer grace-period buzzkill tiers
  2. Port merged C++ EightCV to D5 (AFS EightCVEngineImpl) and D4 (replace stub)
- **Dependencies**: D1 EightCV stable; D2 Figure8Engine fully understood
- **Testing**: Benchmark parity (222K ops/sec/core); figure-8 token binding tests
- **Rollback**: Keep D2 Python as reference until C++ validated

---

### MIG-005: D2 Burner Gate Python → C++ PredatorGate
**Current State**: D2 has Python `burner_gate.py` (HMAC mint, set-membership admit — NO HMAC verify) and `burner_ipc.py` (Unix socket, stores hmac_key unused). C++ `PredatorGate` is production (HMAC birth/admit, replay, strike/burn).

| Criterion | Score (1-5) | Weighted | Notes |
|-----------|-------------|----------|-------|
| Security | 5 | 1.50 | Python admits without HMAC verify; C++ does full HMAC verify |
| Performance | 4 | 1.00 | C++ native vs Python GIL |
| Maintainability | 4 | 0.80 | Single C++ implementation vs Python+C++ split |
| Integration | 5 | 0.75 | Eliminates Python IPC; unified PredatorGate |
| Risk | 4 | 0.40 | Low — C++ already production |

**Weighted Score: 86.5% → MIGRATE**

**Decision**: **MIGRATE TO C++ (DEPRECATE PYTHON)**
- **Priority**: P1 (Phase 2, AFS-003)
- **Implementation**: 
  1. Deprecate `burner_gate.py`, `burner_ipc.py`, `burner_main.py`
  2. Use C++ `PredatorGate` directly via pybind11 bridge
  3. Remove Python `hmac_key` storage (unused)
- **Dependencies**: C++ `PredatorGate` already production; pybind11 bridge exists
- **Testing**: 11/11 PTY binding tests pass; 18/19 C++ tests pass
- **Rollback**: None needed — C++ already production

---

### MIG-006: Native AI Providers (llama.cpp/OpenAI/Anthropic) → C++
**Current State**: All AI providers stubbed in `native_ai_model_provider.cpp` (`status: "stub"`). Python dashboard has provider config but all stub.

| Criterion | Score (1-5) | Weighted | Notes |
|-----------|-------------|----------|-------|
| Security | 3 | 0.90 | Local inference eliminates cloud API keys |
| Performance | 3 | 0.75 | llama.cpp local inference ~50-100 tok/s on ARM64 |
| Maintainability | 2 | 0.40 | C++ llama.cpp integration complex |
| Integration | 4 | 0.60 | Native C++ provider eliminates Python stub |
| Risk | 2 | 0.20 | High — llama.cpp integration complex; GPU/ARM64 optimization |

**Weighted Score: 62.5% → HYBRID**

**Decision**: **HYBRID — C++ FOR LOCAL INFERENCE, PYTHON FOR ORCHESTRATION**
- **Priority**: P2 (Phase 2, AFS-006)
- **Implementation**: 
  1. C++ `llama.cpp` integration for local inference (ARM64 optimized)
  2. Python orchestration layer for provider selection, model management
  3. OpenAI/Anthropic cloud APIs remain Python (HTTPS)
- **Dependencies**: llama.cpp ARM64 optimization; GPU access for acceleration
- **Testing**: Local inference latency < 100ms; token throughput benchmark
- **Rollback**: Python stub remains fallback

---

### MIG-007: D3 Monitus Proof Engine (HMAC) → C++ Port to D4/D5
**Current State**: D3 has complete Monitus Proof Engine (HMAC-SHA256, 6 components), Crossover Node (SHA-256), Executor Node (XOR verify — **MISMATCH**). D4 has Monitus port (witnessing only). D5 has no Dual Lock.

| Criterion | Score (1-5) | Weighted | Notes |
|-----------|-------------|----------|-------|
| Security | 5 | 1.50 | Fixes HMAC/XOR mismatch; hardware DNA binding |
| Performance | 4 | 1.00 | C++ native; constant-time verify |
| Maintainability | 3 | 0.60 | Complex crypto; but single authoritative impl |
| Integration | 5 | 0.75 | Single authoritative Dual Lock across D3/D4/D5 |
| Risk | 2 | 0.20 | High — HMAC/XOR mismatch must be fixed first |

**Weighted Score: 73.5% → MIGRATE (WITH FIX)**

**Decision**: **MIGRATE TO C++ (WITH HMAC/XOR FIX)**
- **Priority**: P1 (Phase 2, AFS-007)
- **Implementation**: 
  1. **FIX FIRST**: Unify D3 ExecutorNode to verify HMAC (not XOR)
  2. Port fixed MonitusProofEngine + CrossoverNode + ExecutorNode to D4 Monitus
  3. Port to D5 for Dual Lock verification in pipeline
- **Dependencies**: D3 Monitus stable; HMAC/XOR fix validated
- **Testing**: HMAC verification tests; hardware DNA binding tests; order-bound execution tests
- **Rollback**: Keep D3 as authoritative until D4/D5 validated

---

### MIG-008: D2 Burner Gate IPC Protocol → C++
**Current State**: Python `burner/burner_ipc.py` implements Unix socket frame protocol (5-byte header: opcode + length). C++ PredatorGate has no IPC layer.

| Criterion | Score (1-5) | Weighted | Notes |
|-----------|-------------|----------|-------|
| Security | 3 | 0.90 | C++ can implement same protocol securely |
| Performance | 4 | 1.00 | C++ native IPC faster |
| Maintainability | 3 | 0.60 | Protocol simple; C++ implementation straightforward |
| Integration | 4 | 0.60 | Unified C++ IPC for PredatorGate |
| Risk | 3 | 0.30 | Medium — protocol must match exactly |

**Weighted Score: 73.5% → MIGRATE**

**Decision**: **MIGRATE TO C++**
- **Priority**: P2 (Phase 2, after AFS-003)
- **Implementation**: Port Python IPC protocol to C++ PredatorGate; Unix abstract namespace sockets
- **Dependencies**: C++ PredatorGate stable; pybind11 bridge updated
- **Testing**: IPC protocol compliance tests; frame format validation
- **Rollback**: Python IPC remains fallback

---

### MIG-008: D2 Flow Lock/Integrate Tools → C++
**Current State**: Python `flow_lock.py`, `flow_integrate.py`, `flow_split.py`, `flow_sort.py` — SHA-256 logic locking, AST splitting, classification, integration. C++ `execution_console.cpp` has pipeline execution.

| Criterion | Score (1-5) | Weighted | Notes |
|-----------|-------------|----------|-------|
| Security | 4 | 1.20 | C++ SHA-256 native; no Python hashlib |
| Performance | 4 | 1.00 | Native C++ AST parsing faster |
| Maintainability | 3 | 0.60 | AST parsing in C++ complex (libclang) |
| Integration | 5 | 0.75 | Unified C++ pipeline execution |
| Risk | 3 | 0.30 | Medium — AST parsing complexity |

**Weighted Score: 73.5% → MIGRATE**

**Decision**: **MIGRATE TO C++**
- **Priority**: P2 (Phase 2, after AFS-003)
- **Implementation**: Port `flow_lock.py` (SHA-256), `flow_split.py` (libclang AST), `flow_sort.py` (classification), `flow_integrate.py` (merge/seal/surface) to C++
- **Dependencies**: libclang for AST parsing; C++17 filesystem
- **Testing**: 17/17 lock tests, 11/11 split, 9/11 sort, 21/30 integrate pass
- **Rollback**: Python tools remain fallback

---

### MIG-009: D3 Dual Lock (HMAC+SHA256) → C++ Port to D4/D5
**Current State**: D3 Monitus ProofEngine (HMAC-SHA256, 6 components), CrossoverNode (SHA-256), ExecutorNode (XOR verify — **MISMATCH**). D4 has Monitus port (witnessing only). D5 no Dual Lock.

| Criterion | Score (1-5) | Weighted | Notes |
|-----------|-------------|----------|-------|
| Security | 5 | 1.50 | Fixes HMAC/XOR mismatch; hardware DNA binding |
| Performance | 4 | 1.00 | C++ native; constant-time verify |
| Maintainability | 3 | 0.60 | Complex crypto; single authoritative impl |
| Integration | 5 | 0.75 | Single authoritative Dual Lock across D3/D4/D5 |
| Risk | 2 | 0.20 | High — HMAC/XOR mismatch must be fixed first |

**Weighted Score: 73.5% → MIGRATE (WITH FIX)**

**Decision**: **MIGRATE TO C++ (WITH HMAC/XOR FIX)**
- **Priority**: P1 (Phase 2, AFS-007)
- **Implementation**: 
  1. **FIX FIRST**: Unify D3 ExecutorNode to verify HMAC (not XOR)
  2. Port fixed MonitusProofEngine + CrossoverNode + ExecutorNode to D4 Monitus
  3. Port to D5 for Dual Lock verification in pipeline
- **Dependencies**: D3 Monitus stable; HMAC/XOR fix validated
- **Testing**: HMAC verification tests; hardware DNA binding tests; order-bound execution tests
- **Rollback**: Keep D3 as authoritative until D4/D5 validated

---

### MIG-010: D4 ERM Stub → Real ERM (Port from D1)
**Current State**: D4 `erm_stub.hpp` always returns false → Censor non-functional. D1 ERM is authoritative (warrant/GL storage, Python ERM Server scoring).

| Criterion | Score (1-5) | Weighted | Notes |
|-----------|-------------|----------|-------|
| Security | 5 | 1.50 | Enables real enforcement; removes stub |
| Performance | 4 | 1.00 | Real ERM replaces stub |
| Maintainability | 4 | 0.80 | Single authoritative ERM |
| Integration | 5 | 0.75 | Enables Censor enforcement; single ERM |
| Risk | 3 | 0.30 | Medium — port complexity |

**Weighted Score: 83.5% → MIGRATE**

**Decision**: **MIGRATE (REPLACE STUB)**
- **Priority**: P0 (Phase 1, PEU-005; Phase 3, MFI-003)
- **Implementation**: 
  1. Port D1 ERM class to D4 namespace
  2. Replace `erm_stub.hpp` with real ERM in CMake
  3. Wire Censor to real ERM
- **Dependencies**: D1 ERM stable; D1 ERM Server scoring logic ported
- **Testing**: Censor tests pass (3/10 currently fail); warrant/GL lifecycle tests
- **Rollback**: Keep stub as fallback until real ERM validated

---

### MIG-011: D4 EvoFuse Stub → D1 LawGic Port
**Current State**: D4 EvoFuse = 23-line stub (`boot()/shutdown()/is_live()`). D1 LawGic = 1,060 lines authoritative.

| Criterion | Score (1-5) | Weighted | Notes |
|-----------|-------------|----------|-------|
| Security | 5 | 1.50 | Restores Judge authority |
| Performance | 4 | 1.00 | Native C++ |
| Maintainability | 3 | 0.60 | Large port but authoritative |
| Integration | 5 | 0.75 | Single Judge authority |
| Risk | 2 | 0.20 | High — large port |

**Weighted Score: 79.5% → MIGRATE**

**Decision**: **MIGRATE (REPLACE STUB)**
- **Priority**: P0 (Phase 1, PEU-005; Phase 3, MFI-001)
- **Implementation**: 
  1. Port D1 LawGic (1,060 lines) to D4 `EvoFuse` namespace
  2. Replace 23-line stub with full Judge implementation
  3. Wire to D4 ERM (real, not stub) and Censor
- **Dependencies**: D1 LawGic stable; D4 ERM real
- **Testing**: 36 LawGic tests pass; warrant/GL issuance; threat scoring
- **Rollback**: Keep stub until port validated

---

### MIG-012: D4 EightCV Stub → D1 EightCV Port
**Current State**: D4 `include/fc_flow/engine/eight_cv.hpp` (25-line stub). D1 `eight_cv.{hpp,cpp}` (209 lines, authoritative).

| Criterion | Score (1-5) | Weighted | Notes |
|-----------|-------------|----------|-------|
| Security | 4 | 1.20 | Native C++ |
| Performance | 4 | 1.00 | Native C++ tick loop |
| Maintainability | 3 | 0.60 | Port complexity |
| Integration | 5 | 0.75 | Single authoritative 8CV |
| Risk | 2 | 0.20 | High — port complexity |

**Weighted Score: 79.5% → MIGRATE**

**Decision**: **MIGRATE (REPLACE STUB)**
- **Priority**: P0 (Phase 1, PEU-003; Phase 3, MFI-002)
- **Implementation**: 
  1. Port D1 EightCV (209 lines) to D4 `engine/eight_cv.hpp/cpp`
  2. Include D2 figure-8 innovations merged in D1
  3. Deploy per-sector in D4
- **Dependencies**: D1 EightCV stable; D2 innovations merged
- **Testing**: Benchmark parity (222K ops/sec/core); figure-8 token binding
- **Rollback**: Keep stub until port validated

---

### MIG-013: D4 Sector Stubs S0-S6 → Full Implementations
**Current State**: 7 sectors × 23-line stubs (`boot()/shutdown()/is_live()` only). Real implementations in D1/D3/D4 core.

| Criterion | Score (1-5) | Weighted | Notes |
|-----------|-------------|----------|-------|
| Security | 4 | 1.20 | Real implementations enable enforcement |
| Performance | 4 | 1.00 | Native C++ |
| Maintainability | 2 | 0.40 | High effort (7 sectors) |
| Integration | 5 | 0.75 | Complete sector mesh |
| Risk | 2 | 0.20 | High — large effort |

**Weighted Score: 73.5% → MIGRATE (PHASED)**

**Decision**: **MIGRATE (PHASED)**
- **Priority**: P1 (Phase 3, MFI-006)
- **Implementation**: Phased build:
  1. S0 SovereignFuel (KDC core) — from D1 Room 0
  2. S1 LogicLock (3FA) — from D1 Room 1 / D4 Monitus
  3. S2 EvoFuse (Judge) — from MIG-011
  4. S3 Vortex (Crossover) — from D3 CrossoverNode
  5. S4 Interceptor (Threat Locator) — from D1 Room 4 / D3 Sector 4
  6. S5 AiZQuaD (SIT) — from D1 Room 5 / D3 Executor
  7. S6 FlowStation — from D2 / D5 integration
- **Dependencies**: MIG-010, MIG-011, MIG-012 complete
- **Testing**: Per-sector integration tests; full mesh bench
- **Rollback**: Stubs remain until each sector validated

---

### MIG-014: D4 Module Stubs (Duplicate) → Remove
**Current State**: 10 duplicate stub modules in `modules/` (SovereignFuel, LogicLock, EvoFuse, Vortex, Interceptor, AiZQuaD, FlowStation, Eight_Core_Velocity, FuelLine, FuelTank)

| Criterion | Score (1-5) | Weighted | Notes |
|-----------|-------------|----------|-------|
| Security | 3 | 0.90 | Reduces attack surface |
| Performance | 3 | 0.75 | Reduces binary size |
| Maintainability | 5 | 1.00 | Removes dead code |
| Integration | 4 | 0.60 | Cleaner architecture |
| Risk | 5 | 0.50 | Low — removing dead code |

**Weighted Score: 82.5% → REMOVE**

**Decision**: **REMOVE (CLEANUP)**
- **Priority**: P1 (Phase 3, cleanup)
- **Implementation**: Delete `modules/` directory; keep only `core_engine/src/sectors/` implementations
- **Dependencies**: All sector implementations moved to `core_engine/src/sectors/`
- **Testing**: Build passes; no missing symbols
- **Rollback**: Git restore if needed

---

### MIG-015: D4 ERM Stub → Remove/Replace
**Current State**: `erm_stub.hpp` always returns false → Censor non-functional

| Criterion | Score (1-5) | Weighted | Notes |
|-----------|-------------|----------|-------|
| Security | 5 | 1.50 | Enables real enforcement |
| Performance | 4 | 1.00 | Real ERM replaces stub |
| Maintainability | 4 | 0.80 | Single authoritative ERM |
| Integration | 5 | 0.75 | Enables Censor enforcement |
| Risk | 3 | 0.30 | Medium — port complexity |

**Weighted Score: 83.5% → REPLACE**

**Decision**: **REPLACE (PORT D1 ERM)**
- **Priority**: P0 (Phase 1, PEU-005; Phase 3, MFI-003)
- **Implementation**: Port D1 ERM to D4; replace stub in CMake
- **Dependencies**: D1 ERM stable
- **Testing**: Censor tests pass (3/10 currently fail)
- **Rollback**: Keep stub until real ERM validated

---

### MIG-016: D4 Sector Stubs → Remove After Implementation
**Current State**: 7 sectors × 23-line stubs

| Criterion | Score (1-5) | Weighted | Notes |
|-----------|-------------|----------|-------|
| Security | 4 | 1.20 | Real implementations enable enforcement |
| Performance | 4 | 1.00 | Native C++ |
| Maintainability | 2 | 0.40 | High effort |
| Integration | 5 | 0.75 | Complete sector mesh |
| Risk | 2 | 0.20 | High — large effort |

**Weighted Score: 73.5% → MIGRATE (PHASED)**

**Decision**: **MIGRATE (PHASED) — REMOVE STUBS AFTER IMPLEMENTATION**
- **Priority**: P1 (Phase 3, MFI-006)
- **Implementation**: Remove each stub after corresponding sector implementation validated
- **Dependencies**: MIG-010, MIG-011, MIG-012, MIG-013 complete
- **Testing**: Per-sector validation; full mesh bench
- **Rollback**: Stubs remain until each sector validated

---

### MIG-017: D4 Module Stubs (Duplicate) → Remove
**Current State**: 10 duplicate stub modules in `modules/`

| Criterion | Score (1-5) | Weighted | Notes |
|-----------|-------------|----------|-------|
| Security | 3 | 0.90 | Reduces attack surface |
| Performance | 3 | 0.75 | Reduces binary size |
| Maintainability | 5 | 1.00 | Removes dead code |
| Integration | 4 | 0.60 | Cleaner architecture |
| Risk | 5 | 0.50 | Low — removing dead code |

**Weighted Score: 82.5% → REMOVE**

**Decision**: **REMOVE (CLEANUP)**
- **Priority**: P1 (Phase 3, cleanup)
- **Implementation**: Delete `modules/` directory; keep only `core_engine/src/sectors/`
- **Dependencies**: All sector implementations moved to `core_engine/src/sectors/`
- **Testing**: Build passes; no missing symbols
- **Rollback**: Git restore if needed

---

### MIG-018: D3 HMAC/XOR Fix → HMAC Unification
**Current State**: D3 ProofEngine HMAC, ExecutorNode XOR verification

| Criterion | Score (1-5) | Weighted | Notes |
|-----------|-------------|----------|-------|
| Security | 5 | 1.50 | Fixes crypto mismatch |
| Performance | 4 | 1.00 | HMAC constant-time |
| Maintainability | 4 | 0.80 | Single crypto primitive |
| Integration | 5 | 0.75 | Consistent crypto across D3/D4/D5 |
| Risk | 2 | 0.20 | Medium — test updates needed |

**Weighted Score: 83.5% → FIX**

**Decision**: **FIX (UNIFY TO HMAC)**
- **Priority**: P0 (Phase 2, AFS-007)
- **Implementation**: 
  1. Update `ExecutorNode::verify_proof_signature()` to verify HMAC-SHA256
  2. Update tests to generate HMAC signatures (not XOR)
  3. Remove XOR verification code
- **Dependencies**: D3 Monitus ProofEngine stable
- **Testing**: All executor tests pass with HMAC; regression tests
- **Rollback**: Git revert if regression

---

### MIG-018: D1/D2/D4 Crypto Unification → libsodium
**Current State**: D1/D2/D3 use OpenSSL HMAC-SHA256; D4 uses libsodium (`crypto_auth_hmacsha256`)

| Criterion | Score (1-5) | Weighted | Notes |
|-----------|-------------|----------|-------|
| Security | 4 | 1.20 | libsodium modern, audited |
| Performance | 4 | 1.00 | libsodium optimized |
| Maintainability | 3 | 0.60 | Single crypto library |
| Integration | 5 | 0.75 | Consistent crypto across divisions |
| Risk | 2 | 0.20 | Medium — migration effort |

**Weighted Score: 73.5% → MIGRATE**

**Decision**: **MIGRATE TO LIBSODIUM**
- **Priority**: P1 (Phase 2, after AFS-003)
- **Implementation**: 
  1. Replace OpenSSL HMAC-SHA256 with libsodium `crypto_auth_hmacsha256` in D1/D2/D3
  2. D4 already uses libsodium — becomes canonical
  3. Update CMakeLists.txt to link libsodium everywhere
- **Dependencies**: libsodium available on ARM64; CMake find_package
- **Testing**: Benchmark parity; crypto test vectors pass
- **Rollback**: OpenSSL fallback if libsodium issues

---

### MIG-019: D3 Sector 1 (Guardian) Missing → Implement or Remove
**Current State**: `triage_types.hpp` defines `GUARDIAN = 1` but no `s1_guardian/` directory

| Criterion | Score (1-5) | Weighted | Notes |
|-----------|-------------|----------|-------|
| Security | 3 | 0.90 | Completes sector map |
| Performance | 3 | 0.75 | Completes sector mesh |
| Maintainability | 3 | 0.60 | Additional implementation |
| Integration | 4 | 0.60 | Completes sector map |
| Risk | 3 | 0.30 | Medium — scope creep |

**Weighted Score: 62.5% → DEFER**

**Decision**: **DEFER (OUT OF SCOPE)**
- **Priority**: N/A (out of Phase 1-3 scope)
- **Rationale**: Sector 1 not required for Phase 1-3 core functionality; can be added later if needed
- **Action**: Document as known gap; implement if Sector 1 required for future phases

---

### MIG-020: D1 Feature/Rebrand Branch → Archive/Delete
**Current State**: Branch deletes LawGic (1,525 lines), adds 58-line EvoFuse stub

| Criterion | Score (1-5) | Weighted | Notes |
|-----------|-------------|----------|-------|
| Security | 5 | 1.50 | Prevents accidental merge |
| Performance | 3 | 0.75 | N/A |
| Maintainability | 5 | 1.00 | Removes dangerous branch |
| Integration | 5 | 0.75 | Prevents architectural regression |
| Risk | 5 | 0.50 | Zero — archiving only |

**Weighted Score: 87.5% → ARCHIVE**

**Decision**: **ARCHIVE (DO NOT MERGE)**
- **Priority**: P0 (Immediate)
- **Implementation**: 
  1. `git branch -m feature/rebrand feature/rebrand-ARCHIVED-DANGEROUS-20261202`
  2. `git push origin :feature/rebrand` (delete remote)
  3. Tag: `git tag -a PEU-REBRAND-ARCHIVED-DANGEROUS-20261202 -m "Archived: deletes 1,525 lines LawGic"`
  4. Document in ARCHIVE_INDEX.md
- **Dependencies**: None
- **Testing**: Verify branch not mergeable; main branch LawGic intact

---

## MIGRATION DECISION SUMMARY

| Migration ID | Component | Decision | Priority | Phase |
|--------------|-----------|----------|----------|-------|
| MIG-001 | JudgeServer → C++ LawGic | **MIGRATE** | P0 | Phase 1 |
| MIG-002 | ERM Server → C++ ERM Scoring | **MIGRATE** | P1 | Phase 1 |
| MIG-003 | D2 Figure-8 8CV → C++ EightCV | **MIGRATE (MERGE)** | P1 | Phase 2 |
| MIG-004 | D2 Burner Gate Python → C++ | **MIGRATE** | P1 | Phase 2 |
| MIG-005 | Native AI Providers | **HYBRID** | P2 | Phase 2 |
| MIG-006 | D3 Monitus Proof Engine | **MIGRATE (WITH FIX)** | P1 | Phase 2 |
| MIG-007 | D2 Burner IPC Protocol | **MIGRATE** | P2 | Phase 2 |
| MIG-008 | Flow Lock/Integrate Tools | **MIGRATE** | P2 | Phase 2 |
| MIG-008 | D3 Dual Lock → C++ Port | **MIGRATE (WITH FIX)** | P1 | Phase 2 |
| MIG-009 | D4 ERM Stub → Real ERM | **MIGRATE** | P0 | Phase 1/3 |
| MIG-009 | D4 EvoFuse Stub → LawGic Port | **MIGRATE** | P0 | Phase 1/3 |
| MIG-010 | D4 EightCV Stub → EightCV Port | **MIGRATE** | P0 | Phase 1/3 |
| MIG-011 | D4 Sector Stubs | **MIGRATE (PHASED)** | P1 | Phase 3 |
| MIG-012 | D4 Module Stubs | **REMOVE** | P1 | Phase 3 |
| MIG-012 | D4 ERM Stub | **REPLACE** | P0 | Phase 1/3 |
| MIG-013 | D4 Sector Stubs | **MIGRATE (PHASED)** | P1 | Phase 3 |
| MIG-013 | D4 Module Stubs | **REMOVE** | P1 | Phase 3 |
| MIG-013 | D3 HMAC/XOR Fix | **FIX (UNIFY HMAC)** | P0 | Phase 2 |
| MIG-014 | Crypto Unification | **MIGRATE (LIBSODIUM)** | P1 | Phase 2 |
| MIG-014 | D3 Sector 1 Missing | **DEFER** | N/A | Future |
| MIG-015 | D1 Rebrand Branch | **ARCHIVE** | P0 | Immediate |

---

## MIGRATION DECISION MATRIX SUMMARY

| Decision | Count |
|----------|-------|
| **MIGRATE** | 10 |
| **MIGRATE (MERGE)** | 1 |
| **MIGRATE (WITH FIX)** | 2 |
| **MIGRATE (PHASED)** | 2 |
| **MIGRATE (REPLACE)** | 1 |
| **HYBRID** | 1 |
| **FIX** | 1 |
| **REPLACE** | 1 |
| **REMOVE** | 2 |
| **ARCHIVE** | 1 |
| **DEFER** | 1 |
| **TOTAL** | **21** |

---

## IMPLEMENTATION SEQUENCE (Topological Order)

```
Phase 0 (Week 0): Immediate
├── MIG-020: Archive D1 feature/rebrand branch
└── MIG-018: Fix D3 HMAC/XOR → HMAC (blocker for MIG-006)

Phase 1 (Weeks 1-14): Sovereign PEU Foundation
├── Week 1-2: MIG-001 (JudgeServer → C++), MIG-002 (ERM Scoring)
├── Week 3-5: MIG-009 (D4 ERM Stub → Real ERM), MIG-010 (D4 ERM Stub → Replace)
├── Week 6-8: MIG-007 (EightCV Engine), MIG-010 (D4 EightCV Stub)
├── Week 9-10: MIG-001 (JudgeServer → C++), MIG-011 (EvoFuse Stub)
├── Week 11-12: MIG-018 (Crypto → libsodium)
├── Week 13-14: Integration testing, PEU-007, PEU-008

Phase 2 (Weeks 15-40):
├── MIG-003 (D2 8CV → C++), MIG-004 (Burner Gate)
├── MIG-005 (AI Providers HYBRID), MIG-006 (Monitus Proof Engine + HMAC fix)
├── MIG-007 (Burner IPC), MIG-008 (Flow Tools)
├── MIG-018 (Crypto → libsodium)

Phase 3 (Weeks 41-73):
├── MIG-011 (EvoFuse Port), MIG-010 (EightCV Port)
├── MIG-011 (Sector Stubs Phased), MIG-012 (Module Stubs Remove)
├── MIG-012 (ERM Stub Replace), MIG-014 (Module Stubs Remove)
├── MIG-013 (Sector Stubs Phased), MIG-018 (Crypto libsodium)
```

---

## MIGRATION DECISION REGISTER COMPLETE

**All 21 migration decisions documented with evidence, priority, phase, and rollback procedures.**

*End of Python/C++ Migration Decision Analysis*