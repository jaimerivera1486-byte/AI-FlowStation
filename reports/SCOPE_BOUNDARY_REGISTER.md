# SCOPE_BOUNDARY_REGISTER.md
## Sovereign PEU / Triage Monitus — Scope Boundary Register

**Classification:** INTELLIGENCE — Read-Only Investigation & Scope Definition  
**Date:** 2026-12-03  
**Authority:** Founder — Sole Final Decision-Maker  
**Status:** COMPLETE — Explicit scope boundaries with explicit exclusions

---

## 1. SCOPE PHILOSOPHY

**Principle:** "We are not building a new animal. We are recovering, understanding and strengthening the animal that already exists." — Founder Directive

**Scope Rule:** If it was not in the original Sovereign PEU architecture or its direct evolutionary descendants (D1-D4), it is **OUT OF SCOPE** unless explicitly authorized by the Founder.

---

## 2. IN SCOPE — Sovereign PEU Reconstruction (Primary Mission)

### 2.1 Core Authority Layer (Room 2 — LawGic)
| Component | Status | Scope Notes |
|-----------|--------|-------------|
| **LawGic Judge Core** | ✅ IN | 1060-line implementation: 3FA, warrant, GL, threat scoring, Room 3 override, Room Fall, recovery shards |
| **TokenEngine (FLEX)** | ✅ IN | HMAC-SHA256, factor separation, constant-time verify, TTL |
| **UNDISPUTED Core** | ✅ IN | 6-component HMAC, tick salt, decoy layer, dissolve/deny |
| **Python Judge Server** | ✅ IN | Sole Green Light issuer; HMAC-SHA256 rulings; Unix socket |
| **Python ERM Server** | ✅ IN | Evidence scoring, warrant threshold 0.75; Unix socket |

### 2.2 Transport & Mesh Layer
| Component | Status | Scope Notes |
|-----------|--------|-------------|
| **Unix Relay** | ✅ IN | Unix domain sockets, warrant/GL/alarm/war_mode broadcasts |
| **Enhanced Mesh Socket** | ✅ IN (from feature/rebrand) | HKDF, AEAD (ChaCha20-Poly1305), NonceStore (30s), transfer tokens, priority dispatcher |
| **HKDF Key Derivation** | ✅ IN | Session key diversification from master secret |
| **Transfer Tokens** | ✅ IN | Cross-room authorization delegation |

### 2.3 8CV Timing Engine (Recovered)
| Component | Status | Scope Notes |
|-----------|--------|-------------|
| **Tick Scheduler** | ✅ IN (Phase 2) | Configurable rate (default 3.7 Hz / 0.27s) |
| **Proof-of-Life Broadcast** | ✅ IN (Phase 2) | 3.7 Hz heartbeat to all sectors |
| **Figure-8 Topology** | ⚠️ EVALUATE | D2 dual-loop novelty; evaluate for adoption |
| **HealthScorer** | ⚠️ EVALUATE | D2 grace period + degraded/critical/failed states |
| **8 Workers** | ❌ OUT | Single-threaded MVP; defer to Phase 3 |

### 2.4 Enforcement Layer
| Component | Status | Scope Notes |
|-----------|--------|-------------|
| **Buzzkill** | ✅ IN | Zero-tolerance, warrant-based zap, surgical/SCORCHED/LIVE_BURN tiers |
| **HookNullifier** | ✅ IN | MID response (25-49): isolation actions |
| **DoomSquad** | ✅ IN | HIGH response (50-74): termination actions |
| **CommanderChannel** | ✅ IN | MAX response (75+): human alerts + lockdown |
| **Room 0 (SOC)** | ✅ IN | Key vault, room status, federal warrants, threat radar, war mode |

### 2.5 Cross-Division Integrations (Phased)
| Component | Phase | Scope Notes |
|-----------|-------|-------------|
| **D2 PredatorGate** | Phase 2b | Production C++; RAM wiper, fuel flow, strike system |
| **D2 Figure-8 8CV** | Phase 2b | Evaluate dual-loop + entropy gates + HealthScorer |
| **D3 Monitus HMAC ProofEngine** | Phase 2 | Fix XOR→HMAC; integrate with PEU LawGic |
| **D4 ERM** | Phase 2 | Port PEU ERM; replace stub |
| **D4 Censor** | Phase 2 | Wire to real ERM; 7-mode enforcement |
| **D4 BlackSeal/React/Reflex** | Phase 3 | Advanced enforcement layer |
| **D4 CrossBolt** | Phase 2 | TPM 2.0 hardware DNA + HKDF integration |
| **D2 PredatorGate** | Phase 2b | Production C++ with RAM wiper, fuel flow, stats |

---

## 3. EXPLICITLY OUT OF SCOPE (Without Explicit Founder Authorization)

### 3.1 Medical Device Domain
| Excluded | Reason |
|----------|--------|
| **PLC Control / SIL Certification** | Not in original architecture; industrial safety domain |
| **Dialysis Pump Hardware Integration** | Triage is simulator only; not PEU scope |
| **Infusion Pump / Ventilator Control** | Medical device control — separate certification |
| **Patient Data / PHI Handling** | HIPAA / clinical domain |
| **FDA / IEC 62304 / ISO 14974 Certification** | Clinical validation — separate mission |
| **Clinical Trials / Patient Safety** | Not in architecture |
| **Medical Device Firmware** | Triage is simulator/prototype only |

### 3.2 AI-FlowStation Development Factory
| Excluded | Reason |
|----------|--------|
| **AI-FlowStation Platform Development** | Separate mission (OP-11) |
| **Model Training Infrastructure** | Separate mission |
| **Dataset Management / MLOps** | Separate mission |
| **Model Serving / Inference API** | Separate mission |

### 3.3 MexiFLOW Industrial Intelligence
| Excluded | Reason |
|----------|--------|
| **MexiFLOW Industrial Platform** | Separate mission (OP-11) |
| **Manufacturing Execution System (MES)** | Not in architecture |
| **ERP / Supply Chain Integration** | Not in architecture |
| **Industrial IoT Gateway** | Not in architecture |

### 3.4 Advanced Cryptographic / Protocol (Deferred)
| Excluded | Reason |
|----------|--------|
| **ChaCha20-Poly1305 for Native Transport** | Only in mesh/socket-layer branch; not in main |
| **Post-Quantum Cryptography** | Not in architecture |
| **Zero-Knowledge Proofs** | Not in architecture |
| **Blockchain / DLT Integration** | Not in architecture |

### 3.5 Hardware / Infrastructure (Deferred)
| Excluded | Reason |
|----------|--------|
| **Custom ASIC / FPGA Design** | Not in architecture |
| **Custom PCB / Hardware Manufacturing** | Not in architecture |
| **Satellite / Mesh Network Hardware** | Not in architecture |

---

## 4. SCOPE BOUNDARY MATRIX

| Domain | In Scope | Out of Scope | Conditional (Requires FD) |
|--------|----------|--------------|---------------------------|
| **Sovereign PEU Core** | ✅ All | — | — |
| **Triage Monitus (D3)** | ✅ HMAC/XOR fix, 8CV MVP | — | Full D3 reconstruction |
| **D4 Advanced Enforcement** | ✅ Censor, BlackSeal, React, Reflex, CrossBolt | — | Full D4 sector completion |
| **D2 Capabilities** | ✅ PredatorGate, Figure-8 8CV eval | — | Full D2 integration |
| **Medical Devices** | — | ✅ PLC, SIL, FDA, IEC 62304, dialysis pump hardware | — |
| **AI-FlowStation Factory** | — | ✅ Platform, training, serving, MLOps | — |
| **MexiFLOW Industrial** | — | ✅ MES, ERP, supply chain, IIoT gateway | — |
| **Medical Certification** | — | ✅ FDA, IEC 62304, clinical trials | — |
| **PLC / SIL Control** | — | ✅ Industrial safety control | — |
| **Custom Hardware** | — | ✅ ASIC, FPGA, custom PCB | — |
| **Blockchain / DLT** | — | ✅ Not in architecture | — |
| **Post-Quantum Crypto** | — | ✅ Not in architecture | — |
| **ZK Proofs** | — | ✅ Not in architecture | — |

---

## 5. MEXIFLOW INDUSTRIAL SCOPE (FD-011 / UD-017)

**Explicit Founder Decision Required:** FD-011 / UD-017

| Option | Description | Recommendation |
|--------|-------------|----------------|
| **A) FULL INDUSTRIAL CONTROL** | PLC/SIL/emergency stop control | **REJECT** — Safety boundary violation |
| **B) INTELLIGENCE & DECISION SUPPORT ONLY** | Engineering workflows, manufacturing intelligence, decision support (NO direct PLC control) | **RECOMMENDED** — Aligns with "AI assists; operator commands" |
| **C) HYBRID** | Intelligence + supervised PLC interfaces (with safety interlocks) | **CONDITIONAL** — Requires explicit safety boundary design |

**Scope Boundary Rule:** "AI assists; operator commands" — **NO autonomous PLC/SIL/emergency control**. Execution physical layer remains in certified systems.

---

## 4. MEXIFLOW INDUSTRIAL SCOPE (FD-011 / UD-017)

**Explicit Founder Decision Required:** FD-011 / UD-017

| Option | Description | Recommendation |
|--------|-------------|----------------|
| **A) FULL INDUSTRIAL CONTROL** | PLC/SIL/emergency stop control | **REJECT** — Safety boundary violation |
| **B) INTELLIGENCE & DECISION SUPPORT ONLY** | Engineering workflows, manufacturing intelligence, decision support (NO direct PLC control) | **RECOMMENDED** — Aligns with "AI assists; operator commands" |
| **C) HYBRID** | Intelligence + supervised PLC interfaces (with safety interlocks) | **CONDITIONAL** — Requires explicit safety boundary design |

**Scope Boundary Rule:** "AI assists; operator commands" — **NO autonomous PLC/SIL/emergency control**. Execution physical layer remains in certified systems.

---

## 5. AUTHORITY BOUNDARY ENFORCEMENT

### 5.1 Authority Matrix (Enforced by Architecture)

| Authority | Holder | Can Issue | Can Execute | Can Override |
|-----------|--------|-----------|-------------|--------------|
| **Green Light** | **LawGic (Room 2) ONLY** | ✅ | ❌ | ❌ |
| **Warrant** | LawGic (via ERM score ≥ 0.75) | ✅ | ❌ | ❌ |
| **3FA Validation** | LawGic | ✅ | ❌ | ❌ |
| **Enforcement (Buzzkill/Censor)** | Buzzkill / Censor | ❌ | ✅ (requires warrant+GL) | ❌ |
| **Isolation** | HookNullifier | ❌ | ✅ (MID only) | ❌ |
| **Termination** | DoomSquad | ❌ | ✅ (HIGH only) | ❌ |
| **Lockdown** | CommanderChannel | ❌ | ✅ (MAX only) | ❌ |
| **Human Override** | Operator | ❌ | ❌ | ✅ |

### 5.2 Prohibited Authority Paths (Architecture-Enforced)

| Prohibited Path | Enforcement Mechanism |
|-----------------|----------------------|
| Room 0 → Green Light issuance | No `issue_green_light()` in Room 0 |
| Room 3 → Green Light issuance | No `issue_green_light()` in Room 3 |
| Room 4/5 → Green Light issuance | No `issue_green_light()` in Rooms 4/5 |
| ERM → Green Light | ERM only creates warrant; LawGic issues GL |
| HookNullifier → Green Light | No GL issuance method |
| DoomSquad → Green Light | No GL issuance method |
| CommanderChannel → Green Light | No GL issuance method |
| Python Judge → bypass LawGic | TEST_MODE removed; HMAC required |
| Any component → direct process kill | Buzzkill/Censor require warrant+GL |

---

## 7. TRANSPORT BOUNDARIES

### 7.1 Authorized Message Types

| Message Type | Source | Target | Authorization Required |
|--------------|--------|--------|------------------------|
| `WARRANT` | LawGic | All rooms | LawGic authority |
| `GREEN_LIGHT` | LawGic | All rooms | LawGic authority + HMAC |
| `ALARM` | Any room | All rooms | Room status = ALERT/WAR |
| `WAR_MODE` | Room 0 / Commander | All rooms | War mode active |
| `WAR_STOP` | Room 0 / Commander | All rooms | War mode ended |
| `RULING_REQUEST` | Room 1/3/4/5 | Python Judge | Valid 3FA tokens |
| `SCORE_EVIDENCE` | Any | Python ERM | Valid evidence bundle |

### 7.2 Transport Security Boundaries

| Layer | Mechanism | Boundary |
|-------|-----------|----------|
| **Unix Relay** | Unix domain sockets | Local machine only |
| **Enhanced Mesh Socket** | AEAD (ChaCha20-Poly1305) + HKDF + NonceStore | Encrypted, replay-protected |
| **Python Judge/ERM Sockets** | Unix domain sockets (0600) | Local machine, service users only |
| **Room-to-Room (via Relay)** | Warrant, GL, Alarm, War Mode | Authorized messages only |

---

## 8. CONTAINMENT & RESPONSE BOUNDARIES

### 8.1 Response Escalation Ladder (Enforced by Architecture)

| Level | Threat Points | Module | Action | Authorization Required |
|-------|---------------|--------|--------|------------------------|
| **NONE** | 0 | — | Monitor | — |
| **LOW** | 1-24 | Watchlist | Track PID/UID/IP | CampaignCorrelator |
| **MID** | 25-49 | HookNullifier | Isolation (drop caps, revoke net, namespace jail, SIGSTOP, memory scrub, close sockets) | CampaignCorrelator MID campaign |
| **HIGH** | 50-74 | DoomSquad | Termination (kill, memory wipe, cred revoke, socket teardown, full termination) | CampaignCorrelator HIGH campaign OR HookNullifier failure |
| **MAX** | 75+ | CommanderChannel | Human alert + Lockdown (PARTIAL/FULL via buzzkill) | CampaignCorrelator MAX campaign OR DoomSquad failure |

### 8.2 Containment Boundaries (Non-Negotiable)

| Boundary | Enforced By | Mechanism |
|----------|-------------|-----------|
| **Process isolation** | HookNullifier | namespace jail, capability drop |
| **Network isolation** | HookNullifier / DoomSquad | revoke network, socket teardown |
| **Memory containment** | HookNullifier / DoomSquad | memory scrub / memory wipe |
| **Credential containment** | DoomSquad / Censor | credential revoke |
| **Process termination** | DoomSquad / Buzzkill | SIGKILL, process tree kill |
| **System lockdown** | CommanderChannel | buzzkill lockdown (PARTIAL/FULL) |
| **Green Light issuance** | LawGic ONLY | HMAC-SHA256 ruling, 3FA validation |

---

## 9. SCOPE CHANGE CONTROL

### 9.1 Scope Change Process

| Change Type | Authority Required | Process |
|-------------|-------------------|---------|
| **Add In-Scope Component** | Founder (explicit) | Decision ID + architectural review |
| **Remove In-Scope Component** | Founder (explicit) | Decision ID + impact analysis |
| **Move Out-of-Scope → In-Scope** | Founder (explicit) | Decision ID + architecture review |
| **Clarify Boundary** | Technical Lead | Document in this register |

### 9.2 Scope Creep Prevention Rules

1. **No medical device scope** without explicit Founder authorization + regulatory review
2. **No PLC/SIL control** under any circumstances
3. **No AI-FlowStation factory features** in PEU reconstruction
4. **No MexiFLOW Industrial platform features** in PEU/Triage reconstruction
5. **No custom hardware** without explicit hardware procurement decision (FD-004)
5. **No clinical / patient data handling** without HIPAA/regulatory review
6. **No cloud / external API dependencies** for core authority path

---

## 10. SCOPE BASELINE (Frozen at Phase 0 Gate)

| Baseline Element | Value | Frozen At |
|------------------|-------|-----------|
| **Sovereign PEU Core** | 6 rooms, LawGic authority, 3FA, warrant/GL | Preservation Gate |
| **Triage D3 Core** | HMAC ProofEngine, Executor, Crossover | Fusion Gate |
| **D4 Enforcement** | Censor, BlackSeal, React, Reflex, CrossBolt | Cross-Division Gate |
| **D2 Capabilities** | PredatorGate, Figure-8 8CV eval | Cross-Division Gate |
| **Transport** | Unix Relay + HKDF/AEAD/NonceStore | Fusion Gate |
| **Python Services** | Judge Server, ERM Server | Fusion Gate |
| **MexiFLOW Scope** | INTELLIGENCE ONLY (FD-011) | Cross-Division Gate |

**Any deviation from this baseline requires explicit Founder decision (UD-XXX).**

---

**SCOPE BOUNDARY REGISTER COMPLETE** — All boundaries explicitly defined, medical/industrial/AI factory domains explicitly excluded, authority boundaries enforced by architecture, transport boundaries secured, containment boundaries non-negotiable.

*Prepared by: Nemotron 3 Ultra 550B A55B (ULTRA)*  
*Date: 2026-12-03*  
*Authority: Founder retains sole final authority*  
*File: `/root/FlowStation-CommandCenter/repos/AI-FlowStation/reports/SCOPE_BOUNDARY_REGISTER.md`*