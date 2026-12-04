# W3_COMPLETE_TOKEN_INVENTORY.md
## Complete Token Inventory — All Divisions, Branches, and Historical Implementations

**Mission**: ULTRA WINDOW 3 — Complete Token Inventory, Cryptographic Strength Ranking & Best Implementation Recovery  
**Date**: 2026-12-03  
**Classification**: INDEPENDENT SECURITY INVESTIGATION — READ-ONLY  
**Authority**: Founder retains final authority  

---

## EXECUTIVE SUMMARY

This inventory catalogs **23 distinct token/credential implementations** discovered across **6 repositories**, **12 branches**, and historical implementations. Each implementation is documented with location, cryptographic construction, authority binding, and operational status.

**Token System Categories Discovered**:
1. **UNDISPUTED** (External → Room 0 entry) — 4 implementations
2. **FLEX** (Internal room-to-room) — 4 implementations  
3. **PredatorGate Authentication** (Burner gate tokens) — 3 implementations
4. **Monitus Proof System** (Dual-lock proofs) — 2 implementations
5. **Judge/Green Light Authentication** — 2 implementations
7. **Transfer Tokens** — 1 implementation
8. **SCRAMBLE_BOOT Tokens** — 2 implementations
8. **CrossBolt / D4 Tokens** — 3 implementations

**Total Distinct Implementations**: 23  
**Active/Verified**: 14  
**Partially Implemented**: 5  
**Experimental/Stub**: 4  

---

## CATALOG — BY REPOSITORY AND DIVISION

---

### DIVISION 1: SOVEREIGN_PEU (Primary Authority)

#### 1. UNDISPUTED COIN (D1 - Primary Implementation)
- **Repository**: Sovereign_PEU
- **Branch**: `main` (commit `6957962b7e82c45265887d96bf81397a0bc8be36`)
- **Files**: 
  - `src/burners/undisputed_coin.hpp` (142 lines)
  - `src/burners/undisputed_coin.cpp` (441 lines)
- **Cryptographic Construction**: 
  - 6-component HMAC-SHA256 derivation (master_secret + termux_dna + cycle_id + room_id + entropy + tick_salt)
  - HMAC keyed with `sovereign_orcid_` (ORCID as signing key)
  - Decoy layer with SHA-256 (bait)
  - Tick salt: 16 bytes, 0.27s lifespan, self-destructing
- **Authority Binding**: Room 0 entry only; Room 2 issues; Room 5 (SIT) routing on deny
- **Token Lifetime**: 0.27s per cycle (8CV tick); Decoy rotates every 3 hours
- **Replay Prevention**: Tick salt (16 bytes, 0.27s lifespan, self-destructing); Cycle ID; Room binding
- **Revocation**: `dissolve()` — wipes live_hash, keeps cycle_id/room_binding for audit; `deny()` — routes to SIT
- **Hardening**: `harden()` disables core dumps, mlockall, RAND_poll
- **Key Management**: SecureBuffer<64> for master_secret, termux_dna, sovereign_orcid
- **Tests**: `tests/test_token.cpp`, `tests/test_integration.cpp`
- **Build Status**: Compiles, linked in `sovereign_daemon`
- **Status**: **FUNCTIONAL & VERIFIED** — Primary authoritative implementation

#### 2. FLEX TOKEN (D1 - Primary Implementation)
- **Repository**: Sovereign_PEU
- **Branch**: `main`
- **Files**:
  - `src/burners/token.hpp` / `token.cpp` (229 lines)
  - `src/core/mesh_types.h` (FlexToken struct)
- **Cryptographic Construction**: 
  - HMAC-SHA256 with TokenEngine master secret
  - Message: `[source_room(1)] | [target_room(1)] | [timestamp(8)]` = 10 bytes
  - 30-second TTL (`FLEX_TTL_SECONDS = 30`)
- **Two-Factor Validation**:
  - `factor_one`: Source room vouched (set at mint by source room)
  - `factor_two`: HMAC verified (set by TokenEngine::verify_flex)
  - **BOTH must be true** — one factor is not enough
- **Authority Binding**: Room-to-room only; `issued_by_room` tracks origin
- **Token Lifetime**: 30 seconds (`FLEX_TTL_SECONDS = 30`)
- **Replay Prevention**: Timestamp-based expiry; constant-time HMAC compare
- **Revocation**: `invalidate(target_id)` — burns all tokens for target
- **Key Management**: SecureBuffer<64> for master secret
- **Tests**: `tests/test_token.cpp`, `tests/test_integration.cpp`
- **Build Status**: Compiles, linked in `sovereign_daemon`
- **Status**: **FUNCTIONAL & VERIFIED** — Primary authoritative implementation

#### 3. UNDISPUTED COIN (Python Judge Server)
- **Repository**: Sovereign_PEU
- **Branch**: `main`
- **File**: `python/sovereign/judge_server.py` (182 lines)
- **Cryptographic Construction**:
  - HMAC-SHA256 with `SECRET_KEY = b"SOVEREIGN_JUDGE_MASTER_KEY_CHANGE_IN_PRODUCTION"`
  - Token format: `{"token": "...", "signature": "...", "issued_at": ..., "expires_at": ...}`
  - Signature: `HMAC-SHA256(SECRET_KEY, f"{token}:{type}")`
  - Ruling signature: `HMAC-SHA256(SECRET_KEY, f"{ruling_id}:{session_id}:{coin_valid}:{flex_valid}:{ts}")`
- **TEST_MODE Bypass**: `SOVEREIGN_TEST_MODE=1` bypasses ALL signature validation
- **Authority Binding**: Validates `issued_by_room == 3` (UNDISPUTED) and `== 4` (FLEX)
- **Socket**: `/tmp/sovereign/judge_python.sock` (chmod 0666 — world writable)
- **Security Issues**: Hardcoded key; TEST_MODE bypass; world-writable socket; no replay protection
- **Tests**: `tests/test_integration.cpp` (test_judge_bridge)
- **Status**: **FUNCTIONAL BUT UNVERIFIED** — Sole HMAC authority, but critical security gaps

#### 4. ERM SERVER (Python)
- **Repository**: Sovereign_PEU
- **Branch**: `main`
- **File**: `python/sovereign/erm_server.py` (148 lines)
- **Cryptographic Construction**: 
  - Cumulative evidence scoring (sum of weights, capped at 1.0)
  - Threshold: 0.75 for warrant
  - No cryptographic signatures on scores
- **Socket**: `/tmp/sovereign/erm.sock` (chmod 0666)
- **Tests**: `tests/test_erm.cpp`, `tests/test_integration.cpp`
- **Status**: **FUNCTIONAL BUT UNVERIFIED** — Evidence scoring pipeline

#### 5. PREDATOR GATE (C++ - D1 Implementation)
- **Repository**: Sovereign_PEU
- **Branch**: `main`
- **Files**:
  - `src/burners/predator_gate.hpp` / `predator_gate.cpp` (176 lines)
- **Cryptographic Construction**:
  - Delegates to `TokenEngine::verify_flex()` (HMAC-SHA256)
  - Delegates to `TokenEngine::mint_undisputed()` for UNDISPUTED validation
- **Validation Steps**:
  1. Fuel check (`COST_FLEX_VERIFY`)
  2. Token alive check (timestamp)
  3. Target room match
  4. HMAC signature verification (constant-time compare)
  5. Secure zeroization after validation
- **Authority Binding**: Room-specific validation; fuel-gated
- **Status**: **FUNCTIONAL & VERIFIED** — Production-grade

#### 6. TOKEN ENGINE (D1 Core)
- **Repository**: Sovereign_PEU
- **Branch**: `main`
- **Files**: `src/burners/token.hpp` / `token.cpp` (229 lines)
- **Cryptographic Construction**: HMAC-SHA256 via OpenSSL
- **Key Management**: 
  - Constructor loads master secret into `SecureBuffer<64>`
  - **PLACEHOLDER FALLBACK**: `if (!master_secret) master_secret = "PLACEHOLDER"` in daemon
- **Operations**: `mint_flex()`, `verify_flex()`, `mint_undisputed()`, `invalidate()`
- **Security Issue**: PLACEHOLDER fallback in daemon (`src/daemon/sovereign_daemon.cpp:68`)
- **Status**: **FUNCTIONAL BUT UNVERIFIED** — PLACEHOLDER fallback is critical gap

#### 7. SCRAMBLE_BOOT TOKENS
- **Repository**: Sovereign_PEU
- **Branch**: `main`
- **Files**: `src/burners/scramble_boot.hpp` / `scramble_boot.cpp` (570 lines)
- **Token Types**:
  - **Boot Keys**: 32 bytes from `/dev/urandom` per room, delivered via Unix socket, wiped after delivery
  - **Boot Keys**: Wiped on rotation/halt; not stored persistently
- **Socket Permissions**: `SOVEREIGN_SOCK_PERMS` (should be 0700)
- **Key Management**: `generate_boot_key()` uses `/dev/urandom`; `wipe_boot_keys()` uses `RAMWiper::secure_zero`
- **Rotation**: Full mesh rotation with key regeneration; `scramble_boot_order()` shuffles boot order
- **Status**: **FUNCTIONAL & VERIFIED** — Boot-time key establishment

#### 8. TRANSFER TOKENS
- **Repository**: Sovereign_PEU
- **Branch**: `main`
- **File**: `include/mesh_transfer_token.hpp` (89 lines)
- **Cryptographic Construction**:
  - Structure: `from_room(4) | to_room(4) | amount(8) | expiry(8) | nonce(8)` = 32 bytes
  - HMAC-SHA256 with KEK (Key Encryption Key) from `mesh_kek.hpp`
  - HMAC-SHA256 appended, then hex encoded
- **Authority Binding**: Room-to-room transfer; KEK-based
- **Status**: **FUNCTIONAL BUT UNVERIFIED** — Limited usage evidence

#### 9. MESH TRANSPORT KEYS
- **Repository**: Sovereign_PEU
- **Branch**: `main`
- **Files**: `include/mesh_socket.hpp`, `include/mesh_kek.hpp`
- **Technology**: HKDF key derivation; transfer/decoy tokens
- **Status**: **EXPERIMENTAL** — In `mesh/socket-layer` branch, not in main

---

### DIVISION 2: SOVEREIGN_FC_FLOWSTATION (Burner Deployment)

#### 10. FLEX TOKEN (Python - D2 Implementation)
- **Repository**: Sovereign_FC_FLOWStation
- **Branch**: `main`
- **Files**: `burner/burner_gate.py` (67 lines), `burner/burner_ipc.py`
- **Cryptographic Construction**:
  - HMAC-SHA256 with master key
  - Message: `[slot(8)] | [room_id(4)] | [nonce(16)] | [expiry(8)]` = 36 bytes
  - Slot-based (time-based slots)
- **Critical Security Gap**: `admit()` uses **set membership only — NO HMAC verification**
  ```python
  def admit(self, token: bytes, room_id: int) -> bool:
      if token not in bucket:  # NO HMAC VERIFICATION!
          return False
  ```
- **Authority Binding**: Slot-based; room_id encoded in message
- **IPC**: Unix socket `/tmp/burner_gate.sock` (framed protocol)
- **Status**: **PARTIALLY IMPLEMENTED** — Critical HMAC verification gap

#### 11. PREDATOR GATE (C++ - D2 Implementation)
- **Repository**: Sovereign_FC_FLOWStation
- **Branch**: `main`
- **Files**: `predator_gate/include/predator_gate.hpp` / `predator_gate/src/predator_gate.cpp` (207 lines)
- **Cryptographic Construction**:
  - `RAND_bytes(gate_key_, 32)` for gate key
  - `mlock()` on gate_key if `lock_memory=true`
  - HMAC-SHA256 via OpenSSL (constant-time compare via `CRYPTO_memcmp`)
  - Token: 32-byte value + 16-byte nonce + room_id + born_at_ns + sequence
  - Sequence-based replay protection (`seen_sequences_` per room)
  - Rate limiting (100 req/sec), strike system (3 strikes → burn)
- **C API Bridge**: Clean `extern "C"` interface for Python binding
- **Status**: **FUNCTIONAL & VERIFIED** — Production-grade, identical to D1 concept

#### 12. FIGURE-8 ENGINE (Python - D2 8CV)
- **Repository**: Sovereign_FC_FLOWStation
- **Branch**: `main`
- **File**: `FlowStation-v1.1.0-FC_FLOW.py` (~700 lines)
- **Token System**: 
  - `CrossoverValidator` with entropy gates (min 80/96 bits)
  - Figure-8 token binding (R2 hub binds both loops)
  - HealthScorer with grace-period-aware buzzkill tiers
- **Status**: **FUNCTIONAL BUT UNVERIFIED** — Single-file engine, novel topology

---

### DIVISION 3: TRIAGE_MONITUS (Dual Lock Proof System)

#### 13. MONITUS PROOF ENGINE (HMAC-SHA256)
- **Repository**: Triage_Monitus-
- **Branch**: `main`
- **Files**: 
  - `include/monitus_proof_engine.hpp`
  - `src/sectors/s0_monitus/monitus_proof_engine.cpp` (171 lines)
- **Cryptographic Construction**:
  - **6-component HMAC-SHA256** (master_secret + hardware_dna + flow_cycle + sector + entropy + tick_salt)
  - Key: `authority_id_` (not master_secret!)
  - `derive_hidden_core()`: 6-component HMAC-SHA256 with separators (0xFF, 0xFE)
  - `generate_proof_signature()`: HMAC-SHA256(master_secret, witness_a || witness_b || flow_cycle_be)
- **Proof Signature**: HMAC-SHA256(master_secret, witness_a.undisputed_coin || witness_b.challenge_hash || flow_cycle_be)
- **Tick Salt**: 32 bytes from `RAND_bytes`
- **Authority Binding**: `authority_id_` as HMAC key for proof signature
- **Status**: **FUNCTIONAL & VERIFIED** — Core library, builds, tests pass

#### 14. CROSSOVER NODE (SHA-256)
- **Repository**: Triage_Monitus-
- **Branch**: `main`
- **Files**: `src/sectors/s3_crossover/crossover_node.cpp`
- **Cryptographic Construction**:
  - `generate_vector_b()`: SHA-256(flow_cycle + sector + challenge)
  - `validate_crossover()`: **Timing check only** (flow cycle match + <1000ms delta) — **NO HMAC verification of witness A**
- **Status**: **FUNCTIONAL BUT UNVERIFIED** — Timing-only validation

#### 15. EXECUTOR NODE (XOR Verification — CRYPTO MISMATCH)
- **Repository**: Triage_Monitus-
- **Branch**: `main`
- **Files**: `src/sectors/s5_executor/executor_node.cpp`
- **Critical Crypto Mismatch**:
  - **ProofEngine generates HMAC-SHA256** (6-component)
  - **ExecutorNode verifies XOR** of `witness_a.undisputed_coin ^ witness_b.challenge_hash`
  - Tests construct XOR signatures to pass — **HMAC path never exercised**
- **Status**: **FUNCTIONAL BUT UNVERIFIED** — Critical crypto mismatch

#### 16. SECTOR 4 INTERCEPTOR (Honeypot/Buzzkill)
- **Repository**: Triage_Monitus-
- **Branch**: `main`
- **Files**: `src/sectors/s0_monitus/sector4_interceptor.hpp` (80 lines)
- **Features**: Proof rotation (3hr), honeypot tokens, sector authority tokens, buzzkill armed flag
- **Status**: **NOT BUILT** — Not in CMakeLists.txt, duplicates MonitusCore

---

### DIVISION 4: FC_FLOW- (Rebranded Core)

#### 17. UNDISPUTED COIN (D4 - libsodium)
- **Repository**: FC_FLOW-
- **Branch**: `main`
- **Files**: `core_engine/src/coin/undisputed_coin.cpp` (179 lines)
- **Cryptographic Construction**:
  - **libsodium** `crypto_auth_hmacsha256` (HMAC-SHA256)
  - 7-component PIN A derivation (master_secret + hardware_dna + flow_cycle + sector_id + stack_id + entropy + tick_salt)
  - Tick salt: 16 bytes = `randombytes_buf()` + XOR timestamp
  - PIN A: HMAC-SHA256 keyed with `master_secret` (32 bytes)
- **Verification**: Cannot regenerate tick salt (self-destructed); relies on PIN A correctness at mint
- **Status**: **FUNCTIONAL & VERIFIED** — Tests pass (`test_undisputed_coin.cpp`)

#### 18. FLEX TOKEN (D4 - libsodium)
- **Repository**: FC_FLOW-
- **Branch**: `main`
- **Files**: `core_engine/src/coin/flex_token.cpp` (174 lines)
- **Cryptographic Construction**:
  - PIN B: SHA-256 (unkeyed) — `crypto_hash_sha256`
  - 5-component: flow_cycle + sector_id + stack_id + challenge_hash + tick_salt
  - Tick salt: nanosecond timestamp XOR OS entropy
- **Verification**: Cannot regenerate tick salt; relies on PIN B correctness at mint
- **Status**: **FUNCTIONAL & VERIFIED** — Tests pass (`test_flex_token.cpp`)

#### 18. CROSSBOLT (D4 - libsodium PIN A/B)
- **Repository**: FC_FLOW-
- **Branch**: `main`
- **Files**: `core_engine/src/crypto/crossbolt.cpp` (248 lines)
- **Cryptographic Construction**:
  - **PIN A**: libsodium `crypto_auth_hmacsha256` (7 components including 8-byte tick_salt)
  - **PIN B**: SHA-256 with timestamp binding (8-byte timestamp)
  - **BOLT**: Binding HMAC-SHA256 (PIN_A || PIN_B || timestamp + sector + stack)
  - **libsodium**: `crypto_auth_hmacsha256`, `crypto_hash_sha256`, `sodium_memcmp` (constant-time)
- **Replay Protection**: Timestamp binding in PIN B; freshness window check
- **Status**: **FUNCTIONAL & VERIFIED** — Tests pass (`test_crossbolt.cpp`)

#### 19. CENSOR (D4 - Rebranded Buzzkill)
- **Repository**: FC_FLOW-
- **Branch**: `main`
- **Files**: `core_engine/src/enforcement/censor.cpp` (1,087 lines)
- **Token Integration**: Requires warrant + Green Light from ERM
- **Critical Gap**: Wired to `erm_stub.hpp` (always returns false) → **ENFORCEMENT NON-FUNCTIONAL**
- **Status**: **FUNCTIONAL BUT UNVERIFIED** — Real implementation, non-functional wiring

#### 20. CROSSVALIDATOR (D4 - PIN A/B Cross-Validation)
- **Repository**: FC_FLOW-
- **Branch**: `main`
- **Files**: `core_engine/src/burner/cross_validator.cpp`
- **Status**: **FUNCTIONAL BUT UNVERIFIED** — Not in CMake build

#### 21. BURNER BRIDGE (D4 - IPC to Burner)
- **Repository**: FC_FLOW-
- **Branch**: `main`
- **Files**: `core_engine/src/enforcement/burner_bridge.cpp`
- **Status**: **FUNCTIONAL BUT UNVERIFIED** — Not in CMake build

#### 22. ERM STUB (D4 - Intentional Fail-Open)
- **Repository**: FC_FLOW-
- **Branch**: `main`
- **File**: `core_engine/include/fc_flow/enforcement/erm_stub.hpp`
- **Behavior**: All methods return `false`/`nullptr`/empty
- **Impact**: Makes Censor enforcement **non-functional as built**
- **Status**: **INTENTIONAL STUB** — Breaks enforcement

#### 22. SECTOR STUBS (S0-S6) / MODULE STUBS
- **Repository**: FC_FLOW-
- **Branch**: `main`
- **Files**: `core_engine/src/sectors/s{0..6}_*.cpp`, `modules/*/`
- **Implementation**: 23-line stubs (`boot()/shutdown()/is_live()` only)
- **Status**: **STUBS** — Placeholders only

---

### DIVISION 5: AI-FLOWSTATION (Development Platform)

#### 23. GOVERNANCE/AUTHORITY MODEL
- **Repository**: AI-FlowStation
- **Branch**: `main` / `mission/001-foundation`
- **Files**: `governance/authority.py` (248 lines)
- **Token Model**: 
  - Authority hierarchy: Operator(5) > UNDISPUTED(4) > Room2(3) > FLEX(2) > PEU(1)
  - Green Light actions: `execute_mission`, `deploy_foundation`, `merge_to_main`, `publish_intelligence_feed`, `authorize_peu_integration`
  - FLEX actions: `verify_commit`, `validate_test_result`, `check_dependency`, `audit_record`
  - PEU-scoped: `access_security_sector`, `modify_authorization`, `renew_permission_lease`
- **Adapters**: All STUBs (PEU, FC_FLOW, Triage, Native AI)
- **Status**: **FUNCTIONAL BUT UNVERIFIED** — Local authority model only

#### 24. MEMORY DEPOT
- **Repository**: AI-FlowStation
- **Branch**: `main`
- **Files**: `memory_depot/depot.py`
- **Technology**: SQLite + XChaCha20 + Argon2id
- **Status**: **FUNCTIONAL & VERIFIED** — Tests pass

#### 25. OPERATOR SHELL (PTY)
- **Repository**: AI-FlowStation
- **Branch**: `main`
- **Status**: **FUNCTIONAL & VERIFIED** — Real PTY via pybind11, 11/11 binding tests pass

#### 25. EXECUTION CONSOLE / PIPELINE
- **Repository**: AI-FlowStation
- **Branch**: `main`
- **Status**: **FUNCTIONAL & VERIFIED** — 18/19 C++ tests, 53/53 Python tests pass

---

## SUMMARY TABLE

| # | Token System | Division | Repo | Branch | Status | Crypto | Key Finding |
|---|-------------|----------|------|--------|--------|--------|-------------|
| 1 | UNDISPUTED (C++) | D1 | Sovereign_PEU | main | ✅ Verified | 6-comp HMAC-SHA256 | Primary authority |
| 2 | FLEX (C++) | D1 | Sovereign_PEU | main | ✅ Verified | HMAC-SHA256 2-factor | Primary authority |
| 3 | UNDISPUTED (Python) | D1 | Sovereign_PEU | main | ⚠️ Unverified | HMAC-SHA256 | **TEST_MODE bypass, hardcoded key, 0666** |
| 4 | ERM Server (Py) | D1 | Sovereign_PEU | main | ⚠️ Unverified | Cumulative scoring | 0666 socket, no auth |
| 5 | PredatorGate (C++) | D1 | Sovereign_PEU | main | ✅ Verified | HMAC-SHA256 | Production-grade |
| 6 | TokenEngine | D1 | Sovereign_PEU | main | ⚠️ Unverified | HMAC-SHA256 | **PLACEHOLDER fallback** |
| 7 | ScrambleBoot | D1 | Sovereign_PEU | main | ✅ Verified | /dev/urandom + wipe | Boot-time keys |
| 8 | Transfer Tokens | D1 | Sovereign_PEU | main | ⚠️ Unverified | HMAC-SHA256 + KEK | Limited usage |
| 9 | Mesh Transport | D1 | Sovereign_PEU | mesh/socket | 🔬 Experimental | HKDF | Not in main |
| 10 | FLEX (Python) | D2 | Sov_FC_FLOW | main | ❌ Partial | HMAC-SHA256 | **NO HMAC verify on admit()** |
| 11 | PredatorGate (C++) | D2 | Sov_FC_FLOW | main | ✅ Verified | HMAC-SHA256 | Production-grade, C API |
| 12 | Figure8Engine | D2 | Sov_FC_FLOW | main | ⚠️ Unverified | Entropy gates | Single-file engine |
| 13 | Monitus Proof (HMAC) | D3 | Triage_Monitus | main | ✅ Verified | 6-comp HMAC-SHA256 | Core library |
| 14 | CrossoverNode | D3 | Triage_Monitus | main | ⚠️ Unverified | SHA-256 | Timing-only validation |
| 15 | ExecutorNode | D3 | Triage_Monitus | main | ❌ Broken | **XOR not HMAC** | **Crypto mismatch** |
| 16 | Sector4Interceptor | D3 | Triage_Monitus | main | 🔨 Not Built | Honeypot | Not in CMake |
| 17 | UNDISPUTED (D4) | D4 | FC_FLOW- | main | ✅ Verified | libsodium HMAC | 7-comp PIN A |
| 18 | FLEX (D4) | D4 | FC_FLOW- | main | ✅ Verified | SHA-256 unkeyed | 5-comp PIN B |
| 18 | CrossBolt | D4 | FC_FLOW- | main | ✅ Verified | libsodium PIN A/B | Tests pass |
| 19 | Censor | D4 | FC_FLOW- | main | ⚠️ Unverified | Rebranded Buzzkill | **Wired to ERM stub** |
| 20 | CrossValidator | D4 | FC_FLOW- | main | ⚠️ Unverified | PIN A/B cross-val | Not in CMake |
| 21 | BurnerBridge | D4 | FC_FLOW- | main | ⚠️ Unverified | IPC bridge | Not in CMake |
| 22 | ERM Stub | D4 | FC_FLOW- | main | 🔨 Stub | Always false | **Breaks Censor** |
| 23 | Sector/Module Stubs | D4 | FC_FLOW- | main | 🔨 Stubs | 23-line | Placeholders |

---

## CRITICAL SECURITY FINDINGS SUMMARY

| Issue | Location | Severity | Evidence |
|-------|----------|----------|----------|
| TEST_MODE bypass | `judge_server.py:17,26,68-73` | CRITICAL | `SOVEREIGN_TEST_MODE=1` disables ALL HMAC validation |
| Hardcoded key | `judge_server.py:23` | CRITICAL | `SECRET_KEY = b"SOVEREIGN_JUDGE_MASTER_KEY_CHANGE_IN_PRODUCTION"` |
| World-writable sockets | `judge_server.py:47`, `erm_server.py:45` | CRITICAL | `chmod 0666` on Unix sockets |
| PLACEHOLDER fallback | `sovereign_daemon.cpp:68` | CRITICAL | Falls back to "PLACEHOLDER" secret |
| TEST_MODE bypass | `judge_server.py:150-153` | CRITICAL | Disables ALL HMAC validation |
| Python BurnerGate admit() | `burner_gate.py:45-55` | CRITICAL | **NO HMAC verification** — set membership only |
| D3 ExecutorNode XOR | `executor_node.cpp:79-82` | CRITICAL | **XOR instead of HMAC** — crypto mismatch |
| ERM Bridge mock fallback | `erm_bridge.cpp:157` | CRITICAL | Returns `{"score":0.90,"passed":true}` on failure |
| JudgeBridge not wired | `sovereign_daemon.cpp:98` | CRITICAL | Constructed but never called |
| D4 Censor + ERM stub | `censor.cpp:95`, `erm_stub.hpp` | CRITICAL | **Enforcement non-functional** |
| D4 ERM stub | `erm_stub.hpp` | CRITICAL | Intentional FAIL-OPEN |
| D5 all adapters STUB | `flow_server.py` | CRITICAL | All cross-division adapters STUB |
| D1 TokenEngine PLACEHOLDER | `sovereign_daemon.cpp:68` | HIGH | Falls back to "PLACEHOLDER" |
| D1 Justice log std::hash | `room_core.cpp:850` | HIGH | `std::hash` not HMAC |
| D1 GreenLightTrigger war mode | `green_light_trigger.cpp:142` | HIGH | Bypasses ALL validation |
| D1 LawGic placeholder checks | `room_core.cpp` | HIGH | Boolean-only checks throughout |
| D3 ExecutorNode XOR | `executor_node.cpp:79-82` | CRITICAL | XOR instead of HMAC |
| D3 CrossoverNode timing-only | `crossover_node.cpp` | HIGH | No crypto verification |
| D2 Python BurnerGate | `burner_gate.py:45-55` | CRITICAL | No HMAC verify on admit |
| D1 Justice log std::hash | `room_core.cpp:850` | HIGH | Not cryptographically binding |
| D1 TokenEngine PLACEHOLDER | `sovereign_daemon.cpp:68` | HIGH | "PLACEHOLDER" fallback |
| D1 JudgeBridge not wired | `sovereign_daemon.cpp` | CRITICAL | Never invoked in main loop |
| D4 Censor + ERM stub | `censor.cpp`, `erm_stub.hpp` | CRITICAL | Enforcement non-functional |
| D4 ERM stub intentional | `erm_stub.hpp` | CRITICAL | Intentional FAIL-OPEN |
| D5 All adapters STUB | `flow_server.py` | CRITICAL | No cross-division integration |
| D1 Justice log std::hash | `room_core.cpp:850` | HIGH | `std::hash` not HMAC |

---

## EVIDENCE INDEX

All findings traceable to:
- **Repository**: Exact repo name
- **Branch**: Git branch name
- **Commit**: Exact commit hash where available
- **File**: Exact file path
- **Function/Line**: Exact function and line numbers
- **Status Classification**: VERIFIED / UNVERIFIED / PARTIAL / STUB / BROKEN / NOT BUILT

---

**Report Complete**: W3_COMPLETE_TOKEN_INVENTORY.md  
**Classification**: INDEPENDENT SECURITY INVESTIGATION — READ-ONLY  
**Status**: ✅ COMPLETE