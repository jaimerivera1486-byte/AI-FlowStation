# W3_EVIDENCE_INDEX.md
## Central Arbitrator Hub — Consolidated Evidence Index

**Mission**: W4-P1-002-W3-CAH-RECON — Central Arbitrator Hub Reconnaissance & Correction  
**Document ID**: W4-P1-002-W3-CAH-EVIDENCE-001  
**Classification**: Founder-Authorized Investigation & Evidence Recovery  
**Authority**: Founder — Sole Final Decision-Maker  
**Date**: 2026-12-06  
**Status**: COMPLETE — Evidence Index  
**Classification**: FOUNDER EYES ONLY

---

## 1. REPOSITORY BRANCH EVIDENCE INDEX

### D1 — Sovereign_PEU

| Component | File | Commit | Lines | Status | Evidence |
|-----------|------|--------|-------|----------|
| LawGic (Room 2) | `src/rooms/room2_lawgic/room_core.cpp` | `6957962b` | 1,060 | VERIFIED | `issue_green_light()` only checks `warrant_id.empty()`; `validate_3fa()` returns boolean only |
| TokenEngine | `src/burners/token.cpp` | `6957962b` | 229 | VERIFIED | HMAC-SHA256 implemented; PLACEHOLDER fallback at `daemon.cpp:57` |
| PredatorGate | `src/burners/predator_gate.cpp` | `6957962b` | ~250 | VERIFIED | HMAC-SHA256 validation |
| ScrambleBoot | `src/burners/scramble_boot.cpp` | `6957962b` | 570 | VERIFIED | Boot key generation/delivery |
| ERM | `src/burners/erm.cpp` | `6957962b` | ~200 | VERIFIED | Evidence & warrant/GL store |
| Buzzkill | `src/burners/buzzkill.cpp` | `6957962b` | 650 | VERIFIED | ERM-gated enforcement |
| UnixRelay | `src/relay/unix_relay.cpp` | `6957962b` | ~200 | VERIFIED | POSIX AF_UNIX sockets, 9 message types |
| GreenLightTrigger | `src/integration/green_light_trigger.cpp` | `6957962b` | ~200 | VERIFIED | GL broadcast; War Mode bypass at line 173 |
| JudgeBridge | `src/auth/judge_bridge.cpp` | `6957962b` | 167 | BUILT, NOT WIRED | `grep judge_bridge sovereign_daemon.cpp` → NO RESULTS |
| AuthFlow | `src/auth/auth_flow.cpp` | `6957962b` | ~150 | COMPILED, CALLBACKS NOT WIRED | `grep callback auth_flow.cpp` — no Room 1,3,4,5 callbacks |
| Room 0 (Apex) | `src/room0/room0.cpp` | `6957962b` | ~9KB | COMPILED, NOT LINKED | `src/daemon/CMakeLists.txt` does not include room0 |
| Room 1 (3FA) | `src/rooms/room1_3fa_cert/` | `6957962b` | 51KB | COMPILED, NOT LINKED | `src/daemon/CMakeLists.txt` does not include room1 |
| Room 3 (Retribution) | `src/rooms/room3_retribution/` | `6957962b` | 9KB | COMPILED, NOT LINKED | `src/daemon/CMakeLists.txt` does not include room3 |
| Room 4 (AiZone) | `src/rooms/room4_aizone/` | `6957962b` | 58KB | COMPILED, NOT LINKED | `src/daemon/CMakeLists.txt` does not include room4 |
| Room 5 (SIT) | `src/rooms/room5_sit/` | `6957962b` | 37KB | COMPILED, NOT LINKED | `src/daemon/CMakeLists.txt` does not include room5 |

### D2 — Sovereign_FC_FlowStation

| Component | File | Commit | Lines | Status | Evidence |
|-----------|------|--------|-------|----------|
| PredatorGate (C++) | `predator_gate/src/predator_gate.cpp` | `b29ef021` | ~250 | VERIFIED | HMAC-SHA256 validation |
| BurnerGate (Python) | `python/burner_gate.py` | `b29ef021` | ~250 | BROKEN | NO HMAC verification — `admit()` only checks `token not in bucket` |

### D3 — Triage_Monitus-

| Component | File | Commit | Lines | Status | Evidence |
|-----------|------|--------|-------|----------|
| MonitusProofEngine | `src/sectors/s0_monitus/monitus_proof_engine.cpp` | `b43483d9` | ~40 | VERIFIED | HMAC-SHA256 derivation |
| CrossoverNode | `src/sectors/s3_crossover/crossover_node.cpp` | `b43483d9` | ~50 | VERIFIED | Timing-only, no HMAC |
| ExecutorNode | `src/sectors/s5_executor/executor_node.cpp` | `b43483d9` | ~50 | BROKEN | XOR verification at line 79-87 |
| Sector4Interceptor | `src/sectors/s0_monitus/sector4_interceptor.cpp` | `b43483d9` | ~20 | NOT BUILT | `src/CMakeLists.txt` does not include sector4 |

### D4 — FC_FLOW-

| Component | File | Commit | Lines | Status | Evidence |
|-----------|------|--------|-------|----------|
| CrossBolt | `core_engine/src/crypto/crossbolt.cpp` | `31a6b68d` | 248 | VERIFIED | HMAC-SHA256 + SHA-256 |
| REFLEX | `core_engine/src/enforcement/reflex.cpp` | `31a6b68d` | 138 | VERIFIED | Sub-5ms halt |
| Censor | `core_engine/src/enforcement/censor.cpp` | `31a6b68d` | 1,087 | BROKEN | Wired to ERM stub which returns false |
| ERM Stub | `core_engine/include/fc_flow/enforcement/erm_stub.hpp` | `31a6b68d` | 23 | STUB | `return false` |
| BlackSeal/React/Slingshot/Monitus | `core_engine/src/enforcement/` | `31a6b68d` | stubs | STUB | Headers only, not built |
| Sectors S0-S6 | `core_engine/src/sectors/` | `31a6b68d` | 23 lines each | STUB | Headers only |

### D5 — AI-FlowStation

| Component | File | Commit | Status | Evidence |
|-----------|------|--------|-------|----------|
| PEU Adapter | `dashboard/flow_server.py` | `b7c31bc2` | STUB | `peu.PEUAdapterType.STUB` at line 58-59 |
| Triage Adapter | `dashboard/flow_server.py` | `b7c31bc2` | STUB | `"triage_adapter.cpp (SIMULATED)"` at line 488 |
| FC_FLOW Adapter | `dashboard/flow_server.py` | `b7c31bc2` | STUB | `"fc_flow_adapter.cpp (fallback)"` at line 474 |
| Native AI Provider | — | `b7c31bc2` | STUB | All adapters STUB |

---

## 2. KNOWN VULNERABILITIES REGISTER (17 CONFIRMED)

| ID | Component | File | Lines | Severity | Status | Evidence |
|----|---------|------|-------|----------|----------|
| VULN-001 | TokenEngine PLACEHOLDER | `src/daemon/sovereign_daemon.cpp` | 56-57 | CRITICAL | `if (!master_secret) master_secret = "PLACEHOLDER"` |
| BLOCKER-002 | ERMBridge FAIL-OPEN mock | `src/integration/erm_bridge.cpp` | 154-157 | CRITICAL | `return "{\"score\":0.90,\"passed\":true}"` |
| BLOCKER-003 | JudgeBridge not wired | `src/daemon/sovereign_daemon.cpp` | 98, 130-200 | CRITICAL | `grep judge_bridge` returns NO RESULTS |
| BLOCKER-004 | AuthFlow callbacks unwired | `src/auth/auth_flow.cpp` | All | CRITICAL | No callbacks for Rooms 1,3,4,5 |
| BLOCKER-005 | LawGic boolean-only 3FA | `src/rooms/room2_lawgic/room_core.cpp` | 366 | CRITICAL | `bool ok = s.totp_passed && s.undisputed_received && s.flex_received` |
| BLOCKER-006 | LawGic GL no signature verify | `src/rooms/room2_lawgic/room_core.cpp` | 420-428 | CRITICAL | Only checks `warrant_id.empty()` |
| BLOCKER-007 | GLTrigger War Mode bypass | `src/integration/green_light_trigger.cpp` | 173-179 | CRITICAL | `if (war_mode_) { ... bypass ... }` |
| BLOCKER-008 | Python Judge TEST_MODE | `python/sovereign/judge_server.py` | 26,150 | CRITICAL | `TEST_MODE = os.environ.get('SOVEREIGN_TEST_MODE', '0') == '1'` |
| BLOCKER-009 | Python Judge hardcoded key | `python/sovereign/judge_server.py` | 23 | CRITICAL | `SECRET_KEY = b"SOVEREIGN_JUDGE_MASTER_KEY_CHANGE_IN_PRODUCTION"` |
| BLOCKER-010 | Python sockets 0666 | `python/sovereign/judge_server.py` | 47 | CRITICAL | `os.chmod(self.socket_path, 0o666)` |
| BLOCKER-010 | Python ERM socket 0666 | `python/sovereign/erm_server.py` | 51 | CRITICAL | `os.chmod(self.socket_path, 0o666)` |
| BLOCKER-011 | D3 ExecutorNode XOR | `src/sectors/s5_executor/executor_node.cpp` | 79-87 | CRITICAL | `expected_signature[i] = witness_a.undisputed_coin[i] ^ witness_b.challenge_hash[i]` |
| BLOCKER-012 | D3 CrossoverNode timing-only | `src/sectors/s3_crossover/crossover_node.cpp` | 67-70 | HIGH | `time_delta > MAX_DELTA_MS` only |
| BLOCKER-013 | D4 ERM stub | `core_engine/include/fc_flow/enforcement/erm_stub.hpp` | 11-12 | CRITICAL | `return false` |
| BLOCKER-014 | D4 Censor wired to ERM stub | `core_engine/src/enforcement/censor.cpp` | 41-42, 91-109 | CRITICAL | `erm_->has_warrant()` returns false |
| BLOCKER-015 | D5 PEU Adapter STUB | `dashboard/flow_server.py` | 55-60 | CRITICAL | `peu.PEUAdapterType.STUB` |
| BLOCKER-016 | D5 Triage Adapter STUB | `dashboard/flow_server.py` | 488 | CRITICAL | `"triage_adapter.cpp (SIMULATED)"` |
| BLOCKER-017 | D5 FC_FLOW Adapter STUB | `dashboard/flow_server.py` | 474 | CRITICAL | `"fc_flow_adapter.cpp (fallback)"` |

---

## 7. ROOM INTEGRATION STATUS (ALL 6 ROOMS VERIFIED)

| Room | Component | Source File | Lines | CMakeLists | Compiles | Links | In Daemon | UnixRelay Socket | Status |
|------|-----------|-------------|-------|------------|----------|-------|-----------|----------------|--------|
| Room 0 | Apex | `src/room0/room0.cpp` | ~9KB | NO | YES | NO | NO | `/var/run/sovereign/room0.sock` | NOT LINKED |
| Room 1 | CypheReignTrigger (3FA) | `src/rooms/room1_3fa_cert/` | 51KB | YES | YES | NO | NO | `/var/run/sovereign/room1.sock` | NOT LINKED |
| Room 2 | LawGic (Judge) | `src/rooms/room2_lawgic/room_core.cpp` | 1,060 | N/A (direct) | YES | YES | YES | `/var/run/sovereign/room2.sock` | LINKED |
| Room 3 | Retribution Force | `src/rooms/room3_retribution/` | 9KB | NO | YES | NO | NO | `/var/run/sovereign/room3.sock` | NOT LINKED |
| Room 4 | AiZone/Threat Locator | `src/rooms/room4_aizone/` | 58KB | YES | YES | NO | NO | `/var/run/sovereign/room4.sock` | NOT LINKED |
| Room 5 | SIT Doom Squad | `src/rooms/room5_sit/` | 37KB | NO | YES | NO | NO | `/var/run/sovereign/room5.sock` | NOT LINKED |

**Only Room 2 (LawGic) is linked into the daemon.** 5/6 rooms are NOT linked.

---

## 8. MESH/SOCKET-LAYER BRANCH — CRYPTO COMPONENTS VERIFIED

| Component | File | Lines | Status | Evidence |
|-----------|------|-------|--------|----------|
| MeshSocket | `include/mesh_socket.hpp` | ~28KB | VERIFIED | AF_UNIX sockets, ChaCha20-Poly1305 AEAD, NonceStore (30s window, 8192 max), per-core epoll, abstract namespace sockets |
| MeshKEK | `include/mesh_kek.hpp` | ~10KB | VERIFIED | HKDF-SHA256 (Extract+Expand), `derive_kek()` |
| Mesh Transfer Token | `include/mesh_transfer_token.hpp` | ~10KB | VERIFIED | Cross-room token delegation with HMAC-SHA256 signing |

---

## 9. SCRAMBLEBOOT — D1 vs Mesh Comparison

| Attribute | D1 `src/burners/scramble_boot.cpp` | Mesh `src/burners/scramble_boot.cpp` |
|-----------|----------------------------------|--------------------------------------|
| Boot key generation | `/dev/urandom` 32 bytes per room | `/dev/urandom` 32 bytes per room |
| Socket delivery | Unix socket (abstract namespace) | Unix socket (abstract namespace) |
| Key wipe after delivery | `RAMWiper::secure_zero()` | `RAMWiper::secure_zero()` |
| War Mode rotation | Force recover with retry | `force_recover()` with retry |
| Room sockets | Abstract namespace | Abstract namespace (`\0sovereign_`) |

**Both implementations are functionally equivalent.** Mesh socket layer adds HKDF key derivation, ChaCha20-Poly1305 AEAD, and NonceStore — all valuable cryptographic primitives missing from D1 main.

---

## 10. DECISION DEPENDENCY GRAPH

| Decision ID | Decision | Depends On | Status |
|-------------|----------|------------|--------|
| FD-W3-01 | LawGic sole authority | None | PENDING |
| FD-W3-02 | 3FA definition | FD-W3-01 | PENDING |
| FD-W3-03 | Operator revocation authority | FD-W3-01 | PENDING |
| FD-W3-04 | Room 0 = Apex/SOC only | FD-W3-01 | PENDING |
| FD-W3-05 | CAH cannot issue GL | FD-W3-01 | PENDING |
| FD-W3-06 | 3FA = 2FA + TOTP | FD-W3-01 | PENDING |
| FD-W3-07 | Independent penetration test | FD-W3-01 through FD-W3-06 | PENDING |
| FD-W3-08 | Code security audit | FD-W3-01 through FD-W3-06 | PENDING |
| FD-W3-09 | Provisional patents | None | PENDING |
| FD-W3-10 | License choice (MIT vs Apache 2.0) | None | PENDING |
| FD-W3-11 | Pricing ($99/$499 per deployment) | FD-W3-10 | PENDING |
| FD-W3-12 | Community edition (free) | FD-W3-10 | PENDING |

---

## 10. CONCLUSION

**All 17 blockers are confirmed in source code.** ULTRA-015's claim that all 9 critical fixes are complete is **contradicted by source evidence**. No implementation work has been performed on the D1 repository. The system remains in its pre-recovery state with all vulnerabilities intact.

**D1 Sovereign_PEU main branch** remains the strongest foundation with complete LawGic, ERM, Buzzkill, PredatorGate, ScrambleBoot, 8CV Engine, and 6-room mesh — but all 5 other rooms are unlinked and 17 critical vulnerabilities exist.

**The mesh/socket-layer branch** contains valuable cryptographic primitives (HKDF-SHA256, ChaCha20-Poly1305 AEAD, NonceStore, transfer tokens) that could be extracted and integrated into D1.

**No implementation work has been performed.** All 12 Founder decisions remain pending.

---

**Document Complete**: W3_EVIDENCE_INDEX.md  
**Classification**: FOUNDER EYES ONLY  
**Status**: COMPLETE — Evidence Index  
**Authority**: Founder — Sole Final Decision-Maker