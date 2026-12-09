# S2-E02_ACCEPTANCE_CRITERIA.md
## Mission S2-E02 — Acceptance Criteria Register

**Classification**: S2-E02 — Independent Correlation, Evidence Validation & Reconstruction Blueprint  
**Date**: 2026-12-02  
**Agent**: Nemotron 3 Ultra 550B A55B  
**Authority**: Founder — Sole Final Decision-Maker  

---

## ACCEPTANCE CRITERIA FRAMEWORK

Each acceptance criterion follows the format:
- **AC-ID**: Unique identifier
- **Phase**: Phase 1 / 2 / 3
- **Mission**: Related mission ID
- **Criterion**: Measurable, testable condition
- **Verification Method**: How to verify
- **Pass Condition**: Exact pass threshold
- **Evidence Required**: Artifacts to produce
- **Owner**: Responsible role
- **Gate**: Which Founder gate this unlocks

---

## PHASE 1 ACCEPTANCE CRITERIA (Sovereign PEU Foundation)

### AC-P1-001: Authoritative Main Branch Secured
- **Phase**: 1
- **Mission**: PEU-001
- **Criterion**: `main` branch is authoritative; `feature/rebrand` archived; LawGic 1,060+ lines intact
- **Verification Method**: 
  1. `git log --oneline -1` shows commit 6957962 on main
  2. `git branch -a` shows `feature/rebrand-ARCHIVED-DANGEROUS-20261202` (not `feature/rebrand`)
  3. `wc -l src/rooms/room2_lawgic/room_core.cpp` ≥ 1060
  4. `wc -l src/rooms/room2_lawgic/room_core.h` ≥ 464
- **Pass Condition**: All 4 checks pass
- **Evidence Required**: Git log output, line counts, branch listing
- **Owner**: Recon
- **Gate**: Phase 1 Start Gate

---

### AC-P1-002: Production Hardening Complete
- **Phase**: 1
- **Mission**: PEU-002
- **Criterion**: All 7 hardening items implemented and verified
- **Verification Method**: Automated checklist + manual verification
- **Pass Condition**: All 7 items PASS
  1. **TEST_MODE removed**: `grep -r "SOVEREIGN_TEST_MODE" python/sovereign/` → only env var read, no default '1'
  2. **SECRET_KEY env var**: `grep -r "SECRET_KEY" python/sovereign/judge_server.py` → reads from env; CI fails if hardcoded
  3. **Socket permissions 0600**: `stat /tmp/sovereign/judge_python.sock` → 0600; owned by `sovereign-judge` user
  4. **HMAC Justice Log**: `grep -r "hmac" src/rooms/room2_lawgic/room_core.cpp` → HMAC-SHA256 used; `std::hash` removed
  5. **Replay Protection**: Nonce store with 5-min TTL; LRU cache (10k); replay test passes
  6. **Socket 0600 + Service User**: `systemctl status sovereign-judge` → active; user `sovereign-judge`; socket 0600
  7. **Hardcoded Key Removed**: `grep -r "SOVEREIGN_JUDGE_MASTER_KEY" python/` → only env var reference
- **Pass Condition**: All 7 checks PASS
- **Evidence Required**: Security audit checklist (signed), CI logs, `stat` outputs
- **Owner**: Sec Eng
- **Gate**: PEU-002 Complete

---

### AC-P1-003: 6-Room Daemon Operational
- **Phase**: 1
- **Mission**: PEU-003
- **Criterion**: All 6 rooms compile into `sovereign` daemon and run in main loop
- **Verification Method**: Build + runtime verification
- **Pass Condition**: All 6 rooms compiled into `sovereign` binary; `sovereign` starts; all 6 rooms report `is_running()=true` and `status()=ALIVE`
- **Evidence Required**: 
  - `ctest --output-on-failure` → 23/23 tests PASS (CensorTest known fail acceptable)
  - `./sovereign --dry-run` → logs show all 6 rooms ignited
  - `journalctl -u sovereign` → all 6 rooms `ignite()` success
- **Owner**: C++ Eng
- **Gate**: PEU-003 Complete

---

### AC-P1-004: JudgeBridge → JudgeServer Wiring Verified
- **Phase**: 1
- **Mission**: PEU-004
- **Criterion**: C++ LawGic → JudgeBridge → Python JudgeServer → HMAC ruling → Green Light broadcast
- **Verification Method**: End-to-end integration test
- **Pass Condition**: 
  1. `JudgeBridge::request_ruling()` → Unix socket → Python JudgeServer
  2. Python JudgeServer returns HMAC-signed `JudgeRuling` (GRANTED/DENIED)
  3. `GreenLightTrigger` broadcasts GL via `UnixRelay`
  4. `Buzzkill` executes with warrant+GL
  5. `JudgeBridge::judge_alive()` returns true
- **Evidence Required**: Integration test logs with HMAC signatures, timestamps, GL broadcast captured
- **Owner**: C++ Eng / QA
- **Gate**: PEU-004 Complete

---

### AC-P1-005: Security Hardening Complete
- **Phase**: 1
- **Mission**: PEU-005
- **Criterion**: All security hardening items implemented and tested
- **Verification Method**: Security audit checklist + penetration test
- **Pass Condition**: All items PASS
  1. HMAC Justice Log: `justice_log()` uses HMAC-SHA256; tamper detection test passes
  2. Replay Protection: Nonce store 5-min TTL; LRU 10k; replay test blocked
  3. Constant-Time HMAC: `CRYPTO_VERIFY` or constant-time memcmp for all HMAC compares
  4. Key Rotation: API exists; 90-day rotation; audit log entry
  4. Audit Log Integrity: HMAC-SHA256 chain; daily rotation; tamper detection test
  5. Constant-Time HMAC Verify: `CRYPTO_VERIFY` or constant-time memcmp
  5. Socket Permissions: 0600 verified; service users exist
  6. No Hardcoded Keys: CI fails if hardcoded keys detected
- **Evidence Required**: Security audit report (signed), penetration test logs, CI config
- **Owner**: Sec Eng
- **Gate**: PEU-005 Complete

---

### AC-P1-006: All 6 Rooms Operational in Daemon
- **Phase**: 1
- **Mission**: PEU-006
- **Criterion**: All 6 rooms (0-5) compiled into daemon and operational in main loop
- **Verification Method**: Runtime verification + test suite
- **Pass Condition**:
  1. `sovereign` binary includes all 6 room symbols (`nm sovereign | grep -E "Room[0-5]"`)
  2. `sovereign` runs 60 seconds; all 6 rooms report `status()=ALIVE`
  6. Room 0: threat radar L1-L5, GL consensus, fuel line, War Mode
  7. Room 1: 3FA cert gate, TCP+AEAD, Unix socket to Room 0
  8. Room 3: RetributionMode, Room Fall response
  9. Room 4: AiZone threat acquisition, tank doctrine
  10. Room 5: SIT Doom Squad, honeypot, Commander auth
- **Evidence Required**: Daemon logs (60s), `ctest` 23/23 pass, room status API
- **Owner**: C++ Eng
- **Gate**: PEU-006 Complete

---

### AC-P1-007: Integration Test — Full Green Light Flow
- **Phase**: 1
- **Mission**: PEU-007
- **Criterion**: End-to-end Green Light flow verified with evidence
- **Verification Method**: 7 integration tests (all must PASS)
- **Pass Condition**: All 7 tests PASS with evidence artifacts
  1. **3FA Validation**: TOTP + Undisputed + Flex → GRANTED; missing factor → DENIED
  2. **Warrant + GL → Buzzkill**: Warrant issued → GL issued → Buzzkill executes
  3. **Zero-Tolerance**: IncidentType (ROOM_FALL, ACCOUNT_TAKEOVER) → Buzzkill executes without warrant
  4. **Room Fall**: TuRF alert → Swarm R3/R5 → Shard contribution
  5. **War Mode**: ScrambleBoot rotation → Mesh rekey → War Mode broadcast
  6. **JudgeServer PING**: Health check responds; mode = production
  7. **JudgeServer PING**: Health check responds; mode = production
- **Evidence Required**: Test logs with HMAC signatures, timestamps, GL broadcast captured, Buzzkill execution records
- **Owner**: QA
- **Gate**: Phase 1 Final Gate

---

### AC-P1-008: Phase 1 Evidence Package Delivered
- **Phase**: 1
- **Mission**: PEU-008
- **Criterion**: Complete evidence package delivered to Android Downloads
- **Verification Method**: File existence + integrity check
- **Pass Condition**: All files exist in `/sdcard/Download/` with matching SHA-256
  1. `PEU_RECONNAISSANCE_REPORT.md`
  2. `PEU-001` through `PEU-008` completion reports
  3. Architecture Documentation (`docs/architecture/`)
  4. API Documentation (`docs/api/`)
  5. Test Results (`test-results/`)
  4. Security Audit Report
  4. Deployment Guide
  5. Evidence Package ZIP + SHA-256 manifest
- **Owner**: Lead
- **Gate**: Phase 1 Final Gate (Founder Sign-off)

---

## PHASE 2 ACCEPTANCE CRITERIA (AI-FlowStation Evolution)

### AC-P2-001: Python JudgeServer + ERM Server Deployed
- **Phase**: 2
- **Mission**: AFS-001
- **Criterion**: Both servers running as systemd services at Unix sockets
- **Pass Condition**: 
  - `systemctl status sovereign-judge` → active; socket at `/tmp/sovereign/judge_python.sock`
  - `systemctl status sovereign-erm` → active; socket at `/tmp/sovereign/erm.sock`
  - PING requests return `{"status":"alive","mode":"production"}`
- **Owner**: DevOps
- **Gate**: AFS-001 Complete

---

### AC-P2-002: PEU Adapter → Real Green Light Flow
- **Phase**: 2
- **Mission**: AFS-002
- **Criterion**: AI-FlowStation PEU Adapter successfully requests Green Light from JudgeServer
- **Pass Condition**:
  1. `PEUAdapter.request_green_light()` → Unix socket → JudgeServer → HMAC ruling
  3. Ruling received in C++; GRANTED/DENIED parsed correctly
  4. Green Light broadcast via `GreenLightTrigger`
- **Owner**: C++ Eng
- **Gate**: AFS-002 Complete

---

### AC-P2-003: FC_FLOW Core Engine Linked
- **Phase**: 2
- **Mission**: AFS-003
- **Criterion**: `FC_FLOW_CORE_AVAILABLE=TRUE` in CMake; `fc_flow_core` library linked; CrossBolt/Reflex/Censor accessible
- **Pass Condition**:
  1. `cmake -DFC_FLOW_CORE_AVAILABLE=TRUE` → configures
  4. `make fc_flow_core` → builds `libfc_flow_core.a`
  5. `ctest` → `test_crossbolt`, `test_reflex`, `test_censor` PASS
- **Owner**: Build Eng
- **Gate**: AFS-003 Complete

---

### AC-P2-004: D1 8CV Ported to AI-FlowStation
- **Phase**: 2
- **Mission**: AFS-004
- **Criterion**: `EightCVEngineImpl` replaced with ported D1 EightCV; local 8CV tick loop operational
- **Pass Condition**:
  1. `EightCVEngineImpl::start()` → runs tick loop (0.27s)
  5. `get_room_energy(room_id)` returns valid energy values
  6. `validate_tokens()` runs per tick
  6. Benchmark: ≥ 200K ops/sec/core
- **Owner**: C++ Eng
- **Gate**: AFS-004 Complete

---

### AC-P2-005: D1 LawGic Ported to AFS EvoFuse
- **Phase**: 2
- **Mission**: AFS-005
- **Criterion**: `EvoFuse` class in AI-FlowStation has full LawGic functionality (3FA, warrants, GL, threat scoring, escalation)
- **Pass Condition**:
  1. `EvoFuse::validate_3fa()` → GRANTED/DENIED
  6. `EvoFuse::issue_warrant()` → returns warrant_id
  7. `EvoFuse::issue_green_light()` → returns true/false
  7. `EvoFuse::update_threat_score()` → auto-warrant at 75, escalate at 90
  8. `EvoFuse::process_room3_override()` → 2 max
- **Owner**: C++ Eng
- **Gate**: AFS-005 Complete

---

### AC-P2-006: llama.cpp Provider Operational
- **Phase**: 2
- **Mission**: AFS-006
- **Criterion**: llama.cpp provider integrated; local inference working
- **Pass Condition**:
  1. `NativeAIProvider::infer()` returns tokens < 100ms latency (ARM64)
  8. Model loads from GGUF; context window ≥ 4096
  9. Streaming tokens supported
  9. Fallback to Python stub on failure
- **Owner**: AI Eng
- **Gate**: AFS-006 Complete

---

### AC-P2-007: D3 Monitus Proof Engine Ported (HMAC/XOR Fixed)
- **Phase**: 2
- **Mission**: AFS-007
- **Criterion**: Monitus ProofEngine (HMAC), CrossoverNode (SHA-256), ExecutorNode (HMAC verify — FIXED) ported to D5
- **Pass Condition**:
  1. `ExecutorNode::verify_proof_signature()` uses HMAC (not XOR)
  9. All executor tests pass with HMAC verification
  9. Hardware DNA binding works (TPM/CPU ID)
  10. Proof rotation + dissolve works
- **Owner**: C++ Eng
- **Gate**: AFS-007 Complete

---

### AC-P2-008: Triage Adapter Wired
- **Phase**: 2
- **Mission**: AFS-008
- **Criterion**: AI-FlowStation Triage Adapter calls D3 Monitus ProofEngine/CrossoverNode
- **Pass Condition**:
  1. `TriageAdapter::verify_proof()` → calls Monitus ProofEngine
  11. Dual Lock verification in pipeline VERIFY phase
  11. Hardware DNA binding verified
- **Owner**: C++ Eng
- **Gate**: AFS-008 Complete

---

### AC-P2-009: FC_FLOW Adapter Wired
- **Phase**: 2
- **Mission**: AFS-009
- **Criterion**: FC_FLOW Adapter calls CrossBolt/Reflex/Censor in VERIFY phase
- **Pass Condition**:
  1. `FCFlowAdapter::verify_crossbolt()` → calls CrossBolt
  13. `FCFlowAdapter::trigger_reflex()` → triggers Reflex
  13. `FCFlowAdapter::enforce_censor()` → calls Censor
- **Owner**: C++ Eng
- **Gate**: AFS-009 Complete

---

### AC-P2-010: E2E Integration Test Passes
- **Phase**: 2
- **Mission**: AFS-010
- **Criterion**: Full pipeline FORGE→VERIFY executes with real cross-division components
- **Pass Condition**:
  1. FORGE → LOCK (SHA-256) → SPLIT (AST) → SORT → INTEGRATE → VERIFY (CrossBolt + Reflex + PEU + Triage + Memory)
  17. All 6 phases complete; Green Light issued; Buzzkill executes; Evidence logged
  17. Test duration < 30 seconds
- **Owner**: QA
- **Gate**: AFS-010 Complete (Phase 2 Gate)

---

### AC-P2-011: OperatorAuth Operational
- **Phase**: 2
- **Mission**: AFS-011
- **Criterion**: Argon2id + TOTP authentication operational; replaces STUB
- **Pass Condition**:
  1. `OperatorAuth::authenticate(pin, totp)` → session token
  19. Argon2id params: t=3, m=64MB, p=4
  19. TOTP: RFC 6238, 30s window, SHA-1
  20. Session expiry: 4 hours; audit logged
- **Owner**: Sec Eng
- **Gate**: Phase 2 Final Gate

---

## PHASE 3 ACCEPTANCE CRITERIA (MexiFLOW Industrial Endgame)

### AC-P3-001: D4 EvoFuse Replaced with AFS EvoFuse
- **Phase**: 3
- **Mission**: MFI-001
- **Criterion**: D4 Sector 2 (EvoFuse) replaced with ported AFS EvoFuse (LawGic)
- **Pass Condition**:
  1. `fc_flow::sectors::EvoFuse` has full LawGic functionality
  3. Warrant/GL issuance from D4 Sector 2
  3. Threat scoring L1-L5, Room 3 override, Room Fall, escalation
- **Owner**: C++ Eng
- **Gate**: MFI-001 Complete

---

### AC-P3-002: D4 8CV Stub Replaced
- **Phase**: 3
- **Mission**: MFI-002
- **Criterion**: D4 `EightCV` stub replaced with ported AFS EightCV
- **Pass Condition**:
  1. `fc_flow::engine::EightCV` has full 6-room tick loop
  3. Tick loop: replenish → flow → stabilize → validate
  3. Benchmark: ≥ 200K ops/sec/core
- **Owner**: C++ Eng
- **Gate**: MFI-002 Complete

---

### AC-P3-003: D4 ERM Real + Censor Wired
- **Phase**: 3
- **Mission**: MFI-003
- **Criterion**: D4 ERM stub replaced with ported D1 ERM; Censor wired to real ERM
- **Pass Condition**:
  1. `fc_flow::enforcement::Censor::enforce()` requires warrant+GL from real ERM
  3. `test_censor.cpp` 10/10 PASS
  3. Zero-tolerance + SIT escalation at 3 works
- **Owner**: C++ Eng
- **Gate**: MFI-003 Complete

---

### AC-P3-004: CrossBolt/BlackSeal/React/Reflex Wired
- **Phase**: 3
- **Mission**: MFI-004
- **Criterion**: CrossBolt, BlackSeal, React, Reflex operational across D4 sectors
- **Pass Condition**:
  1. `CrossBolt::verify()` → PIN A/B verified; replay/stale detection
  3. `BlackSeal::isolate()` → sector isolation < 2ms
  3. `Reflex::trigger()` → sub-ms halt
  4. `React::escalate()` → tiered response (ADVISE→TERMINATE)
- **Owner**: C++ Eng
- **Gate**: MFI-004 Complete

---

### AC-P3-005: D3/D4 Monitus Integrated
- **Phase**: 3
- **Mission**: MFI-005
- **Criterion**: D3 Monitus (HMAC) + D4 Monitus (witnessing) integrated
- **Pass Condition**:
  1. `Monitus::witness_bolt_fired()` → ring buffer events
  3. `Monitus::witness_silence()` → miss rate alerts
  3. Dual Lock (HMAC) verification in pipeline
- **Owner**: C++ Eng
- **Gate**: MFI-005 Complete

---

### AC-P3-006: All 7 Sectors Operational
- **Phase**: 3
- **Mission**: MFI-006
- **Criterion**: Sectors S0-S6 all built with full component stack
- **Pass Condition**:
  1. S0 SovereignFuel: KDC core, fuel distribution
  3. S1 LogicLock: 3FA cert gate
  3. S2 EvoFuse: Judge (LawGic port)
  4. S3 Vortex: Crossover + BLACKSEAL override
  4. S4 Interceptor: Radar + target registry
  5. S5 AiZQuaD: SIT Doom Squad
  5. S6 FlowStation: 8Core AI Workspace
  6. All 7 sectors: `boot()` → `is_live()` → `run()` → `shutdown()`
- **Owner**: C++ Eng
- **Gate**: MFI-006 Complete

---

### AC-P3-007: AFS Pipeline → MFI Sectors
- **Phase**: 3
- **Mission**: MFI-007
- **Criterion**: AI-FlowStation pipeline executes on real MFI sectors
- **Pass Condition**:
  1. Pipeline FORGE→VERIFY executes on real MFI sectors
  3. Green Light issued by Sector 2 (EvoFuse)
  3. CrossBolt/Reflex/Censor/Monitus all participate in VERIFY
  4. Evidence logged to Memory Depot
- **Owner**: C++ Eng / QA
- **Gate**: MFI-007 Complete

---

### AC-P3-008: MexiFLOW Industrial Intelligence Layer
- **Phase**: 3
- **Mission**: MFI-008
- **Criterion**: Intelligence layer operational (engineering workflows, manufacturing intelligence, decision support)
- **Pass Condition**:
  1. Engineering workflow orchestration
  3. Manufacturing intelligence dashboard
  3. Decision support API
  4. No PLC/SIL/emergency control (explicit)
- **Owner**: App Eng
- **Gate**: MFI-008 Complete

---

### AC-P3-009: Safety Boundary Enforced
- **Phase**: 3
- **Mission**: MFI-009
- **Criterion**: `autonomous_industrial_execution_allowed()` returns `false`; no PLC/SIL/emergency control
- **Pass Condition**:
  1. `autonomous_industrial_execution_allowed()` returns `false`
  3. No PLC/SIL/emergency stop control paths in code
  3. Explicit safety boundary documented in all APIs
- **Owner**: Sec Eng
- **Gate**: MFI-009 Complete

---

### AC-P3-010: Scoped Pilot Validation
- **Phase**: 3
- **Mission**: MFI-010
- **Criterion**: Scoped industrial pilot completed with partner
- **Pass Condition**:
  1. Partner MOU signed
  3. Pilot scope defined (specific process, measurable outcomes)
  3. Safety review passed
  4. Pilot duration ≥ 30 days
  4. Results documented with metrics
- **Owner**: PM
- **Gate**: MFI-010 Complete (Phase 3 Gate)

---

### AC-P3-011: Public Milestone Demonstration
- **Phase**: 3
- **Mission**: MFI-011
- **Criterion**: Public demonstration delivered with evidence package
- **Pass Condition**:
  1. Livestreamed presentation (30 min)
  3. Engineering report (technical deep-dive)
  3. Evidence package (test logs, benchmarks, architecture diagrams)
  4. AI/Human credits recognized
  4. Community invitation sent
- **Owner**: PM / Founder
- **Gate**: Final Gate (Founder Final Approval)

---

## CROSS-CUTTING ACCEPTANCE CRITERIA (All Phases)

### AC-SEC-001: No Secrets in Any Deliverable
- **All Phases**
- **Criterion**: `grep -r "SECRET\|KEY\|TOKEN\|PASSWORD" reports/` → 0 matches
- **Owner**: All

---

### AC-SEC-002: No Internal Paths Exposed
- **All Phases**
- **Criterion**: `grep -r "/root/\|/home/\|localhost" reports/` → 0 matches
- **Owner**: All

---

### AC-SEC-003: All Unverified Claims Labeled
- **All Phases**
- **Criterion**: Count ⚠️ FOUNDER-REPORTED labels = 7 (NVIDIA, AWS, IBM, GitLab, etc.)
- **Owner**: All

---

### AC-SEC-004: Traceability
- **All Phases**
- **Criterion**: Every claim traceable to file:line:commit or source report
- **Owner**: All

---

## GATE SUMMARY

| Gate | Phase | Criteria | Founder Decision |
|------|-------|----------|------------------|
| **Phase 1 Start** | 1 | PEU-001 complete (feature/rebrand archived) | APPROVE / MODIFY / DEFER |
| **PEU-002 Complete** | 1 | AC-P1-002 | APPROVE / REVISE |
| **PEU-003 Complete** | 1 | AC-P1-003 | APPROVE / REVISE |
| **PEU-004 Complete** | 1 | AC-P1-004 | APPROVE / REVISE |
| **PEU-005 Complete** | 1 | AC-P1-005 | APPROVE / REVISE |
| **PEU-006 Complete** | 1 | AC-P1-006 | APPROVE / REVISE |
| **PEU-007 Complete** | 1 | AC-P1-007 | APPROVE / REVISE |
| **Phase 1 Final Gate** | 1 | AC-P1-008 + All above | **APPROVE / REVISE / DEFER** |
| **AFS-001 Complete** | 2 | AC-P2-001 | APPROVE / REVISE |
| ... | ... | ... | ... |
| **Phase 2 Gate** | 2 | AC-P2-010 + All above | **APPROVE / REVISE / DEFER** |
| **Phase 3 Gate** | 3 | AC-P3-010 + All above | **APPROVE / REVISE / DEFER** |
| **Final Gate** | 3 | AC-P3-011 + All above | **APPROVE / REVISE / DEFER** |

---

## ACCEPTANCE CRITERIA REGISTER COMPLETE

**Total Criteria**: 22 (8 Phase 1 + 11 Phase 2 + 11 Phase 3 + 4 Cross-Cutting)  
**All criteria measurable, testable, and traceable to evidence.**  
**Founder gates at each phase boundary with explicit APPROVE/REVISE/DEFER.**

*End of Acceptance Criteria Register*