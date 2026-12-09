# PENDING_ITEMS.md

## Pending Items Register

**Mission**: AF-INTEL-HUB-001  
**Repository**: AI-FlowStation  
**Branch**: rebuild/peu-evidence-baseline (e660777)  
**Date**: 2026-12-08  

---

## Pending Authorization Items

| Item ID | Description | Required Auth | Status | Blocking |
|---------|-------------|---------------|--------|----------|
| PEND-001 | Bridge atomic writes | FD-ARCH-001 | PENDING | P0 security |
| PEND-002 | Bridge symlink/path validation | FD-ARCH-002 | PENDING | P0 security |
| PEND-003 | Request ID/deduplication | FD-ARCH-003 | PENDING | P0 security |
| PEND-004 | Bridge HMAC authentication | FD-ARCH-004 | PENDING | P0 security |
| PEND-005 | Bridge request TTL/cleanup | FD-ARCH-005 | PENDING | P0 security |
| PEND-006 | Bridge file locking | FD-SEC-001 | PENDING | P0 security |
| PEND-007 | Request size limits/timeouts | FD-SEC-002 | PENDING | P1 security |
| PEND-008 | W3 unit test suite (6 modules) | FD-TEST-001 | PENDING | P1 verification |
| PEND-009 | Invariant tests CI integration | FD-TEST-002 | PENDING | P0 verification |
| PEND-009 | Failure reproduction tests (34) | FD-TEST-003 | PENDING | P1 verification |
| PEND-010 | Bridge design review | FD-INT-001 | PENDING | P0 integration |

---

## Pending Implementation Items

### P0 — Critical (Block Production)

| Item | Description | Effort | Dependencies |
|------|-------------|--------|--------------|
| Bridge atomic writes | Temp file + rename for `*_req_*.json` | Low | FD-ARCH-001 |
| Bridge symlink/path validation | `canonical()` + prefix check | Low | FD-ARCH-002 |
| Request UUID + deduplication | UUID v4 + PEU dedup store | Medium | FD-ARCH-003 |
| Bridge HMAC-SHA256 auth | Request/response HMAC | Low | FD-ARCH-004 |
| Bridge request TTL/cleanup | TTL + cleanup daemon | Low | FD-ARCH-005 |
| Bridge file locking | `flock`/`fcntl` on `shared/` | Low | FD-SEC-001 |
| Request size limits | 64KB max payload | Low | FD-SEC-002 |
| Request timeouts | I/O timeouts (5s) | Low | FD-SEC-002 |

### P1 — High Priority

| Item | Description | Effort | Dependencies |
|------|-------------|--------|--------------|
| Bridge cache staleness | Reduce TTL or force_refresh | Low | Bridge fixes |
| Payload size limits | 64KB max | Low | Bridge fixes |
| I/O timeouts | 5s default timeout | Low | Bridge fixes |
| Symlink validation | `canonical()` check | Low | Bridge fixes |
| Request deduplication | UUID + PEU dedup store | Medium | Bridge fixes |
| Request cleanup daemon | TTL cleanup daemon | Low | Bridge fixes |
| File locking | `flock`/`fcntl` | Low | Bridge fixes |
| Crash recovery | Crash reconciliation on startup | Medium | Bridge fixes |
| Audit HMAC | HMAC-SHA256 on audit.log | Low | Bridge fixes |
| Python bridge parity | Apply C++ fixes to Python | Low | Bridge fixes |

### P2 — Verification & Testing

| Item | Description | Effort | Dependencies |
|------|-------------|--------|--------------|
| 6 W3 unit test files | Dedicated tests for A-F targets | High | FD-TEST-001 |
| Invariant tests CI | TEST-01 to TEST-10 in CI | Medium | FD-TEST-002 |
| Crash recovery tests | 3 test cases | Medium | FD-TEST-003 |
| Disconnect/reconnect tests | 4 test cases | Medium | FD-TEST-003 |
| Concurrent request tests | 3 test cases | Medium | FD-TEST-003 |
| Replay attack tests | 3 test cases | Medium | Bridge fixes |
| Tecuani local ops | Implement 6 local capabilities | High | FD-TEST-001, FD-INT-001 |

---

## Pending Evidence Collection

| Evidence Gap | Required For | Status |
|--------------|--------------|--------|
| Crash recovery test evidence | SG-018 | MISSING |
| Disconnect/reconnect test evidence | SG-012 | MISSING |
| Replay attack reproduction | SG-003, SG-013 | MISSING |
| Partial write test evidence | SG-005 | MISSING |
| Audit HMAC verification | SG-008b, SG-013b | MISSING |
| Concurrent request stress test | SG-006, SG-014 | MISSING |
| Bridge atomic write verification | SG-005 | MISSING |
| Symlink attack test | SG-007, SG-012 | MISSING |
| Request size limit test | SG-009, SG-011 | MISSING |
| Invariant test CI integration | FD-TEST-002 | MISSING |

---

## Founder Decisions Pending

| Decision ID | Subject | Required By | Impact |
|-------------|---------|-------------|--------|
| FD-ARCH-001 | Bridge atomic writes | Phase 1 | P0 security |
| FD-ARCH-002 | Bridge symlink validation | Phase 1 | P0 security |
| FD-ARCH-003 | Request ID/deduplication | Phase 1 | P0 security |
| FD-ARCH-004 | Bridge HMAC auth | Phase 1 | P0 security |
| FD-ARCH-005 | Bridge request TTL/cleanup | Phase 1 | P0 security |
| FD-SEC-001 | Bridge file locking | Phase 1 | P0 security |
| FD-SEC-002 | Request limits/timeouts | Phase 1 | P0 security |
| FD-TEST-001 | W3 unit test suite | Phase 2 | P1 verification |
| FD-TEST-002 | Invariant test CI | Phase 1 | P0 verification |
| FD-TEST-003 | Failure reproduction tests | Phase 2 | P1 verification |
| FD-INT-001 | Bridge design review | Phase 1 | P0 integration |

---

## Blocking Dependencies

```mermaid
graph TD
    FD-ARCH-001[Atomic Writes] --> FD-ARCH-003[Request IDs]
    FD-ARCH-001 --> FD-SEC-001[File Locking]
    FD-ARCH-001 --> FD-ARCH-004[HMAC Auth]
    FD-ARCH-001 --> FD-ARCH-005[TTL/Cleanup]
    FD-ARCH-001 --> FD-SEC-002[Size Limits]
    FD-ARCH-001 --> FD-ARCH-002[Symlink Protection]
    FD-ARCH-003 --> FD-ARCH-004[HMAC on Requests]
    FD-ARCH-003 --> FD-ARCH-005[TTL/Cleanup]
    FD-ARCH-003 --> SG-013[Dedup]
    FD-ARCH-004 --> SG-002[Integrity]
    FD-ARCH-004 --> SG-008b[Audit HMAC]
    FD-ARCH-005 --> SG-004[Cleanup]
    FD-SEC-001 --> SG-006[Concurrency]
    FD-SEC-002 --> SG-009[DoS Protection]
    FD-ARCH-002 --> SG-007[Symlink]
    FD-ARCH-002 --> SG-012[Path Validation]
    FD-ARCH-005 --> SG-013b[Cleanup Daemon]
    FD-INT-001 --> All P0 Fixes
    FD-TEST-001 --> SG-016[W3 Unit Tests]
    FD-TEST-002 --> SG-017[Invariant CI]
    FD-TEST-003 --> SG-018[Crash Tests]
    FD-TEST-003 --> SG-012[Disconnect Tests]
    FD-TEST-003 --> SG-013[Concurrency]
    FD-TEST-001 --> SG-014[Tecuani Ops]
    FD-INT-001 --> SG-014[Tecuani Ops]
```

---

## Blocked Items

| Item | Blocked By | Unblocked By |
|------|------------|--------------|
| Bridge HMAC auth | FD-ARCH-001, FD-ARCH-003 | Founder approval |
| Request dedup | FD-ARCH-001, FD-ARCH-003 | Founder approval |
| Request TTL/cleanup | FD-ARCH-001, FD-ARCH-003 | Founder approval |
| File locking | FD-ARCH-001 | Founder approval |
| Payload limits | FD-ARCH-001 | Founder approval |
| Invariant CI | FD-TEST-002 | Founder approval |
| W3 unit tests | FD-TEST-001 | Founder approval |
| Failure reproduction | FD-TEST-003 | Founder approval |
| Bridge design review | FD-INT-001 | Founder approval |

---

**Last Updated**: 2026-12-08  
**HEAD**: e660777  
**Branch**: rebuild/peu-evidence-baseline