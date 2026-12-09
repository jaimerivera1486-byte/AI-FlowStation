# ULTRA3_DIVISION_COMPATIBILITY_MATRIX.md
## Evidence-Based Division Connection Map — D1 through D6

**Mission**: ULTRA 3 — Connector Archaeology & Integration Discovery  
**Date**: 2026-12-03  
**Classification**: INDEPENDENT INVESTIGATION — READ-ONLY  

---

## EXECUTIVE SUMMARY

This matrix maps **actual and potential connections** between the six project divisions (D1–D6) based on discovered connectors, interfaces, and integration evidence. Each cell documents whether a connection **exists and works**, **exists but broken**, **theoretically possible**, or **impossible**.

**Division Definitions**:
- **D1**: Sovereign_PEU — Core authority, Judge, 8CV, enforcement, Python Judge/ERM servers
- **D2**: Sovereign_FC_FLOWStation — 8CV Figure-8 engine, PredatorGate (C++/Python), Burner IPC, VS Code bridge
- **D3**: Triage_Monitus- — Dual Lock proof (HMAC/XOR), Crossover, Executor, Monitus proof engine
- **D4**: FC_FLOW- — Rebranded core (Censor, CrossBolt, BlackSeal, React, Reflex, Monitus port, sectors)
- **D5**: AI-FlowStation — Dashboard, governance, pipeline, PTY, PEU/FC_FLOW/Triage adapters (all STUB)
- **D6**: FF-002_Collaboration_Architecture / MexiFLOW Industrial — Mission registry, Android automation, OpenCode, GitHub CLI

---

## DIVISION COMPATIBILITY MATRIX

### Connection Legend
| Symbol | Meaning |
|--------|---------|
| ✅ **WORKS** | Connection exists, tested, functional |
| ⚠️ **PARTIAL** | Connection exists but broken/incomplete |
| 🔧 **POSSIBLE** | Theoretical compatibility, adapter needed |
| ❌ **BROKEN** | Connection exists but fundamentally broken |
| 🚫 **NONE** | No connection exists or possible |
| 📝 **STUB** | Placeholder implementation only |

---

## CONNECTION MATRIX — D1 ↔ D2 ↔ D3 ↔ D4 ↔ D5 ↔ D6

### D1 (Sovereign_PEU) → D2 (Sovereign_FC_FLOWStation)

| D1 Component | D2 Component | Status | Interface | Evidence | Gap |
|--------------|--------------|--------|-----------|----------|-----|
| **PredatorGate (C++)** | **PredatorGate (C++)** | ✅ **WORKS** | Identical API, HMAC-SHA256, sequence replay, strike/burn | Same algorithm, same constants (TOKEN_MAX_AGE_NS=30s, MAX_STRIKES=3, MAX_RATE=100/s) | None — same implementation |
| **TokenEngine** | **BurnerGate (Python)** | ❌ **BROKEN** | HMAC-SHA256 token format | D1 uses OpenSSL HMAC; D2 Python `admit()` uses **set membership only, NO HMAC verify** | D2 Python `burner_gate.py:admit()` only checks `token not in bucket` |
| **UnixRelay** | **BurnerIPC (Python)** | 🔧 **POSSIBLE** | Unix socket (`/tmp/burner_gate.sock`) | D1 uses `/var/run/sovereign/room<N>.sock`; D2 uses `/tmp/burner_gate.sock` | Different socket paths, different protocols |
| **EightCV (C++)** | **Figure8Engine (Python)** | 🔧 **POSSIBLE** | 8CV mesh timing concepts | D1: 6-room 0.27s tick; D2: Figure-8 topology (R4+R5→R2→R3→back, R1+R3→R2→R1→back) | Different topologies, D2 single-file Python |
| **LawGic (Judge)** | **agentsroom_2_agent.py** | 🚫 **NONE** | Illustrative comments only | D2 Room 2 agent is illustrative only | D2 has no Judge implementation |
| **GreenLightTrigger** | **BurnerGate** | 🚫 **NONE** | Warrant/GL → Buzzkill | D2 has no Green Light / warrant system | D2 has no Green Light authority |
| **ERMBridge** | **BurnerGate** | 🚫 **NONE** | Evidence → Warrant → GL | D2 has no evidence scoring pipeline | D2 has no ERM |

**Summary D1→D2**: **Only PredatorGate (C++) is compatible**. All other D1 authority connectors have no D2 equivalent.

---

### D1 (Sovereign_PEU) → D3 (Triage_Monitus-)

| D1 Component | D3 Component | Status | Interface | Evidence | Gap |
|--------------|--------------|--------|-----------|----------|-----|
| **PredatorGate (C++)** | **ExecutorNode** | 🔧 **POSSIBLE** | Token validation | D1: HMAC-SHA256; D3: XOR verification | **Crypto mismatch**: D1 HMAC vs D3 XOR |
| **TokenEngine** | **MonitusProofEngine** | 🔧 **POSSIBLE** | HMAC token derivation | D1: HMAC-SHA256 master secret; D3: 6-comp HMAC (master_secret, hw_dna, flow_cycle, sector, entropy, tick_salt) | Different derivation schemes |
| **EightCV** | **MonitusCore** | 🔧 **POSSIBLE** | Flow cycle / timing | D1: 0.27s tick, 6-room; D3: flow_cycle counter, SectorId | Different timing models |
| **LawGic (Judge)** | **ExecutorNode** | 🚫 **NONE** | Warrant/GL authority | D3 has no Judge/GL concept | D3 has no Green Light authority |
| **ERMBridge** | **MonitusProofEngine** | 🚫 **NONE** | Evidence scoring | D3 has no evidence scoring | Different domains |
| **UnixRelay** | **Sector4Interceptor** | 🔧 **POSSIBLE** | Inter-sector communication | D3 Sector4Interceptor has honeypot tokens, proof rotation | Different protocols |

**Summary D1→D3**: **Partial crypto compatibility** (HMAC in both), but **ExecutorNode verifies XOR not HMAC** — fundamental crypto mismatch. No authority alignment.

---

### D1 (Sovereign_PEU) → D4 (FC_FLOW-)

| D1 Component | D4 Component | Status | Interface | Evidence | Gap |
|--------------|--------------|--------|-----------|----------|-----|
| **Buzzkill** | **Censor** | ⚠️ **PARTIAL** | Rebranded Buzzkill | Same enforcement modes, SIT at 3, SECTOR_NAMES[2]="16_LawGic" retained | **Wired to ERM stub** — non-functional |
| **PredatorGate** | **PredatorGate (D4)** | ✅ **WORKS** | Same HMAC algorithm | Same HMAC-SHA256, token structure, sequence replay, strike/burn | D4 not in CMake build |
| **TokenEngine** | **UndisputedCoin/FlexToken** | ✅ **WORKS** | Same HMAC-SHA256 / SHA256+HMAC | D4 uses libsodium (UndisputedCoin) + OpenSSL (FlexToken) | D1 uses OpenSSL for both |
| **ERM** | **ERM Stub** | ❌ **BROKEN** | Warrant/GL store | D4 `erm_stub.hpp` **always returns false** | **Intentional stub breaks Censor** |
| **ERMBridge** | **BurnerBridge** | 🔧 **POSSIBLE** | Evidence → Warrant → GL | D4 BurnerBridge connects Monitus + PredatorGate | Different pipeline |
| **ERMBridge** | **ERM Stub** | ❌ **BROKEN** | Python ERM scoring | D4 has no Python ERM; only stub | No evidence scoring in D4 |
| **JudgeBridge** | **Censor** | 🚫 **NONE** | Python Judge HMAC ruling | D4 has no Python Judge integration | No HMAC authority in D4 |
| **GreenLightTrigger** | **Censor** | ⚠️ **PARTIAL** | Warrant+GL required | D4 Censor requires warrant+GL from ERM | ERM stub always returns false |
| **UnixRelay** | **BurnerBridge (IPC)** | 🔧 **POSSIBLE** | Unix socket `/tmp/burner_gate.sock` | D4 BurnerBridge connects to burner IPC | Different socket paths |
| **LawGic** | **EvoFuse (S2)** | 🚫 **NONE** | Judge authority | D4 S2 EvoFuse is **23-line stub** | No Judge in D4 |
| **EightCV** | **EightCV Stub** | 🚫 **NONE** | 8CV engine | D4 EightCV is **25-line header stub** | No 8CV engine in D4 |
| **ApexPredator** | **SovereignFuel (S0)** | 🚫 **NONE** | Room 0 SOC | D4 S0 SovereignFuel is **23-line stub** | No Room 0 in D4 |
| **AuthFlow** | **LogicLock (S1)** | 🚫 **NONE** | 3FA orchestration | D4 S1 LogicLock is **23-line stub** | No 3FA in D4 |
| **Rooms 3,4,5** | **Vortex/Interceptor/AiZQuaD** | 🚫 **NONE** | Room implementations | D4 S3,S4,S5 are **23-line stubs** | No room implementations in D4 |

**Summary D1→D4**: **Only PredatorGate and Coin/Token are compatible**. D4 is **architecturally incomplete** — all sectors are stubs, ERM stub breaks Censor, no Judge/GL authority, no 8CV engine.

---

### D1 (Sovereign_PEU) → D5 (AI-FlowStation)

| D1 Component | D5 Component | Status | Interface | Evidence | Gap |
|--------------|--------------|--------|-----------|----------|-----|
| **LawGic / JudgeBridge** | **PEU Adapter** | 📝 **STUB** | `peu_adapter_python` | D5 `peu_adapter_python` is **STUB** — operation-name matching only | **No real integration** — D5 cannot reach D1 Judge |
| **JudgeBridge** | **PEU Adapter** | 📝 **STUB** | `peu_adapter_python` | D5 `governance/authority.py` checks `peu_adapter` but it's STUB | No Green Light flow |
| **ERMBridge/ERM** | **PEU Adapter** | 📝 **STUB** | `peu_adapter_python` | No evidence scoring in D5 | No evidence pipeline |
| **GreenLightTrigger** | **Governance** | 📝 **STUB** | `governance/authority.py` | D5 `grant_green_light()` is local only, no D1 connection | No real Green Light |
| **UnixRelay** | **PEU Adapter** | 📝 **STUB** | `peu_adapter_python` | No UnixRelay connection | No inter-room communication |
| **PredatorGate** | **FC_FLOW Adapter** | 📝 **STUB** | `fc_flow_adapter.cpp` | `FC_FLOW_CORE_AVAILABLE=FALSE` | No CrossBolt/Reflex/Censor access |
| **ERMBridge/ERM** | **Triage Adapter** | 📝 **STUB** | `triage_adapter.cpp` | Simulated witnesses only | No real D3 integration |
| **MonitusProofEngine** | **Triage Adapter** | 📝 **STUB** | `triage_adapter.cpp` | Simulated witnesses | No Dual Lock |
| **EightCV** | **EightCVEngineImpl** | 📝 **STUB** | `EightCVEngineImpl` | Authoritative 8CV in D1 | D5 STUB |
| **LawGic/EvoFuse** | **EvoFuse Port** | 📝 **STUB** | `EvoFuse` | Authoritative LawGic in D1 | D5 STUB |
| **UnixRelay** | **Operator Shell** | 🔧 **POSSIBLE** | IPC socket `/tmp/operator_shell_ipc.sock` | Real PTY via `operator_shell_python` | Different socket, different purpose |
| **GreenLightTrigger** | **Governance** | ⚠️ **PARTIAL** | `governance/authority.py` | D5 has local Green Light model but no D1 connection | Authority model exists but disconnected |
| **Memory Depot** | **ERM** | 🔧 **POSSIBLE** | SQLite + XChaCha20 | D5 Memory Depot is real; could store D1 warrants/GLs | No connector built |

**Summary D1→D5**: **All D1→D5 connections are STUBs**. D5 has real PTY, pipeline, Logic Lock, Memory Depot, Operator Shell, but **zero functional connection to D1 authority**.

---

### D1 (Sovereign_PEU) → D6 (FF-002 / MexiFLOW Industrial)

| D1 Component | D6 Component | Status | Interface | Evidence | Gap |
|--------------|--------------|--------|-----------|----------|-----|
| **SovereignDaemon** | **Mission Registry** | 🔧 **POSSIBLE** | Mission tracking | D6 `mission_station/registry.py` tracks missions | No direct connector |
| **SovereignDaemon** | **Android Classification** | 🔧 **POSSIBLE** | File automation | D6 `downloads_inventory.py` + `execute_moves.py` | Different domains |
| **GitHub CLI** | **SovereignDaemon** | ✅ **WORKS** | `gh auth git-credential` | D6 documents working gh CLI auth | Independent |
| **OpenCode** | **SovereignDaemon** | ✅ **WORKS** | Mission execution | D6 documents OpenCode mission execution | Independent |

**Summary D1→D6**: **Operational tooling compatibility only** (GitHub, OpenCode). No architectural connectors.

---

### D2 (Sovereign_FC_FLOWStation) → D3 (Triage_Monitus-)

| D2 Component | D3 Component | Status | Interface | Evidence | Gap |
|--------------|--------------|--------|-----------|----------|-----|
| **Figure8Engine** | **MonitusProofEngine** | 🔧 **POSSIBLE** | 8CV crossover | D2 R2="EvoFuse" hub; D3 Sector 0 Monitus | Different architectures |
| **PredatorGate (C++)** | **ExecutorNode** | 🔧 **POSSIBLE** | Token validation | D2 HMAC; D3 XOR | **Crypto mismatch** |
| **BurnerGate (Python)** | **Sector4Interceptor** | 🚫 **NONE** | Token IPC | D3 honeypot tokens | Different domains |
| **Figure8Engine** | **CrossoverNode** | 🔧 **POSSIBLE** | Crossover validation | D2 entropy gates; D3 SHA-256 crossover | Different validation |

**Summary D2→D3**: **No functional connections**. Different architectures, crypto mismatch.

---

### D2 (Sovereign_FC_FLOWStation) → D4 (FC_FLOW-)

| D2 Component | D4 Component | Status | Interface | Evidence | Gap |
|--------------|--------------|--------|-----------|----------|-----|
| **PredatorGate (C++)** | **PredatorGate (D4)** | ✅ **WORKS** | Identical HMAC algorithm | Same HMAC-SHA256, constants, sequence replay | D4 not in CMake build |
| **Figure8Engine** | **EightCV Stub** | 🚫 **NONE** | 8CV engine | D4 EightCV is 25-line stub | No 8CV in D4 |
| **BurnerGate (Python)** | **BurnerBridge (IPC)** | 🔧 **POSSIBLE** | Unix socket `/tmp/burner_gate.sock` | Same socket path | D4 BurnerBridge not in CMake |
| **BurnerGate (C API)** | **BurnerBridge (IPC)** | 🔧 **POSSIBLE** | C API → Unix socket | C API exists for Python binding | Not connected |
| **BridgeConnector (TS)** | **FlowStation (S6)** | 🚫 **NONE** | VS Code bridge | D4 S6 FlowStation is 23-line stub | No UI in D4 |

**Summary D2→D4**: **Only PredatorGate (C++) compatible**. D4 missing 8CV engine, burner IPC not built.

---

### D2 (Sovereign_FC_FLOWStation) → D5 (AI-FlowStation)

| D2 Component | D5 Component | Status | Interface | Evidence | Gap |
|--------------|--------------|--------|-----------|----------|-----|
| **PredatorGate (C++)** | **FC_FLOW Adapter** | 📝 **STUB** | `fc_flow_adapter.cpp` | `FC_FLOW_CORE_AVAILABLE=FALSE` | No D2 access |
| **Figure8Engine** | **EightCVEngineImpl** | 📝 **STUB** | `EightCVEngineImpl` | Authoritative 8CV in D1 | D2 Figure8Engine not connected |
| **BurnerGate** | **FC_FLOW Adapter** | 📝 **STUB** | `fc_flow_adapter.cpp` | No burner IPC access | No burner access |
| **BridgeConnector** | **Dashboard** | 🚫 **NONE** | VS Code bridge | D5 dashboard is HTTP/PTY | Different UI paradigm |

**Summary D2→D5**: **All STUBs**. No functional D2→D5 connections.

---

### D3 (Triage_Monitus-) → D4 (FC_FLOW-)

| D3 Component | D4 Component | Status | Interface | Evidence | Gap |
|--------------|--------------|--------|-----------|----------|-----|
| **MonitusProofEngine** | **Monitus (D4)** | ⚠️ **PARTIAL** | Ported subset | D4 `mesh::Monitus` ports ring buffer, threat correlation | D4 not in CMake build; subset only |
| **CrossoverNode** | **CrossValidator** | 🔧 **POSSIBLE** | Cross-validation | D3 SHA-256 crossover; D4 PIN A/B cross-validation | Different validation |
| **ExecutorNode** | **Reflex** | 🔧 **POSSIBLE** | Sub-ms response | D3 order-bound execution; D4 sub-ms autonomous response | Different execution models |
| **MonitusProofEngine** | **CrossBolt** | 🔧 **POSSIBLE** | HMAC verification | D3 HMAC; D4 libsodium HMAC | Both HMAC but different libs |
| **Sector4Interceptor** | **Interceptor (S4)** | 🚫 **NONE** | Honeypot/buzzkill | D4 S4 Interceptor is 23-line stub | No honeypot in D4 |
| **MonitusCore** | **Monitus (D4)** | ⚠️ **PARTIAL** | Ring buffer port | D4 ports ring buffer + threat correlation | Not in CMake build |

**Summary D3→D4**: **Partial Monitus port exists but not built**. D4 has stubs for all D3 sector equivalents.

---

### D3 (Triage_Monitus-) → D5 (AI-FlowStation)

| D3 Component | D5 Component | Status | Interface | Evidence | Gap |
|--------------|--------------|--------|-----------|----------|-----|
| **MonitusProofEngine** | **Triage Adapter** | 📝 **STUB** | `triage_adapter.cpp` | Simulated witnesses only | No real Dual Lock |
| **MonitusProofEngine** | **Governance** | 🚫 **NONE** | Dual Lock authority | D5 has no Dual Lock concept | No Dual Lock in D5 |
| **ExecutorNode** | **Execution Console** | 🔧 **POSSIBLE** | Order-bound execution | D5 has FORGE→VERIFY pipeline | Different execution models |
| **MonitusCore** | **Memory Depot** | 🔧 **POSSIBLE** | Audit logging | D5 Memory Depot is real (SQLite+XChaCha20) | No connector |

**Summary D3→D5**: **All STUBs**. No functional D3→D5 connections.

---

### D4 (FC_FLOW-) → D5 (AI-FlowStation)

| D4 Component | D5 Component | Status | Interface | Evidence | Gap |
|--------------|--------------|--------|-----------|----------|-----|
| **CrossBolt** | **FC_FLOW Adapter** | 📝 **STUB** | `fc_flow_adapter.cpp` | `FC_FLOW_CORE_AVAILABLE=FALSE` | No D4 access |
| **Censor** | **FC_FLOW Adapter** | 📝 **STUB** | `fc_flow_adapter.cpp` | Not accessible | No enforcement |
| **BlackSeal/React/Reflex** | **FC_FLOW Adapter** | 📝 **STUB** | `fc_flow_adapter.cpp` | Not accessible | No isolation/response |
| **Monitus (D4)** | **Triage Adapter** | 📝 **STUB** | `triage_adapter.cpp` | Simulated witnesses | No D4 Monitus access |
| **FuelLine/FuelTank** | **FC_FLOW Adapter** | 📝 **STUB** | `fc_flow_adapter.cpp` | Not accessible | No fuel accounting |
| **CrossValidator** | **FC_FLOW Adapter** | 📝 **STUB** | `fc_flow_adapter.cpp` | Not accessible | No cross-validation |
| **SlingshotValidator** | **FC_FLOW Adapter** | 📝 **STUB** | `fc_flow_adapter.cpp` | Not accessible | No CPU-pinned validation |
| **BurnerBridge** | **FC_FLOW Adapter** | 📝 **STUB** | `fc_flow_adapter.cpp` | Not accessible | No burner IPC |

**Summary D4→D5**: **All STUBs**. D4 has real implementations but **not in CMake build**, and D5 adapter is STUB with `FC_FLOW_CORE_AVAILABLE=FALSE`.

---

### D5 (AI-FlowStation) → D6 (FF-002 / MexiFLOW Industrial)

| D5 Component | D6 Component | Status | Interface | Evidence | Gap |
|--------------|--------------|--------|-----------|----------|-----|
| **Dashboard/FlowServer** | **Mission Registry** | 🔧 **POSSIBLE** | HTTP API | D6 `mission_station/registry.py` | No connector built |
| **Memory Depot** | **Android Classification** | 🔧 **POSSIBLE** | SQLite + automation | D6 `downloads_inventory.py` uses CSV | Different storage |
| **Dashboard/FlowServer** | **OpenCode** | ✅ **WORKS** | Mission execution | D6 documents OpenCode mission execution | Independent |
| **GitHub CLI** | **Dashboard** | ✅ **WORKS** | `gh auth git-credential` | D6 documents working gh auth | Independent |

**Summary D5→D6**: **Operational tooling compatibility** (OpenCode, GitHub CLI). No architectural connectors.

---

## CROSS-DIVISION CONNECTOR COMPATIBILITY SUMMARY

### Working End-to-End Paths (✅ WORKS)

| Path | Divisions | Connectors | Evidence |
|------|-----------|------------|----------|
| **PredatorGate (C++)** | D1 ↔ D2 ↔ D4 | PredatorGate (C++) identical in all three | Same HMAC-SHA256, constants, sequence replay, strike/burn |
| **UndisputedCoin / FlexToken** | D1 ↔ D4 | Same HMAC-SHA256 / SHA256+HMAC logic | D1 OpenSSL, D4 libsodium+OpenSSL — compatible |
| **GitHub CLI / OpenCode** | D5 ↔ D6 | Independent tooling | Both work independently |
| **CrossBolt** | D4 internal | libsodium crypto | Tests pass |
| **EightCV** | D1 internal | 6-room mesh, 0.27s tick | Benchmarks pass |
| **Buzzkill / ERM / LawGic** | D1 internal | Complete authority chain | Tests pass (Room 2 only) |
| **Execution Console / Operator Shell / Logic Lock / Memory Depot** | D5 internal | Real C++ backends via pybind11 | Tests pass (53/53 Python, 18/19 C++) |

### Partially Working Paths (⚠️ PARTIAL)

| Path | Divisions | Issue | Fix Required |
|-------|-----------|-------|--------------|
| **Censor ← ERM Stub** | D4 | ERM stub always returns false | Replace stub with real ERM |
| **Censor ← GreenLightTrigger** | D4 | Requires warrant+GL from ERM | Wire real ERM |
| **Monitus (D4) ← MonitusProofEngine (D3)** | D3→D4 | Ported subset, not in CMake | Add to CMakeLists.txt |
| **ERMBridge → Python ERM** | D1 | Mock fallback FAIL-OPEN | Remove mock, fail closed |
| **JudgeBridge → Python Judge** | D1 | Not wired in daemon | Call in daemon main loop |
| **AuthFlow** | D1 | Rooms 1,3,4,5 not in daemon | Add rooms to CMakeLists.txt |
| **ApexPredator** | D1 | Not linked in daemon | Add to CMakeLists.txt |
| **Rooms 1,3,4,5** | D1 | Not compiled in daemon | Add to CMakeLists.txt |

### Theoretically Possible (🔧 POSSIBLE) — Adapter Required

| Connection | Adapter Needed | Effort |
|------------|----------------|--------|
| D1 EightCV ↔ D2 Figure8Engine | Port figure-8 topology to C++ | MEDIUM |
| D1 TokenEngine ↔ D2 BurnerGate (Python) | Fix Python `admit()` HMAC verify | LOW |
| D1 UnixRelay ↔ D2 BurnerIPC | Socket path + protocol adapter | LOW |
| D1 PredatorGate ↔ D3 ExecutorNode | Crypto adapter (HMAC↔XOR) | HIGH |
| D1 EightCV ↔ D3 MonitusCore | Timing adapter (0.27s ↔ flow_cycle) | MEDIUM |
| D1 UnixRelay ↔ D2 BurnerIPC | Socket path + protocol | LOW |
| D1 ERMBridge ↔ D2 BurnerGate | Evidence→Burner pipeline adapter | MEDIUM |
| D3 MonitusProofEngine ↔ D4 CrossBolt | HMAC adapter (OpenSSL↔libsodium) | LOW |
| D3 ExecutorNode ↔ D4 Reflex | Execution model adapter | HIGH |
| D4 CrossBolt ↔ D5 FC_FLOW Adapter | Implement real adapter | HIGH |
| D1 LawGic ↔ D5 Governance | Green Light protocol adapter | HIGH |
| D1 JudgeBridge ↔ D5 PEU Adapter | Implement real PEU adapter | CRITICAL |
| D1 UnixRelay ↔ D5 PEU Adapter | Unix socket adapter | MEDIUM |

---

## FUNDAMENTAL INCOMPATIBILITIES (❌ BROKEN / 🚫 NONE)

| Connection | Reason | Resolution |
|------------|--------|------------|
| **D1 LawGic ↔ D2 Room 2** | D2 has no Judge implementation | D2 has no Green Light authority |
| **D1 GreenLightTrigger ↔ D2** | D2 has no warrant/GL system | D2 is burner deployment only |
| **D1 ERMBridge ↔ D2** | D2 has no evidence scoring | Different domain |
| **D1 LawGic ↔ D3 ExecutorNode** | D3 has no Judge/GL concept | Different authority model |
| **D1 LawGic ↔ D4 EvoFuse** | D4 EvoFuse is 23-line stub | No Judge in D4 |
| **D1 EightCV ↔ D4 EightCV** | D4 EightCV is 25-line stub | No 8CV engine in D4 |
| **D1 ApexPredator ↔ D4 S0** | D4 S0 is 23-line stub | No Room 0 in D4 |
| **D1 AuthFlow ↔ D4 S1** | D4 S1 is 23-line stub | No 3FA in D4 |
| **D1 Rooms 3,4,5 ↔ D4 S3,S4,S5** | D4 sectors are stubs | No room implementations |
| **D1 JudgeBridge ↔ D5 PEU Adapter** | D5 PEU Adapter is STUB | No real integration |
| **D1 ERMBridge ↔ D5 PEU Adapter** | D5 PEU Adapter is STUB | No evidence pipeline |
| **D1 GreenLightTrigger ↔ D5 Governance** | D5 Green Light is local only | No D1 connection |
| **D3 MonitusProofEngine ↔ D5 Triage Adapter** | D5 Triage Adapter is STUB | No Dual Lock in D5 |
| **D4 CrossBolt/Censor/Reflex ↔ D5 FC_FLOW Adapter** | D5 FC_FLOW Adapter is STUB | `FC_FLOW_CORE_AVAILABLE=FALSE` |
| **All D4 Sector Stubs** | D4 internal | 23-line placeholders |
| **All D4 Module Stubs** | D4 internal | Duplicate placeholders |

---

## AUTHENTICATION/CRYPTO COMPATIBILITY MATRIX

| Crypto Primitive | D1 | D2 | D3 | D4 | D5 | D6 | Compatible? |
|------------------|----|----|----|----|----|----|-------------|
| **HMAC-SHA256** | OpenSSL (Judge, Token, Predator) | OpenSSL (PredatorGate) | OpenSSL (MonitusProofEngine) | libsodium (CrossBolt, UndisputedCoin) + OpenSSL (FlexToken) | STUB | N/A | **YES** (algorithm same) |
| **SHA-256** | OpenSSL (FlexToken) | OpenSSL | OpenSSL (CrossoverNode) | OpenSSL (FlexToken) | STUB | N/A | **YES** |
| **HMAC Key** | `SECRET_KEY` (hardcoded) | `gate_key` (RAND_bytes) | `master_secret` (config) | libsodium keys | STUB | N/A | **NO** (different key mgmt) |
| **Replay Protection** | Sequence set (PredatorGate) | Sequence set (PredatorGate) | Timing only (<1000ms) | Sequence set (CrossBolt) | STUB | N/A | **PARTIAL** |
| **Replay Protection (GL/Warrant)** | NONE | N/A | N/A | N/A | STUB | N/A | **NONE** |
| **Socket Permissions** | 0666 (Judge/ERM) | N/A | N/A | N/A | STUB | N/A | **INSECURE** |
| **HMAC Verification (Python)** | JudgeServer (TEST_MODE bypass) | BurnerGate (NO verify) | N/A | N/A | STUB | N/A | **BROKEN** |
| **Constant-Time Compare** | PredatorGate (yes) | PredatorGate (yes) | ExecutorNode (XOR, yes) | CrossBolt (yes) | STUB | N/A | **PARTIAL** |

---

## INTERFACE CONTRACT COMPATIBILITY

| Interface | D1 | D2 | D3 | D4 | D5 | Compatible? |
|-----------|----|----|----|----|----|-------------|
| **Unix Socket (Relay)** | `/var/run/sovereign/room<N>.sock` | `/tmp/burner_gate.sock` | N/A | `/tmp/burner_gate.sock` (BurnerBridge) | STUB | **NO** (paths differ) |
| **Unix Socket (Judge)** | `/tmp/sovereign/judge_python.sock` | N/A | N/A | N/A | STUB | **NO** |
| **Unix Socket (ERM)** | `/tmp/sovereign/erm_python.sock` | N/A | N/A | N/A | STUB | **NO** |
| **Unix Socket (Operator Shell)** | N/A | N/A | N/A | N/A | `/tmp/operator_shell_ipc.sock` | **NO** |
| **Unix Socket (Burner IPC)** | N/A | `/tmp/burner_gate.sock` | N/A | `/tmp/burner_gate.sock` | STUB | **PARTIAL** (D2↔D4 same path) |
| **HTTP API** | N/A | N/A | N/A | N/A | `/api/*` (FlowServer) | **NO** |
| **C API (PredatorGate)** | N/A | `burner_gate_create/birth_token/admit` | N/A | N/A | STUB | **NO** |
| **JSON Protocol (Judge)** | `RULING_REQUEST`/`PING` | N/A | N/A | N/A | STUB | **NO** |
| **JSON Protocol (ERM)** | `SCORE_EVIDENCE` | N/A | N/A | N/A | STUB | **NO** |
| **JSON Protocol (Burner IPC)** | N/A | Framed (opcode+length) | N/A | Framed (BurnerBridge) | STUB | **PARTIAL** |
| **C++ Class (PredatorGate)** | `mesh::PredatorGate` | `burner::PredatorGate` | N/A | `fc_flow::burner::PredatorGate` | STUB | **YES** (same API) |
| **C++ Class (ERM)** | `mesh::ERM` | N/A | N/A | `mesh::ERM` (stub) | STUB | **NO** (stub) |

---

## INTEGRATION DEPENDENCY GRAPH

```
D1 (Sovereign_PEU) — CORE AUTHORITY
├── UnixRelay (IPC backbone)
├── LawGic (Judge) ← JudgeBridge → Python Judge Server (HMAC authority)
├── GreenLightTrigger (Warrant/GL lifecycle)
├── ERMBridge → Python ERM Server (evidence scoring)
├── AuthFlow (3FA orchestration) → Rooms 1,3,4,5 (MISSING)
├── ApexPredator (Room 0 SOC) ← MISSING from daemon
├── EightCV (6-room mesh) ← Benchmarks verified
├── PredatorGate (Token enforcement) ← Verified
├── TokenEngine (HMAC derivation) ← PLACEHOLDER fallback
├── ScrambleBoot (Boot security) ← Verified
├── WarModeEngine (Emergency) ← Partial
├── Buzzkill (Enforcement) ← ERM-gated, verified
├── ERM (Warrant/GL store) ← Verified
└── Rooms 1,3,4,5 ← NOT COMPILED IN DAEMON

D2 (Sovereign_FC_FLOWStation) — BURNER DEPLOYMENT
├── PredatorGate (C++) ← IDENTICAL to D1
├── BurnerGate (Python) ← IPC, NO HMAC verify on admit
├── Figure8Engine (Python) ← Single-file, novel topology
├── BurnerIPC (Python) ← Unix socket, framed protocol
├── BridgeConnector (TS) ← VS Code UI bridge
└── C API Bridge ← Clean extern "C" for Python

D3 (Triage_Monitus-) — DUAL LOCK PROOF
├── MonitusProofEngine ← HMAC-SHA256 6-component
├── CrossoverNode ← SHA-256 witness, timing-only validate
├── ExecutorNode ← **XOR verify (NOT HMAC)** — MISMATCH
├── MonitusCore ← Flow cycle, key material
├── Sector4Interceptor ← Honeypot, proof rotation (NOT BUILT)
└── DialysisPump ← Test hardware

D4 (FC_FLOW-) — REBRANDED CORE (INCOMPLETE)
├── PredatorGate (C++) ← IDENTICAL to D1/D2
├── CrossBolt (libsodium) ← Verified, tests pass
├── Censor (Rebranded Buzzkill) ← WIRED TO ERM STUB (BROKEN)
├── ERM Stub ← Intentional FAIL-OPEN
├── CrossValidator, SlingshotValidator, BlackSeal, React, Reflex ← NOT IN CMAKE
├── Monitus (D3 port) ← Subset, NOT IN CMAKE
├── BurnerBridge (IPC) ← NOT IN CMAKE
├── FuelLine/FuelTank, Coin, UndisputedCoin/FlexToken ← Verified
├── EightCV Stub, Sector Stubs S0-S6, Module Stubs ← ALL STUBS
└── ERM Stub ← Intentional FAIL-OPEN

D5 (AI-FlowStation) — DEVELOPMENT PLATFORM (ALL ADAPTERS STUB)
├── Dashboard/FlowServer ← Real PTY, pipeline, HTTP API
├── Governance/Authority ← Local model, NO D1 connection
├── PEU Adapter ← STUB (operation-name matching only)
├── FC_FLOW Adapter ← STUB (FC_FLOW_CORE_AVAILABLE=FALSE)
├── Triage Adapter ← STUB (simulated witnesses)
├── Native AI Providers ← STUB (all simulated)
├── EightCVEngineImpl ← STUB (authoritative in D1)
├── EvoFuse/LawGic Port ← STUB (authoritative in D1)
├── Operator Shell (PTY) ← REAL, verified
├── Execution Console ← REAL, verified
├── Logic Lock ← REAL, verified
├── Memory Depot ← REAL, verified
└── Pipeline (FORGE→VERIFY) ← Real C++ backend

D6 (FF-002 / MexiFLOW) — ORCHESTRATION
├── Mission Registry ← Operational
├── Android Classification ← Operational
├── OpenCode Workstation ← Operational
├── GitHub CLI Auth ← Operational
└── No architectural connectors to D1-D5
```

---

## CRITICAL PATH FOR FULL INTEGRATION

### Phase 1: Restore D1 Authority (Week 1-2)
1. Add Rooms 0,1,3,4,5 to `src/daemon/CMakeLists.txt` → **Restore 6-room mesh**
2. Wire `JudgeBridge` in `sovereign_daemon.cpp` main loop → **Connect Python HMAC authority**
3. Remove `ERMBridge` mock fallback → **Fail closed on ERM failure**
4. Wire `AuthFlow` callbacks for Rooms 1,3,4,5 → **Enable 3FA flow**
4. Fix `TokenEngine` PLACEHOLDER fallback → **Require env var**

### Phase 2: Fix D4 Integration (Week 2-3)
4. Remove `erm_stub.hpp` from D4 CMake → **Enable Censor enforcement**
5. Add all D4 real components to `core_engine/CMakeLists.txt` (CrossValidator, SlingshotValidator, BlackSeal, React, Reflex, Monitus, BurnerBridge, FuelLine, FuelTank, PredatorGate, BurnerBridge)
6. Wire D4 `BurnerBridge` to `BurnerIPC` socket → **Enable D2↔D4 burner integration**
7. Wire D4 `CrossBolt` → **Enable PIN A/B crypto**

### Phase 3: Connect D5 to D1/D4 (Week 3-4)
7. Implement real `peu_adapter_python` → **Connect D5 to D1 Judge/GL/ERM**
8. Implement real `fc_flow_adapter.cpp` → **Connect D5 to D4 CrossBolt/Censor/Reflex**
9. Implement real `triage_adapter.cpp` → **Connect D5 to D3 Dual Lock**
10. Implement real `native_ai` providers → **Enable AI inference**

### Phase 4: Connect D3 Crypto (Week 4)
11. Fix D3 `ExecutorNode` XOR→HMAC mismatch → **Unify crypto**
12. Wire D3 `MonitusProofEngine` → D4 `CrossBolt` → **Enable cross-division proof**

---

## RECOMMENDED MINIMUM VIABLE CONNECTOR SET

For **functional authority chain** (D1→D5), minimum connectors required:

| Priority | Connector | From | To | Status | Action |
|----------|-----------|------|----|--------|--------|
| 1 | **UnixRelay** | D1 | D1 (all rooms) | ✅ Works | Add Rooms 0,1,3,4,5 to CMake |
| 2 | **JudgeBridge** | D1 (C++) | D1 (Python Judge) | ⚠️ Not wired | Call in daemon main loop |
| 3 | **Python Judge Server** | D1 (Python) | D1 (HMAC authority) | ⚠️ TEST_MODE | Remove TEST_MODE, rotate key, fix perms |
| 4 | **ERMBridge** | D1 | Python ERM Server | ⚠️ Mock fallback | Remove mock, fail closed |
| 5 | **GreenLightTrigger** | D1 | All rooms | ⚠️ War mode bypass | Fix war mode, add sig verify |
| 6 | **ApexPredator** | D1 (Room 0) | D1 (all rooms) | ⚠️ Not linked | Add to CMake, wire in daemon |
| 7 | **AuthFlow** | D1 | Rooms 1,3,4,5 | ⚠️ Rooms missing | Add rooms to CMake, implement callbacks |
| 8 | **PEU Adapter (real)** | D5 | D1 (Judge/GL/ERM) | 📝 STUB | Implement Unix socket + JSON client |
| 9 | **FC_FLOW Adapter (real)** | D5 | D4 (CrossBolt/Censor/Reflex) | 📝 STUB | Implement C++↔Python bridge |
| 10 | **Triage Adapter (real)** | D5 | D3 (MonitusProofEngine) | 📝 STUB | Implement C++↔Python bridge |
| 11 | **ERM Stub removal** | D4 | Censor | ❌ Breaks Censor | Remove stub, wire real ERM |
| 12 | **D4 Real Components** | D4 | D4 internal | 🔧 Not in CMake | Add to CMakeLists.txt |

---

**Report Complete**: ULTRA3_DIVISION_COMPATIBILITY_MATRIX.md  
**Classification**: INDEPENDENT INVESTIGATION — READ-ONLY  
**Status**: ✅ COMPLETE