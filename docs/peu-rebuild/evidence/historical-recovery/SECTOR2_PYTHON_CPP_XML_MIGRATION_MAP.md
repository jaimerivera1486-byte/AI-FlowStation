# SECTOR2_PYTHON_CPP_XML_MIGRATION_MAP.md
## Sector 2 — Python/C++/XML Migration Map

**Mission**: S2-E01-L
**Date**: 2026-12-01
**Agent**: Nemotron 3.5 Lightning

---

## XML INVESTIGATION RESULT

**Finding**: **NO XML FILES EXIST IN ANY DIVISION OR GIT HISTORY**

| Division | `git log --all -- '*.xml'` | `git log --all -- '*.xsd'` | `git log --all -- '*.dtd'` | `find . -name '*.xml'` |
|----------|---------------------------|---------------------------|---------------------------|------------------------|
| D1 Sovereign_PEU | ✅ Empty | ✅ Empty | ✅ Empty | ✅ None |
| D2 Sovereign_FC_FLOWStation | ✅ Empty | ✅ Empty | ✅ Empty | ✅ None |
| D3 Triage_Monitus- | ✅ Empty | ✅ Empty | ✅ Empty | ✅ None |
| D4 FC_FLOW- | ✅ Empty | ✅ Empty | ✅ Empty | ✅ None |

**Conclusion**: The "original Python/XML architecture" referenced in mission brief **does not exist in current repositories or history**. No XML schemas, definitions, configuration, policy structures, or historical XML source found. The architecture appears to have been Python → C++ directly.

---

## PYTHON → C++ MIGRATION STATUS

### Division 1: Sovereign_PEU (Mixed Python/C++)

| Capability | Python Implementation | C++ Implementation | Migration Status | Notes |
|------------|----------------------|-------------------|------------------|-------|
| **Judge/Arbiter** | `judge_server.py` (JudgeServer) | `LawGic::issue_ruling()` (local stub) | **PARTIAL — Python remains authoritative** | C++ stub denies without Python; Python issues HMAC-signed rulings |
| **ERM Scoring** | `erm_server.py` (ErmServer) | `ERM` class (store only) | **PARTIAL — Python scores, C++ stores** | C++ `ErmBridge` connects to Python; mock fallback on failure |
| **3FA Validation** | — | `LawGic::validate_3fa()` + `AuthFlow` | **C++ NATIVE** | Boolean checks only (no crypto in C++) |
| **Warrant Issuance** | — | `LawGic::issue_warrant()` + `GreenLightTrigger` | **C++ NATIVE** | Structural validation only |
| **Green Light Issuance** | Python Judge (sole issuer) | `LawGic::issue_green_light()` + `GreenLightTrigger` | **Python authoritative** | C++ checks non-empty warrant_id only |
| **Token Engine** | — | `TokenEngine`, `PredatorGate`, `UndisputedCoin`, `FlexToken` | **C++ NATIVE** | Full HMAC, replay, strike, burn |
| **8CV Engine** | — | `EightCV`, `EnergyBank`, `Stabilizer`, `FCFlowCore` | **C++ NATIVE** | 0.27s tick, integrated |
| **Buzzkill Enforcement** | — | `Buzzkill` | **C++ NATIVE** | Warrant+GL required |
| **Room 0 SOC** | — | `Room0`, `ApexPredator`, `SOC` panels | **C++ NATIVE** | Cross-room intel, GL consensus |
| **War Mode** | — | `WarModeEngine` | **C++ NATIVE** | Room 0/2 fall → WAR |
| **ScrambleBoot** | — | `ScrambleBoot` | **C++ NATIVE** | Hardening, rotation, MDM detection |

### Python Components Still Active (D1)
1. **`judge_server.py`** — SOLE production Green Light issuer; HMAC-SHA256 ruling signatures; hardcoded key; TEST_MODE bypass; socket 0666
2. **`erm_server.py`** — Evidence scoring (cumulative, threshold 0.75); socket 0666
3. **`run_servers.py`** — Orchestration script

### Division 2: Sovereign_FC_FLOWStation (Python Orchestration + C++ Gate)

| Capability | Python Implementation | C++ Implementation | Migration Status |
|------------|----------------------|-------------------|------------------|
| **8CV Engine** | `FlowStation-v1.1.0-FC_FLOW.py` (Figure8Engine) | — | **Python primary** |
| **Burner Gate** | `burner/burner_gate.py` (GateLock) | `predator_gate/src/predator_gate.cpp` | **C++ production; Python incomplete** |
| **Token IPC** | `burner/burner_ipc.py` (Unix socket) | — | **Python only** |
| **VS Code Extension** | TypeScript + Python bridge | — | **TypeScript/Python** |
| **Flow Lock/Integrate** | `flow_lock.py`, `flow_integrate.py` | — | **Python only** |

### Python Components (D2)
- `FlowStation-v1.1.0-FC_FLOW.py` — Complete 8CV figure-8 engine (single file)
- `burner/burner_gate.py` — HMAC mints tokens, **admit() only checks set membership (NO HMAC verify)**
- `burner/burner_ipc.py` — Unix socket server, stores `hmac_key` but **never uses it**
- `burner/burner_main.py` — Signal handlers, master key load/wipe
- `agentsroom_2_agent.py` — Illustrative comments only
- `ai_brain_mock.py` / `ai_brain_gemini_simple.py` / `ai_memory.py` / `pipeline_executor.py` (K9 branch)

### Division 3: Triage_Monitus- (C++ Core + Python Tests)

| Capability | Python Implementation | C++ Implementation | Migration Status |
|------------|----------------------|-------------------|------------------|
| **Proof Engine** | — | `MonitusProofEngine` (HMAC 6-comp) | **C++ NATIVE** |
| **Crossover Node** | — | `CrossoverNode` (SHA-256) | **C++ NATIVE** |
| **Executor Node** | — | `ExecutorNode` (XOR verify) | **C++ NATIVE** |
| **Monitus Core** | — | `MonitusCore` | **C++ NATIVE** |
| **Sector 4 Interceptor** | — | `sector4_interceptor` (honeypot) | **C++ NATIVE (unbuilt)** |
| **Tests** | `generate_sbom.py` | 6 registered C++ tests + 3 unregistered | **Mixed** |

### Python Components (D3)
- `generate_sbom.py` — SBOM generation
- Test binaries in `build_final/` (not source)

### Division 4: FC_FLOW- (C++ Only)

| Capability | Python Implementation | C++ Implementation | Migration Status |
|------------|----------------------|-------------------|------------------|
| **All Components** | — | C++23 + libsodium | **C++ ONLY** |

**No Python components in D4**.

---

## MIGRATION MAP SUMMARY

### Fully Migrated to C++ (No Python Remaining)
| Capability | Division | C++ Location |
|------------|----------|--------------|
| Token Birth/Admit (HMAC) | D1, D2, D4 | `PredatorGate` |
| Replay Protection | D1, D2, D4 | `PredatorGate` (sequence), `CrossBolt` (D4) |
| Strike/Burn | D1, D2, D4 | `PredatorGate` |
| Secure Wipe | D1, D2, D4 | `RamWiper` |
| 8CV Engine | D1, D4 | `EightCV` / stub |
| Fuel Accounting | D1, D2, D4 | `FuelFlow` / `FuelLine`+`FuelTank` |
| UndisputedCoin | D1, D4 | `UndisputedCoin` |
| FlexToken | D1, D4 | `FlexToken` |
| Enforcement | D1, D4 | `Buzzkill` / `Censor` |
| Crypto (libsodium) | D4 | `CrossBolt`, `CrossBoltLock` |
| Sector Isolation | D4 | `BlackSeal` |
| Response Escalation | D4 | `React`, `Reflex` |
| CPU-Pinned Validation | D4 | `SlingshotValidator` |

### Partially Migrated (Python Still Active)
| Capability | Python Role | C++ Role | Division |
|------------|-------------|----------|----------|
| Judge Ruling | **SOLE ISSUER** (HMAC signatures) | Local stub (denies without Python) | D1 |
| ERM Scoring | **Scoring engine** (cumulative, threshold) | Store only (warrants/GL) | D1 |
| 8CV Orchestration | **Complete engine** (figure-8, health, buzzkill) | Stub only | D2 |
| Burner Gate IPC | **Unix socket server** | C++ gate (separate) | D2 |

### Not Migrated (Python Only)
| Capability | Division | Notes |
|------------|----------|-------|
| VS Code Extension | D2 | TypeScript + Python bridge |
| Flow Lock/Integrate | D2 | File integrity tools |
| AI Brain Mocks | D2 (K9) | Pattern-based responses |
| SBOM Generation | D3 | `generate_sbom.py` |

---

## MIGRATION PATTERNS OBSERVED

### Pattern 1: Python Authority → C++ Stub (D1 Judge)
```
Python: judge_server.py (full HMAC, authoritative)
    │
    ▼
C++:  LawGic::issue_ruling() → JudgeBridge → Python Judge
    │
    ▼
C++:  GreenLightTrigger.issue_green_light() → checks non-empty warrant only
```
**Result**: C++ depends on Python for authority; no standalone C++ Judge.

### Pattern 2: Python Scoring → C++ Storage (D1 ERM)
```
Python: erm_server.py (scores evidence, threshold 0.75)
    │
    ▼
C++:  ErmBridge → connects to Python ERM via Unix socket
    │
    ▼
C++:  ERM class (stores warrants/GL, no scoring)
    │
    ▼
Mock fallback: {"score":0.90,"passed":true} on connection failure
```
**Result**: C++ cannot score evidence independently.

### Pattern 3: Python Orchestration → C++ Gates (D2)
```
Python: Figure8Engine (8CV, crossover, health, buzzkill tiers)
    │
    ▼
C++:  PredatorGate (token birth/admit, HMAC, replay, strike, burn)
    │
    ▼
Python: burner_gate.py (HMAC mint, set-membership admit — NO VERIFY)
    │
    ▼
Python: burner_ipc.py (Unix socket, hmac_key stored but unused)
```
**Result**: C++ gate is production; Python gate is incomplete duplicate.

### Pattern 4: Complete C++ Rewrite (D3, D4)
- D3: Dual Lock entirely in C++ (OpenSSL HMAC/SHA256)
- D4: All components in C++23 + libsodium (no Python)

---

## CAPABILITIES LEFT BEHIND IN PYTHON

| Capability | Python Location | Why Not Migrated | Risk |
|------------|-----------------|------------------|------|
| Judge HMAC Ruling Signatures | `judge_server.py` | C++ stub only; architectural dependency | **HIGH** — Single point of authority; hardcoded key; TEST_MODE bypass |
| ERM Evidence Scoring | `erm_server.py` | C++ ERM only stores; no scoring logic | **MEDIUM** — Mock fallback returns passing score |
| 8CV Figure-8 Topology | `FlowStation-v1.1.0-FC_FLOW.py` | D4 has only stub; D1 has different 8CV | **MEDIUM** — Novel topology only in Python |
| Burner Gate IPC Protocol | `burner_ipc.py` | C++ PredatorGate has no IPC layer | **LOW** — C++ gate used directly |

---

## RECOMMENDATIONS FOR MIGRATION COMPLETION

1. **Migrate Judge Server to C++**: Implement `LawGic::issue_ruling()` with full HMAC-SHA256 ruling signatures; remove Python dependency
2. **Migrate ERM Scoring to C++**: Implement cumulative evidence scoring in `ERM` class; remove Python ERM dependency
3. **Complete D4 Sector Wiring**: Build sectors S0–S6; wire Censor to real ERM; implement EvoFuse Judge
4. **Unify 8CV**: Merge D1 `EightCV` + D2 `Figure8Engine` innovations into single C++ implementation
5. **Remove TEST_MODE Bypass**: Eliminate `SOVEREIGN_TEST_MODE` and hardcoded keys
6. **Fix Socket Permissions**: Change 0666 to restrictive permissions (0600)
7. **Add Replay Protection**: Nonce stores for Judge/ERM/Relay
8. **Replace std::hash with HMAC**: Justice log tamper evidence

---

**END OF MIGRATION MAP**