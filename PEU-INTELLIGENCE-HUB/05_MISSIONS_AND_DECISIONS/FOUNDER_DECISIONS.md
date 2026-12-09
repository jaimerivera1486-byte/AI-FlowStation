# FOUNDER_DECISIONS.md

## Founder Decisions Register

**Mission**: AF-INTEL-HUB-001  
**Repository**: AI-FlowStation  
**Branch**: rebuild/peu-evidence-baseline (e660777)  
**Date**: 2026-12-08  

---

## Founder Decisions Register

| Decision ID | Subject | Decision | Date | Authority | Status |
|-------------|---------|----------|------|-----------|--------|
| FD-ARCH-001 | Bridge atomic writes | REQUIRED | 2026-12-08 | Founder | PENDING |
| FD-ARCH-002 | Bridge symlink/path validation | REQUIRED | 2026-12-08 | Founder | PENDING |
| FD-ARCH-003 | Request ID/deduplication | REQUIRED | 2026-12-08 | Founder | PENDING |
| FD-ARCH-004 | Bridge HMAC on requests/responses | REQUIRED | 2026-12-08 | Founder | PENDING |
| FD-ARCH-005 | Bridge request TTL/cleanup | REQUIRED | 2026-12-08 | Founder | PENDING |
| FD-ARCH-006 | Bridge symlink/path validation | REQUIRED | 2026-12-08 | Founder | PENDING |
| FD-SEC-001 | Bridge file locking | REQUIRED | 2026-12-08 | Founder | PENDING |
| FD-SEC-002 | Request size limits/timeouts | REQUIRED | 2026-12-08 | Founder | PENDING |
| FD-TEST-001 | W3 unit test suite creation | REQUIRED | 2026-12-08 | Founder | PENDING |
| FD-TEST-002 | Invariant test CI integration | REQUIRED | 2026-12-08 | Founder | PENDING |
| FD-TEST-003 | Failure reproduction tests | REQUIRED | 2026-12-08 | Founder | PENDING |
| FD-INT-001 | Bridge design review for P0 fixes | REQUIRED | 2026-12-08 | Founder | PENDING |

---

## Decision Details

### FD-ARCH-001: Bridge Atomic Writes
**Decision Required**: Approve atomic write implementation (temp file + rename) for bridge request files
**Rationale**: Prevents partial write reads by PEU (P0 security gap C-005)
**Affected Files**: `src/flowstation/peu_bridge/peu_bridge.cpp`
**Dependencies**: None
**Test Requirement**: Integration test with crash simulation

### FD-ARCH-002: Bridge Symlink/Path Validation
**Decision Required**: Approve symlink/path traversal protection for `shared/` directory
**Rationale**: Prevent path traversal attacks (P0 security gap C-007)
**Affected Files**: `src/flowstation/peu_bridge/peu_bridge.cpp`
**Dependencies**: FD-ARCH-001 (atomic writes)

### FD-ARCH-003: Request ID/Deduplication
**Decision Required**: Approve UUID v4 request IDs + PEU-side deduplication
**Rationale**: Prevent replay attacks (P0 security gap C-003)
**Affected Files**: `src/flowstation/peu_bridge/peu_bridge.cpp`, PEU request handlers
**Dependencies**: FD-ARCH-001 (atomic writes)

### FD-ARCH-004: Bridge HMAC Authentication
**Decision Required**: Approve HMAC-SHA256 on all bridge requests/responses
**Rationale**: Message integrity and authentication (P0 security gap C-002)
**Affected Files**: `src/flowstation/peu_bridge/peu_bridge.cpp`, PEU request handlers
**Dependencies**: FD-ARCH-001, FD-ARCH-003

### FD-ARCH-005: Bridge Request TTL/Cleanup
**Decision Required**: Approve TTL and cleanup daemon for `*_req_*.json` files
**Rationale**: Prevent unbounded file accumulation (P0 security gap C-004)
**Affected Files**: `src/flowstation/peu_bridge/peu_bridge.cpp`, new cleanup daemon
**Dependencies**: FD-ARCH-001, FD-ARCH-003

### FD-SEC-001: Bridge File Locking
**Decision Required**: Approve `flock`/`fcntl` locking for `shared/` file operations
**Rationale**: Prevent concurrent write corruption (P0 security gap C-006)
**Affected Files**: `src/flowstation/peu_bridge/peu_bridge.cpp`
**Dependencies**: FD-ARCH-001

### FD-SEC-002: Request Size Limits & Timeouts
**Decision Required**: Approve max payload size (64KB) and I/O timeouts
**Rationale**: Prevent DoS via oversized payloads (P1 security gap C-009)
**Affected Files**: `src/flowstation/peu_bridge/peu_bridge.cpp`
**Dependencies**: FD-ARCH-001

### FD-TEST-001: W3 Unit Test Suite Creation
**Decision Required**: Authorize creation of 6 dedicated unit test files for W3 modules
**Rationale**: 0% test coverage for 6 W3 modules (critical gap)
**Affected Files**: 6 new test files in `src/peu/tests/`
**Dependencies**: None (can start immediately)

### FD-TEST-002: Invariant Test CI Integration
**Decision Required**: Authorize integration of 10 invariant tests (TEST-01 to TEST-10) into CI
**Rationale**: Invariant tests exist in framework but not in CI (P0 gap)
**Affected Files**: `src/peu/tests/CMakeLists.txt`, new `test_synthetic_failure.cpp`
**Dependencies**: FD-TEST-001

### FD-TEST-003: Failure Reproduction Test Suite
**Decision Required**: Authorize creation of 34 failure reproduction test cases
**Rationale**: 34 missing test cases for crash, disconnect, replay, concurrency (critical gap)
**Affected Files**: New test files in `src/peu/tests/`
**Dependencies**: FD-TEST-001, FD-TEST-002

### FD-INT-001: Bridge Design Review for P0 Fixes
**Decision Required**: Approve bridge design review before P0 fix implementation
**Rationale**: Ensure architectural coherence of P0 fixes
**Affected Files**: `src/flowstation/peu_bridge/` (all files)
**Dependencies**: FD-ARCH-001 through FD-SEC-002

---

## Decision Authority

All decisions require **Founder explicit authorization**. No decision can be implemented without explicit Founder approval recorded in this register.

**Authority**: Founder — Sole Final Decision-Maker  
**Classification**: FOUNDER-AUTHORIZED DOCUMENTATION  
**Document ID**: FOUNDER_DECISIONS.md