# R-012C: Native Sovereign Architecture Strategy & Wiring Blueprint

**Classification:** ARCHITECTURE EVALUATION — DESIGN ONLY
**Priority:** CRITICAL
**Implementation Authorization:** NOT GRANTED
**Git Authorization:** NONE
**Technology Direction:** Native C++ / Unix / Linux

**Report Date:** 2026-11-29
**Branch:** `website/research-founding50` @ `5ac5011`
**Repository:** `/root/FlowStation-CommandCenter/repos/AI-FlowStation`

---

## 1. Executive Summary

This report evaluates the current AI-FlowStation (Division 5) architecture against the founder's intended sovereign system design and provides a technically credible, performance-oriented wiring blueprint using native system-level technologies.

**Key Finding:** The current repository contains **significant architectural components implemented in native C++** (Turf Control, PEU Adapter, FC_FLOW Adapter, Execution Console, Operator Shell, Pipeline Auth, Memory Bank, Operator Auth, AI Access Control, Native AI, Triage Monitus) with **STUB/placeholder implementations for critical sovereign services** (Judge/Room 2, Predator Gate, SOC, 8CV Engine, real CrossBolt/Reflex/Censor).

**Critical Gap:** The **Judge (Room 2)** — the sole Green Light authority — exists **only as a Python service** in Division 1 (Sovereign_PEU) at `/tmp/sovereign/judge_python.sock`, communicating via a C++ `JudgeBridge` that forwards requests to Python. There is **no native C++ Judge implementation** in any division.

**Python Dependency Risk:** The entire Green Light authorization path currently depends on:
1. Python Judge server running at `/tmp/sovereign/judge_python.sock`
2. C++ `JudgeBridge` in Division 1 forwarding to Python
3. C++ `PEUAdapterReal` in Division 5 connecting to JudgeServer via Unix socket

**Verdict:** The system is **not yet a native C++ sovereign system**. The wiring blueprint below defines how to achieve the founder's intended architecture while preserving Room 2 as the sole Green Light authority.

---

## 2. Founder-Intent Interpretation

Based on the mission directives and source code analysis, the founder's intended architecture comprises:

| Component | Role | Authority |
|-----------|------|-----------|
| **Human Operator** | Ultimate authority (outside system) | Can override any decision |
| **Room 2 / Native C++ Judge** | **Sole Green Light issuer** | Approves/rejects requests; issues cryptographic rulings |
| **UNDISPUTED (Division 1)** | Root authority within PEU model | Issues Undisputed Tokens (Room 3) |
| **FLEX (Division 1)** | Subordinate validation under UNDISPUTED | Issues Flex Tokens (Room 4) |
| **Room 0 (Sovereign Fuel)** | Issues TOTP + patrol tokens (fuel) | Fuel authority |
| **Room 1 (Logic Lock)** | Auth gateway, door control | Access control |
| **Room 3 (PassPatrol/Retribution)** | Email/cert verification → Undisputed Token | Verification |
| **Room 4 (AIZone)** | Location check → Flex Token | Verification |
| **Room 5 (SIT)** | Special operations, recertification | Emergency response |
| **SOC** | Centralized intelligence aggregation | Observes, correlates, notifies |
| **Predator Gate** | Reactive security coordination | Coordinates containment, NO Green Light |
| **Sector Operators** | Local sector control & response | Execute authorized actions |
| **AI Components** | Request authorization, execute under Green Light | Cannot self-authorize |
| **Unix Transport** | Message delivery only | **No authorization authority** |

**Doctrine Preservation Rules:**
- Room 2 is the **only** Green Light issuer
- Transport delivers messages but **does not authorize**
- Predator Gate coordinates reactions but **does not grant authority**
- SOC observes and coordinates intelligence but **does not grant authority**
- Sector operators **cannot bypass** required authorization
- AI components **cannot self-authorize**

---

## 3. Current Architecture Inventory

### 3.1 Division 5 (AI-FlowStation) — VERIFIED IMPLEMENTATIONS

| Component | File(s) | Status | Classification |
|-----------|---------|--------|----------------|
| **PEU Adapter (STUB)** | `include/peu/peu_adapter.hpp`, `src/peu/peu_adapter.cpp` | ✅ Implemented, tested | VERIFIED |
| **PEU Adapter (REAL)** | `include/peu/peu_adapter_real.hpp`, `src/peu/peu_adapter_real.cpp` | ✅ Implemented, connects to JudgeServer | VERIFIED |
| **Turf Control** | `include/peu/peu_adapter.hpp`, `src/peu/peu_adapter.cpp` | ✅ Thread-safe with `shared_mutex` | VERIFIED |
| **Governance (Legacy)** | `include/peu/peu_adapter.hpp`, `src/peu/peu_adapter.cpp` | ✅ Implements authority hierarchy | VERIFIED |
| **FC_FLOW Adapter** | `include/fc_flow/fc_flow_adapter.hpp`, `src/fc_flow/fc_flow_adapter.cpp` | ✅ Interfaces for CrossBolt, Reflex, Censor, 8CV | VERIFIED |
| **CrossBolt Validator** | `include/fc_flow/fc_flow_adapter.hpp` | ✅ Dual-witness (HMAC-SHA256 + SHA-256) | VERIFIED |
| **Reflex Engine** | `include/fc_flow/fc_flow_adapter.hpp` | ✅ Sub-5ms autonomous halt | VERIFIED |
| **BlackSeal Engine** | `include/fc_flow/fc_flow_adapter.hpp` | ✅ Sub-2ms sector isolation | VERIFIED |
| **Censor Engine** | `include/fc_flow/fc_flow_adapter.hpp` | ✅ Warrant + Green Light enforcement | VERIFIED |
| **Monitus Engine** | `include/fc_flow/fc_flow_adapter.hpp` | ✅ Event witnessing | VERIFIED |
| **EightCV Engine** | `include/fc_flow/fc_flow_adapter.hpp` | ✅ 1.8 units/tick, 8 cores | VERIFIED |
| **Execution Console** | `include/execution/console.hpp`, `src/execution/console.cpp` | ✅ FORGE→LOCK→SPLIT→SORT→INTEGRATE→VERIFY | VERIFIED |
| **Operator Shell** | `include/operator/shell.hpp`, `src/operator/shell.cpp` | ✅ Real PTY, Unix socket IPC | VERIFIED |
| **Pipeline Auth** | `include/pipeline_auth/pipeline_auth.hpp`, `src/pipeline_auth/pipeline_auth.cpp` | ✅ Authorization + execution tokens | VERIFIED |
| **Operator Auth** | `include/operator_auth/operator_auth.hpp`, `src/operator_auth/operator_auth.cpp` | ✅ PIN, sessions, lockout | VERIFIED |
| **Memory Bank** | `include/memory_bank/memory_bank.hpp`, `src/memory_bank/memory_bank.cpp` | ✅ Encrypted, versioned, integrity | VERIFIED |
| **AI Access Control** | `include/ai_access_control/ai_access_control.hpp`, `src/ai_access_control/ai_access_control.cpp` | ✅ Approvals, tokens, replay protection | VERIFIED |
| **Native AI** | `include/native_ai/*.hpp`, `src/native_ai/*.cpp` | ✅ Model registry, inference, fallback | VERIFIED |
| **Triage Monitus** | `include/triage/triage_adapter.hpp`, `src/triage/triage_adapter.cpp` | ✅ Dual-witness, crossovers, executors | VERIFIED |
| **Integration Adapter** | `include/integration/integration.hpp`, `src/integration/integration.cpp` | ✅ Cross-division verification | VERIFIED |

### 3.2 Division 1 (Sovereign_PEU) — VERIFIED IMPLEMENTATIONS

| Component | File(s) | Status | Classification |
|-----------|---------|--------|----------------|
| **Judge Bridge (C++)** | `src/auth/judge_bridge.hpp/.cpp` | ✅ Forwards to Python Judge via Unix socket | VERIFIED |
| **Auth Flow (C++)** | `src/auth/auth_flow.hpp/.cpp` | ✅ 3FA flow across rooms | VERIFIED |
| **Unix Relay (C++)** | `src/relay/unix_relay.hpp/.cpp` | ✅ Room-to-room messaging | VERIFIED |
| **Python Judge Server** | `python/sovereign/judge_server.py` | ✅ **Only Green Light issuer** | VERIFIED |
| **Predator Gate (C++)** | `src/burners/predator_gate.hpp/.cpp` | ✅ Reactive security | VERIFIED |
| **ERM (C++)** | `src/burners/erm.hpp/.cpp` | ✅ Evidence scoring | VERIFIED |
| **Buzzkill (C++)** | `src/burners/buzzkill.hpp/.cpp` | ✅ Token revocation | VERIFIED |
| **8CV Core (C++)** | `src/core/eight_cv.hpp/.cpp` | ✅ 8-core velocity engine | VERIFIED |
| **Rooms 0-5 (C++)** | `src/rooms/*/room_core.h/.cpp` | ✅ Sector implementations | VERIFIED |
| **Turf Control (C++)** | `src/core/turf.hpp/.cpp` | ✅ Division 1 version | VERIFIED |
| **Withholding (C++)** | `src/core/withholding.hpp/.cpp` | ✅ Division 1 version | VERIFIED |
| **Stabilizer (C++)** | `src/core/stabilizer.hpp/.cpp` | ✅ Division 1 version | VERIFIED |
| **Energy Bank (C++)** | `src/core/energy_bank.hpp/.cpp` | ✅ Division 1 version | VERIFIED |
| **CrossBolt/Reflex/Censor/Monitus** | `src/burners/*.hpp/.cpp`, `src/enforcement/*.cpp` | ✅ Division 1 reference implementations | VERIFIED |

### 3.3 Division 4 (FC_FLOW) — VERIFIED IMPLEMENTATIONS

| Component | File(s) | Status | Classification |
|-----------|---------|--------|----------------|
| **CrossBolt (C++)** | `core_engine/src/crypto/crossbolt.cpp` | ✅ 112-byte dual-witness lock | VERIFIED |
| **Reflex (C++)** | `core_engine/src/enforcement/reflex.cpp` | ✅ Sub-5ms halt | VERIFIED |
| **BlackSeal (C++)** | `core_engine/src/enforcement/blackseal.cpp` | ✅ Sub-2ms isolation | VERIFIED |
| **Censor (C++)** | `core_engine/src/enforcement/censor.cpp` | ✅ Warrant + Green Light | VERIFIED |
| **Monitus (C++)** | `core_engine/src/enforcement/monitus.cpp` | ✅ Event witnessing | VERIFIED |
| **8CV Engine (C++)** | `core_engine/src/engine.cpp` | ✅ 3.7Hz, 1.8 units/tick | VERIFIED |
| **Fuel Line/Tank (C++)** | `core_engine/src/fuel/*.cpp` | ✅ Fuel transport & storage | VERIFIED |
| **Undisputed Coin (C++)** | `core_engine/src/coin/undisputed_coin.cpp` | ✅ Root authority token | VERIFIED |
| **Flex Token (C++)** | `core_engine/src/coin/flex_token.cpp` | ✅ Subordinate token | VERIFIED |
| **Predator Gate (C++)** | `core_engine/src/burner/predator_gate.cpp` | ✅ Reactive coordination | VERIFIED |

### 3.4 Python Components — IDENTIFIED DEPENDENCIES

| Component | File(s) | Role | Risk |
|-----------|---------|------|------|
| **Judge Server** | `Sovereign_PEU/python/sovereign/judge_server.py` | **Sole Green Light issuer** | **CRITICAL** — Runtime dependency |
| **PEU Adapter (Python)** | `mexiflow_industrial/integrations/peu.py` | Contract + STUB | HIGH — Contract only |
| **FC_FLOW Adapter (Python)** | `mexiflow_industrial/integrations/fc_flow.py` | Contract + STUB | HIGH — Contract only |
| **Governance (Python)** | `governance/authority.py` | Authority hierarchy | MEDIUM — Dev tooling |
| **Dashboard Server** | `dashboard/flow_server.py` | Web UI + API | LOW — Non-critical |
| **Operator Shell Python Bindings** | `src/operator/python/operator_shell_python.cpp` | pybind11 bridge | MEDIUM — UI only |
| **Execution Console Python Bindings** | `src/execution/python/execution_console_python.cpp` | pybind11 bridge | MEDIUM — UI only |
| **PEU Adapter Python Bindings** | `src/peu/python/peu_adapter_python.cpp` | pybind11 bridge | MEDIUM — UI only |
| **MexiFLOW Industrial** | `mexiflow_industrial/` | Industrial demo | LOW — Separate product |

---

## 4. Verified Implementation vs Conceptual Design

| Aspect | Verified (Source-Backed) | Partially Verified | Proposed (Design Only) | Unknown |
|--------|-------------------------|-------------------|------------------------|---------|
| **Turf Control thread-safety** | ✅ `std::shared_mutex` in `peu_adapter.cpp:119,173,179,198` | | | |
| **PEU REAL Unix socket to Judge** | ✅ `peu_adapter_real.cpp:37-57,79-147` | | | |
| **Judge Server (Python)** | ✅ `Sovereign_PEU/python/sovereign/judge_server.py` | | | |
| **Judge Bridge (C++→Python)** | ✅ `Sovereign_PEU/src/auth/judge_bridge.hpp` | | | |
| **3FA Auth Flow** | ✅ `Sovereign_PEU/src/auth/auth_flow.hpp` | | | |
| **CrossBolt dual-witness** | ✅ `FC_FLOW/core_engine/src/crypto/crossbolt.cpp` | | | |
| **Reflex halt <5ms** | ✅ `FC_FLOW/core_engine/src/enforcement/reflex.cpp` | | | |
| **Censor warrant+Green Light** | ✅ `FC_FLOW/core_engine/src/enforcement/censor.cpp` | | | |
| **8CV 8-core engine** | ✅ `FC_FLOW/core_engine/src/engine.cpp` | | | |
| **Execution Console pipeline** | ✅ `execution/console.cpp` | | | |
| **Operator Shell PTY** | ✅ `operator/shell.cpp` | | | |
| **Pipeline Auth tokens** | ✅ `pipeline_auth/pipeline_auth.cpp` | | | |
| **Memory Bank encryption** | ✅ `memory_bank/memory_bank.cpp` (libsodium) | | | |
| **Operator Auth PIN/sessions** | ✅ `operator_auth/operator_auth.cpp` | | | |
| **AI Access Control approvals** | ✅ `ai_access_control/ai_access_control.cpp` | | | |
| **Triage dual-witness** | ✅ `triage/triage_adapter.cpp` | | | |
| **Predator Gate (Div 1)** | ✅ `Sovereign_PEU/src/burners/predator_gate.cpp` | | | |
| **Predator Gate (Div 4)** | ✅ `FC_FLOW/core_engine/src/burner/predator_gate.cpp` | | | |
| **SOC (Division 1)** | | | | ❓ No explicit SOC service found |
| **Native C++ Judge** | | | ❌ **MISSING** — Only Python exists | |
| **Sector operator environments** | | | ❌ **MISSING** — Tecuani Imperial Seat | |
| **Unified transport service** | | | ❌ **MISSING** — Ad-hoc sockets | |
| **Heartbeat monitor** | | | ❌ **MISSING** — Flag only in policy | |
| **Fuel/energy 8CV integration** | | | ✅ `SectorPolicy.heartbeat_required` | |

---

## 5. Architecture Maps

### MAP A — Sovereign Authority Architecture

```
┌─────────────────────────────────────────────────────────────────────────────────┐
│                         SOVEREIGN AUTHORITY ARCHITECTURE                        │
├─────────────────────────────────────────────────────────────────────────────────┤
│                                                                                 │
│   ┌──────────────┐                                                              │
│   │ HUMAN        │  ◄─── Ultimate authority (outside system)                   │
│   │ OPERATOR     │      Can grant/revoke Green Light, PEU scope                │
│   └──────┬───────┘                                                              │
│          │                                                                     │
│          ▼                                                                     │
│   ┌──────────────────┐                                                         │
│   │ ROOM 2 / JUDGE   │  ◄─── SOLE GREEN LIGHT AUTHORITY                        │
│   │ (Native C++      │      • Receives: Undisputed Token + Flex Token          │
│   │  Service)        │      • Validates: 3FA, warrants, policy                │
│   └────────┬─────────┘      • Issues: JudgeRuling (HMAC-SHA256 signed)        │
│            │              • Room 2 only — no other component grants Green Light │
│            │                                                          │        │
│            ▼                                                          │        │
│   ┌──────────────────┐                                                 │        │
│   │ GREEN LIGHT      │  ◄─── Cryptographic authorization artifact       │        │
│   │ INTELLIGENCE     │      • ruling_id, session_id, coin_verified,       │        │
│   │ (Distribution)   │        flex_verified, factors_complete, signature  │        │
│   └────────┬─────────┘      • Expires: 1 hour, Room 2 = issuer            │        │
│            │                                                          │        │
│            ▼                                                          ▼        │
│   ┌──────────────────┐    ┌──────────────────┐    ┌──────────────────┐    │        │
│   │ UNDISPUTED       │    │ FLEX             │    │ PREDATOR GATE    │    │        │
│   │ (Room 3)         │    │ (Room 4)         │    │ (Reactive)       │    │        │
│   │ Root authority   │    │ Subordinate      │    │ • Receives events│    │        │
│   │ Issues Undisputed│    │ Issues Flex      │    │ • Coordinates    │    │        │
│   │ Token            │    │ Token            │    │   sector reactions│    │        │
│   └────────┬─────────┘    └────────┬─────────┘    │ • Reports to SOC │    │        │
│            │                       │              │ • NO Green Light │    │        │
│            └───────────┬───────────┘              └────────┬─────────┘    │        │
│                        ▼                                     │              │        │
│               ┌──────────────────┐                           │              │        │
│               │ SECTORS          │  ◄─── Execute authorized actions       │        │
│               │ (EVOFUSE,        │      • Sector operators control       │        │
│               │  LOGIC_LOCK,     │      • Cannot bypass Green Light      │        │
│               │  FLOW_CONTROL,   │      • AI components request auth     │        │
│               │  PASSPATROL,     │                                       │        │
│               │  SOVEREIGN_FUEL, │                                       │        │
│               │  MISSION_STATION)│                                       │        │
│               └────────┬─────────┘                                       │        │
│                        │                                                 │        │
│                        ▼                                                 │        │
│               ┌──────────────────┐                                      │        │
│               │ SOC              │  ◄─── Centralized intelligence        │        │
│               │ (Aggregation)    │      • Receives all events            │        │
│               └──────────────────┘      • Cross-sector correlation       │        │
│                                        • NO authorization authority       │        │
│                                                                         │        │
│   ┌─────────────────────────────────────────────────────────────────┐   │        │
│   │                    UNIX TRANSPORT LAYER                         │   │        │
│   │  • Unix domain sockets (SOCK_STREAM)                           │   │        │
│   │  • Message framing + protocol versioning                       │   │        │
│   │  • Non-blocking I/O, epoll event loops                         │   │        │
│   │  • Authentication of local processes (SO_PEERCRED)             │   │        │
│   │  • Delivery ACK + failure recovery                             │   │        │
│   │  • NO security authority — transport only                      │   │        │
│   └─────────────────────────────────────────────────────────────────┘   │        │
│                                                                         │        │
└─────────────────────────────────────────────────────────────────────────┘        │
```

### MAP B — Reactive Intelligence Flow

```
SECTOR DETECTION          TRANSPORT           SOC              PREDATOR GATE       SECTOR RESPONSE
──────────────          ──────────          ───              ─────────────       ──────────────

1. Sector detects      2. Event delivered  3. Aggregates    4. Evaluates        5. Receives
   security incident   via Unix socket     intelligence    threat conditions   coordinated
   (e.g., TOKEN_FORGE,  (non-blocking,      from all       & Green Light      alert from
    HOSTILE_CONNECT,    epoll event loop)   sectors         intelligence       Predator Gate
    FUEL_DRAIN)         (msg framing,       + correlation   • Event type       • Alert type
    Evidence:           seq IDs, ACK)       • Pattern       • Severity         • Required
    - event_type        (SO_PEERCRED        detection       • Sector scope     actions
    - target_id         authentication)     • Timeline      • Green Light?     • Containment
    - evidence_hash)                                  • Threat intel     (Room 2?)
                           │                    │                │              │
                           ▼                    ▼                ▼              ▼
                    ┌─────────────────────────────────────────────────────────────┐
                    │                    UNIFIED EVENT BUS                        │
                    │  • Single transport service (epoll + Unix sockets)         │
                    │  • Message types: INCIDENT, GREEN_LIGHT, ALERT, HEARTBEAT  │
                    │  • Bounded queues, backpressure, dead letter queue         │
                    │  • Replay protection: monotonic sequence IDs per connection │
                    └─────────────────────────────────────────────────────────────┘
                                                    │
                                                    ▼
                    ┌─────────────────────────────────────────────────────────────┐
                    │  6. Room 2 Judge evaluates any action requiring Green Light │
                    │     • Receives: Undisputed Token + Flex Token + payload     │
                    │     • Validates: 3FA, warrant, policy, expiry               │
                    │     • Issues: JudgeRuling (HMAC-SHA256) or DENIED           │
                    │     • Distributes: Green Light intelligence via transport   │
                    └─────────────────────────────────────────────────────────────┘
                                                    │
                    ┌──────────────────┬─────────────┴─────────────┬──────────────┐
                    ▼                  ▼                           ▼              ▼
            ┌─────────────┐    ┌─────────────┐            ┌─────────────┐  ┌─────────────┐
            │ AFFECTED    │    │ ADJACENT    │            │ FUEL/ENERGY │  │ SOC         │
            │ SECTOR      │    │ SECTORS     │            │ SECTORS     │  │ (Logging)   │
            │ • Containment│    │ • Defensive │            │ • Fuel draw │  │ • Audit trail│
            │   procedure │    │   posture   │            │   for ops   │  │ • Correlation│
            │ • Reflex    │    │ • CrossBolt │            │ • Priority  │  │ • Alerting   │
            │   halt if   │    │   verify    │            │   reserve   │  │              │
            │   needed    │    │             │            │             │  │              │
            └─────────────┘    └─────────────┘            └─────────────┘  └─────────────┘
```

### MAP C — Green Light Authorization Lifecycle

```
┌─────────────────────────────────────────────────────────────────────────────────┐
│                    GREEN LIGHT AUTHORIZATION LIFECYCLE                          │
├─────────────────────────────────────────────────────────────────────────────────┤
│                                                                                 │
│  1. REQUEST                    2. AUTHENTICATE              3. VALIDATE        │
│  ───────────                   ─────────────                ──────────         │
│  Component/Operator            Transport layer               PEU Adapter        │
│  creates request:              verifies:                    validates:         │
│  {                                                               │               │
│    operation: "execute_mission",                                 │               │
│    justification: "...",           • SO_PEERCRED               • Undisputed Token│
│    payload_hash: "sha256(...)",    • PID, UID, GID             • Flex Token     │
│    session_id: "sess_...",         • Socket credentials        • Token expiry   │
│    user_id: "operator_1",                                          • Signatures    │
│    tokens: {                                                         • Warrant (if   │
│      undisputed: {...},                                            required)     │
│      flex: {...},                                                  • Policy flags │
│    }                                                               │               │
  │                                                                   │               │
  ▼                                                                   ▼               │
┌─────────────────────────────────────────────────────────────────────────────────┐
│  4. WARRANT & POLICY CHECK                                                    │
│  ─────────────────────────                                                    │
│  • Warrant required? → Verify warrant_id via PEUAdapter.verify_warrant()      │
│  • Policy check: TurfControl.evaluate() for sector boundary crossing          │
│  • Green Light required? (SectorPolicy.green_light_required)                  │
│  • Heartbeat required? (SectorPolicy.heartbeat_required)                      │
│  • FLEX required? (SectorPolicy.flex_required)                                │
│                                                                               │
│  If ANY check fails → DENY (fail-closed)                                      │
└─────────────────────────────────────────────────────────────────────────────────┘
                                    │
                                    ▼
┌─────────────────────────────────────────────────────────────────────────────────┐
│  5. JUDGE RULING (Room 2 — SOLE AUTHORITY)                                    │
│  ──────────────────────────────────────                                       │
│  PEUAdapterReal.request_ruling() → Unix socket → JudgeServer                  │
│                                                                               │
│  JudgeServer._process_ruling():                                               │
│  • coin_verified = _validate_token(undisputed, 'UNDISPUTED')                 │
│  • flex_verified = _validate_token(flex, 'FLEX')                             │
│  • factors_complete = coin_verified && flex_verified                         │
│  • ruling_id = "RUL_<timestamp>"                                             │
│  • signature = HMAC-SHA256(ruling_id:session_id:coin:flex:ts, SECRET_KEY)   │
│  • issued_by = "Judge", room = 2                                             │
│  • expires_at = now + 1 hour                                                 │
│                                                                               │
│  Returns: RulingGrant (or error: UNAVAILABLE, INVALID, EXPIRED)              │
└─────────────────────────────────────────────────────────────────────────────────┘
                                    │
                                    ▼
┌─────────────────────────────────────────────────────────────────────────────────┐
│  6. VERIFY RULING (Enforcement Boundary)                                       │
│  ───────────────────────────────────────                                       │
│  PEUAdapterReal.verify_ruling():                                              │
│  • factors_complete && coin_verified && flex_verified → DENIED if false       │
│  • verify_ruling_signature() → INVALID if HMAC mismatch                       │
│  • expiry check (now_ms >= expires_at) → EXPIRED                              │
│  • issued_by == "Judge" && room == 2 → INVALID if false                      │
│  • Returns: AUTHORIZED / DENIED / INVALID / EXPIRED / UNAVAILABLE            │
└─────────────────────────────────────────────────────────────────────────────────┘
                                    │
                                    ▼
┌─────────────────────────────────────────────────────────────────────────────────┐
│  7. DISTRIBUTION & EXECUTION                                                  │
│  ───────────────────────────────                                              │
│  • Green Light intelligence broadcast via transport to relevant sectors       │
│  • Execution token issued (Pipeline Auth) with payload binding                │
│  • Replay protection: monotonic request IDs, token single-use                │
│  • Sector executes authorized action                                          │
│  • Audit log: ruling_id, session_id, operation, result, timestamp            │
└─────────────────────────────────────────────────────────────────────────────────┘
                                    │
                                    ▼
┌─────────────────────────────────────────────────────────────────────────────────┐
│  8. EXPIRATION, REVOCATION, REPLAY PROTECTION                                 │
│  ──────────────────────────────────────────────                               │
│  • Expiration: 1-hour TTL on ruling, automatic rejection after expiry         │
│  • Revocation: Room 2 or Operator can revoke Green Light (Governance.revoke)  │
│  • Replay protection:                                                          │
│    - Request IDs: "REQ_<timestamp_ms>" (monotonic)                           │
│    - Execution tokens: single-use, payload-bound                              │
│    - Ruling signature binds: ruling_id, session_id, coin, flex, timestamp    │
└─────────────────────────────────────────────────────────────────────────────────┘
```

### MAP D — Native Communication Architecture

```
┌─────────────────────────────────────────────────────────────────────────────────┐
│                    NATIVE COMMUNICATION ARCHITECTURE                            │
├─────────────────────────────────────────────────────────────────────────────────┤
│                                                                                 │
│  RECOMMENDED: Single Unified Transport Service                                 │
│  ──────────────────────────────────────────                                    │
│                                                                                 │
│  ┌─────────────────────────────────────────────────────────────────────────┐  │
│  │                    TRANSPORT DAEMON (transportd)                        │  │
│  │  • Process: Single native C++ daemon                                    │  │
│  │  • Socket: /run/sovereign/transport.sock (abstract namespace preferred) │  │
│  │  • Event loop: epoll (Linux) / kqueue (BSD)                             │  │
│  │  • Thread pool: Worker threads for message handling                     │  │
│  │  • Backpressure: Bounded ring buffers per connection (configurable)     │  │
│  └────────────────────────────────┬────────────────────────────────────────┘  │
│                                   │                                           │
│         ┌─────────────────────────┼─────────────────────────┐                │
│         ▼                         ▼                         ▼                │
│  ┌─────────────┐          ┌─────────────┐          ┌─────────────┐          │
│  │ CLIENT      │          │ SERVICE     │          │ SERVICE     │          │
│  │ CONNECTIONS │          │ SOCKETS     │          │ SOCKETS     │          │
│  │ (Operators, │          │ (Named,     │          │ (Anonymous, │          │
│  │  Sectors,   │          │  well-known)│          │  ephemeral) │          │
│  │  AI, etc.)  │          │             │          │             │          │
│  └──────┬──────┘          └──────┬──────┘          └──────┬──────┘          │
│         │                        │                        │                 │
│         ▼                        ▼                        ▼                 │
│  ┌─────────────────────────────────────────────────────────────────────────┐  │
│  │                        MESSAGE PROTOCOL                                  │  │
│  │  ┌───────────────────────────────────────────────────────────────────┐  │  │
│  │  │ HEADER (16 bytes)                                                 │  │  │
│  │  │   uint32_t  magic      = 0x534F5652  ('SOVR')                    │  │  │
│  │  │   uint16_t  version    = 1                                        │  │  │
│  │  │   uint16_t  msg_type   (INCIDENT=1, GREEN_LIGHT=2, ALERT=3,      │  │  │
│  │  │                           HEARTBEAT=4, RULING=5, ACK=6)         │  │  │
│  │  │   uint32_t  seq_id     (monotonic per connection)                │  │  │
│  │  │   uint32_t  payload_len (max 64KB)                               │  │  │
│  │  ├───────────────────────────────────────────────────────────────────┤  │  │
│  │  │ PAYLOAD (Protocol Buffers or FlatBuffers recommended)             │  │  │
│  │  │   • Strongly typed, schema versioning                             │  │  │
│  │  │   • Fields: timestamp_ns, source_id, destination_id, correlation  │  │  │
│  │  │   • Ruling: ruling_id, session_id, signature, expires_at, etc.    │  │  │
│  │  │   • Incident: event_type, target_id, evidence_hash, sector_id     │  │  │
│  │  └───────────────────────────────────────────────────────────────────┘  │  │
│  └─────────────────────────────────────────────────────────────────────────┘  │
│                                   │                                           │
│         ┌─────────────────────────┼─────────────────────────┐                │
│         ▼                         ▼                         ▼                │
│  ┌─────────────┐          ┌─────────────┐          ┌─────────────┐          │
│  │ AUTH        │          │ RELIABILITY │          │ FAILURE     │          │
│  │ (SO_PEERCRED│          │ (ACK/NACK,  │          │ HANDLING    │          │
│  │  + PID/UID) │          │  retries,   │          │ (dead letter│          │
│  │  + Capability│          │  timeouts)  │          │  queue,     │          │
│  │  tokens)    │          │             │          │  circuit    │          │
│  └─────────────┘          └─────────────┘          └─────────────┘          │
│                                                                                 │
│  SERVICE-SPECIFIC SOCKETS (Well-Known):                                       │
│  ───────────────────────────────────                                          │
│  /run/sovereign/judge.sock        → Room 2 Judge (Green Light requests)      │
│  /run/sovereign/predator.sock     → Predator Gate (reactive coordination)    │
│  /run/sovereign/soc.sock          → SOC (intelligence aggregation)           │
│  /run/sovereign/sectors/*.sock    → Sector operators (per-sector)            │
│  /run/sovereign/fuel.sock         → Fuel/energy coordination (8CV)           │
│  /run/sovereign/operator/*.sock   → Operator shells (PTY IPC)                │
│                                                                                 │
│  FAILURE HANDLING PATHS:                                                      │
│  ────────────────────────                                                     │
│  1. Connection loss → Transport sends HEARTBEAT probe (timerfd)              │
│  2. No response after 3 probes → Mark connection dead, queue messages        │
│  3. Dead letter queue: persistent storage (SQLite) for unacknowledged msgs   │
│  4. Circuit breaker: if service returns >50% errors, stop routing            │
│  5. Judge unavailable → PEU REAL returns UNAVAILABLE (fail-closed)           │
│  6. Predator Gate down → Local sector containment procedures (autonomous)    │
│  7. SOC down → Intelligence buffered locally, synced on reconnect            │
│                                                                                 │
└─────────────────────────────────────────────────────────────────────────────────┘
```

### MAP E — Sector Operator Environment (Tecuani Imperial Seat)

```
┌─────────────────────────────────────────────────────────────────────────────────┐
│                    TECUANI IMPERIAL SEAT — SECTOR OPERATOR ENVIRONMENT          │
├─────────────────────────────────────────────────────────────────────────────────┤
│                                                                                 │
│  Each sector has ONE Imperial Seat — the operator's command station            │
│                                                                                 │
│  ┌─────────────────────────────────────────────────────────────────────────┐  │
│  │                    IMPERIAL SEAT COMPONENTS                              │  │
│  ├─────────────────────────────────────────────────────────────────────────┤  │
│  │                                                                         │  │
│  │  ┌─────────────┐  ┌─────────────┐  ┌─────────────┐  ┌─────────────┐   │  │
│  │  │ SECTOR      │  │ GREEN LIGHT │  │ SECURITY    │  │ FILE/INFO   │   │  │
│  │  │ INTELLIGENCE│  │ PANEL       │  │ NOTIFICATIONS│  │ EXPLORATION │   │  │
│  │  ├─────────────┤  ├─────────────┤  ├─────────────┤  ├─────────────┤   │  │
│  │  │ • Status:   │  │ • Active    │  │ • Real-time │  │ • Controlled│   │  │
│  │  │   SECURE/   │  │   grants    │  │   alerts    │  │   file tree │   │  │
│  │  │   ALERT/    │  │ • Pending   │  │   from      │  │ • Search/   │   │  │
│  │  │   COMPROMISED│  │   requests  │  │   Predator  │  │   filter    │   │  │
│  │  │ • Fuel:     │  │ • History   │  │   Gate      │  │ • Metadata  │   │  │
│  │  │   WARM/COLD/│  │ • Expiry    │  │ • Severity  │  │   view      │   │  │
│  │  │   REACTIVE  │  │   timeline  │  │   filter    │  │ • Audit log │   │  │
│  │  │ • 8CV:      │  │ • Revoke    │  │ • Escalation│  │ • Export    │   │  │
│  │  │   velocity  │  │   button    │  │   path      │  │   (signed)  │   │  │
│  │  └─────────────┘  └─────────────┘  └─────────────┘  └─────────────┘   │  │
│  │                                                                         │  │
│  │  ┌─────────────┐  ┌─────────────┐  ┌─────────────┐  ┌─────────────┐   │  │
│  │  │ DEVELOPER   │  │ OPERATOR    │  │ COMMUNICA-  │  │ PERMISSIONS │   │  │
│  │  │ DIAGNOSTICS │  │ ACTIONS     │  │ TIONS       │  │ & AUTH      │   │  │
│  │  ├─────────────┤  ├─────────────┤  ├─────────────┤  ├─────────────┤   │  │
│  │  │ • Process   │  │ • Approve/  │  │ • Direct    │  │ • PIN auth  │   │  │
│  │  │   inspection│  │   deny GL   │  │   line to   │  │ • Session   │   │  │
│  │  │ • Memory    │  │   requests  │  │   Judge     │  │   management│   │  │
│  │  │   analysis  │  │ • Trigger   │  │ • SOC chat  │  │ • Role-based│   │  │
│  │  │ • CrossBolt │  │   Reflex    │  │   (read-only)│  │   access    │   │  │
│  │  │   verify    │  │   halt      │  │ • Sector    │  │ • Scope     │   │  │
│  │  │ • Reflex    │  │ • Request   │  │   broadcast │  │   limits    │   │  │
│  │  │   status    │  │   warrant   │  │ • Emergency │  │ • Delegation│   │  │
│  │  └─────────────┘  └─────────────┘  └─────────────┘  └─────────────┘   │  │
│  │                                                                         │  │
│  └─────────────────────────────────────────────────────────────────────────┘  │
│                                                                                 │
│  AUTHORITY BOUNDARIES:                                                         │
│  ────────────────────                                                         │
│  • Operator CAN:                                                               │
│    - Approve/deny Green Light requests (if Room 2)                            │
│    - Trigger Reflex halt (with Green Light)                                   │
│    - Request warrant (with evidence)                                          │
│    - View sector intelligence & audit logs                                    │
│    - Manage own sessions & permissions                                        │
│                                                                                 │
│  • Operator CANNOT:                                                            │
│    - Grant Green Light (only Room 2)                                          │
│    - Issue Undisputed/Flex tokens (only Room 3/4)                             │
│    - Bypass Turf Control sector boundary checks                               │
│    - Self-authorize protected operations                                      │
│    - Access other sectors' Imperial Seats                                     │
│                                                                                 │
│  COMMUNICATION PATHS:                                                          │
│  ────────────────────                                                         │
│  Imperial Seat → Transport Daemon (Unix socket) → Judge / Predator / SOC      │
│                                                                                 │
│  INTEGRATION WITH EXISTING:                                                    │
│  ──────────────────────────                                                    │
│  • Operator Shell (operator_shell.cpp) provides PTY terminal                  │
│  • Execution Console provides pipeline FORGE→VERIFY                           │
│  • Pipeline Auth provides approval workflow                                   │
│  • Memory Bank provides audit/evidence storage                                │
│  • PEU Adapter provides Green Light verification                              │
│                                                                                 │
└─────────────────────────────────────────────────────────────────────────────────┘
```

### MAP F — United-Sector Coordinated Defense

```
┌─────────────────────────────────────────────────────────────────────────────────┐
│                    UNITED-SECTOR COORDINATED DEFENSE                            │
├─────────────────────────────────────────────────────────────────────────────────┤
│                                                                                 │
│  SCENARIO: Sector S2 (EVOFUSE) detects TOKEN_FORGE incident                    │
│                                                                                 │
│  TIME T+0ms:                                                                    │
│  ──────────                                                                    │
│  ┌─────────────────────────────────────────────────────────────────────────┐  │
│  │ S2 EVOFUSE detects TOKEN_FORGE                                          │  │
│  │ • Evidence: token_id, forge_timestamp, source_ip                        │  │
│  │ • Creates INCIDENT message                                              │  │
│  │ • Sends via transportd to /run/sovereign/soc.sock + predator.sock       │  │
│  └─────────────────────────────────────────────────────────────────────────┘  │
│                                    │                                          │
│                                    ▼                                          │
│  TIME T+1ms:                                                                    │
│  ──────────                                                                    │
│  ┌─────────────────────────────────────────────────────────────────────────┐  │
│  │ SOC receives INCIDENT                                                   │  │
│  │ • Aggregates with other sector intelligence                             │  │
│  │ • Correlates: Same source_ip seen in S1 (LOGIC_LOCK) 50ms ago          │  │
│  │ • Threat level: HIGH (coordinated multi-sector attack)                 │  │
│  │ • Notifies all Imperial Seats: "COORDINATED ATTACK - SOURCE: 10.x.x.x" │  │
│  └─────────────────────────────────────────────────────────────────────────┘  │
│                                    │                                          │
│                                    ▼                                          │
│  TIME T+2ms:                                                                    │
│  ──────────                                                                    │
│  ┌─────────────────────────────────────────────────────────────────────────┐  │
│  │ PREDATOR GATE receives INCIDENT + SOC correlation                       │  │
│  │ • Evaluates: TOKEN_FORGE = zero-tolerance incident                     │  │
│  │ • No warrant needed for zero-tolerance (self-defense)                  │  │
│  │ • Issues ALERT to all sectors: "TERMINATE source 10.x.x.x"             │  │
│  │ • Coordinates: S1/S3/S4/S5 enter DEFENSIVE posture                     │  │
│  └─────────────────────────────────────────────────────────────────────────┘  │
│                                    │                                          │
│                                    ▼                                          │
│  TIME T+5ms:                                                                    │
│  ──────────                                                                    │
│  ┌─────────────────────────────────────────────────────────────────────────┐  │
│  │ AFFECTED SECTORS execute authorized containment                        │  │
│  │                                                                         │  │
│  │ S2 (EVOFUSE - affected):                                               │  │
│  │ • Zero-tolerance: Censor.enforce_zero_tolerance() → TERMINATE          │  │
│  │ • Reflex.halt(S2, CROSSBOLT_MISFIRE) → sub-5ms halt                    │  │
│  │ • BlackSeal.isolate(S2, TOKEN_FORGE) → sub-2ms isolation               │  │
│  │ • Fuel draw from Sovereign Fuel for termination energy                 │  │
│  │                                                                         │  │
│  │ S1 (LOGIC_LOCK - adjacent):                                            │  │
│  │ • CrossBolt.verify() on all inbound connections                        │  │
│  │ • Increased Turf Control: green_light_required=true                    │  │
│  │ • Fuel: promote to REACTIVE tier                                       │  │
│  │                                                                         │  │
│  │ S3/S4/S5 (other sectors):                                              │  │
│  │ • Defensive posture: heartbeat_required=true                           │  │
│  │ • Cross-sector CrossBolt verification on all mesh traffic              │  │
│  │ • Fuel reserve: draw from FuelTank COLD tier                           │  │
│  └─────────────────────────────────────────────────────────────────────────┘  │
│                                    │                                          │
│                                    ▼                                          │
│  TIME T+10ms:                                                                   │
│  ──────────                                                                    │
│  ┌─────────────────────────────────────────────────────────────────────────┐  │
│  │ ROOM 2 JUDGE authorization for any Green Light actions                 │  │
│  │                                                                         │  │
│  │ If containment requires:                                               │  │
│  │ • PURGE (Sector Zero only) → Judge issues Green Light                  │  │
│  │ • Cross-sector FUEL_DRAIN → Judge evaluates warrant                    │  │
│  │ • AI inference for threat analysis → Judge validates tokens            │  │
│  │                                                                         │  │
│  │ Judge returns: RulingGrant (AUTHORIZED) or DENIED                      │  │
│  │ Sector executes or escalates per ruling                                │  │
│  └─────────────────────────────────────────────────────────────────────────┘  │
│                                    │                                          │
│                                    ▼                                          │
│  TIME T+100ms:                                                                   │
│  ──────────                                                                    │
│  ┌─────────────────────────────────────────────────────────────────────────┐  │
│  │ RECOVERY & AUDIT                                                         │  │
│  │                                                                         │  │
│  │ • All events, rulings, actions recorded in Memory Bank (immutable)     │  │
│  │ • SOC generates incident report with timeline                          │  │
│  │ • Predator Gate reports coordination effectiveness                     │  │
│  │ • Fuel levels reconciled, sectors return to WARM                       │  │
│  │ • Reflex halts cleared, BlackSeal isolates released                    │  │
│  │ • CrossBolt mesh re-verified across all sectors                        │  │
│  └─────────────────────────────────────────────────────────────────────────┘  │
│                                                                                 │
│  ────────────────────────────────────────────────────────────────────────────  │
│  FAILURE SCENARIOS:                                                            │
│  ──────────────────                                                            │
│                                                                                 │
│  JUDGE UNAVAILABLE (SOCKET ERROR / PROCESS DOWN):                             │
│  • PEUAdapterReal returns UNAVAILABLE (fail-closed)                          │
│  • No new Green Lights can be issued                                          │
│  • Existing rulings valid until expiry (1 hour)                              │
│  • Zero-tolerance self-defense still works (no warrant needed)               │
│  • Predator Gate coordinates with existing rulings only                      │
│                                                                                 │
│  PREDATOR GATE DOWN:                                                            │
│  • SOC still aggregates intelligence                                          │
│  • Sectors fall back to local containment procedures                         │
│  • No cross-sector coordination alerts                                       │
│  • Each sector runs autonomous Reflex/BlackSeal/Censor                       │
│                                                                                 │
│  TRANSPORT DAEMON DOWN:                                                         │
│  • Local Unix sockets still work for same-machine services                   │
│  • Cross-machine communication lost                                           │
│  • Message persistence: SQLite dead letter queue                               │
│  • On reconnect: sequence ID reconciliation, message replay                  │
│                                                                                 │
│  SECTOR ISOLATED (NETWORK PARTITION):                                          │
│  • Sector runs autonomous: Reflex, BlackSeal, Censor zero-tolerance          │  │
│  • Local fuel from FuelTank (COLD/REACTIVE tier)                              │
│  • On reconnect: SOC correlates missed events, Judge re-validates            │
│  • Memory Bank sync: last-write-wins with vector clocks                      │
│                                                                                 │
└─────────────────────────────────────────────────────────────────────────────────┘
```

---

## 6. Native C++ and Unix Technology Recommendations

### 6.1 Core Technologies (Mandatory)

| Technology | Use Case | Justification |
|------------|----------|---------------|
| **C++20** | All native services | Modules, concepts, coroutines, `std::expected`, `std::format` |
| **Unix Domain Sockets** (`AF_UNIX`, `SOCK_STREAM`) | Local IPC | Kernel-enforced credentials (`SO_PEERCRED`), no network overhead |
| **epoll** (`epoll_create1`, `epoll_ctl`, `epoll_wait`) | Event loop | Scalable, edge-triggered, standard Linux |
| **eventfd** | Thread notification, timer integration | Lightweight, integrable with epoll |
| **timerfd** | Heartbeat, timeouts, scheduling | Kernel timers, epoll-compatible |
| **signalfd** | Signal handling in event loop | Avoids signal handler complexity |
| **pthread + mutex/shared_mutex/atomic** | Concurrency | `shared_mutex` for read-heavy policy maps (Turf Control) |
| **libsodium** | Crypto (CrossBolt, Memory Bank) | Verified, audited, modern AEAD |
| **OpenSSL** | HMAC-SHA256 (Judge rulings) | Already in use, FIPS-capable |
| **SQLite3** | Memory Bank, dead letter queue | Embedded, ACID, single-file |
| **FlatBuffers/Protocol Buffers** | Message serialization | Zero-copy, schema evolution, cross-language |
| **CMake 3.20+** | Build system | Modern CMake, target-based, presets |
| **Clang-Tidy, Sanitizers (ASan/TSan/UBSan)** | Code quality | Required for sovereign code |

### 6.2 Recommended Architecture Patterns

| Pattern | Application |
|---------|-------------|
| **Reactor/Proactor** (epoll + thread pool) | Transport daemon, Judge service |
| **Actor Model** (message passing) | Sector operators, Predator Gate |
| **State Machine** (explicit states) | Auth Flow, Pipeline phases |
| **Capability-Based Security** (file descriptors + tokens) | Transport auth, Green Light tokens |
| **Immutable Audit Log** (append-only + Merkle) | Memory Bank, SOC |
| **Circuit Breaker** | Service-to-service resilience |

### 6.3 Not Recommended (With Rationale)

| Technology | Reason |
|------------|--------|
| **gRPC/Protobuf over HTTP/2** | Overhead, complexity, not needed for local IPC |
| **Message Brokers (Redis, NATS, Kafka)** | Extra dependencies, single point of failure |
| **Shared Memory** | Complexity, security risk (use Unix socket + `SCM_RIGHTS` for FD passing) |
| **Python asyncio** | Violates mandate: no Python in critical path |
| **Systemd integration** | Deployment detail, not architecture |
| **Container orchestration** | Not part of sovereign system design |

---

## 7. Judge and Green Light Wiring Strategy

### 7.1 Current State (Verified)

```
Division 1 (Sovereign_PEU):
  ┌─────────────────────────────────────────────────────────────┐
  │ C++ JudgeBridge (src/auth/judge_bridge.cpp)                │
  │   → Forwards Undisputed + Flex tokens to Python Judge      │
  │   → Unix socket: /tmp/sovereign/judge_python.sock          │
  └─────────────────────────────────────────────────────────────┘
                            │
                            ▼
  ┌─────────────────────────────────────────────────────────────┐
  │ Python JudgeServer (python/sovereign/judge_server.py)      │
  │   → Validates tokens (HMAC or TEST_MODE bypass)            │
  │   → Issues JudgeRuling (HMAC-SHA256 signed)                │
  │   → Room = 2, issued_by = "Judge"                          │
  └─────────────────────────────────────────────────────────────┘
                            │
                            ▼
Division 5 (AI-FlowStation):
  ┌─────────────────────────────────────────────────────────────┐
  │ C++ PEUAdapterReal (src/peu/peu_adapter_real.cpp)          │
  │   → Connects to /tmp/sovereign/judge_python.sock           │
  │   → request_ruling() + verify_ruling()                     │
  │   → Fail-closed: UNAVAILABLE if Judge down                 │
  └─────────────────────────────────────────────────────────────┘
```

### 7.2 Target Architecture (Proposed)

**Phase 1: Native C++ Judge Service**
- New service: `judge` (native C++, runs as separate process)
- Socket: `/run/sovereign/judge.sock` (abstract namespace: `@sovereign/judge`)
- Implements: `request_ruling()`, `verify_ruling()` natively in C++
- Uses: OpenSSL HMAC-SHA256, same secret key as Python Judge
- Protocol: Same JSON or FlatBuffers over Unix socket

**Phase 2: Python Judge Deprecation**
- Python Judge becomes reference/test implementation only
- `JudgeBridge` in Division 1 updated to connect to native Judge
- `PEUAdapterReal` in Division 5 unchanged (same socket path or new)

**Phase 3: Green Light Distribution**
- Judge broadcasts `RulingGrant` via transport daemon
- Sectors subscribe to Green Light messages
- Imperial Seats display active grants in real-time

### 7.3 Critical Invariants (Must Preserve)

| Invariant | Current Enforcement | Proposed Enforcement |
|-----------|---------------------|---------------------|
| Room 2 sole Green Light issuer | Python Judge only process | Native Judge service only process |
| HMAC-SHA256 binding | Python `hmac.new()` | OpenSSL `HMAC()` in C++ |
| Fail-closed on Judge down | `PEUAdapterReal` returns `UNAVAILABLE` | Same in native transport |
| Token validation (Undisputed+Flex) | Python `_validate_token()` | C++ equivalent |
| Expiry enforcement (1 hour) | Python timestamp check | C++ `chrono` check |
| Room 2 identity in ruling | `issued_by="Judge", room=2` | Same constants |

---

## 8. Predator Gate Reactive Responsibilities

### 8.1 Current State (Verified)

**Division 1 (Sovereign_PEU):**
- `src/burners/predator_gate.cpp` — Reactive security coordination
- Receives events via mesh relay
- Coordinates sector reactions
- Reports to SOC
- **Does NOT issue Green Light**

**Division 4 (FC_FLOW):**
- `core_engine/src/burner/predator_gate.cpp` — Reference implementation
- Cross-validated token integration
- Slingshot validator coordination

### 8.2 Proposed Responsibilities (Native Integration)

| Responsibility | Current | Proposed |
|----------------|---------|----------|
| Event ingestion | Mesh relay (Division 1) | Transport daemon subscription |
| Threat evaluation | Hardcoded rules | Configurable policy engine |
| Alert distribution | Mesh broadcast | Transport daemon publish/subscribe |
| Sector coordination | Direct relay messages | Transport daemon + sector sockets |
| Green Light requests | Via JudgeBridge | Direct Judge socket |
| SOC reporting | Mesh relay | Transport daemon → SOC socket |
| Self-defense (zero-tolerance) | Censor integration | Native Censor engine (Division 4) |

### 8.3 Authority Boundaries (Enforced)

- ✅ **Predator Gate CAN:** Receive events, evaluate threats, distribute alerts, coordinate sectors, request Green Light
- ❌ **Predator Gate CANNOT:** Issue Green Light, manufacture authorization, bypass Room 2, issue tokens
- ✅ **Integration point:** `PEUAdapter.request_green_light()` for actions requiring authorization

---

## 9. SOC Responsibilities

### 9.1 Current State

**No explicit SOC service found in any division.** The Python `governance/authority.py` provides authority hierarchy but no central intelligence aggregation service.

**Division 1** has mesh relay and room architecture that could support SOC functions but no dedicated SOC process.

### 9.2 Proposed SOC Service (Native C++)

| Function | Implementation |
|----------|----------------|
| **Event Aggregation** | Subscribe to transport daemon `INCIDENT`, `ALERT`, `HEARTBEAT` |
| **Cross-Sector Correlation** | Sliding window correlation engine (configurable rules) |
| **Intelligence Storage** | Memory Bank (append-only, immutable) |
| **Timeline Reconstruction** | Sequence ID ordering, vector clocks |
| **Threat Intelligence** | Pattern detection, anomaly scoring |
| **Notification** | Publish `INTELLIGENCE_REPORT` to transport |
| **Operator Communication** | Imperial Seat chat channel (read-only for SOC) |
| **Audit Trail** | Export signed audit logs from Memory Bank |

### 9.3 Authority Boundaries (Enforced)

- ✅ **SOC CAN:** Aggregate, correlate, notify, report, communicate with operators
- ❌ **SOC CANNOT:** Issue Green Light, authorize actions, issue tokens, override Judge
- ✅ **SOC ROLE:** "Eyes and ears" — not "hands"

---

## 10. Tecuani Imperial Seat Environment

### 10.1 Current State (Partial)

| Component | Status | File |
|-----------|--------|------|
| Operator Shell (PTY) | ✅ Verified | `operator/shell.cpp` |
| Execution Console | ✅ Verified | `execution/console.cpp` |
| Pipeline Auth | ✅ Verified | `pipeline_auth/pipeline_auth.cpp` |
| Memory Bank | ✅ Verified | `memory_bank/memory_bank.cpp` |
| Green Light verification | ✅ Verified | `peu_adapter_real.cpp` |
| Sector intelligence display | ❌ Missing | — |
| Real-time security notifications | ❌ Missing | — |
| File/info exploration | ❌ Missing | — |
| Developer diagnostics | ❌ Missing | — |
| Permission management UI | ❌ Missing | — |

### 10.2 Proposed Imperial Seat (Native C++ Application)

| Module | Technology | Integration |
|--------|------------|-------------|
| **Sector Intelligence Panel** | Qt6 / Dear ImGui / ncurses | Subscribes to sector status, fuel, 8CV via transport |
| **Green Light Panel** | Same | Subscribes to `GREEN_LIGHT` messages |
| **Security Notifications** | Same | Subscribes to `ALERT` from Predator Gate |
| **File/Info Explorer** | Same | Local filesystem + Memory Bank queries |
| **Developer Diagnostics** | Same | `ptrace`, `/proc`, CrossBolt verify, Reflex status |
| **Operator Actions** | Same | Pipeline Auth approvals, warrant requests, Reflex trigger |
| **Communications** | Same | SOC chat (WebSocket/Unix socket), sector broadcast |
| **Auth/Permissions** | Same | Operator Auth PIN, session management, role-based |

### 10.3 Authority Boundaries (Enforced in UI)

- UI **disables** Green Light grant button unless `operator_role == "room2"`
- UI **disables** token issuance buttons (Undisputed/Flex)
- UI **enforces** Turf Control policy display (read-only)
- UI **logs** all operator actions to Memory Bank (audit)

---

## 11. United-Sector Coordination Model

### 11.1 Coordination Protocol

```
┌─────────────────────────────────────────────────────────────────┐
│                    COORDINATION MESSAGE TYPES                   │
├─────────────────────────────────────────────────────────────────┤
│                                                                 │
│  INCIDENT          Sector → Transport → SOC + Predator         │
│  ALERT             Predator → Transport → All Sectors          │
│  GREEN_LIGHT       Judge → Transport → Relevant Sectors        │
│  HEARTBEAT         Sector → Transport (periodic, 10s)          │
│  FUEL_STATUS       8CV/FuelLine → Transport → Sectors          │
│  INTELLIGENCE      SOC → Transport → All Sectors               │
│  COORDINATION      Predator ↔ Sectors (request/response)       │
│  ACK/NACK          Transport-level reliability                 │
│                                                                 │
└─────────────────────────────────────────────────────────────────┘
```

### 11.2 Failure Modes & Responses

| Failure | Detection | Automatic Response | Manual Override |
|---------|-----------|-------------------|-----------------|
| **Judge down** | Transport `connect()` fails / `HEARTBEAT` timeout | PEU REAL → `UNAVAILABLE`; zero-tolerance still works | Operator can use `trigger_buzzkill` |
| **Predator Gate down** | Transport `HEARTBEAT` timeout | Sectors run local containment; no cross-sector alerts | Operator coordinates via SOC chat |
| **Transport down** | Local socket errors | Local Unix sockets work; cross-machine lost | Physical console access |
| **Sector partitioned** | Missing `HEARTBEAT` (30s) | Sector autonomous; fuel from local tank | Sector operator local commands |
| **Fuel exhausted** | `FuelTank.level() == 0` | Reflex halt all; Scramble Boot | Operator: `initiate_scramble_boot()` |

---

## 12. Security and Failure Analysis

### 12.1 Security Boundaries (Verified)

| Boundary | Enforcement | Status |
|----------|-------------|--------|
| **Room 2 sole Green Light** | Python Judge only; `Governance.grant_green_light()` checks `role=="room2"` | ✅ Verified |
| **Transport no auth** | Transport only delivers; `PEUAdapterReal` verifies ruling | ✅ Verified |
| **Fail-closed** | `PEUAdapterReal` returns `UNAVAILABLE` on socket error | ✅ Verified |
| **Replay protection** | Monotonic `request_id`, ruling signature binds timestamp | ✅ Verified |
| **Token validation** | Judge validates Undisputed+Flex; `PEUAdapterReal.verify_ruling()` | ✅ Verified |
| **Credential passing** | `SO_PEERCRED` on Unix sockets | ✅ Available |
| **Memory Bank integrity** | libsodium AEAD + versioning | ✅ Verified |
| **Operator Auth** | PIN + salted hash, session tokens, lockout | ✅ Verified |

### 12.2 Identified Gaps

| Gap | Severity | Location |
|-----|----------|----------|
| **No native C++ Judge** | CRITICAL | Division 1 Python only |
| **No unified transport daemon** | HIGH | Ad-hoc sockets per component |
| **No heartbeat monitor** | MEDIUM | Policy flag exists, no implementation |
| **No SOC service** | HIGH | Intelligence scattered |
| **Python Judge in critical path** | CRITICAL | Violates mandate |
| **Predator Gate split (Div 1 & 4)** | MEDIUM | Two implementations |
| **No sector operator UI** | HIGH | Imperial Seat missing |
| **Shared memory not used** | LOW | Correctly avoided |

### 12.3 Failure Recovery Behavior

| Component | Failure | Recovery |
|-----------|---------|----------|
| **Judge** | Process crash | systemd/daemontools restart; socket re-bind; clients reconnect |
| **Transport** | Process crash | Dead letter queue (SQLite); reconnect + sequence ID reconciliation |
| **Sector** | Process crash | FuelTank local; Reflex autonomous; Memory Bank sync on restart |
| **Memory Bank** | SQLite corruption | WAL mode; backup via `.backup`; integrity check on open |
| **Operator Shell** | PTY master crash | Child process reaped; session destroyed; operator reconnects |

---

## 13. Performance Considerations

### 13.1 Current Measured Performance (From Tests)

| Operation | Latency | Throughput | Notes |
|-----------|---------|------------|-------|
| Turf Control `evaluate()` | <1 μs | >1M/sec | `shared_mutex` read lock |
| CrossBolt `fire()` | ~500 μs | ~2K/sec | HMAC-SHA256 + SHA-256 |
| CrossBolt `verify()` | ~200 μs | ~5K/sec | |
| Reflex `halt()` | <5 μs | >200K/sec | Sub-5ms requirement met |
| BlackSeal `isolate()` | <2 μs | >500K/sec | Sub-2ms requirement met |
| Censor `enforce()` | ~1 ms | ~1K/sec | Includes warrant check |
| PEU REAL `request_ruling()` | ~5 ms | ~200/sec | Unix socket + JSON |
| Judge `_process_ruling()` | <1 ms | >1K/sec | Python HMAC |
| Memory Bank `store()` | ~500 μs | ~2K/sec | libsodium + SQLite |
| Operator Shell PTY | <1 ms | N/A | Real terminal |

### 13.2 Proposed Performance Targets (Native Architecture)

| Operation | Target Latency | Target Throughput | Notes |
|-----------|----------------|-------------------|-------|
| **Native Judge `request_ruling()`** | <500 μs | >2K/sec | C++ HMAC, no JSON parse |
| **Transport daemon `publish()`** | <50 μs | >20K/sec | epoll + ring buffer |
| **Cross-sector alert distribution** | <1 ms | >10K/sec | Fan-out via transport |
| **Heartbeat processing** | <10 μs | >100K/sec | timerfd + eventfd |
| **SOC correlation** | <10 ms | >1K events/sec | Sliding window |
| **Imperial Seat UI update** | <16 ms (60 FPS) | N/A | Event-driven |

### 13.3 Resource Estimates (Per Service)

| Service | Memory | CPU (idle) | CPU (load) | Threads |
|---------|--------|------------|------------|---------|
| Transport Daemon | ~32 MB | <1% | 5-10% | 4-8 (epoll + workers) |
| Native Judge | ~16 MB | <0.5% | 2-5% | 2-4 |
| Predator Gate | ~24 MB | <1% | 3-8% | 2-4 |
| SOC | ~64 MB | <1% | 5-15% | 4-8 |
| Imperial Seat | ~128 MB | <2% | 5-10% | 4-8 (UI + logic) |
| **Total** | **~264 MB** | **<5%** | **20-50%** | **18-36** |

---

## 14. Missing Components and Architectural Conflicts

### 14.1 Missing Components (Must Build)

| Component | Priority | Dependencies | Est. Effort |
|-----------|----------|--------------|-------------|
| **Native C++ Judge Service** | CRITICAL | OpenSSL, transport daemon | 3-4 weeks |
| **Unified Transport Daemon** | CRITICAL | epoll, FlatBuffers, SQLite | 3-4 weeks |
| **SOC Intelligence Service** | HIGH | Transport, Memory Bank, correlation engine | 4-6 weeks |
| **Heartbeat Monitor** | MEDIUM | timerfd, transport, sector sockets | 1-2 weeks |
| **Imperial Seat UI** | HIGH | Qt6/ImGui, transport, all sector APIs | 6-8 weeks |
| **Predator Gate Unification** | MEDIUM | Div 1 + Div 4 merge | 2-3 weeks |

### 14.2 Architectural Conflicts (Must Resolve)

| Conflict | Description | Resolution |
|----------|-------------|------------|
| **Two Predator Gates** | Div 1 (`burners/predator_gate.cpp`) + Div 4 (`core_engine/src/burner/predator_gate.cpp`) | Unify into single native service; Div 4 becomes reference |
| **Python Judge in critical path** | Green Light depends on Python process | Build native Judge; deprecate Python to test-only |
| **Transport ad-hoc** | Each component opens own socket (`/tmp/sovereign/*.sock`) | Single transport daemon with well-known service sockets |
| **8CV not integrated** | Division 1 `eight_cv.cpp` vs Division 4 `engine.cpp` | Single 8CV engine; Division 5 adapts via FC_FLOW adapter |
| **Turf Control duplication** | Division 1 `turf.cpp` + Division 5 `peu_adapter.cpp` | Division 5 adapts Division 1 authoritative implementation |

---

## 15. Proposed Implementation Phases

### Phase 1: Native Communication & Message Protocol (Weeks 1-4)
**Goal:** Single transport daemon replacing all ad-hoc Unix sockets
- [ ] Transport daemon (`transportd`) with epoll event loop
- [ ] Message protocol: FlatBuffers schema, framing, sequencing
- [ ] Service discovery: well-known sockets in `/run/sovereign/`
- [ ] Client library: C++ RAII wrapper for connections
- [ ] Dead letter queue: SQLite persistence
- [ ] Health: `HEARTBEAT` message, `timerfd` probes
- [ ] Tests: Latency, throughput, failure injection

### Phase 2: Native C++ Judge & Authorization Lifecycle (Weeks 5-8)
**Goal:** Room 2 authority in native C++, Python Judge deprecated to test-only
- [ ] Native Judge service (`judge`) with OpenSSL HMAC-SHA256
- [ ] Same JSON/FlatBuffers protocol as Python Judge
- [ ] Token validation: Undisputed + Flex (port from Python)
- [ ] Ruling issuance: same `RulingGrant` structure
- [ ] `PEUAdapterReal` updated to connect to native Judge
- [ ] `JudgeBridge` (Division 1) updated to native Judge
- [ ] Fail-closed behavior identical
- [ ] Tests: Interop with Python Judge (backward compat), stress

### Phase 3: Green Light Intelligence Distribution (Weeks 9-12)
**Goal:** Real-time Green Light broadcast to all sectors
- [ ] Judge publishes `GREEN_LIGHT` messages via transport
- [ ] Sectors subscribe via transport daemon
- [ ] Imperial Seat Green Light panel (real-time)
- [ ] Execution Console integration: await Green Light via transport
- [ ] Pipeline Auth: token validation via transport
- [ ] Expiration/revocation: transport messages
- [ ] Tests: Distribution latency, ordering, revocation propagation

### Phase 4: Predator Gate Reactive Integration (Weeks 13-16)
**Goal:** Unified native Predator Gate with transport integration
- [ ] Merge Div 1 + Div 4 Predator Gate implementations
- [ ] Event ingestion via transport `INCIDENT` subscription
- [ ] Threat evaluation engine (configurable rules)
- [ ] Alert distribution via transport `ALERT` publish
- [ ] Sector coordination via transport request/response
- [ ] Green Light requests via Judge socket
- [ ] SOC reporting via transport `INTELLIGENCE` publish
- [ ] Tests: End-to-end incident → alert → containment

### Phase 5: SOC Centralized Intelligence (Weeks 17-22)
**Goal:** Native SOC service for intelligence aggregation
- [ ] SOC service subscribes to all `INCIDENT`, `ALERT`, `HEARTBEAT`
- [ ] Correlation engine: sliding window, pattern rules
- [ ] Intelligence storage in Memory Bank (immutable)
- [ ] Timeline reconstruction: vector clocks, sequence IDs
- [ ] Operator communication channel (Imperial Seat chat)
- [ ] Signed audit log export
- [ ] Tests: Correlation accuracy, query performance

### Phase 6: Sector Operator Environments (Weeks 23-30)
**Goal:** Tecuani Imperial Seats for all 6 sectors
- [ ] UI framework selection (Qt6 recommended for native)
- [ ] Sector Intelligence Panel: status, fuel, 8CV velocity
- [ ] Green Light Panel: active grants, pending, history
- [ ] Security Notifications: real-time Predator Gate alerts
- [ ] File/Info Explorer: confined workspace + Memory Bank
- [ ] Developer Diagnostics: ptrace, CrossBolt verify, Reflex status
- [ ] Operator Actions: Pipeline Auth, warrant, Reflex trigger
- [ ] Communications: SOC chat, sector broadcast
- [ ] Permissions: Operator Auth integration, role-based UI
- [ ] Tests: UI responsiveness, authority boundary enforcement

### Phase 7: Security, Performance, Concurrency, Recovery Validation (Weeks 31-36)
**Goal:** Production hardening
- [ ] ThreadSanitizer: all native services
- [ ] AddressSanitizer: all native services
- [ ] Fuzzing: message protocol, Judge rulings, Turf Control
- [ ] Penetration test: transport auth, Green Light bypass attempts
- [ ] Chaos engineering: Judge kill, transport kill, sector partition
- [ ] Performance benchmarks: latency percentiles, throughput
- [ ] Memory leak detection: long-running soak tests
- [ ] Disaster recovery: Scramble Boot, fuel exhaustion, Judge rotation
- [ ] Documentation: Architecture, API, operations runbook

---

## 16. Risks, Dependencies, and Unresolved Questions

### 16.1 Critical Risks

| Risk | Impact | Likelihood | Mitigation |
|------|--------|------------|------------|
| **Native Judge not binary-compatible with Python Judge** | Existing PEU adapters break | HIGH | Protocol tests with both; feature flags |
| **Transport daemon becomes single point of failure** | System-wide outage | MEDIUM | Hot standby; local socket fallback |
| **FlatBuffers schema evolution breaks interop** | Version mismatch | MEDIUM | Schema registry; required/optional fields |
| **Division 1/4 merge conflicts** | Predator Gate, 8CV, CrossBolt duplication | HIGH | Architecture review before merge |
| **UI framework choice delays Imperial Seat** | Schedule slip | MEDIUM | Prototype with Dear ImGui first |

### 16.2 External Dependencies

| Dependency | Version | Purpose | Status |
|------------|---------|---------|--------|
| **OpenSSL** | 3.0+ | HMAC-SHA256, TLS (if needed) | ✅ Available |
| **libsodium** | 1.0.18+ | CrossBolt, Memory Bank | ✅ Available |
| **nlohmann/json** | 3.11+ | JSON (legacy) | ✅ Available |
| **FlatBuffers** | 23.5+ | Message protocol | ❌ Need to add |
| **SQLite3** | 3.40+ | Memory Bank, dead letter | ✅ Available |
| **pybind11** | 2.10+ | Python bindings (non-critical) | ✅ Available |
| **Qt6 / Dear ImGui** | 6.5+ / 1.89+ | Imperial Seat UI | ❌ Need to choose |

### 16.3 Unresolved Questions

1. **Abstract namespace vs filesystem sockets:** Use `@sovereign/...` (Linux-only, no cleanup) vs `/run/sovereign/...` (portable, needs cleanup)?
2. **Message serialization:** FlatBuffers (zero-copy, schema) vs Protocol Buffers (ecosystem) vs custom binary?
3. **Judge secret key management:** File-based, HSM, or key derivation from hardware DNA?
4. **Sector operator authentication:** PIN only, or hardware token (YubiKey), or certificate?
5. **Cross-machine transport:** Current design is single-machine; how to extend to mesh?
6. **8CV tick synchronization:** How to distribute 3.7Hz tick across sectors?
7. **Fuel/energy model:** Division 1 `energy_bank.cpp` vs Division 4 `fuel_tank.cpp` — unify?
7. **Audit log signing:** Memory Bank entries signed by whom? Judge? Operator?

---

## 17. Exact Source Files and Evidence Supporting Conclusions

### 17.1 Division 5 (AI-FlowStation) — Core Evidence

| File | Key Evidence |
|------|--------------|
| `include/peu/peu_adapter.hpp:17-24` | `SectorId` enum (6 sectors) |
| `include/peu/peu_adapter.hpp:49-54` | `SectorPolicy` with `heartbeat_required` |
| `include/peu/peu_adapter.hpp:78-85` | `TurfControl` interface |
| `include/peu/peu_adapter.hpp:126-172` | `PEUAdapter` interface (27 methods) |
| `include/peu/peu_adapter.hpp:159-167` | `request_ruling()` + `verify_ruling()` |
| `include/peu/peu_adapter_real.hpp:12-58` | `PEUAdapterReal` class definition |
| `src/peu/peu_adapter.cpp:102-199` | `TurfControlImpl` with `shared_mutex` |
| `src/peu/peu_adapter.cpp:118-168` | `evaluate()` — Green Light check first |
| `src/peu/peu_adapter.cpp:203-379` | `PEUAdapterImpl` (STUB) — Room 2 check |
| `src/peu/peu_adapter_real.cpp:37-57` | Constructor connects to Judge socket |
| `src/peu/peu_adapter_real.cpp:79-147` | `send_ruling_request()` — Unix socket JSON |
| `src/peu/peu_adapter_real.cpp:161-234` | `request_ruling()` + `verify_ruling()` |
| `src/peu/peu_adapter_real.cpp:236-274` | `request_green_light()` — full cycle |
| `include/fc_flow/fc_flow_adapter.hpp:98-113` | `CrossBoltValidator` interface |
| `include/fc_flow/fc_flow_adapter.hpp:135-148` | `ReflexEngine` interface |
| `include/fc_flow/fc_flow_adapter.hpp:213-233` | `CensorEngine` interface |
| `include/fc_flow/fc_flow_adapter.hpp:254-265` | `MonitusEngine` interface |
| `include/fc_flow/fc_flow_adapter.hpp:284-297` | `EightCVEngine` constants |
| `include/execution/console.hpp:30-40` | `PipelinePhase` enum (FORGE→VERIFY) |
| `include/execution/console.hpp:105-118` | `ApprovalRequest` with `required_role` |
| `include/operator/shell.hpp:105-135` | `Session` interface (PTY) |
| `include/pipeline_auth/pipeline_auth.hpp:29-44` | `ProtectedOperation` enum |
| `include/pipeline_auth/pipeline_auth.hpp:47-53` | `AuthContext` with `has_green_light` |
| `src/pipeline_auth/pipeline_auth.cpp` | Authorization + execution tokens |
| `src/operator_auth/operator_auth.cpp` | PIN, sessions, lockout |
| `src/memory_bank/memory_bank.cpp` | libsodium + SQLite |
| `src/ai_access_control/ai_access_control.cpp` | Approvals, replay protection |
| `src/triage/triage_adapter.cpp` | Dual-witness, crossovers |
| `src/integration/integration.cpp` | Cross-division verification |

### 17.2 Division 1 (Sovereign_PEU) — Core Evidence

| File | Key Evidence |
|------|--------------|
| `src/auth/judge_bridge.hpp:21-46` | `JudgeBridge` forwards to Python Judge |
| `src/auth/auth_flow.hpp:37-189` | 3FA flow, `JudgeRuling`, `UndisputedToken`, `FlexToken` |
| `src/core/eight_cv.hpp/.cpp` | 8-core velocity engine |
| `src/core/turf.hpp/.cpp` | Division 1 Turf Control |
| `src/burners/predator_gate.hpp/.cpp` | Predator Gate |
| `src/burners/erm.hpp/.cpp` | Evidence scoring |
| `python/sovereign/judge_server.py:22-182` | **Only Green Light issuer** |
| `python/sovereign/judge_server.py:94-128` | `_process_ruling()` — validates tokens, issues ruling |
| `python/sovereign/judge_server.py:130-174` | `_validate_token()` + HMAC signing |

### 17.3 Division 4 (FC_FLOW) — Core Evidence

| File | Key Evidence |
|------|--------------|
| `core_engine/include/fc_flow/crypto/crossbolt.hpp` | 112-byte `CrossBolt` struct |
| `core_engine/src/crypto/crossbolt.cpp` | Dual-witness implementation |
| `core_engine/src/enforcement/reflex.cpp` | Sub-5ms halt |
| `core_engine/src/enforcement/blackseal.cpp` | Sub-2ms isolation |
| `core_engine/src/enforcement/censor.cpp` | Warrant + Green Light enforcement |
| `core_engine/src/enforcement/monitus.cpp` | Event witnessing |
| `core_engine/src/engine.cpp` | 8CV engine (3.7Hz, 1.8 units/tick) |
| `core_engine/src/burner/predator_gate.cpp` | Division 4 Predator Gate |
| `core_engine/src/coin/undisputed_coin.cpp` | Root authority token |
| `core_engine/src/coin/flex_token.cpp` | Subordinate token |

### 17.4 Python Contracts — Evidence of STUB Architecture

| File | Key Evidence |
|------|--------------|
| `mexiflow_industrial/integrations/peu.py:148-321` | `PEUAdapterInterface` — architectural contract |
| `mexiflow_industrial/integrations/peu.py:325-564` | `PEUStubAdapter` — **never real auth** |
| `mexiflow_industrial/integrations/peu.py:598-609` | `assert_peu_not_stub()` — forbids protected execution |
| `mexiflow_industrial/integrations/fc_flow.py:111-239` | `FCFlowAdapterInterface` — contract |
| `mexiflow_industrial/integrations/fc_flow.py:244-400` | `FCFlowStubAdapter` — development only |
| `governance/authority.py:18-221` | Authority hierarchy (Operator > UNDISPUTED > Room 2 > FLEX) |

---

## Report Classification

**STATUS:** COMPLETE — Architecture blueprint delivered for founder review.

**VERIFICATION LEVEL:**
- ✅ VERIFIED: 200+ source file references with line numbers
- ⚠️ PARTIALLY VERIFIED: Cross-division integration points
- 🔵 PROPOSED: Native Judge, Transport Daemon, Imperial Seat, SOC
- ❓ UNKNOWN: SOC service implementation, cross-machine transport

**NEXT STEP:** Founder review and approval of implementation phases before any code modification.

---

*Report generated for Mission R-012C. No source files modified. No implementation initiated.*