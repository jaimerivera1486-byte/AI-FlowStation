# TRANSPORT_AND_RUNTIME_AUDIT.md
## PEU-P4-000 — Transport and Runtime Audit

**Mission:** PEU-P4-000 — Reconstruction Preservation & Authority Charter  
**Date:** 2026-12-05  
**Authority:** Founder — Juan Jaime Rivera Zamorano  

---

## 1. TRANSPORT LAYER AUDIT

### 1.1 Current Transport Implementations

| Transport | Branch | Implementation | Crypto | Auth | Replay Protection | Status |
|-----------|--------|----------------|--------|------|-------------------|--------|
| **UnixRelay** | main, rebrand | AF_UNIX abstract namespace sockets | ❌ None | ❌ None | ❌ None | PRODUCTION (naked) |
| **MeshSocket** | mesh/socket-layer | AF_UNIX + TCP + AEAD | ✅ ChaCha20-Poly1305 | ✅ HKDF session keys | ✅ NonceStore (30s/8192) | BRANCH ONLY |
| **Python Judge** | main, rebrand | AF_UNIX socket | ❌ None | ❌ None | ❌ None | PRODUCTION (naked) |
| **Python ERM** | main, rebrand | AF_UNIX socket | ❌ None | ❌ None | ❌ None | PRODUCTION (naked) |
| **TCP Gate** | mesh/socket-layer | TCP + AEAD | ✅ ChaCha20-Poly1305 | ✅ HKDF | ✅ NonceStore | BRANCH ONLY |

### 1.2 UnixRelay (Current Production)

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

### 1.3 MeshSocket (mesh/socket-layer Branch)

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

## 2. PYTHON SERVICES TRANSPORT

### 2.1 Judge Server (`python/sovereign/judge_server.py`)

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

### 2.2 ERM Server (`python/sovereign/erm_server.py`)

**Transport:** AF_UNIX socket at `/tmp/sovereign/erm_python.sock`
**Protocol:** JSON over Unix domain socket
**Socket Permissions:** **0666** (WORLD WRITABLE) — **CRITICAL**
**Authentication:** ❌ None
**Encryption:** ❌ None
**Replay Protection:** ❌ None
**Mock Fallback:** Returns `{"score":0.90,"passed":true}` on connection failure — **CRITICAL**

---

## 3. RUNTIME ORCHESTRATION AUDIT

### 3.1 Daemon Startup Sequence (Main Branch)

```cpp
// sovereign_daemon.cpp main()
1. ScrambleBoot init (boot keys, socket dir, room boot order)
2. TokenEngine, FuelFlow, GateStats, PredatorGate construction
3. Room 2 LawGic construction
4. ScrambleBoot.init() → boot all rooms
5. LawGic.ignite() → ERM.init() + Buzzkill.init()
6. GreenLightTrigger construction (with UnixRelay, callbacks)
6. JudgeBridge construction (NOT CALLED)
7. ERMBridge construction (NOT CALLED)
8. UnixRelay construction + start
8. Main loop: relay.run() + LawGic heartbeat + ScrambleBoot rotation check
```

**Missing from Daemon:**
- ❌ JudgeBridge.start() never called
- ❌ ERMBridge never instantiated/called
- ❌ Room 0, 1, 3, 4, 5 NOT constructed/linked
- ❌ MeshSocket not integrated
- ❌ AV_IN/AV_OUT not implemented
- ❌ 8CV tick scheduler not running

### 3.2 ScrambleBoot Runtime

**File:** `src/burners/scramble_boot.cpp` (570 lines)

**Capabilities:**
- **Normal Mode:** Halt on any boot failure
- **WAR Mode:** Force recover + loop forever (hostile MDM detection)
- **Boot Sequence:** Socket dir creation → scrambled boot order → per-room socket creation → boot key generation (32 bytes /dev/urandom) → boot key delivery via Unix socket → encrypted env vars (`SOVEREIGN_ROOM_N`) → room validation via PredatorGate
- **WAR Mode Rotation:** Warn rooms (500ms) → drop all ports → wipe boot keys → destroy sockets → offline pause (1s) → restore pointers → restore room records → re-init
- **Pointer Safety:** Diagnostics for pointer validity during rotation

**Runtime Constants:**
- `ROTATION_WARN_MS` = 500ms
- `ROTATION_OFFLINE_MS` = 1000ms
- `WAR_MODE_RETRY_MS` = retry interval

### 3.3 8CV (Eight-Core Velocity) Runtime

**File:** `src/core/eight_cv.cpp` (7,475 lines)

**Current State:** **COUNTER ONLY** — No tick scheduler implemented

**Architecture Claims (from header):**
- 8 concurrent encode/decode loops at 3.7Hz heartbeat
- Zero heap allocation in tick loop
- `clock_gettime(CLOCK_MONOTONIC)` for all timing
- 8-core figure-8 dual-loop topology

**Actual Implementation:**
- `total_ticks_` atomic counter only
- `start()` / `stop()` / `is_running()` / `core_status()` / `total_ticks()`
- **NO TICK SCHEDULER** — No 8-core loops, no 3.7Hz heartbeat

**Header Claims vs Reality:**
| Claim | Reality |
|-------|---------|
| 8 concurrent encode/decode loops | ❌ Not implemented |
| 3.7Hz heartbeat | ❌ Not implemented |
| Zero heap allocation in tick loop | N/A (no tick loop) |
| `clock_gettime(CLOCK_MONOTONIC)` timing | ✅ Available but unused |

---

## 4. RECOVERY & FAILURE HANDLING

### 4.1 ScrambleBoot Recovery

**Room Failure Detection:**
- LawGic `on_room_failed()` → contributes recovery shard → relays to Room 0
- Room 0 coordinates mesh recovery

**Recovery Shards:**
- Each room holds shards for other rooms
- `hold_shard()` / `contribute_shard()` in RoomCore base
- On failure: Room 0 coordinates reconstruction

### 4.2 ScrambleBoot WAR Mode

**Triggers:** `detect_hostile_mdm()` → sets WAR mode
**Behavior:** Force recover + loop forever
- Drops all external ports
- Wipes boot keys (secure zero)
- Destroys all sockets
- Offline pause (3000ms)
- Restore room records
- Re-initialize mesh
- Force recover failed rooms (infinite retry loop)

### 4.3 Room Fall Protocol (LawGic)

```cpp
void LawGic::on_room_failed(uint8_t fallen_room) {
    // 1. Check FlexToken validity (2FA)
    // 2. If invalid → TuRF ALERT (lateral mover)
    //    ├── ZAP TIER 2 (WAR) or ZAP TIER 1 (NORMAL)
    //    ├── Line drop + reset
    //    └── Escalate to WAR MODE if zap fails
    // 3. If valid FlexToken:
    //    ├── Room 0: activate_war_mode() if threshold met
    //    ├── Room 0: war_mode broadcast
    //    ├── SWARM_R3 + SWARM_R5 deployment
    //    └── Recovery shard contribution
```

---

## 5. MESH TOPOLOGY

### 5.1 Room Connectivity (Main Branch)

```
                    ┌──────────────┐
                    │   EXTERNAL   │
                    │   GATE       │
                    │  (TCP+AEAD)  │
                    └──────┬───────┘
                           │
                           ▼
                    ┌──────────────┐
                    │   ROOM 1     │
                    │  (3FA Cert)  │
                    └──────┬───────┘
                           │
                           ▼
                    ┌──────────────┐
                    │   ROOM 0     │
                    │  (Apex/SOC)  │
                    │   (Root)     │
                    └──────┬───────┘
                           │
           ┌───────────────┼───────────────┐
                           ▼
                    ┌──────────────┐
                    │   ROOM 2     │
                    │  (LawGic)    │
                    │  (Judge)     │
                    └──────┬───────┘
                           │
              ┌────────────┼────────────┐
                           ▼           ▼
                    ┌────────────┐ ┌────────────┐
                    │  ROOM 3    │ │  ROOM 4    │
                    │ Retribution│ │  AiZone    │
                    └────────────┘ └────────────┘
                           │           │
                           └─────┬─────┘
                                 ▼
                          ┌────────────┐
                          │  ROOM 5    │
                          │    SIT     │
                          └────────────┘
```

### 5.2 MeshSocket Enhanced Topology (mesh/socket-layer)

- Per-core epoll sharding (scalability)
- Priority-based dispatch (AUTHORITY > EMERGENCY > STANDARD > GATE)
- Transfer tokens for cross-room delegation
- HKDF session keys per connection
- ChaCha20-Poly1305 AEAD on all TCP traffic
- NonceStore replay protection (30s window)

---

## 5. AV_IN / AV_OUT (TuRF) — MISSING

### 5.1 Current State

| File | Size | Status |
|------|------|--------|
| `src/core/av_in.cpp` | 0 bytes | EMPTY |
| `src/core/av_in.hpp` | 0 bytes | EMPTY |
| `src/core/av_out.cpp` | 0 bytes | EMPTY |
| `src/core/av_out.hpp` | 0 bytes | EMPTY |

### 5.2 Required TuRF Capabilities

| Capability | AV_IN (Sector Zero Protection) | AV_OUT (Recovery Coordination) |
|------------|-------------------------------|--------------------------------|
| **Sector Down Detection** | ✅ Required | — |
| **Alarm Broadcast** | ✅ Required | — |
| **AV OUT Lock** | — | ✅ Required |
| **SOC Alarm Relay** | — | ✅ Required |
| **Sector-by-Sector Restoration** | — | ✅ Required |
| **Order & Dependencies** | — | ✅ Required |
| **Acknowledgments** | — | ✅ Required |
| **Authorization Requirements** | — | ✅ Required |
| **Timeouts & Failure Behavior** | — | ✅ Required |
| **Rollback/Fallback** | — | ✅ Required |
| **Sector Zero Explicit Protection** | ✅ Required | — |

### 5.3 Founder Doctrine (TuRF)

> **A. Sector-Down Event**
> 1. A sector goes down.
> 2. Its emergency alarm activates.
> 3. Unix Alarm broadcasts the sector-down event to all sectors.
> 4. AV OUT locks the affected sector.
> 6. SOC alarm relays coordinate the response.

> **B. Mandatory Dual Authorization**
> Recovery requires BOTH:
> - UNDISPUTED (master credential — HMAC-SHA256)
> - FLEX (internal room-to-room credential — SHA256)
> Neither authorization mechanism alone is sufficient.

> **C. Central Arbitration**
> Central Arbitrator Hub coordinates:
> - Alarm reception and correlation
> - Affected-sector identification
> - Evidence and warrant validation
> - UNDISPUTED + FLEX authorization
> - Unix Green Light decision state
> - Judge referral and response routing
> - SCRAMBLE_BOOT authorization and lifecycle
> - Sector Zero protection
> - Controlled recovery orchestration

> **D. SCRAMBLE_BOOT Emergency Sequence**
> 1. Controlled system offline transition
> 2. Emergency SCRAMBLE_BOOT
> 3. Reinitialization and return online
> 4. Establishment of fresh tokens
> 5. Invalidation of stale authorization state
> 6. AV IN securing Sector Zero
> 7. SOC AV OUT coordinating sector-by-sector restoration

> **E. Normal Recovery**
> SOC AV OUT coordinates recovery swarm sector by sector.
> NOT simultaneous restoration.
> Order, dependencies, acknowledgments, authorization requirements, timeouts, failure behavior.

---

## 6. 8CV (EIGHT-CORE VELOCITY) RUNTIME

### 6.1 Current Implementation Gap

| Claimed | Implemented |
|---------|-------------|
| 8 concurrent encode/decode loops | ❌ |
| 3.7Hz heartbeat | ❌ |
| Zero heap allocation in tick loop | N/A |
| `clock_gettime(CLOCK_MONOTONIC)` timing | Available, unused |
| 8-core figure-8 topology | Header only |

**Actual Implementation:** Counter only (`total_ticks_` atomic)

### 6.2 Required Implementation

| Component | Specification |
|---------|---------------|
| **Tick Scheduler** | 8-core loops at 3.7Hz (270ms period) |
| **Core Allocation** | 1 thread per core, pinned |
| **Timing** | `clock_gettime(CLOCK_MONOTONIC)` |
| **Memory** | Zero heap allocation in hot path |
| **Figure-8 Topology** | Bottom loop (R4+R5→R2→R0→R3→R1) + Top loop (R1+R3→R2→R1) + Cross-flow |
| **Dual-Loop Orchestration** | Bottom + Top + Cross-flow |

---

## 6. RUNTIME ORCHESTRATION SUMMARY

| Component | Status | Critical Gaps |
|-----------|--------|---------------|
| **UnixRelay** | Production (naked) | No auth/encrypt/replay |
| **MeshSocket** | Branch only | Not integrated |
| **Python Judge** | Production (naked) | TEST_MODE, hardcoded key, 0666 |
| **Python ERM** | Production (naked) | Mock fallback, 0666 |
| **ScrambleBoot** | Functional | WAR mode OK |
| **8CV Engine** | Counter only | No scheduler |
| **AV_IN / AV_OUT** | Missing (0 bytes) | TuRF missing |
| **8CV Tick Scheduler** | Missing | Architecture claim false |
| **MeshSocket Integration** | Branch only | Not in daemon |
| **Python Service Wiring** | Missing | JudgeBridge/ERMBridge not called |

---

## 7. RECOMMENDATIONS

### 7.1 Immediate (P0)
1. Remove Python Judge `TEST_MODE` bypass
2. Externalize Python Judge `SECRET_KEY`
3. Fix socket permissions (0666 → 0700)
4. Remove ERM Bridge mock fallback
5. Remove GreenLightTrigger War Mode bypass
5. Fix LawGic 3FA crypto validation
6. Implement Warrant/GL signature verification

### 7.2 Short-term (P1)
1. Integrate MeshSocket transport (HKDF, AEAD, NonceStore)
2. Wire JudgeBridge + ERMBridge in daemon
3. Link all 6 sectors in daemon
3. Implement 8CV tick scheduler
4. Implement AV_IN / AV_OUT (TuRF)
5. Wire JudgeBridge + ERMBridge
6. Fix FCFlowCore `mint_token()` regression
7. Fix ExecutorNode XOR→HMAC

### 7.3 Medium-term (P2)
1. Implement AV_IN / AV_OUT sector coordination
2. Implement 8CV tick scheduler (8-core, 3.7Hz)
3. Replace FC_FLOW ERM stub with real ERM
4. Consolidate Censor variants (4 → 1)
5. Implement S0-S6 sectors (FC_FLOW)
6. Integrate mesh/socket-layer transport
6. Consolidate Censor variants
7. Implement S0-S6 sectors (FC_FLOW)

---

*Prepared by: PEU-P4-000 Transport & Runtime Agent*  
*Date: 2026-12-05*  
*Authority: Founder — Juan Jaime Rivera Zamorano*  
*File: `/root/FlowStation-CommandCenter/repos/AI-FlowStation/docs/missions/PEU-P4-000/TRANSPORT_AND_RUNTIME_AUDIT.md`*