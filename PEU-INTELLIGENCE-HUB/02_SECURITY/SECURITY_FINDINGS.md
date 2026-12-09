# SECURITY_FINDINGS.md

## Consolidated Security Findings Register

**Mission**: AF-INTEL-HUB-001  
**Repository**: AI-FlowStation  
**Branch**: rebuild/peu-evidence-baseline (e660777)  
**Date**: 2026-12-08  

---

## Executive Summary

| Metric | Value |
|--------|-------|
| **Total Findings** | 20 |
| **P0 (Critical)** | 10 |
| **P1 (High)** | 10 |
| **P2 (Medium)** | 0 |
| **Verified Fixes** | 6 (from WP5) |
| **Open** | 14 |

---

## P0 — Critical Findings (Block Production)

| ID | Finding | Component | File:Line | Risk | Status |
|----|---------|-----------|-----------|------|--------|
| C-001 | No request authentication | C++/Python Bridge | `peu_bridge.cpp:180-220` | Any process can submit requests | OPEN |
| C-002 | No message integrity | C++/Python Bridge | `peu_bridge.cpp:180-220` | Requests modifiable in transit | OPEN |
| C-003 | No replay protection | C++/Python Bridge | `peu_bridge.cpp:180-220` | Replay attacks trivial | OPEN |
| C-004 | No request TTL/cleanup | C++/Python Bridge | `peu_bridge.cpp:180-220` | Unbounded file growth | OPEN |
| C-005 | Non-atomic writes | C++/Python Bridge | `peu_bridge.cpp:180-220` | Partial reads by PEU | OPEN |
| C-006 | No file locking | C++/Python Bridge | (all methods) | Concurrent corruption | OPEN |
| C-007 | No symlink/path protection | C++/Python Bridge | `peu_bridge.cpp:180-220` | Path traversal | OPEN |
| C-008 | No process identity | C++/Python Bridge | (all methods) | Impersonation | OPEN |
| C-009 | No payload size limits | C++/Python Bridge | `peu_bridge.cpp:180-220` | DoS via oversized | OPEN |
| C-010 | No crash recovery | C++/Python Bridge | (all methods) | Incomplete requests persist | OPEN |

---

## P1 — High Priority Findings

| ID | Finding | Component | File:Line | Risk | Status |
|----|---------|-----------|-----------|------|--------|
| C-011 | Bridge cache staleness | C++/Python Bridge | `peu_bridge.cpp:40-70` | 2s stale ACTIVE window | OPEN |
| C-012 | No request size limits | C++/Python Bridge | `peu_bridge.cpp:180-220` | DoS via oversized | OPEN |
| C-013 | No request timeouts | C++/Python Bridge | `peu_bridge.cpp:180-220` | Hang risk | OPEN |
| C-014 | No symlink validation | C++/Python Bridge | `peu_bridge.cpp:180-220` | Path traversal | OPEN |
| C-015 | No request deduplication | C++/Python Bridge | `peu_bridge.cpp:180-220` | Replay attacks | OPEN |
| C-016 | No request cleanup | C++/Python Bridge | `peu_bridge.cpp:180-220` | Disk exhaustion | OPEN |
| C-017 | No file locking | C++/Python Bridge | (all methods) | Concurrent corruption | OPEN |
| C-018 | No crash recovery | C++/Python Bridge | (all methods) | Incomplete requests | OPEN |
| C-019 | Audit log no HMAC | Bridge (audit) | `peu_bridge.cpp:100-140` | Tampering undetected | OPEN |
| C-020 | Python bridge parity gaps | Python Bridge | `__init__.py` | Same gaps as C++ | OPEN |

---

## Evidence Sources

| Finding | Source Document | Verification |
|---------|----------------|--------------|
| C-001 to C-010 | `D5-WP6-C_BRIDGE_SECURITY_AUDIT.md` | Source code audit |
| C-011 to C-020 | `D5-WP6-C_BRIDGE_SECURITY_AUDIT.md` | Source code audit |
| Bridge cache | `D5-WP6-C_BRIDGE_SECURITY_AUDIT.md` | Code review |
| Audit log | `D5-WP6-C_BRIDGE_SECURITY_AUDIT.md` | Code review |

---

## Remediation Tracking

| Finding | Fix Description | Effort | Target |
|---------|-----------------|--------|--------|
| C-001 | Add HMAC-SHA256 request authentication | Low | v1.1 |
| C-002 | Add HMAC-SHA256 on requests/responses | Low | v1.1 |
| C-003 | Add UUID v4 request IDs + PEU deduplication | Medium | v1.1 |
| C-004 | Add TTL + cleanup daemon for `*_req_*.json` | Low | v1.1 |
| C-005 | Atomic write via temp file + rename | Low | v1.1 |
| C-006 | Add `flock`/`fcntl` locking | Low | v1.1 |
| C-006 | Add `canonical()` path validation | Low | v1.1 |
| C-008 | Add PID/UID verification | Medium | v1.2 |
| C-009 | Add max payload size (64KB) | Low | v1.1 |
| C-010 | Add crash reconciliation on startup | Medium | v1.2 |
| C-011 | Reduce cache TTL or add force_refresh | Low | v1.1 |
| C-012 | Add max payload size (64KB) | Low | v1.1 |
| C-013 | Add I/O timeouts | Low | v1.1 |
| C-014 | Same as C-007 | Low | v1.1 |
| C-015 | Same as C-003 | Medium | v1.1 |
| C-016 | Add TTL cleanup daemon | Low | v1.1 |
| C-017 | Add `flock`/`fcntl` | Low | v1.1 |
| C-018 | Add crash reconciliation | Medium | v1.2 |
| C-019 | Add HMAC-SHA256 to audit entries | Low | v1.1 |
| C-020 | Apply all C++ fixes to Python | Low | v1.1 |

---

## Remediation Priority

| Phase | Findings | Target |
|-------|----------|--------|
| **Phase 1 (P0)** | C-001 through C-010 | Before production |
| **Phase 2 (P1)** | C-011 through C-020 | Next sprint |
| **Phase 3 (P2)** | Architecture review | Next quarter |

---

## Verification Requirements

Each fix must include:
1. Unit test demonstrating fix
2. Integration test with bridge
2. Security review sign-off
3. Regression test added to CI
4. Documentation updated

---

**Last Updated**: 2026-12-08  
**HEAD**: e660777  
**Branch**: rebuild/peu-evidence-baseline