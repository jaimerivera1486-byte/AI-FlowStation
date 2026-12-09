# ULTRA_RELAY_TOPOLOGY_MAP.md
## ULTRA Mission — Relay Topology Map

**Classification:** ULTRA — Read-Only Architecture Investigation  
**Date:** 2026-12-03  
**Authority:** Founder — Sole Final Decision-Maker  
**Status:** COMPLETE — Evidence-based relay topology mapping

---

## 1. EXECUTIVE SUMMARY

This document maps the complete relay topology of the Sovereign PEU architecture, including Unix Alarm, AV IN, AV OUT, SOC relays, PredatorGate, TurfControl, and their interconnections.

**Finding:** The relay topology is **partially implemented** with critical gaps in AV IN/OUT (completely missing), unauthenticated relay messages, and missing replay protection.

---

## 2. RELAY TOPOLOGY OVERVIEW

```
┌─────────────────────────────────────────────────────────────────────────────┐
│                         SOVEREIGN PEU RELAY TOPOLOGY                        │
└─────────────────────────────────────────────────────────────────────────────┘

┌──────────────┐     ┌──────────────┐     ┌──────────────┐
│   EXTERNAL   │     │   ROOM 1     │     │   ROOM 0     │
│   GATE       │────►│  (3FA Cert)  │────►│  (Apex/SOC)  │
│  (TCP+AEAD)  │     │   Gate       │     │   (Root)     │
└──────────────┘     └──────┬───────┘     └──────┬───────┘
                            │                    │
                            ▼                    ▼
                     ┌──────────────┐     ┌──────────────┐
                     │   ROOM 2     │────►│   Unix       │
                     │  (LawGic)    │     │   Relay      │
                     │  (Judge)     │     │  (Hub)       │
                     └──────┬───────┘     └──────┬───────┘
                            │                    │
              ┌─────────────┼────────────────────┼─────────────┐
                            ▼                    ▼             ▼
                     ┌──────────────┐    ┌──────────────┐  ┌──────────────┐
                     │   ROOM 3     │    │   ROOM 4     │  │   ROOM 5     │
                     │ (Retribution)│    │  (AiZone)    │  │   (SIT)      │
                     └──────────────┘    └──────────────┘  └──────────────┘

         ┌────────────────────────────────────────────────────────────────┐
         │                    UNIX RELAY (Hub)                            │
         │  • AF_UNIX abstract namespace sockets                          │
         │  • Broadcast: WARRANT, GREEN_LIGHT, ALARM, WAR_MODE           │
         │  • Point-to-point: send_to(room, type, payload)               │
         │  • Priority: AUTHORITY(0) > EMERGENCY(1) > STANDARD(2) > GATE │
         │  • NO authentication, NO encryption, NO replay protection     │
         └────────────────────────────────────────────────────────────────┘
```

---

## 2. UNIX RELAY — CORE IMPLEMENTATION

### 2.1 Source & Build
- **Repository:** Sovereign_PEU
- **Branch:** main
- **Files:** `src/relay/unix_relay.cpp` (207 lines), `src/relay/unix_relay.hpp`
- **Build:** Compiled and linked in daemon (`sovereign_daemon.cpp:102-114`)

### 2.2 Relay Architecture

```cpp
// Socket path pattern: /var/run/sovereign/room{N}.sock
// Abstract namespace: No filesystem file — vanish on process death
// Permissions: SOVEREIGN_SOCK_PERMS (default 0700 in constants, but Python servers use 0666!)
```

### 2.3 Message Protocol

```cpp
// Wire format (UnixRelay::send_to / handle_client):
// [1 byte: from_room][1 byte: to_room][1 byte: msg_type][payload...]

enum class RelayMsgType : uint8_t {
    WARRANT      = 0,  // LawGic → all rooms
    GREEN_LIGHT  = 1,  // LawGic → all rooms  
    ALARM        = 2,  // Any room → all rooms
    WAR_MODE     = 3,  // Room 0 / Commander → all
    WAR_STOP     = 4,  // Room 0 / Commander → all
    AUTH_REQUEST = 5,  // Room 1 → Room 2 (Judge)
    TOKEN_PASS   = 6,  // Room 1/3/4/5 → Room 2 (Judge)
    AUTH_REQUEST = 7,  // Auth flow
    TOKEN_PASS   = 8,  // Token passing
    // ... more types
};
```

**Wire Format:**
```
[1 byte: from_room][1 byte: to_room][1 byte: msg_type][payload...]
```

### 2.4 Relay Capabilities

| Capability | Implementation | Status |
|------------|----------------|--------|
| **Unix Domain Sockets** | AF_UNIX, SOCK_STREAM | ✅ Implemented |
| **Abstract Namespace** | `@sovereign/room{N}.sock` | ✅ (no filesystem file) |
| **Auto-cleanup** | `unlink()` on start/stop | ✅ |
| **Broadcast** | `broadcast(type, payload)` → all rooms 0-4 | ✅ |
| **Point-to-Point** | `send_to(target_room, type, payload)` | ✅ |
| **Priority Dispatch** | 4 levels: AUTHORITY/EMERGENCY/STANDARD/GATE | ✅ (in mesh_socket.hpp branch only) |
| **Per-core epoll** | Per-core sharded epoll workers | ❌ Main only; branch only |
| **AEAD Encryption** | ChaCha20-Poly1305 | ❌ Main only; branch only |
| **NonceStore/Replay** | 30s window, 8192 entries | ❌ Main only; branch only |
| **HKDF Session Keys** | HKDF-SHA256 per connection | ❌ Main only; branch only |
| **Transfer Tokens** | Cross-room delegation | ❌ Branch only |

---

## 3. PYTHON SERVICE SOCKETS

### 3.1 Judge Server
- **Path:** `/tmp/sovereign/judge_python.sock`
- **Protocol:** JSON over Unix domain socket
- **Protocol:** 
  - Request: `{"type":"RULING_REQUEST","session_id":...,"undisputed":{...},"flex":{...}}`
  - Response: `{"ruling_id":...,"coin_verified":true,"flex_verified":true,...}`
- **Security Issues:**
  - `os.chmod(socket_path, 0o666)` — **WORLD WRITABLE**
  - `TEST_MODE` bypasses ALL signature validation
  - Hardcoded `SECRET_KEY = b"SOVEREIGN_JUDGE_MASTER_KEY_CHANGE_IN_PRODUCTION"`
  - No authentication on socket connections

### 3.2 ERM Server
- **Path:** `/tmp/sovereign/erm_python.sock`
- **Protocol:** JSON over Unix domain socket
- **Request:** `{"type":"SCORE_EVIDENCE","bundle_id":"...","items":[...]}`
- **Response:** `{"bundle_id":"...","score":0.85,"passed":true,"threshold":0.75,...}`
- **Security Issues:**
  - `os.chmod(socket_path, 0o666)` — **WORLD WRITABLE**
  - Mock fallback returns `{"score":0.90,"passed":true}` on connection failure
  - No authentication on socket

### 3.3 Socket Permissions — CRITICAL SECURITY GAP

| Server | Socket Path | Permissions | Risk |
|--------|-------------|-------------|------|
| Judge Server | `/tmp/sovereign/judge_python.sock` | 0o666 | **CRITICAL** — world writable |
| ERM Server | `/tmp/sovereign/erm_python.sock` | 0o666 | **CRITICAL** — world writable |
| Room Sockets | `/var/run/sovereign/room{N}.sock` | 0700 (SOVEREIGN_SOCK_PERMS) | OK |

---

## 4. MESSAGE TYPES & ROUTING

### 3.1 RelayMsgType Enum (mesh_types.h)

```cpp
enum class RelayMsgType : uint8_t {
    WARRANT      = 0,  // LawGic → all rooms
    GREEN_LIGHT  = 1,  // LawGic → all rooms
    ALARM        = 2,  // Any room → all rooms
    WAR_MODE     = 3,  // Room 0 / Commander → all
    WAR_STOP     = 4,  // Room 0 / Commander → all
    AUTH_REQUEST = 5,  // Room 1 → Room 2
    TOKEN_PASS   = 6,  // Room 1/3/4/5 → Room 2
    AUTH_REQUEST = 7,  // Auth flow
    TOKEN_PASS   = 8,  // Token passing
    // ... more types
};
```

### 3.2 Broadcast Patterns

| Message | Source | Target | Payload | Broadcast? |
|-----------|--------|--------|-------------|
| `WARRANT` | LawGic (Room 2) | All rooms (0-4) | ✅ Yes |
| `GREEN_LIGHT` | LawGic (Room 2) | All rooms | ✅ Yes |
| `ALARM` | Any room | All rooms | ✅ Yes |
| `WAR_MODE` | Room 0 / Commander | All rooms | ✅ Yes |
| `WAR_STOP` | Room 0 / Commander | All rooms | ✅ Yes |
| `RULING_REQUEST` | Room 1/3/4/5 | Room 2 (Judge) | ❌ Point-to-point |
| `SCORE_EVIDENCE` | Any | Python ERM | ⚠️ Bridge not wired |

---

## 4. RELAY SECURITY GAPS

| Vulnerability | Location | Severity | Evidence |
|---------------|----------|----------|----------|
| **No message authentication** | `UnixRelay::send_to()` / `handle_client()` | CRITICAL | No HMAC, no signatures |
| **No replay protection** | `UnixRelay::handle_client()` | CRITICAL | No nonce store in relay |
| **No encryption** | `UnixRelay::send_to()` | HIGH | Raw Unix sockets |
| **No message authentication** | `UnixRelay::handle_client()` | CRITICAL | Any process can spoof |
| **World-writable sockets** | Python servers `chmod 0666` | CRITICAL | `judge_server.py:47`, `erm_server.py:51` |
| **No message integrity** | `RelayMsg` payload | CRITICAL | No HMAC/signature |
| **No sequence numbers** | `RelayMsg` | HIGH | No replay detection |
| **No encryption** | All relay traffic | HIGH | Plaintext Unix sockets |
| **No rate limiting** | `UnixRelay::send_to()` | HIGH | No rate limiting |

---

## 5. PREDICATEGATE & SOC RELAY TOPOLOGY

### 5.1 PredatorGate Implementations

| Implementation | Repository | Status | Role |
|----------------|------------|--------|------|
| **Sovereign_PEU** | `src/burners/predator_gate.cpp` | ✅ Implemented | Token enforcement engine |
| **Sovereign_FC_FLOWStation** | `predator_gate/src/predator_gate.cpp` | ✅ Production C++ | Independent token enforcement |

### 5.2 PredatorGate Functions (Sovereign_PEU)

| Function | Purpose | Validation |
|----------|---------|------------|
| `check_fuel(room_id)` | Room has fuel for validation | `FuelFlow::spend()` |
| `validate_flex()` | Flex token validation | HMAC + replay + fuel + room match |
| `validate_undisputed()` | UndisputedCoin validation | HMAC + timestamp + compare |
| `should_zap()` | Checks critical alerts | `GateStats::has_criticals()` |

**SOC Relay Connection:** PredatorGate is called by LawGic (`lawgic.predator_hunt()`) and LawGic is in the daemon. No direct SOC relay connection — PredatorGate is called internally by LawGic.

---

## 6. TURFCONTROL — AV IN/OUT & SECTOR LOCK

### 6.1 Implementation Status

| Component | File | Status | Lines |
|-----------|------|--------|-------|
| **AV IN** | `src/core/av_in.cpp` / `av_in.hpp` | **EMPTY** | 0 lines |
| **AV OUT** | `src/core/av_out.cpp` / `av_out.hpp` | **EMPTY** | 0 lines |

### 6.2 Sector Lock/Unlock Controls

| Function | Implemented | Location |
|----------|-------------|----------|
| `LawGic::lock_room()` | ✅ Yes | `room_core.cpp:216-226` |
| `LawGic::avp_out_selfdestruct()` | ✅ Yes | `room_core.cpp:253-261` |
| AV IN (Sector Zero protection) | ❌ **MISSING** | `av_in.cpp` empty |
| AV OUT (recovery coordination) | ❌ **MISSING** | `av_out.cpp` empty |
| Sector lock/unlock | ⚠️ Partial | `LawGic::lock_room()` + `avp_out_selfdestruct()` |

### 6.3 TurfControl Emergency Behavior

| Scenario | Behavior | Implemented |
|----------|----------|-------------|
| Cannot receive authorization | No handling | ❌ Missing |
| Loses communication | No handling | ❌ Missing |
| Sector lock/unlock | Partial | `LawGic::lock_room()` + `avp_out_selfdestruct()` |
| Emergency isolation | ❌ Missing | AV IN/OUT missing |

**Critical Finding:** `src/core/av_in.cpp`, `av_in.hpp`, `av_out.cpp`, `av_out.hpp` are **EMPTY (0 lines)**. TurfControl / AV IN / AV OUT is **completely missing**.

---

## 7. SOCKET PATHS & PERMISSIONS

### 7.1 Room Socket Paths

| Room | Socket Path | Port | Permissions |
|------|-------------|------|-------------|
| Room 0 | `/var/run/sovereign/room_0.sock` | 5555 | 0700 |
| Room 1 | `/var/run/sovereign/room_1.sock` | 2222 | 0700 |
| Room 2 | `/var/run/sovereign/room_2.sock` | 3333 | 0700 |
| Room 3 | `/var/run/sovereign/room_3.sock` | 4444 | 0700 |
| Room 4 | `/var/run/sovereign/room_4.sock` | 6666 | 0700 |
| Room 5 | `/var/run/sovereign/room_5.sock` | 7777 | 0700 |
| Scramble Master | `/var/run/sovereign/scramble.sock` | — | 0700 |

### 7.2 Python Service Sockets

| Service | Socket Path | Permissions | Risk |
|---------|-------------|-------------|------|
| Judge Server | `/tmp/sovereign/judge_python.sock` | **0o666** | CRITICAL |
| ERM Server | `/tmp/sovereign/erm_python.sock` | **0o666** | CRITICAL |

### 7.3 Socket Permissions Constants

```c
// src/core/mesh_constants.h
#define SOVEREIGN_SOCK_PERMS   0700  // Root only
#define SOVEREIGN_SOCK_DIR     "/var/run/sovereign"
```

**Critical Gap:** Python servers use `0o666` (world-writable) while C++ rooms use `0700` (root only).

---

## 7. MESSAGE FLOWS — END-TO-END

### 7.1 Normal Operation Flow

```
1. External Event → Room 1 (3FA Cert Gate)
   │
   ├── TCP + ChaCha20-Poly1305 AEAD
   │
   ▼
2. Room 1 validates 3FA → sends TOKEN_PASS to Room 2 (Judge)
   │
   ▼
3. Room 2 (LawGic) validates 3FA → issues Warrant + Green Light
   │
   ├── Warrant broadcast via UnixRelay.warrant() → ALL rooms
   ├── Green Light broadcast via UnixRelay.green_light() → ALL rooms
   │
   ▼
4. Room 0 (SOC) receives Green Light → Consensus → Authorizes enforcement
   │
   ▼
5. Buzzkill executes enforcement (requires warrant + GL from ERM)
```

### 7.2 Emergency Flow (Sector Down)

```
1. Sector fails → LawGic::on_room_failed()
   │
   ├── Checks FlexToken validity (2FA)
   ├── If invalid → TuRF ALERT (lateral mover)
   │   ├── ZAP TIER 2 (WAR) or ZAP TIER 1 (NORMAL)
   │   ├── Line drop + reset
   │   └── Escalate to WAR MODE if zap fails
   │
   └── If valid FlexToken:
       ├── Room 0: activate_war_mode() if threshold met
       ├── Room 0: war_mode broadcast
       ├── SWARM_R3 + SWARM_R5 deployment
       └── Recovery shard contribution
```

### 7.3 Green Light Flow

```
1. LawGic receives warrant (from ERM or direct)
2. LawGic validates 3FA (TOTP + Undisputed + Flex)
3. LawGic issues warrant → broadcasts WARRANT via UnixRelay
4. LawGic issues Green Light → broadcasts GREEN_LIGHT via UnixRelay
4. GreenLightTrigger receives GL → validates (structural only) → fires Buzzkill
5. Buzzkill checks ERM for warrant + GL → executes if both valid
```

---

## 8. SECURITY GAPS SUMMARY

| Gap | Component | Severity | Impact |
|-----|-----------|----------|--------|
| No message authentication | UnixRelay | CRITICAL | Spoofing, injection |
| No replay protection | Relay, Judge, ERM | CRITICAL | Replay attacks |
| World-writable sockets | Judge/ERM servers | CRITICAL | Local privilege escalation |
| No message encryption | All relay traffic | HIGH | Eavesdropping, tampering |
| No replay protection | All relay traffic | CRITICAL | Replay attacks |
| No message authentication | RelayMsg | CRITICAL | Spoofing, injection |
| No encryption | All relay traffic | HIGH | Eavesdropping |
| No rate limiting | Relay send_to | HIGH | DoS |
| No message integrity | RelayMsg payload | CRITICAL | Tampering |
| No message ordering | RelayMsg | MEDIUM | Reordering attacks |
| World-writable Python sockets | Judge/ERM servers | CRITICAL | Local privilege escalation |
| Hardcoded SECRET_KEY | Judge Server | CRITICAL | Key compromise |
| TEST_MODE bypass | Judge Server | CRITICAL | Complete bypass |
| No message integrity | RelayMsg | CRITICAL | Tampering |
| No sequence numbers | RelayMsg | HIGH | Reordering |

---

## 9. RELAY TOPOLOGY SUMMARY

```
┌─────────────────────────────────────────────────────────────────────────────┐
│                         RELAY TOPOLOGY SUMMARY                              │
└─────────────────────────────────────────────────────────────────────────────┘

┌──────────────┐     ┌──────────────┐     ┌──────────────┐
│   EXTERNAL   │     │   ROOM 1     │     │   ROOM 0     │
│   GATE       │────►│  (3FA Cert)  │────►│  (Apex/SOC)  │
│  (TCP+AEAD)  │     │   Gate       │     │   (Root)     │
└──────────────┘     └──────┬───────┘     └──────┬───────┘
                            │                    │
                            ▼                    ▼
                     ┌──────────────┐     ┌──────────────┐
                     │   ROOM 2     │     │   UNIX       │
                     │  (LawGic)    │────►│   RELAY      │
                     │  (Judge)     │     │  (Hub)       │
                     └──────┬───────┘     └──────┬───────┘
                            │                    │
              ┌─────────────┼────────────────────┼─────────────┐
                            ▼                    ▼             ▼
                     ┌──────────────┐    ┌──────────────┐  ┌──────────────┐
                     │   ROOM 3     │    │   ROOM 4     │  │   ROOM 5     │
                     │ (Retribution)│    │  (AiZone)    │  │   (SIT)      │
                     └──────────────┘    └──────────────┘  └──────────────┘

         ┌────────────────────────────────────────────────────────────────┐
         │                    UNIX RELAY (Hub)                            │
         │  • AF_UNIX abstract namespace sockets                          │
         │  • Broadcast: WARRANT, GREEN_LIGHT, ALARM, WAR_MODE           │
         │  • Point-to-point: send_to(room, type, payload)               │
         │  • NO authentication, NO encryption, NO replay protection     │
         │  • Priority: AUTHORITY(0) > EMERGENCY(1) > STANDARD(2) > GATE │
         └────────────────────────────────────────────────────────────────┘

                    ┌──────────────┐
                    │  PYTHON      │
                    │  SERVICES    │
                    │  Judge:      │
                    │  /tmp/sov/   │
                    │  judge_python│
                    │  .sock       │
                    │  (0666!)     │
                    └──────┬───────┘
                           │
                    ┌──────┴───────┐
                    │   ERM:       │
                    │   /tmp/sov/  │
                    │   erm_python.│
                    │  sock (0666!)│
                    └──────────────┘

    CRITICAL SECURITY GAPS:
    ✗ No message authentication (HMAC/signatures)
    ✗ No replay protection (nonce store)
    ✗ No encryption (raw Unix sockets)
    ✗ World-writable Python sockets (0666)
    ✗ Hardcoded SECRET_KEY in Judge Server
    ✗ TEST_MODE bypasses all crypto
    ✗ No rate limiting on relay
    ✗ No message integrity (HMAC/signatures)
    ✗ AV IN/OUT completely missing
    ✗ JudgeBridge not wired
    ✗ ERM Bridge not wired
    ✗ test_room2 not in CMakeLists

```

---

## 10. CONCLUSION

The relay topology has a **sound architectural design** (Unix domain sockets, abstract namespace, broadcast/point-to-point, priority dispatch) but **critical security gaps** make it unsuitable for production:

1. **No authentication** on relay messages — any process can spoof
2. **No replay protection** — no nonce store, no sequence numbers
3. **No encryption** — raw Unix sockets
4. **World-writable Python sockets** — critical privilege escalation vector
4. **Hardcoded secrets** — hardcoded SECRET_KEY in Judge Server
5. **TEST_MODE bypass** — completely disables crypto in Judge Server
5. **Missing components** — AV IN/OUT empty, JudgeBridge/ERMBridge not wired, test_room2 not in CMakeLists
6. **No replay protection** — no nonce store in relay, Judge, or ERM
6. **No encryption** — raw Unix sockets for all traffic
6. **No message integrity** — no HMAC/signatures on relay messages

**The relay topology is architecturally sound but cryptographically naked.**

---

*Prepared by: Nemotron 3 Ultra 550B A55B (ULTRA)*  
*Date: 2026-12-03*  
*Authority: Founder retains sole final authority*  
*Classification: ULTRA — Read-Only Architecture Investigation*  
*File: `/root/FlowStation-CommandCenter/repos/AI-FlowStation/audit/ULTRA_RELAY_TOPOLOGY_MAP.md`*