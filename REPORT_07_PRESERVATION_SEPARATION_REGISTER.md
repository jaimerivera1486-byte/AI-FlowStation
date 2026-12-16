# REPORT 07 — PRESERVATION AND SEPARATION REGISTER

**Mission:** PEU-FLEX-ARCH-ARCHAEOLOGY-001  
**Date:** 2026-12-13  
**Authority:** Founder — Sole Final Decision-Maker  

---

## 1. CLASSIFICATION FRAMEWORK

Each implementation classified per Founder Directive:

| Classification | Meaning |
|----------------|---------|
| **PRESERVE** | Working correctly, aligns with architecture, keep as-is |
| **ISOLATE** | Functional but architecturally misplaced; extract to separate module |
| **RECONNECT** | Broken connection; fix wiring without changing implementation |
| **RECONFIGURE** | Change parameters/wiring/role without rewriting core logic |
| **REBUILD** | Fundamentally wrong architecture; rewrite from scratch |
| **RETIRE** | Obsolete, superseded, or harmful; remove entirely |
| **FOUNDER DECISION REQUIRED** | Architectural ambiguity; requires explicit Founder ruling |

---

## 2. COMPONENT CLASSIFICATION REGISTER

### 2.1 Core PEU Components (AI-FlowStation/src/peu/)

| Component | File(s) | Classification | Reasoning |
|-----------|---------|----------------|-----------|
| **LawGic Core** | `rooms/room2_lawgic/room_core.h/cpp` | **RECONFIGURE** | Sole Judge design correct; fix BLOCKER-005 (boolean 3FA), remove Python Judge dependency |
| **TokenEngine** | `burners/token.hpp/cpp` | **PRESERVE** | Solid HMAC-SHA256, SecureBuffer, constant-time, secure wipe |
| **FlexToken struct** | `core/mesh_types.h` | **PRESERVE** | Canonical PEU FLEX definition |
| **PredatorGate** | `burners/predator_gate.hpp/cpp` | **PRESERVE** | Fuel-gated, constant-time, secure wipe, stats |
| **FuelFlow** | `burners/fuel_flow.hpp/cpp` | **PRESERVE** | 3/10 rule, zap system, regen, stats |
| **GateStats** | `burners/gate_stats.hpp/cpp` | **PRESERVE** | Atomic counters, critical detection |
| **Buzzkill** | `burners/buzzkill.hpp/cpp` | **PRESERVE** | Enforcement only, requires GL |
| **Room0 (SOC/Fuel)** | `room0/room0.hpp/cpp`, `room0_soc.hpp/cpp` | **RECONFIGURE** | Fix RoomStatus enum conflict, integrate ScrambleBoot key rotation, add SecureBuffer for TOTP passes |
| **UnixRelay** | `relay/unix_relay.hpp/cpp` | **RECONFIGURE** | Add Secretary message types (REGISTER, HEARTBEAT, ALARM, DISTRIBUTE, DELIVERY_ACK) |
| **AuthFlow** | `auth/auth_flow.hpp/cpp` | **RECONFIGURE** | Remove `judge_ruling_` callback to JudgeBridge; wire direct LawGic validation |
| **JudgeBridge** | `auth/judge_bridge.hpp/cpp` | **REBUILD** as **SecretaryAdapter** | Currently delegates judgment to Python; must become LawGic→Secretary comm adapter |
| **Python Judge** | `Sovereign_PEU/python/sovereign/judge_server.py` | **REBUILD** as **Secretary** | Remove all judgment logic; implement recording, distribution, ACK tracking |
| **Python ERM** | `erm_server.py` | **REBUILD** as **Evidence Relay** | Remove independent scoring; forward evidence to LawGic, relay decisions back |
| **ERM Bridge** | `integration/erm_bridge.hpp/cpp` | **RECONFIGURE** | Redirect from Python ERM → LawGic |
| **GreenLightTrigger** | `integration/green_light_trigger.hpp/cpp` | **PRESERVE** | Correct Warrant→GL→Buzzkill chain |
| **UnisitedCoin** | `core/mesh_types.h` (struct), `token.cpp` (mint/verify) | **PRESERVE** | Correct HMAC-SHA256, seed/master_key separation |
| **FCFlowCore** | `core/fc_flow_core.hpp/cpp` | **FOUNDER DECISION REQUIRED** | Autonomous token cycles (`room2_fuse`, `room3_decide`) conflict with LawGic sole Judge |
| **ScrambleBoot** | `burners/scramble_boot.hpp/cpp` | **RECONNECT** | Key rotation works but Room0 key vault not updated on rotation |
| **Room0 TOTP** | `room0/room0.hpp/cpp` | **PRESERVE** (post PEU-AUTH) | RFC 6238 compliant, HMAC signatures, replay protection, revocation |
| **AuthFlow TOTP Replay** | `auth_flow.cpp` | **PRESERVE** | Constant-time, 60s TTL, secure storage |
| **LawGic TOTP Replay** | `room_core.cpp` lines 1399-1414 | **REBUILD** | Currently stubs (`return false`) — must implement |
| **Rooms 1,3,4,5** | `daemon/rooms_init.cpp`, `rooms/*` | **REBUILD** | Missing implementations; required for 3FA completion |
| **UnixRelay Message Types** | `relay/unix_relay.hpp` | **RECONFIGURE** | Add Secretary message types (REGISTER, HEARTBEAT, ALARM, DISTRIBUTE, DELIVERY_ACK) |
| **JudgeBridge** | `auth/judge_bridge.hpp/cpp` | **REBUILD** → **SecretaryAdapter** | Wrong architecture (delegates judgment) |
| **Python Judge** | `judge_server.py` | **REBUILD** | Wrong authority (implements judgment) |
| **Python ERM** | `erm_server.py` | **REBUILD** | Independent scoring (judgment function) |
| **ERM Bridge** | `erm_bridge.cpp` | **RECONFIGURE** | Routes to Python (wrong target) |
| **FCFlowCore** | `core/fc_flow_core.hpp/cpp` | **FOUNDER DECISION REQUIRED** | `room2_fuse`, `room3_decide` are judgment-like |
| **ScrambleBoot ↔ Room0** | `scramble_boot.cpp` + `room0.cpp` | **RECONNECT** | Key rotation not updating Room0 key vault |
| **Rooms 1,3,4,5** | `rooms_init.cpp` empty, `rooms/*` missing | **REBUILD** | Missing implementations for 3FA callbacks |

---

### 2.2 Python Layer (Sovereign_PEU/python/sovereign/)

| Component | File | Classification | Reasoning |
|-----------|------|----------------|-----------|
| **judge_server.py** | `judge_server.py` | **REBUILD** → **Secretary** | Implements independent judgment (wrong authority) |
| **erm_server.py** | `erm_server.py` | **REBUILD** → **Evidence Relay** | Independent scoring (judgment function) |
| **run_servers.py** | `run_servers.py` | **PRESERVE** | Infrastructure only |
| **test_python_servers.py** | `test_python_servers.py` | **REBUILD** | Tests wrong authority behavior |

---

### 2.3 FC_FLOW- Components

| Component | Classification | Reasoning |
|-----------|----------------|-----------|
| **FlexToken (Pin B)** | **PRESERVE** (in FC_FLOW context) | Clean SHA-256 unkeyed, tick salt, libsodium |
| **UndisputedCoin (Pin A)** | **PRESERVE** (in FC_FLOW context) | Clean HMAC-SHA256, tick salt |
| **FCFlowCore** | **FOUNDER DECISION REQUIRED** | Autonomous token cycles may conflict with LawGic |
| **EightCV / Eight_Core_Velocity** | **PRESERVE** | Core 8CV implementation |
| **EvoFuse / Interceptor / LogicLock / Vortex / FlowStation** | **PRESERVE** | Module implementations |
| **Cross-validated Token (Pin B only)** | **PRESERVE** | Different purpose from PEU FLEX |

---

## 3. SEPARATION BOUNDARIES

### 3.1 Correct Separation (Post-Reconfiguration)

```
┌─────────────────────────────────────────────────────────────────┐
│                    AUTHORITY BOUNDARIES                          │
├─────────────────────────────────────────────────────────────────┤
│                                                                  │
│  ┌─────────────────────────────────────────────────────────┐   │
│  │                  LAWGIC (Room 2) — SOLE JUDGE            │   │
│  │  • 3FA Cryptographic Validation                          │   │
│  │  • Warrant Issuance                                      │   │
│  │  • Green Light Issuance                                  │   │
│  │  • Threat Scoring / Escalation                           │   │
│  │  • Court Score / Escalation Pipeline                     │   │
│  │  • Room Fall Protocol / Swarm Deployment                 │   │
│  │  • Override Processing (2 max)                           │   │
│  │  • Verdict Archive (Art.16)                              │   │
│  │  • Justice Log (HMAC-signed)                             │   │
│  │  • Ed25519 Signature Verification                        │   │
│  │  • Coin Replacement Approval                             │   │
│  │  • Revive Token Approval                                 │   │
│  │  • TOTP Replay Prevention                                │   │
│  └─────────────────────────────────────────────────────────┘   │
│                              │                                 │
│              ┌───────────────┴───────────────┐                │
│              ▼                               ▼                │
│  ┌─────────────────────┐         ┌─────────────────────┐     │
│  │  ROOM 0 — SOC/FUEL  │         │ PYTHON SECRETARY      │     │
│  │                     │         │ (Recorder/Distributor)│     │
│  │  • Key Vault        │         │                       │     │
│  │  • TOTP Pass Issue  │         │  • Record GL/Warrant  │     │
│  │  • TOTP Revocation  │         │  • Record Alarms      │     │
│  │  • SOC Intel Collect│         │  • Distribute to Rooms│     │
│  │  • Warrant Registry │         │  • Track DELIVERY_ACK │     │
│  │  • War Mode         │         │  • Room Registration  │     │
│  │  • Federal Warrants │         │  • Health Monitoring  │     │
│  └─────────────────────┘         └─────────────────────┘     │
│           │                             │                      │
│           └─────────────┬───────────────┘                      │
│                         ▼                                      │
│              ┌─────────────────────┐                           │
│              │   UNIX RELAY        │                           │
│              │ (Communication Bus) │                           │
│              └────────┬────────────┘                           │
│                       │                                        │
│       ┌───────────────┼───────────────┐                        │
│       ▼               ▼               ▼                        │
│  ┌─────────┐    ┌─────────┐    ┌─────────┐                   │
│  │ Room 1 │ │ Room 3 │ │ Room 4 │ │ Room 5 │  (Implement)    │
│  │(Gate)  │ │(Arsenal)│ │(Field) │ │(Vault) │                   │
│  └────────┘ └────────┘ └────────┘ └────────┘                   │
│                                                                  │
└─────────────────────────────────────────────────────────────────┘
```

### 3.2 Communication Boundaries

| Boundary | Current (Broken) | Correct |
|----------|------------------|---------|
| **LawGic → Python** | Direct judgment delegation | **LawGic → SecretaryAdapter → Python Secretary** |
| **JudgeBridge** | Delegates to Python Judge | **SecretaryAdapter** (LawGic → Secretary) |
| **AuthFlow → Judge** | Via JudgeBridge callback | **Direct LawGic validation** |
| **ERM Bridge** | → Python ERM (scoring) | → **LawGic** (scoring) |
| **Python Judge** | Independent judgment | **Secretary** (record, distribute, ACK) |
| **Python ERM** | Independent scoring | **Evidence Relay** (LawGic → Secretary) |
| **Rooms 1,3,4,5** | Missing | **Implement** with Relay callbacks |
| **UnixRelay** | Missing Secretary types | **Add 5 message types** |
| **ScrambleBoot → Room 0** | Not connected | **Key rotation integration** |

---

## 4. PRESERVATION PRIORITIES

### 4.1 Immediate Preservation (Do Not Touch)

| Component | Reason |
|-----------|--------|
| `TokenEngine` | Core crypto, correct |
| `PredatorGate` | Fuel-gated validation, correct |
| `FuelFlow` | Economics, zap, 3/10 rule correct |
| `GateStats` | Atomic stats, correct |
| `Buzzkill` | Enforcement only, correct |
| `GreenLightTrigger` | Warrant→GL→Buzzkill chain correct |
| `UndisputedCoin` | HMAC-SHA256, seed/master_key correct |
| `mesh_types.h` | Canonical type definitions |
| `RAMWiper` / `SecureBuffer` | Memory security correct |
| `FC_FLOW` FLEX (Pin B) | Clean SHA-256 unkeyed in its context |
| `FC_FLOW` UndisputedCoin (Pin A) | Correct HMAC-SHA256 in its context |

### 4.2 Conditional Preservation (Fix First)

| Component | Required Fix |
|-----------|--------------|
| LawGic Core | Fix `validate_3fa()` cryptographic verification |
| Room0 | Fix enum conflict, add SecureBuffer for TOTP, connect ScrambleBoot |
| UnixRelay | Add Secretary message types |
| AuthFlow | Remove JudgeBridge callback, wire direct LawGic |
| ScrambleBoot | Connect Room0 key rotation |
| ERM Bridge | Redirect to LawGic |
| FCFlowCore | **Founder Decision** — clarify authority |

---

## 4. ISOLATION CANDIDATES

| Component | Isolate To | Reason |
|-----------|------------|--------|
| FCFlowCore | Separate module | Authority ambiguity with LawGic |
| Python Judge (current) | Separate repo | Wrong authority, preserve for reference |
| Python ERM (current) | Separate repo | Wrong authority, preserve for reference |
| FC_FLOW FLEX/Pin B | Separate repo | Different crypto model, different context |

---

## 5. RETIRE CANDIDATES

| Component | Retire? | Replacement |
|-----------|---------|-------------|
| `JudgeBridge` (current) | ✅ YES | `SecretaryAdapter` |
| `Python Judge` (judgment logic) | ✅ YES | `Secretary` (rebuilt) |
| `Python ERM` (scoring logic) | ✅ YES | `Evidence Relay` (rebuilt) |
| `JudgeBridge` callback in AuthFlow | ✅ YES | Direct LawGic validation |
| `ERM Bridge → Python` | ✅ YES | `ERM Bridge → LawGic` |
| `LawGic boolean 3FA` | ✅ YES | Cryptographic `validate_3fa()` |
| `Room0` dual RoomStatus enums | ✅ YES | Unified `RoomStatus` |
| `Python Judge` callback wiring | ✅ YES | `SecretaryAdapter` wiring |

---

## 6. MIGRATION SEQUENCE

### Phase 1: Critical Security (Week 1-2)
1. Fix LawGic `validate_3fa()` cryptographic verification
2. Disable Python Judge authority (strip judgment logic)
3. Disable JudgeBridge delegation (wire LawGic direct)

### Week 2-3: Secretary Implementation
4. Build `SecretaryAdapter` (C++)
5. Rebuild Python `judge_server.py` as Secretary
6. Extend UnixRelay with Secretary message types
6. Wire LawGic → SecretaryAdapter

### Week 3-4: Missing Rooms & Integration
8. Implement Rooms 1, 3, 4, 5 with Relay callbacks
9. Wire ERM Bridge → LawGic (not Python)
9. Connect ScrambleBoot → Room0 key rotation
10. Implement LawGic TOTP replay prevention

### Week 4-5: Architecture Cleanup
11. Unify RoomStatus enums
12. Resolve FCFlowCore authority (Founder decision)
13. Complete Secretary delivery tracking (ACKs, retries)
14. Replace test suite (remove Python Judge tests)

---

## 6. RISK REGISTER

| Risk | Likelihood | Impact | Mitigation |
|------|------------|--------|------------|
| FCFlowCore authority conflict | HIGH | Architecture failure | Founder decision before Phase 2 |
| Python Judge HMAC sync | MEDIUM | Integration failure | Key derivation sync before Phase 2 |
| Room 0 enum migration | MEDIUM | Semantic errors | Parallel enum + migration shim |
| Rooms 1,3,4,5 implementation | HIGH | 3FA incomplete | Parallel implementation |
| Secretary delivery reliability | MEDIUM | Lost GL/Warrants | ACK tracking + retries |
| ScrambleBoot ↔ Room0 sync | LOW | Key rotation failure | Event-driven sync |

---

## 7. CONFIDENCE ASSESSMENT

| Classification | Confidence | Evidence |
|----------------|------------|----------|
| LawGic RECONFIGURE | CONFIRMED | BLOCKER-005 confirmed, Python Judge delegation confirmed |
| TokenEngine PRESERVE | CONFIRMED | Source code reviewed |
| PredatorGate PRESERVE | CONFIRMED | Implementation reviewed |
| JudgeBridge REBUILD | CONFIRMED | Delegates to Python Judge |
| Python Judge REBUILD | CONFIRMED | Independent validation/decision |
| FCFlowCore FOUNDER DECISION | STRONG EVIDENCE | `room2_fuse`, `room3_decide` judgment-like |
| Rooms 1,3,4,5 REBUILD | CONFIRMED | `rooms_init.cpp` empty, files missing |
| ScrambleBoot RECONNECT | CONFIRMED | Room0 key vault not updated |
| UnixRelay RECONFIGURE | CONFIRMED | Missing 5 Secretary message types |

---

**Report Generated:** 2026-12-13  
**Mission:** PEU-FLEX-ARCH-ARCHAEOLOGY-001  
**Authority:** Founder — Sole Final Decision-Maker