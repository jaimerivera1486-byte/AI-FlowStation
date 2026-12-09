# W4_P1_001_RECONSTRUCTION_MAP.md
## Reconstruction Selection Map — W4-P1-001 TECUANI IMPERIAL

**Mission**: W4-P1-001 — Sovereign PEU Reconstruction, Reconfiguration & Build Stabilization
**Document ID**: W4-P1-001-RECON-MAP
**Classification**: Founder-Controlled Reconstruction Mission
**Authority**: Founder — Sole Final Architectural Decision-Maker
**Date**: 2026-12-04
**Status**: COMPLETE — Reconstruction Selection Phase (P1-B)
**Classification**: FOUNDER EYES ONLY

---

## 1. RECONSTRUCTION STRATEGY OVERVIEW

**Primary Baseline**: **D1 Sovereign_PEU @ `6957962b7e82c45265887d96bf81397a0bc8be36`** (main branch HEAD)

This commit contains the **merged strongest baseline**:
- ✅ Complete original 6-room implementation (Room 0-5 in `src/rooms/`)
- ✅ Feature/rebrand mesh/socket improvements (SovereignController, mesh_socket, mesh_kek)
- ✅ Fix/restore-core-build UndisputedCoin (456 lines, merged at 46e671e)
- ✅ All burners, integration layer, Python services, daemon

**Recovery Candidates from Historical Branches**:

| Branch | Recovery Target | Status |
|--------|-----------------|--------|
| `mesh/socket-layer` | HKDF-SHA256, ChaCha20-Poly1305 AEAD, NonceStore, per-core epoll, abstract namespace sockets | **SELECTED** for WP2 Crypto Foundation |
| `feature/rebrand` | Room 3 Retribution (archived) | **ALREADY IN MAIN** (src/rooms/room3_retribution/) |
| `fix/restore-core-build` | Clean UndisputedCoin | **ALREADY IN MAIN** (merged at 46e671e) |
| `organize-files` (D2) | Connector deletions | **DOCUMENTED ONLY** — shows what NOT to delete |
| `refactor/modularize-burners` (D2) | Modular burner interfaces | **DOCUMENTED** — interface design reference |

---

## 2. COMPONENT-BY-COMPONENT RECONSTRUCTION SELECTION

### 2.1 Room 0 — Apex / Sovereign Fuel

| Option | Source | Decision | Rationale |
|--------|--------|----------|-----------|
| **Primary** | Main: `room0.cpp`, `room0.hpp`, `room0_soc.cpp`, `room0_soc.hpp` | ✅ **SELECTED** | Complete daemon entry, boot coordination, port management |
| Alternative | mesh/socket-layer: `mesh_socket.hpp` integration | ⚠️ **MERGE** | Socket tuning, priority dispatch to enhance Room 0 comms |

**Reconstruction Actions**:
1. Verify Room 0 daemon integration (compile, link, reachability)
2. Enhance with mesh/socket-layer socket tuning (SO_REUSEPORT, priority dispatch)
3. Ensure ScrambleBoot key delivery via Room 0 ports

### 2.2 Room 1 — CypheReignTrigger (3FA Certification)

| Option | Source | Decision | Rationale |
|--------|--------|----------|-----------|
| **Primary** | Main: `src/rooms/room1_3fa_cert/` (room_core.cpp, room_core.h, room1.cpp, room1.hpp) | ✅ **SELECTED** | Complete 3FA collection, TOTP, Undisputed/FLEX minting |
| Alternative | None needed | — | Room 1 fully present in main |

**Reconstruction Actions**:
1. Add Room 1 to daemon CMakeLists.txt (currently missing)
2. Wire AuthFlow callbacks for Room 1
3. Verify 3FA cryptographic validation (not boolean-only)

### 2.3 Room 2 — LawGic (Sole Green Light Authority)

| Option | Source | Decision | Rationale |
|--------|--------|----------|-----------|
| **Primary** | Main: `src/rooms/room2_lawgic/` (room_core.cpp 1,060 lines, room_core.h) | ✅ **SELECTED** | Only complete Judge implementation; requires crypto hardening (WP3) |
| Alternative | Python Judge (`judge_server.py`) | ⚠️ **BRIDGE ONLY** | HMAC authority; connect via JudgeBridge (WP4) |
| Alternative | feature/rebrand | ❌ **REJECTED** | Deleted LawGic (1,060 → 58 lines EvoFuse stub) |

**Reconstruction Actions** (WP3 - Highest Priority):
1. Replace boolean 3FA with cryptographic receipt validation
2. Implement Green Light HMAC signature verification
3. Harden Room 3 override with HMAC authentication
4. Fix Room Fall detection with actual 3FA validation
5. Replace Justice Log `std::hash` with HMAC-SHA256
6. Ensure War Mode bypass removed from GreenLightTrigger

### 2.4 Room 3 — Retribution Force

| Option | Source | Decision | Rationale |
|--------|--------|----------|-----------|
| **Primary** | Main: `src/rooms/room3_retribution/` (room_core.cpp, room_core.h) | ✅ **SELECTED** | Complete implementation (910 lines); matches archived version |
| Alternative | feature/rebrand archive | 📋 **VERIFIED** | `archive/room_core_reference/room_core.cpp` hash matches main |

**Reconstruction Actions**:
1. Add Room 3 to daemon CMakeLists.txt (currently missing)
2. Wire AuthFlow callbacks for Room 3
3. Verify warrant reception, ERM bridge submission
4. Ensure RetributionMode state machine (STANDBY/ACTIVE/WAR/COMMANDING)
5. Connect UnresolvedTarget tracking and command doctrine

### 2.5 Room 4 — AiZone (Threat Locator / Interceptor)

| Option | Source | Decision | Rationale |
|--------|--------|----------|-----------|
| **Primary** | Main: `src/rooms/room4_aizone/` (room_core.cpp, room_core.h, aizone.cpp, tank_doctrine.cpp) | ✅ **SELECTED** | Complete Tank doctrine (579 lines), threat acquisition, network flow monitor, Tank Token request |
| Alternative | None needed | — | Room 4 fully present in main |

**Reconstruction Actions**:
1. Add Room 4 to daemon CMakeLists.txt (currently missing)
2. Wire UnixRelay socket `/var/run/sovereign/room4.sock`
3. Verify Tank Token request flow to LawGic
4. Connect threat classification and zone awareness
5. Ensure warrant receiver functional

### 2.6 Room 5 — SIT / Doom Squad

| Option | Source | Decision | Rationale |
|--------|--------|----------|-----------|
| **Primary** | Main: `src/rooms/room5_sit/` (room_core.cpp, room_core.h, sit.cpp, sit.hpp) | ✅ **SELECTED** | Complete honeypot deployment, active drops, commander auth, SIT escalation |
| Alternative | None needed | — | Room 5 fully present in main |

**Reconstruction Actions**:
1. Add Room 5 to daemon CMakeLists.txt (currently missing)
2. Wire UnixRelay socket `/var/run/sovereign/room5.sock`
3. Verify commander authorization (3FA + Operator)
4. Connect SIT escalation (3 zaps → escalate)
5. Preserve Bounty/Wanted/honeypot as PROTOCOL ONLY (separate authorization)

---

## 3. BURNER & CRYPTO LAYER RECONSTRUCTION

### 3.1 TokenEngine / UNDISPUTED / FLEX / PredatorGate

| Component | Source | Decision | Rationale |
|-----------|--------|----------|-----------|
| **TokenEngine** | Main: `src/burners/token.cpp/hpp` | ✅ **SELECTED** | Complete HMAC-SHA256, SecureBuffer<64>, mlock; **FIX PLACEHOLDER** (WP2) |
| **UNDISPUTED Coin** | Main: `src/burners/undisputed_coin.cpp/hpp` | ✅ **SELECTED** | 6-comp HMAC, decoy layer, tick salt 0.27s; clean (from fix/restore-core-build) |
| **FLEX Token** | Main: (in token.cpp) | ✅ **SELECTED** | 2-factor validation (factor_one + factor_two) |
| **PredatorGate** | Main: `src/burners/predator_gate.cpp/hpp` | ✅ **SELECTED** | HMAC-SHA256, replay protection, strike/burn, rate limiting |
| **ScrambleBoot** | Main: `src/burners/scramble_boot.cpp/hpp` | ✅ **SELECTED** | Hardware-bound boot, rotation, MDM detection, force recovery |

**Critical Fix Required** (WP2):
- **TokenEngine PLACEHOLDER fallback**: `daemon.cpp:68` `if (!master_secret) master_secret = "PLACEHOLDER"` → **REMOVE**, require env var, fail closed

### 3.2 ERM & Judge Connectivity

| Component | Source | Decision | Rationale |
|-----------|--------|----------|-----------|
| **C++ ERM** | Main: `src/burners/erm.cpp/hpp` | ✅ **SELECTED** | Functional store; **REMOVE MOCK FALLBACK** in ERMBridge (WP4) |
| **ERMBridge** | Main: `src/integration/erm_bridge.cpp/hpp` | ✅ **SELECTED** | **REMOVE FAIL-OPEN** mock (returns 0.90/passed on connect failure) |
| **JudgeBridge** | Main: `src/auth/judge_bridge.cpp/hpp` | ✅ **SELECTED** | Complete but **NOT WIRED** in daemon; wire in main loop (WP4) |
| **Python Judge** | Main: `python/sovereign/judge_server.py` | ⚠️ **HARDEN** | Remove TEST_MODE, rotate SECRET_KEY, fix socket perms (0666→0600) |
| **Python ERM** | Main: `python/sovereign/erm_server.py` | ⚠️ **HARDEN** | Fix socket perms, add auth, replay protection |

### 3.3 Mesh/Socket Crypto Recovery (from mesh/socket-layer)

| Capability | Source | Decision | Integration Target |
|------------|--------|----------|-------------------|
| **HKDF-SHA256** | `mesh/socket-layer:include/mesh_kek.hpp` | ✅ **RECOVER** | WP2: Key derivation for TokenEngine, PredatorGate, ScrambleBoot |
| **ChaCha20-Poly1305 AEAD** | `mesh/socket-layer:include/mesh_socket.hpp` | ✅ **RECOVER** | WP2: External TCP gate encryption |
| **NonceStore** | `mesh/socket-layer:include/mesh_socket.hpp` (deque-based) | ✅ **RECOVER** | WP2, WP5: Atomic replay protection (replace broken check_and_mark) |
| **Per-core epoll** | `mesh/socket-layer:include/mesh_socket.hpp` | ✅ **RECOVER** | WP1: Daemon scalability |
| **Abstract namespace sockets** | `mesh/socket-layer:include/mesh_socket.hpp` | ✅ **RECOVER** | WP4: Auto-cleanup, no filesystem files |
| **Priority dispatch** | `mesh/socket-layer:include/mesh_socket.hpp` | ✅ **RECOVER** | WP1: Room 0 > Room 3 > standard priority |

---

## 4. INTEGRATION LAYER RECONSTRUCTION

### 4.1 Authority Flow Components

| Component | Source | Decision | Required Work |
|-----------|--------|----------|---------------|
| **AuthFlow** | Main | ✅ **SELECTED** | Wire callbacks for Rooms 1,3,4,5 |
| **GreenLightTrigger** | Main | ✅ **SELECTED** | Remove War Mode bypass; add GL signature verification |
| **UnixRelay** | Main (room0_soc, mesh_socket) | ✅ **SELECTED** | Add HMAC message auth; wire all 6 rooms |
| **Sovereign Daemon** | Main | ✅ **SELECTED** | Verify init order, Room 0-5 integration, shutdown |

---

## 5. D2/D3/D4/D5 INTEGRATION POINTS

### 5.1 D2 — Sovereign_FC_FLOWStation (PredatorGate C API)

| Component | Source | Decision |
|-----------|--------|----------|
| **PredatorGate C API** | D2 worktree: `predator_gate/include/predator_bridge_api.hpp` | ✅ **VERIFY COMPATIBILITY** with D1 PredatorGate |
| **TokenEngine/FLEX/UNDISPUTED** | D2 worktree | ✅ **VERIFY IDENTICAL** to D1 |

### 5.2 D3 — Triage_Monitus- (Monitus ProofEngine)

| Component | Source | Decision |
|-----------|--------|----------|
| **ProofEngine** | D3 worktree: `src/sectors/s0_monitus/monitus_proof_engine.cpp` | ✅ **INTEGRATE** for Monitus Recovery Mode (WP6) |
| **ExecutorNode** | D3 worktree | ⚠️ **FIX XOR→HMAC** before integration |
| **Sector4Interceptor** | D3 worktree | 📋 **REFERENCE** for Sector 4 design |

### 5.3 D4 — FC_FLOW- (Enforcement Components)

| Component | Source | Decision |
|-----------|--------|----------|
| **Censor** | D4: `core_engine/src/enforcement/censor.cpp` (and variants) | 📋 **DOCUMENT** — ERM stub breaks it; wire real ERM in WP4 |
| **CrossBolt** | D4 worktree | ✅ **VERIFY** — only verified D4 component |
| **ERM Stub** | D4: `core_engine/include/fc_flow/enforcement/erm_stub.hpp` | ❌ **REMOVE** in WP4 — replace with real ERM |
| **Other 8 components** | D4 CMakeLists (not built) | 📋 **ACTIVATE** in WP4 after ERM wired |

### 5.4 D5 — AI-FlowStation (Central Evidence Hub)

| Component | Source | Decision |
|-----------|--------|----------|
| **Mission Reporting** | D5 worktree: `dashboard/flow_server.py`, `division_registry/`, `governance/` | 📋 **HOST** W4 deliverables (not authority owner) |

---

## 6. RECONSTRUCTION PRIORITY MATRIX

| Priority | Work Package | Components | Dependencies |
|----------|--------------|------------|--------------|
| **P0** | **WP1: Native Build Foundation** | CMakeLists, all Room targets, daemon link | None |
| **P0** | **WP2: Crypto Foundation** | TokenEngine PLACEHOLDER, HKDF, AEAD, NonceStore | WP1 |
| **P0** | **WP3: LawGic Authority** | 3FA crypto, GL sig verify, Room3/RoomFall, Justice HMAC | WP2 |
| **P0** | **WP4: ERM/Judge Connectivity** | ERMBridge mock removal, JudgeBridge wiring, Python hardening | WP2, WP3 |
| **P1** | **WP5: Tecuani Enforcer** | PredatorGate hardening, atomic nonce, quota | WP2, WP3, WP4 |
| **P1** | **WP6: Monitus Recovery** | Recovery states, evidence preservation, no auth bypass | WP3, WP4, WP5 |
| **P1** | **WP7: Coordinated Ops** | Sector Zone / Containment Alert interfaces | WP5, WP6 |

---

## 7. RECONSTRUCTION EXCLUSIONS (Explicitly NOT in Phase 1)

| Excluded | Reason |
|----------|--------|
| **Force Secure deployment** | Future integration target (FD-MIG decisions pending) |
| **Tank Token activation** | Requires FD-TT-001–008 decisions |
| **Live Bounty/Wanted missions** | Protocol only; separate authorization |
| **Live honeypot deployment** | Safety bounds require FD-HONEYPOT decisions |
| **Industrial actuation** | Explicitly prohibited |
| **Automatic NUKE/cascade** | Explicitly prohibited (Buzzkill legacy preserved only) |
| **War Mode bypass restoration** | Explicitly prohibited |
| **Mock-to-production promotion** | Explicitly prohibited |

---

## 8. RECONSTRUCTION MAP CERTIFICATION

**Selection Criteria Applied**:
1. ✅ Strongest available implementation (by evidence)
2. ✅ Preserves original capabilities and authority doctrine
3. ✅ No simplified stubs replacing historical functionality
4. ✅ Historical branches documented for recovery, not discarded
5. ✅ Authority boundaries preserved (LawGic sole GL, Operator ultimate)
6. ✅ No automatic authorization bypasses introduced

**Founder Review Required For**:
- FD-ARCH-001 through FD-ARCH-023 (Architecture decisions)
- FD-SEC-001 through FD-SEC-011 (Security decisions)
- FD-TT-001 through FD-TT-008 (Tank Token decisions)
- FD-MIG-001 through FD-MIG-008 (Force Secure migration decisions)

---

**Document Complete**: W4_P1_001_RECONSTRUCTION_MAP.md
**Classification**: FOUNDER EYES ONLY
**Status**: COMPLETE — Reconstruction Selection Phase (P1-B)
**Authority**: Founder — Sole Final Architectural Decision-Maker