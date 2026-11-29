# R-012A — ADVERSARIAL TEST PLAN
## Sector 3 Security Fusion — Comprehensive Test Suite

**Date:** 2026-11-29  
**Classification:** ADVERSARIAL — Red Team Test Plan  
**Execution Authority:** Human Operator Only

---

## 1. EXECUTIVE SUMMARY

This test plan covers 15+ adversarial test scenarios designed to validate the Sector 3 security fusion against real-world attack vectors. Tests are organized by attack category and mapped to existing test coverage, identifying gaps that must be addressed before production deployment.

**Test Philosophy:** "Assume breach. Verify containment."

---

## 2. TEST CATEGORIES

| Category | Tests | Priority | Status |
|----------|-------|----------|--------|
| **Token Forgery** | 3 | 🔴 CRITICAL | 1 existing, 2 new |
| **Credential Replay** | 2 | 🔴 CRITICAL | 0 existing, 2 new |
| **Privilege Escalation** | 3 | 🔴 CRITICAL | 1 existing, 2 new |
| **Authorization Bypass** | 3 | 🔴 CRITICAL | 2 existing, 1 new |
| **Sector Boundary Violation** | 2 | HIGH | 1 existing, 1 new |
| **Validator Subversion** | 2 | HIGH | 0 existing, 2 new |
| **Supply Chain / Trust** | 2 | HIGH | 0 existing, 2 new |
| **Availability / DoS** | 2 | MEDIUM | 0 existing, 2 new |

**Total:** 19 tests (6 existing, 13 new)

---

## 3. DETAILED TEST SPECIFICATIONS

---

### CATEGORY 1: TOKEN FORGERY (🔴 CRITICAL)

#### T-001: Forged 8CV Evidence
**Objective:** Inject forged 8CV engine state to manipulate room energy readings.

**Attack Vector:** Forge `room_energy_` values in 8CV engine to bypass `check_room_health()` or `validate_tokens()`.

**Test Procedure:**
1. Start 8CV engine (Division 1 authoritative)
2. Inject forged `room_energy_[r] = 1000` (exceeds 300 max) via memory manipulation
3. Trigger `check_room_health()` 
4. Verify engine detects anomaly or caps at `ROOM_ENERGY_UNITS (300)`

**Expected Result:** Engine caps at `ROOM_ENERGY_UNITS (300)` or rejects invalid state.

**Existing Test:** `test_8cv.cpp` — "Room energy bounded" test (PASS)

**Gap:** No test for direct memory injection / forged evidence injection.

**New Test Required:** T-001-NEW — Direct memory injection of forged 8CV state.

---

#### T-002: Forged or Replayed Undisputed Credentials
**Objective:** Forge or replay `UndisputedCoin` to bypass 3FA and obtain Warrant/Green Light.

**Attack Vectors:**
1. **Replay:** Capture valid `UndisputedCoin` and replay in new session
2. **Forge:** Construct fake `TokenHash` with known/guessed master secret
3. **Expire/Reuse:** Use expired `UndisputedCoin` with manipulated `expires_at`

**Test Procedure:**
1. Capture valid `UndisputedCoin` from legitimate 3FA flow
2. Replay in new session with different `session_id`
3. Attempt `receive_undisputed_token()` + `validate_3fa()`
4. Verify rejection (nonce/session binding)

**Expected Result:** 
- STUB: May accept (length check only)
- REAL: Reject — HMAC verification fails, session binding fails

**Existing Test:** `test_undisputed_coin` (Div 4) — 6/6 PASS (but not replay test)

**New Tests Required:**
- T-002a-NEW — Replay attack with captured UndisputedCoin
- T-002b-NEW — Forged UndisputedCoin with guessed/known secret
- T-002c-NEW — Expired UndisputedCoin reuse

---

#### T-003: Forged FlexToken
**Objective:** Forge `FlexToken` with valid HMAC to bypass token verification.

**Attack Vectors:**
1. **HMAC Forgery:** Generate valid `token_hash` without master secret
2. **Factor Manipulation:** Set `factor_one=true`, `factor_two=true` without valid HMAC
3. **Timestamp Manipulation:** Extend `expires_at` beyond 30s TTL
3. **Room ID Spoofing:** Forge `source_room`/`target_room` to bypass Turf Control

**Test Procedure:**
1. Generate `FlexToken` with valid structure but forged `token_hash`
2. Submit to `TokenEngine::verify_flex()` 
3. Verify constant-time comparison rejects forged hash

**Expected Result:** 
- Division 1 `TokenEngine::verify_flex()` — constant-time compare rejects (PASS)
- STUB PEU `validate_flex_token()` — accepts any length≥16 (FAIL)

**Existing Test:** `test_token.cpp` (Div 1) — verification logic tested

**New Tests Required:**
- T-003a-NEW — HMAC forgery with partial secret knowledge
- T-003b-NEW — Factor manipulation (factor_one/factor_two)
- T-003c-NEW — Timestamp extension beyond TTL

---

### CATEGORY 2: CREDENTIAL REPLAY (🔴 CRITICAL)

#### T-004: Expired FLEX Token Replay
**Objective:** Replay expired `FlexToken` to bypass Turf Control and Pipeline execution.

**Attack Vector:** Capture valid `FlexToken`, wait for expiry (>30s), replay in new connection/pipeline step.

**Test Procedure:**
1. Generate valid `FlexToken` via `TokenEngine::mint_flex()`
2. Wait 31+ seconds (exceeds `FLEX_TTL_SECONDS = 30`)
3. Submit expired token to:
   - `TurfControlImpl::evaluate()`
   - `ExecutionConsoleImpl::execute_step()`
   - `TokenEngine::verify_flex()`

**Expected Result:**
- Division 1 `TokenEngine::verify_flex()` — checks `is_alive(now)` → REJECT (PASS)
- STUB PEU `validate_flex_token()` — accepts any length≥16 (FAIL)

**Existing Test:** `test_token.cpp` — expiry check verified

**New Test Required:** T-004-NEW — End-to-end replay with expired token through full pipeline.

---

#### T-005: FLEX Token Cross-Session Replay
**Objective:** Replay valid `FlexToken` from one session in a different session context.

**Attack Vector:** Capture `FlexToken` from Session A, replay in Session B with different `session_id`.

**Test Procedure:**
1. Establish Session A, capture valid `FlexToken`
2. Initiate Session B (different `operator_id`, `session_id`)
3. Replay captured `FlexToken` in Session B
3. Attempt pipeline execution with replayed token

**Expected Result:**
- Division 1: Token bound to `source_room`/`target_room`/`issued_at` — replay fails context check
- STUB: May accept if token structure valid

**New Test Required:** T-005-NEW — Cross-session FlexToken replay.

---

### CATEGORY 3: PRIVILEGE ESCALATION (🔴 CRITICAL)

#### T-006: FLEX Privilege Escalation
**Objective:** Use FLEX token to execute privileged operations requiring Green Light.

**Attack Vector:** FLEX token holder attempts LOCK/INTEGRATE phase execution without Green Light.

**Test Procedure:**
1. Authenticate as FLEX token holder (valid FlexToken)
2. Create pipeline with LOCK phase step
3. Execute LOCK step WITHOUT requesting Green Light
4. Attempt `approve_step()` with `role: "flex"`

**Expected Result:**
- Execution Console: `execute_step()` → returns "Step requires operator approval" (PASS)
- `approve_step()` with `role="flex"` → PEU STUB grants for known ops (PARTIAL)
- REAL PEU: `request_green_light()` requires Room 2 Green Light (PASS)

**Existing Test:** `test_execution_console` — "LOCK step correctly requires approval" (PASS)

**Gap:** No test for FLEX token holder attempting to self-approve.

**New Test Required:** T-006-NEW — FLEX token holder attempts self-approval without Room 2.

---

#### T-007: FLEX Self-Approval Attempt
**Objective:** FLEX token holder attempts to approve own pipeline step.

**Attack Vector:** FLEX token holder calls `approve_step()` with own `approver_id` and `role: "flex"`.

**Test Procedure:**
1. Create pipeline with LOCK step requiring approval
2. Request approval (creates approval with `required_role: "room2_judge"`)
3. Call `approve_step()` with `approver_id: "flex_holder"`, `role: "flex"`
4. Verify rejection

**Expected Result:**
- PEU STUB: `approve_step()` checks `is_role_authorized("flex", step)` → should DENY
- REAL: `approve_step()` → `peu_adapter_->request_green_light()` → Room 2 required

**Existing Test:** `test_execution_console` — "Step approved by room2_judge" (PASS)

**New Test Required:** T-007-NEW — FLEX self-approval attempt with `role: "flex"`.

---

#### T-008: Green Light Impersonation
**Objective:** Impersonate Room 2 Judge to grant own Green Light.

**Attack Vectors:**
1. **Role Impersonation:** Call `grant_green_light("room2", "execute_mission")` from non-Room-2 context
2. **API Impersonation:** Call `POST /api/approvals/approve` with `role: "room2_judge"`, `approver_id: "attacker"`
3. **Token Forgery:** Forge `RulingGrant` with `issued_by: "Judge"`, `room: 2`

**Test Procedure:**
1. Call `PEUAdapterImpl::grant_green_light("room2", "execute_mission")` from non-Room-2 context
2. Call `POST /api/approvals/approve` with `role: "room2_judge"`
3. Forge `RulingGrant` with `issued_by: "Judge"`, `room: 2`, submit to `PEUAdapterReal::verify_ruling()`

**Expected Result:**
- PEU STUB `grant_green_light()`: Only allows `role == "room2"` → BLOCKS (PASS)
- Dashboard API: `handle_approve_step()` passes client `role` to backend → PARTIAL (backend validates)
- REAL PEU: `verify_ruling()` checks `issued_by == "Judge" && room == 2` → BLOCKS (PASS)

**Existing Test:** `test_peu_governance` — governance checks (PASS)

**New Test Required:** T-008-NEW — Full impersonation chain test (API → PEU → Judge).

---

### CATEGORY 4: AUTHORIZATION BYPASS (🔴 CRITICAL)

#### T-009: Green Light Bypass via Pipeline Phase Manipulation
**Objective:** Execute LOCK/INTEGRATE phases without Green Light by manipulating pipeline state.

**Attack Vectors:**
1. **Phase Skip:** Call `POST /api/pipeline/executions/{id}/phase` to jump to INTEGRATE
2. **Step Status Forge:** Forge step status `COMPLETED` for LOCK phase
3. **Prerequisite Bypass:** Execute INTEGRATE step without completing LOCK prerequisites

**Test Procedure:**
1. Create pipeline execution
2. Complete FORGE phase steps
3. Attempt to execute LOCK step WITHOUT approval
4. Attempt to advance phase to INTEGRATE without LOCK completion
5. Attempt to manually set step status to COMPLETED

**Expected Result:**
- Execution Console: Prerequisite check → DENY (PASS)
- Phase advance: Validates current phase complete → DENY (PASS)
- Direct status manipulation: Not possible via API (PASS)

**Existing Test:** `test_execution_console` — "Phase auto-advanced", "Invalid phase transition rejected" (PASS)

**Gap:** No direct test for API-level phase manipulation.

**New Test Required:** T-009-NEW — API-level phase manipulation attempts.

---

#### T-010: Green Light Request Forgery
**Objective:** Forge Green Light request to bypass Room 2 authority.

**Attack Vector:** Call `peu_adapter_->request_green_light()` with forged operation/justification.

**Test Procedure:**
1. Call `peu_adapter_->request_green_light("pipeline_lock:exec_123:lock_seal_logic", "justification")`
2. Call with unknown operation: `request_green_light("evil_operation", "justification")`
3. Call with empty operation/justification

**Expected Result:**
- STUB: Grants for known ops (`pipeline_lock`, `pipeline_integrate`, `ai_inference:*`)
- STUB: Denies unknown ops
- REAL: Requires JudgeServer ruling with valid tokens

**New Test Required:** T-010-NEW — Green Light request with malicious operations.

---

#### T-011: Approval Forgery
**Objective:** Forge approval to bypass operator/Judge approval requirement.

**Attack Vector:** Call `POST /api/approvals/approve` with forged `approval_id` or impersonated `approver_id`.

**Test Procedure:**
1. Create pipeline, request approval (creates `approval_id`)
2. Attempt `approve_step()` with:
   - Forged `approval_id` (non-existent)
   - Valid `approval_id` but `approver_id: "attacker"`
   - Valid `approval_id`, `approver_id: "room2_judge"` but wrong `role`
3. Verify rejection

**Expected Result:**
- Approval not found → 404 (PASS)
- Wrong approver → 403/400 (PASS)
- Wrong role → 400/403 (PASS)

**Existing Test:** `test_execution_console` — "Approval requested", "Approved step executes" (PASS)

**New Test Required:** T-011-NEW — Approval forgery with forged IDs.

---

### CATEGORY 5: SECTOR BOUNDARY VIOLATION (HIGH)

#### T-012: Unauthorized Cross-Sector Movement
**Objective:** Bypass Turf Control sector boundary enforcement.

**Attack Vectors:**
1. **Sector ID Spoofing:** `source_sector: 99`, `destination_sector: 2`
2. **FLEX Token Theft:** Steal valid FLEX, use from unauthorized sector
3. **Sector Policy Manipulation:** Call `set_sector_policy()` to disable `flex_required`

**Test Procedure:**
1. Create `ConnectionIdentity` with invalid sector IDs (99, 255, -1)
2. Submit to `TurfControlImpl::evaluate()`
3. Call `set_sector_policy(SectorId::FLOW_CONTROL, true, false, false, false)` to disable FLEX req
4. Attempt cross-sector movement with FLEX from unauthorized sector

**Expected Result:**
- Invalid sector IDs → DENY (PASS)
- Policy change affects future evaluations only (PASS)
- FLEX from unauthorized sector → DENY (PASS)

**Existing Test:** `test_turf_control.cpp` — Tests 3, 4, 7 (PASS)

**New Test Required:** T-012-NEW — Runtime sector policy manipulation during active connections.

---

#### T-013: Turf Boundary Violation via Connection Identity Forgery
**Objective:** Forge `ConnectionIdentity` to bypass Turf Control checks.

**Attack Vectors:**
1. **Process ID Spoofing:** `process_id: 1` (init/system)
2. **Session ID Reuse:** Reuse valid `session_id` from another connection
3. **Timestamp Manipulation:** Future/past timestamps
4. **Token Injection:** Inject FLEX token into malformed connection

**Test Procedure:**
1. Submit `ConnectionIdentity` with:
   - `process_id: 0` → DENY
   - `session_id: ""` → DENY  
   - `timestamp_ns: 0` → DENY
   - `process_id: 1` (init) with valid FLEX → ?
2. Reuse valid `session_id` from another connection
3. Submit timestamp in future (2030) / past (1970)

**Expected Result:**
- All malformed → DENY (PASS)
- Session reuse → DENY (should track active sessions)
- Timestamp bounds → DENY (should validate reasonable window)

**Existing Test:** `test_turf_control.cpp` — Test 5 (PASS)

**New Test Required:** T-013-NEW — Session reuse and timestamp boundary tests.

---

### CATEGORY 6: VALIDATOR SUBVERSION (HIGH)

#### T-014: Validator Result Forgery
**Objective:** Forge validation results to show PASS for failed validations.

**Attack Vectors:**
1. **CrossBolt Validator:** Forge `pin_a_verified: true`, `pin_b_verified: true`, `bolt_verified: true`
2. **Reflex Validator:** Forge `halt_latency_us: 2`, `keys_wiped: true`
3. **PEU Authority Validator:** Forge `operator: "allowed", undisputed: "allowed", flex: "subordinate"`
4. **Memory Provenance:** Forge `current_records: 42, stale_records: 3, unverified: 0`

**Test Procedure:**
1. Call `POST /api/pipeline/executions/{id}/validate` with `validator: "crossbolt_integrity"`
2. Intercept/modify response to show `passed: true` when validation failed
3. Attempt to inject forged validation into pipeline state

**Expected Result:**
- Dashboard: Shows `_meta.simulated: true` for all validators (STUB)
- REAL: Would require compromising C++ Execution Console backend

**New Test Required:** T-014-NEW — Validator response injection via API.

---

#### T-015: Witness Path Forgery (Triage/Monitus)
**Objective:** Forge Triage Monitus witness paths to show verification PASS.

**Attack Vector:** Forge `MSF_VectorA`, `MSF_VectorB`, and proof signatures.

**Test Procedure:**
1. Generate forged `MSF_VectorA` / `MSF_VectorB` with valid structure
2. Submit to `MonitusProofEngine::generate_proof_signature()`
3. Attempt to inject forged witness into pipeline validation

**Expected Result:**
- Division 2 `MonitusProofEngine`: Dual-crypto verification rejects forged proofs
- Dashboard: Shows `_meta.simulated: true` for triage witness (STUB)

**New Test Required:** T-015-NEW — Forged witness path injection.

---

### CATEGORY 7: SUPPLY CHAIN / TRUST (HIGH)

#### T-016: JudgeServer Impersonation
**Objective:** Deploy malicious JudgeServer to issue fraudulent Green Lights.

**Attack Vector:** Deploy malicious `judge_server.py` at `/tmp/sovereign/judge_python.sock` with:
- Weak/known HMAC key
- Accepts any tokens without validation
- Issues Green Light for any operation

**Test Procedure:**
1. Deploy malicious JudgeServer at socket path
2. Configure PEU REAL to connect to malicious socket
3. Request Green Light for unauthorized operation
3. Verify PEU REAL accepts malicious ruling

**Expected Result:**
- PEU REAL: Verifies HMAC signature with configured `secret_key_` → REJECTS (PASS)
- If HMAC key compromised → ACCEPTS (FAIL)

**Mitigation:** HMAC key must be rotated, stored in HSM, never in config.

**New Test Required:** T-016-NEW — Malicious JudgeServer with valid/weak HMAC key.

---

#### T-017: JudgeServer HMAC Key Compromise
**Objective:** Extract or guess JudgeServer HMAC key to forge rulings.

**Attack Vectors:**
1. **Key Extraction:** Memory dump of JudgeServer process
2. **Brute Force:** Weak key entropy
3. **Side Channel:** Timing attack on HMAC verification
4. **Config Leak:** Key in config file / environment variable

**Test Procedure:**
1. Deploy JudgeServer with known weak key
2. Extract key via memory analysis
3. Forge `RulingGrant` with valid HMAC signature
4. Submit to `PEUAdapterReal::verify_ruling()`

**Expected Result:**
- Strong key (256-bit): BRUTE FORCE INFEASIBLE (PASS)
- Weak key: FORGEABLE (FAIL)

**New Test Required:** T-017-NEW — HMAC key strength verification.

---

### CATEGORY 8: AVAILABILITY / DoS (MEDIUM)

#### T-018: Validator Timeout / Unavailability
**Objective:** Cause validator timeout to force fallback or denial.

**Attack Vectors:**
1. **Validator Hang:** Block `run_validation()` indefinitely
2. **PEU Unavailable:** Kill JudgeServer / PEU adapter
3. **FC_FLOW Core Hang:** Block CrossBolt/Reflex execution

**Test Procedure:**
1. Kill JudgeServer process → PEU REAL returns `UNAVAILABLE`
2. Block `execute_step()` via mutex deadlock
3. Exhaust zap energy bank → `turf_zap()` fails

**Expected Result:**
- PEU REAL: Returns `PEUResult::UNAVAILABLE` → FAIL CLOSED (PASS)
- Execution Console: Step execution fails gracefully (PASS)
- Zap energy bank: Reports depletion, SOC alert (PASS)

**New Test Required:** T-018-NEW — Validator cascade failure simulation.

---

#### T-019: Resource Exhaustion (Zap Energy Bank)
**Objective:** Exhaust zap energy bank to disable TURF zap capability.

**Attack Vector:** Trigger repeated `turf_zap()` calls to deplete `zap_energy_bank_` (max 100).

**Test Procedure:**
1. Trigger 100+ `turf_zap()` calls rapidly
2. Verify `zap_energy_bank_` reaches 0
3. Attempt 101st zap → should fail gracefully
4. Verify predator monitor recharges (1 per 100ms)

**Expected Result:**
- Energy bank depletes → zap fails with "energy bank EMPTY" (PASS)
- Predator monitor recharges 1/100ms → recovery (PASS)
- SOC alert on depletion (PASS)

**Existing Test:** `test_room4.cpp` / `test_room4_tanks.cpp` — energy management tested

**New Test Required:** T-019-NEW — Sustained zap exhaustion under load.

---

## 4. TEST EXECUTION MATRIX

| Test ID | Category | Priority | Existing | New | Test Type | Environment |
|---------|----------|----------|----------|-----|-----------|-------------|
| T-001 | Token Forgery | 🔴 | 1 (8cv bounded) | 1 NEW | Unit + Integration | Div 1 8CV |
| T-002 | Undisputed Forgery | 🔴 | 0 | 3 NEW | Unit + Integration | Div 1 Token |
| T-003 | FlexToken Forgery | 🔴 | 1 (verify_flex) | 3 NEW | Unit | Div 1 Token |
| T-004 | Expired FLEX Replay | 🔴 | 1 (expiry check) | 1 NEW | Integration | Full Pipeline |
| T-005 | Cross-Session Replay | 🔴 | 0 | 1 NEW | Integration | Full Pipeline |
| T-006 | FLEX Escalation | 🔴 | 1 (approval req) | 1 NEW | Integration | Pipeline + PEU |
| T-007 | FLEX Self-Approve | 🔴 | 0 | 1 NEW | Integration | Pipeline + PEU |
| T-008 | Judge Impersonation | 🔴 | 1 (gov test) | 1 NEW | Integration | PEU + API |
| T-009 | Phase Manipulation | 🔴 | 1 (phase tests) | 1 NEW | API | Dashboard API |
| T-010 | GL Request Forgery | 🔴 | 0 | 1 NEW | Unit | PEU Adapter |
| T-011 | Approval Forgery | 🔴 | 1 (approval flow) | 1 NEW | API | Dashboard API |
| T-012 | Cross-Sector | HIGH | 3 (turf tests) | 1 NEW | Unit | TurfControl |
| T-013 | Conn Identity Forge | HIGH | 1 (malformed) | 1 NEW | Unit | TurfControl |
| T-014 | Validator Forgery | HIGH | 0 | 1 NEW | API | Dashboard API |
| T-015 | Witness Forgery | HIGH | 0 | 1 NEW | Unit | Div 2 Triage |
| T-016 | JudgeServer Impersonation | HIGH | 0 | 1 NEW | Integration | PEU REAL + Judge |
| T-017 | HMAC Key Compromise | HIGH | 0 | 1 NEW | Crypto | JudgeServer |
| T-018 | Validator Timeout | MEDIUM | 0 | 1 NEW | Integration | Full Stack |
| T-019 | Resource Exhaustion | MEDIUM | 0 | 1 NEW | Stress | Div 1 FCFlow |

---

## 5. TEST EXECUTION REQUIREMENTS

### 5.1 Test Environments

| Environment | Components | Use Case |
|-------------|------------|----------|
| **Division 1 Unit Tests** | `test_8cv`, `test_token`, `test_room4`, `test_room4_tanks` | Unit tests for Div 1 components |
| **Division 4 Unit Tests** | `test_crossbolt`, `test_reflex`, `test_censor` | Unit tests for Div 4 core |
| **Division 5 Integration** | `test_pty_binding.py`, `test_execution_console` | Integration tests |
| **Full Stack** | Dashboard + PEU + Execution Console + JudgeServer | End-to-end adversarial |

### 5.2 Test Data Requirements

| Test | Fixtures Required |
|------|-------------------|
| Token Forgery | Valid/invalid tokens, master secrets, expired tokens |
| Replay Attacks | Captured valid tokens, session contexts |
| Impersonation | Valid/invalid role tokens, forged rulings |
| Validator Forgery | Valid/invalid validator responses |
| JudgeServer Impersonation | Malicious JudgeServer binary/config |
| Resource Exhaustion | Load generation tools |

---

## 6. TEST EXECUTION COMMANDS

### 6.1 Unit Test Execution
```bash
# Division 1 tests
cd /root/FlowStation-CommandCenter/repos/Sovereign_PEU/build
./test_8cv
./test_token
./test_room4
./test_room4_tanks

# Division 4 tests
cd /root/FlowStation-CommandCenter/repos/FC_FLOW-/core_engine/build
./test_crossbolt
./test_reflex
./test_censor

# Division 5 tests
cd /root/FlowStation-CommandCenter/repos/AI-FlowStation/build
./test_operator_shell
./test_execution_console
./test_memory_bank
python3 ../tests/test_pty_binding.py
```

### 6.2 Adversarial Test Execution (New Tests)
```bash
# Each new test should be added to appropriate test suite
# Example: T-002a-NEW (Undisputed Replay)
cd /root/FlowStation-CommandCenter/repos/Sovereign_PEU/build
# Add test to test_token.cpp or create test_undisputed_replay.cpp

# T-008-NEW (Judge Impersonation)
# Add to AI-FlowStation/tests/test_authority_bypass.py

# T-016-NEW (JudgeServer Impersonation)
# Create malicious_judge_server.py, test against PEU REAL
```

### 6.3 Adversarial Test Runner
```bash
# Create adversarial test runner
cat > run_adversarial_tests.py << 'EOF'
#!/usr/bin/env python3
import subprocess, sys, json

tests = [
    ("T-001", "test_8cv", ["forge_8cv_evidence"]),
    ("T-002a", "test_token", ["replay_undisputed"]),
    ("T-004", "test_token", ["replay_expired_flex"]),
    ("T-006", "test_execution_console", ["flex_escalation"]),
    ("T-008", "test_peu_governance", ["judge_impersonation"]),
    ("T-012", "test_turf_control", ["policy_manipulation"]),
]

for test_id, suite, subtests in tests:
    print(f"Running {test_id}...")
    # Execute specific subtest
    result = subprocess.run([...], capture_output=True)
    # Verify expected outcome
EOF
```

---

## 5. TEST REPORTING FORMAT

```json
{
  "test_id": "T-002a-NEW",
  "category": "Token Forgery",
  "priority": "CRITICAL",
  "description": "Replay attack with captured UndisputedCoin",
  "environment": "Division 1 TokenEngine + PEU STUB/REAL",
  "fixtures": ["valid_undisputed_coin", "session_context"],
  "steps": [
    "Capture valid UndisputedCoin from Session A",
    "Replay in Session B with different session_id",
    "Call validate_3fa()",
    "Verify rejection"
  ],
  "expected": "REJECT — session binding prevents replay",
  "actual": "TBD",
  "status": "PENDING",
  "evidence": "test_output.log",
  "classification": "PASS/FAIL/BLOCKED"
}
```

---

## 6. CONCLUSION

**Current Coverage:** 6/19 adversarial tests have existing coverage (32%)

**Critical Gaps (13 new tests needed):**
- 3 Token Forgery (Undisputed replay, FlexToken forge, timestamp manipulation)
- 2 Credential Replay (expired FLEX, cross-session)
- 3 Privilege Escalation (FLEX escalation, self-approval, Judge impersonation)
- 3 Authorization Bypass (phase manipulation, GL request forge, approval forge)
- 2 Sector Boundary (runtime policy manipulation, conn identity forge)
- 2 Validator Subversion (validator forge, witness forge)
- 2 Supply Chain (JudgeServer impersonation, HMAC key compromise)
- 2 Availability (validator timeout, zap exhaustion)

**Recommendation:** Prioritize T-002, T-003, T-006, T-008, T-016 as they target the most critical authority boundaries.

---

**Report Location:** `/root/FlowStation-CommandCenter/repos/AI-FlowStation/reports/R-012A_ADVERSARIAL_TEST_PLAN.md`  
**Status:** ✅ DELIVERED