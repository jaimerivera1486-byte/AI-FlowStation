# S2-E02_PEU_AUTHORITY_AND_DEPENDENCY_MAP.md
## Mission S2-E02 — PEU Authority and Dependency Map

**Classification**: S2-E02 — Independent Correlation, Evidence Validation & Reconstruction Blueprint  
**Date**: 2026-12-02  
**Agent**: Nemotron 3 Ultra 550B A55B  
**Authority**: Founder — Sole Final Decision-Maker  

---

## SOVEREIGN PEU AUTHORITY CHAIN

```
┌─────────────────────────────────────────────────────────────────────────────┐
│                    SOVEREIGN PEU AUTHORITY HIERARCHY                        │
├─────────────────────────────────────────────────────────────────────────────┤
│                                                                             │
│   ┌─────────────────────────────────────────────────────────────────────┐   │
│   │                    FOUNDER (Human Operator)                          │   │
│   │  • Ultimate authority over all operations                            │   │
│   │  • Final approval on all integrations                                │   │
│   │  • Mission authorization                                              │   │
│   │  • Security exception grants                                         │   │
│   │  • Collaborator onboarding/offboarding                               │   │
│   └─────────────────────────────────────────────────────────────────────┘   │
│                                    │                                        │
│                                    ▼                                        │
│   ┌─────────────────────────────────────────────────────────────────────┐   │
│   │                    ROOM 0 — SOC / APEX PREDATOR                      │   │
│   │  (Sovereign_PEU/src/room0/room0_soc.{hpp,cpp})                      │   │
│   │                                                                     │   │
│   │  • Cross-room intelligence & threat radar (L1–L5)                  │   │
│   │  • Judge status bar & court score gauge                            │   │
│   │  • Override counter (2 max)                                        │   │
│   │  • Verdict feed (Art.16 compliance)                                │   │
│   │  • Justice log stream                                              │   │
│   │  • Room fall alarm & swarm deployment                              │   │
│   │  • Warrant tracker & 3FA session panel                             │   │
│   │  • AVP self-destruct feed                                          │   │
│   │  • **GL consensus threshold** (multi-room confirmation)            │   │
│   │  • Fuel line management (mesh heartbeat)                           │   │
│   │  • ScrambleBoot key distribution                                   │   │
│   │  • War Mode declaration (only Room 0/2)                            │   │
│   └─────────────────────────────────────────────────────────────────────┘   │
│                                    │                                        │
│                                    ▼                                        │
│   ┌─────────────────────────────────────────────────────────────────────┐   │
│   │                    ROOM 2 — LAWGIC / JUDGE                           │   │
│   │  (Sovereign_PEU/src/rooms/room2_lawgic/room_core.cpp — 1,060 lines) │   │
│   │                                                                     │   │
│   │  • **Sole Green Light Authority** — issues GL for critical actions │   │
│   │  • **3FA Collection** — TOTP + Undisputed Token + Flex Token       │   │
│   │  • **Warrant Issuance** — W2-<target>-<ts> with evidence hash      │   │
│   │  • **Threat Scoring** — L1 OBSERVE → L5 WARRANT (auto-escalation)  │   │
│   │  • **Room 3 Override** — 2 max, requires valid auth token          │   │
│   │  • **Room Fall Detection** — TuRF lateral mover logic + swarm      │   │
│   │  • **Justice Log** — Tamper-evident ring buffer (std::hash→HMAC)   │   │
│   │  • **Verdict Archive** — Art.16 compliance, courtroom banner       │   │
│   │  • **Judge Status Machine** — ACTIVE/PROBATION/WAR/SUSPENDED       │   │
│   │  • **Court Score Decay** — Automatic decay during quiet periods    │   │
│   │  • **AVP Port Self-Destruct** — Seal compromised ports             │   │
│   └─────────────────────────────────────────────────────────────────────┘   │
│                                    │                                        │
│              ┌─────────────────────┼─────────────────────┐                 │
│              ▼                     ▼                     ▼                 │
│   ┌──────────────────┐   ┌──────────────────┐   ┌──────────────────┐      │
│   │  ROOM 1          │   │  ROOM 3          │   │  ROOM 4          │      │
│   │  3FA Cert Gate   │   │  Retribution     │   │  AiZone /        │      │
│   │  (3FA Cert)      │   │  First Responder │   │  Threat Locator  │      │
│   │                  │   │                  │   │  (Tank Doctrine) │      │
│   └──────────────────┘   └──────────────────┘   └──────────────────┘      │
│                                    │                                        │
│                                    ▼                                        │
│   ┌─────────────────────────────────────────────────────────────────────┐   │
│   │                    ROOM 5 — SIT / DOOM SQUAD                        │   │
│   │  • Honeypot deployment on warranted targets                         │   │
│   │  • Active drop operations on confirmed threats                     │   │
│   │  • Complex ops require Commander authorization                     │   │
│   │  • Learns from every attack — live threat response lab             │   │
│   └─────────────────────────────────────────────────────────────────────┘   │
│                                    │                                        │
│                                    ▼                                        │
│   ┌─────────────────────────────────────────────────────────────────────┐   │
│   │                    ENFORCEMENT LAYER                                │   │
│   │  ┌──────────────────┐   ┌──────────────────┐                       │   │
│   │  │  BUZZKILL        │   │  ERM             │                       │   │
│   │  │ (Enforcement)    │   │ (Evidence/       │                       │   │
│   │  │ Warrant+GL req.  │   │  Ruling Manager) │                       │   │
│   │  │ Zero-tolerance   │   │ Evidence scoring │                       │   │
│   │  │ SIT escalation 3 │   │ Warrant/GL store │                       │   │
│   │  └──────────────────┘   └──────────────────┘                       │   │
│   └─────────────────────────────────────────────────────────────────────┘   │
│                                                                             │
│   ┌─────────────────────────────────────────────────────────────────────┐   │
│   │                    INFRASTRUCTURE LAYER                             │   │
│   │  • 8CV Engine (6-room, 0.27s tick, token validation)               │   │
│   │  • PredatorGate (Token birth/admit, HMAC, replay, strike/burn)    │   │
│   │  • ScrambleBoot (Key distribution, rotation, hostile detection)    │   │
│   │  • UnixRelay (AF_UNIX abstract namespace, priority dispatcher)    │   │
│   │  • Python JudgeServer (Sole GL Issuer)                             │   │
│   │  • Python ERM Server (Evidence scoring, threshold 0.75)            │   │
│   └─────────────────────────────────────────────────────────────────────┘   │
│                                                                             │
└─────────────────────────────────────────────────────────────────────────────┘
```

---

## AUTHORITY AND DEPENDENCY MATRIX

| Authority Level | Component | Authority Scope | Dependencies | Consumers |
|-----------------|-----------|-----------------|--------------|-----------|
| **SUPREME** | Founder (Human) | All operations | None | All |
| **ABSOLUTE** | Room 2 LawGic (Judge) | Sole Green Light Authority | 3FA Collection, ERM, Buzzkill, UnixRelay | All divisions (via GL) |
| **ABSOLUTE** | Python JudgeServer | Sole Green Light Issuer (Production) | OpenSSL HMAC, Unix socket | LawGic (via JudgeBridge) |
| **DELEGATED** | Room 0 (SOC/Apex) | Cross-room intel, GL consensus, fuel line, War Mode | LawGic (receives overrides), UnixRelay | All rooms (intel), LawGic |
| **DELEGATED** | Room 1 (3FA Cert) | External ingress auth (TCP + ChaCha20-Poly1305) | UnixRelay → Room 0 | Room 0, LawGic |
| **DELEGATED** | Room 3 (Retribution) | First responder, emergency protocol | LawGic (warrants/GL) | Room 4, Room 5 |
| **DELEGATED** | Room 4 (AiZone) | Threat locator, target acquisition | LawGic (warrants), Room 3 | Room 5 (SIT) |
| **DELEGATED** | Room 5 (SIT) | Honeypot, active drops, Commander auth | LawGic (warrants), Room 4 | None (terminal) |
| **OPERATIONAL** | Buzzkill | Enforcement (Warrant+GL required) | ERM (warrant/GL check), TokenEngine, FuelFlow, GateStats | All rooms (enforcement) |
| **OPERATIONAL** | ERM | Evidence scoring, warrant/GL storage, Room 0 apex copies | TokenEngine, FuelFlow, GateStats, Python ERM Server | Buzzkill, GreenLightTrigger, LawGic |
| **OPERATIONAL** | Buzzkill | Enforcement execution (STRIKE/STUN/ZAP/NUKE) | ERM (warrant/GL check), TokenEngine, FuelFlow, GateStats | All rooms |
| **OPERATIONAL** | GreenLightTrigger | Warrant/GL broadcast, validation, War Mode bypass | UnixRelay, LawGic (issuance) | Buzzkill, all rooms |
| **INFRASTRUCTURE** | 8CV Engine | 6-room mesh timing (0.27s tick), token validation | FCFlowCore, Stabilizer, EnergyBank | All rooms (energy), LawGic (validation) |
| **INFRASTRUCTURE** | PredatorGate | Token birth/admit (HMAC), replay, rate-limit, strike/burn | TokenEngine, FuelFlow, GateStats, RamWiper | All rooms (token enforcement) |
| **INFRASTRUCTURE** | Python JudgeServer | Sole Green Light issuer (HMAC-SHA256) | OpenSSL, Unix socket | LawGic (via JudgeBridge) |
| **OPERATIONAL** | Python ERM Server | Evidence scoring (threshold 0.75) | Unix socket | ERM (via ErmBridge) |
| **INFRASTRUCTURE** | ScrambleBoot | Boot hardening, key distribution, rotation, MDM detection | TokenEngine, FuelFlow, GateStats, PredatorGate | All rooms (boot) |
| **INFRASTRUCTURE** | UnixRelay | AF_UNIX abstract namespace, priority dispatcher (AUTHORITY→EMERGENCY→STANDARD→GATE) | AF_UNIX sockets | All rooms (IPC) |

---

## GREEN LIGHT AUTHORITY FLOW

```
┌─────────────────────────────────────────────────────────────────────────────┐
│                    GREEN LIGHT AUTHORITY FLOW                               │
├─────────────────────────────────────────────────────────────────────────────┤
│                                                                             │
│   OPERATOR REQUEST                                                         │
│        │                                                                   │
│        ▼                                                                   │
│   ┌─────────────────────────────────────────────────────────────────────┐  │
│   │ 3FA COLLECTION (LawGic Room 2)                                      │  │
│   │  ├── TOTP Pass/Fail                                                 │  │
│   │  ├── Undisputed Token Received                                      │  │
│   │  └── Flex Token Received                                            │  │
│   └─────────────────────────────────────────────────────────────────────┘  │
│        │                                                                   │
│        ▼ (validate_3fa() → all 3 factors present)                        │
│   ┌─────────────────────────────────────────────────────────────────────┐  │
│   │  JUDGE RULING (LawGic::issue_ruling)                                │  │
│   │  ├── GRANTED → Proceed to Warrant/GL                                │  │
│   │  └── DENIED → Relay RULING_DENIED to Room 0                        │  │
│   └─────────────────────────────────────────────────────────────────────┘  │
│        │                                                                   │
│        ▼                                                                   │
│   ┌─────────────────────────────────────────────────────────────────────┐  │
│   │  WARRANT ISSUANCE (LawGic::issue_warrant)                           │  │
│   │  ├── Requires valid 3FA                                            │  │
│   │  ├── Warrant ID: W2-<target>-<timestamp>                           │  │
│   │  ├── Crime + Evidence Hash                                         │  │
│   │  ├── Threat Level (LOW→CRITICAL)                                   │  │
│   │  └── Copied to Room 0 (Apex)                                       │  │
│   └─────────────────────────────────────────────────────────────────────┘  │
│        │                                                                   │
│        ▼                                                                   │
│   ┌─────────────────────────────────────────────────────────────────────┐  │
│   │  GREEN LIGHT ISSUANCE (LawGic::issue_green_light)                   │  │
│   │  ├── Requires non-empty warrant_id                                 │  │
│   │  ├── Action: ZAP / LOCK / HONEYPOT / CERTIFY                       │  │
│   │  ├── Judge Signature (HMAC-SHA256 from Python JudgeServer)         │  │
│   │  └── Broadcast via UnixRelay to ALL rooms                          │  │
│   └─────────────────────────────────────────────────────────────────────┘  │
│        │                                                                   │
│        ▼                                                                   │
│   ┌─────────────────────────────────────────────────────────────────────┐  │
│   │  ERM STORAGE (per-room)                                             │  │
│   │  ├── warrant stored (32 max per room)                              │  │
│   │  ├── green_light stored (32 max per room)                          │  │
│   │  ├── Room 0 receives copies of ALL warrants/GLs                    │  │
│   │  └── Buzzkill checks: erm_->has_warrant() && erm_->has_green_light()│  │
│   └─────────────────────────────────────────────────────────────────────┘  │
│        │                                                                   │
│        ▼                                                                   │
│   ┌─────────────────────────────────────────────────────────────────────┐  │
│   │  BUZZKILL EXECUTION (Buzzkill::execute)                             │  │
│   │  ├── Requires: erm_->has_warrant() && erm_->has_green_light()      │  │
│   │  ├── Modes: STRIKE/STUN/ZAP/NUKE                                   │  │
│   │  ├── Zero-Tolerance: execute_zero_tolerance() (no warrant needed)  │  │
│   │  ├── SIT Escalation: 3 hits → Room 5 (SIT Doom Squad)              │  │
│   │  └── Zap Records → Judge receipts                                   │  │
│   └─────────────────────────────────────────────────────────────────────┘  │
│        │                                                                   │
│        ▼                                                                   │
│   EXECUTION COMPLETE / VERDICT ARCHIVED (Art.16)                         │
│                                                                             │
└─────────────────────────────────────────────────────────────────────────────┘
```

---

## CROSS-DIVISION DEPENDENCY MAP

```
┌─────────────────────────────────────────────────────────────────────────────┐
│                         CROSS-DIVISION DEPENDENCIES                         │
├─────────────────────────────────────────────────────────────────────────────┤
│                                                                             │
│  DIVISION 1 (SOVEREIGN PEU) — AUTHORITATIVE FOUNDATION                     │
│  ┌─────────────────────────────────────────────────────────────────────┐   │
│  │  LawGic (Judge) ◄──────────────────────────────────────────────┐    │   │
│  │  Python JudgeServer ◄───────────────────────────────────────┐  │   │   │
│  │  Python ERM Server ◄────────────────────────────────────────┐ │  │   │
│  │  8CV Engine ◄────────────────────────────────────────────┐  │ │  │   │
│  │  Buzzkill ◄────────────────────────────────────────────┐  │ │  │   │
│  │  ERM ◄────────────────────────────────────────────────┐  │  │  │   │
│  │  PredatorGate ◄──────────────────────────────────────┐  │  │  │   │
│  │  Room 0 SOC ◄──────────────────────────────────────┐  │  │  │   │   │
│  │  UnixRelay ◄──────────────────────────────────────┐  │  │  │   │   │
│  │  JudgeBridge ◄──────────────────────────────────┐  │  │  │  │   │   │
│  │  GreenLightTrigger ◄──────────────────────────┐   │  │  │  │   │   │
│  │  ERM Bridge ◄────────────────────────────────┐  │  │  │  │  │   │   │
│  │  ScrambleBoot ◄────────────────────────────┐  │  │  │  │  │  │   │   │
│  │  War Mode ◄───────────────────────────────┐  │  │  │  │  │  │   │   │
│  │  ScrambleBoot ◄────────────────────────┐  │  │  │  │  │  │  │   │   │
│  └────────────────────────────────────────────┘  │  │  │  │  │  │   │   │
│       │                                          │  │  │  │  │  │   │   │
│       ▼                                          │  │  │  │  │  │   │   │
│  ┌─────────────────────────────────────────────┐  │  │  │  │  │   │   │
│  │  AUTHORITATIVE FOUNDATION (Division 1)       │  │  │  │  │   │   │   │
│  │  • LawGic Judge (sole Green Light authority)  │  │  │  │   │   │   │
│  │  • 8CV Engine (6-room, 0.27s tick)           │  │  │  │   │   │   │
│  │  • Buzzkill (warrant+GL enforcement)          │  │  │  │   │   │   │
│  │  • ERM (evidence scoring, warrant/GL store)  │  │  │  │   │   │   │
│  │  • Python JudgeServer (sole GL issuer)       │  │  │  │   │   │   │
│  │  • Python ERM Server (evidence scoring)      │  │  │  │   │   │   │
│  │  • Room 0 SOC (cross-room intel)             │  │  │  │   │   │   │
│  └─────────────────────────────────────────────┘  │  │  │  │   │   │   │
│                                                   │  │  │  │   │   │   │
│         ▲                                         │  │  │  │   │   │   │
│         │                                         │  │  │  │   │   │   │
│         ▼                                         ▼  ▼  ▼  ▼  ▼  ▼   │
│  ┌─────────────────────────────────────────────────────────────────┐   │
│  │                    DIVISION 5: AI-FLOWSTATION                   │   │
│  │  (Operates UNDER PEU Authority)                                │   │
│  │  ┌─────────────────┐ ┌─────────────────┐ ┌─────────────────┐   │   │
│  │  │ PEU Adapter     │ │ FC_FLOW Adapter │ │ Triage Adapter  │   │   │
│  │  │ 🔄 STUB         │ │ 🔄 STUB         │ │ 🔄 STUB         │   │   │
│  │  └─────────────────┘ └─────────────────┘ └─────────────────┘   │   │
│  │         │                   │                   │               │   │
│  │         ▼                   ▼                   ▼               │   │
│  │  ┌─────────────────────────────────────────────────────────┐  │   │
│  │  │              AI-FLOWSTATION CORE                        │  │   │
│  │  │  • 4-Room Dashboard (Command, Files, Terminal, AI)     │  │   │
│  │  │  • Pipeline FORGE→LOCK→SPLIT→SORT→INTEGRATE→VERIFY     │  │   │
│  │  │  • Logic Lock (SHA-256)                                 │  │   │
│  │  │  • PTY Terminal (C++ Operator Shell)                    │  │   │
│  │  │  • Memory Depot + Memory Bank                           │  │   │
│  │  │  • Governance/Authority Model                           │  │   │
│  │  │  • EightCVEngineImpl 🔄 STUB                            │  │   │
│  │  │  │                                                       │   │   │
│  │  │  ▼                                                       │   │   │
│  │  │  EvoFuse (LawGic Port) 🔄 STUB                         │  │   │
│  │  └─────────────────────────────────────────────────────────┘  │   │
│  └─────────────────────────────────────────────────────────────────┘   │
│                                                                         │
│         ▲                                                               │
│         │                                                               │
│         ▼                                                               │
│  ┌─────────────────────────────────────────────────────────────────┐   │
│  │                 DIVISION 4: FC_FLOW- (Endgame)                  │   │
│  │  ┌─────────┐ ┌─────────┐ ┌─────────┐ ┌─────────┐ ┌─────────┐    │   │
│  │  │ S0 Stub │ │ S1 Stub │ │ S2 Stub │ │ S3 Stub │ │ S4 Stub │    │   │
│  │  └─────────┘ └─────────┘ └─────────┘ └─────────┘ └─────────┘    │   │
│  │                                                                   │   │
│  │  ┌─────────────────────────────────────────────────────────┐     │   │
│  │  │           REAL IMPLEMENTATIONS (Not Wired)              │     │   │
│  │  │  • Censor (1,087 lines) — requires ERM                 │     │   │
│  │  │  • CrossBolt (libsodium PIN A/B)                       │     │   │
│  │  │  • BlackSeal / React / Reflex                           │     │   │
│  │  │  • Monitus (D3 port)                                    │     │   │
│  │  │  • PredatorGate / CrossValidator / BurnerBridge        │     │   │
│  │  │  • Fuel/Coin/Stats/RamWiper/Slingshot                  │     │   │
│  │  │  • ERM Stub (breaks Censor)                            │     │   │
│  │  └─────────────────────────────────────────────────────────┘     │   │
│  └─────────────────────────────────────────────────────────────────┘   │
│                                                                         │
│         ▲                                                               │
│         │                                                               │
│         ▼                                                               │
│  ┌─────────────────────────────────────────────────────────────────┐   │
│  │                 DIVISION 3: TRIAGE MONITUS (Dual Lock)          │   │
│  │  • Monitus Proof Engine (HMAC-SHA256, 6 components)            │   │
│  │  • Crossover Node (SHA-256 challenge)                          │   │
│  │  • Executor Node (XOR verification — MISMATCH!)                │   │
│  │  • Sector 4 Interceptor (honeypot/buzzkill tokens)             │   │
│  │  • Hardware DNA binding, Proof rotation, Order-bound execution │   │
│  └─────────────────────────────────────────────────────────────────┘   │
│                                                                         │
│         ▲                                                               │
│         │                                                               │
│         ▼                                                               │
│  ┌─────────────────────────────────────────────────────────────────┐   │
│  │                 DIVISION 2: SOVEREIGN_FC_FLOWSTATION            │   │
│  │  • 8CV Figure-8 Engine (Python, dual-loop, crossover)          │   │
│  │  • PredatorGate C++ (production HMAC, replay, strike/burn)     │   │
│  │  • Burner Gate Python (incomplete — admits without HMAC verify)│   │
│  │  • EvoFuse = 8CV HUB (NOT Judge)                               │   │
│  └─────────────────────────────────────────────────────────────────┘   │
│                                                                         │
└─────────────────────────────────────────────────────────────────────────┘
```

---

## DEPENDENCY RESOLUTION ORDER (Phase 1 → Phase 3)

```
PHASE 1: SOVEREIGN PEU FOUNDATION (Division 1)
├── PEU-001: Secure main branch; archive feature/rebrand
├── PEU-002: Production hardening (TEST_MODE, keys, sockets, HMAC justice log)
├── PEU-003: Complete daemon wiring (all 6 rooms)
├── PEU-004: JudgeBridge → Python JudgeServer wiring
├── PEU-005: Security hardening (HMAC justice log, replay, nonce, socket perms)
├── PEU-006: Compile/Wire Rooms 0,1,3,4,5 into daemon
├── PEU-007: Integration test (full Green Light flow)
└── PEU-008: Documentation & Evidence Package
    │
    ▼ PHASE 1 GATE (Founder Approval)
    
PHASE 2: AI-FLOWSTATION EVOLUTION (Division 5)
├── AFS-001: Deploy JudgeServer + ERM Server to Unix sockets
├── AFS-002: Wire PEU Adapter → JudgeServer (real GL flow)
├── AFS-003: Enable FC_FLOW_CORE_AVAILABLE=TRUE + link fc_flow_core
├── AFS-004: Port D1 8CV → AFS EightCVEngineImpl
├── AFS-005: Port D1 LawGic → AFS EvoFuse (full Judge)
├── AFS-006: Implement llama.cpp Native AI Provider
├── AFS-007: Port D3 Monitus Proof Engine (fix HMAC/XOR)
├── AFS-008: Wire Triage Adapter → Monitus Proof Engine
├── AFS-009: Wire FC_FLOW Adapter → CrossBolt/Reflex/Censor
├── AFS-010: E2E Integration Test (Pipeline + PEU + FC_FLOW + Triage)
└── AFS-011: OperatorAuth (Argon2id + TOTP)
    │
    ▼ PHASE 2 GATE (Founder Approval)
    
PHASE 3: MEXIFLOW INDUSTRIAL ENDGAME (Division 4)
├── MFI-001: Replace D4 EvoFuse stub with AFS EvoFuse (ported LawGic)
├── MFI-002: Replace D4 8CV stub with AFS 8CV (ported D1)
├── MFI-003: Port D1 ERM → D4; Wire Censor to real ERM
├── MFI-004: Wire CrossBolt + BlackSeal + React + Reflex into D4 sectors
├── MFI-005: Integrate D3 Monitus (Dual Lock) into D4 Monitus witnessing
├── MFI-006: Build S0-S6 with full component stack
├── MFI-007: Integrate AFS Pipeline → MFI Sectors
├── MFI-008: Implement MexiFLOW Industrial intelligence layer
├── MFI-009: Safety boundary enforcement (autonomous_industrial_execution_allowed = false)
├── MFI-010: Scoped pilot validation with industrial partner
└── MFI-011: Public milestone demonstration
    │
    ▼ FINAL GATE (Founder Approval)
```

---

## CRITICAL PATH ANALYSIS

| Critical Path Item | Current Status | Blocking | Resolution Target |
|-------------------|----------------|----------|-------------------|
| **Python JudgeServer Deployment** | Code complete, not deployed | Blocks all GL flow | Phase 1, Week 1 (AFS-001) |
| **PEU Adapter → JudgeServer** | STUB only | Blocks real GL flow | Phase 2, Week 2 (AFS-002) |
| **FC_FLOW_CORE_AVAILABLE=FALSE** | CMake flag FALSE | Blocks CrossBolt/Reflex/Censor | Phase 2, Week 3 (AFS-003) |
| **D1 8CV Port to D5** | STUB only | Blocks distributed 8CV | Phase 2, Week 4-6 (AFS-004) |
| **D1 LawGic Port to D5** | STUB only | Blocks local Judge authority | Phase 2, Week 7-10 (AFS-005) |
| **D3 Monitus HMAC/XOR Fix** | HMAC generated, XOR verified | Blocks Dual Lock | Phase 2, Week 11-13 (AFS-007) |
| **D4 ERM Stub** | Stub in CMake | Blocks Censor enforcement | Phase 3, Week 1-3 (MFI-003) |
| **D4 EvoFuse Stub** | 23-line stub | No Sector 2 Judge | Phase 3, Week 1-2 (MFI-001) |
| **D4 8CV Stub** | 25-line header only | No distributed 8CV | Phase 3, Week 3-4 (MFI-002) |
| **D4 Sectors S0-S6** | All STUBs | No sector operations | Phase 3, Week 5-8 (MFI-006) |

---

## SINGLE JUDGE / SINGLE 8CV / SINGLE ERM PRINCIPLE

```
┌─────────────────────────────────────────────────────────────────────────────┐
│                    SINGLE AUTHORITY PRINCIPLE                               │
├─────────────────────────────────────────────────────────────────────────────┤
│                                                                             │
│  ┌─────────────────────────────────────────────────────────────────────┐   │
│  │  SINGLE JUDGE AUTHORITY (LawGic / EvoFuse)                          │   │
│  │  ─────────────────────────────────────────────────────────────────  │   │
│  │  • ONLY Division 1 main branch LawGic has complete implementation   │   │
│  │  │   (1,060 lines C++ + Python JudgeServer)                        │   │
│  │  • Division 4 EvoFuse = 23-line STUB (no Judge logic)              │   │
│  │  • Division 5 EvoFuse = STUB (no Judge logic)                      │   │
│  │  • Division 2 has NO Judge (EvoFuse = 8CV hub)                     │   │
│  │  • Division 3 has NO Judge (Dual Lock only)                        │   │
│  │                                                                      │   │
│  │  → ALL Green Light issuance MUST flow through D1 LawGic            │   │
│  │  → D1 LawGic must be ported to D5 (AFS EvoFuse) as canonical       │   │
│  │  → D4 EvoFuse stub must be REPLACED with ported D1 LawGic          │   │
│  │  → NO parallel Judge authorities permitted                         │   │
│  └─────────────────────────────────────────────────────────────────────┘   │
│                                                                             │
│  ┌─────────────────────────────────────────────────────────────────────┐   │
│  │  SINGLE 8CV ENGINE (Distributed Tick)                               │   │
│  │  ─────────────────────────────────────────────────────────────────  │   │
│  │  • Division 1 EightCV = Authoritative (209 lines, 6-room, 0.27s)   │   │
│  │  • Division 2 Figure8Engine = Python, figure-8 topology            │   │
│  │  • Division 4 EightCV = 25-line STUB (header only)                 │   │
│  │  • Division 5 EightCVEngineImpl = STUB                             │   │
│  │                                                                      │   │
│  │  → Single authoritative 8CV = D1 EightCV (ported to all)           │   │
│  │  → D2 Figure-8 innovations (crossover entropy gates, HealthScorer) │   │
│  │    must be MERGED into D1 EightCV C++ implementation               │   │
│  │  → Each sector runs local 8CV tick loop; Sector 0 coordinates      │   │
│  └─────────────────────────────────────────────────────────────────────┘   │
│                                                                             │
│  ┌─────────────────────────────────────────────────────────────────────┐   │
│  │  SINGLE ERM (Evidence/Ruling Manager)                               │   │
│  │  ─────────────────────────────────────────────────────────────────  │   │
│  │  • Division 1 ERM = Authoritative (warrant/GL storage, scoring)   │   │
│  │  • Division 4 ERM = STUB (always returns false)                    │   │
│  │  • Division 5 ERM = STUB (no implementation)                       │   │
│  │                                                                      │   │
│  │  → Single ERM = D1 ERM (ported to D4, integrated in D5)           │   │
│  │  → D4 ERM stub MUST be replaced with ported D1 ERM                 │   │
│  │  → D1 Python ERM Server provides evidence scoring (threshold 0.75) │   │
│  └─────────────────────────────────────────────────────────────────────┘   │
│                                                                             │
└─────────────────────────────────────────────────────────────────────────────┘
```

---

## MERGE CONFLICT RESOLUTION MAP

| Component | D1 (Authoritative) | D2 | D3 | D4 | D5 | Resolution |
|-----------|-------------------|-----|-----|-----|-----|------------|
| **Judge/LawGic** | ✅ Complete (1,060 lines) | ❌ None | ❌ None | ❌ 23-line stub | ❌ STUB | **Use D1 LawGic as canonical; port to D5/D4** |
| **8CV Engine** | ✅ 209 lines (linear) | 🐍 Figure-8 (Python) | ❌ None | ❌ 25-line stub | ❌ STUB | **Merge D2 innovations into D1 C++; port to all** |
| **Enforcement** | ✅ Buzzkill (warrant+GL) | 🐍 BuzzkillEngine (callback) | ❌ None | ⚠️ Censor (unwired) | ❌ None | **Use D1 Buzzkill as canonical; port to D4 as Censor; wire ERM** |
| **ERM** | ✅ Complete + Python Server | ❌ None | ❌ None | ❌ STUB (always false) | ❌ STUB | **Use D1 ERM as canonical; port to D4; wire Censor** |
| **Token System** | ✅ PredatorGate (HMAC) | ⚠️ Python incomplete | ❌ None | ✅ libsodium (modern) | ❌ STUB | **Unify on libsodium; port D1/D2 to D4 crypto** |
| **Dual Lock** | ❌ None | ❌ None | ✅ HMAC/XOR (mismatch) | ⚠️ Monitus port | ❌ None | **Fix D3 HMAC/XOR; port to D4 Monitus; integrate in D5** |
| **Hardware Binding** | ❌ None | ❌ None | ✅ Hardware DNA | ✅ CrossBolt PIN A/B | ❌ None | **Unify on TPM 2.0 / CPU ID abstraction** |
| **Crypto Library** | OpenSSL | OpenSSL | OpenSSL | libsodium | ❌ None | **Migrate to libsodium (modern)** |

---

## AUTHORITY AND DEPENDENCY MAP COMPLETE

**All authority chains, dependency flows, critical paths, and merge conflicts mapped with evidence.**

*End of PEU Authority and Dependency Map*