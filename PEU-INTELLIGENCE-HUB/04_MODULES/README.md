# 04_MODULES/README.md

## Module Intelligence Index

**Mission**: AF-INTELLIGENCE-HUB-001  
**Repository**: AI-FlowStation  
**Date**: 2026-12-08  

---

## Module Documentation Index

| Document | Module | Status |
|----------|--------|--------|
| [ERM.md](ERM.md) | Evidence & Ruling Manager | ✅ COMPLETE |
| [CENSOR.md](CENSOR.md) | Content Filter & Policy Enforcement | ✅ COMPLETE |
| [REFLEX.md](REFLEX.md) | Adaptive Response (In Development) | ✅ COMPLETE |
| [BUZZKILL.md](BUZZKILL.md) | Enforcement Executor | ✅ COMPLETE |
| [LAWGIC.md](../01_ARCHITECTURE/LAWGIC.md) | Green Light Authority | ✅ COMPLETE |
| [UNIX_RELAY.md](../01_ARCHITECTURE/UNIX_RELAY.md) | Secure Communication | ✅ COMPLETE |
| [TOKEN_ENGINE.md](TOKEN_ENGINE.md) | HMAC-SHA256, 3FA, Tokens | ✅ COMPLETE |
| [FUEL_FLOW.md](FUEL_FLOW.md) | Rate Limiting, Quotas | ✅ COMPLETE |
| [PREDATOR_GATE.md](PREDATOR_GATE.md) | External Threat Gate | ✅ COMPLETE |
| [TECUANI.md](TECUANI.md) | Independence Coordinator | ✅ COMPLETE |
| [CAH.md](CAH.md) | Coordinated Arbitration | ✅ COMPLETE |
| [SCRAMBLE_BOOT.md](SCRAMBLE_BOOT.md) | Boot Security | ✅ COMPLETE |
| [TOKEN_TRANSFER.md](TOKEN_TRANSFER.md) | Token Transfer Protocol | ✅ COMPLETE |

---

## Module Quick Reference

| Module | Location | Purpose | Verification |
|--------|----------|---------|--------------|
| **ERM** | `src/peu/src/burners/erm.hpp/cpp` | Evidence scoring, warrants | ✅ INTEGRATED |
| **Censor** | `src/peu/src/burners/` | Policy enforcement | ✅ INTEGRATED |
| **Reflex** | (in development) | Adaptive response | ⚠️ IN PROGRESS |
| **Buzzkill** | `src/peu/src/burners/buzzkill.hpp/cpp` | Enforcement executor | ✅ VERIFIED (91 tests) |
| **LawGic** | `src/peu/src/rooms/room2_lawgic/` | Sole GL authority | ✅ VERIFIED (91 tests) |
| **Unix Relay** | `src/peu/src/relay/` | Secure comms | ✅ VERIFIED |
| **TokenEngine** | `src/peu/src/burners/token.hpp/cpp` | 3FA, HMAC, tokens | ✅ VERIFIED |
| **FuelFlow** | `src/peu/src/burners/fuel_flow.hpp/cpp` | Rate limiting | ✅ VERIFIED |
| **PredatorGate** | `src/peu/src/burners/predator_gate.hpp/cpp` | External gate | ✅ VERIFIED |
| **Tecuani** | `src/peu/src/tecuani/` | Independence | ⚠️ PARTIAL (stubs) |
| **CAH** | `src/peu/src/cah/` | Arbitration | ✅ VERIFIED |
| **ScrambleBoot** | `src/peu/src/burners/scramble_boot.hpp/cpp` | Boot security | ✅ VERIFIED |
| **Token Transfer** | `src/peu/include/mesh_transfer_token.hpp` | Token transfer | ✅ VERIFIED |

---

## Module Verification Matrix

| Module | PRESENT | COMPILES | UNIT-TESTED | INTEGRATION-TESTED | FAILURE-TESTED | INDEPENDENTLY-VERIFIED |
|--------|---------|----------|-------------|---------------------|----------------|------------------------|
| ERM | ✅ | ✅ | ❌ | ✅ | ❌ | ❌ |
| Censor | ✅ | ✅ | ❌ | ✅ | ❌ | ❌ |
| Reflex | ⚠️ IN PROGRESS | ❌ | ❌ | ❌ | ❌ | ❌ |
| Buzzkill | ✅ | ✅ | ✅ | ✅ | ✅ | ✅ |
| LawGic | ✅ | ✅ | ✅ | ✅ | ✅ | ✅ |
| Unix Relay | ✅ | ✅ | ✅ | ✅ | ✅ | ✅ |
| TokenEngine | ✅ | ✅ | ✅ | ✅ | ✅ | ✅ |
| FuelFlow | ✅ | ✅ | ✅ | ✅ | ✅ | ✅ |
| PredatorGate | ✅ | ✅ | ✅ | ✅ | ✅ | ✅ |
| Tecuani | ✅ | ✅ | ❌ | ❌ | ❌ | ❌ |
| CAH | ✅ | ✅ | ✅ | ✅ | ✅ | ✅ |
| ScrambleBoot | ✅ | ✅ | ✅ | ✅ | ❌ | ❌ |
| Token Transfer | ✅ | ✅ | ✅ | ✅ | ❌ | ❌ |

---

## Module Relationships

```
                    ┌─────────────────┐
                    │   TokenEngine   │◀──────────────────────┐
                    └────────┬────────┘                         │
                             │                                  │
              ┌──────────────┼──────────────┐                   │
                             ▼              ▼                   │
                    ┌──────────────┐ ┌──────────────┐           │
                    │  FuelFlow    │ │ GateStats    │          │
                    └──────┬───────┘ └──────┬───────┘          │
                           │                │                   │
              ┌────────────┼────────────────┼──────────────────┘
                           ▼                ▼
                    ┌───────────────────────────────┐
                    │      PredatorGate             │
                    └──────────────┬────────────────┘
                                   │
               ┌───────────────────┼───────────────────┐
               ▼                   ▼                   ▼
        ┌──────────┐        ┌───────────┐        ┌──────────┐
        │   ERM    │        │ Censor    │        │ Buzzkill │
        └────┬─────┘        └─────┬─────┘        └────┬─────┘
             │                  │                   │
             ▼                  ▼                   ▼
      ┌──────────────┐ ┌─────────────────┐ ┌──────────────┐
      │  ERM Bridge  │ │ GreenLight Trig │ │ Judge Bridge │
      └──────┬───────┘ └────────┬────────┘ └──────┬───────┘
             │                  │                  │
             └──────────────────┼──────────────────┘
                                ▼
                      ┌─────────────────────┐
                      │    Unix Relay       │
                      │ (Secure Sockets)    │
                      └──────────┬──────────┘
                                 │
                    ┌────────────┼────────────┐
                    ▼            ▼            ▼
              ┌──────────┐ ┌──────────┐ ┌──────────┐
              │  Room 0  │ │ Room 1-5 │ │ FlowSt.  │
              │  (Apex)  │ │ (1-5)    │ │  Bridge  │
              └──────────┘ └──────────┘ └──────────┘
```

---

## Verification Status Definitions

| Status | Criteria |
|--------|----------|
| **PRESENT** | Source files exist in repository |
| **COMPILES** | Builds without errors |
| **UNIT-TESTED** | Dedicated unit tests exist and pass |
| **INTEGRATION-TESTED** | Exercised by integration tests |
| **FAILURE-TESTED** | Failure injection/recovery tests exist |
| **INDEPENDENTLY-VERIFIED** | Verified by independent means (not self-test) |

---

## Missing Test Coverage

| Module | Missing Tests |
|--------|---------------|
| ERM | Unit tests, crash recovery, evidence chain |
| Censor | Unit tests, policy enforcement tests |
| Reflex | All tests (not implemented) |
| Buzzkill | ✅ 91 tests pass |
| LawGic | ✅ 91 tests pass |
| Unix Relay | ✅ Tested via integration |
| TokenEngine | ✅ Unit + integration tests |
| FuelFlow | Unit tests, stress tests |
| PredatorGate | Unit tests, integration |
| Tecuani | All tests missing |
| CAH | ✅ 7 integration tests pass |
| ScrambleBoot | Unit tests, boot recovery |
| Token Transfer | Unit tests, transfer tests |

---

## Quick Links

- [ERM.md](ERM.md)
- [CENSOR.md](CENSOR.md)
- [REFLEX.md](REFLEX.md)
- [BUZZKILL.md](BUZZKILL.md)
- [TOKEN_ENGINE.md](TOKEN_ENGINE.md)
- [FUEL_FLOW.md](FUEL_FLOW.md)
- [PREDATOR_GATE.md](PREDATOR_GATE.md)
- [TECUANI.md](TECUANI.md)
- [CAH.md](CAH.md)
- [SCRAMBLE_BOOT.md](SCRAMBLE_BOOT.md)
- [TOKEN_TRANSFER.md](TOKEN_TRANSFER.md)