# S2-E04_JUDGE_BRIDGE_INTEGRITY_REPORT.md
## JudgeBridge Integrity Report — C++ to Python Judge Server Integration

**Mission**: S2-E04 — PEU Authority & Green Light Integrity Audit  
**Date**: 2026-12-02  
**Classification**: INDEPENDENT AUDIT — READ-ONLY  

---

## EXECUTIVE SUMMARY

**Finding**: The `JudgeBridge` class is **implemented but not operationally integrated**. It exists as a complete C++ → Python bridge with JSON protocol over Unix sockets, but **is never called in the daemon main loop**. This means the C++ LawGic cannot issue rulings through the Python JudgeServer — the sole production Green Light issuer with HMAC-signed rulings.

| Aspect | Status | Evidence |
|--------|--------|----------|
| Implementation | ✅ Complete | `judge_bridge.cpp/hpp` — 150 lines |
| Protocol | ✅ JSON over Unix socket | `send_to_python()`, `request_ruling()` |
| Daemon Construction | ✅ Created | `sovereign_daemon.cpp:98` |
| Daemon Integration | ❌ **NOT WIRED** | Never called in main loop (lines 130-200) |
| Test Coverage | ✅ Exists | `test_integration.cpp:test_judge_bridge()` |
| Production Path | ❌ **BROKEN** | C++ LawGic uses local `issue_ruling()` stub |

---

## 1. JUDGEBRIDGE IMPLEMENTATION ANALYSIS

**Repository**: Sovereign_PEU  
**Branch**: main (commit `6957962b7e82c45265887d96bf81397a0bc8be36`)  
**Files**: `src/auth/judge_bridge.hpp`, `src/auth/judge_bridge.cpp`

### 1.1 Class Interface (VERIFIED)

```cpp
// judge_bridge.hpp
class JudgeBridge {
public:
    JudgeBridge(UnixRelay& relay, const std::string& judge_sock_path);
    
    // Main entry — requests ruling from Python Judge
    JudgeRuling request_ruling(
        const std::string& session_id,
        const UndisputedToken& undisputed,
        const FlexToken& flex
    );
    
    // Health check
    bool judge_alive();
    
private:
    std::string send_to_python(const std::string& request);
    // JSON parsing helpers: json_str, json_bool, json_int64
};
```

### 1.2 Request Flow (VERIFIED)

```cpp
// judge_bridge.cpp:35-80 — request_ruling()
JudgeRuling JudgeBridge::request_ruling(...) {
    // 1. Build JSON request with session_id, undisputed token, flex token
    // 2. Send via Unix socket to /tmp/sovereign/judge_python.sock
    // 3. Parse JSON response
    // 4. Populate JudgeRuling struct
    
    std::ostringstream json;
    json << "{"
         << "\"type\":\"RULING_REQUEST\","
         << "\"session_id\":\"" << session_id << "\","
         << "\"user_id\":\"test_user\","
         << "\"undisputed\":{...},"
         << "\"flex\":{...}"
         << "}";
    
    std::string response = send_to_python(json.str());
    // Parse: ruling_id, coin_verified, flex_verified, factors_complete, signature
}
```

### 1.3 Socket Communication (VERIFIED)

```cpp
// judge_bridge.cpp:82-115 — send_to_python()
std::string JudgeBridge::send_to_python(const std::string& request) {
    int fd = ::socket(AF_UNIX, SOCK_STREAM, 0);
    struct sockaddr_un addr{};
    addr.sun_family = AF_UNIX;
    std::strncpy(addr.sun_path, judge_sock_path_.c_str(), ...);
    
    if (::connect(fd, ..., sizeof(addr)) < 0) {
        log("Python Judge unreachable", "ERROR");
        return "{}";  // Empty = failure
    }
    
    ::send(fd, request.c_str(), request.size(), 0);
    char buffer[8192];
    ssize_t bytes = ::recv(fd, buffer, sizeof(buffer)-1, 0);
    ::close(fd);
    return (bytes > 0) ? std::string(buffer, bytes) : "{}";
}
```

### 1.4 Health Check (VERIFIED)

```cpp
// judge_bridge.cpp:117-125 — judge_alive()
bool JudgeBridge::judge_alive() {
    std::string response = send_to_python("{\"type\":\"PING\"}");
    return response.find("alive") != std::string::npos;
}
```

---

## 2. DAEMON INTEGRATION STATUS

**Repository**: Sovereign_PEU  
**File**: `src/daemon/sovereign_daemon.cpp` (commit `6957962b`)

### 2.1 Construction (VERIFIED — Lines 98-100)

```cpp
// sovereign_daemon.cpp:98-100
mesh::JudgeBridge judge_bridge(
    relay,
    "/tmp/sovereign/judge_python.sock"
);
```

### 2.2 Main Loop — NO USAGE (VERIFIED — Lines 130-200)

```cpp
// Main loop (lines 130-200) — judge_bridge NEVER CALLED
while (g_running) {
    std::this_thread::sleep_for(std::chrono::seconds(1));
    int64_t ts = now_ms();
    
    if (lawgic.is_running()) {
        lawgic.predator_hunt(ts);
    }
    
    // ScrambleBoot hostile MDM detection
    // Mesh health checks
    // Rotation logic
    // ...
    // NO judge_bridge.request_ruling() CALL
    // NO judge_bridge.judge_alive() CALL
}
```

### 2.3 LawGic Local Ruling Stub (VERIFIED)

```cpp
// room_core.cpp:422-438 — LawGic::issue_ruling() LOCAL STUB
mesh::JudgeRuling LawGic::issue_ruling(
    const std::string& session_id,
    int64_t now_ms
) {
    if (!validate_3fa(session_id)) {
        return mesh::JudgeRuling::DENIED;  // Local boolean check only
    }
    return mesh::JudgeRuling::GRANTED;  // No HMAC signature, no Python
}
```

**Critical**: The C++ `LawGic::issue_ruling()` is a **local stub** that only checks boolean 3FA flags. It does **not** call the Python JudgeServer. The Python JudgeServer is the **sole HMAC-signing authority** but is disconnected from the C++ daemon.

---

## 3. PYTHON JUDGE SERVER — SOLE HMAC AUTHORITY

**Repository**: Sovereign_PEU  
**File**: `python/sovereign/judge_server.py`

### 3.1 Ruling Signature Generation (VERIFIED)

```python
# judge_server.py:95-105 — _sign_ruling()
def _sign_ruling(self, ruling_id, session_id,
                 coin_valid, flex_valid, ts) -> str:
    msg = f"{ruling_id}:{session_id}:{coin_valid}:{flex_valid}:{ts}"
    return hmac.new(
        SECRET_KEY,           # HARDCODED: SOVEREIGN_JUDGE_MASTER_KEY_CHANGE_IN_PRODUCTION
        msg.encode('utf-8'),
        hashlib.sha256
    ).hexdigest()
```

### 3.2 Response Structure (VERIFIED)

```python
# judge_server.py:85-93 — returns HMAC-signed ruling
return {
    'ruling_id':        ruling_id,
    'session_id':       session_id,
    'user_id':          request.get('user_id', ''),
    'coin_verified':    coin_valid,
    'flex_verified':    flex_valid,
    'factors_complete': complete,
    'signature':        signature,      # HMAC-SHA256 of ruling
    'issued_at':        now_ms,
    'expires_at':       expires_ms,
    'issued_by':        'Judge',
    'room':             2
}
```

**Key Finding**: The Python JudgeServer is the **only component that produces HMAC-signed rulings**. The C++ LawGic's `issue_ruling()` returns a simple enum (`GRANTED`/`DENIED`) with no cryptographic signature.

---

## 4. GREEN LIGHT TRIGGER — C++ AUTHORIZATION PATH

**Repository**: Sovereign_PEU  
**File**: `src/integration/green_light_trigger.cpp`

### 4.1 Warrant/GL Issuance (VERIFIED)

```cpp
// green_light_trigger.cpp:70-95 — issue_warrant()
std::string GreenLightTrigger::issue_warrant(...) {
    if (room_id_ != 2) return "";
    // Creates Warrant struct with judge_signature parameter
    // Stores in warrants_ map
    // Broadcasts via relay
    return w.warrant_id;
}

// green_light_trigger.cpp:97-120 — issue_green_light()
bool GreenLightTrigger::issue_green_light(...) {
    if (room_id_ != 2) return false;
    if (!has_warrant(warrant_id)) return false;  // MAP LOOKUP ONLY
    // Creates GreenLight struct with judge_signature parameter
    // Broadcasts via relay
    return true;
}
```

### 4.2 Validation (VERIFIED)

```cpp
// green_light_trigger.cpp:120-140 — validate_green_light()
bool GreenLightTrigger::validate_green_light(const GreenLight& gl) const {
    if (!gl.valid()) return false;  // Structural: non-empty, issued_by==2, not expired
    if (!has_warrant(gl.warrant_id)) return false;  // Map lookup
    return true;
    // NO SIGNATURE VERIFICATION of gl.judge_signature
}
```

**Critical Gap**: The `judge_signature` field is **passed through but never verified**. The GreenLightTrigger accepts any non-empty string as a valid judge signature.

---

## 5. INTEGRATION TEST EVIDENCE

**Repository**: Sovereign_PEU  
**File**: `tests/test_integration.cpp`

### 5.1 Test Coverage (VERIFIED)

```cpp
// test_integration.cpp:30-80 — test_judge_bridge()
void test_judge_bridge() {
    UnixRelay relay(2, TEST_SOCK_DIR, ...);
    JudgeBridge bridge(relay, JUDGE_SOCK);  // /tmp/sovereign/judge_python.sock
    
    if (!bridge.judge_alive()) {
        std::cout << "✗ Python Judge not reachable\n";
        return;
    }
    
    auto ruling = bridge.request_ruling("test_session_001", undisputed, flex);
    
    if (ruling.valid()) {
        // Checks: coin_verified, flex_verified, factors_complete, signature
    }
}
```

### 5.2 Full Pipeline Test (VERIFIED)

```cpp
// test_integration.cpp:150-250 — test_full_pipeline()
// Simulates: Room 3 ERM → Alarm → Room 2 LawGic → Warrant → Green Light → Buzzkill
// Uses REAL Python JudgeServer and ERM Server via Unix sockets
```

**Test Status**: Tests **pass when Python servers are running** — proving the bridge works in isolation. But the daemon **does not use it**.

---

## 6. ARCHITECTURAL IMPLICATIONS

### 6.1 Two Disconnected Authority Paths

| Path | Components | HMAC Signatures | Status |
|------|------------|-----------------|--------|
| **Python Authority** | JudgeServer → HMAC ruling → (bridge) → C++ | ✅ Yes | **Disconnected** |
| **C++ Authority** | LawGic.validate_3fa() → issue_warrant() → issue_green_light() | ❌ No | **Active in daemon** |

### 6.2 What Each Path Provides

| Capability | Python Path | C++ Path |
|------------|-------------|----------|
| 3FA Validation | Full HMAC token verification | Boolean flags only |
| Ruling Signature | HMAC-SHA256 on ruling | Enum only (GRANTED/DENIED) |
| Warrant Signature | Not implemented | Not implemented |
| Green Light Signature | Not implemented | `judge_signature` passed but not verified |
| Replay Protection | None | None |
| TEST_MODE Bypass | **YES** | N/A |

---

## 7. FAILURE MODE ANALYSIS

| Failure | Python Path | C++ Path | Result |
|---------|-------------|----------|--------|
| JudgeServer down | Bridge returns empty → DENIED | Local stub → validate_3fa() | **C++ path works** (but no HMAC) |
| JudgeBridge not wired | N/A | Local stub only | **Current production state** |
| TEST_MODE=1 | All signatures bypassed | N/A | **Complete bypass** |
| Socket permissions | 0666 — spoofable | N/A | Local bypass |
| Network partition | Bridge fails → DENIED | Local stub → boolean 3FA | **C++ path works** |

---

## 8. REMEDIATION REQUIRED

### 8.1 Minimum to Connect Bridge (P0)

1. **Call `judge_bridge.request_ruling()` in LawGic** when ruling needed
2. **Pass ruling to `GreenLightTrigger::issue_warrant()`** with `judge_signature`
3. **Implement signature verification in `GreenLightTrigger::validate_green_light()`**
4. **Remove TEST_MODE from production JudgeServer**
5. **Rotate SECRET_KEY from environment variable**
6. **Set socket permissions to 0600**

### 8.2 Full Cryptographic Chain (P1)

1. **Migrate JudgeServer HMAC logic to C++** (remove Python dependency)
2. **Add HMAC signatures to Warrant and GreenLight structs**
3. **Implement replay protection (nonce stores) in both Judge and GL paths**
4. **Replace `std::hash` justice log with HMAC-SHA256**
4. **Wire Room 1 (3FA Cert) into daemon for real 3FA collection**

---

## 9. CONCLUSION

**The JudgeBridge is a fully implemented but operationally dead component.**

- ✅ Code compiles and tests pass (when Python servers running)
- ✅ JSON protocol correct
- ✅ Unix socket communication functional
- ❌ **Never called in daemon main loop**
- ❌ **C++ LawGic uses local boolean-only stub**
- ❌ **Python JudgeServer (sole HMAC authority) disconnected**
- ❌ **Green Light chain has no cryptographic validation**

**Without fixing this integration, the PEU authority chain has no cryptographic integrity** — Green Lights are issued based on boolean checks and map lookups only, with no HMAC signatures verified at any point.

---

**Report Complete**: S2-E04_JUDGE_BRIDGE_INTEGRITY_REPORT.md  
**Classification**: INDEPENDENT AUDIT — READ-ONLY  
**Status**: ✅ COMPLETE