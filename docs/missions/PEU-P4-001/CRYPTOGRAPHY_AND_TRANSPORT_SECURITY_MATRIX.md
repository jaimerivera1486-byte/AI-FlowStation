# CRYPTOGRAPHY_AND_TRANSPORT_SECURITY_MATRIX.md
## PEU-P4-001 Cryptography and Transport Security Matrix
**Mission**: PEU-P4-001 — Sovereign PEU Architecture Identity & Functional Reconciliation  
**Date**: 2026-12-05  
**Authority**: Founder — Juan Jaime Rivera Zamorano  
**Classification**: FOUNDER-LEVEL ARCHITECTURE INTELLIGENCE  

---

## 1. CRYPTOGRAPHIC PRIMITIVES AUDIT

### 1.1 Token System Cryptography

| Component | Algorithm | Implementation | Status | Location |
|-----------|-----------|----------------|--------|----------|
| **FlexToken** | HMAC-SHA256 | `TokenEngine::mint_flex()` / `verify_flex()` | ✅ Correct | `src/burners/token.cpp` |
| | Message Format | `[source(1)][target(1)][timestamp(8)]` = 10 bytes | ✅ | `token.cpp:60-82` |
| | TTL | 30 seconds (`FLEX_TTL_SECONDS`) | ✅ | `token.hpp` |
| | Two-Factor Design | `factor_one` (mint) + `factor_two` (verify) | ✅ Design | `token.hpp:74-93` |
| **UndisputedCoin** | 6-Component HMAC-SHA256 | `TokenEngine::mint_undisputed()` | ✅ Correct | `token.cpp:184-220` |
| | Components | Master Secret + HW DNA + Flow Cycle + Sector + Entropy + Tick Salt | ✅ | `token.cpp:193-214` |
| | Separator | `0xFF, 0xFE` between components | ✅ | `token.cpp:203` |
| **UndisputedCoin (Python)** | HMAC-SHA256 | `judge_server.py:_compute_sig()` | ✅ Algorithm | `judge_server.py:_compute_sig()` |
| **ProofEngine** | HMAC-SHA256 (6-component) | `MonitusProofEngine::generate_proof_signature()` | ✅ Correct | `monitus_proof_engine.cpp:122-160` |
| **ExecutorNode** | **XOR** | `executor_node.cpp:71-91` | ❌ **MISMATCH** | `executor_node.cpp:71-91` |
| **FCFlowCore.mint_token()** | **REGRESSION**: `simple_hash()` deterministic | `factor_two=true` at mint | ❌ **BROKEN** | `fc_flow_core.cpp:97-120` |

### 1.2 Transport Cryptography

| Component | Algorithm | Implementation | Status | Location |
|-----------|-----------|----------------|--------|----------|
| **UnixRelay (main)** | None | Raw AF_UNIX sockets | ❌ NAKED | `src/relay/unix_relay.cpp` |
| **MeshSocket (mesh/socket-layer)** | ChaCha20-Poly1305 AEAD | `mesh_socket.hpp` | ✅ In branch | `mesh/socket-layer:include/mesh_socket.hpp` |
| **Mesh HKDF** | HKDF-SHA256 | `mesh_kek.hpp` | ✅ In branch | `mesh/socket-layer:include/mesh_kek.hpp` |
| **Mesh AEAD** | ChaCha20-Poly1305 | `mesh_socket.hpp` | ✅ In branch | `mesh/socket-layer:include/mesh_socket.hpp` |
| **Mesh NonceStore** | 30s window / 8192 entries | `mesh_socket.hpp` | ✅ In branch | `mesh/socket-layer:include/mesh_socket.hpp` |
| **Mesh Transfer Tokens** | HMAC-SHA256 + serialize | `mesh_transfer_token.hpp` | ✅ In branch | `mesh/socket-layer:include/mesh_transfer_token.hpp` |
| **Mesh Priority Dispatch** | 4-tier priority | `mesh_socket.hpp` | ✅ In branch | `mesh/socket-layer:include/mesh_socket.hpp` |
| **Python Judge** | HMAC-SHA256 | `hmac.new(SECRET_KEY, msg, hashlib.sha256)` | ✅ Algorithm | `judge_server.py:_compute_sig()` |
| **Python Judge TEST_MODE** | Bypass | `TEST_MODE` bypasses all HMAC | ❌ **BYPASS** | `judge_server.py:26,150-153` |
| **Python Judge SECRET_KEY** | Hardcoded | `b"SOVEREIGN_JUDGE_MASTER_KEY_CHANGE_IN_PRODUCTION"` | ❌ **HARDCODED** | `judge_server.py:23` |
| **Python Judge Socket** | None | `os.chmod(socket_path, 0o666)` | ❌ **0666** | `judge_server.py:47` |
| **Python ERM Socket** | None | `os.chmod(socket_path, 0o666)` | ❌ **0666** | `erm_server.py:51` |
| **Python ERM Mock Fallback** | Returns PASS | `erm_bridge.cpp:140-157` | ❌ **FAIL-OPEN** | `erm_bridge.cpp:140-157` |

### 1.3 Authorization Cryptography

| Component | Algorithm | Implementation | Status | Location |
|-----------|-----------|----------------|--------|----------|
| **Warrant Signatures** | HMAC-SHA256 | `judge_signature` field in struct | ⚠️ **NOT VERIFIED** | `green_light_trigger.cpp` |
| **Green Light Signatures** | HMAC-SHA256 | `judge_signature` field in struct | ⚠️ **NOT VERIFIED** | `green_light_trigger.cpp` |
| **Warrant/GL Validation** | Structural only | `GreenLightTrigger::validate_green_light()` | ❌ **NO SIGNATURE VERIFY** | `green_light_trigger.cpp:236-249` |
| **Justice Log** | `std::hash` | `justice_log()` in LawGic | ❌ **NOT HMAC** | `room2_lawgic/room_core.cpp` |
| **Python Judge HMAC** | HMAC-SHA256 | `hmac.new(SECRET_KEY, msg, hashlib.sha256)` | ✅ Algorithm | `judge_server.py:_compute_sig()` |
| **Python Judge TEST_MODE** | Bypass | `TEST_MODE` bypasses all HMAC | ❌ **BYPASS** | `judge_server.py:26,150-153` |
| **Python Judge SECRET_KEY** | Hardcoded | `b"SOVEREIGN_JUDGE_MASTER_KEY_CHANGE_IN_PRODUCTION"` | ❌ **HARDCODED** | `judge_server.py:23` |
| **Python Judge Socket** | None | `os.chmod(socket_path, 0o666)` | ❌ **0666** | `judge_server.py:47` |
| **Python ERM Socket** | None | `os.chmod(socket_path, 0o666)` | ❌ **0666** | `erm_server.py:51` |
| **Python ERM Mock Fallback** | Returns PASS | `erm_bridge.cpp:140-157` | ❌ **FAIL-OPEN** | `erm_bridge.cpp:140-157` |

### 1.4 Triage Monitus Cryptography

| Component | Algorithm | Implementation | Status | Location |
|-----------|-----------|----------------|--------|----------|
| **ProofEngine** | HMAC-SHA256 (6-component) | `generate_vector_a()`, `generate_vector_b()`, `generate_proof_signature()` | ✅ Correct | `monitus_proof_engine.cpp` |
| **ExecutorNode** | **XOR** | `executor_node.cpp:71-91` | ❌ **MISMATCH** | `executor_node.cpp:71-91` |
| **ProofEngine** | HMAC-SHA256 | `generate_proof_signature()` | ✅ Correct | `monitus_proof_engine.cpp:122-160` |
| **ExecutorNode** | XOR | `verify_proof_signature()` uses XOR | ❌ **MISMATCH** | `executor_node.cpp:71-91` |

### 1.5 FCFlowCore Regression

| Aspect | TokenEngine::mint_flex() | FCFlowCore::mint_token() |
|--------|-------------------------|-------------------------|
| **Algorithm** | HMAC-SHA256 | `simple_hash()` deterministic |
| **factor_two** | Set to `false` at mint, `true` on verify | **Set to `true` at mint** (bypasses verify) |
| **Hash** | HMAC-SHA256(master_secret, message) | `simple_hash()` deterministic `(room_id * 17 + ts + i) & 0xFF` |
| **Security** | ✅ Correct | ❌ **REGRESSION — Bypasses 2-factor** |

---

## 2. TRANSPORT LAYER AUDIT

### 2.1 Current Transport Implementations

| Transport | Branch | Implementation | Crypto | Auth | Replay Protection | Status |
|-----------|--------|----------------|--------|------|-------------------|--------|
| **UnixRelay** | main, rebrand | AF_UNIX abstract namespace sockets | ❌ None | ❌ None | ❌ None | PRODUCTION (naked) |
| **MeshSocket** | mesh/socket-layer | AF_UNIX + TCP + AEAD | ✅ ChaCha20-Poly1305 | ✅ HKDF session keys | ✅ NonceStore (30s/8192) | BRANCH ONLY |
| **Python Judge** | main, rebrand | AF_UNIX socket | ❌ None | ❌ None | ❌ None | PRODUCTION (naked) |
| **Python ERM** | main, rebrand | AF_UNIX socket | ❌ None | ❌ None | ❌ None | PRODUCTION (naked) |
| **TCP Gate** | mesh/socket-layer | TCP + AEAD | ✅ ChaCha20-Poly1305 | ✅ HKDF | ✅ NonceStore | BRANCH ONLY |

### 2.2 UnixRelay (Current Production)

**File:** `src/relay/unix_relay.cpp` (207 lines)

**Capabilities:**
- AF_UNIX abstract namespace sockets (`@sovereign/room{N}.sock`)
- Auto-cleanup on start/stop (`unlink()`)
- Broadcast to rooms 0-4
- Point-to-point: `send_to(room, type, payload)`
- Priority dispatch: AUTHORITY(0) > EMERGENCY(1) > STANDARD(2) > GATE(3)
- Per-room socket paths: `/var/run/sovereign/room_{0-5}.sock`

**Message Wire Format:**
```
[1 byte: from_room][1 byte: to_room][1 byte: msg_type][payload...]
```

**Message Types (RelayMsgType):**
```cpp
enum class RelayMsgType : uint8_t {
    WARRANT      = 0,
    GREEN_LIGHT  = 1,
    ALARM        = 2,
    WAR_MODE     = 3,
    WAR_STOP     = 4,
    // ... additional types
};
```

**Security Gaps:**
- ❌ No message authentication (HMAC)
- ❌ No encryption (plaintext)
- ❌ No replay protection (no nonce/sequence)
- ❌ No message integrity
- ❌ No encryption
- ❌ World-writable sockets in Python services (0666)
- ❌ No rate limiting
- ❌ No message ordering guarantees

### 2.3 MeshSocket (mesh/socket-layer Branch)

**File:** `include/mesh_socket.hpp` (533 lines)

**Capabilities:**
- Unix domain sockets (AF_UNIX) for internal comms
- TCP + ChaCha20-Poly1305 AEAD for external ingress
- Per-core epoll workers (sharded)
- Abstract namespace sockets (no filesystem file, auto-cleanup)
- HKDF-SHA256 session key derivation
- ChaCha20-Poly1305 AEAD for TCP gate
- NonceStore: 30s window, 8192 entries (replay protection)
- Transfer token signing/verification (HKDF-derived KEK)
- Priority dispatcher: AUTHORITY(0) > EMERGENCY(1) > STANDARD(2) > GATE(3)
- Transfer token signing/verification (HKDF-derived KEK)
- Decoy adapter support

**Key Structures:**

```cpp
// Room identifiers
enum class RoomID : uint8_t {
    SCRAMBLE = 0,
    ROOM0    = 1,
    ROOM1    = 2,
    ROOM2    = 3,
    ROOM3    = 4,
    ROOM4    = 5,
    ROOM5    = 6,
    EXTERNAL = 99,
};

// Connection priority
enum class ConnPriority : uint8_t {
    AUTHORITY  = 0,
    EMERGENCY  = 1,
    STANDARD   = 2,
    GATE       = 3,
};

// HKDF-SHA256 key derivation
bool derive_kek(const uint8_t* master, size_t master_len,
                const std::string& context, uint64_t epoch,
                uint8_t* out, size_t out_len);

// Transfer token structure
struct TransferToken {
    uint32_t from_room;
    uint32_t to_room;
    int64_t  amount_micro;
    uint64_t expiry_ts;
    uint64_t nonce;
};

// Transfer token signing/verification
bool sign_token_hex(const TransferToken& t, const uint8_t* kek, size_t kek_len, std::string& out_hex);
bool verify_token_hex(const std::string& hex, const uint8_t* kek, size_t kek_len, TransferToken& out);
```

**Security Features:**
- ✅ HKDF-SHA256 session key derivation (per-connection)
- ✅ ChaCha20-Poly1305 AEAD encryption
- ✅ NonceStore with 30s window, 8192 entries (replay protection)
- ✅ Transfer token signing/verification (HMAC-SHA256 with KEK)
- ✅ Priority-based dispatch (AUTHORITY > EMERGENCY > STANDARD > GATE)
- ✅ Per-core epoll workers (scalability)
- ✅ Abstract namespace sockets (auto-cleanup)

**Integration Status:** ❌ **NOT INTEGRATED** — Branch exists but daemon not updated to use it

---

## 3. PYTHON SERVICES TRANSPORT

### 3.1 Judge Server (`python/sovereign/judge_server.py`)

**Transport:** AF_UNIX socket at `/tmp/sovereign/judge_python.sock`
**Protocol:** JSON over Unix domain socket
**Socket Permissions:** **0666** (WORLD WRITABLE) — **CRITICAL**
**Authentication:** ❌ None
**Encryption:** ❌ None
**Replay Protection:** ❌ None (only timestamp check)
**TEST_MODE:** `SOVEREIGN_TEST_MODE=1` bypasses ALL HMAC validation — **CRITICAL**

**Protocol:**
```json
// Request
{"type": "RULING_REQUEST", "session_id": "...", "undisputed": {...}, "flex": {...}}

// Response
{"ruling_id": "RUL_123", "session_id": "...", "coin_verified": true, "flex_verified": true, 
 "factors_complete": true, "signature": "hmac_sha256", "issued_at": 123, "expires_at": 456, "issued_by": "Judge", "room": 2}
```

### 3.2 ERM Server (`python/sovereign/erm_server.py`)

**Transport:** AF_UNIX socket at `/tmp/sovereign/erm_python.sock`
**Protocol:** JSON over Unix domain socket
**Socket Permissions:** **0666** (WORLD WRITABLE) — **CRITICAL**
**Authentication:** ❌ None
**Encryption:** ❌ None
**Replay Protection:** ❌ None
**Mock Fallback:** Returns `{"score":0.90,"passed":true}` on connection failure — **CRITICAL**

---

## 4. SECURITY FINDINGS SUMMARY

### 4.1 Critical Vulnerabilities (CVSS 9.0+)

| ID | Vulnerability | Location | Severity | Evidence |
|----|---------------|----------|----------|----------|
| **SEC-001** | Python Judge `TEST_MODE` bypasses ALL HMAC | `judge_server.py:26,150-153` | CRITICAL | `SOVEREIGN_TEST_MODE=1` disables ALL crypto |
| **SEC-002** | Hardcoded `SECRET_KEY` | `judge_server.py:23` | CRITICAL | `b"SOVEREIGN_JUDGE_MASTER_KEY_CHANGE_IN_PRODUCTION"` |
| **SEC-003** | Python Judge socket 0666 | `judge_server.py:47` | CRITICAL | `os.chmod(socket_path, 0o666)` |
| **SEC-004** | Python ERM socket 0666 | `erm_server.py:51` | CRITICAL | `os.chmod(socket_path, 0o666)` |
| **SEC-004** | Python ERM mock fallback returns PASS | `erm_bridge.cpp:140-157` | CRITICAL | Returns `{"score":0.90,"passed":true}` on failure |
| **SEC-005** | LawGic 3FA boolean-only | `room2_lawgic/room_core.cpp:405-420` | CRITICAL | Boolean flags only, no crypto |

### 4.2 High Severity

| ID | Vulnerability | Location | Severity | Evidence |
|----|---------------|----------|----------|----------|
| **SEC-006** | GreenLightTrigger War Mode bypass | `green_light_trigger.cpp:173-179` | HIGH | Bypasses ALL validation |
| **SEC-006b** | GL no signature verify | `green_light_trigger.cpp:236-249` | HIGH | Structural only |
| **SEC-007** | ERM Bridge mock fallback | `erm_bridge.cpp:140-157` | HIGH | Returns PASS on failure |
| **SEC-008** | LawGic `process_room3_override()` no crypto | `room2_lawgic/room_core.cpp` | HIGH | `auth_token.empty()` only |
| **SEC-008b** | Justice log `std::hash` | `room2_lawgic/room_core.cpp:850` | HIGH | Not HMAC |
| **SEC-008** | JudgeBridge not wired | `sovereign_daemon.cpp:98` | HIGH | Created not called |
| **SEC-008** | LawGic `process_room3_override()` | `room2_lawgic/room_core.cpp:655` | HIGH | `auth_token.empty()` only |
| **SEC-008** | Justice log `std::hash` | `room2_lawgic/room_core.cpp:850` | HIGH | Not HMAC |
| **SEC-009** | Python Judge TEST_MODE | `judge_server.py:26,150-153` | CRITICAL | `SOVEREIGN_TEST_MODE=1` |
| **SEC-009** | Python Judge hardcoded key | `judge_server.py:23` | CRITICAL | In source |
| **SEC-009** | Python sockets 0666 | `judge_server.py:47`, `erm_server.py:51` | CRITICAL | World writable |
| **SEC-010** | ERM mock fallback | `erm_bridge.cpp:140-157` | CRITICAL | Returns PASS |
| **SEC-011** | LawGic 3FA boolean-only | `room2_lawgic/room_core.cpp:405` | CRITICAL | No crypto |

### 4.3 Medium Severity

| ID | Vulnerability | Location | Severity | Evidence |
|----|---------------|----------|----------|----------|
| **SEC-010** | FCFlowCore `mint_token()` REGRESSION | `fc_flow_core.cpp:97-120` | MEDIUM | `factor_two=true` at mint, `simple_hash()` |
| **SEC-011** | Triage ExecutorNode XOR vs HMAC | `executor_node.cpp:71-91` | MEDIUM | ProofEngine=HMAC, Executor=XOR |
| **SEC-012** | Triage Dual Lock crypto mismatch | `monitus_proof_engine.cpp` vs `executor_node.cpp` | MEDIUM | HMAC vs XOR |
| **SEC-013** | `test_room2.cpp` not in CMakeLists | `tests/CMakeLists.txt` | MEDIUM | 36 tests never run |
| **SEC-014** | 5/6 rooms not linked | `src/daemon/CMakeLists.txt` | MEDIUM | Only Room 2 linked |
| **SEC-015** | JudgeBridge/ERMBridge not wired | `sovereign_daemon.cpp` | MEDIUM | Created not called |
| **SEC-016** | UnixRelay no auth/encrypt/replay | `unix_relay.cpp` | MEDIUM | Transport naked |
| **SEC-017** | 8CV tick scheduler missing | `eight_cv.cpp` | MEDIUM | Counter only |
| **SEC-018** | AV_IN/AV_OUT empty (0 bytes) | `av_in.cpp`, `av_out.cpp` | MEDIUM | TuRF missing |
| **SEC-018b** | FCFlowCore `mint_token()` REGRESSION | `fc_flow_core.cpp:97-120` | MEDIUM | `factor_two=true` at mint |
| **SEC-019** | ExecutorNode XOR vs HMAC | `executor_node.cpp:71-91` | MEDIUM | ProofEngine=HMAC, Executor=XOR |
| **SEC-019** | Python Judge TEST_MODE | `judge_server.py:26,150-153` | MEDIUM | Env var bypass |
| **SEC-020** | Python Judge hardcoded key | `judge_server.py:23` | MEDIUM | In source |
| **SEC-020** | Python sockets 0666 | `judge_server.py:47`, `erm_server.py:51` | MEDIUM | World writable |
| **SEC-021** | ERM mock fallback | `erm_bridge.cpp:140-157` | MEDIUM | Returns PASS |
| **SEC-022** | GreenLightTrigger War Mode | `green_light_trigger.cpp:173-179` | MEDIUM | Bypasses all |
| **SEC-023** | GL no signature verify | `green_light_trigger.cpp:236-249` | MEDIUM | Structural only |
| **SEC-024** | Warrant no signature verify | `green_light_trigger.cpp:129` | MEDIUM | Map lookup only |
| **SEC-025** | FCFlowCore `mint_token()` REGRESSION | `fc_flow_core.cpp:97-120` | MEDIUM | `simple_hash()` not HMAC |
| **SEC-026** | `test_room2.cpp` not in CMakeLists | `tests/CMakeLists.txt` | MEDIUM | 36 tests never run |
| **SEC-027** | 5/6 rooms disconnected | `src/daemon/CMakeLists.txt` | MEDIUM | Only Room 2 linked |
| **SEC-028** | LawGic 3FA boolean only | `room2_lawgic/room_core.cpp:405` | MEDIUM | No crypto |
| **SEC-029** | GL issuance = warrant_id.empty() | `green_light_trigger.cpp:129` | MEDIUM | No crypto |
| **SEC-029** | JudgeBridge/ERMBridge not wired | `sovereign_daemon.cpp` | MEDIUM | Created not called |
| **SEC-029** | UnixRelay naked | `unix_relay.cpp` | MEDIUM | No auth/encrypt/replay |
| **SEC-030** | 8CV tick scheduler missing | `eight_cv.cpp` | MEDIUM | Counter only |
| **SEC-031** | AV_IN/AV_OUT empty | `av_in.cpp`, `av_out.cpp` | MEDIUM | TuRF missing |
| **SEC-032** | FCFlowCore `mint_token()` REGRESSION | `fc_flow_core.cpp:97-120` | MEDIUM | `simple_hash()` |
| **SEC-032** | ExecutorNode XOR vs HMAC | `executor_node.cpp:71-91` | MEDIUM | Crypto mismatch |
| **SEC-033** | Python Judge TEST_MODE | `judge_server.py:26,150-153` | MEDIUM | Bypass |
| **SEC-034** | Python Judge hardcoded key | `judge_server.py:23` | MEDIUM | In source |
| **SEC-034** | Python sockets 0666 | `judge_server.py:47`, `erm_server.py:51` | MEDIUM | World writable |
| **SEC-034** | ERM mock fallback | `erm_bridge.cpp:140-157` | MEDIUM | Returns PASS |

---

## 5. REMEDIATION PRIORITY MATRIX

| Priority | Findings | Action |
|----------|----------|--------|
| **P0 — IMMEDIATE** | SEC-001 through SEC-005 | Fix before any reconstruction |
| **P1 — WEEK 1** | SEC-006 through SEC-009 | Fix before reconstruction |
| **P2 — WEEK 2-3** | SEC-010 through SEC-018 | Fix during reconstruction |
| **P3 — WEEK 3-4** | SEC-010 through SEC-026 | Fix during reconstruction |
| **P4 — POST** | SEC-027 through SEC-034 | Technical debt |

---

## 5. FOUNDER DECISIONS REQUIRED (Security)

| Decision ID | Decision | Options | Recommendation |
|-------------|----------|---------|----------------|
| **FD-006** | Remove Python Judge `TEST_MODE`? | Yes / No | **Yes** — Critical security |
| **FD-007** | Externalize Python Judge `SECRET_KEY`? | Yes / No | **Yes** — Critical security |
| **FD-007b** | Fix Python sockets 0666→0700? | Yes / No | **Yes** — Critical security |
| **FD-007c** | Remove ERM Bridge mock fallback? | Yes / No | **Yes** — Critical security |
| **FD-007d** | Remove GreenLightTrigger War Mode bypass? | Yes / No | **Yes** — Critical security |

---

*Prepared by: PEU-P4-001 Cryptography & Transport Agent*  
*Date: 2026-12-05*  
*Authority: Founder — Juan Jaime Rivera Zamorano*  
*File: `/root/FlowStation-CommandCenter/repos/AI-FlowStation/docs/missions/PEU-P4-001/CRYPTOGRAPHY_AND_TRANSPORT_SECURITY_MATRIX.md`*