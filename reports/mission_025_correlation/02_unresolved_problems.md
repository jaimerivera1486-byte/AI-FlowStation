# Mission 025 — Genuine Unresolved Problems

**Date**: 2026-11-24  
**Scope**: Only genuine unresolved problems requiring decisions or new work

---

## Critical Unresolved Problems (Require Decision/Action)

### 1. Monithus XOR Signature Bug — **MUST FIX IN DIVISION 3 FIRST**
- **Location**: `Triage_Monitus-/src/sectors/s5_executor/executor_node.cpp:71-91`
- **Problem**: ExecutorNode verifies proof signature using XOR of witnesses (`witness_a.undisputed_coin ^ witness_b.challenge_hash`) but Proof Engine generates HMAC-SHA256 signature
- **Impact**: Proof verification fundamentally broken; XOR is not a cryptographic signature
- **Required Fix**: In Division 3 source first:
  - Proof Engine: `HMAC(master_secret, "MONITHUS_PROOF_V1" || VectorA || VectorB || cycle || hash(command_payload))`
  - Executor: Verify same HMAC construction with domain separation
  - Add: command-payload binding, nonce/sequence replay protection, hardware callback validation
- **Dependency**: Must fix in Division 3 source BEFORE porting to Division 5 adapter

### 2. CrossBolt Buffer Overruns in Division 5 Adapter
- **Location**: `AI-FlowStation/src/fc_flow/fc_flow_adapter.cpp` (lines 38, 50, 135, 182)
- **Problem**: 
  - `pin_a_input[145]` but needs 146 bytes (offset 138 + 8 = 146)
  - `bolt_input[73]` but needs 74 bytes (offset 73 = out of bounds)
- **Root Cause**: Division 5 reimplements CrossBolt from scratch (NIH) instead of wrapping Division 4 reference
- **Fix**: Replace Division 5 adapter with Division 4 reference wrapper — DO NOT fix buffer sizes in place
- **Division 4 Reference**: Correct buffer sizes (pin_a_input=146, pin_b_input=50, bolt_input=74)

### 3. CrossBolt Adapter NIH Reimplementation
- **Location**: `AI-FlowStation/src/fc_flow/fc_flow_adapter.cpp` (entire CrossBoltValidatorImpl)
- **Problem**: Complete reimplementation of CrossBolt instead of wrapping Division 4 reference
- **Consequences**: Buffer bugs, missing libsodium integration, no constant-time compare, maintenance burden
- **Fix**: Replace entire adapter with thin wrapper around Division 4 `fc_flow::crypto::fire_crossbolt()` / `verify_crossbolt()`

### 4. Monithus XOR Signature Bug — Verification Mismatch
- **Location**: `Triage_Monitus-/src/sectors/s5_executor/executor_node.cpp:71-91`
- **Problem**: 
  - Proof Engine generates: `HMAC(master_secret, VectorA || VectorB || cycle)`
  - Executor verifies: `witness_a.undisputed_coin ^ witness_b.challenge_hash` (XOR)
- **Why XOR is broken**: 
  - Linear operation — attacker who knows one witness can compute the other
  - No command-payload binding (command can be swapped)
  - No domain separation (same XOR used for different command types)
- **Required Fix in Division 3 Source**:
  ```cpp
  // Proof Engine:
  proof_signature = HMAC(master_secret, 
      "MONITHUS_PROOF_V1" || VectorA.undisputed_coin || VectorB.challenge_hash || cycle || hash(command_payload))
  
  // Executor:
  expected = HMAC(master_secret, "MONITHUS_PROOF_V1" || VectorA.undisputed_coin || VectorB.challenge_hash || cycle || hash(command_payload))
  ```

### 5. PEU Adapter Stub — No Cryptographic Grants
- **Location**: `AI-FlowStation/src/peu/peu_adapter.cpp`
- **Current State**: `request_green_light()` matches operation name against allow-list only
- **Missing**: Ed25519 signature verification, warrant linkage, scope enforcement, expiry, nonce/replay protection, revocation
- **Required**: Full cryptographic grant verification per PEU rebrand specification

### 6. FC_FLOW Adapter Buffer Overruns
- **Location**: `src/fc_flow/fc_flow_adapter.cpp` (lines 38, 50, 135, 182)
- **Buffer Overruns**:
  - `pin_a_input[145]` but writes 146 bytes (offset 138 + 8 = 146)
  - `bolt_input[73]` but writes at offset 73 (out of bounds, valid 0-72)
- **Root Cause**: NIH reimplementation instead of wrapping Division 4 reference
- **Fix**: Replace with Division 4 reference wrapper

### 7. FC_FLOW Division 4 FLEX Pin B vs Division 1 FLEX — Protocol Conflict
- **Division 1 FLEX**: HMAC-SHA256 (keyed), 30s TTL, two-factor (source vouches + HMAC verify), room-to-room
- **Division 4 FLEX (Pin B)**: SHA-256 unkeyed, 48-byte fixed, cycle-based, heterogeneous witness for CrossBolt
- **Conflict**: Same name "FLEX", completely different primitives and purposes
- **Resolution**: Document as SEPARATE PROTOCOLS with different purposes; do NOT merge

### 8. Undisputed Coin Protocol Divergence
- **Division 1 (PEU)**: 6 components (secret, DNA, cycle, room, entropy, tick_salt), room_id binding (0-5)
- **Division 4**: 7 components (adds stack_id), sector_id (0-6) + stack_id (0x01/0x02)
- **Conflict**: Different component counts, different binding semantics, different topologies (6-room vs 7-sector)
- **Resolution**: Document as separate protocols for different architectures

### 9. PEU Adapter STUB — No Cryptographic Grants
- **Current**: `request_green_light()` matches operation name against allow-list only
- **Missing**: Ed25519 signature verification, warrant linkage, scope enforcement, expiry, nonce/replay protection, revocation
- **Impact**: Division 5 cannot verify real Green Light grants; structural fail-closed only

### 10. Division 2 Browser Terminal Incomplete
- **Missing**: `server.py` (main entry), `static/` assets (HTML/JS/CSS), Room 3/4 TypeScript panels, LayoutManager, PipelineState
- **Existing**: 22 TypeScript files, 5 Python pipeline tools, Room 1/2 panels
- **Decision**: Defer full browser recovery to Phase 8+; build minimal C++ WebSocket/PTY bridge for Stage 3b

### 11. WP3↔WP4 Disconnected — Resource-Aware Inference Missing
- **Current**: InferenceEngine never queries ComputeResourceManager
- **Missing**: Pre-load capacity check, session resource binding, fallback on exhaustion, thermal throttling, battery monitoring
- **Required**: ResourceAwareInferenceEngine architectural layer

### 12. Python Pipeline Tools Unauthorized
- **Tools**: `flow_lock.py`, `flow_split.py`, `flow_sort.py`, `flow_integrate.py`
- **Issue**: No PEU authorization integration; run without governance
- **Fix**: C++ authorization wrappers (Stage 1)

### 13. Model Providers All Simulated
- **LlamaCppProvider**: No llama.cpp linkage, simulated load/infer
- **OpenAI/Anthropic Providers**: HTTP stubs, no libcurl, no real API calls
- **Missing**: llama.cpp integration (FetchContent), libcurl, nlohmann/json, cert pinning, API key management

### 14. Memory Depot / LogicLock — Not Implemented
- **Status**: Referenced in headers (`LogicLock` mentioned), NO implementation in any division
- **Division 5**: Simulated metrics `{"current_records":"42"}` — not real
- **Action**: Remove from roadmap until real requirement + implementation exists

### 15. CrossBolt Buffer Sizes — Exact Specifications
| Buffer | Division 4 Required | Division 5 (Bug) | Fix |
|--------|---------------------|------------------|-----|
| `pin_a_input` | 146 bytes (32+64+8+1+1+32+8) | 145 bytes | 145→146 |
| `pin_b_input` | 50 bytes | 50 | OK |
| `bolt_input` | 74 bytes (32+32+8+1+1) | 73 | 73→74 |

### 16. Monithus XOR vs HMAC — Root Cause Analysis
- **Proof Engine** (`monitus_proof_engine.cpp:122-160`): Generates HMAC-SHA256 over (VectorA + VectorB + cycle)
- **Executor** (`executor_node.cpp:71-91`): Verifies via XOR of witnesses
- **Why XOR Fails**: Linear operation (A ^ B = C → A = B ^ C), no command binding, no domain separation
- **Correct Design**: 
  ```cpp
  // Proof Engine:
  proof_sig = HMAC(master_secret, "MONITHUS_PROOF_V1" || VectorA || VectorB || cycle || hash(cmd))
  
  // Executor:
  expected = HMAC(master_secret, "MONITHUS_PROOF_V1" || VectorA || VectorB || cycle || hash(cmd))
  ```

### 17. Division 2 Terminal — Incomplete Recovery
- **Missing**: `server.py` (main entry), `static/` assets, Room 3/4 TypeScript panels, LayoutManager, PipelineState
- **Existing**: 22 TS files, 5 Python pipeline tools, Room 1/2 panels
- **Recovery Scope**: Full recovery = 8-12 weeks; Minimal C++ bridge = 3-4 weeks
- **Decision**: Defer full recovery; build minimal C++ WebSocket/PTY bridge for Stage 3b

### 18. Memory Depot / LogicLock — Vaporware
- **Status**: Mentioned in Div 1 headers (`LogicLock` mentioned), NO implementation in any division
- **Division 5**: Simulated metrics `{"current_records":"42"}` — not real
- **Action**: Remove from roadmap until real requirement + implementation exists

### 19. WP3↔WP4 Disconnected
- **InferenceEngine** never queries **ComputeResourceManager**
- **Missing**: Pre-load capacity check, session resource binding, fallback on exhaustion, thermal throttling, battery monitoring
- **Required**: ResourceAwareInferenceEngine orchestration layer

### 19. Python Pipeline Tools Unauthorized
- **Tools**: `flow_lock.py`, `flow_split.py`, `flow_sort.py`, `flow_integrate.py`
- **Issue**: Run without PEU governance
- **Fix**: C++ authorization wrappers (Stage 1)

### 19. Model Providers — All Simulated
| Provider | Status | Missing |
|----------|--------|---------|
| LlamaCppProvider | SIMULATED | llama.cpp linkage, real load/infer/stream |
| OpenAIProvider | SIMULATED | libcurl, real API, streaming |
| AnthropicProvider | SIMULATED | libcurl, real API, streaming |
| **Deps Needed** | llama.cpp (FetchContent), libcurl, nlohmann/json | |

### 20. WP3↔WP4 Resource-Aware Inference Gap
- **Gap**: InferenceEngine never queries ComputeResourceManager
- **Required**: ResourceAwareInferenceEngine with:
  1. Pre-load capacity check (`can_load_model()`)
  3. Session resource binding (session ↔ ComputeResource session)
  4. Fallback on resource exhaustion (auto-select smaller model)
  4. Token budget enforcement (track vs limits)
  5. Real-time pressure feedback (background monitoring → backpressure)

### 21. Monithus 900K Benchmark — Needs Reproduction
- **Claim**: 900K attacks blocked (replay, forgery, desync, timing)
- **Status**: Historical evidence only; needs reproduction and source-level validation
- **Action**: Reproduce benchmark before citing as evidence

### 22. CrossBolt Serialization Compatibility
- **Issue**: Division 5 adapter uses different serialization than Division 4 reference
- **Div 4**: libsodium serialization with correct buffer sizes
- **Div 5**: Custom implementation with wrong buffer sizes
- **Fix**: Use Div 4 serialization exactly

---

## Resolved / Non-Issues (Excluded from Unresolved)

| Item | Resolution |
|------|------------|
| 8CC vs 8CV | 8CC = historical misnomer; 8CV = 8-Core-Velocity (implemented) |
| PRY Rebrand | UNVERIFIED — zero evidence in any repository |
| WP9 Identity | UNRECOVERED — no original document exists |
| 8CC vs 8CV | 8CC = misnomer; 8CV = 8-Core-Velocity |
| PRY Rebrand | UNVERIFIED — zero evidence in any repo |
| WP9 Identity | UNRECOVERED — no original document |
| Division 2 "15-Extension Copilot" | MYTH — 22 TS files, no manifest, Room 3/4 missing |
| Buzzkill | RETIRED (Mission 021 Authority #13) |
| 8CC vs 8CV | 8CC = historical misnomer |
| PRY Rebrand | Zero evidence in any repo |
| WP9 Identity | UNRECOVERED |

---

## Summary: 18 Genuine Unresolved Problems

| # | Problem | Severity | Fix Location | Dependency |
|---|---------|----------|--------------|------------|
| 1 | Monithus XOR signature bug | CRITICAL | Div 3 source first | Blocks Stage 3b |
| 2 | CrossBolt buffer overruns | CRITICAL | Div 5 adapter | Block Stage 3 |
| 3 | CrossBolt NIH reimplementation | CRITICAL | Div 5 adapter | Block Stage 3 |
| 4 | Monithus XOR signature bug | CRITICAL | Div 3 source first | Blocks Stage 3b |
| 5 | PEU Adapter stub | CRITICAL | Div 5 adapter | Blocks Stage 2 |
| 6 | FC_FLOW Adapter buffer overruns | CRITICAL | Div 5 adapter | Block Stage 3 |
| 7 | Div 1 vs Div 4 FLEX protocol conflict | HIGH | Documentation | Design decision |
| 8 | Undisputed Coin protocol divergence | HIGH | Documentation | Design decision |
| 9 | PEU Adapter stub | CRITICAL | Div 5 adapter | Blocks Stage 2 |
| 10 | Div 2 Terminal incomplete | HIGH | Recovery planning | Deferred to Phase 8+ |
| 11 | WP3↔WP4 disconnected | HIGH | New orchestration layer | Blocks Stage 4 |
| 12 | Python pipeline unauthorized | HIGH | Stage 1 wrappers | Stage 1 |
| 13 | Model providers simulated | HIGH | llama.cpp + libcurl | Stage 4 |
| 14 | Memory Depot vaporware | MEDIUM | Remove from roadmap | Decision |
| 19 | CrossBolt serialization | HIGH | Div 5 adapter | Block Stage 3 |
| 20 | Monithus XOR vs HMAC | CRITICAL | Div 3 source | Blocks Stage 3b |
| 21 | 900K benchmark reproduction | MEDIUM | Div 3 tests | Evidence |
| 22 | CrossBolt serialization compat | HIGH | Div 5 adapter | Block Stage 3 |

**Total Genuine Unresolved**: 22 (6 CRITICAL, 6 HIGH, 4 MEDIUM, 4 RESOLVED/NON-ISSUES)