# Security Limitations & Unresolved Issues

**Classification:** SEU PoC — Development  
**Date:** 2026-12-04  
**Authority:** Founder — Sole Final Decision-Maker  
**Status:** COMPLETE — Evidence-based limitation assessment

---

## 1. EXECUTIVE SUMMARY

This document catalogs all known security limitations, unresolved issues, and production gaps identified during the SEU PoC development. Each item is traced to source evidence.

**Total Issues Documented:** 27

---

## 2. CRITICAL SECURITY LIMITATIONS

### 2.1 C++ LawGic 3FA Validation — NO CRYPTOGRAPHIC VERIFICATION
| Aspect | Detail |
|--------|--------|
| **Location** | `src/rooms/room2_lawgic/room_core.cpp` lines 405-420 |
| **Function** | `LawGic::validate_3fa()` |
| **Current Behavior** | `bool ok = s.totp_passed && s.undisputed_received && s.flex_received;` |
| **Required** | Call `TokenEngine::verify_flex()` and proper UndisputedCoin HMAC verification |
| **Impact** | Warrants/Green Lights issued on boolean flags only — no crypto proof |
| **Severity** | **CRITICAL** |

### 2.2 Python Judge Server — TEST_MODE BYPASS
| Aspect | Detail |
|--------|--------|
| **Location** | `python/sovereign/judge_server.py` lines 26, 150-153 |
| **Vulnerability** | `SOVEREIGN_TEST_MODE=1` bypasses ALL HMAC-SHA256 validation |
| **Code** | `if TEST_MODE: return True` |
| **Impact** | Complete crypto bypass in test mode |
| **Severity** | **CRITICAL** |

### 2.3 Python Judge Server — HARDCODED SECRET_KEY
| Aspect | Detail |
|--------|--------|
| **Location** | `python/sovereign/judge_server.py` line 23 |
| **Value** | `b"SOVEREIGN_JUDGE_MASTER_KEY_CHANGE_IN_PRODUCTION"` |
| **Impact** | Master signing key in source code — trivial key compromise |
| **Severity** | **CRITICAL** |

### 2.4 Python Judge Server — WORLD-WRITABLE SOCKET
| Aspect | Detail |
|--------|--------|
| **Location** | `python/sovereign/judge_server.py` line 47 |
| **Code** | `os.chmod(self.socket_path, 0o666)` |
| **Impact** | Any local user can connect and request rulings |
| **Severity** | **CRITICAL** |

### 2.5 Python ERM Server — WORLD-WRITABLE SOCKET
| Aspect | Detail |
|--------|--------|
| **Location** | `python/sovereign/erm_server.py` line 51 |
| **Code** | `os.chmod(socket_path, 0o666)` |
| **Impact** | Any local user can submit evidence for scoring |
| **Severity** | **CRITICAL** |

### 2.6 Python ERM Server — MOCK FALLBACK RETURNS PASS
| Aspect | Detail |
|--------|--------|
| **Location** | `src/integration/erm_bridge.cpp` lines 140-157 |
| **Behavior** | On connection failure, returns `{"score":0.90,"passed":true}` |
| **Impact** | Evidence scoring bypassed when Python ERM unreachable |
| **Severity** | **CRITICAL** |

### 2.7 Warrant/Green Light — NO SIGNATURE VERIFICATION
| Aspect | Detail |
|--------|--------|
| **Location** | `src/integration/green_light_trigger.cpp` lines 236-255 |
| **Functions** | `validate_green_light()`, `validate_warrant()` |
| **Current** | Structural validation only (`gl.valid()`, `has_warrant()`) |
| **Missing** | Verify `judge_signature` HMAC on both Warrant and Green Light |
| **Severity** | **CRITICAL** |

### 2.8 GreenLight::valid() — NO CRYPTO CHECK
| Aspect | Detail |
|--------|--------|
| **Location** | `src/core/mesh_types.h` lines 10-20 |
| **Checks** | Non-empty fields, `issued_by == 2`, not expired |
| **Missing** | `judge_signature` HMAC verification |
| **Severity** | **CRITICAL** |

### 2.9 Warrant::valid() — NO CRYPTO CHECK
| Aspect | Detail |
|--------|--------|
| **Location** | `src/core/mesh_types.h` lines 22-32 |
| **Checks** | Non-empty fields, `issued_by == 2`, not executed, not expired |
| **Missing** | `judge_signature` HMAC verification |
| **Severity** | **CRITICAL** |

### 2.10 UnixRelay — NO AUTHENTICATION/ENCRYPTION/REPLAY PROTECTION
| Aspect | Detail |
|--------|--------|
| **Location** | `src/relay/unix_relay.cpp` |
| **Missing** | Message HMAC, encryption, sequence numbers, nonce store |
| **Impact** | Any process can spoof relay messages (WARRANT, GL, ALARM, WAR_MODE) |
| **Severity** | **CRITICAL** |

---

## 3. HIGH SEVERITY ISSUES

### 3.1 GreenLightTrigger War Mode Bypass
| Aspect | Detail |
|--------|--------|
| **Location** | `src/integration/green_light_trigger.cpp` lines 173-179 |
| **Code** | `if (war_mode_) { on_buzzkill_(gl, empty_warrant); return; }` |
| **Impact** | War mode bypasses ALL Green Light validation |
| **Severity** | **HIGH** |

### 3.2 JudgeBridge — NOT WIRED IN DAEMON
| Aspect | Detail |
|--------|--------|
| **Location** | `src/daemon/sovereign_daemon.cpp` line 98 |
| **Behavior** | Created but never called in main loop |
| **Impact** | Python Judge Server completely disconnected from C++ LawGic |
| **Severity** | **HIGH** |

### 3.3 ERMBridge — NOT WIRED IN DAEMON
| Aspect | Detail |
|--------|--------|
| **Location** | `src/daemon/sovereign_daemon.cpp` |
| **Behavior** | Not instantiated or connected |
| **Impact** | C++ rooms cannot use Python ERM for evidence scoring |
| **Severity** | **HIGH** |

### 3.4 FCFlowCore::mint_token() — REGRESSION
| Aspect | Detail |
|--------|--------|
| **Location** | `src/core/fc_flow_core.cpp` lines 97-120 |
| **Issue** | `factor_two = true` at mint (bypasses verification) + `simple_hash()` not HMAC |
| **Impact** | FlexToken two-factor design completely bypassed |
| **Severity** | **HIGH** |

### 3.5 Triage Monitus D3 — HMAC/XOR MISMATCH
| Aspect | Detail |
|--------|--------|
| **ProofEngine** | `src/sectors/s0_monitus/monitus_proof_engine.cpp` — HMAC-SHA256 |
| **ExecutorNode** | `src/sectors/s5_executor/executor_node.cpp` — XOR verification |
| **Impact** | Cryptographically incompatible — tests pass only with constructed XOR |
| **Severity** | **HIGH** |

### 3.6 D4 FC_FLOW- Censor — ERM STUB BREAKS ENFORCEMENT
| Aspect | Detail |
|--------|--------|
| **Location** | `core_engine/include/fc_flow/enforcement/erm_stub.hpp` line 11 |
| **Code** | `bool has_warrant(...) const { return false; }` |
| **Impact** | Censor enforcement ALWAYS denied — operationally non-functional |
| **Severity** | **HIGH** |

### 3.7 test_room2.cpp — 36 TESTS NEVER RUN
| Aspect | Detail |
|--------|--------|
| **Location** | `tests/test_room2.cpp` |
| **Issue** | Not in `tests/CMakeLists.txt` |
| **Impact** | LawGic unit tests completely unexecuted |
| **Severity** | **HIGH** |

### 3.8 Rooms 0,1,3,4,5 — NOT COMPILED IN DAEMON
| Aspect | Detail |
|--------|--------|
| **Location** | `CMakeLists.txt` (root) |
| **Current** | Only `room2_lawgic` compiled into `sovereign_daemon` |
| **Impact** | 5/6 rooms disconnected from operational daemon |
| **Severity** | **HIGH** |

---

## 4. MEDIUM SEVERITY ISSUES

### 4.1 AV_IN / AV_OUT — EMPTY FILES
| Aspect | Detail |
|--------|--------|
| **Location** | `src/core/av_in.cpp`, `av_in.hpp`, `av_out.cpp`, `av_out.hpp` |
| **Status** | 0 lines — completely unimplemented |
| **Impact** | Sector Zero protection (AV_IN) and recovery coordination (AV_OUT) missing |
| **Severity** | **MEDIUM** |

### 4.2 DOTS 3-10 RULE — UNIMPLEMENTED
| Aspect | Detail |
|--------|--------|
| **Founder Doctrine** | 3 commands → ghost → refer Judge → GL→R3, Warrant→R4+R5+Buzzkill |
| **Implementation** | 0 of 8 rules implemented |
| **Severity** | **MEDIUM** |

### 4.3 Sector 1 (Guardian) — ENUM ONLY
| Aspect | Detail |
|--------|--------|
| **Location** | `src/core/mesh_types.h` / `triage_types.hpp` |
| **Status** | Enum defined, no implementation |
| **Severity** | **MEDIUM** |

### 4.4 Sector 4 (Monitor) — ENUM ONLY
| Aspect | Detail |
|--------|--------|
| **Location** | `triage_types.hpp` line 17 |
| **Status** | Enum defined, no implementation |
| **Severity** | **MEDIUM** |

### 4.5 8CV Tick Scheduler — MISSING
| Aspect | Detail |
|--------|--------|
| **Founder Directive** | Skipped ticks (1,3,5...), 8 workers, 3.7Hz heartbeat |
| **Current** | Only `EightCV` counter, no scheduler |
| **Severity** | **MEDIUM** |

### 4.5 Replay Protection — PARTIAL
| Aspect | Detail |
|--------|--------|
| **FlexToken** | Timestamp window (30s) + HMAC — ✓ |
| **Warrant/GL** | No nonce/sequence — ✗ |
| **Relay** | No replay protection — ✗ |
| **Python Judge** | Timestamp check only — partial |
| **Severity** | **MEDIUM** |

### 4.6 Socket Permissions — INCONSISTENT
| Aspect | Detail |
|--------|--------|
| **C++ Rooms** | `SOVEREIGN_SOCK_PERMS = 0700` (root only) |
| **Python Servers** | `0o666` (world writable) |
| **Severity** | **MEDIUM** |

---

## 5. LOW SEVERITY / ARCHITECTURAL

### 5.1 Naming Collisions
| Name | Meanings |
|------|----------|
| **EvoFuse** | D1 rebrand: LawGic stub; D2: 8CV Hub; D4: Judge stub |
| **Room 2** | D1: LawGic/Judge; D2: EvoFuse; D3: Crossover; D4: EvoFuse stub |
| **Room 0** | D1: Key Vault; D2: SovereignFuel; D3: Monitus; D4: SovereignFuel |
| **Room 3** | D1: Retribution; D2: Pass Patrol; D3: Crossover; D4: Vortex |

### 5.2 Duplicate Implementations
| Capability | Implementations |
|------------|-----------------|
| LawGic | `src/rooms/room2_lawgic/` (1060 lines) + orphaned `rooms/room2_lawgic/` (494 lines) |
| UndisputedCoin | D1 main + D1 rebrand (EVP_MAC) + D4 (libsodium) |
| PredatorGate | D1 + D2 (separate CMake) |

### 5.3 Orphaned/Deleted Components
| Component | Status |
|-----------|--------|
| Room 4 (AiZone) | Deleted in feature/rebrand branch |
| Room 5 variants | Multiple in feature/rebrand |
| Buzzkill fixes | 4 files in feature/rebrand, not in main |
| Mesh socket enhancements | feature/rebrand + mesh/socket-layer only |

---

## 6. RESOLUTION PRIORITY MATRIX

| Priority | Issues | Action |
|----------|--------|--------|
| **P0** | CRITICAL (10) + HIGH (8) | Fix before any production deployment |
| **P1** | MEDIUM (6) | Resolve in Phase 1 |
| **P2** | LOW/ARCH (5) | Document, defer to Phase 2+ |

---

## 7. POС-SPECIFIC LIMITATIONS

| Limitation | PoC Approach | Production Gap |
|------------|--------------|----------------|
| Real socket communication | Mocked function calls | Connect AF_UNIX/AF_INET |
| Real SECRET_KEY management | Hardcoded test key | Env var / vault |
| Python Judge integration | Mock class | Wire JudgeBridge + fix crypto |
| UnixRelay transport | Not used | Connect AF_UNIX sockets |
| AV_IN/AV_OUT | Not demo'd | Implement TuRF layer |
| DOTS 3-10 | Not demo'd | Implement rule engine |
| Sector recovery | Mocked rotation | Full AV_OUT orchestration |

---

## 8. CONCLUSION

**The SEU PoC successfully demonstrates the enforcement lifecycle architecture but exposes 27 security limitations requiring resolution before production deployment.**

**Top 5 Immediate Actions:**
1. Fix C++ LawGic 3FA crypto validation
2. Remove TEST_MODE from Python Judge
3. Externalize SECRET_KEY
4. Implement Warrant/GL signature verification
5. Archive dangerous branches (feature/rebrand, mesh/socket-layer, organize-files)

---

*Prepared by: SEU PoC Development Agent*  
*Date: 2026-12-04*  
*Authority: Founder retains sole final authority*  
*File: `/root/FlowStation-CommandCenter/repos/AI-FlowStation/seu_poc/SECURITY_LIMITATIONS_AND_UNRESOLVED_ISSUES.md`*