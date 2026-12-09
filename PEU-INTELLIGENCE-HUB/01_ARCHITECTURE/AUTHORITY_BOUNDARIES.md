# AUTHORITY_BOUNDARIES.md

## Authority Boundaries — PEU vs FlowStation

**Mission**: AF-INTEL-HUB-001  
**Repository**: AI-FlowStation  
**Branch**: rebuild/peu-evidence-baseline (e660777)  
**Date**: 2026-12-08  

---

## Core Principle

> **PEU Comes First**
> 
> PEU retains final sovereign authority. FlowStation requests; PEU decides.
> A connection is not a transfer of authority.

---

## Authority Matrix

| Authority | PEU (Sovereign) | FlowStation (Orchestration) | Tecuani (Independence) |
|-----------|-----------------|----------------------------|------------------------|
| **Final Decision** | ✅ SOLE | ❌ NO | ❌ NO |
| **3FA Validation** | ✅ SOLE (LawGic) | ❌ NO | ❌ NO |
| **Warrant Issuance** | ✅ SOLE (LawGic) | ❌ NO | ❌ NO |
| **Green Light Issuance** | ✅ SOLE (LawGic) | ❌ NO | ❌ NO |
| **Buzzkill Execution** | ❌ EXECUTES | ❌ NO | ⚡ ZERO TOLERANCE |
| **Evidence Scoring** | ✅ ERM | ❌ NO | ❌ NO |
| **Recovery Authorization** | ✅ Recovery Engine | ❌ REQUESTS | ✅ LOCAL |
| **Tecuani Local Ops** | ❌ NO | ❌ NO | ✅ DEFINED |
| **Evidence Continuity** | ✅ Evidence Engine | ❌ NO | ✅ LOCAL |
| **Verification** | ✅ Verification Engine | ❌ REQUESTS | ✅ LOCAL |
| **Audit Integrity** | ✅ PEU | ❌ READ-ONLY | ✅ LOCAL |

---

## FlowStation → PEU Request Flow

```
FlowStation                    shared/                          PEU
┌──────────────┐               ┌─────────────┐               ┌──────────┐
│              │               │             │               │          │
│request_verify│──────────────▶│verify_req_*.│               │          │
│              │               │.json        │               │          │
└──────────────┘               └─────────────┘               │          │
                                                             │          │
                                               [FILE SYSTEM] ◀────────┤
                                                             │        │
                                               ┌─────────────▼────────┐
                                               │   PEU VALIDATES    │
                                               │ - 3FA tokens       │
                                               │ - Warrants         │
                                               │ - GL status        │
                                               └────────┬───────────┘
                                                          │
                                               ┌──────────▼────────┐
                                               │   PEU WRITES     │
                                               │ - audit.log      │
                                               │ - warrant        │
                                               │ - green light    │
                                               └────────┬───────────┘
                                                          │
                                 ┌────────────────────────▼────────┐
                                 │   Bridge.get_audit_log()        │
                                 └─────────────────────────────────┘
```

---

## Request Types

| Request Type | FlowStation Action | PEU Decision | Authority |
|--------------|-------------------|--------------|-----------|
| `request_verification` | Submit verification request | PEU runs verification, returns result | PEU decides |
| `request_recovery` | Submit recovery request | PEU authorizes/denies recovery | PEU decides |
| `get_status` | Query PEU status | PEU returns status | PEU owns |
| `get_audit_log` | Read audit log | PEU returns entries | PEU owns |
| `read_pin` | Read operator PIN | Operator controls | Operator |
| `write_pin` | Write operator PIN | Operator controls | Operator |
| `update_pipeline_state` | Update FS state | FlowStation owns | FS owns |

---

## Authority Enforcement Points

### 1. LawGic (Room 2) — Sole Green Light Authority

| Action | Authority | Enforcement |
|--------|-----------|-------------|
| 3FA Validation | ✅ LAWGIC SOLE | `validate_3fa()` — all 3 factors required |
| Warrant Issuance | ✅ LAWGIC SOLE | `issue_warrant()` — only after 3FA PASS |
| Green Light | ✅ LAWGIC SOLE | `issue_green_light()` — requires warrant |
| War Mode | ✅ LAWGIC SOLE | Auto-warrant at score ≥75 |

### 2. Buzzkill — Enforcement Executor

| Action | Authority | Enforcement |
|--------|-----------|-------------|
| ZAP/HARD/NUKE | Executes only | Requires GL + Warrant |
| Zero Tolerance | Self-defense only | No warrant required |
| SIT Escalation | 3 zaps → escalate | Commander auth required |

### 3. ERM — Evidence Authority

| Action | Authority | Enforcement |
|--------|-----------|-------------|
| Evidence Scoring | ERM SOLE | `score_evidence()` |
| Warrant Storage | ERM SOLE | Warrant persistence |
| Evidence Provenance | ERM SOLE | Chain of custody |

### 4. Recovery Engine — Recovery Authority

| State | Authority | Transition |
|-------|-----------|------------|
| RECOVERY_REQUESTED | FlowStation requests | FlowStation requests |
| AUTHORIZATION_PENDING | PEU evaluates | PEU decides |
| RECOVERY_AUTHORIZED | PEU authorizes | PEU grants |
| RECOVERY_IN_PROGRESS | PEU executes | PEU controls |
| POST_RECOVERY_VALIDATION | PEU validates | PEU validates |
| RECOVERED/FAILED | PEU decides | PEU decides |

### 4. Tecuani — Independence Authority

| Capability | Authority | Status |
|------------|-----------|--------|
| Local Evidence | Tecuani LOCAL | ⚠️ STUBBED |
| Local Registry | Tecuani LOCAL | ⚠️ STUBBED |
| Local Recovery | Tecuani LOCAL | ⚠️ STUBBED |
| Local Verification | Tecuani LOCAL | ⚠️ STUBBED |
| Local Authority | Tecuani LOCAL | ⚠️ STUBBED |
| Local Decisions | Tecuani LOCAL | ⚠️ STUBBED |

---

## FlowStation Constraints

### What FlowStation CAN Do
- Submit verification requests
- Submit recovery requests
- Query PEU status
- Read audit logs
- Manage pipeline state
- Request verification/recovery

### What FlowStation CANNOT Do
- ❌ Issue warrants
- ❌ Issue Green Lights
- ❌ Execute Buzzkill
- ❌ Score evidence
- ❌ Authorize recovery
- ❌ Override PEU decisions
- ❌ Forge audit records
- ❌ Bypass LawGic authority
- ❌ Treat PEU offline as authorization

---

## Tecuani Independence Boundaries

| Capability | During Connection | During Disconnect |
|------------|-------------------|-------------------|
| Evidence Storage | PEU primary | ✅ LOCAL (stubbed) |
| Component Registry | PEU primary | ✅ LOCAL (stubbed) |
| Recovery Coordination | PEU primary | ✅ LOCAL (stubbed) |
| Verification | PEU primary | ✅ LOCAL (stubbed) |
| Authority Validation | PEU primary | ✅ LOCAL (stubbed) |
| Decision Making | PEU primary | ✅ LOCAL (stubbed) |
| Sync on Reconnect | Push/Pull | ✅ DESIGNED |

**Critical Gap**: All Tecuani local capabilities are **stubs returning `true`** — no actual independent operation implemented.

---

## Failure Behavior & Authority

| Failure Scenario | Expected Behavior | Actual Implementation |
|------------------|-------------------|----------------------|
| **PEU Offline** | All requests denied | ✅ Bridge returns `OFFLINE` |
| **FlowStation Offline** | PEU continues | ✅ PEU independent |
| **Network Partition** | Both operate independently | ⚠️ PARTIAL (2s cache) |
| **PEU Crash** | State recovered | ❌ STUBBED |
| **Bridge Compromise** | Requests still validated by PEU | ⚠️ NO AUTH |
| **Replay Attack** | Rejected | ❌ NO PROTECTION |
| **Partial Write** | Rejected | ❌ NO ATOMIC WRITES |
| **Audit Tampering** | Detected | ❌ NO INTEGRITY CHECK |

---

## Fail-Closed Behavior

| Condition | Expected | Implemented |
|-----------|----------|-------------|
| PEU Offline | Deny all | ✅ Returns `NOT_CONFIGURED` |
| Session Expired | Deny all | ✅ Returns `CONFIGURED` |
| Invalid Session | Deny all | ✅ Returns false |
| Malformed Request | Reject safely | ✅ JSON parse caught |
| Missing PIN | Deny all | ✅ Requires `.pin` |

**Gap**: 2-second cache TTL allows stale `ACTIVE` status for up to 2 seconds after PEU failure.

---

## Bridge Authority Model

```
FlowStation (Requestor)          PEU (Authority)
┌────────────────────┐           ┌────────────────┐
│                    │           │                │
│ request_verification() ──────▶│ Validates 3FA  │
│ request_recovery()   ──────▶│ Checks auth    │
│                    │           │ Issues warrant │
│                    │           │ Issues GL      │
│                    │           │ Executes       │
└────────────────────┘           └────────────────┘
         │                              │
         │  Requests only               │  Decides only
         ▼                              ▼
    NO AUTHORITY                   FULL AUTHORITY
```

---

## Bridge Security Boundaries

| Boundary | Enforcement | Status |
|----------|-------------|--------|
| **Request Authentication** | ❌ NONE | Any process can write `*_req_*.json` |
| **Message Integrity** | ❌ NONE | No HMAC on requests |
| **Replay Protection** | ❌ NONE | Timestamp-only filenames |
| **Atomic Writes** | ❌ NONE | Direct `ofstream` writes |
| **Symlink Protection** | ❌ NONE | No `canonical()` validation |
| **Audit Integrity** | ❌ NONE | No HMAC on audit.log |
| **Process Identity** | ❌ NONE | No PID/UID verification |
| **Payload Limits** | ❌ NONE | Unbounded payloads |
| **Request TTL** | ❌ NONE | Files accumulate indefinitely |
| **File Locking** | ❌ NONE | No `flock`/`fcntl` |
| **Crash Recovery** | ❌ NONE | No reconciliation on restart |

---

## Authority Violation Checklist

| Potential Violation | Code Location | Actual Behavior | Verdict |
|---------------------|---------------|-----------------|---------|
| Bridge auto-approves | `request_verification()` | Returns `true` on write, PEU decides | ✅ NO VIOLATION |
| Bridge auto-approves recovery | `request_recovery()` | Returns `true` on write, PEU decides | ✅ NO VIOLATION |
| Bridge reads audit as approval | `get_audit_log()` | Read-only, no decision logic | ✅ NO VIOLATION |
| Bridge forges PEU response | `get_status()` | Reads `.session`, no forging | ✅ NO VIOLATION |
| Bridge overrides PEU | No such method | No override methods exist | ✅ NO VIOLATION |
| Bridge treats offline as approval | `is_peu_operational()` | Returns false when offline | ✅ NO VIOLATION |

**Verdict**: **NO AUTHORITY VIOLATIONS DETECTED** in current implementation.

---

## Critical Security Gaps (P0)

| Gap | Severity | Impact | Required Fix |
|-----|----------|--------|--------------|
| No request authentication | P0 | Any process can submit requests | FD-ARCH-001 |
| No message integrity | P0 | Requests modifiable in transit | FD-ARCH-002 |
| No replay protection | P0 | Timestamp-only, no nonces | FD-ARCH-003 |
| Non-atomic writes | P0 | Partial writes readable | FD-ARCH-004 |
| No symlink protection | P0 | Path traversal possible | FD-ARCH-004 |
| No audit HMAC | P0 | Audit tampering undetected | FD-SEC-001 |
| No replay protection | P0 | No request IDs, no dedup | FD-ARCH-003 |
| Non-atomic writes | P0 | Partial reads by PEU | FD-ARCH-004 |
| No file locking | P1 | Concurrent corruption | FD-SEC-001 |
| No request TTL | P1 | Unbounded file growth | FD-ARCH-005 |

---

## Verification Status

| Boundary | Status | Evidence |
|----------|--------|----------|
| PEU sovereign authority | ✅ VERIFIED | Code review: bridge request-only |
| FlowStation no authority | ✅ VERIFIED | No approval logic in bridge |
| FlowStation no override | ✅ VERIFIED | No override methods |
| Tecuani independence | ⚠️ PARTIAL | Structural yes, ops stubbed |
| Disconnection ≠ transfer | ✅ VERIFIED | Bridge returns offline |
| Failure ≠ bypass | ⚠️ PARTIAL | 2s cache window |
| Recovery requires auth | ✅ VERIFIED | Recovery engine gating |
| Replay protection | ❌ FAIL | No request IDs |
| Atomic writes | ❌ FAIL | Direct file writes |
| Audit integrity | ❌ FAIL | No HMAC |

---

**Last Updated**: 2026-12-08  
**HEAD**: e660777  
**Branch**: rebuild/peu-evidence-baseline