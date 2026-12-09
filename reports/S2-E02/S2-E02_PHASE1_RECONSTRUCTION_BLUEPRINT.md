# S2-E02_PHASE1_RECONSTRUCTION_BLUEPRINT.md
## Mission S2-E02 — Phase 1 Reconstruction Blueprint

**Classification**: S2-E02 — Independent Correlation, Evidence Validation & Reconstruction Blueprint  
**Date**: 2026-12-02  
**Agent**: Nemotron 3 Ultra 550B A55B  
**Authority**: Founder — Sole Final Decision-Maker  
**Scope**: Phase 1 ONLY — Sovereign PEU Foundation Reconstruction  

---

## PHASE 1 OBJECTIVE

**Mission**: Reconstruct Sovereign PEU (Division 1) as the **authoritative governing foundation** of the entire architecture.

**Scope**: Division 1 (Sovereign_PEU) `main` branch only.  
**Duration**: 14 weeks (estimated)  
**Authority**: Founder — Phase 1 authorization only. No Phase 2/3 work authorized.

---

## PHASE 1 MISSIONS (Sequential, Bounded)

### PEU-001: Secure Authoritative Main Branch (Week 1)
**Objective**: Protect the authoritative `main` branch; neutralize `feature/rebrand` threat.

| Task | Owner | Duration | Acceptance Criteria |
|------|-------|----------|---------------------|
| 1.1 Verify `main` branch integrity | Recon | 1 day | `git log --oneline -1` shows 6957962; LawGic 1,060 lines intact |
| 1.2 Archive `feature/rebrand` branch | Recon | 1 day | Branch renamed to `feature/rebrand-ARCHIVED-DANGEROUS-20261202`; remote deleted |
| 1.3 Tag authoritative baseline | Recon | 1 day | `git tag -a PEU-AUTHORITATIVE-v1.0 -m "Phase 1 baseline: LawGic 1,060 lines intact"` |
| 1.4 Verify no LawGic regression | Recon | 1 day | `git diff main..feature/rebrand-ARCHIVED -- src/rooms/room2_lawgic/` shows 1,524 lines deleted |

**Dependencies**: None  
**Founder Gate**: Confirm `feature/rebrand` archived; `main` tagged  
**Rollback**: `git checkout main` (no changes to main)

---

### PEU-002: Production Hardening (Weeks 2-3)
**Objective**: Eliminate all critical security gaps in Python servers and C++ code.

| Task | Owner | Duration | Acceptance Criteria |
|------|-------|----------|---------------------|
| 2.1 Remove TEST_MODE default | Sec Eng | 2 days | `SOVEREIGN_TEST_MODE` default = '0'; env var required to enable; CI fails if TEST_MODE=1 |
| 2.2 Move SECRET_KEY to env var | Sec Eng | 2 days | `SECRET_KEY` removed from `judge_server.py`; read from `SOVEREIGN_JUDGE_KEY` env var; startup fails if unset |
| 2.3 Socket permissions 0600 | Sec Eng | 1 day | `os.chmod(socket_path, 0o600)` in `judge_server.py` and `erm_server.py`; systemd service user created |
| 2.4 HMAC Justice Log | Sec Eng | 3 days | `justice_log()` uses HMAC-SHA256 with session key; `std::hash` removed; tests pass |
| 2.5 Replay Protection (Nonce Store) | Sec Eng | 3 days | Nonce store with 5-min TTL in JudgeServer/ERM Server; LRU cache (10k entries); replay detection test passes |
| 2.6 Socket Permissions 0600 + Service User | Sec Eng | 2 days | Systemd service users `sovereign-judge`, `sovereign-erm`; sockets owned by service user; 0600 perms |
| 2.7 Hardcoded Key Removal | Sec Eng | 1 day | `SECRET_KEY` removed from source; read from `SOVEREIGN_JUDGE_KEY` env; CI fails if hardcoded key detected |
| 2.8 Master Key Env Var | Sec Eng | 1 day | `SOVEREIGN_MASTER_KEY` env var required; generated at deployment; rotation documented |

**Dependencies**: PEU-001 complete  
**Founder Gate**: Security audit pass (all 7 hardening items verified)  
**Rollback**: `git revert` individual commits; Python servers can run with TEST_MODE=1 temporarily

---

### PEU-003: Complete Daemon Wiring — All 6 Rooms (Weeks 4-6)
**Objective**: Wire all 6 rooms into `sovereign_daemon`; compile into single daemon binary.

| Task | Owner | Duration | Acceptance Criteria |
|------|-------|----------|---------------------|
| 3.1 Adopt Modern CMake | Build Eng | 3 days | CMake 3.16+; subdirectories (src/, tests/, examples/, transport/); `enable_testing()`; `CMAKE_POSITION_INDEPENDENT_CODE ON` |
| 3.2 Wire Room 0 (SOC) | C++ Eng | 5 days | Room 0 compiled into daemon; `Room0` + `Room0SOC` constructed; threat radar, fuel line, transfer service operational |
| 3.3 Wire Room 1 (3FA Cert) | C++ Eng | 5 days | Room 1 compiled; 3FA cert gate structure; TCP+AEAD at edge; Unix socket to Room 0 |
| 3.4 Wire Room 3 (Retribution) | C++ Eng | 5 days | Room 3 compiled; RetributionMode (STANDBY/ACTIVE/WAR/COMMANDING); UnresolvedTarget tracking |
| 3.5 Wire Room 4 (AiZone) | C++ Eng | 5 days | Room 4 compiled; AiZone threat acquisition; tank doctrine; threat locator |
| 3.6 Wire Room 5 (SIT) | C++ Eng | 5 days | Room 5 compiled; SIT Doom Squad; honeypot deployment; Commander auth |
| 3.7 Daemon Main Loop Integration | C++ Eng | 5 days | All 6 rooms constructed in `sovereign_daemon.cpp`; proper destruction order (LIFO); signal handlers |
| 3.8 CMake Integration | Build Eng | 3 days | All rooms in `src/daemon/CMakeLists.txt`; `sovereign` executable builds; `ctest --output-on-failure` passes |

**Dependencies**: PEU-002 complete  
**Founder Gate**: All 6 rooms compile into daemon; `sovereign` binary starts; `ctest` 23/23 pass  
**Rollback**: `git revert` CMake changes; main branch unchanged

---

### PEU-004: JudgeBridge → Python JudgeServer Wiring (Weeks 7-8)
**Objective**: Wire C++ LawGic → Python JudgeServer via Unix socket for real Green Light flow.

| Task | Owner | Duration | Acceptance Criteria |
|------|-------|----------|---------------------|
| 4.1 Deploy Python JudgeServer | DevOps | 2 days | `judge_server.py` runs as systemd service; socket at `/tmp/sovereign/judge_python.sock`; PING responds |
| 4.2 Deploy Python ERM Server | DevOps | 1 day | `erm_server.py` runs as systemd service; socket at `/tmp/sovereign/erm.sock` |
| 4.3 Wire JudgeBridge in Daemon | C++ Eng | 3 days | `JudgeBridge` constructed in daemon; `request_ruling()` → Unix socket → Python JudgeServer → HMAC ruling → broadcast |
| 4.4 JudgeBridge Health Check | C++ Eng | 1 day | `judge_alive()` PING works; timeout handling; reconnection logic |
| 4.4.1 JSON Protocol Hardening | C++ Eng | 2 days | Replace hand-rolled JSON with nlohmann/json; schema validation; fuzz test |
| 4.5 End-to-End GL Flow Test | QA | 3 days | Full flow: 3FA → LawGic → JudgeBridge → JudgeServer → HMAC ruling → GL broadcast → Buzzkill executes |

**Dependencies**: PEU-003 complete; Python servers deployed  
**Founder Gate**: End-to-end Green Light flow verified with evidence (logs, HMAC signatures)  
**Rollback**: JudgeBridge can fall back to STUB mode (local deny) if Python unavailable

---

### PEU-005: Security Hardening (Weeks 9-10)
**Objective**: Complete security hardening beyond PEU-002.

| Task | Owner | Duration | Acceptance Criteria |
|------|-------|----------|---------------------|
| 5.1 HMAC Justice Log | Sec Eng | 3 days | `justice_log()` uses HMAC-SHA256 with session key; `std::hash` removed; tamper detection test passes |
| 5.2 Replay Protection (Nonce Store) | Sec Eng | 3 days | Nonce store with 5-min TTL in JudgeServer/ERM Server; LRU cache (10k entries); replay detection test passes |
| 5.3 Constant-Time Comparisons | Sec Eng | 2 days | HMAC verification uses constant-time comparison; timing attack test passes |
| 5.4 Key Rotation Framework | Sec Eng | 3 days | Key rotation API; automatic rotation every 90 days; audit log entry |
| 5.5 Audit Log Integrity (HMAC Chain) | Sec Eng | 2 days | Immutable audit log with HMAC-SHA256 chain; daily rotation; tamper detection test |
| 5.6 Constant-Time HMAC Verify | Sec Eng | 2 days | `CRYPTO_VERIFY` (libsodium) or constant-time memcmp for all HMAC comparisons |

**Dependencies**: PEU-002, PEU-004 complete  
**Founder Gate**: Security audit pass (penetration test scope: local privilege escalation, socket hijack, replay)  
**Rollback**: Individual feature flags; can disable hardening per-component

---

### PEU-006: Compile & Wire Rooms 0,1,3,4,5 (Weeks 11-13)
**Objective**: All 6 rooms operational in daemon main loop.

| Task | Owner | Duration | Acceptance Criteria |
|------|-------|----------|---------------------|
| 6.1 Room 0 SOC Integration | C++ Eng | 5 days | Room 0 active in daemon; threat radar L1-L5; GL consensus threshold; verdict feed; warrant tracker; 3FA panel; AVP self-destruct |
| 6.2 Room 1 (3FA Cert) | C++ Eng | 3 days | Room 1 compiled; 3FA cert gate; TCP+AEAD at edge; Unix socket to Room 0 |
| 6.3 Room 3 (Retribution) | C++ Eng | 3 days | Room 3 compiled; RetributionMode; UnresolvedTarget; command doctrine |
| 6.4 Room 4 (AiZone) | C++ Eng | 3 days | Room 4 compiled; tank doctrine; threat locator |
| 6.5 Room 5 (SIT) | C++ Eng | 3 days | Room 5 compiled; SIT Doom Squad; honeypot; Commander auth |
| 6.6 Daemon Main Loop Health Checks | C++ Eng | 3 days | All 6 rooms heartbeat; Room 0 monitors; Room Fall detection; TuRF lateral mover logic |
| 6.7 ScrambleBoot Integration | C++ Eng | 2 days | Boot hardening; key distribution; MDM detection; mesh rotation; War Mode |

**Dependencies**: PEU-003, PEU-005 complete  
**Founder Gate**: All 6 rooms operational in daemon; `ctest` 23/23 pass; mesh bench runs  
**Rollback**: Individual room disable flags; can run subset

---

### PEU-007: Integration Test — Full Green Light Flow (Weeks 14-15)
**Objective**: End-to-end verification of Green Light flow with evidence.

| Task | Owner | Duration | Acceptance Criteria |
|------|-------|----------|---------------------|
| 7.1 3FA Validation Test | QA | 2 days | TOTP + Undisputed + Flex → GRANTED ruling; missing factor → DENIED |
| 7.2 Warrant + GL → Buzzkill | QA | 2 days | Warrant issued → GL issued → Buzzkill executes (STRIKE/STUN/ZAP/NUKE) |
| 7.3 Zero-Tolerance Test | QA | 1 day | IncidentType (ROOM_FALL, ACCOUNT_TAKEOVER) → Buzzkill executes without warrant |
| 7.4 Room Fall Test | QA | 2 days | TuRF alert → Swarm R3/R5 → Shard contribution |
| 7.5 War Mode Test | QA | 2 days | ScrambleBoot rotation → Mesh rekey → War Mode broadcast |
| 7.6 JudgeServer PING | QA | 1 day | Health check responds; mode reported (test/production) |
| 7.7 Evidence Package Generation | QA | 2 days | All test logs, HMAC signatures, timestamps, HMAC chain exported |

**Dependencies**: PEU-006 complete  
**Founder Gate**: All 7 integration tests pass; evidence package delivered  
**Rollback**: Individual test disable flags

---

### PEU-008: Documentation & Evidence Package (Week 14)
**Objective**: Complete evidence package for Founder Phase 1 Gate review.

| Task | Owner | Duration | Acceptance Criteria |
|------|-------|----------|---------------------|
| 8.1 Architecture Documentation | Doc Eng | 2 days | Component diagrams, authority chains, dependency maps |
| 8.2 API Documentation | Doc Eng | 2 days | JudgeBridge, ERM Bridge, GreenLightTrigger, UnixRelay APIs |
| 8.3 Test Results Compilation | QA | 1 day | All test logs, benchmarks, HMAC signatures, timestamps |
| 8.4 Security Audit Report | Sec Eng | 2 days | Penetration test results, hardening verification, open risks |
| 8.5 Deployment Guide | DevOps | 2 days | Systemd services, env vars, socket paths, rotation procedures |
| 8.6 Evidence Package Assembly | Lead | 1 day | Single ZIP with all artifacts; SHA-256 manifest |

**Dependencies**: PEU-007 complete  
**Founder Gate**: Evidence package delivered to `/sdcard/Download/`; Founder signs Phase 1 Gate  
**Rollback**: N/A (documentation only)

---

## PHASE 1 GATE — ACCEPTANCE CRITERIA

| # | Criterion | Verification Method | Status Required |
|---|-----------|---------------------|-----------------|
| 1 | LawGic Judge authoritative on `main` (1,060+ lines) | `wc -l src/rooms/room2_lawgic/room_core.cpp` | ≥ 1,060 lines |
| 2 | Python JudgeServer issuing HMAC rulings | `curl unix:///tmp/sovereign/judge_python.sock -d '{"type":"PING"}'` | `{"status":"alive","mode":"production"}` |
| 3 | 6-room daemon operational | `./sovereign` starts; all 6 rooms `is_running()=true` | 6 rooms ALIVE |
| 4 | Buzzkill enforcement: warrant+GL required | `test_buzzkill.cpp` | 100% pass |
| 5 | Security hardening complete | Security audit checklist | All 7 items PASS |
| 6 | Green Light flow: C++→Python→C++ | Integration test logs | HMAC ruling + GL broadcast verified |
| 7 | Security hardening | Security audit | All 7 items PASS |
| 8 | All tests passing | `ctest --output-on-failure` | 23/23 PASS (CensorTest known fail) |

**Phase 1 Gate Decision**: Founder signs `PHASE1_GATE_ACCEPTANCE.md` or requests revisions.

---

## PHASE 1 RISK REGISTER (Top 10)

| Risk ID | Risk | Likelihood | Impact | Mitigation | Contingency |
|---------|------|------------|--------|------------|-------------|
| P1R-01 | D1 feature/rebrand accidentally merged | LOW | CRITICAL | Archive branch; CI blocks merge | `git revert` + tag restore |
| P1R-02 | Python JudgeServer deployment fails | MEDIUM | HIGH | systemd service template; health checks | Fallback to STUB mode |
| P1R-03 | CMake migration breaks build | MEDIUM | HIGH | Incremental adoption; CI on every commit | Revert CMakeLists.txt |
| P1R-04 | JudgeBridge JSON parsing fragile | MEDIUM | HIGH | Use nlohmann/json; schema validation; fuzz test | Fallback STUB mode |
| P1R-05 | Room 1/3/4/5 compilation failures | MEDIUM | HIGH | Incremental wiring; per-room CI | Disable room in CMake |
| P1R-05 | Python JudgeServer deployment fails | MEDIUM | HIGH | systemd service template; health checks | Fallback to STUB mode |
| P1R-06 | Security hardening breaks tests | LOW | MEDIUM | Incremental hardening; test after each | Revert hardening commit |
| P1R-07 | JudgeBridge JSON parsing breaks | MEDIUM | HIGH | nlohmann/json + schema validation | Fallback STUB mode |
| P1R-08 | Hardware provisioning delay | MEDIUM | HIGH | Cloud ARM64 fallback; local dev | Delay Phase 1 start |
| P1R-09 | GitHub push auth unresolved | HIGH | BLOCKER | Founder provides PAT/SSH | Manual git push |
| P1R-10 | CTest integration test failures | MEDIUM | MEDIUM | Isolate flaky tests; fix root cause | Disable flaky tests temporarily |

---

## RESOURCE REQUIREMENTS (Phase 1)

| Resource | Quantity | Specification | Notes |
|----------|----------|---------------|-------|
| **C++ Engineers** | 2 FTE | Senior (C++20, OpenSSL, libsodium, CMake) | Core architecture |
| **Python Engineers** | 1 FTE | Senior (asyncio, socket, hmac, pytest) | Judge/ERM servers |
| **Security Engineer** | 1 FTE | Senior (OpenSSL, libsodium, hardening) | PEU-002, 005 |
| **Build/DevOps** | 0.5 FTE | Senior (CMake, CTest, systemd, CI) | Build system, deployment |
| **QA/Test** | 0.5 FTE | Mid (CTest, pytest, integration) | Test execution |
| **Hardware** | 2 units | ARM64 (dev) + 1 GPU | Dev + test targets |
| **Storage** | 50 GB | NVMe SSD | Build artifacts, logs |
| **Network** | LAN | Isolated VLAN | No internet required for core dev |

---

## DELIVERABLES (Phase 1)

| # | Deliverable | Format | Location |
|---|-------------|--------|----------|
| 1 | PEU_RECONNAISSANCE_REPORT.md | Markdown | `/reports/` + `/sdcard/Download/` |
| 2 | PEU-001 through PEU-008 completion reports | Markdown | `/reports/` |
| 3 | Architecture Documentation | Markdown + Mermaid | `/docs/architecture/` |
| 4 | API Documentation | Markdown + OpenAPI | `/docs/api/` |
| 5 | Test Results | JUnit XML + Markdown | `/test-results/` |
| 7 | Security Audit Report | Markdown | `/reports/security/` |
| 8 | Deployment Guide | Markdown | `/docs/deployment/` |
| 9 | Evidence Package | ZIP + SHA-256 manifest | `/sdcard/Download/` |

---

## PHASE 1 COMPLETION CHECKLIST

- [ ] PEU-001: Main branch secured; feature/rebrand archived
- [ ] PEU-002: Production hardening complete (7 items)
- [ ] PEU-003: 6-room daemon wiring complete
- [ ] PEU-004: JudgeBridge → JudgeServer wired
- [ ] PEU-005: Security hardening complete
- [ ] PEU-006: All 6 rooms operational
- [ ] PEU-007: Integration tests pass (7/7)
- [ ] PEU-008: Evidence package delivered
- [ ] Founder signs Phase 1 Gate Acceptance
- [ ] Phase 2 authorized

---

## PHASE 1 BLUEPRINT COMPLETE

**Total Estimated Duration**: 14 weeks  
**Critical Path**: PEU-001 → PEU-002 → PEU-003 → PEU-004 → PEU-005 → PEU-006 → PEU-007 → PEU-008  
**Founder Gates**: 2 (Post-PEU-001 archive; Post-PEU-008 Phase 1 Gate)  
**Rollback Strategy**: Git revert per-mission; main branch never modified until Gate pass  

**Awaiting Founder Authorization to Execute PEU-001.**

---

*End of Phase 1 Reconstruction Blueprint*