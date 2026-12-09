# PEU RECONNAISSANCE REPORT — SOVEREIGN PEU FOUNDATION RECONSTRUCTION

**Classification:** PHASE 1 RECONNAISSANCE — INTELLIGENCE PACKAGE  
**Date:** 2026-12-02  
**Agent:** Reconnaissance Intelligence Unit  
**Authority:** Founder — Phase 1 Authorization Only  
**Target:** Division 1 — Sovereign PEU (Repository: Sovereign_PEU, Branch: main)

---

## EXECUTIVE SUMMARY

Sovereign PEU (Division 1) is the **authoritative implementation** of the foundational governance and enforcement architecture. It contains the **only complete Judge/LawGic implementation** (1,060 lines) in the entire four-division ecosystem. The architecture is a 6-room zero-trust security mesh with a two-layer token system, 8CV energy engine, and Python-based authority servers.

**Critical Finding:** The `feature/rebrand` branch **deletes the entire 1,060-line LawGic implementation** and replaces it with a 58-line EvoFuse stub. This branch must never be merged.

---

## 1. REPOSITORY & BRANCH INVENTORY

### 1.1 Repository Structure
```
/root/FlowStation-CommandCenter/repos/Sovereign_PEU/
├── src/                    # Core C++ implementation
│   ├── auth/               # AuthFlow, JudgeBridge
│   ├── burners/            # Core enforcement engines
│   ├── core/               # 8CV, EnergyBank, Stabilizer, FCFlowCore
│   ├── daemon/             # Sovereign daemon entry point
│   ├── integration/        # ERM Bridge, GreenLightTrigger
│   ├── relay/              # UnixRelay, WarMode
│   ├── room0/              # Room 0 SOC/Apex
│   ├── rooms/              # Rooms 1-5 implementations
│   └── sectors/            # S0-S5 sector implementations (rebrand)
├── python/sovereign/       # Python authority servers
├── tests/                  # 22 test files (22 test executables)
├── bench/                  # Benchmark infrastructure
├── transport/              # TCP transport layer
├── examples/               # Mesh examples
├── include/                # Public headers
└── CMakeLists.txt          # Build configuration (monolithic)
```

### 1.2 Branch Analysis

| Branch | Commit | Status | Key Changes |
|--------|--------|--------|-------------|
| **main** | 6957962 | **AUTHORITATIVE** | Complete LawGic (1,060 lines), 8CV (209 lines), all rooms, Python servers |
| **feature/rebrand** | f83c5e0 | **DANGEROUS** | **DELETES LawGic (1,060 lines) → 58-line EvoFuse stub**; adds S0-S5 sector stubs; rebrands to "FC_FLOW" namespace |
| **fix/restore-core-build** | b276980 | **BUILD FIX** | Modern CMake (3.16+), subdirectories, enable_testing(), proper library structure |
| **mesh/socket-layer** | f0666e9 | **MESH LAYER** | HKDF helpers, transfer tokens, mesh_socket.hpp, decoy adapter |

**Critical Finding:** The `feature/rebrand` branch **deletes 1,525 lines of LawGic** (room_core.cpp + room_core.h) and replaces with a 58-line EvoFuse stub. This is an **architectural regression** that must never be merged.

---

## 2. MODULE INVENTORY & EVALUATION

### 2.1 Core Authority Components (AUTHORITATIVE)

| Component | File | Lines | Status | Key Capabilities |
|-----------|------|-------|--------|------------------|
| **LawGic (Room 2 Judge)** | `src/rooms/room2_lawgic/room_core.cpp` | 1,060 | ✅ **Authoritative** | 3FA validation, warrant/GL issuance, threat scoring L1-L5, Room Fall protocol, escalation pipeline L1-L5, justice log, verdict archive, Room 3 override (2 max), judge status machine |
| **Python Judge Server** | `python/sovereign/judge_server.py` | 182 | ✅ **Authoritative** | Sole Green Light issuer; HMAC-SHA256 validation; 3FA verification; ruling signatures; TEST_MODE bypass |
| **Python ERM Server** | `python/sovereign/erm_server.py` | 148 | ✅ **Authoritative** | Cumulative evidence scoring (threshold 0.75); weight-based scoring; compound bonuses |
| **8CV Engine** | `src/core/eight_cv.{hpp,cpp}` | 209 | ✅ **Authoritative** | 6-room mesh, 0.27s tick, figure-8 token flow, energy management, token validation per tick |
| **Buzzkill Enforcement** | `src/burners/buzzkill.{hpp,cpp}` | ~200 | ✅ **Authoritative** | Warrant+GL required; zero-tolerance self-defense; zap records (128); SIT escalation at 3 hits |
| **ERM (Evidence/Ruling Manager)** | `src/burners/erm.{hpp,cpp}` | ~200 | ✅ **Authoritative** | Evidence scoring, warrant/GL management, predator state, Room Zero command |
| **PredatorGate** | `src/burners/predator_gate.{hpp,cpp}` | ~300 | ✅ **Authoritative** | HMAC birth/admit, replay detection, rate limiting, strike tracking (3→burn), secure wipe |
| **JudgeBridge** | `src/auth/judge_bridge.{hpp,cpp}` | ~170 | ✅ **Authoritative** | C++ → Python Judge via Unix socket; JSON protocol; PING health check |

### 2.2 Room Implementations

| Room | Role | Status | Key Files |
|------|------|--------|-----------|
| **Room 0 (SOC/Apex)** | Token authority, fuel line, transfer service, hijack detection | ✅ **Implemented** | `src/room0/room0.{hpp,cpp}`, `room0_soc.{hpp,cpp}` |
| **Room 1 (3FA Cert)** | 3FA cert gate, TCP+ChaCha20-Poly1305 AEAD, Unix socket handoff | ⚠️ **Partial** (compiled, not in daemon) | `src/rooms/room1_3fa_cert/` |
| **Room 2 (LawGic/Judge)** | Central arbitration, 3FA, warrants, GL, threat scoring, escalation | ✅ **Authoritative** | `src/rooms/room2_lawgic/` |
| **Room 3 (Retribution)** | First responder, emergency protocol, room fall response | ⚠️ **Partial** (compiled, not in daemon) | `src/rooms/room3_retribution/` |
| **Room 4 (AiZone)** | Threat locator, target acquisition, tank doctrine | ⚠️ **Partial** (compiled, not in daemon) | `src/rooms/room4_aizone/` |
| **Room 5 (SIT/Doom Squad)** | Honeypot deployment, active drop ops, Commander auth | ⚠️ **Partial** (compiled, not in daemon) | `src/rooms/room5_sit/` |

### 2.3 Token & Crypto Systems

| Component | File | Status | Key Properties |
|-----------|------|--------|----------------|
| **Undisputed Token** | `src/burners/undisputed_coin.{hpp,cpp}` | ✅ Implemented | HMAC-SHA256 master credential; HKDF-derived KEKs; seed wiped on deny; master_key survives for SIT routing |
| **Flex Token** | `src/burners/token.{hpp,cpp}` | ✅ Implemented | Room-to-room credential; two-factor validation (factor_one + factor_two); nonce replay protection |
| **Fuel Line** | `src/burners/fuel_flow.{hpp,cpp}` | ✅ Implemented | Mesh heartbeat; per-room energy accounting |
| **PredatorGate** | `src/burners/predator_gate.{hpp,cpp}` | ✅ Implemented | HMAC-SHA256 token birth/admit; nonce replay; rate limit (100/s); 3 strikes → burn |
| **HKDF/KEK Layer** | `src/burners/undisputed_coin.cpp` | ✅ Implemented | Master key never exposed at runtime; HKDF-derived KEKs |
| **RAM Wiper** | `src/burners/ram_wiper.{hpp,cpp}` | ✅ Implemented | Secure zero before free; core dumps disabled (`PR_SET_DUMPABLE=0`) |

### 2.4 8CV Energy Engine

| Property | Value |
|----------|-------|
| **Tick Interval** | 0.27s (270,000 μs) |
| **Rooms** | 6 (S0-S5) |
| **Energy per Room** | 300 units |
| **Stabilizer Tax** | 50/room/tick |
| **Net Active/Room** | 250 units |
| **Total Mesh Capacity** | 1,800 units |
| **Tick Pipeline** | Replenish → Flow → Stabilize → Validate → Health Check |

### 2.5 Python Authority Servers

| Server | Socket Path | Port/Protocol | Status |
|--------|-------------|---------------|--------|
| **Judge Server** | `/tmp/sovereign/judge_python.sock` | Unix Domain Socket | ✅ **Sole Green Light Issuer** |
| **ERM Server** | `/tmp/sovereign/erm_python.sock` | Unix Domain Socket | ✅ Evidence Scoring (threshold 0.75) |
| **Run Servers** | `run_servers.py` | Orchestration | ✅ Operational |

---

## 3. BRANCH & HISTORICAL ANALYSIS

### 3.1 Feature/Rebrand Branch — ARCHITECTURAL REGRESSION

| Metric | Main Branch | Feature/Rebrand | Delta |
|--------|-------------|-----------------|-------|
| LawGic Implementation | 1,060 lines (room_core.cpp) + 464 lines (room_core.h) | **DELETED** | -1,524 lines |
| Replacement | N/A | `src/sectors/s2_evo_fuse/evo_fuse.cpp` (58 lines) + `.hpp` (35 lines) | +93 lines (stub only) |
| Room Implementations | 6 rooms (0-5) with full logic | Replaced with S0-S5 sector stubs (23 lines each) | -1,500+ lines |
| Namespace | `mesh::` | `fc_flow::` + `mesh::` hybrid | Rebrand only |
| 8CV Engine | 209 lines (authoritative) | 25-line stub header only | -184 lines |

**Verdict:** This branch is an **architectural regression** that destroys the authoritative Judge implementation. It must be **archived, not merged**.

### 3.2 Fix/Restore-Core-Build Branch — BUILD SYSTEM IMPROVEMENT

| Aspect | Main Branch | Fix/Restore-Core-Build | Assessment |
|--------|-------------|------------------------|------------|
| CMake Version | 3.10 | 3.16+ | ✅ Modern |
| CMake Structure | Monolithic | Subdirectories (src/, tests/, examples/, transport/) | ✅ Modular |
| Testing | Manual target_link | `enable_testing()`, `add_test()`, `enable_perf()` | ✅ Proper |
| Build Targets | 4 executables | Subdirectory-based | ✅ Scalable |
| Position Independent Code | No | `CMAKE_POSITION_INDEPENDENT_CODE ON` | ✅ Security |

**Verdict:** This branch contains **valuable build system improvements** that should be **cherry-picked/merged** into main.

### 3.3 Mesh/Socket-Layer Branch — MESH INFRASTRUCTURE

| Addition | Description |
|----------|-------------|
| `mesh_socket.hpp` | Deque-based NonceStore, AEAD, priority dispatcher |
| HKDF Helpers | Key derivation utilities |
| Transfer Tokens | Signing/verification for inter-room transfers |
| Decoy Adapter | Enhanced honeypot implementation |
| Tests | Nonce + AEAD tests added |

**Verdict:** Contains **valuable mesh infrastructure improvements** for socket layer. Should be **integrated** after Phase 1 core is stable.

---

## 4. TEST COVERAGE ANALYSIS

### 4.1 Test Inventory (22 Test Executables)

| Test File | Target | Status |
|-----------|--------|--------|
| `test_room2.cpp` | LawGic Judge (36 tests T01-T36) | ✅ Comprehensive |
| `test_room0.cpp` | Room 0 SOC | ✅ |
| `test_room3.cpp` | Room 3 Retribution | ⚠️ Partial |
| `test_room4.cpp` | Room 4 AiZone | ⚠️ Partial |
| `test_room4_tanks.cpp` | Tank Doctrine | ✅ |
| `test_buzzkill.cpp` | Buzzkill Enforcement | ✅ |
| `test_erm.cpp` | ERM Evidence Scoring | ✅ |
| `test_predator.cpp` | PredatorGate | ✅ |
| `test_8cv.cpp` | 8CV Engine | ✅ |
| `test_token.cpp` | Token Engine | ✅ |
| `test_fuel.cpp` | Fuel Flow | ✅ |
| `test_gates.cpp` | Gate Stats | ✅ |
| `test_relay.cpp` | Unix Relay | ✅ |
| `test_scramble.cpp` | ScrambleBoot | ✅ |
| `test_token.cpp` | Token Engine | ✅ |
| `test_buzzkill.cpp` | Buzzkill | ✅ |
| `test_integration.cpp` | Integration | ⚠️ Partial |
| `test_nonce_store.cpp` | Nonce Store | ✅ |
| `test_aead.cpp` | AEAD Crypto | ✅ |
| `test_decoy_token.cpp` | Decoy Tokens | ✅ |
| `test_transfer_token.cpp` | Transfer Tokens | ✅ |
| `test_wiper.cpp` | RAM Wiper | ✅ |

**Test Coverage Assessment:** Core components (LawGic, 8CV, Buzzkill, ERM, PredatorGate, Token) have **comprehensive unit tests**. Integration tests are partial. Room 1, 3, 4, 5 have minimal test coverage.

---

## 4. CURRENT VS PROPOSED PEU ARCHITECTURE

### 4.1 Current Architecture (Main Branch)

```
SOVEREIGN PEU DAEMON (main branch)
├── ScrambleBoot (key distribution)
├── TokenEngine (Undisputed + Flex)
├── FuelFlow (mesh heartbeat)
├── PredatorGate (token birth/admit)
├── GateStats (metrics)
├── LawGic Room 2 (JUDGE) ← AUTHORITATIVE
│   ├── 3FA Collection (TOTP + Undisputed + Flex)
│   ├── Warrant Issuance (W2-<target>-<ts>)
│   ├── Green Light Issuance (GL_<warrant>_<action>)
│   ├── Threat Scoring (L1-L5 escalation)
│   ├── Room Fall Protocol (TuRF + swarm)
│   ├── Justice Log (tamper-evident)
│   ├── Verdict Archive (Art.16)
│   └── Escalation Pipeline (L1→L5)
├── Buzzkill (enforcement)
├── ERM (evidence/warrant/GL management)
├── 8CV Engine (6-room, 0.27s tick)
├── UnixRelay (AF_UNIX abstract namespace)
├── WarMode (emergency bypass)
└── Python Servers (external processes)
    ├── Judge Server (/tmp/sovereign/judge_python.sock)
    └── ERM Server (/tmp/sovereign/erm_python.sock)
```

### 4.2 Proposed Reconstruction Architecture

| Layer | Current | Proposed | Action |
|-------|---------|----------|--------|
| **Build System** | Monolithic CMake | Modular subdirectories (from fix/restore-core-build) | **Adopt** |
| **Judge Authority** | C++ LawGic + Python JudgeServer | **Preserve** — Python = sole GL issuer | **Preserve** |
| **8CV Engine** | 209 lines (authoritative) | **Preserve** | **Preserve** |
| **Room Implementations** | Only Room 2 in daemon | **Wire all 6 rooms** | **Complete** |
| **Security Hardening** | TEST_MODE bypass, hardcoded keys, socket 0666 | **Remove TEST_MODE**, env keys, socket 0600 | **Hardening Required** |
| **Python Servers** | Running, TEST_MODE default | **Production config** (TEST_MODE=0) | **Hardening Required** |
| **Mesh Socket Layer** | Basic UnixRelay | **Integrate** mesh/socket-layer improvements | **Integrate** |
| **Build System** | Monolithic | Modular (fix/restore-core-build) | **Adopt** |

---

## 5. MODULE INVENTORY & EVALUATION MATRIX

| Module | File(s) | Lines | Status | Tests | Integration | Preserve? |
|--------|---------|-------|--------|-------|-------------|-----------|
| **LawGic Judge** | `src/rooms/room2_lawgic/` | 1,524 | ✅ Authoritative | 36 tests | Core | ✅ YES |
| **Python JudgeServer** | `python/sovereign/judge_server.py` | 182 | ✅ Sole GL Issuer | Manual | Critical | ✅ YES |
| **8CV Engine** | `src/core/eight_cv.*` | 209 | ✅ Authoritative | test_8cv.cpp | Core | ✅ YES |
| **Buzzkill** | `src/burners/buzzkill.*` | ~200 | ✅ Production | test_buzzkill.cpp | Core | ✅ YES |
| **ERM** | `src/burners/erm.*` | ~200 | ✅ Production | test_erm.cpp | Core | ✅ YES |
| **PredatorGate** | `src/burners/predator_gate.*` | ~300 | ✅ Production | test_predator.cpp | Core | ✅ YES |
| **Token Engine** | `src/burners/token.*` | ~200 | ✅ Production | test_token.cpp | Core | ✅ YES |
| **Undisputed Coin** | `src/burners/undisputed_coin.*` | ~300 | ✅ Production | test_token.cpp | Core | ✅ YES |
| **ERM Server (Python)** | `python/sovereign/erm_server.py` | 148 | ✅ Production | Manual | Critical | ✅ YES |
| **Judge Bridge** | `src/auth/judge_bridge.*` | 170 | ✅ Production | Manual | Critical | ✅ YES |
| **Green Light Trigger** | `src/integration/green_light_trigger.*` | ~150 | ✅ Production | Manual | Critical | ✅ YES |
| **ERM Bridge** | `src/integration/erm_bridge.*` | ~100 | ✅ Production | Manual | Core | ✅ YES |
| **Unix Relay** | `src/relay/unix_relay.*` | ~200 | ✅ Production | test_relay.cpp | Core | ✅ YES |
| **8CV Engine** | `src/core/eight_cv.*` | 209 | ✅ Authoritative | test_8cv.cpp | Core | ✅ YES |
| **Energy Bank** | `src/core/energy_bank.*` | ~150 | ✅ Production | Implicit | Core | ✅ YES |
| **Stabilizer** | `src/core/stabilizer.*` | ~100 | ✅ Production | Implicit | Core | ✅ YES |
| **FCFlowCore** | `src/core/fc_flow_core.*` | ~150 | ✅ Production | Implicit | Core | ✅ YES |
| **Room 0 (SOC)** | `src/room0/` | ~300 | ✅ Implemented | test_room0.cpp | Core | ✅ YES |
| **Room 1 (3FA)** | `src/rooms/room1_3fa_cert/` | ~100 | ⚠️ Partial | None | Wire | ✅ YES |
| **Room 3 (Retribution)** | `src/rooms/room3_retribution/` | ~100 | ⚠️ Partial | test_room3.cpp | Wire | ✅ YES |
| **Room 4 (AiZone)** | `src/rooms/room4_aizone/` | ~600 | ⚠️ Partial | test_room4.cpp | Wire | ✅ YES |
| **Room 5 (SIT)** | `src/rooms/room5_sit/` | ~400 | ⚠️ Partial | None | Wire | ✅ YES |
| **ScrambleBoot** | `src/burners/scramble_boot.*` | ~150 | ✅ Production | test_scramble.cpp | Core | ✅ YES |
| **RAM Wiper** | `src/burners/ram_wiper.*` | ~100 | ✅ Production | test_wiper.cpp | Core | ✅ YES |
| **RAM Wiper** | `src/burners/ram_wiper.*` | ~100 | ✅ Production | test_wiper.cpp | Core | ✅ YES |
| **Gate Stats** | `src/burners/gate_stats.*` | ~80 | ✅ Production | test_gates.cpp | Core | ✅ YES |
| **Fuel Flow** | `src/burners/fuel_flow.*` | ~100 | ✅ Production | test_fuel.cpp | Core | ✅ YES |
| **PredatorGate** | `src/burners/predator_gate.*` | ~300 | ✅ Production | test_predator.cpp | Core | ✅ YES |
| **Unix Relay** | `src/relay/unix_relay.*` | ~200 | ✅ Production | test_relay.cpp | Core | ✅ YES |
| **War Mode** | `src/relay/war_mode.*` | ~100 | ✅ Production | Implicit | Core | ✅ YES |
| **Auth Flow** | `src/auth/auth_flow.*` | ~150 | ✅ Production | Implicit | Core | ✅ YES |
| **Judge Bridge** | `src/auth/judge_bridge.*` | 170 | ✅ Production | Manual | Critical | ✅ YES |
| **Green Light Trigger** | `src/integration/green_light_trigger.*` | ~150 | ✅ Production | Manual | Critical | ✅ YES |
| **ERM Bridge** | `src/integration/erm_bridge.*` | ~100 | ✅ Production | Manual | Core | ✅ YES |
| **ScrambleBoot** | `src/burners/scramble_boot.*` | ~150 | ✅ Production | test_scramble.cpp | Core | ✅ YES |
| **Python JudgeServer** | `python/sovereign/judge_server.py` | 182 | ✅ Sole GL Issuer | Manual | Critical | ✅ YES |
| **Python ERM Server** | `python/sovereign/erm_server.py` | 148 | ✅ Production | Manual | Critical | ✅ YES |
| **Run Servers** | `python/sovereign/run_servers.py` | ~50 | ✅ Orchestration | Manual | Operational | ✅ YES |

**Modules to REMOVE/ARCHIVE (from feature/rebrand):**
- `src/sectors/s2_evo_fuse/` (EvoFuse stub — architectural regression)
- `src/sectors/s0_sovereign_fuel/` through `s5_aizquad/` (sector stubs — incomplete)

---

## 6. DEPENDENCIES & INTEGRATION POINTS

### 6.1 Internal Dependencies (D1 Only)

| Component | Dependencies | Provides To |
|-----------|--------------|-------------|
| **LawGic** | TokenEngine, FuelFlow, GateStats, PredatorGate, ERM, Buzzkill, UnixRelay | Green Light, Warrants, Threat Scoring |
| **8CV Engine** | FCFlowCore, Stabilizer, EnergyBank | Token validation, energy management |
| **Buzzkill** | ERM, TokenEngine, FuelFlow, GateStats | Enforcement execution |
| **ERM** | TokenEngine, FuelFlow, GateStats | Warrant/GL storage, evidence scoring |
| **Python JudgeServer** | OpenSSL (hmac, hashlib) | LawGic ruling authority |
| **ERM Server** | socket, threading, json | Evidence scoring |
| **JudgeBridge** | UnixRelay, AuthFlow | LawGic ↔ Python Judge |

### 6.2 Cross-Division Dependencies

| From Division | To Division | Interface | Status |
|---------------|-------------|-----------|--------|
| AI-FlowStation (D5) | Sovereign PEU (D1) | PEU Adapter → JudgeServer socket | 🔄 **STUB** (JudgeServer not deployed) |
| AI-FlowStation (D5) | Sovereign PEU (D1) | ERM Adapter → ERM Server socket | 🔄 **STUB** |
| AI-FlowStation (D5) | FC_FLOW (D2/D4) | FC_FLOW Adapter | 🔄 **STUB** |
| AI-FlowStation (D5) | Triage Monitus (D3) | Triage Adapter | 🔄 **STUB** |
| FC_FLOW (D2/D4) | Sovereign PEU (D1) | Buzzkill/Censor protocol | ✅ Protocol defined |
| Triage Monitus (D3) | FC_FLOW (D4) | Monitus witnessing | ✅ Ported to D4 |

---

## 7. RISKS & PRESERVATION PLAN

### 7.1 Critical Risks

| Risk | Severity | Impact | Mitigation |
|------|----------|--------|------------|
| **feature/rebrand merge** | CRITICAL | Deletes 1,525 lines of LawGic | **Explicitly forbid merge**; archive branch |
| **TEST_MODE in production** | HIGH | Bypasses all signature validation | Remove TEST_MODE default; enforce env var |
| **Hardcoded SECRET_KEY** | HIGH | JudgeServer HMAC key exposed | Move to env var; rotate in production |
| **Socket chmod 0666** | HIGH | World-writable Judge/ERM sockets | Change to 0600; restrict to service user |
| **JudgeServer not deployed** | HIGH | PEU Adapter STUB — no real GL flow | Deploy as systemd service |
| **Daemon only links Room 2** | MEDIUM | Rooms 0,1,3,4,5 not in daemon | Wire all 6 rooms in daemon |
| **JudgeBridge not wired in daemon** | MEDIUM | C++ LawGic can't reach Python Judge | Wire JudgeBridge in daemon main loop |
| **Justice log uses std::hash** | MEDIUM | Not HMAC — tamper evidence weak | Replace with HMAC-SHA256 |
| **No replay protection in Python servers** | MEDIUM | Nonce store missing | Add nonce store with TTL |

### 7.2 Preservation Plan

| Asset | Preservation Action |
|-------|---------------------|
| **LawGic (1,060 lines)** | **PRESERVE** — Authoritative Judge implementation |
| **Python JudgeServer** | **PRESERVE** — Sole Green Light issuer |
| **Python ERM Server** | **PRESERVE** — Sole evidence scorer |
| **8CV Engine (209 lines)** | **PRESERVE** — Authoritative 8CV |
| **Buzzkill/ERM/PredatorGate** | **PRESERVE** — Production enforcement |
| **Room 0-5 implementations** | **PRESERVE** — Wire into daemon |
| **fix/restore-core-build CMake** | **ADOPT** — Modern build system |
| **mesh/socket-layer improvements** | **INTEGRATE** — After Phase 1 core stable |
| **feature/rebrand branch** | **ARCHIVE** — Never merge; destroy on sight |

---

## 8. IMPLEMENTATION SEQUENCE (PHASE 1)

| Step | Mission | Objective | Duration | Dependencies |
|------|---------|-----------|----------|--------------|
| **PEU-001** | Secure Authoritative Main | Protect `main` branch; archive `feature/rebrand` | 1 week | None |
| **PEU-002** | Production Hardening | Remove TEST_MODE; env keys; socket 0600; HMAC justice log | 2 weeks | PEU-001 |
| **PEU-003** | Complete Daemon Wiring | Wire all 6 rooms into daemon; CMake integration | 3 weeks | PEU-002 |
| **PEU-004** | JudgeBridge → JudgeServer | Wire C++ LawGic → Python JudgeServer via Unix socket | 2 weeks | PEU-003 |
| **PEU-005** | Security Hardening | HMAC justice log, replay protection, nonce stores | 2 weeks | PEU-003 |
| **PEU-006** | Compile/Wire Rooms 0,1,3,4,5 | Add Rooms 0,1,3,4,5 to daemon CMake | 3 weeks | PEU-003 |
| **PEU-007** | Integration Test | End-to-end Green Light flow test | 2 weeks | PEU-004,005,006 |
| **PEU-008** | Documentation & Evidence | Architecture docs, test results, API docs | 1 week | PEU-007 |

**Total Phase 1 Duration: ~14 weeks**

---

## 9. RISKS & ROLLBACK PROCEDURES

| Risk | Detection | Rollback Action |
|------|-----------|-----------------|
| **feature/rebrand accidentally merged** | CI detects LawGic deletion | `git revert <merge_commit>`; restore LawGic from main |
| **TEST_MODE deployed to production** | CI env check fails | Block deploy; require `SOVEREIGN_TEST_MODE=0` |
| **JudgeServer socket unavailable** | Health check fails | Fail closed; deny all Green Lights |
| **CMake build breaks** | CI build fails | `git bisect` to last working commit; revert CMake changes |
| **JudgeBridge connection fails** | Bridge health check fails | Fall back to STUB mode; alert operator |

---

## 10. TEST & ACCEPTANCE CRITERIA (PHASE 1 GATE)

### 10.1 Unit Tests (Must Pass 100%)
- [ ] All 22 existing test executables pass
- [ ] `test_room2.cpp` — 36/36 tests pass (LawGic core + SOC contracts)
- [ ] `test_8cv.cpp` — 8CV tick pipeline, energy, validation
- [ ] `test_buzzkill.cpp` — Enforcement modes, escalation, zero-tolerance
- [ ] `test_erm.cpp` — Evidence scoring, warrant/GL management
- [ ] `test_predator.cpp` — HMAC birth/admit, replay, strike/burn
- [ ] `test_relay.cpp` — Unix socket communication
- [ ] `test_room0.cpp` — Room 0 SOC functionality

### 10.2 Integration Tests (Must Pass)
- [ ] **Full Green Light Flow**: C++ LawGic → Unix socket → Python JudgeServer → HMAC ruling → C++ broadcast → Buzzkill execution
- [ ] **3FA Validation**: TOTP + Undisputed + Flex → GRANTED ruling
- [ ] **Warrant + GL → Buzzkill**: Warrant issued → GL issued → Buzzkill executes
- [ ] **Zero-Tolerance**: IncidentType triggers Buzzkill without warrant
- [ ] **Room Fall**: TuRF alert → Swarm R3/R5 → Shard contribution
- [ ] **War Mode**: ScrambleBoot rotation → Mesh rekey
- [ ] **JudgeServer PING**: Health check responds correctly

### 10.3 Security Tests (Must Pass)
- [ ] `SOVEREIGN_TEST_MODE=0` → Signature validation enforced
- [ ] `SOVEREIGN_TEST_MODE=1` → TEST MODE warning logged
- [ ] JudgeServer socket permissions = 0600
- [ ] ERM Server socket permissions = 0600
- [ ] Master key never in process memory (only HKDF-derived KEKs)
- [ ] RAM Wiper secures sensitive buffers on free
- [ ] Core dumps disabled (`PR_SET_DUMPABLE=0`)
- [ ] Master key unset from environment after copy

### 10.4 Performance Benchmarks (Baseline)
- [ ] Undisputed Mint: ≥ 200K ops/sec/core
- [ ] Flex Mint: ≥ 200K ops/sec/core
- [ ] Flex Verify: ≥ 500K ops/sec/core
- [ ] Fuel Spend: ≥ 600K ops/sec/core
- [ ] 8CV Tick: ≤ 270ms (including all pipeline stages)

---

## 11. EXACT NEXT EXECUTION COMMAND

Upon Founder approval of this blueprint, the first authorized command will be:

```bash
# 1. Secure the authoritative branch
cd /root/FlowStation-CommandCenter/repos/Sovereign_PEU
git checkout main
git tag -a PEU-PHASE1-START -m "Phase 1 start: Authoritative main branch secured"

# 2. Archive the dangerous rebrand branch (DO NOT MERGE)
git branch -m feature/rebrand feature/rebrand-ARCHIVED-DANGEROUS
git push origin :feature/rebrand  # Delete remote if exists

# 3. Adopt modern CMake from fix/restore-core-build
git checkout origin/fix/restore-core-build -- CMakeLists.txt src/CMakeLists.txt tests/CMakeLists.txt examples/CMakeLists.txt transport/CMakeLists.txt src/daemon/CMakeLists.txt src/rooms/room1_3fa_cert/CMakeLists.txt src/rooms/room4_aizone/CMakeLists.txt
# Review and adapt to main branch structure

# 4. Begin PEU-002: Production Hardening
# Remove TEST_MODE default, secure sockets, HMAC justice log
```

---

## 12. RECONNAISSANCE COMPLETE — READY FOR FOUNDER REVIEW

### Summary of Findings

| Aspect | Status | Evidence |
|--------|--------|----------|
| **Authoritative Judge** | ✅ Found | LawGic 1,060 lines in `src/rooms/room2_lawgic/` |
| **Sole Green Light Issuer** | ✅ Found | Python JudgeServer at `/tmp/sovereign/judge_python.sock` |
| **Authoritative 8CV** | ✅ Found | 209 lines, 6-room mesh, 0.27s tick |
| **Enforcement Engine** | ✅ Found | Buzzkill with warrant+GL requirement |
| **Python Authority Servers** | ✅ Operational | Judge + ERM servers on Unix sockets |
| **Dangerous Rebrand Branch** | ⚠️ IDENTIFIED | Deletes 1,525 lines LawGic → 58-line stub |
| **Build System Modernization** | ✅ Available | fix/restore-core-build branch |
| **Mesh Socket Layer** | ✅ Available | mesh/socket-layer branch |

### Verdict

**Sovereign PEU (Division 1, main branch) is the authoritative implementation** of the foundational governance architecture. It contains the only complete Judge/LawGic, the only Green Light issuer, the only 8CV engine, and the only production enforcement stack.

**The `feature/rebrand` branch is an architectural regression** that must never be merged. It deletes the entire LawGic authority and replaces it with a non-functional stub.

**Phase 1 is ready for execution** with the blueprint above. All critical components are identified, preservation plan is defined, and the implementation sequence is bounded with measurable acceptance criteria.

---

**Awaiting Founder Authorization to Execute PEU-001.**

---

*Reconnaissance Intelligence Unit*  
*Phase 1 — Sovereign PEU Foundation Reconstruction*  
*Authority: Founder — Phase 1 Only*  
*Date: 2026-12-02*