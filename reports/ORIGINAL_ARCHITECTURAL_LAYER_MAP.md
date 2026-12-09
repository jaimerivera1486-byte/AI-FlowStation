# ORIGINAL_ARCHITECTURAL_LAYER_MAP.md
## Sovereign PEU — Original Architectural Layer Map

**Classification:** INTELLIGENCE — Read-Only Architectural Archaeology  
**Date:** 2026-12-03  
**Authority:** Founder — Sole Final Decision-Maker  
**Status:** COMPLETE — Evidence-based recovery from all repositories and branches

---

## 1. EXECUTIVE SUMMARY

This document recovers the **original Sovereign PEU architectural layer structure** as it existed across all repositories and branches, based on forensic analysis of source code, documentation, git history, and branch comparisons.

**Key Finding:** The Sovereign PEU architecture is a **6-room zero-trust security mesh** with a **4-layer hierarchical structure**:
1. **Ignition Layer** (Scramble Boot)
2. **Authority Layer** (Rooms 0-2)
3. **Operational Layer** (Rooms 3-5)
4. **Transport/Control Layer** (FC_FLOW, 8CV, Transport)

---

## 2. ORIGINAL LAYER STRUCTURE (Recovered)

### Layer 0: IGNITION LAYER (Scramble Boot)
**Status:** ✅ IMPLEMENTED | **Branch:** All | **Commit:** `dfa9f1f` (build: add complete CMake infrastructure)

| Aspect | Detail |
|--------|--------|
| **Name** | Scramble Boot / Ignition Layer |
| **Purpose** | Encrypts master key via scramble inscription; distributes key to all rooms; hands control to Room 0 on confirmation |
| **Components** | ScrambleBoot, Master Key Inscription, Key Distribution |
| **Location** | `src/burners/scramble_boot.cpp/hpp`, `src/daemon/sovereign_daemon.cpp` |
| **Authority** | Runs before everything; hands control to Room 0 |
| **Evidence** | `README.md` (both branches), `src/daemon/sovereign_daemon.cpp:92` |
| **Status** | ✅ IMPLEMENTED |
| **Confidence** | **VERIFIED** |

**Key Code Evidence:**
```cpp
// src/daemon/sovereign_daemon.cpp:92
// ── Core objects — declared before ScrambleBoot and LawGic.
// ScrambleBoot runs first, distributes keys, then hands to Room 0
```

---

### Layer 1: AUTHORITY LAYER (Rooms 0-2)
**Status:** ✅ IMPLEMENTED (Room 0, 1, 2) | **Branch:** main | **Commit:** `6957962`

#### Room 0: KEY VAULT / NATION / SOVEREIGN FUEL
**Status:** ✅ IMPLEMENTED | **Port:** 5555 (Sovereign_PEU) / 5555 (FC_FLOW-)

| Attribute | Detail |
|-----------|--------|
| **Original Name** | Room 0 — Key Vault / Nation / Sovereign Fuel / Zero Authority |
| **Port** | 5555 (Sovereign_PEU) / 5555 (FC_FLOW-) / 8080 (Sovereign_FC_FLOWStation) |
| **Socket** | `/var/run/sovereign/room_0.sock` / `/var/run/sovereign/scramble.sock` |
| **Responsibilities** | • Root of trust • Sole token issuer (FlexToken + UndisputedCoin) • Key Vault management • Fuel line management (mesh heartbeat) • Federal warrant issuance • War mode trigger (2+ rooms fallen) • SOC dashboard (threat radar) • Recertify requests |
| **Authority** | Root of trust • Sole token issuer • War mode authority |
| **Interfaces** | Unix sockets (room_0.sock, scramble.sock) • External TCP (Room 1 only) |
| **Components** | Key Vault, Room Status Board, Federal Warrants, SOC Intel, War Mode, Key Vault, Federal Predator Loop |
| **Source** | `src/room0/room0.cpp/hpp`, `src/room0/room0_soc.cpp/hpp`, `room0.cpp/hpp`, `room0_soc.cpp/hpp` |
| **Evidence** | `README.md` (both branches), `src/room0/room0.cpp`, `src/core/mesh_constants.h:28-33` |
| **Status** | ✅ IMPLEMENTED (main) |
| **Confidence** | **VERIFIED** |

**Key Evidence:**
```cpp
// src/core/mesh_constants.h:28-33
#define PORT_ROOM_0   5555   // Sovereign Fuel
#define PORT_ROOM_1   2222   // CypheReignTrigger
#define PORT_ROOM_2   3333   // 16_LawGic
```

---

#### Room 1: 3FA CERT GATE / LOGIC LOCK / CYPHEREIGN TRIGGER
**Status:** ✅ IMPLEMENTED (main) | **Port:** 2222 | **Status in feature/rebrand:** STUB

| Attribute | Detail |
|-----------|--------|
| **Original Name** | Room 1 — 3FA Cert Gate / Logic Lock / CypheReignTrigger |
| **Port** | 2222 |
| **Socket** | `/var/run/sovereign/room_1.sock` |
| **Responsibilities** | • 3FA Certificate Gate (TOTP + UndisputedCoin + FlexToken) • External ingress only (TCP + ChaCha20-Poly1305 AEAD) • Verified traffic handed off via Unix socket • TCP never enters internal mesh • Auth & access control • Top loop giver in 8CV figure-8 |
| **Authority** | 3FA validation • Top loop giver in 8CV |
| **Components** | `src/rooms/room1_3fa_cert/room1.cpp/hpp`, `src/rooms/room1_3fa_cert/room_core.cpp/h` |
| **Evidence** | `README.md`, `src/core/mesh_constants.h:29`, `src/rooms/room1_3fa_cert/` |
| **Status** | ✅ IMPLEMENTED (main) / STUB (FC_FLOW-) |
| **Confidence** | **VERIFIED** |

---

#### Room 2: JUDGE / LAWGIC / EVOFUSE / 16_LawGic
**Status:** ✅ IMPLEMENTED (main) | **Port:** 3333 | **CRITICAL: Dual implementation on main**

| Attribute | Detail |
|-----------|--------|
| **Original Names** | Room 2 — The Judge / LawGic / 16_LawGic / EvoFuse (feature/rebrand) / AI Fusion Hub (D2) |
| **Port** | 3333 |
| **Socket** | `/var/run/sovereign/room_2.sock` |
| **Responsibilities** | • **Sole Green Light Authority** • Warrant issuance (via ERM score ≥ 0.75) • 3FA validation (TOTP + UndisputedCoin + FlexToken) • Green Light HMAC rulings • Threat scoring + escalation (L1-L5) • Room 3 Override (2 max, emergency) • Room Fall Protocol (2FA check → swarm R3+R5) • AVP_OUT self-destruct (session only) • Art.16 verdict archive (tamper-evident) • Buzzkill integration (zero-tolerance enforcement) |
| **Authority** | **Sole Green Light Authority** • Warrant issuance • 3FA validation • Threat escalation |
| **Interfaces** | Unix socket (`room_2.sock`) • Python Judge Server (`/tmp/sovereign/judge_python.sock`) • Python ERM Server (`/tmp/sovereign/erm_python.sock`) |
| **Components** | `src/rooms/room2_lawgic/room_core.cpp/h` (1060 lines - active) / `rooms/room2_lawgic/room_core.cpp/h` (494 lines - orphaned) / `src/sectors/s2_evo_fuse/evo_fuse.cpp/hpp` (feature/rebrand - 93-line stub) |
| **Evidence** | `README.md`, `src/rooms/room2_lawgic/room_core.cpp` (1060 lines), `src/core/mesh_constants.h:30`, `src/sectors/s2_evo_fuse/evo_fuse.cpp` (feature/rebrand: 93-line stub) |
| **Status** | ✅ IMPLEMENTED (1060-line active) / ⚠️ DUAL IMPLEMENTATION / ❌ REGRESSION (feature/rebrand) |
| **Confidence** | **VERIFIED** |

**Critical Finding - Dual LawGic on main:**
```bash
# Active (daemon-linked): src/rooms/room2_lawgic/room_core.cpp — 1060 lines, 44 methods
# Orphaned: rooms/room2_lawgic/room_core.cpp — 494 lines, 33 methods
# Missing in 494-line: issue_green_light, issue_warrant, validate_3fa, receive_totp, receive_undisputed_token, receive_flex_token, target_in_sovereign_space, avp_out_selfdestruct, heartbeat_check, on_room_failed, hold_shard, contribute_shard, status(), escalate_to_room5
```

---

### Layer 2: OPERATIONAL LAYER (Rooms 3-5)
**Status:** ✅ IMPLEMENTED (main) | **Ports:** 4444, 6666, 7777

#### Room 3: RETRIBUTION / FIRST RESPONDER / PASS PATROL
**Status:** ✅ IMPLEMENTED (main) | **Port:** 4444

| Attribute | Detail |
|-----------|--------|
| **Original Names** | Room 3 — Retribution Force / First Responder / Pass Patrol / 8CV Crossover |
| **Port** | 4444 |
| **Socket** | `/var/run/sovereign/room_3.sock` |
| **Responsibilities** | • First responder on token failure • UnresolvedTarget pipeline → escalates to LawGic • RecoveryShard holder • Escalates to LawGic if unresolved • Room 3 Override (2 max, emergency) • Commands Rooms 4+5 under LawGic probation |
| **Authority** | First responder • Escalates to LawGic • Commands R4+R5 under LawGic probation |
| **Components** | `src/rooms/room3_retribution/room_core.cpp/h`, `sit.cpp`, `sit_special_ops.cpp` |
| **Evidence** | `README.md`, `src/rooms/room3_retribution/`, `src/daemon/sovereign_daemon.cpp` |
| **Status** | ✅ IMPLEMENTED (main) |
| **Confidence** | **VERIFIED** |

---

#### Room 4: AIZONE / THREAT RADAR / INTERCEPTOR / AIZONE CONTR
**Status:** ✅ IMPLEMENTED (main) | **Port:** 6666 | **DELETED in feature/rebrand**

| Attribute | Detail |
|-----------|--------|
| **Original Names** | Room 4 — AiZone Contr / Threat Radar / Interceptor / AIZone / Threat Locator / Radar |
| **Port** | 6666 |
| **Socket** | `/var/run/sovereign/room_4.sock` |
| **Responsibilities** | • Threat radar / threat location • Tank doctrine / threat scoring • Threat assessment / threat correlation • Feeds threat scores to LawGic • 8CV sector (in FC_FLOW-) |
| **Authority** | Intelligence only • Feeds LawGic threat scores |
| **Components** | `src/rooms/room4_aizone/room_core.cpp/h`, `src/rooms/room4_aizone/aizone.cpp/hpp`, `src/rooms/room4_aizone/tank_doctrine.cpp/hpp`, `src/sectors/s4_interceptor/` |
| **Evidence** | `README.md`, `src/rooms/room4_aizone/`, `src/sectors/s4_interceptor/` |
| **Status** | ✅ IMPLEMENTED (main) / **DELETED in feature/rebrand** |
| **Confidence** | **VERIFIED** |

---

#### Room 5: SIT / DOOM SQUAD / COIN FORGE / AIZQUAD
**Status:** ✅ IMPLEMENTED (main) | **Port:** 7777

| Attribute | Detail |
|-----------|--------|
| **Original Names** | Room 5 — SIT Doom Squad / Coin Forge / AiZquad / Special Intel & Tactics / Doom Squad |
| **Port** | 7777 |
| **Socket** | `/var/run/sovereign/room_5.sock` |
| **Responsibilities** | • Special ops / tactical execution • SIT escalation (3+ hits) • Process termination • Honeypot deployment on warranted targets • Active drop operations on confirmed threats • Complex ops require Commander authorization • Coin Forge (token rotation) |
| **Authority** | Execution only (triggered by LawGic/Buzzkill escalation) |
| **Components** | `src/rooms/room5_sit/room_core.cpp/h`, `src/rooms/room5_sit/sit.cpp/hpp`, `sit.cpp`, `sit_special_ops.cpp` |
| **Evidence** | `README.md`, `src/rooms/room5_sit/`, `src/daemon/sovereign_daemon.cpp` |
| **Status** | ✅ IMPLEMENTED (main) |
| **Confidence** | **VERIFIED** |

---

### Layer 3: TRANSPORT / CONTROL LAYER
**Status:** ✅ IMPLEMENTED (main + feature/rebrand + mesh/socket-layer)

| Component | Status | Details |
|-----------|--------|---------|
| **Unix Relay** | ✅ IN | Unix domain sockets, warrant/GL/alarm/war_mode broadcasts, per-room send_to |
| **Enhanced Mesh Socket** | ⚠️ PARTIAL (feature/rebrand + mesh/socket-layer) | HKDF, AEAD (ChaCha20-Poly1305), NonceStore (30s), transfer tokens, priority dispatcher |
| **HKDF Key Derivation** | ⚠️ PARTIAL (feature/rebrand + mesh/socket-layer) | Session key diversification from master secret |
| **Transfer Tokens** | ⚠️ PARTIAL (feature/rebrand + mesh/socket-layer) | Cross-room authorization delegation |
| **Python Judge Server** | ✅ IN | Sole Green Light issuer; Unix socket `/tmp/sovereign/judge_python.sock`; HMAC-SHA256 |
| **Python ERM Server** | ✅ IN | Evidence scoring; warrant threshold 0.75; Unix socket `/tmp/sovereign/erm_python.sock` |

---

### Layer 4: ENFORCEMENT LAYER
**Status:** ✅ IMPLEMENTED (main) / ⚠️ PARTIAL (D4)

| Component | Status | Details |
|-----------|--------|---------|
| **Buzzkill** | ✅ IN | Zero-tolerance, warrant-based zap, surgical/SCORCHED/LIVE_BURN tiers |
| **HookNullifier** | ✅ IN | MID response (25-49): isolation actions |
| **DoomSquad** | ✅ IN | HIGH response (50-74): termination actions |
| **CommanderChannel** | ✅ IN | MAX response (75+): human alerts + lockdown |
| **Censor (D4)** | ⚠️ BROKEN | 1087 lines complete but wired to ERM stub (always false) |
| **BlackSeal/React/Reflex** | ⚠️ STUB (D4) | Complete implementations but not wired |

---

## 3. CROSS-DIVISION ARCHITECTURAL LAYERS

### Division 1: Sovereign_PEU (Primary)
**Layer Structure:** 4-layer (Ignition → Authority → Operational → Transport/Control)
**Authority:** Room 2 (LawGic) = Sole Green Light Authority
**Transport:** Unix Relay + Python services

### Division 2: Sovereign_FC_FLOWStation (D2)
**Layer Structure:** 6-room (0-5) with different naming
| Room | Name | Role |
|------|------|------|
| R0 | SovereignFuel | Core power, entropy source |
| R1 | LogicLock | Auth & access control |
| R2 | EvoFuse | HUB, AI fusion brain (8CV crossover hub) |
| R3 | PassPatrol | Shared node, crossover, credential monitoring |
| R4 | FlowControl | Bottom loop giver |
| R5 | AiZquad | Bottom loop giver |

**Key Difference:** D2 "EvoFuse" = 8CV Hub (NOT Judge); Figure-8 dual-loop topology

### Division 3: Triage_Monitus (D3)
**Layer Structure:** 6 sectors (S0-S5)
| Sector | Name | Role |
|--------|------|------|
| S0 | Monitus | Core orchestration, HMAC Proof Engine |
| S1 | Guardian | Authority manager (NOT IMPLEMENTED) |
| S2 | Nexus | Data nexus (NOT IMPLEMENTED) |
| S3 | Crossover | Heterogeneous validator (HMAC + SHA-256) |
| S4 | Monitor | Patient vitals (NOT IMPLEMENTED) |
| S5 | Executor | Order-bound relay (HMAC/XOR discrepancy) |

**Critical Discrepancy:** ExecutorNode uses XOR verification; ProofEngine generates HMAC

### Division 4: FC_FLOW- (D4)
**Layer Structure:** 7 sectors (S0-S6) - ALL STUBS
| Sector | Name | Role |
|--------|------|------|
| S0 | SovereignFuel | KDC Core |
| S1 | LogicLock | 3FA Auth Gate |
| S2 | EvoFuse | AI Fusion Hub (Judge stub - 23 lines) |
| S3 | Vortex | Crossover + BLACKSEAL Override |
| S4 | Interceptor | Radar & Target Registry |
| S5 | AiZquad | Bottom loop giver |
| S6 | (Missing) | — |

**Key Implementations (Real):** Censor (1087 lines), CrossBolt (libsodium), BlackSeal/React/Reflex, PredatorGate, FuelLine, FuelTank, UndisputedCoin, FlexToken

---

## 4. ORIGINAL AUTHORITY RELATIONSHIPS (Recovered)

```
┌─────────────────────────────────────────────────────────────────────────────┐
│                    ORIGINAL SOVEREIGN PEU AUTHORITY HIERARCHY               │
└─────────────────────────────────────────────────────────────────────────────┘

SCRAMBLE BOOT (Ignition Layer)
       │
       ▼
ROOM 0 — KEY VAULT / NATION (Root of Trust)
  ├── Sole token issuer (FlexToken + UndisputedCoin)
  ├── Key Vault management
  ├── Fuel line management
  ├── War mode trigger (2+ rooms fallen)
  └── Federal warrant issuance
       │
       ▼
ROOM 1 (3FA Cert Gate) ──► Validates external ingress
       │
       ▼
ROOM 2 — LAWGIC / JUDGE (SOLE GREEN LIGHT AUTHORITY)
  ├── 3FA Validation (TOTP + UndisputedCoin + FlexToken)
  ├── Warrant Issuance (via ERM score ≥ 0.75)
  ├── Green Light HMAC Rulings
  ├── Threat Scoring + Escalation (L1-L5)
  ├── Room 3 Override (2 max, emergency)
  ├── Room Fall Protocol (2FA check → swarm R3+R5)
  ├── AVP_OUT Self-Destruct (session only)
  ├── Art.16 Verdict Archive (tamper-evident)
  └── Buzzkill Integration
       │
       ├──► WARRANT → ROOM 4 (AIZONE) — Threat Locator / Target Acquisition
       │
       ├──► GREEN LIGHT → ROOM 0 (Consensus) → ROOM 5 (SIT) — Execution
       │
       ├──► ROOM 3 (RETRIBUTION) — First Responder / Escalation
       │       │
       │       ├── UnresolvedTarget pipeline → Escalates to LawGic
       │       └── RecoveryShard holder
       │
       └──► BUZZKILL / DOOMSQUAD / COMMANDERCHANNEL (Enforcement)
               │
               ├── BUZZKILL: Zero-tolerance, warrant-based zap
               ├── DOOMSQUAD: Termination (kill, memory wipe, cred revoke)
               └── COMMANDERCHANNEL: Human alerts + Lockdown
```

---

## 5. ORIGINAL TRANSPORT ARCHITECTURE

```
┌─────────────────────────────────────────────────────────────────────────────┐
│                         ORIGINAL TRANSPORT ARCHITECTURE                     │
└─────────────────────────────────────────────────────────────────────────────┘

EXTERNAL GATE (Room 1 Only)
    │
    ├── AF_INET TCP (ChaCha20-Poly1305 AEAD)
    ├── Nonce + timestamp replay protection
    └── Per-core epoll workers
            │
            ▼
    VERIFIED TRAFFIC → Room 0 via Unix Socket (TCP ends at edge)

INTERNAL MESH (Rooms 0-5)
    │
    ├── AF_UNIX Abstract Namespace Sockets
    │   ├── No filesystem file — vanish on process death
    │   ├── No port scanning possible
    │   └── Permissions enforced by kernel
    │
    ├── Unix Relay (Enhanced in mesh/socket-layer)
    │   ├── Unix domain sockets
    │   ├── Warrant/GL/alarm/war_mode broadcasts
    │   ├── Per-room send_to
    │   └── Priority dispatcher (Room 0 > Room 3 > Standard)
    │
    ├── Enhanced Mesh Socket (feature/rebrand + mesh/socket-layer)
    │   ├── Abstract namespace sockets
    │   ├── ChaCha20-Poly1305 AEAD for TCP gate
    │   ├── NonceStore (30s replay window, 8192 entries)
    │   ├── HKDF session key diversification
    │   ├── Transfer token signing/verification
    │   ├── Priority dispatcher (Authority > Emergency > Standard > Gate)
    │   └── Per-core sharded epoll workers
    │
    └── Python Services (External Interface)
        ├── Judge Server: /tmp/sovereign/judge_python.sock
        └── ERM Server: /tmp/sovereign/erm_python.sock
```

---

## 6. ORIGINAL TOKEN SYSTEM ARCHITECTURE

```
┌─────────────────────────────────────────────────────────────────────────────┐
│                        ORIGINAL TOKEN SYSTEM ARCHITECTURE                   │
└─────────────────────────────────────────────────────────────────────────────┘

┌─────────────────────────────────────────────────────────────────────────────┐
│ UNDISPUTED TOKEN (Master Credential)                                        │
├─────────────────────────────────────────────────────────────────────────────┤
│ • HMAC-SHA256 round trip (master secret)                                    │
│ • 6-component derivation: master_secret, termux_dna, cycle_id,             │
│   room_id, entropy, tick_salt                                               │
│ • Tick salt: 16 bytes, 0.27s lifetime, RAND_bytes()                        │
│ • 32-byte live_hash (HMAC-SHA256)                                           │
│ • Decoy layer: SHA256(master_secret|termux_dna|timestamp), 3hr rotation   │
│ • Dissolve/Deny paths: seed wiped, master_key survives for SIT routing    │
└─────────────────────────────────────────────────────────────────────────────┘

┌─────────────────────────────────────────────────────────────────────────────┐
│ FLEX TOKEN (Room-to-Room Working Credential)                                │
├─────────────────────────────────────────────────────────────────────────────┤
│ • HMAC-SHA256 (master secret)                                               │
│ • 10-byte message: [source_room][target_room][timestamp(8 bytes)]          │
│ • Two-factor validation:                                                    │
│   • factor_one: Source room vouched (set at mint by minting room)          │
│   • factor_two: HMAC hash verified (set by TokenEngine::verify_flex())    │
│ • BOTH must be true — one factor is not enough                             │
│ • TTL: 30 seconds (TokenEngine) / 60s (FCFlowCore)                         │
│ • Constant-time verification (XOR + diff == 0)                             │
└─────────────────────────────────────────────────────────────────────────────┘

┌─────────────────────────────────────────────────────────────────────────────┐
│ FUEL LINE (Mesh Heartbeat/Presence Signal)                                 │
├─────────────────────────────────────────────────────────────────────────────┤
│ • Not a computation — a signal                                             │
│ • Mesh heartbeat/presence signal                                           │
│ • Attacker touches it: reactive defense fires, line drops,                 │
│   brought back in C++ speed                                                │
│ • Room 0 manages fuel line (mesh heartbeat)                                │
└─────────────────────────────────────────────────────────────────────────────┘
```

---

## 7. 8CV (EIGHT CORE VELOCITY) ORIGINAL DESIGN

```
┌─────────────────────────────────────────────────────────────────────────────┐
│                         ORIGINAL 8CV DESIGN (Recovered)                     │
└─────────────────────────────────────────────────────────────────────────────┘

CLAIMED (Documentation):
├── 8 concurrent encode/decode loops at 3.7Hz (0.27s tick)
├── 8 concurrent workers (one per core)
├── Skipped tick cadence: 1, 3, 5, ... (Founder Directive)
├── Proof-of-Life heartbeat: 0.27s (3.7 Hz)
├── 8 workers/cores parallel execution

IMPLEMENTED (Current):
├── Single-threaded blocking loop (eight_cv.cpp:53-69)
├── Simple counter: ++flow_cycle_ (eight_cv.cpp:21-23)
├── No scheduler, no timer thread, no heartbeat thread
├── 6 room energy pools (room_energy_[6])
├── Pipeline: Replenish → Figure-8 flow → Stabilizer tax → Refill → Validate → Health check
├── Tick interval: 270ms (TICK_INTERVAL_US = 270000)
├── Grace period: 15 ticks (~4 seconds)

GAP: Original design describes 8-worker parallel engine with skipped tick cadence.
     Implementation is single-threaded counter with no scheduler.
```

---

## 8. TOKEN SYSTEM ORIGINAL DESIGN (Recovered)

### TokenEngine (Flex Token Engine)
```cpp
// token.cpp:85-130
FlexToken mint_flex(uint8_t source_room, uint8_t target_room, int64_t timestamp) {
    FlexToken token{};
    token.source_room = source_room;
    token.target_room = target_room;
    token.issued_at   = timestamp;
    token.expires_at  = timestamp + FLEX_TTL_SECONDS;  // 30 seconds
    token.factor_one = true;   // Source room vouched at mint
    token.factor_two = false;  // Set by verify_flex() when HMAC validates
    
    // HMAC-SHA256(master_secret, [source|target|timestamp])
    hmac_sha256(secret_, secret_len_, message, message_len, token.token_hash.data());
    return token;
}

bool verify_flex(const FlexToken& token, int64_t now) {
    // 1. Check time window
    // 2. Re-derive expected HMAC
    // 3. Constant-time compare (XOR + diff == 0)
    // 4. Set factor_two = true on success
}
```

### Two-Factor Contract (Original Design)
| Factor | Set By | Purpose |
|--------|--------|---------|
| **factor_one** | Minting room (source room) | Source room vouched for this token |
| **factor_two** | TokenEngine::verify_flex() | HMAC hash verified — set on successful verification |
| **BOTH REQUIRED** | — | One factor is not enough; if either fails = lateral mover |

### TokenEngine::verify_flex() — Original Behavior
```cpp
// token.cpp:135-182
bool TokenEngine::verify_flex(const FlexToken& token, int64_t now) {
    // 1. Check time window
    if (!token.is_alive(now)) return false;
    
    // 2. Re-derive expected HMAC
    // 3. Constant-time compare (XOR + diff == 0)
    // 4. SET factor_two = true on success
    if (diff == 0) {
        token.factor_two = true;  // ← ONLY set here on successful verification
        return true;
    }
    return false;
}
```

---

## 8. ENFORCEMENT CHAIN ORIGINAL DESIGN

```
┌─────────────────────────────────────────────────────────────────────────────┐
│                        ORIGINAL ENFORCEMENT CHAIN                           │
└─────────────────────────────────────────────────────────────────────────────┘

CAMPAIGN CORRELATOR (Intake)
    │
    ├── Evidence intake (4 vectors: IPC, Socket, File, Process)
    ├── 4-vector scoring: Severity(50) + Vectors(35) + Coordination(30) + Resource(15)
    ├── Classification: RECON/EXPLOIT/EXFIL/PERSISTENCE/COORDINATED
    └── Response Level: NONE(0) / LOW(1-24) / MID(25-49) / HIGH(50-74) / MAX(75+)
            │
            ▼
┌─────────────────────────────────────────────────────────────────────────────┐
│ RESPONSE ESCALATION LADDER                                                  │
├─────────────────────────────────────────────────────────────────────────────┤
│ NONE (0)     │ —          │ Monitor                                    │
│ LOW (1-24)   │ Watchlist  │ Track PID/UID/IP                             │
│ MID (25-49)  │ HookNullifier│ Isolation (drop caps, revoke net, namespace│
│              │            │ jail, SIGSTOP, memory scrub, close sockets)  │
│ HIGH (50-74) │ DoomSquad  │ Termination (kill, memory wipe, cred revoke, │
│              │            │ socket teardown, full termination)           │
│ MAX (75+)    │ Commander  │ Human alert + Lockdown (PARTIAL/FULL)       │
│              │ Channel    │ via buzzkill                                 │
└─────────────────────────────────────────────────────────────────────────────┘

ESCALATION TRIGGERS:
├── CampaignCorrelator MID campaign → HookNullifier
├── CampaignCorrelator HIGH campaign → DoomSquad
├── CampaignCorrelator MAX campaign → CommanderChannel (alert + lockdown)
├── HookNullifier failure → DoomSquad.escalateFromNullifier() (auto)
└── DoomSquad failure → CommanderChannel.alertDoomFailure() (auto)
```

---

## 9. EVIDENCE REGISTER (Source References)

| # | Claim | Source | Commit | Verification |
|---|-------|--------|--------|--------------|
| 1 | 6-room architecture (0-5) | README.md | `6957962` | ✅ VERIFIED |
| 2 | Room 0 = Key Vault/Nation | README.md, mesh_constants.h | `6957962` | ✅ VERIFIED |
| 3 | Room 1 = 3FA Cert Gate | README.md, mesh_constants.h | `6957962` | ✅ VERIFIED |
| 4 | Room 2 = LawGic/Judge | README.md, mesh_constants.h | `6957962` | ✅ VERIFIED |
| 5 | Room 3 = Retribution/First Responder | README.md | `6957962` | ✅ VERIFIED |
| 6 | Room 4 = AiZone/AIZone | README.md | `6957962` | ✅ VERIFIED |
| 5 | Room 5 = SIT/Doom Squad | README.md | `6957962` | ✅ VERIFIED |
| 6 | Dual LawGic on main | `src/rooms/room2_lawgic/` vs `rooms/room2_lawgic/` | `6957962` | ✅ VERIFIED |
| 7 | feature/rebrand deletes LawGic | `git diff main..feature/rebrand` | `f83c5e0` | ✅ VERIFIED |
| 8 | HMAC/XOR discrepancy | `monitus_proof_engine.cpp:122` vs `executor_node.cpp:79` | D3 main | ✅ VERIFIED |
| 9 | FCFlowCore simple_hash | `fc_flow_core.cpp:210` | `6957962` | ✅ VERIFIED |
| 10 | FCFlowCore fuse XOR | `fc_flow_core.cpp:137-140` | `6957962` | ✅ VERIFIED |
| 11 | test_room2 not in CMakeLists | `tests/CMakeLists.txt` | `6957962` | ✅ VERIFIED |
| 12 | 8CV missing scheduler | `eight_cv.cpp:25` | `6957962` | ✅ VERIFIED |
| 13 | Sector 1/4 missing | `triage_types.hpp:14,18` | D3 main | ✅ VERIFIED |
| 14 | mesh/socket-layer enhancements | `include/mesh_kek.hpp`, `mesh_socket.hpp` | `f0666e9` | ✅ VERIFIED |
| 15 | D2 EvoFuse = 8CV Hub | `FlowStation-v1.1.0-FC_FLOW.py:105` | D2 main | ✅ VERIFIED |
| 16 | D3 HMAC/XOR mismatch | `monitus_proof_engine.cpp:122` vs `executor_node.cpp:79` | D3 main | ✅ VERIFIED |
| 17 | D4 ERM stub | `erm_stub.hpp:11` | D4 main | ✅ VERIFIED |
| 18 | D4 Censor 1087 lines | `censor.cpp` | D4 main | ✅ VERIFIED |
| 17 | D4 CMake builds 5 targets | `core_engine/CMakeLists.txt` | D4 main | ✅ VERIFIED |
| 18 | Python Judge TEST_MODE | `judge_server.py:26,150-153` | main | ✅ VERIFIED |
| 19 | Python Judge hardcoded key | `judge_server.py:23` | main | ✅ VERIFIED |
| 19 | Socket 0666 permissions | `judge_server.py:47`, `erm_server.py:51` | main | ✅ VERIFIED |

---

**MAP COMPLETE** — Original architectural layer structure recovered from all repositories and branches with source evidence.

*Prepared by: Nemotron 3 Ultra 550B A55B (ULTRA)*  
*Date: 2026-12-03*  
*Authority: Founder retains sole final authority*  
*File: `/root/FlowStation-CommandCenter/repos/AI-FlowStation/reports/ORIGINAL_ARCHITECTURAL_LAYER_MAP.md`*