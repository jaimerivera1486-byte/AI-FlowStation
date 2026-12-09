# W4_P1_002_CAH_RUNTIME_DEMONSTRATION.md
## Central Arbitrator Hub — Runtime Demonstration Plan

**Mission**: W4-P1-002 — Central Arbitrator Hub Implementation
**Document ID**: W4-P1-002-CAH-RUNTIME-DEMO
**Classification**: Founder-Controlled Architecture Implementation
**Authority**: Founder — Sole Final Architectural Decision-Maker
**Date**: 2026-12-04
**Status**: PROPOSED — Demonstration Plan (Execution Pending Phase 4)
**Classification**: FOUNDER EYES ONLY

---

## 1. DEMONSTRATION PURPOSE

Define the **controlled synthetic runtime demonstration** that validates the Central Arbitrator Hub (CAH) end-to-end functionality. This demonstration uses **isolated test identities and simulated assets only** — no live enforcement, no real industrial actuation, no production Tank Token activation, no live honeypot deployment, no real Bounty/Wanted missions.

**Objective**: Demonstrate a complete, synthetic authorization → dispatch → execution → correlation workflow with full evidence trail.

---

## 2. DEMONSTRATION SCOPE

### 2.1 In Scope

| Demonstration | Description |
|---------------|-------------|
| **Demo-01** | Complete Authorization Flow (Request → 3FA → LawGic → GL → Dispatch → Result) |
| **Demo-02** | Denied Authorization (Request → 3FA → LawGic DENIED) |
| **Demo-03** | Operator Approval Required (Request → Operator APPROVED → Dispatch) |
| **Demo-04** | Operator Denial (Request → Operator DENIED) |
| **Demo-05** | Emergency Halt (Dispatch → Operator HALT → Execution cancelled) |
| **Demo-06** | Authorization Revocation (Active auth → Revoke → Future dispatches blocked) |
| **Demo-07** | Failed-Closed: LawGic Down (All requests FAIL_CLOSED) |
| **Demo-08** | Failed-Closed: JudgeBridge Down (3FA FAIL_CLOSED) |
| **Demo-09** | Failed-Closed: ERMBridge Down (Evidence FAIL_CLOSED) |
| **Demo-10** | Replay Attack Detection (Duplicate request rejected) |
| **Demo-11** | Authorization Revocation During Execution |
| **Demo-12** | Correlation Timeline Reconstruction |
| **Demo-13** | Audit Log Integrity Verification |
| **Demo-14** | Concurrent Request Handling |

### 2.2 Out of Scope

| Excluded | Reason |
|----------|--------|
| Live Tank Token activation | Requires FD-TT decisions |
| Live Force Secure deployment | Requires FD-MIG decisions |
| Live Bounty/Wanted missions | Requires FD-ARCH-007/008/009 |
| Live honeypot deployment | Requires FD-HONEYPOT decisions |
| Real industrial actuation | Explicitly prohibited |
| Production Tank Token activation | Requires FD-TT decisions |
| Live enforcement on real assets | Explicitly prohibited |

---

## 3. DEMONSTRATION ENVIRONMENT

### 3.1 Synthetic Test Identities

```cpp
namespace demo {
    // Pre-defined test principals (UUID v4, fixed for reproducibility)
    constexpr PrincipalId OPERATOR_PRINCIPAL = UUID::from_string("00000000-0000-0000-0000-000000000001");
    constexpr PrincipalId LAWGIC_PRINCIPAL = UUID::from_string("00000000-0000-0000-0000-000000000002");
    constexpr PrincipalId JUDGE_PRINCIPAL = UUID::from_string("00000000-0000-0000-0000-000000000003");
    constexpr PrincipalId TEST_PRINCIPAL = UUID::from_string("00000000-0000-0000-0000-000000000004");
    constexpr PrincipalId ATTACKER_PRINCIPAL = UUID::from_string("00000000-0000-0000-0000-000000000005");
    
    // Synthetic assets
    constexpr TargetId TARGET_ASSET_1 = UUID::from_string("11111111-1111-1111-1111-111111111111");
    constexpr TargetId TARGET_ASSET_2 = UUID::from_string("22222222-2222-2222-2222-222222222222");
    constexpr SectorId SECTOR_4 = 4;
    constexpr ZoneId ZONE_DMZ_EAST = UUID::from_string("33333333-3333-3333-3333-333333333333");
}
```

### 3.2 Synthetic Evidence

```cpp
namespace demo {
    // Pre-computed synthetic evidence bundles
    const EvidenceBundle VALID_EVIDENCE = {
        .hash = EvidenceHash::from_hex("a1b2c3d4e5f6..."),
        .erm_score = 0.85,
        .erm_passed = true,
        .judge_ruling = { .coin_verified=true, .flex_verified=true, .factors_complete=true, .signature="valid_hmac..." },
        .collected_at = 1700000000000,
        .items = { /* synthetic log entries */ }
    };
    
    const EvidenceBundle INVALID_EVIDENCE = {
        .hash = EvidenceHash::from_hex("f6e5d4c3b2a1..."),
        .erm_score = 0.45,
        .erm_passed = false,
        .judge_ruling = { .coin_verified=false, .flex_verified=false, .factors_complete=false, .signature="" },
        .collected_at = 1700000000000,
        .items = { /* synthetic log entries */ }
    };
    
    // Synthetic tokens
    const UndisputedToken VALID_UNDISPUTED = { /* valid hardware-bound */ };
    const FlexToken VALID_FLEX = { .factor_one=true, .factor_two=true, .hmac_valid=true };
    const UndisputedToken INVALID_UNDISPUTED = { /* invalid */ };
    const FlexToken INVALID_FLEX = { .factor_one=false, .factor_two=false, .hmac_valid=false };
}
```

### 3.3 Mock Services Configuration

| Service | Configuration |
|---------|---------------|
| **LawGic Mock** | Returns GRANTED for valid evidence, DENIED for invalid, simulates latency |
| **JudgeBridge Mock** | Returns GRANTED for VALID_UNDISPUTED+VALID_FLEX, DENIED otherwise |
| **ERMBridge Mock** | Returns score 0.85 for VALID_EVIDENCE, 0.45 for INVALID_EVIDENCE |
| **GreenLightTrigger Mock** | Tracks issued GL/Warrant, validates signatures |
| **Buzzkill Mock** | Tracks executions, returns success for valid warrant+GL |
| **Operator Mock** | Auto-approves after 100ms delay, or denies on command |

---

## 4. DEMONSTRATION SCENARIOS (DETAILED)

### 4.1 Demo-01: Complete Authorization Flow

**Objective**: Demonstrate successful end-to-end authorization and execution.

**Steps**:
1. **CAH receives request** from TEST_PRINCIPAL for ACTION=EXECUTE_MISSION on TARGET_ASSET_1
2. **CAH assigns** correlation_id, request_id, routes to AuthFlow
3. **AuthFlow initiates 3FA**: CAH routes to JudgeBridge with VALID_UNDISPUTED + VALID_FLEX
4. **JudgeBridge returns** GRANTED ruling (coin_verified=true, flex_verified=true)
5. **CAH routes to LawGic** with evidence (score=0.85, judge_ruling=GRANTED)
6. **LawGic returns** GRANTED with warrant_id=W1, green_light_id=GL1, judge_signature=valid
6. **CAH verifies** evidence score (0.85 >= 0.75), judge_signature valid
7. **CAH checks** no Operator approval required for this action
8. **CAH state** → READY_FOR_DISPATCH
8. **CAH registers command** CMD_EXECUTE_MISSION with auth_ref (W1, GL1, judge_sig)
9. **CAH dispatches** to Buzzkill adapter with warrant_id=W1, green_light_id=GL1
9. **Buzzkill executes** → returns success, evidence_ref=E1
10. **CAH correlates** result → request_id, warrant_id, green_light_id, evidence_ref
11. **CAH generates** complete operational report

**Expected Result**: 
- Request state: COMPLETED
- Command state: COMPLETED
- Execution state: COMPLETED
- Correlation timeline: 12 events, all integrity verified
- Audit log: 15 entries, chain intact, sealed

**Acceptance Criteria**:
- [ ] All 12 correlation events present and valid
- [ ] Judge signature verifies
- [ ] GL signature verifies
- [ ] Warrant signature verifies
- [ ] Audit chain intact and sealed
- [ ] Report shows COMPLETED status

---

### 4.2 Demo-02: Denied Authorization

**Objective**: Demonstrate LawGic denial handling.

**Steps**:
1. CAH receives request with INVALID_EVIDENCE (score=0.45)
2. 3FA completes (VALID_UNDISPUTED + VALID_FLEX)
3. LawGic receives request, evaluates evidence (score=0.45 < 0.75)
4. LawGic returns DENIED with reason "INSUFFICIENT_EVIDENCE"
5. CAH transitions request to REJECTED
6. CAH generates rejection report

**Expected Result**:
- Request state: REJECTED
- Rejection reason: "INSUFFICIENT_EVIDENCE"
- No command registered, no dispatch attempted
- Audit log shows DENIED decision

---

### 4.3 Demo-03: Operator Approval Required

**Objective**: Demonstrate Operator approval workflow.

**Steps**:
1. CAH receives request for ACTION=DEPLOY_FOUNDATION (requires Operator approval)
2. 3FA completes, LawGic GRANTED
3. Evidence passes (score=0.85)
4. CAH policy requires Operator approval → state OPERATOR_PENDING
5. CAH queues approval request to Dashboard Adapter
6. Dashboard Adapter presents to Operator (simulated: auto-approve after 100ms)
6. Operator submits APPROVED decision
7. CAH receives APPROVED, transitions to READY_FOR_DISPATCH
7. Dispatch proceeds as Demo-01

**Expected Result**:
- Request state: COMPLETED
- Approval recorded with operator_id, timestamp, reason
- Audit log shows OPERATOR_PENDING → APPROVED transition

---

### 4.4 Demo-04: Operator Denial

**Objective**: Demonstrate Operator denial workflow.

**Steps**:
1. Same as Demo-03 until OPERATOR_PENDING
2. Operator submits DENIED decision with reason "POLICY_VIOLATION"
3. CAH transitions request to REJECTED
4. No command registered, no dispatch

**Expected Result**:
- Request state: REJECTED
- Rejection reason: "OPERATOR_DENIED: POLICY_VIOLATION"
- No dispatch attempted

---

### 4.5 Demo-05: Emergency Halt

**Objective**: Demonstrate Operator emergency halt during execution.

**Steps**:
1. Complete authorization as Demo-01
2. Command dispatched to Buzzkill, execution starts (state EXECUTING)
3. Operator invokes emergency_halt(correlation_id, "SUSPICIOUS_ACTIVITY")
4. CAH immediately sends cancel to Buzzkill adapter
4. Buzzkill cancels execution (if supported) or marks cancelled
5. CAH transitions execution to REJECTED with reason "EMERGENCY_HALT"
5. CAH revokes associated authorization (warrant/GL)
6. CAH generates halt report

**Expected Result**:
- Execution state: REJECTED (EMERGENCY_HALT)
- Authorization revoked (warrant/GL revoked)
- Audit log shows EMERGENCY_HALT event
- Correlation timeline shows halt event

---

### 4.6 Demo-06: Authorization Revocation

**Objective**: Demonstrate authorization revocation blocking future dispatches.

**Steps**:
1. Complete authorization as Demo-01 (warrant=W1, GL=GL1)
2. CAH revokes authorization (Operator invokes revoke)
3. CAH sends revocation to LawGic, updates local state
4. New request with same warrant_id=W1 submitted
5. CAH validates dispatch prerequisites → finds revoked warrant
6. Dispatch blocked, request REJECTED

**Expected Result**:
- Revoked warrant/GL blocked
- New request REJECTED with reason "AUTHORIZATION_REVOKED"
- Audit log shows revocation and subsequent rejection

---

### 4.7 Demo-07: Failed-Closed — LawGic Down

**Objective**: Demonstrate FAIL_CLOSED when LawGic unavailable.

**Steps**:
1. Stop LawGic mock service
2. Submit valid authorization request
3. CAH routes to LawGic adapter → connection fails
4. CAH returns UNAVAILABLE → FAIL_CLOSED
5. Request state: FAILED_CLOSED
5. No command registered, no dispatch

**Expected Result**:
- All requests FAIL_CLOSED
- No commands dispatched
- Audit log shows FAILED_CLOSED for each request
- No partial authorization state

---

### 4.8 Demo-08: Failed-Closed — JudgeBridge Down

**Objective**: Demonstrate FAIL_CLOSED when JudgeBridge unavailable.

**Steps**:
1. Stop JudgeBridge mock service
2. Submit authorization request
3. 3FA step: JudgeBridge connection fails
5. CAH returns UNAVAILABLE → FAIL_CLOSED
5. Request state: FAILED_CLOSED

**Expected Result**:
- All 3FA requests FAIL_CLOSED
- No LawGic requests sent
- Audit log shows FAILED_CLOSED

---

### 4.9 Demo-09: Failed-Closed — ERMBridge Down

**Objective**: Demonstrate FAIL_CLOSED when ERM unavailable.

**Steps**:
1. Stop ERMBridge mock service
2. Complete 3FA and LawGic GRANTED
3. Evidence scoring step: ERMBridge connection fails
4. CAH returns UNAVAILABLE → score=0.0, passed=false
5. CAH treats as FAIL_CLOSED → DENIED
5. Request state: REJECTED (FAILED_CLOSED)

**Expected Result**:
- Evidence scoring FAIL_CLOSED
- Request REJECTED
- No warrant/GL issued

---

### 4.10 Demo-10: Replay Attack Detection

**Objective**: Demonstrate nonce-based replay protection.

**Steps**:
1. Submit valid authorization request (nonce=N1)
2. Request completes successfully
3. Submit identical request with same nonce=N1
3. CAH checks nonce store → finds N1 already used
4. Request rejected with ALREADY_EXISTS → FAIL_CLOSED

**Expected Result**:
- Second request rejected
- Rejection reason: REPLAY_ATTACK
- Audit log shows both attempts, second rejected

---

### 4.11 Demo-11: Authorization Revocation During Execution

**Objective**: Demonstrate revocation during active execution.

**Steps**:
1. Start execution as Demo-01 (state EXECUTING)
2. Operator revokes warrant (W1) mid-execution
3. CAH sends revocation to LawGic, updates state
4. Execution completes or is cancelled
5. CAH correlates: execution started with valid auth, revoked mid-execution
5. Report shows revocation timestamp vs execution timeline

**Expected Result**:
- Execution completes or cancelled
- Report shows revocation during execution
- Audit log shows revocation event

---

### 4.12 Demo-12: Correlation Timeline Reconstruction

**Objective**: Demonstrate end-to-end correlation timeline.

**Steps**:
1. Run Demo-01 (complete flow)
2. Query CorrelationEngine for correlation_id
2. Verify timeline contains all 12 expected events in order
3. Verify causation chain: REQUEST → 3FA → LAWGIC → GL → DISPATCH → EXECUTION → RESULT
3. Verify each event has valid integrity hash
3. Verify causation_id links correctly

**Expected Result**:
- Timeline contains exactly 12 events
- Events in correct causal order
- All integrity hashes valid
- Causation chain unbroken

---

### 4.13 Demo-13: Audit Log Integrity Verification

**Objective**: Demonstrate tamper-evident audit log.

**Steps**:
1. Run Demo-01
2. Verify audit chain: all entries valid
2. Tamper with entry 5 (modify action field)
3. Verify chain verification fails at entry 5
4. Restore entry 5, tamper with entry 5 prev_hash
5. Verify chain verification fails at entry 5
6. Seal correlation range
7. Attempt to append after seal → fails
8. Attempt to modify sealed entry → fails

**Expected Result**:
- Chain verification passes for intact log
- Tampering detected at correct entry
- Seal prevents modification and appends

---

### 4.14 Demo-14: Concurrent Request Handling

**Objective**: Demonstrate correct behavior under concurrent load.

**Steps**:
1. Submit 100 concurrent authorization requests (valid)
2. Verify all 100 process correctly
2. Verify no duplicate correlation_ids
2. Verify no duplicate command_ids
2. Verify nonce store handles concurrent check+mark atomically
2. Verify no request starvation
2. Verify resource limits enforced (max 10,000 concurrent)

**Expected Result**:
- All 100 requests processed
- Zero duplicates, zero collisions
- All correlation_ids unique
- All command_ids unique
- Nonce store: 0 duplicates under concurrency
- Resource limits enforced

---

## 5. DEMONSTRATION EXECUTION PLAN

### 5.1 Prerequisites

| Prerequisite | Status |
|--------------|--------|
| CAH implementation complete (Phases 1-3) | ⏳ PENDING |
| All adapters implemented and tested | ⏳ PENDING |
| Mock services configured (LawGic, JudgeBridge, ERM, GLTrigger, Buzzkill, Dashboard) | ⏳ PENDING |
| Synthetic test identities and evidence prepared | ✅ READY |
| Test harness infrastructure | ⏳ PENDING |
| Correlation timeline query API | ⏳ PENDING |
| Audit log query/verify API | ⏳ PENDING |

### 4.2 Execution Order

| Order | Demonstration | Estimated Time |
|-------|---------------|----------------|
| 1 | Demo-01: Complete Flow | 5 min |
| 2 | Demo-02: Denied Flow | 3 min |
| 3 | Demo-03: Operator Approval | 3 min |
| 4 | Demo-04: Operator Denial | 2 min |
| 5 | Demo-05: Emergency Halt | 3 min |
| 6 | Demo-06: Auth Revocation | 3 min |
| 7 | Demo-07: LawGic Down | 2 min |
| 8 | Demo-08: JudgeBridge Down | 2 min |
| 9 | Demo-09: ERMBridge Down | 2 min |
| 10 | Demo-10: Replay Attack | 2 min |
| 11 | Demo-11: Revocation During Execution | 3 min |
| 12 | Demo-12: Correlation Timeline | 3 min |
| 13 | Demo-13: Audit Integrity | 3 min |
| 14 | Demo-14: Concurrent Load | 5 min |
| **Total** | **14 Demonstrations** | **~40 minutes** |

---

## 6. DEMONSTRATION EVIDENCE REQUIREMENTS

For each demonstration, capture:

| Evidence | Format | Storage |
|----------|--------|---------|
| **Demo script output** | JSON (steps, timestamps, results) | `/var/log/cah/demo/` |
| **Correlation timeline** | JSON (full event chain) | `/var/log/cah/demo/` |
| **Audit log entries** | JSON (relevant entries) | `/var/log/cah/demo/` |
| **State transitions** | CSV (request_id, from_state, to_state, timestamp) | `/var/log/cah/demo/` |
| **Execution trace** | JSON (command_id, exec_id, status, timestamps) | `/var/log/cah/demo/` |
| **Correlation timeline** | JSON (full causal chain) | `/var/log/cah/demo/` |
| **Audit log verification** | JSON (verify result, any failures) | `/var/log/cah/demo/` |
| **Concurrency metrics** | CSV (throughput, latency, errors) | `/var/log/cah/demo/` |

---

## 7. SUCCESS CRITERIA

| Criterion | Threshold |
|-----------|-----------|
| All 14 demonstrations pass | 14/14 |
| Zero FAIL_CLOSED violations (unexpected) | 0 |
| Zero authority boundary violations | 0 |
| All correlation timelines complete | 14/14 |
| All audit chains verified | 14/14 |
| Zero unexpected crashes/hangs | 0 |
| Concurrent demo: 100% requests processed | 100% |
| Concurrent demo: zero duplicates/collisions | 0 |

---

## 8. DEMONSTRATION REPORT DELIVERABLES

| Deliverable | Format | Due |
|-------------|--------|-----|
| **Demonstration Execution Log** | JSON + human-readable summary | Post-demo |
| **Failed Demonstration Analysis** | PDF (if any failures) | Post-demo |
| **Correlation Timeline Samples** | JSON | Post-demo |
| **Audit Integrity Verification** | PDF | Post-demo |
| **Concurrency Test Results** | CSV + charts | Post-demo |
| **Demonstration Video** | MP4 (optional) | Post-demo |

---

## 9. CONCLUSION

This demonstration plan validates the CAH's **complete authorization workflow**, **fail-closed behavior**, **authority boundary enforcement**, **correlation integrity**, and **audit tamper-evidence** using only synthetic test assets in an isolated environment.

**Execution is pending CAH implementation completion (Phase 4).**

---

**Document Complete**: W4_P1_002_CAH_RUNTIME_DEMONSTRATION.md
**Classification**: FOUNDER EYES ONLY
**Status**: PROPOSED — Demonstration Plan
**Authority**: Founder — Sole Final Architectural Decision-Maker