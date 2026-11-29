# Mission 025 — Proposed Implementation Sequence
## Dependency-Ordered, Authorization-Gated Plan

**Date**: 2026-11-24  
**Scope**: AI-FlowStation Division 5 → MexiFLOW Industrial  
**Baseline**: Mission 022/023 Complete (111/111 tests passing)  
**Architecture**: Scoped Fusion (flat single-process + operator shell)  

---

## Implementation Stages Overview

| Stage | Duration | Focus | Authorization | Key Deliverable |
|-------|----------|-------|---------------|-----------------|
| **0** | Week 1-2 | Baseline & Critical Defects | None | Secure baseline |
| **1** | Week 3-6 | Operator Authentication | **Required** | PIN/TTL, Memory Bank, Access Control |
| **2** | Week 7-10 | PEU Grant Verification | **Required** | Real Green Light, Warrants, Undisputed, FLEX |
| **3** | Week 11-14 | Governance & Resources | None | CrossBolt, REFLEX, 8CV, WP3↔WP4 |
| **3b** | Week 15-18 | Proof/Execution + Bridge | **Required** | Monithus S0/S3/S5, Terminal Bridge |
| **4** | Week 19-22 | Native Inference | **Required** | llama.cpp, WP3↔WP4, Resource-Aware |
| **5** | Week 23+ | Sovereign Mesh | **Required** | Optional (if scope expands) |

---

## Stage 0: Baseline & Critical Defects (Week 1-2) — NO AUTHORIZATION REQUIRED

### Objective
Confirm repository, branch, commit, tests and interface contracts. Fix critical security defects.

### Tasks

| Task | File | Effort | Acceptance |
|------|------|--------|------------|
| Confirm repo, branch, commit, tests | `AI-FlowStation` repo | 4 hrs | Branch `mission/001-foundation`, HEAD `4c45280` |
| Fix CrossBolt pin_a_input buffer (145→146) | `src/fc_flow/fc_flow_adapter.cpp:38,50,135` | 4 hrs | Zero buffer warnings |
| Fix CrossBolt bolt_input buffer (73→74) | `src/fc_flow/fc_flow_adapter.cpp:78,87,182` | 4 hrs | Zero buffer warnings |
| Replace CrossBolt adapter with Div 4 wrapper | `src/fc_flow/fc_flow_adapter.cpp` | 1 day | Uses Div 4 `fire_crossbolt()`/`verify_crossbolt()` |
| Clean compiler warnings (40+) | All source | 2 days | Zero warnings on clean build |
| Audit PEU Adapter stub behavior | `src/peu/peu_adapter.cpp` | 1 day | Documented limitations |

### Exit Criteria
- ✅ Clean build (zero errors, zero warnings)
- ✅ 111/111 tests pass
- ✅ CrossBolt buffer overruns eliminated
- ✅ PEU stub behavior documented

---

## Stage 1: C++ Authorization Primitives (Week 3-6) — **AUTHORIZATION REQUIRED**

### Objective
Port Division 2 authentication and access control to C++ for Division 5 core components.

### Prerequisites
- ✅ Stage 0 complete
- 🔐 **Operator authorization**

### 1.1 PIN/TTL Authentication (C++) — Week 3-4

| Task | Component | Effort | Acceptance |
|------|-----------|--------|------------|
| PBKDF2-SHA256 (260K iterations) | `src/auth/pin_ttl.cpp` | 3 days | Matches Div 2 `auth.py` |
| 6-digit PIN setup/verify | `src/auth/pin_ttl.cpp` | 2 days | 3-attempt lockout, 4hr TTL |
| Session file persistence | `src/auth/session.cpp` | 2 days | `.pin` + `.session` files |
| ShellManager integration | `src/operator/shell.cpp` | 2 days | `create_session()` requires PIN |
| ExecutionConsole integration | `src/execution/console.cpp` | 2 days | Pipeline auth uses PIN/TTL |
| Unit tests | `test_pin_ttl.cpp` | 1 day | 100% coverage |

**Dependencies**: Div 2 `auth.py`, OpenSSL `PKCS5_PBKDF2_HMAC`

### 1.2 AI Memory Bank (C++) — Week 4-5

| Task | Component | Effort | Acceptance |
|------|-----------|--------|------------|
| SQLite schema (sessions, context, approved) | `src/memory/memory_bank.cpp` | 3 days | Matches Div 2 `memory_bank.py` |
| Encryption at rest (libsodium) | `src/memory/crypto.cpp` | 2 days | `libsodium` or `OpenSSL` |
| Session-scoped context isolation | `src/memory/memory_bank.cpp` | 2 days | `clock_in`/`clock_out` lifecycle |
| ExecutionConsole integration | `src/execution/console.cpp` | 2 days | Memory Depot provenance queries |
| Unit tests | `test_memory_bank.cpp` | 1 day | 100% coverage |

**Dependencies**: `sqlite3`, `libsodium` (or OpenSSL EVP)

### 1.3 AI Access Control (C++) — Week 5-6

| Task | Component | Effort | Acceptance |
|------|-----------|--------|------------|
| Per-room access levels (none/surface/read) | `src/auth/ai_access.cpp` | 3 days | Matches Div 2 `access_control.py` |
| Interactive approval prompt | `src/auth/ai_access.cpp` | 2 days | Surface/read/deny with confirmation |
| Audit logging (JSON) | `src/auth/audit.cpp` | 2 days | All checks logged |
| ExecutionConsole integration | `src/execution/console.cpp` | 2 days | AI access checks in pipeline |
| Unit tests | `test_ai_access.cpp` | 1 day | 100% coverage |

### 1.4 Pipeline Authorization Wrappers — Week 6

| Task | Component | Effort | Acceptance |
|------|-----------|--------|------------|
| C++ wrapper for `flow_lock.py` | `src/pipeline/wrappers.cpp` | 2 days | `make lock` requires PIN/TTL |
| C++ wrapper for `flow_split.py` | `src/pipeline/wrappers.cpp` | 1 day | `make split` requires auth |
| C++ wrapper for `flow_sort.py` | `src/pipeline/wrappers.cpp` | 1 day | `make sort` requires auth |
| C++ wrapper for `flow_integrate.py` | `src/pipeline/wrappers.cpp` | 2 days | `make integrate` requires auth |
| PEU Adapter integration | `src/peu/peu_adapter.cpp` | 2 days | Wrappers call `authenticate_operator()` |

### Stage 1 Exit Criteria
- ✅ PIN/TTL auth working in ShellManager + ExecutionConsole
- ✅ AI Memory Bank operational (SQLite + encryption)
- ✅ AI Access Control operational (interactive prompts)
- ✅ All Python pipeline tools require C++ authorization
- ✅ 100% unit test coverage for new C++ auth code
- ✅ All 111+ new tests pass

---

## Stage 2: PEU Grant Verification (Week 7-10) — **AUTHORIZATION REQUIRED**

### Objective
Replace PEU Adapter stubs with real cryptographic Green Light grants, Warrant validation, Undisputed Coin verification, and FLEX Token verification.

### Prerequisites
- ✅ Stage 1 complete
- 🔐 **Operator authorization**

### 2.1 Room 2 Ed25519 Key Management — Week 7

| Task | Component | Effort | Acceptance |
|------|-----------|--------|------------|
| Key generation (Ed25519) | `src/peu/keys.cpp` | 2 days | `libsodium` `crypto_sign_keypair` |
| Secure storage (mlock'd) | `src/peu/keys.cpp` | 2 days | Private key never in swap |
| Key rotation protocol | `src/peu/keys.cpp` | 2 days | Rotation with audit trail |
| Public key distribution | `src/peu/keys.cpp` | 1 day | Room 0 receives copy |

### 2.2 Cryptographic Green Light Grants — Week 7-8

| Task | Component | Effort | Acceptance |
|------|-----------|--------|------------|
| Grant structure (GL_001_<ms>) | `src/peu/green_light.cpp` | 3 days | `gl_id, session_id, target_id, action, judge_sig, warrant_id, issued_by:2, expires_at` |
| Warrant linkage | `src/peu/green_light.cpp` | 2 days | Grant references warrant_id |
| Judge signature (Ed25519) | `src/peu/green_light.cpp` | 2 days | Room 2 key signs grant |
| Scope enforcement | `src/peu/green_light.cpp` | 2 days | Grant for "ai_inference:req-123" ≠ "shell_execute_privileged" |
| Replay protection (nonce) | `src/peu/green_light.cpp` | 2 days | Nonce in grant, verified by executor |
| Revocation API | `src/peu/green_light.cpp` | 2 days | Revoke before expiry |

### 2.3 Cryptographic Warrant Validation — Week 8

| Task | Component | Effort | Acceptance |
|------|-----------|--------|------------|
| Warrant structure verification | `src/peu/warrant.cpp` | 2 days | `issued_by==2`, evidence_hash, judge_sig, copy_to=0 |
| Evidence hash verification | `src/peu/warrant.cpp` | 2 days | SHA-256 of evidence packet |
| Judge signature verification | `src/peu/warrant.cpp` | 2 days | Ed25519 verify with Room 2 public key |
| Expiration checking | `src/peu/warrant.cpp` | 1 day | 24hr default, configurable |

### 2.4 Undisputed Coin Verification — Week 9

| Task | Component | Effort | Acceptance |
|------|-----------|--------|------------|
| 6-component HMAC verification | `src/peu/undisputed.cpp` | 3 days | Master secret + DNA + cycle + room + entropy + tick_salt |
| Decoy layer detection | `src/peu/undisputed.cpp` | 2 days | Detect decoy vs real derivation |
| Tick salt validation (0.27s) | `src/peu/undisputed.cpp` | 2 days | Timestamp freshness |
| Dissolve vs Deny handling | `src/peu/undisputed.cpp` | 2 days | Deny → SIT routing |

### 2.5 FLEX Token Verification — Week 9-10

| Task | Component | Effort | Acceptance |
|------|-----------|--------|------------|
| HMAC-SHA256 verification | `src/peu/flex.cpp` | 2 days | Constant-time compare |
| 30-second TTL enforcement | `src/peu/flex.cpp` | 1 day | Expired = invalid |
| Two-factor validation | `src/peu/flex.cpp` | 2 days | factor_one (source) + factor_two (HMAC) |
| Room-to-room binding | `src/peu/flex.cpp` | 1 day | Source/target in hash |

### Stage 2 Exit Criteria
- ✅ Room 2 Ed25519 keys generated, stored, rotated
- ✅ Green Light grants cryptographically signed by Room 2
- ✅ Warrant validation with evidence hash + judge signature
- ✅ Undisputed Coin 6-component HMAC verification
- ✅ FLEX Token HMAC-SHA256 + TTL + two-factor
- ✅ All PEU Adapter stubs replaced with real crypto
- ✅ Negative tests: forged grant = DENY, expired grant = DENY, wrong issuer = DENY
- ✅ All 111+ existing tests + 20+ new crypto tests pass

---

## Stage 3: Governance & Resource Scheduling (Week 11-14) — NO AUTHORIZATION

### 3.1 CrossBolt Production (Div 4) — Week 11

| Task | Component | Effort | Acceptance |
|------|-----------|--------|------------|
| Replace Div 5 adapter with Div 4 wrapper | `src/fc_flow/fc_flow_adapter.cpp` | 1 day | Uses Div 4 `fire_crossbolt()`/`verify_crossbolt()` |
| libsodium integration | `src/fc_flow/fc_flow_adapter.cpp` | 1 day | `crypto_auth_hmacsha256`, `crypto_hash_sha256` |
| Constant-time compare | `src/fc_flow/fc_flow_adapter.cpp` | 4 hrs | `sodium_memcmp` |
| Buffer size correctness | `src/fc_flow/fc_flow_adapter.cpp` | 4 hrs | 146/50/74 byte buffers |
| Unit tests | `test_crossbolt_production.cpp` | 1 day | 100% coverage |

### 3.2 REFLEX Production (Div 4) — Week 11-12

| Task | Component | Effort | Acceptance |
|------|-----------|--------|------------|
| Wrap Div 4 REFLEX | `src/fc_flow/fc_flow_adapter.cpp` | 1 day | Sub-5ms halt, atomic bitmask |
| Key wipe on halt | `src/fc_flow/fc_flow_adapter.cpp` | 4 hrs | `sodium_memzero` |
| Emergency broadcast halt | `src/fc_flow/fc_flow_adapter.cpp` | 4 hrs | All sectors stopped |
| Manual reset only | `src/fc_flow/fc_flow_adapter.cpp` | 4 hrs | No auto-recovery |

### 3.3 8CV Resource Scheduling (Div 1) — Week 12-13

| Task | Component | Effort | Acceptance |
|------|-----------|--------|------------|
| Port 8CV Engine | `src/native_ai/eight_cv.cpp` | 3 days | 0.27s tick, 6 rooms, figure-8 flow |
| Energy Bank + Stabilizer | `src/native_ai/energy_bank.cpp` | 2 days | 6×300 units, 50/room/tick tax |
| Figure-8 Token Flow | `src/native_ai/fc_flow_core.cpp` | 2 days | Top↔Bottom loops, S3 shared |
| Background Refill | `src/native_ai/energy_bank.cpp` | 2 days | Cookie Monster + TuRF (off hot path) |
| Predator Validation | `src/native_ai/eight_cv.cpp` | 2 days | Every tick, live not reactive |
| ComputeResource Integration | `src/native_ai/compute_resource.cpp` | 2 days | 8CV queries real hardware detection |

### 3.4 WP3↔WP4 Resource-Aware Inference (Architectural Redesign) — Week 14

| Task | Component | Effort | Acceptance |
|------|-----------|--------|------------|
| ResourceAwareInferenceEngine design | `src/native_ai/resource_aware_engine.hpp` | 2 days | Architecture doc |
| Pre-load resource check | `src/native_ai/resource_aware_engine.cpp` | 3 days | `can_load_model()` before load |
| Session resource binding | `src/native_ai/resource_aware_engine.cpp` | 2 days | Session ↔ ComputeResource session |
| Fallback on resource exhaustion | `src/native_ai/resource_aware_engine.cpp` | 2 days | Auto-select smaller model |
| Token budget enforcement | `src/native_ai/resource_aware_engine.cpp` | 2 days | Track tokens vs session limits |
| Real-time pressure feedback | `src/native_ai/resource_aware_engine.cpp` | 2 days | Background monitoring → backpressure |

---

## Stage 3b: Proof/Execution + Terminal Bridge (Week 15-18) — **AUTHORIZATION REQUIRED**

### 3b.1 Monithus Proof Engine (S0) — Week 15

| Task | Component | Effort | Acceptance |
|------|-----------|--------|------------|
| Port Proof Engine | `src/triage/proof_engine.cpp` | 3 days | 6-comp HMAC-SHA256, authority_id key |
| **Fix XOR Signature Bug** | `src/triage/proof_engine.cpp` | 2 days | HMAC(master_secret, "DOMAIN" \| VectorA \| VectorB \| cycle \| command_hash) |
| Vector A Generation | `src/triage/proof_engine.cpp` | 2 days | 6-comp HMAC + tick_salt |
| Proof Signature | `src/triage/proof_engine.cpp` | 2 days | HMAC(master_secret, "MONITHUS_PROOF_V1" \| A \| B \| cycle \| command_hash) |
| Unit tests | `test_proof_engine.cpp` | 1 day | 100% coverage |

**Critical**: Must fix XOR bug in Division 3 source FIRST, then port.

### 3b.2 Monithus Crossover Node (S3) — Week 15-16

| Task | Component | Effort | Acceptance |
|------|-----------|--------|------------|
| Port Crossover Node | `src/triage/crossover_node.cpp` | 2 days | SHA-256 Vector B, cycle match + 1000ms timing |
| Heterogeneous Validation | `src/triage/crossover_node.cpp` | 2 days | HMAC (Vector A) vs SHA-256 (Vector B) |
| Vector B Generation | `src/triage/crossover_node.cpp` | 2 days | SHA-256(cycle + sector + challenge) |
| Unit tests | `test_crossover_node.cpp` | 1 day | 100% coverage |

### 3b.3 Monithus Executor Node (S5) — Week 16-17

| Task | Component | Effort | Acceptance |
|------|-----------|--------|------------|
| Port Executor Node | `src/triage/executor_node.cpp` | 3 days | Order-bound, proof verify → freshness → HW callback |
| Fix Proof Verification | `src/triage/executor_node.cpp` | 2 days | HMAC(master_secret, "DOMAIN" \| A \| B \| cycle \| command_hash) |
| Hardware Callback Framework | `src/triage/executor_node.cpp` | 2 days | Register by CommandType |
| Surgical Halt | `src/triage/executor_node.cpp` | 2 days | Blocks all HW, manual override |
| Unit tests | `test_executor_node.cpp` | 1 day | 100% coverage |

### 3b.4 Minimal C++ Terminal Bridge — Week 17-18

| Task | Component | Effort | Acceptance |
|------|-----------|--------|------------|
| WebSocket Server (C++) | `src/terminal/ws_server.cpp` | 3 days | Port 8081, PTY bridge |
| PTY Session Management | `src/terminal/pty_bridge.cpp` | 3 days | Forkpty, resize, I/O |
| Session Bridge Protocol | `src/terminal/protocol.cpp` | 2 days | JSON-RPC over WebSocket |
| ShellManager Integration | `src/operator/shell.cpp` | 2 days | Bridge creates PTY sessions |
| PEU Auth on Bridge | `src/terminal/ws_server.cpp` | 2 days | PEU Adapter `authenticate_operator` |

---

## Stage 4: Native Inference (Week 19-22) — **AUTHORIZATION REQUIRED**

### 4.1 llama.cpp Integration — Week 19-20

| Task | Component | Effort | Acceptance |
|------|-----------|--------|------------|
| FetchContent llama.cpp | `CMakeLists.txt` | 1 day | llama.cpp v1.0+ as dependency |
| Real LlamaCppProvider | `src/native_ai/llama_cpp_provider.cpp` | 5 days | `llama_model_load_from_file`, `llama_eval`, `llama_sample` |
| Real Token Streaming | `src/native_ai/llama_cpp_provider.cpp` | 3 days | Callback per token via `llama_sample` |
| Real Token Counting | `src/native_ai/llama_cpp_provider.cpp` | 2 days | `llama_tokenize` for prompt/completion |
| Model Loading (.gguf) | `src/native_ai/llama_cpp_provider.cpp` | 2 days | File validation, memory mapping |
| KV Cache Management | `src/native_ai/llama_cpp_provider.cpp` | 2 days | Context window management |

**Dependencies**: llama.cpp (FetchContent), `ggml` (included in llama.cpp)

### 4.2 Real HTTP Providers — Week 20

| Task | Component | Effort | Acceptance |
|------|-----------|--------|------------|
| libcurl Integration | `src/native_ai/http_client.cpp` | 3 days | Real HTTP POST/streaming |
| OpenAIProvider Real | `src/native_ai/model_provider.cpp` | 2 days | Real API calls, streaming |
| AnthropicProvider Real | `src/native_ai/model_provider.cpp` | 2 days | Real API calls, streaming |
| API Key Management | `src/auth/api_keys.cpp` | 2 days | Secure storage, rotation |
| Cert Pinning | `src/native_ai/http_client.cpp` | 2 days | CA pinning for providers |

**Dependencies**: `libcurl4-openssl-dev`, `nlohmann-json3-dev`

### 4.3 WP3↔WP4 Resource-Aware Completion — Week 21-22

| Task | Component | Effort | Acceptance |
|------|-----------|--------|------------|
| Real-time Resource Pressure | `src/native_ai/resource_aware_engine.cpp` | 3 days | Background monitoring → backpressure |
| Thermal Throttling Awareness | `src/native_ai/compute_resource.cpp` | 2 days | CPU temp → reduce inference threads |
| Battery/Power Monitoring | `src/native_ai/compute_resource.cpp` | 2 days | Android/Termux battery API |
| Graceful Degradation | `src/native_ai/resource_aware_engine.cpp` | 2 days | OOM → auto-select smaller model |
| Session Resource Accounting | `src/native_ai/resource_aware_engine.cpp` | 2 days | Tokens tracked against limits |

---

## Stage 5: First Demonstrator (Week 23-26)

### Demonstrator Requirements (Per Living Build Brief)

| Capability | Implementation | Stage |
|------------|----------------|-------|
| Equipment Registry | Model Registry + Persistence | Stage 3 |
| Live/Simulated Telemetry | Hardware Detection + Streaming | Stage 0 + Stage 3 |
| Calibration/Normalization | Execution Console Pipeline | Stage 1 |
| Event Correlation | Monithus S3 + S5 | Stage 3b |
| Specialist AI Analysis | WP3 llama.cpp | Stage 4 |
| Independent Validation | Monithus S0/S5 + CrossBolt | Stage 3b |
| Memory Persistence | AI Memory Bank + LogicLock | Stage 1 + Stage 5 |
| Operator Review | Execution Console + Terminal Bridge | Stage 1 + 3b |
| Governed Authorization | PEU Green Light + Warrants | Stage 2 |

### Demonstrator Exit Criteria
- ✅ Equipment registry with live/simulated telemetry (clearly identified)
- ✅ Calibration pipeline with operator review
- ✅ Event correlation with specialist AI analysis
- ✅ Independent validation (Monithus + CrossBolt)
- ✅ Memory persistence with operator review
- ✅ Governed authorization boundaries demonstrated

---

## Authorization Gates Summary

| Gate | Stage | Required | Artifacts |
|------|-------|-------------|-----------|
| Gate 1 | Stage 1 | Operator | Stage 0 exit criteria met |
| Gate 2 | Stage 2 | Operator | Stage 1 exit criteria met |
| Gate 3 | Stage 3b | Operator | Stage 3 exit criteria met |
| Gate 4 | Stage 4 | Operator | Stage 3b exit criteria met |
| Gate 5 | Stage 5 | Operator + Review | Stage 4 exit criteria + demonstrator req |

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

### External Services (Stage 4+)
| Service | Purpose | Authorization |
|---------|---------|---------------|
| OpenAI API | GPT-4o inference | API key required |
| Anthropic API | Claude inference | API key required |
| Hugging Face | Model downloads | Token required (for gated models) |

---

## Risk Register

| Risk | Likelihood | Impact | Mitigation |
|------|------------|--------|------------|
| llama.cpp ARM64 build issues | Medium | High | Test early (Stage 0), have x86 fallback |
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
| Build Success Rate | 100% | Clean builds on all platforms |
| Test Pass Rate | 100% | All unit + integration tests pass |
| Critical Security Defects | 0 | No buffer overruns, no auth bypasses |
| Inference Latency (llama.cpp 7B) | < 100ms/token | ARM64, 8GB RAM |
| Inference Latency (OpenAI) | < 2s first token | Network dependent |
| Resource-Aware Fallback | < 500ms | OOM → smaller model auto-select |
| Authorization Decision | < 10ms | PEU Adapter Green Light check |
| Build Time (clean) | < 5 min | GCC 14, Ninja, 8 cores |

---

## Conclusion

This roadmap provides a **dependency-ordered, authorization-gated path** from Mission 022's forensic baseline to a **secure, live-inference-capable MexiFLOW Industrial** with real cryptographic governance.

**Critical Path**: Stage 0 → Stage 1 (Auth) → Stage 2 (Auth) → Stage 3 → Stage 3b (Auth) → Stage 4 (Auth) → Stage 5

**Total Estimated Duration**: 22 weeks to live inference with cryptographic governance.

**Scope Discipline**: Explicitly excludes War Mode, Scramble Boot, Memory Depot, full browser terminal — per Living Build Brief and architectural review.

**Next Step**: Operator authorization for **Stage 1 (C++ Authorization Primitives)**.