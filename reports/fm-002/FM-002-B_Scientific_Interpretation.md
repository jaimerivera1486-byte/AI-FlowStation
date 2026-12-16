# FM-002-B: Scientific Interpretation of Founder's Concepts

**Mission**: FM-DEMON-002 — SPECULATIVE TECHNOLOGY RESEARCH & INNOVATION  
**Project**: FLOW-MISSION  
**Research Subject**: 8CV — Eight Core Velocity  
**Report**: FM-002-B — Scientific Interpretation of Founder's Concepts  
**Research Mode**: OPEN SCIENTIFIC INVESTIGATION — READ-ONLY  
**Authority**: Founder / Sole Final Decision Authority  
**Date**: 2026-12-14  

---

## 1. EXECUTIVE SUMMARY

This report provides a scientific interpretation of the founder's concepts: "8CV — Eight Core Velocity" and "Flow Supply / Ecosystem Reactive Mesh." The founder's concepts are treated as design hypotheses, not proven facts. Each concept is mapped to established computer science, its scientific validity is assessed, and the gaps between the founder's description and established science are identified.

**Governing principle**: The founder's concepts are preserved in name and intent. Nothing is presented as proven science. Gaps are explicitly identified.

---

## 2. FOUNDER'S CONCEPTS — DEFINITIONS

Based on source code and documentation in the AI-FlowStation / Sovereign_PEU repositories:

### 2.1 8CV — Eight Core Velocity (Sovereign_PEU, `src/peu/src/core/eight_cv.cpp/hpp`)

**Claimed properties (from source comments and code):**
- "8 Core Velocity Engine — The heartbeat of the sovereign mesh"
- "Tick: 0.27 seconds — live reactive"
- "Each room: 300 units energy"
- "Stabilizer tax: 50 per room per tick"
- "Total mesh capacity: 1,800 units (6 x 300)"
- Pipeline: replenish → flow (FCFlowCore figure-8) → stabilize → validate (tokens)
- Claims "8 concurrent encode/decode loops at 3.7Hz heartbeat" and "zero heap allocation in tick loop" (from header comments)

**Actual implementation status (verified from source):**
- `EightCV::tick()` runs a pipeline: replenish energy, `flow_.run_cycle()`, `stabilizer_.stabilize()`, `bank_.background_refill()`, `validate_tokens()`, `check_room_health()`
- `tick_count_` increments per tick; grace period of 15 ticks (~4 seconds at 0.27s)
- `validate_tokens()` iterates `flow_.get_tokens_in_flight()` and calls `token.is_alive(now_ms)`
- `check_room_health()` checks if `room_energy_[r] < ROOM_CRITICAL_THRESH (50)`
- `grace_ticks_` is a plain `uint8_t`, not atomic
- `tick()` holds no lock during replenish (replenish has its own lock)
- **No 8 concurrent loops exist.** The "8 core velocity" claim is not implemented.
- `tick()` is a single-threaded loop (blocking or async detached thread)
- **No heap allocation in tick loop claim is FALSE** — `std::map` operations in `replenish_energy()` and `check_room_health()` allocate

**Verdict:** The name "8 Core Velocity" is NOT implemented as 8 concurrent loops. The actual implementation is a single-threaded tick loop with a figure-eight token flow (FCFlowCore). The name is aspirational/marketing, not an implemented architecture.

---

### 2.2 FCFlowCore — Figure-8 Token Flow

**Source:** `src/peu/src/core/fc_flow_core.cpp`

**Actual implementation:**
- `run_cycle()` calls `run_bottom_loop()`, `run_top_loop()`, `cross_flow()`
- Bottom loop: R4+R5 → R2 → R0 → R3 → R1+R3 (figure-8 bottom)
- Top loop: R1+R3 → R2 → R1 (top)
- Cross flow: R1↔R3 crossover
- `mint_token(room_id, energy)` creates FlexToken
- `deliver_to_room(room_id, token)` puts token in room inbox
- `is_alive(now)` checks token validity (timestamp-based)

**Assessment:** This IS a genuine figure-eight dataflow pattern. Rooms act as nodes, FlexTokens as data tokens, UnixRelay/Unix domain sockets as transport. This matches the tagged-token dataflow model (Section 3 of Report A).

---

### 2.3 ERM — Ecosystem Reactive Mesh

**Source:** `src/peu/src/burners/erm.cpp/hpp`

**Core functions:**
- `detect(IncidentType, target_id, threat, evidence, now_ms)` → incident_id
- `receive_warrant(warrant, now_ms)` / `has_warrant(target_id, now_ms)` / `get_warrant(target_id)`
- `receive_green_light(gl, now_ms)` / `has_green_light(target_id, now_ms)` / `mark_executed(target_id, now_ms)`
- `zero_tolerance_check(type, target_id, now_ms)` → VerdictLevel
- `command_room(target_room, command, now_ms)` — Room Zero only
- `push_update(target_rooms, payload, len, now_ms)` / `receive_update(update, now_ms)` — Room Zero evolution push
- `verify_warrant_hmac(warrant, now_ms)` / `verify_green_light_hmac(gl, now_ms)` — HMAC validation
- `replay_cache_` (10,000 entries, 1 hour TTL) — replay protection
- `detect_rate_limiter_` — rate limiting

**Assessment:** ERM is a real, implemented evidence arbitration and warrant/Green Light store with HMAC validation and replay protection. It is the "evidence store" of the ecosystem.

---

### 2.4 Buzzkill

**Source:** `src/peu/src/burners/buzzkill.cpp/hpp`

**Core functions:**
- `execute(target_id, mode, reason, now_ms)` → BuzzResult
- Validates `erm_->has_warrant()` AND `erm_->has_green_light()` before executing
- Returns `NO_WARRANT` if either missing (fail-closed)
- Records `ZapRecord` with target, warrant_id, green_light_id, mode, result, timestamps
- SIT escalation at 3 zaps (ZAP_ESCALATE_AT = 3)
- `execute_zero_tolerance()` — self-defense without warrant

**Assessment:** Real enforcement engine with fail-closed validation. Requires BOTH warrant AND Green Light before executing. This is the enforcement authority boundary.

---

### 2.5 UnixRelay — IPC Transport

**Source:** `src/peu/src/relay/unix_relay.cpp/hpp`

**Core functions:**
- AF_UNIX socket per room (`/var/run/sovereign/roomN.sock`)
- `broadcast(type, payload)` — loops target 0 to 4 (excludes Room 5)
- `send_to(target, type, payload)` — connects to target room socket
- `sign_wire_message()` / `verify_wire_message()` — HMAC-SHA256 with KEK
- KEK derived via HKDF-SHA256 from master secret (Order 05)

**Assessment:** Real IPC transport with HMAC-SHA256 authentication. Bug: broadcast excludes Room 5 (target <= 4 instead of <= 5). KEK provides message authentication.

---

### 2.6 LawGic (Room 2 — Judge)

**Source:** `src/peu/src/rooms/room2_lawgic/room_core.cpp`

**Core functions:**
- 3FA validation → `issue_warrant()`, `issue_green_light()`
- Threat scoring L1-L5
- Room Fall detection
- `predator_hunt(ts)` — called from daemon main loop
- `drop_hostile(room_id, reason, ts)` — hostile room drop
- `get_erm()`, `get_buzzkill()` — accessors

**Assessment:** Real Judge authority. Sole Green Light authority. 3FA validation, warrant/GL issuance, threat scoring, Room Fall handling.

---

### 2.7 AuthFlow — 3FA Authentication

**Source:** `src/peu/src/auth/auth_flow.cpp`

**Core functions:**
- `request_auth(user_id, email, location_hint)` → session_id
- `request_ruling(undisputed, flex)` → AuthJudgeRuling via JudgeBridge
- `AuthUndisputedToken.valid()` — requires token_data, signature, not expired, issued_by_room == 3
- `AuthFlexToken.valid()` — requires token_data, signature, not expired, issued_by_room == 4
- `AuthJudgeRuling.valid()` — requires ruling_id, signature, not expired, coin_verified, flex_verified, factors_complete
- `AuthTOTPPass.valid()` — 6-digit TOTP, patrol_token, signature, not expired, issued_by_room == 0

**Assessment:** Real 3FA authentication flow with three token types (Undisputed, Flex, TOTP). JudgeBridge relays to Python Judge server for ruling.

---

## 3. SCIENTIFIC INTERPRETATION OF 8CV

### 3.1 What 8CV Claims to Be

The name "8 Core Velocity" and comments suggest:
- 8 parallel cores processing in a figure-eight pattern
- 0.27s tick (3.7Hz heartbeat)
- 300 energy units per room, 50 stabilizer tax, 250 net active
- Zero heap allocation in tick loop
- Deterministic rejection + crypto validation at 700k+ ops/sec

### 3.2 What 8CV Actually Is

| Claimed | Actual | Gap |
|---------|--------|-----|
| 8 concurrent encode/decode loops | Single-threaded tick loop | Not implemented |
| 3.7Hz heartbeat | 0.27s tick (~3.7Hz) — matches | Verified |
| Zero heap allocation in tick loop | std::map operations allocate on heap | False claim |
| Deterministic rejection + crypto validation at 700k+ ops/sec | validate_tokens() iterates tokens in flight; no benchmark evidence of 700k ops/sec | Unverified |
| Figure-eight topology | FCFlowCore figure-8 bottom/top/cross flow | Verified — real implementation |

**Scientific Interpretation:** 8CV is best understood as a **single-threaded tick-driven dataflow engine** with a figure-eight token routing topology (FCFlowCore). The "8 Core Velocity" name refers to the figure-eight topology (8 rooms in figure-eight pattern), not 8 CPU cores. The "velocity" comes from the 0.27s tick rate and the deterministic token flow, not from parallel execution.

**Scientific validity:** The figure-eight dataflow pattern is a legitimate architecture (verified in Division 4 source). The 0.27s tick is a fixed-rate heartbeat (real-time systems concept). The "zero heap allocation" claim is false. The "8 core" name is misleading — it refers to 8 rooms, not 8 CPU cores.

---

## 4. SCIENTIFIC INTERPRETATION OF FLOW SUPPLY / ECOSYSTEM REACTIVE MESH

### 4.1 What Flow Supply Claims to Be

"Ecosystem Reactive Mesh — Predator Mode. Room Zero = Apex Predator — owns the mesh. All rooms report to Judge — separation of powers. Zero tolerance — room fall + account takeover."

### 4.2 What ERM Actually Implements

| Component | Implementation | Scientific Basis |
|-----------|---------------|------------------|
| Warrant store | `warrants_[64]` array | Finite-capacity cache |
| Green Light store | `greenlights_[32]` array | Finite-capacity cache |
| Incident store | `incidents_[128]` array | Fixed-size event log |
| Watchlist | `watchlist_[64]` array | Fixed-size watchlist |
| Replay cache | `ReplayCache(10000, 3600000)` | 10k entries, 1-hour TTL |
| HMAC verification | `verify_warrant_hmac()`, `verify_green_light_hmac()` | HMAC-SHA256 |
| Rate limiting | `RateLimiter(100, 60s)` | Token bucket |
| Rate limiter | Token bucket algorithm | Classic network traffic shaping |

**Assessment:** ERM is a real, bounded-capacity evidence store with HMAC validation and replay protection. The fixed-size arrays (64 warrants, 32 GLs, 128 incidents, 64 watchlist) are fixed-capacity caches with no eviction policy beyond "full = reject." This is a simple fixed-capacity cache, not an adaptive one.

**Assessment of "Ecosystem Reactive Mesh":** The name suggests a reactive mesh of rooms reporting to a central store (ERM) with Room Zero (Apex Predator) as owner. This maps to:
- Star topology: Rooms report to Room 0 (Apex Predator / Room 2 LawGic)
- Centralized evidence store: ERM
- Cross-room communication: UnixRelay (HMAC-signed)
- Predator state machine: DORMANT → WATCHING → HUNTING → STRIKING → EVOLVED (5 states)

**Scientific validity:** The architecture is real and implemented. The "Ecosystem Reactive Mesh" name describes the actual architecture (rooms reporting to central ERM via UnixRelay). The "Predator Mode" is a state machine metaphor, not a scientific claim.

---

## 5. SYNTHESIS: 8CV + ERM + Buzzkill + UnixRelay

The complete authority chain, verified from source:

```
Request → Evidence (ERM detect) → ERM (warrant store) → LawGic (Green Light) → Buzzkill (validate warrant+GL → execute)
                                                                    ↑
                              Room 0 (Apex Predator) ← collects GL copies, issues federal warrants
                              UnixRelay (HMAC-SHA256 IPC) connects all rooms
```

This is a coherent architecture:
1. **Detection:** ERM detects incidents (token invalid, replay, pattern suspect, room fall, etc.)
2. **Warrant:** LawGic issues warrants based on 3FA validation and threat scoring
3. **Green Light:** LawGic issues Green Lights
4. **Enforcement:** Buzzkill validates warrant+GL via ERM, then executes (fail-closed)
5. **Communication:** UnixRelay broadcasts warrants/GLs/alarms with HMAC-SHA256 authentication
6. **Oversight:** Room 0 (Apex Predator) collects GL copies, issues federal warrants, monitors room status

**Scientific validity:** This is a coherent, implemented authority chain. Each component has a clear responsibility and interface. The authority boundaries are explicit (LawGic = sole GL authority, Buzzkill = fail-closed enforcement, ERM = passive store, UnixRelay = authenticated transport).

---

## 6. GAP BETWEEN CLAIMED AND ACTUAL

| Claimed in comments/docs | Actual implementation | Verdict |
|--------------------------|----------------------|---------|
| "8 Core Velocity" — 8 concurrent cores | Single-threaded tick loop, 6 rooms | **MISREPRESENTED** — name refers to 6 rooms in figure-eight, not 8 cores |
| "3.7Hz heartbeat" | 0.27s tick = 3.7Hz | **VERIFIED** |
| "Zero heap allocation in tick loop" | std::map allocations in replenish/check_room_health | **FALSE** |
| "700k+ ops/sec crypto validation" | No benchmark evidence; test_stress_bench shows 100% crypto failures | **UNVERIFIED / FALSE** |
| "Deterministic rejection + crypto validation" | HMAC-SHA256 in UnixRelay, ERM HMAC validation | **VERIFIED** (but not at claimed throughput) |
| Figure-eight topology | FCFlowCore figure-8 bottom/top/cross flow | **VERIFIED** |
| Room 0 = Apex Predator owns mesh | Room 0 init, key vault, federal warrants, war mode | **VERIFIED** |

**Overall assessment:** The architecture is real and coherent, but the marketing language ("8 Core Velocity," "zero heap allocation," "700k+ ops/sec") overstates the actual implementation. The core architecture (figure-eight token flow, HMAC-authenticated IPC, fail-closed enforcement, HMAC-validated warrants/GLs) is real and well-implemented.

---

## 11. SOURCE EVIDENCE INDEX

| Ref | File | Repository | Commit |
|-----|------|------------|--------|
| R-01 | `src/peu/src/core/eight_cv.cpp/hpp` | AI-FlowStation | `9f0d98f` |
| R-02 | `src/peu/src/core/fc_flow_core.cpp/hpp` | AI-FlowStation | `9f0d98f` |
| R-03 | `src/peu/src/burners/erm.cpp/hpp` | AI-FlowStation | `9f0d98f` |
| R-04 | `src/peu/src/burners/buzzkill.cpp/hpp` | AI-FlowStation | `9f0d98f` |
| R-05 | `src/peu/src/relay/unix_relay.cpp/hpp` | AI-FlowStation | `9f0d98f` |
| R-06 | `src/peu/src/rooms/room2_lawgic/room_core.cpp` | AI-FlowStation | `9f0d98f` |
| R-07 | `src/peu/src/auth/auth_flow.cpp` | AI-FlowStation | `9f0d98f` |
| R-08 | `src/peu/src/auth/judge_bridge.cpp` | AI-FlowStation | `9f0d98f` |
| R-09 | `FM-002-A_Literature_Review.md` | AI-FlowStation reports/fm-002 | Current |

---

**End of Report FM-002-B — Scientific Interpretation of Founder's Concepts**

**Key conclusion: 8CV is a real figure-eight dataflow token engine (6 rooms, not 8 cores). Flow Supply/ERM is a real evidence store with HMAC validation. The "8 Core Velocity" and "zero heap allocation" claims are marketing, not engineering fact. The architecture is coherent and implemented, but over-marketed.**

**Next: FM-002-C — 8CV Technology Opportunity Map**