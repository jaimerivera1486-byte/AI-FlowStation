# Doom Squad Architecture & Responsibility Map

**Classification:** SEU PoC — Development Investigation  
**Date:** 2026-12-04  
**Authority:** Founder — Sole Final Decision-Maker  
**Status:** COMPLETE — Evidence-based architecture recovery

---

## 1. EXECUTIVE SUMMARY

**Doom Squad is NOT a separate enforcement team.** It is the operational identity of **Room 5 SIT (Special Intel & Tactics)**.

The name "Doom Squad" appears in source comments as the room's call sign:
- `ROOM_NAMES[] = {"Sovereign Fuel", "CypheReignTrigger", "16_LawGic", "Retribution Force", "AiZone Contr", "SIT Doom Squad"}`
- Room 5's SIT extension implements the complete Doom Squad capability set

---

## 2. DOOM SQUAD (ROOM 5 SIT) — COMPONENT MAP

### 2.1 Core Identity
| Attribute | Value |
|-----------|-------|
| **Room Number** | 5 |
| **Room Name** | SIT Doom Squad |
| **Port** | 7777 (Phantom Terminal) / 7778 (Coin Forge) |
| **Base Class** | RoomCore (shared with Rooms 1,3,4) |
| **Extension** | Room5SIT (sit.cpp/hpp — 776/212 lines) |

### 2.2 Subsystem Architecture

```
┌─────────────────────────────────────────────────────────────────────┐
│                    ROOM 5 — SIT DOOM SQUAD                          │
├─────────────────────────────────────────────────────────────────────┤
│                                                                     │
│  ┌──────────────────┐  ┌──────────────────┐  ┌──────────────────┐  │
│  │ PHANTOM TERMINAL │  │   COIN FORGE     │  │  PINCH DEFENSE   │  │
│  │   (Port 7777)    │  │   (Port 7778)    │  │  (Rate Limit)    │  │
│  ├──────────────────┤  ├──────────────────┤  ├──────────────────┤  │
│  │ • Fake Ubuntu    │  │ • 32-byte entropy│  │ • 10 req/3s      │  │
│  │ • Logs all cmds  │  │ • HMAC-SHA256    │  │ • BLACKOUT mode  │  │
│  │ • Trip wire @ 3  │  │ • Rotation on    │  │ • Blacklist IP   │  │
│  │   hostile cmds   │  │   demand         │  │ • Tag Room 3     │  │
│  └────────┬─────────┘  └────────┬─────────┘  └────────┬─────────┘  │
│           │                     │                     │            │
│           └─────────────────────┼─────────────────────┘            │
│                                 ▼                                  │
│                    ┌────────────────────────┐                      │
│                    │   RAT INTEL REGISTRY   │                      │
│                    │  • threat_ip           │                      │
│                    │  • command_log[]       │                      │
│                    │  • escalation_attempts │                      │
│                    │  • destructive_attempts│                      │
│                    │  • trip_wire_activated │                      │
│                    │  • room3_tagged        │                      │
│                    └───────────┬────────────┘                      │
│                                │                                    │
│              ┌────────────────┼────────────────┐                   │
│              ▼                ▼                ▼                   │
│       ┌─────────────┐ ┌─────────────┐ ┌─────────────┐             │
│       │  ROOM 3     │ │  ROOM 2     │ │  ROOM 0     │             │
│       │  (BLACKSEAL)│ │  (JUDGE)    │ │  (FUEL HUB) │             │
│       │  tag_room3_ │ │ send_intel_ │ │ sit_heart   │             │
│       │  blackseal()│ │ to_judge()  │ │ beat()      │             │
│       └─────────────┘ └─────────────┘ └─────────────┘             │
│                                                                     │
└─────────────────────────────────────────────────────────────────────┘
```

---

## 3. SUBSYSTEM DETAILS

### 3.1 Phantom Terminal (Honeypot)
**File:** `sit.cpp` lines 117-373

| Aspect | Implementation |
|--------|----------------|
| **Listener** | TCP socket on port 7777, `accept()` loop with 1s timeout |
| **Persona** | `root@prod-db-01:~# ` (Ubuntu 22.04 LTS) |
| **Banner** | Full fake login banner with timestamp |
| **Command Handling** | Strips CR/LF, logs to `rat_registry_[ip].command_log` |
| **Intel Feed** | Every command → `send_intel_to_judge()` (Unix socket to Room 2) |
| **Hostile Detection** | Keywords: `su`, `sudo`, `passwd`, `ssh`, `wget`, `curl`, `python`, `perl`, `ruby`, `nc`, `netcat`, `bash -i` |
| **Destructive Detection** | Keywords: `rm`, `chmod`, `chown`, `mkfs`, `dd if`, `shred` |
| **Trip Wire** | 3 consecutive hostile/destructive → disconnect + tag Room 3 |
| **Response** | Fake but convincing shell output (`ls`, `whoami`, `id`, `pwd`, `uname`, `ifconfig`, `ps aux`, `history`) |
| **Blacklist Check** | Checks `blacklist_` vector before accepting connection |

### 3.2 Coin Forge (Cryptographic Token Rotation)
**File:** `sit.cpp` lines 437-563

| Aspect | Implementation |
|--------|----------------|
| **Algorithm** | 32-byte entropy via `std::mt19937_64` + HMAC-SHA256 |
| **Format** | `COIN_` + 4×16 hex chars = 68 chars total |
| **Active Coin** | Single active `CoinRecord` with rotation count |
| **History** | `coin_history_` vector archives rotated coins |
| **Listener** | TCP socket on port 7778 (localhost only) |
| **Protocol** | `CMD:FETCH_COIN` → returns `COIN_ACK:<coin>`<br>`CMD:ROTATE` → rotates coin, returns `ROT_OK` |
| **Rotation** | Archives old, mints new, increments `rotation_count` |

### 3.3 Pinch Defense (Application-Layer Rate Limiting)
**File:** `sit.cpp` lines 568-624

| Aspect | Implementation |
|--------|----------------|
| **Window** | 3 seconds (3000ms) |
| **Threshold** | 10 requests (`PINCH_WINDOW_SIZE`) |
| **History** | `pinch_history_` deque (max 15 records) |
| **Action on Trigger** | `trigger_blackout()` → `blackout_mode_=true` + blacklist IP + `tag_room3_blackseal()` |
| **Scope** | Application level — no root/iptables needed |
| **Blacklist** | `blacklist_` vector, checked on every connection |

### 3.4 Room 3 BLACKSEAL Tag
**File:** `sit.cpp` lines 629-668

| Aspect | Implementation |
|--------|----------------|
| **Trigger** | Trip wire (3 hostile) OR Pinch blackout OR Room 4 escalation (score ≥ 700) |
| **Transport** | Unix socket to `/var/run/sovereign/room_3.sock` (AF_UNIX) |
| **Payload** | `ROOM:5|CMD:FORCE_PURGE|TARGET:<ip>|REASON:<reason>` |
| **Timeout** | 500ms connect + send timeout |
| **Metrics** | `sit_metrics_.room3_tags++` |

### 3.5 Room 2 Judge Intel Feed
**File:** `sit.cpp` lines 673-707

| Aspect | Implementation |
|--------|----------------|
| **Trigger** | Every RAT command + every escalation from Room 4 |
| **Transport** | Unix socket to `/var/run/sovereign/room_2.sock` (AF_UNIX) |
| **Payload** | `ROOM:5|CMD:LOG_RAT|IP:<ip>|PAYLOAD:<command>` |
| **Timeout** | 500ms |
| **Metrics** | `sit_metrics_.intel_reports_sent++` |

### 3.6 Room 4 Escalation Reception
**File:** `sit.cpp` lines 66-111

| Aspect | Implementation |
|--------|----------------|
| **Input** | `receive_escalation(target_id, target_ip, threat_score, reason, now_ms)` |
| **Critical Threshold** | Score ≥ 700 → immediate `tag_room3_blackseal()` |
| **Intel Feed** | Always forwards to Room 2 Judge |
| **Registry** | Creates/updates `rat_registry_[target_ip]` with `room3_tagged` flag |

### 3.7 Flex Beacon (Heartbeat to Room 0)
**File:** `sit.cpp` lines 713-746

| Aspect | Implementation |
|--------|----------------|
| **Interval** | 5 seconds |
| **Transport** | TCP to Room 0 (port 5555, localhost) |
| **Payload** | `FLEX_BEACON|RM:5|STATUS:HEALTHY|COIN_ACTIVE:TRUE|RATS:<n>|BLACKOUT:<T/F>` |
| **Purpose** | Liveness proof to FUEL hub (Room 0) |

---

## 4. DOOM SQUAD METRICS (Telemetry)

```cpp
struct SITMetrics {
    std::atomic<uint64_t> rats_trapped         {0};
    std::atomic<uint64_t> rats_dropped         {0};
    std::atomic<uint64_t> commands_logged      {0};
    std::atomic<uint64_t> room3_tags           {0};   // BLACKSEAL tags
    std::atomic<uint64_t> room4_escalations    {0};
    std::atomic<uint64_t> coin_rotations       {0};
    std::atomic<uint64_t> pinch_blackouts      {0};
    std::atomic<uint64_t> intel_reports_sent   {0};
    std::atomic<int64_t>  last_rat_ms          {0};
};
```

---

## 5. AUTHORITY BOUNDARIES

### 5.1 What Doom Squad CAN Do
| Action | Authority Source |
|--------|------------------|
| Operate phantom terminal honeypot | Inherent to Room 5 role |
| Mint/rotate cryptographic coins | Inherent to Room 5 role |
| Rate-limit connections (pinch defense) | Inherent to Room 5 role |
| Tag Room 3 for hard response (BLACKSEAL) | Delegated by architecture |
| Feed intel to Room 2 Judge | Required by architecture |
| Send heartbeat to Room 0 | Required by architecture |
| Receive escalations from Room 4 | Required by architecture |

### 5.2 What Doom Squad CANNOT Do
| Action | Reason |
|--------|--------|
| Issue Warrants | Sole authority of Room 2 (Judge/LawGic) |
| Issue Green Lights | Sole authority of Room 2 (Judge/LawGic) |
| Execute enforcement (ZAP) | Requires Warrant + Green Light via ERM/Buzzkill |
| Command Room 4/5 | Only Room 3 in COMMANDING mode |
| Access master secrets | Only Room 0/1 have master secret access |
| Override Judge | Judge is sole Green Light authority |

### 5.3 No Competing Authority
**Verified:** Doom Squad (Room 5 SIT) does not create competing authority:
- No warrant issuance
- No Green Light issuance
- No direct enforcement execution
- All hard responses route through Room 3 (Retribution)
- All intel routes to Room 2 (Judge)
- All liveness routes to Room 0 (FUEL hub)

---

## 6. INTEGRATION POINTS FOR SEU PoC

### 6.1 Required Connections
| Connection | Protocol | Purpose |
|------------|----------|---------|
| Room 5 → Room 3 | AF_UNIX socket | BLACKSEAL tag |
| Room 5 → Room 2 | AF_UNIX socket | Intel feed (RAT commands, escalations) |
| Room 5 → Room 0 | TCP localhost:5555 | Flex beacon heartbeat |
| Room 4 → Room 5 | Function call / IPC | Escalation with threat score |
| Room 5 → Room 5 | TCP localhost:7778 | Coin forge listener |

### 6.2 Mock/Stub Requirements for PoC
| External Dependency | PoC Implementation |
|---------------------|-------------------|
| Room 0 (FUEL hub) | Mock TCP server on :5555 |
| Room 2 (Judge) | Mock Unix socket server |
| Room 3 (Retribution) | Mock Unix socket server |
| Room 4 (AiZone) | Direct function call in test |
| PredatorGate/TokenEngine | Real implementations (shared) |

---

## 7. CONCLUSION

**Doom Squad = Room 5 SIT (Special Intel & Tactics)** — a single room with four specialized subsystems:
1. **Phantom Terminal** — Honeypot intelligence gathering
2. **Coin Forge** — Cryptographic token rotation service
3. **Pinch Defense** — Application-layer rate limiting
4. **BLACKSEAL Tag** — Escalation path to Room 3 hard response

**No separate enforcement authority.** All enforcement flows through Judge (Room 2) → Warrant/Green Light → ERM → Buzzkill.

---

*Prepared by: SEU PoC Development Agent*  
*Date: 2026-12-04*  
*Authority: Founder retains sole final authority*  
*File: `/root/FlowStation-CommandCenter/repos/AI-FlowStation/seu_poc/DOOM_SQUAD_ARCHITECTURE.md`*