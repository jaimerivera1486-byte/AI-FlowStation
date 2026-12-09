# S2-E04_REMEDIATION_RECOMMENDATIONS.md
## Remediation Recommendations — PEU Authority Chain Hardening

**Mission**: S2-E04 — PEU Authority & Green Light Integrity Audit  
**Date**: 2026-12-02  
**Classification**: INDEPENDENT AUDIT — READ-ONLY  

---

## EXECUTIVE SUMMARY

This document provides prioritized, actionable remediation recommendations for all identified security findings. Each recommendation includes specific code locations, implementation approach, and verification method.

**Priority Framework**:
- **P0** — Must fix before any production authorization (blocks fail-open)
- **P1** — Must fix for cryptographic integrity (blocks bypass)
- **P2** — Should fix for operational hardening (defense in depth)
- **P3** — Architectural improvements (long-term)

---

## P0 — IMMEDIATE (BLOCKS FAIL-OPEN)

### P0-01: Remove ERM Bridge Mock Fallback
**Finding**: SF-007 — `ErmBridge::send_to_erm()` returns `{"score":0.90,"passed":true}` on connection failure

**Location**: `src/integration/erm_bridge.cpp:140-157`

**Current Code**:
```cpp
if (::connect(fd, ..., sizeof(addr)) < 0) {
    log("Python ERM unreachable", "WARN");
    ::close(fd);
    return "{\"score\":0.90,\"passed\":true}";  // FAIL-OPEN
}
```

**Remediation**:
```cpp
if (::connect(fd, ..., sizeof(addr)) < 0) {
    log("Python ERM unreachable — EVIDENCE SCORING FAILED", "ERROR");
    ::close(fd);
    return "{\"error\":\"ERM_UNREACHABLE\",\"score\":0.0,\"passed\":false}";
}
```

**Verification**: Stop ERM server, submit evidence via ErmBridge → verify score=0.0, passed=false

**Effort**: 1 hour | **Risk**: Low | **Dependencies**: None

---

### P0-02: Remove TEST_MODE from JudgeServer
**Finding**: SF-001 — `SOVEREIGN_TEST_MODE=1` bypasses ALL signature validation

**Location**: `python/sovereign/judge_server.py:17,68-73`

**Current Code**:
```python
TEST_MODE = os.environ.get('SOVEREIGN_TEST_MODE', '0') == '1'

def _validate_token(self, token_data, token_type):
    if TEST_MODE:
        print(f"[JUDGE] {token_type} — ✓ TEST MODE accepted")
        return True
```

**Remediation**: Remove TEST_MODE entirely. Use separate test harness for testing.

```python
# Remove TEST_MODE global
# Remove TEST_MODE bypass in _validate_token()
# Add pytest fixtures for test mode in test suite only
```

**Verification**: Set `SOVEREIGN_TEST_MODE=1`, submit invalid token → verify DENIED

**Effort**: 2 hours | **Risk**: Low | **Dependencies**: Test suite updates

---

### P0-03: Rotate SECRET_KEY to Environment Variable
**Finding**: SF-002 — Hardcoded key `SOVEREIGN_JUDGE_MASTER_KEY_CHANGE_IN_PRODUCTION`

**Location**: `python/sovereign/judge_server.py:13`

**Current Code**:
```python
SECRET_KEY = b"SOVEREIGN_JUDGE_MASTER_KEY_CHANGE_IN_PRODUCTION"
```

**Remediation**:
```python
import os
SECRET_KEY = os.environ.get('SOVEREIGN_JUDGE_SECRET_KEY', b'').encode()
if not SECRET_KEY:
    raise RuntimeError("SOVEREIGN_JUDGE_SECRET_KEY environment variable required")
```

**Verification**: Start JudgeServer without env var → verify startup failure. With valid key → verify HMAC works.

**Effort**: 1 hour | **Risk**: Low | **Dependencies**: Deployment config update

---

### P0-04: Set Socket Permissions to 0600
**Finding**: SF-003, SF-004 — Judge/ERM sockets world-writable (0666)

**Location**: `python/sovereign/judge_server.py:52`, `python/sovereign/erm_server.py:45`

**Current Code**:
```python
os.chmod(self.socket_path, 0o666)
```

**Remediation**:
```python
os.chmod(self.socket_path, 0o600)  # Owner read/write only
# OR use abstract namespace sockets (Linux): @sovereign/judge
```

**Verification**: `ls -la /tmp/sovereign/` → verify 0600. Connect as different user → verify permission denied.

**Effort**: 30 min | **Risk**: Low | **Dependencies**: Daemon user consistency

---

### P0-05: Wire JudgeBridge in Daemon Main Loop
**Finding**: SF-005 — JudgeBridge constructed but never called

**Location**: `src/daemon/sovereign_daemon.cpp:98-200`

**Current State**: `JudgeBridge judge_bridge(relay, "/tmp/sovereign/judge_python.sock");` at line 98, never used.

**Remediation**: Integrate into LawGic or call directly when ruling needed.

```cpp
// Option A: Add to LawGic constructor and call from issue_ruling()
LawGic::LawGic(..., JudgeBridge* judge_bridge) : judge_bridge_(judge_bridge) {}

mesh::JudgeRuling LawGic::issue_ruling(const std::string& session_id, int64_t now_ms) {
    if (!validate_3fa(session_id)) return mesh::JudgeRuling::DENIED;
    
    // Build tokens from session
    UndisputedToken undisputed = ...;
    FlexToken flex = ...;
    
    // Call Python Judge via bridge
    if (judge_bridge_) {
        auto ruling = judge_bridge_->request_ruling(session_id, undisputed, flex);
        if (ruling.factors_complete && ruling.coin_verified && ruling.flex_verified) {
            return mesh::JudgeRuling::GRANTED;
        }
    }
    return mesh::JudgeRuling::DENIED;
}
```

**Verification**: Start daemon with JudgeServer running → submit 3FA → verify Python ruling received with HMAC signature.

**Effort**: 4 hours | **Risk**: Medium | **Dependencies**: P0-01, P0-02, P0-03, P0-04

---

### P0-06: Fix Daemon Master Secret Fallback
**Finding**: SF-030 — `PLACEHOLDER` master secret if env var not set

**Location**: `src/daemon/sovereign_daemon.cpp:68`

**Current Code**:
```cpp
const char* master_secret = getenv("SOVEREIGN_MASTER_KEY");
if (!master_secret) master_secret = "PLACEHOLDER";
```

**Remediation**:
```cpp
const char* master_secret = getenv("SOVEREIGN_MASTER_KEY");
if (!master_secret) {
    fprintf(stderr, "[DAEMON] FATAL: SOVEREIGN_MASTER_KEY environment variable required\n");
    return 1;
}
```

**Verification**: Start daemon without env var → verify exit code 1.

**Effort**: 30 min | **Risk**: Low | **Dependencies**: Deployment config

---

## P1 — CRYPTOGRAPHIC INTEGRITY (BLOCKS BYPASS)

### P1-01: Add HMAC Verification to GreenLightTrigger::validate_green_light()
**Finding**: SF-014 — `judge_signature` field never verified

**Location**: `src/integration/green_light_trigger.cpp:120-130`

**Current Code**:
```cpp
bool GreenLightTrigger::validate_green_light(const GreenLight& gl) const {
    if (!gl.valid()) return false;
    if (!has_warrant(gl.warrant_id)) return false;
    return true;  // gl.judge_signature IGNORED
}
```

**Remediation**:
```cpp
bool GreenLightTrigger::validate_green_light(const GreenLight& gl) const {
    if (!gl.valid()) return false;
    if (!has_warrant(gl.warrant_id)) return false;
    
    // Verify judge_signature using TokenEngine
    if (gl.judge_signature.empty()) {
        log("GL REJECTED — empty judge_signature", "REJECT");
        return false;
    }
    
    // Verify signature matches expected HMAC
    // Requires TokenEngine reference in GreenLightTrigger
    std::string expected = compute_expected_gl_signature(gl);
    if (!constant_time_compare(gl.judge_signature, expected)) {
        log("GL REJECTED — invalid judge_signature", "REJECT");
        return false;
    }
    
    return true;
}
```

**Verification**: Forge GreenLight with invalid signature → verify REJECTED. Valid signature → ACCEPTED.

**Effort**: 3 hours | **Risk**: Medium | **Dependencies**: TokenEngine access in GreenLightTrigger, P0-05

---

### P1-02: Add Warrant Validation to LawGic::issue_green_light()
**Finding**: SF-010 — Only checks `warrant_id.empty()`

**Location**: `src/rooms/room2_lawgic/room_core.cpp:460-472`

**Current Code**:
```cpp
bool LawGic::issue_green_light(
    const std::string& warrant_id,
    const std::string& action,
    int64_t now_ms
) {
    if (warrant_id.empty()) return false;
    // No warrant lookup, no signature check
    return true;
}
```

**Remediation**:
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
    
    // Verify warrant exists and is valid in ERM
    if (!erm_->has_warrant(warrant_id, now_ms)) {
        log("GREEN LIGHT DENIED — warrant not found or expired", "WARN");
        return false;
    }
    
    const Warrant* w = erm_->get_warrant(warrant_id);
    if (!w || !w->valid()) {
        log("GREEN LIGHT DENIED — warrant invalid", "WARN");
        return false;
    }
    
    // Verify warrant judge_signature
    if (w->judge_signature.empty()) {
        log("GREEN LIGHT DENIED — warrant missing signature", "WARN");
        return false;
    }
    
    // Generate GL with proper signature binding to warrant
    // ...
    return true;
}
```

**Verification**: Call with non-existent warrant_id → DENIED. Expired warrant → DENIED. Valid warrant → GRANTED.

**Effort**: 2 hours | **Risk**: Low | **Dependencies**: ERM integration

---

### P1-03: Add HMAC Verification to LawGic::process_room3_override()
**Finding**: SF-011 — Only checks `auth_token.empty()`

**Location**: `src/rooms/room2_lawgic/room_core.cpp:655`

**Current Code**:
```cpp
bool LawGic::process_room3_override(
    const std::string& reason,
    const std::string& auth_token,
    int64_t now_ms
) {
    if (auth_token.empty()) return false;
    // Accepts any non-empty string
}
```

**Remediation**:
```cpp
bool LawGic::process_room3_override(...) {
    if (auth_token.empty()) return false;
    
    // Verify auth_token is valid HMAC from Room 3
    // Expected: HMAC(master_secret, reason + timestamp + "R3_OVERRIDE")
    std::string expected = compute_override_token(reason, now_ms);
    if (!constant_time_compare(auth_token, expected)) {
        log("OVERRIDE DENIED — invalid auth_token", "WARN");
        return false;
    }
    
    // ... rest of override logic
}
```

**Verification**: Submit override with invalid token → DENIED. Valid token → ACCEPTED (max 2).

**Effort**: 2 hours | **Risk**: Low | **Dependencies**: TokenEngine access

---

### P1-04: Add FlexToken Validation to LawGic::handle_room_fall()
**Finding**: SF-012 — Pointer check only

**Location**: `src/rooms/room2_lawgic/room_core.cpp:710`

**Current Code**:
```cpp
bool two_fa_valid = (fuel_flow_ != nullptr) && (token_engine_ != nullptr);
```

**Remediation**:
```cpp
// Require actual FlexToken from fallen room
// Room 0 SOC should provide FlexToken as part of fall detection
bool two_fa_valid = false;
if (fuel_flow_ && token_engine_) {
    // Request FlexToken from Room 0 or fallen room's last known state
    // For now: check if fallen room had valid FlexToken in ERM
    const Warrant* w = erm_->get_warrant("room_" + std::to_string(fallen_room));
    if (w && w->valid()) {
        // Verify FlexToken for this room transition
        FlexToken flex = get_flex_token_for_room(fallen_room);
        two_fa_valid = token_engine_->verify_flex(flex, now_ms);
    }
}

if (!two_fa_valid) {
    // TuRF ALERT — lateral mover
    // ... existing TuRF logic
}
```

**Verification**: Simulate room fall with valid FlexToken → normal swarm. Without FlexToken → TuRF alert.

**Effort**: 3 hours | **Risk**: Medium | **Dependencies**: ERM warrant tracking per room, FlexToken retrieval

---

### P1-05: Replace std::hash Justice Log with HMAC-SHA256
**Finding**: SF-013 — `std::hash` not HMAC, tamper evidence broken

**Location**: `src/rooms/room2_lawgic/room_core.cpp:850-870`

**Current Code**:
```cpp
std::hash<std::string> hasher;
size_t h = hasher(core + room_name_);
std::ostringstream sig_ss;
sig_ss << std::hex << h;
std::string sig = sig_ss.str().substr(0, 16);
```

**Remediation**:
```cpp
// Add session secret to LawGic constructor
LawGic::LawGic(..., const uint8_t* justice_key, size_t justice_key_len) 
    : justice_key_(justice_key, justice_key + justice_key_len) {}

// In justice_log():
std::string core = ...; // same as before
uint8_t hmac[32];
hmac_sha256(justice_key_.data(), justice_key_.size(),
            reinterpret_cast<const uint8_t*>(core.c_str()), core.size(),
            hmac);
std::ostringstream sig_ss;
for (int i = 0; i < 16; i++) sig_ss << std::hex << std::setw(2) << std::setfill('0') << (int)hmac[i];
std::string sig = sig_ss.str();
```

**Verification**: Modify justice log entry in memory → verify HMAC mismatch detected.

**Effort**: 3 hours | **Risk**: Low | **Dependencies**: Justice key provisioning

---

### P1-06: Add Replay Protection (Nonce Stores)
**Finding**: SF-016, SF-017, SF-018 — No replay protection in JudgeServer, ERM Server, GreenLightTrigger

**Locations**: 
- `python/sovereign/judge_server.py`
- `python/sovereign/erm_server.py`
- `src/integration/green_light_trigger.cpp`

**Remediation Pattern** (apply to all three):

```python
# JudgeServer / ERM Server
class ReplayProtector:
    def __init__(self, ttl_seconds=300):
        self.seen = {}  # nonce -> expiry_time
        self.ttl = ttl_seconds
    
    def check_and_store(self, nonce: str) -> bool:
        now = time.time()
        # Clean expired
        self.seen = {k:v for k,v in self.seen.items() if v > now}
        if nonce in self.seen:
            return False  # REPLAY DETECTED
        self.seen[nonce] = now + self.ttl
        return True

# In _handle_client():
nonce = request.get('nonce', '')
if not nonce or not replay_protector.check_and_store(nonce):
    return {'error': 'REPLAY_DETECTED'}
```

```cpp
// GreenLightTrigger
class NonceStore {
    std::unordered_map<std::string, int64_t> nonces_;
    std::mutex mutex_;
    int64_t ttl_ms_;
public:
    NonceStore(int64_t ttl_ms = 300000) : ttl_ms_(ttl_ms) {}
    
    bool check_and_store(const std::string& nonce, int64_t now_ms) {
        std::lock_guard<std::mutex> lock(mutex_);
        // Clean expired
        for (auto it = nonces_.begin(); it != nonces_.end(); ) {
            if (now_ms - it->second > ttl_ms_) it = nonces_.erase(it);
            else ++it;
        }
        if (nonces_.count(nonce)) return false;
        nonces_[nonce] = now_ms;
        return true;
    }
};
```

**Verification**: Replay same request twice → second request REJECTED.

**Effort**: 4 hours | **Risk**: Medium | **Dependencies**: Request protocol update (add nonce field)

---

### P1-07: Add HMAC Verification to D2 Python Burner Gate admit()
**Finding**: SF-020 — Set membership only, no HMAC verify

**Location**: `burner/burner_gate.py:45-55` (Sovereign_FC_FLOWStation)

**Current Code**:
```python
def admit(self, token: bytes, room_id: int) -> bool:
    if token not in bucket:  # NO HMAC VERIFY
        return False
```

**Remediation**:
```python
def admit(self, token: bytes, room_id: int) -> bool:
    # Verify HMAC before set membership
    expected = self._compute_token_hmac(token, room_id)
    if not hmac.compare_digest(token, expected):
        return False
    # ... rest of admit logic
```

**Verification**: Submit token with invalid HMAC → REJECTED.

**Effort**: 2 hours | **Risk**: Low | **Dependencies**: D2 coordination

---

## P2 — OPERATIONAL HARDENING

### P2-01: Add Rate Limiting to All Services
**Finding**: SF-024, SF-025, SF-026, SF-027 — No rate limiting

**Components**: JudgeServer, ERM Server, GreenLightTrigger, LawGic

**Remediation**: Token bucket or sliding window per client IP/session

```python
# Python services
class RateLimiter:
    def __init__(self, max_requests=100, window_seconds=60):
        self.requests = defaultdict(list)
        self.max = max_requests
        self.window = window_seconds
    
    def check(self, client_id: str) -> bool:
        now = time.time()
        self.requests[client_id] = [t for t in self.requests[client_id] if now - t < self.window]
        if len(self.requests[client_id]) >= self.max:
            return False
        self.requests[client_id].append(now)
        return True
```

**Effort**: 3 hours | **Risk**: Low

---

### P2-02: Implement Key Rotation for SECRET_KEY
**Finding**: SF-002 — Hardcoded key, no rotation

**Remediation**: 
- Store key version with each signature
- Support multiple active keys
- Rotate via environment variable update + SIGHUP

**Effort**: 4 hours | **Risk**: Medium

---

### P2-03: Persistent Justice Log and Verdict Archive
**Finding**: SF-028, SF-029 — In-memory only, lost on restart

**Remediation**:
- Write-ahead log to disk (append-only)
- Periodic fsync
- Integrity verification on startup

**Effort**: 6 hours | **Risk**: Medium

---

### P2-04: Wire Room 1 (3FA Cert) into Daemon
**Finding**: SF-023 — Only Room 2 compiled in daemon

**Location**: `src/daemon/CMakeLists.txt`, `src/daemon/sovereign_daemon.cpp`

**Remediation**: Add Room 1 to CMakeLists, instantiate in daemon, wire 3FA collection flow.

**Effort**: 8 hours | **Risk**: High (architectural)

---

### P2-05: Wire Room 0 (SOC/Apex) into Daemon
**Finding**: SF-023 — No cross-room consensus

**Remediation**: Add Room 0 to daemon, enable ApexPredator GL consensus threshold.

**Effort**: 8 hours | **Risk**: High (architectural)

---

## P3 — ARCHITECTURAL IMPROVEMENTS

### P3-01: Migrate JudgeServer HMAC Logic to C++
**Rationale**: Remove Python dependency for authority path. Single C++ authority.

**Approach**: Port `judge_server.py` HMAC logic to `LawGic::issue_ruling()` with full token validation.

**Effort**: 16 hours | **Risk**: High

---

### P3-02: Unify 8CV Engine Across Divisions
**Rationale**: D1 EightCV (C++), D2 Figure8Engine (Python), D4 stub — merge innovations.

**Effort**: 24 hours | **Risk**: High

---

### P3-03: Replace ERM Stub in D4 with Real ERM
**Rationale**: D4 Censor non-functional due to ERM stub.

**Approach**: Port D1 ERM to D4 namespace, wire Censor to real ERM.

**Effort**: 12 hours | **Risk**: Medium

---

### P3-04: Fix D3 HMAC/XOR Mismatch
**Rationale**: SF-021 — ProofEngine HMAC, ExecutorNode XOR.

**Approach**: Unify to HMAC-SHA256 in both components. Update tests.

**Effort**: 8 hours | **Risk**: Medium

---

### P3-05: Archive Dangerous Branches
**Branches to Archive**:
- D1 `feature/rebrand` — deletes LawGic
- D1 `mesh/socket-layer` — broken, deletes daemon CMake
- D2 `organize-files` — deletes core components

**Command**: `git tag archive/<branch>-<date> <branch> && git push origin :<branch>`

**Effort**: 1 hour | **Risk**: Low

---

## VERIFICATION CHECKLIST

| Phase | Verification Method | Success Criteria |
|-------|---------------------|------------------|
| P0 Complete | Integration test suite | All 5 P0 fixes verified; no fail-open paths |
| P1 Complete | Crypto validation tests | All HMAC verifications pass; forgeries rejected |
| P2 Complete | Load/stress tests | Rate limits enforce; keys rotate; logs persist |
| P3 Complete | Architecture review | Unified 8CV; D4 functional; D3 crypto fixed |

---

## ESTIMATED TIMELINE

| Phase | Effort | Duration (1 engineer) |
|-------|--------|----------------------|
| P0 | ~11 hours | 2 days |
| P1 | ~19 hours | 3 days |
| P2 | ~23 hours | 4 days |
| P3 | ~69 hours | 9 days |
| **Total** | **~122 hours** | **~3 weeks** |

---

**Report Complete**: S2-E04_REMEDIATION_RECOMMENDATIONS.md  
**Total Recommendations**: 20 (6 P0, 7 P1, 5 P2, 5 P3)  
**Classification**: INDEPENDENT AUDIT — READ-ONLY  
**Status**: ✅ COMPLETE