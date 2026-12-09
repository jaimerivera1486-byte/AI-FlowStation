# DIVISION4_REBRANDED_IPART_REGISTER.md
## Division 4 (FC_FLOW-) Rebranded IPart / Modular Component Register

**Mission**: S2-E01-L Sector 2 Intelligence Evaluation
**Date**: 2026-12-01
**Source**: `/root/FlowStation-CommandCenter/repos/FC_FLOW-` @ `main` (`31a6b68dd131da8c937665b6b78bc29cc093c59f`)
**Scope**: Every relevant IPart/modular component in Division 4 with rebranded names, previous names (verified vs uncertain), responsibilities, interfaces, dependencies, status, and unique capabilities.

---

## NAMING CONVENTION

| Field | Description |
|-------|-------------|
| **Current Name** | Name in Division 4 source (rebranded) |
| **Previous Name** | Name in Division 1 (Sovereign_PEU) or Division 2 — **VERIFIED** = confirmed by source evidence; **UNCERTAIN** = inferred, not confirmed |
| **Status** | PRODUCTION / STUB / PARTIAL / NON-FUNCTIONAL |
| **Built in CMake** | Whether component is compiled in `core_engine/CMakeLists.txt` |

---

## SECTOR ARCHITECTURE (core_engine/src/sectors/) — ALL STUBS

### S0: SovereignFuel
- **Current Name**: `fc_flow::sectors::SovereignFuel` (`s0_sovereign_fuel.cpp`/.hpp)
- **Previous Name**: **Room 0 / SOC / Apex Predator** (VERIFIED — D1 `src/room0/`, `src/core/predator.hpp`)
- **README Role**: "Power and Entropy Source — KDC Core"
- **Responsibility**: Sector 0 — core power, entropy source for all 8CV loops, key distribution
- **Interfaces**: `boot()`, `shutdown()`, `is_live()` only (23 lines)
- **Dependencies**: None (stub)
- **Status**: **STUB** — README: "Status: STUB"
- **Built in CMake**: NO (not in `core_engine/CMakeLists.txt`)
- **Unique Capabilities**: None (stub only)
- **Notes**: D1 Room 0 has full SOC/ApexPredator implementation (threat radar, consensus GL, verdict feed, justice log, room fall alarm, warrant tracker, 3FA panel, AVP self-destruct)

### S1: LogicLock
- **Current Name**: `fc_flow::sectors::LogicLock` (`s1_logic_lock.cpp`/.hpp)
- **Previous Name**: **Room 1 / 3FA Cert Gate** (VERIFIED — D1 `src/rooms/room1_3fa_cert/`)
- **README Role**: "3FA Auth Gate — CypheReign"
- **Responsibility**: Sector 1 — 3FA authentication, external ingress, TCP+AEAD at edge
- **Interfaces**: `boot()`, `shutdown()`, `is_live()` only (23 lines)
- **Dependencies**: None (stub)
- **Status**: **STUB** — README: "Status: STUB"
- **Built in CMake**: NO
- **Unique Capabilities**: None (stub only)
- **Notes**: D1 Room 1 has 335-line RoomCore with 3FA certification logic

### S2: EvoFuse (SECTOR 2 — PRIMARY FOCUS)
- **Current Name**: `fc_flow::sectors::EvoFuse` (`s2_evofuse.cpp`/.hpp)
- **Previous Name**: **Room 2 / LawGic / 16_LawGic / Judge** (UNCERTAIN — see analysis)
- **README Role**: "AI Fusion Hub — EvoFuse::Judge"
- **Responsibility**: Sector 2 — **STUB ONLY** — no Judge logic
- **Interfaces**: `boot()`, `shutdown()`, `is_live()` only (23 lines)
- **Dependencies**: None (stub)
- **Status**: **STUB** — README: "Status: STUB"
- **Built in CMake**: NO
- **Unique Capabilities**: None (stub only)
- **Critical Analysis**:
  - D1 `main`: LawGic = 1,060 lines, complete Judge (warrant, GL, 3FA, escalation, override, Room Fall, justice log, verdict archive)
  - D1 `feature/rebrand`: **DELETES LawGic** (1,525 lines removed), adds `src/sectors/s2_evo_fuse/EvoFuse` (58 lines, TODO stub)
  - D2 `main`: "R2 EvoFuse — HUB, encodes both loops, AI fusion brain" (8CV crossover hub, NOT Judge)
  - D4: 23-line stub
  - **Relationship UNCERTAIN**: D2 uses "EvoFuse" name first (as 8CV hub); D1 rebrand adopts name but deletes LawGic; D4 has stub. No direct migration path found.

### S3: Vortex
- **Current Name**: `fc_flow::sectors::Vortex` (`s3_vortex.cpp`/.hpp)
- **Previous Name**: **Room 3 / Retribution / First Responder** (VERIFIED — D1 `src/rooms/room3_retribution/`, D2 `PassPatrol`)
- **README Role**: "Crossover plus BLACKSEAL Override"
- **Responsibility**: Sector 3 — crossover node, shared between loops, BLACKSEAL override
- **Interfaces**: `boot()`, `shutdown()`, `is_live()` only (23 lines)
- **Dependencies**: None (stub)
- **Status**: **STUB** — README: "Status: STUB"
- **Built in CMake**: NO
- **Notes**: D1 Room 3 has RetributionMode (STANDBY/ACTIVE/WAR/COMMANDING), UnresolvedTarget, command doctrine. D2 has PassPatrol as crossover decoder.

### S4: Interceptor
- **Current Name**: `fc_flow::sectors::Interceptor` (`s4_interceptor.cpp`/.hpp)
- **Previous Name**: **Room 4 / AiZone / Threat Locator** (VERIFIED — D1 `src/rooms/room4_aizone/`, D2 `FlowControl`)
- **README Role**: "Radar and Target Registry"
- **Responsibility**: Sector 4 — network flow monitor, target acquisition, warrant receiver
- **Interfaces**: `boot()`, `shutdown()`, `is_live()` only (23 lines)
- **Dependencies**: None (stub)
- **Status**: **STUB** — README: "Status: STUB"
- **Built in CMake**: NO
- **Notes**: D1 Room 4 has tank doctrine (579 lines). D2 has FlowControl as bottom loop giver.

### S5: AiZQuaD
- **Current Name**: `fc_flow::sectors::AiZQuaD` (`s5_aizquad.cpp`/.hpp)
- **Previous Name**: **Room 5 / SIT / Special Intel & Tactics / Doom Squad** (VERIFIED — D1 `src/rooms/room5_sit/`, D2 `AiZquad`)
- **README Role**: "SIT Doom Squad"
- **Responsibility**: Sector 5 — honeypot deployment, active drop operations, Commander authorization
- **Interfaces**: `boot()`, `shutdown()`, `is_live()` only (23 lines)
- **Dependencies**: None (stub)
- **Status**: **STUB** — README: "Status: STUB"
- **Built in CMake**: NO
- **Notes**: D1 Room 5 has 335-line RoomCore. D2 has AiZquad as bottom loop giver.

### S6: FlowStation
- **Current Name**: `fc_flow::sectors::FlowStation` (`s6_flowstation.cpp`/.hpp)
- **Previous Name**: **FlowStation / 8Core AI Workspace** (VERIFIED — D2 main engine, VS Code extension)
- **README Role**: "8Core AI Workspace"
- **Responsibility**: Sector 6 — unified workspace, IDE integration
- **Interfaces**: `boot()`, `shutdown()`, `is_live()` only (23 lines)
- **Dependencies**: None (stub)
- **Status**: **STUB** — README: "Status: STUB"
- **Built in CMake**: NO

---

## CORE ENGINE COMPONENTS (core_engine/src/) — MIXED REAL/STUB

### Censor (Enforcement Engine)
- **Current Name**: `mesh::Censor` (`src/enforcement/censor.cpp` 1,087 lines, `include/fc_flow/enforcement/censor.hpp`)
- **Previous Name**: **Buzzkill** (VERIFIED — header comment "SOVEREIGN PEU — CENSOR IMPLEMENTATION // Better than SIGKILL // AiZQuaD — Undisputed_True 2025"; mode mapping identical; escalation at 3; SIT sector 5)
- **Responsibility**: Enforcement — `enforce()` requires warrant + Green Light from ERM; `enforce_zero_tolerance()` for IncidentType (ROOM_FALL, ACCOUNT_TAKEOVER, etc.); SIT escalation at 3; case records (128 max); sector name mapping (SECTOR_NAMES[2] = "16_LawGic")
- **Interfaces**: 
  - `Censor(uint8_t sector_id, ERM*, TokenFlow*, FuelFlow*, GateStats*)`
  - `init(now_ms)`, `shutdown()`
  - `enforce(target_id, mode, reason, now_ms)` → `CensorResult`
  - `enforce_zero_tolerance(target_id, IncidentType, evidence, now_ms)` → `CensorResult`
  - `purge(target_id, now_ms)` (requires Sector 0)
  - `get_case_record_count()`, `get_sit_op_count()`
- **Dependencies**: ERM, TokenFlow, FuelFlow, GateStats (forward declared)
- **Status**: **REAL IMPLEMENTATION, NON-FUNCTIONAL WIRING** — CMake links `erm_stub.hpp` (always returns false)
- **Built in CMake**: YES (`fc_flow_core` library)
- **Unique Capabilities**: 7 enforcement modes (ADVISE→PURGE), case records, SIT operations, zero-tolerance doctrine, sector name mapping retained from D1
- **Test Results**: 3/10 tests FAIL (expect NO_WARRANT but Censor logic fires due to stub returning false for warrant but local vars shadow — see test output)

### CrossBolt (Crypto — libsodium)
- **Current Name**: `fc_flow::crypto::CrossBolt` (`src/crypto/crossbolt.cpp`, `include/fc_flow/crypto/crossbolt.hpp`, `include/fc_flow/crypto/crossbolt_lock.hpp`)
- **Previous Name**: **NONE** (NEW in D4 — libsodium-based PIN A/B crossbolt)
- **Responsibility**: PIN A/B crossbolt verification using `crypto_auth_hmacsha256`; replay protection; stale lock detection
- **Interfaces**:
  - `CrossBolt::verify(pin_a, pin_b, lock, now_ns)` → `CrossBoltError`
  - `CrossBoltLock` adds mutex + lock state
  - `BoltInput` struct (pin_a, pin_b, lock, timestamp_ns)
- **Dependencies**: libsodium
- **Status**: **PRODUCTION** — real implementation
- **Built in CMake**: YES (`fc_flow_core` + `test_crossbolt`)
- **Unique Capabilities**: Modern crypto (libsodium), PIN A/B dual verification, replay/stale protection

### BlackSeal (Isolation)
- **Current Name**: `mesh::BlackSeal` (`src/enforcement/blackseal.cpp`, `include/fc_flow/enforcement/blackseal.hpp`)
- **Previous Name**: **NONE** (NEW in D4 — sector isolation bitmask)
- **Responsibility**: Sector isolation via bitmask, quarantine, fuel cut
- **Interfaces**: `isolate(sector_mask)`, `quarantine(sector_id)`, `cut_fuel(sector_id)`, `restore(sector_id)`
- **Dependencies**: None (standalone)
- **Status**: **REAL IMPLEMENTATION** — not in CMake build
- **Built in CMake**: NO
- **Unique Capabilities**: Bitmask sector isolation, quarantine, fuel cutoff

### React (Automated Response)
- **Current Name**: `mesh::React` (`src/enforcement/react.cpp`, `include/fc_flow/enforcement/react.hpp`)
- **Previous Name**: **NONE** (NEW in D4 — response escalation)
- **Responsibility**: Automated response escalation (ADVISE → TERMINATE)
- **Interfaces**: `escalate(target_id, current_mode, threat_level)` → next mode
- **Dependencies**: None
- **Status**: **REAL IMPLEMENTATION** — not in CMake build
- **Built in CMake**: NO
- **Unique Capabilities**: Tiered response escalation logic

### Reflex (Sub-millisecond Response)
- **Current Name**: `mesh::Reflex` (`src/enforcement/reflex.cpp`, `include/fc_flow/enforcement/reflex.hpp`)
- **Previous Name**: **NONE** (NEW in D4 — autonomous response)
- **Responsibility**: Sub-millisecond autonomous response
- **Interfaces**: `trigger(target_id, evidence)` → immediate action
- **Dependencies**: None
- **Status**: **REAL IMPLEMENTATION** — not in CMake build
- **Built in CMake**: NO
- **Unique Capabilities**: Ultra-fast autonomous response

### Monitus (D4 Port of D3)
- **Current Name**: `mesh::Monitus` (`src/enforcement/monitus.cpp`, `include/fc_flow/enforcement/monitus.hpp`, `monitus_display.hpp`)
- **Previous Name**: **MonitusProofEngine / MonitusCore** (VERIFIED — D3 `triage::` namespace)
- **Responsibility**: Ring buffer of bolt events, threat correlation
- **Interfaces**: `record_bolt(event)`, `correlate_threats()`, `display()`
- **Dependencies**: None
- **Status**: **REAL IMPLEMENTATION** (ported subset) — not in CMake build
- **Built in CMake**: NO

### PredatorGate (Token Enforcement)
- **Current Name**: `fc_flow::burner::PredatorGate` (`src/burner/predator_gate.cpp`, `include/fc_flow/burner/predator_gate.hpp`)
- **Previous Name**: **PredatorGate** (VERIFIED — D1 `mesh::PredatorGate`, D2 `burner::PredatorGate` — same pattern)
- **Responsibility**: Token minting (HMAC PIN A/B), cross-validation, bridge to burner IPC
- **Interfaces**: `birth_token()`, `admit()`, `burn_all()`, `verify_hmac()`
- **Dependencies**: libsodium (via CrossBolt), RamWiper
- **Status**: **REAL IMPLEMENTATION** — not in CMake build
- **Built in CMake**: NO

### BurnerBridge (IPC Bridge)
- **Current Name**: `fc_flow::burner::BurnerBridge` (`src/burner/burner_bridge.cpp`, `include/fc_flow/enforcement/burner_bridge.hpp`)
- **Previous Name**: **Burner IPC** (VERIFIED — D2 `burner/burner_ipc.py`)
- **Responsibility**: Bridge to burner Unix socket IPC
- **Interfaces**: `connect(socket_path)`, `send_token()`, `recv_response()`
- **Dependencies**: PredatorGate
- **Status**: **REAL IMPLEMENTATION** — not in CMake build
- **Built in CMake**: NO

### CrossValidator (Token Cross-Validation)
- **Current Name**: `fc_flow::burner::CrossValidator` (`src/burner/cross_validator.cpp`, `include/fc_flow/burner/cross_validated_token.hpp`)
- **Previous Name**: **CrossoverValidator** (VERIFIED — D2 `CrossoverValidator` class)
- **Responsibility**: Cross-validates PIN A/B tokens across sectors
- **Interfaces**: `validate(token_a, token_b)` → bool
- **Dependencies**: PredatorGate, CrossBolt
- **Status**: **REAL IMPLEMENTATION** — not in CMake build
- **Built in CMake**: NO

### Fuel System (FuelLine + FuelTank + Protocol)
- **Current Names**: 
  - `fc_flow::fuel::FuelLine` (`src/fuel/fuel_line.cpp`, `include/fc_flow/fuel/fuel_line.hpp`)
  - `fc_flow::fuel::FuelTank` (`src/fuel/fuel_tank.cpp`, `include/fc_flow/fuel/fuel_tank.hpp`)
  - `fc_flow::fuel::Protocol` (`src/fuel/protocol.cpp`, `include/fc_flow/fuel/protocol.hpp`)
- **Previous Names**: **FuelFlow** (VERIFIED — D1 `mesh::FuelFlow`, D2 `fuel_flow.cpp`)
- **Responsibility**: Energy accounting, warm/cold/reactive/stable states, protocol
- **Interfaces**: `deposit()`, `withdraw()`, `get_balance()`, `promote()`, `demote()`
- **Dependencies**: None
- **Status**: **REAL IMPLEMENTATIONS** — not in CMake build
- **Built in CMake**: NO

### Coin System (UndisputedCoin + FlexToken)
- **Current Names**:
  - `fc_flow::coin::UndisputedCoin` (`src/coin/undisputed_coin.cpp`, `include/fc_flow/coin/undisputed_coin.hpp`)
  - `fc_flow::coin::FlexToken` (`src/coin/flex_token.cpp`, `include/fc_flow/coin/flex_token.hpp`)
- **Previous Names**: **UndisputedCoin / FlexToken** (VERIFIED — D1 `mesh::UndisputedCoin`, `mesh::FlexToken`)
- **Responsibility**: Master credential (HMAC-SHA256 round trip) + room-to-room working credential (SHA256, 2-factor)
- **Interfaces**: `mint()`, `verify()`, `verify_flex()`, `derive_hmac()`
- **Dependencies**: libsodium (UndisputedCoin), OpenSSL (FlexToken HMAC)
- **Status**: **REAL IMPLEMENTATIONS** — built in CMake (`fc_flow_core` + tests)
- **Built in CMake**: YES (`test_undisputed_coin`, `test_flex_token`)

### Engine (EightCV Stub)
- **Current Name**: `fc_flow::engine::EightCV` (`src/engine.cpp`, `include/fc_flow/engine/eight_cv.hpp`)
- **Previous Name**: **EightCV** (VERIFIED — D1 `mesh::EightCV`, D2 `Figure8Engine`, D4 module `Eight_Core_Velocity`)
- **Responsibility**: 8-core velocity mesh stub
- **Interfaces**: `boot()`, `shutdown()`, `is_live()` only
- **Dependencies**: None
- **Status**: **STUB** — not in CMake build
- **Built in CMake**: NO

### SlingshotValidator (CPU-Pinned Validator)
- **Current Name**: `fc_flow::burner::SlingshotValidator` (`src/burner/slingshot_validator.cpp`, `include/fc_flow/burner/slingshot_validator.hpp`)
- **Previous Name**: **NONE** (NEW in D4 — CPU-affinitized validation worker)
- **Responsibility**: Dedicated validation thread pinned to specific CPU core
- **Interfaces**: `queue_token(token)`, `ignite()`, `shutdown()`
- **Dependencies**: `sched.h` (CPU_SET), PredatorGate, CrossValidator
- **Status**: **REAL IMPLEMENTATION** — not in CMake build
- **Built in CMake**: NO
- **Unique Capabilities**: CPU core pinning (`sched_setaffinity`), dedicated validation worker thread

### RamWiper (Secure Memory Wipe)
- **Current Name**: `fc_flow::burner::RamWiper` (`src/burner/ram_wiper.cpp`, `include/fc_flow/burner/ram_wiper.hpp`)
- **Previous Name**: **RamWiper** (VERIFIED — D1 `mesh::RamWiper`, D2 `ram_wiper.cpp`)
- **Responsibility**: Secure memory zeroization (`sodium_memzero`, `mlock`)
- **Interfaces**: `wipe(ptr, len)`, `mlock_region(ptr, len)`, `munlock_region()`
- **Dependencies**: libsodium
- **Status**: **REAL IMPLEMENTATION** — built in CMake (via PredatorGate/CrossBolt deps)
- **Built in CMake**: Indirect (via `fc_flow_core`)

### Stats (Gate Statistics)
- **Current Name**: `fc_flow::burner::Stats` (`src/burner/stats.cpp`, `include/fc_flow/burner/stats.hpp`)
- **Previous Name**: **GateStats** (VERIFIED — D1 `mesh::GateStats`, D2 `stats.cpp`)
- **Responsibility**: Metrics collection (births, admits, rate limits, strikes, burns)
- **Interfaces**: `record_birth()`, `record_admit()`, `record_rate_limit()`, `record_strike()`, `record_burn()`
- **Dependencies**: None
- **Status**: **REAL IMPLEMENTATION** — built in CMake
- **Built in CMake**: Indirect

---

## MODULES (modules/) — DUPLICATE STUBS

Each module directory contains a stub implementation (23 lines: boot/shutdown/is_live) and README with "Status: STUB":

| Module | Current Name | Previous Name (VERIFIED) | Status |
|--------|--------------|--------------------------|--------|
| `modules/SovereignFuel/` | `SovereignFuel` | Room 0 / SOC | STUB |
| `modules/LogicLock/` | `LogicLock` | Room 1 / 3FA | STUB |
| `modules/EvoFuse/` | `EvoFuse` | Room 2 / LawGic (UNCERTAIN) | STUB |
| `modules/Vortex/` | `Vortex` | Room 3 / Retribution | STUB |
| `modules/Interceptor/` | `Interceptor` | Room 4 / AiZone | STUB |
| `modules/AiZQuaD/` | `AiZQuaD` | Room 5 / SIT | STUB |
| `modules/FlowStation/` | `FlowStation` | FlowStation | STUB |
| `modules/Eight_Core_Velocity/` | `EightCoreVelocity` | EightCV | STUB |
| `modules/FuelLine/` | `FuelLine` | FuelFlow | STUB |
| `modules/FuelTank/` | `FuelTank` | FuelFlow (split) | STUB |

---

## ERM STUB (NON-FUNCTIONAL BY DESIGN)

- **Current Name**: `mesh::ERM` (`include/fc_flow/enforcement/erm_stub.hpp`)
- **Previous Name**: **ERM** (VERIFIED — D1 `mesh::ERM` class)
- **Responsibility**: **STUB** — all methods return false/empty/noop:
  - `has_warrant()` → `false`
  - `has_green_light()` → `false`
  - `get_warrant()` → `nullptr`
  - `mark_executed()` → empty
  - `command_room()` → empty
- **Impact**: Makes `Censor` enforcement non-functional as wired in CMake
- **Status**: **INTENTIONAL STUB** — placeholder for future wiring
- **Built in CMake**: YES (included in `fc_flow_core`)

---

## CMAKE BUILD STATUS (core_engine/CMakeLists.txt)

**Library Built**: `fc_flow_core` (STATIC)
- Sources: `crossbolt.cpp`, `monitus.cpp`, `censor.cpp`, `undisputed_coin.cpp`, `flex_token.cpp`
- Tests Built: `test_crossbolt`, `test_undisputed_coin`, `test_flex_token`, `test_censor`

**NOT Built** (sources exist, not in CMake):
- All sectors S0–S6 (`s*_*.cpp`)
- `engine.cpp`, `blackseal.cpp`, `react.cpp`, `reflex.cpp`
- `predator_gate.cpp`, `burner_bridge.cpp`, `cross_validator.cpp`
- `fuel_line.cpp`, `fuel_tank.cpp`, `protocol.cpp`
- `slingshot_validator.cpp`, `ram_wiper.cpp`, `stats.cpp`

---

## SUMMARY: DIVISION 4 REBRANDED IPART STATUS

| Category | Count | Status |
|----------|-------|--------|
| Sector Stubs (S0–S6) | 7 | ALL STUB (23 lines each) |
| Core Engine Real Implementations | 10 | Censor, CrossBolt, BlackSeal, React, Reflex, Monitus, PredatorGate, BurnerBridge, CrossValidator, Fuel/Coin/Stats/RamWiper/Slingshot |
| Core Engine Stubs | 1 | EightCV (engine.cpp) |
| Module Stubs | 10 | Duplicate sector stubs |
| ERM Stub | 1 | Intentional non-functional |
| **Total Components** | **29** | **9 real, 18 stubs, 1 intentional stub** |

**Key Finding**: Division 4 has **substantial real implementations** (Censor 1,087 lines, CrossBolt libsodium, BlackSeal/React/Reflex, PredatorGate, CrossValidator, Fuel/Coin systems) but **they are not wired together** — CMake builds only crypto + censor + coin/token. The Sector 2 Judge (EvoFuse) is a 23-line stub. The enforcement engine (Censor) requires warrant+GL but is wired to ERM stub that always returns false.

---

## UNCERTAIN MAPPINGS (Require Human Architect Resolution)

| D4 Name | Candidate D1/D2 Origin | Uncertainty Reason |
|---------|------------------------|-------------------|
| `EvoFuse` (S2) | D1 LawGic / D2 EvoFuse Hub | D2 uses name first as 8CV hub; D1 rebrand deletes LawGic for stub; no design doc |
| `SovereignFuel` (S0) | D1 Room 0 SOC | Verified but D1 Room 0 has ApexPredator — is SovereignFuel only the fuel subset? |
| `LogicLock` (S1) | D1 Room 1 3FA | Verified name but scope unclear (CypheReign = ?) |
| `Vortex` (S3) | D1 Room 3 Retribution / D2 PassPatrol | Both have crossover role; which is primary ancestor? |
| `Interceptor` (S4) | D1 Room 4 AiZone / D2 FlowControl | Different responsibilities (tank doctrine vs bottom loop giver) |

---

**END OF REGISTER**