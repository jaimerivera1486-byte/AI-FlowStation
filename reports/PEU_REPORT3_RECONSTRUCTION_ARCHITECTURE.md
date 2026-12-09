# PEU_REPORT3_RECONSTRUCTION_ARCHITECTURE.md
## Sovereign PEU — Proposed Reconstruction Architecture

**Classification:** CRITICAL INTELLIGENCE — Architectural Blueprint  
**Date:** 2026-12-03  
**Authority:** Founder — Sole Final Decision-Maker  
**Status:** COMPLETE — Proposed architecture for Founder review

---

## EXECUTIVE SUMMARY

This document proposes the **reconstructed PEU architecture** based on forensic analysis of all branches and repositories. The architecture fuses the strongest implementations across the scattered codebase into a single coherent system under **LawGic (Room 2) as sole Green Light authority**.

**Architectural Principles Applied:**
1. LawGic / Room 2 = sole Green Light authority (no competing authorities)
2. Operator retains ultimate authority (no autonomous PLC/SIL control)
3. Transport, SOC, monitoring, correlation, response = no independent authorization
4. Preserve historical provenance; fuse complementary capabilities
5. Evidence-backed interfaces; no claimed connections without code evidence

---

## 1. MODULE RESPONSIBILITIES

### 1.1 Room Architecture (6 Rooms + Daemon)

| Room | ID | Name | Primary Responsibility | Authority |
|------|-----|------|------------------------|-----------|
| **Room 0** | 0 | **Sovereign Fuel / SOC** | Key vault, room status board, federal warrants, threat radar, Green Light consensus, war mode trigger, SOC panel | **Advisory/Consensus** — no Green Light issuance |
| **Room 1** | 1 | **Logic Lock / 3FA Cert** | TOTP validation, UndisputedCoin/FlexToken verification, 3FA session management | **Validation** — feeds 3FA to LawGic |
| **Room 2** | 2 | **LawGic / Judge** | **SOLE GREEN LIGHT AUTHORITY** — warrant issuance, 3FA validation, Green Light HMAC rulings, threat scoring, Room Fall escalation, recovery shards, Buzzkill integration | **AUTHORITATIVE** — sole GL issuer |
| **Room 3** | 3 | **Retribution / First Responder** | First responder on token failure, UnresolvedTarget pipeline, RecoveryShard holder, escalates to LawGic | **First Response** — no GL authority |
| **Room 4** | 4 | **AiZone / Contr** | Threat location/radar, tank doctrine, threat assessment, threat scoring | **Intelligence** — feeds LawGic threat scores |
| **Room 5** | 5 | **SIT / Doom Squad** | Special ops, tactical execution, SIT escalation (3+ hits), process termination | **Execution** — triggered by LawGic/Buzzkill escalation |

### 1.2 Cross-Cutting Modules

| Module | Responsibility | Authority |
|--------|---------------|-----------|
| **CampaignCorrelator** | Evidence intake, 4-vector correlation, threat scoring (0-100), campaign building | Intake only — no enforcement |
| **Watchlist** | Persistent PID/UID/IP tracking from campaigns, auto-expire, hit counting | Tracking only |
| **ERM (C++ + Python)** | Evidence scoring (cumulative, threshold 0.75), warrant creation, Unix socket API | Scoring only — no Green Light |
| **Unix Relay (+ Mesh Enhancements)** | Transport backbone — Unix domain sockets, warrant/GL/alarm/war_mode broadcasts, AEAD, NonceStore, HKDF | Transport only — no authority |
| **Buzzkill** | Enforcement engine — zero-tolerance, warrant-based zap, surgical/SCORCHED/LIVE_BURN tiers | Execution only — requires warrant+GL |
| **HookNullifier** | MID response (25-49) — isolation actions (drop caps, revoke network, namespace jail) | Isolation only |
| **DoomSquad** | HIGH response (50-74) — process kill, memory wipe, credential revoke, full termination | Termination only |
| **CommanderChannel** | MAX response (75+) — human operator alerts, system lockdown (PARTIAL/FULL) | Human authority + lockdown |
| **Room 0 (SOC)** | Key vault, room status, federal warrants, threat radar, GL consensus, war mode | Consensus/Advisory |

---

## 2. EVIDENCE & DATA FLOW

### 2.1 Primary Operational Chain

```
┌─────────────────────────────────────────────────────────────────────────────┐
│                    SOVEREIGN PEU OPERATIONAL CHAIN                          │
└─────────────────────────────────────────────────────────────────────────────┘

  EXTERNAL EVENTS
       │
       ▼
┌──────────────────┐
│  VECTOR SOURCES  │  ← IPC_UNAUTHORIZED, SOCKET_NEW_BIND, FILE_MODIFIED,
│  (4 vectors)     │    PROCESS_ANOMALY, LOOPBACK_NO_TOKEN, LIBSSH2_FINGERPRINT
└────────┬─────────┘
         │ SecurityEvent{timestamp, pid, uid, ip, type, severity, metadata}
         ▼
┌─────────────────────────────────────────────────────────────────────────────┐
│  CAMPAIGN CORRELATOR (Room-independent intake)                              │
│  • ingest(SecurityEvent) → findMatchingCampaign → create/update Campaign    │
│  • 4-vector scoring: Severity(50) + Vectors(35) + Coordination(30) +      │
│    ResourceOverlap(15) = raw(130) → normalized(100)                        │
│  • Classification: RECON/EXPLOIT/EXFIL/PERSISTENCE/COORDINATED             │
│  • ResponseLevel: NONE(0)/LOW(1-24)/MID(25-49)/HIGH(50-74)/MAX(75+)        │
└────────┬────────────────────────────────────────────────────────────────────┘
         │ Campaign{id, threat_points, response, classification, events...}
         ▼
         ├──────────────────┬──────────────────┬──────────────────┐
         ▼                  ▼                  ▼                  ▼
┌────────────────┐ ┌────────────────┐ ┌────────────────┐ ┌────────────────┐
│  RESPONSE: LOW │  RESPONSE: MID   │  RESPONSE: HIGH  │  RESPONSE: MAX  │
│  (0-24 pts)    │  (25-49 pts)     │  (50-74 pts)     │  (75+ pts)      │
└───────┬────────┘ └───────┬────────┘ └───────┬────────┘ └───────┬────────┘
        │                 │                 │                 │
        ▼                 ▼                 ▼                 ▼
┌──────────────┐ ┌──────────────────┐ ┌──────────────┐ ┌──────────────────┐
│  WATCHLIST   │ │  HOOK NULLIFIER  │ │  DOOM SQUAD  │ │ COMMANDER        │
│  • add PID   │ │  • drop caps     │ │  • kill      │ │  CHANNEL         │
│  • add UID   │ │  • revoke net    │ │  • memory    │ │  • alert human   │
│  • add IP    │ │  • namespace     │ │    wipe      │ │  • lockdown      │
│  • hit count │ │    jail          │ │  • cred      │ │    (PARTIAL/     │
│  • auto-expire│ │  • SIGSTOP      │ │    revoke    │ │    FULL)         │
└──────────────┘ └────────┬─────────┘ └──────┬───────┘ └────────┬─────────┘
                         │                   │                  │
                    ┌────┴────┐         ┌────┴────┐         ┌────┴────┐
                    ▼         ▼         ▼         ▼         ▼         ▼
               SUCCESS    FAILURE   SUCCESS    FAILURE   LOCKDOWN   HUMAN
                         │                       │                  │
                         ▼                       ▼                  ▼
                  ┌──────────────┐         ┌──────────────┐  ┌─────────────┐
                  │ ESCALATE TO  │         │  SIT ESCAL-  │  │  ROOM 0     │
                  │ DOOM SQUAD   │         │  ATION (3+   │  │  WAR MODE   │
                  │ (auto from   │         │   hits)      │  │  (threshold)│
                  │  HookNull    │         │              │  └──────┬──────┘
                  └──────────────┘         └──────────────┘         │
                                                                     ▼
                                                          ┌──────────────────┐
                                                          │  GREEN LIGHT     │
                                                          │  CONSENSUS       │
                                                          │  (multi-room     │
                                                          │   quorum)        │
                                                          └────────┬─────────┘
                                                                   │
                                                                   ▼
                                                          ┌──────────────────┐
                                                          │  LAWGIC (ROOM 2) │
                                                          │  • issue_warrant │
                                                          │  • validate_3fa  │
                                                          │  • issue_green_  │
                                                          │    light (HMAC)  │
                                                          │  • broadcast GL  │
                                                          │    via Unix Relay│
                                                          └────────┬─────────┘
                                                                   │
                              ┌──────────────┬────────────────────┼────────────────────┐
                              ▼              ▼                    ▼                    ▼
                        ┌─────────┐  ┌─────────────┐      ┌──────────────┐      ┌─────────────┐
                        │ ROOM 0  │  │  ROOM 1     │      │  ROOM 3      │      │  ROOM 4/5   │
                        │ (SOC)   │  │  (3FA Cert) │      │  (Retrib)    │      │  (AiZone/    │
                        │ consensus│  │  validates  │      │  first resp  │      │   SIT)      │
                        │ war mode │  │  3FA for    │      │  unresolved  │      │  execute on │
                        │ lockdown │  │  LawGic     │      │  targets     │      │  GL + warrant│
                        └─────────┘  └─────────────┘      └──────────────┘      └─────────────┘
```

### 2.2 Green Light Authorization Flow (Critical Path)

```
┌─────────────────────────────────────────────────────────────────────────────┐
│                    GREEN LIGHT AUTHORIZATION CHAIN                          │
└─────────────────────────────────────────────────────────────────────────────┘

  EVIDENCE BUNDLE
       │
       ▼
┌─────────────────────────────────────────────────────────────────────────────┐
│  ERM (Evidence & Ruling Manager)                                           │
│  • Cumulative scoring (weights per item, cap 1.0)                          │
│  • Threshold: 0.75 for warrant                                             │
│  • Python ERM Server (Unix socket) OR C++ ERM (internal)                  │
└────────┬────────────────────────────────────────────────────────────────────┘
         │ score ≥ 0.75 → warrant_created
         ▼
┌─────────────────────────────────────────────────────────────────────────────┐
│  LAWGIC (Room 2) — SOLE GREEN LIGHT AUTHORITY                              │
│  1. receive_warrant(warrant_id, evidence) → stores warrant                 │
│  2. 3FA VALIDATION (all 3 required):                                       │
│     • receive_totp(session_id, valid)                                      │
│     • receive_undisputed_token(session_id, UndisputedCoin)                 │
│     • receive_flex_token(session_id, FlexToken)                            │
│     • validate_3fa(session_id) → true only if all 3 present                │
│  3. issue_warrant(session_id, target, reason, evidence_hash, ts)           │
│     → warrant_id (format: W2-<target>-<timestamp>)                         │
│  4. issue_green_light(warrant_id, mode, ts)                                │
│     → HMAC-SHA256 ruling signature                                         │
│     → ruling_id, session_id, coin_verified, flex_verified,                │
│       factors_complete, signature, issued_at, expires_at, issued_by=Judge  │
└────────┬────────────────────────────────────────────────────────────────────┘
         │ Green Light + HMAC ruling
         ▼
┌─────────────────────────────────────────────────────────────────────────────┐
│  UNIX RELAY (Enhanced) — Broadcast                                         │
│  • green_light(payload) → broadcast to all rooms (0-4)                    │
│  • AEAD encryption (ChaCha20-Poly1305)                                     │
│  • NonceStore replay protection (30s window)                              │
│  • HKDF session keys per connection                                        │
└────────┬────────────────────────────────────────────────────────────────────┘
         │
         ▼
┌─────────────────────────────────────────────────────────────────────────────┐
│  ROOM 0 — GREEN LIGHT CONSENSUS                                            │
│  • Multi-room quorum validation                                            │
│  • War mode trigger (fallen rooms ≥ threshold)                            │
│  • Federal warrant issuance                                               │
└────────┬────────────────────────────────────────────────────────────────────┘
         │ Consensus achieved
         ▼
┌─────────────────────────────────────────────────────────────────────────────┐
│  ENFORCEMENT EXECUTION                                                     │
│  • Buzzkill: zap_with_warrant(warrant_id, mode, reason)                   │
│  • Censor: enforce(target, mode, reason) — requires warrant+GL from ERM   │
│  • SIT: Room 5 special ops on 3+ escalations                              │
└─────────────────────────────────────────────────────────────────────────────┘
```

### 2.3 Room Fall & Recovery Flow

```
Room Fall Detected (Room N status → FALLEN)
       │
       ▼
LawGic.handle_room_fall(room_id, ts)
       │
       ├─→ metrics.room_falls_handled++
       ├─→ court_score += ROOM_FALL (25 pts)
       ├─→ RecoveryShard contributed (if held)
       │
       ▼
Room 0: activate_war_mode() if fallen ≥ threshold
       │
       ▼
Unix Relay: war_mode broadcast to all rooms
       │
       ▼
Room 3 (Retribution): first responder → UnresolvedTarget pipeline
       │
       ▼
If unresolved → LawGic.escalate_to_room5() → SIT deployment
```

---

## 3. AUTHORIZATION BOUNDARIES

### 3.1 Authority Matrix

| Authority | Holder | Can Issue | Can Execute | Can Override |
|-----------|--------|-----------|-------------|--------------|
| **Green Light** | **LawGic (Room 2) ONLY** | ✅ | ❌ | ❌ |
| **Warrant** | LawGic (via ERM score ≥ 0.75) | ✅ | ❌ | ❌ |
| **3FA Validation** | LawGic | ✅ | ❌ | ❌ |
| **Enforcement (Buzzkill/Censor)** | Buzzkill / Censor | ❌ | ✅ (requires warrant+GL) | ❌ |
| **Isolation (HookNullifier)** | HookNullifier | ❌ | ✅ (MID only) | ❌ |
| **Termination (DoomSquad)** | DoomSquad | ❌ | ✅ (HIGH only) | ❌ |
| **Lockdown** | CommanderChannel | ❌ | ✅ (MAX only) | ❌ |
| **War Mode** | Room 0 (threshold) / CommanderChannel | ✅ (trigger) | ❌ | ❌ |
| **Human Override** | Operator (via CommanderChannel) | ❌ | ❌ | ✅ (release lockdown) |

### 3.2 Prohibited Authority Paths (Must Not Exist)

| Prohibited Path | Why Forbidden | Current Status |
|-----------------|---------------|----------------|
| Room 0 → Green Light issuance | Sole authority = LawGic | Room 0 has consensus only |
| Room 3 → Green Light issuance | First responder only | Room 3 escalates to LawGic |
| Room 4/5 → Green Light issuance | Intelligence/Execution only | Execute on GL+warrant only |
| ERM → Green Light | Scoring only | ERM creates warrant; LawGic issues GL |
| HookNullifier → Green Light | Isolation only | MID response only |
| DoomSquad → Green Light | Termination only | HIGH response only |
| CommanderChannel → Green Light | Human interface only | MAX response + lockdown |
| Python Judge Server → bypass LawGic | Sole GL issuer | **TEST_MODE bypass EXISTS — MUST REMOVE** |
| Any component → direct process kill | Requires warrant+GL | Buzzkill/Censor require warrant+GL |

---

## 4. TRANSPORT BOUNDARIES

### 4.1 Transport Layer Responsibilities

| Layer | Responsibility | Authority |
|-------|---------------|-----------|
| **Unix Relay (Enhanced)** | Message delivery, broadcast, AEAD encryption, NonceStore replay protection, HKDF session keys | Transport only |
| **Python Judge/ERM Sockets** | External API for ruling/evidence scoring | Service interface |
| **Room-to-Room (via Relay)** | Warrant, Green Light, Alarm, War Mode | Authorized messages only |

### 4.2 Message Types (Authorized)

| Message Type | Source | Target | Authorization Required |
|--------------|--------|--------|------------------------|
| `WARRANT` | LawGic | All rooms | LawGic authority |
| `GREEN_LIGHT` | LawGic | All rooms | LawGic authority + HMAC |
| `ALARM` | Any room | All rooms | Room status = ALERT/WAR |
| `WAR_MODE` | Room 0 / Commander | All rooms | War mode active |
| `WAR_STOP` | Room 0 / Commander | All rooms | War mode ended |
| `RULING_REQUEST` | Room 1/3/4/5 | Python Judge | Valid 3FA tokens |
| `SCORE_EVIDENCE` | Any | Python ERM | Valid evidence bundle |

---

## 5. SOC & OPERATOR INTERACTION

### 5.1 SOC Panel Feeds (Room 0 → LawGic Contracts)

| SOC Widget | Data Source | Contract (from test_room2.cpp) |
|------------|-------------|--------------------------------|
| **Threat Radar** | LawGic `score_to_level()` | L1 OBSERVE(0-9) → L2 CHALLENGE(10-19) → L3 ENGAGE(20-39) → L4 GREEN_LIGHT(40-49) → L5 WARRANT(50+) |
| **Judge Status Bar** | LawGic `judge_status()` | ACTIVE → PROBATION → WAR_MODE → SUSPENDED |
| **Court Score Gauge** | LawGic `court_score()` + `decay_court_score()` | Cap 100, decay -1 per period |
| **Override Counter** | LawGic `overrides_remaining()` | 2 max, empty token rejected, 3rd rejected |
| **Verdict Feed** | LawGic `record_verdict()` + `verdict_count()` | Art.16 archive, per-room accurate |
| **Justice Log Stream** | LawGic `justice_log()` | Tamper-evident ring buffer, metrics accumulate |
| **Room Fall Alarm** | LawGic `handle_room_fall()` + `metrics.room_falls_handled` | SWARM_R3 + SWARM_R5, court_score += 25 |
| **Warrant Tracker** | LawGic `issue_warrant()` + `issue_green_light()` | Format W2-<target>-<ts>, GL requires non-empty warrant |
| **3FA Session Panel** | LawGic `receive_totp/undisputed/flex` + `validate_3fa()` | Factor-by-factor, GRANTED only when all 3 |
| **AVP Self-Destruct Feed** | LawGic `avp_out_selfdestruct()` + `set_port_state()` | Port 0 INN immovable, Port 1 seal→INN, lock_room()→AVP_IN |

### 5.2 Operator Interface (CommanderChannel)

| Operator Action | Interface | Effect |
|-----------------|-----------|--------|
| Acknowledge alert | `acknowledgeAlert(alert_id)` | Marks alert acknowledged |
| Resolve alert | `resolveAlert(alert_id, notes)` | Marks resolved with notes |
| Engage lockdown | `engageLockdown(PARTIAL/FULL, reason, campaign_id)` | Calls buzzkill lockdown via fork/execve |
| Release lockdown | `releaseLockdown()` | Calls buzzkill lockdown --release |
| View alerts | `getAlerts()/getUnacknowledged()/getCritical()` | Returns alert vectors |
| Register callback | `registerAlertCallback(fn)` | Real-time alert notifications |

---

## 6. CONTAINMENT & RESPONSE BOUNDARIES

### 6.1 Response Escalation Ladder

| Level | Threat Points | Module | Action | Authorization Required |
|-------|---------------|--------|--------|------------------------|
| **NONE** | 0 | — | Monitor | — |
| **LOW** | 1-24 | Watchlist | Track PID/UID/IP | CampaignCorrelator |
| **MID** | 25-49 | HookNullifier | Isolation (drop caps, revoke net, namespace jail, SIGSTOP, memory scrub, close sockets) | CampaignCorrelator MID campaign |
| **HIGH** | 50-74 | DoomSquad | Termination (kill, memory wipe, cred revoke, socket teardown, full termination) | CampaignCorrelator HIGH campaign OR HookNullifier failure |
| **MAX** | 75+ | CommanderChannel | Human alert + Lockdown (PARTIAL/FULL via buzzkill) | CampaignCorrelator MAX campaign OR DoomSquad failure |

### 6.2 Containment Boundaries

| Boundary | Enforced By | Mechanism |
|----------|-------------|-----------|
| **Process isolation** | HookNullifier | namespace jail, capability drop |
| **Network isolation** | HookNullifier / DoomSquad | revoke network, socket teardown |
| **Memory containment** | HookNullifier / DoomSquad | memory scrub / memory wipe |
| **Credential containment** | DoomSquad / Censor | credential revoke |
| **Process termination** | DoomSquad / Buzzkill | SIGKILL, process tree kill |
| **System lockdown** | CommanderChannel | buzzkill lockdown (PARTIAL/FULL) |
| **Green Light issuance** | LawGic ONLY | HMAC-SHA256 ruling, 3FA validation |

---

## 7. REQUIRED INTERFACES (For Implementation)

### 7.1 LawGic ↔ Unix Relay
```cpp
// LawGic → Relay
void relay_to_room_zero(const std::string& event);  // Logs only currently
// Required: broadcast Green Light, warrant, alarm via relay.green_light()/warrant()/alarm()
```

### 7.2 LawGic ↔ Python Judge Server
```cpp
// C++ → Python (Unix socket /tmp/sovereign/judge_python.sock)
// Request: {type: "RULING_REQUEST", session_id, user_id, undisputed{token,signature,expires_at}, flex{token,signature,expires_at}}
// Response: {ruling_id, session_id, coin_verified, flex_verified, factors_complete, signature, issued_at, expires_at, issued_by, room}
```

### 7.3 LawGic ↔ ERM
```cpp
// C++ ERM (internal) or Python ERM Server (Unix socket /tmp/sovereign/erm_python.sock)
// Request: {type: "SCORE_EVIDENCE", bundle_id, items[]}
// Response: {bundle_id, score, passed, threshold, item_count, timestamp}
```

### 7.4 CampaignCorrelator → Response Modules
```cpp
// getActiveCampaigns() → filter by ResponseLevel
// getCampaignsByResponse(ResponseLevel::MID) → HookNullifier.nullifyCampaign()
// getCampaignsByResponse(ResponseLevel::HIGH) → DoomSquad.doomCampaign()
// getCampaignsByResponse(ResponseLevel::MAX) → CommanderChannel.alertMAXCampaign()
```

### 7.5 HookNullifier → DoomSquad Escalation
```cpp
// HookNullifier records failure → DoomSquad.escalateFromNullifier(failed_record)
// DoomSquad executes FULL_TERMINATION with ZAP_3
```

### 7.6 Room 0 ↔ LawGic (Green Light Consensus)
```cpp
// Room 0 receives Green Light via Unix Relay broadcast
// Room 0 runs consensus (multi-room quorum)
// On consensus: Room 0 triggers enforcement via LawGic/Buzzkill/Censor
```

---

## 8. ARCHITECTURAL DECISIONS REQUIRING FOUNDER APPROVAL

| Decision | Options | Recommendation |
|----------|---------|----------------|
| **LawGic version** | 1060-line (complete) vs 494-line (orphaned) vs 58-line stub | **1060-line only** — archive others |
| **EvoFuse naming** | D1 stub / D2 8CV Hub / D4 stub | **Rename: D2→8CV_Hub, D4→LawGic, D1 stub→archive** |
| **ERM implementation** | C++ ERM + Python ERM Server vs D4 ERM stub | **Port PEU C++ ERM to D4; wire Censor** |
| **Transport** | Unix Relay only vs Unix Relay + mesh_socket enhancements | **Unix Relay + cherry-pick mesh_socket (AEAD, NonceStore, HKDF, Transfer Tokens)** |
| **8CV Topology** | PEU 8CV vs D2 Figure-8 | **PEU 8CV baseline; evaluate D2 entropy gates + HealthScorer** |
| **Room 3 Retribution** | Archive only vs integrate UnresolvedTarget pipeline | **Integrate UnresolvedTarget into LawGic predator_hunt** |
| **D4 Advanced Enforcement** | Wire Censor/BlackSeal/React/Reflex/CrossBolt | **Phase 2/3 — requires real ERM first** |
| **TEST_MODE bypass** | Remove vs keep | **REMOVE — production must validate HMAC** |
| **Hardcoded SECRET_KEY** | Keep vs environment variable | **Environment variable / key management** |
| **Socket permissions 0666** | Keep vs 0600 + service users | **0600 + service users** |

---

**ARCHITECTURE COMPLETE** — Proposed reconstruction architecture ready for Founder review. All module responsibilities, data flows, authorization boundaries, transport boundaries, SOC/Operator interaction, containment boundaries, and required interfaces documented with code-level evidence.

*Prepared by: OpenCode (Nemotron 3 Ultra)*  
*Date: 2026-12-03*  
*Authority: Founder retains sole final authority*  
*File: `/root/FlowStation-CommandCenter/repos/AI-FlowStation/reports/PEU_REPORT3_RECONSTRUCTION_ARCHITECTURE.md`*