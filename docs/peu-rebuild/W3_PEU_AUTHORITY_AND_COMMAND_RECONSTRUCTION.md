# W3_PEU_AUTHORITY_AND_COMMAND_RECONSTRUCTION.md
## PEU Authority and Command Reconstruction — Evidence-Based Reconstruction

**Mission**: W3-SE-ARCH-001  
**Classification**: Founder-Authorized Architecture Investigation  
**Authority**: Founder — Sole Final Architectural Decision-Maker  
**Date**: 2026-12-04  
**Status**: IN PROGRESS — Evidence Recovery Complete, Reconstruction In Progress  
**Classification**: FOUNDER EYES ONLY

---

## 1. ORIGINAL PEU ARCHITECTURE — RECOVERED FROM EVIDENCE

### 1.1 Original 6-Room Mesh Architecture (Recovered from `main` branch)

```
┌─────────────────────────────────────────────────────────────────┐
│                    SOVEREIGN PEU — 6-ROOM MESH                   │
├─────────────────────────────────────────────────────────────────┤
│  Room 0 — APEX / SOVEREIGN FUEL                                  │
│  • Cross-room intelligence, threat radar, GL consensus          │
│  • Verdict feed (Art.16), justice log, room fall alarm          │
│  • Warrant tracker, 3FA panel, AVP self-destruct                │
│  • ApexPredator: GL threshold, threat radar, hunt()             │
├─────────────────────────────────────────────────────────────────┤
│  Room 1 — CYPHEREIGN TRIGGER / 3FA CERT                         │
│  • 3FA certification, TOTP, Undisputed, Flex collection         │
│  • RoomCore: 335 lines, compiled NOT linked                     │
├─────────────────────────────────────────────────────────────────┤
│  Room 2 — 16_LAWGIC / JUDGE                                      │
│  • SOLE Green Light Authority (LawGic: 1,060 lines)             │
│  • 3FA validation, Warrant/GL issuance, Threat L1-L5            │
│  • Room 3 override (2 max), Room Fall detection, Justice log    │
│  • Verdict archive (Art.16), Judge status machine, AVP self-destruct│
├─────────────────────────────────────────────────────────────────┤
│  Room 3 — RETRIBUTION / FIRST RESPONDER                          │
│  • Evidence collection, ERM bridge submission                   │
│  • RetributionMode: STANDBY/ACTIVE/WAR/COMMANDING               │
│  • UnresolvedTarget tracking, command doctrine                  │
├─────────────────────────────────────────────────────────────────┤
│  Room 4 — AIZONE / THREAT LOCATOR                                │
│  • Tank doctrine (579 lines), threat acquisition                │
│  • Network flow monitor, target acquisition, warrant receiver   │
├─────────────────────────────────────────────────────────────────┤
│  Room 5 — SIT / SPECIAL INTEL & TACTICS / DOOM SQUAD            │
│  • Honeypot deployment, active drop operations                  │
│  • Commander authorization, 3 zaps → SIT escalation             │
└─────────────────────────────────────────────────────────────────┘
```

### 1.2 Communication Infrastructure — UnixRelay

| Component | Implementation | Status |
|-----------|----------------|--------|
| **UnixRelay** | POSIX AF_UNIX SOCK_STREAM | ✅ Verified |
| **Message Types** | WARRANT, GREEN_LIGHT, ALARM, LAST_STAND, TOKEN_PASS, AUTH_REQUEST, CERTIFY_REQ, WAR_MODE, WAR_STOP, CUSTOM | ✅ Verified |
| **Socket Paths** | `/var/run/sovereign/room<N>.sock` | ✅ Verified |
| **Message Format** | Typed payloads with room routing | ✅ Verified |

---

## 2. LAWGIC — ROOM 2 JUDGE AUTHORITY (AUTHORITATIVE IMPLEMENTATION)

### 2.1 Core Implementation
- **File**: `src/rooms/room2_lawgic/room_core.cpp` (1,060 lines)
- **Header**: `src/rooms/room2_lawgic/room_core.h` (512 lines)
- **Branch**: `main` @ `6957962b7e82c45265887d96bf81397a0bc8be36`
- **Status**: ✅ FUNCTIONAL & VERIFIED — ONLY JUDGE IMPLEMENTATION

### 2.2 Core Capabilities (VERIFIED)

| Capability | Implementation | Evidence |
|------------|----------------|----------|
| **3FA Validation** | `validate_3fa()` — boolean TOTP + Undisputed + Flex | `room_core.cpp:405-420` |
| **Ruling Issuance** | `issue_ruling()` → GRANTED/DENIED + HMAC signature | `room_core.cpp:422-438` |
| **Warrant Issuance** | `issue_warrant()` → `W2-{target}-{ts}` + HMAC | `room_core.cpp:440-458` |
| **Green Light Issuance** | `issue_green_light()` — **ONLY checks `warrant_id.empty()`** | `room_core.cpp:460-472` |
| **Threat Scoring** | L1-L5, auto-warrant at 75, escalation at 90 | `room_core.cpp:480-510` |
| **Room 3 Override** | Max 2 overrides, `auth_token.empty()` check only | `room_core.cpp:630-680` |
| **Room Fall Detection** | TuRF lateral mover, `two_fa_valid = ptr check only` | `room_core.cpp:685-780` |
| **Justice Log** | Ring buffer, `std::hash` (NOT HMAC) | `room_core.cpp:850-870` |
| **Verdict Archive** | Art.16, ring buffer, courtroom banner | `room_core.cpp:872-920` |
| **Judge Status** | ACTIVE/PROBATION/WAR/SUSPENDED + court decay | `room_core.cpp` |
| **AVP Self-Destruct** | `avp_out_selfdestruct()` port seal | `room_core.cpp` |
| **War Mode** | Room 0/2 fall → WAR, 2 rooms → WAR | `room_core.cpp` |

### 2.3 Critical Security Gaps (VERIFIED)

| Gap | Location | Severity |
|-----|----------|----------|
| `validate_3fa()` boolean-only | `room_core.cpp:405-420` | HIGH |
| `issue_green_light()` only `warrant_id.empty()` | `room_core.cpp:460-472` | CRITICAL |
| `process_room3_override()` only `auth_token.empty()` | `room_core.cpp:655` | HIGH |
| `handle_room_fall()` pointer check only | `room_core.cpp:710` | CRITICAL |
| `justice_log()` uses `std::hash` not HMAC | `room_core.cpp:850` | HIGH |
| No replay protection | Throughout | HIGH |
| No key rotation | Master secret only | HIGH |

---

## 3. PYTHON JUDGE SERVER — SOLE HMAC AUTHORITY

### 3.1 Implementation
- **File**: `python/sovereign/judge_server.py` (182 lines)
- **Socket**: `/tmp/sovereign/judge_python.sock` (chmod 0666)
- **Key**: `SECRET_KEY = b"SOVEREIGN_JUDGE_MASTER_KEY_CHANGE_IN_PRODUCTION"` (HARDCODED)
- **TEST_MODE**: `SOVEREIGN_TEST_MODE=1` disables ALL HMAC validation

### 3.2 Critical Security Gaps (VERIFIED)

| Vulnerability | Location | CVSS | Impact |
|---------------|----------|------|--------|
| Hardcoded SECRET_KEY | Line 23 | 9.8 | Forgeable signatures |
| TEST_MODE bypass | Line 26, 150-153 | 10.0 | ALL crypto disabled |
| World-writable socket | Line 47 (chmod 0666) | 9.0 | Local spoofing |
| No replay protection | No nonce store | 6.1 | Replay attacks |
| No key rotation | Static key | 5.9 | Long-term compromise |

### 3.3 JudgeBridge — C++ ↔ Python Bridge (DISCONNECTED)

| Component | Status | Evidence |
|-----------|--------|----------|
| Implementation | ✅ Complete | `src/auth/judge_bridge.cpp` (167 lines) |
| Protocol | ✅ JSON over Unix socket | `judge_bridge.cpp` |
| Daemon Construction | ✅ Created | `sovereign_daemon.cpp:98` |
| **Daemon Integration** | ❌ **NOT WIRED** | Never called in main loop (lines 130-200) |
| Tests | ✅ Pass | `test_integration.cpp:test_judge_bridge()` |

**Impact**: C++ LawGic uses local `issue_ruling()` stub (boolean-only). Python HMAC authority **disconnected**.

---

## 4. GREEN LIGHT TRIGGER — WARRANT/GL LIFECYCLE

### 4.1 Implementation
- **File**: `src/integration/green_light_trigger.cpp` (200+ lines)
- **Warrant Validation**: Map lookup only (`has_warrant()`)
- **GL Validation**: Structural only (non-empty, issued_by==2, not expired)

### 4.2 Critical Gaps (VERIFIED)

| Gap | Location | Severity |
|-----|----------|----------|
| `issue_green_light()` only `warrant_id.empty()` check | `green_light_trigger.cpp:88` | CRITICAL |
| No signature verification on GL | `validate_green_light()` | CRITICAL |
| War Mode bypasses ALL validation | `green_light_trigger.cpp:142-148` | CRITICAL |
| No signature verification on GL | `validate_green_light()` | CRITICAL |
| No replay protection | No nonce store | HIGH |

### 4.3 War Mode Bypass (VERIFIED)
```cpp
// green_light_trigger.cpp:142-148
if (war_mode_) {
    log("⚔ WAR MODE — GL bypass, executing: " + gl.action, "WAR");
    Warrant empty_warrant;
    if (on_buzzkill_) on_buzzkill_(gl, empty_warrant);
    return;
}
```

---

## 5. ERM BRIDGE — EVIDENCE SCORING PIPELINE

### 5.1 Implementation
- **File**: `src/integration/erm_bridge.cpp` (200+ lines)
- **Endpoint**: `/tmp/sovereign/erm_python.sock` (chmod 0666)

### 5.2 Critical FAIL-OPEN Vulnerability (VERIFIED)

```cpp
// erm_bridge.cpp:140-157
if (::connect(...) < 0) {
    log("Python ERM unreachable", "WARN");
    ::close(fd);
    return "{\"score\":0.90,\"passed\":true}";  // FAIL-OPEN!
}
```

**Impact**: ERM down → mock PASS (0.90) → warrant/GL issued without evidence scoring.

---

## 6. GREEN LIGHT / WARRANT / BUZZKILL ENFORCEMENT CHAIN

### 6.1 Chain Flow (VERIFIED)

```
Room 3 (Evidence) → ERMBridge → Python ERM (score ≥ 0.75)
                                    ↓
Room 2 (LawGic) → issue_warrant() + issue_green_light()
                                    ↓
GreenLightTrigger → Broadcast GL → Buzzkill
                                    ↓
Buzzkill.execute() → ERM.has_warrant() + has_green_light() → EXECUTE
```

### 6.2 Buzzkill Enforcement (VERIFIED)

| Check | Implementation |
|-------|----------------|
| Warrant validation | `erm_->has_warrant(target_id, now_ms)` |
| Green Light validation | `erm_->has_green_light(target_id, now_ms)` |
| Zero-tolerance | `execute_zero_tolerance()` bypasses warrant/GL |
| SIT Escalation | 3 zaps → `escalate_to_sit()` |
| Secure wipe | `RAMWiper::secure_zero` on shutdown |

### 6.3 Critical Dependency
**Buzzkill enforcement correctly fails closed** but **depends entirely on ERM being functional and populated**. If ERM Bridge mock fallback activates, warrants/GLs issued without real evidence scoring.

---

## 7. ERM — EVIDENCE/WARRANT/GL STORE

### 7.1 C++ ERM (Verified)
- **Files**: `src/burners/erm.hpp` / `erm.cpp`
- **Storage**: Fixed arrays (32 warrants, 32 GLs, 64 watchlist)
- **Operations**: Linear search, linear validation

### 7.2 Python ERM Server (Security Gaps)
- **File**: `python/sovereign/erm_server.py`
- **Socket**: `/tmp/sovereign/erm_python.sock` (chmod 0666)
- **Issues**: No auth, no replay protection, world-writable socket

---

## 7. AUTH FLOW — 3FA ORCHESTRATION

### 7.1 Implementation
- **Files**: `src/auth/auth_flow.hpp` / `auth_flow.cpp`
- **State Machine**: PENDING_EMAIL → PENDING_LOCATION → PENDING_JUDGE → GRANTED/DENIED

### 7.2 Critical Gap
**Rooms 1, 3, 4, 5 NOT compiled in daemon** → 3FA flow cannot complete.

---

## 7. SCRAMBLE BOOT — HARDWARE-BOUND BOOT SECURITY

### 7.1 Implementation
- **Files**: `src/burners/scramble_boot.hpp` / `scramble_boot.cpp` (570 lines)
- **Boot Keys**: 32 bytes from `/dev/urandom` per room
- **Delivery**: Unix socket (abstract namespace), wiped after delivery
- **Rotation**: Full mesh rotation with key regeneration
- **Hostile MDM Detection**: Socket permission checks
- **War Mode**: Auto-escalation on hostile MDM detection
- **Force Recovery**: Retry until validation passes (War mode)
- **Emergency Halt**: Secure wipe, socket destruction, env cleanup

### 7.2 Status
**Functional & Verified** — Integrated in daemon boot sequence.

---

## 8. TOKEN ENGINE & FLEX / UNDISPUTED TOKENS

### 8.1 TokenEngine (C++)
- **Files**: `src/burners/token.hpp` / `token.cpp` (229 lines)
- **Algorithm**: HMAC-SHA256 (OpenSSL)
- **Key Storage**: `SecureBuffer<64>` with `mlock`
- **PLACEHOLDER Fallback**: `if (!master_secret) master_secret = "PLACEHOLDER"` (CRITICAL GAP)

### 8.2 FlexToken (2-Factor Validation — UNIQUE TO D1)
```cpp
// Mint: factor_one = true (source vouches), factor_two = false
// Verify: factor_two = true only if HMAC matches
bool is_valid(now) = factor_one && factor_two && is_alive(now)
```

### 8.3 UndisputedCoin (C++)
- 6-component HMAC-SHA256 derivation
- Decoy layer (SHA-256, 3hr rotation)
- Tick salt: 0.27s lifespan, self-destructing
- SIT integration on deny()

---

## 9. PREDATOR GATE — TOKEN ENFORCEMENT ENGINE

### 9.1 D1 C++ Implementation (Verified)
- **Files**: `src/burners/predator_gate.hpp/.cpp`
- **Algorithm**: HMAC-SHA256 (OpenSSL), sequence replay protection, rate limiting, strike/burn
- **Validation**: Fuel → Expiry → Room match → HMAC verify → Secure wipe

### 9.2 D2 C++ Implementation (Identical)
- **Repository**: Sovereign_FC_FLOWStation
- **C API Bridge**: Clean `extern "C"` for Python binding

### 9.3 Python BurnerGate — BROKEN
```python
def admit(self, token: bytes, room_id: int) -> bool:
    if token not in bucket:  # NO HMAC VERIFICATION!
        return False
```
**CRITICAL**: NO HMAC verification on admit — set membership only.

---

## 10. 8CV ENGINE

### 10.1 D1 C++ Implementation (Verified)
- **Files**: `src/core/eight_cv.cpp/hpp`, `energy_bank.cpp`, `stabilizer.cpp`, `fc_flow_core.cpp`
- **Benchmarks**: 222K validations/sec/core (verified)
- **Architecture**: 6-room mesh, 0.27s tick, energy accounting, stabilization

### 10.2 D2 Python Figure8Engine (Unverified)
- **File**: `FlowStation-v1.1.0-FC_FLOW.py` (~700 lines)
- **Topology**: Figure-8 (R4+R5→R2→R3→back, R1+R3→R2→R1→back)
- **Innovations**: Entropy gates (80/96 bits), health scoring, override gears

### 10.3 D4 EightCV — STUB
- **File**: `core_engine/src/engine.cpp` + `include/fc_flow/engine/eight_cv.hpp`
- **Status**: 23-line stub (`boot()/shutdown()/is_live()` only)

---

## 11. SCRAMBLE BOOT TOKEN RECOVERY

### 12.1 Boot Key Lifecycle
| Phase | Mechanism |
|-------|-----------|
| **Generation** | `/dev/urandom` → 32 bytes per room |
| **Delivery** | Unix socket (abstract namespace) → wiped after delivery |
| **Validation** | `validate_room()` → `PredatorGate.validate_flex()` |
| **Rotation** | `rotate()` → `wipe_boot_keys()` → `destroy_all_sockets()` → `init()` |
| **Wipe** | `RAMWiper::secure_zero(boot_key, 32)` |
| **Halt** | Wipe keys, destroy sockets, wipe env, state=HALTED |

### 12.2 War Mode Recovery
```cpp
while (true) {
    destroy_room_socket(room_id);
    create_room_socket(room_id);
    generate_boot_key(room_id);
    deliver_boot_key(room_id);
    if (validate_room(room_id, now_ms)) break;
    usleep(WAR_MODE_RETRY_MS);
}
```

### 12.3 Recovery Guarantees
| Guarantee | Mechanism |
|-----------|-----------|
| Forward Secrecy | Old keys wiped before new generated |
| No Key Reuse | Fresh `/dev/urandom` each rotation |
| No Persistence | Keys only in memory, wiped on rotation |
| Compromise Recovery | Force recover retries until clean |

---

## 13. REPOSITORY STATE — ARCHAEOLOGICAL SURVEY

### 14.1 Sovereign_PEU (Division 1)
| Branch | Status | Key Finding |
|--------|--------|-------------|
| `main` | **AUTHORITATIVE** | Only complete Judge/GL/ERM/Buzzkill/8CV |
| `feature/rebrand` | **ARCHIVE** | Deletes LawGic (1,525 lines → 58-line stub) |
| `mesh/socket-layer` | **ARCHIVE** | Breaks daemon build |
| `fix/restore-core-build` | ARCHIVE | Clean UndisputedCoin (456 lines) |
| `archive/room_core_reference/` | ARCHIVE | Room 3 Retribution (910 lines) |

### 14.2 Sovereign_FC_FLOWStation (Division 2)
| Branch | Status |
|--------|--------|
| `main` | C++ PredatorGate OK, Python BurnerGate broken |
| `organize-files` | **ARCHIVE** — Deletes all core connectors |
| `feat/ai-k9-integration` | Feature branch (mock AI) |
| `organize-files` | **ARCHIVE** — Deletes all core connectors |
| `refactor/modularize-burners` | **ARCHIVE** — Skeleton only |

### 14.3 Triage_Monitus- (Division 3)
- **Only `main` branch**
- ProofEngine verified, ExecutorNode XOR mismatch, Sector4Interceptor not built
- Unregistered tests: `test_audit_logging.cpp`, `test_sbom_validation.cpp`, `test_version_metadata.cpp`

### 14.4 FC_FLOW- (Division 4)
- **Only `main` branch**
- 90% stubbed: ERM stub breaks Censor, 90% components not in CMake
- CrossBolt verified, Censor/Monitus/BlackSeal/React/Reflex NOT in CMake

### 14.5 AI-FlowStation (Division 5)
- All cross-division adapters STUB (PEU, FC_FLOW, Triage, Native AI)
- Core platform: REAL (PTY, pipeline, Logic Lock, Memory Depot, Operator Shell)

---

## 15. CRITICAL SECURITY FINDINGS SUMMARY

| # | Vulnerability | Location | CVSS | Status |
|---|---------------|----------|------|--------|
| 1 | Python Judge TEST_MODE bypass | `judge_server.py:150` | 10.0 | UNFIXED |
| 2 | Hardcoded Judge SECRET_KEY | `judge_server.py:23` | 9.8 | UNFIXED |
| 3 | World-writable sockets | `judge_server.py:47` | 9.0 | UNFIXED |
| 4 | TokenEngine PLACEHOLDER fallback | `daemon.cpp:68` | 9.8 | UNFIXED |
| 4 | Python BurnerGate NO HMAC verify | `burner_gate.py:51` | 9.8 | UNFIXED |
| 4 | D3 ExecutorNode XOR vs HMAC | `executor_node.cpp:79` | 9.8 | UNFIXED |
| 4 | ERMBridge mock fallback | `erm_bridge.cpp:157` | 9.5 | UNFIXED |
| 4 | JudgeBridge not wired | `daemon.cpp:98` | 9.0 | UNFIXED |
| 4 | D4 Censor + ERM stub | `censor.cpp:95` | 9.0 | UNFIXED |
| 4 | D4 ERM stub intentional | `erm_stub.hpp` | 9.0 | UNFIXED |
| 5 | D5 all adapters STUB | `flow_server.py` | 8.5 | UNFIXED |
| 5 | War Mode bypass | `green_light_trigger.cpp:142` | 8.8 | UNFIXED |

---

## 15. RECONSTRUCTION STATUS MATRIX

| Component | Original | Current | Status | Action Required |
|-----------|----------|---------|--------|-----------------|
| LawGic (Judge) | 1,060 lines | 1,060 lines (main) | ✅ Preserved | Wire in daemon |
| Room 0 Apex | Full impl | Compiled, NOT linked | ❌ Missing | Add to CMakeLists + wire |
| Room 1 (3FA) | Full impl | Compiled, NOT linked | ❌ Missing | Add to CMakeLists + wire |
| Room 3 (Retribution) | Full impl | Archived in `archive/` | ❌ Missing | Restore from archive |
| Room 4 (AiZone) | Full impl | Compiled, NOT linked | ❌ Missing | Add to CMakeLists + wire |
| Room 5 (SIT) | Full impl | Compiled, NOT linked | ❌ Missing | Add to CMakeLists + wire |
| JudgeBridge | Full impl | Built, NOT wired | ❌ Disconnected | Wire in daemon loop |
| AuthFlow | Full impl | Callbacks unwired | ❌ Partial | Wire callbacks |
| Python Judge | Full impl | TEST_MODE, hardcoded | ⚠️ Critical | Remove TEST_MODE, rotate key |
| Python ERM | Full impl | 0666, no auth | ⚠️ Critical | Fix perms, add auth |
| ERMBridge | Full impl | Mock fallback FAIL-OPEN | ❌ Critical | Remove mock fallback |
| GreenLightTrigger | Full impl | War mode bypass | ⚠️ Critical | Fix war mode, add sig verify |
| LawGic | 1,060 lines | Placeholder checks | ⚠️ Critical | Crypto validation |
| Justice Log | std::hash | Not HMAC | HIGH | HMAC-SHA256 |
| AuthFlow | Full impl | Callbacks unwired | ❌ Partial | Wire Rooms 1,3,4,5 |
| JudgeBridge | Full impl | NOT wired | ❌ Critical | Wire in daemon loop |
| Python Judge | Full impl | TEST_MODE, hardcoded | ❌ Critical | Remove TEST_MODE, rotate key |
| Python ERM | Full impl | 0666, no auth | ❌ Critical | Fix perms, add auth |
| ERMBridge | Full impl | Mock fallback FAIL-OPEN | ❌ Critical | Remove mock fallback |
| GreenLightTrigger | Full impl | War mode bypass | ❌ Critical | Fix war mode, add sig verify |
| LawGic | Full impl | Placeholder checks | ⚠️ Critical | Crypto validation |
| Justice Log | std::hash | Not HMAC | HIGH | HMAC-SHA256 |
| AuthFlow | Full impl | Callbacks unwired | ❌ Partial | Wire Rooms 1,3,4,5 |
| Buzzkill | Full impl | ERM-gated | ✅ Verified | None |
| ERM | Full impl | Correct store | ✅ Verified | None |
| 8CV Engine | 222K ops/sec | 6-room mesh | ✅ Verified | None |
| ScrambleBoot | Full impl | Rotation, MDM detect | ✅ Verified | None |
| PredatorGate | Full impl | Production-grade | ✅ Verified | None |
| TokenEngine | Full impl | PLACEHOLDER fallback | ⚠️ Critical | Require env var |
| FLEX Token | 2-factor | HMAC-SHA256 | ✅ Verified | None |
| UNDISPUTED Coin | 6-comp HMAC | Tick salt 0.27s | ✅ Verified | None |

---

## 16. RECONSTRUCTION ROADMAP

### Phase 1: D1 Authority Restoration (Week 1-2)
1. Add Rooms 0,1,3,4,5 to `src/daemon/CMakeLists.txt`
2. Wire `JudgeBridge` in daemon main loop
3. Remove `ERMBridge` mock fallback
4. Wire `AuthFlow` callbacks for Rooms 1,3,4,5
5. Remove Python Judge `TEST_MODE`
6. Rotate Python Judge `SECRET_KEY`
6. Fix socket permissions (0666→0600)
7. Remove `TokenEngine` PLACEHOLDER fallback
8. Wire `JudgeBridge` in daemon main loop
9. Wire `AuthFlow` callbacks for Rooms 1,3,4,5

### Phase 2: D4 Enforcement Activation (Week 2-3)
1. Remove ERM stub from D4 CMake
2. Add all 9 D4 components to CMakeLists.txt
3. Wire D4 Censor to real ERM
4. Wire D4 BurnerBridge to BurnerIPC socket
5. Activate CrossBolt, SlingshotValidator, BlackSeal, React, Reflex, Monitus

### Phase 3: Cross-Division Adapters (Week 3-4)
1. Implement PEU Adapter (D5→D1)
2. Implement FC_FLOW Adapter (D5→D4)
3. Implement Triage Adapter (D5→D3)
4. Implement Native AI Provider (llama.cpp)

### Phase 4: Hardening (Week 4+)
1. Fix D3 ExecutorNode XOR→HMAC
2. Fix D3 CrossoverNode timing-only
3. Add replay protection (nonce stores)
4. Implement key rotation API
5. Add audit logging, distributed tracing
5. Chaos testing

---

**Report Complete**: W3_PEU_AUTHORITY_AND_COMMAND_RECONSTRUCTION.md  
**Classification**: FOUNDER EYES ONLY  
**Status**: IN PROGRESS — Evidence Recovery Complete, Reconstruction Pending Founder Authorization  
**Authority**: Founder retains final authority