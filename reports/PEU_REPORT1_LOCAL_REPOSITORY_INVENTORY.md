# PEU_REPORT1_LOCAL_REPOSITORY_INVENTORY.md
## Sovereign PEU — Local Repository Inventory & Forensic Analysis

**Classification:** CRITICAL INTELLIGENCE — Read-Only Investigation  
**Date:** 2026-12-03  
**Authority:** Founder — Sole Final Decision-Maker  
**Status:** COMPLETE — No modifications made

---

## EXECUTIVE SUMMARY

The Sovereign_PEU repository contains a **scattered architecture** with valuable capabilities distributed across:
- **Main branch** (6957962): Primary working state with dual LawGic implementations
- **feature/rebrand** (f83c5e0): Architectural regression — deletes 1,524 lines of LawGic, adds 58-line EvoFuse stub
- **fix/restore-core-build** (344938b): Historical recovery snapshot
- **mesh/socket-layer** (f0666e9): Enhanced transport (HKDF, AEAD, NonceStore) but **broken daemon**

**Critical Finding:** No single branch contains the complete intended architecture. The intended PEU must be reconstructed by fusing capabilities across branches.

---

## 1. BRANCH INVENTORY

### 1.1 Local Branches (git branch)

| Branch | Commit | Status | Local/Remote |
|--------|--------|--------|--------------|
| `main` | 6957962 | **ACTIVE WORKING STATE** | Local + Remote |

### 1.2 Remote Branches (git branch -r)

| Branch | Commit | Status | Key Characteristics |
|--------|--------|--------|---------------------|
| `origin/HEAD` | → origin/main | Tracking | Points to main |
| `origin/main` | 6957962 | **AUTHORITATIVE BASELINE** | Dual LawGic (1060 + 494 lines), all 6 rooms, Python servers |
| `origin/feature/rebrand` | f83c5e0 | **ARCHITECTURAL REGRESSION** | LawGic→494 lines, EvoFuse 58-line stub, deletes Room 4/5 |
| `origin/fix/restore-core-build` | 344938b | Historical | Pre-rebrand recovery attempt |
| `origin/mesh/socket-layer` | f0666e9 | **BROKEN BUT VALUABLE** | Enhanced mesh_socket (HKDF, AEAD, NonceStore), missing daemon CMake |

### 1.3 Branch Relationships (git log --oneline --all --graph summary)

```
* f83c5e0 (feature/rebrand) WIP: Pre-rebrand checkpoint
* cb7f8e1 WIP: Pre-rebrand checkpoint
* de8737d WIP: mid-refactor snapshot before recovering room_core/fc_flow_core
* 344938b (fix/restore-core-build) feat: wire harden() into daemon startup
* 6957962 (main) fix: restore two-factor token system and core build
* b276980 fix: restore two-factor token system
* 9f2be87 fix: restore two-factor token system
* 35a12eb Merge branch 'main'
* 46e671e merge: fix/restore-core-build → main
* b369b1e feat: wire harden() into daemon startup
* 4c57dc3 feat: EVP_MAC migration + undisputed_coin hardening
* c485db9 fix: restore two-factor token system
* dfa9f1f build: add complete CMake infrastructure
* e54c8a1 Add files via upload
* f0666e9 (mesh/socket-layer) feat(mesh): add HKDF helpers, transfer tokens
* b91dc89 chore(mesh): add sovereign_tune script, mesh_socket
* 83bacb1 feat(mesh): add mesh_socket.hpp with NonceStore, AEAD
* 6cd35b2 Add files via upload
* d666c3a perf(bench): add bench server/client
```

---

## 2. SOURCE LOCATIONS & KEY IMPLEMENTATIONS

### 2.1 Core Authority (LawGic / Judge / Room 2)

| Location | Lines | Methods | Status | Used by Daemon |
|----------|-------|---------|--------|----------------|
| `src/rooms/room2_lawgic/room_core.cpp` | **1060** | 44 | **COMPLETE** | ✅ YES |
| `src/rooms/room2_lawgic/room_core.h` | 464 | — | **COMPLETE** | ✅ YES |
| `rooms/room2_lawgic/room_core.cpp` | 494 | 33 | ORPHANED | ❌ NO |
| `rooms/room2_lawgic/room_core.h` | 217 | — | ORPHANED | ❌ NO |

**1060-line version capabilities (COMPLETE):**
- `verify_incoming_token()`, `relay_to_room_zero()`, `open_door()` (FlexToken)
- `set_port_state()`, `predator_hunt()`, `zap_with_warrant()`, `zap_zero_tolerance()`
- `receive_warrant()`, `av_detect()`, `lock_room()`, `drop_hostile()`
- `target_in_sovereign_space()`, `avp_out_selfdestruct()`, `heartbeat_check()`
- `on_room_failed()`, `hold_shard()`, `contribute_shard()` (Recovery)
- `status()`, `receive_totp()`, `receive_undisputed_token()`, `receive_flex_token()`
- `validate_3fa()`, `issue_ruling()`, `issue_warrant()`, `issue_green_light()`
- `get_threat_score()`, `update_threat_score()`, `escalate_to_room5()`, `log()`

**494-line version (MISSING ~11 critical methods):**
- No `issue_green_light()`, `issue_warrant()`, `issue_ruling()`, `validate_3fa()`
- No `receive_totp()`, `receive_undisputed_token()`, `receive_flex_token()`
- No `target_in_sovereign_space()`, `avp_out_selfdestruct()`, `heartbeat_check()`
- No `on_room_failed()`, `hold_shard()`, `contribute_shard()`, `status()`, `escalate_to_room5()`

### 2.2 Historical Room Implementations (feature/rebrand archive/)

| Component | Path | Lines | Description |
|-----------|------|-------|-------------|
| **Room 3 Retribution** | `archive/room_core_reference/room_core.cpp` | ~800 | First responder on token failure, escalates to Judge |
| **Room 3 Header** | `archive/room_core_reference/room_core.h` | ~200 | UnresolvedTarget pipeline, RecoveryShard, RetributionMode |

### 2.3 Python Authority Servers (python/sovereign/)

| Server | Socket | Lines | Purpose | Critical Issues |
|--------|--------|-------|---------|-----------------|
| **Judge Server** | `/tmp/sovereign/judge_python.sock` | 182 | Sole Green Light issuer; HMAC-SHA256 rulings | TEST_MODE bypass (line 26), hardcoded SECRET_KEY (line 23), 0666 socket perms (line 47) |
| **ERM Server** | `/tmp/sovereign/erm_python.sock` | 148 | Evidence scoring, warrant threshold 0.75 | 0666 socket perms (line 51), no auth |

### 2.4 Response Escalation Chain (Root-level C++ modules)

| Module | Response Level | Threat Points | Action | Key Capabilities |
|--------|----------------|---------------|--------|------------------|
| **CampaignCorrelator** | INTAKE | 0-100 scoring | Evidence correlation, campaign building | 4-vector scoring (severity, vectors, coordination, resource overlap) |
| **Watchlist** | TRACKING | Persistent | PID/UID/IP tracking from campaigns | Auto-expire (1hr default), hit counting |
| **HookNullifier** | MID (25-49) | Isolation | Drop caps, revoke network, namespace jail, SIGSTOP, memory scrub, close sockets | Safe execve (no shell), buzzkill integration |
| **DoomSquad** | HIGH (50-74) | Termination | Process kill, memory wipe, credential revoke, socket teardown, full termination | Escalates from HookNullifier failures, buzzkill ZAP levels 2-3 |
| **CommanderChannel** | MAX (75+) | Human + Lockdown | Alerts, system lockdown (PARTIAL/FULL via buzzkill) | Monitor loop (5s), callbacks, lockdown enforcement |

### 2.5 Transport Layer

| Implementation | Location | Status | Key Features |
|----------------|----------|--------|--------------|
| **Unix Relay** | `src/relay/unix_relay.cpp` | **COMPLETE** | Unix domain sockets, warrant/GL/alarm/war_mode broadcasts, per-room send_to |
| **Enhanced Mesh Socket** | `origin/feature/rebrand:include/mesh_socket.hpp` | **VALUABLE** | Abstract namespace sockets, ChaCha20-Poly1305 AEAD, NonceStore (30s window), per-core epoll, tiered priority |
| **HKDF Key Derivation** | `origin/feature/rebrand:include/mesh_kek.hpp` | **VALUABLE** | HKDF-SHA256, master secret → session keys |
| **Transfer Tokens** | `origin/feature/rebrand:include/mesh_transfer_token.hpp` | **VALUABLE** | Cross-room token delegation, signing/verification |

### 2.6 Room 0 (SOC / Sovereign Fuel)

| Implementation | Path | Status | Capabilities |
|----------------|------|--------|--------------|
| **Current** | `src/room0/room0.cpp/hpp` + `room0_soc.cpp/hpp` | **COMPLETE BUT UNWIRED** | Key vault, room status board, federal warrants, SOC intel, war mode (threshold-based), federal predator loop |
| **Feature/rebrand** | `src/sectors/s0_sovereign_fuel/` | REORGANIZED | Same logic, sector-based structure |

### 2.7 Buzzkill (Enforcement Engine)

| Implementation | Path | Status |
|----------------|------|--------|
| **Core** | `src/burners/buzzkill.cpp/hpp` | COMPLETE |
| **Fixes** | `feature/rebrand:buzzkill_*_fix.cpp` | Constructor, execute, shutdown fixes |

### 2.8 Other Burners

| Burner | Path | Purpose |
|--------|------|---------|
| **ERM** | `src/burners/erm.cpp/hpp` | Evidence scoring, warrant threshold 0.75 |
| **TokenEngine** | `src/burners/token.cpp/hpp` | UndisputedCoin, FlexToken, TOTP |
| **FuelFlow** | `src/burners/fuel_flow.cpp/hpp` | Resource accounting |
| **GateStats** | `src/burners/gate_stats.cpp/hpp` | Metrics collection |
| **PredatorGate** | `src/burners/predator_gate.cpp/hpp` | Token validation, rate limiting, strike system |
| **UndisputedCoin** | `src/burners/undisputed_coin.cpp/hpp` | Cryptographic token, master key derivation |
| **ScrambleBoot** | `src/burners/scramble_boot.cpp/hpp` | Secure boot sequence |

---

## 3. UNTRACKED & IGNORED FILES (Local State)

| Path | Type | Origin |
|------|------|--------|
| `Testing/Temporary/CTestCostData.txt` | Build artifact | ctest run |
| `Testing/Temporary/LastTest.log` | Build artifact | ctest run |
| `build_test/` | Build directory | Local cmake build |
| `tests/CMakeLists.txt` | **MODIFIED** | Added test_room2 (my earlier work) |

---

## 4. PRESERVATION RISKS

### 4.1 Immediate Risks (Data Loss if Not Archived)

| Risk | Branch | Impact | Mitigation |
|------|--------|--------|------------|
| **LawGic deletion** | `feature/rebrand` | 1,524 lines of complete Judge authority lost | Archive branch before any merge attempt |
| **Mesh socket enhancements** | `mesh/socket-layer` | HKDF, AEAD, NonceStore, transfer tokens lost | Extract `include/mesh_socket.hpp`, `mesh_kek.hpp`, `mesh_transfer_token.hpp` |
| **Buzzkill fixes** | `feature/rebrand` | Constructor/execute/shutdown fixes lost | Cherry-pick fix files |
| **Room 4/5 deletion** | `feature/rebrand` | AiZone + SIT implementations lost | Archive before merge |

### 4.2 Integration Risks (Functionality Not Connected)

| Component | Status | Risk |
|-----------|--------|------|
| **Room 0 (SOC)** | Built but not in daemon | No Green Light consensus, no war mode trigger |
| **Rooms 1,3,4,5** | Built but not in daemon | Only Room 2 linked in `sovereign_daemon.cpp` |
| **Python Judge/ERM** | Running but not wired to C++ | C++ LawGic has `relay_to_room_zero()` but no socket client |
| **test_room2** | 36 tests exist | **NOT in CMakeLists.txt** — never built/tested |
| **Enhanced mesh_socket** | Only in feature/rebrand | Not in main; Unix Relay lacks AEAD/NonceStore |

### 4.3 Historical Artifacts at Risk

| Artifact | Location | Risk |
|----------|----------|------|
| Room 3 Retribution core | `feature/rebrand:archive/room_core_reference/` | Only in feature/rebrand; deleted from main |
| CampaignCorrelator/Watchlist/HookNullifier/DoomSquad/CommanderChannel | Root level on main | Not integrated into room architecture; standalone modules |

---

## 5. COMMIT HASHES FOR REFERENCE

| Reference | Commit | Description |
|-----------|--------|-------------|
| **Main baseline** | 6957962 | "fix: restore two-factor token system and core build" |
| **Feature/rebrand tip** | f83c5e0 | "WIP: Pre-rebrand checkpoint" |
| **Fix/restore-core-build** | 344938b | "feat: wire harden() into daemon startup + restore core build" |
| **Mesh/socket-layer tip** | f0666e9 | "feat(mesh): add HKDF helpers, transfer token signing/verif, decoy adapter" |
| **Pre-rebrand snapshot** | de8737d | "WIP: mid-refactor snapshot before recovering room_core/fc_flow_core" |

---

## 6. DIFFERENCES: LOCAL vs PUBLIC REPOSITORY STATE

| Aspect | Local State | Public (GitHub) | Notes |
|--------|-------------|-----------------|-------|
| Current HEAD | Detached at origin/feature/rebrand (f83c5e0) | Same | `git checkout main` needed |
| Local branches | Only `main` | 4 remote branches | No local feature branches |
| Modified files | `tests/CMakeLists.txt` (+test_room2) | Clean | My earlier investigation change |
| Untracked dirs | `build_test/`, `Testing/` | N/A | Build artifacts |

---

**INVENTORY COMPLETE** — All branches, commits, source locations, and preservation risks documented. The repository contains a fragmented architecture requiring cross-branch fusion for complete PEU recovery.

*Prepared by: OpenCode (Nemotron 3 Ultra)*  
*Date: 2026-12-03*  
*Authority: Founder retains sole final authority*  
*File: `/root/FlowStation-CommandCenter/repos/AI-FlowStation/reports/PEU_REPORT1_LOCAL_REPOSITORY_INVENTORY.md`*