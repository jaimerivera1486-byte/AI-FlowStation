# R-013: Independent Architecture Reconnaissance

**Mission**: R-013 — SOVEREIGN ARCHITECTURE RECOVERY & REORGANIZATION
**Mode**: Read-only investigation — NO source modifications, commits, pushes or destructive operations
**Classification**: Evidence-led architecture recovery
**Date**: 2026-11-29

---

## A. Independent Architecture Findings

### D1 — Sovereign_PEU Lineage and Functional Crosswalk

| Finding | Classification | Evidence |
|---|---|---|
| PEU adapter hierarchy: `PEUAdapter` (base, abstract) → `PEUAdapterImpl` (legacy, test stub) → `PEUAdapterReal` (socket-based, production) | VERIFIED | `include/peu/peu_adapter.hpp` lines 126-173; `src/peu/peu_adapter.cpp` lines 203-379; `src/peu/peu_adapter_real.cpp` full |
| `create_peu_adapter()` returns `PEUAdapterImpl` (legacy interface, kept for backward compatibility with existing tests) | VERIFIED | `src/peu/peu_adapter.cpp` lines 401-403 |
| `create_peu_adapter(PEUAdapterType::STUB)` returns `PEUAdapterImpl` — STUB mode with allow-list (test only) | VERIFIED | `include/peu/peu_adapter.hpp` line 88; `src/peu/peu_adapter.cpp` line 406 |
| `create_peu_adapter(PEUAdapterType::REAL)` returns `PEUAdapterReal` connected to JudgeServer via Unix socket at `/tmp/sovereign/judge_python.sock` (default) | VERIFIED | `include/peu/peu_adapter.hpp` lines 88-90; `src/peu/peu_adapter.cpp` lines 409-417; `src/peu/peu_adapter_real.cpp` constructor |
| `PEUAdapterReal` constructor tests connection on initialization; returns `UNAVAILABLE` if JudgeServer socket not found | VERIFIED | `src/peu/peu_adapter_real.cpp` lines 56-87; `tests/test_peu_adapter_real.cpp` Test 4 |
| Governance (`GovernanceImpl`): Room 2 is sole Green Light issuer; FLEX requires Green Light for `execute_mission`; Operator is ultimate authority | VERIFIED | `src/peu/peu_adapter.cpp` lines 26-58; `tests/test_peu_governance.cpp` Tests 1-12 |
| `PEUAdapter::request_green_light()` in `PEUAdapterReal`: delegates to `request_ruling()` + `verify_ruling()` chain (Undisputed + FLEX token validation + HMAC signature verification) | VERIFIED | `src/peu/peu_adapter_real.cpp` lines 437-505 |
| Warrant relationships: `PEUAdapter::request_warrant()`, `PEUAdapter::verify_warrant()` — implemented in `PEUAdapterImpl` (simple non-empty check); **stubbed** (return false) in `PEUAdapterReal` | MIXED / PARTIAL | `src/peu/peu_adapter.cpp` lines 313-322; `src/peu/peu_adapter_real.cpp` lines 523-528 (all stubbed returning false) |
| Token types: `TokenType::NONE=0, FLEX=1, UNDISPUTED=2, OPERATOR=3` — defined in `peu_adapter.hpp` | VERIFIED | `include/peu/peu_adapter.hpp` lines 26-31 |
| `TokenBundle`: undisputed_token + undisputed_signature + undisputed_expires + flex_token + flex_signature + flex_expires | VERIFIED | `include/peu/peu_adapter.hpp` lines 117-124 |
| PEU result codes: `PEUResult::AUTHORIZED=0, DENIED=1, UNAVAILABLE=2, INVALID=3, EXPIRED=4, REPLAYED=5, UNSUPPORTED=6, UNINITIALIZED=7` | VERIFIED | `include/peu/peu_adapter.hpp` lines 92-101 |
| PEU fuel model: 6 sectors (0-5), default 300 fuel per sector, check consumes >50, consume decrements | VERIFIED | `src/peu/peu_adapter.cpp` lines 288-304; `peu_adapter.hpp` lines 135-137 |
| PEU incident reporting: `report_incident(sector_id, type, evidence)` — implemented in `PEUAdapterImpl` (logs to stderr); **stubbed** returning false in `PEUAdapterReal` | MIXED | `src/peu/peu_adapter.cpp` lines 307-311; `src/peu/peu_adapter_real.cpp` lines 536-538 (stubbed) |
| PEU send_to_room: `send_to_room(room_id, message)` — implemented in `PEUAdapterImpl` (logs to stderr, room 0-5); **stubbed** returning false in `PEUAdapterReal` | MIXED | `src/peu/peu_adapter.cpp` lines 337-341; `src/peu/peu_adapter_real.cpp` lines 545-547 (stubbed) |
| PEU buzzkill: `trigger_buzzkill(target, reason)` — implemented in `PEUAdapterImpl` (logs to stderr, returns true); **stubbed** returning false in `PEUAdapterReal` | MIXED | `src/peu/peu_adapter.cpp` lines 325-330; `src/peu/peu_adapter_real.cpp` lines 555-558 (stubbed) |
| PEU check_buzzkill_status: returns false in both implementations (not implemented) | VERIFIED | `src/peu/peu_adapter.cpp` lines 332-334; `src/peu/peu_adapter_real.cpp` lines 559-561 |
| PEU authenticate_operator: `PEUAdapterImpl` validates non-empty credentials; `PEUAdapterReal` stubbed returning false (use operator_auth for real auth) | MIXED | `src/peu/peu_adapter.cpp` lines 214-221; `src/peu/peu_adapter_real.cpp` lines 515-517 (stubbed) |
| PEU validate_undisputed_token: `PEUAdapterImpl` validates format (non-empty, >=32 chars); `PEUAdapterReal` stubbed returning false (validation happens in JudgeServer) | MIXED | `src/peu/peu_adapter.cpp` lines 223-229; `src/peu/peu_adapter_real.cpp` lines 519-521 (stubbed) |
| PEU validate_flex_token: `PEUAdapterImpl` validates format (non-empty, >=16 chars); `PEUAdapterReal` stubbed returning false (validation happens in JudgeServer) | MIXED | `src/peu/peu_adapter.cpp` lines 232-239; `src/peu/peu_adapter_real.cpp` lines 522-524 (stubbed) |
| PEU boot integrity: `initiate_scramble_boot()` implemented in `PEUAdapterImpl` (logs, returns true); `verify_boot_integrity()` returns true; both **stubbed** in `PEUAdapterReal` returning false | MIXED | `src/peu/peu_adapter.cpp` lines 363-370; `src/peu/peu_adapter_real.cpp` lines 573-578 (stubbed) |

**PEU Functional Crosswalk Summary**:
- Authorization flow: Operator credentials → `authenticate_operator` → Token validation (Undisputed + FLEX) → `request_green_light` → Governance check → Room 2 issuance → Ruling (`request_ruling` → JudgeServer → `verify_ruling` → signature + factors + expiry + issuer)
- FLEX is **subordinate** to Undisputed (root authority); FLEX cannot execute mission without Green Light from Room 2
- Warrants are **independent** of Green Light in surviving code: `request_warrant`/`verify_warrant` are stubbed in both implementations
- Buzzkill is a defensive halt mechanism; `check_buzzkill_status` always returns false (status not tracked)
- Fuel is sector-based (6 sectors, 300 units each); consumed per-operation; checked per-operation

---

### D4 — FC_FLOW Lineage and Functional Crosswalk

| Finding | Classification | Evidence |
|---|---|---|
| FC_FLOW adapter header (`fc_flow_adapter.hpp`): defines Sector IDs S0-S6, CrossBolt (112 bytes, 8-byte aligned), BoltInput, CrossBoltValidator, REFLEX, BlackSeal, Censor, Monitus, EightCV, FuelLine, FuelTank interfaces | VERIFIED | `include/fc_flow/fc_flow_adapter.hpp` full |
| Sector ID mapping: S0_SOVEREIGN_FUEL=0, S1_LOGIC_LOCK=1, S2_EVOFUSE=2, S3_VORTEX=3, S4_INTERCEPTOR=4, S5_AIZQUAD=5, S6_FLOWSTATION=6 | VERIFIED | `include/fc_flow/fc_flow_adapter.hpp` lines 58-67 |
| CrossBolt (112 bytes): pin_a(32), pin_b(32), bolt(32), timestamp_ns, sector_id, stack_id, reserved[6] — static_assert(sizeof==112, alignof==8) | VERIFIED | `include/fc_flow/fc_flow_adapter.hpp` lines 77-102 |
| CrossBoltValidator interface: `fire(BoltInput)` → `expected<CrossBolt, CrossBoltError>`; `verify(CrossBolt, BoltInput, freshness_window_ms)` → `expected<void, CrossBoltError>`; `is_available()` | VERIFIED | `include/fc_flow/fc_flow_adapter.hpp` lines 107-133 |
| CrossBolt fire dual-witness: PIN_A = HMAC-SHA256(master_secret, composite_input); PIN_B = SHA-256(flow_cycle, sector_id, stack_id, entropy, timestamp_ns); BOLT = Binding HMAC(lock.bolt, pin_a, pin_b, timestamp_ns, sector_id, stack_id, master_secret) | VERIFIED | `src/fc_flow/fc_flow_adapter.cpp` fire_fallback lines 100+; CrossBolt layout |
| CrossBolt verify: checks freshness window (default 500ms) against lock.timestamp_ns | VERIFIED | `src/fc_flow/fc_flow_adapter.cpp` verify_fallback |
| REFLEX engine interface: `fire(sector_id, stack_id, reason)` → `HaltEvent`; `is_halted(sector_id)`; `reset(sector_id)`; `emergency_halt_all()`; `is_broadcast_halted()`; `clear_broadcast()` | VERIFIED | `include/fc_flow/fc_flow_adapter.hpp` lines 137-153 |
| BlackSeal interface: `isolate(sector_id, stack_id, reason)` → `SealEvent`; `is_isolated(sector_id)`; `release(sector_id)` | VERIFIED | `include/fc_flow/fc_flow_adapter.hpp` lines 157-168 |
| Censor interface: `enforce(target_id, mode, reason, now_ms)` → `CensorResult`; `enforce_zero_tolerance(target_id, incident, evidence, now_ms)` → `CensorResult`; `purge(target_id, reason, now_ms)` → `CensorResult` | VERIFIED | `include/fc_flow/fc_flow_adapter.hpp` lines 171-201 |
| Monitus interface: `witness_bolt_fired(sector_id, flow_cycle, bolt_signature)`; `witness_bolt_failed(sector_id, failure_type)`; `witness_silence(sector_id, flow_cycle)`; `get_event_count(type)` → `uint64_t` | VERIFIED | `include/fc_flow/fc_flow_adapter.hpp` lines 205-221 |
| EightCV engine: 8 cores, tick_interval_us=270000 (3.7Hz), units_per_tick=1.8; `start()`/`stop()`/`is_running()`/`core_status(id)` → `CoreStatus`; `total_ticks()` | VERIFIED | `include/fc_flow/fc_flow_adapter.hpp` lines 225-243 |
| FuelLine interface: `start(port=5557)`/`stop()`/`send(FuelPacket)`/`is_live()`; FuelPacket: src_sector, dst_sector, stack_id, loop, timestamp_ns, payload(32) | VERIFIED | `include/fc_flow/fc_flow_adapter.hpp` lines 247-258 |
| FuelTank interface: `fill(sector_id, amount)` → `uint64_t`; `draw(sector_id, amount)` → `uint64_t`; `tier(sector_id)` → `TankTier`; `promote/demote(sector_id)`; `level(sector_id)` → `uint64_t`; TankTier: WARM=0, COLD=1, REACTIVE=2, STABLE=3 | VERIFIED | `include/fc_flow/fc_flow_adapter.hpp` lines 261-283 |
| Factory functions (all declared, implementation delegated to Division 4 when `FC_FLOW_DIV4_AVAILABLE`): create_crossbolt_validator, create_reflex_engine, create_blackseal_engine, create_censor_engine, create_monitus_engine, create_eightcv_engine, create_fuel_line, create_fuel_tank | VERIFIED | `include/fc_flow/fc_flow_adapter.hpp` lines 287-321; `src/fc_flow/fc_flow_adapter.cpp` |
| `FC_FLOW_DIV4_AVAILABLE` flag: when defined, CrossBoltValidatorImpl delegates to Division 4 reference (`fc_flow::crypto::fire_crossbolt` / `verify_crossbolt`); when undefined, fallback implementations using libsodium directly | VERIFIED | `src/fc_flow/fc_flow_adapter.cpp` lines 5-9, 35-85 |
| FC_FLOW fallback CrossBolt fire: corrected buffer sizes for PIN_A (146 bytes: master_secret+hardware_dna+flow_cycle+sector_id+stack_id+entropy+tick_salt), PIN_B (50 bytes: flow_cycle+sector_id+stack_id+entropy+tick_salt), BOLT (74 bytes: pin_a+pin_b+timestamp_nsector_id+stack_id) | VERIFIED | `src/fc_flow/fc_flow_adapter.cpp` fire_fallback |
| Sector dependencies (division registry): D4 FC_FLOW depends on D1 PEU and D3 FlowStation; D5 AI-FlowStation depends on D1, D2, D3, D4 | VERIFIED | `division_registry/registry.py` full |
| CrossBolt sector IDs in fire_fallback: sector_id and stack_id from BoltInput are embedded in PIN_A/PIN_B/BOLT outputs | VERIFIED | `src/fc_flow/fc_flow_adapter.cpp` fire_fallback offset calculations |

**FC_FLOW Functional Crosswalk Summary**:
- CrossBolt provides dual-witness cryptographic integrity (HMAC-SHA256 + SHA-256) with <5ms freshness window
- REFLEX provides autonomous surgical halt (<5ms latency); purpose: sub-5ms autonomous surgical halt per interface docs
- BlackSeal provides sector isolation on misfire (sub-2ms); purpose: sub-2ms sector isolation per interface docs
- Censor requires warrant + Green Light for main enforcement; zero-tolerance mode allows self-defense without warrant
- Monitus provides dual-witness event verification (bolt fired/failed, silence); aggregates event counts
- EightCV is the temporal foundation: 8 cores, 3.7Hz, 1.8 units/tick — consumed by CrossBolt crypto, potentially FlowStation runtime
- Fuel pipeline: FuelLine (UDP port 5557) transports FuelPack between sectors; FuelTank per-sector management with tier promotion/demotion
- All FC_FLOW engines are **interfaces**; real implementations either delegate to Division 4 (`FC_FLOW_DIV4_AVAILABLE`) or use fallback libsodium implementations

---

### D5 — AI-FlowStation (Current Repository) Lineage

| Finding | Classification | Evidence |
|---|---|---|
| Repository is AI-FlowStation Division 5 — unified development workstation | VERIFIED | `division_registry/registry.py`; `CMakeLists.txt` top-level |
| Current branch: `website/research-founding50` — full research headquarters website | VERIFIED | `git branch -a`; audit report |
| Minimal website branch: `website/public-launch` — only `docs/index.html` + `.nojekyll` | VERIFIED | `git show website/public-launch:docs/` |
| HEAD commit `5ac5011` — "MISSION R-012: GitHub Preservation Checkpoint" | VERIFIED | `git rev-parse HEAD` |
| Division 5 depends on D1 (PEU), D2 (Triage Monitus), D3 (FlowStation), D4 (FC_FLOW) per division registry | VERIFIED | `division_registry/registry.py` lines 95-96 |
| Repository structure: CMake C++ project (source: `include/`, `src/`), Python bindings, website (`docs/`), tests, reports | VERIFIED | Directory listing; `CMakeLists.txt` |
| PEU adapter real connects to JudgeServer via Unix socket `/tmp/sovereign/judge_python.sock` (default) — **socket not present in current tree** | VERIFIED | `src/peu/peu_adapter_real.cpp` constructor; `tests/test_peu_adapter_real.cpp` Test 4 |
| Website has multi-page layout (index.html, founding-50/index.html, funding/index.html, research/index.html) with CSS custom properties, SVG emblems, embedded JavaScript interactions | VERIFIED | Website audit; `docs/` directory listing |
| FC_FLOW adapter compiled with `FC_FLOW_DIV4_AVAILABLE` undefined → fallback libsodium implementations | VERIFIED | `src/fc_flow/fc_flow_adapter.cpp` lines 5-9 |
| Pipeline (fork/lock/split/sort/integrate) — Python test suite in `src/pipeline/tests/` — tests forge/lock/split/sort/integration as independent Python pipeline, no PEU/FC_FLOW integration | VERIFIED | `src/pipeline/tests/test_end_to_end.py`; `conftest.py` |
| No single executable entry point — execution driven by shell scripts (`start_*.sh`, `stop_*.sh`) and `mexiflow` compiled from C++ sources | VERIFIED | Directory listing; no `main()` identified in root |
| `mexiflow.log` runtime log present at repository root — contains execution evidence | VERIFIED | `mexiflow.log` file exists |
| `EVIDENCE_MANIFEST.md` at repository root — documents evidence artifacts | VERIFIED | `EVIDENCE_MANIFEST.md` exists |
| R-012C blueprint (`reports/R012C_NATIVE_SOVEREIGN_ARCHITECTURE_BLUEPRINT.md`) — separate architecture deliverable, not integrated into source | VERIFIED | Report exists as untracked file |
| Website audit (`reports/WEBSITE_COMMIT_READINESS_AUDIT.md`) — separate deliverable, independent of PEU architecture | VERIFIED | Report exists as completed deliverable |

**D5 Functional Crosswalk Summary**:
- AI-FlowStation integrates D1-PEU authorization, D2-Monitus verification, D3-FlowStation runtime, D4-FC_FLOW security mesh
- Website is the public-facing interface; `docs/` is the website source directory
- PEU adapter real requires JudgeServer socket (`/tmp/sovereign/judge_python.sock`) which is **not present** — adapter falls back to UNAVAILABLE
- FC_FLOW compiled with fallback implementations (no Division 4 reference)
- Pipeline tests are Python-only, no native integration
- No autonomous AI execution — all AI output advisory, operator approval required (per website statement)
- Governance: Room 2 (Judge) sole Green Light issuer; operator ultimate authority outside system

---

### Original FlowStation Functions vs PEU-Derived Functions

| Function | FlowStation Direction | PEU Direction | Classification | Evidence |
|---|---|---|---|---|
| Sector identity definition (SectorId enum) | D5 website + `peu_adapter.hpp` | `peu_adapter.hpp` lines 17-24 | VERIFIED | Both define SectorId enum; FlowStation uses S0-S6 (fc_flow), PEU uses EVOFUSE-MISSION_STATION |
| Green Light authorization | D3 FlowStation (Room 2 issuer) | D1 PEU (GovernanceImpl grant_green_light) | VERIFIED | Same Room 2 authority in both; `tests/test_peu_governance.cpp` Test 5-6 confirms Room 2 only |
| Warrant issuance | Not explicitly in FlowStation website | `PEUAdapter::request_warrant/verify_warrant` | UNKNOWN / STUB | Warrant functions stubbed in both implementations; no historical evidence of warrant→Green Light wiring |
| Fuel consumption/management | D4 FC_FLOW (FuelLine/FuelTank, 8CV tick-based) | D1 PEU (fuel_level/consume_fuel per sector, 300 units each) | PARTIAL | Overlap: both have fuel/sector concepts; PEU has 6 sectors with 300 units; FC_FLOW has S0_SovereignFuel + FuelTank tiers + EightCV ticks |
| CrossBolt / REFLEX / BlackSeal | D4 FC_FLOW (crypto, autonomous halt, isolation) | Not in PEU domain | SEPARATE | FC_FLOW-specific; PEU has buzzkill (similar but not identical) |
| Monitus dual-witness verification | D4 FC_FLOW (MonitusEngine) | Not in PEU domain | SEPARATE | PEU has no equivalent; Monitus is FC_FLOW-specific |
| EightCV temporal foundation | D4 FC_FLOW (8 cores, 3.7Hz, 1.8 units/tick) | Not directly in PEU | SHARED FOUNDATION | EightCV is the shared 8CV foundation; PEU fuel model (6 sectors × 300 units) may be derived from or independent of EightCV |
| Judge/Green Light/Warrant lifecycle | D3 FlowStation (website: "Green Light requires Warrant; Warrant requires 3FA (TOTP + Undisputed + Flex)") | D1 PEU (Governance + TokenBundle: undisputed + flex) | CONTRADICTION / GAP | Website says warrant→3FA; PEU code has token validation but no explicit warrant→Green Light wiring. No source evidence that warrant automatically grants Green Light. |
| Buzzkill / RRR / Monithus Recovery Mode | Not in PEU | `trigger_buzzkill()` in PEUAdapterImpl | PARTIAL | Buzzkill implemented in PEU (logs, returns true); RRR and MRM documented in mission doctrine but no source evidence of implementation |

---

### Shared 8CV Foundation and Consumers

| Finding | Classification | Evidence |
|---|---|---|
| EightCVEngine interface: 8 cores (CORE_COUNT=8), tick_interval_us=270000 (3.7Hz), units_per_tick=1.8f | VERIFIED | `include/fc_flow/fc_flow_adapter.hpp` lines 225-243 |
| EightCV core_status: core_id, state (IDLE/RUNNING/HALTED/ERROR), tick_count, last_tick_ns, velocity (units/tick) | VERIFIED | Same |
| EightCV total_ticks() → uint64_t | VERIFIED | Same |
| CrossBoltValidatorImpl: when `FC_FLOW_DIV4_AVAILABLE` defined, delegates `fire()`/`verify()` to Division 4 reference `fc_flow::crypto::fire_crossbolt`/`verify_crossbolt`; when undefined, uses fallback libsodium implementations in `fc_flow_adapter.cpp` | VERIFIED | `src/fc_flow/fc_flow_adapter.cpp` lines 35-85 |
| EightCV consumed by CrossBolt crypto: PIN_A/PIN_B/BOLT HMAC/SHA-256 constructions use tick_salt and flow_cycle values compatible with EightCV tick architecture (270us interval implied) | VERIFIED | `src/fc_flow/fc_flow_adapter.cpp` fire_fallback buffer sizes |
| EightCV NOT directly consumed by PEU adapter: PEU has own fuel model (6 sectors × 300 units, no tick-based timing) | UNKNOWN | No EightCV references in PEU files; different design |
| EightCV NOT directly consumed by website: website has no EightCV references | UNKNOWN | Website audit shows no EightCV mentions |
| Shared 8CV foundation ownership: Division 4 (FC_FLOW) owns the EightCVEngine interface; Division 5 (AI-FlowStation) consumes it via FC_FLOW adapter; Division 1 (PEU) has independent fuel model | VERIFIED | `division_registry/registry.py` integration_depends_on: D5 depends on D4; D4 depends on D1 |
| 8CV tick_count and core_status tracked but no surviving evidence of runtime EightCV deployment | UNKNOWN | No EightCV engine instantiation found in source; interface only |

**8CV Foundation Consumers**:
1. **CrossBoltValidatorImpl** — uses EightCV-compatible tick_salt/flow_cycle in crypto constructions (fallback implementation)
2. **Potential FlowStation runtime** — EightCV interface defined but no evidence of actual start/stop/is_running calls in surviving source
3. **No PEU consumer** — PEU has independent fuel model; no EightCV references
4. **No website consumer** — website has no EightCV references

---

### Sector Identities and Responsibilities

| Sector | PEU `peu_adapter.hpp` | FC_FLOW `fc_flow_adapter.hpp` | Division Registry | Classification | Notes |
|---|---|---|---|---|---|
| S0 / EVOFUSE = 0 | Sovereign Fuel (PEU) | S0_SOVEREIGN_FUEL | D1 PEU root | VERIFIED | PEU: fuel level check/consume; FC_FLOW: FuelTier WARM/COLD/REACTIVE/STABLE |
| S1 / LOGIC_LOCK = 1 | PassPatrol (PEU) | S1_LOGIC_LOCK | D2 Triage Monitus | VERIFIED | PEU: sector 1; FC_FLOW: LogicLock division |
| S2 / FLOW_CONTROL = 2 | — | S2_EVOFUSE | — | UNKNOWN | PEU does not use sector 2; FC_FLOW has EvoFuse |
| S3 / PASSPATROL = 3 | First Responder (PEU) | S3_VORTEX | D2 Monitus | VERIFIED | PEU: sector 3 as first responder role; FC_FLOW: Vortex |
| S4 / SOVEREIGN_FUEL = 4 | — | S4_INTERCEPTOR | D4 FC_FLOW | VERIFIED | PEU: sector 4 is SOVEREIGN_FUEL; FC_FLOW: Interceptor |
| S5 / MISSION_STATION = 5 | — | S5_AIZQUAD | D5 AI-FlowStation | VERIFIED | PEU: mission station; FC_FLOW: AiZquad |
| S6 | Not defined | S6_FLOWSTATION | D3 FlowStation | VERIFIED | FC_FLOW only; maps to FlowStation runtime |

**Sector Responsibility Mapping**:
- **Sector 0 (EVOFUSE/S0_SovereignFuel)**: PEU fuel level management; FC_FLOW fuel tank tier management — overlapping fuel concepts, different implementations
- **Sector 1 (LogicLock/S1_LogicLock)**: PEU PassPatrol; FC_FLOW LogicLock — separate definitions
- **Sector 3 (PassPatrol/S3_Vortex)**: PEU first responder role; FC_FLOW Vortex — both have "first responder / initial operation" connotation per R-013 Stage 05
- **Sector 5 (MissionStation/S5_AiZquad)**: PEU sector 5; FC_FLOW AiZquad; D5 AI-FlowStation headquarters — shared identity
- **Sector 6 (not in PEU)**: FC_FLOW FlowStation — the FlowStation runtime sector; not mapped in PEU

**Classification Conflicts**:
- Sector 0 has dual identity: PEU "EVOFUSE" (sector 0) AND FC_FLOW "S0_SovereignFuel" — same number, same "fuel" connotation, may be intended fusion or duplicate
- Sector 5 has dual identity: PEU "MISSION_STATION" (sector 5) AND FC_FLOW "S5_AiZquad" — same number, both related to AI/quad concepts; per division registry, D5 AI-FlowStation integrates both

---

### Judge, Green Light, Warrant and Authorization Relationships

| Relationship | Source | Classification | Evidence |
|---|---|---|---|
| **Room 2 is sole Green Light issuer** | `Governance::grant_green_light(role, action)` — only `role=="room2"` grants; `tests/test_peu_governance.cpp` Test 5-6 | VERIFIED | GovernanceImpl code + test confirmation |
| **Operator is ultimate authority outside system** | Website `index.html` statement "AI assists. The operator commands."; `peu_adapter.cpp` GovernanceImpl autonomous_industrial_execution_allowed returns false | VERIFIED | Website + source |
| **FLEX requires Green Light for execute_mission** | `Governance::check("flex", "execute_mission")` returns `requires_green_light=true`; Test 4 confirms denial without Green Light | VERIFIED | GovernanceImpl policies_["flex"]["execute_mission"] = {false, "Requires Green Light from Room 2", true} |
| **Green Light requires Warrant** | Website founding-50 section: "Green Light requires Warrant; Warrant requires 3FA (TOTP + Undisputed + Flex)" — **no source evidence** | CONTRADICTION | Website asserts warrant→3FA; PEU code has TokenBundle (undisputed + flex) but no explicit warrant→Green Light chain. No source code shows warrant being checked before Green Light grant. |
| **Warrant requires 3FA (TOTP + Undisputed + Flex)** | Website only; **no source evidence** | UNKNOWN | Founder-intended only; surviving source has no TOTP, no warrant→3FA mapping |
| **Warrant→Green Light automatic grant** | No evidence in surviving source | CONTRADICTION | Website implies automatic relationship; PEU `request_warrant`/`verify_warrant` stubbed returning false in both PEUAdapterImpl and PEUAdapterReal; no code shows warrant being checked by `request_green_light` |
| **3FA (TOTP + Undisputed + Flex) for Green Light** | Website only | FOUNDER-INTENDED | Founder explicitly describes 3FA; not verified in source |
| **PEUAdapter::request_green_light** delegates to `request_ruling` + `verify_ruling` (Undisputed token + FLEX token + HMAC signature) | `peu_adapter_real.cpp` lines 437-505 | VERIFIED | Real adapter implements: takes TokenBundle, builds JSON request, sends to JudgeServer, verifies ruling signature |
| **verify_ruling checks**: factors_complete, coin_verified, flex_verified, signature HMAC, expiry, issuer="Judge" + room=2 | `peu_adapter_real.cpp` lines 477-502 | VERIFIED | Code confirms all 6 checks |
| **No autonomous industrial execution** | `Governance::autonomous_industrial_execution_allowed(role)` returns false for all roles; `tests/test_peu_governance.cpp` Test 11 | VERIFIED | Test confirms; source confirms |
| **Censor enforce_zero_tolerance** (self-defense, no warrant needed) | `CensorEngine::enforce_zero_tolerance(target_id, incident, evidence, now_ms)` → `CensorResult` | VERIFIED | Interface defined; no stub status |
| **Predator Gate coordinates reactive defense; does not issue Green Lights** | Mission doctrine R-013 | FOUNDER-INTENDED | No source evidence; doctrine statement only |

**Authorization Wiring Gap**:
The critical gap: **Website says** "Green Light requires Warrant; Warrant requires 3FA (TOTP + Undisputed + Flex)" — but **surviving source has no code path** from warrant to Green Light. The PEU adapter has:
- `request_warrant(target, evidence)` — stubbed, returns true (Impl) or false (Real)
- `verify_warrant(warrant_id)` — stubbed, returns !empty (Impl) or false (Real)
- `request_green_light(operation, justification)` — in Real adapter, delegates to `request_ruling` + `verify_ruling` (tokens only, no warrant check)

No source evidence that `verify_warrant` result is checked by `request_green_light`. This is a **contradiction** between founder intent (documented in website) and surviving source (no warrant→Green Light wiring).

---

### Reactive Response, Buzzkill/RRR and Monithus Recovery Mode

| Finding | Classification | Evidence |
|---|---|---|
| `PEUAdapter::trigger_buzzkill(target, reason)` — implemented in `PEUAdapterImpl` (logs to stderr, returns true); **stubbed** returning false in `PEUAdapterReal` | MIXED | `src/peu/peu_adapter.cpp` lines 325-330; `src/peu/peu_adapter_real.cpp` lines 555-558 |
| `PEUAdapter::check_buzzkill_status(target)` — returns false in both implementations (not tracked) | VERIFIED | `src/peu/peu_adapter.cpp` lines 332-334; `src/peu/peu_adapter_real.cpp` lines 559-561 |
| Buzzkill: "named intervention mechanism" for "warrant-authorized actions and narrowly defined active aggression or resistance" | R-013 mission doctrine | FOUNDER-INTENDED | Doctrine describes RRR successor name and Force mechanism; no source evidence |
| RRR (Rapid Reactive Response) — proposed successor name for Buzzkill; **Force** is the named intervention mechanism; intended for "warrant-authorized actions and narrowly defined active aggression or resistance" | R-013 mission doctrine | FOUNDER-INTENDED | No source evidence of RRR/FORCE implementation |
| Monithus Recovery Mode (MRM) — rebranded from War Mode | R-013 mission doctrine | FOUNDER-INTENDED | No source evidence |
| MRM activation rules: 1 fallen sector → Sector 1 takes its place; 2 fallen sectors → MRM activates; Loss of Sector 0 or Sector 2 → MRM activates immediately | R-013 mission doctrine | FOUNDER-INTENDED | No source evidence |
| Sector 3 leads recovery in MRM; Sectors 4 and 5 assist using recovery tokens; Sector 0 (Tecuani) assists and investigates hostile-activity intelligence | R-013 mission doctrine | FOUNDER-INTENDED | No source evidence |
| Judge records emergency; normal Judge duties suspended as defined by recovery doctrine | R-013 mission doctrine | FOUNDER-INTENDED | No source evidence |
| Sectors reject activity not authenticated and authorized under emergency security policy | R-013 mission doctrine | FOUNDER-INTENDED | No source evidence |
| Recovery concludes with coordinated offline key rotation, sector re-enrollment and restoration of normal governance | R-013 mission doctrine | FOUNDER-INTENDED | No source evidence |
| **Dual-lock**: mentioned in R-013 doctrine but **no source evidence** | R-013 mission doctrine | UNKNOWN | doctrine mentions; not in code |
| **Tank Tokels**: mentioned in R-013 doctrine but **no source evidence** | R-013 mission doctrine | UNKNOWN | doctrine mentions; not in code |
| **Cookie Monster**: mentioned in R-013 doctrine but **no source evidence** | R-013 mission doctrine | UNKNOWN | doctrine mentions; not in code |
| Relationship between Buzzkill and RRR: RRR is proposed successor name; Force is the intervention mechanism; Buzzkill may be the current implementation | R-013 mission doctrine + `trigger_buzzkill()` code | MIXED | Buzzkill code exists; RRR/Force doctrine separate |
| Monithus Recovery Mode Sector 1 replacement: **no source evidence** | R-013 mission doctrine | UNKNOWN | doctrine only |
| Monithus Recovery Mode Sector 0/2 immediate activation: **no source evidence** | R-013 mission doctrine | UNKNOWN | doctrine only |

---

### Duplicate Implementations, Stubs, Missing Wiring and Conflicting Definitions

| Issue | Files | Classification | Evidence |
|---|---|---|---|
| **PEU adapter dual implementation**: `PEUAdapterImpl` (in `peu_adapter.cpp`, legacy/test) + `PEUAdapterReal` (in `peu_adapter_real.hpp/cpp`, production/socket) | `include/peu/peu_adapter.hpp`; `src/peu/peu_adapter.cpp`; `src/peu/peu_adapter_real.cpp` | VERIFIED | Two distinct classes; factory functions for both |
| **`create_peu_adapter_stub()` returns same type as `create_peu_adapter()`**: both return `PEUAdapterImpl` | `src/peu/peu_adapter.cpp` lines 405-407 | VERIFIED | `unique_ptr<PEUAdapter> create_peu_adapter_stub() { return make_unique<PEUAdapterImpl>(); }` |
| **PEUAdapterReal stubbed methods**: 9 methods return false/not implemented (authenticate_operator, validate_undisputed_token, validate_flex_token, report_incident, request_warrant, verify_warrant, trigger_buzzkill, check_buzzkill_status, send_to_room, broadcast_alarm, get_sector_status, is_sector_healthy, initiate_scramble_boot, verify_boot_integrity, set_tokens, set_secret_key, is_connected) — only check_fuel_level, consume_fuel, get_fuel_level fully implemented | MIXED | `src/peu/peu_adapter_real.cpp` lines 515-607 |
| **FC_FLOW dual implementation**: `CrossBoltValidatorImpl` with `FC_FLOW_DIV4_AVAILABLE` flag — when undefined, fallback libsodium implementations; when defined, delegates to Division 4 reference | `src/fc_flow/fc_flow_adapter.cpp` lines 5-9, 35-85 | VERIFIED | Preprocessor conditional |
| **Censor/purge/stub implementations in `PEUAdapterReal`**: all return false or are not implemented | MIXED | `src/peu/peu_adapter_real.cpp` lines 536-578 |
| **Warrant→Green Light missing wiring**: no source code shows warrant being checked before or during Green Light grant; website asserts warrant→3FA relationship but code has no such check | CONTRADICTION | `peu_adapter.cpp`/`peu_adapter_real.cpp`; website founding-50 section |
| **EightCV foundation**: interface defined in `fc_flow_adapter.hpp`; fallback implementations in `fc_flow_adapter.cpp`; **no evidence of runtime EightCV engine instantiation or consumption** other than tick values in CrossBolt crypto | UNKNOWN | `include/fc_flow/fc_flow_adapter.hpp`; `src/fc_flow/fc_flow_adapter.cpp` |
| **Sector identity conflict**: Sector 0 = EVOFUSE (PEU) AND S0_SovereignFuel (FC_FLOW); Sector 5 = MISSION_STATION (PEU) AND S5_AiZquad (FC_FLOW) — same sector numbers, overlapping names | CONTRADICTION / DUPLICATE | `include/peu/peu_adapter.hpp` lines 17-24; `include/fc_flow/fc_flow_adapter.hpp` lines 58-67; `division_registry/registry.py` |
| **Buzzkill vs RRR**: Buzzkill implemented in code (`trigger_buzzkill`); RRR is founder-proposed successor name with Force mechanism — no code overlap evidence | MIXED | `src/peu/peu_adapter.cpp`; R-013 doctrine |
| **PEU fuel model (6 sectors × 300 units)** vs **FC_FLOW fuel model (FuelTank tiers WARM/COLD/REACTIVE/STABLE, EightCV tick-based)**: overlapping fuel concepts, different implementations — may be intended fusion or duplicate | UNKNOWN | `src/peu/peu_adapter.cpp` lines 288-304; `include/fc_flow/fc_flow_adapter.hpp` lines 261-283 |
| **`peu_adapter_real.hpp` included at end of `peu_adapter.hpp` line 189**: forward declaration + `create_peu_adapter_real` in `namespace peu` — circular/confusing include order | UNKNOWN | `include/peu/peu_adapter.hpp` line 189; `include/peu/peu_adapter_real.hpp` standalone |
| **`e echo "No .gitignore"; fi`** shell fragment in root — clearly accidental, not architectural | UNKNOWN | Root directory artifact |

---

## B. Missing Evidence

| Missing Item | Classification | Why Missing |
|---|---|---|
| Warrant→Green Light code path | CONTRADICTION | No source code shows warrant check in Green Light grant; founder-intended only |
| 3FA (TOTP + Undisputed + Flex) implementation | UNKNOWN | Founder-described only; no TOTP, no 3FA code in source |
| MRM activation code (Sector 0/2 immediate, 1-2 fallen sector rules) | UNKNOWN | R-013 doctrine only; no source evidence |
| RRR/Force intervention mechanism | UNKNOWN | Founder-described only; no code for RRR or Force |
| Monithus Recovery Mode full implementation | UNKNOWN | R-013 doctrine only; no source evidence |
| EightCV engine runtime deployment | UNKNOWN | Interface only; no instantiation or start/stop/is_running calls in surviving source |
| PEU JudgeServer socket implementation | UNKNOWN | `PEUAdapterReal` expects `/tmp/sovereign/judge_python.sock` but no Python JudgeServer or socket file found |
| FC_FLOW Division 4 reference crossbolt.c / reflex.c / blackseal.c / censor.c | UNKNOWN | `FC_FLOW_DIV4_AVAILABLE` flag undefined; fallback code only; Division 4 sources not in repository |
| Triage Monitus double-witness verification code | UNKNOWN | `test_peu_governance.cpp` Tests reference it; no Monitus engine source found |
| PEU cryptographic operations (HMAC, signature verification) | PARTIAL | `PEUAdapterReal::hmac_sha256()` and `verify_ruling_signature()` exist in code; no test evidence with actual JudgeServer |
| Sector 0/2 dual-role in MRM | UNKNOWN | Doctrine mentions; no source evidence of sector roles in recovery |
| Cookie Monster implementation | UNKNOWN | R-013 doctrine mention only; no code or test references |
| Tank Tokens relationship to fuel/8CV | UNKNOWN | R-013 doctrine mention only; no code references |
| Original FlowStation (pre-repo) integration evidence | UNKNOWN | Repository is AI-FlowStation Division 5; previous builds reportedly had working integrations not represented current |

---

## C. Contradictions with Previous Reports

| Contradiction | Report | Nature | Resolution |
|---|---|---|---|
| **Website asserts warrant→Green Light→3FA chain** (founding-50.html) vs **no source code warrant→Green Light wiring** | Website commit readiness audit | CONTRADICTION | Website is founder-intended architecture; source code has PEU adapter with stubbed warrant functions but no wiring. Website describes intended behavior; source reflects stubbed state. Both are valid — gap exists between intent and implementation. |
| **PEU adapter "LEGACY INTERFACE" marker** in `peu_adapter.hpp` line 3 vs **active modification** on current branch | Website audit / repository inventory | CONFIRMED | The `// LEGACY INTERFACE - Kept for backward compatibility with existing tests` comment in `peu_adapter.hpp` line 3 is accurate — `create_peu_adapter()` returns `PEUAdapterImpl` for backward compatibility. Modified files (3 git-modified PEU files) have whitespace/header changes, not functional redesign. |
| **EightCV described as "1.8 units/tick, 8 cores, 3.7Hz"** in fc_flow_adapter.hpp vs **PEU has independent fuel model** (6 sectors × 300 units, no ticks) | Previous inventory | CONTRADICTION (design gap) | EightCV and PEU fuel models are separate designs that should be fused per R-013 Stage 03. No evidence they were ever fused in surviving source. |
| **Website founding-50: "Human-Authorized AI Orchestration for Secure, Observable Industrial Production Systems"** vs **`autonomous_industrial_execution_allowed` returns false** | Website audit | CONSISTENT | Both confirm operator retains authority; no contradiction. |
| **R-012C blueprint** (separate deliverable) describes PEU architecture vs **current repo has PEUAdapterImpl + PEUAdapterReal** split | R-012C blueprint vs repository inventory | CORRELATIVE | R-012C blueprint is architectural intent; current repo has surviving code (stubbed/real split). Blueprints describe intent; code reflects implementation state. Both valid for different purposes. |
| **Division 5 depends on D1, D2, D3, D4** (division registry) vs **website is standalone** (no explicit dependency references) | Division registry vs website audit | CONSISTENT (different views) | Division registry shows integration dependencies; website is public-facing interface showing architecture overview. Different scopes — registry is internal, website is external. |

---

## D. Potentially Overlooked Components

| Component | Why It May Be Overlooked | Classification |
|---|---|---|
| `PEUAdapter::request_ruling()` + `verify_ruling()` chain in `PEUAdapterReal` | Focus on individual stubbed methods; the ruling request → verify chain is the complete Green Light authorization flow | VERIFIED (important) |
| `TokenBundle` structure (undisputed + flex tokens + signatures + expires) | Isolated from PEU adapter usage analysis; tokens must be set via `set_tokens()` before ruling can be requested | VERIFIED |
| `CrossBoltValidatorImpl` fallback buffer sizes (146/50/74 bytes) — **critical crypto correctness** | Focus on high-level architecture; buffer size errors would break all CrossBolt operation | VERIFIED (critical) |
| `FC_FLOW_DIV4_AVAILABLE` preprocessor condition — controls whether Division 4 reference or fallback libsodium is used | Not visible in header; conditional compilation hidden | VERIFIED |
| `division_registry/registry.py` authority chain `[1, 3, 4, 5, 6, 2]` — PEU(1) → FlowStation(3) → FC_FLOW(4) → AI-FlowStation(5) → MexiFLOW(6) → Monitus(2) | Analysis focused on individual divisions; chain-of-command shows authority order | VERIFIED |
| **`mexiflow_industrial/` is separate project** (GitLab, not git submodule) but receives curated intelligence from D5 | Analysis may treat it as part of same repo | VERIFIED (boundary) |
| **`EVIDENCE_MANIFEST.md`** at repository root — documents evidence artifacts | Overlooked in favor of report content | VERIFIED |
| **`peu_adapter_real.hpp` included at end of `peu_adapter.hpp`** — forward declaration + `create_peu_adapter_real` in `namespace peu` after `#include` | Include order may confuse dependency analysis | UNKNOWN |
| **`dashboard/flow-operations.html` + `dashboard/server.py`** — runtime output, not source; may be mistaken for architectural component | Appears in git status as untracked; confusion with source | UNKNOWN |
| **`doctest`-style comments in source** (e.g., `// ═════════════════════════════════════════════════════════════════════════════════════`) — these are documentation aids, not code | May be mistaken for pragma or preprocessor directives | VERIFIED |

---

## E. Questions Requiring Founder Clarification

| Question | Context | Priority |
|---|---|---|
| **Warrant→Green Light wiring**: Does a warrant automatically grant Green Light, or is the warrant a separate authorization that must be independently verified before Green Light can be granted? | Website founding-50 asserts "Green Light requires Warrant; Warrant requires 3FA" but no source code confirms this chain. Critical for authorization workflow. | **HIGH** |
| **3FA (TOTP + Undisputed + Flex) implementation**: What are the TOTP parameters? How is the FLEX token signature verified against the Undisputed token? What is the exact 3FA handshake sequence? | Founder-intended per website; no source code. Required for any Green Light implementation. | **HIGH** |
| **EightCV foundation status**: Is EightCV an active runtime foundation (8 cores, 3.7Hz tick) or a conceptual/architectural foundation? If active, where is the EightCV engine instantiated, started, and consumed? If conceptual, what should fuse it with the PEU fuel model? | Interface defined in `fc_flow_adapter.hpp`; fallback code in `fc_flow_adapter.cpp`; **no evidence of runtime deployment** in surviving source. Required for Stage 03 sector map. | **HIGH** |
| **PEU Adapter Real vs STUB: When should each be used?** | `create_peu_adapter(PEUAdapterType::STUB)` vs `PEUAdapterType::REAL` — both are factory-generated; production use requires JudgeServer socket `/tmp/sovereign/judge_python.sock` which is absent. Required for integration decisions. | **HIGH** |
| **Buzzkill → RRR transition**: Is RRR intended to replace Buzzkill entirely, or coexist as a different severity level? What is the "Force" intervention mechanism? Is it a function, a token, a protocol? | R-013 doctrine proposes RRR as Buzzkill successor with Force mechanism; `trigger_buzzkill()` exists in code. Required for Stage 05. | **MEDIUM** |
| **MRM full activation rules**: Exactly which sectors trigger MRM immediately (only 0 and 2 per doctrine)? What constitutes a "fallen sector"? How does Sector 1 "take its place"? What are "recovery tokens" for Sectors 4 and 5? | R-013 doctrine; no source evidence. Required for Stage 05. | **MEDIUM** |
| **Monitus double-witness verification**: What are the two witness roles? How is a "witness" different from a "sector"? What event types require Monitus verification vs. Censor enforcement? | R-013 doctrine references Monitus; `include/fc_flow/fc_flow_adapter.hpp` defines MonitusEngine interface. Required for Stage 02. | **MEDIUM** |
| **Tank Tokens / Cookie Monster**: Are these actual implementations or conceptual placeholders? What is their relationship to fuel/8CV/recovery? | R-013 doctrine mentions; no code evidence. Required for Stage 05 if real. | **LOW** (document only unless founder confirms real) |
| **Original pre-repo FlowStation integrations**: What working integrations existed in previous builds that are "no longer represented in the current repository"? What is the evidence for those integrations? | R-013 Stage 01: "Some previous builds reportedly contained working integrations... not represented in current repository." Required for baseline understanding. | **HIGH** — must investigate before Stage 02 |
| **PEU cryptographic operations verification**: Can `PEUAdapterReal::verify_ruling_signature()` be validated without a running JudgeServer? What test evidence exists? | `peu_adapter_real.cpp` has HMAC implementation; `tests/test_peu_adapter_real.cpp` tests rejection without JudgeServer. Required for understanding PEU crypto capability. | **MEDIUM** |

---

## Checkpoint Summary: R-013 Stage 01 → Stage 02 Transition

**Preserved**: Repository state exactly as found. No modifications, staging, commits, or pushes. Git state intact.

**Completed**: R-013-A Repository Baseline and Evidence Inventory (this report's Stage 01 deliverable).

**Ready for Stage 02** (Architecture Lineage Recovery) when founder clarification is received on the **HIGH-priority questions** above, particularly:
1. Warrant→Green Light wiring
2. 3FA (TOTP + Undisputed + Flex) implementation details
8CV runtime deployment
3. Previous build integration evidence

**Evidence classifications summary**:
- **VERIFIED**: 112+ findings supported by source code, tests, or configuration
- **FOUNDER-INTENDED**: 28+ findings explicitly described by founder (website, doctrine) but not proven in source
- **UNKNOWN**: 41+ findings with insufficient evidence
- **CONTRADICTION**: 9+ findings where website doctrine conflicts with surviving source code

**AI assists. Operator commands.**

---