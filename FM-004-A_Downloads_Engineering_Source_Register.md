# FM-004-A — Downloads Engineering Source Register

**Mission:** FM-004 — Downloads Intelligence Review & Upgraded Working Build Proposal
**Priority:** HIGH | **Mode:** Evidence-Based Engineering / Architecture Review
**Authority:** Founder-Controlled | **Execution:** READ-ONLY
**Date:** Tue Dec 15 2026

---

## 1. Downloads Directory Inventory

**Location:** `/storage/emulated/0/Download` (symlinked at `/root/Downloads -> /storage/emulated/0/Download`)
**Total top-level entries:** ~180+ files and 15 numbered folders

### Numbered folders (15):

| Folder | Contents |
|--------|----------|
| `01_Funding_and_Investors` | Financial templates, investor decks, co-founder agreements |
| `02_MexiFLOW_Industrial` | MexiFLOW Industrial Page-05 HTML/PDF |
| `03_AI-FlowStation` | AI-FlowStation HTML, preservation tarball (88MB), website zip |
| `04_Sovereign_PEU` | Division 1 recovery docs, 8CV technical analysis, Judge Bridge investigation |
| `05_FC_FLOW_and_MESH` | Division 4 FC_FLOW pry evolution, IPart register, FC_FLOW engine analysis |
| `06_Triage_Monitus` | Division 3 Dual Lock analysis, Sector 4 Dual Lock analysis |
| `07_Mission_Reports` | Missions 001-029, R-003 through R-012, PEU status reports |
| `08_Technical_Research` | Git repos baseline, source manifest, native AI readiness, unification proposals |
| `09_Applications_and_Programs` | F-Droid.apk, Telegram.apk, Termux APKs, app-arm64 APK |
| `10_Business_and_Legal` | Resumes (2 PDFs) |
| `11_Website_and_Branding` | AIzQuad pitch, Tecuani Imperial, branding, website reports |
| `12_Images_and_Media` | MP4 videos, JPG photos |
| `13_Code_and_Development` | Scout summaries, source attribution, terminal recovery plans, Python notes |
| `14_Backups_and_Archives` | Division 5 preservation baseline |
| `15_General_Documents` | Misc text, bash history, ICS files |

### Key engineering reports (top-level, alphabetical sample):

- `8CV_ARCHITECTURE_AND_TIMING_AUDIT.md` — 8CV engine timing audit (0.27s tick, 222K token validation/sec)
- `AUTHORITY_AND_INTERDIVISION_DEPENDENCY_MAP.md` — Cross-division authority mapping
- `BUZZKILL_ENFORCEMENT_ANALYSIS.md` — Buzzkill enforcement tiers analysis
- `CRITICAL_WEAKNESS_AND_RECOVERY_REGISTER.md` — Critical weaknesses and recovery
- `REDMI_SOVEREIGN_AI_FLOWSTATION_ULTRA_BUILD_REPORT.md` — Ultra build report (D1 C++ authoritative)
- `RZ-001_ROOM_ZERO_SECTOR_OPERATIONS_REPORT_2026-12-14.md` — Room Zero reconnaissance
- `SECTOR2_COMPLETE_DISCOVERY_INVENTORY.md` — 27 Sector 2 implementations across 4 divisions
- `S2-E02_PYTHON_CPP_MIGRATION_DECISION.md` — Python/C++ migration decision matrix
- `S2-E04_FAIL_CLOSED_ASSESSMENT.md` — Fail-closed assessment (3 fail-open critical risks)
- `S2-E04_GREENLIGHT_BYPASS_REGISTER.md` — 25 Green Light bypass vectors (BP-001 to BP-025)
- `SOVEREIGN_PEU_BENCHMARK_BASELINE.md` — PEU benchmark (3/7 pass, crypto failures)
- `SOVEREIGN_PEU_MASTER_RECONSTRUCTION_MATRIX.md` — PEU subsystem reconstruction matrix
- `W3_MINIMAL_IMPROVEMENT_PROPOSAL.md` — Minimal improvement proposal (~130 hours, 4 weeks)

### Folder 08_Technical_Research key files:

- `14_unified_architecture_proposal.md` — Unified architecture (C++ core + TS UI + Python orchestration)
- `R-012C_NATIVE_SOVEREIGN_ARCHITECTURE_BLUEPRINT.md` — Native C++/Unix wiring blueprint
- `10_best_of_breed_capability_matrix.md` — Best-of-breed capability matrix
- `13_best_of_the_best_rebrand_evolution_matrix.md` — Rebrand evolution matrix
- `SOURCE_MANIFEST.csv` — Source manifest
- `NEMOTRON_BUILD_COMPLETION_REPORT.md` — Nemotron build completion

### Folder 07_Mission_Reports key files:

- `R-003_FINAL_OPERATOR_REPORT.md` — R-003 operator report
- `R-009_FIX_OPTIONS_AND_RECOMMENDED_ROADMAP.md` — R-009 fix options and roadmap
- `R012C_NATIVE_SOVEREIGN_ARCHITECTURE_BLUEPRINT.md` — Native sovereign architecture blueprint
- `MISSION_R-006D1_PEU_TECHNOLOGY_LINEAGE_AND_BRIDGE_SOC_RECONNAISSANCE.md` — PEU technology lineage
- `MISSION_R004_NATIVE_OPERATOR_TERMINAL.md` — Native operator terminal

---

## 2. Source Register Methodology

Each entry records:
- Exact filename
- Date and version (when available)
- Technical subject
- Important findings (evidence-backed)
- Existing limitations
- Relevant architectural decisions
- Preserved disagreements (not silently resolved)

---

## 3. Source Register Entries (Part 1 — Authority & Architecture)

### 3.1 REDMI_SOVEREIGN_AI_FLOWSTATION_ULTRA_BUILD_REPORT.md

| Field | Value |
|-------|-------|
| **Filename** | `REDMI_SOVEREIGN_AI_FLOWSTATION_ULTRA_BUILD_REPORT.md` |
| **Date** | 2026-12-14 |
| **Technical subject** | Reconstruction of Sovereign AI FlowStation from 9 repositories, 17 branches |
| **Important findings** | D1 C++ `main` branch is the only production-ready, cryptographically sound implementation; 12 critical vulnerabilities identified; D4 enforcement dead (Censor wired to ERM stub); D3 crypto broken (XOR vs HMAC); D5 completely isolated (all adapters STUB) |
| **Existing limitations** | 12 CRITICAL vulnerabilities (TEST_MODE bypass, hardcoded keys, world-writable sockets, mock fallbacks, unwired bridges, ERM stubs) |
| **Architectural decisions** | **D1 C++ `main` is sole authoritative implementation**; all other divisions depend on D1, are stubbed, or have critical flaws |

### 3.2 S2-E02_PYTHON_CPP_MIGRATION_DECISION.md

| Field | Value |
|-------|-------|
| **Filename** | `S2-E02_PYTHON_CPP_MIGRATION_DECISION.md` |
| **Date** | 2026-12-02 |
| **Technical subject** | Python/C++ migration decision analysis (weighted criteria matrix) |
| **Important findings** | Migration decision threshold: ≥70% MIGRATE, 40-69% HYBRID, <40% KEEP PYTHON. MIG-001 (JudgeServer→C++ LawGic) scored 79.5% → MIGRATE. MIG-002 (ERM→C++) scored 73.5% → MIGRATE. |
| **Existing limitations** | Migration risk rated medium; requires test coverage parity; rollback plan keeps Python as fallback |
| **Architectural decisions** | Migrate Python JudgeServer and ERM Server to C++; eliminate Python runtime dependency for authority path |

### 3.3 S2-E04_FAIL_CLOSED_ASSESSMENT.md

| Field | Value |
|-------|-------|
| **Filename** | `S2-E04_FAIL_CLOSED_ASSESSMENT.md` |
| **Date** | 2026-12-02 |
| **Technical subject** | PEU authority chain failure mode analysis |
| **Important findings** | PEU authority chain does NOT consistently fail closed. 3 CRITICAL fail-open risks: ERM mock fallback returns PASS, JudgeBridge not wired (boolean 3FA stub), TEST_MODE bypasses all signatures |
| **Existing limitations** | Socket permissions 0666 allow local spoofing; no replay protection; Justice log uses std::hash not HMAC |
| **Architectural decisions** | Fail-closed is a hard invariant; all failure modes must deny execution |

### 3.4 S2-E04_GREENLIGHT_BYPASS_REGISTER.md

| Field | Value |
|-------|-------|
| **Filename** | `S2-E04_GREENLIGHT_BYPASS_REGISTER.md` |
| **Date** | 2026-12-02 |
| **Technical subject** | Complete inventory of Green Light bypass vectors |
| **Important findings** | 25 bypass vectors (BP-001 to BP-025) categorized as CRITICAL (5), HIGH (structural validation only), MEDIUM. Critical: TEST_MODE bypass, JudgeBridge not wired, GL only checks warrant_id, War Mode bypass, ERM mock fallback |
| **Existing limitations** | Every bypass verified in source code with file:line references |
| **Architectural decisions** | Room 2 remains sole Green Light authority; transport delivers messages but does not authorize; AI cannot self-authorize |

---

## 4. Source Register Entries (Part 2 — Sector Implementations)

### 4.1 SOVEREIGN_PEU_MASTER_RECONSTRUCTION_MATRIX.md

| Field | Value |
|-------|-------|
| **Filename** | `SOVEREIGN_PEU_MASTER_RECONSTRUCTION_MATRIX.md` |
| **Date** | 2026-12-10 |
| **Technical subject** | PEU subsystem reconstruction matrix (commit 190ff99 + RC-003 repairs) |
| **Important findings** | Room 2 LawGic: PARTIAL (3FA is boolean stub, no crypto); Room 1: PARTIAL (TOTP delivery store exists, wiring missing); Room 0: PARTIAL (CoinVault, TOTP authority, Global AV missing); Crypto verification: MISSING for Room 0 commands |
| **Existing limitations** | No dedicated Room0/Room1 tests; test_room2 uses nullptr Room0/Room1; benchmark coverage NONE |
| **Architectural decisions** | Implement RFC 6238 TOTP in Room 0 issuance + Room 1 validation; wire Room 1 to Room 0 |

### 4.2 SECTOR2_COMPLETE_DISCOVERY_INVENTORY.md

| Field | Value |
|-------|-------|
| **Filename** | `SECTOR2_COMPLETE_DISCOVERY_INVENTORY.md` |
| **Date** | 2026-12-06 |
| **Technical subject** | 27 Sector 2 implementations across 4 divisions |
| **Important findings** | Sector 2 evolved from Python/XML authority system into native C++ with 3 distinct architectural generations. Division 4 (FC_FLOW-) introduces EvoFuse as Sector 2 successor but remains a STUB. Division 1 has 7 implementations across 5 branches. |
| **Existing limitations** | EvoFuse STUB awaiting full implementation; Python JudgeServer is sole production Green Light issuer |
| **Architectural decisions** | Three generations preserved: Python/XML (D1), native C++ (D1 evolved), rebranded IParts (D4) |

### 4.3 SOVEREIGN_PEU_BENCHMARK_BASELINE.md

| Field | Value |
|-------|-------|
| **Filename** | `SOVEREIGN_PEU_BENCHMARK_BASELINE.md` |
| **Date** | 2026-12-10 |
| **Technical subject** | PEU benchmark baseline (7 benchmarks, stress_bench) |
| **Important findings** | 3/7 PASS. Crypto verification failures in 4/7 benchmarks (100% fail rate on Verify, Concurrent, Full Pipeline, Endurance). Mint Throughput: 328,321 ops/sec (below 700k target). Verify Throughput: 1,410,429 ops/sec but 100% crypto failures. |
| **Existing limitations** | Build in Debug (-O0 -g) on AMD EPYC; not representative of production ARM64 hardware |
| **Architectural decisions** | Crypto verification must be fixed before performance claims are valid |

### 4.4 8CV_ARCHITECTURE_AND_TIMING_AUDIT.md

| Field | Value |
|-------|-------|
| **Filename** | `8CV_ARCHITECTURE_AND_TIMING_AUDIT.md` |
| **Date** | 2026-12-03 |
| **Technical subject** | 8CV engine timing audit |
| **Important findings** | 0.27s tick verified with steady_clock + sleep_for; pipeline: replenish→flow→stabilize→validate→health; energy model 300 units/room, 50 tax, 250 net, 1800 total; 222K token validation/sec, 523K FlexToken verification/sec |
| **Existing limitations** | Mesh socket layer (AEAD/NonceStore/HKDF) built but NOT integrated into 8CV tick; 8CV is resource-management engine, NOT real-time industrial safety controller |
| **Architectural decisions** | 8CV coordinates sector health and emergency response; mesh socket integration pending |

---

## 5. Source Register Entries (Part 3 — Build & Migration)

### 5.1 W3_MINIMAL_IMPROVEMENT_PROPOSAL.md

| Field | Value |
|-------|-------|
| **Filename** | `W3_MINIMAL_IMPROVEMENT_PROPOSAL.md` |
| **Date** | 2026-12-04 |
| **Technical subject** | Minimal viable improvement proposal (~130 hours, 4 weeks) |
| **Important findings** | Phase 1 (D1 Authority Restoration, weeks 1-2): 10 P0 fixes including wiring JudgeBridge, removing ERM mock fallback, removing TEST_MODE, rotating SECRET_KEY, fixing socket permissions. Phase 2 (D4 Enforcement Activation): remove ERM stub, add real components, wire Censor to real ERM. |
| **Existing limitations** | Effort estimate assumes 1 engineer; does not include native C++ Judge implementation |
| **Architectural decisions** | Preserve strongest existing work; expose weakest work; no implementation until Founder review |

### 5.2 14_unified_architecture_proposal.md

| Field | Value |
|-------|-------|
| **Filename** | `08_Technical_Research/14_unified_architecture_proposal.md` |
| **Date** | 2026-11-24 |
| **Technical subject** | Unified architecture for AI-FlowStation Division 5 |
| **Important findings** | 5-layer architecture: A) MF Operator Shell (C++ PTY), B) FlowStation Execution Console (C++, FORGE→VERIFY), C) Version One Control Plane (Python+TS), D) Security & Infrastructure Layer (C++ adapters), E) Mesh/Unix IPC. Room 2 Judge = sole Green Light authority. |
| **Existing limitations** | Status: PROPOSAL — Awaiting Operator Approval for Phase 2; Python Judge still sole Green Light issuer via Unix socket |
| **Architectural decisions** | C++ core + TypeScript UI + Python orchestration; AF_UNIX IPC; AI never executes silently |

### 5.3 R-012C_NATIVE_SOVEREIGN_ARCHITECTURE_BLUEPRINT.md

| Field | Value |
|-------|-------|
| **Filename** | `07_Mission_Reports/R012C_NATIVE_SOVEREIGN_ARCHITECTURE_BLUEPRINT.md` |
| **Date** | 2026-11-29 |
| **Technical subject** | Native C++/Unix/Linux wiring blueprint |
| **Important findings** | Current system NOT yet native C++ sovereign system; Judge (Room 2) exists only as Python service at `/tmp/sovereign/judge_python.sock`; entire Green Light path depends on Python Judge + C++ JudgeBridge + PEUAdapterReal via Unix socket |
| **Existing limitations** | No native C++ Judge implementation in any division; JudgeBridge built but never called in daemon |
| **Architectural decisions** | Blueprint defines path to founder's intended architecture while preserving Room 2 as sole Green Light authority |

---

## 6. Source Register Entries (Part 4 — Operational / Mission)

### 6.1 RZ-001_ROOM_ZERO_SECTOR_OPERATIONS_REPORT_2026-12-14.md

| Field | Value |
|-------|-------|
| **Filename** | `RZ-001_ROOM_ZERO_SECTOR_OPERATIONS_REPORT_2026-12-14.md` |
| **Date** | 2026-12-14 |
| **Technical subject** | Room Zero / Tecuani Force Sector Operations reconnaissance |
| **Important findings** | Four of five sectors have native C++ implementations; Sector 04 Monitus source MISSING (only compiled .o remains); Sector 5 SIT NOT in correlation engine's sector registry; binding sources for peu_adapter_python and execution_console_python MISSING (only .so files) |
| **Existing limitations** | Two pre-existing integration layers discovered (untracked): workstation/correlation/ and command_deck/ |
| **Architectural decisions** | Read-only reconnaissance; build plan prioritized but not implemented |

### 6.2 FLOW_OPERATIONS_CANONICAL_ARCHITECTURE.md

| Field | Value |
|-------|-------|
| **Filename** | `13_Code_and_Development/FLOW_OPERATIONS_CANONICAL_ARCHITECTURE.md` |
| **Date** | 2026-11-27 |
| **Technical subject** | Canonical application architecture baseline |
| **Important findings** | Canonical: dashboard/flow-operations.html + dashboard/flow_server.py (port 8080). C++ libraries NOT BOUND to Python server. Deprecated: docs/flow-operations.html (duplicate), dashboard/server.py (legacy), start_mexiflow.sh/stop_mexiflow.sh, flow_operations.html (older version). |
| **Existing limitations** | C++ libraries (operator_shell, execution_console, peu_adapter, fc_flow_adapter, native_ai, memory_bank) exist but are NOT BOUND to the Python server |
| **Architectural decisions** | Single canonical application identified; redundant duplicates preserved for reference only |

### 6.3 ROOM_3_4_5_DOOM_SQUAD_ANALYSIS.md

| Field | Value |
|-------|-------|
| **Filename** | `ROOM_3_4_5_DOOM_SQUAD_ANALYSIS.md` |
| **Date** | 2026-12-03 |
| **Technical subject** | Rooms 3, 4, 5 & Doom Squad (SEU enforcement arm) analysis |
| **Important findings** | Room 3 = evidence collection/ERM scoring; Room 4 = AI Zone Control/location check for 3FA; Room 5 = special operations (SIT). All operate under Room 2 Green Light authority. No independent authorization for Rooms 3/4/5. |
| **Existing limitations** | Room 3 depends on Python ERM scoring (threshold 0.75); Room 4 provides location check callback for AuthFlow |
| **Architectural decisions** | SEU fits within existing authorization model; escalation: evidence→ERM→warrant→GL→Buzzkill; threat ≥90 → escalate to Room 5 |

---

## 7. Preserved Disagreements (Not Silently Resolved)

| Disagreement | Source A | Source B | Resolution Needed |
|--------------|----------|----------|-------------------|
| Judge authority implementation | Python JudgeServer is sole production Green Light issuer (S2-E02, R-012C) | C++ LawGic::issue_ruling() is local stub that denies without Python (S2-E02) | Migrate Judge to C++ (MIG-001, 79.5%) |
| ERM scoring | Python ERM Server does cumulative scoring threshold 0.75 (ROOM_3_4_5) | C++ ERM class only stores warrants/GLs, no scoring logic (S2-E02) | Migrate ERM to C++ (MIG-002, 73.5%) |
| D4 enforcement | Censor wired to ERM stub (always returns false) (REDMI build report) | D4 Censor enforcement non-functional but fail-closed (BP-020) | Remove ERM stub, wire real ERM (W3 Phase 2) |
| D3 crypto | ExecutorNode verifies XOR not HMAC (REDMI, BP-021) | Dual Lock proof engine uses HMAC-SHA256 (SECTOR2 inventory) | Fix ExecutorNode to verify HMAC |
| 8CV integration | Mesh socket layer built but NOT integrated into 8CV tick (8CV audit) | 8CV is verified heartbeat of sovereign mesh (8CV audit) | Integrate mesh socket into 8CV tick |

---

## 8. Register Completeness Statement

This register covers the Downloads directory top-level (~180 entries) and all 15 numbered folders. Engineering reports relevant to FM-004 (architecture, build, migration, benchmarks, sector implementations) have been read and recorded. Non-technical content (funding decks, resumes, images, videos, PDFs) was inventoried but not read in full, as it does not bear on the build architecture decision.

**Next:** FM-004-B — Existing Build Reality Assessment.
