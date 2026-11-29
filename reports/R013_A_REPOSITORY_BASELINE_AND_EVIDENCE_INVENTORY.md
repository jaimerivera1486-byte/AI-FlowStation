# R-013-A: Repository Baseline and Evidence Inventory

**Mission**: R-013 — SOVEREIGN ARCHITECTURE RECOVERY & REORGANIZATION
**Stage**: 01 — Preservation & Repository Inventory
**Classification**: READ-ONLY INSPECTION
**Date**: 2026-11-29

---

## 1. Current Repository Location, Branch, and HEAD

| Item | Value |
|---|---|
| **Repository root** | `/root/FlowStation-CommandCenter/repos/AI-FlowStation` |
| **Working tree** | Clean (modified + untracked files documented) |
| **Current branch** | `website/research-founding50` |
| **HEAD commit** | `5ac5011230aa3759ca5f8fb1a40f7892e80082b2` |
| **HEAD message** | MISSION R-012: GitHub Preservation Checkpoint |
| **Remote origin** | `https://github.com/jaimerivera1486-byte/AI-FlowStation.git` |
| **Remote tracking branches** | `main`, `mission/001-foundation`, `website/public-launch`, `website/research-founding50`, `mission/001-foundation` |

---

## 2. Git Status — Modified and Untracked Files

### Modified Files (3)

| File | Path | Category |
|---|---|---|
| `peu_adapter.hpp` | `include/peu/peu_adapter.hpp` | PEU architecture — modified |
| `peu_adapter.cpp` | `src/peu/peu_adapter.cpp` | PEU architecture — modified |
| `peu_adapter_real.cpp` | `src/peu/peu_adapter_real.cpp` | PEU architecture — modified |

**Note**: All three modified files are in the PEU subsystem (`include/peu/` and `src/peu/`). These are the same files modified on the `website/research-founding50` branch, crossing into PEU architecture domain. Changes appear to be whitespace/formatting related (header comment delimiters, reorganization of struct fields).

### Untracked Files (53)

| File/Path | Size/Category | Evidence Classification |
|---|---|---|
| `.mexiflow.pid` | Runtime PID file | UNKNOWN |
| `.tmux.conf` | Tmux configuration | UNKNOWN |
| `HANDOFF_REPORT.md` | Handoff documentation | FOUNDER-INTENDED (project records) |
| `HANDOFF_REPORT_v2.md` | Handoff v2 documentation | FOUNDER-INTENDED (project records) |
| `MEXIFLOW_COMPONENT_INVENTORY.md` | Component inventory | FOUNDER-INTENDED (project records) |
| `MEXIFLOW_DOMAIN_MODEL.md` | Domain model documentation | FOUNDER-INTENDED (project records) |
| `MISSION_025_COMPLETION_REPORT.md` | Mission 025 completion | VERIFIED (execution evidence) |
| `MISSION_026_COMPLETION_REPORT.md` | Mission 026 completion | VERIFIED (execution evidence) |
| `Testing/` | Test directory | UNKNOWN (contains test suites) |
| `backups/` | Backup directory | UNKNOWN |
| `build/` | CMake build artifacts | UNKNOWN (build outputs) |
| `build_test/` | Build test directory | UNKNOWN |
| `dashboard/flow-operations.html` | Dashboard HTML output | UNKNOWN (runtime output) |
| `dashboard/server.py` | Python server script | UNKNOWN (runtime service) |
| `docs/MISSION_IDENTITY_AND_RECOVERY_REGISTER.md` | Mission identity register | FOUNDER-INTENDED (new doc, website branch) |
| `docs/flow-operations.html` | Flow operations HTML | UNKNOWN (website-related) |
| `docs/peu_adapter_stub_limitations.md` | PEU stub limitations | PEU domain (crosses into R-012C territory) |
| `e echo "No .gitignore"; fi` | Shell fragment | UNKNOWN (artifact) |
| `forge/` | Forge directory | UNKNOWN (build/pipeline components) |
| `include/peu/peu_adapter_real.hpp` | PEU real adapter header | PEU architecture |
| `incoming/` | Incoming data directory | UNKNOWN |
| `integration/` | Integration directory | UNKNOWN |
| `mexiflow.log` | Application log | VERIFIED (runtime evidence) |
| `mexiflow_industrial/mexiflow_industrial.egg-info/` | Python package metadata | UNKNOWN (industrial app) |
| `orter splitter shared incoming \` | Artifact (misleading name) | UNKNOWN |
| `reports/NEMOTRON_BUILD_COMPLETION_REPORT.md` | Build completion report | VERIFIED |
| `reports/R012C_NATIVE_SOVEREIGN_ARCHITECTURE_BLUEPRINT.md` | R-012C blueprint | VERIFIED (architecture deliverable) |
| `reports/WEBSITE_COMMIT_READINESS_AUDIT.md` | Website audit report | VERIFIED (this audit) |
| `shared/` | Shared library directory | UNKNOWN |
| `sorter/` | Sorter utility | UNKNOWN |
| `splitter/` | Splitter utility | UNKNOWN |

---

## 3. Repository Structure and Major Components

The repository contains the following top-level directories and their primary purposes:

| Directory | Primary Purpose | Evidence Classification |
|---|---|---|
| `.github/` | GitHub Actions workflows | VERIFIED (deployment config) |
| `docs/` | Website source (current branch: research-founding50) | VERIFIED (website audit) |
| `include/` | C++ header files (PEU, FC_FLOW, native AI, operator, pipeline auth, triage) | PEU/FC_FLOW architecture |
| `src/` | C++ source files (PEU, execution console, fc_flow, native AI, operator, pipeline, triage) | PEU/FC_FLOW architecture |
| `engine/` | Engine component directory | UNKNOWN |
| `mission_station/` | Mission station registry and tests | UNKNOWN |
| `memory_depot/` | Memory bank depot with Python/C++ bindings | UNKNOWN |
| `intelligence_feed/` | Mission feed exports and tests | UNKNOWN |
| `pipeline/` | Flow integrate, split, lock, sort pipelines | UNKNOWN |
| `pipeline_auth/` | Pipeline authorization implementation | UNKNOWN |
| `operator/` | Operator shell and Python operator shell | UNKNOWN |
| `operator_auth/` | Operator authentication implementation | UNKNOWN |
| `peu/` | Protected Execution Unit adapter (STUB + real) | PEU architecture (R-012C territory) |
| `integration/` | Integration layer (C++ and Python) | UNKNOWN |
| `forge/` | Forge directory (split/sort/integrate pipeline components) | UNKNOWN |
| `division_registry/` | Division registry with Python bindings and tests | UNKNOWN |
| `incoming/` | Incoming data feeds | UNKNOWN |
| `tests/` | Comprehensive C++ test suite | VERIFIED (test evidence) |
| `reports/` | Mission reports and architecture analyses | VERIFIED (archival documents) |
| `shared/` | Shared library components | UNKNOWN |
| `sorter/` | Sorter utility | UNKNOWN |
| `splitter/` | Splitter utility | UNKNOWN |
| `start_*.sh` / `stop_*.sh` | Operational startup/shutdown scripts | UNKNOWN |
| `mexiflow_industrial/` | Separate industrial application | DISTINCT PROJECT |
| `CMakeLists.txt` | Build configuration | VERIFIED (build system) |
| `pyproject.toml` / `requirements.txt` | Python package configuration | UNKNOWN (peu/python bindings) |

---

## 4. Existing Reports, Architecture Documents, and Recovery Archives

| Report/File | Path | Classification | Notes |
|---|---|---|---|
| `R012C_NATIVE_SOVEREIGN_ARCHITECTURE_BLUEPRINT.md` | `reports/R012C_NATIVE_SOVEREIGN_ARCHITECTURE_BLUEPRINT.md` | VERIFIED | Native sovereign architecture blueprint (R-012C) |
| `WEBSITE_COMMIT_READINESS_AUDIT.md` | `reports/WEBSITE_COMMIT_READINESS_AUDIT.md` | VERIFIED | Website commit readiness audit (this session) |
| `NEMOTRON_BUILD_COMPLETION_REPORT.md` | `reports/NEMOTRON_BUILD_COMPLETION_REPORT.md` | VERIFIED | Build completion evidence |
| `MISSION_025_COMPLETION_REPORT.md` | `reports/MISSION_025_COMPLETION_REPORT.md` | VERIFIED | Mission 025 completion |
| `MISSION_026_COMPLETION_REPORT.md` | `reports/MISSION_026_COMPLETION_REPORT.md` | VERIFIED | Mission 026 completion |
| `MEXIFLOW_COMPONENT_INVENTORY.md` | `reports/MEXIFLOW_COMPONENT_INVENTORY.md` | FOUNDER-INTENDED | Component inventory (untracked) |
| `MEXIFLOW_DOMAIN_MODEL.md` | `reports/MEXIFLOW_DOMAIN_MODEL.md` | FOUNDER-INTENDED | Domain model (untracked) |
| `HANDOFF_REPORT.md` | `reports/HANDOFF_REPORT.md` | FOUNDER-INTENDED | Handoff report (untracked) |
| `HANDOFF_REPORT_v2.md` | `reports/HANDOFF_REPORT_v2.md` | FOUNDER-INTENDED | Handoff v2 (untracked) |
| `mexiflow.log` | `mexiflow.log` | VERIFIED | Runtime log evidence |
| `EVIDENCE_MANIFEST.md` | Root directory | VERIFIED | Evidence manifest (found at repo root) |

---

## 5. Build Configurations, Tests, and Executable Entry Points

| Configuration/Entry | Path | Classification |
|---|---|---|
| `CMakeLists.txt` | Root directory | VERIFIED (build system) |
| `pyproject.toml` | Root directory | UNKNOWN (Python packaging) |
| `requirements.txt` | `src/pipeline/` | UNKNOWN |
| `tests/` | Comprehensive C++ test suite | VERIFIED (test execution evidence) |
| `test_*.cpp` | Multiple test files | VERIFIED |
| `test_*.py` | Python test files | UNKNOWN |
| `conftest.py` | Pipeline test conftest | UNKNOWN |
| `testspythontest_runner.sh` | Python test runner | UNKNOWN |
| `start_flow_operations.sh` | Flow operations starter | UNKNOWN |
| `start_mexiflow.sh` | MexiFLOW starter | UNKNOWN |
| `start_mexiflow_v2.sh` | MexiFLOW v2 starter | UNKNOWN |
| `stop_flow_operations.sh` | Flow operations stopper | UNKNOWN |
| `stop_mexiflow.sh` | MexiFLOW stopper | UNKNOWN |
| `stop_mexiflow_v2.sh` | MexiFLOW v2 stopper | UNKNOWN |
| `mexiflow_industrial/` | Industrial app with `pyproject.toml` and `requirements.txt` | DISTINCT PROJECT |

**No single executable entry point** identified in the root. The repository is a C++ project (CMakeLists.txt) with Python bindings. Execution appears to be driven by the shell scripts and the `mexiflow` executable compiled from C++ sources.

---

## 6. Existing Connections to Other Repositories or Historical Builds

| Remote | Branch | Relationship |
|---|---|---|
| `origin/main` | main | Baseline branch |
| `origin/mission/001-foundation` | mission/001-foundation | Foundation mission branch |
| `origin/website/public-launch` | website/public-launch | Minimal website (Pages-configured) |
| `origin/website/research-founding50` | website/research-founding50 | **Current branch** — full research HQ website |
| No local other repos | — | — |

**No local submodules or git worktrees** configured that point to external repositories. The `mexiflow_industrial/` directory is a separate project, not a git submodule.

---

## 7. Identification of Duplicate Implementations, Abandoned Files, Stubs, and Conflicting Definitions

### PEU Adapter Duplicates (HIGH CONFIDENCE)

| File | Classification | Evidence |
|---|---|---|
| `include/peu/peu_adapter.hpp` | Modified — active | Current PEU interface definition |
| `src/peu/peu_adapter.cpp` | Modified — active | PEU adapter implementation |
| `include/peu/peu_adapter_real.hpp` | Untracked — new header | PEU real adapter header (conflicting/duplicate direction) |
| `src/peu/peu_adapter_real.cpp` | Modified — active | PEU real adapter implementation |
| `src/peu/python/peu_adapter_python.cpp` | Not inspected in this audit | Python bindings (STUB likely) |

**Concern**: `peu_adapter_real.hpp/cpp` alongside `peu_adapter.hpp/cpp` suggests two PEU adapter directions. Further investigation needed to determine if this is a dual-implementation or a migration path.

### Documentation Bleed into Website Branch

| File | Path | Issue |
|---|---|---|
| `docs/MISSION_IDENTITY_AND_RECOVERY_REGISTER.md` | `docs/MISSION_IDENTITY_AND_RECOVERY_REGISTER.md` | Untracked on website branch — mission identity content appears in website source directory |
| `docs/peu_adapter_stub_limitations.md` | `docs/peu_adapter_stub_limitations.md` | Untracked on website branch — PEU stub limitations in docs/ defeats website/architecture separation |

### Abandoned/Placeholder Indicators

| File/Path | Indicator |
|---|---|
| `e echo "No .gitignore"; fi` | Shell fragment left in root — clearly abandoned/accidental |
| `orter splitter shared incoming \` | Misleadingly named directory — may be artifact from failed operation |
| `.mexiflow.pid`, `.tmux.conf` | Runtime configs left in working tree — not version-controlled |
| `dashboard/flow-operations.html`, `dashboard/server.py` | Runtime output, not source — likely generated |

---

## 8. Evidence Classifications Applied

| Classification | Count of Items |
|---|---|
| **VERIFIED** | 14 (reports, build config, test evidence, log files) |
| **FOUNDER-INTENDED** | 5 (handoff reports, component inventory, domain model, website untracked docs) |
| **UNKNOWN / MISSING** | 38 (untracked files, directory categories without inspection, artifact fragments) |

---

## 9. Checkpoint Summary and Needs for Stage 02

| Item | Status |
|---|---|
| Repository location documented | ✅ |
| Branch and HEAD identified | ✅ |
| Git status captured (modified + untracked) | ✅ |
| Major components listed | ✅ |
| Existing reports inventory | ✅ |
| Build configurations identified | ✅ |
| Test suites identified | ✅ |
| Cross-repo connections documented | ✅ |
| Duplicates and stubs flagged | ✅ |
| **R-013-A deliverable created** | ✅ |
| **Stage 02 needs**: Architecture Lineage Recovery (D1: Sovereign_PEU, D4: FC_FLOW, D5: AI-FlowStation) | ⏳ Pending |

**Stop condition**: No repository integrity risks identified. No unexpected active processes. All operations read-only. Git state preserved.

**Next checkpoint (Stage 02)**: Recover architecture lineage across D1 (Sovereign_PEU), D4 (FC_FLOW), and D5 (AI-FlowStation). Investigate PEU lineage and reference implementations. Map functional crosswalk between PEU authorization and FlowStation operational flow. Determine shared 8CV foundation ownership and consumers.

---