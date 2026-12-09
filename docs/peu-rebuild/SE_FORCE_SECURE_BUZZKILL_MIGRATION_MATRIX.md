# SE_FORCE_SECURE_BUZZKILL_MIGRATION_MATRIX.md
## Force Secure — Buzzkill Capability Migration Matrix

**Mission**: W3-REVIEW-001 — Independent Architecture Reconciliation & Force Secure Design Gate
**Document ID**: SE-FS-BZ-MIG-001
**Classification**: Founder-Authorized Documentation Correction
**Authority**: Founder — Sole Final Architectural Decision-Maker
**Date**: 2026-12-04
**Status**: PROPOSED — Capability-by-Capability Migration Design
**Classification**: FOUNDER EYES ONLY

---

## 1. MATRIX PURPOSE

Define the capability-by-capability migration from Buzzkill (current enforcement engine) to Force Secure (proposed Sector Enforcement engine). **Preserve valuable legacy evidence. Distinguish reusable, redesign-required, deprecated, and dangerous behaviors. No automatic transfer of NUKE, unrestricted cascades, or irreversible data-wipe behavior.**

---

## 2. BUZZKILL CAPABILITY INVENTORY (VERIFIED FROM SOURCE)

### 2.1 Core Enforcement Logic (`src/burners/buzzkill.cpp`)

| Capability ID | Capability | Source Location | Lines | Status |
|---------------|------------|-----------------|-------|--------|
| **BZ-001** | ERM-Gated Enforcement (warrant + GL required) | `execute()` | 200-215 | ✅ Reusable |
| **BZ-002** | 7 Enforcement Modes | `execute_mode()` | 245-305 | ⚠️ Redesign |
| **BZ-003** | Zero-Tolerance Self-Defense (8 incident types) | `execute_zero_tolerance()` | 330-410 | ⚠️ Redesign |
| **BZ-004** | Zap Records (128 max, with judge receipt) | `ZapRecord` struct | 45-60 | ✅ Reusable (extended) |
| **BZ-005** | SIT Escalation (3 zaps → escalate) | `escalate_to_sit()` | 380-450 | ✅ Reusable (Sector 5) |
| **BZ-006** | Target Data Wipe (`RAMWiper::secure_zero`) | `wipe_target_data()` | 460-480 | ⚠️ Redesign (scope) |
| **BZ-007** | Judge Reporting (HMAC receipt) | `report_zap_to_judge()` | 490-520 | ✅ Reusable (enhanced) |
| **BZ-008** | GateStats Integration (hit/miss) | `GateStats` struct | 65-75 | ✅ Reusable (extended) |
| **BZ-009** | Enforcement State Machine | `BuzzkillState` | 65-80 | ⚠️ Redesign |

### 2.2 Enforcement Modes Detail

| Mode | Behavior | Source | Force Secure Mapping |
|------|----------|--------|---------------------|
| **ADVISE** | Warning only, no state change | `buzzkill.cpp:245` | **Deprecated** — Logging only, no enforcement |
| **REPRIMAND** | Formal reprimand, logged | `buzzkill.cpp:255` | **Deprecated** — Logging only, no enforcement |
| **SUSPEND** | Temporary fuel throttle | `buzzkill.cpp:265` | → **ZAP_SUSPEND** (scoped, TTL) |
| **STRIKE** | Fuel throttle (50%) | `buzzkill.cpp:275` | → **ZAP_ISOLATE** (network/process) |
| **STUN** | Fuel throttle (75%) + token invalidate | `buzzkill.cpp:285` | → **ZAP_ISOLATE + ZAP_REVOKE** |
| **ZAP** | Token burn + fuel kill + data wipe | `buzzkill.cpp:295` | → **ZAP_CONTAIN + ZAP_REVOKE** (scoped) |
| **NUKE** | Cascade to all rooms (Room 0 only) | `buzzkill.cpp:305` | **DANGEROUS — REQUIRES FOUNDER APPROVAL** |

### 2.3 Zero-Tolerance Incident Types

| Incident | Trigger | Buzzkill Response | Force Secure Mapping |
|----------|---------|-------------------|---------------------|
| **ROOM_FALL** | Room health critical | NUKE (Room 0 only) | **ZAP_EMERGENCY_HALT** (Operator only) |
| **ACCOUNT_TAKEOVER** | Token anomaly + location | ZAP | **ZAP_REVOKE + ZAP_CONTAIN** |
| **PRIVILEGE_ESCALATION** | Unauthorized elevation | STUN | **ZAP_REVOKE + ZAP_SUSPEND** |
| **LATERAL_MOVEMENT** | TuRF detection | STRIKE | **ZAP_ISOLATE** |
| **DATA_EXFILTRATION** | Egress anomaly | ZAP | **ZAP_CONTAIN + ZAP_REVOKE** |
| **RANSOMWARE** | Encryption pattern | NUKE (Room 0 only) | **ZAP_EMERGENCY_HALT** (Operator only) |
| **INSIDER_THREAT** | Behavioral deviation | STUN | **ZAP_REVOKE + ZAP_SUSPEND** |
| **SUPPLY_CHAIN** | Dependency compromise | STRIKE | **ZAP_ISOLATE** |

---

## 3. MIGRATION MATRIX

### 3.1 Capability Classification

| Classification | Definition | Action |
|----------------|------------|--------|
| **REUSABLE** | Functionally sound, architecturally compatible, crypto-validated | Direct migration with interface adaptation |
| **REDESIGN REQUIRED** | Functionally valuable but architecture mismatched (room-based vs sector-based, no scoping/TTL) | Reimplement with Sector Enforcement primitives |
| **DEPRECATED** | Obsolete behavior, no enforcement value, logging only | Remove, replace with structured audit logging |
| **DANGEROUS/UNAUTHORIZED** | Unrestricted cascade, irreversible wipe, no scope/TTL, Room 0 privilege escalation | **EXPLICIT FOUNDER APPROVAL REQUIRED** — No automatic transfer |

### 3.2 Detailed Migration Matrix

| Buzzkill Capability | Classification | Force Secure Target | Migration Notes |
|---------------------|----------------|---------------------|-----------------|
| **BZ-001: ERM-Gated Enforcement** | **REUSABLE** | Authorization Gate (GL + Warrant validation) | Core doctrine preserved; enhance with Tank Token + Sector auth |
| **BZ-002: ADVISE Mode** | **DEPRECATED** | Structured Audit Log (WARNING level) | No enforcement action; log only |
| **BZ-002: REPRIMAND Mode** | **DEPRECATED** | Structured Audit Log (REPRIMAND level) | No enforcement action; log only |
| **BZ-002: SUSPEND Mode** | **REDESIGN REQUIRED** | **ZAP_SUSPEND** | Add: scope (Global/Sector/Zone/Target), TTL, rollback |
| **BZ-002: STRIKE Mode** | **REDESIGN REQUIRED** | **ZAP_ISOLATE** | Add: scope, TTL, network/process isolation, rollback |
| **BZ-002: STUN Mode** | **REDESIGN REQUIRED** | **ZAP_ISOLATE + ZAP_REVOKE** | Composite: isolate + revoke tokens; scoped, TTL |
| **BZ-002: ZAP Mode** | **REDESIGN REQUIRED** | **ZAP_CONTAIN + ZAP_REVOKE** | Composite: zone containment + token revoke; scoped, TTL |
| **BZ-002: NUKE Mode** | **DANGEROUS** | **ZAP_EMERGENCY_HALT** (Operator ONLY) | **NO AUTOMATIC TRANSFER** — Requires Founder explicit approval per use |
| **BZ-003: Zero-Tolerance Self-Defense** | **REDESIGN REQUIRED** | Threat-Response Rules Engine | Map incident types → Zap types with scope/TTL; remove Room 0 privilege |
| **BZ-004: Zap Records (128)** | **REUSABLE (EXTENDED)** | Zap Record Store (unlimited + TTL) | Extend: TTL, scope, rollback status, evidence chain |
| **BZ-005: SIT Escalation (3 zaps)** | **REUSABLE** | Sector 5 Escalation Protocol | Preserve threshold; integrate with Sector 5 Bounty/Wanted |
| **BZ-006: Target Data Wipe** | **REDESIGN REQUIRED** | **ZAP_CONTAIN** (scoped wipe) | **Scope-limited**; evidence-preserving; rollback-capable; **no irreversible global wipe** |
| **BZ-007: Judge Reporting** | **REUSABLE (ENHANCED)** | LawGic Zap Report + Evidence Audit | Add: structured evidence, Zap scope, TTL, rollback record |
| **BZ-008: GateStats** | **REUSABLE (EXTENDED)** | Distributed Metrics + Tracing | Prometheus/OpenTelemetry integration; per-Zap metrics |
| **BZ-009: Enforcement State Machine** | **REDESIGN REQUIRED** | Zap State Machine (7 states) | REQUESTED→VALIDATED→EXECUTING→COMPLETED/FAILED→ACTIVE/TERMINATED/ROLLED_BACK |

---

## 4. REUSABLE FUNCTIONALITY (Direct Migration)

### 4.1 ERM-Gated Authorization Core
```cpp
// Buzzkill: execute() lines 200-215
if (!erm_->has_warrant(target, now_ms()) || !erm_->has_green_light(target, now_ms())) {
    return false; // DENY
}

// Force Secure: Authorization Gate
bool AuthorizationGate::validate(const ZapRequest& req) {
    // GL + Warrant + (Tank Token) + (Operator) + (Sector Auth)
    return validate_green_light(req.auth.green_light_id) &&
           validate_warrant(req.auth.warrant_id) &&
           (req.auth.tank_token_id ? validate_tank_token(req.auth.tank_token_id) : true) &&
           (req.auth.operator_id ? validate_operator(req.auth.operator_id) : true) &&
           (req.auth.sector_auth ? validate_sector(req.auth.sector_auth) : true);
}
```

### 4.2 Zap Record Structure (Extended)
```cpp
// Buzzkill: ZapRecord (128 fixed)
// Force Secure: ZapRecord (unlimited, TTL, scope, rollback)
struct ZapRecord {
    ZapId zap_id;
    ZapType type;
    ZapScope scope;
    TargetSpec target;
    AuthorizationBundle auth;
    EvidenceBundle evidence;
    ZapState state;           // REQUESTED, VALIDATED, EXECUTING, COMPLETED, FAILED, ACTIVE, TERMINATED, ROLLED_BACK
    TimeBounds bounds;        // TTL, start, expiry
    RollbackInfo rollback;    // Allowed, snapshot, status
    EvidenceChain evidence_chain;
    LawGicReport lawgic_report;
    AuditLog audit_trail;
};
```

### 4.3 SIT Escalation Threshold
```cpp
// Buzzkill: 3 zaps → escalate_to_sit()
// Force Secure: Configurable threshold + Sector 5 integration
class EscalationEngine {
    uint32_t zap_threshold = 3;  // Configurable per policy
    void check_escalation(const ZapRecord& record) {
        if (record.zap_count >= zap_threshold) {
            sector5_.initiate_bounty(BountySpec{.target = record.target, .trigger = ESCALATION});
        }
    }
};
```

---

## 5. FUNCTIONALITY REQUIRING REDESIGN

### 5.1 Scoped Enforcement (Room → Sector/Zone/Target/Token)

| Buzzkill Limitation | Force Secure Redesign |
|---------------------|----------------------|
| Room-target only | **5 scopes**: GLOBAL, SECTOR, ZONE, TARGET, TOKEN |
| No TTL | **Configurable TTL** per Zap type (default: ISOLATE 1h, CONTAIN 4h, SUSPEND 2h) |
| No rollback | **Rollback capability** with execution snapshot (except EMERGENCY_HALT) |
| No independent validation | **6-stage validation pipeline** (structural, crypto, auth, scope, evidence, conflict) |
| No Sector 4/5 integration | **Native Sector 4/5 authorization** in auth bundle |

### 5.2 Zero-Tolerance → Threat-Response Rules

| Buzzkill Hardcoded | Force Secure Configurable |
|--------------------|---------------------------|
| 8 fixed incident types | **Rule engine**: incident → Zap type(s) + scope + TTL |
| Room 0 NUKE privilege | **Operator-only EMERGENCY_HALT** |
| No evidence requirement | **Evidence bundle mandatory** per rule |
| No scope limit | **Scope bound by Tank Token / Warrant / GL** |

### 5.3 Target Data Wipe → Scoped Containment

| Buzzkill | Force Secure |
|----------|--------------|
| `wipe_target_data()` — tokens, fuel, state | `ZAP_CONTAIN` — zone/sector containment with evidence preservation |
| Irreversible | **Rollback-capable** (state snapshot pre-execution) |
| Global (Room 0 NUKE) | **Scoped by Zap specification** |
| No evidence preservation | **Evidence-preserving** (forensic snapshot before wipe) |

---

## 6. DEPRECATED BEHAVIOR (Remove, Replace with Audit)

| Buzzkill Behavior | Replacement |
|-------------------|-------------|
| **ADVISE Mode** | Structured audit log: `AUDIT_WARNING` with evidence |
| **REPRIMAND Mode** | Structured audit log: `AUDIT_REPRIMAND` with evidence |
| **GateStats hit/miss** | Distributed metrics: `zap_executed_total{type,scope,result}`, `zap_latency_seconds` |
| **Fixed 128 Zap Records** | Unlimited Zap Records with TTL-based retention (default 90 days) |
| **Hardcoded 3-zap escalation** | Configurable escalation policy per sector/zone |

---

## 7. DANGEROUS/UNAUTHORIZED BEHAVIOR (Founder Approval Required)

### 7.1 NUKE Mode / Cascade Enforcement

| Buzzkill NUKE | Force Secure Policy |
|---------------|---------------------|
| Cascades to ALL rooms | **NO AUTOMATIC CASCADE** |
| Room 0 only privilege | **Operator-only EMERGENCY_HALT** |
| Irreversible | **Non-rollbackable** (by design) |
| No evidence requirement | **Full evidence package mandatory** |
| No scope limit | **GLOBAL scope only** (explicit) |

**Migration Decision**: **NO AUTOMATIC TRANSFER**. NUKE behavior requires explicit Founder approval for each use case. Force Secure provides `ZAP_EMERGENCY_HALT` (Operator only, GLOBAL scope, immediate, non-rollbackable) as the sole equivalent.

### 7.2 Irreversible Data Wipe

| Buzzkill Wipe | Force Secure Policy |
|---------------|---------------------|
| `RAMWiper::secure_zero` on target | **Scoped wipe only within ZAP_CONTAIN** |
| No rollback | **Rollback via pre-execution snapshot** |
| No evidence preservation | **Forensic snapshot BEFORE wipe** |

**Migration Decision**: **NO AUTOMATIC TRANSFER**. All wipes must be scoped, evidence-preserving, and rollback-capable (except EMERGENCY_HALT).

### 7.3 Unrestricted Privilege Escalation

| Buzzkill | Force Secure |
|----------|--------------|
| Room 0 can NUKE | **No component self-escalates** |
| War Mode bypasses all | **War Mode = enhanced Zap types only** |
| No Operator confirmation for NUKE | **Operator confirmation MANDATORY for EMERGENCY_HALT** |

---

## 8. BUZZKILL PRESERVATION (Legacy Evidence)

### 8.1 Source Preservation Requirements

| Artifact | Preservation Method | Location |
|----------|---------------------|----------|
| `src/burners/buzzkill.hpp` | **Git history preserved** — no deletion | Sovereign_PEU `main` |
| `src/burners/buzzkill.cpp` | **Git history preserved** — no deletion | Sovereign_PEU `main` |
| `src/burners/buzzkill_integration.cpp` | **Git history preserved** — no deletion | Sovereign_PEU `main` |
| Integration tests | **Git history preserved** | `tests/test_integration.cpp` |
| Architecture docs | **This matrix + legacy reference** | `docs/peu-rebuild/` |

### 8.2 Legacy Reference Documentation

```markdown
# BUZZKILL LEGACY REFERENCE (Preserved for Audit/Rollback)

## Original Capability
- ERM-gated enforcement with 7 modes
- Zero-tolerance self-defense (8 incident types)
- Zap records with judge receipts
- SIT escalation at 3 zaps
- Target data wipe (RAMWiper)
- Room 0 NUKE cascade

## Migration Status
- REUSABLE: ERM-gated core, Zap records, SIT escalation, Judge reporting
- REDESIGNED: 5 enforcement modes → 6 Zap types with scope/TTL/rollback
- DEPRECATED: ADVISE, REPRIMAND → structured audit logging
- DANGEROUS (NO TRANSFER): NUKE cascade, irreversible wipe, Room 0 privilege

## Rollback Reference
If Force Secure regression: feature flag FORCE_SECURE_ENABLED=false restores Buzzkill execution path.
```

---

## 9. MIGRATION PHASES

### Phase 1: Parallel Implementation (Week 1-2)
- Implement Force Secure core with Authorization Gate
- Implement 6 Zap types with scope/TTL
- Implement Zap Record Store (extended)
- Implement Validation Pipeline (6 stages)

### Phase 2: Integration & Parity (Week 2-3)
- Wire Force Secure to ERM, LawGic, PredatorGate, Sector 4/5
- Port Buzzkill enforcement logic (REUSABLE + REDESIGNED)
- Implement Threat-Response Rules Engine (replaces zero-tolerance)
- Implement Structured Audit Logging (replaces ADVISE/REPRIMAND/GateStats)

### Phase 3: Shadow Mode (Week 3-4)
- Feature flag: `FORCE_SECURE_ENABLED=false` (default)
- Run both engines: Buzzkill executes, Force Secure shadows
- Compare: every Zap decision vs Buzzkill mode decision
- Zero divergence required for promotion

### Phase 4: Gradual Rollout (Week 4)
- `FORCE_SECURE_ENABLED=true` for 1% → 10% → 50% → 100%
- Monitor: divergence, performance, audit completeness
- Rollback trigger: any P0 regression → immediate flag flip

### Phase 5: Buzzkill Deprecation (Week 5+)
- Zero Buzzkill executions for 30 days
- Remove Buzzkill execution path (preserve source in git)
- Update documentation, runbooks
- Archive legacy reference

---

## 10. FOUNDER DECISIONS REQUIRED

| Decision | Description | Required For |
|----------|-------------|--------------|
| **FD-MIG-001** | Approve Force Secure replaces Buzzkill | Phase 1 start |
| **FD-MIG-002** | Approve 6 Zap types, 5 scopes, TTL, rollback | Phase 1 design |
| **FD-MIG-003** | **EXPLICITLY DENY** automatic NUKE transfer | Phase 2 — NUKE not migrated |
| **FD-MIG-004** | **EXPLICITLY DENY** automatic irreversible wipe transfer | Phase 2 — wipe redesigned |
| **FD-MIG-005** | Approve EMERGENCY_HALT as Operator-only GLOBAL scope | Phase 2 design |
| **FD-MIG-006** | Approve Threat-Response Rules Engine (configurable) | Phase 2 design |
| **FD-MIG-007** | Approve 4-phase migration with feature flag | Phase 3 execution |
| **FD-MIG-008** | Approve Buzzkill source preservation (no deletion) | Ongoing |

---

## 11. CONCLUSION

This matrix provides a **capability-by-capability, evidence-backed migration design** from Buzzkill to Force Secure. It:

- **Preserves** ERM-gated doctrine, Zap records, SIT escalation, Judge reporting
- **Redesigns** 5 enforcement modes → 6 scoped Zap types with TTL/rollback
- **Deprecates** ADVISE/REPRIMAND → structured audit logging
- **Explicitly denies** automatic transfer of NUKE cascade, irreversible wipe, Room 0 privilege escalation
- **Requires Founder approval** for all dangerous behavior decisions
- **Preserves Buzzkill source** in git history for audit, rollback, reference

**No implementation begins until Founder authorizes FD-MIG-001 through FD-MIG-008.**

---

**Document Complete**: SE_FORCE_SECURE_BUZZKILL_MIGRATION_MATRIX.md
**Classification**: FOUNDER EYES ONLY
**Status**: PROPOSED — Capability-by-Capability Migration Design
**Authority**: Founder — Sole Final Architectural Decision-Maker