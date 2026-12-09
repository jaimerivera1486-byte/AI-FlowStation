# 01_ARCHITECTURE/README.md

## Architecture Documentation Index

**Mission**: AF-INTEL-HUB-001  
**Repository**: AI-FlowStation  
**Date**: 2026-12-08  

---

## Architecture Documentation

| Document | Purpose | Status |
|----------|---------|--------|
| [PEU_FOUNDATION.md](PEU_FOUNDATION.md) | PEU core foundation, rooms, burners, core types | ✅ COMPLETE |
| [LAWGIC.md](LAWGIC.md) | LawGic (Room 2) — Sole Green Light authority | ✅ COMPLETE |
| [UNIX_RELAY.md](UNIX_RELAY.md) | Unix Relay — Secure socket communication | ✅ COMPLETE |
| [AUTHORITY_BOUNDARIES.md](AUTHORITY_BOUNDARIES.md) | Authority model, PEU vs FlowStation boundaries | ✅ COMPLETE |
| [SYSTEM_INTEGRATION.md](SYSTEM_INTEGRATION.md) | Cross-component integration, data flows | ✅ COMPLETE |

---

## Quick Reference

| Architecture Layer | Document | Key Components |
|--------------------|----------|----------------|
| **Core Foundation** | PEU_FOUNDATION.md | Burners, Rooms, Core Types |
| **Authority (Sector 2)** | LAWGIC.md | LawGic, 3FA, Warrants, GL |
| **Communication** | UNIX_RELAY.md | Unix Relay, Socket Layer |
| **Authority Model** | AUTHORITY_BOUNDARIES.md | PEU vs FlowStation boundaries |
| **Integration** | SYSTEM_INTEGRATION.md | Cross-component flows |

---

## Quick Links

- [CURRENT_STATE.md](../CURRENT_STATE.md) — Single engineering entry point
- [PROJECT_MAP.md](../PROJECT_MAP.md) — System architecture map
- [EVIDENCE_INDEX.md](../EVIDENCE_INDEX.md) — All reports cataloged
- [GLOSSARY.md](../GLOSSARY.md) — Terminology reference
- [OPEN_QUESTIONS.md](../OPEN_QUESTIONS.md) — Unresolved items

---

## Architecture Overview

```
┌─────────────────────────────────────────────────────────────────┐
│                    SOVEREIGN PEU (Authority)                    │
│  ┌─────────────────────────────────────────────────────────┐   │
│  │  CORE BURNERS (32 modules)                              │   │
│  │  TokenEngine │ FuelFlow │ GateStats │ PredatorGate     │   │
│  │  Buzzkill    │ ERM      │ ScrambleBoot │ UndisputedCoin │   │
│  │  TokenEngine │ RamWiper │ CrossBolt    │ ...            │   │
│  └─────────────────────────────────────────────────────────┘   │
│  ┌─────────────────────────────────────────────────────────┐   │
│  │  ROOMS (Authority)                                       │   │
│  │  Room 0: Apex/SOC  │ Room 1: 3FA Cert    │ Room 2: LawGic│
│  │  Room 3: Retribution │ Room 4: AiZone      │ Room 5: SIT   │
│  └─────────────────────────────────────────────────────────┘   │
│  ┌─────────────────────────────────────────────────────────┐   │
│  │  INTEGRATION LAYER                                       │   │
│  │  ERM Bridge │ GreenLight Trigger │ Judge Bridge │ Unix Relay │
│  └─────────────────────────────────────────────────────────┘   │
│  ┌─────────────────────────────────────────────────────────┐   │
│  │  COORDINATION                                            │   │
│  │  CAH Coordinator │ Tecuani Coordinator │ Tecuani Independence │
│  └─────────────────────────────────────────────────────────┘   │
└─────────────────────────────────────────────────────────────────┘
                              │
                              │ shared/ directory interface
                              ▼
┌─────────────────────────────────────────────────────────────────┐
│                    AI-FLOWSTATION (Orchestration)               │
│  Pipeline Orchestration │ Dashboard (MexiFlow) │ Governance    │
└─────────────────────────────────────────────────────────────────┘
```

---

## Key Architectural Principles

1. **PEU Comes First** — PEU retains sovereign authority. FlowStation requests; PEU decides.
2. **Authority Boundaries** — FlowStation submits requests; PEU decides. No enforcement authority for FlowStation.
3. **Fail-Closed** — PEU offline = no authorization. Bridge returns `NOT_CONFIGURED`/`OFFLINE`.
3. **Evidence Continuity** — All decisions recorded in `audit.log` with HMAC chains.
4. **Tecuani Independence** — Local operation preserved during FlowStation disconnect.
4. **Fail-Closed** — No authority transfer on failure or disconnect.

---

## Navigation

| Document | Purpose |
|----------|---------|
| [PEU_FOUNDATION.md](PEU_FOUNDATION.md) | Core foundation, burners, rooms, core types |
| [LAWGIC.md](LAWGIC.md) | LawGic authority, 3FA, warrants, Green Light |
| [UNIX_RELAY.md](UNIX_RELAY.md) | Secure socket communication |
| [AUTHORITY_BOUNDARIES.md](AUTHORITY_BOUNDARIES.md) | Authority model, PEU vs FlowStation |
| [SYSTEM_INTEGRATION.md](SYSTEM_INTEGRATION.md) | Cross-component integration |

---