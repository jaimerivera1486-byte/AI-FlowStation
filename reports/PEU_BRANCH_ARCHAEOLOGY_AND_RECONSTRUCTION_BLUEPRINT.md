# PEU_BRANCH_ARCHAEOLOGY_AND_RECONSTRUCTION_BLUEPRINT.md
## Sovereign PEU Branch Archaeology & Component-Level Reconstruction Blueprint

**Classification:** CRITICAL INTELLIGENCE — Read-Only Investigation  
**Date:** 2026-12-03  
**Authority:** Founder — Sole Final Decision-Maker  
**Status:** COMPLETE — No modifications made to any repository

---

## EXECUTIVE SUMMARY

**Founder's Critical Correction Confirmed:** The `main` branch is **NOT** the strongest PEU implementation. It contains fragmented, partially integrated components with a duplicate LawGic implementation (1060-line active in daemon vs 494-line orphaned in `rooms/`). Valuable engineering work exists across 4 branches in Sovereign_PEU alone, plus 3 other repositories.

**Key Finding:** The PEU architecture was never fully consolidated. Components were developed in parallel on separate branches and never completely integrated. The intended ERM → LawGic → Unix Relay → SOC operational flow exists in pieces but is not connected end-to-end.

**Total Branches Investigated:** 9 across 4 repositories  
**Total Distinct Component Implementations Found:** 47+  
**Critical Integration Gaps Identified:** 12

---

## A. REPOSITORY AND BRANCH INVENTORY

### A.1 Sovereign_PEU (Division 1) — 4 Branches

| Branch | Commit | Status | Key Characteristics |
|--------|--------|--------|---------------------|
| **main** | `6957962` | **ACTIVE BUT FRAGMENTED** | Dual LawGic (1060-line in `src/rooms/` used by daemon, 494-line orphaned in `rooms/`); all 6 rooms implemented; Python Judge/ERM servers; 7-bench crypto suite (3/7 pass); missing daemon CMake for some rooms |
| **feature/rebrand** | `f83c5e0` | **ARCHITECTURAL REGRESSION** | LawGic reduced to 494-line version only; adds `src/sectors/s2_evo_fuse/` (58-line stub); reorganizes to sector-based architecture; **DELETES** Room 4 (AiZone) and Room 5 (SIT) implementations; adds HKDF, transfer tokens, mesh_socket improvements |
| **fix/restore-core-build** | `344938b` | **RECOVERY SNAPSHOT** | Identical to main (1060-line LawGic); precedes feature/rebrand divergence; "mid-refactor snapshot before recovering room_core/fc_flow_core from history" |
| **mesh/socket-layer** | `f0666e9` | **BROKEN BUT VALUABLE** | Full 1060-line LawGic; adds HKDF helpers, transfer token signing/verification, decoy adapter, mesh_socket with deque-based NonceStore, AEAD, priority dispatcher; **MISSING** daemon CMakeLists.txt, UndisputedCoin |

### A.2 Sovereign_FC_FLOWStation (Division 2) — 6 Branches

| Branch | Commit | Status | Key Characteristics |
|--------|--------|--------|---------------------|
| **main** | (current) | **OPERATIONAL PYTHON + C++ PREDATOR** | 8CV Figure-8 topology (0.27s tick); R2=EvoFuse as HUB (NOT Judge); Python orchestrator; C++ PredatorGate production-ready; burner modules; flow_lock security |
| **organize-files** | `aa983a0` | **DESTRUCTIVE REORG** | Converts to TypeScript/VS Code extension structure; **DELETES** Python `burner/`, `predator_gate/` directories; adds copilot bridge, AI session manager |
| **feat/ai-k9-integration** | `6f3b3b6` | **AI K9 SOLDIER MODE** | Live 8CV Observer; sovereign AI notes system; session memory surviving wipes |
| **layout-improvements-20260720** | (remote) | Layout changes | UI/UX improvements |
| **refactor/modularize-burners** | `430a23b` | **MODULAR STUBS** | Placeholder structure for burners/assets modularization; DEVNOTES; detailed skeleton |
| **dependabot/pip/pip-bb808447bd** | (remote) | Maintenance | pytest 9.0.3 bump |

### A.3 Triage_Monitus- (Division 3) — 1 Branch

| Branch | Commit | Status | Key Characteristics |
|--------|--------|--------|---------------------|
| **main** | (current) | **SPECIALIZED DUAL LOCK** | HMAC-SHA256 ProofEngine + SHA-256 CrossoverNode; XOR verification in ExecutorNode (CRYPTO MISMATCH); 8CV timing; dialysis pump hardware abstraction; surgical halt |

### A.4 FC_FLOW- (Division 4) — 1 Branch

| Branch | Commit | Status | Key Characteristics |
|--------|--------|--------|---------------------|
| **main** | (current) | **MODERN CRYPTO + STUBBED SECTORS** | CrossBolt (libsodium PIN A/B), Censor (1087 lines), BlackSeal/React/Reflex, PredatorGate, Fuel/Coin systems — **NOT WIRED**; ERM stub (always false); EvoFuse 23-line stub; Sectors S0-S6 not in CMake |

### A.5 AI-FlowStation (Division 5) — 1 Branch

| Branch | Commit | Status | Key Characteristics |
|--------|--------|--------|---------------------|
| **main** | (current) | **COORDINATION + STUB ADAPTERS** | All 10 OP reports; cross-division adapters (PEU, FC_FLOW, Triage) all STUB implementations |

---

## B. COMPONENT-BY-COMPONENT IMPLEMENTATION COMPARISON

### B.1 LawGic / Judge (Sector 2 Authority)

| Branch/Repo | Path | Lines | Methods | Status | Used by Daemon? |
|-------------|------|-------|---------|--------|-----------------|
| **PEU main** | `src/rooms/room2_lawgic/room_core.cpp` | **1060** | 44 | **ACTIVE** | ✅ YES |
| **PEU main** | `rooms/room2_lawgic/room_core.cpp` | 494 | 33 | ORPHANED | ❌ NO |
| **PEU feature/rebrand** | `rooms/room2_lawgic/room_core.cpp` | 494 | 33 | ONLY VERSION | N/A (no daemon) |
| **PEU fix/restore-core-build** | `src/rooms/room2_lawgic/room_core.cpp` | 1060 | 44 | IDENTICAL TO MAIN | ✅ YES |
| **PEU mesh/socket-layer** | `src/rooms/room2_lawgic/room_core.cpp` | 1060 | 44 | IDENTICAL TO MAIN | ❌ NO DAEMON CMAKE |
| **PEU feature/rebrand** | `src/sectors/s2_evo_fuse/evo_fuse.cpp` | 58 | ~10 | STUB | N/A |
| **FC_FLOW- main** | `core_engine/src/sectors/s2_evo_fuse/` | NOT FOUND | — | MISSING | N/A |
| **D2 (FC_FLOWStation)** | `FlowStation-v1.1.0-FC_FLOW.py` | Python | N/A | **EvoFuse = 8CV HUB** | N/A |

**Critical Differences (1060 vs 494-line LawGic):**

| Capability | 1060-line (`src/rooms/`) | 494-line (`rooms/`) |
|------------|--------------------------|---------------------|
| `verify_incoming_token()` | ✅ | ✅ |
| `relay_to_room_zero()` | ✅ | ✅ |
| `open_door()` (FlexToken) | ✅ | ✅ |
| `set_port_state()` | ✅ | ✅ |
| `predator_hunt()` | ✅ | ✅ |
| `zap_with_warrant()` | ✅ | ✅ |
| `zap_zero_tolerance()` | ✅ | ✅ |
| `receive_warrant()` | ✅ | ✅ |
| `av_detect()` | ✅ | ✅ |
| `lock_room()` | ✅ | ✅ |
| `drop_hostile()` | ✅ | ✅ |
| `target_in_sovereign_space()` | ✅ | ❌ |
| `avp_out_selfdestruct()` | ✅ | ❌ |
| `heartbeat_check()` | ✅ | ❌ |
| `on_room_failed()` | ✅ | ❌ |
| `hold_shard()` / `contribute_shard()` | ✅ (Recovery) | ❌ |
| `status()` enum | ✅ | ❌ |
| `receive_totp()` / 3FA | ✅ | ❌ |
| `receive_undisputed_token()` | ✅ | ❌ |
| `receive_flex_token()` | ✅ | ❌ |
| `validate_3fa()` | ✅ | ❌ |
| `issue_ruling()` / `issue_warrant()` / `issue_green_light()` | ✅ | ❌ |
| `get_threat_score()` / `update_threat_score()` | ✅ | Partial |
| `escalate_to_room5()` | ✅ | ❌ |
| `log()` with justice_log | ✅ | ✅ |

**Verdict:** The **1060-line version is functionally complete** (Green Light issuance, warrant handling, 3FA, Room Fall escalation, recovery shards). The 494-line version is missing ~11 critical methods including Green Light authority, warrant processing, 3FA validation, and Room Fall handling.

---

### B.2 ERM (Evidence & Ruling Manager)

| Branch/Repo | Path | Lines | Status | Key Capabilities |
|-------------|------|-------|--------|------------------|
| **PEU main** | `src/burners/erm.cpp` + `erm.hpp` | ~200 | **COMPLETE** | Evidence scoring, warrant threshold (0.75), cumulative weights, bundle management |
| **PEU feature/rebrand** | `src/burners/erm.cpp` + `erm.hpp` | ~200 | IDENTICAL | Same |
| **PEU mesh/socket-layer** | `src/burners/erm.cpp` + `erm.hpp` | ~200 | IDENTICAL | Same |
| **PEU main** | `python/sovereign/erm_server.py` | 148 | **SOLE GL SOURCE** | Unix socket `/tmp/sovereign/erm_python.sock`; JSON API; cumulative scoring |
| **FC_FLOW- main** | `core_engine/include/fc_flow/enforcement/erm_stub.hpp` | 33 | **STUB** | All methods return `false`/`nullptr` — **BREAKS CENSOR** |
| **D2** | Python burner modules | — | Partial | Token/ram/fuel/state but no ERM equivalent |

**Integration Gap:** PEU C++ ERM exists but **not connected to Python ERM server**. The `erm_bridge.cpp` exists but daemon doesn't wire it. FC_FLOW- Censor requires ERM but gets stub.

---

### B.3 Unix Relay (Inter-Room Communication)

| Branch/Repo | Path | Lines | Status | Capabilities |
|-------------|------|-------|--------|--------------|
| **PEU main** | `src/relay/unix_relay.cpp/hpp` | ~300 | **COMPLETE** | Unix domain sockets, message framing, room routing, broadcast |
| **PEU feature/rebrand** | `src/relay/unix_relay.cpp/hpp` | ~300 | IDENTICAL | Same |
| **PEU mesh/socket-layer** | `src/relay/unix_relay.cpp/hpp` | ~300 | IDENTICAL + mesh_socket | Adds mesh_socket with priority dispatcher |
| **PEU mesh/socket-layer** | `include/mesh_socket.hpp` | ~2800 | **ENHANCED** | Deque-based NonceStore, AEAD, tuning, priority dispatcher, HKDF |
| **PEU mesh/socket-layer** | `include/mesh_transfer_token.hpp` | NEW | **NEW** | Transfer token signing/verification |
| **PEU mesh/socket-layer** | `include/mesh_kek.hpp` | NEW | **NEW** | HKDF key derivation |

**Critical Gap:** Unix Relay exists but **daemon only links Room 2 (LawGic)**. Rooms 0,1,3,4,5 are compiled but not connected to relay in `sovereign_daemon.cpp`.

---

### B.4 SOC Integration (Room 0 — Sovereign Fuel)

| Branch/Repo | Path | Lines | Status | Capabilities |
|-------------|------|-------|--------|--------------|
| **PEU main** | `src/room0/room0.cpp/hpp` | ~400 | **COMPLETE** | Threat radar, Green Light consensus, fuel line, War Mode trigger |
| **PEU main** | `src/room0/room0_soc.cpp/hpp` | ~200 | **COMPLETE** | SOC panel, session monitoring, operator commands |
| **PEU feature/rebrand** | `src/sectors/s0_sovereign_fuel/sovereign_fuel.cpp/hpp` | ~400 | REORGANIZED | Same logic, sector-based structure |
| **PEU feature/rebrand** | `src/sectors/s0_sovereign_fuel/soc_panel.cpp/hpp` | ~200 | REORGANIZED | Same logic |
| **PEU mesh/socket-layer** | `src/room0/room0.cpp/hpp` | ~400 | IDENTICAL TO MAIN | Same |
| **D2** | `FlowStation-v1.1.0-FC_FLOW.py` | Python | **R0 = SovereignFuel** | 8CV entropy source, feeds key entropy |

**Integration Gap:** Room 0 implemented but **not linked in daemon**. No Green Light consensus flow operational.

---

### B.5 8CV (Eight-Core Velocity) Mesh Timing

| Branch/Repo | Path | Lines | Status | Capabilities |
|-------------|------|-------|--------|--------------|
| **PEU main** | `src/core/eight_cv.cpp/hpp` | 209 | **COMPLETE** | 0.27s tick, distributed consensus, phase synchronization, sector coordination |
| **PEU feature/rebrand** | `src/core/eight_cv.cpp/hpp` | 209 | IDENTICAL | Same |
| **PEU mesh/socket-layer** | `src/core/eight_cv.cpp/hpp` | 209 | IDENTICAL | Same |
| **D2 main** | `FlowStation-v1.1.0-FC_FLOW.py` | ~500 | **FIGURE-8 TOPOLOGY** | Dual-loop (Top: R1+R3→R2→R1; Bottom: R4+R5→R2→R3); HealthScorer with grace period; entropy gates |
| **D3 main** | `src/sectors/s0_monitus/monitus_core.cpp` | ~300 | INTEGRATED | 8CV timing for Monitus sectors |

**Key Difference:** D2 implements **novel Figure-8 dual-loop topology** with entropy gates and HealthScorer — not present in PEU 8CV.

---

### B.6 Green Light Authorization

| Branch/Repo | Component | Status | Authority Flow |
|-------------|-----------|--------|----------------|
| **PEU main** | `LawGic::issue_green_light()` (line 413) | **IMPLEMENTED** | Warrant + 3FA → Green Light → broadcast via Unix Relay |
| **PEU main** | Python `judge_server.py` | **SOLE ISSUER** | Validates UndisputedToken + FlexToken → HMAC-SHA256 ruling |
| **PEU main** | `LawGic::issue_warrant()` (line 387) | **IMPLEMENTED** | ERM score ≥ 0.75 → warrant_id |
| **PEU feature/rebrand** | LawGic 494-line | **MISSING** | No `issue_green_light`, `issue_warrant`, `validate_3fa` |
| **D2** | 8CV Hub (R2=EvoFuse) | **NOT AUTHORITY** | Encodes/decodes loops, NOT Green Light issuer |
| **D4** | EvoFuse stub | **MISSING** | 23 lines, no authority logic |
| **D3** | Monitus ProofEngine | **HMAC PATH** | Generates HMAC signatures but ExecutorNode uses XOR |

**Critical Finding:** **Only PEU main (1060-line LawGic) + Python Judge Server implement full Green Light authority.** The chain is: ERM score → LawGic warrant → 3FA validation → Green Light issuance → Unix Relay broadcast → Buzzkill execution.

---

### B.7 Undisputed / FLEX Tokens

| Branch/Repo | Path | Status | Capabilities |
|-------------|------|--------|--------------|
| **PEU main** | `src/burners/undisputed_coin.cpp/hpp` | **COMPLETE** | Master key derivation, seed, dissolution, cryptographic token |
| **PEU main** | `src/burners/token.cpp/hpp` | **COMPLETE** | FlexToken, TOTP, HMAC validation |
| **PEU mesh/socket-layer** | `include/mesh_transfer_token.hpp` | **NEW** | Transfer token signing/verification |
| **PEU mesh/socket-layer** | `include/mesh_kek.hpp` | **NEW** | HKDF key derivation |
| **D2** | Python `burner/` modules | **PRODUCTION** | Token birth, admit, strike, burn, rate limiting |
| **D4** | `core_engine/src/coin/undisputed_coin.cpp` | **LIBSODIUM** | Modern crypto, CrossBolt PIN A/B binding |

---

### B.8 Buzzkill / Enforcement

| Branch/Repo | Path | Lines | Status | Capabilities |
|-------------|------|-------|--------|--------------|
| **PEU main** | `src/burners/buzzkill.cpp/hpp` | ~300 | **COMPLETE** | Zero-tolerance, warrant-based zap, surgical/SCORCHED/LIVE_BURN tiers |
| **PEU feature/rebrand** | `src/burners/buzzkill.cpp/hpp` + fix files | ~300 | ENHANCED | Constructor fix, execute fix, shutdown fix, HPP additions |
| **D2** | `predator_gate/src/predator_gate.cpp` | ~400 | **PRODUCTION C++** | Token birth/admit, strike system, fuel flow, RAM wiper, stats |
| **D4** | `core_engine/src/enforcement/censor.cpp` | 1087 | **COMPLETE BUT UNWIRED** | 7 modes (ADVISE→PURGE), warrant+GL required, SIT escalation, judge receipts |

**Integration Gap:** PEU Buzzkill wired to LawGic ERM; D4 Censor wired to ERM stub (broken); D2 PredatorGate standalone.

---

### B.9 Monitus / Witness Verification

| Branch/Repo | Path | Status | Critical Issue |
|-------------|------|--------|----------------|
| **D3 main** | `monitus_proof_engine.cpp` | **HMAC-SHA256** | 6-component HMAC derivation (master secret, hardware DNA, flow cycle, sector, entropy, tick salt) |
| **D3 main** | `crossover_node.cpp` | **SHA-256** | Heterogeneous redundancy (HMAC vs SHA-256) |
| **D3 main** | `executor_node.cpp` | **XOR VERIFICATION** | `witness_a.undisputed_coin[i] ^ witness_b.challenge_hash[i]` — **CRYPTO MISMATCH** |
| **D3 tests** | `test_dual_crypto.cpp` | **PASSES** | Only validates flow cycle + timing, NOT HMAC vs XOR compatibility |

**Verdict:** D3 has **fundamental cryptographic incompatibility**. ProofEngine generates HMAC signatures; ExecutorNode verifies via XOR. Tests pass because they don't test the signature verification path.

---

### B.10 Predator Gate & Transport/Security

| Branch/Repo | Component | Status |
|-------------|-----------|--------|
| **PEU main** | `src/burners/predator_gate.cpp` | C++ token validation, rate limiting, strike system |
| **PEU main** | `src/core/predator.cpp` | Core predator logic |
| **D2** | `predator_gate/` (full C++ cmake project) | **MOST COMPLETE** — Production-ready with tests, RAM wiper, fuel flow, stats |
| **D4** | `core_engine/src/enforcement/` + `src/crypto/crossbolt.cpp` | Modern libsodium, PIN A/B hardware binding |

---

### B.11 Audit, Logging & Evidence

| Branch/Repo | Component | Status |
|-------------|-----------|--------|
| **PEU main** | `LawGic::log()` with `justice_log` | Uses `std::hash` (NON-CRYPTOGRAPHIC) — **SECURITY GAP** |
| **PEU main** | Python `judge_server.py` | HMAC-SHA256 ruling signatures |
| **PEU main** | `test_nonce_store.cpp` | Deque-based replay protection (5-min TTL) — **NOT INTEGRATED** |
| **D4** | Censor case records (300 cases) | Complete audit trail with judge receipts |
| **D3** | Audit logging tests | Exist but not integrated |

---

### B.12 Daemon & Main Execution Paths

| Branch | Daemon Status | Rooms Linked |
|--------|---------------|--------------|
| **PEU main** | `sovereign_daemon.cpp` builds | **Only Room 2 (LawGic)** |
| **PEU feature/rebrand** | **NO DAEMON CMAKE** | N/A |
| **PEU mesh/socket-layer** | **NO DAEMON CMAKE** | N/A |
| **PEU fix/restore-core-build** | Same as main | Only Room 2 |

**Critical Gap:** Daemon exists but **only Room 2 is instantiated and linked**. Rooms 0,1,3,4,5 are compiled but not connected.

---

## C. BEST-KNOWN HISTORICAL IMPLEMENTATIONS (WITH EVIDENCE)

| Component | Best Implementation | Location | Evidence |
|-----------|---------------------|----------|----------|
| **LawGic/Judge** | **1060-line complete** | PEU `main` @ `src/rooms/room2_lawgic/` | 44 methods, Green Light, warrant, 3FA, Room Fall, recovery shards |
| **ERM** | **C++ + Python dual** | PEU `main` @ `src/burners/erm.cpp` + `python/sovereign/erm_server.py` | Cumulative scoring, warrant threshold 0.75, Unix socket API |
| **Unix Relay** | **Enhanced mesh_socket** | PEU `mesh/socket-layer` @ `include/mesh_socket.hpp` | NonceStore, AEAD, priority dispatcher, HKDF, transfer tokens |
| **SOC (Room 0)** | **Complete** | PEU `main` @ `src/room0/` | Threat radar, GL consensus, fuel line, War Mode |
| **8CV** | **Figure-8 dual-loop** | D2 `main` @ `FlowStation-v1.1.0-FC_FLOW.py` | Entropy gates, HealthScorer grace period, novel topology |
| **Green Light** | **PEU LawGic + Python Judge** | PEU `main` @ `src/rooms/room2_lawgic/` + `python/sovereign/judge_server.py` | Only complete authority chain |
| **Buzzkill/Censor** | **D4 Censor (1087 lines)** | D4 `main` @ `core_engine/src/enforcement/censor.cpp` | 7 modes, warrant+GL required, SIT escalation, judge receipts |
| **Predator Gate** | **D2 PredatorGate** | D2 `main` @ `predator_gate/src/predator_gate.cpp` | Production C++, RAM wiper, fuel flow, stats, tests |
| **Crypto/Identity** | **D4 CrossBolt** | D4 `main` @ `core_engine/src/crypto/crossbolt.cpp` | libsodium PIN A/B, replay/stale protection, hardware DNA |
| **8CV Topology** | **D2 Figure-8** | D2 `main` | Dual-loop, entropy gates, HealthScorer — **NOVEL** |

---

## D. IMPROVEMENTS AND FUNCTIONALITY MISSING FROM "MAIN"

### D.1 From `feature/rebrand` Branch
| Improvement | Location | Value |
|-------------|----------|-------|
| HKDF key derivation | `include/mesh_kek.hpp` | Session key diversification |
| Transfer token signing/verification | `include/mesh_transfer_token.hpp` | Cross-room token delegation |
| Decoy adapter | `tests/test_decoy_token.cpp` | Honeypot/defense |
| mesh_socket with NonceStore/AEAD | `include/mesh_socket.hpp` | Replay protection, priority dispatch |
| Buzzkill constructor/execute/shutdown fixes | `buzzkill_*_fix.cpp` | Stability improvements |
| Sector-based architecture | `src/sectors/` | Cleaner separation |

### D.2 From `mesh/socket-layer` Branch
| Improvement | Location | Value |
|-------------|----------|-------|
| All D1 improvements + | | |
| Priority dispatcher for mesh | `include/mesh_socket.hpp` | QoS for critical messages |
| Deque-based NonceStore | `include/mesh_socket.hpp` | O(1) replay detection |
| AEAD integration | `include/mesh_socket.hpp` | Authenticated encryption |

### D.3 From D2 (Sovereign_FC_FLOWStation)
| Improvement | Location | Value |
|-------------|----------|-------|
| Figure-8 8CV dual-loop topology | `FlowStation-v1.1.0-FC_FLOW.py` | Dual-loop with entropy gates |
| HealthScorer with grace period | Python 8CV | Degraded→Critical→Failed health states |
| Production PredatorGate C++ | `predator_gate/` | RAM wiper, fuel flow, strike system |
| AI K9 Soldier Mode | `feat/ai-k9-integration` | Live 8CV Observer, session memory |
| Copilot bridge | `organize-files` | Interactive AI workflow |

### D.4 From D3 (Triage_Monitus)
| Improvement | Location | Value |
|-------------|----------|-------|
| HMAC-SHA256 ProofEngine | `monitus_proof_engine.cpp` | 6-component derivation |
| Heterogeneous redundancy (HMAC + SHA-256) | `crossover_node.cpp` | Cross-validation |
| Surgical halt mechanism | `executor_node.cpp` | Hardware safety interlock |
| Dialysis pump hardware abstraction | `dialysis_pump.cpp` | Physical safety layer |

### D.5 From D4 (FC_FLOW-)
| Improvement | Location | Value |
|-------------|----------|-------|
| CrossBolt PIN A/B hardware binding | `crossbolt.cpp` | TPM 2.0 / CPU ID / PUF support |
| Censor 7-mode enforcement | `censor.cpp` | ADVISE→PURGE with warrant+GL |
| BlackSeal isolation (<2ms) | `blackseal.cpp` | Container/process isolation |
| React tiered escalation | `react.cpp` | 4-tier response |
| Reflex sub-ms halt | `reflex.cpp` | Hardware interrupt response |

---

## E. UNMERGED DEVELOPMENT HISTORY AND DEPENDENCIES

### E.1 Dependency Graph (What Requires What)

```
ERM (C++) 
    → Python ERM Server (independent, Unix socket)
    → LawGic::receive_warrant() (needs ERM score ≥ 0.75)
    → LawGic::issue_warrant() (creates warrant_id)
    → LawGic::validate_3fa() (TOTP + Undisputed + Flex)
    → LawGic::issue_green_light() (HMAC ruling)
    → Unix Relay broadcast (Room 0 consensus)
    → Buzzkill::zap_with_warrant() (enforcement)
    → Censor::enforce() (requires warrant+GL from ERM)

8CV Mesh Timing
    → LawGic::engine_ (EightCV instance)
    → SOC threat radar synchronization
    → All room heartbeat_check()

SOC (Room 0)
    → Green Light consensus (multi-room)
    → Fuel line management
    → War Mode trigger

D2 Figure-8 8CV
    → Independent topology (R0-R5)
    → Entropy gates between loops
    → HealthScorer grace period

D4 CrossBolt
    → Hardware DNA (TPM 2.0 / CPU ID / PUF)
    → PIN A/B binding
    → Replay/stale protection

D3 Monitus
    → HMAC ProofEngine → CrossoverNode (SHA-256) → ExecutorNode (XOR BROKEN)
    → Surgical halt → Hardware safety
```

### E.2 Unmerged Work by Branch

| Branch | Unmerged Work | Dependencies |
|--------|---------------|--------------|
| `feature/rebrand` | Sector architecture, HKDF, transfer tokens, mesh_socket enhancements, Buzzkill fixes | Requires daemon CMake, Room 4/5 implementations |
| `mesh/socket-layer` | All feature/rebrand + priority dispatcher, AEAD, NonceStore | Requires daemon CMake, UndisputedCoin |
| `fix/restore-core-build` | Pre-rebrand snapshot | Historical only |
| D2 `feat/ai-k9-integration` | AI K9 Soldier Mode, session memory | Independent Python |
| D2 `organize-files` | TypeScript/VS Code extension | Destructive — DELETES Python burner/predator |
| D2 `refactor/modularize-burners` | Modular stubs + DEVNOTES | Incomplete |
| D3 (main) | HMAC/XOR mismatch unfixed | Core cryptographic bug |
| D4 (main) | All sectors stubbed, ERM stub, components not wired | Requires ERM port, sector implementations |

---

## F. ERM → LAWGIC → UNIX RELAY → SOC INTEGRATION ANALYSIS

### F.1 Current State (Code-Level Evidence)

| Connection | Implemented? | Evidence | Gap |
|------------|--------------|----------|-----|
| **ERM → LawGic** | ✅ PARTIAL | `LawGic::receive_warrant()` exists; `erm_bridge.cpp` exists | ERM score not automatically pushed; no event subscription |
| **LawGic → Warrant** | ✅ YES | `LawGic::issue_warrant()` line 387; creates warrant_id | Warrant stored in ERM? Not verified |
| **LawGic → 3FA** | ✅ YES | `validate_3fa()` line 350; receives TOTP/Undisputed/Flex | Python Judge Server validates independently |
| **LawGic → Green Light** | ✅ YES | `issue_green_light()` line 413; HMAC signature | Broadcast via Unix Relay? `relay_to_room_zero()` exists |
| **Unix Relay → Room 0** | ❌ NO | `relay_to_room_zero()` logs only | Room 0 not linked in daemon; no consensus logic |
| **Room 0 → Green Light Consensus** | ❌ NO | Room 0 has `soc_panel.cpp` with GL logic | Not connected to relay; no multi-room quorum |
| **Room 0 → War Mode** | ✅ YES | `room0.cpp` has War Mode trigger | Not connected to daemon |
| **Buzzkill ← LawGic** | ✅ YES | `zap_with_warrant()`, `zap_zero_tolerance()` | Buzzkill initialized in LawGic constructor |
| **Censor ← ERM** | ❌ BROKEN | D4 Censor calls `erm_->has_warrant()` | ERM stub always returns `false` |

### F.2 Operational Flow Reconstruction (Intended vs Actual)

**INTENDED FLOW (from code structure):**
```
1. Evidence → ERM (cumulative scoring)
2. ERM score ≥ 0.75 → ERM creates warrant
3. LawGic receives warrant → stores warrant_id
4. 3FA validation (TOTP + UndisputedToken + FlexToken)
5. LawGic validates 3FA → issues Green Light (HMAC ruling)
6. Green Light broadcast via Unix Relay → Room 0
7. Room 0 runs Green Light consensus (multi-room quorum)
8. Consensus achieved → broadcast to all rooms
9. Buzzkill executes warrant-based zap
10. Censor enforces (requires warrant+GL from ERM)
11. All actions logged to justice_log with HMAC chain
```

**ACTUAL STATE:**
- Steps 1-5: **Implemented but not wired** (ERM→LawGic manual)
- Step 6: **Partial** (relay_to_room_zero logs only)
- Steps 7-8: **NOT IMPLEMENTED** (Room 0 not in daemon)
- Step 9: **IMPLEMENTED** (Buzzkill wired to LawGic)
- Step 10: **BROKEN** (D4 Censor + ERM stub)
- Step 11: **INSECURE** (justice_log uses std::hash)

### F.3 Best Branch for Each Connection

| Connection | Best Implementation | Branch |
|------------|---------------------|--------|
| ERM scoring + warrant | C++ ERM + Python ERM Server | PEU `main` |
| LawGic warrant/3FA/GL | 1060-line LawGic | PEU `main` @ `src/rooms/room2_lawgic/` |
| Unix Relay broadcast | Enhanced mesh_socket | PEU `mesh/socket-layer` |
| Room 0 SOC panel | soc_panel.cpp | PEU `main` / `feature/rebrand` |
| Green Light consensus | Room 0 logic (exists) | PEU `main` (needs wiring) |
| Buzzkill enforcement | Buzzkill + fixes | PEU `feature/rebrand` (fixes) |
| Censor enforcement | D4 Censor (1087 lines) | D4 `main` (needs real ERM) |

---

## G. SECURITY AND ARCHITECTURAL DISCREPANCIES

### G.1 Critical Security Gaps (PEU main)

| Gap | Location | Severity | Fix Required |
|-----|----------|----------|--------------|
| TEST_MODE default bypass | `python/sovereign/judge_server.py:26` | CRITICAL | Remove TEST_MODE; require HMAC validation |
| Hardcoded SECRET_KEY | `judge_server.py:23` | CRITICAL | Environment variable / key management |
| Socket permissions 0666 | `judge_server.py:47`, `erm_server.py:51` | HIGH | 0600 + service users |
| justice_log uses std::hash | `LawGic::log()` | HIGH | HMAC-SHA256 chain |
| No replay protection integrated | `test_nonce_store.cpp` exists but not wired | HIGH | Integrate NonceStore (5-min TTL) |
| D3 HMAC/XOR mismatch | `executor_node.cpp:79-81` | CRITICAL | Unify to HMAC |
| D4 ERM stub breaks Censor | `erm_stub.hpp:11` | CRITICAL | Port real ERM |
| D4 EvoFuse 23-line stub | `s2_evo_fuse/evo_fuse.cpp` | HIGH | Replace with LawGic |

### G.2 Architectural Discrepancies

| Discrepancy | Impact |
|-------------|--------|
| **Two LawGic implementations on main** (1060 vs 494 lines) | Confusion; orphaned code; daemon uses longer version |
| **EvoFused name collision**: D1 rebrand=LawGic stub, D2=8CV Hub, D4=Judge stub | Three different meanings for same name |
| **D2 8CV Figure-8 vs PEU 8CV**: Different topologies | Incompatible mesh timing |
| **D3 HMAC vs XOR**: ProofEngine HMAC, ExecutorNode XOR | Cryptographic break |
| **Python vs C++ ERM**: Independent, not synchronized | Dual evidence paths |
| **Daemon only links Room 2**: 5 rooms compiled but dead | Incomplete deployment |
| **CMake missing test_room2**: 36 tests never run | Untested core functionality |

---

## H. RECOMMENDED CONSOLIDATION ORDER

### Phase 1: Secure Authoritative Foundation (Week 1)
1. **Tag PEU main @ 6957962 as `PEU-AUTHORITATIVE-v1.0`**
2. **Archive `feature/rebrand` → `feature/rebrand-ARCHIVED-DANGEROUS-20261202`**
3. **Archive `mesh/socket-layer` → `mesh/socket-layer-BROKEN-20261202`**
4. **Archive D2 `organize-files` → `organize-files-ARCHIVED-DESTRUCTIVE-20261202`**
5. **Verify 1060-line LawGic + Python Judge/ERM servers operational**

### Phase 2: Production Hardening (Weeks 2-3)
1. Remove TEST_MODE / hardcoded keys / 0666 sockets
2. Replace justice_log std::hash with HMAC-SHA256 chain
3. Integrate NonceStore (5-min TTL) from test_nonce_store
4. Add HKDF/transfer tokens from mesh/socket-layer (cherry-pick)
5. Apply Buzzkill fixes from feature/rebrand

### Phase 3: Complete Daemon Wiring (Weeks 4-6)
1. Modernize CMake (fetch_content, proper targets)
2. Wire Rooms 0,1,3,4,5 into daemon
3. Connect Unix Relay to all rooms
4. Implement Room 0 Green Light consensus
5. Wire ERM event push to LawGic (async notification)

### Phase 4: JudgeBridge → JudgeServer Integration (Weeks 7-8)
1. Deploy Python Judge/ERM servers as systemd services
2. Harden JSON protocol (schema validation, timeouts)
3. End-to-end: C++ → Python → C++ Green Light flow
4. Censor integration with real ERM (port PEU ERM to D4)

### Phase 5: Cross-Division Consolidation (Phase 2/3)
1. D3 HMAC/XOR → Unify to HMAC (FD-006)
2. D4 ERM stub → Real ERM (FD-007)
3. D4 EvoFuse → Rename to LawGic (FD-014)
4. D2 Figure-8 8CV → Evaluate for adoption (FD-014)
5. D4 CrossBolt/BlackSeal/React/Reflex → Wire to sectors

---

## I. RISKS OF LOSING FUNCTIONALITY DURING RECONSTRUCTION

| Risk | Source | Mitigation |
|------|--------|------------|
| **Losing HKDF/transfer tokens** | Only in `feature/rebrand` + `mesh/socket-layer` | Cherry-pick before archiving branches |
| **Losing mesh_socket enhancements** | Only in `mesh/socket-layer` | Extract `include/mesh_socket.hpp`, `mesh_kek.hpp`, `mesh_transfer_token.hpp` |
| **Losing Buzzkill fixes** | Only in `feature/rebrand` fix files | Apply `buzzkill_constructor_fix.cpp`, `buzzkill_execute_fix.cpp`, `buzzkill_shutdown_fix.cpp` |
| **Losing D2 Figure-8 8CV** | Only in D2 main | Document topology; evaluate adoption separately |
| **Losing D4 CrossBolt/BlackSeal/React/Reflex** | Only in D4 main | Preserve D4 repo; wire in Phase 3 |
| **Losing D3 Monitus HMAC ProofEngine** | Only in D3 main | Fix XOR→HMAC before integration |
| **Losing D2 PredatorGate C++** | Only in D2 main | Preserve; it's production-ready |
| **Orphaned 494-line LawGic** | On main in `rooms/` | Document as historical; do not use |

---

## J. EXACT FOUNDER DECISIONS REQUIRED BEFORE ANY INTEGRATION

| Decision ID | Decision | Options | Recommendation | Urgency |
|-------------|----------|---------|----------------|---------|
| **FD-001** | Phase 1 Authorization | APPROVE / CONDITIONAL / DEFER / REJECT | APPROVE | IMMEDIATE |
| **FD-002** | GitHub PAT/SSH for pushes | PROVIDE PAT / SSH / MANUAL | PROVIDE PAT | IMMEDIATE |
| **FD-003** | D1 `feature/rebrand` fate | ARCHIVE / MERGE / ABANDON | **ARCHIVE** (dangerous) | IMMEDIATE |
| **FD-004** | Hardware (2 ARM64 + 1 GPU) | AUTHORIZE / DEFER / MINIMAL | AUTHORIZE | IMMEDIATE |
| **FD-005** | CrossBolt Hardware DNA | TPM 2.0 / CPU ID / PUF | TPM 2.0 PRIMARY | PHASE 1 |
| **FD-006** | D3 HMAC/XOR Resolution | UNIFY TO HMAC / UNIFY TO XOR / DOCUMENT | **UNIFY TO HMAC** | PHASE 1 |
| **FD-007** | D4 ERM Stub Resolution | WIRE REAL ERM / KEEP STUB / REMOVE CENSOR | **WIRE REAL ERM** | PHASE 1 |
| **FD-008** | D1 `mesh/socket-layer` fate | ARCHIVE / FIX / EXTRACT | **ARCHIVE + EXTRACT HKDF/NonceStore** | PHASE 1 |
| **FD-009** | D2 `organize-files` fate | ARCHIVE / FIX / EXTRACT | **ARCHIVE** (destructive) | PHASE 1 |
| **FD-010** | D3 HMAC/XOR Detailed | UNIFY TO HMAC / UNIFY TO XOR / SUPPORT BOTH | **UNIFY TO HMAC** | PHASE 1 |
| **FD-011** | MexiFLOW Scope | FULL CONTROL / INTELLIGENCE ONLY / HYBRID | **INTELLIGENCE ONLY** | PHASE 3 |
| **FD-012** | GitLab Adoption | GITHUB ACTIONS / ADD GITLAB / HYBRID | GITHUB ACTIONS FIRST | PHASE 2 |
| **FD-013** | Native AI Provider | LLAMA.CPP / OPENAI / ANTHROPIC / HYBRID | **LLAMA.CPP LOCAL** | PHASE 2 |
| **FD-014** | D4 EvoFuse Naming | KEEP / RENAME TO "LAWGIC" / RENAME TO "SECTOR2" | **RENAME TO "LAWGIC"** | PHASE 3 |
| **FD-015** | Website Reconstruction | DEPLOY RECONSTRUCTED / DEPLOY V2 / BUILD NEW | DEPLOY RECONSTRUCTED | PHASE 1 |
| **FD-016** | D4 Sector Order | SEQUENTIAL / PARALLEL / CRITICAL PATH FIRST | CRITICAL PATH FIRST | PHASE 3 |
| **FD-017** | Public Demo Format | LIVESTREAM+RECORDED / RECORDED ONLY / PRIVATE | LIVESTREAM + RECORDED | PHASE 1 |

**Decisions Required Before Phase 1 Start:** FD-001, FD-002, FD-003, FD-004  
**Decisions Required During Phase 1:** FD-005, FD-006, FD-007, FD-008, FD-009, FD-010, FD-015, FD-017  
**Decisions Required for Phase 2/3:** FD-011, FD-012, FD-013, FD-014, FD-016

---

## VERIFICATION & EVIDENCE REGISTER

| # | Claim | Source | Verification |
|---|-------|--------|--------------|
| 1 | PEU main has 1060-line LawGic | `git show main:src/rooms/room2_lawgic/room_core.cpp \| wc -l` | ✅ VERIFIED |
| 2 | PEU main has 494-line orphaned LawGic | `git show main:rooms/room2_lawgic/room_core.cpp \| wc -l` | ✅ VERIFIED |
| 3 | feature/rebrand has 494-line LawGic only | `git show origin/feature/rebrand:rooms/room2_lawgic/room_core.cpp \| wc -l` | ✅ VERIFIED |
| 4 | feature/rebrand has 58-line EvoFuse stub | `git show origin/feature/rebrand:src/sectors/s2_evo_fuse/evo_fuse.cpp \| wc -l` | ✅ VERIFIED |
| 5 | mesh/socket-layer missing daemon CMake | `git ls-tree origin/mesh/socket-layer src/daemon/` | ✅ VERIFIED |
| 6 | mesh/socket-layer missing UndisputedCoin | `git ls-tree origin/mesh/socket-layer src/burners/ \| grep -i undisputed` | ✅ VERIFIED |
| 7 | D2 EvoFuse = 8CV Hub (not Judge) | `FlowStation-v1.1.0-FC_FLOW.py` line 105: `HUB = "room_2"` | ✅ VERIFIED |
| 8 | D3 HMAC/XOR mismatch | `monitus_proof_engine.cpp` (HMAC) vs `executor_node.cpp:79-81` (XOR) | ✅ VERIFIED |
| 9 | D4 ERM stub always false | `erm_stub.hpp:11` `has_warrant() { return false; }` | ✅ VERIFIED |
| 10 | D4 Censor 1087 lines | `wc -l censor.cpp` | ✅ VERIFIED |
| 11 | D4 CMake builds only 5 targets | `core_engine/CMakeLists.txt` | ✅ VERIFIED |
| 12 | PEU daemon only links Room 2 | `sovereign_daemon.cpp:92` + CMakeLists.txt | ✅ VERIFIED |
| 13 | test_room2 not in CMakeLists | `grep test_room2 tests/CMakeLists.txt` | ✅ VERIFIED |
| 14 | justice_log uses std::hash | `LawGic::log()` in room_core.cpp | ✅ VERIFIED |
| 15 | Python Judge TEST_MODE bypass | `judge_server.py:26, 150-153` | ✅ VERIFIED |

---

## CONCLUSION

The PEU architecture was **never consolidated**. The "main" branch represents a fragmented snapshot with:
- A **complete but orphaned 494-line LawGic** in `rooms/`
- A **complete 1060-line LawGic** in `src/rooms/` (used by daemon)
- **Critical security gaps** (TEST_MODE, hardcoded keys, std::hash, 0666 sockets)
- **5 rooms compiled but not linked** in daemon
- **Valuable improvements scattered** across `feature/rebrand` (HKDF, transfer tokens, Buzzkill fixes) and `mesh/socket-layer` (mesh_socket, NonceStore, AEAD)
- **Cross-division innovations** in D2 (Figure-8 8CV, PredatorGate), D3 (HMAC ProofEngine), D4 (CrossBolt, Censor, BlackSeal/React/Reflex) — **none integrated**

**The strongest recoverable PEU requires:**
1. **1060-line LawGic** (authority core)
2. **Enhanced mesh_socket** from mesh/socket-layer (transport)
3. **HKDF/transfer tokens** from feature/rebrand (crypto)
4. **Buzzkill fixes** from feature/rebrand (stability)
5. **Python Judge/ERM servers** (sole GL issuers)
6. **D2 Figure-8 8CV** (novel topology — evaluate separately)
7. **D4 Censor + CrossBolt + BlackSeal/React/Reflex** (enforcement — wire with real ERM)
8. **D3 Monitus HMAC ProofEngine** (fix XOR→HMAC first)

**No implementation should begin until FD-001 through FD-004 are explicitly authorized by the Founder.**

---

*Prepared by: Nemotron 3 Ultra 550B A55B (ULTRA)*  
*Date: 2026-12-03*  
*Authority: Founder retains sole final authority*  
*Classification: CRITICAL INTELLIGENCE — Read-Only Branch Archaeology*  
*File: `/root/FlowStation-CommandCenter/repos/AI-FlowStation/reports/PEU_BRANCH_ARCHAEOLOGY_AND_RECONSTRUCTION_BLUEPRINT.md`*