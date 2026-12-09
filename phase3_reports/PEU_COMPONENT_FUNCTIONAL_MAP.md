# PEU_COMPONENT_FUNCTIONAL_MAP.md
## Phase 3 — Component Functional Map

**Mission:** PEU-P3-AIR-001 — Sovereign PEU Architecture Identity & Functional Reconciliation  
**Date:** 2026-12-05  
**Authority:** Founder — Juan Jaime Rivera Zamorano  

---

## 1. COMPONENT FUNCTIONAL MAP — MAIN BRANCH (Production Baseline)

### 1.1 Room Architecture (Daemon-Centric)

```
┌─────────────────────────────────────────────────────────────────────────────┐
│                        SOVEREIGN PEU — MAIN BRANCH                          │
│                         DAEMON-CENTRIC ARCHITECTURE                         │
└─────────────────────────────────────────────────────────────────────────────┘

                        ┌─────────────────────────────────────┐
                        │        SOVEREIGN DAEMON             │
                        │   (sovereign_daemon.cpp)            │
                        │                                     │
                        │  ┌─────────────────────────────────┐│
                        │  │      ROOM 2 — LAWGIC            ││  ◄─── ONLY ROOM LINKED
                        │  │  (src/rooms/room2_lawgic/)      ││
                        │  │  • 3FA validation (boolean only)││
                        │  │  • Warrant issuance             ││
                        │  │  • Green Light issuance         ││
                        │  │  • Room fall handling           ││
                        │  └─────────────────────────────────┘│
                        │                                     │
                        │  ┌─────────────────────────────────┐│
                        │  │    SHARED INFRASTRUCTURE        ││
                        │  │  • TokenEngine (HMAC-SHA256)    ││
                        │  │  • ERM (Evidence/Risk Mgmt)     ││
                        │  │  • Buzzkill (Enforcement)       ││
                        │  │  • FuelFlow (Energy Mgmt)       ││
                        │  │  • GateStats (Hit/Miss tracking)││
                        │  │  • PredatorGate (Token Gate)    ││
                        │  │  • ScrambleBoot (Mesh Rotation) ││
                        │  │  • 8CV Engine (Counter only)    ││
                        │  │  • FCFlowCore (Flow Control)    ││
                        │  │  • UnixRelay (AF_UNIX transport)││
                        │  │  • WarMode (Emergency escalation)││
                        │  │  • GreenLightTrigger (GL lifecycle)││
                        │  │  • ERMBridge (Python ERM)       ││  ◄ NOT WIRED
                        │  │  • JudgeBridge (Python Judge)   ││  ◄ NOT WIRED
                        │  └─────────────────────────────────┘│
                        └─────────────────────────────────────┘
                                        │
                ┌───────────────────────┼───────────────────────┐
                ▼                       ▼                       ▼
        ┌───────────────┐       ┌───────────────┐       ┌───────────────┐
        │  ROOM 1       │       │  ROOM 3       │       │  ROOM 4       │
        │  3FA-CRT      │       │  RETRIBUTION  │       │  AIZONE       │
        │ (Compiled,    │       │  FORCE        │       │  CONTROL      │
        │  NOT LINKED)  │       │ (Compiled,    │       │ (Compiled,    │
        │               │       │  NOT LINKED)  │       │  NOT LINKED)  │
        └───────────────┘       └───────────────┘       └───────────────┘
                                        │
                                        ▼
                               ┌───────────────┐
                               │  ROOM 5       │
                               │  SIT/DOOM     │
                               │ (Compiled,    │
                               │  NOT LINKED)  │
                               └───────────────┘

        ┌─────────────────────────────────────────────────────────────────┐
        │                    PYTHON SERVICES (DISCONNECTED)               │
        │  ┌─────────────────────┐         ┌─────────────────────────┐   │
        │  │   JUDGE SERVER      │         │      ERM SERVER         │   │
        │  │   (Port 8080)       │         │      (Port 8081)        │   │
        │  │   • HMAC-SHA256     │         │   • Evidence scoring    │   │
        │  │   • TEST_MODE BYPASS│         │   • MOCK FALLBACK=PASS  │   │
        │  │   • HARDCODED KEY   │         │   • 0666 SOCKET PERMS   │   │
        │  │   • 0666 SOCKET     │         │                         │   │
        │  └─────────────────────┘         └─────────────────────────┘   │
        └─────────────────────────────────────────────────────────────────┘
```

### 1.2 Component Functional Specifications (Main Branch)

| Component | File | Lines | Key Functions | Dependencies | Linked | Tested |
|-----------|------|-------|---------------|--------------|--------|--------|
| **Room 2 LawGic** | `src/rooms/room2_lawgic/room_core.cpp` | 38,363 | `validate_3fa()`, `issue_warrant()`, `issue_green_light()`, `on_room_failed()` | TokenEngine, ERM, Buzzkill, UnixRelay, GreenLightTrigger | ✅ YES | ⚠️ Boolean-only 3FA |
| **Room 1 3FA-CRT** | `src/rooms/room1_3fa_cert/room1.cpp` | 51,082 | Hardened boot, TOTP store, 7 daemons, LastStand, Fuel acquisition | TokenEngine, FuelFlow, GateStats, PredatorGate, 8CV | ❌ NO | ❌ NO |
| **Room 3 Retribution** | `src/rooms/room3_retribution/room_core.cpp` | 37,622 | First responder, unresolved pipeline, Judge probation command, recovery shards | TokenEngine, ERM, Buzzkill, PredatorGate, 8CV | ❌ NO | ❌ NO |
| **Room 4 AiZone** | `src/rooms/room4_aizone/aizone.cpp` | 26,409 | Threat radar, tank doctrine, escalation to Room 5 | TokenEngine, ERM, Buzzkill, PredatorGate, 8CV | ❌ NO | ❌ NO |
| **Room 5 SIT** | `src/rooms/room5_sit/sit.cpp` | 26,844 | Phantom terminal, Coin Forge, Pinch Defense, Room 3 tag, Judge intel | TokenEngine, ERM, Buzzkill, PredatorGate, 8CV | ❌ NO | ❌ NO |
| **TokenEngine** | `src/burners/token.cpp` | 229 | `mint_flex()`, `verify_flex()`, `mint_undisputed()` — HMAC-SHA256 | OpenSSL | Via burners lib | ✅ test_token.cpp |
| **ERM** | `src/burners/erm.cpp` | 509 | `detect()`, `receive_warrant()`, `has_warrant()`, `receive_green_light()`, `zero_tolerance_check()` | TokenEngine, FuelFlow, GateStats | Via burners lib | ⚠️ Partial |
| **Buzzkill** | `src/burners/buzzkill.cpp` | 473 | `execute()` (ZAP/STUN/NUKE), `execute_zero_tolerance()`, SIT escalation at 3 zaps | ERM, TokenEngine, FuelFlow, GateStats | Via burners lib | ⚠️ test_buzzkill.cpp |
| **PredatorGate** | `src/burners/predator_gate.cpp` | 176 | `validate_flex()`, `validate_undisputed()`, `should_zap()` | TokenEngine, FuelFlow, GateStats | Via burners lib | ⚠️ test_predator.cpp |
| **GreenLightTrigger** | `src/integration/green_light_trigger.cpp` | 345 | `issue_warrant()`, `issue_green_light()`, `on_green_light()`, `validate_green_light()` | UnixRelay, ERM, Buzzkill | In daemon | ❌ NO |
| **UnixRelay** | `src/relay/unix_relay.cpp` | 207 | AF_UNIX abstract namespace, broadcast, point-to-point, priority dispatch | pthread | In daemon | ⚠️ test_relay.cpp |
| **ScrambleBoot** | `src/burners/scramble_boot.cpp` | 570 | `init()`, `rotate()`, `halt()`, WAR mode force recovery, boot key generation | TokenEngine, FuelFlow, GateStats, PredatorGate | In daemon | ⚠️ test_scramble.cpp |
| **8CV Engine** | `src/core/eight_cv.cpp` | 7,475 | Counter only — NO tick scheduler | EnergyBank, Stabilizer, FCFlowCore | In daemon | ⚠️ test_8cv.cpp |
| **FCFlowCore** | `src/core/fc_flow_core.cpp` | 7,339 | `mint_token()` — REGRESSION: `factor_two=true` at mint, `simple_hash()` | TokenEngine | Via burners lib | ❌ NO |
| **Python Judge** | `python/sovereign/judge_server.py` | 182 | `_process_ruling()`, `_validate_token()` (HMAC-SHA256), `_sign_ruling()` | OpenSSL, socket | NOT WIRED | ❌ NO |
| **Python ERM** | `python/sovereign/erm_server.py` | 148 | `score_evidence()` — MOCK FALLBACK RETURNS PASS | OpenSSL, socket | NOT WIRED | ❌ NO |

---

## 2. COMPONENT FUNCTIONAL MAP — REBRAND BRANCH (Architectural Evolution)

### 2.1 Sector Architecture (Standalone Executables)

```
┌─────────────────────────────────────────────────────────────────────────────┐
│                      SOVEREIGN PEU — REBRAND BRANCH                         │
│                         SECTOR-BASED ARCHITECTURE                           │
└─────────────────────────────────────────────────────────────────────────────┘

┌─────────────────────────────────────────────────────────────────────────────┐
│  EXECUTABLE: unleashed (FuelTank + Tokens)                                 │
│  ─────────────────────────────────────────────────────────────────────────  │
│  src/daemon/unleashed.cpp                                                  │
└─────────────────────────────────────────────────────────────────────────────┘

┌─────────────────────────────────────────────────────────────────────────────┐
│  EXECUTABLE: sovereign (All 6 Sectors S0-S5)                              │
│  ─────────────────────────────────────────────────────────────────────────  │
│  ┌──────────────┐  ┌──────────────┐  ┌──────────────┐  ┌──────────────┐   │
│  │    S0        │  │    S1        │  │    S2        │  │    S3        │   │
│  │ Sovereign    │  │ Logic Lock   │  │ Evo Fuse     │  │ Vortex       │   │
│  │ Fuel         │  │ (3FA)        │  │ (STUB)       │  │ (STUB)       │   │
│  │ sovereign_   │  │ logic_       │  │ evo_         │  │ vortex.      │   │
│  │ fuel.cpp     │  │ lock.cpp     │  │ fuse.cpp     │  │ cpp          │   │
│  └──────────────┘  └──────────────┘  └──────────────┘  └──────────────┘   │
│  ┌──────────────┐  ┌──────────────┐                                         │
│  │    S4        │  │    S5        │                                         │
│  │ Interceptor  │  │ AiZQuaD      │                                         │
│  │ interceptor. │  │ aizquad.cpp  │                                         │
│  │ cpp          │  │              │                                         │
│  └──────────────┘  └──────────────┘                                         │
│                                                                             │
│  SHARED INFRASTRUCTURE (linked into sovereign):                            │
│  • TokenEngine, ERM, Buzzkill, FuelFlow, GateStats, PredatorGate          │
│  • ScrambleBoot, UndisputedCoin, RAMWiper                                  │
│  • 8CV, EnergyBank, Stabilizer, FuelMesh, Sector, Predator                │
│  • UnixRelay, WarMode, ERMBridge, GreenLightTrigger                        │
│  • AuthFlow, JudgeBridge, SovereignShield                                  │
└─────────────────────────────────────────────────────────────────────────────┘

┌─────────────────────────────────────────────────────────────────────────────┐
│  EXECUTABLE: sovereign_shield (Standalone Auth)                           │
│  ─────────────────────────────────────────────────────────────────────────  │
│  src/auth/sovereign_shield.cpp + auth_flow.cpp + judge_bridge.cpp         │
└─────────────────────────────────────────────────────────────────────────────┘

┌─────────────────────────────────────────────────────────────────────────────┐
│  EXECUTABLE: decoy_adapter (Standalone Decoy)                             │
│  ─────────────────────────────────────────────────────────────────────────  │
│  src/decoy_adapter.cpp                                                    │
└─────────────────────────────────────────────────────────────────────────────┘
```

### 2.2 Sector Functional Specifications (Rebrand Branch)

| Sector | Files | Lines | Key Functions | Status |
|--------|-------|-------|---------------|--------|
| **S0 Sovereign Fuel** | `src/sectors/s0_sovereign_fuel/sovereign_fuel.cpp` (6,331) + `soc_panel.cpp` (1,943) | ~8,274 | Fuel/energy management, key/token management, sector coordination, SOC panel | **IMPLEMENTED** |
| **S1 Logic Lock** | `src/sectors/s1_logic_lock/logic_lock.cpp` (51,081) + `logic_lock.hpp` (10,820) | ~61,901 | 3FA authentication, TOTP, UndisputedCoin, FlexToken, hardened boot | **IMPLEMENTED** (largest sector) |
| **S2 Evo Fuse** | `src/sectors/s2_evo_fuse/evo_fuse.cpp` (1,494) + `evo_fuse.hpp` (903) | ~2,397 | **STUB** — Placeholder for Judge/LawGic authority | **STUB** |
| **S3 Vortex** | `src/sectors/s3_vortex/vortex.cpp` (527) + `vortex.hpp` (317) | ~844 | **STUB** — Placeholder for Retribution/Response | **STUB** |
| **S4 Interceptor** | `src/sectors/s4_interceptor/interceptor.cpp` (26,430) + `interceptor.hpp` (12,859) + backups | ~39,289 | Threat interception, zone control, radar | **IMPLEMENTED** |
| **S5 AiZQuaD** | `src/sectors/s5_aizquad/aizquad.cpp` (26,836) + `aizquad.hpp` (8,746) | ~35,582 | SIT/Doom Squad — phantom terminal, coin forge, pinch defense | **IMPLEMENTED** |

---

## 3. CROSS-BRANCH COMPONENT COMPARISON

### 3.1 Room/Sector Correspondence

| Canonical | Main Branch | Rebrand Branch | Status |
|----------|-------------|----------------|--------|
| **S0 Sovereign Fuel** | Room 0 (implicit in daemon) | S0 `sovereign_fuel.cpp` + `soc_panel.cpp` | Rebrand: Explicit sector |
| **S1 Logic Lock / 3FA** | Room 1 `room1.cpp` (51KB) | S1 `logic_lock.cpp` (51KB) | **EQUIVALENT** |
| **S2 LawGic/Judge** | Room 2 `room_core.cpp` (38KB) | S2 `evo_fuse.cpp` (1.5KB — **STUB**) | **DIVERGENT** |
| **S3 Retribution/Response** | Room 3 `room_core.cpp` (37KB) | S3 `vortex.cpp` (527B — **STUB**) | **DIVERGENT** |
| **S4 AiZone/Interceptor** | Room 4 `aizone.cpp` (26KB) + `tank_doctrine.cpp` (20KB) | S4 `interceptor.cpp` (26KB) | **PARTIAL EQUIVALENT** |
| **S5 SIT/Doom Squad** | Room 5 `sit.cpp` (26KB) | S5 `aizquad.cpp` (26KB) | **EQUIVALENT** |

### 3.2 Shared Infrastructure Comparison

| Component | Main Branch | Rebrand Branch | Differences |
|-----------|-------------|----------------|-------------|
| **TokenEngine** | `src/burners/token.cpp` (229 lines) | Same file (slightly different) | Minor |
| **ERM** | `src/burners/erm.cpp` (509 lines) | Same file (minor diff) | Minor |
| **Buzzkill** | `src/burners/buzzkill.cpp` (473 lines) | Same file (identical size) | Identical |
| **PredatorGate** | `src/burners/predator_gate.cpp` (176 lines) | Same file (identical size) | Identical |
| **ScrambleBoot** | `src/burners/scramble_boot.cpp` (570 lines) | Same file (minor diff) | Minor |
| **UndisputedCoin** | `src/burners/undisputed_coin.cpp` (13KB) | Same file (larger on rebrand) | Rebrand larger |
| **TokenEngine** | `src/burners/token.cpp` (229 lines) | Same file (minor diff) | Minor |
| **FuelFlow** | `src/burners/fuel_flow.cpp` (10KB) | Same file (identical) | Identical |
| **GreenLightTrigger** | `src/integration/green_light_trigger.cpp` (345 lines) | Same file (identical) | Identical |
| **ERMBridge** | `src/integration/erm_bridge.cpp` (206 lines) | Same file (identical) | Identical |
| **JudgeBridge** | `src/auth/judge_bridge.cpp` (167 lines) | Same file (identical) | Identical |
| **UnixRelay** | `src/relay/unix_relay.cpp` (207 lines) | Same file (identical) | Identical |
| **WarMode** | `src/relay/war_mode.cpp` (6,143 lines) | Same file (identical) | Identical |
| **8CV Engine** | `src/core/eight_cv.cpp` (7,475 lines) | Same file (identical) | Identical |
| **EnergyBank** | `src/core/energy_bank.cpp` (1,721 lines) | Same file (identical) | Identical |
| **Stabilizer** | `src/core/stabilizer.cpp` (1,211 lines) | Same file (identical) | Identical |

### 3.3 New in Rebrand Branch

| Component | Location | Description |
|-----------|----------|-------------|
| **Sector abstraction** | `src/core/sector.cpp/hpp` | New base class for sectors |
| **Fuel Mesh** | `src/core/fuel_mesh.cpp/hpp` | Mesh fuel distribution |
| **Sector CMakeLists** | Each sector has own `CMakeLists.txt` | Modular build |
| **S2 Evo Fuse** | `src/sectors/s2_evo_fuse/` | **STUB** — 93-line placeholder |
| **S3 Vortex** | `src/sectors/s3_vortex/` | **STUB** — 527 bytes |
| **Unleashed** | `src/daemon/unleashed.cpp` | FuelTank + tokens executable |
| **Sovereign Shield** | `src/auth/sovereign_shield.cpp` | Standalone auth executable |
| **Decoy Adapter** | `src/decoy_adapter.cpp` | Standalone decoy executable |
| **Mesh Socket Enhanced** | `include/mesh_socket.hpp` (28KB) | HKDF, AEAD, NonceStore, priority dispatch |
| **HKDF / Transfer Token** | `include/mesh_kek.hpp`, `mesh_transfer_token.hpp` | Crypto primitives |
| **Extra Tests** | `tests/` | test_room0, test_room3, test_room4, test_8core_velocity, test_aead, test_nonce_store, test_transfer_token |
| **Archived Room 3** | `archive/room_core_reference/` | Pre-rebrand Room 3 backup |

### 3.4 Deleted in Rebrand

| Component | Main Branch | Rebrand Status |
|-----------|-------------|----------------|
| `room_core.cpp/h` (base) | `src/core/room_core.cpp` (10KB) | **REPLACED** by `sector.cpp/h` |
| `fc_flow_core.cpp/h` | `src/core/fc_flow_core.cpp/h` | **REMOVED** |
| `room2_lawgic` (full) | `src/rooms/room2_lawgic/` (38KB) | **REPLACED** by S2 stub |
| `room3_retribution` (full) | `src/rooms/room3_retribution/` (37KB) | **REPLACED** by S3 stub |
| `room4_aizone` (full) | `src/rooms/room4_aizone/` (58KB) | **REPLACED** by S4 (similar) |
| `room5_sit` (full) | `src/rooms/room5_sit/` (37KB) | **REPLACED** by S5 (similar) |

---

## 4. FUNCTIONAL GAPS BY COMPONENT

### 4.1 Critical Gaps (Main Branch)

| Component | Gap | Impact |
|-----------|-----|---------|
| **Room 1,3,4,5** | Not linked in daemon | 83% of architecture inactive |
| **LawGic 3FA** | Boolean-only validation | No crypto verification of factors |
| **GreenLightTrigger** | No signature verification | Warrant/GL can be forged |
| **JudgeBridge** | Built but not wired | Python Judge disconnected |
| **ERMBridge** | Built but not wired | Python ERM disconnected |
| **UnixRelay** | No auth/encrypt/replay | Transport naked |
| **Python Judge** | TEST_MODE bypass, hardcoded key, 0666 socket | **CRITICAL SECURITY** |
| **Python ERM** | Mock fallback returns PASS | Evidence scoring bypassed |
| **test_room2.cpp** | Not in CMakeLists | 36 tests never run |
| **8CV** | Counter only, no scheduler | Architecture claim false |
| **AV_IN/AV_OUT** | Empty files (0 bytes) | TuRF missing |

### 4.2 Critical Gaps (Rebrand Branch)

| Component | Gap | Impact |
|-----------|-----|---------|
| **S2 Evo Fuse** | 93-line stub | No Judge/LawGic authority |
| **S3 Vortex** | 527-byte stub | No Retribution/Response |
| **Daemon Integration** | Missing for new sector model | Cannot run 6-sector model |
| **Mesh Socket Enhanced** | Not integrated into main | HKDF/AEAD/NonceStore unavailable |
| **S2/S3** | Stubs replacing complete implementations | Lost functionality |

---

## 5. DATA FLOW MAP — AUTHORIZATION CHAIN

### 5.1 Main Branch (Current)

```
CLIENT REQUEST
     │
     ▼
┌─────────────────────────────────────────────────────────────────┐
│ ROOM 1 (3FA-CRT) — NOT LINKED                                   │
│ • Collects TOTP + UndisputedCoin + FlexToken                    │
│ • Stores in Room 2 session                                      │
└─────────────────────────────────────────────────────────────────┘
     │
     ▼
┌─────────────────────────────────────────────────────────────────┐
│ ROOM 2 (LAWGIC) — ONLY LINKED ROOM                              │
│ • validate_3fa() → BOOLEAN CHECK ONLY (no crypto)              │
│ • issue_warrant() → creates Warrant struct                     │
│ • issue_green_light() → only checks warrant_id.empty()         │
│ • Justice logging uses std::hash (not HMAC)                    │
└─────────────────────────────────────────────────────────────────┘
     │
     ├──► GreenLightTrigger (via UnixRelay broadcast)
     │     • on_green_light() → validates GL structure only
     │     • War Mode bypasses ALL validation
     │     • Fires Buzzkill callback
     │
     ├──► ERM (per room)
     │     • receive_warrant() / receive_green_light()
     │     • has_warrant() / has_green_light()
     │
     └──► Python Judge (DISCONNECTED)
           • JudgeBridge built but never called
           • Python Judge: TEST_MODE bypass, hardcoded key, 0666 socket
           • ERM Bridge: mock fallback returns PASS
```

### 5.2 Rebrand Branch (Proposed)

```
CLIENT REQUEST
     │
     ▼
┌─────────────────────────────────────────────────────────────────┐
│ S1 LOGIC LOCK (3FA)                                             │
│ • Collects TOTP + UndisputedCoin + FlexToken                   │
│ • Hardened boot, 7 daemons, LastStand                          │
└─────────────────────────────────────────────────────────────────┘
     │
     ▼
┌─────────────────────────────────────────────────────────────────┐
│ S2 EVO FUSE (JUDGE) — CURRENTLY STUB                            │
│ • Should: validate 3FA crypto → issue Warrant + Green Light    │
│ • Currently: 93-line placeholder                                │
└─────────────────────────────────────────────────────────────────┘
     │
     ├──► S3 VORTEX (STUB) — First responder / Retribution
     ├──► S4 INTERCEPTOR — Threat radar / zone control
     ├──► S5 AIZQUAD — Phantom terminal / Coin Forge / Pinch
     │
     └──► SHARED: ERM, Buzzkill, GreenLightTrigger, UnixRelay
```

---

## 6. BUILD TARGET MATRIX

| Target | Main Branch | Rebrand Branch | Files |
|--------|-------------|----------------|-------|
| `sovereign_daemon` | ✅ | ❌ | daemon + Room 2 + burners + core + relay + integration |
| `unleashed` | ❌ | ✅ | `unleashed.cpp` (FuelTank + tokens) |
| `sovereign` | ❌ | ✅ | All 6 sectors + shared infrastructure |
| `sovereign_shield` | ❌ | ✅ | Standalone auth |
| `decoy_adapter` | ❌ | ✅ | Standalone decoy |
| `burners` (static lib) | ✅ | ❌ (linked directly) | 10 burner .cpp files |
| Tests | 18 test executables | 28+ test executables | Rebrand has 10 more |

---

*Prepared by: Phase 3 Architecture Investigation Agent*  
*Date: 2026-12-05*  
*Authority: Founder — Juan Jaime Rivera Zamorano*  
*File: `/root/FlowStation-CommandCenter/repos/AI-FlowStation/phase3_reports/PEU_COMPONENT_FUNCTIONAL_MAP.md`*