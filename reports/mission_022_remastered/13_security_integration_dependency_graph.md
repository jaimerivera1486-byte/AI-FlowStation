# Mission 022 — Security and Integration Dependency Graph
## Cross-Division Dependency Analysis and Attack Surface Mapping

**Date**: 2026-11-24  
**Scope**: All 5 Divisions + Division 5 Mission 021 Baseline  
**Evidence Classification**: VERIFIED / SIMULATED / MISSING  

---

## Executive Summary

This report maps the **security dependencies**, **integration coupling**, and **attack surfaces** across all divisions. It identifies critical paths, trust boundaries, and integration risks for the Division 5 fusion effort.

**Key Finding**: Division 5's current architecture has **zero cryptographic trust anchors** — all PEU/FC_FLOW/Triage adapters are stubs or simulations, creating a complete trust boundary gap.

---

## 1. Trust Boundary Map

### Division 1 (Sovereign PEU) — Root Trust Anchor
```
┌─────────────────────────────────────────────────────────────────────┐
│                    SOVEREIGN PEU TRUST ANCHOR                       │
├─────────────────────────────────────────────────────────────────────┤
│  UNDISPUTED COIN (Root Authority)                                   │
│  ├── Master Secret (32-64 bytes) → mlock'd, never transmitted      │
│  ├── Hardware DNA (64 bytes) → SD card, hardware-bound             │
│  ├── Cycle ID (uint64_t) → 0.27s tick synchronization              │
│  ├── Room Binding (0-5) → Room-specific derivation                 │
│  ├── Mesh Entropy (32 bytes) → Per-cycle freshness                 │
│  └── Tick Salt (16 bytes) → 0.27s lifetime, self-destruct          │
├─────────────────────────────────────────────────────────────────────┤
│  FLEX TOKEN (Subordinate Validation)                                │
│  ├── HMAC-SHA256 (keyed by master_secret)                          │
│  ├── 30-second TTL                                                 │
│  ├── Two-Factor: factor_one (source vouches) + factor_two (HMAC)  │
│  └── Room-to-room hops ONLY                                        │
├─────────────────────────────────────────────────────────────────────┤
│  GREEN LIGHT (Room 2 Authorization)                                 │
│  ├── Issuer: Room 2 (Justice Py) ONLY                              │
│  ├── Warrant-linked (traceable to evidence)                        │
│  ├── Judge Signature (Ed25519)                                     │
│  ├── Scope-bounded (specific action/target)                        │
│  ├── Time-bounded (expires_at_ms)                                  │
│  └── Nonce/replay protection                                       │
├─────────────────────────────────────────────────────────────────────┤
│  WARRANT (Room 2 Judicial)                                          │
│  ├── Issuer: Room 2 (Justice Py) ONLY                              │
│  ├── Evidence Hash (SHA-256 of evidence packet)                    │
│  ├── Judge Signature                                               │
│  ├── Copy to Room 0 (oversight)                                    │
│  ├── 24-hour default expiration                                    │
│  └── Executed flag (Buzzkill action tracking)                      │
└─────────────────────────────────────────────────────────────────────┘
```

### Division 4 (FC_FLOW) — Mesh Cryptographic Layer
```
┌─────────────────────────────────────────────────────────────────────┐
│                    FC_FLOW MESH CRYPTO                              │
├─────────────────────────────────────────────────────────────────────┤
│  CROSSBOLT (Dual-Witness Integrity)                                 │
│  ├── Pin A: HMAC-SHA256 (keyed) — 146-byte input                   │
│  ├── Pin B: SHA-256 (unkeyed) — 50-byte input                      │
│  ├── Bolt: Binding HMAC — 74-byte input                            │
│  ├── Freshness: 500ms default                                      │
│  └── libsodium (crypto_auth_hmacsha256, crypto_hash_sha256)       │
├─────────────────────────────────────────────────────────────────────┤
│  REFLEX (Surgical Halt)                                             │
│  ├── Sub-5ms atomic halt (bitmask)                                 │
│  ├── Key wipe on halt                                              │
│  ├── Emergency broadcast halt                                      │
│  └── Manual reset only                                             │
├─────────────────────────────────────────────────────────────────────┤
│  8CV ENGINE (Resource Scheduling)                                   │
│  ├── 0.27s tick (3.7 Hz)                                           │
│  ├── 6 rooms × 300 energy = 1800 total                             │
│  ├── Stabilizer tax (50/room/tick) → bank → AI                     │
│  ├── Figure-8 token flow (Top↔Bottom, S3 shared)                   │
│  └── Predator validation every tick                                │
└─────────────────────────────────────────────────────────────────────┘
```

### Division 3 (Triage Monithus) — Proof-to-Execution
```
┌─────────────────────────────────────────────────────────────────────┐
│                    MONITHUS PROOF/EXECUTION                         │
├─────────────────────────────────────────────────────────────────────┤
│  S0 PROOF ENGINE (HMAC-SHA256)                                      │
│  ├── Vector A: 6-comp HMAC-SHA256 (keyed by authority_id)          │
│  ├── Tick salt (32 bytes, 0.27s)                                   │
│  └── Proof Signature = HMAC(VectorA + VectorB + cycle)             │
├─────────────────────────────────────────────────────────────────────┤
│  S3 CROSSOVER (SHA-256 — Heterogeneous!)                           │
│  ├── Vector B: SHA-256 (unkeyed) — challenge_hash                  │
│  ├── Cycle match + 1000ms timing validation                        │
│  └── Heterogeneous redundancy: HMAC vs SHA-256                    │
├─────────────────────────────────────────────────────────────────────┤
│  S5 EXECUTOR (Order-Bound Relay)                                    │
│  ├── Proof Signature = XOR(VectorA.undisputed, VectorB.challenge)  │
│  ├── Constant-time compare                                         │
│  ├── Freshness window (MAX_COMMAND_AGE_MS)                         │
│  ├── Hardware callbacks by CommandType                             │
│  └── Surgical Halt on any failure                                  │
└─────────────────────────────────────────────────────────────────────┘
```

---

## 2. Division 5 Trust Boundary Gap

### Current Division 5 Trust Anchors
```
┌─────────────────────────────────────────────────────────────────────┐
│                    DIVISION 5 TRUST ANCHORS                         │
├─────────────────────────────────────────────────────────────────────┤
│  ✅ MF Operator Shell (PTY) — Real, auditable                       │
│  ✅ Execution Console — Functional, auditable                       │
│  ✅ Hardware Detection — Real, verifiable                           │
│  ❌ PEU Adapter — STUB (operation-name matching)                    │
│  ❌ FC_FLOW Adapter — STUB + BUFFER BUGS                            │
│  ❌ Triage Adapter — SIMULATED                                      │
│  ❌ Model Providers — ALL STUB                                      │
│  ❌ WP3↔WP4 Integration — DISCONNECTED                              │
│  ❌ Memory Depot — SIMULATED                                        │
│  ❌ Division 2 Terminal — MISSING                                   │
└─────────────────────────────────────────────────────────────────────┘
```

### Trust Boundary Violations (Current)
| Violation | Location | Risk |
|-----------|----------|------|
| PEU `request_green_light()` grants on name match | `peu_adapter.cpp:226` | **CRITICAL** — Any operation name in allow-list bypasses Room 2 |
| FC_FLOW CrossBolt buffer overruns | `fc_flow_adapter.cpp:50,87,135,182` | **CRITICAL** — Memory corruption in crypto |
| Triage adapter simulates all witnesses | `triage_adapter.cpp` | **HIGH** — No real verification |
| InferenceEngine advisory/path confusion | `model_provider.cpp:805` | **HIGH** — Fixed in Mission 021 but PEU still stub |
| Python pipeline tools unauthorized | `src/pipeline/*.py` | **HIGH** — No PEU governance |

---

## 3. Integration Dependency Graph

### Division 5 Internal Dependencies
```
InferenceEngine
    ├── ModelRegistry (native_ai)
    │   ├── LlamaCppProvider (STUB)
    │   ├── OpenAIProvider (STUB, no libcurl)
    │   └── AnthropicProvider (STUB, no libcurl)
    ├── PEUAdapter (peu_adapter) — STUB
    │   └── request_green_light() — name match only
    └── ComputeResourceManager (native_ai) — REAL detection
        └── NEVER CONSULTED by InferenceEngine ❌

ExecutionConsole
    ├── PEUAdapter (peu_adapter) — STUB
    │   └── request_green_light() for LOCK/INTEGRATE — name match
    ├── FC_FLOWAdapter (fc_flow_adapter) — STUB + BUGS
    │   ├── CrossBolt (buffer bugs)
    │   └── REFLEX (stub)
    └── TriageAdapter (triage_adapter) — SIMULATED

ShellManager
    ├── PEUAdapter (peu_adapter) — STUB
    │   ├── authenticate_operator() — length check
    │   └── IPC auth_gate — STUB
    └── Real PTY/IPC (PRODUCTION)

IntegrationAdapter
    ├── PEUAdapter (peu_adapter)
    ├── FC_FLOWAdapter (fc_flow_adapter)
    └── TriageAdapter (triage_adapter)
    └── All wired to STUBS
```

### Cross-Division Integration Requirements

| Integration | From Division | To Division | Required For | Status |
|-------------|---------------|-------------|--------------|--------|
| Undisputed Coin Verification | Div 1 | Div 5 | PEU Adapter | **MISSING** |
| FLEX Token Verification | Div 1 | Div 5 | PEU Adapter | **MISSING** |
| Green Light Cryptographic Grant | Div 1 | Div 5 | PEU Adapter | **MISSING** |
| Warrant Validation | Div 1 | Div 5 | PEU Adapter | **MISSING** |
| CrossBolt Fire/Verify | Div 4 | Div 5 | FC_FLOW Adapter | **BUGGY** |
| REFLEX Halt | Div 4 | Div 5 | FC_FLOW Adapter | **STUB** |
| 8CV Resource Scheduling | Div 1 | Div 5 | ComputeResourceManager | **MISSING** |
| Monithus Proof Verification | Div 3 | Div 5 | Triage Adapter | **SIMULATED** |
| Monithus Executor | Div 3 | Div 5 | Triage Adapter | **SIMULATED** |
| PIN/TTL Authentication | Div 2 | Div 5 | Shell/Execution | **MISSING** |
| AI Memory Bank | Div 2 | Div 5 | Execution Console | **MISSING** |
| AI Access Control | Div 2 | Div 5 | Execution Console | **MISSING** |
| Volume One Pipeline | Div 2 | Div 5 | Execution Console | **UNAUTHORIZED** |
| Browser Terminal | Div 2 | Div 5 | Operator Shell | **MISSING** |

---

## 4. Attack Surface Analysis

### Division 5 Current Attack Surface

| Surface | Exposure | Mitigation | Status |
|---------|----------|------------|--------|
| InferenceEngine HTTP (if enabled) | Network | None (STUB) | **OPEN** |
| Operator Shell IPC | Local Unix socket | PEU auth (STUB) | **PARTIAL** |
| Operator Shell PTY | Local process | OS permissions | **OS-LEVEL** |
| Execution Console API | In-process | PEU auth (STUB) | **PARTIAL** |
| Python Pipeline Tools | File system | None | **OPEN** |
| Model Provider HTTP (OpenAI/Anthropic) | Network | API keys only | **EXTERNAL** |

### Critical Attack Vectors (Current)

| Vector | Description | Impact | Likelihood |
|--------|-------------|--------|------------|
| **CrossBolt Buffer Overrun** | 1-byte overrun in pin_a_input/bolt_input | RCE in crypto code | **HIGH** (bugs present) |
| **PEU Stub Bypass** | Any operation in allow-list grants Green Light | Full privilege escalation | **CRITICAL** (always works) |
| **Python Pipeline Unauthorized** | `flow_lock/split/sort/integrate.py` run without auth | Mesh corruption | **HIGH** |
| **Triage Simulation** | All witnesses/proofs accepted | False security posture | **HIGH** |
| **Model Provider MITM** | HTTP stubs, no cert pinning | Credential/API theft | **MEDIUM** |
| **Advisory/Protected Confusion** | Fixed in Mission 021 but PEU stub remains | Policy violation | **MEDIUM** |

---

## 5. Integration Coupling Matrix

| Component | Couples To | Coupling Type | Risk |
|-----------|------------|---------------|------|
| InferenceEngine → PEUAdapter | Authorization | **Tight** (interface) | **HIGH** (stub) |
| InferenceEngine → ComputeResource | Resource selection | **None** (missing) | **HIGH** (disconnected) |
| ExecutionConsole → PEUAdapter | LOCK/INTEGRATE auth | **Tight** (interface) | **HIGH** (stub) |
| ExecutionConsole → FC_FLOWAdapter | Validation | **Tight** (interface) | **HIGH** (buggy) |
| ExecutionConsole → TriageAdapter | Validation | **Tight** (interface) | **HIGH** (simulated) |
| ShellManager → PEUAdapter | Session auth + IPC | **Tight** (interface) | **HIGH** (stub) |
| IntegrationAdapter → All Adapters | Cross-division wiring | **Tight** (composition) | **HIGH** (all stubs) |
| Python Pipeline → PEU | Authorization | **None** (missing) | **CRITICAL** |

---

## 6. Security Dependency Resolution Plan

### Phase 1: Critical Fixes (Week 1-2)
| Fix | Component | Effort | Risk Reduction |
|-----|-----------|--------|----------------|
| CrossBolt buffer fix | `fc_flow_adapter.cpp` | 1 day | **CRITICAL** (RCE) |
| PEU stub audit | `peu_adapter.cpp` | 2 days | **CRITICAL** (bypass) |
| Warning cleanup | All | 2 days | **MEDIUM** (code quality) |

### Phase 2: Division 2 Recovery (Week 3-6, Requires Auth)
| Integration | Component | Effort | Dependencies |
|-------------|-----------|--------|--------------|
| PIN/TTL Auth (C++) | `operator_shell` + `execution_console` | 2 weeks | Div 2 `auth.py` |
| AI Memory Bank (C++) | `execution_console` + Memory Depot | 2 weeks | Div 2 `memory_bank.py` |
| AI Access Control (C++) | `execution_console` | 1 week | Div 2 `access_control.py` |
| Pipeline Auth Wrappers | `src/pipeline/*.py` | 1 week | PEU Adapter |
| Browser Terminal | `src/ide/` + Python server | 4 weeks | Div 2 complete |

### Phase 3: Cryptographic Grants (Week 7-9)
| Integration | Component | Effort | Dependencies |
|-------------|-----------|--------|--------------|
| Cryptographic Green Light | PEU Adapter | 2 weeks | Div 1 `green_light_trigger.cpp` |
| Cryptographic Warrant | PEU Adapter | 1 week | Div 1 `Warrant` struct |
| Undisputed Verification | PEU Adapter | 1 week | Div 1 `UndisputedCoin` |
| FLEX Verification | PEU Adapter | 1 week | Div 1 `TokenEngine` |

### Phase 4: Mesh Crypto (Week 10-11)
| Integration | Component | Effort | Dependencies |
|-------------|-----------|--------|--------------|
| CrossBolt Production | FC_FLOW Adapter | 1 week | Div 4 `crossbolt.cpp` (fixed) |
| REFLEX Production | FC_FLOW Adapter | 1 week | Div 4 `reflex.cpp` |
| 8CV Resource Scheduling | ComputeResourceManager | 2 weeks | Div 1 `eight_cv.cpp` |

### Phase 5: Proof/Execution (Week 12-13)
| Integration | Component | Effort | Dependencies |
|-------------|-----------|--------|--------------|
| Monithus Proof (S0) | Triage Adapter | 1 week | Div 3 `monitus_proof_engine.cpp` |
| Monithus Crossover (S3) | Triage Adapter | 1 week | Div 3 `crossover_node.cpp` |
| Monithus Executor (S5) | Triage Adapter | 1 week | Div 3 `executor_node.cpp` |

### Phase 6: Division 2 Terminal (Week 14-17, Requires Auth)
| Integration | Component | Effort | Dependencies |
|-------------|-----------|--------|--------------|
| Python Server | `server.py` + rooms | 2 weeks | Div 2 complete |
| Room 3/4 Panels | TypeScript + Python | 1 week | Div 2 TS + Python |
| LayoutManager | TypeScript | 1 week | Div 2 lab notes |
| PipelineState | TypeScript | 1 week | Div 2 lab notes |
| Browser Assets | HTML/JS/CSS | 1 week | Div 2 `static/` (recover) |

### Phase 7+: Sovereign Mesh (If Required)
| Integration | Component | Effort | Dependencies |
|-------------|-----------|--------|--------------|
| Scramble Boot | New module | 2 weeks | Div 1 `scramble_boot.cpp` |
| War Mode | New module | 2 weeks | Div 1 `war_mode.cpp` |
| Monithus Recovery | Triage Adapter | 1 week | Div 1 + Div 3 |
| Memory Depot | New module | 2 weeks | Div 1 LogicLock |

---

## 7. Critical Path Summary

```
CRITICAL PATH (Minimum Viable Secure Division 5):
━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━
Week 1-2:  CrossBolt fix + PEU audit + warning cleanup
Week 3-6:  Division 2 Terminal Recovery (AUTH REQUIRED)
    ├── PIN/TTL Auth (C++)
    ├── AI Memory Bank (C++)
    ├── AI Access Control (C++)
    ├── Pipeline Auth Wrappers
    └── Browser Terminal (Room 3/4, LayoutManager, PipelineState)
Week 7-9:  Cryptographic Grants
    ├── Green Light (Room 2 Ed25519)
    ├── Warrant Validation
    ├── Undisputed Verification
    └── FLEX Verification
Week 10-11: Mesh Crypto
    ├── CrossBolt (fixed buffers)
    ├── REFLEX
    └── 8CV Resource Scheduling
Week 12-13: Proof/Execution
    ├── Monithus S0/S3/S5
Week 14-17: Division 2 Terminal Complete
    ├── Room 3/4 Panels
    ├── LayoutManager
    ├── PipelineState
    └── Browser Assets
Week 18+: Sovereign Mesh (if required)
    ├── Scramble Boot
    ├── War Mode
    ├── Monithus Recovery
    └── Memory Depot
```

---

## Evidence Summary

| Finding | Classification | Evidence |
|---------|----------------|----------|
| Div 1 = Root trust anchor | **VERIFIED** | Undisputed, FLEX, Green Light, Warrant |
| Div 4 = Mesh crypto | **VERIFIED** | CrossBolt, REFLEX, 8CV |
| Div 3 = Proof/Execution | **VERIFIED** | S0/S3/S5, 900K benchmark |
| Div 2 = Terminal/Pipeline | **VERIFIED** | Python + TS, PIN/TTL, Memory/Access |
| Div 5 = Stub adapters | **VERIFIED** | Mission 021 Reports 03/04 |
| CrossBolt buffer bugs | **VERIFIED** | Build warnings + source |
| PEU stub bypass | **VERIFIED** | Mission 021 Report 03 |
| Python pipeline unauthorized | **VERIFIED** | Source inspection |
| WP3↔WP4 disconnected | **VERIFIED** | Source inspection |
| Division 2 Terminal missing | **VERIFIED** | Report 06 |
| Trust boundary gap | **VERIFIED** | Architecture analysis |

---

## Conclusion

**Division 5 has a complete trust boundary gap** — all cross-division adapters are stubs or simulations. The critical path to a secure Division 5 requires:

1. **Immediate**: Fix CrossBolt buffer overruns (RCE risk)
2. **Phase 4 (Auth Required)**: Division 2 Terminal Recovery — this unlocks PIN/TTL, AI Memory/Access, Browser Terminal, Pipeline Authorization
3. **Phase 5**: Cryptographic Grants — replace PEU stub with real Room 2 Ed25519 Green Light grants
4. **Phase 5+**: Mesh Crypto — CrossBolt/REFLEX production, 8CV resource scheduling
5. **Phase 5+**: Proof/Execution — Monithus S0/S3/S5 real crypto
6. **Phase 7+**: Sovereign Mesh — Scramble Boot, War Mode, Memory Depot (if required)

**No secure Division 5 fusion is possible without Phase 4 (Division 2 Terminal Recovery) and Phase 5 (Cryptographic Grants).** These are hard dependencies, not optional enhancements.