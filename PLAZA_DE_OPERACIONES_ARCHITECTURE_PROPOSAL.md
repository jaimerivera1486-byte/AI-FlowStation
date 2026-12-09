# PLAZA_DE_OPERACIONES_ARCHITECTURE_PROPOSAL.md
## ULTRA — Proposed Demonstration Architecture

**Mission**: ULTRA — Six-Division Report Intelligence & Architecture Review  
**Date**: 2026-12-05  
**Classification**: FOUNDER-LEVEL ARCHITECTURE INTELLIGENCE  
**Authority**: Founder — Sole Final Decision-Maker  

---

## 1. EXECUTIVE SUMMARY

This document proposes the architecture for **Plaza de Operaciones — POC Demo Play**, a controlled demonstration theatre for the MexiFLOW Industrial initiative. The Plaza enables invited guests to observe controlled operational demonstrations and inspect evidence, while maintaining strict separation from production infrastructure and preserving Sovereign PEU authority boundaries.

**Status**: **PROPOSED CONCEPT** — Not implemented. Requires Founder approval before implementation.

---

## 2. PURPOSE & SCOPE

### 2.1 Purpose
Provide a controlled, auditable environment where authorized guests can:
- Observe live demonstrations of MexiFLOW Industrial capabilities
- Inspect evidence chains and enforcement decisions
- Understand the operator-authority model in action
- Evaluate the system for partnership/investment decisions

### 2.2 Scope Boundaries

| In Scope | Out of Scope |
|----------|--------------|
| Synthetic scenario demonstrations | Real industrial equipment control |
| Guest observation & evidence inspection | Guest operational control |
| Operator-authorized demonstrations | Production system integration |
| Evidence wall & audit trail display | Guest command authority |
| Controlled enforcement visualization | Production system access |
| Synthetic telemetry/evidence generation | Real industrial intervention |

### 2.3 Guiding Doctrine

> **"AI assists. Operator commands. Evidence proves."**

- Guests **observe**; they do **not command**
- Evaluators **inspect**; they do **not authorize** operations
- Synthetic scenarios **clearly labeled** as synthetic
- Demonstration infrastructure **isolated** from production
- Real industrial intervention requires **separate explicit authorization**

---

## 3. ARCHITECTURAL PLACEMENT

### 3.1 Division Assignment

| Component | Division | Rationale |
|-----------|----------|-----------|
| **Plaza Core** | **D6 — MexiFLOW Industrial** | Demonstration is an industrial-facing capability |
| **Demo Orchestration** | **D5 — AI-FlowStation** | Orchestration engine for demo scenarios |
| **Authority Enforcement** | **D1 — Sovereign PEU** | All demos require Warrant + GL |
| **Evidence Display** | **D3 — Triage Monitus** | Evidence chain visualization |
| **Enforcement Visualization** | **D4 — FC_FLOW** | Buzzkill/Censor/Reflex display |
| **Scenario Generation** | **D5 — AI-FlowStation** | Synthetic scenario generation |

### 3.2 Authority Boundary

```
┌─────────────────────────────────────────────────────────────────┐
│                    PLAZA DE OPERACIONES                          │
├─────────────────────────────────────────────────────────────────┤
│  ┌─────────────┐  ┌─────────────┐  ┌─────────────┐              │
│  │  Operator   │  │   Guest     │  │  Evaluator  │   Stations   │
│  │  Station    │  │   Seats     │  │   Console   │              │
│  └──────┬──────┘  └──────┬──────┘  └──────┬──────┘              │
│         │                │                │                      │
│         ▼                ▼                ▼                      │
│  ┌─────────────────────────────────────────────────────────┐    │
│  │              PLAZA ORCHESTRATION ENGINE (D5)             │    │
│  │  Scenario Manager │ Evidence Capture │ Demo Orchestrator  │    │
│  └────────────────────────────┬──────────────────────────────┘    │
│                               │                                    │
│         ┌─────────────────────┼─────────────────────┐            │
│         ▼                     ▼                     ▼            │
│  ┌─────────────┐      ┌─────────────┐      ┌─────────────┐      │
│  │  D1 PEU     │      │  D3 Triage  │      │  D4 FC_FLOW │      │
│  │  (Authority)│      │  (Evidence)   │      │(Enforcement)│      │
│  └─────────────┘      └─────────────┘      └─────────────┘      │
│                               │                                  │
│                    ┌──────────┴──────────┐                      │
│                    │  SYNTHETIC ENV      │                      │
│                    │ (Isolated from Prod)│                      │
│                    └─────────────────────┘                      │
└─────────────────────────────────────────────────────────────────┘
```

---

## 4. STATION SPECIFICATIONS

### 4.1 Operator Station
| Attribute | Specification |
|-----------|---------------|
| **Authority** | Full operational control (Rank 5) |
| **Capabilities** | Launch scenarios, authorize warrants, trigger GL, emergency stop |
| **Interface** | Dedicated terminal with full PEU dashboard access |
| **Authentication** | UNDISPUTED token + 3FA (hardware + PIN + biometric) |
| **Display** | Real-time enforcement view, telemetry, evidence chain |

### 4.2 Guest Seats
| Attribute | Specification |
|-----------|---------------|
| **Authority** | **Read-only observation** — NO command authority |
| **Capabilities** | View live demo, inspect evidence wall, request replays |
| **Interface** | Read-only dashboard terminals (kiosk mode) |
| **Authentication** | FLEX token + PIN (2FA) — no hardware DNA required |
| **Constraints** | Cannot issue warrants, cannot trigger GL, cannot stop demo |

### 4.3 Technical Evaluator Console
| Attribute | Specification |
|-----------|---------------|
| **Authority** | **Read-only inspection** — NO command authority |
| **Capabilities** | Deep-dive evidence inspection, enforcement logic review, crypto verification |
| **Interface** | Technical console with evidence wall access, code/log inspection |
| **Authentication** | FLEX token + PIN (2FA) + evaluator credential |
| **Capabilities** | Evidence chain traversal, crypto verification, enforcement logic audit |

### 4.4 Live Enforcement Display
| Attribute | Specification |
|-----------|---------------|
| **Purpose** | Real-time visualization of enforcement actions |
| **Data Sources** | Buzzkill events, PredatorGate events, Censor decisions, GL issuance |
| **Display** | Real-time event stream, enforcement decision tree, evidence chain |
| **Authority** | Read-only — NO control |

### 4.5 POC Demo Play Engine
| Attribute | Specification |
|-----------|---------------|
| **Purpose** | Orchestrate and execute synthetic demonstration scenarios |
| **Capabilities** | Scenario lifecycle management, synthetic telemetry injection, evidence capture |
| **Integration** | D5 Pipeline (FORGE→VERIFY), D1 PEU (Warrant/GL), D3/D4 (Evidence/Enforcement) |
| **Safety** | Synthetic-only mode, isolated from production, emergency stop |

### 4.6 Evidence Wall
| Attribute | Specification |
|-----------|---------------|
| **Purpose** | Immutable, auditable display of evidence chains |
| **Data Sources** | ERM scores, GL signatures, warrant records, enforcement logs, verdict archive |
| **Features** | Evidence chain traversal, crypto verification, timeline navigation |
| **Immutability** | Append-only, HMAC-SHA256 integrity, verdict archive backing |

### 4.7 Mission Control
| Attribute | Specification |
|-----------|---------------|
| **Purpose** | Central coordination and safety oversight |
| **Capabilities** | Scenario lifecycle management, emergency stop, guest management, audit logging |
| **Authority** | Operator Station + Plaza Coordinator (Rank 5) |
| **Safety** | Emergency stop kills all synthetic activity instantly |

---

## 5. DEMONSTRATION SEQUENCE

### 5.1 Standard Demo Sequence

| Step | Phase | Actor | Action | Authority Check |
|------|-------|-------|--------|-----------------|
| 1 | **Scenario Initialization** | Plaza Orchestrator (D5) | Load synthetic scenario, inject synthetic telemetry | D5 internal |
| 2 | **Authorized Operator Launch** | Operator (Rank 5) | Issue Warrant (L1-L5) for demo scenario | Warrant validation (D1) |
| 3 | **Detection** | Synthetic Sensors (D6 sim) | Anomaly detected in synthetic telemetry | Synthetic data only |
| 4 | **Evaluation** | ERM Server (D1) + Triage (D3) | Evidence scoring (≥0.75), Dual Lock proof | ERM ≥0.75 + Dual Lock |
| 4 | **Evaluation** | LawGic Judge (D1) | Warrant evaluation, GL decision | Warrant + ERM ≥0.75 |
| 5 | **Enforcement Decision** | Operator (Rank 5) | Review evidence, authorize/deny enforcement | Operator Rank 5 approval |
| 6 | **Enforcement Execution** | Buzzkill/Censor (D1/D4) | Execute enforcement action if authorized | GL required for execution |
| 7 | **Outcome Display** | Plaza Displays | Show enforcement result, evidence chain | Read-only display |
| 8 | **Evidence Inspection** | Guests/Evaluators | Inspect evidence wall, verify crypto | Read-only access |

### 5.2 Authorization Gates

| Gate | Check | Enforcement |
|------|-------|-------------|
| **Gate 1** | Warrant validity (L1-L5) | Reject if invalid/expired |
| **Gate 2** | ERM evidence score ≥ 0.75 | Reject if < 0.75 |
| **Gate 3** | Dual Lock proof valid (D3) | Reject if proof invalid |
| **Gate 4** | LawGic Green Light issued | Reject if no GL |
| **Gate 5** | Operator Rank 5 authorization | Reject if not Rank 5 |
| **Gate 6** | Synthetic mode confirmed | Reject if production mode |

---

## 6. SYNTHETIC ENVIRONMENT ISOLATION

### 6.1 Isolation Architecture

```
┌─────────────────────────────────────────────────────────────────┐
│                    PRODUCTION INFRASTRUCTURE                     │
│  ┌─────────┐  ┌─────────┐  ┌─────────┐  ┌─────────┐             │
│  │  D1 PEU │  │  D2 FS  │  │  D3 TM  │  │  D4 FC  │             │
│  │  PROD   │  │  PROD   │  │  PROD   │  │  PROD   │             │
│  └────┬────┘  └────┬────┘  └────┬────┘  └────┬────┘             │
└───────┼──────────────┼────────────┼──────────┼──────────────────┘
        │              │            │          │
        │   ISOLATION  │            │          │
        │   BOUNDARY   │            │          │
        ▼              ▼            ▼          ▼
┌─────────────────────────────────────────────────────────────────┐
│                    SYNTHETIC ENVIRONMENT (PLAZA)                 │
│  ┌─────────────┐ ┌─────────────┐ ┌─────────────┐ ┌───────────┐  │
│  │ Synthetic   │ │ Synthetic   │ │ Synthetic   │ │ Synthetic │  │
│  │ Telemetry   │ │ Scenarios   │ │ Evidence    │ │ Enforcement│  │
│  │ Generator   │ │ Engine      │ │ Generator   │ │ Simulator  │  │
│  └─────────────┘ └─────────────┘ └─────────────┘ └───────────┘  │
│                              │                                   │
│                    ┌─────────┴─────────┐                         │
│                    │  PLAZA ORCHESTRATOR (D5)                   │
│                    │  Scenario Mgr │ Evidence Capture │ Demo    │
│                    └────────────────────────────────────────────┘
└─────────────────────────────────────────────────────────────────┘
```

### 6.2 Isolation Mechanisms

| Mechanism | Implementation | Verification |
|-----------|----------------|--------------|
| **Network Isolation** | Separate network namespace / VLAN | Network policy verification |
| **Process Isolation** | Separate cgroups / containers | cgroup verification |
| **Data Isolation** | Separate databases / schemas | Schema verification |
| **Token Isolation** | Separate token namespace (synthetic tokens) | Token namespace validation |
| **Time Isolation** | Synthetic clock (configurable) | Clock source verification |
| **Emergency Stop** | Single kill switch kills all synthetic processes | Kill switch testing |

### 6.3 Synthetic Token System

| Token Type | Purpose | Distinguishing Feature |
|------------|---------|------------------------|
| **SYNTHETIC_UNDISPUTED** | Demo operator authority | Prefix `SYNTH_UND_` |
| **SYNTHETIC_FLEX** | Demo guest/evaluator | Prefix `SYNTH_FLX_` |
| **SYNTHETIC_WARRANT** | Demo warrants | Prefix `SYNTH_WRT_` |
| **SYNTHETIC_GREEN_LIGHT** | Demo GL | Prefix `SYNTH_GL_` |

**Rule**: Synthetic tokens **cannot** be used in production; production tokens **cannot** be used in synthetic environment.

---

## 7. DEMONSTRATION SCENARIOS

### 7.1 Standard Scenarios

| Scenario ID | Name | Description | Duration | Divisions Involved |
|------------|------|-------------|----------|-------------------|
| **DEMO-001** | "Anomaly Detection → Enforcement" | Industrial sensor anomaly → Warrant → GL → Enforcement | 15 min | D1, D3, D4, D5, D6 |
| **DEMO-002** | "Dual Lock Verification" | Dual Lock proof generation → Crossover → Executor verification | 10 min | D1, D3 |
| **DEMO-003** | "CrossBolt Authentication" | PIN A/B dual auth → Token issuance → Access grant | 8 min | D4 |
| **DEMO-004** | "Room Fall Simulation" | Authority chain break → Room Fall → Recovery | 12 min | D1, D5 |
| **DEMO-005** | "War Mode Authorization" | Operator + LawGic dual approval → War Mode | 15 min | D1, D5 |
| **DEMO-006** | "Evidence Chain Inspection" | Deep-dive evidence chain traversal + crypto verification | 20 min | D1, D3, D5 |

### 7.2 Scenario Structure

```yaml
scenario:
  id: DEMO-001
  name: "Anomaly Detection → Enforcement"
  description: "Industrial sensor anomaly triggers warrant → GL → enforcement"
  duration_minutes: 15
  synthetic: true
  divisions: [D1, D3, D4, D5, D6]
  steps:
    - step: 1
      name: "Scenario Initialization"
      actor: "Plaza Orchestrator (D5)"
      action: "Load scenario, inject synthetic telemetry"
      authority: "D5 internal"
    - step: 2
      name: "Authorized Operator Launch"
      actor: "Operator (Rank 5)"
      action: "Issue Warrant L3 for demo scenario"
      authority_check: "Warrant validation (D1)"
    - step: 3
      name: "Detection"
      actor: "Synthetic Sensors (D6 sim)"
      action: "Anomaly detected in synthetic telemetry"
      authority_check: "Synthetic data only"
    - step: 4
      name: "Evaluation"
      actor: "ERM Server (D1) + Triage (D3)"
      action: "Evidence scoring (≥0.75), Dual Lock proof"
      authority_check: "ERM ≥0.75 + Dual Lock"
    - step: 5
      name: "Green Light Decision"
      actor: "LawGic Judge (D1)"
      action: "Warrant evaluation, GL decision"
      authority_check: "Warrant + ERM ≥0.75"
    - step: 6
      name: "Enforcement Decision"
      actor: "Operator (Rank 5)"
      action: "Review evidence, authorize enforcement"
      authority_check: "Operator Rank 5 approval"
    - step: 7
      name: "Enforcement Execution"
      actor: "Buzzkill/Censor (D1/D4)"
      action: "Execute enforcement if authorized"
      authority_check: "GL required for execution"
    - step: 8
      name: "Outcome Display"
      actor: "Plaza Displays"
      action: "Show enforcement result, evidence chain"
      authority_check: "Read-only display"
    - step: 9
      name: "Evidence Inspection"
      actor: "Guests/Evaluators"
      action: "Inspect evidence wall, verify crypto"
      authority_check: "Read-only access"
```

---

## 8. SECURITY & AUTHORITY BOUNDARIES

### 8.1 Guest/Evaluator Constraints

| Role | Can Command? | Can Authorize? | Can Inspect Evidence? | Can Stop Demo? |
|--------|--------------|----------------|----------------------|----------------|
| **Guest** | ❌ No | ❌ No | ✅ Yes (read-only) | ❌ No |
| **Evaluator** | ❌ No | ❌ No | ✅ Yes (deep-dive) | ❌ No |
| **Operator** | ✅ Yes | ✅ Yes (Rank 5) | ✅ Yes | ✅ Yes (emergency stop) |
| **Plaza Coordinator** | ✅ Yes (orchestration) | ❌ No (no GL) | ✅ Yes | ✅ Yes (emergency stop) |

### 8.2 Authority Enforcement Points

| Check Point | Enforcement Mechanism | Failure Action |
|-------------|----------------------|----------------|
| **Guest Terminal Access** | FLEX token + PIN validation | Deny access |
| **Evaluator Console Access** | FLEX token + PIN + evaluator cred | Deny access |
| **Operator Station** | UNDISPUTED + 3FA | Deny access |
| **Scenario Launch** | Operator Rank 5 + Warrant | Abort launch |
| **Warrant Issuance** | LawGic Judge validation | Reject warrant |
| **Green Light Issuance** | LawGic Judge (sole authority) | Abort enforcement |
| **Enforcement Execution** | GL + Operator approval | Abort execution |
| **Evidence Access** | Read-only token validation | Deny access |

---

## 9. IMPLEMENTATION REQUIREMENTS

### 9.1 Core Components to Build

| Component | Division | Effort | Dependencies |
|-----------|----------|--------|--------------|
| **Plaza Orchestrator** | D5 | 4-6 weeks | D5 Pipeline, D1 PEU, D3, D4 |
| **Synthetic Telemetry Generator** | D5/D6 | 3-4 weeks | D6 telemetry models |
| **Synthetic Scenario Engine** | D5 | 3-4 weeks | D5 Pipeline |
| **Synthetic Evidence Generator** | D3/D5 | 2-3 weeks | D3 Proof Engine, D1 ERM |
| **Synthetic Enforcement Simulator** | D4/D5 | 2-3 weeks | D4 Enforcement |
| **Guest/Evaluator Terminals** | D5 | 2-3 weeks | D5 Dashboard |
| **Evidence Wall** | D3/D5 | 3-4 weeks | D3 Evidence, D1 ERM/Judge |
| **Live Enforcement Display** | D4/D5 | 2-3 weeks | D4 Enforcement |
| **Mission Control** | D5 | 2-3 weeks | D5 Dashboard |
| **Synthetic Token System** | D1/D5 | 2-3 weeks | D1 Token Authority |
| **Isolation Infrastructure** | D5/Infra | 3-4 weeks | Container/cgroup infra |
| **Emergency Stop System** | D5 | 1-2 weeks | All synthetic components |

### 9.2 Integration Points

| Integration | Producer | Consumer | Status |
|-------------|----------|----------|--------|
| Plaza → D1 Judge Server | Plaza Orchestrator | D1 Judge Server | 🔄 STUB |
| Plaza → D1 ERM Server | Plaza Orchestrator | D1 ERM Server | 🔄 STUB |
| Plaza → D3 Triage | Plaza Orchestrator | D3 Monitus | 🔄 STUB |
| Plaza → D4 Enforcement | Plaza Orchestrator | D4 Enforcement | 🔄 STUB |
| Plaza → D5 Pipeline | Plaza Orchestrator | D5 Pipeline | ✅ BUILT (internal) |
| Plaza → Synthetic Env | Plaza Orchestrator | Synthetic Env | 🎨 NEW |

---

## 10. SAFETY & COMPLIANCE

### 10.1 Safety Requirements

| Requirement | Implementation | Verification |
|-----------|----------------|--------------|
| **Synthetic-only mode enforcement** | Token namespace separation, network isolation | Automated tests |
| **No production data in synthetic env** | Separate databases, token namespaces | Data isolation tests |
| **Emergency stop < 1 second** | Single kill switch, cgroup kill | Chaos testing |
| **No guest command authority** | Read-only terminals, token validation | Penetration testing |
| **No evaluator command authority** | Read-only terminals, token validation | Penetration testing |
| **Synthetic scenarios labeled** | UI badges, metadata tags | UI testing |
| **Production isolation** | Network namespace, cgroups, separate DB | Network policy verification |

### 10.2 Compliance Requirements

| Requirement | Status | Evidence |
|-----------|--------|----------|
| **Article 16 (Privacy)** | ✅ COMPLIANT | Synthetic data only, no real PII |
| **Operator Authority** | ✅ COMPLIANT | Rank 5 required for all commands |
| **Evidence Integrity** | ✅ COMPLIANT | HMAC-SHA256 evidence chains |
| **Green Light Authority** | ✅ COMPLIANT | LawGic sole GL authority |
| **No Autonomous Execution** | ✅ COMPLIANT | Operator approval required |

---

## 11. IMPLEMENTATION ROADMAP

### Phase 1 — Foundation (Weeks 1-6)
| Week | Deliverable |
|------|-------------|
| 1-2 | Isolation infrastructure (containers, network, token namespaces) |
| 2-3 | Synthetic token system, basic isolation |
| 3-4 | Plaza Orchestrator core (scenario management) |
| 4-5 | Synthetic telemetry generator + scenario engine |
| 5-6 | Basic guest/evaluator terminals |

### Phase 2 — Core Demonstration (Weeks 7-12)
| Week | Deliverable |
|------|-------------|
| 7-8 | Synthetic telemetry generator + scenario engine |
| 8-9 | Synthetic evidence generator (D1 ERM + D3 Proof Engine) |
| 9-10 | Synthetic enforcement simulator (D4) |
| 10-11 | Evidence Wall + Live Enforcement Display |
| 11-12 | Guest/Evaluator terminals + Mission Control |

### Phase 3 — Integration & Hardening (Weeks 13-18)
| Week | Deliverable |
|------|-------------|
| 13-14 | End-to-end demo scenarios (DEMO-001 through DEMO-006) |
| 15-16 | Security hardening, penetration testing |
| 17-18 | Documentation, runbooks, operator training |

---

## 12. RISK ASSESSMENT

| Risk | Likelihood | Impact | Mitigation |
|------|------------|--------|------------|
| **Synthetic env leaks to production** | LOW | CRITICAL | Network isolation, token namespaces, automated tests |
| **Guest gains command access** | LOW | HIGH | Read-only terminals, token validation, pen testing |
| **Synthetic data confused with real** | LOW | HIGH | Clear labeling, separate namespaces, UI badges |
| **Demo failure during guest visit** | MEDIUM | MEDIUM | Scenario rehearsal, fallback scenarios |
| **Evidence wall performance** | MEDIUM | MEDIUM | Pagination, caching, async loading |
| **Synthetic token leakage** | LOW | HIGH | Namespace isolation, automated scans |
| **Plaza becomes production dependency** | LOW | HIGH | Architectural review, separate repo |

---

## 13. FOUNDER DECISIONS REQUIRED

| Decision ID | Decision | Options | Recommendation |
|-------------|----------|---------|----------------|
| FD-PLAZA-01 | **Plaza Status** | A) Proposed concept (label as such) B) Implemented (show evidence) | **Option A** — Label as proposed concept |
| FD-PLAZA-02 | **Division Ownership** | A) D6 owns Plaza Core B) D5 owns Plaza Core C) New Plaza Division | **Option B** — D5 owns (orchestration expertise) |
| FD-PLAZA-03 | **Guest Access Level** | A) Read-only observation B) Limited interaction (scenario selection) | **Option A** — Read-only only |
| FD-PLAZA-04 | **Evaluator Access** | A) Deep evidence inspection B) Evidence + limited interaction | **Option A** — Deep inspection only |
| FD-PLAZA-04 | **Synthetic vs Production Data** | A) Strict separation (separate DBs) B) Shared DB with tags | **Option A** — Strict separation |
| FD-PLAZA-05 | **Emergency Stop Scope** | A) Plaza only B) Plaza + dependent synthetic C) Plaza + production | **Option A** — Plaza only |
| FD-PLAZA-06 | **Plaza in Venture Dossier** | A) Include as proposed B) Include as implemented C) Exclude | **Option A** — Include as proposed concept |

---

## 14. CONCLUSION

The Plaza de Operaciones is a **proposed demonstration architecture** for the MexiFLOW Industrial initiative. It provides a controlled, auditable environment for guests to observe the Sovereign architecture in action while maintaining strict authority boundaries and production isolation.

**Key Architectural Decisions:**
1. **D5 (AI-FlowStation) owns Plaza Core** — orchestration expertise
2. **D1 (Sovereign PEU) provides authority** — all demos require Warrant + GL
3. **D3/D4 provide evidence/enforcement visualization** — read-only displays
4. **Strict synthetic/production isolation** — token namespaces, network isolation
4. **Guest/Evaluator = read-only** — no command authority
5. **Plaza = PROPOSED CONCEPT** — not implemented, labeled as such

**Next Steps**: Founder approval of FD-PLAZA-01 through FD-PLAZA-06 → Phase 1 implementation.

---

**Proposal Complete** — Ready for Founder review and decision.

**Report Generated**: 2026-12-05  
**Authority**: Founder — Sole Final Decision-Maker  
**Classification**: FOUNDER-LEVEL ARCHITECTURE INTELLIGENCE