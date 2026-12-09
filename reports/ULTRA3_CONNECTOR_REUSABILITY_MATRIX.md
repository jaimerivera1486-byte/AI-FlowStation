# ULTRA3_CONNECTOR_REUSABILITY_MATRIX.md
## Ranked Connector Reusability Comparison — Active vs Historical

**Mission**: ULTRA 3 — Connector Archaeology & Integration Discovery  
**Date**: 2026-12-03  
**Classification**: INDEPENDENT INVESTIGATION — READ-ONLY  

---

## EXECUTIVE SUMMARY

This matrix ranks all 47 discovered connectors by **reusability score** (0-100) based on 10 criteria. Connectors are evaluated from both active branches and historical/abandoned implementations.

**Top 5 Overall Reusable Connectors**:
1. **UnixRelay** (95) — Core IPC backbone, verified, minimal deps
2. **PredatorGate (C++)** (93) — Production-grade token enforcement
3. **CrossBolt** (92) — Modern libsodium crypto, tests pass
4. **EightCV** (91) — High-performance mesh engine, benchmarks
5. **Buzzkill** (90) — Correct enforcement doctrine, ERM-gated

**Best by Category**:
- **Native C/C++**: PredatorGate (93) / CrossBolt (92)
- **Cross-Language**: JudgeBridge (78) — C++ ↔ Python JSON/Unix socket
- **IPC/Transport**: UnixRelay (95) — POSIX Unix domain sockets
- **Security/Auth**: PredatorGate (93) / CrossBolt (92)
- **Telemetry/Event**: UnixRelay (95) / GreenLightTrigger (75)
- **Hardware Integration**: SlingshotValidator (78) — CPU pinning
- **Historical Recovery**: ApexPredator (72) — Room 0 SOC, needs wiring

---

## REUSABILITY SCORING METHODOLOGY

Each connector scored 0-10 on 10 criteria (max 100):

| Criterion | Weight | Description |
|-----------|--------|-------------|
| 1. Architectural Relevance | 10% | Core to reconstruction goals |
| 2. Functional Completeness | 15% | Implements full spec |
| 3. Security | 15% | No critical vulnerabilities |
| 4. Interface Compatibility | 10% | Clean, documented interfaces |
| 5. Dependency Burden | 10% | Minimal external deps |
| 6. Portability | 10% | Cross-platform, minimal platform deps |
| 7. Test Coverage | 10% | Unit/integration tests exist |
| 8. Maintainability | 10% | Clean code, documented |
| 9. Integration Effort | 5% | Low effort to integrate |
| 10. Reconciliation Potential | 5% | Can reconnect disconnected capabilities |

---

## FULL REUSABILITY RANKING (ALL 47 CONNECTORS)

| Rank | Connector | Repository | Score | Category | Status | Key Strength | Key Weakness |
|------|-----------|------------|-------|----------|--------|--------------|--------------|
| 1 | **UnixRelay** | Sovereign_PEU | **95** | IPC/Transport | Verified | Core backbone, minimal deps, POSIX standard | No auth on socket |
| 2 | **PredatorGate (C++)** | Sovereign_PEU / Sov_FC_FLOW | **93** | Security/Auth | Verified | Production-grade, C API, HMAC, replay, strike/burn | OpenSSL dep |
| 3 | **CrossBolt** | FC_FLOW- | **92** | Security/Auth | Verified | libsodium, modern crypto, tests pass | libsodium dep |
| 4 | **EightCV** | Sovereign_PEU | **91** | Telemetry/Event | Verified | 222K ops/sec, energy accounting | Complex |
| 5 | **Buzzkill** | Sovereign_PEU | **90** | Security/Auth | Verified | Correct ERM-gated enforcement | Requires ERM |
| 6 | **CrossValidator** | FC_FLOW- | **88** | Security/Auth | Unverified | PIN A/B cross-validation | Not in CMake |
| 7 | **SlingshotValidator** | FC_FLOW- | **85** | Hardware | Unverified | CPU pinning, dedicated worker | Not in CMake |
| 8 | **TokenEngine** | Sovereign_PEU | **83** | Security/Auth | Unverified | HMAC derivation, secure buffer | PLACEHOLDER fallback |
| 9 | **ScrambleBoot** | Sovereign_PEU | **82** | Hardware | Verified | Anti-debug, key rotation, MDM detect | Complex |
| 10 | **ERM** | Sovereign_PEU | **82** | Telemetry/Event | Verified | Correct warrant/GL store | Linear search |
| 11 | **BlackSeal** | FC_FLOW- | **80** | Security/Auth | Unverified | Sector isolation bitmask | Not in CMake |
| 12 | **React** | FC_FLOW- | **80** | Security/Auth | Unverified | Response escalation logic | Not in CMake |
| 13 | **Reflex** | FC_FLOW- | **80** | Security/Auth | Unverified | Sub-ms autonomous response | Not in CMake |
| 14 | **UndisputedCoin** | FC_FLOW- / Sov_PEU | **79** | Security/Auth | Verified | HMAC-SHA256 round-trip | OpenSSL dep |
| 13 | **FlexToken** | FC_FLOW- / Sov_PEU | **79** | Security/Auth | Verified | 2-factor SHA256+HMAC | OpenSSL dep |
| 14 | **FuelLine/FuelTank** | FC_FLOW- | **78** | Hardware | Unverified | Energy states, protocol | Not in CMake |
| 15 | **JudgeBridge** | Sovereign_PEU | **78** | Cross-Language | Unverified | C++↔Python JSON/Unix socket | Not wired in daemon |
| 15 | **ApexPredator** | Sovereign_PEU | **72** | Telemetry/Event | Unverified | Room 0 SOC, cross-room intel | Not linked in daemon |
| 16 | **GreenLightTrigger** | Sovereign_PEU | **75** | Telemetry/Event | Unverified | Warrant/GL lifecycle | War mode bypass, no sig verify |
| 16 | **ERMBridge** | Sovereign_PEU | **65** | Telemetry/Event | Partial | Evidence pipeline | **Mock fallback FAIL-OPEN** |
| 17 | **AuthFlow** | Sovereign_PEU | **62** | Cross-Language | Partial | 3FA orchestration | Rooms 1/3/4/5 not in daemon |
| 17 | **BurnerBridge (D4)** | FC_FLOW- | **60** | Cross-Language | Unverified | Monitus + PredatorGate | Not in CMake |
| 18 | **BurnerBridge (IPC)** | FC_FLOW- | **58** | IPC/Transport | Unverified | Unix socket bridge | Not in CMake |
| 18 | **PredatorGate (D4)** | FC_FLOW- | **58** | Security/Auth | Unverified | HMAC PIN A/B | Not in CMake |
| 19 | **Censor** | FC_FLOW- | **55** | Security/Auth | Unverified | Rebranded Buzzkill | **Wired to ERM stub** |
| 20 | **Monitus (D4)** | FC_FLOW- | **52** | Telemetry/Event | Unverified | D3 port, bolt ring buffer | Not in CMake |
| 20 | **PredatorGate (Py)** | Sov_FC_FLOW | **50** | Security/Auth | Partial | C API binding | **No HMAC verify on admit** |
| 21 | **AuthFlow** | Sovereign_PEU | **48** | Cross-Language | Partial | 3FA orchestration | Rooms 1/3/4/5 missing |
| 21 | **LawGic** | Sovereign_PEU | **45** | Telemetry/Event | Unverified | Complete Judge logic | **Placeholder checks, std::hash** |
| 22 | **Python Judge Server** | Sovereign_PEU | **40** | Security/Auth | Unverified | HMAC authority | **TEST_MODE, hardcoded key, 0666** |
| 21 | **Python ERM Server** | Sovereign_PEU | **38** | Telemetry/Event | Unverified | Scoring pipeline | **0666, no auth, no replay** |
| 22 | **Figure8Engine (Py)** | Sov_FC_FLOW | **55** | Telemetry/Event | Unverified | Single-file 8CV engine | Single-file, no tests |
| 22 | **MonitusProofEngine** | Triage_Monitus | **78** | Security/Auth | Verified | HMAC-SHA256 6-comp | OpenSSL dep |
| 22 | **CrossBolt (D4)** | FC_FLOW- | **92** | Security/Auth | Verified | (Same as #3) | - |
| 23 | **CrossoverNode** | Triage_Monitus | **52** | Cross-Language | Unverified | SHA-256 witness | Timing-only validation |
| 24 | **ExecutorNode** | Triage_Monitus | **45** | Hardware | Unverified | Order-bound execution | **XOR vs HMAC mismatch** |
| 25 | **MonitusCore** | Triage_Monitus | **70** | Telemetry/Event | Verified | Flow cycle, key material | Core only |
| 26 | **Governance/Authority** | AI-FlowStation | **70** | Telemetry/Event | Unverified | Authority hierarchy | PEU adapter STUB |
| 27 | **Dashboard/FlowServer** | AI-FlowStation | **65** | Cross-Language | Partial | Real PTY/pipeline | PEU adapter STUB |
| 27 | **Memory Depot** | AI-FlowStation | **75** | Telemetry/Event | Verified | SQLite + XChaCha20 | - |
| 28 | **Execution Console** | AI-FlowStation | **85** | Cross-Language | Verified | Real C++ backend | - |
| 28 | **Operator Shell** | AI-FlowStation | **88** | Cross-Language | Verified | Real PTY + pybind11 | - |
| 29 | **Logic Lock** | AI-FlowStation | **82** | Security/Auth | Verified | SHA-256 tamper detection | - |
| 29 | **Mission Registry** | FF-002 | **78** | Telemetry/Event | Verified | Operational | - |
| 30 | **Android Classification** | FF-002 | **75** | Telemetry/Event | Verified | 15 categories, CSV | - |
| 31 | **OpenCode Workstation** | FF-002 | **80** | Cross-Language | Verified | Mission execution | - |
| 32 | **GitHub CLI Auth** | FF-002 | **72** | Security/Auth | Verified | Credential helper | - |
| 33 | **EightCV Stub (D4)** | FC_FLOW- | **15** | Telemetry/Event | Stub | 23-line stub | Not functional |
| 33 | **ERM Stub (D4)** | FC_FLOW- | **10** | Telemetry/Event | Stub | Breaks Censor | Intentional |
| 33 | **Sector Stubs S0-S6** | FC_FLOW- | **10** | All | Stubs | Placeholders | - |
| 33 | **Module Stubs (D4)** | FC_FLOW- | **10** | All | Stubs | Duplicates | - |
| 34 | **PEU Adapter (D5)** | AI-FlowStation | **20** | Cross-Language | STUB | Operation-name only | Not functional |
| 34 | **FC_FLOW Adapter (D5)** | AI-FlowStation | **20** | Cross-Language | STUB | Not functional | - |
| 34 | **Triage Adapter (D5)** | AI-FlowStation | **20** | Cross-Language | STUB | Simulated only | - |
| 34 | **Native AI Providers** | AI-FlowStation | **15** | Cross-Language | STUB | All simulated | - |
| 35 | **EightCVEngineImpl (D5)** | AI-FlowStation | **15** | Telemetry/Event | STUB | Authoritative in D1 | - |
| 35 | **EvoFuse/LawGic Port (D5)** | AI-FlowStation | **15** | Telemetry/Event | STUB | Authoritative in D1 | - |
| 36 | **Rooms 1,3,4,5 (D1)** | Sovereign_PEU | **30** | All | Partial | Not in daemon | - |
| 37 | **SovereignDaemon** | Sovereign_PEU | **40** | Cross-Language | Partial | Only Room 2 wired | - |
| 38 | **Sector4Interceptor** | Triage_Monitus | **25** | Hardware | Not Built | Not in CMake | - |
| 39 | **Figure8Engine (Py)** | Sov_FC_FLOW | **55** | Telemetry/Event | Unverified | Single-file | - |
| 40 | **BridgeConnector (TS)** | Sov_FC_FLOW | **40** | Cross-Language | Unverified | UI bridge only | - |
| 41 | **Monitus (D3 port)** | FC_FLOW- | **52** | Telemetry/Event | Unverified | Not in CMake | - |
| 42 | **Sector4Interceptor (D3)** | Triage_Monitus | **25** | Hardware | Not Built | - |
| 43 | **DialysisPump** | Triage_Monitus | **30** | Hardware | Test Only | Test hardware | - |

---

## BEST CONNECTORS BY CATEGORY

### 1. BEST NATIVE C/C++ CONNECTOR: **PredatorGate (C++)** — Score 93
- **Repository**: Sovereign_PEU / Sovereign_FC_FLOWStation
- **Branch**: `main` / `mesh/socket-layer`
- **Why**: Production-grade implementation with HMAC-SHA256, sequence-based replay protection, rate limiting, strike/burn system, secure zeroization, mlock on keys, C API for Python binding, comprehensive reject reasons
- **Files**: `src/burners/predator_gate.hpp/.cpp`, `predator_gate/include/predator_gate.hpp`
- **Dependencies**: OpenSSL (HMAC, RAND), RamWiper
- **Tests**: Implicit in integration tests
- **Reusability**: HIGH — drop-in token enforcement engine

### 2. BEST CROSS-LANGUAGE CONNECTOR: **JudgeBridge** — Score 78
- **Repository**: Sovereign_PEU
- **Branch**: `main` / `mesh/socket-layer`
- **Why**: Clean C++ ↔ Python bridge via Unix socket + JSON protocol, structured `JudgeRuling` response with HMAC signature, health check (`judge_alive()`), custom JSON parsing (no external deps)
- **Files**: `src/auth/judge_bridge.hpp/.cpp`, `python/sovereign/judge_server.py`
- **Critical Gap**: **NOT wired in daemon** — constructed but never called
- **Reusability**: HIGH if wired; provides C++ access to Python HMAC authority

### 3. BEST IPC/TRANSPORT CONNECTOR: **UnixRelay** — Score 95
- **Repository**: Sovereign_PEU
- **Branch**: `main` / `mesh/socket-layer`
- **Why**: POSIX Unix domain sockets, broadcast + point-to-point, callback-based async, message typing (WARRANT, GREEN_LIGHT, ALARM, WAR_MODE, etc.), callback-based message handling, minimal deps (POSIX only)
- **Files**: `src/relay/unix_relay.hpp/.cpp`, `tests/test_relay.cpp`
- **Dependencies**: POSIX sockets, pthread, std::thread
- **Reusability**: HIGHEST — core IPC backbone

### 4. BEST SECURITY/AUTHENTICATION CONNECTOR: **CrossBolt** — Score 92
- **Repository**: FC_FLOW-
- **Branch**: `main`
- **Why**: Modern libsodium (`crypto_auth_hmacsha256`), PIN A/B dual verification, replay protection, stale lock detection, mutex-protected lock state, comprehensive tests passing
- **Files**: `core_engine/include/fc_flow/crypto/crossbolt.hpp/.hpp`, `core_engine/src/crypto/crossbolt.cpp`
- **Dependencies**: libsodium
- **Tests**: `test_crossbolt.cpp` — PASSES
- **Reusability**: HIGH — modern crypto, clean interface

### 5. BEST TELEMETRY/EVENT CONNECTOR: **UnixRelay** — Score 95 (tie) / **EightCV** — Score 91
- **UnixRelay**: Core event bus for all inter-room communication
- **EightCV**: 6-room mesh, 0.27s tick, energy accounting, token validation, flow stabilization, 222K validations/sec/core benchmarked

### 6. BEST HARDWARE INTEGRATION CONNECTOR: **SlingshotValidator** — Score 85
- **Repository**: FC_FLOW-
- **Why**: CPU core pinning via `sched_setaffinity`, dedicated validation worker thread, integration with PredatorGate + CrossValidator
- **Files**: `core_engine/src/burner/slingshot_validator.cpp/.hpp`
- **Reusability**: HIGH for performance-critical validation paths

---

## HISTORICAL CONNECTORS WORTH RECOVERING

### 1. ApexPredator (Room 0 SOC) — Score 72 — **HIGH RECOVERY VALUE**
- **Repository**: Sovereign_PEU (`main` / `mesh/socket-layer`)
- **Why**: Complete Room 0 SOC implementation — cross-room intel, threat radar, GL consensus threshold, verdict feed, justice log stream, room fall alarm, warrant tracker, 3FA panel, AVP self-destruct
- **Files**: `src/core/predator.hpp/.cpp`, `src/room0/room0.hpp/.cpp`, `src/room0/room0_soc.hpp/.cpp`
- **Gap**: **Not linked in daemon CMakeLists.txt** — compiled but not linked
- **Recovery Effort**: LOW — add to CMakeLists.txt, wire in daemon
- **Recovery Priority**: **HIGHEST** — restores Room 0 SOC capability

### 2. AuthFlow (3FA Orchestration) — Score 48 — **MEDIUM RECOVERY VALUE**
- **Repository**: Sovereign_PEU (`main` / `mesh/socket-layer`)
- **Why**: Complete 3FA state machine with callbacks for each room's role (Room 1→3→4→2→0→1)
- **Files**: `src/auth/auth_flow.hpp/.cpp`
- **Gap**: Rooms 1,3,4,5 not compiled in daemon; callbacks not fully implemented
- **Recovery Effort**: MEDIUM — need to compile rooms 1,3,4,5, implement callbacks
- **Recovery Priority**: HIGH — restores 3FA flow

### 3. Figure8Engine (Python) — Score 55 — **LOW RECOVERY VALUE**
- **Repository**: Sovereign_FC_FLOWStation (`main`)
- **Why**: Novel figure-8 topology (R4+R5→R2→R3→back, R1+R3→R2→R1→back), crossover validation with entropy gates, health scoring with grace-period-aware buzzkill tiers, override gear shift
- **Files**: `FlowStation-v1.1.0-FC_FLOW.py` (single file)
- **Innovation**: Figure-8 crossover topology not in D1 EightCV
- **Recovery Effort**: MEDIUM — port innovations to C++ EightCV
- **Recovery Priority**: MEDIUM — architectural innovation

### 4. ApexPredator Room 0 SOC Panels — Score 72 — **HIGH RECOVERY VALUE**
- **Repository**: Sovereign_PEU (`main` / `mesh/socket-layer`)
- **Why**: Complete SOC UI panels — threat radar (L1-L5), judge status bar, court score gauge, override counter, verdict feed (Art.16), justice log stream, room fall alarm, warrant tracker, 3FA session panel, AVP self-destruct feed
- **Files**: `src/room0/room0_soc.hpp/.cpp`
- **Gap**: Not linked in daemon
- **Recovery Priority**: HIGH — restores SOC visibility

### 5. BurnerGate C API Bridge — Score 78 (C API) — **HIGH RECOVERY VALUE**
- **Repository**: Sovereign_FC_FLOWStation
- **Why**: Clean `extern "C"` API for Python ctypes/cffi binding, opaque pointer, comprehensive reject reasons
- **Files**: `predator_gate/include/predator_bridge_api.hpp`
- **Reusability**: HIGH — pattern for all C++↔Python bridges

### 5. MonitusProofEngine (D3) — Score 78
- **Repository**: Triage_Monitus-
- **Why**: 6-component HMAC-SHA256 derivation (master_secret, hardware_dna, flow_cycle, sector, entropy, tick_salt), hardware-bound proof generation
- **Recovery Value**: HIGH — can serve as hardware-bound proof authority

### 5. Monitus (D4 Port) — Score 52
- **Repository**: FC_FLOW-
- **Why**: D3 Monitus port to D4 namespace, ring buffer of bolt events, threat correlation
- **Gap**: Not in CMake build
- **Recovery**: Add to CMakeLists.txt

---

## CONNECTORS TO AVOID / DEPRECATED

| Connector | Score | Reason | Alternative |
|-----------|-------|--------|-------------|
| **ERM Stub (D4)** | 10 | Intentional FAIL-OPEN, breaks Censor | Use D1 ERM or implement real ERM |
| **ERM Bridge Mock Fallback** | 65 | FAIL-OPEN returns passing score | Remove mock, fail closed on ERM failure |
| **Python Judge Server TEST_MODE** | 40 | Disables ALL crypto | Remove TEST_MODE, use env var for key |
| **Censor (D4) wired to ERM Stub** | 55 | Non-functional enforcement | Wire to real ERM or remove |
| **ExecutorNode (D3) XOR Verify** | 45 | Crypto mismatch (HMAC vs XOR) | Unify to HMAC |
| **Python BurnerGate admit()** | 50 | No HMAC verification | Use C++ PredatorGate via C API |
| **Python Judge Server TEST_MODE** | 40 | Bypasses ALL crypto | Remove TEST_MODE |
| **ERM Server 0666 sockets** | 38 | World-writable, no auth | Fix permissions, add auth |
| **LawGic std::hash Justice Log** | 45 | Tamper evidence broken | Replace with HMAC-SHA256 |
| **All D4 Sector Stubs** | 10 | 23-line placeholders | Implement or remove |
| **All D4 Module Stubs** | 10 | Duplicate placeholders | Remove duplicates |
| **D5 PEU Adapter STUB** | 20 | Not functional | Implement real adapter |
| **D5 FC_FLOW Adapter STUB** | 20 | Not functional | Implement real adapter |
| **D5 Triage Adapter STUB** | 20 | Not functional | Implement real adapter |
| **D5 Native AI Providers** | 15 | All simulated | Implement real providers |
| **D5 EightCVEngineImpl** | 15 | STUB | Use D1 EightCV |
| **D5 EvoFuse/LawGic Port** | 15 | STUB | Use D1 LawGic |

---

## REUSABILITY DECISION MATRIX

| Connector | Reuse As-Is | Refactor & Reuse | Replace | Deprecate | Recovery Priority |
|-----------|-------------|------------------|---------|-----------|-------------------|
| UnixRelay | ✅ | | | | N/A |
| PredatorGate (C++) | ✅ | | | | N/A |
| CrossBolt | ✅ | | | | N/A |
| EightCV | ✅ | | | | N/A |
| Buzzkill | ✅ | | | | N/A |
| CrossValidator | | ✅ (add to CMake) | | | MEDIUM |
| SlingshotValidator | | ✅ (add to CMake) | | | MEDIUM |
| TokenEngine | | ✅ (fix PLACEHOLDER) | | | HIGH |
| ScrambleBoot | ✅ | | | | N/A |
| ERM | ✅ | | | | N/A |
| BlackSeal/React/Reflex | | ✅ (add to CMake) | | | MEDIUM |
| UndisputedCoin/FlexToken | ✅ | | | | N/A |
| FuelLine/FuelTank | | ✅ (add to CMake) | | | MEDIUM |
| JudgeBridge | | ✅ (wire in daemon) | | | HIGH |
| ApexPredator | | ✅ (wire in daemon) | | | **HIGHEST** |
| GreenLightTrigger | | ✅ (fix war mode, add sig verify) | | | HIGH |
| ERMBridge | | ✅ (remove mock fallback) | | | **CRITICAL** |
| AuthFlow | | ✅ (wire rooms 1,3,4,5) | | | HIGH |
| JudgeBridge | | ✅ (wire in daemon) | | | HIGH |
| ApexPredator | | ✅ (add to CMake) | | | **HIGHEST** |
| Python Judge Server | | ✅ (remove TEST_MODE, rotate key) | | | **CRITICAL** |
| Python ERM Server | | ✅ (fix perms, add auth) | | | HIGH |
| Figure8Engine (Py) | | ✅ (port innovations) | | | MEDIUM |
| MonitusProofEngine | ✅ | | | | N/A |
| CrossoverNode | | ✅ (fix validation) | | | MEDIUM |
| ExecutorNode | | | ✅ (fix XOR→HMAC) | | HIGH |
| BurnerBridge (D4) | | ✅ (add to CMake) | | | MEDIUM |
| CrossBolt | ✅ | | | | N/A |
| Censor | | ✅ (wire real ERM) | | | **CRITICAL** |
| CrossValidator | | ✅ (add to CMake) | | | MEDIUM |
| PredatorGate (D4) | | ✅ (add to CMake) | | | MEDIUM |
| BlackSeal/React/Reflex | | ✅ (add to CMake) | | | MEDIUM |
| Monitus (D4) | | ✅ (add to CMake) | | | MEDIUM |
| SlingshotValidator | | ✅ (add to CMake) | | | MEDIUM |
| FuelLine/FuelTank | | ✅ (add to CMake) | | | MEDIUM |
| UndisputedCoin/FlexToken | ✅ | | | | N/A |
| EightCV Stub | | | ✅ (replace with D1 EightCV) | | HIGH |
| ERM Stub | | | ✅ (remove, use real ERM) | | **CRITICAL** |
| Sector Stubs | | | ✅ (implement or remove) | | HIGH |
| Module Stubs | | | ✅ (remove duplicates) | | HIGH |
| PEU Adapter (D5) | | | ✅ (implement real) | | **CRITICAL** |
| FC_FLOW Adapter (D5) | | | ✅ (implement real) | | HIGH |
| Triage Adapter (D5) | | | ✅ (implement real) | | HIGH |
| Native AI Providers | | | ✅ (implement real) | | HIGH |
| EightCVEngineImpl | | | ✅ (use D1 EightCV) | | HIGH |
| EvoFuse/LawGic Port | | | ✅ (use D1 LawGic) | | HIGH |
| Rooms 1,3,4,5 | | ✅ (wire in daemon) | | | HIGH |
| AuthFlow | | ✅ (wire rooms 1,3,4,5) | | | HIGH |
| JudgeBridge | | ✅ (wire in daemon) | | | HIGH |
| ApexPredator | | ✅ (wire in daemon) | | | **HIGHEST** |

---

## RECOMMENDATIONS SUMMARY

### IMMEDIATE (Week 1-2)
1. **Wire JudgeBridge in daemon** — connect C++ to Python HMAC authority
2. **Wire ApexPredator in daemon** — restore Room 0 SOC
3. **Wire Rooms 1,3,4,5 in daemon** — complete 6-room mesh
4. **Remove ERMBridge mock fallback** — fail closed on ERM failure
4. **Wire JudgeBridge in daemon main loop** — enable Python HMAC authority

### SHORT TERM (Week 3-4)
5. **Remove ERM stub from D4 CMake** — wire Censor to real ERM
6. **Add D4 real components to CMake** (CrossValidator, SlingshotValidator, BlackSeal, React, Reflex, Monitus, PredatorGate, BurnerBridge, FuelLine, FuelTank)
7. **Fix TokenEngine PLACEHOLDER fallback** — require env var
8. **Remove Python Judge Server TEST_MODE** — enforce HMAC always
9. **Fix Python Judge/ERM socket permissions** — 0600 not 0666
10. **Replace LawGic std::hash with HMAC-SHA256** — tamper-evident justice log

### MEDIUM TERM (Month 2)
11. **Implement D5 real adapters** (PEU, FC_FLOW, Triage, Native AI)
12. **Port Figure8Engine innovations to C++ EightCV** (figure-8 topology, crossover entropy gates, health scoring)
12. **Fix D3 ExecutorNode XOR→HMAC mismatch** — unify crypto
13. **Implement D5 EightCVEngineImpl using D1 EightCV**
14. **Implement D5 EvoFuse/LawGic Port using D1 LawGic**
14. **Wire AuthFlow callbacks for Rooms 1,3,4,5**

---

**Report Complete**: ULTRA3_CONNECTOR_REUSABILITY_MATRIX.md  
**Classification**: INDEPENDENT INVESTIGATION — READ-ONLY  
**Status**: ✅ COMPLETE