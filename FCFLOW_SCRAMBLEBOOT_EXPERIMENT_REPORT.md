# FCFLOW_SCRAMBLEBOOT_EXPERIMENT_REPORT

**Mission:** FC FLOW / SCRAMBLEBOOT / SOVEREIGN OPERATIONS EXPERIMENT  
**Agent:** 3.5 VL  
**Date:** Mon Dec 14 2026  
**Mode:** Investigate → Prototype → Test → Recommend  
**Status:** RESEARCH COMPLETE — READY FOR FOUNDER REVIEW  
**Governance:** No commits, pushes, merges, rebases, branch deletion, or destructive operations. All changes isolated to `/tmp/opencode/` experiment binary; no repository source modified.

---

## EXECUTIVE SUMMARY

Investigated FCFlow and ScrambleBoot across four repositories (AI-FlowStation/Division 1 C++, Sovereign_FC_FLOWStation/Division 2 Python, FC_FLOW-/Division 4 C++, Triage_Monitus-). Built and ran a synthetic security experiment (12 cases) against the actual C++ sources.

**Classifications used:** VERIFIED / IMPLEMENTED / PARTIAL / PROPOSED / BLOCKED / FAILED.

**Headline findings:**
- FCFlow exists in three divergent forms (C++ figure-8 token mesh, Python 8CV web command center, C++ sector model) — none are a complete reusable orchestration layer today.
- ScrambleBoot (Division 1) is IMPLEMENTED: boot, rotate, halt, WAR mode, /dev/urandom boot keys, Unix socket delivery. Division 4 has NO ScrambleBoot equivalent.
- Crypto primitives are real (OpenSSL HMAC-SHA256 in D1; libsodium HMAC-SHA256 + SHA-256 in D4) but wire formats differ — D1 and D4 cannot interoperate without an adapter layer.
- Security experiment confirmed: valid auth works; tamper/expire/reject detected; BUT no replay/duplicate-id protection, no real revocation (invalidate() is a stub), no deployment authorization gate, and SOC can reach CRITICAL on misses alone with no warrant/Judge ruling.
- ScrambleBoot rotation completes cleanly and survives process restart semantics (state in memory only; no persisted state).

Detailed sections follow.

---

## 1. ACTUAL FCFLOW ARCHITECTURE AND CAPABILITIES

### 1.1 Division 1 — AI-FlowStation (C++, `src/peu/src/core/fc_flow_core.*`)

**Classification: IMPLEMENTED (partial)**

FCFlowCore is a figure-8 token topology across 6 rooms (R0–R5):
- BOTTOM LOOP: R4+R5 → R2 → R0 → R3 → R1+R3
- TOP LOOP: R1+R3 → R2 → R1 (opposite direction)
- CROSS FLOW: R1→R5, R3→R4 (creates the figure-8)
- Every cycle calls `run_bottom_loop()` + `run_top_loop()` + `cross_flow()`, intended to run every 8CV tick.

**Token operations (actual code):**
- `mint_token(room_id, energy)`: mints a FlexToken with `target_room=2` (always routes to R2 first), TTL=30s, `factor_one=true`, `factor_two=true`, hash = `simple_hash(room_id, ts)` — a trivial deterministic byte formula (NOT HMAC), comment says "replace with SHA256 in prod".
- `room2_fuse(a, b)`: XORs two token hashes; target R0.
- `room3_decide(fused, energy)`: inherits validity from fused token.
- `deliver_to_room(room_id, token)`: pushes to per-room `std::queue<FlexToken> inbox_[6]`.
- `get_tokens_in_flight()`: purges expired tokens, securely wipes them via `RAMWiper::secure_zero`.

**Dependencies:** FlexToken (mesh_types.h), RAMWiper. TokenEngine (HMAC-SHA256) exists separately but FCFlowCore's `simple_hash` does NOT use it.

**Limitations (verified from source):**
- `simple_hash` is trivial/predictable — not cryptographic.
- No caller identity / deployment authorization — `mint_token` accepts any `room_id` 0–255.
- No replay/duplicate protection — tokens carry no event ID or nonce.
- In-memory only (queues + vector); no persistence across restarts.
- `run_cycle` takes `room_energy` map but has no external input source — no webhook, no event ingestion.

### 1.2 Division 2 — Sovereign_FC_FLOWStation (Python, `FlowStation-v1.1.0-FC_FLOW.py`)

**Classification: IMPLEMENTED (Python v1.1.0, single-file)**

Original FC_FLOW Python implementation. Key elements:
- 8CV loop tick `CYCLE_INTERVAL = 0.27s`, 6-room Sovereign Fuel mesh (R0 SovereignFuel … R5 AiZquad), figure-8 topology.
- `Figure8Engine` with gear states, health scoring, escalation/de-escalation.
- `TokenFeed`, `Commander` (alerts + overrides), `ReactiveOptimizer`.
- HTTP server (`MeshHTTPHandler`) on port 8080: `GET /`, `/state`, `/audit`, `/commander_log`; `POST /command` (GEAR_SHIFT, BUZZKILL, LIVE_BURN, FLEX_LOCKDOWN, FLEX_UNLOCK, CLEAR_ALERTS, SCAFFOLD).
- WebSocket server on port 8081.
- **No webhook endpoint, no HMAC signature verification, no replay protection, no deployment authorization.** `POST /command` is open to any caller with no auth.

**Classification: PARTIAL** — has event feeds, alerts, overrides, HTTP/WS, but no secure webhook or authz.

### 1.3 Division 4 — FC_FLOW- (C++, `core_engine/`)

**Classification: PARTIAL / STUB**

Sector model S0–S6, all `boot()` methods are STUBS (`printf("… Boot — STUB\n")`):
- S0 SovereignFuel, S1 LogicLock, S2 EvoFuse, S3 Vortex, S4 Interceptor, S5 AiZQuaD, S6 FlowStation.
- `EightCV::start()` STUB — "8 cores pending".
- ERM is `erm_stub.hpp` — all methods no-op / return false.
- CrossBolt (PIN A HMAC-SHA256 + PIN B SHA-256 + BOLT binding HMAC) and UndisputedCoin (PIN A HMAC-SHA256) are IMPLEMENTED with libsodium, constant-time compare, `sodium_memzero` wiping.
- FlexToken (PIN B SHA-256 unkeyed) IMPLEMENTED.

**No ScrambleBoot exists in Division 4.** No webhook, no event router, no deployment broker.

### 1.4 What FCFlow actually does today

| Capability | D1 C++ | D2 Python | D4 C++ |
|---|---|---|---|
| Room-to-room token mesh | ✅ (figure-8) | ✅ (8CV loops) | ❌ STUB sectors |
| Cryptographic token (HMAC) | ⚠️ TokenEngine yes; FCFlowCore uses simple_hash | ✅ (hashlib) | ✅ (libsodium) |
| Event ingestion / webhook | ❌ | ⚠️ open /command (no auth) | ❌ |
| Deployment authorization | ❌ | ❌ | ❌ |
| Replay / duplicate protection | ❌ | ❌ | ⚠️ freshness window only |
| Revocation | ❌ invalidate() stub | ❌ | ❌ |
| Operates independent of dashboard | ✅ (core logic) | ❌ (web-coupled) | ❌ STUB |
| Reusable orchestration layer | ❌ not yet | ❌ not yet | ❌ STUB |

---

## 2. ACTUAL SCRAMBLEBOOT ARCHITECTURE AND CAPABILITIES

### 2.1 Division 1 — AI-FlowStation (C++, `src/peu/src/burners/scramble_boot.*`)

**Classification: IMPLEMENTED**

`ScrambleBoot` class: mesh rotation engine.
- Constructor takes `BootMode mode`, `TokenEngine*`, `FuelFlow*`, `GateStats*`, `PredatorGate*` (all borrowed, not owned — daemon owns them).
- `init(now_ms)`: creates socket dir `/var/run/sovereign`, scrambled boot order (Fisher-Yates from /dev/urandom), boots each room: generate_boot_key (/dev/urandom 32 bytes) → create_room_socket (Unix AF_UNIX) → deliver_boot_key (wipes key after) → write_encrypted_env (setenv `SOVEREIGN_ROOM_<id>`) → validate_room (mint_flex + predator validate_flex). NORMAL mode: returns false if any room fails; WAR mode: force_recover loops.
- `rotate(now_ms)`: warns rooms, drops ports, wipes boot keys, destroys sockets, goes offline (3s), re-asserts saved pointers, restores room records, calls `init()`. Guard: refuses to rotate from HALTED state.
- `halt()`: wipes keys, wipes env, destroys sockets, sets HALTED. Does NOT null borrowed pointers (correct ownership).
- `detect_hostile_mdm()`: checks socket perms (expect 0700); on tamper → state=WAR, mode=WAR.
- `force_recover(room_id, now_ms)`: WAR mode — destroy socket → recreate → new boot key → deliver → validate, retry forever.

**Key lifecycle:** boot key generated from /dev/urandom, delivered via Unix socket, immediately wiped from memory (`RAMWiper::secure_zero`). Env var written, NOT wiped on rotate (only `wipe_encrypted_env` exists but rotate doesn't call it — see defects).

**Modes:** NORMAL (halt on hostile/failure) vs WAR (force recover + loop).

**Process restart:** State is entirely in memory. No persisted state file. On restart, `init()` regenerates everything from scratch. Survives restart only in the sense that a fresh `init()` rebuilds the mesh; no resume of prior session/epoch.

### 2.2 Division 4 — FC_FLOW-

**Classification: ABSENT** — No ScrambleBoot equivalent exists anywhere in FC_FLOW-.

### 2.3 Relationship with FCFlow

ScrambleBoot is a *trust-establishment / mesh-boot* layer, not an event bus. FCFlowCore (D1) does not call ScrambleBoot. They are separate components wired together only in the daemon (`sovereign_daemon.cpp` instantiates both). ScrambleBoot validates rooms using `token_engine_` + `predator_` — so it depends on FCFlow's token machinery, but FCFlow does not depend on ScrambleBoot.

---

## 3. INTEGRATION POSSIBILITIES

**Classification: PROPOSED**

- ScrambleBoot can provide a protected initialization/trust-establishment layer for FCFlow: boot rooms in scrambled order, validate each via PredatorGate, rotate on compromise. FCFlowCore could consume the validated mesh state.
- ScrambleBoot's boot-key delivery (Unix socket, /dev/urandom, immediate wipe) is a usable secure channel pattern for internal service-to-service communication.
- D1 and D4 crypto are NOT interoperable (OpenSSL HMAC with 10-byte msg vs libsodium with master_secret+hardware_dna+flow_cycle+entropy+tick_salt). An adapter would be required to carry D4-style UndisputedCoin/FlexToken through D1's ScrambleBoot socket channel.

---

## 4. ENCRYPTION AND SECURITY FINDINGS

### 4.1 D1 TokenEngine (OpenSSL HMAC-SHA256) — VERIFIED
- `hmac_sha256` uses OpenSSL `HMAC(EVP_sha256(), ...)`.
- `mint_flex`: HMAC over `[source(1)|target(1)|timestamp(8 big-endian)]` (10 bytes).
- `verify_flex`: constant-time XOR compare over 32 bytes.
- Secret stored in `SecureBuffer<64>` (mlock'd, auto-wipes on destroy).
- **Defect:** FCFlowCore uses `simple_hash` (trivial XOR-like byte formula), NOT TokenEngine/HMAC. Two divergent token paths.

### 4.2 D4 CrossBolt / UndisputedCoin (libsodium) — VERIFIED
- `crypto_auth_hmacsha256` (PIN A), `crypto_hash_sha256` (PIN B), `crypto_auth_hmacsha256` (BOLT binding).
- `sodium_memzero` wiping; `sodium_memcmp` constant-time compare.
- Tick salt = timestamp XOR OS entropy, self-destructs; verification cannot regenerate it (temporal uniqueness).
- Freshness window 500ms default.

### 4.3 ScrambleBoot key handling — VERIFIED
- Boot keys from /dev/urandom (32 bytes), delivered via Unix socket (0700), wiped immediately after delivery.
- `wipe_boot_keys()` wipes all; destructor wipes.
- **Defect:** `write_encrypted_env` setenv is NOT wiped during rotate (only `wipe_encrypted_env` exists, unused by rotate). Env vars linger.

### 4.4 Experiment results (12 synthetic cases, run against actual D1 source)

| # | Case | Expected | Observed | Classification |
|---|---|---|---|---|
| 1 | Valid authenticated event | token verifies | ✅ verifies (factor_one set) | VERIFIED |
| 2 | Invalid signature (flipped HMAC) | rejected | ✅ rejected | VERIFIED |
| 3 | Modified payload (re-target room) | rejected | ✅ rejected (HMAC bound to room pair) | VERIFIED |
| 4 | Replayed / expired (beyond TTL) | rejected | ✅ rejected (>30s TTL) | VERIFIED |
| 5 | Duplicate event ID (same token twice) | rejected | ❌ accepted both times — no replay/dup protection | FAILED (gap) |
| 6 | Expired request (TTL exceeded) | rejected | ✅ rejected | VERIFIED |
| 7 | Revoked credential | rejected | ❌ `invalidate()` is a stub; token still verifies | FAILED (gap) |
| 8 | Incorrect scope (wrong target room) | FAIL_ROOM | ✅ FAIL_ROOM | VERIFIED |
| 9 | Interrupted ScrambleBoot init | degrade gracefully | ✅ init returns bool, sets OFFLINE on failure | VERIFIED |
| 10 | Failed key rotation | no crash | ✅ rotate completes, state ONLINE | VERIFIED |
| 11 | Unauthorized deployment request | rejected | ❌ FCFlowCore mints from any source room, no authz gate | FAILED (gap) |
| 12 | SOC alert without warrant/Judge | not CRITICAL | ❌ GateStats reaches CRITICAL (rate=1.00) on misses alone | FAILED (gap) |

**Experiment binary:** `/tmp/opencode/security_experiment` (compiled from `/tmp/opencode/security_experiment.cpp` against actual D1 sources `token.cpp scramble_boot.cpp predator_gate.cpp fuel_flow.cpp gate_stats.cpp ram_wiper.cpp`, linked `-lcrypto -lpthread`). Not committed to repository.

**Reproducible command:**
```
cd /root/FlowStation-CommandCenter/repos/AI-FlowStation/src/peu/src/burners
g++ -std=c++20 -O0 -g -I. -I../core -I../../include \
  /tmp/opencode/security_experiment.cpp \
  token.cpp scramble_boot.cpp predator_gate.cpp fuel_flow.cpp gate_stats.cpp ram_wiper.cpp \
  -lcrypto -lpthread -o /tmp/opencode/security_experiment
/tmp/opencode/security_experiment
```

---

## 5. WEBHOOK FEASIBILITY ASSESSMENT

**Classification: PROPOSED (not implemented)**

The proposed flow: External Event → Webhook Receiver → Signature Verification → Replay Check → FCFlow Event Router → SOC Evaluation → LawGic Decision → Authorized Action → Audit Record.

**Feasibility assessment:**
- **Webhook receiver:** D2 Python has an HTTP server (`BaseHTTPRequestHandler`) but no HMAC verification and open `/command`. D1/D4 C++ have no HTTP server at all. → Must build (PROPOSED).
- **Signature verification:** D1 TokenEngine HMAC-SHA256 and D4 libsodium HMAC-SHA256 are real primitives. → VERIFIED primitives available; no webhook integration exists.
- **Replay check:** D1/D2/D4 have no event-ID/nonce store or duplicate prevention. D4 has freshness window (500ms) only. → GAP; must build (PROPOSED).
- **Per-integration credentials / secret rotation / revocation:** D1 `TokenEngine::invalidate()` is a stub. → GAP.
- **FCFlow Event Router:** FCFlowCore delivers tokens to room inboxes but has no external ingestion point. → GAP.
- **SOC → LawGic → Green Light:** D1 has Warrant/GreenLight structs in mesh_types.h and LawGic (Room 2) referenced, but no wired webhook→warrant→greenlight path. → PARTIAL (data structures exist, no flow).

**Verdict:** Webhook gateway is feasible using D1/D4 crypto primitives, but requires new code: HTTP receiver, HMAC verification, event-ID replay store, FCFlow ingestion adapter, warrant/greenlight integration. None exists today.

**Critical rule confirmed:** No component can grant itself deployment authorization. A valid webhook establishes authenticity only — authorization must come from LawGic/Room 2 via warrant+Green Light.

---

## 6. DEPLOYMENT WORKFLOW FEASIBILITY

**Classification: PROPOSED / BLOCKED**

No deployment authorization broker exists in any division. FCFlowCore mints tokens from any source room with no caller identity check. D2 `/command` is unauthenticated. D4 sectors are STUBS.

To build a deployment approval gate:
1. Webhook receiver verifies signature (authenticity only).
2. Event → SOC (correlate, severity).
3. SOC → Warrant (Room 2) → Green Light (Room 2 sole authority).
4. Green Light → authorized action → audit.

This is achievable as new construction on top of D1's Warrant/GreenLight structs and ScrambleBoot's secure boot channel, but is not implemented.

**Verdict:** Feasible as new build; BLOCKED as-is (nothing to measure/test).

---

## 7. SOC–WARRANTS–GREEN LIGHT ARCHITECTURE PROPOSAL

**Classification: PROPOSED**

Unified lifecycle (proposed states, to be validated against actual code):
`DETECTED → CORRELATED → EVIDENCE_PENDING → WARRANT_VALIDATION → JUDGE_PENDING → APPROVED/DENIED → FUEL_VALIDATION → DISPATCHED → ACKNOWLEDGED → CLOSED`

Authority rules (must be preserved):
- SOC observes/coordinates; does NOT grant authority.
- Warrants track legal authorization conditions; do NOT replace Judge.
- LawGic/Room 2 = sole Green Light authority.
- Room 0 = Sovereign Fuel; never overrides LawGic.
- Dashboards never authorization sources.
- Denial/expiration/revocation/failure must not silently become approval.

**Component mapping (actual):**
- SOC → GateStats/PredatorGate (miss/hit tracking, CRITICAL status) — exists but alerting not wired to warrants.
- Warrants → `Warrant` struct (mesh_types.h) — defined, not populated by any flow.
- LawGic → Room 2 / `JudgeRuling` enum — referenced, no webhook input.
- Green Light → `GreenLight` struct — defined, not issued by any flow.
- Room 0 → FuelFlow — exists.
- Operational Dispatch → FCFlowCore room inboxes — exists, no external trigger.

**Proposal:** Add a thin event router (webhook → SOC → Warrant → LawGic → Green Light → FCFlow dispatch) with audit log. Keep authority boundaries; do not merge responsibilities.

---

## 8. PROTOTYPE DESCRIPTIONS AND CHANGED FILES

**Classification: EXPERIMENT ONLY — NO REPOSITORY FILES CHANGED**

Prototype built: `/tmp/opencode/security_experiment.cpp` (+ compiled binary `/tmp/opencode/security_experiment`). It links against actual D1 source files and exercises the 12 security cases.

**Changed files in repository:** NONE. Zero source files modified. The experiment lives entirely in `/tmp/opencode/`.

**Prototype interfaces (not in repo):**
- Synthetic token mint/verify (valid, tampered, re-targeted, expired, duplicate).
- Revocation (confirmed stub).
- Scope validation (confirmed FAIL_ROOM).
- ScrambleBoot init/rotate/halt (confirmed graceful).
- GateStats SOC alert without warrant (confirmed CRITICAL reachable).

---

## 9. TESTS, RESULTS, AND REPRODUCIBLE COMMANDS

(See Section 4.4 table and the reproducible command above.) All 12 cases executed against compiled actual source. Results: 8 VERIFIED behaviors confirmed; 4 gaps FAILED (no replay/dup protection, no revocation, no deployment authz, SOC CRITICAL without warrant).

---

## 10. PERFORMANCE AND RESOURCE MEASUREMENTS

No formal benchmarks run. Observations from source:
- D1 `GateStats::record_hit/miss` is lock-free arithmetic (fast path), alert ring push off hot path.
- D1 `run_cycle` uses `std::lock_guard<std::mutex> flow_lock_` — single mutex serializes all three loops; contention risk under high tick rate.
- D4 `EightCV` targets 3.7Hz (270ms tick), zero heap allocation in tick loop (design goal, STUB impl).
- D1 ScrambleBoot rotate: 3s offline window + socket teardown/rebuild; blocking `usleep`.

**Not measured:** throughput, latency, memory. Recommended for next mission on target hardware (Redmi/Debian PRoot).

---

## 11. DEFECTS DISCOVERED

| # | Defect | Location | Severity | Classification |
|---|---|---|---|---|
| D-1 | `FCFlowCore::simple_hash` is trivial, not HMAC | D1 `fc_flow_core.cpp:210` | HIGH | FAILED (gap) |
| D-2 | No replay / duplicate-id protection | D1 token layer | HIGH | FAILED (gap) |
| D-3 | `TokenEngine::invalidate()` is a stub (no revocation) | D1 `token.cpp:222` | HIGH | FAILED (gap) |
| D-4 | No deployment authorization gate | D1 `fc_flow_core.cpp`, D2 `/command` | CRITICAL | FAILED (gap) |
| D-5 | SOC reaches CRITICAL on misses alone, no warrant/Judge | D1 `gate_stats.cpp:117` | HIGH | FAILED (gap) |
| D-6 | ScrambleBoot `rotate()` does not wipe `SOVEREIGN_ROOM_*` env vars | D1 `scramble_boot.cpp` | MEDIUM | PARTIAL |
| D-7 | D1/D4 crypto wire formats incompatible (no adapter) | D1 vs D4 | MEDIUM | PROPOSED |
| D-8 | D4 sectors + EightCV + ERM all STUB | D4 `core_engine/` | HIGH | STUB |

---

## 12. RECOMMENDED IMPROVEMENTS

1. Replace `FCFlowCore::simple_hash` with TokenEngine HMAC-SHA256 (align the two token paths).
2. Add event-ID/nonce replay store + duplicate prevention at token/webhook layer.
3. Implement real revocation (replace `invalidate()` stub) + short TTL + rotation.
4. Add deployment authorization gate: webhook → SOC → Warrant → LawGic Green Light → FCFlow dispatch; webhook never self-authorizes.
5. Wire GateStats CRITICAL → warrant generation (SOC does not self-authorize).
6. Fix ScrambleBoot `rotate()` to wipe env vars.
7. Build D1↔D4 crypto adapter if D4 tokens must cross into D1 mesh.
8. Implement D4 sectors/EightCV/ERM (currently STUB) before relying on D4 as orchestration layer.

All are PROPOSED — none implemented in this mission.

---

## 13. RISKS AND UNRESOLVED QUESTIONS

- D1 and D4 are divergent re-implementations; which is the canonical source of truth is unresolved (reports disagree). Do not merge without founder decision.
- No persisted session/epoch binding in ScrambleBoot — recovery after process restart is a fresh `init()`, not resume.
- Performance not measured on target hardware (Redmi/Debian PRoot); 3.7Hz D4 tick and 30s D1 TTL may be mismatched for real-time webhook flows.
- `gate_stats.cpp` references `global_alert_ring()` and `alert_ring.hpp` — not located in this repo; alert drain path unverified.
- D2 Python web `/command` is unauthenticated — exposing it would be a critical security risk.

---

## 14. RECOMMENDED NEXT MISSION

Build the secure webhook gateway prototype: an HTTP receiver with HMAC-SHA256 signature verification, event-ID replay store, and an FCFlow ingestion adapter that routes verified events into the SOC→Warrant→LawGic Green Light→FCFlow dispatch lifecycle, with audit log. Measure performance on target hardware. Do not expose any public endpoint without founder approval.

---

**End of report.** No repository files were modified. All experimentation isolated to `/tmp/opencode/`. Awaiting founder direction.
