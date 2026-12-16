# FM-001-L: Sovereign Authority Integration Architecture

**Mission**: FM-DEMON-001 — FLOW-MISSION — Master Engineering Directive  
**Report**: FM-001-L — Sovereign Authority Integration Architecture  
**Classification**: FOUNDER-DIRECTED ENGINEERING MISSION — READ-ONLY RESEARCH  
**Date**: 2026-12-14  
**Authority**: Founder — Sole Final Decision-Maker  
**Execution Mode**: READ-ONLY — NO SOURCE MODIFICATIONS  

---

## 1. EXECUTIVE SUMMARY

This report specifies how FLOW-MISSION integrates with Sovereign PEU authority boundaries — LawGic, ERM, UnixRelay, Judge, authentication, nonce handling, audit integrity, authentication boundaries, fail-closed behavior, replay protection, and recovery behavior.

**Critical principle**: Performance optimizations must not weaken authorization boundaries. AI suggestions must not become execution authority. The founder retains final approval over protected operations. The system must fail closed when critical authority components are unavailable.

---

## 2. SOVEREIGN PEU AUTHORITY MODEL

### 2.1 Authority Hierarchy

```
OPERATOR (Human) ── Ultimate Authority
     │
     ▼
S0 — SOVEREIGN FUEL (Apex)
     │  • Root boot & system coordination
     │  • Master secret holder
     │  • ScrambleBoot master
     │  • Receives all warrant/GL copies
     │
     ▼
S1 — LOGIC LOCK (3FA Auth Gate)
     │  • Three-factor authentication collection
     │  • TOTP + UndisputedCoin + FlexToken
     │  • Fuel acquisition from S0
     │
     ▼
S2 — LAWGIC (Sole Green Light Authority)
     │  • Three-factor validation → Warrant + Green Light issuance
     │  • Judge/Arbiter — Sole Green Light authorization
     │  • Room fall handling & probation
     │
     ├──► WARRANT + GREEN LIGHT
     │       │
     │       ├──► GREEN LIGHT TRIGGER ──fires──► BUZZKILL (Enforcement)
     │       │
     │       ├──► ERM (per sector) ──stores──► Warrant + GL
     │       │
     │       └──► S0 (Apex) ──receives copies──► Mesh coordination
     │
     ▼
S3 — VORTEX (First Responder)
     │  • Token failure response
     │  • Unresolved target escalation to Judge
     │  • Judge probation → COMMANDING mode (commands S4+S5)
     │
     ├──► S4 — INTERCEPTOR (Threat Radar)
     │       • Threat classification, zone intelligence
     │       • Escalation to S5
     │
     └──► S5 — AIZQUAD (Special Intel & Tactics)
             • Phantom terminal honeypot
             • Coin Forge (token rotation)
             • Pinch Defense (rate limiting)
             • S3 BLACKSEAL tag (hard response)
             • S2 Intel feed
             • Flex Beacon to S0
```

### 2.2 Authority Rules (Immutable)

| Rule | Description | Enforcement |
|------|-------------|-------------|
| R1 | Operator retains ultimate authority | Constitutional |
| R2 | S2 LawGic = Sole Green Light Authority | Architectural (code-enforced) |
| R3 | UNDISPUTED = Root auth; FLEX = Subordinate | Cryptographic (HMAC hierarchy) |
| R4 | Coordination components ≠ Authorization authority | Architectural (no code path) |
| R5 | Transport/SOC/Predator ≠ Bypass authority chain | Architectural (code-enforced) |
| R6 | No automatic production authorization | Fail-closed design |
| R7 | No live industrial actuation | Policy (not implemented) |

---

## 3. AUTHORITY COMPONENT INVENTORY

### 3.1 LawGic (Room 2 — Sole Green Light Authority)

| Responsibility | Implementation | Location |
|----------------|---------------|----------|
| Warrant issuance | `issue_warrant()` | `rooms/room2_lawgic/room_core.cpp` |
| Green Light issuance | `issue_green_light()` | `rooms/room2_lawgic/room_core.cpp` |
| 3FA validation | `validate_3fa()` | `rooms/room2_lawgic/room_core.cpp` |
| Room Fall handling | `on_room_failed()` | `rooms/room2_lawgic/room_core.cpp` |
| Judge override | `process_room3_override()` | `rooms/room2_lawgic/room_core.cpp` |
| Justice logging | HMAC-SHA256 | `rooms/room2_lawgic/room_core.cpp` |

**Authority boundaries**: Sole Green Light authority. No other component issues warrants or Green Lights. Warrant issuance requires valid 3FA. Green Light issuance requires valid warrant + signature verification.

### 3.2 ERM (Ecosystem Reactive Mesh)

| Responsibility | Implementation | Location |
|----------------|---------------|----------|
| Warrant store | `receive_warrant()` | `burners/erm.cpp` |
| Green Light store | `receive_green_light()` | `burners/erm.cpp` |
| Replay cache | `ReplayCache` | `security_utils.hpp` |
| Rate limiting | `RateLimiter` | `security_utils.hpp` |
| Incident detection | `detect()` | `burners/erm.cpp` |
| Watchlist | `watchlist_` array | `burners/erm.cpp` |

**Authority boundaries**: Passive store — stores warrants/GLs but does not issue them. Read-only query methods (`has_warrant()`, `has_green_light()`). HMAC-SHA256 signature verification.

### 3.3 Buzzkill (Enforcement Executor)

| Responsibility | Implementation | Location |
|----------------|---------------|----------|
| Enforcement execution | `execute()` | `burners/buzzkill.cpp` |
| Warrant validation | `erm_->has_warrant()` | `burners/buzzkill.cpp` |
| Green Light validation | `erm_->has_green_light()` | `burners/buzzkill.cpp` |
| SIT escalation | `ZAP_ESCALATE_AT = 3` | `burners/buzzkill.hpp` |
| Zero tolerance | `zero_tolerance_check()` | `burners/erm.cpp` |
| RAM wiper | `RAMWiper::secure_zero()` | `burners/ram_wiper.hpp` |

**Authority boundaries**: Fail-closed — returns `NO_WARRANT` if warrant or Green Light missing. Requires both warrant AND Green Light from ERM before executing.

### 3.4 UnixRelay (IPC Transport)

| Responsibility | Implementation | Location |
|----------------|---------------|----------|
| AF_UNIX IPC | `UnixRelay::start()` | `relay/unix_relay.cpp` |
| HMAC-SHA256 signing | `sign_wire_message()` | `relay/unix_relay.cpp` |
| HMAC verification | `verify_wire_message()` | `relay/unix_relay.cpp` |
| KEK derivation | `derive_kek()` | `daemon/sovereign_daemon.cpp` |
| Message routing | `on_message_` callback | `relay/unix_relay.cpp` |

**Authority boundaries**: Transport only — does not issue warrants or Green Lights. HMAC-SHA256 authenticated IPC. Fail-closed: invalid HMAC messages dropped.

### 3.5 PredatorGate (Token Validation Gate)

| Responsibility | Implementation | Location |
|----------------|---------------|----------|
| Token validation | `validate_flex()` | `burners/predator_gate.cpp` |
| Replay protection | Replay cache | `burners/predator_gate.cpp` |
| Fuel cost | `check_fuel()` | `burners/predator_gate.cpp` |
| Strike/Burn | `strike()`, `burn()` | `burners/predator_gate.cpp` |

**Authority boundaries**: Token validation only. Does not issue warrants or Green Lights. Fuel cost enforcement. Replay protection.

---

## 4. FLOW-MISSION AUTHORITY INTEGRATION

### 4.1 Integration Points

| FLOW-MISSION Component | PEU Integration | Authority Boundary |
|------------------------|----------------|--------------------|
| FLOW-MISSION daemon | LawGic, ERM, Buzzkill, UnixRelay | All enforcement through PEU |
| AI Integration | LawGic, ERM | AI suggestions must pass authority check |
| File operations | ERM (audit log) | File operations logged to ERM |
| Build/Test execution | Buzzkill (enforcement) | Build/test enforcement through Buzzkill |
| User actions | LawGic (3FA validation) | User actions require 3FA validation |

### 4.2 Integration Points (Detailed)

| FLOW-MISSION Action | PEU Component | Authority Check | Fail-Closed Behavior |
|---------------------|---------------|-------------------|----------------------|
| Start mission | LawGic (3FA validation) | Operator must be authenticated | Deny start if 3FA fails |
| Stop mission | LawGic (3FA validation) | Operator must be authenticated | Deny stop if 3FA fails |
| Execute enforcement | Buzzkill (warrant+GL check) | Requires warrant+GL from ERM | Deny enforcement if missing |
| Read file | ERM (audit log) | Log file access to ERM | Allow read (passive) |
| Write file | Buzzkill (enforcement) | Requires warrant+GL | Deny write if missing |
| Execute command | Buzzkill (enforcement) | Requires warrant+GL | Deny execution if missing |
| Modify configuration | LawGic (warrant issuance) | Requires warrant | Deny modification if no warrant |
| View audit log | ERM (read-only query) | No authorization required | Allow read (passive) |
| AI suggestion | Authority Gate | Must pass authority check | Deny if authority check fails |

### 4.3 Authority Gate Implementation

```
FLOW-MISSION Action Request
    │
    ▼
Authority Gate
    │
    ├─ Is AI suggestion? ──► YES ──► Apply additional scrutiny
    │                         │
    │                         ▼
    │                     Check provenance
    │                         │
    │                         ▼
    │                     Check confidence score
    │                         │
    │                         ▼
    │                     If confidence < 0.8: Deny
    │                         │
    │                         ▼
    │                     Check freshness
    │                         │
    │                         ▼
    │                     If stale: Deny
    │
    ├─ Is enforcement action? ──► YES ──► Check warrant+GL via ERM
    │                         │
    │                         ▼
    │                     Warrant valid? ──► NO ──► DENY
    │                         │
     └─ Is read operation? ──► YES ──► Allow (passive)
                                  │
                                  ▼
                              Allow action
```

---

## 5. NONCE AND REPLAY PROTECTION

### 5.1 Nonce Handling

| Component | Implementation | Location |
|-----------|---------------|----------|
| Nonce generation | `std::random_device` + `std::mt19937_64` | `token.cpp` |
| Nonce storage | `ReplayCache` (deque + map) | `security_utils.hpp` |
| Nonce validation | `check_and_store()` | `security_utils.hpp` |
| Nonce window | `NONCE_WINDOW_MS = 30000` (30 seconds) | `mesh_socket.hpp` |
| Nonce cache size | `NONCE_CACHE_MAX = 8192` | `mesh_socket.hpp` |

### 5.2 Replay Protection

| Attack | Protection Mechanism | Enforcement Point |
|--------|-------------------|-------------------|
| Replay attack | Nonce cache (30-second window) | UnixRelay, AuthFlow |
| Replay attack | ERM replay cache | ERM |
| Replay attack | Timestamp validation | AuthFlow |
| Man-in-the-middle | HMAC-SHA256 (KEK-derived) | UnixRelay |
| Replay attack | Token expiry | PredatorGate |

### 5.3 Nonce Lifecycle

```
Nonce Generation
    │
    ▼
Nonce Storage (ReplayCache)
    │
    ├─ Store nonce + timestamp
    │   (max 8192 entries, 30-second TTL)
    │
    ▼
Nonce Validation (check_and_store)
    │
    ├─ Check timestamp within window
    │   (|now - timestamp| <= 30 seconds)
    │
    ├─ Check nonce not already used
    │   (map lookup)
    │
    ├─ If valid: Store nonce, return true
    │
    └─ If invalid: Reject, return false
```

---

## 6. AUDIT INTEGRITY

### 6.1 Audit Log Structure

| Field | Type | Description |
|-------|------|-------------|
| timestamp | INTEGER | Event timestamp (epoch ms) |
| component | TEXT | Component name |
| action | TEXT | Action performed |
| actor | TEXT | User or system component |
| result | TEXT | Success/failure |
| details | TEXT | Additional details |
| signature | TEXT | HMAC-SHA256 signature |

### 6.2 Audit Events

| Event | Source | Authority Required |
|-------|--------|-------------------|
| Mission start | LawGic | 3FA validation |
| Mission stop | LawGic | 3FA validation |
| Enforcement execution | Buzzkill | Warrant + Green Light |
| File modification | ERM | Warrant + Green Light |
| Configuration change | LawGic | Warrant issuance |
| AI suggestion acceptance | Authority Gate | Authority check pass |
| AI suggestion rejection | Authority Gate | Authority check fail |
| Configuration access | ERM (read-only) | None |

### 6.3 Audit Integrity

| Mechanism | Implementation | Location |
|-----------|---------------|----------|
| HMAC-SHA256 signing | `compute_hmac_sha256()` | `security_utils.hpp` |
| Hash chain | Previous hash in each entry | `erm.cpp` |
| Tamper detection | Verify HMAC on read | `erm.cpp` |
| Append-only | No modification/deletion | `erm.cpp` |
| Persistent storage | Disk-based | `erm.cpp` |

---

## 7. FAIL-CLOSED BEHAVIOR

### 7.1 Fail-Closed Scenarios

| Scenario | Detection | Response |
|----------|-----------|----------|
| LawGic unavailable | Connection timeout | Deny all enforcement actions |
| ERM unavailable | Connection timeout | Deny all enforcement actions |
| Buzzkill unavailable | Connection timeout | Deny all enforcement actions |
| UnixRelay unavailable | Connection timeout | Deny all IPC operations |
| AuthFlow unavailable | Connection timeout | Deny all authentication |
| JudgeBridge unavailable | Connection timeout | Deny all Python Judge communication |
| Tecuani unavailable | Connection timeout | Deny all cross-sector coordination |
| Python Judge server down | Connection timeout | Deny all 3FA validation via Python |
| Python ERM server down | Connection timeout | Deny all ERM queries via Python |

### 7.2 Fail-Closed Implementation

```cpp
// Example: Enforcement action with fail-closed behavior
BuzzResult execute_enforcement(const std::string& target,
                               BuzzMode mode,
                               const char* reason,
                               int64_t now_ms) {
    // Step 1: Check warrant
    if (!erm_->has_warrant(target, now_ms)) {
        log("DENIED: No active warrant");
        return BuzzResult::NO_WARRANT;
    }
    
    // Step 2: Check Green Light
    if (!erm_->has_green_light(target, now_ms)) {
        log("DENIED: No green light");
        return BuzzResult::NO_WARRANT;
    }
    
    // Step 3: Execute enforcement
    return execute_zap(target, mode, reason, now_ms);
}
```

### 7.3 Degradation Modes

| Mode | Trigger | Behavior |
|------|---------|----------|
| Normal | All components available | Full operation |
| Degraded | One non-critical component unavailable | Continue with reduced functionality |
| Critical | LawGic, ERM, or Buzzkill unavailable | Deny all enforcement actions |
| Emergency | Multiple critical components unavailable | Enter emergency mode (read-only) |

---

## 8. RECOVERY BEHAVIOR

### 8.1 Recovery States

| State | Description | Entry Condition | Exit Condition |
|-------|-------------|-----------------|----------------|
| NORMAL | Normal operation | System startup | N/A |
| SUSPECTED_FAILURE | Anomaly detected | Error rate > threshold | Verification complete |
| FAILURE_VERIFICATION | Evidence collection | Suspected failure confirmed | Verification result |
| DEGRADED | Partial functionality | Verification: degraded | Recovery authorized |
| UNAVAILABLE | Required functionality unavailable | Verification: unavailable | Recovery authorized |
| RECOVERY_REQUESTED | Recovery proposed | Authorization requested | Authorization granted |
| AUTHORIZATION_PENDING | Authorization pending | Authorization requested | Authorization granted/denied |
| RECOVERY_AUTHORIZED | Recovery authorized | Authorization granted | Recovery started |
| RECOVERY_IN_PROGRESS | Recovery underway | Recovery started | Recovery complete/failed |
| POST_RECOVERY_VALIDATION | Validation after recovery | Recovery complete | Validation passed/failed |
| RECOVERED | Recovery complete | Validation passed | NORMAL |
| RECOVERY_FAILED | Recovery failed | Verification failed | QUARANTINED |
| QUARANTINED | Unresolved conditions | Recovery failed | Manual intervention |

### 8.2 Recovery Transitions

```
NORMAL ──(anomaly detected)──> SUSPECTED_FAILURE
SUSPECTED_FAILURE ──(evidence collected)──> FAILURE_VERIFICATION
FAILURE_VERIFICATION ──(evidence complete)──> DEGRADED/UNAVAILABLE
DEGRADED/UNAVAILABLE ──(recovery proposed)──> RECOVERY_REQUESTED
RECOVERY_REQUESTED ──(authorization pending)──> AUTHORIZATION_PENDING
AUTHORIZATION_PENDING ──(authorization granted)──> RECOVERY_AUTHORIZED
RECOVERY_AUTHORIZED ──(recovery started)──> RECOVERY_IN_PROGRESS
RECOVERY_IN_PROGRESS ──(recovery complete)──> POST_RECOVERY_VALIDATION
POST_RECOVERY_VALIDATION ──(validation passed)──> RECOVERED
POST_RECOVERY_VALIDATION ──(validation failed)──> RECOVERY_FAILED
RECOVERY_FAILED ──(escalation)──> QUARANTINED
QUARANTINED ──(manual intervention)──> RECOVERY_REQUESTED
```

### 8.3 Recovery Authorization

| Action | Authority Required | Enforcement Point |
|--------|-------------------|-------------------|
| Request recovery | LawGic (warrant issuance) | Requires warrant |
| Authorize recovery | LawGic (Green Light issuance) | Requires Green Light |
| Execute recovery | Buzzkill (enforcement) | Requires warrant+GL |
| Quarantine system | LawGic (warrant issuance) | Requires warrant |
| Release from quarantine | LawGic (Green Light issuance) | Requires Green Light |

---

## 9. SOURCE EVIDENCE INDEX

| Ref | File | Repository | Commit |
|-----|------|------------|--------|
| R-01 | `src/peu/src/rooms/room2_lawgic/room_core.cpp` | AI-FlowStation | `9f0d98f` |
| R-02 | `src/peu/src/burners/erm.cpp` | AI-FlowStation | `9f0d98f` |
| R-03 | `src/peu/src/burners/buzzkill.cpp` | AI-FlowStation | `9f0d98f` |
| R-04 | `src/peu/src/relay/unix_relay.cpp` | AI-FlowStation | `9f0d98f` |
| R-05 | `src/peu/src/burners/predator_gate.cpp` | AI-FlowStation | `9f0d98f` |
| R-06 | `src/peu/src/burners/ram_wiper.cpp` | AI-FlowStation | `9f0d98f` |
| R-07 | `src/peu/src/burners/scramble_boot.cpp` | AI-FlowStation | `9f0d98f` |
| R-08 | `src/peu/src/auth/auth_flow.cpp` | AI-FlowStation | `9f0d98f` |
| R-09 | `src/peu/src/auth/judge_bridge.cpp` | AI-FlowStation | `9f0d98f` |
| R-10 | `src/peu/src/burners/erm.hpp` | AI-FlowStation | `9f0d98f` |
| R-11 | `src/peu/src/security_utils.hpp` | AI-FlowStation | `9f0d98f` |

---

## 11. GAPS FOR FM-001-M

| Gap | Severity | Impact |
|-----|----------|--------|
| No authority gate implementation | HIGH | Cannot enforce AI authority boundaries |
| No nonce validation implementation | HIGH | Cannot prevent replay attacks |
| No audit integrity implementation | HIGH | Cannot verify audit log integrity |
| No recovery state machine | MEDIUM | Cannot manage recovery states |
| No fail-closed testing | MEDIUM | Cannot verify fail-closed behavior |

---

**End of Report FM-001-L — Sovereign Authority Integration Architecture**

**Authority Integration: LawGic (sole Green Light), ERM (passive store), Buzzkill (fail-closed enforcement), UnixRelay (HMAC-authenticated IPC), PredatorGate (token validation), ScrambleBoot (mesh rotation), AuthFlow (3FA), JudgeBridge (Python Judge). All AI suggestions must pass authority gate. Fail-closed: deny enforcement if warrant+GL missing. Recovery: latched until Founder release.**

**Next: FM-001-M — Benchmark Suite**