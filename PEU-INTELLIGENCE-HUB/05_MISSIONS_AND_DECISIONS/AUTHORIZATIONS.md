# AUTHORIZATIONS.md

## Authorization Records

**Mission**: AF-INTEL-HUB-001  
**Repository**: AI-FlowStation  
**Branch**: rebuild/peu-evidence-baseline (e660777)  
**Date**: 2026-12-08  

---

## Authorization Register

| Auth ID | Component | Authority | Scope | Granted By | Date | Status |
|---------|-----------|-----------|-------|------------|------|--------|
| AUTH-001 | PEU Sovereign Authority | Founder | Full sovereign authority over PEU | Founder | 2026-12-01 | GRANTED |
| AUTH-002 | LawGic Green Light Authority | Founder | Sole GL authority, warrants | Founder | 2026-12-01 | GRANTED |
| AUTH-003 | Buzzkill Enforcement Authority | Founder | Zero-tolerance enforcement | Founder | 2026-12-01 | GRANTED |
| AUTH-004 | Tecuani Independence | Founder | Local ops during disconnect | Founder | 2026-12-01 | GRANTED |
| AUTH-005 | FlowStation Bridge Request-Only | Founder | Request-only, no authority | Founder | 2026-12-01 | GRANTED |

---

## Authorization Details

### AUTH-001: PEU Sovereign Authority
- **Component**: Sovereign PEU (entire foundation)
- **Authority**: Final sovereign authority over all PEU operations
- **Scope**: All PEU modules, rooms, burners, coordination
- **Delegation**: None — Founder retains sole final authority
- **Evidence**: `docs/peu-rebuild/W3_PEU_AUTHORITY_AND_COMMAND_RECONSTRUCTION.md`

### AUTH-002: LawGic Green Light Authority
- **Component**: LawGic (Room 2 / 16_LawGic)
- **Authority**: Sole Green Light authority
- **Scope**: 3FA validation, warrant issuance, Green Light issuance, War Mode
- **Delegation**: None — LawGic is sole GL authority
- **Evidence**: `docs/peu-rebuild/W3_PEU_AUTHORITY_AND_COMMAND_RECONSTRUCTION.md`

### AUTH-003: Buzzkill Enforcement Authority
- **Component**: Buzzkill (Enforcement Executor)
- **Authority**: Zero-tolerance enforcement execution
- **Scope**: ZAP/HARD/NUKE modes, zero-tolerance self-defense
- **Constraint**: Requires valid GL + Warrant (except zero-tolerance)
- **Evidence**: `src/peu/src/burners/buzzkill.hpp/cpp`, 91 tests pass

### AUTH-004: Tecuani Independence
- **Component**: Tecuani Coordinator + Independence Engine
- **Authority**: Local operation preservation during FlowStation disconnect
- **Scope**: Local evidence, registry, recovery, verification, authority, decisions
- **Constraint**: Currently stubbed — requires implementation (FD-TEST-001)
- **Evidence**: `src/peu/src/w4_w3/tecuani_independence.hpp/cpp`

### AUTH-005: FlowStation Bridge Request-Only
- **Component**: FlowStation Bridge (C++ + Python)
- **Authority**: Request submission only
- **Scope**: `request_verification()`, `request_recovery()`, status queries
- **Constraint**: NO approval logic, NO enforcement, NO audit modification
- **Evidence**: `src/flowstation/peu_bridge/peu_bridge.hpp/cpp`, `__init__.py`

---

## Authority Boundary Enforcement

| Boundary | Enforcement Point | Status |
|----------|-------------------|--------|
| PEU → FlowStation | Bridge request-only interface | ✅ ENFORCED |
| FlowStation → PEU | No authority delegation | ✅ ENFORCED |
| LawGic → FlowStation | No GL delegation | ✅ ENFORCED |
| Buzzkill → FlowStation | No enforcement delegation | ✅ ENFORCED |
| Tecuani → FlowStation | No authority transfer | ✅ ENFORCED |

---

## Authorization Matrix

| Action | PEU | FlowStation | Tecuani | Operator |
|--------|-----|-------------|---------|----------|
| Issue Warrant | ✅ LAWGIC | ❌ | ❌ | ❌ |
| Issue Green Light | ✅ LAWGIC | ❌ | ❌ | ❌ |
| Execute Enforcement | ✅ BUZZKILL | ❌ | ⚡ ZERO TOL | ❌ |
| Validate 3FA | ✅ LAWGIC | ❌ | ❌ | ❌ |
| Score Evidence | ✅ ERM | ❌ | ❌ | ❌ |
| Authorize Recovery | ✅ RECOVERY | ❌ REQUESTS | ✅ LOCAL | ❌ |
| Local Ops (Disconnect) | ❌ | ❌ | ✅ LOCAL | ❌ |
| Submit Requests | ❌ | ✅ REQUESTS | ❌ | ❌ |
| Override PEU | ❌ | ❌ | ❌ | ❌ |
| PIN Management | ❌ | ❌ | ❌ | ✅ SOLE |

---

## Authorization Verification

| Auth ID | Verification Method | Status |
|---------|---------------------|--------|
| AUTH-001 | Code review: PEU has final decision in all paths | ✅ VERIFIED |
| AUTH-002 | Code review: LawGic sole GL, warrant, 3FA authority | ✅ VERIFIED |
| AUTH-003 | Code review: Buzzkill requires GL+Warrant, zero-tolerance only | ✅ VERIFIED |
| AUTH-004 | Code review: Tecuani local ops (stubbed) | ⚠️ PARTIAL |
| AUTH-005 | Code review: Bridge request-only, no decisions | ✅ VERIFIED |

---

## Pending Authorizations

| Auth ID | Required For | Blocking |
|---------|--------------|----------|
| FD-ARCH-001 | Bridge atomic writes | PENDING |
| FD-ARCH-002 | Bridge symlink validation | PENDING |
| FD-ARCH-003 | Request ID/deduplication | PENDING |
| FD-ARCH-004 | Bridge HMAC auth | PENDING |
| FD-SEC-001 | Bridge file locking | PENDING |
| FD-SEC-002 | Request limits/timeouts | PENDING |
| FD-TEST-001 | W3 unit tests | PENDING |
| FD-TEST-002 | Invariant test CI | PENDING |
| FD-TEST-003 | Failure reproduction tests | PENDING |
| FD-INT-001 | Bridge design review | PENDING |

---

**Authority**: Founder — Sole Final Decision-Maker  
**Classification**: FOUNDER-AUTHORIZED DOCUMENTATION  
**Document ID**: AUTHORIZATIONS.md