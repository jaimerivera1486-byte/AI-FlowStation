# SECURITY_FINDINGS_REGISTER.md
## PEU-P4-000 — Security Findings Register

**Mission:** PEU-P4-000 — Reconstruction Preservation & Authority Charter  
**Date:** 2026-12-05  
**Authority:** Founder — Juan Jaime Rivera Zamorano  

---

## 1. SECURITY FINDINGS REGISTER

| Finding ID | Vulnerability | Location | Severity | Evidence | Attack/Failure Condition | Authority Boundary Affected | Existing Mitigation | Proposed Remediation | Required Tests | Confidence | Founder Approval Required |
|------------|---------------|----------|----------|----------|--------------------------|----------------------------|---------------------|---------------------|----------------|------------|---------------------------|
| **SEC-001** | Python Judge `TEST_MODE` bypasses ALL HMAC validation | `python/sovereign/judge_server.py:26,150-153` | CRITICAL | `SOVEREIGN_TEST_MODE=1` disables ALL HMAC validation | Any attacker with `SOVEREIGN_TEST_MODE=1` env var bypasses all crypto | Judge authority — sole GL issuer | None | Remove `TEST_MODE` entirely | Unit test with `TEST_MODE=1` must fail | HIGH | YES (FD-006) |
| **SEC-002** | Hardcoded `SECRET_KEY` in Python Judge source | `judge_server.py:23` | CRITICAL | `b"SOVEREIGN_JUDGE_MASTER_KEY_CHANGE_IN_PRODUCTION"` in source | Key compromise → all Judge signatures forgeable | Judge authority — signing key | None | Externalize to env var / vault | Secret rotation test | HIGH | YES (FD-007) |
| **SEC-003** | Python Judge/ERM sockets world-writable (0666) | `judge_server.py:47`, `erm_server.py:51` | CRITICAL | `os.chmod(socket_path, 0o666)` | Local user connects → issues rulings / scores evidence | Judge/ERM authority | None | Change to `0o700` | Socket perm test | HIGH | YES (FD-007) |
| **SEC-004** | Python ERM mock fallback returns PASS on connection failure | `erm_bridge.cpp:140-157` | CRITICAL | Returns `{"score":0.90,"passed":true}` on connect failure | Evidence scoring bypassed → warrants issued without evidence | ERM authority / warrant chain | None | Fail closed on connection failure | Connection failure test | HIGH | YES |
| **SEC-005** | LawGic `validate_3fa()` uses boolean flags only (no crypto) | `room2_lawgic/room_core.cpp:405-420` | CRITICAL | `bool ok = s.totp_passed && s.undisputed_received && s.flex_received` | 3FA bypass → warrants/GLs issued without crypto proof | LawGic authority — sole GL issuer | None | Call `TokenEngine::verify_flex()` + UndisputedCoin HMAC verify | 3FA crypto test vectors | HIGH | YES |

### 4.2 High Severity Vulnerabilities

| Finding ID | Vulnerability | Location | Severity | Evidence | Attack/Failure Condition | Authority Boundary Affected | Existing Mitigation | Proposed Remediation | Required Tests | Confidence | Founder Approval Required |
|------------|---------------|----------|----------|----------|--------------------------|----------------------------|---------------------|---------------------|----------------|------------|---------------------------|
| **SEC-006** | GreenLightTrigger War Mode bypasses ALL validation | `green_light_trigger.cpp:173-179` | HIGH | `if (war_mode_) { on_buzzkill_(gl, empty_warrant); return; }` | War Mode → Buzzkill fires without warrant/GL | GreenLightTrigger / Buzzkill | None | Remove War Mode bypass | War mode test must fail closed | HIGH | YES |
| **SEC-006b** | GreenLightTrigger validates only structural fields (no signature verify) | `green_light_trigger.cpp:236-249` | HIGH | `gl.valid()` checks fields only; no `judge_signature` HMAC verify | Forged GL → Buzzkill execution | GreenLightTrigger / Buzzkill | None | Verify `judge_signature` HMAC on both Warrant & GL | Signature forgery test | HIGH | YES |
| **SEC-007** | ERM Bridge mock fallback returns passing score | `erm_bridge.cpp:140-157` | HIGH | Returns `{"score":0.90,"passed":true}` on connect failure | Evidence scoring bypassed → warrants issued without evidence | ERM authority / warrant chain | None | Fail closed on connection failure | Connection failure test | HIGH | YES |
| **SEC-008** | LawGic `process_room3_override()` only checks `auth_token.empty()` | `room2_lawgic/room_core.cpp` | HIGH | No crypto validation of override token | Unauthorized override → Judge probation bypass | LawGic authority | None | Require valid auth token HMAC | Override token forgery test | HIGH | YES |
| **SEC-008b** | Justice logging uses `std::hash` (not HMAC) | `room2_lawgic/room_core.cpp` | HIGH | `std::hash<std::string> hasher; size_t h = hasher(core + room_name_)` | Log tampering undetectable | Justice log integrity | None | Use HMAC-SHA256 with session key | Log tampering detection test | HIGH | YES |
| **SEC-009** | Python Judge/ERM sockets world-writable (0666) | `judge_server.py:47`, `erm_server.py:51` | HIGH | `os.chmod(socket_path, 0o666)` | Local user connects → issues rulings / scores evidence | Judge/ERM authority | None | Change to `0o700` | Socket perm test | HIGH | YES (FD-007) |

### 4.3 Medium Severity Vulnerabilities

| Finding ID | Vulnerability | Location | Severity | Evidence | Attack/Failure Condition | Authority Boundary Affected | Existing Mitigation | Proposed Remediation | Required Tests | Confidence | Founder Approval Required |
|------------|---------------|----------|----------|----------|--------------------------|----------------------------|---------------------|---------------------|----------------|------------|---------------------------|
| **SEC-010** | FCFlowCore `mint_token()` REGRESSION: `factor_two=true` at mint, `simple_hash()` | `fc_flow_core.cpp:97-120` | MEDIUM | `factor_two=true` at mint; `simple_hash()` deterministic | FlexToken 2-factor bypassed | FlexToken integrity | None | Use `TokenEngine::mint_flex()` | FlexToken 2-factor test vectors | MEDIUM | YES |
| **SEC-011** | Triage ExecutorNode uses XOR instead of HMAC for proof verification | `executor_node.cpp:71-91` | MEDIUM | `expected_signature[i] = witness_a.undisputed_coin[i] ^ witness_b.challenge_hash[i]` | ProofEngine=HMAC, ExecutorNode=XOR mismatch | Triage Dual Lock | None | Fix ExecutorNode to use HMAC (align with ProofEngine) | HMAC vs XOR test vectors | MEDIUM | YES |
| **SEC-012** | Triage ProofEngine uses HMAC but ExecutorNode uses XOR | `monitus_proof_engine.cpp` vs `executor_node.cpp` | MEDIUM | Crypto mismatch — tests pass only with constructed XOR | Dual Lock broken | Triage Dual Lock | None | Fix ExecutorNode to use HMAC (align with ProofEngine) | HMAC vs XOR test vectors | MEDIUM | YES |
| **SEC-013** | `test_room2.cpp` (36 LawGic tests) not in CMakeLists.txt | `tests/CMakeLists.txt` | MEDIUM | Local fix exists in working tree | 36 LawGic tests never run | LawGic test coverage | Local fix in working tree | Commit `tests/CMakeLists.txt` fix | Test suite execution | MEDIUM | YES (FD-004) |
| **SEC-014** | 5/6 rooms compiled but NOT LINKED in daemon | `src/daemon/CMakeLists.txt` | MEDIUM | Only Room 2 linked in `sovereign_daemon` | 83% of architecture inactive | Architecture completeness | None | Link all 6 rooms/sectors | Daemon startup test | MEDIUM | YES (FD-015) |
| **SEC-015** | JudgeBridge/ERMBridge built but not wired in daemon | `sovereign_daemon.cpp` | MEDIUM | Created but never called in main loop | Python services disconnected | Judge/ERM connectivity | None | Wire in daemon main loop | Integration test | MEDIUM | YES |
| **SEC-016** | UnixRelay has no auth/encryption/replay protection | `unix_relay.cpp` | MEDIUM | Raw AF_UNIX sockets, no AEAD/HKDF/NonceStore | Transport naked | Transport security | `mesh/socket-layer` branch has solution | Integrate mesh/socket-layer | Transport security test | MEDIUM | YES |
| **SEC-017** | 8CV tick scheduler missing (counter only) | `eight_cv.cpp` | MEDIUM | Architecture claims 8-core at 3.7Hz; only counter exists | Architecture claim false | 8CV timing | None | Implement 8CV tick scheduler | 8-core 3.7Hz test | MEDIUM | YES (FD-013) |
| **SEC-018** | AV_IN/AV_OUT empty (0 bytes) | `src/core/av_in.cpp`, `av_out.cpp` | MEDIUM | 0-byte files | TuRF sector zero protection missing | TuRF / recovery | None | Implement AV_IN/AV_OUT | TuRF sector zero test | MEDIUM | YES (FD-014) |
| **SEC-018b** | FC_FLOW D4 ERM stub breaks Censor | `erm_stub.hpp:11` | MEDIUM | `has_warrant() → false`, `has_green_light() → false` | Censor non-functional | Division 4 enforcement | None | Replace ERM stub with real ERM | Censor enforcement test | MEDIUM | YES (FD-011) |
| **SEC-019** | FC_FLOW S0-S6 all stubs | `core_engine/include/fc_flow/sectors/s*.hpp` | MEDIUM | All sector headers are stubs | Division 4 non-functional | Division 4 completeness | None | Implement S0-S6 sectors | Sector boot test | MEDIUM | YES |
| **SEC-020** | Censor 4 variants — no canonical version | `censor.cpp`, `.bak`, `.simple`, `.backup` | MEDIUM | 4 divergent implementations | Architectural confusion | Division 4 enforcement | None | Consolidate to 1 canonical | Censor variant test | MEDIUM | YES |
| **SEC-021** | FC_FLOW S0-S6 all stubs | `core_engine/include/fc_flow/sectors/s*.hpp` | MEDIUM | All sector headers are stubs | Division 4 non-functional | Division 4 completeness | None | Implement S0-S6 sectors | Sector boot test | MEDIUM | YES |
| **SEC-022** | D4 ERM stub breaks Censor | `erm_stub.hpp:11` | MEDIUM | `has_warrant() → false`, `has_green_light() → false` | Censor non-functional | Division 4 enforcement | None | Replace ERM stub with real ERM | Censor enforcement test | MEDIUM | YES (FD-011) |
| **SEC-023** | D4 S0-S6 all stubs | `core_engine/include/fc_flow/sectors/s*.hpp` | MEDIUM | All sector headers are stubs | Division 4 non-functional | Division 4 completeness | None | Implement S0-S6 sectors | Sector boot test | MEDIUM | YES |
| **SEC-024** | Censor 4 variants — no canonical version | `censor.cpp`, `.bak`, `.simple`, `.backup` | MEDIUM | 4 divergent implementations | Architectural confusion | Division 4 enforcement | None | Consolidate to 1 canonical | Censor variant test | MEDIUM | YES |
| **SEC-025** | Triage "all tests passing (6/6)" unverified | `e284ce6` commit | MEDIUM | No test artifacts found | Claim unverified | Triage test coverage | None | Execute test suite | Test suite execution | MEDIUM | YES |
| **SEC-026** | "900,867 attacks blocked (100%)" unverified | `87bcda5` commit | MEDIUM | No test artifacts found | Claim unverified | Triage security claim | None | Reproduce torture test | Test reproduction | MEDIUM | YES |
| **SEC-027** | "20-second torture test" unverified | `87bcda5` commit | MEDIUM | No test artifacts found | Claim unverified | Triage security claim | None | Reproduce torture test | Test reproduction | MEDIUM | YES |

### 4.4 Low Severity / Informational

| Finding ID | Vulnerability | Location | Severity | Evidence | Notes |
|------------|---------------|----------|----------|-------|
| **SEC-027** | 8CV counter only (no scheduler) | `eight_cv.cpp` | LOW | Architecture claims 8-core at 3.7Hz; only counter exists |
| **SEC-028** | AV_IN/AV_OUT empty (0 bytes) | `src/core/av_in.cpp`, `av_out.cpp` | LOW | TuRF sector zero protection missing |
| **SEC-029** | FC_FLOW Censor 4 variants | `censor.cpp`, `.bak`, `.simple`, `.backup` | LOW | 4 divergent implementations |
| **SEC-030** | FC_FLOW S0-S6 all stubs | `core_engine/include/fc_flow/sectors/s*.hpp` | LOW | All sector headers are stubs |
| **SEC-031** | FC_FLOW advanced enforcement all stubs | `blackseal.cpp`, `react.cpp`, `reflex.cpp`, `crossbolt.cpp` | LOW | All stubs |
| **SEC-032** | 8CV counter only (no scheduler) | `eight_cv.cpp` | LOW | Architecture claims 8-core at 3.7Hz; only counter exists |
| **SEC-033** | AV_IN/AV_OUT empty (0 bytes) | `src/core/av_in.cpp`, `av_out.cpp` | LOW | TuRF sector zero protection missing |
| **SEC-034** | test_room2.cpp not in CMakeLists (local fix exists) | `tests/CMakeLists.txt` | LOW | Local fix in working tree |
| **SEC-035** | Dangerous branches not archived | `feature/rebrand`, `mesh/socket-layer`, `organize-files` | LOW | Archive before reconstruction |

---

## 2. SECURITY FINDINGS SUMMARY

| Severity | Count |
|---------|-------|
| **CRITICAL** | 5 |
| **HIGH** | 5 |
| **MEDIUM** | 13 |
| **LOW** | 8 |
| **TOTAL** | 31 |

---

## 3. REMEDIATION PRIORITY MATRIX

| Priority | Findings | Action |
|----------|----------|--------|
| **P0 — IMMEDIATE** | SEC-001 through SEC-005 | Fix before any reconstruction |
| **P1 — WEEK 1** | SEC-006 through SEC-009 | Fix before reconstruction |
| **P2 — WEEK 2-3** | SEC-010 through SEC-018 | Fix during reconstruction |
| **P3 — WEEK 3-4** | SEC-010 through SEC-026 | Fix during reconstruction |
| **P4 — POST** | SEC-027 through SEC-035 | Technical debt |

---

## 4. FOUNDER DECISIONS REQUIRED (Security)

| Decision ID | Decision | Options | Recommendation |
|-------------|----------|---------|----------------|
| **FD-006** | Remove Python Judge `TEST_MODE`? | Yes / No | **Yes** — Critical security |
| **FD-007** | Externalize Python Judge `SECRET_KEY`? | Yes / No | **Yes** — Critical security |
| **FD-007b** | Fix Python socket permissions (0666→0700)? | Yes / No | **Yes** — Critical security |
| **FD-007c** | Remove ERM Bridge mock fallback? | Yes / No | **Yes** — Critical security |
| **FD-007d** | Remove GreenLightTrigger War Mode bypass? | Yes / No | **Yes** — Critical security |
| **FD-004** | Commit `tests/CMakeLists.txt` (test_room2)? | Yes / No | **Yes** — Restores 36 LawGic tests |
| **FD-005** | Commit `censor.cpp` local changes? | Yes / No | **Yes** — Security hardening |
| **FD-011** | Replace D4 ERM stub with real ERM? | Yes / No | **Yes** — Censor non-functional |
| **FD-012** | Fix ExecutorNode XOR→HMAC? | Yes / No | **Yes** — Align with ProofEngine |
| **FD-013** | Implement 8CV Tick Scheduler? | Yes / No | **Yes** — Core architecture claim |
| **FD-014** | Implement AV_IN / AV_OUT? | Yes / No | **Yes** — TuRF missing |
| **FD-015** | Link all 6 rooms in daemon? | Yes / No | **Yes** — 5/6 disconnected |

---

*Prepared by: PEU-P4-000 Security Agent*  
*Date: 2026-12-05*  
*Authority: Founder — Juan Jaime Rivera Zamorano*  
*File: `/root/FlowStation-CommandCenter/repos/AI-FlowStation/docs/missions/PEU-P4-000/SECURITY_FINDINGS_REGISTER.md`*