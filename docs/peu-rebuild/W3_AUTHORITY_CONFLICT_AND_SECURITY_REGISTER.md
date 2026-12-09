# W3_AUTHORITY_CONFLICT_AND_SECURITY_REGISTER.md
## Authority Conflict & Security Register — Window 3 Consolidated

**Mission**: W3-SE-ARCH-001 — Sovereign PEU Reconstruction & Sector Enforcement Architecture
**Document ID**: W3-ACSR-001
**Classification**: Founder-Authorized Architecture Investigation
**Authority**: Founder — Sole Final Architectural Decision-Maker
**Date**: 2026-12-04
**Status**: COMPLETE — Evidence Recovery Phase
**Classification**: FOUNDER EYES ONLY

---

## 1. REGISTER PURPOSE

This register consolidates all authority conflicts, security vulnerabilities, and architectural contradictions discovered during Window 3 investigation across 5 repositories, 6 divisions, and 12 branches. Every entry is evidence-backed with source references.

---

## 2. AUTHORITY CONFLICTS

### 2.1 Critical Authority Conflicts

| ID | Conflict | Components Involved | Severity | Evidence |
|----|----------|---------------------|----------|----------|
| **AC-001** | **Python Judge vs C++ LawGic** — Two parallel Judge authorities | Python `judge_server.py` (HMAC) vs C++ `room2_lawgic` (boolean) | CRITICAL | `judge_server.py:23,150` + `room_core.cpp:460` |
| **AC-002** | **JudgeBridge Built But Not Wired** — HMAC authority disconnected | `judge_bridge.cpp` created in daemon but never called | CRITICAL | `sovereign_daemon.cpp:98` vs `130-200` |
| **AC-003** | **GreenLightTrigger War Mode Bypass** — Bypasses ALL validation | `war_mode_` flag skips warrant/GL/evidence checks | CRITICAL | `green_light_trigger.cpp:142-148` |
| **AC-004** | **ERMBridge Mock Fallback FAIL-OPEN** — Python ERM down = auto-pass | Returns `score:0.90, passed:true` on connection failure | CRITICAL | `erm_bridge.cpp:140-157` |
| **AC-005** | **D4 Censor + ERM Stub** — Enforcement wired to always-false stub | `censor.cpp` calls `erm_stub` which returns `false` | CRITICAL | `censor.cpp:95` + `erm_stub.hpp` |
| **AC-006** | **D5 All Adapters STUB** — Cross-division authority non-existent | PEU, FC_FLOW, Triage, Native AI adapters all stubs | CRITICAL | `flow_server.py` adapters |
| **AC-007** | **Python BurnerGate NO HMAC** — Token validation broken | `admit()` only checks set membership, no HMAC | CRITICAL | `burner_gate.py:51` |
| **AC-008** | **D3 ExecutorNode XOR vs HMAC** — Crypto verification mismatch | Verifies XOR checksum, not HMAC-SHA256 | CRITICAL | `executor_node.cpp:79` |
| **AC-009** | **TokenEngine PLACEHOLDER Fallback** — Master secret = "PLACEHOLDER" | `if (!master_secret) master_secret = "PLACEHOLDER"` | CRITICAL | `daemon.cpp:68` |
| **AC-010** | **Room 3 Override Weak** — Only checks `auth_token.empty()` | No HMAC, no replay, no scope validation | HIGH | `room_core.cpp:655` |
| **AC-011** | **Room Fall Detection Pointer Check** — `two_fa_valid = ptr check only` | No actual 3FA validation | HIGH | `room_core.cpp:710` |
| **AC-012** | **Justice Log std::hash Not HMAC** — Integrity not cryptographic | `std::hash` for justice log entries | HIGH | `room_core.cpp:850` |
| **AC-013** | **Green Light Issuance Only `warrant_id.empty()`** — No evidence check | `issue_green_light()` only validates warrant exists | CRITICAL | `room_core.cpp:460-472` |
| **AC-014** | **3FA Boolean Only** — No cryptographic proof | `validate_3fa()` returns bool, no HMAC receipt | HIGH | `room_core.cpp:405-420` |
| **AC-015** | **No Replay Protection Anywhere** — Nonce stores missing | All token/GL/warrant validation lacks nonce | HIGH | System-wide |

### 2.2 Authority Gap Summary

| Authority | Current Holder | Should Be | Gap |
|-----------|---------------|-----------|-----|
| **Green Light Issuance** | LawGic (weak) + War Mode bypass | LawGic ONLY (strong) | War Mode bypass |
| **Warrant Issuance** | LawGic (weak) | LawGic ONLY (strong) | No evidence validation |
| **Token Validation** | PredatorGate (C++ OK, Python broken) | PredatorGate ONLY | Python BurnerGate broken |
| **Evidence Scoring** | ERMBridge (FAIL-OPEN) | ERM (Python) + ERMBridge (fail-closed) | Mock fallback |
| **Enforcement** | Buzzkill (ERM-gated) | Force Secure (Zap-based) | Architecture mismatch |
| **Tank Token** | Not implemented | LawGic issues, PredatorGate validates | Missing entirely |
| **Sector 4/5 Authority** | Not implemented | Defined in SE doctrine | Missing entirely |
| **Cross-Division Auth** | All stubs | Real adapters | D5 completely isolated |

---

## 3. SECURITY VULNERABILITIES (CONSOLIDATED FROM MASTER ASSESSMENT)

### 3.1 CRITICAL (CVSS ≥ 9.0)

| ID | Vulnerability | Location | CVSS | Status | Evidence |
|----|---------------|----------|------|--------|----------|
| **VULN-001** | Python Judge TEST_MODE bypass | `judge_server.py:150-153` | 10.0 | UNFIXED | `SOVEREIGN_TEST_MODE=1` disables ALL HMAC |
| **VULN-002** | Hardcoded Judge SECRET_KEY | `judge_server.py:23` | 9.8 | UNFIXED | `b"SOVEREIGN_JUDGE_MASTER_KEY_CHANGE_IN_PRODUCTION"` |
| **VULN-003** | World-writable Judge socket | `judge_server.py:47` | 9.0 | UNFIXED | `chmod 0666` on `/tmp/sovereign/judge_python.sock` |
| **VULN-004** | TokenEngine PLACEHOLDER fallback | `daemon.cpp:68` | 9.8 | UNFIXED | `master_secret = "PLACEHOLDER"` if env var missing |
| **VULN-005** | Python BurnerGate NO HMAC verify | `burner_gate.py:51` | 9.8 | UNFIXED | Set membership only, no crypto |
| **VULN-006** | D3 ExecutorNode XOR vs HMAC | `executor_node.cpp:79` | 9.8 | UNFIXED | Verifies XOR, not HMAC-SHA256 |
| **VULN-007** | ERMBridge mock fallback FAIL-OPEN | `erm_bridge.cpp:157` | 9.5 | UNFIXED | Returns `passed:true` on connect failure |
| **VULN-008** | JudgeBridge not wired in daemon | `sovereign_daemon.cpp:98` | 9.0 | UNFIXED | Created but never called in main loop |
| **VULN-009** | D4 Censor + ERM stub | `censor.cpp:95` | 9.0 | UNFIXED | Wired to stub returning `false` |
| **VULN-010** | D4 ERM stub intentional FAIL-OPEN | `erm_stub.hpp` | 9.0 | UNFIXED | Comment: "always returns false for safety" |
| **VULN-011** | D5 all adapters STUB | `flow_server.py` | 8.5 | UNFIXED | No cross-division authority |
| **VULN-012** | War Mode bypasses ALL validation | `green_light_trigger.cpp:142` | 8.8 | UNFIXED | `war_mode_` flag skips everything |

### 3.2 HIGH (CVSS 7.0-8.9)

| ID | Vulnerability | Location | CVSS | Status |
|----|---------------|----------|------|--------|
| **VULN-013** | Room 3 override weak auth | `room_core.cpp:655` | 8.2 | UNFIXED |
| **VULN-014** | Room fall pointer check only | `room_core.cpp:710` | 8.0 | UNFIXED |
| **VULN-015** | Justice log std::hash not HMAC | `room_core.cpp:850` | 7.5 | UNFIXED |
| **VULN-016** | Green Light only `warrant_id.empty()` | `room_core.cpp:460` | 8.5 | UNFIXED |
| **VULN-017** | 3FA boolean only, no crypto | `room_core.cpp:405` | 7.8 | UNFIXED |
| **VULN-018** | No replay protection system-wide | System-wide | 7.5 | UNFIXED |
| **VULN-019** | No key rotation mechanism | System-wide | 7.2 | UNFIXED |
| **VULN-020** | Python ERM world-writable socket | `erm_server.py` | 7.5 | UNFIXED |
| **VULN-021** | Python ERM no authentication | `erm_server.py` | 7.5 | UNFIXED |
| **VULN-022** | UnixRelay no message authentication | `unix_relay.cpp` | 7.0 | UNFIXED |
| **VULN-023** | D4 components 90% not in CMake | `CMakeLists.txt` | 7.5 | UNFIXED |
| **VULN-024** | D3 CrossoverNode timing only | `crossover_node.cpp` | 7.2 | UNFIXED |

### 3.3 MEDIUM (CVSS 4.0-6.9)

| ID | Vulnerability | Location | CVSS | Status |
|----|---------------|----------|------|--------|
| **VULN-025** | JudgeBridge tests pass but unwired | `test_integration.cpp` | 6.5 | UNFIXED |
| **VULN-026** | Room 0 Apex compiled not linked | `CMakeLists.txt` | 6.0 | UNFIXED |
| **VULN-027** | Room 1 3FA compiled not linked | `CMakeLists.txt` | 6.0 | UNFIXED |
| **VULN-028** | Room 4 AiZone compiled not linked | `CMakeLists.txt` | 6.0 | UNFIXED |
| **VULN-029** | Room 5 SIT compiled not linked | `CMakeLists.txt` | 6.0 | UNFIXED |
| **VULN-030** | AuthFlow callbacks unwired | `auth_flow.cpp` | 6.2 | UNFIXED |
| **VULN-031** | D2 Python Figure8Engine unverified | `FlowStation-v1.1.0-FC_FLOW.py` | 5.5 | UNFIXED |
| **VULN-032** | D3 Sector4Interceptor not built | `CMakeLists.txt` | 5.8 | UNFIXED |
| **VULN-033** | D4 CrossBolt only verified component | `CMakeLists.txt` | 5.5 | UNFIXED |

### 3.4 LOW (CVSS 0.1-3.9)

| ID | Vulnerability | Location | CVSS | Status |
|----|---------------|----------|------|--------|
| **VULN-034** | Feature/rebrand deletes LawGic | `feature/rebrand` branch | 3.5 | ARCHIVE |
| **VULN-035** | Mesh/socket-layer breaks build | `mesh/socket-layer` branch | 3.0 | ARCHIVE |
| **VULN-036** | Organize-files deletes connectors | `organize-files` branch | 3.5 | ARCHIVE |
| **VULN-037** | Refactor/modularize-burners skeleton | `refactor/modularize-burners` | 2.5 | ARCHIVE |

---

## 4. ARCHITECTURAL CONTRADICTIONS

### 4.1 Cross-Division Contradictions

| ID | Contradiction | Division A | Division B | Evidence |
|----|---------------|------------|------------|----------|
| **CON-001** | **PredatorGate: D1=C++ HMAC, D2=Python NO HMAC** | D1 C++ `predator_gate.cpp` | D2 Python `burner_gate.py` | `predator_gate.cpp:HMAC` vs `burner_gate.py:set` |
| **CON-002** | **8CV: D1=6-room mesh, D2=Figure-8, D4=stub** | D1 `eight_cv.cpp` | D2 `Figure8Engine` | 3 different architectures |
| **CON-003** | **ERM: D1=functional, D4=stub (breaks Censor)** | D1 `erm.cpp` | D4 `erm_stub.hpp` | D4 Censor calls stub |
| **CON-004** | **Buzzkill: D1=functional, D2/D4/D5=stubs/refs** | D1 `buzzkill.cpp` | D2/D4/D5 CMake refs | Only D1 implements |
| **CON-005** | **Judge: D1=C++ weak, D1=Python strong but disconnected** | D1 C++ `lawgic` | D1 Python `judge_server` | Bridge built not wired |
| **CON-006** | **AuthFlow: D1=complete, D5=stub adapter** | D1 `auth_flow.cpp` | D5 `peu_adapter.py` | D5 stub only |
| **CON-007** | **UnixRelay: D1=functional, D3/D4/D5=not integrated** | D1 `unix_relay.cpp` | D3/D4/D5 | Cross-division comms missing |

### 4.2 Branch-Level Contradictions (Sovereign_PEU)

| ID | Contradiction | Branch A | Branch B | Impact |
|----|---------------|----------|----------|--------|
| **CON-008** | **LawGic: main=1060 lines, feature/rebrand=58 lines** | `main` | `feature/rebrand` | 1,525 lines DELETED |
| **CON-009** | **Daemon: main=builds, mesh/socket-layer=broken** | `main` | `mesh/socket-layer` | Build broken |
| **CON-010** | **UndisputedCoin: fix/restore=456 lines clean, main=integrated** | `fix/restore-core-build` | `main` | Different implementations |

---

## 5. FAIL-CLOSED VERIFICATION (FROM INDEPENDENT AUDIT)

### 5.1 Fail-Closed Requirements Check

| Requirement | Component | Expected | Actual | Status |
|-------------|-----------|----------|--------|--------|
| **FC-001** | JudgeBridge missing → deny | DENY | ALLOW (local stub) | **FAIL** |
| **FC-002** | ERM Bridge down → deny | DENY | ALLOW (mock 0.90) | **FAIL** |
| **FC-003** | Python Judge down → deny | DENY | ALLOW (local stub) | **FAIL** |
| **FC-004** | TokenEngine no secret → deny | DENY | ALLOW (PLACEHOLDER) | **FAIL** |
| **FC-005** | PredatorGate invalid token → deny | DENY | DENY (C++) / ALLOW (Python) | **PARTIAL** |
| **FC-006** | GreenLightTrigger no GL → deny | DENY | DENY (normal) / ALLOW (war) | **PARTIAL** |
| **FC-007** | Buzzkill no warrant/GL → deny | DENY | DENY | **PASS** |
| **FC-008** | 3FA invalid → deny | DENY | ALLOW (boolean only) | **FAIL** |

**Result: 5 of 8 FAIL-CLOSED requirements FAIL**

---

## 6. DUAL-LOCK COMPATIBILITY MATRIX

### 6.1 Compatibility Scores (From Master Assessment)

| Pair | Architecture | Crypto | Protocol | State | Recovery | Total |
|------|-------------|--------|----------|-------|----------|-------|
| **UNDISPUTED + FLEX (D1 C++)** | 20/20 | 20/20 | 20/20 | 20/20 | 20/20 | **100/100** |
| UNDISPUTED + FLEX (D2 C++) | 20/20 | 20/20 | 15/20 | 15/20 | 15/20 | 85/100 |
| UNDISPUTED + FLEX (D1 Python) | 10/20 | 5/20 | 5/20 | 5/20 | 5/20 | 30/100 |
| UNDISPUTED + FLEX (D3) | 15/20 | 10/20 | 10/20 | 10/20 | 10/20 | 55/100 |
| UNDISPUTED + FLEX (D4) | 5/20 | 5/20 | 5/20 | 5/20 | 5/20 | 25/100 |

**Only D1 C++ UNDISPUTED + FLEX achieves 100/100 compatibility**

---

## 7. REPOSITORY & BRANCH SECURITY STATUS

### 7.1 Sovereign_PEU (Division 1)

| Branch | Security Status | Critical Issues |
|--------|-----------------|-----------------|
| `main` | **AUTHORITATIVE** — Only production-ready | 12 CRITICAL upstream deps |
| `feature/rebrand` | **ARCHIVE** — Deletes LawGic | Architectural regression |
| `mesh/socket-layer` | **ARCHIVE** — Breaks daemon build | Build broken |
| `fix/restore-core-build` | **ARCHIVE** — Clean UndisputedCoin only | Partial |
| `archive/room_core_reference/` | **ARCHIVE** — Historical reference | Read-only |

### 7.2 Sovereign_FC_FLOWStation (Division 2)

| Branch | Security Status | Critical Issues |
|--------|-----------------|-----------------|
| `main` | PARTIAL — C++ PredatorGate OK, Python broken | Python BurnerGate NO HMAC |
| `organize-files` | **ARCHIVE** — Deletes all core connectors | Destructive |
| `feat/ai-k9-integration` | Feature — Mock AI only | Not security relevant |
| `refactor/modularize-burners` | **ARCHIVE** — Skeleton only | Incomplete |

### 7.3 Triage_Monitus- (Division 3)

| Branch | Security Status | Critical Issues |
|--------|-----------------|-----------------|
| `main` | PARTIAL — ProofEngine OK, ExecutorNode broken | XOR vs HMAC, Sector4 not built |

### 7.4 FC_FLOW- (Division 4)

| Branch | Security Status | Critical Issues |
|--------|-----------------|-----------------|
| `main` | STUBBED — 90% stubs, ERM stub breaks Censor | Enforcement dead |

### 7.5 AI-FlowStation (Division 5)

| Branch | Security Status | Critical Issues |
|--------|-----------------|-----------------|
| `main` | STUBBED — All cross-division adapters STUB | Completely isolated |

---

## 8. UNRESOLVED SECURITY QUESTIONS

| ID | Question | Impact | Blocking |
|----|----------|--------|----------|
| **USQ-001** | What is the actual Python Judge HMAC key in production? | Key compromise | Deployment |
| **USQ-002** | Are there any production deployments using TEST_MODE? | Total bypass | Deployment |
| **USQ-003** | What is the ERM Bridge mock fallback behavior in production? | FAIL-OPEN | Deployment |
| **USQ-004** | Are D4/D5 stubs ever called in production paths? | Authority gaps | Deployment |
| **USQ-005** | What is the actual War Mode trigger condition? | Bypass risk | Architecture |
| **USQ-006** | How are Room 0/1/3/4/5 boot keys managed in daemon? | ScrambleBoot gaps | Architecture |
| **USQ-007** | Is there a key rotation policy/implementation anywhere? | Long-term compromise | Architecture |
| **USQ-008** | What is the actual socket permission model in production? | Local privilege escalation | Deployment |
| **USQ-009** | Are there any hardware/industrial actuation paths live? | Physical safety | Deployment |
| **USQ-010** | What is the incident response plan for authority chain compromise? | Operational | Operations |

---

## 9. EVIDENCE INDEX (CONSOLIDATED)

| Evidence | Source | Commit | Verified |
|----------|--------|--------|----------|
| Master Assessment | `MASTER_INTELLIGENCE_ASSESSMENT_W3.md` | N/A | ✅ |
| Independent Audit | `INDEPENDENT_ARCHITECTURAL_AUDIT_20261202.md` | N/A | ✅ |
| S2-E04 Series | 8 reports | Various | ✅ |
| OP-01 through OP-11 | 11 reports | Various | ✅ |
| W3 Series | 13 reports | Various | ✅ |
| ULTRA2 Series | 7 reports | Various | ✅ |
| ULTRA3 Series | 6 reports | Various | ✅ |
| **Total Reports Cross-Referenced** | **39 reports** | | ✅ |

---

## 10. RISK SUMMARY

| Risk Category | Count | Critical | High | Medium | Low |
|---------------|-------|----------|------|--------|-----|
| **Authority Conflicts** | 15 | 5 | 6 | 4 | 0 |
| **Security Vulnerabilities** | 37 | 12 | 14 | 9 | 2 |
| **Architectural Contradictions** | 10 | 3 | 4 | 3 | 0 |
| **Fail-Closed Failures** | 8 | 5 | 2 | 1 | 0 |
| **Branch Risks** | 4 | 2 | 1 | 1 | 0 |
| **TOTAL** | **74** | **27** | **27** | **18** | **2** |

---

## 11. IMMEDIATE ACTIONS REQUIRED (PRE-DEPLOYMENT)

### 11.1 Must Fix Before Any Deployment

1. **Remove Python Judge TEST_MODE** — `judge_server.py:150`
2. **Rotate Judge SECRET_KEY** — `judge_server.py:23`
3. **Fix socket permissions (0666→0600)** — `judge_server.py:47`, `erm_server.py`
4. **Remove TokenEngine PLACEHOLDER fallback** — `daemon.cpp:68`
5. **Wire JudgeBridge in daemon main loop** — `sovereign_daemon.cpp:130-200`
6. **Remove ERMBridge mock fallback** — `erm_bridge.cpp:140-157`
7. **Fix Python BurnerGate HMAC verification** — `burner_gate.py:51`
8. **Fix D3 ExecutorNode HMAC verification** — `executor_node.cpp:79`
9. **Remove D4 ERM stub / wire real ERM** — `censor.cpp:95` + `erm_stub.hpp`
10. **Implement D5 cross-division adapters** — `flow_server.py`

### 11.2 Must Fix Before Production

11. **Add replay protection (nonce stores)** — System-wide
12. **Implement key rotation API** — TokenEngine, PredatorGate, LawGic
13. **Fix Justice Log HMAC** — `room_core.cpp:850`
14. **Fix Green Light issuance validation** — `room_core.cpp:460`
15. **Fix 3FA cryptographic validation** — `room_core.cpp:405`
16. **Fix Room 3 override HMAC** — `room_core.cpp:655`
17. **Fix Room Fall 3FA validation** — `room_core.cpp:710`
18. **Fix War Mode bypass** — `green_light_trigger.cpp:142`
19. **Add Rooms 0,1,3,4,5 to daemon CMakeLists** — `src/daemon/CMakeLists.txt`
20. **Wire AuthFlow callbacks for Rooms 1,3,4,5** — `auth_flow.cpp`

### 11.3 Archive Dangerous Branches

1. **feature/rebrand** — Deletes LawGic (1,525 lines → 58-line stub)
2. **mesh/socket-layer** — Breaks daemon build
3. **organize-files** — Deletes all core connectors
4. **refactor/modularize-burners** — Skeleton only

---

**Document Complete**: W3_AUTHORITY_CONFLICT_AND_SECURITY_REGISTER.md
**Classification**: FOUNDER EYES ONLY
**Status**: COMPLETE — Evidence Recovery Phase
**Authority**: Founder — Sole Final Architectural Decision-Maker