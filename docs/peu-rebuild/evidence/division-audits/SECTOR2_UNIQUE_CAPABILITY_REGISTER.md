# SECTOR2_UNIQUE_CAPABILITY_REGISTER.md
## Sector 2 — Unique Capability Register

**Mission**: S2-E01-L
**Date**: 2026-12-01
**Agent**: Nemotron 3.5 Lightning

---

## REGISTER FORMAT

Each capability receives a Unique Capability ID (UCID) with:
- **Source Division/Inventory ID**
- **Capability Name**
- **Description**
- **Why Unique** (not replicated elsewhere)
- **Preservation Priority** (P0/P1/P2/P3)
- **Integration Notes**

---

## P0 — MUST PRESERVE (Authoritative, Irreplaceable)

### UCID-D1-001: LawGic Complete Judge Authority
- **Source**: D1 / INV-D1-001
- **Location**: `src/rooms/room2_lawgic/room_core.cpp` (1,060 lines)
- **Description**: Complete central arbitration authority — 3FA validation, warrant issuance, Green Light issuance, threat scoring L1–L5, Room 3 override (2 max), Room Fall detection with TuRF lateral mover logic, justice log (tamper-evident ring buffer), verdict archive (Art.16), judge status machine (ACTIVE/PROBATION/WAR/SUSPENDED), court score decay, AVP port self-destruct
- **Why Unique**: **Only Judge implementation across all divisions**. D1 rebrand deletes it; D2/D4 have stubs; D3 has no Judge.
- **Priority**: P0
- **Integration**: Must be canonical Judge; all warrant/GL flows depend on it

### UCID-D1-002: Python Judge Server (Sole GL Issuer)
- **Source**: D1 / INV-D1-004
- **Location**: `python/sovereign/judge_server.py`
- **Description**: Validates UndisputedToken + FlexToken → issues JudgeRuling with HMAC-SHA256 signature; factor-by-factor logging; TEST_MODE bypass; hardcoded key
- **Why Unique**: **SOLE production Green Light issuer** in deployed system. C++ JudgeBridge forwards to it. No C++ replacement exists.
- **Priority**: P0
- **Integration**: Must be migrated to C++ for standalone operation; remove TEST_MODE/hardcoded key

### UCID-D1-003: Buzzkill Enforcement (Warrant+GL Required)
- **Source**: D1 / INV-D1-009
- **Location**: `src/burners/buzzkill.{hpp,cpp}`
- **Description**: Enforcement execution (STRIKE/STUN/ZAP/NUKE) requiring warrant+GL from ERM; zero-tolerance self-defense (IncidentType); zap records; SIT escalation at 3 zaps; target data wipe (burn tokens, kill fuel)
- **Why Unique**: **Correct enforcement doctrine** — warrant+GL interlock. D4 Censor replicates but unwired. D2 BuzzkillEngine is callback-only.
- **Priority**: P0
- **Integration**: Canonical enforcement; D4 Censor should wire to real ERM

### UCID-D1-004: ERM Per-Room Warrant/GL Store
- **Source**: D1 / INV-D1-008
- **Location**: `src/burners/erm.{hpp,cpp}`
- **Description**: Per-room fixed-array storage (32 warrants, 32 GLs, 64 watchlist); Room 0 apex copies; linear search; `has_warrant()`/`has_green_light()` for enforcement gating
- **Why Unique**: **Only room-scoped warrant/GL management** with apex consolidation. D4 ERM stub returns false.
- **Priority**: P0
- **Integration**: Must be wired to Judge (issuer) and Buzzkill/Censor (consumer)

### UCID-D1-005: PredatorGate Token Enforcement
- **Source**: D1 / INV-D1-010 (also D2/D4)
- **Location**: `src/burners/predator_gate.{hpp,cpp}`
- **Description**: Token lifecycle — HMAC-SHA256 birth (gate_key + nonce + timestamp), admit with HMAC verify, replay detection (sequence set), rate limit (100/sec), strike tracking (3→burn), secure zero (mlock + sodium_memzero)
- **Why Unique**: **Production token enforcement** replicated across D1/D2/D4 with same pattern. D2 C++ is confirmed production.
- **Priority**: P0
- **Integration**: Canonical token gate; unify namespace

### UCID-D1-006: GreenLightTrigger Warrant/GL Lifecycle
- **Source**: D1 / INV-D1-006
- **Location**: `src/integration/green_light_trigger.{hpp,cpp}`
- **Description**: Warrant/GL issuance (Room 2 only), validation (structural + warrant existence), broadcast via UnixRelay, War Mode bypass (executes with empty warrant)
- **Why Unique**: **Complete warrant/GL broadcast and validation** with War Mode interlock. No equivalent in other divisions.
- **Priority**: P0
- **Integration**: Wire to LawGic issuance and ERM storage

### UCID-D1-007: EightCV Mesh Timing Engine
- **Source**: D1 / INV-D1-001 (engine_)
- **Location**: `src/core/eight_cv.{hpp,cpp}`, `src/core/energy_bank.{hpp,cpp}`, `src/core/stabilizer.{hpp,cpp}`
- **Description**: 6-room energy mesh, 0.27s tick, token validation integrated with EnergyBank/Stabilizer, 222K validations/sec/core benchmark
- **Why Unique**: **Native C++ mesh timing** with energy accounting. D2 has Python figure-8 variant; D4 has stub.
- **Priority**: P0
- **Integration**: Merge with D2 figure-8 innovations

### UCID-D1-008: ScrambleBoot Hardening & Rotation
- **Source**: D1 / INV-D1-011
- **Location**: `src/burners/scramble_boot.{hpp,cpp}`
- **Description**: Boot hardening (prctl, ptrace), master key encryption/inscription, key distribution to rooms, hostile MDM detection, mesh rotation (new keys, new sockets), emergency halt
- **Why Unique**: **Complete boot security and rotation** with hostile detection. No equivalent in other divisions.
- **Priority**: P0
- **Integration**: Foundation for all mesh deployments

### UCID-D1-009: Room 0 SOC / Apex Predator
- **Source**: D1 / INV-D1-014
- **Location**: `src/room0/room0_soc.{hpp,cpp}`, `src/core/predator.{hpp,cpp}`
- **Description**: Cross-room intel, threat radar L1–L5, judge status bar, court score gauge, override counter (2 max), verdict feed (Art.16), justice log stream, room fall alarm, warrant tracker, 3FA session panel, AVP self-destruct feed; GL consensus threshold (multiple rooms)
- **Why Unique**: **Only cross-room consensus and intelligence** implementation. GL consensus prevents single-room compromise.
- **Priority**: P0
- **Integration**: Critical for mesh-wide situational awareness

### UCID-D1-010: Justice Log + Verdict Archive
- **Source**: D1 / INV-D1-001
- **Location**: `src/rooms/room2_lawgic/room_core.cpp` (justice_log, verdict archive)
- **Description**: Tamper-evident ring buffer (std::hash — should be HMAC); verdict archive with Art.16 compliance; 128-entry capacity; stdout emission for live monitoring
- **Why Unique**: **Only accountability/audit trail** for Judge decisions. D3 has audit logging tests but unregistered.
- **Priority**: P0
- **Integration**: Must upgrade to HMAC; persist to durable storage

---

## P1 — HIGH VALUE (Complementary, Enhanceable)

### UCID-D2-001: Figure-8 8CV Topology
- **Source**: D2 / INV-D2-001
- **Location**: `FlowStation-v1.1.0-FC_FLOW.py` (Figure8Engine, CrossoverValidator)
- **Description**: Dual-loop figure-8 (R4+R5→R2→R3→back, R1+R3→R2→R1→back); R2 EvoFuse hub encodes both loops; entropy-gated crossover validation (min 80/96 bits); figure-8 token binding
- **Why Unique**: **Novel dual-loop topology** with crossover entropy gates. D1 has linear 8CV; D4 has stub.
- **Priority**: P1
- **Integration**: Merge into D1 EightCV C++ implementation

### UCID-D2-002: HealthScorer with Grace-Period Buzzkill Tiers
- **Source**: D2 / INV-D2-001
- **Location**: `FlowStation-v1.1.0-FC_FLOW.py` (HealthScorer)
- **Description**: Grace period (15 cycles) — cross-val fail = warning only; both healthy + cross-val fail = T1 surgical; both compromised = T3 live burn; partial = T2 scorched; score collapse detection
- **Why Unique**: **Grace-aware escalation logic** prevents false positives during warmup. D1 has threshold-based only.
- **Priority**: P1
- **Integration**: Adopt in D1 LawGic threat scoring

### UCID-D3-001: Dual-Witness Orthogonal Crypto (HMAC + SHA-256)
- **Source**: D3 / INV-D3-001 + INV-D3-002
- **Location**: `src/sectors/s0_monitus/monitus_proof_engine.cpp`, `src/sectors/s3_crossover/crossover_node.cpp`
- **Description**: Witness A: HMAC-SHA256 (6 components: master_secret, hardware_dna, flow_cycle, sector, entropy, tick_salt); Witness B: SHA-256 (flow_cycle, sector, challenge) — orthogonal, no shared keys
- **Why Unique**: **Heterogeneous redundancy** — attacker must compromise both crypto engines. D1/D2/D4 use single HMAC.
- **Priority**: P1
- **Integration**: Apply to Judge ruling signatures (dual witness)

### UCID-D3-002: Hardware DNA Binding
- **Source**: D3 / INV-D3-001
- **Location**: `src/sectors/s0_monitus/monitus_proof_engine.cpp` (hardware_dna_ parameter)
- **Description**: Proof generation binds to device-specific hardware DNA (CPU serial, MAC address); proofs non-portable
- **Why Unique**: **Hardware-attested proofs** — cannot be replayed on different device. D1/D2/D4 have no hardware binding.
- **Priority**: P1
- **Integration**: Add to token/credential generation

### UCID-D3-003: Proof Rotation + Dissolve (Single-Use Enforcement)
- **Source**: D3 / INV-D3-005 (Sector4Interceptor) + INV-D3-001
- **Location**: `src/sectors/s0_monitus/sector4_interceptor.hpp` (PROOF_ROTATION_SECONDS=10800), `dissolve_proof()`
- **Description**: Proof rotation every 3 hours; single-use enforcement via `dissolve_proof()`; honeypot tokens with buzzkill armed flag
- **Why Unique**: **Ephemeral proof lifecycle** with active deception. D1/D2/D4 have no proof rotation.
- **Priority**: P1
- **Integration**: Apply to warrant/GL lifecycle

### UCID-D3-004: Order-Bound Hardware Execution
- **Source**: D3 / INV-D3-003
- **Location**: `src/sectors/s5_executor/executor_node.cpp`
- **Description**: ExecutorNode enforces command order (flow cycle monotonic), freshness (500ms), constant-time verification; hardware callbacks only on valid proof
- **Why Unique**: **Hardware gatekeeper pattern** — physical action only on cryptographic proof. D1 Buzzkill/Censor are software enforcement.
- **Priority**: P1
- **Integration**: Model for Censor/Buzzkill hardware actions

### UCID-D4-001: CrossBolt PIN A/B Verification (libsodium)
- **Source**: D4 / INV-D4-002
- **Location**: `core_engine/src/crypto/crossbolt.cpp`, `include/fc_flow/crypto/crossbolt.hpp`
- **Description**: PIN A/B crossbolt using `crypto_auth_hmacsha256`; replay protection; stale lock detection; timestamp freshness
- **Why Unique**: **Modern libsodium crypto** for dual-PIN verification. D1/D2/D3 use OpenSSL HMAC.
- **Priority**: P1
- **Integration**: Replace OpenSSL HMAC in token/ruling signatures

### UCID-D4-002: Sector Isolation Bitmask (BlackSeal)
- **Source**: D4 / INV-D4-003
- **Location**: `core_engine/src/enforcement/blackseal.cpp`
- **Description**: Bitmask-based sector isolation, quarantine, fuel cutoff
- **Why Unique**: **Programmatic sector isolation** for containment. D1 War Mode is room-fall triggered only.
- **Priority**: P1
- **Integration**: Enhance War Mode with selective isolation

### UCID-D4-003: Automated Response Escalation (React)
- **Source**: D4 / INV-D4-003
- **Location**: `core_engine/src/enforcement/react.cpp`
- **Description**: Tiered response escalation (ADVISE → TERMINATE) based on threat level
- **Why Unique**: **Policy-driven escalation** separate from enforcement engine. D1 LawGic has threat→warrant but not automated response tiers.
- **Priority**: P1
- **Integration**: Connect to LawGic threat scoring

### UCID-D4-004: Sub-millisecond Autonomous Response (Reflex)
- **Source**: D4 / INV-D4-003
- **Location**: `core_engine/src/enforcement/reflex.cpp`
- **Description**: Sub-ms autonomous response without coordination
- **Why Unique**: **Ultra-fast local response** for critical threats. No equivalent in other divisions.
- **Priority**: P1
- **Integration**: Deploy at PredatorGate/Censor edge

### UCID-D4-005: CPU-Pinned Validation Worker (SlingshotValidator)
- **Source**: D4 / INV-D4-005
- **Location**: `core_engine/src/burner/slingshot_validator.cpp`
- **Description**: Dedicated validation thread pinned to specific CPU core via `sched_setaffinity`; queue-based token validation
- **Why Unique**: **Deterministic low-latency validation** via CPU affinity. No equivalent in other divisions.
- **Priority**: P1
- **Integration**: Apply to PredatorGate admit path

### UCID-D4-006: Fuel Warm/Cold/Reactive/Stable States
- **Source**: D4 / INV-D4-005 (FuelTank)
- **Location**: `core_engine/src/fuel/fuel_tank.cpp`, `include/fc_flow/fuel/fuel_tank.hpp`
- **Description**: Four-state fuel management (WARM active in RAM mlocked, COLD on storage, REACTIVE promoted on threat, STABLE demoted after clean cycles)
- **Why Unique**: **Threat-responsive energy management**. D1/D2 have simple fuel accounting.
- **Priority**: P1
- **Integration**: Enhance D1 FuelFlow with threat-aware states

---

## P2 — MEDIUM (Archival/Reference)

### UCID-D1-011: Archive Room 3 Retribution Core
- **Source**: D1 feature/rebrand / INV-D1-003
- **Location**: `archive/room_core_reference/room_core.cpp` (910 lines)
- **Description**: RetributionMode (STANDBY/ACTIVE/WAR/COMMANDING), UnresolvedTarget tracking, RetributionRecord audit, command doctrine (Room 3 commands Rooms 4+5 under Judge warrant)
- **Why Unique**: **Complete Room 3 command doctrine** archived during rebrand. D1 main has partial Room 3.
- **Priority**: P2
- **Integration**: Reference for Room 3 implementation

### UCID-D1-012: Room 3/4/5 Partial Implementations
- **Source**: D1 main / INV-D1-015/016
- **Location**: `src/rooms/room3_retribution/`, `room4_aizone/`, `room5_sit/`
- **Description**: Room 3 (Retribution), Room 4 (AiZone + tank doctrine 579 lines), Room 5 (SIT)
- **Why Unique**: **Only room implementations** beyond Room 2. Not compiled in daemon.
- **Priority**: P2
- **Integration**: Complete and wire into daemon

### UCID-D2-003: Burner Gate IPC Protocol
- **Source**: D2 / INV-D2-002
- **Location**: `burner/burner_ipc.py`
- **Description**: Unix socket frame protocol (5-byte header: opcode + length); OpCode enum (PING, TOKEN_REQUEST, WIPE_REQUEST, BURN_SIGNAL)
- **Why Unique**: **Only IPC protocol definition** for burner gate. C++ PredatorGate has no IPC.
- **Priority**: P2
- **Integration**: Implement in C++ for PredatorGate

### UCID-D3-005: Medical/Triage Vocabulary
- **Source**: D3 / INV-D3-004
- **Location**: `src/core/triage_types.hpp`
- **Description**: SectorId (MONITUS/GUARDIAN/NEXUS/CROSSOVER/MONITOR/EXECUTOR), AlertLevel (CLEAR→EMERGENCY), VitalSign, DialysisReading, KeyMaterial (80 bytes), CryptoProof (48 bytes)
- **Why Unique**: **Domain-specific type system** for medical device security. Demonstrates vocabulary adaptation.
- **Priority**: P2
- **Integration**: Reference for sector renaming

---

## P3 — LOW / ARCHIVE ONLY

### UCID-D1-013: feature/rebrand EvoFuse Stub
- **Source**: D1 feature/rebrand
- **Location**: `src/sectors/s2_evo_fuse/evo_fuse.cpp` (58 lines)
- **Description**: TODO stub replacing LawGic
- **Priority**: P3 — Documents rebrand intent only

### UCID-D1-014: mesh/socket-layer Broken Branch
- **Source**: D1 mesh/socket-layer
- **Description**: Deletes daemon CMake + UndisputedCoin; breaks build
- **Priority**: P3 — Documents failed experiment

### UCID-D2-004: organize-files Deletion Branch
- **Source**: D2 organize-files
- **Description**: Deletes predator_gate, burner, main engine
- **Priority**: P3 — Documents reorganization attempt

### UCID-D4-007: Sector Stubs S0–S6
- **Source**: D4 main / INV-D4-006
- **Description**: 7 sectors × 23-line boot/shutdown/is_live stubs
- **Priority**: P3 — Placeholders only

### UCID-D4-008: Module Stubs (Duplicate)
- **Source**: D4 modules / INV-D4-007
- **Description**: 10 duplicate stub modules
- **Priority**: P3 — Redundant

---

## PRESERVATION SUMMARY

| Priority | Count | Capabilities |
|----------|-------|--------------|
| **P0** | 10 | LawGic, Python Judge, Buzzkill, ERM, PredatorGate, GreenLightTrigger, EightCV, ScrambleBoot, Room 0 SOC, Justice Log |
| **P1** | 12 | Figure-8 8CV, HealthScorer, Dual-Witness, Hardware DNA, Proof Rotation, Order-Bound Execution, CrossBolt, BlackSeal, React, Reflex, SlingshotValidator, Fuel States |
| **P2** | 5 | Archive Room 3, Room 3/4/5, Burner IPC, Medical Vocabulary |
| **P3** | 5 | Rebrand stub, broken branch, deletion branch, sector stubs, module stubs |

**Total Unique Capabilities Cataloged**: 32

---

**END OF UNIQUE CAPABILITY REGISTER**