# W2_ARBITRATOR_COMPONENT_COMPARISON.md
## Candidate Implementations Across Divisions, Branches, and Generations

**Mission**: ULTRA Window 2 — Central Arbitrator Hub Investigation  
**Date**: 2026-12-03  
**Classification**: FOUNDER-LEVEL INTELLIGENCE  
**Authority**: Founder retains final authority  

---

## EXECUTIVE SUMMARY

This report compares all candidate Central Arbitrator Hub implementations across 5 repositories, 16 branches, and 3 architectural generations. **Sovereign_PEU main branch (commit `6957962`)** contains the strongest, most complete Central Arbitrator Hub implementation. Division 4 (FC_FLOW-) has NO functional Central Hub — all components are STUBs. The comparison reveals that **no single branch contains a perfect implementation** — the strongest capabilities are distributed across components within Sovereign_PEU main.

---

## 1. COMPONENT-BY-COMPONENT COMPARISON

### 1.1 Judge / Green Light Authority

| Implementation | Repo | Branch | Commit | Completeness | Security | Notes |
|----------------|------|--------|--------|--------------|----------|-------|
| **LawGic (Room 2)** | Sovereign_PEU | main | `6957962` | **Complete** | Medium | Sole GL authority, warrants, 3FA, threat scoring, Room 5 escalation |
| **LawGic (Room 2)** | Sovereign_PEU | feature/rebrand | `f83c5e0` | Partial | Medium | Pre-rebrand checkpoint, mid-refactor |
| **LawGic (Room 2)** | Sovereign_PEU | fix/restore-core-build | `b276980` | Complete | Medium | Merged to main |
| **LawGic (Room 2)** | Sovereign_PEU | mesh/socket-layer | `f0666e9` | Complete | Medium | Mesh work not merged |
| **Governance (Python)** | AI-FlowStation | main | `6100fdf` | Complete | **High** | Clean authority hierarchy, GL workflow, no crypto bypasses |
| **Censor (Sector 2?)** | FC_FLOW- | main | `31a6b68` | **Broken** | **None** | ERM STUB makes warrant/GL checks always fail |
| **Censor** | Sovereign_FC_FLOWStation | main | `b29ef02` | Partial | Low | Python burner modules, no mesh integration |

**Winner**: **Sovereign_PEU LawGic** (enforcement) + **AI-FlowStation Governance** (authority model)

---

### 1.2 Room 0 / Apex / SOC

| Implementation | Repo | Branch | Commit | Completeness | Security | Notes |
|----------------|------|--------|--------|--------------|----------|-------|
| **Room 0 (Sovereign_PEU)** | Sovereign_PEU | main | `6957962` | **Complete** | Medium | Key vault, federal predator, war mode, SOC, federal warrants, AV overrides |
| **Room 0** | Sovereign_PEU | feature/rebrand | `f83c5e0` | Complete | Medium | Pre-rebrand |
| **Room 0** | Sovereign_PEU | fix/restore-core-build | `b276980` | Complete | Medium | Merged |
| **Room 0** | Sovereign_PEU | mesh/socket-layer | `f0666e9` | Complete | Medium | Mesh work |
| **Sector 0** | FC_FLOW- | main | `31a6b68` | **STUB** | **None** | `boot()`/`shutdown()` only |

**Winner**: **Sovereign_PEU Room 0** — only complete implementation

---

### 1.3 Green Light Trigger / Warrant Broadcast

| Implementation | Repo | Branch | Commit | Completeness | Security | Notes |
|----------------|------|--------|--------|--------------|----------|-------|
| **GreenLightTrigger** | Sovereign_PEU | main | `6957962` | **Complete** | Medium | GL/warrant broadcast, war mode bypass, Room 0 copy |
| **GreenLightTrigger** | Sovereign_PEU | feature/rebrand | `f83c5e0` | Complete | Medium | Pre-rebrand |
| **GreenLightTrigger** | Sovereign_PEU | fix/restore-core-build | `b276980` | Complete | Medium | Merged |
| **GreenLightTrigger** | Sovereign_PEU | mesh/socket-layer | `f0666e9` | Complete | Medium | Mesh work |

**Winner**: **Sovereign_PEU GreenLightTrigger** — only implementation

---

### 1.4 Evidence Pipeline / ERM Bridge

| Implementation | Repo | Branch | Commit | Completeness | Security | Notes |
|----------------|------|--------|--------|--------------|----------|-------|
| **ErmBridge** | Sovereign_PEU | main | `6957962` | **Complete** | Medium | Room 3 → Python ERM scoring → Judge warrant → GL → Buzzkill |
| **ErmBridge** | Sovereign_PEU | feature/rebrand | `f83c5e0` | Complete | Medium | Pre-rebrand |
| **Python ERM Server** | Sovereign_PEU | main | `6957962` | **Complete** | **Low** | chmod 0666, no auth, cumulative scoring, threshold 0.75 |
| **ERM (C++)** | Sovereign_PEU | main | `6957962` | **Complete** | Medium | Incident detection, warrant/GL mgmt, Room Zero apex |
| **ERM STUB** | FC_FLOW- | main | `31a6b68` | **STUB** | **None** | Always returns false — breaks Censor |
| **MonitusCore** | Triage_Monitus- | main | `b43483d` | Specialized | High | Key gen, proof gen, alerts — different domain |

**Winner**: **Sovereign_PEU ErmBridge + ERM + Python ERM Server** — only complete pipeline

---

### 1.5 Judge Bridge / C++ ↔ Python Arbitration

| Implementation | Repo | Branch | Commit | Completeness | Security | Notes |
|----------------|------|--------|--------|--------------|----------|-------|
| **JudgeBridge** | Sovereign_PEU | main | `6957962` | **Complete** | **Low** | C++ → Python Judge (Undisputed+Flex → Ruling), chmod 0666, hardcoded key |
| **JudgeBridge** | Sovereign_PEU | feature/rebrand | `f83c5e0` | Complete | Low | Pre-rebrand |
| **Python Judge Server** | Sovereign_PEU | main | `6957962` | **Functional** | **Critical** | TEST_MODE bypass, hardcoded key, chmod 0666, string compare |
| **LawGic Judge Authority** | Sovereign_PEU | main | `6957962` | **Complete** | Medium | Sole GL authority, 3FA merge, threat scoring |

**Winner**: **Sovereign_PEU LawGic + JudgeBridge** — only implementation (needs C++ replacement)

---

### 1.6 3FA Authentication Flow

| Implementation | Repo | Branch | Commit | Completeness | Security | Notes |
|----------------|------|--------|--------|--------------|----------|-------|
| **AuthFlow** | Sovereign_PEU | main | `6957962` | **Complete** | Medium | Room 1→3/4→2→0→1 flow, callbacks for each room |
| **AuthFlow** | Sovereign_PEU | feature/rebrand | `f83c5e0` | Complete | Medium | Pre-rebrand |
| **Governance (Python)** | AI-FlowStation | main | `6100fdf` | Complete | **High** | Clean authority hierarchy, explicit industrial guard |

**Winner**: **Sovereign_PEU AuthFlow** (orchestration) + **AI-FlowStation Governance** (authority model)

---

### 1.7 Message Transport / Relay

| Implementation | Repo | Branch | Commit | Completeness | Security | Notes |
|----------------|------|--------|--------|--------------|----------|-------|
| **UnixRelay** | Sovereign_PEU | main | `6957962` | **Complete** | Medium | `/var/run/sovereign/room_*.sock`, transports GL/Warrant/Evidence/SOC |
| **UnixRelay** | Sovereign_PEU | feature/rebrand | `f83c5e0` | Complete | Medium | Pre-rebrand |
| **Mesh Socket** | Sovereign_PEU | main | `6957962` | **Partial** | Medium | `mesh_socket.hpp` has AEAD/NonceStore/HKDF but **not in 8CV tick** |
| **Mesh Socket** | Sovereign_PEU | mesh/socket-layer | `f0666e9` | Complete | Medium | Tests/examples not merged |

**Winner**: **Sovereign_PEU UnixRelay** (transport) + **mesh_socket.hpp** (crypto primitives, needs integration)

---

### 1.7 Evidence Scoring / Python ERM

| Implementation | Repo | Branch | Commit | Completeness | Security | Notes |
|----------------|------|--------|--------|--------------|----------|-------|
| **Python ERM Server** | Sovereign_PEU | main | `6957962` | **Functional** | **Low** | chmod 0666, no auth, cumulative scoring, threshold 0.75 |
| **MonitusProofEngine** | Triage_Monitus- | main | `b43483d` | **Complete** | **High** | HMAC-SHA256 proof generation, 6-component derivation |
| **ERM (C++)** | Sovereign_PEU | main | `6957962` | **Complete** | Medium | Incident detection, warrant/GL mgmt, Room Zero apex |

**Winner**: **Triage_Monitus MonitusProofEngine** (crypto) + **Sovereign_PEU ERM** (enforcement pipeline)

---

### 1.8 Enforcement Engine (Buzzkill / Censor)

| Implementation | Repo | Branch | Commit | Completeness | Security | Notes |
|----------------|------|--------|--------|--------------|----------|-------|
| **Buzzkill** | Sovereign_PEU | main | `6957962` | **Complete** | **High** | Warrant+GL required, zero tolerance, SIT escalation at 3, Judge receipts |
| **Buzzkill** | Sovereign_PEU | feature/rebrand | `f83c5e0` | Complete | High | Pre-rebrand |
| **Censor (FC_FLOW-)** | FC_FLOW- | main | `31a6b68` | **Broken** | **None** | ERM STUB + TokenFlow/FuelFlow/GateStats STUBs |
| **Censor** | Sovereign_FC_FLOWStation | main | `b29ef02` | Partial | Low | Python modules, no mesh integration |
| **CrossBolt/Reflex/React/Blackseal** | FC_FLOW- | main | `31a6b68` | Available | Unknown | Implemented but unwired |

**Winner**: **Sovereign_PEU Buzzkill** — only complete, secure enforcement engine

---

### 1.9 Token Validation / PredatorGate

| Implementation | Repo | Branch | Commit | Completeness | Security | Notes |
|----------------|------|--------|--------|--------------|----------|-------|
| **PredatorGate** | Sovereign_PEU | main | `6957962` | **Complete** | **High** | Fuel cost, HMAC-SHA256 const-time, replay protection, secure zero, should_zap |
| **PredatorGate** | Sovereign_FC_FLOWStation | main | `b29ef02` | Complete | High | Same code + Python bridge |
| **TokenFlow STUB** | FC_FLOW- | main | `31a6b68` | **STUB** | **None** | No-op `invalidate()` |

**Winner**: **Sovereign_PEU PredatorGate** — only complete, secure implementation

---

### 1.10 Mesh Timing / 8CV Engine

| Implementation | Repo | Branch | Commit | Completeness | Security | Notes |
|----------------|------|--------|--------|--------------|----------|-------|
| **EightCV** | Sovereign_PEU | main | `6957962` | **Complete** | Medium | 0.27s tick, 6 rooms, replenish→flow→stabilize→validate→health |
| **Eight_Core_Velocity** | FC_FLOW- | main | `31a6b68` | STUB | None | Header only, no tick pipeline |
| **Mesh Socket** | Sovereign_PEU | main | `6957962` | **Available** | Medium | AEAD/NonceStore/HKDF in `mesh_socket.hpp` but **not in 8CV tick** |
| **Mesh Socket** | Sovereign_PEU | mesh/socket-layer | `f0666e9` | Complete | Medium | Tests/examples not merged |

**Winner**: **Sovereign_PEU EightCV** — proven benchmarks (222K token val/sec, 523K FlexToken/sec)

---

### 1.11 ScrambleBoot / Mesh Boot & Rotation

| Implementation | Repo | Branch | Commit | Completeness | Security | Notes |
|----------------|------|--------|--------|--------------|----------|-------|
| **ScrambleBoot** | Sovereign_PEU | main | `6957962` | **Complete** | **High** | 6 rooms default boot, rotation with WAR escalation, hostile MDM detection, socket permission checks |

**Winner**: **Sovereign_PEU ScrambleBoot** — only implementation

---

### 1.11 Dual Lock / Proof Verification

| Implementation | Repo | Branch | Commit | Completeness | Security | Notes |
|----------------|------|--------|--------|--------------|----------|-------|
| **MonitusProofEngine (HMAC gen)** | Triage_Monitus- | main | `b43483d` | **Complete** | **High** | 6-component HMAC-SHA256 derivation, proof signature HMAC |
| **ExecutorNode (XOR verify)** | Triage_Monitus- | main | `b43483d` | **Broken** | **None** | **XOR instead of HMAC** — all orders rejected |
| **FlexToken/UndisputedCoin** | Sovereign_PEU | main | `6957962` | Complete | High | Dual-factor (factor_one + factor_two), HMAC-SHA256 |

**Winner**: **Triage_Monitus MonitusProofEngine** (HMAC gen) — but **ExecutorNode XOR verify is broken**

---

### 1.12 Governance / Authority Model

| Implementation | Repo | Branch | Commit | Completeness | Security | Notes |
|----------------|------|--------|--------|--------------|----------|-------|
| **Governance (Python)** | AI-FlowStation | main | `6100fdf` | **Complete** | **High** | 5 roles, hierarchy, GL actions, FLEX actions, PEU scope, industrial guard |
| **LawGic Authority** | Sovereign_PEU | main | `6957962` | Complete | Medium | Room 2 sole GL, Room Zero apex, max 2 overrides |
| **AuthFlow** | Sovereign_PEU | main | `6957962` | Complete | Medium | 3FA flow with room callbacks |

**Winner**: **AI-FlowStation Governance** (cleanest) + **Sovereign_PEU LawGic** (enforcement)

---

### 1.13 Mesh Transport / Crypto Primitives

| Implementation | Repo | Branch | Commit | Completeness | Security | Notes |
|----------------|------|--------|--------|--------------|----------|-------|
| **Mesh Socket (AEAD/NonceStore/HKDF)** | Sovereign_PEU | main | `6957962` | **Available** | Medium | In `mesh_socket.hpp` but **not in 8CV tick** |
| **Mesh Socket** | Sovereign_PEU | mesh/socket-layer | `f0666e9` | Complete | Medium | Tests/examples not merged |
| **HKDF Helpers** | Sovereign_PEU | feature/rebrand | `f83c5e0` | Available | High | In `feature/rebrand` branch |
| **Transfer Token Signing** | Sovereign_PEU | feature/rebrand | `f83c5e0` | Available | High | In `feature/rebrand` branch |
| **Decoy Adapter** | Sovereign_PEU | feature/rebrand | `f83c5e0` | Available | Medium | In `feature/rebrand` branch |

**Winner**: **Sovereign_PEU mesh_socket.hpp** (primitives available) + **feature/rebrand** (HKDF/transfer/decoy)

---

## 2. GENERATION COMPARISON

| Capability | Gen 1: Original | Gen 2: Sector-Duty | Gen 3: Enhanced | Best Source |
|------------|-----------------|-------------------|-----------------|-------------|
| **Room Architecture** | 6 rooms, basic coordination | Specialized duties added | Federal coordination added | Gen 1 (foundation) |
| **Room 0 Apex** | Key vault, basic | Federal predator, SOC, war mode | Federal warrants, AV overrides | Gen 3 |
| **Room 2 Judge** | Basic coordination | Sole GL authority, warrants, 3FA | Threat scoring, Room 5 escalation | Gen 3 |
| **Green Light** | Basic broadcast | Warrant+GL, war mode bypass | Room 0 copy, validation | Gen 3 |
| **ERM/Evidence** | Basic incident detection | Warrant/GL mgmt, Room Zero apex | Python ERM scoring pipeline | Gen 3 |
| **3FA Flow** | Not present | Room 1→3/4→2→0→1 | Clean Python authority model | Gen 3 (AI-FlowStation) |
| **Enforcement** | Basic | Buzzkill: warrant+GL, zero tolerance | SIT escalation, Judge receipts | Gen 2/3 |
| **Token Validation** | Basic | PredatorGate: fuel+HMAC+replay | Secure zero, const-time, should_zap | Gen 3 |
| **Mesh Transport** | Basic Unix sockets | UnixRelay + GL/warrant broadcast | Mesh socket AEAD/NonceStore (not integrated) | Gen 3 (partial) |
| **Mesh Timing** | Basic | 8CV: 0.27s tick, 6 rooms | Same | Gen 2/3 |
| **ScrambleBoot** | Not present | Basic boot | Rotation, WAR escalation, hostile MDM detection | Gen 3 |
| **Monitus/Proof** | Not present | Not present | HMAC proof gen (but XOR verify bug) | Gen 3 (partial) |
| **AV OUT/Turf** | Not present | AV IN/TURF/AV OUT per room | Federal swarm, turf stroll, self-destruct, respawn | Gen 3 |
| **Division 4** | Not present | Not present | **All STUBs** — regressed | **Regessed** |

---

## 3. STRONGEST CAPABILITY SOURCE MAP

| Capability | Strongest Implementation | Repository | Branch | Commit |
|------------|-------------------------|------------|--------|--------|
| **Judge/Green Light Authority** | LawGic | Sovereign_PEU | main | `6957962` |
| **Authority Model** | Governance | AI-FlowStation | main | `6100fdf` |
| **Room 0 Apex/SOC** | Room 0 | Sovereign_PEU | main | `6957962` |
| **Green Light Broadcast** | GreenLightTrigger | Sovereign_PEU | main | `6957962` |
| **Evidence Pipeline** | ErmBridge + Python ERM | Sovereign_PEU | main | `6957962` |
| **C++ ↔ Python Judge** | JudgeBridge | Sovereign_PEU | main | `6957962` |
| **3FA Flow** | AuthFlow | Sovereign_PEU | main | `6957962` |
| **Authority Model (Clean)** | Governance | AI-FlowStation | main | `6100fdf` |
| **Unix Relay** | UnixRelay | Sovereign_PEU | main | `6957962` |
| **Evidence Scoring (Crypto)** | MonitusProofEngine | Triage_Monitus- | main | `b43483d` |
| **C++ ERM** | ERM | Sovereign_PEU | main | `6957962` |
| **Enforcement (Buzzkill)** | Buzzkill | Sovereign_PEU | main | `6957962` |
| **Token Validation** | PredatorGate | Sovereign_PEU | main | `6957962` |
| **Mesh Timing (8CV)** | EightCV | Sovereign_PEU | main | `6957962` |
| **ScrambleBoot** | ScrambleBoot | Sovereign_PEU | main | `6957962` |
| **Proof Generation (HMAC)** | MonitusProofEngine | Triage_Monitus- | main | `b43483d` |
| **Authority Model (Clean)** | Governance | AI-FlowStation | main | `6100fdf` |
| **Mesh Crypto Primitives** | mesh_socket.hpp | Sovereign_PEU | main | `6957962` |
| **HKDF/Transfer/Decoy** | feature/rebrand | Sovereign_PEU | feature/rebrand | `f83c5e0` |
| **Mesh Socket Tests** | mesh/socket-layer | Sovereign_PEU | mesh/socket-layer | `f0666e9` |
| **ScrambleBoot** | ScrambleBoot | Sovereign_PEU | main | `6957962` |
| **Governance (Clean)** | Governance | AI-FlowStation | main | `6100fdf` |
| **PTY Terminal** | AI-FlowStation | main | `6100fdf` | `6100fdf` |
| **Enforcement Primitives** | CrossBolt/Reflex/React/Blackseal | FC_FLOW- | main | `31a6b68` |

---

## 4. WEAKEST IMPLEMENTATIONS (Active Only)

| Capability | Weakest Active Implementation | Repository | Branch | Issue |
|------------|------------------------------|------------|--------|-------|
| **Central Hub** | FC_FLOW- Censor | FC_FLOW- | main | ERM STUB + all deps STUB |
| **ERM** | FC_FLOW- ERM STUB | FC_FLOW- | main | Always returns false |
| **Token Validation** | FC_FLOW- TokenFlow STUB | FC_FLOW- | main | No-op |
| **Sectors** | FC_FLOW- S0-S6 STUBs | FC_FLOW- | main | All headers only |
| **Dual Lock Verify** | ExecutorNode XOR | Triage_Monitus- | main | XOR vs HMAC mismatch |
| **Judge Server** | Python TEST_MODE bypass | Sovereign_PEU | main | Full auth bypass |
| **Judge Server** | Hardcoded key + chmod 0666 | Sovereign_PEU | main | Critical vulns |
| **Mesh Socket** | Not in 8CV tick | Sovereign_PEU | main | Disconnected |
| **Justice Log** | std::hash not HMAC | Sovereign_PEU | main | No tamper evidence |
| **C++ Judge** | Not implemented | Sovereign_PEU | main | Only Python exists |

---

## 4. SOURCE EVIDENCE INDEX

| Comparison | Repository | Branch | File | Lines |
|------------|------------|--------|------|-------|
| LawGic Judge | Sovereign_PEU | main | `rooms/room2_lawgic/room_core.h` | 129-164 |
| Governance | AI-FlowStation | main | `governance/authority.py` | 1-248 |
| Room 0 Apex | Room 0 | Sovereign_PEU | main | `room0.cpp`/`room0.hpp` |
| GreenLightTrigger | Sovereign_PEU | main | `integration/green_light_trigger.hpp` | 36-72 |
| ErmBridge | Sovereign_PEU | main | `integration/erm_bridge.hpp` | 55-80 |
| JudgeBridge | Sovereign_PEU | main | `auth/judge_bridge.hpp` | 23-46 |
| AuthFlow | Sovereign_PEU | main | `auth/auth_flow.hpp` | 116-161 |
| Governance | AI-FlowStation | main | `governance/authority.py` | 1-248 |
| UnixRelay | Sovereign_PEU | main | `relay/unix_relay.hpp` | (referenced) |
| MonitusProofEngine | Triage_Monitus- | main | `monitus_proof_engine.cpp` | 122-160 |
| ERM | Sovereign_PEU | main | `src/burners/erm.cpp` | 1-509 |
| Buzzkill | Sovereign_PEU | main | `src/burners/buzzkill.cpp` | 82-177 |
| PredatorGate | Sovereign_PEU | main | `src/burners/predator_gate.cpp` | 49-108 |
| EightCV | Sovereign_PEU | main | `src/core/eight_cv.cpp` | 1-200 |
| ScrambleBoot | Sovereign_PEU | main | `src/burners/scramble_boot.cpp` | 64-283 |
| MonitusProofEngine | Triage_Monitus- | main | `monitus_proof_engine.cpp` | 122-160 |
| Governance | AI-FlowStation | main | `governance/authority.py` | 1-248 |
| Mesh Socket | Sovereign_PEU | main | `include/mesh_socket.hpp` | (full) |
| HKDF/Transfer/Decoy | Sovereign_PEU | feature/rebrand | `f83c5e0` | (commit) |
| Mesh Socket Tests | Sovereign_PEU | mesh/socket-layer | `f0666e9` | (commit) |
| ScrambleBoot | Sovereign_PEU | main | `scramble_boot.cpp` | 64-283 |
| Governance | AI-FlowStation | main | `governance/authority.py` | 1-248 |
| PTY Terminal | AI-FlowStation | main | `tests/test_pty_binding.py` | (tests) |
| FC_FLOW- Censor STUB | FC_FLOW- | main | `censor.cpp` + `erm_stub.hpp` | 91-106 |
| FC_FLOW- Sectors STUB | FC_FLOW- | main | `sectors/s*.hpp` | Headers only |
| ExecutorNode XOR | Triage_Monitus- | main | `executor_node.cpp` | 80-82 |
| Judge Server TEST_MODE | Sovereign_PEU | main | `judge_server.py` | 26, 150-153 |
| Judge Server hardcoded key | Sovereign_PEU | main | `judge_server.py` | 23 |
| Judge Server chmod 0666 | Sovereign_PEU | main | `judge_server.py` | 47 |
| Mesh Socket not in 8CV | Sovereign_PEU | main | `eight_cv.cpp` | 92-124 |
| Justice Log std::hash | (OP-11 reference) | — | — | — |
| C++ Judge missing | Sovereign_PEU | main | `sovereign_daemon.cpp` | Only Python |

---

**Report Complete**: W2_ARBITRATOR_COMPONENT_COMPARISON.md  
**Classification**: FOUNDER-LEVEL INTELLIGENCE  
**Status**: ✅ COMPLETE — Component comparison across divisions, branches, generations documented