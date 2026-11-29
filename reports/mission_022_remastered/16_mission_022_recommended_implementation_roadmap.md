# Mission 022 — Recommended Implementation Roadmap
## Dependency-Ordered, Authorization-Gated Plan for Division 5 Fusion

**Date**: 2026-11-24  
**Scope**: Division 5 (AI-FlowStation) post-Mission 021/022  
**Architecture**: Scoped Fusion (flat single-process + operator shell)  
**Crypto**: Single suite (recommend libsodium)  
**Authority**: Room 2 (Justice Py) sole Green Light issuer  

---

## Roadmap Overview

| Phase | Duration | Focus | Authorization | Key Deliverable |
|-------|----------|-------|---------------|-----------------|
| **0** | Week 1-2 | Critical Fixes | None | Secure baseline |
| **1** | Week 3-6 | C++ Auth Primitives | **Required** | PIN/TTL, Memory Bank, Access Control |
| **2** | Week 7-10 | Cryptographic Grants | **Required** | Real Green Light, Warrants, Undisputed, FLEX |
| **3** | Week 11-14 | Mesh Crypto + Resource Scheduling | None | CrossBolt, REFLEX, 8CV |
| **4** | Week 15-18 | Proof/Execution + Minimal Terminal | **Required** | Monithus, C++ Terminal Bridge |
| **5** | Week 19-22 | WP3 Runtime + Resource-Aware Inference | **Required** | llama.cpp, WP3↔WP4 |
| **6** | Week 23+ | Sovereign Mesh (Optional) | **Required** | Scramble Boot, War Mode, Memory Depot |

---

## Phase 0: Critical Fixes (Week 1-2) — NO AUTHORIZATION REQUIRED

### Objective
Fix critical security defects and code quality issues before any feature work.

### Tasks

| Task | File | Effort | Acceptance Criteria |
|------|------|--------|---------------------|
| Fix CrossBolt pin_a_input buffer (145→146) | `fc_flow_adapter.cpp:38,50,135` | 4 hours | Build passes, no buffer warnings |
| Fix CrossBolt bolt_input buffer (73→74) | `fc_flow_adapter.cpp:78,87,182` | 4 hours | Build passes, no buffer warnings |
| Replace CrossBolt reimplementation with Div 4 wrapper | `fc_flow_adapter.cpp` | 1 day | Uses Div 4 `fire_crossbolt()`/`verify_crossbolt()` |
| Clean compiler warnings (40+) | All source files | 2 days | Zero warnings on clean build |
| Audit PEU Adapter stub behavior | `peu_adapter.cpp` | 1 day | Documented stub limitations |
| Verify all 111 tests still pass | Test suite | 4 hours | 111/111 pass |

### Exit Criteria
- ✅ Clean build (zero errors, zero warnings)
- ✅ 111/111 tests pass
- ✅ CrossBolt buffer overruns eliminated
- ✅ PEU stub behavior documented

---

## Phase 1: C++ Authorization Primitives (Week 3-6) — **AUTHORIZATION REQUIRED**

### Objective
Port Division 2 authentication and access control to C++ for use by Division 5 core components.

### Prerequisites
- ✅ Phase 0 complete
- 🔐 **Operator authorization for Phase 1**

### Tasks

#### 1.1 PIN/TTL Authentication (C++) — Week 3-4
| Task | Component | Effort | Acceptance Criteria |
|------|-----------|--------|---------------------|
| PBKDF2-SHA256 (260K iterations) | New `src/auth/pin_ttl.cpp` | 3 days | Matches Div 2 `auth.py` exactly |
| 6-digit PIN setup/verify | `src/auth/pin_ttl.cpp` | 2 days | 3-attempt lockout, 4hr TTL |
| Session file persistence | `src/auth/session.cpp` | 2 days | `.pin` + `.session` files |
| C++ ShellManager integration | `shell.cpp` | 2 days | `create_session()` requires PIN |
| C++ ExecutionConsole integration | `console.cpp` | 2 days | Pipeline auth uses PIN/TTL |
| Unit tests | `test_pin_ttl.cpp` | 1 day | 100% coverage |

**Dependencies**: Div 2 `auth.py` (reference), OpenSSL `PKCS5_PBKDF2_HMAC`

#### 1.2 AI Memory Bank (C++) — Week 4-5
| Task | Component | Effort | Acceptance Criteria |
|------|-----------|--------|---------------------|
| SQLite schema (sessions, context, approved) | `src/memory/memory_bank.cpp` | 3 days | Matches Div 2 `memory_bank.py` |
| Fernet encryption at rest | `src/memory/crypto.cpp` | 2 days | Uses `libsodium` or `OpenSSL` |
| Session-scoped context isolation | `src/memory/memory_bank.cpp` | 2 days | `clock_in`/`clock_out` lifecycle |
| ExecutionConsole integration | `console.cpp` | 2 days | Memory Depot provenance queries |
| Unit tests | `test_memory_bank.cpp` | 1 day | 100% coverage |

**Dependencies**: `sqlite3`, `libsodium` (or OpenSSL EVP)

#### 1.3 AI Access Control (C++) — Week 5-6
| Task | Component | Effort | Acceptance Criteria |
|------|-----------|--------|---------------------|
| Per-room access levels (none/surface/read) | `src/auth/ai_access.cpp` | 3 days | Matches Div 2 `access_control.py` |
| Interactive approval prompt (C++) | `src/auth/ai_access.cpp` | 2 days | Surface/read/deny with confirmation |
| Audit logging (JSON) | `src/auth/audit.cpp` | 2 days | All checks logged |
| ExecutionConsole integration | `console.cpp` | 2 days | AI access checks in pipeline |
| Unit tests | `test_ai_access.cpp` | 1 day | 100% coverage |

#### 1.4 Pipeline Authorization Wrappers — Week 6
| Task | Component | Effort | Acceptance Criteria |
|------|-----------|--------|---------------------|
| C++ auth wrappers for `flow_lock.py` | `src/pipeline/wrappers.cpp` | 2 days | `make lock` requires PIN/TTL |
| C++ auth wrappers for `flow_split.py` | `src/pipeline/wrappers.cpp` | 1 day | `make split` requires auth |
| C++ auth wrappers for `flow_sort.py` | `src/pipeline/wrappers.cpp` | 1 day | `make sort` requires auth |
| C++ auth wrappers for `flow_integrate.py` | `src/pipeline/wrappers.cpp` | 2 days | `make integrate` requires auth |
| PEU Adapter integration | `peu_adapter.cpp` | 2 days | Wrappers call `authenticate_operator()` |

### Phase 1 Exit Criteria
- ✅ PIN/TTL auth working in ShellManager + ExecutionConsole
- ✅ AI Memory Bank operational (SQLite + encryption)
- ✅ AI Access Control operational (interactive prompts)
- ✅ All Python pipeline tools require C++ authorization
- ✅ 100% unit test coverage for new C++ auth code
- ✅ All 111+ new tests pass

---

## Phase 2: Cryptographic Grants (Week 7-10) — **AUTHORIZATION REQUIRED**

### Objective
Replace PEU Adapter stubs with real cryptographic Green Light grants, Warrant validation, Undisputed Coin verification, and FLEX Token verification.

### Prerequisites
- ✅ Phase 1 complete
- 🔐 **Operator authorization for Phase 2**

### Tasks

#### 2.1 Room 2 Ed25519 Key Management — Week 7
| Task | Component | Effort | Acceptance Criteria |
|------|-----------|--------|---------------------|
| Key generation (Ed25519) | `src/peu/keys.cpp` | 2 days | `libsodium` `crypto_sign_keypair` |
| Secure storage (mlock'd) | `src/peu/keys.cpp` | 2 days | Private key never in swap |
| Key rotation protocol | `src/peu/keys.cpp` | 2 days | Rotation with audit trail |
| Public key distribution | `src/peu/keys.cpp` | 1 day | Room 0 receives copy |

**Dependencies**: `libsodium` `crypto_sign_*`

#### 2.2 Cryptographic Green Light Grants — Week 7-8
| Task | Component | Effort | Acceptance Criteria |
|------|-----------|--------|---------------------|
| Grant structure (GL_001_<ms>) | `src/peu/green_light.cpp` | 3 days | `gl_id, session_id, target_id, action, judge_sig, warrant_id, issued_by:2, expires_at` |
| Warrant linkage | `src/peu/green_light.cpp` | 2 days | Grant references warrant_id |
| Judge signature (Ed25519) | `src/peu/green_light.cpp` | 2 days | Room 2 key signs grant |
| Scope enforcement | `src/peu/green_light.cpp` | 2 days | Grant for "ai_inference:req-123" ≠ "shell_execute_privileged" |
| Replay protection (nonce) | `src/peu/green_light.cpp` | 2 days | Nonce in grant, verified by executor |
| Revocation API | `src/peu/green_light.cpp` | 2 days | Revoke before expiry |

#### 2.3 Cryptographic Warrant Validation — Week 8
| Task | Component | Effort | Acceptance Criteria |
|------|-----------|--------|---------------------|
| Warrant structure verification | `src/peu/warrant.cpp` | 2 days | `issued_by==2`, evidence_hash, judge_sig, copy_to=0 |
| Evidence hash verification | `src/peu/warrant.cpp` | 2 days | SHA-256 of evidence packet |
| Judge signature verification | `src/peu/warrant.cpp` | 2 days | Ed25519 verify with Room 2 public key |
| Expiration checking | `src/peu/warrant.cpp` | 1 day | 24hr default, configurable |

#### 2.4 Undisputed Coin Verification — Week 9
| Task | Component | Effort | Acceptance Criteria |
|------|-----------|--------|---------------------|
| 6-component HMAC verification | `src/peu/undisputed.cpp` | 3 days | Master secret + DNA + cycle + room + entropy + tick_salt |
| Decoy layer detection | `src/peu/undisputed.cpp` | 2 days | Detect decoy vs real derivation |
| Tick salt validation (0.27s) | `src/peu/undisputed.cpp` | 2 days | Timestamp freshness |
| Dissolve vs Deny handling | `src/peu/undisputed.cpp` | 2 days | Deny → SIT routing |

#### 2.5 FLEX Token Verification — Week 9-10
| Task | Component | Effort | Acceptance Criteria |
|------|-----------|--------|---------------------|
| HMAC-SHA256 verification | `src/peu/flex.cpp` | 2 days | Constant-time compare |
| 30-second TTL enforcement | `src/peu/flex.cpp` | 1 day | Expired = invalid |
| Two-factor validation | `src/peu/flex.cpp` | 2 days | factor_one (source) + factor_two (HMAC) |
| Room-to-room binding | `src/peu/flex.cpp` | 1 day | Source/target in hash |

### Phase 2 Exit Criteria
- ✅ Room 2 Ed25519 keys generated, stored, rotated
- ✅ Green Light grants cryptographically signed by Room 2
- ✅ Warrant validation with evidence hash + judge signature
- ✅ Undisputed Coin 6-component HMAC verification
- ✅ FLEX Token HMAC-SHA256 + TTL + two-factor
- ✅ All PEU Adapter stubs replaced with real crypto
- ✅ Negative tests: forged grant = DENY, expired grant = DENY, wrong issuer = DENY
- ✅ All 111+ existing tests + 20+ new crypto tests pass

---

## Phase 3: Mesh Crypto + Resource Scheduling (Week 11-14) — NO AUTHORIZATION

### Objective
Replace FC_FLOW/Triage adapters with production Div 4/Div 3 implementations. Implement 8CV resource scheduling.

### Tasks

#### 3.1 CrossBolt Production (Div 4) — Week 11
| Task | Component | Effort | Acceptance Criteria |
|------|-----------|--------|---------------------|
| Replace Div 5 adapter with Div 4 wrapper | `fc_flow_adapter.cpp` | 1 day | Uses Div 4 `fire_crossbolt()`/`verify_crossbolt()` |
| libsodium integration | `fc_flow_adapter.cpp` | 1 day | `crypto_auth_hmacsha256`, `crypto_hash_sha256` |
| Constant-time compare | `fc_flow_adapter.cpp` | 4 hours | `sodium_memcmp` |
| Buffer size correctness | `fc_flow_adapter.cpp` | 4 hours | 146/50/74 byte buffers |
| Unit tests | `test_crossbolt_production.cpp` | 1 day | 100% coverage |

#### 3.2 REFLEX Production (Div 4) — Week 11-12
| Task | Component | Effort | Acceptance Criteria |
|------|-----------|--------|---------------------|
| Wrap Div 4 REFLEX | `fc_flow_adapter.cpp` | 1 day | Sub-5ms halt, atomic bitmask |
| Key wipe on halt | `fc_flow_adapter.cpp` | 4 hours | `sodium_memzero` |
| Emergency broadcast halt | `fc_flow_adapter.cpp` | 4 hours | All sectors stopped |
| Manual reset only | `fc_flow_adapter.cpp` | 4 hours | No auto-recovery |

#### 3.3 8CV Resource Scheduling (Div 1) — Week 12-13
| Task | Component | Effort | Acceptance Criteria |
|------|-----------|--------|---------------------|
| Port 8CV Engine | `src/native_ai/eight_cv.cpp` | 3 days | 0.27s tick, 6 rooms, figure-8 flow |
| Energy Bank + Stabilizer | `src/native_ai/energy_bank.cpp` | 2 days | 6×300 units, 50/room/tick tax |
| Figure-8 Token Flow | `src/native_ai/fc_flow_core.cpp` | 2 days | Top↔Bottom loops, S3 shared |
| Background Refill | `src/native_ai/energy_bank.cpp` | 2 days | Cookie Monster + TuRF (off hot path) |
| Predator Validation | `src/native_ai/eight_cv.cpp` | 2 days | Every tick, live not reactive |
| ComputeResourceManager Integration | `compute_resource.cpp` | 2 days | 8CV queries real hardware detection |

#### 3.4 WP3↔WP4 Integration (Architectural Redesign) — Week 14
| Task | Component | Effort | Acceptance Criteria |
|------|-----------|--------|---------------------|
| ResourceAwareInferenceEngine design | `src/native_ai/resource_aware_engine.hpp` | 2 days | Architecture doc |
| Pre-load resource check | `src/native_ai/resource_aware_engine.cpp` | 3 days | `can_load_model()` before load |
| Session resource binding | `src/native_ai/resource_aware_engine.cpp` | 2 days | Session ↔ ComputeResource session |
| Fallback on resource exhaustion | `src/native_ai/resource_aware_engine.cpp` | 2 days | Auto-select smaller model |
| Token budget enforcement | `src/native_ai/resource_aware_engine.cpp` | 2 days | Track tokens vs session limits |
| Real-time pressure feedback | `src/native_ai/resource_aware_engine.cpp` | 2 days | Background monitoring → backpressure |

### Phase 3 Exit Criteria
- ✅ CrossBolt production (libsodium, correct buffers, constant-time)
- ✅ REFLEX production (sub-5ms, key wipe, emergency halt)
- ✅ 8CV Engine operational (0.27s tick, figure-8, stabilizer, background refill)
- ✅ WP3↔WP4 integrated (ResourceAwareInferenceEngine operational)
- ✅ All 111+ existing tests + 30+ new tests pass

---

## Phase 4: Proof/Execution + Minimal Terminal (Week 15-18) — **AUTHORIZATION REQUIRED**

### Objective
Port Monithus Proof/Execution (Div 3) with real crypto. Implement minimal C++ terminal bridge.

### Prerequisites
- ✅ Phase 3 complete
- 🔐 **Operator authorization for Phase 4**

### Tasks

#### 4.1 Monithus Proof Engine (S0) — Week 15
| Task | Component | Effort | Acceptance Criteria |
|------|-----------|--------|---------------------|
| Port Proof Engine | `src/triage/proof_engine.cpp` | 3 days | 6-comp HMAC-SHA256, authority_id key |
| Fix XOR Signature Bug | `proof_engine.cpp` | 2 days | HMAC(master_secret, "DOMAIN" || VectorA || VectorB || cycle || command_hash) |
| Vector A Generation | `proof_engine.cpp` | 2 days | 6-comp HMAC + tick_salt |
| Proof Signature | `proof_engine.cpp` | 2 days | HMAC(master_secret, "MONITHUS_PROOF_V1" || A || B || cycle || command_hash) |
| Unit tests | `test_proof_engine.cpp` | 1 day | 100% coverage |

#### 4.2 Monithus Crossover Node (S3) — Week 15-16
| Task | Component | Effort | Acceptance Criteria |
|------|-----------|--------|---------------------|
| Port Crossover Node | `src/triage/crossover_node.cpp` | 2 days | SHA-256 Vector B, cycle match + 1000ms timing |
| Heterogeneous Validation | `crossover_node.cpp` | 2 days | HMAC (Vector A) vs SHA-256 (Vector B) |
| Vector B Generation | `crossover_node.cpp` | 2 days | SHA-256(cycle + sector + challenge) |
| Unit tests | `test_crossover_node.cpp` | 1 day | 100% coverage |

#### 4.3 Monithus Executor Node (S5) — Week 16-17
| Task | Component | Effort | Acceptance Criteria |
|------|-----------|--------|---------------------|
| Port Executor Node | `src/triage/executor_node.cpp` | 3 days | Order-bound, proof verify → freshness → HW callback |
| Fix Proof Verification | `executor_node.cpp` | 2 days | HMAC(master_secret, "DOMAIN" || A || B || cycle || command_hash) |
| Hardware Callback Framework | `executor_node.cpp` | 2 days | Register by CommandType |
| Surgical Halt | `executor_node.cpp` | 2 days | Blocks all HW, manual override |
| Unit tests | `test_executor_node.cpp` | 1 day | 100% coverage |

#### 4.4 Minimal C++ Terminal Bridge — Week 17-18
| Task | Component | Effort | Acceptance Criteria |
|------|-----------|--------|---------------------|
| WebSocket Server (C++) | `src/terminal/ws_server.cpp` | 3 days | Port 8081, PTY bridge |
| PTY Session Management | `src/terminal/pty_bridge.cpp` | 3 days | Forkpty, resize, I/O |
| Session Bridge Protocol | `src/terminal/protocol.cpp` | 2 days | JSON-RPC over WebSocket |
| ShellManager Integration | `shell.cpp` | 2 days | Bridge creates PTY sessions |
| PEU Auth on Bridge | `ws_server.cpp` | 2 days | PEU Adapter authenticate_operator |

### Phase 4 Exit Criteria
- ✅ Monithus S0/S3/S5 with real crypto (XOR bug fixed)
- ✅ Minimal C++ Terminal Bridge (WebSocket + PTY)
- ✅ All 111+ existing tests + 40+ new tests pass

---

## Phase 5: WP3 Runtime + Resource-Aware Inference (Week 19-22) — **AUTHORIZATION REQUIRED**

### Objective
Integrate real llama.cpp for live inference. Complete WP3↔WP4 resource-aware integration.

### Prerequisites
- ✅ Phase 4 complete
- 🔐 **Operator authorization for Phase 5**

### Tasks

#### 5.1 llama.cpp Integration — Week 19-20
| Task | Component | Effort | Acceptance Criteria |
|------|-----------|--------|---------------------|
| FetchContent llama.cpp | `CMakeLists.txt` | 1 day | llama.cpp v1.0+ as dependency |
| Real LlamaCppProvider | `src/native_ai/llama_cpp_provider.cpp` | 5 days | `llama_model_load_from_file`, `llama_eval`, `llama_sample` |
| Real Token Streaming | `llama_cpp_provider.cpp` | 3 days | Callback per token via `llama_sample` |
| Real Token Counting | `llama_cpp_provider.cpp` | 2 days | `llama_tokenize` for prompt/completion |
| Model Loading (.gguf) | `llama_cpp_provider.cpp` | 2 days | File validation, memory mapping |
| KV Cache Management | `llama_cpp_provider.cpp` | 2 days | Context window management |

**Dependencies**: llama.cpp (FetchContent), `ggml` (included in llama.cpp)

#### 5.2 Real HTTP Providers — Week 20
| Task | Component | Effort | Acceptance Criteria |
|------|-----------|--------|---------------------|
| libcurl Integration | `src/native_ai/http_client.cpp` | 3 days | Real HTTP POST/streaming |
| OpenAIProvider Real | `model_provider.cpp` | 2 days | Real API calls, streaming |
| AnthropicProvider Real | `model_provider.cpp` | 2 days | Real API calls, streaming |
| API Key Management | `src/auth/api_keys.cpp` | 2 days | Secure storage, rotation |
| Cert Pinning | `http_client.cpp` | 2 days | CA pinning for providers |

**Dependencies**: `libcurl4-openssl-dev`, `nlohmann-json3-dev`

#### 5.3 WP3↔WP4 Resource-Aware Completion — Week 21-22
| Task | Component | Effort | Acceptance Criteria |
|------|-----------|--------|---------------------|
| Real-time Resource Pressure | `resource_aware_engine.cpp` | 3 days | Background monitoring → backpressure |
| Thermal Throttling Awareness | `compute_resource.cpp` | 2 days | CPU temp → reduce inference threads |
| Battery/Power Monitoring | `compute_resource.cpp` | 2 days | Android/Termux battery API |
| Graceful Degradation | `resource_aware_engine.cpp` | 2 days | OOM → auto-select smaller model |
| Session Resource Accounting | `resource_aware_engine.cpp` | 2 days | Tokens tracked against limits |

### Phase 5 Exit Criteria
- ✅ Real llama.cpp inference (load, infer, stream, token counting)
- ✅ Real OpenAI/Anthropic providers (libcurl, cert pinning)
- ✅ Resource-aware inference (pre-check, fallback, pressure feedback)
- ✅ All 111+ existing tests + 50+ new tests pass
- ✅ **Division 5 Runtime: LIVE INFERENCE CAPABLE**

---

## Phase 6: Sovereign Mesh (Week 23+) — **OPTIONAL, AUTHORIZATION REQUIRED**

> **Note**: Only if Division 5 evolves into a sovereign mesh node. Not in current scope per Newtron Challenge 8.

### Tasks (If Authorized)
| Task | Component | Effort | Prerequisites |
|------|-----------|--------|---------------|
| Scramble Boot | `src/mesh/scramble_boot.cpp` | 2 weeks | Div 1 `scramble_boot.cpp`, Unix socket mesh |
| War Mode Engine | `src/mesh/war_mode.cpp` | 2 weeks | Div 1 `war_mode.cpp`, Room 0/2 authority |
| Monithus Recovery | `src/triage/recovery.cpp` | 1 week | Div 1 asset_secured + Div 3 recertification |
| Memory Depot | `src/memory/depot.cpp` | 2 weeks | LogicLock implementation (TBD) |
| Room 0/3/4/5 Capabilities | `src/mesh/rooms/` | 4 weeks | Div 1 room implementations |

> **Decision Gate**: Phase 6 requires explicit operator authorization and architectural review. Not in current scoped architecture.

---

## Authorization Gates Summary

| Gate | Phase | Required From | Artifacts Required |
|------|-------|---------------|-------------------|
| **Gate 1** | Phase 1 | Operator | Phase 0 exit criteria met |
| **Gate 2** | Phase 2 | Operator | Phase 1 exit criteria met |
| **Gate 3** | Phase 4 | Operator | Phase 3 exit criteria met |
| **Gate 4** | Phase 5 | Operator | Phase 4 exit criteria met |
| **Gate 5** | Phase 6 | Operator + Architecture Review | Phase 5 exit criteria + mesh requirement doc |

---

## Resource Requirements

### Hardware (Development)
| Resource | Minimum | Recommended |
|----------|---------|-------------|
| RAM | 8 GB | 16 GB |
| Storage | 20 GB | 50 GB |
| CPU | 4 cores | 8 cores (ARM64) |
| GPU | None | NVIDIA 8GB+ VRAM (for llama.cpp) |

### Dependencies to Install (When Authorized)
```bash
# System dependencies
sudo apt-get install -y \
    libssl-dev \
    libsodium-dev \
    libcurl4-openssl-dev \
    nlohmann-json3-dev \
    sqlite3 libsqlite3-dev \
    cmake ninja-build

# llama.cpp (via FetchContent in CMake)
# No separate install needed
```

### External Services (Phase 5+)
| Service | Purpose | Authorization |
|---------|---------|---------------|
| OpenAI API | GPT-4o inference | API key required |
| Anthropic API | Claude inference | API key required |
| Hugging Face | Model downloads | Token required (for gated models) |

---

## Risk Register

| Risk | Likelihood | Impact | Mitigation |
|------|------------|--------|------------|
| llama.cpp ARM64 build issues | Medium | High | Test early (Phase 0), have x86 fallback |
| libsodium version mismatch | Low | High | Pin version in CMake |
| Division 2 Python deps conflict | Medium | Medium | Use virtualenv, pin versions |
| TypeScript compilation failures | Medium | Medium | Defer browser terminal (Phase 8+) |
| Green Light crypto design flaws | Low | Critical | Peer review, formal verification |
| Monithus XOR fix breaks Div 5 adapter | Medium | High | Fix Div 3 first, then port |
| Operator authorization delays | High | High | Prepare all artifacts in advance |
| llama.cpp model licensing | Low | Legal | Verify GGUF model licenses |

---

## Success Metrics

| Metric | Target | Measurement |
|--------|--------|-------------|
| Build Success Rate | 100% | Clean builds on all supported platforms |
| Test Pass Rate | 100% | All unit + integration tests pass |
| Critical Security Defects | 0 | No buffer overruns, no auth bypasses |
| Inference Latency (llama.cpp 7B) | < 100ms/token | ARM64, 8GB RAM |
| Inference Latency (OpenAI) | < 2s first token | Network dependent |
| Resource-Aware Fallback | < 500ms | OOM → smaller model auto-select |
| Authorization Decision | < 10ms | PEU Adapter Green Light check |
| Build Time (clean) | < 5 min | GCC 14, Ninja, 8 cores |

---

## Conclusion

This roadmap provides a **dependency-ordered, authorization-gated path** from Mission 021's structural baseline to a **secure, live-inference-capable Division 5** with real cryptographic governance.

**Critical Path**: Phase 0 → Phase 1 (Auth Required) → Phase 2 (Auth Required) → Phase 3 → Phase 4 (Auth Required) → Phase 5 (Auth Required)

**Total Estimated Duration**: 22 weeks (5.5 months) to live inference with cryptographic governance.

**Scope Discipline**: Explicitly excludes War Mode, Scramble Boot, Memory Depot, full browser terminal — per Newtron Challenge 8 resolution.

**Next Step**: Operator authorization for **Phase 1 (C++ Authorization Primitives)**.