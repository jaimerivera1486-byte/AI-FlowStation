# W4_P1_002_W3_CAH_CONTRACT_GAP_REGISTER.md
## Central Arbitrator Hub — Contract Gap Register

**Mission**: W4-P1-002-W3-CAH-RECON — Central Arbitrator Hub Reconnaissance & Correction  
**Document ID**: W4-P1-002-W3-CAH-CONTRACT-001  
**Classification**: Founder-Authorized Read-Only Reconnaissance  
**Authority**: Founder — Sole Final Architectural Decision-Maker  
**Date**: 2026-12-06  
**Status**: COMPLETE — Gate A Contract Gap Register  
**Classification**: FOUNDER EYES ONLY

---

## 1. REGISTER PURPOSE

This document catalogs all contract discrepancies identified in the Central Arbitrator Hub (CAH) architecture documents. Each discrepancy references the exact document and section, identifies conflicting statements, references relevant source implementations, assesses impact, and proposes resolution.

**18 Contract Gaps Identified** (CAH-01 through CAH-18)

---

## 2. CONTRACT DISCREPANCY REGISTER

### CAH-01: LawGic/ERM/Judge Execution Ordering

| Field | Value |
|-------|-------|
| **Document** | W4_P1_002_CAH_ARCHITECTURE.md, Section 3 (Validation Pipeline) |
| **Conflicting Statement** | Pipeline describes "Authorization Validation" (Green Light + Warrant) before "Evidence Validation" (ERM score). LawGic issues warrant AFTER evidence scoring, but pipeline shows authorization before evidence. |
| **Evidence Source** | `src/rooms/room2_lawgic/room_core.cpp:420-472` — `issue_green_light()` requires `warrant_id`; `issue_warrant()` requires evidence |
| **Impact** | Circular dependency: GL requires warrant, warrant requires evidence, evidence requires GL authorization |
| **Proposed Resolution** | Reorder: Evidence (ERM) → Warrant (LawGic) → Green Light (LawGic) → Authorization validation |
| **Founder Decision Required** | YES — authority sequence change |

---

### CAH-02: Undefined Third 3FA Factor

| Field | Value |
|-------|-------|
| **Document** | W4_P1_002_CAH_AUTHORITY_BOUNDARY.md, Section 3; W3 docs describe UNDISPUTED + FLEX as "3FA" |
| **Conflicting Statement** | Documents describe "UNDISPUTED + FLEX as 3FA" but only identify two factors (factor_one source vouch, factor_two HMAC verify). No third factor defined. |
| **Evidence Source** | `src/auth/auth_flow.cpp` — `validate_3fa()` checks `totp_passed && undisputed_received && flex_received` (three boolean fields); `room2_lawgic/room_core.cpp:366` — `s.totp_passed && s.undisputed_received && s.flex_received` |
| **Impact** | "3FA" terminology is misleading; only two cryptographic factors exist (UNDISPUTED + FLEX). TOTP is a third factor but not cryptographically bound in the same way. |
| **Proposed Resolution** | Either rename to "2FA + TOTP" or define TOTP as the third cryptographic factor with proper key derivation |
| **Founder Decision Required** | YES — terminology and authority definition |

---

### CAH-03: HMAC Versus Public-Key Signature Terminology

| Field | Value |
|-------|-------|
| **Document** | W4_P1_002_CAH_INTERFACE_CONTRACTS.md, multiple sections; W3 reports |
| **Conflicting Statement** | Documents refer to "Judge signatures", "Green Light signatures", "Warrant signatures" as HMAC-SHA256. HMAC is symmetric key authentication, NOT public-key signature. |
| **Evidence Source** | `python/sovereign/judge_server.py:23` — `SECRET_KEY = b"..."` (symmetric); `src/burners/predator_gate.cpp` — HMAC-SHA256 validation |
| **Impact** | Terminology conflates symmetric HMAC with public-key digital signatures, creating confusion about key distribution, non-repudiation, and trust boundaries |
| **Proposed Resolution** | Use "HMAC-SHA256 authentication" or "symmetric signature" terminology; clearly separate from public-key signatures |
| **Founder Decision Required** | YES — terminology and key management architecture |

---

### CAH-04: Revocation During Dispatch and Execution

| Field | Value |
|-------|-------|
| **Document** | W4_P1_002_CAH_ARCHITECTURE.md, Section 3 (Execution Coordinator); SE_TANK_TOKEN_STATE_MACHINE_CORRECTION.md |
| **Conflicting Statement** | Dispatch proceeds on valid authorization; revocation during execution not clearly defined; no specification of what happens to in-flight executions when authorization is revoked mid-execution |
| **Evidence Source** | `src/burners/buzzkill.cpp` — `execute()` checks warrant/GL at entry; no mid-execution revocation check |
| **Impact** | Execution may proceed with revoked authorization; no clean abort mechanism |
| **Proposed Resolution** | Define revocation checkpoints during execution; define abort semantics for revoked authorizations |
| **Founder Decision Required** | YES — enforcement authority boundary |

---

### CAH-05: Halt Requested Versus Halt Confirmed

| Field | Value |
|-------|-------|
| **Document** | W4_P1_002_CAH_AUTHORITY_BOUNDARY.md, Section 8 (Fail-Closed Behavior); W4_P1_002_CAH_RUNTIME_DEMONSTRATION.md |
| **Conflicting Statement** | Emergency halt described as "immediate" but no distinction between halt requested (request sent) and halt confirmed (execution stopped) |
| **Evidence Source** | `src/burners/buzzkill.cpp` — `execute_zero_tolerance()` returns immediately; no confirmation of target shutdown |
| **Impact** | CAH may report halt as complete when target is still executing; authority chain broken |
| **Proposed Resolution** | Define HALT_REQUESTED → HALT_ACKNOWLEDGED → EXECUTION_STOP_CONFIRMED → HALT_FAILED_OR_UNCONFIRMED states |
| **Founder Decision Required** | YES — authority and enforcement boundary |

---

### CAH-06: Inconsistent ERM Failure States

| Field | Value |
|-------|-------|
| **Document** | W4_P1_002_CAH_IMPLEMENTATION_REPORT.md; SE_TANK_TOKEN_STATE_MACHINE_CORRECTION.md |
| **Conflicting Statement** | ERMBridge mock fallback returns `{"score":0.90,"passed":true}` (FAIL-OPEN); fail-closed doctrine requires denial on ERM unavailability |
| **Evidence Source** | `src/integration/erm_bridge.cpp:156-157` — mock returns `passed:true` |
| **Impact** | Warrants/GL issued without evidence scoring when ERM unavailable |
| **Proposed Resolution** | Remove mock fallback; return `passed:false` on ERM unavailability |
| **Founder Decision Required** | YES — security-critical behavior change |

---

### CAH-07: GreenLightTrigger Trust Boundary and Authorization

| Field | Value |
|-------|-------|
| **Document** | W4_P1_002_CAH_ARCHITECTURE.md; W3_AUTHORITY_CONFLICT_AND_SECURITY_REGISTER.md |
| **Conflicting Statement** | GreenLightTrigger described as "Authorized signal distribution only" but `issue_green_light()` in LawGic issues GL; GLTrigger broadcasts GL; boundary between issuance and broadcast unclear |
| **Evidence Source** | `src/integration/green_light_trigger.cpp` — `issue_green_light()` in LawGic context; `on_green_light()` callback |
| **Impact** | Unclear which component owns GL issuance vs. broadcast authority |
| **Proposed Resolution** | Define LawGic as sole issuer; GLTrigger as broadcast-only relay with signature validation |
| **Founder Decision Required** | YES — authority boundary |

---

### CAH-08: Synthetic Test Credentials Versus Production Credentials

| Field | Value |
|-------|-------|
| **Document** | W4_P1_002_CAH_RUNTIME_DEMONSTRATION.md; SE_TANK_TOKEN_STATE_MACHINE_CORRECTION.md |
| **Conflicting Statement** | Demonstration uses "synthetic test identities" with fixed UUIDs; no distinction from production credentials |
| **Evidence Source** | `W4_P1_002_CAH_RUNTIME_DEMONSTRATION.md` Section 3.1 — synthetic test identities with fixed UUIDs |
| **Impact** | Test credentials could be mistaken for production credentials; no separation boundary |
| **Proposed Resolution** | Explicitly separate test/demo credentials from production credentials; document separation boundary |
| **Founder Decision Required** | YES — security boundary |

---

### CAH-09: Non-Atomic Nonce Check and Consumption

| Field | Value |
|-------|-------|
| **Document** | W4_P1_002_CAH_ARCHITECTURE.md, Section 10 (Tactical Nonce Store); W4_P1_002_CAH_AUTHORITY_BOUNDARY.md |
| **Conflicting Statement** | Nonce store described as "check-and-mark" but no atomicity guarantee specified; check-then-act pattern vulnerable to race conditions |
| **Evidence Source** | `src/burners/predator_gate.cpp` — no atomic nonce consumption visible in source |
| **Impact** | Concurrent requests could replay same nonce; authorization bypass |
| **Proposed Resolution** | Implement atomic compare-and-swap nonce consumption; bind nonce to session/expiry |
| **Founder Decision Required** | YES — security-critical behavior |

---

### CAH-10: Duplicate and Undefined Type Definitions

| Field | Value |
|-------|-------|
| **Document** | W4_P1_002_CAH_INTERFACE_CONTRACTS.md, Section 5 (Core Types) |
| **Conflicting Statement** | `ZapId` and `AuthorizationId` both defined as `UUID` but with different semantics; `TargetId` defined twice; `AuthorizationId` referenced but not defined |
| **Evidence Source** | `W4_P1_002_CAH_INTERFACE_CONTRACTS.md` Section 5 — duplicate type definitions |
| **Impact** | Type confusion; compilation errors; unclear authorization boundaries |
| **Proposed Resolution** | Consolidate type definitions; define missing types; ensure unique naming |
| **Founder Decision Required** | NO — implementation detail |

---

### CAH-11: AuthorizationId and Missing Type Definitions

| Field | Value |
|-------|-------|
| **Document** | W4_P1_002_CAH_INTERFACE_CONTRACTS.md, Section 5 |
| **Conflicting Statement** | `AuthorizationId` referenced in `AuthorizationBundle` and `ZapRecord` but never defined as a type |
| **Evidence Source** | `W4_P1_002_CAH_INTERFACE_CONTRACTS.md` Section 5 — `AuthorizationId` referenced but not defined |
| **Impact** | Compilation failure; type system incomplete |
| **Proposed Resolution** | Define `AuthorizationId` as UUID type; ensure all referenced types are defined |
| **Founder Decision Required** | NO — implementation detail |

---

### CAH-12: TargetId, TargetSpec, TargetRoom, and TargetAsset Consistency

| Field | Value |
|-------|-------|
| **Document** | W4_P1_002_CAH_INTERFACE_CONTRACTS.md, Section 5 |
| **Conflicting Statement** | `TargetSpec` contains `type` and `id`; `TargetScope` contains `zone` and `target`; `TargetSpec` also referenced as containing `zone` and `target`; inconsistent nesting |
| **Evidence Source** | `W4_P1_002_CAH_INTERFACE_CONTRACTS.md` Section 5.3 — multiple target type definitions |
| **Impact** | Type confusion in authorization and enforcement pipelines |
| **Proposed Resolution** | Consolidate target type hierarchy; ensure single source of truth |
| **Founder Decision Required** | NO — implementation detail |

---

### CAH-13: Decision Enum Mixing Unrelated Decision Domains

| Field | Value |
|-------|-------|
| **Document** | W4_P1_002_CAH_INTERFACE_CONTRACTS.md, Section 5.1 |
| **Conflicting Statement** | `Decision` enum mixes GRANTED/DENIED/PENDING_OPERATOR with enforcement outcomes; no separation between authorization decision and enforcement outcome |
| **Evidence Source** | `W4_P1_002_CAH_INTERFACE_CONTRACTS.md` Section 5.1 — `AuthorizationDecision.decision` enum |
| **Impact** | Confusion between authorization decision (LawGic) and enforcement outcome (Buzzkill) |
| **Proposed Resolution** | Separate `AuthorizationDecision` (GRANTED/DENIED/PENDING) from `ExecutionResult` (SUCCESS/FAILED/BLOCKED) |
| **Founder Decision Required** | NO — implementation detail |

---

### CAH-14: Warrant and Green Light Expiry/Revocation Semantics

| Field | Value |
|-------|-------|
| **Document** | W4_P1_002_CAH_TANK_TOKEN_STATE_MACHINE_CORRECTION.md; W4_P1_002_CAH_INTERFACE_CONTRACTS.md |
| **Conflicting Statement** | Tank Token TTL max 24 hours; Green Light expiry 5 minutes; Warrant expiry 24 hours; no unified expiry/revocation model |
| **Evidence Source** | `SE_TANK_TOKEN_AUTHORITY_AND_LIFECYCLE.md` — Tank Token TTL 24h; `W4_P1_002_CAH_ARCHITECTURE.md` — GL expiry 5 min |
| **Impact** | Inconsistent expiry semantics across authorization components; revocation propagation unclear |
| **Proposed Resolution** | Define unified expiry model; define revocation propagation across warrant/GL/token chain |
| **Founder Decision Required** | YES — authority and security boundary |

---

### CAH-15: Evidence Score Threshold Ownership

| Field | Value |
|-------|-------|
| **Document** | W4_P1_002_CAH_ARCHITECTURE.md; W4_P1_002_CAH_IMPLEMENTATION_REPORT.md |
| **Conflicting Statement** | ERM score threshold 0.75 mentioned; no specification of who owns threshold policy or can modify it |
| **Evidence Source** | `src/burners/erm.cpp` — threshold hardcoded; `W4_P1_002_CAH_ARCHITECTURE.md` — ERM scoring |
| **Impact** | Threshold policy ownership ambiguous; no audit trail for threshold changes |
| **Proposed Resolution** | Define threshold ownership; make threshold configurable and auditable |
| **Founder Decision Required** | YES — policy ownership |

---

### CAH-16: Audit Log Integrity and Concurrency

| Field | Value |
|-------|-------|
| **Document** | W4_P1_002_CAH_ARCHITECTURE.md, Section 2.4 (Audit Log); W4_P1_002_CAH_SECURITY_TEST_REPORT.md |
| **Conflicting Statement** | Audit log described as "append-only, immutable" but no append-only enforcement mechanism specified; no concurrent write protection |
| **Evidence Source** | `src/rooms/room2_lawgic/room_core.cpp:924-950` — justice log uses `std::hash` not HMAC; no append-only enforcement |
| **Impact** | Audit log tampering undetectable; concurrent writes could corrupt log |
| **Proposed Resolution** | Implement HMAC-SHA256 chain; append-only file with file locking |
| **Founder Decision Required** | YES — audit integrity |

---

### CAH-17: Operator Approval Applicability and Policy Ownership

| Field | Value |
|-------|-------|
| **Document** | W4_P1_002_CAH_AUTHORITY_BOUNDARY.md; W4_P1_002_CAH_INTERFACE_CONTRACTS.md |
| **Conflicting Statement** | Operator approval "required when policy requires" but no policy owner defined; no specification of which actions require Operator approval |
| **Evidence Source** | `governance/authority.py:43-49` — `GREEN_LIGHT_ACTIONS` list exists but not connected to C++ enforcement |
| **Impact** | Operator approval scope undefined; authorization boundary ambiguous |
| **Proposed Resolution** | Define Operator approval scope; bind to Green Light issuance policy |
| **Founder Decision Required** | YES — authority boundary |

---

### CAH-18: Adapter Scope and Separation from Execution Authority

| Field | Value |
|-------|-------|
| **Document** | W4_P1_002_CAH_INTERFACE_CONTRACTS.md, Section 4 (Adapter Layer) |
| **Conflicting Statement** | Adapters described as "multi-auth" but no enforcement of authorization boundaries; adapter could execute enforcement actions without authorization |
| **Evidence Source** | `W4_P1_002_CAH_INTERFACE_CONTRACTS.md` Section 4 — adapter interfaces include execution methods |
| **Impact** | Adapters could bypass authorization gate; authority boundary violated |
| **Proposed Resolution** | Adapters restricted to validation and reporting; execution only through Authorization Gate |
| **Founder Decision Required** | YES — authority boundary |

---

## 3. CONTRACT DISCREPANCY SUMMARY

| Category | Count | Examples |
|----------|-------|----------|
| **Founder Decision Required** | 8 | CAH-01, 02, 03, 06, 07, 14, 15, 17 |
| **Implementation Detail** | 10 | CAH-08, 09, 10, 11, 12, 13, 16, 18 |
| **Total** | **18** | |

---

**Document Complete**: W4_P1_002_W3_CAH_CONTRACT_GAP_REGISTER.md  
**Classification**: FOUNDER EYES ONLY  
**Status**: COMPLETE — Gate A Contract Gap Register  
**Authority**: Founder — Sole Final Decision-Maker