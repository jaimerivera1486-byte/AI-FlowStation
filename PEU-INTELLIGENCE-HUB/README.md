# PEU-INTELLIGENCE-HUB

## AI-FlowStation Intelligence Hub

**Welcome to the AI-FlowStation Intelligence Hub.**

This hub is the shared engineering intelligence source for the AI-FlowStation project. It serves as the single source of truth for the project's architecture, security posture, module capabilities, mission history, and decision records.

---

## What is AI-FlowStation?

**AI-FlowStation** is the development orchestration, workflow automation, and coordination layer for the Sovereign PEU (Processing & Enforcement Unit) ecosystem. It provides:

- **Development orchestration** — Build, test, and deployment pipelines
- **Workflow automation** — CI/CD, testing, and deployment automation
- **Coordination** — Cross-component communication and integration
- **Intelligence access** — This hub, dashboards, and governance interfaces

**AI-FlowStation is not a runtime authority.** It does not make enforcement decisions, issue warrants, or execute enforcement actions. Those capabilities belong exclusively to **Sovereign PEU**.

---

## What is Sovereign PEU?

**Sovereign PEU (Processing & Enforcement Unit)** is the sovereign security and enforcement foundation. It provides:

- **LawGic (Sector 2 / Room 2)** — The sole Green Light authority. Validates 3FA (TOTP + Undisputed Coin + Flex Token), issues warrants, and issues Green Lights for enforcement.
- **Unix Relay** — The secure communication backbone. Authenticated, encrypted Unix domain socket messaging between all PEU rooms.
- **ERM (Evidence & Ruling Manager)** — Evidence collection, scoring, and warrant management.
- **Buzzkill** — The enforcement executor. Zero-tolerance execution upon valid Green Light + Warrant.
- **Censor** — The content filter and policy enforcement layer.
- **Reflex** — The adaptive response and learning subsystem.
- **Tecuani** — The independence coordinator. Ensures PEU local operation survives FlowStation disconnect.
- **CAH (Coordinated Arbitration Hub)** — Multi-party arbitration and consensus.

---

## PEU ↔ AI-FlowStation Relationship

```
┌─────────────────────────────────────────────────────────────────┐
│                    SOVEREIGN PEU (Authority)                    │
│  ┌─────────┐ ┌─────────┐ ┌─────────┐ ┌─────────┐ ┌─────────┐  │
│  │ Room 0  │ │ Room 1  │ │ Room 2  │ │ Room 3  │ │ Room 4  │  │
│  │ Apex    │ │ 3FA     │ │ LawGic  │ │ Retrib. │ │ AiZone  │  │
│  └─────────┘ └─────────┘ └─────────┘ └─────────┘ └─────────┘  │
│        │        │        │        │        │                   │
│        └────────┴────┬───┴────────┴────────┘                   │
│                     │                                           │
│              ┌──────▼──────┐                                     │
│              │ Unix Relay  │  ← Secure, authenticated sockets  │
│              └──────┬──────┘                                     │
└─────────────────────┼───────────────────────────────────────────┘
                      │ shared/ directory interface
                      │ (.pin, .session, audit.log, *_req_*.json)
                      ▼
┌─────────────────────────────────────────────────────────────────┐
│                  AI-FLOWSTATION (Orchestration)                 │
│  ┌──────────────┐ ┌──────────────┐ ┌──────────────┐            │
│  │  Pipeline    │ │  Dashboard   │ │  Governance  │            │
│  │  Orchestration│ │  (MexiFlow)  │ │  (Policy)    │            │
│  └──────────────┘ └──────────────┘ └──────────────┘            │
│        │                │                │                      │
│        └────────────────┼────────────────┘                      │
│                         ▼                                        │
│              ┌─────────────────────┐                             │
│              │  PEU Bridge Layer   │  ← Request-only interface  │
│              └─────────────────────┘                             │
└─────────────────────────────────────────────────────────────────┘
```

**Key Principle: PEU Comes First**

- PEU retains **final sovereign authority** over all enforcement decisions
- AI-FlowStation **requests** — PEU **decides**
- FlowStation **orchestrates** — PEU **authorizes**
- Communication only via `shared/` directory: `.pin`, `.session`, `audit.log`, `*_req_*.json`
- **No authority transfer** — disconnection or failure never transfers PEU authority to FlowStation

---

## Major Existing Modules

| Module | Location | Purpose |
|--------|----------|---------|
| **LawGic (Room 2)** | `src/peu/src/rooms/room2_lawgic/` | Sole Green Light authority, 3FA validation, warrant issuance |
| **ERM** | `src/peu/src/burners/erm.hpp/cpp` | Evidence scoring, warrant management, provenance |
| **Buzzkill** | `src/peu/src/burners/buzzkill.hpp/cpp` | Zero-tolerance enforcement executor |
| **Censor** | `src/peu/src/burners/` | Content filtering, policy enforcement |
| **Reflex** | (in development) | Adaptive response, learning |
| **Unix Relay** | `src/peu/src/relay/` | Secure socket communication |
| **Tecuani** | `src/peu/src/tecuani/` | Independence coordinator |
| **CAH** | `src/peu/src/cah/` | Coordinated arbitration |
| **TokenEngine** | `src/peu/src/burners/token.hpp/cpp` | HMAC-SHA256 tokens, 3FA minting |
| **FuelFlow** | `src/peu/src/burners/fuel_flow.hpp/cpp` | Rate limiting, resource quotas |
| **PredatorGate** | `src/peu/src/burners/predator_gate.hpp/cpp` | External threat gate |
| **Tecuani Independence** | `src/peu/src/w4_w3/tecuani_independence.hpp/cpp` | Local operation during disconnect |

---

## Completed Engineering Investigations

| Investigation | Status | Location |
|---------------|--------|----------|
| **PEU Reconstruction (Sector 2)** | ✅ COMPLETE | `docs/peu-rebuild/SECTOR2_*.md`, `reports/SECTOR2_*.md` |
| **PEU Reconstruction (6 Reports)** | ✅ COMPLETE | `reports/PEU_REPORT1-6_*.md` |
| **LawGic Authority Reconstruction** | ✅ COMPLETE | `docs/peu-rebuild/W3_*.md` |
| **CAH Architecture & Integration** | ✅ COMPLETE | `docs/peu-rebuild/W4_P1_002_CAH_*.md` |
| **Security & Wargame Results** | ✅ COMPLETE | `reports/S2-E04_*.md`, `reports/S2-E01-L_*.md` |
| **Bridge Security Audit** | ✅ COMPLETE | `D5_R5_WP6/D5-WP6-C_BRIDGE_SECURITY_AUDIT.md` |
| **Benchmark Integrity** | ✅ COMPLETE | `D5_R5_WP6/D5-WP6-B_BENCHMARK_INTEGRITY.md` |
| **W3 Behavioral Verification** | ✅ COMPLETE | `D5_WP6/D5-WP6-D_W3_BEHAVIORAL_MATRIX.md` |
| **Authority Boundary Assessment** | ✅ COMPLETE | `D5_WP6/D5-WP6-E_AUTHORITY_BOUNDARY_ASSESSMENT.md` |
| **Tecuani Independence** | ✅ COMPLETE | `src/peu/src/w4_w3/tecuani_independence.hpp/cpp` |

---

## Current Verification Status

| Area | Status | Evidence |
|------|--------|----------|
| **Build System** | ✅ VERIFIED | Clean build, all targets compile |
| **Functional Tests** | ✅ VERIFIED | 110/110 tests pass (91 Room 2 + 1 AEAD + 11 Authority + 7 CAH) |
| **Stress Benchmarks** | ⚠️ PARTIAL | 3/7 pass (4 "failures" are rejection benchmarks by design) |
| **W3 Module Verification** | ❌ NOT VERIFIED | 0% unit tests, 0% integration tests for 6 W3 targets |
| **Bridge Security** | ❌ FAILED | 5 P0 blockers (no auth, integrity, replay, atomicity, fs) |
| **Authority Boundaries** | ⚠️ PARTIAL | Architecture correct, P0 bridge gaps undermine assurance |
| **W3 Module Integration** | ❌ MISSING | 0/6 modules wired into daemon |

---

## Quick Navigation

| Document | Purpose |
|----------|---------|
| **[CURRENT_STATE.md](CURRENT_STATE.md)** | Single engineering entry point — read this first |
| **[PROJECT_MAP.md](PROJECT_MAP.md)** | System architecture and component map |
| **[EVIDENCE_INDEX.md](EVIDENCE_INDEX.md)** | All original reports and evidence cataloged |
| **[GLOSSARY.md](GLOSSARY.md)** | Terminology reference |
| **[OPEN_QUESTIONS.md](OPEN_QUESTIONS.md)** | Unresolved engineering questions |
| **01_ARCHITECTURE/** | System architecture, PEU foundation, LawGic, authority boundaries |
| **02_SECURITY/** | Security findings, wargame evidence, failure analysis |
| **03_PERFORMANCE/** | Benchmarks, latency, execution efficiency |
| **04_MODULES/** | Module capabilities, relationships, evidence |
| **05_MISSIONS_AND_DECISIONS/** | Mission history, Founder decisions, authorizations |
| **06_ORIGINAL_EVIDENCE/** | Original report register, preservation register |
| **07_DIAGRAMS/** | Architecture diagrams (Mermaid/SVG) |
| **08_CHANGELOG/** | Hub maintenance log |

---

## HOW AN EXTERNAL AI REVIEWER SHOULD USE THIS HUB

1. **Start with [CURRENT_STATE.md](CURRENT_STATE.md)** — This is the single engineering entry point. It consolidates the current verified state of the entire system.

2. **Read [PROJECT_MAP.md](PROJECT_MAP.md)** — Understand the system architecture, component relationships, and authority boundaries.

3. **Consult relevant architecture and module documents** in `01_ARCHITECTURE/` and `04_MODULES/` for deep dives.

4. **Follow evidence links to original reports** — Every substantive conclusion links back to its original source report in `reports/`, `docs/peu-rebuild/`, or `D5_R5_WP6/`.

5. **Distinguish verified findings from hypotheses and proposals** — Use the explicit status categories:
   - **VERIFIED** — Supported by reproducible evidence
   - **PARTIALLY VERIFIED** — Some required behavior demonstrated
   - **IDENTIFIED — NOT YET RESOLVED** — Known issue, fix not yet implemented
   - **PROPOSED — NOT IMPLEMENTED** — Design exists, not in code
   - **FOUNDER AUTHORIZATION REQUIRED** — Requires explicit approval
   - **UNKNOWN — INSUFFICIENT EVIDENCE** — Cannot determine

6. **Check Founder decisions and authorization records** in `05_MISSIONS_AND_DECISIONS/` before recommending changes.

7. **Never assume an investigation is pending simply because a report is old or located in an archive.** Check `CURRENT_STATE.md` for current status.

8. **Respect authority boundaries** — PEU is the sovereign authority. FlowStation requests; PEU decides. Never propose changes that transfer enforcement authority to FlowStation.

---

## Authority & Classification

| Field | Value |
|-------|-------|
| **Mission** | AF-INTEL-HUB-001 |
| **Classification** | FOUNDER-AUTHORIZED DOCUMENTATION AND INTELLIGENCE ORGANIZATION |
| **Authority** | Founder — Sole Final Decision-Maker |
| **Repository** | AI-FlowStation |
| **Branch** | rebuild/peu-evidence-baseline (e660777) |
| **Related** | Sovereign_PEU (b0efe92) |

---

*This hub is the shared engineering intelligence layer. It does not introduce runtime dependencies, alter system authority, or participate in PEU execution. It exists to make existing engineering intelligence accessible.*