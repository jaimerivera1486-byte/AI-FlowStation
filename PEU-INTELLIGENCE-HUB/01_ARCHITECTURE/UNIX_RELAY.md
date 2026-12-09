# UNIX_RELAY.md

## Unix Relay — Secure Socket Communication

**Mission**: AF-INTELLIGENCE-HUB-001  
**Repository**: AI-FlowStation  
**Branch**: rebuild/peu-evidence-baseline (e660777)  
**Date**: 2026-12-08  

---

## Overview

**Unix Relay** is the secure communication backbone of Sovereign PEU. It provides authenticated, encrypted Unix domain socket messaging between all PEU rooms and FlowStation.

**Location**: `src/peu/src/relay/unix_relay.cpp/hpp`

---

## Architecture

```
┌─────────────────────────────────────────────────────────────────┐
│                      UNIX RELAY LAYER                            │
├─────────────────────────────────────────────────────────────────┤
│  ┌──────────────┐  ┌──────────────┐  ┌─────────────────────┐   │
│  │  Room 0      │  │  Room 1      │  │  Room 2 (LawGic)    │   │
│  │  (Apex)      │  │  (3FA)       │  │  (Judge)            │   │
│  └──────┬───────┘  └──────┬───────┘  └──────────┬──────────┘   │
│         │                 │                       │             │
│         └─────────────────┼───────────────────────┘             │
│                           ▼                                     │
│                  ┌─────────────────────┐                       │
│                  │   UNIX RELAY CORE   │                       │
│                  │                     │                       │
│                  │ • Abstract ns sockets│                       │
│                  │ • Priority dispatch │                       │
│                  │ • Per-core epoll    │                       │
│                  │ • HKDF-SHA256 keys  │                       │
│                  │ • Nonce Store       │                       │
│                  └──────────┬──────────┘                       │
│                           │                                     │
│         ┌─────────────────┼────────────────────────┐          │
│         ▼                 ▼                         ▼         │
│  ┌─────────────┐  ┌─────────────┐            ┌──────────┐    │
│  │ Room 3      │  │ Room 4      │            │ Room 5   │    │
│  │ Retribution │  │ AiZone      │            │ SIT      │    │
│  └─────────────┘  └─────────────┘            └──────────┘    │
└─────────────────────────────────────────────────────────────────┘
                              │
                              │ shared/ directory
                              ▼
┌─────────────────────────────────────────────────────────────────┐
│                    AI-FLOWSTATION                                │
│  (Pipeline, Dashboard, Governance)                               │
└─────────────────────────────────────────────────────────────────┘
```

---

## Socket Layer

### Abstract Namespace Sockets
- Linux abstract Unix sockets (no filesystem inode)
- Auto-cleanup on process termination
- No filesystem permission issues
- Path format: `\0sovereign/room<N>`

### Priority Dispatch
```
Priority 1 (Highest): Room 0 (Apex/SOC)    ──▶ Boot, coordination
Priority 2:            Room 3 (Retribution) ──▶ Enforcement
Priority 3 (Standard): Room 1, 2, 4, 5     ──▶ Standard ops
```

### Per-Core epoll
- One epoll instance per CPU core
- Scalable event loop
- Lock-free per-core event queues
- CPU affinity for cache locality

---

## Security Layer

### HKDF-SHA256 Key Derivation
**Location**: `src/peu/include/mesh_kek.hpp`

```cpp
bool hkdf_extract(const uint8_t* salt, size_t salt_len,
                  const uint8_t* ikm, size_t ikm_len,
                  uint8_t* prk, size_t prk_len);

bool hkdf_expand(const uint8_t* prk, size_t prk_len,
                 const uint8_t* info, size_t info_len,
                 uint8_t* okm, size_t okm_len);
```

### Key Hierarchy
```
Master Secret
     │
     ├── Room 0 Key (Apex)
     ├── Room 1 Key (3FA)
     ├── Room 2 Key (LawGic)
     ├── Room 3 Key (Retribution)
     ├── Room 4 Key (AiZone)
     ├── Room 5 Key (SIT)
     ├── FlowStation Key
     └── Bridge Key
```

### Message Authentication
- Every message HMAC-SHA256 signed
- Per-room keys derived from master
- Replay protection via Nonce Store

---

## Nonce Store (Replay Protection)

**Location**: `src/peu/src/relay/unix_relay.cpp`

### Atomic Nonce Store
- Persistent, atomic nonce tracking
- `check_and_mark(nonce)` — returns false if seen
- Persistent across restarts (file-backed)
- 64-bit nonces with timestamp

### Replay Protection Flow
```
Incoming Message
      │
      ▼
Extract Nonce
      │
      ▼
NonceStore.check_and_mark(nonce)
      │
      ├──── EXISTS ────▶ REJECT (REPLAY)
      │
      NEW
      │
      ▼
PROCESS MESSAGE
```

---

## Socket API

### Room Socket Paths
| Room | Socket Path (Abstract Namespace) |
|------|----------------------------------|
| Room 0 | `\0sovereign/room0` |
| Room 1 | `\0sovereign/room1` |
| Room 2 | `\0sovereign/room2` |
| Room 3 | `\0sovereign/room3` |
| Room 4 | `\0sovereign/room4` |
| Room 5 | `\0sovereign/room5` |
| FlowStation | `\0sovereign/flowstation` |

### Message Format
```cpp
struct RelayMsg {
    uint8_t  src_room;        // Source room ID
    uint8_t  dst_room;        // Destination room ID
    uint32_t msg_type;        // Message type
    uint64_t nonce;           // Replay protection nonce
    uint64_t timestamp;       // Timestamp (ms)
    uint8_t  payload[];       // Encrypted payload
    uint8_t  hmac[32];        // HMAC-SHA256
};
```

### Message Types
| Type | Value | Description |
|------|-------|-------------|
| HEARTBEAT | 0x01 | Room heartbeat |
| WARRANT | 0x02 | Warrant issuance |
| GREEN_LIGHT | 0x03 | Green Light issuance |
| BUZZKILL_CMD | 0x04 | Buzzkill command |
| ROOM_FALL | 0x05 | Room fall notification |
| ESCALATION | 0x06 | Escalation L2-L5 |
| AUDIT_ENTRY | 0x07 | Audit log entry |
| SESSION | 0x08 | Session state |
| VERIFICATION_REQ | 0x08 | Verification request |
| RECOVERY_REQ | 0x09 | Recovery request |

---

## War Mode

**Location**: `src/peu/src/relay/war_mode.cpp/hpp`

### Activation
- Threat score ≥ 75 (Court Points)
- Auto-warrant for all hostile targets
- Green Light for all hostile targets
- Buzzkill zero-tolerance mode

### Behavior Changes
| Normal Mode | War Mode |
|-------------|----------|
| Warrant required per target | Auto-warrant for all hostile |
| GL per warrant | GL for all hostile |
| Standard Buzzkill | Zero-tolerance mode |
| Standard resources | Maximum resources |

### Deactivation
- Threat score < 75 sustained
- Manual operator override
- Return to normal escalation

---

## Key Derivation (HKDF-SHA256)

**Source**: `src/peu/include/mesh_kek.hpp`

### HKDF-Extract
```cpp
bool hkdf_extract(const uint8_t* salt, size_t salt_len,
                  const uint8_t* ikm, size_t ikm_len,
                  uint8_t* prk, size_t prk_len);
```

### HKDF-Expand
```cpp
bool hkdf_expand(const uint8_t* prk, size_t prk_len,
                 const uint8_t* info, size_t info_len,
                 uint8_t* okm, size_t okm_len);
```

### Key Derivation Flow
```
Master Secret + Salt
        │
        ▼
HKDF-Extract ──▶ PRK (Pseudo-Random Key)
        │
        ▼
HKDF-Expand (info="room0") ──▶ Room 0 Key
HKDF-Expand (info="room1") ──▶ Room 1 Key
HKDF-Expand (info="room2") ──▶ Room 2 Key
...
```

---

## Nonce Store Implementation

### Interface
```cpp
class NonceStore {
    bool check_and_mark(uint64_t nonce);  // Returns false if seen
    void cleanup_expired();                // Remove old nonces
    bool is_persistent() const;            // File-backed?
};
```

### Persistence
- File-backed: `/var/lib/sovereign/nonces.db`
- Survives process restart
- Automatic cleanup of expired nonces

---

## Security Properties

| Property | Implementation |
|----------|----------------|
| **Confidentiality** | ChaCha20-Poly1305 AEAD |
| **Integrity** | HMAC-SHA256 per message |
| **Authentication** | Per-room derived keys |
| **Replay Protection** | Nonce Store (atomic, persistent) |
| **Forward Secrecy** | HKDF per-session keys |
| **Replay Protection** | Nonce Store (atomic, persistent) |
| **Forward Secrecy** | HKDF per-session keys |
| **Priority Dispatch** | Room 0 > Room 3 > Standard |

---

## Configuration

### Socket Configuration
```cpp
struct RelayConfig {
    std::string socket_dir = "/var/run/sovereign/";
    bool abstract_namespace = true;
    size_t max_message_size = 65536;
    std::chrono::milliseconds heartbeat_interval{5000};
    std::chrono::seconds nonce_ttl{3600};
    bool priority_dispatch = true;
    size_t epoll_threads = std::thread::hardware_concurrency();
};
```

### Socket Permissions
- Directory: `/var/run/sovereign/` (mode 0750, owner `sovereign`)
- Sockets: mode 0660, owner `sovereign`
- Abstract namespace: no filesystem permissions needed

---

## Verification Status

| Component | Status | Tests |
|-----------|--------|-------|
| Socket Layer | ✅ VERIFIED | `test_room2` (91/91) |
| HKDF Key Derivation | ✅ VERIFIED | Unit tests |
| Nonce Store | ✅ VERIFIED | `test_nonce_store` |
| Priority Dispatch | ✅ VERIFIED | Stress bench |
| War Mode | ✅ VERIFIED | Integration tests |
| Abstract Namespace | ✅ VERIFIED | Integration tests |

---

## Missing / Incomplete

| Feature | Status |
|---------|--------|
| TLS fallback for remote | ❌ NOT IMPLEMENTED |
| IPv6 abstract namespace | ❌ NOT IMPLEMENTED |
| QUIC transport | ❌ NOT PLANNED |
| Message compression | ❌ NOT PLANNED |

---

**Last Updated**: 2026-12-08  
**HEAD**: e660777  
**Branch**: rebuild/peu-evidence-baseline