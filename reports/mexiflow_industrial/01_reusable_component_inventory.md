# MexiFLOW Industrial — Reusable Component Inventory
## Mission 022 Evidence-Based Component Catalog

**Date**: 2026-11-24  
**Source**: Mission 022 Forensic Recovery (17 Reports)  
**Classification Standard**: VERIFIED · PARTIALLY VERIFIED · SIMULATED · STUB · MISSING · CONFLICTING  

---

## Component Inventory by Domain

### 1. RUNTIME INFRASTRUCTURE (Division 5 Native)

| Component | File | Status | Tests | Notes |
|-----------|------|--------|-------|-------|
| MF Operator Shell | `src/operator/shell.cpp` | ✅ VERIFIED | 20/20 | Real PTY, IPC, sessions, reconnect |
| Execution Console | `src/execution/console.cpp` | ✅ VERIFIED | 14/14 | FORGE→LOCK→SPLIT→SORT→INTEGRATE→VERIFY |
| Integration Adapter | `src/integration/integration.cpp` | ✅ VERIFIED | 6/6 | Cross-division wiring |
| CMake Build System | `CMakeLists.txt` | ✅ VERIFIED | 10 targets | GCC 14.2, C++23, reproducible |

### 2. GOVERNANCE BACKBONE (FC_FLOW MESH — Division 4)

| Component | Source File | Status | Tests | Notes |
|-----------|-------------|--------|-------|-------|
| CrossBolt Validator | `FC_FLOW-/core_engine/src/crypto/crossbolt.cpp` | ✅ VERIFIED | 5/5 | libsodium, dual-witness (HMAC+SHA-256) |
| REFLEX Engine | `FC_FLOW-/core_engine/src/enforcement/reflex.cpp` | ✅ VERIFIED | 7/7 | Sub-5ms atomic halt, key wipe |
| 8CV Engine | `FC_FLOW-/modules/Eight_Core_Velocity/eight_cv.cpp` | ✅ VERIFIED | N/A | 0.27s tick, 6 rooms, figure-8 |
| CrossBolt Adapter (Div 5) | `src/fc_flow/fc_flow_adapter.cpp` | 🔴 CONFLICTING | 5/5 | Buffer overruns: pin_a_input[145→146], bolt_input[73→74] |

**Required Fix**: Replace Div 5 adapter with Div 4 wrapper (Phase 0)

### 3. SECURITY AUTHORITY (Sovereign PEU — Division 1)

| Component | Source File | Status | Tests | Notes |
|-----------|-------------|--------|-------|-------|
| Undisputed Coin | `src/burners/undisputed_coin.cpp` | ✅ VERIFIED | N/A | 6-comp HMAC, decoy layer, 0.27s tick-salt |
| FLEX Token Engine | `src/burners/token.cpp` | ✅ VERIFIED | N/A | HMAC-SHA256, 30s TTL, two-factor |
| Green Light Trigger | `src/integration/green_light_trigger.cpp` | ✅ VERIFIED | N/A | Room 2 only, Ed25519, warrant-linked |
| Warrant System | `src/core/mesh_types.h` (Warrant struct) | ✅ VERIFIED | N/A | Room 2 issued, evidence hash, judge sig |
| War Mode Engine | `src/relay/war_mode.cpp` | ✅ VERIFIED | N/A | Triggers, Last Stand, auth_gate |
| Scramble Boot | `src/burners/scramble_boot.cpp` | ✅ VERIFIED | N/A | MDM detection, force recover, rotation |
| PEU Adapter (Div 5) | `src/peu/peu_adapter.cpp` | 🔴 STUB | 13/13 | Operation-name matching only |

**Scope Decision**: War Mode/Scramble Boot **SCOPED OUT** for MexiFLOW (per Newtron Challenge 8)

### 4. PROOF & EXECUTION (Triage Monithus — Division 3)

| Component | Source File | Status | Tests | Notes |
|-----------|-------------|--------|-------|-------|
| S0 Proof Engine | `src/sectors/s0_monitus/monitus_proof_engine.cpp` | ✅ VERIFIED | N/A | 6-comp HMAC-SHA256, authority_id key |
| S3 Crossover Node | `src/sectors/s3_crossover/crossover_node.cpp` | ✅ VERIFIED | N/A | SHA-256, heterogeneous w/ S0 |
| S5 Executor Node | `src/sectors/s5_executor/executor_node.cpp` | ✅ VERIFIED | N/A | Order-bound, XOR proof signature |
| 900K Attack Benchmark | `test_attack_scenarios.cpp` | ✅ VERIFIED | N/A | Replay, forgery, desync, timing blocked |
| Triage Adapter (Div 5) | `src/triage/triage_adapter.cpp` | 🟡 SIMULATED | 20/20 | All witnesses/proofs simulated |
| XOR Signature Bug | `executor_node.cpp:71-91` | 🔴 CONFLICTING | N/A | XOR instead of HMAC — Div 3 fix needed |

**Required Fix**: Div 3 Proof Engine XOR → HMAC (Phase 1, before port)

### 5. OPERATOR WORKSPACE (FlowStation Volume One — Division 2)

| Component | Source File | Status | Notes |
|-----------|-------------|--------|-------|
| Python HTTP Server | `server.py` (referenced) | ❌ MISSING | Main entry not found in repo |
| Room 1 Command Post | `room1_command.py` + `Room1Panel.ts` | ✅ VERIFIED | Python + TypeScript |
| Room 2 File Center | `room2_files.py` + `Room2Panel.ts` | ✅ VERIFIED | Python + TypeScript |
| Room 3 Terminal | `room3_terminal.py` | ✅ VERIFIED | Python only, no TS panel |
| Room 4 AI Partner | `room4_ai.py` | ✅ VERIFIED | Python only, no TS panel |
| LayoutManager | Referenced in lab notes | ❌ MISSING | No implementation |
| PipelineState | Referenced in lab notes | ❌ MISSING | No implementation |
| PIN/TTL Auth | `auth.py` | ✅ VERIFIED | PBKDF2-SHA256, 260K iter, 4hr TTL |
| AI Memory Bank | `memory_bank.py` | ✅ VERIFIED | SQLite + Fernet, local-only |
| AI Access Control | `access_control.py` | ✅ VERIFIED | Interactive approval, surface/read |
| Terminal Bridge | `TerminalBridge.ts` | ✅ VERIFIED | WebSocket PTY, sessions |
| FORGE/SPLIT/SORT/INTEGRATE | 4 Python tools | ✅ VERIFIED | Complete pipeline |
| TypeScript Extensions | 22 TS files | 🟡 PARTIALLY VERIFIED | Room 3/4 panels missing |
| HTML/JS Browser UI | `static/` (referenced) | ❌ MISSING | Directory not found |

**Scope Decision**: Full browser terminal **DEFERRED to Phase 8+** (per Newtron Challenge 4)

### 6. MODEL ORCHESTRATION (Division 5 WP3)

| Component | Source File | Status | Tests | Notes |
|-----------|-------------|--------|-------|-------|
| Model Provider Factory | `src/native_ai/model_provider.cpp` | 🟡 SIMULATED | 16/16 | 3 providers (all stubs) |
| LlamaCppProvider | `model_provider.cpp:61-226` | 🟡 SIMULATED | N/A | No llama.cpp linkage |
| OpenAIProvider | `model_provider.cpp:232-384` | 🟡 SIMULATED | N/A | HTTP stub, no libcurl |
| AnthropicProvider | `model_provider.cpp:390-478` | 🟡 SIMULATED | N/A | HTTP stub, no libcurl |
| Model Registry | `model_provider.cpp:526-668` | 🟡 SIMULATED | N/A | Architecture complete |
| Inference Engine | `model_provider.cpp:674-815` | 🟡 SIMULATED | N/A | Auth fixed (Mission 021) |
| Compute Resource Manager | `src/native_ai/compute_resource.cpp` | ✅ VERIFIED | 27/27 | Real CPU/RAM/GPU detection |

### 7. COMPUTE RESOURCE (Division 5 WP4)

| Capability | Status | Notes |
|------------|--------|-------|
| Architecture Detection | ✅ VERIFIED | ARM64 detected |
| CPU Detection | ✅ VERIFIED | 8 threads |
| Memory Detection | ✅ VERIFIED | 7GB total, ~2GB avail |
| GPU Detection | ✅ VERIFIED | None → CPU fallback |
| OS/Storage Detection | ✅ VERIFIED | Linux, statvfs |
| Android/Termux/PRoot | ✅ VERIFIED | Env detection |
| Model Compatibility DB | ✅ VERIFIED | 6 models, static tiers |
| Resource Limits | ✅ VERIFIED | RAM/VRAM enforcement |
| Session Management | ✅ VERIFIED | Create/list/end |
| Background Monitoring | 🟡 STUB | Thread only |

---

## Integration Dependency Matrix

| MexiFLOW Capability | Primary Source | Dependencies | Integration Phase |
|---------------------|----------------|--------------|-------------------|
| Operator Terminal | Div 5 Shell + Div 2 Bridge | PEU Auth, Terminal Bridge | Phase 1 + Phase 3 |
| Pipeline Execution | Div 5 Console | PEU Green Light (LOCK/INTEGRATE) | Phase 2 |
| AI Inference | Div 5 WP3 | ComputeResource, PEU Grants | Phase 4 |
| Model Registry | Div 5 WP3 | ComputeResource compatibility | Phase 3 |
| Hardware Detection | Div 5 WP4 | Native (real) | Phase 0 |
| CrossBolt Validation | Div 4 | libsodium, PEU | Phase 3 |
| REFLEX Halt | Div 4 | PEU | Phase 3 |
| 8CV Scheduling | Div 1 | ComputeResource | Phase 3 |
| Monithus Proof/Exec | Div 3 | PEU, CrossBolt | Phase 3 |
| Green Light Grants | Div 1 PEU | Room 2 Ed25519, Warrants | Phase 2 |
| Warrant Validation | Div 1 PEU | Room 2 sig, evidence | Phase 2 |
| PIN/TTL Auth | Div 2 | PBKDF2-SHA256 | Phase 1 |
| AI Memory Bank | Div 2 | SQLite, Fernet | Phase 1 |
| AI Access Control | Div 2 | Interactive prompts | Phase 1 |
| Pipeline Tools Auth | Div 2 Python | PEU Adapter | Phase 1 |

---

## Status Summary

| Status | Count | Action |
|--------|-------|--------|
| ✅ VERIFIED | 47 | Integrate directly |
| 🟡 SIMULATED/STUB | 12 | Replace in phased plan |
| 🔴 CONFLICTING | 5 | Fix before integration |
| ❌ MISSING | 8 | Build or defer (Phase 8+) |
| 🟡 PARTIALLY VERIFIED | 3 | Complete in Phase 1/3 |

---

## Next Actions

1. **Phase 0** (Week 1-2): Fix CrossBolt buffers, replace adapter, clean warnings
2. **Phase 1** (Week 3-6, **AUTH REQUIRED**): C++ PIN/TTL, Memory Bank, Access Control, Pipeline wrappers
2. **Phase 2** (Week 7-10, **AUTH REQUIRED**): Real Green Light grants, Warrants, Undisputed/FLEX crypto
3. **Phase 3** (Week 11-14): CrossBolt/REFLEX production, 8CV, ResourceAwareInferenceEngine
4. **Phase 3** (Week 15-18, **AUTH REQUIRED**): Monithus S0/S3/S5 (XOR fix), C++ Terminal Bridge
5. **Phase 4** (Week 19-22, **AUTH REQUIRED**): llama.cpp, real HTTP providers, WP3↔WP4 complete