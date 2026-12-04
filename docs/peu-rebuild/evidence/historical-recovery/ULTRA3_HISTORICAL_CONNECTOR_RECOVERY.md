# ULTRA3_HISTORICAL_CONNECTOR_RECOVERY.md
## Historical Connector Recovery — Valuable Connectors in Inactive/Abandoned Branches

**Mission**: ULTRA 3 — Connector Archaeology & Integration Discovery  
**Date**: 2026-12-03  
**Classification**: INDEPENDENT INVESTIGATION — READ-ONLY  

---

## EXECUTIVE SUMMARY

This report identifies **valuable connectors in inactive, abandoned, or superseded branches** that preserve functionality not present in current active branches. Each candidate is evaluated for recovery potential based on: unique functionality preserved, reason for inactivation, recovery effort, and security/compatibility assessment.

**Total Historical Candidates Analyzed**: 18  
**High Recovery Value**: 6  
**Medium Recovery Value**: 7  
**Low Recovery Value**: 5  

---

## HISTORICAL BRANCH CATALOG

### REPOSITORY: SOVEREIGN_PEU

#### BRANCH: `feature/rebrand` (FETCH_HEAD: `f83c5e0b6b65a07038b95d3ce185349b205891b4`)

**Status**: Active development branch (not merged to main)  
**Date**: 2026-07-07  
**Purpose**: Architectural rebrand from "Room" to "Sector" terminology  

**Key Changes**:
- **DELETED**: LawGic (1,525 lines → 58-line EvoFuse stub)
- **ADDED**: Sector architecture (`src/sectors/s0_sovereign_fuel/` through `s6_flowstation/`)
- **RENAMED**: `RoomCore` → `Sector` (comment: "SECTOR (formerly RoomCore)")
- **REMOVED**: `src/daemon/CMakeLists.txt`, `src/burners/undisputed_coin.*`

**Historical Connectors Lost**:
| Connector | Original (main) | Replaced By (rebrand) | Recovery Value |
|-----------|-----------------|----------------------|----------------|
| **LawGic (1,060 lines)** | Complete Judge authority | **EvoFuse (58-line stub)** | **CRITICAL** — Only Judge implementation |
| **Room 0-5 implementations** | 6 rooms with full logic | **7 Sector stubs (23 lines each)** | HIGH — Room 0 SOC, Room 1 3FA, Room 3 Retribution, Room 4 AiZone, Room 5 SIT |
| **UnixRelay integration** | Wired in daemon | **Not wired** (sectors not in daemon) | HIGH |
| **AuthFlow** | 3FA orchestration | **Not wired** (sectors not in daemon) | HIGH |
| **JudgeBridge** | Python Judge connection | **Not wired** | HIGH |
| **ERMBridge** | Evidence pipeline | **Not wired** | HIGH |

**Recovery Assessment**:
- **Why it matters**: This branch **deleted the only Judge implementation** (LawGic 1,060 lines) and replaced it with a TODO stub. The rebrand was never completed — sectors are stubs, not wired in daemon.
- **What would be required to reuse**: **DO NOT MERGE THIS BRANCH**. Instead, cherry-pick Sector architecture concepts (naming, structure) while **preserving main branch LawGic and Room implementations**.
- **Security/Compatibility**: rebrand branch **removes** the only HMAC authority (Python JudgeServer) and replaces it with a stub. **Security regression**.
- **Recovery Recommendation**: **Archive this branch** (`git tag archive/rebrand-20260707 feature/rebrand && git push origin :feature/rebrand`). Use main branch as authoritative.

---

#### BRANCH: `mesh/socket-layer` (FETCH_HEAD: `f0666e95566fe692671e431413b613001d34def7`)

**Status**: Abandoned/broken branch  
**Date**: 2026-07-01  
**Purpose**: Mesh socket layer with HKDF, transfer/decoy tokens  

**Key Changes**:
- **ADDED**: `include/mesh_socket.hpp`, HKDF, transfer/decoy tokens
- **DELETED**: `src/daemon/CMakeLists.txt`, `src/burners/undisputed_coin.*`
- **MODIFIED**: `mesh_socket.hpp` (new), `mesh_transfer_token.hpp`, `mesh_kek.hpp`

**Historical Connectors**:
| Connector | Status | Recovery Value |
|-----------|--------|----------------|
| **Mesh Socket Layer** | Added HKDF, transfer/decoy tokens | MEDIUM — HKDF key derivation useful |
| **Transfer/Decoy Tokens** | New token types | MEDIUM — Deception capability |
| **Daemon CMakeLists.txt** | **DELETED** | **CRITICAL LOSS** — breaks daemon build |
| **UndisputedCoin** | **DELETED** | HIGH — core token primitive removed |

**Recovery Assessment**:
- **Why it matters**: This branch **broke the daemon build** by deleting `src/daemon/CMakeLists.txt` and `undisputed_coin.*` while other code still references them.
- **What would be required to reuse**: Cherry-pick `mesh_socket.hpp`, `mesh_transfer_token.hpp`, `mesh_kek.hpp` HKDF implementation. **Restore `src/daemon/CMakeLists.txt` and `undisputed_coin.*` from main**.
- **Security/Compatibility**: Branch is **broken** — cannot build daemon. Other code references deleted `UndisputedCoin`.
- **Recovery Recommendation**: **Cherry-pick HKDF/mesh socket files only**. Do not merge branch. Archive branch.

---

#### BRANCH: `fix/restore-core-build` (FETCH_HEAD: `b276980df80eff9955f06c26bc39a93ff47b55ca`)

**Status**: Temporary fix branch  
**Date**: 2026-07-06  
**Purpose**: Restore core build after mesh/socket-layer damage  

**Key Changes**:
- **ADDED**: `src/burners/undisputed_coin_clean.cpp` (456 lines) — clean reimplementation
- **PURPOSE**: Restore `UndisputedCoin` deleted in mesh/socket-layer

**Historical Connectors**:
| Connector | Status | Recovery Value |
|-----------|--------|----------------|
| **UndisputedCoin Clean** | Clean reimplementation (456 lines) | HIGH — cleaner than main's `undisputed_coin.cpp` |

**Recovery Assessment**:
- **Why it matters**: Provides a **cleaner UndisputedCoin implementation** than main branch.
- **What would be required to reuse**: Compare `undisputed_coin_clean.cpp` with main's `undisputed_coin.cpp`/`undisputed_coin.hpp`. Adopt improvements.
- **Recovery Recommendation**: **Merge improvements into main**. Archive branch.

---

### REPOSITORY: SOVEREIGN_FC_FLOWSTATION

#### BRANCH: `organize-files` (FETCH_HEAD: `aa983a041f33ed7acf22bff3a6f4f9b7354d24bf`)

**Status**: Abandoned restructuring branch  
**Date**: Unknown  
**Purpose**: Reorganize file structure  

**Key Changes**:
- **DELETED**: `predator_gate/`, `burner/`, `FlowStation-v1.1.0-FC_FLOW.py` (main engine)
- **REORGANIZED**: Into `src/python/`, TypeScript extension structure
- **PURPOSE**: Move to VS Code extension architecture

**Historical Connectors Lost**:
| Connector | Status | Recovery Value |
|-----------|--------|----------------|
| **PredatorGate (C++)** | DELETED | **CRITICAL LOSS** — only C++ PredatorGate |
| **BurnerGate (Python)** | DELETED | HIGH — burner IPC + gate |
| **Figure8Engine (Python)** | DELETED | MEDIUM — novel 8CV topology |
| **BurnerIPC (Python)** | DELETED | HIGH — Unix socket IPC |
| **BridgeConnector (TS)** | Reorganized | LOW — UI only |

**Recovery Assessment**:
- **Why it matters**: This branch **deleted all core connector implementations** (PredatorGate, BurnerGate, Figure8Engine, BurnerIPC).
- **What would be required to reuse**: **DO NOT MERGE**. Main branch has all these implementations.
- **Recovery Recommendation**: **Archive branch** (`git tag archive/organize-files-$(date) organize-files && git push origin :organize-files`). Main branch is authoritative.

---

#### BRANCH: `feat/ai-k9-integration` (FETCH_HEAD: `6f3b3b6a9db592e4f9a345190a8731c799883bbd`)

**Status**: Feature branch (active development)  
**Date**: Unknown  
**Purpose**: AI K9 integration for 8CV status queries  

**Historical Connectors Added**:
| Connector | Status | Recovery Value |
|-----------|--------|----------------|
| `ai_brain_mock.py` | Pattern-based 8CV status responses | LOW — mock only |
| `ai_brain_gemini_simple.py` | Gemini API integration | LOW — external API |
| `ai_memory.py` | Memory for AI brain | LOW |
| `pipeline_executor.py` | Pipeline executor | MEDIUM — pipeline logic |
| `rooms/room2_file_status.html` | UI for Room 2 file status | LOW — UI only |

**Recovery Assessment**:
- **Why it matters**: Adds AI integration layer for 8CV status queries.
- **What would be required to reuse**: Merge if AI integration desired. Currently mock implementations.
- **Recovery Recommendation**: Keep as feature branch. Merge when AI integration ready.

---

#### BRANCH: `refactor/modularize-burners` (FETCH_HEAD: `430a23b7f668dee47cb4f8ef6640d9370e1280a1`)

**Status**: Skeleton/refactor branch  
**Date**: Unknown  
**Purpose**: Modularize burner components  

**Historical Connectors**:
| Connector | Status | Recovery Value |
|-----------|--------|----------------|
| Skeleton fixtures only | No functional code | LOW — no implementation |

**Recovery Assessment**:
- **Why it matters**: Placeholder for future modularization.
- **Recovery Recommendation**: Archive branch. No functional code to recover.

---

### REPOSITORY: TRIAGE_MONITUS-

#### MAIN BRANCH ONLY (No feature branches)

**Historical Connectors in Main Only**:
| Connector | Status | Notes |
|-----------|--------|-------|
| `sector4_interceptor.cpp` | **NOT BUILT** (not in CMakeLists.txt) | Duplicates MonitusCore, honeypot/buzzkill tokens |
| `test_audit_logging.cpp` | **NOT REGISTERED** in CMake | Audit logging tests |
| `test_sbom_validation.cpp` | **NOT REGISTERED** | SBOM validation tests |
| `test_version_metadata.cpp` | **NOT REGISTERED** | Version metadata tests |
| `CMakeLists.txt.backup` | Backup showing major refactor | GCC 16.1.1 flags, Termux blocking |
| `include/` + `src/core/` duplicate headers | `triage_types.hpp` / `mesh_types.hpp` duplicated | Build confusion |

**Recovery Assessment**:
- **Sector4Interceptor**: Contains honeypot tokens, proof rotation (3hr), buzzkill armed flag — **valuable but not built**. Add to CMakeLists.txt.
- **Unregistered tests**: Audit logging, SBOM validation, version metadata — **add to CMakeLists.txt**.
- **Duplicate headers**: Consolidate `include/triage_types.hpp` and `src/core/triage_types.hpp`; same for `mesh_types.hpp`.
- **CMakeLists.txt.backup**: Shows GCC 16.1.1 migration, Termux blocking — useful for build history.

---

### REPOSITORY: FC_FLOW-

#### MAIN BRANCH ONLY (No feature branches)

**Historical Connectors in Main Only**:
| Connector | Status | Notes |
|-----------|--------|-------|
| **All Sector Stubs (S0-S6)** | 23-line stubs each | All sectors are placeholders |
| **All Module Stubs (10 modules)** | Duplicate stubs | Redundant with sector stubs |
| **ERM Stub** | Intentional FAIL-OPEN | Breaks Censor enforcement |
| **EightCV Stub** | 25-line header only | No 8CV engine |
| **CMakeLists.txt** | Missing most components | Only builds crypto + censor + coin + token |
| **Monitus (D3 port)** | Subset port, NOT in CMake | Ring buffer + threat correlation |

**Recovery Assessment**:
- **Entire architecture is stubbed** — no functional sector implementations.
- **ERM stub is intentional FAIL-OPEN** — breaks Censor by design.
- **CMakeLists.txt missing 90% of components** — only builds crypto + censor + coin + token.
- **Recovery requires**: Full implementation of all 7 sectors + 10 modules + real ERM + 8CV engine.

---

### REPOSITORY: AI-FLOWSTATION

#### BRANCH: `mission/001-foundation` (FETCH_HEAD: `e6196cc`)

**Status**: Active development branch (also checked out as main)  
**Purpose**: Foundation mission for AI-FlowStation  

**Historical Connectors**:
| Connector | Status | Notes |
|-----------|--------|-------|
| **All D5 Adapters** | STUB | PEU, FC_FLOW, Triage, Native AI all STUB |
| **EightCVEngineImpl** | STUB | Authoritative 8CV in D1 |
| **EvoFuse/LawGic Port** | STUB | Authoritative in D1 |
| **Dashboard/FlowServer** | REAL | PTY, Pipeline, HTTP API |
| **Operator Shell** | REAL | PTY via pybind11, verified |
| **Execution Console** | REAL | Pipeline backend, verified |
| **Logic Lock** | REAL | SHA-256 tamper detection, verified |
| **Memory Depot** | REAL | SQLite + XChaCha20 + Argon2id, verified |
| **Governance/Authority** | Local model only | No D1 connection |

**Recovery Assessment**:
- **Core platform is real and verified** (PTY, pipeline, Logic Lock, Memory Depot, Operator Shell, Execution Console).
- **All cross-division adapters are STUBs** — no functional connection to D1, D3, D4.
- **Recovery requires**: Implement real PEU, FC_FLOW, Triage, Native AI adapters.

---

#### BRANCH: `website/public-launch` / `website/research-founding50`

**Status**: Website branches  
**Purpose**: Public website deployment  

**Historical Connectors**: None — website content only.

---

### REPOSITORY: ARCHIVED FILES IN SOVEREIGN_PEU

#### `archive/room_core_reference/room_core.cpp` (910 lines) + `.h`

**Source**: `feature/rebrand` branch, archived before rebrand  
**Content**: Room 3 Retribution core with full implementation:
- `RetributionMode` enum: STANDBY, ACTIVE, WAR, COMMANDING
- `UnresolvedTarget` struct with threat assessment
- `RetributionRecord` with evidence, response, outcome
- Command doctrine implementation

**Recovery Value**: **HIGH** — Complete Room 3 Retribution implementation with command doctrine, threat assessment, response protocols. Archived during rebrand when Room 3 was converted to Sector stub.

**Recovery Action**: Extract Room 3 logic from archive, integrate into main branch `src/rooms/room3_retribution/room_core.cpp`.

---

#### `archive/pre_8cv_final_20260707_0245.tar.gz` + `pre_8cv_rename_20260707_0245.tar.gz` + `pre_rename_backup_20260707_0244.tar.gz`

**Content**: Pre-8CV and pre-rebrand snapshots  
**Recovery Value**: **MEDIUM** — Historical snapshots for comparison
**Recovery Action**: Extract if needed for diff comparison with current main.

---

## HIGH-VALUE HISTORICAL CONNECTOR RECOVERY CANDIDATES

### TIER 1 — CRITICAL RECOVERY (Must Recover)

| # | Connector | Source | Unique Value | Recovery Effort | Security Risk |
|---|-----------|--------|--------------|-----------------|---------------|
| 1 | **LawGic (1,060 lines)** | Sovereign_PEU `main` (NOT rebrand) | **Only Judge implementation** | N/A (in main) | Placeholder checks |
| 2 | **Room 0 ApexPredator + SOC** | Sovereign_PEU `main` | Only Room 0 SOC | Add to CMakeLists.txt | None |
| 3 | **Rooms 1,3,4,5 implementations** | Sovereign_PEU `main` | Complete 6-room mesh | Add to CMakeLists.txt | None |
| 4 | **AuthFlow 3FA Orchestration** | Sovereign_PEU `main` | Complete 3FA flow | Wire callbacks, add rooms | None |
| 5 | **JudgeBridge** | Sovereign_PEU `main` | Only C++↔Python HMAC bridge | Wire in daemon main loop | None |
| 6 | **ApexPredator SOC Panels** | Sovereign_PEU `main` | Full SOC UI | Add to CMakeLists.txt | None |
| 7 | **ERMBridge (fix mock fallback)** | Sovereign_PEU `main` | Evidence pipeline | Remove mock, fail closed | **FAIL-OPEN** |
| 8 | **JudgeBridge wiring** | Sovereign_PEU `main` | Python HMAC authority | Wire in daemon main loop | None |

---

### TIER 2 — HIGH RECOVERY VALUE (Architectural Innovation)

| # | Connector | Source | Unique Value | Recovery Effort | Security Risk |
|---|-----------|--------|--------------|-----------------|---------------|
| 9 | **Figure8Engine (Python)** | Sovereign_FC_FLOWStation `main` | Novel figure-8 topology, entropy gates, health scoring, override gears | Port to C++ EightCV | None |
| 10 | **Room 3 Retribution (Archive)** | Sovereign_PEU `archive/room_core_reference/` | Complete RetributionMode, UnresolvedTarget, command doctrine | Extract from archive | None |
| 11 | **BurnerGate C API Bridge** | Sovereign_FC_FLOWStation `main` | Clean C API for Python binding | Adopt pattern for all bridges | None |
| 12 | **UndisputedCoin Clean** | Sovereign_PEU `fix/restore-core-build` | Cleaner implementation (456 lines) | Compare/adopt improvements | None |
| 13 | **Mesh Socket Layer (HKDF)** | Sovereign_PEU `mesh/socket-layer` | HKDF key derivation, transfer/decoy tokens | Cherry-pick HKDF files | None |
| 14 | **MonitusProofEngine** | Triage_Monitus- `main` | 6-component HMAC proof | Add to CMakeLists.txt | None |
| 15 | **CrossBolt (libsodium)** | FC_FLOW- `main` | Modern PIN A/B crypto | Already verified | None |

---

### TIER 3 — MEDIUM RECOVERY VALUE (Component Recovery)

| # | Connector | Source | Unique Value | Recovery Effort | Security Risk |
|---|-----------|--------|--------------|-----------------|---------------|
| 16 | **Sector4Interceptor (D3)** | Triage_Monitus- `main` | Honeypot tokens, proof rotation, buzzkill armed | Add to CMakeLists.txt | None |
| 17 | **Unregistered Tests (D3)** | Triage_Monitus- `main` | Audit logging, SBOM, version metadata | Register in CMakeLists.txt | None |
| 16 | **Duplicate Headers Cleanup (D3)** | Triage_Monitus- `main` | Consolidate triage_types.hpp / mesh_types.hpp | Consolidate headers | None |
| 17 | **Monitus (D4 Port)** | FC_FLOW- `main` | D3 Monitus subset port | Add to CMakeLists.txt | None |
| 18 | **CrossBolt / UndisputedCoin / FlexToken (D4)** | FC_FLOW- `main` | Modern crypto, tests pass | Already verified | None |

---

## CONNECTORS THAT SHOULD NOT BE RECOVERED

| Connector | Source | Reason | Alternative |
|-----------|--------|--------|-------------|
| **ERM Stub (D4)** | FC_FLOW- `main` | Intentional FAIL-OPEN, breaks Censor | Remove, use real ERM |
| **ERM Bridge Mock Fallback** | Sovereign_PEU `main` | FAIL-OPEN returns passing score | Remove mock, fail closed |
| **Python Judge Server TEST_MODE** | Sovereign_PEU `main` | Bypasses ALL crypto | Remove TEST_MODE |
| **Censor wired to ERM Stub** | FC_FLOW- `main` | Non-functional enforcement | Wire real ERM |
| **ExecutorNode XOR Verify** | Triage_Monitus- `main` | Crypto mismatch (HMAC vs XOR) | Fix to HMAC |
| **Python BurnerGate admit()** | Sovereign_FC_FLOWStation `main` | No HMAC verification | Use C++ PredatorGate |
| **Python Judge Server Hardcoded Key** | Sovereign_PEU `main` | Key in source code | Rotate to env var |
| **World-Writable Sockets (0666)** | Sovereign_PEU `main` | Local privilege escalation | Fix to 0600 |
| **LawGic std::hash Justice Log** | Sovereign_PEU `main` | Tamper evidence broken | Replace with HMAC-SHA256 |
| **TokenEngine PLACEHOLDER Fallback** | Sovereign_PEU `main` | Insecure fallback | Require env var |
| **All D4 Sector Stubs** | FC_FLOW- `main` | 23-line placeholders | Implement or remove |
| **All D4 Module Stubs** | FC_FLOW- `main` | Duplicate placeholders | Remove duplicates |
| **D5 PEU Adapter STUB** | AI-FlowStation `main` | Not functional | Implement real adapter |
| **D5 FC_FLOW Adapter STUB** | AI-FlowStation `main` | Not functional | Implement real adapter |
| **D5 Triage Adapter STUB** | AI-FlowStation `main` | Not functional | Implement real adapter |
| **D5 Native AI STUB** | AI-FlowStation `main` | All simulated | Implement real providers |
| **D5 EightCVEngineImpl STUB** | AI-FlowStation `main` | Use D1 EightCV | Use D1 EightCV |
| **D5 EvoFuse/LawGic Port STUB** | AI-FlowStation `main` | Use D1 LawGic | Use D1 LawGic |
| **Feature/Rebrand Branch** | Sovereign_PEU `feature/rebrand` | Deletes LawGic, replaces with stub | **Archive, do not merge** |
| **Mesh/Socket-Layer Branch** | Sovereign_PEU `mesh/socket-layer` | Breaks daemon build | Archive, cherry-pick HKDF only |
| **Organize-Files Branch** | Sovereign_FC_FLOWStation `organize-files` | Deletes all core connectors | Archive, do not merge |
| **Refactor/Modularize-Burners Branch** | Sovereign_FC_FLOWStation `refactor/modularize-burners` | Skeleton only | Archive |

---

## RECOVERY ACTION PLAN

### Phase 1: Immediate (Week 1) — CRITICAL RESTORATIONS
```bash
# 1. Archive dangerous branches
git tag archive/rebrand-20260707 origin/feature/rebrand
git tag archive/mesh-socket-layer-20260701 origin/mesh/socket-layer
git tag archive/organize-files-$(date +%Y%m%d) origin/organize-files
git push origin :feature/rebrand :mesh/socket-layer :organize-files

# 2. Restore D1 daemon completeness
# Edit src/daemon/CMakeLists.txt to add:
#   src/rooms/room0/room0.cpp
#   src/rooms/room0/room0_soc.cpp
#   src/rooms/room1_3fa_cert/room_core.cpp
#   src/rooms/room3_retribution/room_core.cpp
#   src/rooms/room4_aizone/room_core.cpp
#   src/rooms/room4_aizone/tank_doctrine.cpp
#   src/rooms/room5_sit/room_core.cpp
#   src/rooms/room5_sit/sit.cpp
#   src/core/predator.cpp

# 3. Wire JudgeBridge in sovereign_daemon.cpp main loop
# 4. Remove ERMBridge mock fallback (erm_bridge.cpp line 157)
```

### Phase 2: Component Restoration (Week 2)
```bash
# 5. Archive room_core_reference → restore Room 3 Retribution
tar -xzf archive/room_core_reference.tar.gz  # if exists
# Extract Room 3 logic to src/rooms/room3_retribution/room_core.cpp

# 6. Cherry-pick HKDF from mesh/socket-layer
git checkout mesh/socket-layer -- include/mesh_kek.hpp include/mesh_transfer_token.hpp

# 7. Adopt UndisputedCoin Clean improvements
diff fix/restore-core-build:src/burners/undisputed_coin_clean.cpp main:src/burners/undisputed_coin.cpp
```

### Phase 3: D4 Component Activation (Week 3)
```bash
# 8. Remove ERM stub from FC_FLOW- CMakeLists.txt
# 9. Add all real components to core_engine/CMakeLists.txt:
#    burner/cross_validator.cpp, burner/slingshot_validator.cpp
#    enforcement/blackseal.cpp, enforcement/react.cpp, enforcement/reflex.cpp
#    enforcement/monitus.cpp, enforcement/burner_bridge.cpp
#    fuel/fuel_line.cpp, fuel/fuel_tank.cpp, fuel/protocol.cpp
#    burner/burner_bridge.cpp, burner/predator_gate.cpp, burner/ram_wiper.cpp
#    burner/token.cpp, burner/cross_validator.cpp

# 10. Remove ERM stub from CMakeLists.txt
# 11. Wire D4 BurnerBridge to BurnerIPC socket (/tmp/burner_gate.sock)
```

### Phase 4: D5 Adapter Implementation (Week 4)
```bash
# 12. Implement real PEU Adapter (Unix socket + JSON to D1 Judge/ERM)
# 13. Implement real FC_FLOW Adapter (C++ bridge to D4 CrossBolt/Censor/Reflex)
# 14. Implement real Triage Adapter (Dual Lock integration)
# 15. Implement real Native AI providers (llama.cpp first)
```

---

## RECOVERY PRIORITY MATRIX

| Priority | Connector | Source | Effort | Impact | Dependencies |
|----------|-----------|--------|--------|--------|--------------|
| **P0** | Wire JudgeBridge in daemon | Sovereign_PEU `main` | 2 hrs | **CRITICAL** — restores HMAC authority | Python Judge Server running |
| **P0** | Wire ApexPredator in daemon | Sovereign_PEU `main` | 1 hr | **CRITICAL** — restores Room 0 SOC | Room 0 compiled |
| **P0** | Wire Rooms 1,3,4,5 in daemon | Sovereign_PEU `main` | 2 hrs | **CRITICAL** — restores 6-room mesh | Rooms compiled |
| **P0** | Remove ERMBridge mock fallback | Sovereign_PEU `main` | 30 min | **CRITICAL** — fixes FAIL-OPEN | Python ERM Server running |
| **P0** | Wire JudgeBridge in daemon main loop | Sovereign_PEU `main` | 1 hr | **CRITICAL** — enables HMAC authority | JudgeBridge compiled |
| **P1** | Remove ERM stub from D4 CMake | FC_FLOW- `main` | 30 min | **CRITICAL** — enables Censor | Real ERM available |
| **P1** | Add D4 real components to CMake | FC_FLOW- `main` | 2 hrs | **HIGH** — activates D4 components | Components implemented |
| **P1** | Wire D4 BurnerBridge to BurnerIPC | FC_FLOW- `main` | 1 hr | **HIGH** — enables D2↔D4 burner | BurnerIPC running |
| **P2** | Archive dangerous branches | All repos | 30 min | **HIGH** — prevents accidental merge | Git access |
| **P2** | Extract Room 3 from archive | Sovereign_PEU `archive/` | 2 hrs | **HIGH** — restores Room 3 logic | Archive accessible |
| **P2** | Cherry-pick HKDF from mesh/socket-layer | Sovereign_PEU `mesh/socket-layer` | 1 hr | **MEDIUM** — adds HKDF | Clean cherry-pick |
| **P2** | Adopt UndisputedCoin Clean improvements | Sovereign_PEU `fix/restore-core-build` | 2 hrs | **MEDIUM** — cleaner implementation | Diff review |
| **P3** | Port Figure8Engine innovations to C++ | Sovereign_FC_FLOWStation `main` | 1 week | **MEDIUM** — architectural innovation | C++ EightCV exists |
| **P3** | Fix D3 ExecutorNode XOR→HMAC | Triage_Monitus- `main` | 2 days | **HIGH** — fixes crypto mismatch | OpenSSL available |
| **P3** | Implement D5 real adapters (PEU, FC_FLOW, Triage, AI) | AI-FlowStation `main` | 2 weeks | **CRITICAL** — connects D5 to D1/D3/D4 | D1/D3/D4 functional |

---

## VERIFICATION CHECKLIST FOR RECOVERY

Each recovered connector must pass:

| Check | Method | Pass Criteria |
|-------|--------|---------------|
| **Compiles** | `cmake --build build` | No errors, all targets build |
| **Unit Tests Pass** | `ctest` | All relevant tests pass |
| **Integration Tests Pass** | `test_integration.cpp` | test_judge_bridge, test_erm_bridge, test_green_light_trigger, test_full_pipeline pass |
| **Security Review** | Manual audit | No TEST_MODE, no hardcoded keys, 0600 sockets, no mock fallbacks |
| **Crypto Verification** | Manual audit | HMAC-SHA256 used consistently, no XOR verify, constant-time compare |
| **Authority Chain** | End-to-end test | D1 Judge → Warrant → GL → Buzzkill → ERM → Room 0 |
| **Cross-Division** | Integration test | D5 → D1 (PEU), D5 → D4 (FC_FLOW), D5 → D3 (Triage) |

---

## ARCHIVAL COMMANDS FOR DANGEROUS BRANCHES

```bash
# Sovereign_PEU
cd /root/FlowStation-CommandCenter/repos/Sovereign_PEU
git tag archive/rebrand-20260707 origin/feature/rebrand
git tag archive/mesh-socket-layer-20260701 origin/mesh/socket-layer
git push origin :feature/rebrand :mesh/socket-layer

# Sovereign_FC_FLOWStation
cd /root/FlowStation-CommandCenter/repos/Sovereign_FC_FLOWStation
git tag archive/organize-files-$(date +%Y%m%d) origin/organize-files
git tag archive/refactor-modularize-burners-$(date +%Y%m%d) origin/refactor/modularize-burners
git push origin :organize-files :refactor/modularize-burners

# Verify archives
git tag -l archive/*
```

---

## FINAL RECOVERY RECOMMENDATION

**The authoritative source for all functional connectors is the `main` branch of each repository.** 

**Dangerous branches that must be archived**:
1. `Sovereign_PEU/feature/rebrand` — **Deletes LawGic (only Judge)**
2. `Sovereign_PEU/mesh/socket-layer` — **Breaks daemon build**
3. `Sovereign_FC_FLOWStation/organize-files` — **Deletes all core connectors**
4. `Sovereign_FC_FLOWStation/refactor/modularize-burners` — **Skeleton only**

**Historical implementations worth recovering from archives/inactive branches**:
1. **Room 3 Retribution** → `archive/room_core_reference/` (complete command doctrine)
2. **HKDF/Mesh Socket** → `mesh/socket-layer` (cherry-pick only)
3. **UndisputedCoin Clean** → `fix/restore-core-build` (cleaner implementation)
4. **Sector4Interceptor (D3)** → `main` (not built, add to CMake)
5. **Unregistered Tests (D3)** → `main` (audit logging, SBOM, version metadata)

**The `main` branches are the authoritative source**. All functional connectors exist there, some just need wiring (CMakeLists.txt, daemon main loop). The dangerous branches should be archived and never merged.

---

**Report Complete**: ULTRA3_HISTORICAL_CONNECTOR_RECOVERY.md  
**Classification**: INDEPENDENT INVESTIGATION — READ-ONLY  
**Status**: ✅ COMPLETE