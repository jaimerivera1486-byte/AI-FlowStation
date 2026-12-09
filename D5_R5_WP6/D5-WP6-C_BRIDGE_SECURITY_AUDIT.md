# D5-WP6-C_BRIDGE_SECURITY_AUDIT.md
## Work Package C — Interprocess Bridge Security Audit

**Mission**: D5-R5-WP6  
**Repository**: AI-FlowStation  
**Branch**: rebuild/peu-evidence-baseline  
**HEAD SHA**: e660777  
**Date**: 2026-12-08  
**Classification**: FOUNDER-AUTHORIZED INVESTIGATION  

---

## 1. SCOPE

Source-level threat assessment of the C++ and Python interprocess bridges between FlowStation and Sovereign PEU.

**Bridge Components:**
- C++ Bridge: `src/flowstation/peu_bridge/peu_bridge.hpp/cpp`
- Python Bridge: `src/flowstation/peu_bridge/__init__.py`
- Interface: `shared/` directory (`.pin`, `.session`, `audit.log`, `pipeline_state.json`, `*_req_*.json`)

---

## 2. BRIDGE ARCHITECTURE OVERVIEW

### 2.1 Communication Model

```
FlowStation (Orchestration)          PEU (Authority)
     │                                    │
     │  request_verification()            │
     │  request_recovery()                │
     │  get_status()                      │
     │  get_audit_log()                   │
     ▼                                    ▼
┌─────────────────────────────────────────────────┐
│              shared/ directory                  │
│  .pin          ← Operator controlled           │
│  .session      ← PEU writes, Bridge reads      │
│  audit.log     ← PEU appends, Bridge reads     │
│  pipeline_state.json ← FlowStation writes      │
│  *_req_*.json  ← Bridge writes, PEU consumes   │
└─────────────────────────────────────────────────┘
```

### 2.2 Authority Boundary Principle

> **PEU comes first. FlowStation communicates with PEU; it does not govern PEU.**

- **PEU owns**: evidence, verification, recovery, authority, enforcement
- **FlowStation owns**: orchestration, workflows, automation, coordination
- **FlowStation MUST NOT**: override PEU decisions, grant itself enforcement privileges, forge audit history

---

## 3. C++ BRIDGE AUDIT (src/flowstation/peu_bridge/peu_bridge.cpp)

### 3.1 Authentication & Authorization

| Check | Status | Evidence |
|-------|--------|----------|
| Process identity | ❌ MISSING | No process identity verification. Any process can read/write `shared/`. |
| Request authentication | ❌ MISSING | Requests are plain JSON files. No signatures, no HMAC. |
| Response validation | ⚠️ PARTIAL | Session validation only (`active && expires_at > now`). No cryptographic verification of PEU responses. |
| Role separation | ✅ ENFORCED | Code review: Bridge only SUBMITS requests, PEU DECIDES. No approval logic in bridge. |

**Finding C-001 (P0)**: **No request authentication** — Any process with filesystem access can submit verification/recovery requests. No HMAC, no signatures, no request IDs for deduplication.

### 3.2 Message Integrity

| Check | Status | Evidence |
|-------|--------|----------|
| Request signing | ❌ MISSING | Requests are plain JSON. No HMAC, no signatures. |
| Response verification | ❌ MISSING | Bridge reads `.session` and `audit.log` with no integrity checks. |
| Field binding | ❌ MISSING | No binding between request fields and authenticated identity. |

**Finding C-002 (P0)**: **No message integrity** — Requests/responses can be modified in transit (filesystem) without detection.

### 3.3 Replay Protection

| Check | Status | Evidence |
|-------|--------|----------|
| Nonce uniqueness | ❌ MISSING | Request filenames use timestamp only (`verification_req_<timestamp>.json`). No UUID, no nonce. |
| Nonce persistence | ❌ MISSING | No persistent nonce store. Restart = replay window opens. |
| Duplicate handling | ❌ MISSING | No deduplication logic. PEU would process same request multiple times. |
| Timestamp validation | ❌ MISSING | No timestamp freshness check on requests. |

**Finding C-003 (P0)**: **No replay protection** — Timestamp-only filenames allow trivial replay. No nonce, no deduplication.

### 3.4 Expiration & Time-Bounding

| Check | Status | Evidence |
|-------|--------|----------|
| Request TTL | ❌ MISSING | No TTL on request files. `*_req_*.json` accumulate indefinitely. |
| Session expiration | ✅ CHECKED | Session has `expires_at`, checked in `is_valid()`. |
| Expired request handling | ❌ MISSING | No cleanup of expired request files. |
| Cache TTL | ✅ 2 seconds | `cache_ttl_{2}` for status caching. |

**Finding C-004 (P1)**: **No request TTL/cleanup** — Request files accumulate indefinitely. No TTL, no cleanup daemon.

### 3.5 Atomic Publication

| Check | Status | Evidence |
|-------|--------|----------|
| Atomic write | ❌ MISSING | `ofs << request.dump(2);` direct write. No temp file + rename. |
| Partial write protection | ❌ MISSING | Consumer (PEU) could read partially written JSON. |
| Rename semantics | ❌ MISSING | No temp file + atomic rename pattern. |

**Finding C-005 (P0)**: **Non-atomic writes** — Direct `ofstream` write. Consumer can read partial JSON.

### 3.6 Concurrency

| Check | Status | Evidence |
|-------|--------|----------|
| Producer isolation | ⚠️ PARTIAL | Mutex protects bridge methods, but NO file locking. |
| Consumer isolation | ❌ MISSING | PEU and Bridge both access `shared/` without coordination. |
| Duplicate consumption | ❌ MISSING | No mechanism to prevent PEU processing same request twice. |

**Finding C-006 (P1)**: **No file locking** — No `flock`/`fcntl` for concurrent access to `shared/` files.

### 3.7 Filesystem Security

| Check | Status | Evidence |
|-------|--------|----------|
| Symlink resolution | ❌ MISSING | `fs::path req_file = shared_dir_ / filename;` — No `canonical()`, no symlink check. |
| Path traversal | ❌ MISSING | No validation that resolved path stays within `shared_dir_`. |
| Permissions check | ❌ MISSING | No check of file ownership/permissions before read/write. |
| Directory permissions | ❌ MISSING | No verification of `shared/` directory ownership/permissions. |

**Finding C-007 (P0)**: **No symlink/path traversal protection** — `shared_dir_ / filename` can escape via symlinks.

### 3.8 Process Impersonation

| Check | Status | Evidence |
|-------|--------|----------|
| Process identity | ❌ MISSING | No PID, UID, or credential verification. |
| Request origin | ❌ MISSING | No way to verify request came from authorized FlowStation process. |
| PEU identity | ❌ MISSING | Bridge assumes PEU writes `.session`/`.audit`; no verification. |

**Finding C-008 (P1)**: **No process identity verification** — Any process can impersonate FlowStation or PEU.

### 3.9 Malformed Input Handling

| Check | Status | Evidence |
|-------|--------|----------|
| JSON parse errors | ✅ HANDLED | `try/catch` around `json::parse()`, returns empty/default. |
| Oversized payloads | ❌ MISSING | No size limit on request files or JSON payloads. |
| Parser failure bypass | ✅ HANDLED | Exceptions caught, returns empty/default. |

**Finding C-009 (P1)**: **No payload size limits** — Unbounded JSON/request size.

### 3.10 Crash Recovery

| Check | Status | Evidence |
|-------|--------|----------|
| Partial write recovery | ❌ MISSING | No detection of incomplete writes. |
| Restart state consistency | ❌ MISSING | No reconciliation of `*_req_*.json` on restart. |
| Audit continuity | ⚠️ PARTIAL | Audit log append-only, but no integrity verification. |

**Finding C-010 (P1)**: **No crash recovery for request files** — Incomplete writes persist, no reconciliation on restart.

---

## 4. PYTHON BRIDGE AUDIT (src/flowstation/peu_bridge/__init__.py)

### 4.1 Parity with C++ Bridge

| Feature | C++ Bridge | Python Bridge | Parity |
|---------|------------|---------------|--------|
| Session validation | ✅ | ✅ | ✅ |
| PIN management | ✅ | ✅ | ✅ |
| Audit log parsing | ✅ | ✅ | ✅ |
| Request generation | ✅ | ✅ | ✅ |
| Pipeline state | ✅ | ✅ | ✅ |
| Atomic writes | ❌ | ❌ | ✅ (both missing) |
| Symlink protection | ❌ | ❌ | ✅ (both missing) |
| File locking | ❌ | ❌ | ✅ (both missing) |
| Replay protection | ❌ | ❌ | ✅ (both missing) |

### 4.2 Python-Specific Findings

| Finding | Severity | Description |
|---------|----------|-------------|
| PY-001 | P0 | `write_text()` not atomic — same partial write risk |
| PY-002 | P0 | No symlink check on `shared_dir / filename` |
| PY-003 | P1 | No file locking (`threading.Lock` only protects in-process) |
| PY-004 | P1 | No request size limits (`write_text()` unbounded) |
| PY-005 | P1 | No request cleanup/TTL mechanism |

---

## 5. SHARED DIRECTORY INTERFACE SECURITY

### 5.1 File Inventory

| File | Owner | Access | Security Controls |
|------|-------|--------|-------------------|
| `.pin` | Operator | R/W (Bridge) | None — plain text |
| `.session` | PEU | W (PEU), R (Bridge) | No atomic write, no integrity check |
| `audit.log` | PEU | A (PEU), R (Bridge) | Append-only, no integrity check |
| `pipeline_state.json` | FlowStation | R/W (Bridge) | No locking, no validation |
| `*_req_*.json` | FlowStation | W (Bridge), R (PEU) | No atomic write, no TTL, no cleanup |

### 5.2 Threat Scenarios

| Scenario | Likelihood | Impact | Mitigation Status |
|----------|------------|--------|-------------------|
| Symlink attack on `*_req_*.json` | HIGH | PEU reads attacker-controlled file | ❌ NONE |
| Replay old request | HIGH | PEU processes stale request | ❌ NONE |
| Partial write read | MEDIUM | PEU parses corrupted JSON | ❌ NONE |
| Concurrent write corruption | MEDIUM | Lost updates, corrupted JSON | ❌ NONE |
| Audit log tampering | MEDIUM | No integrity verification | ❌ NONE |
| Request size exhaustion | LOW | Disk exhaustion | ❌ NONE |

---

## 6. FINDINGS SUMMARY

| Finding ID | Severity | Component | Description |
|------------|----------|-----------|-------------|
| C-001 | P0 | C++/Python Bridge | No request authentication — any process can submit requests |
| C-002 | P0 | C++/Python Bridge | No message integrity — no HMAC/signatures on requests/responses |
| C-003 | P0 | C++/Python Bridge | No replay protection — timestamp-only filenames, no nonces |
| C-004 | P1 | C++/Python Bridge | No request TTL/cleanup — files accumulate indefinitely |
| C-005 | P0 | C++/Python Bridge | Non-atomic writes — direct write, no temp+rename |
| C-006 | P1 | C++/Python Bridge | No file locking — concurrent access unprotected |
| C-007 | P0 | C++/Python Bridge | No symlink/path traversal protection |
| C-008 | P1 | C++/Python Bridge | No process identity verification |
| C-009 | P1 | C++/Python Bridge | No payload size limits |
| C-010 | P1 | C++/Python Bridge | No crash recovery for request files |

---

## 7. REPRODUCTION EVIDENCE

### 7.1 Symlink Attack (Theoretical)

```bash
# Attacker creates symlink in shared/
ln -s /etc/passwd /path/to/shared/verification_req_12345.json

# Bridge writes request (follows symlink)
# PEU reads /etc/passwd as request
```

**Status**: THEORETICAL — Not reproduced (would modify protected files)

### 7.2 Replay Attack (Theoretical)

```bash
# Capture request file
cp shared/verification_req_12345.json /tmp/replay.json

# Later, copy back
cp /tmp/replay.json shared/verification_req_67890.json

# PEU processes same request again
```

**Status**: THEORETICAL — Not reproduced (would require PEU running)

### 7.3 Partial Write (Theoretical)

```bash
# Simulate slow write
dd if=/dev/zero of=shared/verification_req_slow.json bs=1 count=1000000 oflag=sync &
# Kill mid-write, PEU reads partial file
```

**Status**: THEORETICAL — Not reproduced (would require PEU running)

---

## 8. RECOMMENDED CORRECTIVE DIRECTIONS

| Priority | Fix | Effort |
|----------|-----|--------|
| P0 | Atomic writes (temp file + rename) | Low |
| P0 | Symlink/path traversal validation (`canonical()`, prefix check) | Low |
| P0 | Request IDs (UUID v4) + PEU-side deduplication | Medium |
| P0 | HMAC-SHA256 on requests/responses | Medium |
| P0 | Replay protection (nonce store with TTL) | Medium |
| P1 | File locking (`flock`/`fcntl`) | Low |
| P1 | Request TTL + cleanup daemon | Low |
| P1 | Payload size limits | Low |
| P1 | Crash recovery (reconcile on startup) | Medium |

---

## 9. EVIDENCE TRACEABILITY

| Finding | File | Function | Lines | Reproduction |
|---------|------|----------|-------|--------------|
| C-001 | peu_bridge.cpp | request_verification/request_recovery | 180-220 | Not attempted |
| C-002 | peu_bridge.cpp | request_verification/request_recovery | 180-220 | Not attempted |
| C-003 | peu_bridge.cpp | request_verification/request_recovery | 180-220 | Not attempted |
| C-004 | peu_bridge.cpp | request_verification/request_recovery | 180-220 | Not attempted |
| C-005 | peu_bridge.cpp | request_verification/request_recovery | 180-220 | Not attempted |
| C-006 | peu_bridge.cpp | (all methods) | 180-220 | Not attempted |
| C-007 | peu_bridge.cpp | request_verification/request_recovery | 180-220 | Not attempted |
| C-008 | peu_bridge.cpp | (all methods) | 180-220 | Not attempted |
| C-009 | peu_bridge.cpp | request_verification/request_recovery | 180-220 | Not attempted |
| C-010 | peu_bridge.cpp | (all methods) | 180-220 | Not attempted |

---

**Authority**: Founder — Sole Final Decision-Maker  
**Classification**: FOUNDER-AUTHORIZED INVESTIGATION  
**Document ID**: D5-WP6-C_BRIDGE_SECURITY_AUDIT.md
