# PEU_REPORT4_DISCONNECTED_FUNCTIONALITY.md
## Sovereign PEU — Disconnected Functionality Register

**Classification:** CRITICAL INTELLIGENCE — Read-Only Investigation  
**Date:** 2026-12-03  
**Authority:** Founder — Sole Final Decision-Maker  
**Status:** COMPLETE — All disconnected components cataloged

---

## EXECUTIVE SUMMARY

This register identifies **37 functional components** that exist in the codebase but are **not connected, not built, not tested, or not integrated** into the operational PEU. Each entry documents what the component contributes and where it could fit in the reconstructed architecture.

**Categories of Disconnection:**
- **NOT IN DAEMON** — Compiled but not linked in `sovereign_daemon`
- **NOT IN CMAKE** — Source exists but not in build system
- **NOT WIRED** — Interfaces exist but no connection between modules
- **SOCKET SERVERS NOT INTEGRATED** — Python servers running but no C++ client
- **BRANCH-ONLY** — Valuable code only in non-main branches
- **CROSS-DIVISION** — Implementations in D2/D3/D4 not integrated with D1

---

## 1. ROOMS NOT IN DAEMON (Critical)

| Component | Location | Status | What It Contributes | Where It Fits |
|-----------|----------|--------|---------------------|---------------|
| **Room 0 (SOC/Sovereign Fuel)** | `src/room0/room0.cpp/hpp` + `room0_soc.cpp/hpp` | **COMPLETE BUT UNWIRED** — key vault, room status board, federal warrants, SOC intel, war mode, predator loop | **Wire into daemon** — connect to Unix Relay for GL consensus; wire CommanderChannel lockdown | Daemon main loop |
| **Room 1 (Logic Lock / 3FA Cert)** | `src/rooms/room1_3fa_cert/` | **COMPLETE BUT UNWIRED** — TOTP, UndisputedCoin, FlexToken validation | **Wire into daemon** — feed 3FA validation to LawGic | Daemon main loop |
| **Room 3 (Retribution)** | `src/rooms/room3_retribution/` | **COMPLETE BUT UNWIRED** — first responder, UnresolvedTarget pipeline | **Wire into daemon** — integrate UnresolvedTarget into LawGic | Daemon main loop |
| **Room 4 (AiZone)** | `src/rooms/room4_aizone/` | **COMPLETE BUT UNWIRED** — threat radar, tank doctrine, threat scoring | **Wire into daemon** — feed threat scores to LawGic | Daemon main loop |
| **Room 5 (SIT)** | `src/rooms/room5_sit/` | **COMPLETE BUT UNWIRED** — special ops, tactical execution | **Wire into daemon** — SIT escalation from LawGic/Buzzkill | Daemon main loop |

**Evidence:** `src/daemon/CMakeLists.txt` only includes `src/rooms/room2_lawgic/room_core.cpp`. `src/daemon/sovereign_daemon.cpp` only instantiates Room 2 (LawGic).

---

## 2. TESTS NOT IN CMAKE (Critical)

| Test | Source | Status | What It Tests | Where It Fits |
|------|--------|--------|---------------|---------------|
| **test_room2** | `tests/test_room2.cpp` (727 lines, 36 tests T01-T36) | **NOT IN CMAKELISTS** — never built | LawGic ignition, 3FA, warrant, Green Light, threat scoring, Room Fall, War Mode, Buzzkill velocity, SOC panel contracts | Add to `tests/CMakeLists.txt` |

**Evidence:** `grep test_room2 tests/CMakeLists.txt` → no results. 36 tests cover: ignition, heartbeat, 3FA incomplete/full, warrant, Green Light, threat scores, TOTP fail, shutdown, SOC panel contracts (threat radar, judge status, court score, override counter, verdict feed, justice log, room fall, warrant tracker, 3FA panel, AVP self-destruct), Buzzkill velocity/escalation/modes/max records/zero tolerance.

---

## 3. PYTHON SERVERS NOT INTEGRATED (Critical)

| Server | Socket | Status | What It Provides | Where It Fits |
|--------|--------|--------|------------------|---------------|
| **Judge Server** | `/tmp/sovereign/judge_python.sock` | **RUNNING BUT NO C++ CLIENT** — HMAC-SHA256 rulings, 3FA validation, sole Green Light issuer | LawGic C++ needs client to call Python Judge | LawGic → Unix socket client |
| **ERM Server** | `/tmp/sovereign/erm_python.sock` | **RUNNING BUT NO C++ CLIENT** — evidence scoring, warrant threshold 0.75 | LawGic/ERM C++ needs client for external scoring | ERM bridge → Unix socket client |

**Critical Security Issues in Both:**
- `TEST_MODE` default bypass (env `SOVEREIGN_TEST_MODE=1` skips HMAC validation)
- Hardcoded `SECRET_KEY = b"SOVEREIGN_JUDGE_MASTER_KEY_CHANGE_IN_PRODUCTION"`
- Socket permissions `0o666` (world-writable)

---

## 4. ERM BRIDGE NOT WIRED (High)

| Component | Location | Status | What It Contributes | Where It Fits |
|---------|----------|--------|---------------------|---------------|
| **erm_bridge.cpp/hpp** | `src/integration/erm_bridge.cpp/hpp` | **EXISTS BUT NOT IN DAEMON** — C++ ↔ Python ERM bridge | Connect C++ LawGic to Python ERM Server | Wire into LawGic/daemon |

**Evidence:** Files exist but not included in `src/daemon/CMakeLists.txt` or instantiated in `sovereign_daemon.cpp`.

---

## 5. MESH SOCKET ENHANCEMENTS BRANCH-ONLY (High)

| Enhancement | Branch | Files | What It Contributes | Where It Fits |
|-------------|--------|-------|---------------------|---------------|
| **Abstract namespace sockets** | `feature/rebrand` + `mesh/socket-layer` | `include/mesh_socket.hpp` | No filesystem files, auto-cleanup | Unix Relay transport |
| **ChaCha20-Poly1305 AEAD** | `feature/rebrand` + `mesh/socket-layer` | `include/mesh_socket.hpp` (AeadCipher class) | Authenticated encryption for TCP gate | Unix Relay + external ingress |
| **NonceStore (30s replay window)** | `feature/rebrand` + `mesh/socket-layer` | `include/mesh_socket.hpp` (NonceCache deque) | O(1) replay detection | Unix Relay replay protection |
| **Per-core sharded epoll workers** | `feature/rebrand` + `mesh/socket-layer` | `include/mesh_socket.hpp` | Scalable I/O | Unix Relay performance |
| **Tiered connection priority** | `feature/rebrand` + `mesh/socket-layer` | `include/mesh_socket.hpp` (ConnPriority: AUTHORITY/EMERGENCY/STANDARD/GATE) | QoS for critical messages | Unix Relay QoS |
| **HKDF Key Derivation** | `feature/rebrand` | `include/mesh_kek.hpp` | Master secret → session keys | Session key diversification |
| **Transfer Token Signing/Verification** | `feature/rebrand` | `include/mesh_transfer_token.hpp` | Cross-room token delegation | Cross-room authorization |

**Risk:** These exist **only in feature/rebrand and mesh/socket-layer branches**. If branches are archived without extraction, all enhancements lost.

---

## 6. BUZZKILL FIXES BRANCH-ONLY (Medium)

| Fix | Branch | Files | What It Fixes | Where It Fits |
|-----|--------|-------|---------------|---------------|
| **Constructor fix** | `feature/rebrand` | `buzzkill_constructor_fix.cpp` | Constructor initialization | Cherry-pick to main |
| **Execute fix** | `feature/rebrand` | `buzzkill_execute_fix.cpp` | Execute logic | Cherry-pick to main |
| **Shutdown fix** | `feature/rebrand` | `buzzkill_shutdown_fix.cpp` | Cleanup on shutdown | Cherry-pick to main |
| **HPP additions** | `feature/rebrand` | `buzzkill_hpp_additions.hpp` | Header declarations | Cherry-pick to main |

---

## 7. HISTORICAL ROOM 3 (RETRIBUTION) BRANCH-ONLY (Medium)

| Component | Branch | Files | What It Contributes | Where It Fits |
|-----------|--------|-------|---------------------|---------------|
| **Room 3 Retribution Core** | `feature/rebrand` | `archive/room_core_reference/room_core.cpp/h` | First responder on token failure, UnresolvedTarget pipeline, RecoveryShard, RetributionMode (STANDBY/ACTIVE/WAR/COMMANDING) | Integrate UnresolvedTarget pipeline into LawGic `predator_hunt()` / `on_room_failed()` |

---

## 8. D4 ADVANCED ENFORCEMENT NOT WIRED (High)

| Component | Repo | Status | What It Contributes | Where It Fits |
|-----------|------|--------|---------------------|---------------|
| **Censor (1087 lines)** | D4 `main` | **BUILDS BUT UNWIRED** — 7 modes (ADVISE→PURGE), warrant+GL required, SIT escalation, judge receipts | Advanced enforcement policy engine | Wire to real ERM + Buzzkill |
| **CrossBolt** | D4 `main` | **BUILDS** — libsodium PIN A/B, replay/stale protection, hardware DNA (TPM 2.0/CPU ID/PUF) | Hardware-bound identity, hardware DNA | Fuse with HKDF/Transfer Tokens |
| **BlackSeal** | D4 `main` | **BUILDS** — <2ms isolation, container/process isolation | Instant containment | Pre-enforcement containment |
| **React** | D4 `main` | **BUILDS** — 4-tier escalation response | Tiered response | Post-Censor escalation |
| **Reflex** | D4 `main` | **BUILDS** — sub-ms hardware interrupt response | Hardware-speed halt | Ultimate safety boundary |
| **PredatorGate** | D4 `main` | **BUILDS** — production C++, RAM wiper, fuel flow, stats | Token validation, rate limiting | Replace PEU PredatorGate |
| **Fuel/Coin Systems** | D4 `main` | **BUILDS** — UndisputedCoin, FlexToken with libsodium | Modern crypto tokens | Replace PEU TokenEngine |

**Critical Blockers:**
- D4 CMake only builds: `crossbolt`, `monitus`, `censor`, `undisputed_coin`, `flex_token`
- Sectors S0-S6 NOT in CMakeLists.txt
- ERM stub (`erm_stub.hpp`) always returns `false` → **Censor non-functional**

---

## 9. D2 CAPABILITIES NOT INTEGRATED (Medium)

| Component | Repo | Status | What It Contributes | Where It Fits |
|-----------|------|--------|---------------------|---------------|
| **PredatorGate C++** | D2 `main` | **PRODUCTION-READY** — RAM wiper, fuel flow, strike system, stats, tests | Replace PEU PredatorGate | Port to PEU |
| **Figure-8 8CV Topology** | D2 `main` | **NOVEL** — Dual-loop (Top: R1+R3→R2→R1; Bottom: R4+R5→R2→R3), entropy gates, HealthScorer grace period | Enhanced mesh timing | Evaluate for PEU 8CV |
| **HealthScorer** | D2 `main` | **COMPLETE** — Grace period (15 cycles), healthy threshold (222 cycles), degraded/critical/failed states | Health monitoring | Integrate into PEU 8CV |
| **Entropy Gates** | D2 `main` | **COMPLETE** — Cross-loop entropy mixing | Key diversification | Fuse with HKDF |

---

## 10. D3 CAPABILITIES NOT INTEGRATED (Medium)

| Component | Repo | Status | What It Contributes | Where It Fits |
|-----------|------|--------|---------------------|---------------|
| **Monitus ProofEngine (HMAC)** | D3 `main` | **COMPLETE** — 6-component HMAC-SHA256 derivation (master secret, hardware DNA, flow cycle, sector, entropy, tick salt) | Cryptographic evidence validation | Fuse with CampaignCorrelator |
| **CrossoverNode (SHA-256)** | D3 `main` | **COMPLETE** — Heterogeneous redundancy (HMAC vs SHA-256) | Cross-validation | Must resolve HMAC/XOR first |
| **ExecutorNode (XOR)** | D3 `main` | **BROKEN** — XOR verification vs ProofEngine HMAC | **CRYPTO MISMATCH** | Fix: unify to HMAC |
| **Surgical Halt** | D3 `main` | **COMPLETE** — Hardware safety interlock | Hardware safety boundary | Fuse with D4 Reflex |

---

## 11. CROSS-CUTTING DISCONNECTIONS

| Disconnection | Components Affected | Impact |
|---------------|---------------------|--------|
| **CampaignCorrelator → HookNullifier/DoomSquad/CommanderChannel** | Response escalation chain | Escalation chain not wired — CampaignCorrelator campaigns never trigger response modules |
| **LawGic → Unix Relay** | Green Light broadcast | `relay_to_room_zero()` only logs; no `relay.green_light()` call |
| **LawGic → Python Judge Server** | Green Light issuance | No C++ Unix socket client to Python Judge |
| **LawGic → ERM** | Warrant creation | No event push from ERM to LawGic; manual only |
| **Room 0 → Unix Relay** | Green Light consensus | Room 0 not in daemon; no consensus logic executed |
| **HookNullifier → DoomSquad** | Auto-escalation | `escalateFromNullifier()` exists but never called |
| **DoomSquad → CommanderChannel** | Failure alerting | `getFailures()` exists but CommanderChannel monitor loop not connected |
| **CampaignCorrelator → Watchlist** | Tracking | `addFromCampaign()` exists but never called from CampaignCorrelator |
| **test_room2 → CMake** | Test coverage | 36 tests never run |
| **Python Judge/ERM → C++** | Authority services | No C++ clients for Unix socket services |

---

## 12. SUMMARY TABLE

| Category | Count | Critical | High | Medium |
|----------|-------|----------|------|--------|
| Rooms not in daemon | 5 | 5 | 0 | 0 |
| Tests not in CMake | 1 | 1 | 0 | 0 |
| Python servers not integrated | 2 | 2 | 0 | 0 |
| ERM bridge not wired | 1 | 0 | 1 | 0 |
| Mesh socket enhancements (branch-only) | 7 | 0 | 7 | 0 |
| Buzzkill fixes (branch-only) | 4 | 0 | 0 | 4 |
| Historical Room 3 (branch-only) | 1 | 0 | 0 | 1 |
| D4 advanced enforcement | 7 | 0 | 7 | 0 |
| D2 capabilities | 4 | 0 | 0 | 4 |
| D3 capabilities | 4 | 0 | 1 | 3 |
| Cross-cutting disconnections | 10 | 5 | 3 | 2 |
| **TOTAL** | **49** | **13** | **19** | **17** |

---

**REGISTER COMPLETE** — All 49 disconnected functional components cataloged with source location, contribution, and integration target. Critical path items (13) block operational PEU; High items (19) block advanced capabilities; Medium items (17) enhance robustness.

*Prepared by: OpenCode (Nemotron 3 Ultra)*  
*Date: 2026-12-03*  
*Authority: Founder retains sole final authority*  
*File: `/root/FlowStation-CommandCenter/repos/AI-FlowStation/reports/PEU_REPORT4_DISCONNECTED_FUNCTIONALITY.md`*