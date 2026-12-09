# W4_P1_002_W3_CAH_TEST_AND_ACCEPTANCE_PLAN.md
## Central Arbitrator Hub — Test & Acceptance Plan

**Mission**: W4-P1-002-W3-CAH-RECON — Central Arbitrator Hub Reconnaissance & Correction  
**Document ID**: W4-P1-002-W3-CAH-TEST-001  
**Classification**: Founder-Authorized Read-Only Reconnaissance  
**Authority**: Founder — Sole Final Architectural Decision-Maker  
**Date**: 2026-12-06  
**Status**: PROPOSED — Gate B Correction Artifact  
**Classification**: FOUNDER EYES ONLY

---

## 1. TEST PLAN PURPOSE

This document defines the test and acceptance criteria for all CAH components. Every test must pass before any CAH component can be considered integration-ready.

---

## 2. TEST CATEGORIES

| Category | Priority | Phase |
|----------|----------|-------|
| Unit Tests | CRITICAL | Phase 1 |
| Integration Tests | CRITICAL | Phase 2 |
| Contract Tests | CRITICAL | Phase 2 |
| Failure Injection Tests | CRITICAL | Phase 3 |
| Chaos Tests | HIGH | Phase 4 |
| Security Tests | CRITICAL | Phase 5 |
| Performance Tests | MEDIUM | Phase 5 |

---

## 3. BLOCKER VALIDATION TESTS

Each blocker must have corresponding test(s) that verify the fix:

### BLOCKER-001: TokenEngine PLACEHOLDER

| Test ID | Test Case | Expected Result |
|---------|-----------|-----------------|
| BZ-001-01 | `SOVEREIGN_MASTER_KEY` env var missing | Daemon fails to start |
| BZ-001-02 | `SOVEREIGN_MASTER_KEY` env var present | Daemon starts successfully |
| BZ-001-03 | `SOVEREIGN_TEST_MODE=1` | Daemon still requires HMAC validation |
| BZ-001-04 | TokenEngine with placeholder key | Token validation fails |

### BLOCKER-002: ERMBridge FAIL-OPEN

| Test ID | Test Case | Expected Result |
|---------|-----------|-----------------|
| BZ-002-01 | Python ERM unreachable | `score: 0.0, passed: false` |
| BZ-002-02 | Python ERM returns error | `score: 0.0, passed: false` |
| BZ-002-03 | Python ERM returns valid score | Score passed through correctly |
| BZ-002-04 | ERM connection timeout | `passed: false` |

### BLOCKER-003: JudgeBridge Wiring

| Test ID | Test Case | Expected Result |
|---------|-----------|-----------------|
| BZ-003-01 | JudgeBridge instantiated in daemon | `judge_bridge` object exists |
| BZ-003-02 | JudgeBridge called in daemon loop | `judge_bridge.request_ruling()` called |
| BZ-003-03 | JudgeBridge response handling | Response processed correctly |

### BLOCKER-004: AuthFlow Callbacks

| Test ID | Test Case | Expected Result |
|---------|-----------|-----------------|
| BZ-004-01 | Callbacks registered for Room 1 | `room1_callback` registered |
| BZ-004-02 | Callbacks registered for Room 3 | `room3_callback` registered |
| BZ-004-03 | Callbacks registered for Room 4 | `room4_callback` registered |
| BZ-004-04 | Callbacks registered for Room 5 | `room5_callback` registered |
| BZ-004-05 | 3FA flow completes end-to-end | DRAFT → PENDING_AUTH → ACTIVE |

### BLOCKER-005: LawGic Boolean 3FA

| Test ID | Test Case | Expected Result |
|---------|-----------|-----------------|
| BZ-005-01 | `validate_3fa()` with all factors false | Returns `false` |
| BZ-005-02 | `validate_3fa()` with all factors true | Returns `true` |
| BZ-005-03 | `validate_3fa()` with some factors false | Returns `false` |
| BZ-005-04 | `validate_3fa()` with HMAC-verified tokens | Returns `true` |

### BLOCKER-006: LawGic GL Signature

| Test ID | Test Case | Expected Result |
|---------|-----------|-----------------|
| BZ-006-01 | `issue_green_light()` with valid warrant | Returns `GreenLightId` + signature |
| BZ-006-02 | `issue_green_light()` with empty warrant | Returns `DENIED` |
| BZ-006-03 | `validate_green_light()` with valid signature | Returns `true` |
| BZ-006-04 | `validate_green_light()` with forged signature | Returns `false` |

### BLOCKER-007: GreenLightTrigger War Mode

| Test ID | Test Case | Expected Result |
|---------|-----------|-----------------|
| BZ-007-01 | `war_mode=true` with valid GL | Executes (enhanced mode) |
| BZ-007-02 | `war_mode=true` with invalid GL | Rejected (no bypass) |
| BZ-007-03 | `war_mode=false` with valid GL | Executes |
| BZ-007-04 | `war_mode=false` with invalid GL | Rejected |

### BLOCKER-008: Python Judge TEST_MODE

| Test ID | Test Case | Expected Result |
|---------|-----------|-----------------|
| BZ-008-01 | `SOVEREIGN_TEST_MODE=1` | HMAC validation still required |
| BZ-008-02 | `SOVEREIGN_TEST_MODE=0` | HMAC validation required |
| BZ-008-03 | No `SOVEREIGN_TEST_MODE` env var | HMAC validation required |

### BLOCKER-009: Python Judge Hardcoded Key

| Test ID | Test Case | Expected Result |
|---------|-----------|-----------------|
| BZ-009-01 | `SECRET_KEY` env var missing | Judge server fails to start |
| BZ-009-02 | `SECRET_KEY` env var present | Judge server starts successfully |
| BZ-009-03 | `SECRET_KEY` empty string | Judge server fails to start |

### BLOCKER-010: Python Socket Permissions

| Test ID | Test Case | Expected Result |
|---------|-----------|-----------------|
| BZ-010-01 | Judge socket permissions | `0600` |
| BZ-010-02 | ERM socket permissions | `0600` |

### BLOCKER-011: D3 ExecutorNode XOR

| Test ID | Test Case | Expected Result |
|---------|-----------|-----------------|
| BZ-011-01 | `validate_proof_signature()` with XOR | Rejected |
| BZ-011-02 | `validate_proof_signature()` with HMAC-SHA256 | Accepted |
| BZ-011-03 | `verify_proof_signature()` with tampered proof | `REJECTED_NO_PROOF` |

### BLOCKER-012: D3 CrossoverNode Timing

| Test ID | Test Case | Expected Result |
|---------|-----------|-----------------|
| BZ-012-01 | `validate_tank_token()` with HMAC-SHA256 | Accepted |
| BZ-012-02 | `validate_tank_token()` with XOR | Rejected |
| BZ-012-03 | Timestamp delta > 1000ms | Rejected |

### BLOCKER-013: D4 ERM Stub

| Test ID | Test Case | Expected Result |
|---------|-----------|-----------------|
| BZ-013-01 | `erm_stub.hpp` removed | File does not exist |
| BZ-013-02 | Real ERM wired to Censor | Censor uses real ERM responses |

### BLOCKER-014: D4 Censor ERM Wiring

| Test ID | Test Case | Expected Result |
|---------|-----------|-----------------|
| BZ-014-01 | Censor with real ERM | Uses real `has_warrant()` |
| BZ-014-02 | Censor with ERM down | Returns `DENIED` |

### BLOCKER-015: D5 PEU Adapter

| Test ID | Test Case | Expected Result |
|---------|-----------|-----------------|
| BZ-015-01 | PEU Adapter connects to D1 LawGic | `issue_warrant()` succeeds |
| BZ-015-02 | PEU Adapter connects to D1 ERMBridge | `score_evidence()` succeeds |
| BZ-015-03 | PEU Adapter connects to D1 JudgeBridge | `request_ruling()` succeeds |

### BLOCKER-016: D5 Triage Adapter

| Test ID | Test Case | Expected Result |
|---------|-----------|-----------------|
| BZ-016-01 | Triage Adapter connects to D3 MonitusProofEngine | `generate_vector_a()` succeeds |
| BZ-016-02 | Triage Adapter connects to D3 ExecutorNode | `execute_order_bound()` succeeds |

### BLOCKER-017: D5 FC_FLOW Adapter

| Test ID | Test Case | Expected Result |
|---------|-----------|-----------------|
| BZ-017-01 | FC_FLOW Adapter connects to D4 Censor | `censor()` succeeds |
| BZ-017-02 | FC_FLOW Adapter connects to D4 CrossBolt | `validate()` succeeds |

---

## 4. INTEGRATION TEST SCENARIOS

### IT-001: Complete Authorization Flow

```
Scenario: Authorized enforcement execution
Given: Valid authorization request with valid 3FA tokens
When: Request submitted to CAH
Then: LawGic validates 3FA → issues Warrant → issues Green Light
And: ERM scores evidence ≥ 0.75
And: Buzzkill executes enforcement
Then: Zap executed successfully
And: Audit log records complete chain
```

### IT-002: Denied Authorization Flow

```
Scenario: Denied authorization
Given: Request with insufficient evidence (score < 0.75)
When: Request submitted to CAH
Then: LawGic denies Green Light
Then: Buzzkill does not execute
And: Audit log records denial
```

### IT-003: Operator Approval Flow

```
Scenario: Operator approval required
Given: Request requiring Operator approval
When: Request submitted to CAH
Then: State = PENDING_OPERATOR
And: Operator approves
Then: State = READY_FOR_DISPATCH
And: Dispatch proceeds
```

### IT-004: Emergency Halt Flow

```
Scenario: Emergency halt during execution
Given: Active execution
When: Operator invokes emergency_halt()
Then: Execution halted immediately
And: Force Secure halts all operations
And: Audit log records emergency halt
```

### IT-005: Authorization Revocation Flow

```
Scenario: Authorization revocation during execution
Given: Active execution with valid authorization
When: Operator revokes authorization
Then: All active executions for that authorization halted
And: Future executions denied
And: Audit log records revocation
```

### IT-006: Replay Attack Detection

```
Scenario: Replay attack detection
Given: Valid ZapRequest with nonce N
When: Same request with same nonce N submitted again
Then: Second request rejected
And: Audit log records replay attempt
```

### IT-007: Fail-Closed Scenarios

```
Scenario: LawGic unavailable
Given: LawGic service down
When: Authorization request submitted
Then: Request FAIL_CLOSED (DENIED)

Scenario: ERMBridge unavailable
Given: Python ERM unreachable
When: Evidence scoring requested
Then: Score = 0.0, passed = false
And: Authorization denied

Scenario: JudgeBridge unavailable
Given: Python Judge unreachable
When: 3FA validation requested
Then: 3FA denied
And: Authorization denied
```

---

## 5. ACCEPTANCE CRITERIA

| Criterion | Threshold | Measurement |
|-----------|-----------|-------------|
| All blocker validation tests pass | 100% | All blocker tests pass |
| All integration tests pass | 100% | All integration scenarios pass |
| All contract tests pass | 100% | All adapter contract tests pass |
| All failure injection tests pass | 100% | All failure scenarios handled correctly |
| No false positives | 0% | No valid actions denied |
| No false negatives | 0% | No invalid actions allowed |
| Execution latency | < 5ms | Measured per enforcement action |
| Key rotation time | < 1 second | Measured per rotation |
| Nonce store capacity | ≥ 8,192 | Measured per shard |
| Audit trail completeness | 100% | Every action logged |

---

## 6. TEST EXECUTION ORDER

| Phase | Tests | Dependencies |
|-------|-------|--------------|
| Phase 1 | Unit tests for each blocker fix | Blocker fix complete |
| Phase 2 | Integration tests for each adapter | Adapter implemented |
| Phase 3 | Contract tests for each interface | Interface implemented |
| Phase 4 | Failure injection tests | All components integrated |
| Phase 5 | Security tests | All components integrated |

---

## 7. TEST ENVIRONMENT

| Component | Requirement |
|-----------|-------------|
| OS | Linux (same as production) |
| Kernel | Same version as production |
| OpenSSL | 3.0+ (EVP_MAC API) |
| CPU | Same architecture as production (aarch64) |
| Memory | Same RAM as production |
| Network | Isolated test network |
| Storage | SSD, same filesystem |
| Clock | NTP synchronized |

---

## 8. TEST RESULT DELIVERABLES

| Deliverable | Format | Storage |
|-------------|--------|---------|
| Test execution log | JSON | `/var/log/cah/tests/` |
| Console output | Raw stdout/stderr | `/var/log/cah/tests/` |
| Timing data | CSV | `/var/log/cah/tests/` |
| Memory profiles | Valgrind/ASan output | `/var/log/cah/tests/` |
| Core dumps (on crash) | Compressed core | `/var/log/cah/crashes/` |

---

## 9. TEST EXECUTION ORDER

1. Run all blocker validation tests (BZ-001-01 through BZ-017-02)
2. Run all integration test scenarios (IT-001 through IT-007)
3. Run all contract tests for each adapter
4. Run failure injection tests
5. Run security tests
6. Run performance tests

---

## 10. PASS/FAIL CRITERIA

| Criterion | Threshold |
|-----------|-----------|
| All blocker validation tests | 100% pass |
| All integration tests | 100% pass |
| All contract tests | 100% pass |
| All failure injection tests | 100% pass |
| Zero false positives | 0% |
| Zero false negatives | 0% |

**Any failure in any test category blocks CAH production readiness.**

---

**Document Complete**: W4_P1_002_W3_CAH_TEST_AND_ACCEPTANCE_PLAN.md  
**Classification**: FOUNDER EYES ONLY  
**Status**: PROPOSED — Gate B Correction Artifact  
**Authority**: Founder — Sole Final Decision-Maker