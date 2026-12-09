# PREDATOR_GATE.md

## PredatorGate — External Threat Gate

**Mission**: AF-INTELLIGENCE-HUB-001  
**Repository**: AI-FlowStation  
**Branch**: rebuild/peu-evidence-baseline (e660777)  
**Date**: 2026-12-08  

---

## Overview

**PredatorGate** is the external threat gate that validates incoming requests from external sources. It provides HMAC-SHA256 verification and replay protection for incoming traffic.

**Location**: `src/peu/src/burners/predator_gate.hpp/cpp`  
**Status**: ✅ COMPILES, ✅ INTEGRATED, ✅ UNIT TESTS, ✅ INTEGRATION TESTS

---

## Overview

**PredatorGate** sits at the boundary between external networks and the PEU internal rooms. It validates all incoming external requests before they enter the PEU internal network.

```
┌─────────────────────────────────────────────────────────────────┐
│                      PREDATOR GATE                              │
├─────────────────────────────────────────────────────────────────┤
│  ┌─────────────────────────────────────────────────────────┐    │
│  │                  EXTERNAL NETWORK                        │    │
│  │  ┌─────────┐  ┌─────────┐  ┌─────────┐                  │    │
│  │  │ Client  │  │ Client  │  │ Client  │  ...             │    │
│  │  └────┬────┘  └────┬────┘  └────┬────┘                  │    │
│  └────────┼────────────┼────────────┼─────────────────────┘    │
│           │            │            │                           │
│           ▼            ▼            ▼                           │
│  ┌─────────────────────────────────────────────────────────┐   │
│  │                 PREDATOR GATE                            │   │
│  │  ┌─────────────┐  ┌─────────────┐  ┌─────────────────┐  │   │
│  │  │ HMAC Verify  │  │ Replay Prot │  │ Rate Limit     │  │   │
│  │  └──────┬───────┘  └──────┬───────┘  └────────┬────────┘  │   │
│  └─────────┼────────────────┼────────────────────┼───────────┘   │
│            │                │                │                    │
│            ▼                ▼                ▼                    │
│  ┌─────────────────────────────────────────────────────────┐   │
│  │              INTERNAL PEU ROOMS                         │   │
│  │  Room 0  │  Room 1  │  Room 2  │  Room 3  │  Room 4/5  │   │
│  └─────────────────────────────────────────────────────────┘   │
└─────────────────────────────────────────────────────────────────┘
```

---

## Core Functions

### 1. HMAC-SHA256 Verification
```cpp
bool verify_hmac(const uint8_t* data, size_t len, const uint8_t* key, const uint8_t* hmac);
```
- Validates HMAC-SHA256 signature on incoming requests
- Per-room derived keys from master secret

### 2. Replay Protection (Nonce Store)
```cpp
class NonceStore {
    bool check_and_mark(uint64_t nonce);  // Returns false if seen
    void cleanup_expired();                // Remove expired nonces
};
```
- Atomic, persistent nonce tracking
- 64-bit nonces with timestamp
- Survives process restart

### 3. Rate Limiting
```cpp
bool check_rate_limit(uint8_t src_ip_hash, uint64_t now_ms);
```
- Per-source rate limiting
- Token bucket algorithm
- Configurable limits per source class

---

## Message Format

### External Request Format
```cpp
struct ExternalRequest {
    uint8_t  version;           // Protocol version
    uint8_t  src_class;         // Source classification
    uint64_t nonce;             // Replay protection
    int64_t  timestamp_ms;      // Request timestamp
    uint8_t  payload[];         // Encrypted payload
    uint8_t  hmac[32];          // HMAC-SHA256 signature
};
```

### Verification Flow
```
External Request Received
        │
        ▼
┌─────────────────────┐
│ 1. Parse & Validate │  ── Parse fails ──▶ REJECT
└─────────┬───────────┘
          │ OK
          ▼
┌─────────────────────┐
│ 2. Nonce Check      │  ── Already seen ──▶ REJECT (REPLAY)
└─────────┬───────────┘
          │ NEW
          ▼
┌─────────────────────┐
│ 3. HMAC Verify      │  ── Invalid HMAC ──▶ REJECT
└─────────┬───────────┘
          │ VALID
          ▼
┌─────────────────────┐
│ 3. Rate Limit Check │  ── Exceeded ──▶ REJECT
└─────────┬───────────┘
          │ OK
          ▼
    FORWARD TO INTERNAL ROOM
```

---

## Key Derivation

### Per-Source Keys
```
Master Secret
      │
      ▼
HKDF-SHA256 (salt="predator-gate")
      │
      ▼
Per-Source Key = HKDF-Expand(PRK, "source_<hash>")
```

### Key Hierarchy
```
Master Secret
      │
      ├── External Source Keys (per IP/class)
      ├── Room Keys (internal)
      ├── Bridge Keys
      └── ScrambleBoot Keys
```

---

## Nonce Store (Replay Protection)

### Interface
```cpp
class NonceStore {
public:
    // Returns false if nonce already seen (replay detected)
    bool check_and_mark(uint64_t nonce);
    
    // Cleanup expired nonces (TTL-based)
    void cleanup_expired();
    
    // Persistence
    bool save_to_disk(const std::string& path);
    bool load_from_disk(const std::string& path);
};
```

### Properties
- **Atomic**: Thread-safe `check_and_mark`
- **Persistent**: Survives process restart (file-backed)
- **TTL-based**: Automatic cleanup of expired nonces
- **64-bit nonces**: Timestamp + random component

---

## Rate Limiting

### Token Bucket Algorithm
```cpp
struct RateLimiter {
    uint64_t capacity;      // Max tokens
    uint64_t tokens;        // Current tokens
    double refill_rate;     // Tokens per second
    int64_t last_refill_ms; // Last refill timestamp
    
    bool consume(uint64_t amount = 1);
};
```

### Default Limits
| Source Class | Capacity | Refill Rate | Burst |
|--------------|----------|-------------|-------|
| Trusted Internal | 10000 | 1000/sec | High |
| Standard External | 1000 | 100/sec | Medium |
| Untrusted/Unknown | 100 | 10/sec | Low |

---

## Integration Points

| Component | Interface | Direction |
|-----------|-----------|-----------|
| **Unix Relay** | Receives external traffic | Relay → PredatorGate |
| **Room 0 (Apex)** | Validated external requests | PredatorGate → Room 0 |
| **Room 2 (LawGic)** | Validated 3FA requests | PredatorGate → LawGic |
| **TokenEngine** | Key derivation | TokenEngine → PredatorGate |

---

## Verification Status

| Criterion | Status | Evidence |
|-----------|--------|----------|
| PRESENT | ✅ | `src/peu/src/burners/predator_gate.hpp/cpp` |
| COMPILES | ✅ | Build SUCCESS |
| UNIT-TESTED | ✅ | `test_predator` |
| INTEGRATION-TESTED | ✅ | `test_integration_authority` |
| FAILURE-TESTED | ✅ | Replay, invalid HMAC, rate limit tests |
| INDEPENDENTLY-VERIFIED | ✅ | Independent test execution |

---

## Test Coverage

| Test | Tests | Status |
|------|-------|--------|
| `test_predator` | HMAC, replay, rate limit | ✅ PASS |
| `test_integration_authority` | Integration with LawGic | ✅ PASS |
| `test_stress_bench` | Under load | ✅ PASS |

---

## Configuration

```cpp
struct PredatorGateConfig {
    std::string nonce_db_path = "/var/lib/sovereign/nonces.db";
    std::chrono::seconds nonce_ttl{3600};        // 1 hour nonce TTL
    size_t max_nonce_entries = 1000000;          // Max stored nonces
    
    // Rate limiting
    struct RateLimitConfig {
        uint64_t trusted_capacity = 10000;
        double trusted_refill = 1000.0;
        uint64_t standard_capacity = 1000;
        double standard_refill = 100.0;
        uint64_t untrusted_capacity = 100;
        double untrusted_refill = 10.0;
    } rate_limits;
    
    // HMAC
    size_t hmac_key_size = 32;  // SHA-256
};
```

---

## Verification Status

| Criterion | Status | Evidence |
|-----------|--------|----------|
| PRESENT | ✅ | Files exist |
| COMPILES | ✅ | Build SUCCESS |
| UNIT-TESTED | ✅ | `test_predator` passes |
| INTEGRATION-TESTED | ✅ | `test_integration_authority` |
| FAILURE-TESTED | ✅ | Replay, HMAC, rate limit tests |
| INDEPENDENTLY-VERIFIED | ✅ | Independent execution |

---

## Missing / Incomplete

| Gap | Severity | Impact |
|-----|----------|--------|
| No TLS termination | P2 | External TLS not handled |
| No IPv6 support | P2 | IPv6 addresses untested |
| No QUIC support | P3 | Modern transport |
| No request size limit | P1 | DoS vector |
| No request timeout | P1 | Hang risk |

---

## Integration Points

| Component | Interface | Direction |
|-----------|-----------|-----------|
| Unix Relay | Receives external traffic | Relay → PredatorGate |
| Room 0 (Apex) | Validated external requests | PredatorGate → Room 0 |
| Room 2 (LawGic) | Validated 3FA requests | PredatorGate → LawGic |
| TokenEngine | Key derivation | TokenEngine → PredatorGate |
| Nonce Store | Replay protection | Shared |

---

**Last Updated**: 2026-12-08  
**HEAD**: e660777  
**Branch**: rebuild/peu-evidence-baseline