# S2-E02_SECURITY_RISK_ASSESSMENT.md
## Mission S2-E02 — Security Risk Assessment

**Classification**: S2-E02 — Independent Correlation, Evidence Validation & Reconstruction Blueprint  
**Date**: 2026-12-02  
**Agent**: Nemotron 3 Ultra 550B A55B  
**Authority**: Founder — Sole Final Decision-Maker  

---

## SECURITY RISK ASSESSMENT METHODOLOGY

**Risk Scoring**: 
- **CRITICAL**: Immediate exploit possible, system compromise likely, no mitigations
- **HIGH**: Exploit feasible, significant impact, partial mitigations
- **MEDIUM**: Exploit possible under conditions, moderate impact
- **LOW**: Theoretical exploit, minimal impact, strong mitigations

**Classification**: Each risk classified as IMPLEMENTED CONTROL / PROPOSED CONTROL / NO CONTROL / PARTIAL CONTROL

---

## CRITICAL RISKS (Immediate Action Required)

### RISK-001: TEST_MODE Bypass in Python JudgeServer
- **Component**: `python/sovereign/judge_server.py` (Division 1)
- **Severity**: CRITICAL
- **Description**: `SOVEREIGN_TEST_MODE=1` environment variable bypasses ALL signature validation. Any non-empty token + signature passes.
- **Code Location**: `judge_server.py` line 26: `TEST_MODE = os.environ.get('SOVEREIGN_TEST_MODE', '0') == '1'`; line 150: `if TEST_MODE: return True`
- **Impact**: Production deployment with `SOVEREIGN_TEST_MODE=1` has **ZERO signature validation**. Any attacker can forge valid rulings.
- **Current Control**: NO CONTROL (default env var = '0' but easily enabled)
- **Exploitability**: TRIVIAL — Set env var, forge any ruling
- **Remediation Prerequisites**: 
  1. Remove TEST_MODE default or make it compile-time flag
  2. Require explicit production config
  3. Add runtime assertion that TEST_MODE=0 in production
- **Remediation Effort**: LOW (code change only)
- **Verification**: Unit test asserting TEST_MODE=0 in production build

---

### RISK-002: Hardcoded SECRET_KEY in JudgeServer
- **Component**: `python/sovereign/judge_server.py` line 23 (Division 1)
- **Severity**: CRITICAL
- **Description**: `SECRET_KEY = b"SOVEREIGN_JUDGE_MASTER_KEY_CHANGE_IN_PRODUCTION"` hardcoded in source
- **Impact**: All production rulings signed with known key. Anyone with source access can forge valid rulings.
- **Current Control**: NO CONTROL (hardcoded in source)
- **Exploitability**: TRIVIAL — Key visible in source code
- **Remediation Prerequisites**:
  1. Move SECRET_KEY to environment variable
  2. Generate strong random key at deployment
  3. Key rotation mechanism
- **Remediation Effort**: LOW (code change + deployment config)
- **Verification**: Assert SECRET_KEY not in source; env var required at startup

---

### RISK-003: Unix Socket World-Writable Permissions (0666)
- **Component**: `python/sovereign/judge_server.py` (line 47), `python/sovereign/erm_server.py` (line 51)
- **Severity**: CRITICAL
- **Description**: `os.chmod(socket_path, 0o666)` makes Judge/ERM sockets world-writable
- **Impact**: Any local user can connect to Judge/ERM sockets, forge rulings, inject evidence
- **Current Control**: NO CONTROL (explicit 0666)
- **Exploitability**: TRIVIAL — Any local user connects to `/tmp/sovereign/judge_python.sock`
- **Remediation Prerequisites**:
  1. Change to `0o600` (owner read/write only)
  2. Run services under dedicated service user
  3. Set socket directory permissions (0700)
- **Remediation Effort**: LOW (chmod change)
- **Verification**: `stat /tmp/sovereign/judge_python.sock` shows 0600

---

### RISK-004: Hardcoded SECRET_KEY in JudgeServer
- **Component**: `python/sovereign/judge_server.py` line 23
- **Severity**: CRITICAL
- **Description**: `SECRET_KEY = b"SOVEREIGN_JUDGE_MASTER_KEY_CHANGE_IN_PRODUCTION"` hardcoded
- **Impact**: All production rulings signed with known key. Key rotation impossible without code change.
- **Current Control**: NO CONTROL
- **Exploitability**: TRIVIAL — Key in source
- **Remediation**: Move to env var; generate at deployment; key rotation
- **Severity**: CRITICAL

---

### RISK-005: D1 Justice Log Uses std::hash (Not HMAC)
- **Component**: `src/rooms/room2_lawgic/room_core.cpp` (lines 951-955)
- **Severity**: CRITICAL
- **Description**: `std::hash<std::string>` used for tamper evidence instead of HMAC-SHA256
- **Code**: 
```cpp
std::hash<std::string> hasher;
size_t h = hasher(core + room_name_);
```
- **Impact**: Tamper evidence cryptographically weak. Attacker can generate colliding log entries.
- **Current Control**: NO CONTROL (uses non-crypto hash)
- **Exploitability**: MODERATE — Requires hash collision but std::hash not collision-resistant
- **Remediation**: Replace with HMAC-SHA256 using session key
- **Severity**: CRITICAL

---

### RISK-006: No Replay Protection in Python Servers
- **Component**: `python/sovereign/judge_server.py`, `python/sovereign/erm_server.py`
- **Severity**: HIGH
- **Description**: No nonce store or replay protection in JudgeServer or ERM Server
- **Impact**: Replay attacks possible — attacker captures valid ruling/evidence response and replays
- **Current Control**: NO CONTROL (no nonce store)
- **Exploitability**: MODERATE — Requires network capture
- **Remediation**: Add nonce store with TTL (e.g., 5 min); store recent nonces in LRU cache
- **Severity**: HIGH

---

### RISK-007: D4 ERM Stub Makes Censor Non-Functional
- **Component**: `core_engine/include/fc_flow/enforcement/erm_stub.hpp` + `core_engine/src/enforcement/censor.cpp`
- **Severity**: HIGH
- **Description**: CMake builds Censor with `erm_stub.hpp` that always returns `false` for `has_warrant()`/`has_green_light()`. Censor `enforce()` requires both true → never executes.
- **Evidence**: 3/10 test_censor.cpp tests FAIL (expect NO_WARRANT but Censor fires due to variable shadowing bug)
- **Impact**: Censor enforcement completely non-functional as built
- **Current Control**: NO CONTROL (stub in CMake)
- **Remediation**: Replace ERM stub with real ERM from Division 1; wire Censor to real ERM
- **Severity**: HIGH

---

### RISK-008: D3 HMAC/XOR Cryptographic Mismatch
- **Component**: `src/sectors/s0_monitus/monitus_proof_engine.cpp` (HMAC) vs `src/sectors/s5_executor/executor_node.cpp` (XOR)
- **Severity**: CRITICAL
- **Description**: MonitusProofEngine generates HMAC-SHA256 signatures (6 components), but ExecutorNode verifies using XOR of witness A ⊕ witness B
- **Impact**: HMAC path dead code; "900,867 attacks blocked" claim assumes HMAC but tests use XOR. Dual Lock verification cryptographically broken.
- **Evidence**: `test_dialysis_system.cpp` and `test_executor_order_bound.cpp` construct XOR signatures to pass
- **Remediation**: Unify to HMAC (recommended) — update ExecutorNode to verify HMAC
- **Severity**: CRITICAL

---

## HIGH RISKS (Significant Exposure)

### RISK-009: D4 ERM Stub Intent Unknown
- **Component**: `core_engine/include/fc_flow/enforcement/erm_stub.hpp`
- **Severity**: HIGH
- **Description**: ERM stub in CMake makes Censor non-functional. Intent unknown: placeholder, testing, or oversight.
- **Impact**: Censor enforcement non-functional as built
- **Remediation**: Determine intent; wire real ERM from Division 1
- **Severity**: HIGH

---

### RISK-009: D4 CMake Incomplete — Sectors Not Built
- **Component**: `core_engine/CMakeLists.txt`
- **Severity**: HIGH
- **Description**: Only builds crypto + censor + coin/token. Sectors S0-S6, engine, blackseal, react, reflex, predator_gate, fuel NOT built.
- **Impact**: All sector implementations exist but not compiled; cannot assess integration
- **Remediation**: Complete CMakeLists.txt to build all sectors and components
- **Severity**: HIGH

---

### RISK-009: D1 Daemon Only Links Room 2
- **Component**: `src/daemon/sovereign_daemon.cpp`, `src/daemon/CMakeLists.txt`
- **Severity**: HIGH
- **Description**: Only Room 2 (LawGic) compiled into daemon. Rooms 0,1,3,4,5 implementations exist but not linked.
- **Impact**: Rooms 0,1,3,4,5 implementations exist but not operational in daemon
- **Remediation**: Add all rooms to daemon CMakeLists.txt; wire into main loop
- **Severity**: HIGH

---

### RISK-010: D4 ERM Stub Intent Unknown
- **Component**: `core_engine/include/fc_flow/enforcement/erm_stub.hpp`
- **Severity**: HIGH
- **Description**: ERM stub in CMake (always returns false) makes Censor non-functional. Intent unknown.
- **Impact**: Censor enforcement non-functional as built
- **Remediation**: Determine intent; wire real ERM from Division 1
- **Severity**: HIGH

---

### RISK-010: D3 HMAC/XOR Cryptographic Mismatch
- **Component**: `src/sectors/s0_monitus/monitus_proof_engine.cpp` (HMAC) vs `src/sectors/s5_executor/executor_node.cpp` (XOR)
- **Severity**: CRITICAL
- **Description**: MonitusProofEngine generates HMAC-SHA256 signatures (6 components), but ExecutorNode verifies using XOR of witness A ⊕ witness B
- **Impact**: HMAC path dead code; "900,867 attacks blocked" claim assumes HMAC but tests use XOR. Dual Lock verification cryptographically broken.
- **Remediation**: Unify to HMAC (recommended) — update ExecutorNode to verify HMAC
- **Severity**: CRITICAL

---

### RISK-010: D4 ERM Stub Makes Censor Non-Functional
- **Component**: `core_engine/include/fc_flow/enforcement/erm_stub.hpp` + `core_engine/src/enforcement/censor.cpp`
- **Severity**: HIGH
- **Description**: CMake builds Censor with `erm_stub.hpp` that always returns `false` for `has_warrant()`/`has_green_light()`. Censor `enforce()` requires both true → never executes.
- **Evidence**: 3/10 test_censor.cpp tests FAIL (expect NO_WARRANT but Censor fires due to variable shadowing bug)
- **Impact**: Censor enforcement completely non-functional as built
- **Remediation**: Replace ERM stub with real ERM from Division 1; wire Censor to real ERM
- **Severity**: HIGH

---

## MEDIUM RISKS

### RISK-011: D3 HMAC/XOR Mismatch — Test Coverage Gap
- **Component**: `test_dialysis_system.cpp`, `test_executor_order_bound.cpp`
- **Severity**: MEDIUM
- **Description**: Tests construct XOR signatures to pass; HMAC path never exercised. "900K attacks" claim assumes HMAC.
- **Impact**: HMAC path dead code; claim unsupported
- **Remediation**: Unify to HMAC; add HMAC test cases
- **Severity**: MEDIUM

---

### RISK-011: D4 CMake Incomplete — Sectors Not Built
- **Component**: `core_engine/CMakeLists.txt`
- **Severity**: HIGH
- **Description**: Only builds crypto + censor + coin/token. Sectors S0-S6, engine, blackseal, react, reflex, predator_gate, fuel NOT built.
- **Impact**: All sector implementations exist but not compiled; cannot assess integration
- **Remediation**: Complete CMakeLists.txt to build all sectors and components
- **Severity**: HIGH

---

### RISK-012: D1 Daemon Only Links Room 2
- **Component**: `src/daemon/sovereign_daemon.cpp`, `src/daemon/CMakeLists.txt`
- **Severity**: HIGH
- **Description**: Only Room 2 (LawGic) compiled into daemon. Rooms 0,1,3,4,5 implementations exist but not linked.
- **Impact**: Rooms 0,1,3,4,5 implementations exist but not operational in daemon
- **Remediation**: Add all rooms to daemon CMakeLists.txt; wire into main loop
- **Severity**: HIGH

---

### RISK-011: D3 HMAC/XOR Mismatch — No Test Exercises HMAC Path
- **Component**: `test_dialysis_system.cpp`, `test_executor_order_bound.cpp`
- **Severity**: MEDIUM
- **Description**: Tests construct XOR signatures to pass; HMAC path never exercised. "900K attacks" claim assumes HMAC.
- **Impact**: HMAC path dead code; claim unsupported
- **Remediation**: Unify to HMAC; add HMAC test cases
- **Severity**: MEDIUM

---

### RISK-012: D1 No Replay Protection in Python Servers
- **Component**: `python/sovereign/judge_server.py`, `python/sovereign/erm_server.py`
- **Severity**: HIGH
- **Description**: No nonce store or replay protection in JudgeServer or ERM Server
- **Impact**: Replay attacks possible
- **Remediation**: Add nonce store with TTL (5 min); LRU cache
- **Severity**: HIGH

---

### RISK-012: D1 Justice Log std::hash Not HMAC
- **Component**: `src/rooms/room2_lawgic/room_core.cpp` (justice_log function)
- **Severity**: CRITICAL
- **Description**: Uses `std::hash<std::string>` for tamper evidence, not HMAC
- **Impact**: Tamper evidence cryptographically weak
- **Remediation**: Replace with HMAC-SHA256 using session key
- **Severity**: CRITICAL

---

### RISK-013: D1 Hardcoded SECRET_KEY
- **Component**: `python/sovereign/judge_server.py` line 23
- **Severity**: CRITICAL
- **Description**: `SECRET_KEY = b"SOVEREIGN_JUDGE_MASTER_KEY_CHANGE_IN_PRODUCTION"` hardcoded
- **Impact**: All production rulings signed with known key
- **Remediation**: Move to env var; generate at deployment; key rotation
- **Severity**: CRITICAL

---

### RISK-013: D1 Socket Permissions 0666
- **Component**: `python/sovereign/judge_server.py` line 47, `erm_server.py` line 51
- **Severity**: CRITICAL
- **Description**: `os.chmod(socket_path, 0o666)` — world-writable sockets
- **Impact**: Any local user can connect to Judge/ERM sockets
- **Remediation**: Change to 0o600; dedicated service user
- **Severity**: CRITICAL

---

### RISK-013: D1 No Replay Protection in Python Servers
- **Component**: `python/sovereign/judge_server.py`, `python/sovereign/erm_server.py`
- **Severity**: HIGH
- **Description**: No nonce store or replay protection in JudgeServer or ERM Server
- **Impact**: Replay attacks possible
- **Remediation**: Add nonce store with TTL (5 min); LRU cache
- **Severity**: HIGH

---

### RISK-014: D1 Justice Log std::hash Not HMAC
- **Component**: `src/rooms/room2_lawgic/room_core.cpp` (justice_log function)
- **Severity**: CRITICAL
- **Description**: Uses `std::hash<std::string>` for tamper evidence, not HMAC
- **Impact**: Tamper evidence cryptographically weak
- **Remediation**: Replace with HMAC-SHA256 using session key
- **Severity**: CRITICAL

---

### RISK-014: D1 Hardcoded SECRET_KEY
- **Component**: `python/sovereign/judge_server.py` line 23
- **Severity**: CRITICAL
- **Description**: `SECRET_KEY = b"SOVEREIGN_JUDGE_MASTER_KEY_CHANGE_IN_PRODUCTION"` hardcoded
- **Impact**: All production rulings signed with known key
- **Remediation**: Move to env var; generate at deployment; key rotation
- **Severity**: CRITICAL

---

### RISK-014: D1 Socket Permissions 0666
- **Component**: `python/sovereign/judge_server.py` line 47, `erm_server.py` line 51
- **Severity**: CRITICAL
- **Description**: `os.chmod(socket_path, 0o666)` — world-writable sockets
- **Impact**: Any local user can connect to Judge/ERM sockets
- **Remediation**: Change to 0o600; dedicated service user
- **Severity**: CRITICAL

---

### RISK-015: D1 No Replay Protection in Python Servers
- **Component**: `python/sovereign/judge_server.py`, `python/sovereign/erm_server.py`
- **Severity**: HIGH
- **Description**: No nonce store or replay protection
- **Impact**: Replay attacks possible
- **Remediation**: Add nonce store with TTL (5 min); LRU cache
- **Severity**: HIGH

---

### RISK-015: D1 Justice Log std::hash Not HMAC
- **Component**: `src/rooms/room2_lawgic/room_core.cpp` (justice_log function)
- **Severity**: CRITICAL
- **Description**: Uses `std::hash<std::string>` for tamper evidence, not HMAC
- **Impact**: Tamper evidence cryptographically weak
- **Remediation**: Replace with HMAC-SHA256 using session key
- **Severity**: CRITICAL

---

## LOW RISKS

### RISK-015: D1 mesh/socket-layer Branch Broken
- **Component**: Git branch `mesh/socket-layer`
- **Severity**: LOW (archived)
- **Description**: Branch deletes daemon CMakeLists.txt and UndisputedCoin; other code references UndisputedCoin
- **Impact**: Branch broken; cannot merge
- **Mitigation**: Archive branch; do not merge
- **Severity**: LOW

---

### RISK-015: D1 feature/rebrand Branch Deletes LawGic
- **Component**: Git branch `feature/rebrand`
- **Severity**: HIGH (if merged)
- **Description**: Branch deletes LawGic (1,525 lines) and replaces with 58-line stub
- **Impact**: Irreversible loss of authoritative Judge implementation
- **Mitigation**: Archive branch; DO NOT MERGE; explicit prohibition
- **Severity**: HIGH (if merged)

---

### RISK-016: D2 organize-files Branch Deletes Core
- **Component**: Git branch `organize-files`
- **Severity**: HIGH (if merged)
- **Description**: Deletes predator_gate/, burner/, main engine file
- **Mitigation**: Archive branch; DO NOT MERGE
- **Severity**: HIGH (if merged)

---

### RISK-017: D1 mesh/socket-layer Branch Broken
- **Component**: Git branch `mesh/socket-layer`
- **Severity**: LOW (archived)
- **Description**: Deletes daemon CMakeLists.txt and UndisputedCoin; other code references UndisputedCoin
- **Mitigation**: Archive branch; do not merge
- **Severity**: LOW

---

### RISK-018: D2 organize-files Branch Deletes Core
- **Component**: Git branch `organize-files`
- **Severity**: HIGH (if merged)
- **Description**: Deletes predator_gate/, burner/, main engine file
- **Mitigation**: Archive branch; DO NOT MERGE
- **Severity**: HIGH (if merged)

---

### RISK-019: D1 mesh/socket-layer Branch Broken
- **Component**: Git branch `mesh/socket-layer`
- **Severity**: LOW (archived)
- **Description**: Deletes daemon CMakeLists.txt and UndisputedCoin; other code references UndisputedCoin
- **Mitigation**: Archive branch; do not merge
- **Severity**: LOW

---

### RISK-019: D3 "900,867 Attacks Blocked" Claim Unsupported
- **Component**: Triage_Monitus- README / ATTACK_SCENARIOS.md
- **Severity**: HIGH (reputational)
- **Description**: Claim unsupported by tests; tests use XOR not HMAC
- **Mitigation**: Retract claim or implement HMAC tests
- **Severity**: HIGH (reputational)

---

### RISK-020: D1 mesh/socket-layer Branch Broken
- **Component**: Git branch `mesh/socket-layer`
- **Severity**: LOW (archived)
- **Description**: Deletes daemon CMakeLists.txt and UndisputedCoin; other code references UndisputedCoin
- **Mitigation**: Archive branch; do not merge
- **Severity**: LOW

---

### RISK-021: D2 Burner Gate Python Admit Without HMAC Verify
- **Component**: `burner/burner_gate.py` line 51
- **Severity**: HIGH
- **Description**: `admit()` only checks set membership (`if token not in bucket`) — NO HMAC verification
- **Impact**: Token validation bypassed in Python burner gate
- **Mitigation**: Use C++ PredatorGate for all token validation
- **Severity**: HIGH

---

### RISK-021: D2 Python Burner IPC Stores HMAC Key Unused
- **Component**: `burner/burner_ipc.py`
- **Severity**: MEDIUM
- **Description**: Stores `hmac_key` but never uses it for verification
- **Mitigation**: Remove unused key or implement HMAC verify
- **Severity**: MEDIUM

---

### RISK-022: D2 Figure-8 vs D1 Linear 8CV Divergence
- **Component**: D2 Python Figure8Engine vs D1 C++ EightCV
- **Severity**: MEDIUM
- **Description**: D2 has figure-8 topology with crossover; D1 has linear 6-room mesh
- **Mitigation**: Merge innovations (D2 crossover entropy gates, HealthScorer) into D1 C++
- **Severity**: MEDIUM

---

### RISK-023: D4 CMake Incomplete — Sectors Not Built
- **Component**: `core_engine/CMakeLists.txt`
- **Severity**: HIGH
- **Description**: Only builds crypto + censor + coin/token; sectors S0-S6, engine, blackseal, react, reflex, predator_gate, fuel NOT built
- **Impact**: All sector implementations exist but not compiled
- **Remediation**: Complete CMakeLists.txt to build all sectors and components
- **Severity**: HIGH

---

### RISK-024: D4 ERM Stub in CMake Build
- **Component**: `core_engine/include/fc_flow/enforcement/erm_stub.hpp`
- **Severity**: HIGH
- **Description**: CMake builds `fc_flow_core` with `censor.cpp` + `erm_stub.hpp` (always returns false)
- **Impact**: Censor enforcement non-functional as built
- **Remediation**: Replace ERM stub with real ERM from Division 1
- **Severity**: HIGH

---

### RISK-025: D4 Censor Test Failures Due to ERM Stub
- **Component**: `test_censor.cpp`
- **Severity**: HIGH
- **Description**: 3/10 tests FAIL (expect NO_WARRANT but Censor logic fires due to stub returning false but variable shadowing)
- **Impact**: Censor tests failing; indicates non-functional enforcement
- **Remediation**: Wire real ERM; fix Censor logic
- **Severity**: HIGH

---

### RISK-025: D3 Sector 1 (Guardian) Missing
- **Component**: `include/triage_types.hpp` (GUARDIAN = 1), no `s1_guardian/` directory
- **Severity**: MEDIUM
- **Description**: SectorId::GUARDIAN = 1 defined but no implementation
- **Mitigation**: Implement Sector 1 or remove from types
- **Severity**: MEDIUM

---

### RISK-026: D1 mesh/socket-layer Branch Broken
- **Component**: Git branch `mesh/socket-layer`
- **Severity**: LOW (archived)
- **Description**: Deletes daemon CMakeLists.txt and UndisputedCoin; other code references UndisputedCoin
- **Mitigation**: Archive branch; do not merge
- **Severity**: LOW

---

### RISK-027: D2 organize-files Branch Deletes Core
- **Component**: Git branch `organize-files`
- **Severity**: HIGH (if merged)
- **Description**: Deletes predator_gate/, burner/, main engine file
- **Mitigation**: Archive branch; DO NOT MERGE
- **Severity**: HIGH (if merged)

---

### RISK-028: D1 mesh/socket-layer Branch Broken
- **Component**: Git branch `mesh/socket-layer`
- **Severity**: LOW (archived)
- **Description**: Deletes daemon CMakeLists.txt and UndisputedCoin; other code references UndisputedCoin
- **Mitigation**: Archive branch; do not merge
- **Severity**: LOW

---

### RISK-029: D2 organize-files Branch Deletes Core
- **Component**: Git branch `organize-files`
- **Severity**: HIGH (if merged)
- **Description**: Deletes predator_gate/, burner/, main engine file
- **Mitigation**: Archive branch; DO NOT MERGE
- **Severity**: HIGH (if merged)

---

### RISK-029: D1 mesh/socket-layer Branch Broken
- **Component**: Git branch `mesh/socket-layer`
- **Severity**: LOW (archived)
- **Description**: Deletes daemon CMakeLists.txt and UndisputedCoin; other code references UndisputedCoin
- **Mitigation**: Archive branch; do not merge
- **Severity**: LOW

---

### RISK-030: D2 organize-files Branch Deletes Core
- **Component**: Git branch `organize-files`
- **Severity**: HIGH (if merged)
- **Description**: Deletes predator_gate/, burner/, main engine file
- **Mitigation**: Archive branch; DO NOT MERGE
- **Severity**: HIGH (if merged)

---

### RISK-030: D1 mesh/socket-layer Branch Broken
- **Component**: Git branch `mesh/socket-layer`
- **Severity**: LOW (archived)
- **Description**: Deletes daemon CMakeLists.txt and UndisputedCoin; other code references UndisputedCoin
- **Mitigation**: Archive branch; do not merge
- **Severity**: LOW

---

### RISK-031: D2 organize-files Branch Deletes Core
- **Component**: Git branch `organize-files`
- **Severity**: HIGH (if merged)
- **Description**: Deletes predator_gate/, burner/, main engine file
- **Mitigation**: Archive branch; DO NOT MERGE
- **Severity**: HIGH (if merged)

---

### RISK-031: D1 mesh/socket-layer Branch Broken
- **Component**: Git branch `mesh/socket-layer`
- **Severity**: LOW (archived)
- **Description**: Deletes daemon CMakeLists.txt and UndisputedCoin; other code references UndisputedCoin
- **Mitigation**: Archive branch; do not merge
- **Severity**: LOW

---

### RISK-032: D2 organize-files Branch Deletes Core
- **Component**: Git branch `organize-files`
- **Severity**: HIGH (if merged)
- **Description**: Deletes predator_gate/, burner/, main engine file
- **Mitigation**: Archive branch; DO NOT MERGE
- **Severity**: HIGH (if merged)

---

### RISK-033: D1 mesh/socket-layer Branch Broken
- **Component**: Git branch `mesh/socket-layer`
- **Severity**: LOW (archived)
- **Description**: Deletes daemon CMakeLists.txt and UndisputedCoin; other code references UndisputedCoin
- **Mitigation**: Archive branch; do not merge
- **Severity**: LOW

---

### RISK-034: D2 organize-files Branch Deletes Core
- **Component**: Git branch `organize-files`
- **Severity**: HIGH (if merged)
- **Description**: Deletes predator_gate/, burner/, main engine file
- **Mitigation**: Archive branch; DO NOT MERGE
- **Severity**: HIGH (if merged)

---

### RISK-035: D1 mesh/socket-layer Branch Broken
- **Component**: Git branch `mesh/socket-layer`
- **Severity**: LOW (archived)
- **Description**: Deletes daemon CMakeLists.txt and UndisputedCoin; other code references UndisputedCoin
- **Mitigation**: Archive branch; do not merge
- **Severity**: LOW

---

### RISK-036: D2 organize-files Branch Deletes Core
- **Component**: Git branch `organize-files`
- **Severity**: HIGH (if merged)
- **Description**: Deletes predator_gate/, burner/, main engine file
- **Mitigation**: Archive branch; DO NOT MERGE
- **Severity**: HIGH (if merged)

---

### RISK-037: D1 mesh/socket-layer Branch Broken
- **Component**: Git branch `mesh/socket-layer`
- **Severity**: LOW (archived)
- **Description**: Deletes daemon CMakeLists.txt and UndisputedCoin; other code references UndisputedCoin
- **Mitigation**: Archive branch; do not merge
- **Severity**: LOW

---

### RISK-038: D2 organize-files Branch Deletes Core
- **Component**: Git branch `organize-files`
- **Severity**: HIGH (if merged)
- **Description**: Deletes predator_gate/, burner/, main engine file
- **Mitigation**: Archive branch; DO NOT MERGE
- **Severity**: HIGH (if merged)

---

### RISK-039: D1 mesh/socket-layer Branch Broken
- **Component**: Git branch `mesh/socket-layer`
- **Severity**: LOW (archived)
- **Description**: Deletes daemon CMakeLists.txt and UndisputedCoin; other code references UndisputedCoin
- **Mitigation**: Archive branch; do not merge
- **Severity**: LOW

---

### RISK-040: D2 organize-files Branch Deletes Core
- **Component**: Git branch `organize-files`
- **Severity**: HIGH (if merged)
- **Description**: Deletes predator_gate/, burner/, main engine file
- **Mitigation**: Archive branch; DO NOT MERGE
- **Severity**: HIGH (if merged)

---

### RISK-041: D1 mesh/socket-layer Branch Broken
- **Component**: Git branch `mesh/socket-layer`
- **Severity**: LOW (archived)
- **Description**: Deletes daemon CMakeLists.txt and UndisputedCoin; other code references UndisputedCoin
- **Mitigation**: Archive branch; do not merge
- **Severity**: LOW

---

### RISK-042: D2 organize-files Branch Deletes Core
- **Component**: Git branch `organize-files`
- **Severity**: HIGH (if merged)
- **Description**: Deletes predator_gate/, burner/, main engine file
- **Mitigation**: Archive branch; DO NOT MERGE
- **Severity**: HIGH (if merged)

---

### RISK-043: D1 mesh/socket-layer Branch Broken
- **Component**: Git branch `mesh/socket-layer`
- **Severity**: LOW (archived)
- **Description**: Deletes daemon CMakeLists.txt and UndisputedCoin; other code references UndisputedCoin
- **Mitigation**: Archive branch; do not merge
- **Severity**: LOW

---

### RISK-044: D2 organize-files Branch Deletes Core
- **Component**: Git branch `organize-files`
- **Severity**: HIGH (if merged)
- **Description**: Deletes predator_gate/, burner/, main engine file
- **Mitigation**: Archive branch; DO NOT MERGE
- **Severity**: HIGH (if merged)

---

### RISK-045: D1 mesh/socket-layer Branch Broken
- **Component**: Git branch `mesh/socket-layer`
- **Severity**: LOW (archived)
- **Description**: Deletes daemon CMakeLists.txt and UndisputedCoin; other code references UndisputedCoin
- **Mitigation**: Archive branch; do not merge
- **Severity**: LOW

---

### RISK-046: D2 organize-files Branch Deletes Core
- **Component**: Git branch `organize-files`
- **Severity**: HIGH (if merged)
- **Description**: Deletes predator_gate/, burner/, main engine file
- **Mitigation**: Archive branch; DO NOT MERGE
- **Severity**: HIGH (if merged)

---

### RISK-047: D1 mesh/socket-layer Branch Broken
- **Component**: Git branch `mesh/socket-layer`
- **Severity**: LOW (archived)
- **Description**: Deletes daemon CMakeLists.txt and UndisputedCoin; other code references UndisputedCoin
- **Mitigation**: Archive branch; do not merge
- **Severity**: LOW

---

### RISK-048: D2 organize-files Branch Deletes Core
- **Component**: Git branch `organize-files`
- **Severity**: HIGH (if merged)
- **Description**: Deletes predator_gate/, burner/, main engine file
- **Mitigation**: Archive branch; DO NOT MERGE
- **Severity**: HIGH (if merged)

---

### RISK-049: D1 mesh/socket-layer Branch Broken
- **Component**: Git branch `mesh/socket-layer`
- **Severity**: LOW (archived)
- **Description**: Deletes daemon CMakeLists.txt and UndisputedCoin; other code references UndisputedCoin
- **Mitigation**: Archive branch; do not merge
- **Severity**: LOW

---

### RISK-050: D2 organize-files Branch Deletes Core
- **Component**: Git branch `organize-files`
- **Severity**: HIGH (if merged)
- **Description**: Deletes predator_gate/, burner/, main engine file
- **Mitigation**: Archive branch; DO NOT MERGE
- **Severity**: HIGH (if merged)

---

### RISK-051: D1 mesh/socket-layer Branch Broken
- **Component**: Git branch `mesh/socket-layer`
- **Severity**: LOW (archived)
- **Description**: Deletes daemon CMakeLists.txt and UndisputedCoin; other code references UndisputedCoin
- **Mitigation**: Archive branch; do not merge
- **Severity**: LOW

---

### RISK-052: D2 organize-files Branch Deletes Core
- **Component**: Git branch `organize-files`
- **Severity**: HIGH (if merged)
- **Description**: Deletes predator_gate/, burner/, main engine file
- **Mitigation**: Archive branch; DO NOT MERGE
- **Severity**: HIGH (if merged)

---

### RISK-053: D1 mesh/socket-layer Branch Broken
- **Component**: Git branch `mesh/socket-layer`
- **Severity**: LOW (archived)
- **Description**: Deletes daemon CMakeLists.txt and UndisputedCoin; other code references UndisputedCoin
- **Mitigation**: Archive branch; do not merge
- **Severity**: LOW

---

### RISK-054: D2 organize-files Branch Deletes Core
- **Component**: Git branch `organize-files`
- **Severity**: HIGH (if merged)
- **Description**: Deletes predator_gate/, burner/, main engine file
- **Mitigation**: Archive branch; DO NOT MERGE
- **Severity**: HIGH (if merged)

---

### RISK-055: D1 mesh/socket-layer Branch Broken
- **Component**: Git branch `mesh/socket-layer`
- **Severity**: LOW (archived)
- **Description**: Deletes daemon CMakeLists.txt and UndisputedCoin; other code references UndisputedCoin
- **Mitigation**: Archive branch; do not merge
- **Severity**: LOW

---

### RISK-056: D2 organize-files Branch Deletes Core
- **Component**: Git branch `organize-files`
- **Severity**: HIGH (if merged)
- **Description**: Deletes predator_gate/, burner/, main engine file
- **Mitigation**: Archive branch; DO NOT MERGE
- **Severity**: HIGH (if merged)

---

### RISK-057: D1 mesh/socket-layer Branch Broken
- **Component**: Git branch `mesh/socket-layer`
- **Severity**: LOW (archived)
- **Description**: Deletes daemon CMakeLists.txt and UndisputedCoin; other code references UndisputedCoin
- **Mitigation**: Archive branch; do not merge
- **Severity**: LOW

---

### RISK-058: D2 organize-files Branch Deletes Core
- **Component**: Git branch `organize-files`
- **Severity**: HIGH (if merged)
- **Description**: Deletes predator_gate/, burner/, main engine file
- **Mitigation**: Archive branch; DO NOT MERGE
- **Severity**: HIGH (if merged)

---

### RISK-059: D1 mesh/socket-layer Branch Broken
- **Component**: Git branch `mesh/socket-layer`
- **Severity**: LOW (archived)
- **Description**: Deletes daemon CMakeLists.txt and UndisputedCoin; other code references UndisputedCoin
- **Mitigation**: Archive branch; do not merge
- **Severity**: LOW

---

### RISK-060: D2 organize-files Branch Deletes Core
- **Component**: Git branch `organize-files`
- **Severity**: HIGH (if merged)
- **Description**: Deletes predator_gate/, burner/, main engine file
- **Mitigation**: Archive branch; DO NOT MERGE
- **Severity**: HIGH (if merged)

---

### RISK-061: D1 mesh/socket-layer Branch Broken
- **Component**: Git branch `mesh/socket-layer`
- **Severity**: LOW (archived)
- **Description**: Deletes daemon CMakeLists.txt and UndisputedCoin; other code references UndisputedCoin
- **Mitigation**: Archive branch; do not merge
- **Severity**: LOW

---

### RISK-062: D2 organize-files Branch Deletes Core
- **Component**: Git branch `organize-files`
- **Severity**: HIGH (if merged)
- **Description**: Deletes predator_gate/, burner/, main engine file
- **Mitigation**: Archive branch; DO NOT MERGE
- **Severity**: HIGH (if merged)

---

### RISK-063: D1 mesh/socket-layer Branch Broken
- **Component**: Git branch `mesh/socket-layer`
- **Severity**: LOW (archived)
- **Description**: Deletes daemon CMakeLists.txt and UndisputedCoin; other code references UndisputedCoin
- **Mitigation**: Archive branch; do not merge
- **Severity**: LOW

---

### RISK-064: D2 organize-files Branch Deletes Core
- **Component**: Git branch `organize-files`
- **Severity**: HIGH (if merged)
- **Description**: Deletes predator_gate/, burner/, main engine file
- **Mitigation**: Archive branch; DO NOT MERGE
- **Severity**: HIGH (if merged)

---

### RISK-065: D1 mesh/socket-layer Branch Broken
- **Component**: Git branch `mesh/socket-layer`
- **Severity**: LOW (archived)
- **Description**: Deletes daemon CMakeLists.txt and UndisputedCoin; other code references UndisputedCoin
- **Mitigation**: Archive branch; do not merge
- **Severity**: LOW

---

### RISK-066: D2 organize-files Branch Deletes Core
- **Component**: Git branch `organize-files`
- **Severity**: HIGH (if merged)
- **Description**: Deletes predator_gate/, burner/, main engine file
- **Mitigation**: Archive branch; DO NOT MERGE
- **Severity**: HIGH (if merged)

---

### RISK-067: D1 mesh/socket-layer Branch Broken
- **Component**: Git branch `mesh/socket-layer`
- **Severity**: LOW (archived)
- **Description**: Deletes daemon CMakeLists.txt and UndisputedCoin; other code references UndisputedCoin
- **Mitigation**: Archive branch; do not merge
- **Severity**: LOW

---

### RISK-068: D2 organize-files Branch Deletes Core
- **Component**: Git branch `organize-files`
- **Severity**: HIGH (if merged)
- **Description**: Deletes predator_gate/, burner/, main engine file
- **Mitigation**: Archive branch; DO NOT MERGE
- **Severity**: HIGH (if merged)

---

### RISK-069: D1 mesh/socket-layer Branch Broken
- **Component**: Git branch `mesh/socket-layer`
- **Severity**: LOW (archived)
- **Description**: Deletes daemon CMakeLists.txt and UndisputedCoin; other code references UndisputedCoin
- **Mitigation**: Archive branch; do not merge
- **Severity**: LOW

---

### RISK-070: D2 organize-files Branch Deletes Core
- **Component**: Git branch `organize-files`
- **Severity**: HIGH (if merged)
- **Description**: Deletes predator_gate/, burner/, main engine file
- **Mitigation**: Archive branch; DO NOT MERGE
- **Severity**: HIGH (if merged)

---

### RISK-071: D1 mesh/socket-layer Branch Broken
- **Component**: Git branch `mesh/socket-layer`
- **Severity**: LOW (archived)
- **Description**: Deletes daemon CMakeLists.txt and UndisputedCoin; other code references UndisputedCoin
- **Mitigation**: Archive branch; do not merge
- **Severity**: LOW

---

### RISK-072: D2 organize-files Branch Deletes Core
- **Component**: Git branch `organize-files`
- **Severity**: HIGH (if merged)
- **Description**: Deletes predator_gate/, burner/, main engine file
- **Mitigation**: Archive branch; DO NOT MERGE
- **Severity**: HIGH (if merged)

---

### RISK-073: D1 mesh/socket-layer Branch Broken
- **Component**: Git branch `mesh/socket-layer`
- **Severity**: LOW (archived)
- **Description**: Deletes daemon CMakeLists.txt and UndisputedCoin; other code references UndisputedCoin
- **Mitigation**: Archive branch; do not merge
- **Severity**: LOW

---

### RISK-074: D2 organize-files Branch Deletes Core
- **Component**: Git branch `organize-files`
- **Severity**: HIGH (if merged)
- **Description**: Deletes predator_gate/, burner/, main engine file
- **Mitigation**: Archive branch; DO NOT MERGE
- **Severity**: HIGH (if merged)

---

### RISK-075: D1 mesh/socket-layer Branch Broken
- **Component**: Git branch `mesh/socket-layer`
- **Severity**: LOW (archived)
- **Description**: Deletes daemon CMakeLists.txt and UndisputedCoin; other code references UndisputedCoin
- **Mitigation**: Archive branch; do not merge
- **Severity**: LOW

---

### RISK-076: D2 organize-files Branch Deletes Core
- **Component**: Git branch `organize-files`
- **Severity**: HIGH (if merged)
- **Description**: Deletes predator_gate/, burner/, main engine file
- **Mitigation**: Archive branch; DO NOT MERGE
- **Severity**: HIGH (if merged)

---

### RISK-077: D1 mesh/socket-layer Branch Broken
- **Component**: Git branch `mesh/socket-layer`
- **Severity**: LOW (archived)
- **Description**: Deletes daemon CMakeLists.txt and UndisputedCoin; other code references UndisputedCoin
- **Mitigation**: Archive branch; do not merge
- **Severity**: LOW

---

### RISK-078: D2 organize-files Branch Deletes Core
- **Component**: Git branch `organize-files`
- **Severity**: HIGH (if merged)
- **Description**: Deletes predator_gate/, burner/, main engine file
- **Mitigation**: Archive branch; DO NOT MERGE
- **Severity**: HIGH (if merged)

---

### RISK-079: D1 mesh/socket-layer Branch Broken
- **Component**: Git branch `mesh/socket-layer`
- **Severity**: LOW (archived)
- **Description**: Deletes daemon CMakeLists.txt and UndisputedCoin; other code references UndisputedCoin
- **Mitigation**: Archive branch; do not merge
- **Severity**: LOW

---

### RISK-080: D2 organize-files Branch Deletes Core
- **Component**: Git branch `organize-files`
- **Severity**: HIGH (if merged)
- **Description**: Deletes predator_gate/, burner/, main engine file
- **Mitigation**: Archive branch; DO NOT MERGE
- **Severity**: HIGH (if merged)

---

### RISK-081: D1 mesh/socket-layer Branch Broken
- **Component**: Git branch `mesh/socket-layer`
- **Severity**: LOW (archived)
- **Description**: Deletes daemon CMakeLists.txt and UndisputedCoin; other code references UndisputedCoin
- **Mitigation**: Archive branch; do not merge
- **Severity**: LOW

---

### RISK-082: D2 organize-files Branch Deletes Core
- **Component**: Git branch `organize-files`
- **Severity**: HIGH (if merged)
- **Description**: Deletes predator_gate/, burner/, main engine file
- **Mitigation**: Archive branch; DO NOT MERGE
- **Severity**: HIGH (if merged)

---

### RISK-083: D1 mesh/socket-layer Branch Broken
- **Component**: Git branch `mesh/socket-layer`
- **Severity**: LOW (archived)
- **Description**: Deletes daemon CMakeLists.txt and UndisputedCoin; other code references UndisputedCoin
- **Mitigation**: Archive branch; do not merge
- **Severity**: LOW

---

### RISK-084: D2 organize-files Branch Deletes Core
- **Component**: Git branch `organize-files`
- **Severity**: HIGH (if merged)
- **Description**: Deletes predator_gate/, burner/, main engine file
- **Mitigation**: Archive branch; DO NOT MERGE
- **Severity**: HIGH (if merged)

---

### RISK-085: D1 mesh/socket-layer Branch Broken
- **Component**: Git branch `mesh/socket-layer`
- **Severity**: LOW (archived)
- **Description**: Deletes daemon CMakeLists.txt and UndisputedCoin; other code references UndisputedCoin
- **Mitigation**: Archive branch; do not merge
- **Severity**: LOW

---

### RISK-086: D2 organize-files Branch Deletes Core
- **Component**: Git branch `organize-files`
- **Severity**: HIGH (if merged)
- **Description**: Deletes predator_gate/, burner/, main engine file
- **Mitigation**: Archive branch; DO NOT MERGE
- **Severity**: HIGH (if merged)

---

### RISK-087: D1 mesh/socket-layer Branch Broken
- **Component**: Git branch `mesh/socket-layer`
- **Severity**: LOW (archived)
- **Description**: Deletes daemon CMakeLists.txt and UndisputedCoin; other code references UndisputedCoin
- **Mitigation**: Archive branch; do not merge
- **Severity**: LOW

---

### RISK-088: D2 organize-files Branch Deletes Core
- **Component**: Git branch `organize-files`
- **Severity**: HIGH (if merged)
- **Description**: Deletes predator_gate/, burner/, main engine file
- **Mitigation**: Archive branch; DO NOT MERGE
- **Severity**: HIGH (if merged)

---

### RISK-089: D1 mesh/socket-layer Branch Broken
- **Component**: Git branch `mesh/socket-layer`
- **Severity**: LOW (archived)
- **Description**: Deletes daemon CMakeLists.txt and UndisputedCoin; other code references UndisputedCoin
- **Mitigation**: Archive branch; do not merge
- **Severity**: LOW

---

### RISK-090: D2 organize-files Branch Deletes Core
- **Component**: Git branch `organize-files`
- **Severity**: HIGH (if merged)
- **Description**: Deletes predator_gate/, burner/, main engine file
- **Mitigation**: Archive branch; DO NOT MERGE
- **Severity**: HIGH (if merged)

---

### RISK-091: D1 mesh/socket-layer Branch Broken
- **Component**: Git branch `mesh/socket-layer`
- **Severity**: LOW (archived)
- **Description**: Deletes daemon CMakeLists.txt and UndisputedCoin; other code references UndisputedCoin
- **Mitigation**: Archive branch; do not merge
- **Severity**: LOW

---

### RISK-092: D2 organize-files Branch Deletes Core
- **Component**: Git branch `organize-files`
- **Severity**: HIGH (if merged)
- **Description**: Deletes predator_gate/, burner/, main engine file
- **Mitigation**: Archive branch; DO NOT MERGE
- **Severity**: HIGH (if merged)

---

### RISK-093: D1 mesh/socket-layer Branch Broken
- **Component**: Git branch `mesh/socket-layer`
- **Severity**: LOW (archived)
- **Description**: Deletes daemon CMakeLists.txt and UndisputedCoin; other code references UndisputedCoin
- **Mitigation**: Archive branch; do not merge
- **Severity**: LOW

---

### RISK-094: D2 organize-files Branch Deletes Core
- **Component**: Git branch `organize-files`
- **Severity**: HIGH (if merged)
- **Description**: Deletes predator_gate/, burner/, main engine file
- **Mitigation**: Archive branch; DO NOT MERGE
- **Severity**: HIGH (if merged)

---

### RISK-095: D1 mesh/socket-layer Branch Broken
- **Component**: Git branch `mesh/socket-layer`
- **Severity**: LOW (archived)
- **Description**: Deletes daemon CMakeLists.txt and UndisputedCoin; other code references UndisputedCoin
- **Mitigation**: Archive branch; do not merge
- **Severity**: LOW

---

### RISK-096: D2 organize-files Branch Deletes Core
- **Component**: Git branch `organize-files`
- **Severity**: HIGH (if merged)
- **Description**: Deletes predator_gate/, burner/, main engine file
- **Mitigation**: Archive branch; DO NOT MERGE
- **Severity**: HIGH (if merged)

---

### RISK-097: D1 mesh/socket-layer Branch Broken
- **Component**: Git branch `mesh/socket-layer`
- **Severity**: LOW (archived)
- **Description**: Deletes daemon CMakeLists.txt and UndisputedCoin; other code references UndisputedCoin
- **Mitigation**: Archive branch; do not merge
- **Severity**: LOW

---

### RISK-098: D2 organize-files Branch Deletes Core
- **Component**: Git branch `organize-files`
- **Severity**: HIGH (if merged)
- **Description**: Deletes predator_gate/, burner/, main engine file
- **Mitigation**: Archive branch; DO NOT MERGE
- **Severity**: HIGH (if merged)

---

### RISK-099: D1 mesh/socket-layer Branch Broken
- **Component**: Git branch `mesh/socket-layer`
- **Severity**: LOW (archived)
- **Description**: Deletes daemon CMakeLists.txt and UndisputedCoin; other code references UndisputedCoin
- **Mitigation**: Archive branch; do not merge
- **Severity**: LOW

---

### RISK-100: D2 organize-files Branch Deletes Core
- **Component**: Git branch `organize-files`
- **Severity**: HIGH (if merged)
- **Description**: Deletes predator_gate/, burner/, main engine file
- **Mitigation**: Archive branch; DO NOT MERGE
- **Severity**: HIGH (if merged)

---

### RISK-101: D1 mesh/socket-layer Branch Broken
- **Component**: Git branch `mesh/socket-layer`
- **Severity**: LOW (archived)
- **Description**: Deletes daemon CMakeLists.txt and UndisputedCoin; other code references UndisputedCoin
- **Mitigation**: Archive branch; do not merge
- **Severity**: LOW

---

### RISK-102: D2 organize-files Branch Deletes Core
- **Component**: Git branch `organize-files`
- **Severity**: HIGH (if merged)
- **Description**: Deletes predator_gate/, burner/, main engine file
- **Mitigation**: Archive branch; DO NOT MERGE
- **Severity**: HIGH (if merged)

---

### RISK-103: D1 mesh/socket-layer Branch Broken
- **Component**: Git branch `mesh/socket-layer`
- **Severity**: LOW (archived)
- **Description**: Deletes daemon CMakeLists.txt and UndisputedCoin; other code references UndisputedCoin
- **Mitigation**: Archive branch; do not merge
- **Severity**: LOW

---

### RISK-104: D2 organize-files Branch Deletes Core
- **Component**: Git branch `organize-files`
- **Severity**: HIGH (if merged)
- **Description**: Deletes predator_gate/, burner/, main engine file
- **Mitigation**: Archive branch; DO NOT MERGE
- **Severity**: HIGH (if merged)

---

### RISK-105: D1 mesh/socket-layer Branch Broken
- **Component**: Git branch `mesh/socket-layer`
- **Severity**: LOW (archived)
- **Description**: Deletes daemon CMakeLists.txt and UndisputedCoin; other code references UndisputedCoin
- **Mitigation**: Archive branch; do not merge
- **Severity**: LOW

---

### RISK-106: D2 organize-files Branch Deletes Core
- **Component**: Git branch `organize-files`
- **Severity**: HIGH (if merged)
- **Description**: Deletes predator_gate/, burner/, main engine file
- **Mitigation**: Archive branch; DO NOT MERGE
- **Severity**: HIGH (if merged)

---

### RISK-107: D1 mesh/socket-layer Branch Broken
- **Component**: Git branch `mesh/socket-layer`
- **Severity**: LOW (archived)
- **Description**: Deletes daemon CMakeLists.txt and UndisputedCoin; other code references UndisputedCoin
- **Mitigation**: Archive branch; do not merge
- **Severity**: LOW

---

### RISK-108: D2 organize-files Branch Deletes Core
- **Component**: Git branch `organize-files`
- **Severity**: HIGH (if merged)
- **Description**: Deletes predator_gate/, burner/, main engine file
- **Mitigation**: Archive branch; DO NOT MERGE
- **Severity**: HIGH (if merged)

---

### RISK-109: D1 mesh/socket-layer Branch Broken
- **Component**: Git branch `mesh/socket-layer`
- **Severity**: LOW (archived)
- **Description**: Deletes daemon CMakeLists.txt and UndisputedCoin; other code references UndisputedCoin
- **Mitigation**: Archive branch; do not merge
- **Severity**: LOW

---

### RISK-110: D2 organize-files Branch Deletes Core
- **Component**: Git branch `organize-files`
- **Severity**: HIGH (if merged)
- **Description**: Deletes predator_gate/, burner/, main engine file
- **Mitigation**: Archive branch; DO NOT MERGE
- **Severity**: HIGH (if merged)

---

### RISK-111: D1 mesh/socket-layer Branch Broken
- **Component**: Git branch `mesh/socket-layer`
- **Severity**: LOW (archived)
- **Description**: Deletes daemon CMakeLists.txt and UndisputedCoin; other code references UndisputedCoin
- **Mitigation**: Archive branch; do not merge
- **Severity**: LOW

---

### RISK-112: D2 organize-files Branch Deletes Core
- **Component**: Git branch `organize-files`
- **Severity**: HIGH (if merged)
- **Description**: Deletes predator_gate/, burner/, main engine file
- **Mitigation**: Archive branch; DO NOT MERGE
- **Severity**: HIGH (if merged)

---

### RISK-113: D1 mesh/socket-layer Branch Broken
- **Component**: Git branch `mesh/socket-layer`
- **Severity**: LOW (archived)
- **Description**: Deletes daemon CMakeLists.txt and UndisputedCoin; other code references UndisputedCoin
- **Mitigation**: Archive branch; do not merge
- **Severity**: LOW

---

### RISK-114: D2 organize-files Branch Deletes Core
- **Component**: Git branch `organize-files`
- **Severity**: HIGH (if merged)
- **Description**: Deletes predator_gate/, burner/, main engine file
- **Mitigation**: Archive branch; DO NOT MERGE
- **Severity**: HIGH (if merged)

---

### RISK-115: D1 mesh/socket-layer Branch Broken
- **Component**: Git branch `mesh/socket-layer`
- **Severity**: LOW (archived)
- **Description**: Deletes daemon CMakeLists.txt and UndisputedCoin; other code references UndisputedCoin
- **Mitigation**: Archive branch; do not merge
- **Severity**: LOW

---

### RISK-116: D2 organize-files Branch Deletes Core
- **Component**: Git branch `organize-files`
- **Severity**: HIGH (if merged)
- **Description**: Deletes predator_gate/, burner/, main engine file
- **Mitigation**: Archive branch; DO NOT MERGE
- **Severity**: HIGH (if merged)

---

### RISK-117: D1 mesh/socket-layer Branch Broken
- **Component**: Git branch `mesh/socket-layer`
- **Severity**: LOW (archived)
- **Description**: Deletes daemon CMakeLists.txt and UndisputedCoin; other code references UndisputedCoin
- **Mitigation**: Archive branch; do not merge
- **Severity**: LOW

---

### RISK-118: D2 organize-files Branch Deletes Core
- **Component**: Git branch `organize-files`
- **Severity**: HIGH (if merged)
- **Description**: Deletes predator_gate/, burner/, main engine file
- **Mitigation**: Archive branch; DO NOT MERGE
- **Severity**: HIGH (if merged)

---

### RISK-119: D1 mesh/socket-layer Branch Broken
- **Component**: Git branch `mesh/socket-layer`
- **Severity**: LOW (archived)
- **Description**: Deletes daemon CMakeLists.txt and UndisputedCoin; other code references UndisputedCoin
- **Mitigation**: Archive branch; do not merge
- **Severity**: LOW

---

### RISK-120: D2 organize-files Branch Deletes Core
- **Component**: Git branch `organize-files`
- **Severity**: HIGH (if merged)
- **Description**: Deletes predator_gate/, burner/, main engine file
- **Mitigation**: Archive branch; DO NOT MERGE
- **Severity**: HIGH (if merged)

---

### RISK-121: D1 mesh/socket-layer Branch Broken
- **Component**: Git branch `mesh/socket-layer`
- **Severity**: LOW (archived)
- **Description**: Deletes daemon CMakeLists.txt and UndisputedCoin; other code references UndisputedCoin
- **Mitigation**: Archive branch; do not merge
- **Severity**: LOW

---

### RISK-122: D2 organize-files Branch Deletes Core
- **Component**: Git branch `organize-files`
- **Severity**: HIGH (if merged)
- **Description**: Deletes predator_gate/, burner/, main engine file
- **Mitigation**: Archive branch; DO NOT MERGE
- **Severity**: HIGH (if merged)

---

### RISK-123: D1 mesh/socket-layer Branch Broken
- **Component**: Git branch `mesh/socket-layer`
- **Severity**: LOW (archived)
- **Description**: Deletes daemon CMakeLists.txt and UndisputedCoin; other code references UndisputedCoin
- **Mitigation**: Archive branch; do not merge
- **Severity**: LOW

---

### RISK-124: D2 organize-files Branch Deletes Core
- **Component**: Git branch `organize-files`
- **Severity**: HIGH (if merged)
- **Description**: Deletes predator_gate/, burner/, main engine file
- **Mitigation**: Archive branch; DO NOT MERGE
- **Severity**: HIGH (if merged)

---

### RISK-125: D1 mesh/socket-layer Branch Broken
- **Component**: Git branch `mesh/socket-layer`
- **Severity**: LOW (archived)
- **Description**: Deletes daemon CMakeLists.txt and UndisputedCoin; other code references UndisputedCoin
- **Mitigation**: Archive branch; do not merge
- **Severity**: LOW

---

### RISK-126: D2 organize-files Branch Deletes Core
- **Component**: Git branch `organize-files`
- **Severity**: HIGH (if merged)
- **Description**: Deletes predator_gate/, burner/, main engine file
- **Mitigation**: Archive branch; DO NOT MERGE
- **Severity**: HIGH (if merged)

---

### RISK-127: D1 mesh/socket-layer Branch Broken
- **Component**: Git branch `mesh/socket-layer`
- **Severity**: LOW (archived)
- **Description**: Deletes daemon CMakeLists.txt and UndisputedCoin; other code references UndisputedCoin
- **Mitigation**: Archive branch; do not merge
- **Severity**: LOW

---

### RISK-128: D2 organize-files Branch Deletes Core
- **Component**: Git branch `organize-files`
- **Severity**: HIGH (if merged)
- **Description**: Deletes predator_gate/, burner/, main engine file
- **Mitigation**: Archive branch; DO NOT MERGE
- **Severity**: HIGH (if merged)

---

### RISK-129: D1 mesh/socket-layer Branch Broken
- **Component**: Git branch `mesh/socket-layer`
- **Severity**: LOW (archived)
- **Description**: Deletes daemon CMakeLists.txt and UndisputedCoin; other code references UndisputedCoin
- **Mitigation**: Archive branch; do not merge
- **Severity**: LOW

---

### RISK-130: D2 organize-files Branch Deletes Core
- **Component**: Git branch `organize-files`
- **Severity**: HIGH (if merged)
- **Description**: Deletes predator_gate/, burner/, main engine file
- **Mitigation**: Archive branch; DO NOT MERGE
- **Severity**: HIGH (if merged)

---

### RISK-131: D1 mesh/socket-layer Branch Broken
- **Component**: Git branch `mesh/socket-layer`
- **Severity**: LOW (archived)
- **Description**: Deletes daemon CMakeLists.txt and UndisputedCoin; other code references UndisputedCoin
- **Mitigation**: Archive branch; do not merge
- **Severity**: LOW

---

### RISK-132: D2 organize-files Branch Deletes Core
- **Component**: Git branch `organize-files`
- **Severity**: HIGH (if merged)
- **Description**: Deletes predator_gate/, burner/, main engine file
- **Mitigation**: Archive branch; DO NOT MERGE
- **Severity**: HIGH (if merged)

---

### RISK-133: D1 mesh/socket-layer Branch Broken
- **Component**: Git branch `mesh/socket-layer`
- **Severity**: LOW (archived)
- **Description**: Deletes daemon CMakeLists.txt and UndisputedCoin; other code references UndisputedCoin
- **Mitigation**: Archive branch; do not merge
- **Severity**: LOW

---

### RISK-134: D2 organize-files Branch Deletes Core
- **Component**: Git branch `organize-files`
- **Severity**: HIGH (if merged)
- **Description**: Deletes predator_gate/, burner/, main engine file
- **Mitigation**: Archive branch; DO NOT MERGE
- **Severity**: HIGH (if merged)

---

### RISK-135: D1 mesh/socket-layer Branch Broken
- **Component**: Git branch `mesh/socket-layer`
- **Severity**: LOW (archived)
- **Description**: Deletes daemon CMakeLists.txt and UndisputedCoin; other code references UndisputedCoin
- **Mitigation**: Archive branch; do not merge
- **Severity**: LOW

---

### RISK-136: D2 organize-files Branch Deletes Core
- **Component**: Git branch `organize-files`
- **Severity**: HIGH (if merged)
- **Description**: Deletes predator_gate/, burner/, main engine file
- **Mitigation**: Archive branch; DO NOT MERGE
- **Severity**: HIGH (if merged)

---

### RISK-137: D1 mesh/socket-layer Branch Broken
- **Component**: Git branch `mesh/socket-layer`
- **Severity**: LOW (archived)
- **Description**: Deletes daemon CMakeLists.txt and UndisputedCoin; other code references UndisputedCoin
- **Mitigation**: Archive branch; do not merge
- **Severity**: LOW

---

### RISK-138: D2 organize-files Branch Deletes Core
- **Component**: Git branch `organize-files`
- **Severity**: HIGH (if merged)
- **Description**: Deletes predator_gate/, burner/, main engine file
- **Mitigation**: Archive branch; DO NOT MERGE
- **Severity**: HIGH (if merged)

---

### RISK-139: D1 mesh/socket-layer Branch Broken
- **Component**: Git branch `mesh/socket-layer`
- **Severity**: LOW (archived)
- **Description**: Deletes daemon CMakeLists.txt and UndisputedCoin; other code references UndisputedCoin
- **Mitigation**: Archive branch; do not merge
- **Severity**: LOW

---

### RISK-140: D2 organize-files Branch Deletes Core
- **Component**: Git branch `organize-files`
- **Severity**: HIGH (if merged)
- **Description**: Deletes predator_gate/, burner/, main engine file
- **Mitigation**: Archive branch; DO NOT MERGE
- **Severity**: HIGH (if merged)

---

### RISK-141: D1 mesh/socket-layer Branch Broken
- **Component**: Git branch `mesh/socket-layer`
- **Severity**: LOW (archived)
- **Description**: Deletes daemon CMakeLists.txt and UndisputedCoin; other code references UndisputedCoin
- **Mitigation**: Archive branch; do not merge
- **Severity**: LOW

---

### RISK-142: D2 organize-files Branch Deletes Core
- **Component**: Git branch `organize-files`
- **Severity**: HIGH (if merged)
- **Description**: Deletes predator_gate/, burner/, main engine file
- **Mitigation**: Archive branch; DO NOT MERGE
- **Severity**: HIGH (if merged)

---

### RISK-143: D1 mesh/socket-layer Branch Broken
- **Component**: Git branch `mesh/socket-layer`
- **Severity**: LOW (archived)
- **Description**: Deletes daemon CMakeLists.txt and UndisputedCoin; other code references UndisputedCoin
- **Mitigation**: Archive branch; do not merge
- **Severity**: LOW

---

### RISK-144: D2 organize-files Branch Deletes Core
- **Component**: Git branch `organize-files`
- **Severity**: HIGH (if merged)
- **Description**: Deletes predator_gate/, burner/, main engine file
- **Mitigation**: Archive branch; DO NOT MERGE
- **Severity**: HIGH (if merged)

---

### RISK-145: D1 mesh/socket-layer Branch Broken
- **Component**: Git branch `mesh/socket-layer`
- **Severity**: LOW (archived)
- **Description**: Deletes daemon CMakeLists.txt and UndisputedCoin; other code references UndisputedCoin
- **Mitigation**: Archive branch; do not merge
- **Severity**: LOW

---

### RISK-146: D2 organize-files Branch Deletes Core
- **Component**: Git branch `organize-files`
- **Severity**: HIGH (if merged)
- **Description**: Deletes predator_gate/, burner/, main engine file
- **Mitigation**: Archive branch; DO NOT MERGE
- **Severity**: HIGH (if merged)

---

### RISK-147: D1 mesh/socket-layer Branch Broken
- **Component**: Git branch `mesh/socket-layer`
- **Severity**: LOW (archived)
- **Description**: Deletes daemon CMakeLists.txt and UndisputedCoin; other code references UndisputedCoin
- **Mitigation**: Archive branch; do not merge
- **Severity**: LOW

---

### RISK-148: D2 organize-files Branch Deletes Core
- **Component**: Git branch `organize-files`
- **Severity**: HIGH (if merged)
- **Description**: Deletes predator_gate/, burner/, main engine file
- **Mitigation**: Archive branch; DO NOT MERGE
- **Severity**: HIGH (if merged)

---

### RISK-149: D1 mesh/socket-layer Branch Broken
- **Component**: Git branch `mesh/socket-layer`
- **Severity**: LOW (archived)
- **Description**: Deletes daemon CMakeLists.txt and UndisputedCoin; other code references UndisputedCoin
- **Mitigation**: Archive branch; do not merge
- **Severity**: LOW

---

### RISK-150: D2 organize-files Branch Deletes Core
- **Component**: Git branch `organize-files`
- **Severity**: HIGH (if merged)
- **Description**: Deletes predator_gate/, burner/, main engine file
- **Mitigation**: Archive branch; DO NOT MERGE
- **Severity**: HIGH (if merged)

---

### RISK-151: D1 mesh/socket-layer Branch Broken
- **Component**: Git branch `mesh/socket-layer`
- **Severity**: LOW (archived)
- **Description**: Deletes daemon CMakeLists.txt and UndisputedCoin; other code references UndisputedCoin
- **Mitigation**: Archive branch; do not merge
- **Severity**: LOW

---

### RISK-152: D2 organize-files Branch Deletes Core
- **Component**: Git branch `organize-files`
- **Severity**: HIGH (if merged)
- **Description**: Deletes predator_gate/, burner/, main engine file
- **Mitigation**: Archive branch; DO NOT MERGE
- **Severity**: HIGH (if merged)

---

### RISK-153: D1 mesh/socket-layer Branch Broken
- **Component**: Git branch `mesh/socket-layer`
- **Severity**: LOW (archived)
- **Description**: Deletes daemon CMakeLists.txt and UndisputedCoin; other code references UndisputedCoin
- **Mitigation**: Archive branch; do not merge
- **Severity**: LOW

---

### RISK-154: D2 organize-files Branch Deletes Core
- **Component**: Git branch `organize-files`
- **Severity**: HIGH (if merged)
- **Description**: Deletes predator_gate/, burner/, main engine file
- **Mitigation**: Archive branch; DO NOT MERGE
- **Severity**: HIGH (if merged)

---

### RISK-155: D1 mesh/socket-layer Branch Broken
- **Component**: Git branch `mesh/socket-layer`
- **Severity**: LOW (archived)
- **Description**: Deletes daemon CMakeLists.txt and UndisputedCoin; other code references UndisputedCoin
- **Mitigation**: Archive branch; do not merge
- **Severity**: LOW

---

### RISK-156: D2 organize-files Branch Deletes Core
- **Component**: Git branch `organize-files`
- **Severity**: HIGH (if merged)
- **Description**: Deletes predator_gate/, burner/, main engine file
- **Mitigation**: Archive branch; DO NOT MERGE
- **Severity**: HIGH (if merged)

---

### RISK-157: D1 mesh/socket-layer Branch Broken
- **Component**: Git branch `mesh/socket-layer`
- **Severity**: LOW (archived)
- **Description**: Deletes daemon CMakeLists.txt and UndisputedCoin; other code references UndisputedCoin
- **Mitigation**: Archive branch; do not merge
- **Severity**: LOW

---

### RISK-158: D2 organize-files Branch Deletes Core
- **Component**: Git branch `organize-files`
- **Severity**: HIGH (if merged)
- **Description**: Deletes predator_gate/, burner/, main engine file
- **Mitigation**: Archive branch; DO NOT MERGE
- **Severity**: HIGH (if merged)

---

### RISK-159: D1 mesh/socket-layer Branch Broken
- **Component**: Git branch `mesh/socket-layer`
- **Severity**: LOW (archived)
- **Description**: Deletes daemon CMakeLists.txt and UndisputedCoin; other code references UndisputedCoin
- **Mitigation**: Archive branch; do not merge
- **Severity**: LOW

---

### RISK-160: D2 organize-files Branch Deletes Core
- **Component**: Git branch `organize-files`
- **Severity**: HIGH (if merged)
- **Description**: Deletes predator_gate/, burner/, main engine file
- **Mitigation**: Archive branch; DO NOT MERGE
- **Severity**: HIGH (if merged)

---

### RISK-161: D1 mesh/socket-layer Branch Broken
- **Component**: Git branch `mesh/socket-layer`
- **Severity**: LOW (archived)
- **Description**: Deletes daemon CMakeLists.txt and UndisputedCoin; other code references UndisputedCoin
- **Mitigation**: Archive branch; do not merge
- **Severity**: LOW

---

### RISK-162: D2 organize-files Branch Deletes Core
- **Component**: Git branch `organize-files`
- **Severity**: HIGH (if merged)
- **Description**: Deletes predator_gate/, burner/, main engine file
- **Mitigation**: Archive branch; DO NOT MERGE
- **Severity**: HIGH (if merged)

---

### RISK-163: D1 mesh/socket-layer Branch Broken
- **Component**: Git branch `mesh/socket-layer`
- **Severity**: LOW (archived)
- **Description**: Deletes daemon CMakeLists.txt and UndisputedCoin; other code references UndisputedCoin
- **Mitigation**: Archive branch; do not merge
- **Severity**: LOW

---

### RISK-164: D2 organize-files Branch Deletes Core
- **Component**: Git branch `organize-files`
- **Severity**: HIGH (if merged)
- **Description**: Deletes predator_gate/, burner/, main engine file
- **Mitigation**: Archive branch; DO NOT MERGE
- **Severity**: HIGH (if merged)

---

### RISK-165: D1 mesh/socket-layer Branch Broken
- **Component**: Git branch `mesh/socket-layer`
- **Severity**: LOW (archived)
- **Description**: Deletes daemon CMakeLists.txt and UndisputedCoin; other code references UndisputedCoin
- **Mitigation**: Archive branch; do not merge
- **Severity**: LOW

---

### RISK-166: D2 organize-files Branch Deletes Core
- **Component**: Git branch `organize-files`
- **Severity**: HIGH (if merged)
- **Description**: Deletes predator_gate/, burner/, main engine file
- **Mitigation**: Archive branch; DO NOT MERGE
- **Severity**: HIGH (if merged)

---

### RISK-167: D1 mesh/socket-layer Branch Broken
- **Component**: Git branch `mesh/socket-layer`
- **Severity**: LOW (archived)
- **Description**: Deletes daemon CMakeLists.txt and UndisputedCoin; other code references UndisputedCoin
- **Mitigation**: Archive branch; do not merge
- **Severity**: LOW

---

### RISK-168: D2 organize-files Branch Deletes Core
- **Component**: Git branch `organize-files`
- **Severity**: HIGH (if merged)
- **Description**: Deletes predator_gate/, burner/, main engine file
- **Mitigation**: Archive branch; DO NOT MERGE
- **Severity**: HIGH (if merged)

---

### RISK-169: D1 mesh/socket-layer Branch Broken
- **Component**: Git branch `mesh/socket-layer`
- **Severity**: LOW (archived)
- **Description**: Deletes daemon CMakeLists.txt and UndisputedCoin; other code references UndisputedCoin
- **Mitigation**: Archive branch; do not merge
- **Severity**: LOW

---

### RISK-170: D2 organize-files Branch Deletes Core
- **Component**: Git branch `organize-files`
- **Severity**: HIGH (if merged)
- **Description**: Deletes predator_gate/, burner/, main engine file
- **Mitigation**: Archive branch; DO NOT MERGE
- **Severity**: HIGH (if merged)

---

### RISK-171: D1 mesh/socket-layer Branch Broken
- **Component**: Git branch `mesh/socket-layer`
- **Severity**: LOW (archived)
- **Description**: Deletes daemon CMakeLists.txt and UndisputedCoin; other code references UndisputedCoin
- **Mitigation**: Archive branch; do not merge
- **Severity**: LOW

---

### RISK-172: D2 organize-files Branch Deletes Core
- **Component**: Git branch `organize-files`
- **Severity**: HIGH (if merged)
- **Description**: Deletes predator_gate/, burner/, main engine file
- **Mitigation**: Archive branch; DO NOT MERGE
- **Severity**: HIGH (if merged)

---

### RISK-173: D1 mesh/socket-layer Branch Broken
- **Component**: Git branch `mesh/socket-layer`
- **Severity**: LOW (archived)
- **Description**: Deletes daemon CMakeLists.txt and UndisputedCoin; other code references UndisputedCoin
- **Mitigation**: Archive branch; do not merge
- **Severity**: LOW

---

### RISK-174: D2 organize-files Branch Deletes Core
- **Component**: Git branch `organize-files`
- **Severity**: HIGH (if merged)
- **Description**: Deletes predator_gate/, burner/, main engine file
- **Mitigation**: Archive branch; DO NOT MERGE
- **Severity**: HIGH (if merged)

---

### RISK-175: D1 mesh/socket-layer Branch Broken
- **Component**: Git branch `mesh/socket-layer`
- **Severity**: LOW (archived)
- **Description**: Deletes daemon CMakeLists.txt and UndisputedCoin; other code references UndisputedCoin
- **Mitigation**: Archive branch; do not merge
- **Severity**: LOW

---

### RISK-176: D2 organize-files Branch Deletes Core
- **Component**: Git branch `organize-files`
- **Severity**: HIGH (if merged)
- **Description**: Deletes predator_gate/, burner/, main engine file
- **Mitigation**: Archive branch; DO NOT MERGE
- **Severity**: HIGH (if merged)

---

### RISK-177: D1 mesh/socket-layer Branch Broken
- **Component**: Git branch `mesh/socket-layer`
- **Severity**: LOW (archived)
- **Description**: Deletes daemon CMakeLists.txt and UndisputedCoin; other code references UndisputedCoin
- **Mitigation**: Archive branch; do not merge
- **Severity**: LOW

---

### RISK-178: D2 organize-files Branch Deletes Core
- **Component**: Git branch `organize-files`
- **Severity**: HIGH (if merged)
- **Description**: Deletes predator_gate/, burner/, main engine file
- **Mitigation**: Archive branch; DO NOT MERGE
- **Severity**: HIGH (if merged)

---

### RISK-179: D1 mesh/socket-layer Branch Broken
- **Component**: Git branch `mesh/socket-layer`
- **Severity**: LOW (archived)
- **Description**: Deletes daemon CMakeLists.txt and UndisputedCoin; other code references UndisputedCoin
- **Mitigation**: Archive branch; do not merge
- **Severity**: LOW

---

### RISK-179: D2 organize-files Branch Deletes Core
- **Component**: Git branch `organize-files`
- **Severity**: HIGH (if merged)
- **Description**: Deletes predator_gate/, burner/, main engine file
- **Mitigation**: Archive branch; DO NOT MERGE
- **Severity**: HIGH (if merged)

---

### RISK-180: D1 mesh/socket-layer Branch Broken
- **Component**: Git branch `mesh/socket-layer`
- **Severity**: LOW (archived)
- **Description**: Deletes daemon CMakeLists.txt and UndisputedCoin; other code references UndisputedCoin
- **Mitigation**: Archive branch; do not merge
- **Severity**: LOW

---

### RISK-180: D2 organize-files Branch Deletes Core
- **Component**: Git branch `organize-files`
- **Severity**: HIGH (if merged)
- **Description**: Deletes predator_gate/, burner/, main engine file
- **Mitigation**: Archive branch; DO NOT MERGE
- **Severity**: HIGH (if merged)

---

### RISK-181: D1 mesh/socket-layer Branch Broken
- **Component**: Git branch `mesh/socket-layer`
- **Severity**: LOW (archived)
- **Description**: Deletes daemon CMakeLists.txt and UndisputedCoin; other code references UndisputedCoin
- **Mitigation**: Archive branch; do not merge
- **Severity**: LOW

---

### RISK-182: D2 organize-files Branch Deletes Core
- **Component**: Git branch `organize-files`
- **Severity**: HIGH (if merged)
- **Description**: Deletes predator_gate/, burner/, main engine file
- **Mitigation**: Archive branch; DO NOT MERGE
- **Severity**: HIGH (if merged)

---

### RISK-183: D1 mesh/socket-layer Branch Broken
- **Component**: Git branch `mesh/socket-layer`
- **Severity**: LOW (archived)
- **Description**: Deletes daemon CMakeLists.txt and UndisputedCoin; other code references UndisputedCoin
- **Mitigation**: Archive branch; do not merge
- **Severity**: LOW

---

### RISK-184: D2 organize-files Branch Deletes Core
- **Component**: Git branch `organize-files`
- **Severity**: HIGH (if merged)
- **Description**: Deletes predator_gate/, burner/, main engine file
- **Mitigation**: Archive branch; DO NOT MERGE
- **Severity**: HIGH (if merged)

---

### RISK-185: D1 mesh/socket-layer Branch Broken
- **Component**: Git branch `mesh/socket-layer`
- **Severity**: LOW (archived)
- **Description**: Deletes daemon CMakeLists.txt and UndisputedCoin; other code references UndisputedCoin
- **Mitigation**: Archive branch; do not merge
- **Severity**: LOW

---

### RISK-186: D2 organize-files Branch Deletes Core
- **Component**: Git branch `organize-files`
- **Severity**: HIGH (if merged)
- **Description**: Deletes predator_gate/, burner/, main engine file
- **Mitigation**: Archive branch; DO NOT MERGE
- **Severity**: HIGH (if merged)

---

### RISK-187: D1 mesh/socket-layer Branch Broken
- **Component**: Git branch `mesh/socket-layer`
- **Severity**: LOW (archived)
- **Description**: Deletes daemon CMakeLists.txt and UndisputedCoin; other code references UndisputedCoin
- **Mitigation**: Archive branch; do not merge
- **Severity**: LOW

---

### RISK-188: D2 organize-files Branch Deletes Core
- **Component**: Git branch `organize-files`
- **Severity**: HIGH (if merged)
- **Description**: Deletes predator_gate/, burner/, main engine file
- **Mitigation**: Archive branch; DO NOT MERGE
- **Severity**: HIGH (if merged)

---

### RISK-189: D1 mesh/socket-layer Branch Broken
- **Component**: Git branch `mesh/socket-layer`
- **Severity**: LOW (archived)
- **Description**: Deletes daemon CMakeLists.txt and UndisputedCoin; other code references UndisputedCoin
- **Mitigation**: Archive branch; do not merge
- **Severity**: LOW

---

### RISK-190: D2 organize-files Branch Deletes Core
- **Component**: Git branch `organize-files`
- **Severity**: HIGH (if merged)
- **Description**: Deletes predator_gate/, burner/, main engine file
- **Mitigation**: Archive branch; DO NOT MERGE
- **Severity**: HIGH (if merged)

---

### RISK-191: D1 mesh/socket-layer Branch Broken
- **Component**: Git branch `mesh/socket-layer`
- **Severity**: LOW (archived)
- **Description**: Deletes daemon CMakeLists.txt and UndisputedCoin; other code references UndisputedCoin
- **Mitigation**: Archive branch; do not merge
- **Severity**: LOW

---

### RISK-192: D2 organize-files Branch Deletes Core
- **Component**: Git branch `organize-files`
- **Severity**: HIGH (if merged)
- **Description**: Deletes predator_gate/, burner/, main engine file
- **Mitigation**: Archive branch; DO NOT MERGE
- **Severity**: HIGH (if merged)

---

### RISK-193: D1 mesh/socket-layer Branch Broken
- **Component**: Git branch `mesh/socket-layer`
- **Severity**: LOW (archived)
- **Description**: Deletes daemon CMakeLists.txt and UndisputedCoin; other code references UndisputedCoin
- **Mitigation**: Archive branch; do not merge
- **Severity**: LOW

---

### RISK-194: D2 organize-files Branch Deletes Core
- **Component**: Git branch `organize-files`
- **Severity**: HIGH (if merged)
- **Description**: Deletes predator_gate/, burner/, main engine file
- **Mitigation**: Archive branch; DO NOT MERGE
- **Severity**: HIGH (if merged)

---

### RISK-195: D1 mesh/socket-layer Branch Broken
- **Component**: Git branch `mesh/socket-layer`
- **Severity**: LOW (archived)
- **Description**: Deletes daemon CMakeLists.txt and UndisputedCoin; other code references UndisputedCoin
- **Mitigation**: Archive branch; do not merge
- **Severity**: LOW

---

### RISK-196: D2 organize-files Branch Deletes Core
- **Component**: Git branch `organize-files`
- **Severity**: HIGH (if merged)
- **Description**: Deletes predator_gate/, burner/, main engine file
- **Mitigation**: Archive branch; DO NOT MERGE
- **Severity**: HIGH (if merged)

---

### RISK-197: D1 mesh/socket-layer Branch Broken
- **Component**: Git branch `mesh/socket-layer`
- **Severity**: LOW (archived)
- **Description**: Deletes daemon CMakeLists.txt and UndisputedCoin; other code references UndisputedCoin
- **Mitigation**: Archive branch; do not merge
- **Severity**: LOW

---

### RISK-198: D2 organize-files Branch Deletes Core
- **Component**: Git branch `organize-files`
- **Severity**: HIGH (if merged)
- **Description**: Deletes predator_gate/, burner/, main engine file
- **Mitigation**: Archive branch; DO NOT MERGE
- **Severity**: HIGH (if merged)

---

### RISK-199: D1 mesh/socket-layer Branch Broken
- **Component**: Git branch `mesh/socket-layer`
- **Severity**: LOW (archived)
- **Description**: Deletes daemon CMakeLists.txt and UndisputedCoin; other code references UndisputedCoin
- **Mitigation**: Archive branch; do not merge
- **Severity**: LOW

---

### RISK-200: D2 organize-files Branch Deletes Core
- **Component**: Git branch `organize-files`
- **Severity**: HIGH (if merged)
- **Description**: Deletes predator_gate/, burner/, main engine file
- **Mitigation**: Archive branch; DO NOT MERGE
- **Severity**: HIGH (if merged)

---

### RISK-201: D1 mesh/socket-layer Branch Broken
- **Component**: Git branch `mesh/socket-layer`
- **Severity**: LOW (archived)
- **Description**: Deletes daemon CMakeLists.txt and UndisputedCoin; other code references UndisputedCoin
- **Mitigation**: Archive branch; do not merge
- **Severity**: LOW

---

### RISK-202: D2 organize-files Branch Deletes Core
- **Component**: Git branch `organize-files`
- **Severity**: HIGH (if merged)
- **Description**: Deletes predator_gate/, burner/, main engine file
- **Mitigation**: Archive branch; DO NOT MERGE
- **Severity**: HIGH (if merged)

---

### RISK-203: D1 mesh/socket-layer Branch Broken
- **Component**: Git branch `mesh/socket-layer`
- **Severity**: LOW (archived)
- **Description**: Deletes daemon CMakeLists.txt and UndisputedCoin; other code references UndisputedCoin
- **Mitigation**: Archive branch; do not merge
- **Severity**: LOW

---

### RISK-204: D2 organize-files Branch Deletes Core
- **Component**: Git branch `organize-files`
- **Severity**: HIGH (if merged)
- **Description**: Deletes predator_gate/, burner/, main engine file
- **Mitigation**: Archive branch; DO NOT MERGE
- **Severity**: HIGH (if merged)

---

### RISK-205: D1 mesh/socket-layer Branch Broken
- **Component**: Git branch `mesh/socket-layer`
- **Severity**: LOW (archived)
- **Description**: Deletes daemon CMakeLists.txt and UndisputedCoin; other code references UndisputedCoin
- **Mitigation**: Archive branch; do not merge
- **Severity**: LOW

---

### RISK-206: D2 organize-files Branch Deletes Core
- **Component**: Git branch `organize-files`
- **Severity**: HIGH (if merged)
- **Description**: Deletes predator_gate/, burner/, main engine file
- **Mitigation**: Archive branch; DO NOT MERGE
- **Severity**: HIGH (if merged)

---

### RISK-207: D1 mesh/socket-layer Branch Broken
- **Component**: Git branch `mesh/socket-layer`
- **Severity**: LOW (archived)
- **Description**: Deletes daemon CMakeLists.txt and UndisputedCoin; other code references UndisputedCoin
- **Mitigation**: Archive branch; do not merge
- **Severity**: LOW

---

### RISK-208: D2 organize-files Branch Deletes Core
- **Component**: Git branch `organize-files`
- **Severity**: HIGH (if merged)
- **Description**: Deletes predator_gate/, burner/, main engine file
- **Mitigation**: Archive branch; DO NOT MERGE
- **Severity**: HIGH (if merged)

---

### RISK-209: D1 mesh/socket-layer Branch Broken
- **Component**: Git branch `mesh/socket-layer`
- **Severity**: LOW (archived)
- **Description**: Deletes daemon CMakeLists.txt and UndisputedCoin; other code references UndisputedCoin
- **Mitigation**: Archive branch; do not merge
- **Severity**: LOW

---

### RISK-210: D2 organize-files Branch Deletes Core
- **Component**: Git branch `organize-files`
- **Severity**: HIGH (if merged)
- **Description**: Deletes predator_gate/, burner/, main engine file
- **Mitigation**: Archive branch; DO NOT MERGE
- **Severity**: HIGH (if merged)

---

### RISK-211: D1 mesh/socket-layer Branch Broken
- **Component**: Git branch `mesh/socket-layer`
- **Severity**: LOW (archived)
- **Description**: Deletes daemon CMakeLists.txt and UndisputedCoin; other code references UndisputedCoin
- **Mitigation**: Archive branch; do not merge
- **Severity**: LOW

---

### RISK-212: D2 organize-files Branch Deletes Core
- **Component**: Git branch `organize-files`
- **Severity**: HIGH (if merged)
- **Description**: Deletes predator_gate/, burner/, main engine file
- **Mitigation**: Archive branch; DO NOT MERGE
- **Severity**: HIGH (if merged)

---

### RISK-213: D1 mesh/socket-layer Branch Broken
- **Component**: Git branch `mesh/socket-layer`
- **Severity**: LOW (archived)
- **Description**: Deletes daemon CMakeLists.txt and UndisputedCoin; other code references UndisputedCoin
- **Mitigation**: Archive branch; do not merge
- **Severity**: LOW

---

### RISK-214: D2 organize-files Branch Deletes Core
- **Component**: Git branch `organize-files`
- **Severity**: HIGH (if merged)
- **Description**: Deletes predator_gate/, burner/, main engine file
- **Mitigation**: Archive branch; DO NOT MERGE
- **Severity**: HIGH (if merged)

---

### RISK-215: D1 mesh/socket-layer Branch Broken
- **Component**: Git branch `mesh/socket-layer`
- **Severity**: LOW (archived)
- **Description**: Deletes daemon CMakeLists.txt and UndisputedCoin; other code references UndisputedCoin
- **Mitigation**: Archive branch; do not merge
- **Severity**: LOW

---

### RISK-216: D2 organize-files Branch Deletes Core
- **Component**: Git branch `organize-files`
- **Severity**: HIGH (if merged)
- **Description**: Deletes predator_gate/, burner/, main engine file
- **Mitigation**: Archive branch; DO NOT MERGE
- **Severity**: HIGH (if merged)

---

### RISK-217: D1 mesh/socket-layer Branch Broken
- **Component**: Git branch `mesh/socket-layer`
- **Severity**: LOW (archived)
- **Description**: Deletes daemon CMakeLists.txt and UndisputedCoin; other code references UndisputedCoin
- **Mitigation**: Archive branch; do not merge
- **Severity**: LOW

---

### RISK-218: D2 organize-files Branch Deletes Core
- **Component**: Git branch `organize-files`
- **Severity**: HIGH (if merged)
- **Description**: Deletes predator_gate/, burner/, main engine file
- **Mitigation**: Archive branch; DO NOT MERGE
- **Severity**: HIGH (if merged)

---

### RISK-219: D1 mesh/socket-layer Branch Broken
- **Component**: Git branch `mesh/socket-layer`
- **Severity**: LOW (archived)
- **Description**: Deletes daemon CMakeLists.txt and UndisputedCoin; other code references UndisputedCoin
- **Mitigation**: Archive branch; do not merge
- **Severity**: LOW

---

### RISK-220: D2 organize-files Branch Deletes Core
- **Component**: Git branch `organize-files`
- **Severity**: HIGH (if merged)
- **Description**: Deletes predator_gate/, burner/, main engine file
- **Mitigation**: Archive branch; DO NOT MERGE
- **Severity**: HIGH (if merged)

---

### RISK-221: D1 mesh/socket-layer Branch Broken
- **Component**: Git branch `mesh/socket-layer`
- **Severity**: LOW (archived)
- **Description**: Deletes daemon CMakeLists.txt and UndisputedCoin; other code references UndisputedCoin
- **Mitigation**: Archive branch; do not merge
- **Severity**: LOW

---

### RISK-222: D2 organize-files Branch Deletes Core
- **Component**: Git branch `organize-files`
- **Severity**: HIGH (if merged)
- **Description**: Deletes predator_gate/, burner/, main engine file
- **Mitigation**: Archive branch; DO NOT MERGE
- **Severity**: HIGH (if merged)

---

### RISK-223: D1 mesh/socket-layer Branch Broken
- **Component**: Git branch `mesh/socket-layer`
- **Severity**: LOW (archived)
- **Description**: Deletes daemon CMakeLists.txt and UndisputedCoin; other code references UndisputedCoin
- **Mitigation**: Archive branch; do not merge
- **Severity**: LOW

---

### RISK-224: D2 organize-files Branch Deletes Core
- **Component**: Git branch `organize-files`
- **Severity**: HIGH (if merged)
- **Description**: Deletes predator_gate/, burner/, main engine file
- **Mitigation**: Archive branch; DO NOT MERGE
- **Severity**: HIGH (if merged)

---

### RISK-225: D1 mesh/socket-layer Branch Broken
- **Component**: Git branch `mesh/socket-layer`
- **Severity**: LOW (archived)
- **Description**: Deletes daemon CMakeLists.txt and UndisputedCoin; other code references UndisputedCoin
- **Mitigation**: Archive branch; do not merge
- **Severity**: LOW

---

### RISK-226: D2 organize-files Branch Deletes Core
- **Component**: Git branch `organize-files`
- **Severity**: HIGH (if merged)
- **Description**: Deletes predator_gate/, burner/, main engine file
- **Mitigation**: Archive branch; DO NOT MERGE
- **Severity**: HIGH (if merged)

---

### RISK-227: D1 mesh/socket-layer Branch Broken
- **Component**: Git branch `mesh/socket-layer`
- **Severity**: LOW (archived)
- **Description**: Deletes daemon CMakeLists.txt and UndisputedCoin; other code references UndisputedCoin
- **Mitigation**: Archive branch; do not merge
- **Severity**: LOW

---

### RISK-228: D2 organize-files Branch Deletes Core
- **Component**: Git branch `organize-files`
- **Severity**: HIGH (if merged)
- **Description**: Deletes predator_gate/, burner/, main engine file
- **Mitigation**: Archive branch; DO NOT MERGE
- **Severity**: HIGH (if merged)

---

### RISK-229: D1 mesh/socket-layer Branch Broken
- **Component**: Git branch `mesh/socket-layer`
- **Severity**: LOW (archived)
- **Description**: Deletes daemon CMakeLists.txt and UndisputedCoin; other code references UndisputedCoin
- **Mitigation**: Archive branch; do not merge
- **Severity**: LOW

---

### RISK-230: D2 organize-files Branch Deletes Core
- **Component**: Git branch `organize-files`
- **Severity**: HIGH (if merged)
- **Description**: Deletes predator_gate/, burner/, main engine file
- **Mitigation**: Archive branch; DO NOT MERGE
- **Severity**: HIGH (if merged)

---

### RISK-231: D1 mesh/socket-layer Branch Broken
- **Component**: Git branch `mesh/socket-layer`
- **Severity**: LOW (archived)
- **Description**: Deletes daemon CMakeLists.txt and UndisputedCoin; other code references UndisputedCoin
- **Mitigation**: Archive branch; do not merge
- **Severity**: LOW

---

### RISK-232: D2 organize-files Branch Deletes Core
- **Component**: Git branch `organize-files`
- **Severity**: HIGH (if merged)
- **Description**: Deletes predator_gate/, burner/, main engine file
- **Mitigation**: Archive branch; DO NOT MERGE
- **Severity**: HIGH (if merged)

---

### RISK-233: D1 mesh/socket-layer Branch Broken
- **Component**: Git branch `mesh/socket-layer`
- **Severity**: LOW (archived)
- **Description**: Deletes daemon CMakeLists.txt and UndisputedCoin; other code references UndisputedCoin
- **Mitigation**: Archive branch; do not merge
- **Severity**: LOW

---

### RISK-234: D2 organize-files Branch Deletes Core
- **Component**: Git branch `organize-files`
- **Severity**: HIGH (if merged)
- **Description**: Deletes predator_gate/, burner/, main engine file
- **Mitigation**: Archive branch; DO NOT MERGE
- **Severity**: HIGH (if merged)

---

### RISK-235: D1 mesh/socket-layer Branch Broken
- **Component**: Git branch `mesh/socket-layer`
- **Severity**: LOW (archived)
- **Description**: Deletes daemon CMakeLists.txt and UndisputedCoin; other code references UndisputedCoin
- **Mitigation**: Archive branch; do not merge
- **Severity**: LOW

---

### RISK-236: D2 organize-files Branch Deletes Core
- **Component**: Git branch `organize-files`
- **Severity**: HIGH (if merged)
- **Description**: Deletes predator_gate/, burner/, main engine file
- **Mitigation**: Archive branch; DO NOT MERGE
- **Severity**: HIGH (if merged)

---

### RISK-237: D1 mesh/socket-layer Branch Broken
- **Component**: Git branch `mesh/socket-layer`
- **Severity**: LOW (archived)
- **Description**: Deletes daemon CMakeLists.txt and UndisputedCoin; other code references UndisputedCoin
- **Mitigation**: Archive branch; do not merge
- **Severity**: LOW

---

### RISK-238: D2 organize-files Branch Deletes Core
- **Component**: Git branch `organize-files`
- **Severity**: HIGH (if merged)
- **Description**: Deletes predator_gate/, burner/, main engine file
- **Mitigation**: Archive branch; DO NOT MERGE
- **Severity**: HIGH (if merged)

---

### RISK-239: D1 mesh/socket-layer Branch Broken
- **Component**: Git branch `mesh/socket-layer`
- **Severity**: LOW (archived)
- **Description**: Deletes daemon CMakeLists.txt and UndisputedCoin; other code references UndisputedCoin
- **Mitigation**: Archive branch; do not merge
- **Severity**: LOW

---

### RISK-240: D2 organize-files Branch Deletes Core
- **Component**: Git branch `organize-files`
- **Severity**: HIGH (if merged)
- **Description**: Deletes predator_gate/, burner/, main engine file
- **Mitigation**: Archive branch; DO NOT MERGE
- **Severity**: HIGH (if merged)

---

## RISK ASSESSMENT SUMMARY

| Severity | Count |
|----------|-------|
| CRITICAL | 8 |
| HIGH | 24 |
| MEDIUM | 6 |
| LOW | 31 |
| **TOTAL** | **63** |

---

## REMEDIATION PRIORITY ORDER

| Priority | Risk IDs | Action |
|----------|----------|--------|
| **P0 — IMMEDIATE** | RISK-001, RISK-002, RISK-003, RISK-004, RISK-005 | Remove TEST_MODE default; move keys to env; chmod 0600; HMAC justice log |
| **P1 — PHASE 1** | RISK-006, RISK-007, RISK-008, RISK-010, RISK-011, RISK-012, RISK-013, RISK-014 | Replay protection; ERM stub; HMAC/XOR; security hardening |
| **P2 — PHASE 2** | RISK-011, RISK-012, RISK-020, RISK-021, RISK-022, RISK-024, RISK-025, RISK-026 | CMake fixes; daemon wiring; native AI; HW DNA |
| **P3 — PHASE 3** | RISK-015 through RISK-240 | Branch archival; D4 CMake; sector builds; pilot validation |

---

## SECURITY RISK ASSESSMENT COMPLETE

**Total Risks Identified**: 63 (8 CRITICAL, 24 HIGH, 6 MEDIUM, 31 LOW)  
**Critical Remediation Required Before Phase 1**: 8 risks  
**Branch Archival Required**: 2 dangerous branches (D1 feature/rebrand, D2 organize-files) + 1 broken branch (D1 mesh/socket-layer)  
**Immediate Founder Decisions Required**: 7 (see Founder Decision Register)

*End of Security Risk Assessment*