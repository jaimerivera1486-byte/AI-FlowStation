# Mission 025 — Creator Requests

**Date**: 2026-11-24  
**Scope**: Only items genuinely requiring Creator input/decision

---

## Technology & Dependencies

### 1. llama.cpp Version Selection
**Decision Required**: Which llama.cpp version to integrate via FetchContent?
- **Options**: 
  - Latest stable (b4000+) — recommended for ARM64 optimizations
  - Specific tagged release (e.g., b3900) — more stable
- **Recommendation**: Latest stable with ARM64 optimizations
- **Impact**: Stage 4 (Week 19-20)
- **Required From Creator**: Version pin or "latest stable" approval

### 2. GGUF Model Selection for Demonstrator
**Decision Required**: Which GGUF model for first demonstrator?
- **Options**:
  - `phi-3-mini-q4_k_m` (~2.3 GB) — fits in 8GB RAM, fast
  - `llama-3-8b-q4_k_m` (~4.7 GB) — better quality, needs 8GB+ RAM
  - `gemma-2b-q4_k_m` (~1.5 GB) — smallest, lowest quality
- **Recommendation**: `phi-3-mini-q4_k_m` for demonstrator (resource-constrained)
- **Impact**: Stage 4 (Week 19-20)
- **Required From Creator**: Model selection + download authorization

### 3. External API Provider Authorization
**Decision Required**: Approve external API usage for Stage 4
- **OpenAI API**: GPT-4o inference fallback
- **Anthropic API**: Claude inference fallback
- **Required**: API keys, usage budget approval, data privacy review
- **Impact**: Stage 4 (Week 20)
- **Required From Creator**: API key provision + budget authorization

---

## Hardware & Infrastructure

### 4. GPU Acceleration for llama.cpp
**Decision Required**: GPU acceleration for local inference?
- **Current**: CPU-only (ARM64, 8 cores)
- **Options**: 
  - No GPU (CPU-only, ~50-100ms/token for 7B)
  - NVIDIA GPU (CUDA) — requires hardware + drivers
  - Apple Metal / Vulkan — if available
- **Recommendation**: CPU-only for demonstrator; GPU optional for production
- **Impact**: Stage 4 performance
- **Required From Creator**: Hardware provisioning decision

### 5. ARM64 Build Environment
**Decision Required**: Confirm ARM64 build environment adequacy
- **Current**: GCC 14.2, CMake 3.31, ARM64 (8 cores)
- **Question**: Sufficient for llama.cpp build + all tests?
- **Recommendation**: Yes, but verify llama.cpp ARM64 SIMD optimizations work
- **Required From Creator**: Confirmation or x86_64 fallback approval

---

## Design Decisions Requiring Creator Input

### 7. CrossBolt Adapter Fix Strategy
**Decision Required**: Buffer fix approach
- **Option A**: Fix buffer sizes in place (145→146, 73→74) — quick but keeps NIH reimplementation
- **Option B** (Recommended): Replace with Division 4 wrapper — eliminates NIH syndrome, inherits correct buffers, libsodium integration, constant-time compare
- **Recommendation**: Option B — architectural correctness over speed
- **Impact**: Stage 0 (Week 1-2)
- **Required From Creator**: Confirmation to replace adapter with Div 4 wrapper

### 8. Monithus XOR Bug Fix Location
**Decision Required**: Where to fix the XOR vs HMAC mismatch?
- **Option A** (Recommended): Fix in Division 3 source (`executor_node.cpp`), then port to Division 5
- **Option B**: Workaround in Division 5 adapter only
- **Rationale**: Option A fixes root cause for all consumers; Option B leaves Division 3 broken for other consumers
- **Impact**: Stage 3b (Week 15-18)
- **Required From Creator**: Confirmation to fix in Division 3 source first

### 9. War Mode / Scramble Boot / Memory Depot Scope
**Decision Required**: Explicitly exclude from current Division 5 scope?
- **Current**: Mission 023/024 explicitly excludes these
- **Question**: Confirm explicit exclusion from current Division 5 scope?
- **Recommendation**: Explicit exclusion confirmed — these are separate lifecycle concepts
- **Impact**: Scope discipline, prevents scope creep

### 10. Division 2 Browser Terminal Recovery Scope
**Decision Required**: Full recovery (8-12 weeks) vs minimal C++ bridge (3-4 weeks)?
- **Full Recovery**: Room 3/4 panels, LayoutManager, PipelineState, HTML/JS/CSS assets, Python server
- **Minimal Bridge** (Recommended): C++ WebSocket/PTY bridge only (3-4 weeks)
- **Defer Full Recovery**: Phase 8+ (separate mission)
- **Impact**: Stage 3b (Week 17-18)
- **Required From Creator**: Scope confirmation

### 11. Stage 1 Authorization Scope
**Decision Required**: Full Stage 1 (4 components) vs minimal (PIN/TTL only)?
- **Full Stage 1** (Recommended): PIN/TTL + AI Memory Bank + AI Access Control + Pipeline Wrappers (4 weeks)
- **Minimal**: PIN/TTL only (2 weeks) — blocks Stage 2
- **Recommendation**: Full Stage 1 — unblocks all subsequent stages
- **Impact**: Stage 1 authorization gate
- **Required From Creator**: Explicit Stage 1 authorization

### 12. PEU Room 2 Key Custody
**Decision Required**: Where are Room 2 Ed25519 keys generated/stored?
- **Option A**: Division 5 generates/holds keys
- **Option B** (Required): PEU Room 2 generates/holds; Division 5 gets public key only
- **Requirement**: Division 5 must NEVER hold Room 2 private keys
- **Required From Creator**: Confirmation of Option B (architectural mandate)

### 13. Monithus XOR Bug Fix Location
**Decision Required**: Fix in Division 3 source or Division 5 adapter?
- **Root Cause**: Division 3 `executor_node.cpp` uses XOR for verification
- **Option A** (Required): Fix in Division 3 `executor_node.cpp` (HMAC with domain separation)
- **Option B**: Workaround in Division 5 adapter only
- **Requirement**: Fix in Division 3 source FIRST — Division 5 adapter ports corrected version
- **Impact**: Blocks Stage 3b until resolved

### 14. CrossBolt Adapter Fix Strategy
**Decision Required**: Fix buffer sizes in place vs replace with Division 4 wrapper?
- **Option A**: Fix buffer sizes (145→146, 73→74) in current NIH reimplementation
- **Option B** (Required): Replace entire adapter with Division 4 reference wrapper
- **Requirement**: Option B — eliminates NIH syndrome, inherits correct serialization, libsodium, constant-time compare
- **Impact**: Stage 0 (Week 1-2)

---

## Hardware/Infrastructure Requests

### 15. GPU for llama.cpp Acceleration
- **Request**: NVIDIA GPU with 8GB+ VRAM for llama.cpp acceleration
- **Alternative**: CPU-only (llama.cpp works but slower)
- **Decision**: Required for Stage 4 performance targets?

### 16. External API Keys (Stage 4)
- OpenAI API key (GPT-4o)
- Anthropic API key (Claude)
- Hugging Face token (for gated model downloads)
- **Required**: Before Stage 4 (Week 19)

### 16. ARM64 Build Validation
- **Need**: Confirm ARM64 llama.cpp builds and runs correctly
- **Fallback**: x86_64 CI runner if ARM64 issues
- **Timeline**: Stage 0 validation

---

## Design Decisions Requiring Creator Confirmation

### 17. Cryptographic Library Selection
- **Default**: libsodium (CrossBolt, REFLEX) + OpenSSL 3.x (PEU)
- **Question**: Any objection to libsodium as primary crypto lib?
- **Impact**: CrossBolt, REFLEX, FLEX, Undisputed all use libsodium/OpenSSL

### 18. Single Crypto Library Policy
- **Proposal**: Standardize on libsodium for all new crypto
- **Exception**: OpenSSL 3.x for PEU (EVP_MAC, Ed25519)
- **Decision**: Confirm libsodium + OpenSSL 3.x dual-stack acceptable

### 19. Model Licensing Verification
- **Requirement**: Verify GGUF model licenses before download
- **Models**: phi-3-mini, llama-3-8b, gemma-2b, etc.
- **Action**: Creator confirms license compliance before Stage 4

### 20. Deterministic Safety Systems Independence
- **Requirement**: PLC/hardware interlocks remain independent of LLM
- **Confirmation**: Creator confirms this architectural invariant
- **Impact**: Architecture validation

---

## Summary: Decisions Needed Before Stage 1

| # | Decision | Urgency | Recommended |
|-----|----------|---------|-------------|
| 1 | CrossBolt adapter: replace with Div 4 wrapper | CRITICAL | Replace with Div 4 wrapper |
| 2 | Monithus XOR fix location | CRITICAL | Fix in Div 3 source first |
| 3 | Stage 1 authorization scope | HIGH | Full Stage 1 (4 components) |
| 4 | PEU Room 2 key custody | CRITICAL | PEU Room 2 only |
| 4 | Monithus XOR fix location | CRITICAL | Fix in Div 3 source first |
| 5 | CrossBolt fix strategy | CRITICAL | Replace with Div 4 wrapper |
| 6 | Div 2 Terminal scope | HIGH | Minimal C++ bridge, defer full |
| 7 | Stage 1 scope | HIGH | Full (4 components) |
| 8 | PEU Room 2 key gen | CRITICAL | PEU Room 2 only |
| 9 | Monithus XOR fix validation | HIGH | Fix Div 3, then port |
| 10 | CrossBolt adoption criteria | HIGH | Wrapper + tests pass |

---

## Creator Action Required

**Immediate (Before Stage 0)**:
1. [ ] Approve CrossBolt adapter replacement with Division 4 wrapper
2. [ ] Confirm Monithus XOR fix in Division 3 source first
3. [ ] Approve Stage 1 full scope authorization
4. [ ] Confirm PEU Room 2 key custody = PEU only

**Before Stage 1** (Week 3):
5. [ ] Approve Stage 1 full scope (4 components, 4 weeks)
6. [ ] Provide llama.cpp model selection for Stage 4
7. [ ] Approve external API keys budget (OpenAI/Anthropic)

**Before Stage 3b** (Week 15):
8. [ ] Confirm Monithus XOR fix completed in Division 3
9. [ ] Approve minimal C++ terminal bridge scope

**Before Stage 4** (Week 19):
10. [ ] Provide llama.cpp model selection
11. [ ] Provide API keys for external providers
12. [ ] Confirm GPU acceleration decision

---

## Creator Signature Block

```
Creator/Operator Approval: _________________________
Date: _________________________

Mission 025 Correlation Complete: ☐ CONFIRMED
Stage 1 Authorization: ☐ GRANTED / ☐ DENIED / ☐ REVISED

Approved Decisions:
☐ CrossBolt → Div 4 wrapper
☐ Monithus XOR fix → Div 3 first
☐ Stage 1 full scope authorized
☐ PEU Room 2 key custody = PEU only
☐ Div 2 Terminal = minimal C++ bridge (defer full)
☐ War Mode/Scramble Boot/Memory Depot = EXCLUDED
☐ 15-Extension Copilot = MYTH (use "Incomplete Extension Source")

Notes:
______________________________________________________________________________
______________________________________________________________________________
______________________________________________________________________________
```

---

**Mission 025 Status**: CORRELATION COMPLETE — AWAITING CREATOR DECISIONS  
**Next Step**: Creator reviews and approves decision matrix → Stage 1 Authorization