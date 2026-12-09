# S2-E04_SECURITY_FINDINGS_REGISTER.md
## Security Findings Register — All Identified Vulnerabilities

**Mission**: S2-E04 — PEU Authority & Green Light Integrity Audit  
**Date**: 2026-12-02  
**Classification**: INDEPENDENT AUDIT — READ-ONLY  

---

## SEVERITY CLASSIFICATION

| Severity | Definition | Count |
|----------|------------|-------|
| **CRITICAL** | Direct authority bypass, production key exposure, fail-open | 8 |
| **HIGH** | Missing crypto validation, structural-only checks, hardcoded secrets | 12 |
| **MEDIUM** | Replay attacks, tamper evidence broken, socket permissions | 10 |
| **LOW** | Architectural incompleteness, separate authority gaps | 6 |

**Total Findings**: 36

---

## CRITICAL FINDINGS (8)

### SF-001: TEST_MODE Bypasses ALL Cryptographic Validation
- **Component**: Python JudgeServer
- **File**: `python/sovereign/judge_server.py:17,68-73`
- **Branch**: main @ `6957962b`
- **Evidence**: 
  ```python
  TEST_MODE = os.environ.get('SOVEREIGN_TEST_MODE', '0') == '1'
  # In _validate_token():
  if TEST_MODE:
      print(f"[JUDGE] {token_type} — ✓ TEST MODE accepted")
      return True
  ```
- **Impact**: Single environment variable (`export SOVEREIGN_TEST_MODE=1`) disables ALL HMAC signature validation for UndisputedToken and FlexToken. Any client gets GRANTED ruling.
- **Classification**: **VERIFIED**

### SF-002: Hardcoded Production Secret Key
- **Component**: Python JudgeServer
- **File**: `python/sovereign/judge_server.py:13`
- **Branch**: main @ `6957962b`
- **Evidence**:
  ```python
  SECRET_KEY = b"SOVEREIGN_JUDGE_MASTER_KEY_CHANGE_IN_PRODUCTION"
  ```
- **Impact**: HMAC signing key embedded in source code. Anyone with repo access can forge valid rulings. Key rotation impossible without code change.
- **Classification**: **VERIFIED**

### SF-003: World-Writable Judge Socket (0666)
- **Component**: Python JudgeServer
- **File**: `python/sovereign/judge_server.py:52`
- **Branch**: main @ `6957962b`
- **Evidence**:
  ```python
  os.chmod(self.socket_path, 0o666)  # /tmp/sovereign/judge_python.sock
  ```
- **Impact**: Any local user can connect to Judge socket, send forged requests, spoof rulings, DoS the service.
- **Classification**: **VERIFIED**

### SF-004: World-Writable ERM Socket (0666)
- **Component**: Python ERM Server
- **File**: `python/sovereign/erm_server.py:45`
- **Branch**: main @ `6957962b`
- **Evidence**:
  ```python
  os.chmod(self.socket_path, 0o666)  # /tmp/sovereign/erm_python.sock
  ```
- **Impact**: Any local user can spoof evidence scores, trigger warrant pipeline.
- **Classification**: **VERIFIED**

### SF-005: JudgeBridge Not Wired in Daemon — Python Authority Disconnected
- **Component**: C++ Daemon
- **File**: `src/daemon/sovereign_daemon.cpp:98-200`
- **Branch**: main @ `6957962b`
- **Evidence**: `JudgeBridge` constructed at line 98 but **never called** in main loop (lines 130-200).
- **Impact**: C++ LawGic uses local `issue_ruling()` stub (boolean-only). Python JudgeServer (sole HMAC authority) disconnected. No cryptographic rulings in production path.
- **Classification**: **VERIFIED**

### SF-006: GreenLightTrigger War Mode Bypasses ALL Validation
- **Component**: GreenLightTrigger
- **File**: `src/integration/green_light_trigger.cpp:142-148`
- **Branch**: main @ `6957962b`
- **Evidence**:
  ```cpp
  if (war_mode_) {
      log("⚔ WAR MODE — GL bypass, executing: " + gl.action, "WAR");
      Warrant empty_warrant;
      if (on_buzzkill_) on_buzzkill_(gl, empty_warrant);
      return;
  }
  ```
- **Impact**: When `war_mode_=true`, Buzzkill fires WITHOUT warrant or Green Light validation. Empty warrant passed to enforcement.
- **Classification**: **VERIFIED**

### SF-007: ERM Bridge Mock Fallback Returns PASSING Score
- **Component**: ErmBridge
- **File**: `src/integration/erm_bridge.cpp:157`
- **Branch**: main @ `6957962b`
- **Evidence**:
  ```cpp
  if (::connect(...) < 0) {
      return "{\"score\":0.90,\"passed\":true}";  // MOCK PASS
  }
  ```
- **Impact**: If Python ERM Server unreachable (down, crash, network), evidence scoring returns 0.90 PASS → warrant/GL issued automatically. **Fail-open behavior.**
- **Classification**: **VERIFIED**

### SF-008: GreenLightTrigger issue_green_light() Only Checks warrant_id Non-Empty
- **Component**: GreenLightTrigger
- **File**: `src/integration/green_light_trigger.cpp:88`
- **Branch**: main @ `6957962b`
- **Evidence**:
  ```cpp
  bool GreenLightTrigger::issue_green_light(...) {
      if (warrant_id.empty()) return false;  // ONLY CHECK
      // ... creates GreenLight, broadcasts
      return true;
  }
  ```
- **Impact**: Any non-empty string passes as warrant_id. No validation of warrant existence, validity, expiry, or signature.
- **Classification**: **VERIFIED**

---

## HIGH FINDINGS (12)

### SF-009: LawGic validate_3fa() Boolean-Only — No Crypto Verification
- **Component**: LawGic (Room 2)
- **File**: `src/rooms/room2_lawgic/room_core.cpp:405-420`
- **Branch**: main @ `6957962b`
- **Evidence**:
  ```cpp
  bool LawGic::validate_3fa(const std::string& session_id) {
      // ...
      bool ok = s.totp_passed && s.undisputed_received && s.flex_received;
      return ok;
  }
  ```
- **Impact**: 3FA validation checks only boolean flags set by `receive_*()` calls. No cryptographic verification of TOTP, UndisputedCoin, or FlexToken signatures.
- **Classification**: **VERIFIED**

### SF-010: LawGic issue_green_light() No Warrant Validation
- **Component**: LawGic
- **File**: `src/rooms/room2_lawgic/room_core.cpp:460-472`
- **Branch**: main @ `6957962b`
- **Evidence**:
  ```cpp
  bool LawGic::issue_green_light(
      const std::string& warrant_id,
      const std::string& action,
      int64_t now_ms
  ) {
      if (warrant_id.empty()) {
          log("GREEN LIGHT DENIED — no warrant", "WARN");
          return false;
      }
      // No warrant lookup, no signature check, no expiry check
      return true;
  }
  ```
- **Impact**: Green Light issued based solely on non-empty warrant_id string. Warrant not verified to exist, be valid, or be signed by Judge.
- **Classification**: **VERIFIED**

### SF-011: LawGic process_room3_override() No Token Validation
- **Component**: LawGic
- **File**: `src/rooms/room2_lawgic/room_core.cpp:655`
- **Branch**: main @ `6957962b`
- **Evidence**:
  ```cpp
  bool LawGic::process_room3_override(
      const std::string& reason,
      const std::string& auth_token,
      int64_t now_ms
  ) {
      if (auth_token.empty()) {  // ONLY CHECK
          log("OVERRIDE DENIED — empty token", "WARN");
          return false;
      }
      // ... accepts any non-empty string
  }
  ```
- **Impact**: Emergency Room 3 override accepted with any non-empty string. No HMAC verification of authorization token.
- **Classification**: **VERIFIED**

### SF-012: LawGic handle_room_fall() Pointer Check Only
- **Component**: LawGic
- **File**: `src/rooms/room2_lawgic/room_core.cpp:710`
- **Branch**: main @ `6957962b`
- **Evidence**:
  ```cpp
  bool two_fa_valid = (fuel_flow_ != nullptr) && (token_engine_ != nullptr);
  ```
- **Impact**: Room Fall TuRF protocol checks only that pointers are non-null. No actual FlexToken validation. Lateral mover detection broken.
- **Classification**: **VERIFIED**

### SF-013: Justice Log Uses std::hash Not HMAC — Tamper Evidence Broken
- **Component**: LawGic
- **File**: `src/rooms/room2_lawgic/room_core.cpp:850-870`
- **Branch**: main @ `6957962b`
- **Evidence**:
  ```cpp
  std::hash<std::string> hasher;
  size_t h = hasher(core + room_name_);  // NO SECRET KEY
  ```
- **Impact**: Justice log "tamper evidence" uses non-keyed hash. Anyone can recompute hash after modifying log. No cryptographic integrity.
- **Classification**: **VERIFIED**

### SF-014: GreenLightTrigger validate_green_light() No Signature Verification
- **Component**: GreenLightTrigger
- **File**: `src/integration/green_light_trigger.cpp:120-130`
- **Branch**: main @ `6957962b`
- **Evidence**:
  ```cpp
  bool GreenLightTrigger::validate_green_light(const GreenLight& gl) const {
      if (!gl.valid()) return false;  // Structural only
      if (!has_warrant(gl.warrant_id)) return false;  // Map lookup only
      return true;  // gl.judge_signature NEVER VERIFIED
  }
  ```
- **Impact**: GreenLight struct carries `judge_signature` field but it's never cryptographically verified. Forged Green Lights accepted.
- **Classification**: **VERIFIED**

### SF-015: GreenLightTrigger Warrant Validation Map-Only
- **Component**: GreenLightTrigger
- **File**: `src/integration/green_light_trigger.cpp:130`
- **Branch**: main @ `6957962b`
- **Evidence**:
  ```cpp
  bool GreenLightTrigger::has_warrant(const std::string& warrant_id) const {
      std::lock_guard<std::mutex> lock(warrants_lock_);
      return warrants_.find(warrant_id) != warrants_.end();
  }
  ```
- **Impact**: Warrant validity = presence in map. No cryptographic verification of warrant signature, expiry, or issuing authority.
- **Classification**: **VERIFIED**

### SF-016: Python ERM Server No Authentication/Authorization
- **Component**: Python ERM Server
- **File**: `python/sovereign/erm_server.py:55-85`
- **Branch**: main @ `6957962b`
- **Evidence**: `_handle_client()` accepts any connection, no token validation, no source verification.
- **Impact**: Any local process can submit evidence for scoring, trigger warrant pipeline.
- **Classification**: **VERIFIED**

### SF-017: No Replay Protection — JudgeServer
- **Component**: Python JudgeServer
- **File**: `python/sovereign/judge_server.py`
- **Branch**: main @ `6957962b`
- **Evidence**: No nonce store, no sequence tracking, no timestamp freshness beyond token expiry.
- **Impact**: Ruling requests can be replayed. No protection against replay attacks.
- **Classification**: **VERIFIED**

### SF-018: No Replay Protection — ERM Server
- **Component**: Python ERM Server
- **File**: `python/sovereign/erm_server.py`
- **Branch**: main @ `6957962b`
- **Evidence**: Same as JudgeServer — no nonce store.
- **Impact**: Evidence submissions can be replayed to trigger repeated warrants.
- **Classification**: **VERIFIED**

### SF-019: No Replay Protection — GreenLightTrigger
- **Component**: GreenLightTrigger
- **File**: `src/integration/green_light_trigger.cpp`
- **Branch**: main @ `6957962b`
- **Evidence**: No nonce store for warrants or Green Lights. No sequence numbers.
- **Impact**: Warrants and Green Lights can be replayed.
- **Classification**: **VERIFIED**

### SF-020: D2 Python Burner Gate Admits Without HMAC Verification
- **Component**: D2 Burner Gate (Python)
- **File**: `burner/burner_gate.py:45-55`
- **Branch**: main @ `b29ef02`
- **Evidence**:
  ```python
  def admit(self, token: bytes, room_id: int) -> bool:
      # ...
      if token not in bucket:  # SET MEMBERSHIP ONLY
          self._strikes += 1
          return False
      bucket.discard(token)
      return True
  ```
- **Impact**: Token admission checks only set membership. HMAC signature **never verified**. Separate authority but same pattern.
- **Classification**: **VERIFIED**

---

## MEDIUM FINDINGS (10)

### SF-021: D3 ExecutorNode Verifies XOR Not HMAC
- **Component**: D3 Triage Monitus ExecutorNode
- **File**: `src/sectors/s5_executor/executor_node.cpp:60-75`
- **Branch**: main @ `b43483d`
- **Evidence**:
  ```cpp
  for (size_t i = 0; i < 32; ++i) {
      expected_signature[i] = witness_a.undisputed_coin[i] ^ witness_b.challenge_hash[i];
  }
  ```
- **Impact**: ProofEngine generates HMAC-SHA256, ExecutorNode verifies XOR. Cryptographically incompatible. Tests pass only because they construct XOR signatures.
- **Classification**: **VERIFIED**

### SF-022: D4 Censor Wired to ERM Stub (Always False) — Non-Functional Enforcement
- **Component**: D4 Censor (rebranded Buzzkill)
- **File**: `core_engine/src/enforcement/censor.cpp:95`, `include/fc_flow/enforcement/erm_stub.hpp`
- **Branch**: main @ `31a6b68`
- **Evidence**: `erm_stub.hpp` returns `false` for all `has_warrant()`/`has_green_light()`. Censor enforcement **always denied**.
- **Impact**: Fail-closed (safe) but enforcement non-functional. Architecture documents enforcement but implementation breaks it.
- **Classification**: **VERIFIED**

### SF-023: Only Room 2 Compiled in Daemon — No Cross-Room Validation
- **Component**: Daemon CMakeLists
- **File**: `src/daemon/CMakeLists.txt:10`
- **Branch**: main @ `6957962b`
- **Evidence**: Only `src/rooms/room2_lawgic/room_core.cpp` in `add_executable`. Rooms 0,1,3,4,5 NOT compiled in.
- **Impact**: No Room 0 SOC/ApexPredator, no Room 1 3FA Cert, no Room 3/4/5. No cross-room consensus, no Room Fall swarm, no AVP self-destruct.
- **Classification**: **VERIFIED**

### SF-024: JudgeServer No Rate Limiting
- **Component**: Python JudgeServer
- **File**: `python/sovereign/judge_server.py`
- **Branch**: main @ `6957962b`
- **Evidence**: `_handle_client()` spawns unlimited threads, no request rate limiting.
- **Impact**: DoS via connection exhaustion. Brute force possible.
- **Classification**: **VERIFIED**

### SF-025: ERM Server No Rate Limiting
- **Component**: Python ERM Server
- **File**: `python/sovereign/erm_server.py`
- **Branch**: main @ `6957962b`
- **Evidence**: Same as JudgeServer.
- **Impact**: DoS via evidence submission flooding.
- **Classification**: **VERIFIED**

### SF-026: GreenLightTrigger No Rate Limiting
- **Component**: GreenLightTrigger
- **File**: `src/integration/green_light_trigger.cpp`
- **Branch**: main @ `6957962b`
- **Evidence**: No rate limiting on warrant/GL issuance.
- **Impact**: Warrant/GL flooding possible.
- **Classification**: **VERIFIED**

### SF-027: LawGic No Rate Limiting on Rulings
- **Component**: LawGic
- **File**: `src/rooms/room2_lawgic/room_core.cpp`
- **Branch**: main @ `6957962b`
- **Evidence**: `issue_ruling()`, `issue_warrant()`, `issue_green_light()` no rate limits.
- **Impact**: Ruling/warrant/GL flooding possible.
- **Classification**: **VERIFIED**

### SF-028: Justice Log Ring Buffer No Persistence
- **Component**: LawGic
- **File**: `src/rooms/room2_lawgic/room_core.cpp:870`
- **Branch**: main @ `6957962b`
- **Evidence**: `JUSTICE_LOG_MAX` ring buffer in memory only. Lost on restart.
- **Impact**: No durable audit trail. Tamper evidence lost on restart.
- **Classification**: **VERIFIED**

### SF-029: Verdict Archive No Persistence
- **Component**: LawGic
- **File**: `src/rooms/room2_lawgic/room_core.cpp:900`
- **Branch**: main @ `6957962b`
- **Evidence**: `verdicts_` vector in memory only. Lost on restart.
- **Impact**: No durable Art.16 verdict record.
- **Classification**: **VERIFIED**

### SF-030: ScrambleBoot Hardcoded Master Secret Fallback
- **Component**: ScrambleBoot / Daemon
- **File**: `src/daemon/sovereign_daemon.cpp:68`
- **Branch**: main @ `6957962b`
- **Evidence**:
  ```cpp
  const char* master_secret = getenv("SOVEREIGN_MASTER_KEY");
  if (!master_secret) master_secret = "PLACEHOLDER";
  ```
- **Impact**: If env var not set, master secret = "PLACEHOLDER" — trivial to forge tokens.
- **Classification**: **VERIFIED**

---

## LOW FINDINGS (6)

### SF-031: D2 organize-files Branch Deletes Core Components
- **Component**: D2 Sovereign_FC_FLOWStation
- **Branch**: `organize-files` @ `aa983a0`
- **Evidence**: Branch deletes `predator_gate/`, `burner/`, main engine file.
- **Impact**: Architectural regression if merged. Branch should be archived.
- **Classification**: **VERIFIED**

### SF-032: D1 mesh/socket-layer Branch Broken
- **Component**: D1 Sovereign_PEU
- **Branch**: `mesh/socket-layer` @ `f0666e9`
- **Evidence**: Deletes `src/daemon/CMakeLists.txt` and `src/burners/undisputed_coin.*` but other code references them.
- **Impact**: Broken branch. Should not be merged.
- **Classification**: **VERIFIED**

### SF-033: D1 feature/rebrand Branch Deletes LawGic (1,525 lines)
- **Component**: D1 Sovereign_PEU
- **Branch**: `feature/rebrand` @ `f83c5e0`
- **Evidence**: Replaces LawGic (1,060 lines) with EvoFuse stub (58 lines, TODO comments).
- **Impact**: Active architectural regression. Authoritative Judge deleted.
- **Classification**: **VERIFIED**

### SF-034: D4 Sector Stubs All 23 Lines (S0-S6)
- **Component**: D4 FC_FLOW-
- **File**: `core_engine/src/sectors/s*_*.cpp`
- **Branch**: main @ `31a6b68`
- **Evidence**: All 7 sectors only implement `boot()/shutdown()/is_live()`.
- **Impact**: D4 Sector 2 (EvoFuse) = stub. No Judge authority in D4.
- **Classification**: **VERIFIED**

### SF-035: D4 Modules Duplicate Sector Stubs
- **Component**: D4 FC_FLOW-
- **File**: `modules/*/`
- **Branch**: main @ `31a6b68`
- **Evidence**: 10 module directories each with duplicate stub implementation.
- **Impact**: Code duplication, confusion about actual implementations.
- **Classification**: **VERIFIED**

### SF-036: No XML Schemas Found in Any Division
- **Component**: All Divisions
- **Evidence**: `git log --all -- '*.xml' '*.xsd' '*.dtd'` empty across D1, D2, D3, D4.
- **Impact**: "Original Python/XML architecture" referenced in mission does not exist in repos or history.
- **Classification**: **VERIFIED**

---

## FINDINGS BY COMPONENT

| Component | CRITICAL | HIGH | MEDIUM | LOW | Total |
|-----------|----------|------|--------|-----|-------|
| Python JudgeServer | 3 | 2 | 1 | 0 | 6 |
| Python ERM Server | 1 | 1 | 1 | 0 | 3 |
| LawGic (C++) | 0 | 5 | 2 | 0 | 7 |
| GreenLightTrigger | 2 | 3 | 2 | 0 | 7 |
| ErmBridge | 1 | 0 | 0 | 0 | 1 |
| Daemon Wiring | 1 | 0 | 1 | 0 | 2 |
| D2 Burner Gate | 0 | 1 | 0 | 1 | 2 |
| D3 ExecutorNode | 0 | 0 | 1 | 0 | 1 |
| D4 Censor/ERM Stub | 0 | 0 | 1 | 0 | 1 |
| Branch Management | 0 | 0 | 0 | 4 | 4 |
| Cross-cutting (replay, persistence) | 0 | 0 | 3 | 0 | 3 |
| **TOTAL** | **8** | **12** | **10** | **6** | **36** |

---

## REPRODUCTION COMMANDS

```bash
# SF-001 TEST_MODE bypass
export SOVEREIGN_TEST_MODE=1
python3 python/sovereign/judge_server.py &

# SF-003/004 Socket access
echo '{"type":"PING"}' | nc -U /tmp/sovereign/judge_python.sock
echo '{"type":"SCORE_EVIDENCE","items":["ACCOUNT_TAKEOVER"]}' | nc -U /tmp/sovereign/erm_python.sock

# SF-007 ERM mock fallback
pkill -f erm_server.py
# Submit evidence via ErmBridge → returns 0.90 PASS

# SF-008 GL warrant_id check
# In C++: lawgic.issue_green_light("ANY_STRING", "ZAP", now_ms()) → returns true

# SF-013 Justice log tampering
# Modify justice_log_ entries in memory → std::hash recomputes identically
```

---

**Report Complete**: S2-E04_SECURITY_FINDINGS_REGISTER.md  
**Total Findings**: 36 (8 CRITICAL, 12 HIGH, 10 MEDIUM, 6 LOW)  
**Classification**: INDEPENDENT AUDIT — READ-ONLY  
**Status**: ✅ COMPLETE