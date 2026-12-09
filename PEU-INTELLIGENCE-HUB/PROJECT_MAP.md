# PROJECT_MAP.md

## AI-FlowStation System Architecture Map

---

## High-Level System Map

```
┌─────────────────────────────────────────────────────────────────────────────┐
│                         SOVEREIGN PEU (Authority)                           │
│  ┌─────────────────────────────────────────────────────────────────────┐   │
│  │                        LAYER 0: CORE FOUNDATION                     │   │
│  │  ┌─────────────┐  ┌─────────────┐  ┌─────────────┐  ┌───────────┐  │   │
│  │  │  TokenEngine│  │  FuelFlow   │  │ GateStats   │  │ Predator  │  │   │
│  │  │  (HMAC)     │  │ (Rate Limit)│  │ (Atomic)    │  │  Gate     │  │   │
│  │  └─────────────┘  └─────────────┘  └─────────────┘  └───────────┘  │   │
│  │  ┌─────────────┐  ┌─────────────┐  ┌─────────────┐  ┌───────────┐  │   │
│  │  │ Undisputed  │  │  Scramble   │  │  CrossBolt  │  │  RAM      │  │   │
│  │  │  Coin       │  │  Boot       │  │  (Crypto)   │  │  Wiper    │  │   │
│  │  └─────────────┘  └─────────────┘  └─────────────┘  └───────────┘  │   │
│  └─────────────────────────────────────────────────────────────────┘   │
│  ┌─────────────────────────────────────────────────────────────────┐   │
│  │                    LAYER 1: ROOMS (Authority)                    │   │
│  │  ┌──────────┐  ┌──────────────┐  ┌───────────┐  ┌────────────┐  │   │
│  │  │ Room 0   │  │ Room 1       │  │ Room 2    │  │ Room 3     │  │   │
│  │  │ Apex/SOC │  │ 3FA Cert     │  │ LawGic    │  │ Retribution│  │   │
│  │  │          │  │ Gate         │  │ (Judge)   │  │ Force      │  │   │
│  │  └──────────┘  └──────────────┘  └───────────┘  └────────────┘  │   │
│  │  ┌──────────────┐  ┌────────────────┐                          │   │
│  │  │ Room 4       │  │ Room 5         │                          │   │
│  │  │ AiZone/      │  │ SIT/Doom Squad │                          │   │
│  │  │ Interceptor  │  │ (Special Ops)  │                          │   │
│  │  └──────────────┘  └────────────────┘                          │   │
│  └─────────────────────────────────────────────────────────────────┘   │
│  ┌─────────────────────────────────────────────────────────────────┐   │
│  │                 LAYER 2: INTEGRATION LAYER                       │   │
│  │  ┌──────────────┐  ┌──────────────────┐  ┌───────────────────┐  │   │
│  │  │ ERM Bridge   │  │ GreenLight       │  │ Judge Bridge      │  │   │
│  │  │              │  │ Trigger          │  │                   │  │   │
│  │  └──────────────┘  └──────────────────┘  └───────────────────┘  │   │
│  │  ┌──────────────┐  ┌──────────────────┐                          │   │
│  │  │ Auth Flow    │  │ Unix Relay       │                          │   │
│  │  │              │  │ (Socket Layer)   │                          │   │
│  │  └──────────────┘  └──────────────────┘                          │   │
│  └─────────────────────────────────────────────────────────────────┘   │
│  ┌─────────────────────────────────────────────────────────────────┐   │
│  │                  LAYER 3: COORDINATION & INDEPENDENCE            │   │
│  │  ┌──────────────┐  ┌──────────────────┐  ┌───────────────────┐  │   │
│  │  │ CAH          │  │ Tecuani          │  │ Tecuani           │  │   │
│  │  │ Coordinator  │  │ Coordinator      │  │ Independence      │  │   │
│  │  └──────────────┘  └──────────────────┘  └───────────────────┘  │   │
│  └─────────────────────────────────────────────────────────────────┘   │
└─────────────────────────────────────────────────────────────────────────┘
                                    │
                                    │ shared/ directory interface
                                    ▼
┌─────────────────────────────────────────────────────────────────────────────┐
│                      AI-FLOWSTATION (Orchestration)                         │
│  ┌─────────────────────┐  ┌─────────────────────┐  ┌───────────────────┐   │
│  │  Pipeline           │  │  Dashboard          │  │  Governance       │   │
│  │  Orchestration      │  │  (MexiFlow)         │  │  (Policy)         │   │
│  └─────────────────────┘  └─────────────────────┘  └───────────────────┘   │
│          │                     │                        │                   │
│          └────────────────────┼────────────────────────┘                   │
│                               ▼                                             │
│                  ┌─────────────────────────┐                                │
│                  │    PEU Bridge Layer     │  ← Request-only interface     │
│                  └─────────────────────────┘                                │
└─────────────────────────────────────────────────────────────────────────────┘
```

---

## Directory Structure Map

```
AI-FlowStation/
├── CMakeLists.txt                    # Root build configuration
├── README.md                         # Project overview
├── PEU-INTELLIGENCE-HUB/             # ← THIS HUB
│   ├── README.md                     # Hub entry point
│   ├── CURRENT_STATE.md              # Single engineering entry point
│   ├── PROJECT_MAP.md                # This file
│   ├── EVIDENCE_INDEX.md             # All reports cataloged
│   ├── GLOSSARY.md                   # Terminology reference
│   ├── OPEN_QUESTIONS.md             # Unresolved items
│   ├── 01_ARCHITECTURE/              # System architecture
│   ├── 02_SECURITY/                  # Security findings
│   ├── 03_PERFORMANCE/               # Benchmarks & efficiency
│   ├── 04_MODULES/                   # Module intelligence
│   ├── 05_MISSIONS_AND_DECISIONS/    # Mission history & decisions
│   ├── 06_ORIGINAL_EVIDENCE/         # Original report register
│   ├── 07_DIAGRAMS/                  # Architecture diagrams
│   └── 08_CHANGELOG/                 # Hub maintenance log
│
├── src/
│   ├── peu/                          # SOVEREIGN PEU FOUNDATION
│   │   ├── CMakeLists.txt
│   │   ├── include/                  # Public headers (mesh_*.h, mesh_*.hpp)
│   │   ├── src/                      # Implementation
│   │   │   ├── auth/                 # JudgeBridge, AuthFlow, SovereignShield
│   │   │   ├── burners/              # Core modules (ERM, Buzzkill, ERM, etc.)
│   │   │   ├── cah/                  # CAH Coordinator
│   │   │   ├── core/                 # Core types, mesh_types, mesh_constants
│   │   │   ├── crypto/               # CrossBolt crypto
│   │   │   ├── daemon/               # Sovereign daemon
│   │   │   ├── integration/          # ERM Bridge, GreenLight Trigger
│   │   │   ├── relay/                # Unix Relay, War Mode
│   │   │   ├── rooms/                # Room 0-5 implementations
│   │   │   ├── tecuani/              # Tecuani Coordinator + Independence
│   │   │   ├── w4_w3/                # W3 Build Targets A-F
│   │   │   ├── cah/                  # CAH Coordinator
│   │   │   ├── tecuani/              # Tecuani Coordinator
│   │   │   └── w4_w3/                # W3 Build Targets A-F
│   │   ├── tests/                    # 8 test executables
│   │   └── CMakeLists.txt
│   │
│   ├── flowstation/                  # AI-FLOWSTATION (Orchestration)
│   │   ├── bridge/                   # PEU Bridge (C++)
│   │   │   ├── peu_bridge.hpp/cpp
│   │   │   └── CMakeLists.txt
│   │   ├── peu_bridge/               # PEU Bridge (Python)
│   │   │   └── __init__.py
│   │   ├── pipeline/                 # Pipeline orchestration
│   │   ├── engine/                   # Engine core
│   │   ├── security/                 # Security components
│   │   └── version_one/              # Version 1 components
│   │
│   └── bridge/                       # Legacy bridge (deprecated)
│
├── src/peu/include/                  # PEU public headers
│   ├── mesh_types.h                  # Core type definitions
│   ├── mesh_constants.h              # Constants
│   ├── mesh_kek.hpp                  # HKDF-SHA256 key derivation
│   ├── mesh_socket.hpp               # Socket layer (abstract ns, priority)
│   └── mesh_transfer_token.hpp       # Transfer token format
│
├── docs/
│   ├── peu-rebuild/                  # PEU Reconstruction docs
│   │   ├── W3_*.md                   # W3 LawGic reports
│   │   ├── W4_P1_002_CAH_*.md        # CAH architecture
│   │   └── evidence/                 # Supporting evidence
│   └── ...
│
├── reports/                          # Engineering reports
│   ├── SECTOR2_*.md                  # Sector 2 discovery (49 reports)
│   ├── PEU_REPORT1-6_*.md           # PEU reconstruction (6 reports)
│   ├── S2-E01-L_*.md                # Lightning intelligence
│   ├── S2-E04_*.md                  # Authority chain, fail-closed, etc.
│   ├── D5_R5_WP6/                    # WP6 evidence (6 reports)
│   ├── TRIAGE_REPORT_*.md           # Triage reports
│   ├── PEU_REPORT1-6_*.md           # PEU reconstruction
│   └── ...                           # 200+ engineering reports
│
├── docs/peu-rebuild/evidence/        # Supporting evidence for PEU rebuild
│
├── shared/                           # PEU ↔ FlowStation interface
│   ├── .pin                          # Operator PIN
│   ├── .session                      # PEU session state
│   ├── audit.log                     # PEU append-only audit
│   ├── pipeline_state.json           # FlowStation pipeline state
│   └── *_req_*.json                  # Bridge request files
│
├── build/                            # Build artifacts (gitignored)
├── build_test/                       # Test build artifacts
├── testing/                          # Testing infrastructure
│
├── D5_R5_WP6/                        # WP6 evidence (WP6-A through WP6-F)
│   ├── D5-WP6-A_REPOSITORY_RECONCILIATION.md
│   ├── D5-WP6-B_BENCHMARK_INTEGRITY.md
│   ├── D5-WP6-C_BRIDGE_SECURITY_AUDIT.md
│   ├── D5-WP6-D_W3_BEHAVIORAL_MATRIX.md
│   ├── D5-WP6-E_AUTHORITY_BOUNDARY_ASSESSMENT.md
│   └── D5-WP6-F_DIVISION5_ENGINEERING_VERDICT.md
│
├── PEU-INTELLIGENCE-HUB/             # ← THIS HUB
│
├── build/                            # Build artifacts
├── build_test/
├── Testing/
└── ...
```

---

## Communication Flow Map

```
┌─────────────────────────────────────────────────────────────────────────────┐
│                         REQUEST FLOW: FlowStation → PEU                     │
└─────────────────────────────────────────────────────────────────────────────┘

FlowStation                          shared/                          PEU
┌─────────────────┐                  ┌─────────────┐                  ┌──────────────┐
│                 │                  │             │                  │              │
│ Bridge.request_ │─────────────────▶│ verification│                  │              │
│ verification()  │                  │ _req_*.json │                  │              │
│                 │                  │             │                  │              │
└─────────────────┘                  └─────────────┘                  │              │
       │                                                                    │
       │                                                                    │
       ▼                                                                    │
    [FILESYSTEM]                                                         [PEU PROCESS]
  shared/                                                              ┌─────────┐
  verification_req_                                                     │ Polls/  │
  1234567890.json ────────────────────────────────────────────────────▶│ Consumes│
                                                                      └────┬────┘
                                                                           │
                                                                           ▼
                                                                  ┌──────────────┐
                                                                  │ PEU Validates│
                                                                  │ - 3FA tokens │
                                                                  │ - Warrants   │
                                                                  │ - GL status  │
                                                                  └──────┬───────┘
                                                                         │
                                                                         ▼
                                                                  ┌──────────────┐
                                                                  │ PEU Writes   │
                                                                  │ - audit.log  │
                                                                  │ - warrant    │
                                                                  │ - green light│
                                                                  └──────┬───────┘
                                                                         │
                                                                         ▼
                                                shared/audit.log ◀──────────┘
                                                      │
                                                      ▼
                                              ┌───────────────┐
                                              │ Bridge.get_   │
                                              │ audit_log()   │
                                              └───────────────┘
```

---

## Module Dependency Graph

```
                    ┌─────────────────┐
                    │   TokenEngine   │◀──────────────────────┐
                    └────────┬────────┘                         │
                             │                                  │
              ┌──────────────┼──────────────┐                   │
                             ▼              ▼                   │
                    ┌──────────────┐ ┌──────────────┐          │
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
      │  ERM Bridge  │ │ GreenLight Trig │ │  Judge Bridge│
      └──────┬───────┘ └────────┬────────┘ └──────┬───────┘
             │                  │                  │
             └──────────────────┼──────────────────┘
                                ▼
                      ┌─────────────────────┐
                      │    Unix Relay       │
                      │  (Socket Layer)     │
                      └──────────┬──────────┘
                                 │
                    ┌────────────┼────────────┐
                    ▼            ▼            ▼
              ┌──────────┐ ┌──────────┐ ┌──────────┐
              │  Room 0  │ │ Room 1-5 │ │  FlowSt. │
              │  (Apex)  │ │ (1-5)    │ │  Bridge  │
              └──────────┘ └──────────┘ └──────────┘
```

---

## Authority Flow Map

```
                        ┌─────────────────────┐
                        │      OPERATOR       │
                        │   (Sole Authority)  │
                        └──────────┬──────────┘
                                   │
                          ┌────────▼────────┐
                          │     .pin file   │  ← Operator controlled
                          └────────┬────────┘
                                   │
         ┌─────────────────────────┼─────────────────────────┐
         ▼                         ▼                         ▼
┌─────────────────┐       ┌─────────────────┐       ┌─────────────────┐
│    PEU (PEU)    │       │  FlowStation    │       │    Tecuani      │
│  (Sovereign)    │       │ (Orchestration) │       │ (Independence)  │
└────────┬────────┘       └────────┬────────┘       └────────┬────────┘
         │                         │                         │
    ┌────┴────┐              ┌─────┴─────┐              ┌────┴────┐
    │ Authority│         ┌─────▼──────┐   ┌───────────▼─────┐
    │ Decisions│         │ Requests   │   │ Local Ops     │
    │          │         │ (verify,   │   │ (evidence,    │
    │          │         │  recovery) │   │  registry,    │
    │          │         └────────────┘   │  recovery,    │
    │          │                          │  verification,│
    │          │                          │  authority,   │
    │          │                          │  decisions)   │
    │          │                          └───────────────┘
    │          │
    ▼          ▼
┌─────────────────────────────────────────────────────────────────┐
│                    SHARED/ DIRECTORY INTERFACE                   │
│  .pin ◀── Operator    .session ── PEU▶Bridge    audit.log ◀── PEU│
│  *_req_*.json ── Bridge▶PEU    pipeline_state.json ── FS▶       │
└─────────────────────────────────────────────────────────────────┘
```

---

## Data Flow Map

| Flow | Source | Destination | Interface | Authority |
|------|--------|-------------|-----------|-----------|
| **Verification Request** | FlowStation | PEU | `shared/verification_req_*.json` | PEU decides |
| **Recovery Request** | FlowStation | PEU | `shared/recovery_req_*.json` | PEU decides |
| **Status Query** | FlowStation | PEU | `shared/.session` | PEU owns |
| **Audit Log** | PEU | FlowStation | `shared/audit.log` | PEU owns |
| **PIN Management** | Operator | PEU | `shared/.pin` | Operator controls |
| **Pipeline State** | FlowStation | FlowStation | `shared/pipeline_state.json` | FS owns |
| **Session State** | PEU | Bridge | `shared/.session` | PEU owns |
| **Bridge Requests** | Bridge | PEU | `*_req_*.json` | PEU decides |

---

## Test Coverage Map

| Test Target | Module Coverage | Type | Status |
|-------------|-----------------|------|--------|
| `test_room2` | LawGic, 3FA, Warrant, GL, Buzzkill, Room Fall | Integration | ✅ PASS |
| `test_aead` | AEAD crypto | Unit | ✅ PASS |
| `test_integration_authority` | 3FA, Warrant, GL, Buzzkill, Room Fall | Integration | ✅ PASS |
| `test_cah_integration` | CAH lifecycle, fail-closed, zero-tolerance | Integration | ✅ PASS |
| `test_nonce_store` | Nonce management | Unit | ✅ PASS |
| `test_transfer_token` | Token transfer | Unit | ✅ PASS |
| `test_decoy_token` | Decoy token | Unit | ✅ PASS |
| `test_stress_bench` | 7-bench crypto suite | Benchmark | ⚠️ 3/7 PASS |

**Missing Test Coverage:**
- ❌ Evidence Continuity Engine (0 tests)
- ❌ Recovery Lifecycle Engine (0 tests)
- ❌ Verification Engine (0 dedicated tests)
- ❌ Synthetic Failure Framework (0 tests)
- ❌ Independent Assurance (0 tests)
- ❌ Tecuani Independence (0 tests)
- ❌ Crash recovery tests
- ❌ Disconnect/reconnect tests
- ❌ Replay attack tests
- ❌ Concurrent request stress tests

---

## Evidence Traceability Map

| Evidence ID | Source Report | Mission | Commit | Status |
|-------------|---------------|---------|--------|--------|
| EV-001 | `D5-WP6-A_REPOSITORY_RECONCILIATION.md` | D5-R5-WP6 | e660777 | ✅ VERIFIED |
| EV-002 | `D5-WP6-B_BENCHMARK_INTEGRITY.md` | D5-R5-WP6 | e660777 | ✅ VERIFIED |
| EV-003 | `D5-WP6-C_BRIDGE_SECURITY_AUDIT.md` | D5-R5-WP6 | e660777 | ✅ VERIFIED |
| EV-004 | `D5-WP6-D_W3_BEHAVIORAL_MATRIX.md` | D5-R5-WP6 | e660777 | ✅ VERIFIED |
| EV-005 | `D5-WP6-E_AUTHORITY_BOUNDARY_ASSESSMENT.md` | D5-R5-WP6 | e660777 | ✅ VERIFIED |
| EV-006 | `D5-WP6-F_DIVISION5_ENGINEERING_VERDICT.md` | D5-R5-WP6 | e660777 | ✅ VERIFIED |
| EV-007 | `R5_CORRECTIVE_CHANGES.md` | R5-WP5 | b0efe92 | ✅ VERIFIED |
| EV-008 | `R5_FINAL_MISSION_REPORT.md` | R5-WP5 | b0efe92 | ✅ VERIFIED |
| EV-009 | `SECTOR2_COMPLETE_DISCOVERY_INVENTORY.md` | S2 | e660777 | ✅ VERIFIED |
| EV-010 | `PEU_REPORT1-6` | PEU Reconstruction | b0efe92 | ✅ VERIFIED |

---

## Authority Traceability

| Authority | Owner | Enforcement Point | Delegation |
|-----------|-------|-------------------|------------|
| **Final Authority** | Founder | All decisions | None |
| **PEU Authorization** | LawGic (Room 2) | Warrants, Green Lights | None |
| **Enforcement** | Buzzkill | Zero-tolerance execution | LawGic warrant + GL |
| **Evidence/Verification** | ERM / Verification Engine | Scoring, validation | LawGic warrant |
| **Recovery** | Recovery Lifecycle Engine | State machine gating | LawGic authorization |
| **Tecuani Ops** | Tecuani Coordinator | Local ops during disconnect | Operator PIN |
| **FlowStation Ops** | Pipeline/Dashboard | Request submission only | PEU authorization |
| **Operator Control** | .pin file | PIN entry | None |

---

**Map Last Updated**: 2026-12-08  
**HEAD**: e660777  
**Branch**: rebuild/peu-evidence-baseline