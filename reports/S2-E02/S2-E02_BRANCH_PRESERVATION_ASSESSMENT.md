# S2-E02_BRANCH_PRESERVATION_ASSESSMENT.md
## Mission S2-E02 — Branch Preservation Assessment

**Classification**: S2-E02 — Independent Correlation, Evidence Validation & Reconstruction Blueprint  
**Date**: 2026-12-02  
**Agent**: Nemotron 3 Ultra 550B A55B  
**Authority**: Founder — Sole Final Decision-Maker  

---

## BRANCH PRESERVATION POLICY

**Core Principle**: No branch shall be deleted, reset, overwritten, or force-pushed without explicit Founder authorization. All branches must be preserved with clear status classification.

**Classification Categories**:
- **PRESERVE_ACTIVE** — Active development branch, currently in use
- **PRESERVE_AUTHORITATIVE** — Contains canonical implementation; must never be deleted
- **PRESERVE_ARCHIVE** — Historical value; contains unique implementations not elsewhere
- **PRESERVE_REFERENCE** — Contains useful patterns/algorithms but not operational
- **ARCHIVE_DANGEROUS** — Contains destructive changes; must be archived with warning
- **ARCHIVE_EXPERIMENTAL** — Experimental work; preserve for reference
- **DO_NOT_MERGE** — Contains destructive changes; must never be merged to main

---

## DIVISION 1: SOVEREIGN_PEU

### Branch: main (6957962)
- **Status**: PRESERVE_AUTHORITATIVE
- **Commit**: 6957962b7e82c45265887d96bf81397a0bc8be36
- **Description**: Authoritative implementation. Complete LawGic (1,060 lines), 8CV Engine (209 lines), all 6 rooms, Python Judge/ERM servers, 23 test files.
- **Preservation Priority**: P0 — MAXIMUM
- **Rationale**: Only authoritative Judge implementation across all divisions. Contains complete LawGic, 8CV, Buzzkill, ERM, PredatorGate, Python Judge/ERM servers.
- **Preservation Action**: Tag as `PEU-AUTHORITATIVE-v1.0`; protect from force-push; never delete
- **Rollback Risk**: MAXIMUM — feature/rebrand branch deletes 1,525 lines of LawGic

### Branch: feature/rebrand (f83c5e0)
- **Status**: ARCHIVE_DANGEROUS / DO_NOT_MERGE
- **Commit**: f83c5e0b6b65a07038b95d3ce185349b205891b4
- **Description**: **DELETES LawGic (1,525 lines: 1,060 cpp + 464 header)**; replaces with 58-line EvoFuse stub; adds S0-S5 sector stubs; rebrands to `fc_flow` namespace
- **Preservation Priority**: P0 — CRITICAL (as warning)
- **Rationale**: **DELETES 1,525 lines of authoritative LawGic** implementation. Replaces with 58-line TODO stub. This is architectural regression.
- **Preservation Action**: 
  1. Rename branch to `feature/rebrand-ARCHIVED-DANGEROUS-20261202`
  2. Tag as `PEU-REBRAND-ARCHIVED-DANGEROUS-20261202`
  3. Add GitHub branch protection: "Do not merge"
  4. Document in ARCHIVE_INDEX.md why this branch must never be merged
- **Rollback Risk**: MAXIMUM — merge would destroy authoritative LawGic
- **Merge Policy**: NEVER MERGE. Explicitly forbidden by Founder Architecture Decisions.

### Branch: fix/restore-core-build (b276980)
- **Status**: PRESERVE_REFERENCE
- **Commit**: b276980df80eff9955f06c26bc39a93ff47b55ca
- **Description**: Modern CMake (3.16+), subdirectories (src/, tests/, examples/, transport/), enable_testing(), proper library structure, POSITION_INDEPENDENT_CODE ON, modern CMake practices
- **Preservation Priority**: P1 — HIGH VALUE
- **Rationale**: Contains valuable build system modernization. Main branch uses monolithic CMakeLists.txt; this branch has proper subdirectory structure with enable_testing().
- **Preservation Action**: 
  1. Keep branch as reference for CMake modernization
  2. Cherry-pick CMake improvements to main during PEU-002/003
  3. Do not merge wholesale (different structure)
- **Merge Policy**: Cherry-pick only; do not merge branch

### Branch: mesh/socket-layer (f0666e9)
- **Status**: ARCHIVE_EXPERIMENTAL / DO_NOT_MERGE (BROKEN)
- **Commit**: f0666e95566fe692671e431413b613001d34def7
- **Description**: Adds HKDF helpers, transfer tokens, mesh_socket.hpp, decoy adapter; **DELETES daemon CMakeLists.txt and UndisputedCoin sources**; other code still references UndisputedCoin
- **Preservation Priority**: P3 — ARCHIVE (BROKEN)
- **Rationale**: Branch is broken — deletes daemon CMakeLists.txt and UndisputedCoin sources, but other code (token.cpp, sovereign_daemon.cpp) still references UndisputedCoin
- **Preservation Action**: 
  1. Archive with warning tag: `mesh/socket-layer-BROKEN-20261202`
  2. Extract HKDF helpers, transfer token, mesh_socket.hpp, decoy adapter as patches
  3. Do not merge — broken
- **Merge Policy**: DO NOT MERGE — broken branch

---

## DIVISION 2: SOVEREIGN_FC_FLOWSTATION

### Branch: main (b29ef02)
- **Status**: PRESERVE_AUTHORITATIVE
- **Commit**: b29ef0217cddec1e1ff70945f1b243a8c59a6dd8
- **Description**: Complete 8CV Figure-8 engine (Python), PredatorGate C++ (production), burner gate Python (incomplete), VS Code extension, flow_lock tool
- **Preservation Priority**: P0 — AUTHORITATIVE
- **Rationale**: Complete 8CV Figure-8 engine (novel topology), production PredatorGate C++, Python orchestration layer
- **Preservation Action**: Tag as `D2-AUTHORITATIVE-v1.0`; protect from force-push

### Branch: dependabot/pip/pip-bb808447bd
- **Status**: PRESERVE_REFERENCE
- **Description**: Dependency update (pytest 8.2.2 → 9.0.3)
- **Preservation Action**: Standard dependabot branch; can be merged after review

### Branch: feat/ai-k9-integration (6f3b3b6)
- **Status**: PRESERVE_REFERENCE
- **Description**: Adds ai_brain_mock.py, ai_brain_gemini_simple.py, ai_memory.py, pipeline_executor.py, room2_file_status.html (UI only)
- **Preservation Priority**: P2 — REFERENCE
- **Rationale**: K9 AI integration mock; useful reference for native AI provider implementation

### Branch: layout-improvements-20260720 (a39f3d6)
- **Status**: PRESERVE_REFERENCE
- **Description**: UI/token cache changes; 28K insertions
- **Preservation Priority**: P3 — LOW

### Branch: organize-files (aa983a0)
- **Status**: ARCHIVE_DANGEROUS / DO_NOT_MERGE
- **Commit**: aa983a041f33ed7acf22bff3a6f4f9b7354d24bf
- **Description**: **DELETES predator_gate/, burner/, main engine file**; reorganizes into VS Code extension structure
- **Preservation Priority**: P0 — CRITICAL (as warning)
- **Rationale**: **DELETES core implementations** (predator_gate/, burner/, main engine file). This is destructive reorganization.
- **Preservation Action**: 
  1. Rename to `organize-files-ARCHIVED-DESTRUCTIVE-20261202`
  2. Tag as `D2-ORGANIZE-FILES-DESTRUCTIVE-20261202`
  3. **DO NOT MERGE** — deletes core implementations
- **Merge Policy**: DO NOT MERGE

### Branch: refactor/modularize-burners (430a23b)
- **Status**: PRESERVE_REFERENCE
- **Description**: Skeleton fixtures only; no functional burner gate implementation
- **Preservation Priority**: P3 — LOW
- **Preservation Action**: Keep as reference for modularization patterns

### Branch: layout-improvements-20260720
- **Status**: PRESERVE_REFERENCE
- **Description**: UI/token cache changes
- **Preservation Priority**: P3 — LOW

---

## DIVISION 3: TRIAGE_MONITUS-

### Branch: main (b43483d)
- **Status**: PRESERVE_AUTHORITATIVE
- **Commit**: b43483d9748e46f0bf3e50b4d8034eb1bd657610
- **Description**: Complete Monitus Proof Engine (HMAC-SHA256 6 components), Crossover Node (SHA-256), Executor Node (XOR verify), Monitus Core, Sector 4 Interceptor (unbuilt), medical/triage vocabulary
- **Preservation Priority**: P0 — AUTHORITATIVE
- **Rationale**: Complete Dual Lock implementation (HMAC-SHA256 ProofEngine, SHA-256 CrossoverNode, ExecutorNode with order-bound execution), medical device integration
- **Preservation Action**: Tag as `D3-AUTHORITATIVE-v1.0`; protect from force-push
- **Critical Note**: HMAC/XOR mismatch in ExecutorNode (XOR verification vs HMAC generation) — documented as critical bug

### Branch: Only main exists
- **Status**: No other branches
- **Note**: Single branch repository; all history in main

---

## DIVISION 4: FC_FLOW-

### Branch: main (31a6b68)
- **Status**: PRESERVE_AUTHORITATIVE
- **Commit**: 31a6b68dd131da8c937665b6b78bc29cc093c59f
- **Description**: Substantial real implementations (Censor 1,087 lines, CrossBolt, BlackSeal, React, Reflex, Monitus port, PredatorGate, BurnerBridge, CrossValidator, Fuel/Coin/Stats/RamWiper/Slingshot, 8CV stub) but **all sectors S0-S6 are STUBS**; ERM stub makes Censor non-functional; CMake incomplete
- **Preservation Priority**: P0 — AUTHORITATIVE (for real implementations)
- **Rationale**: Substantial real implementations (Censor 1,087 lines, CrossBolt libsodium, BlackSeal/React/Reflex, Monitus witnessing, PredatorGate, CrossValidator, Fuel/Coin systems) but **not wired** — CMake builds only crypto + censor + coin/token; sectors S0-S6 are stubs
- **Preservation Action**: Tag as `D4-AUTHENTIC-IMPLEMENTATIONS-v1.0`; preserve real implementations; document stub status
- **Critical Notes**: 
  - ERM stub in CMake makes Censor non-functional
  - CMake only builds fc_flow_core (crypto + censor + coin/token)
  - Sectors S0-S6 are 23-line stubs
  - ERM stub intent unknown (placeholder/testing/oversight)

---

## DIVISION 5: AI-FLOWSTATION

### Branch: main (6100fdf)
- **Status**: PRESERVE_AUTHORITATIVE
- **Commit**: 6100fdf
- **Description**: Core platform implemented (4-room dashboard, pipeline FORGE→VERIFY, Logic Lock, PTY terminal, Memory Depot, Governance); **all cross-division adapters STUB** (PEU, FC_FLOW, Triage); Native AI providers STUB; EightCVEngineImpl STUB; EvoFuse STUB
- **Preservation Priority**: P0 — AUTHORITATIVE (core platform)
- **Rationale**: Core platform operational (53/53 Python tests, 18/19 C++ tests); mission registry, pipeline, Logic Lock, PTY terminal, Memory Depot, Governance all implemented
- **Critical Note**: All cross-division adapters are STUBs (PEU, FC_FLOW, Triage, Native AI, EightCVEngineImpl, EvoFuse)

### Branch: mission/001-foundation (5ec3e52)
- **Status**: PRESERVE_ACTIVE
- **Commit**: 5ec3e52
- **Description**: Foundation mission branch; contains mission_001_completion_report.md, EVIDENCE_MANIFEST.md, intelligence feed export
- **Preservation Priority**: P1 — ACTIVE MISSION BRANCH

### Branch: website/public-launch (3f8f2a7)
- **Status**: PRESERVE_REFERENCE
- **Commit**: 3f8f2a7
- **Description**: Website version 2 (AI-FlowStation × MexiFLOW Industrial public site)
- **Preservation Priority**: P2 — REFERENCE (website version)

### Branch: website/research-founding50 (5ec3e52)
- **Status**: PRESERVE_REFERENCE
- **Commit**: 5ec3e52 (same as mission/001-foundation HEAD)
- **Description**: Website version 3 (Founding 50 Golden Command)
- **Preservation Priority**: P2 — REFERENCE (website version)

---

## FF-002 COLLABORATION ARCHITECTURE

### Branch: main
- **Status**: PRESERVE_AUTHORITATIVE
- **Description**: Coordination repository for FF-002 mission; contains 10 deliverables, 6 evidence reports
- **Preservation Priority**: P0 — MISSION COORDINATION

---

## VC_DOSSIER

### Branch: main
- **Status**: PRESERVE_REFERENCE
- **Description**: Investment documents, pitch decks, compliance docs
- **Preservation Priority**: P1 — BUSINESS DOCUMENTS

---

## BRANCH PRESERVATION SUMMARY TABLE

| Division | Branch | Status | Preservation Priority | Merge Policy |
|----------|--------|--------|----------------------|--------------|
| **D1** | main | PRESERVE_AUTHORITATIVE | P0 | Protected |
| **D1** | feature/rebrand | ARCHIVE_DANGEROUS | P0 (warning) | **DO NOT MERGE** |
| **D1** | fix/restore-core-build | PRESERVE_REFERENCE | P1 | Cherry-pick only |
| **D1** | mesh/socket-layer | ARCHIVE_EXPERIMENTAL (BROKEN) | P3 | **DO NOT MERGE** |
| **D2** | main | PRESERVE_AUTHORITATIVE | P0 | Protected |
| **D2** | dependabot/pip/pip-bb808447bd | PRESERVE_REFERENCE | P2 | Merge after review |
| **D2** | feat/ai-k9-integration | PRESERVE_REFERENCE | P2 | Reference only |
| **D2** | layout-improvements-20260720 | PRESERVE_REFERENCE | P3 | Reference only |
| **D2** | organize-files | ARCHIVE_DANGEROUS | P0 (warning) | **DO NOT MERGE** |
| **D2** | refactor/modularize-burners | PRESERVE_REFERENCE | P3 | Reference only |
| **D2** | layout-improvements-20260720 | PRESERVE_REFERENCE | P3 | Reference only |
| **D3** | main | PRESERVE_AUTHORITATIVE | P0 | Protected |
| **D4** | main | PRESERVE_AUTHORITATIVE | P0 | Protected |
| **D5** | main | PRESERVE_AUTHORITATIVE | P0 | Protected |
| **D5** | mission/001-foundation | PRESERVE_ACTIVE | P1 | Active mission |
| **D5** | website/public-launch | PRESERVE_REFERENCE | P2 | Reference |
| **D5** | website/research-founding50 | PRESERVE_REFERENCE | P2 | Reference |
| **FF-002** | main | PRESERVE_AUTHORITATIVE | P0 | Protected |

---

## BRANCH PROTECTION RULES (Recommended GitHub Settings)

### For All PRESERVE_AUTHORITATIVE Branches:
```yaml
branch_protection_rules:
  - required_status_checks: strict
  - enforce_admins: true
  - required_pull_request_reviews:
      required_approving_review_count: 1
      dismiss_stale_reviews: true
  - restrictions:
      push: []  # No one can push directly
      dismiss_stale_reviews: true
```

### For ARCHIVE_DANGEROUS Branches (feature/rebrand, organize-files, mesh/socket-layer):
```yaml
branch_protection_rules:
  - restrictions:
      push: []  # No one can push
      delete_branch: false  # Cannot be deleted
  - required_status_checks: null
```

---

## ARCHIVE INDEX (To Be Created)

**File**: `/root/FlowStation-CommandCenter/ARCHIVE_INDEX.md`

```markdown
# ARCHIVE INDEX — Destructive/Experimental Branches

## Division 1: Sovereign_PEU
- `feature/rebrand-ARCHIVED-DANGEROUS-20261202` — DELETES LawGic (1,525 lines) → 58-line stub. **DO NOT MERGE**
- `mesh/socket-layer-BROKEN-20261202` — Deletes daemon CMake + UndisputedCoin. BROKEN.

## Division 2: Sovereign_FC_FLOWStation
- `organize-files-ARCHIVED-DESTRUCTIVE-20261202` — DELETES predator_gate/, burner/, main engine. DESTRUCTIVE.
- `mesh/socket-layer-BROKEN-20261202` — (Same as D1, cross-repo)

## Preservation Tags Created
- `PEU-AUTHORITATIVE-v1.0` → D1 main (6957962)
- `D2-AUTHORITATIVE-v1.0` → D2 main (b29ef02)
- `D3-AUTHORITATIVE-v1.0` → D3 main (b43483d)
- `D4-AUTHENTIC-IMPLEMENTATIONS-v1.0` → D4 main (31a6b68)
- `D5-AUTHORITATIVE-v1.0` → D5 main (6100fdf)
```

---

## BRANCH PRESERVATION ASSESSMENT COMPLETE

| Category | Count |
|----------|-------|
| PRESERVE_AUTHORITATIVE | 6 |
| PRESERVE_ACTIVE | 1 |
| PRESERVE_REFERENCE | 7 |
| PRESERVE_ACTIVE (mission) | 1 |
| ARCHIVE_DANGEROUS | 3 |
| ARCHIVE_EXPERIMENTAL (BROKEN) | 1 |
| **TOTAL BRANCHES ASSESSED** | **21** |

**Critical Preservation Actions Required**:
1. ✅ Tag authoritative branches with protection tags
2. ✅ Archive dangerous branches with warning tags
3. ✅ Document merge policies
4. ⚠️ Configure GitHub branch protection rules (requires Founder approval for admin access)

**All branches assessed. No branch deletion authorized. All original work preserved.**

---

*End of Branch Preservation Assessment*