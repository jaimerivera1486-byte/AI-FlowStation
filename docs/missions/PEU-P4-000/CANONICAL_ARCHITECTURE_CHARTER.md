# CANONICAL_ARCHITECTURE_CHARTER.md
## PEU-P4-000 — Canonical Architecture Charter

**Mission:** PEU-P4-000 — Reconstruction Preservation & Authority Charter  
**Date:** 2026-12-05  
**Authority:** Founder — Juan Jaime Rivera Zamorano  
**Status:** PROPOSED — Requires Founder Approval

---

## 1. CANONICAL ARCHITECTURE OVERVIEW

This charter establishes the canonical architecture for Sovereign PEU reconstruction, reconciling the two divergent implementations into a unified, authoritative design.

### 1.1 Canonical Architecture: 6-Sector Explicit Model

```
┌─────────────────────────────────────────────────────────────────────────────┐
│                         SOVEREIGN PEU — CANONICAL 6-SECTOR ARCHITECTURE     │
└─────────────────────────────────────────────────────────────────────────────┘

┌─────────────────────────────────────────────────────────────────────────────┐
│  EXECUTABLE: sovereign (All 6 Sectors S0-S5)                              │
│  ─────────────────────────────────────────────────────────────────────────  │
│  ┌──────────────┐  ┌──────────────┐  ┌──────────────┐  ┌──────────────┐   │
│  │    S0        │  │    S1        │  │    S2        │  │    S3        │   │
│  │ Sovereign    │  │ Logic Lock   │  │ LawGic       │  │ Vortex       │   │
│  │ Fuel         │  │ (3FA Gate)   │  │ (Judge)      │  │ (Response)   │   │
│  └──────────────┘  └──────────────┘  └──────────────┘  └──────────────┘   │
│  ┌──────────────┐  ┌──────────────┐                                         │
│  │    S4        │  │    S5        │                                         │
│  │ Interceptor  │  │ AiZQuaD      │                                         │
│  │ (Threat Radar)│ │ (SIT/Honeypot)│                                        │
│  └──────────────┘  └──────────────┘                                         │
│                                                                             │
│  SHARED INFRASTRUCTURE (linked into sovereign):                            │
│  • TokenEngine (HMAC-SHA256 Flex/Undisputed mint/verify)                  │
│  • ERM (Evidence/Risk Mgmt — warrants, GLs, watchlist)                    │
│  • Buzzkill (Enforcement executor — ZAP/STUN/NUKE)                         │
│  • FuelFlow (Energy management)                                            │
│  • GateStats (Hit/miss tracking, critical detection)                       │
│  • PredatorGate (Token validation gate with fuel cost)                     │
│  • ScrambleBoot (Mesh rotation, WAR mode, boot keys)                       │
│  • 8CV Engine (8-core figure-8 flow, 3.7Hz tick scheduler)                │
│  • UnixRelay → MeshSocket (HKDF, AEAD, NonceStore, Transfer Tokens)       │
│  • GreenLightTrigger (Warrant/GL lifecycle, Buzzkill trigger)              │
│  • ERMBridge/JudgeBridge (Python ERM/Judge connectivity)                   │
└─────────────────────────────────────────────────────────────────────────────┘

┌─────────────────────────────────────────────────────────────────────────────┐
│  EXECUTABLE: unleashed (FuelTank + Token Bootstrapper)                    │
│  ─────────────────────────────────────────────────────────────────────────  │
│  • Fuel acquisition for Room 1                                             │
│  • UndisputedCoin delivery to Room 1                                       │
│  • Token bootstrap for mesh                                                │
└─────────────────────────────────────────────────────────────────────────────┘

┌─────────────────────────────────────────────────────────────────────────────┐
│  EXECUTABLE: sovereign_shield (Standalone Auth Validator)                 │
│  ─────────────────────────────────────────────────────────────────────────  │
│  • Standalone 3FA validation                                               │
│  • JudgeBridge integration                                                 │
│  • Independent auth validation for external clients                        │
└─────────────────────────────────────────────────────────────────────────────┘

┌─────────────────────────────────────────────────────────────────────────────┐
│  EXECUTABLE: decoy_adapter (Standalone Decoy/Honeypot)                    │
│  ─────────────────────────────────────────────────────────────────────────  │
│  • Standalone phantom terminal                                             │
│  • Independent Coin Forge                                                  │
│  • Independent Pinch Defense                                               │
└─────────────────────────────────────────────────────────────────────────────┘
```

---

## 2. SECTOR DEFINITIONS & RESPONSIBILITIES

### 2.1 S0 — Sovereign Fuel (Root Authority)

| Attribute | Specification |
|-----------|---------------|
| **Canonical ID** | `AUTH-001` |
| **Proposed Identity** | **Sovereign Fuel** |
| **Legacy Name** | Room 0 / Apex |
| **Source Location** | `src/sectors/s0_sovereign_fuel/` (rebrand) / Daemon entry (main) |
| **Build Target** | Linked in `sovereign` executable |
| **Status** | PROPOSED — Explicit sector in rebrand; implicit in main daemon |

**Responsibilities:**
- Root boot & system coordination (ScrambleBoot master)
- Master secret holder & distributor
- Fuel/energy management & distribution
- Key/token management & rotation
- Sector coordination & mesh orchestration
- Mesh transport coordination (predator/mesh responsibilities)
- Receives all warrant/GL copies for audit
- Commands mesh evolution (Room 0 commands)
- SOC panel interface (rebrand)

**Authority Boundaries:**
- Root boot authority — initiates mesh
- Master secret authority — issues UndisputedCoin
- Sector coordination — does NOT issue warrants/GLs
- Mesh transport owner — does not authorize enforcement

**Dependencies:**
- ScrambleBoot (boot/rotation)
- TokenEngine (key derivation)
- FuelFlow (energy management)
- MeshSocket (transport)

**Build Integration:** Linked in `sovereign` executable; `unleashed` executable for fuel boot

---

### 2.2 S1 — Logic Lock (3FA Authentication Gate)

| Attribute | Specification |
|-----------|---------------|
| **Canonical ID** | `AUTH-002` |
| **Proposed Identity** | **Logic Lock** |
| **Legacy Name** | Room 1 / 3FA-CRT / CypheReignTrigger |
| **Source Location** | `src/sectors/s1_logic_lock/` (rebrand) / `src/rooms/room1_3fa_cert/` (main) |
| **Build Target** | Linked in `sovereign` executable |
| **Status** | **IMPLEMENTED** — Equivalent on main and rebrand |

**Responsibilities:**
- Three-factor authentication collection (TOTP + UndisputedCoin + FlexToken)
- Hardened boot (self-integrity, UID hijack repair, injection scan, FD leak scan)
- TOTP delivery store (XOR pad + HMAC, one-time use, expiry)
- Fuel acquisition from S0 (HMAC auth proof → S0 → UndisputedCoin)
- 7 Daemons: Vital signs, Ghost pulse, Fuel refresh, TOTP purge, Anti-pinch, Security monitor, Network monitor
- LastStand relay coverage for fallen sectors
- Scorched Earth (explicit_bzero on secrets, _exit)
- Anti-pinch tracker (rate limiting)

**Authority Boundaries:**
- Authentication collection ONLY — does not validate/authorize
- Delivers 3FA evidence to S2 (LawGic) for authorization
- No warrant/GL issuance authority
- No enforcement execution

**Dependencies:**
- TokenEngine (FlexToken mint/verify, UndisputedCoin HMAC)
- FuelFlow (energy for auth operations)
- GateStats (hit/miss tracking)
- PredatorGate (token validation gate)
- ScrambleBoot (boot coordination)
- UnixRelay/MeshSocket (transport to S0, S2)

**Build Integration:** Complete implementation on both branches; linked in `sovereign`

---

### 2.3 S2 — LawGic (Sole Green Light Authority)

| Attribute | Specification |
|-----------|---------------|
| **Canonical ID** | `AUTH-003` |
| **Proposed Identity** | **LawGic** (Canonical) — *not* "Evo Fuse" |
| **Legacy Name** | Room 2 / LawGic / 16_LawGic / Judge |
| **Source Location** | `src/sectors/s2_lawgic/` (NEW — restore from main) |
| **Build Target** | Linked in `sovereign` executable |
| **Status** | **CRITICAL RESTORATION REQUIRED** — Rebrand S2 is 58-line stub |

**Responsibilities (Canonical):**
- **Sole Green Light Authority** — Only component that can issue Warrants and Green Lights
- Three-factor validation: TOTP + UndisputedCoin (HMAC) + FlexToken (HMAC)
- Warrant Issuance: `issue_warrant()` — Creates warrant with judge_signature
- Green Light Issuance: `issue_green_light()` — Binds to valid warrant
- Room Fall Handling: `on_room_failed()` → relays to S0
- Judge Override: `process_room3_override()` — Authenticated override
- Justice Logging: HMAC-SHA256 (tamper-evident)
- Room 3 Probation/Command: `on_judge_probation()` → commands S4+S5
- Room 3 Restored: `on_judge_restored()` → stand down S4+S5

**Critical Defects to Fix (from main):**
- 3FA Validation: **Boolean only** → must call `TokenEngine::verify_flex()` + UndisputedCoin HMAC verify
- Green Light Issuance: Only checks `warrant_id.empty()` → must verify warrant signature + GL signature
- Justice Logging: Uses `std::hash` → must use HMAC-SHA256
- Room 3 Override: Only checks `auth_token.empty()` → must verify HMAC
- Judge Bridge: Built but **not wired** in daemon
- ERM Bridge: Built but **not wired** in daemon

**Authority Boundaries:**
- **Sole Green Light Authority** — No other component issues warrants/GLs
- Warrant issuance requires valid 3FA (crypto-verified)
- Green Light issuance requires valid warrant + signature verification
- Judge override requires authenticated token (HMAC)
- Does not execute enforcement — delegates to Buzzkill via GreenLightTrigger

**Dependencies:**
- TokenEngine (FlexToken HMAC verify, UndisputedCoin HMAC verify)
- ERM (warrant/GL storage, watchlist)
- Buzzkill (enforcement executor)
- GreenLightTrigger (GL lifecycle, Buzzkill trigger)
- UnixRelay/MeshSocket (transport)
- ScrambleBoot (boot coordination)
- JudgeBridge/ERMBridge (Python services)

**Build Integration:** Restore from `main` branch Room 2 LawGic (1060 lines) → new `src/sectors/s2_lawgic/`

---

### 2.4 S3 — Vortex (First Responder / Response)

| Attribute | Specification |
|-----------|---------------|
| **Canonical ID** | `AUTH-004` |
| **Proposed Identity** | **Vortex** |
| **Legacy Name** | Room 3 / Retribution Force |
| **Source Location** | `src/sectors/s3_vortex/` (NEW — restore from archive) |
| **Build Target** | Linked in `sovereign` executable |
| **Status** | **CRITICAL RESTORATION REQUIRED** — Rebrand S3 is 23-line stub |

**Responsibilities (Canonical):**
- **First Responder** on token failure — `respond_to_token_failure()`
- Predator hunt (passive scan → active hunt in WAR mode)
- Zap with warrant (`zap_with_warrant()`) — SOFT→ZAP modes
- Zero tolerance zap (`zap_zero_tolerance()`) — ROOM_FALL, ACCOUNT_TAKEOVER
- Unresolved target pipeline: `mark_unresolved()` → `notify_judge()` → `on_judge_deployed()` → `on_target_resolved()`
- Judge probation handling: `on_judge_probation()` → COMMANDING mode → commands S4+S5
- Judge restored: `on_judge_restored()` → stand down S4+S5
- Recovery shards: `hold_shard()` / `contribute_shard()`
- Audit trail: 500-entry ring buffer with mode tracking
- Metrics: tokens_failed, resolved_solo, escalated_to_judge, judge_deployments, commands_issued, zaps_executed, hostiles_dropped
- `command_s4()`, `command_s5()` (COMMANDING mode only)

**Authority Boundaries:**
- First responder ONLY — responds to token failures
- Escalates to S2 (LawGic) for warrants
- Commands S4+S5 ONLY during Judge probation (COMMANDING mode)
- No warrant/GL issuance authority
- No direct enforcement execution (delegates to Buzzkill via GL Trigger)

**Dependencies:**
- TokenEngine, ERM, Buzzkill, PredatorGate, 8CV, UnixRelay/MeshSocket, ScrambleBoot

**Restoration Source:** `feature/rebrand:archive/room_core_reference/room_core.cpp` (910 lines)

---

### 2.5 S4 — Interceptor (Threat Radar / Zone Control)

| Attribute | Specification |
|-----------|---------------|
| **Canonical ID** | `AUTH-005` |
| **Proposed Identity** | **Interceptor** |
| **Legacy Name** | Room 4 / AiZone Control |
| **Source Location** | `src/sectors/s4_interceptor/` (rebrand) / `src/rooms/room4_aizone/` (main) |
| **Build Target** | Linked in `sovereign` executable |
| **Status** | **IMPLEMENTED** — Equivalent on both branches |

**Responsibilities:**
- Threat radar / zone intelligence
- Tank doctrine (armor/protection logic)
- Threat classification & target acquisition
- Escalation to S5 (AiZQuaD)
- Zone interception & containment

**Authority Boundaries:**
- Threat detection & intelligence ONLY
- Escalates to S5 for tactical response
- No warrant/GL issuance
- No direct enforcement execution

**Dependencies:** TokenEngine, ERM, Buzzkill, PredatorGate, 8CV, MeshSocket

**Build Integration:** Equivalent implementations on both branches; linked in `sovereign`

---

### 2.5 S5 — AiZQuaD (Special Intel & Tactics / SIT Doom Squad)

| Attribute | Specification |
|-----------|---------------|
| **Canonical ID** | `AUTH-006` |
| **Proposed Identity** | **AiZQuaD** |
| **Legacy Name** | Room 5 / SIT / Doom Squad |
| **Source Location** | `src/sectors/s5_aizquad/` (rebrand) / `src/rooms/room5_sit/` (main) |
| **Build Target** | Linked in `sovereign` executable |
| **Status** | **IMPLEMENTED** — Equivalent on both branches |

**Responsibilities:**
- **Phantom Terminal** — Honeypot on port 7777 (fake Ubuntu shell)
- **Coin Forge** — Cryptographic token rotation on port 7778 (HMAC-SHA256)
- **Pinch Defense** — Rate limiting: 10 req/3s → BLACKOUT + blacklist + S3 tag
- **S3 BLACKSEAL Tag** — Unix socket to S3 for hard response
- **S2 Intel Feed** — Unix socket to S2 (logs every RAT command)
- **Flex Beacon** — TCP heartbeat to S0 (port 5555)
- **Trip Wire** — 3 hostile commands → disconnect + tag S3
- **Flex Beacon** — Heartbeat to S0 (FUEL hub)

**Authority Boundaries:**
- Intelligence gathering & honeypot ONLY
- Tags S3 for hard response (BLACKSEAL)
- Feeds intelligence to S2 (Judge)
- No warrant/GL issuance
- No direct enforcement execution

**Dependencies:** TokenEngine, ERM, Buzzkill, PredatorGate, 8CV, MeshSocket, UnixRelay

**Build Integration:** Equivalent implementations on both branches; linked in `sovereign`

---

## 3. SHARED INFRASTRUCTURE (Burners)

| Component | Canonical ID | Status | Key Functions |
|-----------|--------------|--------|---------------|
| **TokenEngine** | `CRY-001` | ✅ IMPLEMENTED | `mint_flex()`, `verify_flex()`, `mint_undisputed()` — HMAC-SHA256 |
| **ERM** | `ENF-005` | ✅ IMPLEMENTED | Evidence tracking, warrants, GLs, watchlist, zero-tolerance |
| **Buzzkill** | `ENF-001` | ✅ IMPLEMENTED | `execute()` (ZAP/STUN/NUKE), `execute_zero_tolerance()`, SIT escalation |
| **FuelFlow** | `CRY-003` | ✅ IMPLEMENTED | Energy/fuel management, throttling |
| **GateStats** | `ENF-006` | ✅ IMPLEMENTED | Hit/miss tracking, critical detection |
| **PredatorGate** | `ENF-002` | ✅ IMPLEMENTED | FLEX validation with fuel cost, replay detection |
| **RAMWiper** | `CRY-005` | ✅ IMPLEMENTED | `explicit_bzero` / `OPENSSL_cleanse` |
| **UndisputedCoin** | `CRY-002` | ✅ IMPLEMENTED | 6-component HMAC-SHA256 derivation |
| **ScrambleBoot** | `INF-004` | ✅ IMPLEMENTED | Mesh rotation, WAR mode, boot keys, pointer safety |
| **GreenLightTrigger** | `ENF-004` | ⚠️ NEEDS FIX | Warrant/GL lifecycle, Buzzkill trigger — **NO SIGNATURE VERIFY** |
| **ERMBridge** | `ENF-006` | ❌ NOT WIRED | C++↔Python ERM bridge — built but not wired |
| **JudgeBridge** | `ENF-007` | ❌ NOT WIRED | C++↔Python Judge bridge — built but not wired |
| **UnixRelay** | `INF-001` | ⚠️ NAKED | AF_UNIX transport — **NO AUTH/ENCRYPT/REPLAY** |
| **MeshSocket** | `INF-002` | ❌ NOT INTEGRATED | HKDF, AEAD, NonceStore, Transfer Tokens — in `mesh/socket-layer` branch |
| **ScrambleBoot** | `INF-004` | ✅ IMPLEMENTED | Mesh rotation, WAR mode, boot keys, pointer safety |
| **8CV Engine** | `INF-003` | ⚠️ COUNTER ONLY | Counter only — **NO TICK SCHEDULER** |
| **AV_IN / AV_OUT** | `INF-005` | ❌ MISSING | Empty files (0 bytes) — TuRF missing |

---

## 4. AUTHORITY MODEL (NON-NEGOTIABLE)

```
┌─────────────────────────────────────────────────────────────────────────────┐
│                         SOVEREIGN PEU AUTHORITY HIERARCHY                   │
└─────────────────────────────────────────────────────────────────────────────┘

OPERATOR (Human) ── Ultimate Authority
     │
     ▼
┌─────────────────────────────────────────────────────────────────────────────┐
│ S0 — SOVEREIGN FUEL (Apex)                                                 │
│ • Root boot & system coordination                                           │
│ • Master secret holder                                                      │
│ • ScrambleBoot master                                                       │
│ • Receives all warrant/GL copies                                            │
│ • Commands mesh evolution                                                   │
└─────────────────────────────────────────────────────────────────────────────┘
     │
     ▼
┌─────────────────────────────────────────────────────────────────────────────┐
│ S1 — LOGIC LOCK (3FA Auth Gate)                                            │
│ • Three-factor authentication collection                                    │
│ • TOTP + UndisputedCoin + FlexToken                                        │
│ • Fuel acquisition from S0                                                  │
└─────────────────────────────────────────────────────────────────────────────┘
     │
     ▼
┌─────────────────────────────────────────────────────────────────────────────┐
│ S2 — LAWGIC (Sole Green Light Authority)  ◄─── CANONICAL                  │
│ • Three-factor validation → Warrant + Green Light issuance                 │
│ • Judge/Arbiter — Sole Green Light authorization                           │
│ • Room fall handling & probation                                            │
└─────────────────────────────────────────────────────────────────────────────┘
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
┌─────────────────────────────────────────────────────────────────────────────┐
│ S3 — VORTEX (First Responder)                                              │
│ • Token failure response                                                   │
│ • Unresolved target escalation to Judge                                    │
│ • Judge probation → COMMANDING mode (commands S4+S5)                      │
└─────────────────────────────────────────────────────────────────────────────┘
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

### 4.1 Authority Rules (Immutable)

| Rule | Description | Enforcement |
|-------|-------------|-------------|
| **R1** | Operator retains ultimate authority | Constitutional |
| **R2** | S2 LawGic = Sole Green Light Authority | Architectural (code-enforced) |
| **R3** | UNDISPUTED = Root auth; FLEX = Subordinate | Cryptographic (HMAC hierarchy) |
| **R4** | Coordination components ≠ Authorization authority | Architectural (no code path) |
| **R5** | Transport/SOC/Predator ≠ Bypass authority chain | Architectural (code-enforced) |
| **R6** | No automatic production authorization | Fail-closed design |
| **R7** | No live industrial actuation | Policy (not implemented) |

---

## 5. SECURITY BOUNDARIES

### 5.1 Cryptographic Primitives

| Primitive | Algorithm | Implementation | Status |
|-----------|-----------|----------------|--------|
| FlexToken HMAC | HMAC-SHA256 | `TokenEngine::mint_flex()` / `verify_flex()` | ✅ Correct |
| UndisputedCoin | 6-component HMAC-SHA256 | `TokenEngine::mint_undisputed()` | ✅ Correct |
| UndisputedCoin (Python) | HMAC-SHA256 | `judge_server.py:_compute_sig()` | ✅ Correct (but TEST_MODE bypass) |
| ProofEngine | HMAC-SHA256 | `MonitusProofEngine::generate_proof_signature()` | ✅ Correct |
| ExecutorNode | **XOR** | `executor_node.cpp:71-91` | ❌ **MISMATCH** |
| Warrant/GL Signatures | HMAC-SHA256 | **NOT VERIFIED** in GreenLightTrigger | ❌ Missing |
| Justice Log | `std::hash` | **NOT HMAC** | ❌ **BROKEN** |
| Mesh Transport (mesh/socket-layer) | ChaCha20-Poly1305 AEAD | `mesh_socket.hpp` | ✅ In branch |
| Mesh HKDF | HKDF-SHA256 | `mesh_kek.hpp` | ✅ In branch |
| Mesh AEAD | ChaCha20-Poly1305 | `mesh_socket.hpp` | ✅ In branch |
| Mesh NonceStore | 30s window / 8192 entries | `mesh_socket.hpp` | ✅ In branch |

### 5.2 Fail-Closed Requirements

| Component | Current Behavior | Required Behavior |
|-----------|------------------|-------------------|
| Python Judge | TEST_MODE bypasses all crypto | Remove TEST_MODE entirely |
| Python Judge | Hardcoded SECRET_KEY | Externalize to env var |
| Python Judge | 0666 socket perms | 0700 perms |
| Python ERM | Mock fallback returns PASS | Fail closed on connection failure |
| ERM Bridge | Mock fallback returns PASS | Fail closed on connection failure |
| GreenLightTrigger | War Mode bypasses ALL validation | Remove bypass |
| LawGic validate_3fa | Boolean flags only | Require crypto verification |
| GreenLightTrigger | No signature verification | Verify judge_signature HMAC |
| FCFlowCore.mint_token() | factor_two=true at mint, simple_hash | Use TokenEngine::mint_flex() |
| ExecutorNode | XOR verification | Replace with HMAC (align with ProofEngine) |
| UnixRelay | No auth/encrypt/replay | Integrate MeshSocket (HKDF/AEAD/NonceStore) |

---

## 6. APPROVAL STATUS

| Component | Status | Founder Decision Required |
|-----------|--------|---------------------------|
| Canonical 6-Sector Architecture | PROPOSED | ✅ FD-001 through FD-010 |
| LawGic as Sole GL Authority | PROPOSED | ✅ FD-001, FD-009 |
| Evo Fuse Rename | PROPOSED | ✅ FD-009 |
| Room→Sector Mapping | PROPOSED | ✅ FD-010 |
| S2 LawGic Restoration | REQUIRED | Implicit in FD-001 |
| S3 Vortex Restoration | PROPOSED | Implicit in FD-001 |
| Mesh Transport Integration | PROPOSED | Implicit in FD-002 |
| Python Security Fixes | REQUIRED | FD-006, FD-007 |

---

*Prepared by: PEU-P4-000 Architecture Agent*  
*Date: 2026-12-05*  
*Authority: Founder — Juan Jaime Rivera Zamorano*  
*Status: **PROPOSED** — Requires Founder Approval*  
*File: `/root/FlowStation-CommandCenter/repos/AI-FlowStation/docs/missions/PEU-P4-000/CANONICAL_ARCHITECTURE_CHARTER.md`*