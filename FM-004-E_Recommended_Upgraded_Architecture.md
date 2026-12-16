# FM-004-E — Recommended Upgraded Architecture

**Mission:** FM-004 — Downloads Intelligence Review & Upgraded Working Build Proposal
**Priority:** HIGH | **Mode:** Evidence-Based Engineering / Architecture Review
**Authority:** Founder-Controlled | **Execution:** READ-ONLY
**Date:** Tue Dec 15 2026

---

## 1. Recommendation

**Recommended: Alternative A — Native C++ / Unix Architecture** (with Alternative B as an acceptable variant if Python research tooling is desired).

### Why Alternative A

| Criterion | A (Recommended) | Rationale |
|-----------|----------------|-----------|
| **Security** | Best (fail-closed, no mocks, HMAC IPC, 0600 sockets, replay protection) | The existing build has 25 verified Green Light bypass vectors and 3 CRITICAL fail-open risks. A native C++ authority path eliminates these. |
| **Performance** | Best (no Python interpreter, no binding marshaling, in-process authority calls) | Measured Python test duration 1.34s reflects interpreter overhead; native C++ eliminates it. |
| **Startup** | Best EST (~100-200ms vs Python server startup) | Single binary; DeckConfig import measured at 158ms (Python proxy). |
| **Testability** | Best (single GoogleTest binary, no mock fallbacks) | Existing gaps: test_room2.cpp not in CMake (36 tests never run), 9 Python test failures. |
| **Simplicity** | Best (single daemon, one IPC contract to shell) | Existing architecture has 3 dashboards, missing binding sources, STUB adapters. |
| **Offline** | Best (no network, no Python, local models only) | Suitable for the ARM64 PRoot device with no guaranteed connectivity. |
| **Maintainability** | Best (single C++20 codebase, standard toolchain) | Mixed-language existing build is harder to debug and audit. |

Alternative A scores ~4.4/5 composite vs C at ~3.0/5. Alternative B (~4.3) is a close second only if Python research tooling is a hard requirement; it adds complexity without security benefit.

### Why not Alternative C
Alternative C preserves the broken Python authority path (TEST_MODE bypass, hardcoded keys, ERM mock fallback PASS, socket 0666, no replay protection). It scores 2/8 on security. **Not recommended** for a sovereign authority system.

### Why not Alternative D (as primary)
D offers best long-term scalability but highest operational complexity (5 daemons, service discovery, health checks). Justified only if sectors need independent deployment — not the case for a single-operator workstation. A can evolve toward D later if needed.

---

## 2. Architectural Invariants (Preserved)

| Invariant | Implementation in A |
|-----------|-------------------|
| AI assists; operator commands | AI Access Control: DENY ALL by default; explicit operator approval for tool use |
| Room 2 / Justice Py remains sole Green Light authority | Native C++ LawGic `issue_ruling()` is the only Green Light issuer; no Python in path |
| Sovereign PEU read-only and fail-closed | PEU daemon exposes query-only API; all mutations require warrant + Green Light; fail-closed on any failure |
| AI must never authorize execution | AI provider interface behind Access Control; providers cannot issue warrants or Green Lights |
| No direct PLC or actuator control | No PLC/actuator code in scope; system is an operator workstation, not an industrial controller |
| Preserve historical FC-FLOW and 8CV implementations | `src/peu/src/core/fc_flow_core.cpp`, `eight_cv.cpp`, `energy_bank.cpp`, `stabilizer.cpp` retained unchanged |
| Preserve proposal vs. verified distinction | Architecture document clearly separates verified implementations from proposals |
| Founder approval required for architectural changes | This document is a recommendation; no implementation without Founder approval |

---

## 3. Recommended Architecture Diagram

```
┌─────────────────────────────────────────────────────────────┐
│                    HUMAN OPERATOR                            │
│                 (ultimate authority, outside system)         │
└─────────────────────────────────────────────────────────────┘
                              │
                              ▼ AF_UNIX (0600), HMAC-SHA256
┌─────────────────────────────────────────────────────────────┐
│              OPERATOR SHELL (C++ client)                     │
│  • Real PTY terminal                                          │
│  • Read-only queries to daemon                                │
│  • Operator-initiated commands only                           │
│  • AI NEVER executes silently                                 │
└─────────────────────────────────────────────────────────────┘
                              │
                              ▼ AF_UNIX (0600), HMAC-SHA256
┌─────────────────────────────────────────────────────────────┐
│             SOVEREIGN DAEMON (single C++20 process)          │
│  ┌──────────────┐  ┌──────────────┐  ┌──────────────────┐  │
│  │ Room 2 Judge │  │   ERM        │  │ Green Light       │  │
│  │ (LawGic)     │  │ (scoring)    │  │ (Trigger + BUZZ)  │  │
│  │ sole GL issuer│ │ evidence     │  │ enforcement        │  │
│  └──────────────┘  └──────────────┘  └──────────────────┘  │
│  ┌──────────────┐  ┌──────────────┐  ┌──────────────────┐  │
│  │ TokenEngine  │  │ PredatorGate │  │ 8CV Engine        │  │
│  │ (HMAC-SHA256)│  │ (replay/rate)│  │ (0.27s tick)      │  │
│  └──────────────┘  └──────────────┘  └──────────────────┘  │
│  ┌──────────────┐  ┌──────────────┐  ┌──────────────────┐  │
│  │ AI Access    │  │ Execution    │  │ Justice Log       │  │
│  │ Control      │  │ Console      │  │ (HMAC session)    │  │
│  │ (DENY ALL)   │  │ (FORGE→VERIFY)│ │                  │  │
│  └──────────────┘  └──────────────┘  └──────────────────┘  │
└─────────────────────────────────────────────────────────────┘
                              │
                              ▼ AF_UNIX (0600), HMAC-SHA256 (optional)
                    ┌─────────────────────┐
                    │ Python tooling      │
                    │ (research only,     │
                    │  read-only queries, │
                    │  NO authority)      │
                    └─────────────────────┘
```

---

## 4. Component Responsibilities

| Component | Responsibility | Authority |
|-----------|---------------|-----------|
| Human Operator | Ultimate authority; issues commands | Override any decision |
| Operator Shell | Real PTY terminal; read-only queries | None (queries only) |
| Room 2 Judge (LawGic) | Sole Green Light issuer; warrant issuance; 3FA validation | GRANTED/DENIED rulings; signed warrants |
| ERM | Evidence scoring (threshold 0.75); incident detection | Scoring only; no GL issuance |
| Green Light Trigger | Warrant→GL→Buzzkill pipeline | Fires Buzzkill on valid GL + warrant |
| Buzzkill | Enforcement execution (tiers) | Executes authorized enforcement only |
| TokenEngine | HMAC-SHA256 FlexToken mint/verify | Token validation only |
| PredatorGate | Replay protection, strike/rate limiting | Gate decisions only |
| 8CV Engine | Sector health coordination; 0.27s tick energy accounting | Health observation only |
| AI Access Control | AI request mediation; DENY ALL default | None (approves/denies AI requests only) |
| Execution Console | FORGE→LOCK→SPLIT→SORT→INTEGRATE→VERIFY pipeline | Pipeline execution under Green Light |
| Justice Log | Tamper-evident audit (HMAC session key) | Append-only evidence |

---

## 5. Why This Delivers the Flow-Mission Vision

The Flow-Mission vision (from FM-003 and the Downloads evidence) is a sovereign, operator-controlled AI engineering environment where:
- The human operator commands; AI assists
- Room 2 (Judge) is the sole Green Light authority
- PEU is fail-closed and read-only
- No AI self-authorization

Alternative A delivers this by:
1. **Eliminating the Python authority path** — the single greatest security and reliability risk (25 bypass vectors, 3 CRITICAL fail-open risks)
2. **Unifying into one native C++ daemon** — eliminating missing binding sources, STUB adapters, and duplicated dashboards
3. **Preserving all verified C++ implementations** — LawGic, TokenEngine, Buzzkill, ERM, PredatorGate, 8CV, Execution Console, Operator Shell all retained
4. **Providing a clean, auditable IPC contract** — AF_UNIX with HMAC, 0600 sockets, replay protection
5. **Running on the actual hardware** — 8-core ARM64, 7.3GiB RAM; single-process native design fits within memory constraints

---

## 6. Honest Limitations

- **No native C++ Judge implementation exists yet** — LawGic `issue_ruling()` is currently a stub that denies without Python (S2-E02 MIG-001). Migrating it to C++ is P0 but requires Founder approval and test coverage parity.
- **Binding sources missing** — `peu_adapter_python` and `execution_console_python` sources are absent (only `.so` files). Alternative A does not depend on them; they are replaced by native calls.
- **Monitus source missing** — only compiled `.o` remains (RZ-001 finding). Sector 4 Monitus must be recovered or reimplemented before full five-sector correlation.
- **Benchmarks on AMD EPYC Debug -O0** — not representative of ARM64 Release performance; must be re-measured on target hardware.
- **Effort estimate** — W3 proposal estimates ~130 hours over 4 weeks for the minimal improvement path; full native migration may be more.

---

## 7. Migration Approach (Summary)

Per W3_MINIMAL_IMPROVEMENT_PROPOSAL.md:
- **Phase 1 (D1 Authority Restoration, weeks 1-2):** Wire JudgeBridge in daemon, remove ERM mock fallback, remove TEST_MODE, rotate SECRET_KEY, fix socket permissions, wire Rooms 1/3/4/5 in daemon
- **Phase 2 (D4 Enforcement Activation, weeks 2-3):** Remove ERM stub, add real D4 components, wire Censor to real ERM
- Full native C++ migration (MIG-001 Judge, MIG-002 ERM) follows after Phase 1/2 stability

**Next:** FM-004-F — Native Build and Integration Blueprint.
