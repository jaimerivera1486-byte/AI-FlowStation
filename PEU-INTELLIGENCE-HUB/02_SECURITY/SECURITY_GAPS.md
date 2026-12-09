# SECURITY_GAPS.md

## Security Gaps — Remediation Status

**Mission**: AF-INTELLIGENCE-HUB-001  
**Repository**: AI-FlowStation  
**Branch**: rebuild/peu-evidence-baseline (e660777)  
**Date**: 2026-12-08  

---

## Gap Classification

| Status | Count | Description |
|--------|-------|-------------|
| **OPEN** | 14 | Not yet addressed |
| **IN PROGRESS** | 0 | Under implementation |
| **VERIFIED FIXED** | 6 | From WP5 corrective changes |
| **DEFERRED** | 0 | Deferred to later phase |

---

## Gap Register

### P0 — Critical (Block Production)

| Gap ID | Title | Component | Status | Remediation |
|--------|-------|-----------|--------|-------------|
| SG-001 | No request authentication | Bridge | OPEN | Add HMAC-SHA256 auth |
| SG-002 | No message integrity | Bridge | OPEN | Add HMAC-SHA256 on requests/responses |
| SG-003 | No replay protection | Bridge | OPEN | Add UUID + PEU deduplication |
| SG-004 | No request TTL/cleanup | Bridge | OPEN | Add TTL + cleanup daemon |
| SG-005 | Non-atomic writes | Bridge | OPEN | Atomic write (temp + rename) |
| SG-006 | No file locking | Bridge | OPEN | Add `flock`/`fcntl` |
| SG-007 | No symlink/path protection | Bridge | OPEN | Add `canonical()` validation |
| SG-008 | No process identity | Bridge | OPEN | Add PID/UID verification |
| SG-008b | No audit HMAC | Bridge (audit) | OPEN | Add HMAC-SHA256 to audit |
| SG-009 | No payload size limits | Bridge | OPEN | Add max payload (64KB) |

### P1 — High Priority

| Gap ID | Title | Component | Status | Remediation |
|--------|-------|-----------|--------|-------------|
| SG-010 | Bridge cache staleness | Bridge | OPEN | Reduce TTL or force_refresh |
| SG-011 | No payload size limits | Bridge | OPEN | Add max payload (64KB) |
| SG-011b | No I/O timeouts | Bridge | OPEN | Add I/O timeouts |
| SG-012 | No symlink validation | Bridge | OPEN | Add `canonical()` check |
| SG-013 | No request deduplication | Bridge | OPEN | Add UUID + dedup |
| SG-013b | No request cleanup | Bridge | OPEN | Add TTL cleanup daemon |
| SG-014 | No file locking | Bridge | OPEN | Add `flock`/`fcntl` |
| SG-015 | No crash recovery | Bridge | OPEN | Add crash reconciliation |
| SG-013c | No audit HMAC | Bridge (audit) | OPEN | Add HMAC to audit |
| SG-015 | Python bridge parity | Python Bridge | OPEN | Apply C++ fixes to Python |

### P2 — Medium Priority

| Gap ID | Title | Component | Status | Remediation |
|--------|-------|-----------|--------|-------------|
| SG-016 | W3 unit tests (6 modules) | W3 Modules | OPEN | Add 6 test files |
| SG-017 | Invariant tests in CI | Test Suite | OPEN | Add TEST-01 to TEST-10 |
| SG-018 | Crash recovery tests | Test Suite | OPEN | Add crash recovery tests |
| SG-012 | Disconnect/reconnect tests | Test Suite | OPEN | Add disconnect tests |
| SG-013 | Concurrent request tests | Test Suite | OPEN | Add concurrency tests |
| SG-014 | Tecuani local ops | Tecuani | OPEN | Implement local ops |

---

## Remediation Priority Matrix

| Phase | Findings | Target | Dependencies |
|-------|----------|--------|--------------|
| **Phase 1** (Immediate) | SG-001 to SG-009 | Before production | FD-ARCH-001 to FD-ARCH-004, FD-SEC-001 |
| **Phase 2** (Next Sprint) | SG-010 to SG-020 | Next sprint | FD-SEC-001, FD-TEST-001 |
| **Phase 3** (Next Quarter) | SG-016 to SG-014 | Next quarter | FD-TEST-001, FD-TEST-002, FD-TEST-003 |

---

## Verification Requirements per Gap

| Gap | Verification Method |
|-----|---------------------|
| SG-001 | Unit test: unauthorized request rejected |
| SG-002 | Unit test: tampered request rejected |
| SG-003 | Unit test: replayed request rejected |
| SG-004 | Integration test: TTL cleanup works |
| SG-005 | Integration test: atomic write under crash |
| SG-006 | Stress test: concurrent writes no corruption |
| SG-007 | Unit test: symlink attack rejected |
| SG-008 | Unit test: unauthorized process rejected |
| SG-008b | Unit test: audit tampering detected |
| SG-009 | Stress test: oversized payload rejected |
| SG-010 | Integration test: stale cache detected |
| SG-011 | Stress test: oversized payload rejected |
| SG-011b | Integration test: I/O timeout works |
| SG-012 | Unit test: symlink attack rejected |
| SG-013 | Integration test: replay rejected |
| SG-013b | Integration test: cleanup works |
| SG-014 | Stress test: concurrent access safe |
| SG-015 | Integration test: crash recovery works |
| SG-013b | Unit test: audit tampering detected |
| SG-015 | Integration test: Python/C++ parity |
| SG-016 | Unit tests: 6/6 modules covered |
| SG-017 | CI integration: 10/10 invariants pass |
| SG-018 | Integration test: crash recovery |
| SG-012 | Integration test: disconnect/reconnect |
| SG-013 | Stress test: concurrent requests |
| SG-014 | Integration test: disconnect survival |

---

## Remediation Dependencies

```
Phase 1 (P0 Bridge Security)
├── SG-001: Request Authentication
├── SG-002: Message Integrity (HMAC)
├── SG-003: Replay Protection (UUID + Dedup)
├── SG-004: Request TTL/Cleanup
├── SG-005: Atomic Writes (Temp+Rename)
├── SG-006: File Locking (flock)
├── SG-007: Symlink/Path Validation
├── SG-008: Process Identity (PID/UID)
├── SG-008b: Audit HMAC
└── SG-009: Payload Size Limits

Phase 2 (P1 Bridge Robustness)
├── SG-010: Cache TTL Reduction
├── SG-011: Payload Size Limits
├── SG-011b: I/O Timeouts
├── SG-012: Symlink Validation
├── SG-013: Request Deduplication
├── SG-013b: Request Cleanup Daemon
├── SG-014: File Locking
├── SG-015: Crash Recovery
├── SG-013b: Audit HMAC
└── SG-015: Python Bridge Parity

Phase 3 (P1/P2 Verification)
├── SG-016: W3 Unit Tests (6 modules)
├── SG-017: Invariant Tests CI
├── SG-018: Crash Recovery Tests
├── SG-012: Disconnect/Reconnect Tests
├── SG-013: Concurrent Request Tests
└── SG-014: Tecuani Local Ops
```

---

## Verification Gates

| Gate | Criteria | Status |
|------|----------|--------|
| **Gate 1: P0 Bridge Security** | All SG-001 to SG-009 implemented + tested | ⏳ PENDING |
| **Gate 2: P1 Bridge Robustness** | All SG-010 to SG-020 implemented + tested | ⏳ PENDING |
| **Gate 3: W3 Verification** | SG-016 to SG-018 complete | ⏳ PENDING |
| **Gate 4: Integration Ready** | All gates passed, Founder review | ⏳ PENDING |

---

## Risk Register

| Risk | Likelihood | Impact | Mitigation |
|------|------------|--------|------------|
| Bridge compromise allows PEU bypass | HIGH | CRITICAL | P0 fixes (SG-001 to SG-009) |
| Replay attack bypasses authorization | HIGH | HIGH | SG-003, SG-013 |
| Audit log tampering undetected | MEDIUM | HIGH | SG-008b, SG-013b |
| Partial write corrupts PEU state | MEDIUM | HIGH | SG-005 |
| Symlink attack escapes sandbox | LOW | HIGH | SG-007, SG-012 |
| Cache staleness allows bypass | MEDIUM | MEDIUM | SG-010 |
| Crash loses request state | MEDIUM | HIGH | SG-015 |
| DoS via oversized requests | LOW | MEDIUM | SG-009, SG-011 |

---

**Last Updated**: 2026-12-08  
**HEAD**: e660777  
**Branch**: rebuild/peu-evidence-baseline