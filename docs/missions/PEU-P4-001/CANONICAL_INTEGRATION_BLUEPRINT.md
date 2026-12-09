# CANONICAL_INTEGRATION_BLUEPRINT.md
## PEU-P4-001 Canonical Integration Blueprint
**Mission**: PEU-P4-001 — Sovereign PEU Architecture Identity & Functional Reconciliation  
**Date**: 2026-12-05  
**Authority**: Founder — Juan Jaime Rivera Zamorano  
**Classification**: FOUNDER-LEVEL ARCHITECTURE INTELLIGENCE  

---

## 1. CANONICAL ARCHITECTURE OVERVIEW

### 1.1 Target Architecture: 6-Sector Explicit Model

```
┌─────────────────────────────────────────────────────────────────────────────┐
│                    SOVEREIGN PEU — CANONICAL 6-SECTOR ARCHITECTURE          │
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
│  • Buzzkill (Enforcement executor — ZAP/STUN/NUKE)                        │
│  • FuelFlow (Energy management)                                           │
│  • GateStats (Hit/miss tracking, critical detection)                      │
│  • PredatorGate (Token validation gate with fuel cost)                    │
│  • ScrambleBoot (Mesh rotation, WAR mode, boot keys)                      │
│  • 8CV Engine (8-core figure-8 flow, 3.7Hz tick scheduler)               │
│  • MeshSocket (HKDF, AEAD, NonceStore, Transfer Tokens)                  │
│  • GreenLightTrigger (Warrant/GL lifecycle, Buzzkill trigger)            │
│  • ERMBridge/JudgeBridge (Python ERM/Judge connectivity)                 │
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

## 2. SECTOR INTEGRATION SPECIFICATIONS

### 2.1 S0 — Sovereign Fuel (Root Authority)

| Attribute | Specification |
|-----------|---------------|
| **Canonical ID** | AUTH-001 |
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
| **Canonical ID** | AUTH-002 |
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
- Anti-pinch tracker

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

### 2.3 S2 — LawGic (Sole Green Light Authority) — CRITICAL RESTORATION REQUIRED

| Attribute | Specification |
|-----------|---------------|
| **Canonical ID** | AUTH-003 |
| **Proposed Identity** | **LawGic** (Canonical) — *not* "Evo Fuse" |
| **Legacy Name** | Room 2 / LawGic / 16_LawGic / Judge |
| **Source Location** | `src/sectors/s2_lawgic/` (NEW — restore from main) |
| **Build Target** | Linked in `sovereign` executable |
| **Status** | **CRITICAL RESTORATION REQUIRED** — Rebrand S2 is 58-line stub |

**Responsibilities (Canonical):**
- **Sole Green Light Authority** — Only component that can issue Warrants and Green Lights
- Three-factor validation → Warrant + Green Light issuance
- Judge/Arbiter — Sole Green Light authorization
- Room fall handling & probation
- Justice Logging: HMAC-SHA256 (tamper-evident)
- Room 3 Probation/Command: `on_judge_probation()` → commands S4+S5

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
- TokenEngine (FlexToken HMAC verify, UndisputedCoin HMAC)
- ERM (warrant/GL storage, watchlist)
- Buzzkill (enforcement executor)
- GreenLightTrigger (GL lifecycle, Buzzkill trigger)
- UnixRelay/MeshSocket (transport)
- ScrambleBoot (boot coordination)
- JudgeBridge/ERMBridge (Python services)

**Build Integration:** Restore from `main` branch Room 2 LawGic → new `src/sectors/s2_lawgic/`

---

### 2.4 S3 — Vortex (First Responder / Response) — CRITICAL RESTORATION REQUIRED

| Attribute | Specification |
|-----------|---------------|
| **Canonical ID** | AUTH-004 |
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

**Restoration Source:** `feature/rebrand:archive/room_core_reference/room_core.cpp` (910 lines, matches main)

---

### 2.5 S4 — Interceptor (Threat Radar / Zone Control)

| Attribute | Specification |
|-----------|---------------|
| **Canonical ID** | AUTH-005 |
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

**Authority Boundaries:**
- Threat detection & intelligence ONLY
- Escalates to S5 for tactical response
- No warrant/GL issuance
- No direct enforcement execution

**Dependencies:** TokenEngine, ERM, Buzzkill, PredatorGate, 8CV, MeshSocket

**Build Integration:** Equivalent implementations on both branches; linked in `sovereign`

---

### 2.6 S5 — AiZQuaD (SIT / Doom Squad)

| Attribute | Specification |
|-----------|---------------|
| **Canonical ID** | AUTH-006 |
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

## 3. SHARED INFRASTRUCTURE SPECIFICATIONS

### 3.1 TokenEngine (CRY-001)

| Aspect | Specification |
|-------|---------------|
| **Algorithm** | HMAC-SHA256 |
| **FlexToken Mint** | `mint_flex(source_room, target_room, timestamp)` → `factor_one=true`, `factor_two=false` initially |
| **FlexToken Verify** | `verify_flex()` → sets `factor_two=true` on HMAC match |
| **UndisputedCoin** | 6-component HMAC-SHA256 (Master Secret + HW DNA + Flow Cycle + Sector + Entropy + Tick Salt) |
| **Security** | SecureBuffer<64> for master secret, `explicit_bzero` on destroy |
| **Status** | ✅ **IMPLEMENTED** — Both branches |

### 3.2 ERM (ENF-005)

| Function | Specification |
|----------|---------------|
| `detect()` | Incident detection + logging |
| `receive_warrant()` / `has_warrant()` | Warrant management |
| `receive_green_light()` / `has_green_light()` | Green Light management |
| `zero_tolerance_check()` | Self-defense (ROOM_FALL, ACCOUNT_TAKEOVER) |
| `command_room()` | Room 0 only — Apex commands |
| `mark_executed()` | Warrant/GL execution tracking |
| **Status** | ✅ **IMPLEMENTED** — Both branches |

### 3.3 Buzzkill (ENF-001)

| Mode | Action |
|------|--------|
| ADVISE | Warning only |
| REPRIMAND | Logged reprimand |
| SUSPEND | Temporary suspension |
| STRIKE | Formal strike |
| STUN | Temporary incapacitation |
| ZAP | Permanent termination (tokens + fuel + data wipe) |
| NUKE | Cascade termination (Room 0 only) |
| **Zero Tolerance** | Room fall, account takeover, hostile connect, mesh probe |

**SIT Escalation**: At 3 zaps → `escalate_to_sit()` → SIT special operation

**Status**: ✅ **IMPLEMENTED** — Both branches

### 3.4 GreenLightTrigger (ENF-004)

| Function | Current Defect | Required Fix |
|----------|----------------|--------------|
| `validate_green_light()` | Structural only | Add HMAC signature verification |
| `validate_warrant()` | Structural only | Add HMAC signature verification |
| `on_green_light()` War Mode | Bypasses ALL validation | **REMOVE BYPASS** |
| `issue_green_light()` | Only checks `warrant_id.empty()` | Verify warrant signature + GL signature |

### 3.5 ERMBridge / JudgeBridge

| Bridge | Status | Required Fix |
|--------|--------|--------------|
| **ERMBridge** | Built, NOT WIRED | Wire in daemon main loop; remove mock fallback |
| **JudgeBridge** | Built, NOT WIRED | Wire in daemon main loop; fix Python Judge crypto |

### 3.6 UnixRelay → MeshSocket Upgrade

| Feature | UnixRelay (Current) | MeshSocket (Target) |
|---------|---------------------|---------------------|
| Crypto | ❌ None | ✅ HKDF + ChaCha20-Poly1305 AEAD |
| Replay Protection | ❌ None | ✅ NonceStore (30s/8192) |
| Priority Dispatch | ❌ None | ✅ 4-tier priority |
| Transfer Tokens | ❌ None | ✅ HKDF-derived KEK |
| Per-core epoll | ❌ None | ✅ Sharded workers |

---

## 4. INTEGRATION SEQUENCE

### 4.1 Dependency Order

```
WP-001 (Preservation) → WP-002 (Security Fixes) → WP-003 (S2 LawGic) → WP-004 (S3 Vortex)
    → WP-005 (Sector Architecture) → WP-006 (Transport) → WP-007 (Advanced)
```

### 4.2 Detailed Integration Sequence

| Step | Action | Dependencies | Deliverable |
|------|-------|--------------|------------|
| 1 | Archive dangerous branches | FD-001, FD-002, FD-003 | Archive tags |
| 2 | Commit critical fixes | FD-004, FD-005, FD-006, FD-007 | Commits |
| 3 | Restore S2 LawGic from main | WP-003 | S2 LawGic sector |
| 3 | Restore S3 Vortex from archive | WP-004 | S3 Vortex sector |
| 4 | Wire JudgeBridge + ERMBridge | Python services fixed | Wired bridges |
| 5 | Adopt Sector base class | All rooms | Sector base class |
| 4 | Migrate Rooms 1,4,5 → S1, S4, S5 | Sector base | S1, S4, S5 sectors |
| 5 | Adopt Rebrand CMake (4 executables) | Build system | 4 executables |
| 5 | Link all 6 sectors in `sovereign` | All sectors | Full daemon |
| 6 | Add new executables | Build system | 4 executables |
| 7 | Integrate MeshSocket transport | Mesh transport | Encrypted mesh |
| 7 | Implement 8CV Tick Scheduler | 8CV Engine | 8-core 3.7Hz |
| 7 | Implement AV_IN / AV_OUT | TuRF protocol | TuRF |
| 7 | Replace D4 ERM stub | Real ERM | Functional Censor |
| 7 | Consolidate Censor variants | 4 → 1 | Canonical Censor |

---

## 5. INTERFACE CONTRACTS (Canonical)

### 5.1 LawGic → GreenLightTrigger

```cpp
// LawGic calls after ERM score ≥ 0.75
std::string warrant_id = gl_trigger.issue_warrant(
    session_id, target_id, target_room, crime, evidence_hash, judge_signature
);

// LawGic calls after warrant confirmed
bool gl_issued = gl_trigger.issue_green_light(
    warrant_id, action, now_ms
);
```

### 5.2 GreenLightTrigger → Buzzkill

```cpp
// Callback registered at init
BuzzkillCallback on_buzzkill = [](const GreenLight& gl, const Warrant& w) {
    buzzkill.execute(target_id, mode, reason, now_ms);
};
```

### 5.3 LawGic → JudgeBridge

```cpp
// LawGic validates 3FA via JudgeBridge
JudgeRuling ruling = judge_bridge.request_ruling(session_id, undisputed_token, flex_token);
if (ruling.coin_verified && ruling.flex_verified) {
    // 3FA complete
}
```

### 5.4 CAH → MonitusProofEngine → ExecutorNode (FIXED)

```cpp
// Proof generation
MSF_VectorA vec_a = monitus_proof_engine.generate_vector_a(flow_cycle, sector, entropy);
MSF_VectorB vec_b = monitus_proof_engine.generate_vector_b(flow_cycle, sector, challenge);
array<uint8_t, 32> proof_sig = monitus_proof_engine.generate_proof_signature(vec_a, vec_b, flow_cycle);

// Order-bound execution
ExecutorCommand cmd = {flow_cycle, type, proof_sig, issued_at_ms};
ExecutionStatus status = executor_node.execute_order_bound(cmd, vec_a, vec_b);
```

---

## 5. CANONICAL INTEGRATION BLUEPRINT — SUMMARY

### 5.1 Target Architecture

| Layer | Components | Status |
|-------|------------|--------|
| **Sectors** | S0-S5 (6 explicit) | PROPOSED |
| **Executables** | `sovereign`, `unleashed`, `sovereign_shield`, `decoy_adapter` | PROPOSED |
| **Transport** | MeshSocket (HKDF, AEAD, NonceStore) | PROPOSED |
| **Crypto** | HKDF, AEAD, NonceStore, Transfer Tokens | PROPOSED |
| **Authority** | LawGic sole GL, Operator ultimate | PROPOSED |

### 5.2 Critical Path to Canonical

1. **Archive dangerous branches** (FD-001, FD-002, FD-003)
2. **Commit critical fixes** (FD-004 through FD-007)
3. **Restore S2 LawGic + S3 Vortex** from main/archive
4. **Wire JudgeBridge + ERMBridge** in daemon
4. **Adopt Sector base class** → migrate Rooms 1,4,5
5. **Adopt Rebrand CMake** (4 executables)
6. **Link all 6 sectors** in `sovereign` executable
7. **Integrate MeshSocket** transport
7. **Implement 8CV Tick Scheduler** + AV_IN/AV_OUT
8. **Replace FC_FLOW ERM stub** + Consolidate Censor

---

*Prepared by: PEU-P4-001 Integration Blueprint Agent*  
*Date: 2026-12-05*  
*Authority: Founder — Juan Jaime Rivera Zamorano*  
*File: `/root/FlowStation-CommandCenter/repos/AI-FlowStation/docs/missions/PEU-P4-001/CANONICAL_INTEGRATION_BLUEPRINT.md`*