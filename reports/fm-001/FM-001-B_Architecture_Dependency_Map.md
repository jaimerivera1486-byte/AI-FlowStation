# FM-001-B: Architecture Dependency Map

**Mission**: FLOW-MISSION FM-001 — DEMON CORE — Architecture Teardown & Performance Reconstruction  
**Report**: FM-001-B — Architecture Dependency Map  
**Classification**: FOUNDER-DIRECTED ENGINEERING MISSION — READ-ONLY FORENSIC AUDIT  
**Date**: 2026-12-14  
**Authority**: Founder — Sole Final Decision-Maker  
**Execution Mode**: READ-ONLY — NO SOURCE MODIFICATIONS  

---

## 1. EXECUTIVE SUMMARY

This report maps all dependencies, call paths, and execution flows across the Sovereign PEU architecture. The architecture is a **6-room mesh** centered on Room 2 (LawGic/Judge) as the sole Green Light authority. All enforcement flows through Buzzkill, which requires both a warrant and Green Light from ERM before executing.

**Critical finding**: The architecture has a clear **hub-and-spoke dependency model** where Room 2 (LawGic) is the central authority hub. Room 0 (Sovereign Fuel/Apex) is the daemon entry point and mesh master. Rooms 1, 3, 4, 5 are peripheral rooms that report to Room 2. Several components (ERMBridge, JudgeBridge, MeshSocket) are compiled but NOT wired into the running daemon — they are dead code paths.

---

## 2. COMPONENT DEPENDENCY GRAPH (AI-FlowStation / Sovereign_PEU main)

### 2.1 Daemon Initialization Chain (sovereign_daemon.cpp main())

```
main()
  │
  ├─ UndisputedCoin::harden()                              [security hardening]
  │
  ├─ TokenEngine(master_secret)                            [root key material]
  ├─ FuelFlow                                              [energy accounting]
  ├─ GateStats                                             [hit/miss tracking]
  ├─ PredatorGate(token_engine, fuel_flow, gate_stats)     [token validation gate]
  │
  ├─ ScrambleBoot(boot_mode, token_engine, fuel_flow,      [mesh rotation, WAR mode]
  │               gate_stats, predator)
  │
  ├─ KEK derivation (HKDF-SHA256, "sovereign-relay-kek")   [relay authentication]
  ├─ Judge HMAC derivation (HKDF-SHA256,                   [judge authentication]
  │   "sovereign-judge-hmac")
  │
  ├─ LawGic(room_id=2, token_engine, fuel_flow,            [Judge — SOLE GL authority]
  │         gate_stats, predator, is_room_zero=false)
  │   ├─ ERM (warrant/GL store, replay cache)
  │   ├─ Buzzkill(erm, token_engine, fuel_flow,            [enforcement executor]
  │   │         gate_stats)
  │   ├─ EightCV(flow, stabilizer, bank)                   [8-core velocity, 0.27s tick]
  │   │   ├─ FCFlowCore (figure-8 token flow)
  │   │   ├─ Stabilizer (tax collection)
  │   │   └─ EnergyBank (energy accounting)
  │   │
  │   └─ [Python services: NOT WIRED — compiled but not called]
  │
  ├─ Room 0 (init_room0)                                   [Sovereign Fuel / Apex]
  ├─ Rooms 1,4,5 (init_rooms_1_4_5)                        [3FA, AiZone, SIT]
  ├─ Room 3 (init_room3)                                   [Retribution / First Responder]
  │
  ├─ UnixRelay(room_id=2, sock_dir="/var/run/sovereign")   [IPC transport — KEK set]
  │   ├─ Callback routes to: AuthFlow, JudgeBridge, CAH, Room0
  │   └─ KEK set from derivation (auth_enabled = true)
  │
  ├─ GreenLightTrigger(2, relay, callbacks)                [GL lifecycle, Buzzkill trigger]
  │   └─ Calls Buzzkill via callbacks
  │
  ├─ ErmBridge(3, relay, gl_trigger, "/tmp/sovereign/erm.sock")
  │   └─ [NOT WIRED — Python ERM server not connected]
  │
  ├─ CAHCoordinator(2, lawgic, relay, gl_trigger,          [incident lifecycle]
  │                erm_bridge, buzzkill, erm)
  │   └─ [Wired — uses LawGic, relay, gl_trigger, erm_bridge, buzzkill, erm]
  │
  ├─ TecuaniCoordinator(2, lawgic, relay, gl_trigger,      [cross-sector coordination]
  │                     erm_bridge, buzzkill, erm)
  │   └─ [Wired — coordinates across rooms]
  │
  ├─ JudgeBridge(relay, "/tmp/sovereign/judge_python.sock") [C++↔Python Judge]
  │   └─ [Wired — set_judge_hmac_key called]
  │
  └─ AuthFlow(2, relay)                                    [3FA auth orchestration]
      └─ [Wired — set_judge_ruling callback → JudgeBridge]
```

### 2.2 Component Dependency Matrix

| Component | Depends On | Provides To | Wired in Daemon? |
|-----------|-----------|-------------|------------------|
| TokenEngine | master_secret (env) | PredatorGate, AuthFlow, LawGic | YES |
| FuelFlow | — | PredatorGate, LawGic, EightCV | YES |
| GateStats | — | PredatorGate, LawGic | YES |
| PredatorGate | TokenEngine, FuelFlow, GateStats | LawGic | YES |
| ScrambleBoot | TokenEngine, FuelFlow, GateStats, PredatorGate | LawGic, daemon | YES |
| UnixRelay | KEK (HKDF-SHA256) | All rooms via IPC | YES |
| LawGic | TokenEngine, FuelFlow, GateStats, PredatorGate, ERM, Buzzkill | CAH, Tecuani, Buzzkill (indirect) | YES (only room linked) |
| ERM | TokenEngine, FuelFlow, GateStats | Buzzkill, GreenLightTrigger, CAH, Tecuani | YES (via LawGic) |
| Buzzkill | ERM, TokenEngine, FuelFlow, GateStats | Enforcement (via GreenLightTrigger) | YES (via LawGic) |
| GreenLightTrigger | relay, Buzzkill callbacks | Buzzkill | YES |
| UnixRelay | KEK | All IPC | YES |
| ErmBridge | relay, gl_trigger | Python ERM server | NO — not wired |
| JudgeBridge | relay, judge_hmac_key | Python Judge server | YES |
| CAHCoordinator | lawgic, relay, gl_trigger, erm_bridge, buzzkill, erm | Incident lifecycle | YES |
| TecuaniCoordinator | lawgic, relay, gl_trigger, erm_bridge, buzzkill, erm | Cross-sector coordination | YES |
| AuthFlow | relay | Auth requests → JudgeBridge | YES |
| EightCV | FCFlowCore, Stabilizer, EnergyBank | 8-core velocity tick | YES (via LawGic) |
| FCFlowCore | — | EightCV (figure-8 flow) | YES (via EightCV) |
| Stabilizer | — | EightCV (tax collection) | YES (via EightCV) |
| EnergyBank | — | EightCV (energy accounting) | YES (via EightCV) |
| MeshSocket | HKDF, AEAD, NonceStore | — | NO — in mesh/socket-layer branch only |
| ERMBridge | relay, gl_trigger | Python ERM | NO — compiled, not called |
| JudgeServer (Python) | JudgeBridge | LawGic rulings | NOT WIRED — Python server not running |
| ERM Server (Python) | ErmBridge | ERM persistence | NOT WIRED — Python server not running |

---

## 3. EXECUTION FLOW DIAGRAMS

### 3.1 Authentication → Warrant → Green Light → Enforcement Flow

```
USER INPUT
    │
    ▼
AuthFlow::request_auth()                          [AuthFlow]
    │  (session_id, user_id, email, location)
    ▼
relay_.send_to(2, AUTH_REQUEST, payload)          [UnixRelay → Room 2]
    │
    ▼
LawGic receives AUTH_REQUEST                      [LawGic Room 2]
    │  (validates 3FA: TOTP + UndisputedCoin + FlexToken)
    ▼
LawGic::issue_warrant()                           [LawGic]
    │  (creates warrant with judge_signature)
    ▼
ERM::receive_warrant()                            [ERM — warrant store]
    │  (stores warrant, assigns ID)
    ▼
LawGic::issue_green_light()                       [LawGic]
    │  (requires valid warrant)
    ▼
ERM::receive_green_light()                        [ERM — GL store]
    │  (stores Green Light, binds to warrant)
    ▼
GreenLightTrigger callbacks                       [GLTrigger]
    │  (calls Buzzkill::execute with warrant+GL)
    ▼
Buzzkill::execute(target, mode, reason, now)      [Buzzkill]
    │  ├─ erm_->has_warrant(target, now)            [ERM query]
    │  ├─ erm_->has_green_light(target, now)        [ERM query]
    │  ├─ RAMWiper::secure_zero() on shutdown       [secure memory wipe]
    │  └─ ZapRecord recorded                        [audit trail]
    ▼
ENFORCEMENT EXECUTED (ZAP/STUN/NUKE/etc.)
```

### 3.2 8CV Tick Pipeline (every 0.27s)

```
EightCV::ignite()                                   [blocking loop]
    │
    ├─ stabilizer_.collect_tax(room_energy_)        [50/room reserved]
    │
    └─ while(running_) loop:
        │
        ├─ tick_count_++
        ├─ if (tick_count_ <= 15) return            [grace period]
        │
        ├─ replenish_energy()                       [restore room energy]
        ├─ flow_.run_cycle(room_energy_)            [FCFlowCore figure-8]
        │   ├─ run_bottom_loop(): R4+R5 → R2 → R0 → R3 → R1+R3
        │   ├─ run_top_loop(): R1+R3 → R2 → R1
        │   └─ cross_flow(): R1↔R3 cross-connection
        │
        ├─ stabilizer_.stabilize(room_energy_, bank_) [tax → bank → AI]
        ├─ bank_.background_refill()                [OFF hot path]
        ├─ validate_tokens()                        [token validation]
        ├─ check_room_health()                      [room health monitoring]
        │
        └─ sleep_until_next_tick(0.27s - elapsed)
```

### 3.3 IPC Message Flow (UnixRelay)

```
Room A ──RelayMsg(from, to, type, payload)──→ UnixRelay::send_to()
                                              │
                                              ▼
                                      AF_UNIX socket (room{to}.sock)
                                              │
                                              ▼
                                      UnixRelay::handle_client()
                                              │
                                              ├─ verify_wire_message()  [HMAC-SHA256 if KEK set]
                                              │
                                              ▼
                                      on_message_(RelayMsg) callback
                                              │
                                              ├─ WARRANT → printf
                                              ├─ GREEN_LIGHT → printf
                                              ├─ AUTH_REQUEST → auth_flow_ptr
                                              ├─ TOTP_PASS → auth_flow_ptr
                                              ├─ ALARM → cah_ptr
                                              └─ other → (no handler)
```

---

## 4. CROSS-REPOSITORY DEPENDENCY MAP

### 4.1 AI-FlowStation → Sovereign_PEU Dependency

AI-FlowStation includes `src/peu/` as a subdirectory, which IS the Sovereign_PEU source tree. The `peu_foundation` INTERFACE library links `burners` and exposes PEU headers to FlowStation.

```
AI-FlowStation CMakeLists.txt
    │
    ├─ add_subdirectory(src/peu)          → builds burners.a (all PEU components)
    ├─ add_subdirectory(src/flowstation/peu_bridge)  → builds peu_bridge
    ├─ add_library(peu_foundation INTERFACE burners)
    │   └─ FlowStation links peu_foundation → burners + peu_bridge
    │
    └─ Custom targets: peu_daemon, peu_tests
```

### 4.2 FC_FLOW- → Sovereign_PEU Dependency

FC_FLOW- is a SEPARATE implementation with its own sector model (S0-S6). It does NOT depend on Sovereign_PEU. It has its own:
- Token implementations (flex_token, undisputed_coin)
- CrossBolt crypto (libsodium-based)
- Censor enforcement (replaces Buzzkill)
- EightCV header only (no implementation)
- All sectors S0-S6 as stubs

**No dependency relationship** between FC_FLOW- and Sovereign_PEU — they are parallel architectures.

### 4.3 Triage_Monitus- → Sovereign_PEU Dependency

Triage_Monitus- is also a SEPARATE implementation with its own sector model (s0_monitus, s3_crossover, s5_executor). It has:
- MonitusProofEngine (HMAC-SHA256)
- CrossoverNode (SHA-256 challenge)
- ExecutorNode (XOR verification — MISMATCH with ProofEngine)
- Guardian (stub), Monitor (stub)

**No dependency relationship** between Triage_Monitus- and Sovereign_PEU.

### 4.4 Sovereign_PEU_mesh → Sovereign_PEU Dependency

Sovereign_PEU_mesh is a branch of Sovereign_PEU with mesh transport enhancements (mesh_socket.hpp with HKDF/AEAD/NonceStore/priority dispatcher). These are NOT integrated into main — they exist only on the `mesh/socket-layer` branch.

**Dependency**: mesh/socket-layer is a feature branch of Sovereign_PEU — same codebase, different branch.

### 4.5 Sovereign_PEU_rebrand → Sovereign_PEU Dependency

Sovereign_PEU_rebrand is a feature branch of Sovereign_PEU with sector-based reorganization (s0-s6 instead of room0-room5). It includes `archive/room_core_reference/` — archived Room 3 core from pre-rebrand.

**Dependency**: feature/rebrand is a feature branch of Sovereign_PEU — same codebase, different branch.

---

## 5. WIRED vs NOT WIRED COMPONENTS

### 5.1 Fully Wired (in daemon main loop)

| Component | Wired? | How |
|-----------|--------|-----|
| TokenEngine | YES | Constructed in main(), passed to LawGic, PredatorGate, ScrambleBoot |
| FuelFlow | YES | Constructed in main(), passed to LawGic, PredatorGate, ScrambleBoot |
| GateStats | YES | Constructed in main(), passed to LawGic, PredatorGate, ScrambleBoot |
| PredatorGate | YES | Constructed in main(), passed to LawGic, ScrambleBoot |
| ScrambleBoot | YES | Constructed in main(), scramble.init() called |
| UnixRelay | YES | Constructed in main(), relay.start() called |
| LawGic | YES | Constructed in main(), lawgic.ignite() called |
| GreenLightTrigger | YES | Constructed in main(), wired to relay |
| Buzzkill | YES | Via LawGic (lawgic.get_buzzkill()) |
| ERM | YES | Via LawGic (lawgic.get_erm()) |
| CAHCoordinator | YES | Constructed in main(), cah_ptr set |
| TecuaniCoordinator | YES | Constructed in main(), tecuani_ptr set |
| JudgeBridge | YES | Constructed in main(), set_judge_hmac_key called |
| AuthFlow | YES | Constructed in main(), set_judge_ruling callback set |

### 5.2 NOT Wired (compiled but not connected)

| Component | Status | Reason |
|-----------|--------|--------|
| ErmBridge | NOT WIRED | Constructed but Python ERM server not running |
| ErmBridge callbacks | NOT USED | gl_trigger callbacks are no-ops (printf only) |
| MeshSocket (AEAD/NonceStore/HKDF) | NOT IN MAIN | Only in mesh/socket-layer branch |
| EightCV tick scheduler | PARTIAL | Counter only — tick() exists but grace period returns early |
| Python Judge Server | NOT WIRED | JudgeBridge built but Python server not running |
| Python ERM Server | NOT WIRED | ErmBridge built but Python server not running |
| MeshSocket transport | NOT IN MAIN | HKDF/AEAD/NonceStore exist only on mesh/socket-layer branch |

---

## 6. ARCHITECTURAL BOUNDARIES

### 6.1 Authority Boundaries (NON-NEGOTIABLE)

```
OPERATOR (Human) ── Ultimate Authority
     │
     ▼
S0 — SOVEREIGN FUEL (Apex)
     │  • Root boot & system coordination
     │  • Master secret holder
     │  • ScrambleBoot master
     │  • Receives all warrant/GL copies
     │  • Commands mesh evolution
     │
     ▼
S1 — LOGIC LOCK (3FA Auth Gate)
     │  • Three-factor authentication collection
     │  • TOTP + UndisputedCoin + FlexToken
     │  • Fuel acquisition from S0
     │
     ▼
S2 — LAWGIC (Sole Green Light Authority) ◄─── CANONICAL
     │  • Three-factor validation → Warrant + Green Light issuance
     │  • Judge/Arbiter — Sole Green Light authorization
     │  • Room fall handling & probation
     │
     ├──► WARRANT + GREEN LIGHT
     │       │
     │       ├──► GREEN LIGHT TRIGGER ──fires──► BUZZKILL (Enforcement)
     │       │
     │       ├──► ERM (per sector) ──stores──► Warrant + GL
     │       │
     │       └──► S0 (Apex) ──receives copies──► Mesh coordination
     │
     ▼
S3 — VORTEX (First Responder)
     │  • Token failure response
     │  • Unresolved target escalation to Judge
     │  • Judge probation → COMMANDING mode (commands S4+S5)
     │
     ├──► S4 — INTERCEPTOR (Threat Radar)
     │       • Threat classification, zone intelligence
     │       • Escalation to S5
     │
     └──► S5 — AIZQUAD (Special Intel & Tactics)
             • Phantom terminal honeypot
             • Coin Forge (token rotation)
             • Pinch Defense (rate limiting)
             • S3 BLACKSEAL tag (hard response)
             • S2 Intel feed
             • Flex Beacon to S0
```

### 6.2 Authority Rules

| Rule | Description | Enforcement |
|------|-------------|-------------|
| R1 | Operator retains ultimate authority | Constitutional |
| R2 | S2 LawGic = Sole Green Light Authority | Architectural (code-enforced) |
| R3 | UNDISPUTED = Root auth; FLEX = Subordinate | Cryptographic (HMAC hierarchy) |
| R4 | Coordination components ≠ Authorization authority | Architectural (no code path) |
| R5 | Transport/SOC/Predator ≠ Bypass authority chain | Architectural (code-enforced) |
| R6 | No automatic production authorization | Fail-closed design |
| R7 | No live industrial actuation | Policy (not implemented) |

---

## 7. MEMORY & RESOURCE DEPENDENCIES

### 7.1 Fixed-Size Allocations (no dynamic growth during operation)

| Component | Allocation | Size | Location |
|-----------|-----------|------|----------|
| ERM::warrants_ | std::array<Warrant, 64> | ~64 × sizeof(Warrant) | stack/stack |
| ERM::greenlights_ | std::array<GreenLight, 32] | ~32 × sizeof(GreenLight) | stack |
| ERM::incidents_ | std::array<Incident, 128] | ~128 × sizeof(Incident) | stack |
| ERM::watchlist_ | std::array<uint32_t, 64] | 64 × 4 bytes | stack |
| Buzzkill::zap_records_ | std::array<ZapRecord, 128] | ~128 × sizeof(ZapRecord) | stack |
| Buzzkill::sit_ops_ | std::array<SITOperation, 32] | ~32 × sizeof(SITOperation) | stack |
| FCFlowCore::inbox_[6] | std::queue<FlexToken>[6] | 6 queues | heap (queue nodes) |
| EightCV::room_energy_[6] | std::map<uint8_t, uint32_t> | 6 entries | stack |

### 7.2 Dynamic Allocations (potential hot-path allocations)

| Component | Allocation | Location | Concern |
|-----------|-----------|----------|---------|
| AuthFlow::requests_ | std::map<std::string, AuthRequest> | heap | Grows with sessions |
| UnixRelay::sign_wire_message() | std::string wire | heap | Per-message allocation |
| EightCV::tick() | replenish_energy() | std::map iteration | Per-tick iteration |
| FCFlowCore::run_cycle() | FlexToken minting | heap | Per-tick token creation |

---

## 8. SOURCE EVIDENCE INDEX

| Ref | File | Repository | Commit |
|-----|------|------------|--------|
| R-01 | `src/peu/src/daemon/sovereign_daemon.cpp` | AI-FlowStation | `9f0d98f` |
| R-02 | `src/peu/src/core/eight_cv.cpp` | AI-FlowStation | `9f0d98f` |
| R-03 | `src/peu/src/core/fc_flow_core.cpp` | AI-FlowStation | `9f0d98f` |
| R-04 | `src/peu/src/burners/buzzkill.cpp` | AI-FlowStation | `9f0d98f` |
| R-05 | `src/peu/src/burners/erm.cpp` | AI-FlowStation | `9f0d98f` |
| R-06 | `src/peu/src/relay/unix_relay.cpp` | AI-FlowStation | `9f0d98f` |
| R-07 | `src/peu/src/auth/auth_flow.cpp` | AI-FlowStation | `9f0d98f` |
| R-08 | `src/peu/src/CMakeLists.txt` | AI-FlowStation | `9f0d98f` |
| R-09 | `core_engine/CMakeLists.txt` | FC_FLOW- | `31a6b68` |
| R-10 | `FlowStation-v1.1.0-FC_FLOW.py` | Sovereign_FC_FLOWStation | `b29ef02` |
| R-11 | Triage_Monitus- `CMakeLists.txt` | Triage_Monitus- | `b43483d` |

---

## 9. GAPS FOR FM-001-C THROUGH FM-001-J

| Gap | Severity | Impact on FM-001 |
|-----|----------|------------------|
| ErmBridge/JudgeBridge not wired to Python servers | HIGH | Cannot benchmark Python-C++ IPC performance |
| MeshSocket not in main (only mesh/socket-layer branch) | HIGH | Cannot benchmark AEAD/NonceStore transport |
| EightCV tick returns early during grace (15 ticks) | MEDIUM | Cannot measure steady-state tick performance |
| Buzzkill::execute() has printf() in hot path | MEDIUM | I/O bottleneck in enforcement path |
| UnixRelay::sign_wire_message() allocates std::string per message | MEDIUM | Per-message heap allocation in IPC path |
| ERM::detect() uses printf() | LOW | Minor I/O overhead in incident detection |
| No memory profiling instrumentation | HIGH | Cannot measure peak RSS or allocation rates |
| No cache hit/miss instrumentation | HIGH | Cannot measure cache effectiveness |

---

**End of Report FM-001-B — Architecture Dependency Map**

**Architecture: 6-room mesh hub-and-spoke. Room 2 (LawGic) = sole Green Light authority. Room 0 (Sovereign Fuel) = daemon entry/mesh master. Buzzkill = enforcement executor (fail-closed: warrant+GL required). 12 static libraries, 18 executables across repos. 5 components NOT wired (ErmBridge, MeshSocket, Python servers, EightCV scheduler).**

**Next: FM-001-C — Eight-CV / FC-FLOW Reconciliation**