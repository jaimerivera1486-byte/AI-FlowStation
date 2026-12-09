# W3-P0 Branch, Tag, and Commit Inventory

**Mission:** W3-P0 — Baseline Preservation & Repository Archaeology  
**Date:** 2026-12-04  
**Authority:** Founder — Sole Final Decision-Maker  
**Classification:** READ-ONLY INSPECTION / PRESERVATION / DOCUMENTATION

---

## 1. EXECUTIVE SUMMARY

Complete inventory of all discoverable branches, tags, and relevant commits across all five repositories. Each entry includes repository, branch/tag name, commit hash, commit message, and relationship to other branches where determinable.

---

## 2. SOVEREIGN_PEU (Division 1) — DETAILED INVENTORY

### 2.1 Branches

| Branch | Type | Commit Hash | Commit Message | Relationship |
|--------|------|-------------|----------------|--------------|
| `main` | Local (HEAD) | `6957962b7e82c45265887d96bf81397a0bc8be36` | fix: restore two-factor token system and core build | Primary |
| `feature/rebrand` | Remote | *Not checked out* | Major rebrand - deletes LawGic, adds EvoFuse stub | Divergent |
| `fix/restore-core-build` | Remote | *Not checked out* | Build restoration | Ancestor of main |
| `mesh/socket-layer` | Remote | *Not checked out* | Enhanced transport (HKDF, AEAD, NonceStore) | Feature branch |

### 2.2 Tags

| Tag | Commit Hash | Date | Notes |
|-----|-------------|------|-------|
| `v0.1.0-stable` | *Not resolved* | — | Early stable |
| `v1.0-SOVEREIGN-LIVE` | *Not resolved* | — | Production milestone |
| `v1.0-mesh-live` | *Not resolved* | — | Mesh activation |
| `v1.1-FIRST-GRANTED` | *Not resolved* | — | First grant issuance |

### 2.3 Key Commits (Last 20)

| Commit Hash | Date | Message | Significance |
|-------------|------|---------|--------------|
| `6957962b7e82c45265887d96bf81397a0bc8be36` | — | fix: restore two-factor token system and core build | HEAD - current baseline |
| `b276980` | — | fix: restore two-factor token system and core build | Duplicate fix |
| `9f2be87` | — | fix: restore two-factor token system and core build | Duplicate fix |
| `35a12eb` | — | Merge branch 'main' of github.com:BadMFBox/Sovereign_PEU | Merge |
| `46e671e` | — | merge: fix/restore-core-build → main | Merge of fix branch |
| `b369b1e` | — | feat: wire harden() into daemon startup | Hardening integration |
| `4c57dc3` | — | feat: EVP_MAC migration + undisputed_coin hardening | Crypto upgrade |
| `c485db9` | — | fix: restore two-factor token system and core build | Earlier fix |
| `dfa9f1c` | — | build: add complete CMake infrastructure for all targets and tests | Build system complete |
| `e54c8a1` | — | Add files via upload | Bulk upload |
| `06d5cc0` | — | Update README.md | Documentation |
| `f0666e9` | — | feat(mesh): add HKDF helpers, transfer token signing/verif, decoy adapter and tests | Mesh crypto |
| `b91dc89` | — | chore(mesh): add sovereign_tune script, examples mesh_example, and unit tests | Testing |
| `83bacb1` | — | feat(mesh): add mesh_socket.hpp with deque-based NonceStore, AEAD, tuning, and priority dispatcher | Transport layer |
| `6cd35b2` | — | Add files via upload | Bulk upload |
| `d666c3a` | — | perf(bench): add bench server/client, run script, CMake entries | Benchmarks |
| `742ec5a` | — | feat(transport): add lightweight TCP transport server + client example | Transport |
| `562ef1b` | — | Fix brace placement in sovereign_daemon.cpp boot error path | Bug fix |
| `a9c274e` | — | fix(fc_flow): securely wipe expired tokens before erasure | Token cleanup |
| `73f0590` | — | chore: update ram_wiper.hpp (no functional change) | Maintenance |

### 2.4 Branch Relationships

```
feature/rebrand (divergent - major rebrand)
    │
    ├── Deletes: LawGic (38KB → 0)
    ├── Adds: EvoFuse stub (93 lines)
    ├── Renames: Multiple rooms
    │
fix/restore-core-build → main (merged at 46e671e)
    │
mesh/socket-layer (independent feature branch)
    ├── HKDF helpers
    ├── AEAD encryption
    ├── NonceStore for replay protection
    ├── Transfer token signing/verification
```

---

## 3. SOVEREIGN_FC_FLOWSTATION (Division 2) — DETAILED INVENTORY

### 3.1 Branches

| Branch | Type | Commit Hash | Commit Message | Relationship |
|--------|------|-------------|----------------|--------------|
| `main` | Local (HEAD) | `b29ef0217cddec1e1ff70945f1b243a8c59a6dd8` | Update README.md | Primary |
| `dependabot/pip/pip-bb808447bd` | Remote | *Not checked out* | Dependency update | Automated |
| `feat/ai-k9-integration` | Remote | *Not checked out* | AI K9 integration | Feature |
| `layout-improvements-20260720` | Remote | *Not checked out* | Layout improvements | Feature |
| `organize-files` | Remote | *Not checked out* | File reorganization | **DELETES CORE IMPL** |
| `refactor/modularize-burners` | Remote | *Not checked out* | Burner modularization | Refactor |

### 3.2 Tags: None

### 3.3 Key Commits (Last 20)

| Commit Hash | Message | Significance |
|-------------|---------|--------------|
| `b29ef02` | Update README.md | HEAD |
| `3a94b18` | Update README.md | Documentation |
| `66dd781` | Update README.md | Documentation |
| `7fcfbb3` | Update README.md | Documentation |
| `3c2650b` | Update License | License |
| `0009756` | Add files via upload | Bulk upload |
| `c8a6e82` | Add files via upload | Bulk upload |
| `e9a1b56` | Merge pull request #4 from BadMFBox/dependabot/pip/pytest-9.0.3 | Dependency merge |
| `45f5972` | Merge pull request #5 from BadMFBox/organize-files | **MERGE OF DESTRUCTIVE BRANCH** |
| `327df4d` | Bump pytest from 8.2.2 to 9.0.3 | Dependency |
| `a07fc76` | Update master.key | Key rotation |
| `c77b834` | Delete FLOWSTATION — Sovereign Build System (1) | **DELETION** |
| `b991f18` | Delete AiZQuad Lab - Sovereign PEU | **DELETION** |
| `6ba0eb4` | Update License | License |
| `36e0a0b` | Update README.md | Documentation |
| `3db4273` | Update README.md | Documentation |
| `57f64a4` | Update README.md | Documentation |
| `e7cc578` | Add burner modules | Feature |
| `52a9848` | Initial commit: Sovereign-FlowStation + BadMFTerminal + 8CORE + Room Zero + 16_LawGic | Foundation |
| `b6aa541` | Predator gate C++ + Python bridge - needs mesh integration | Bridge |

### 3.4 Critical Finding: `organize-files` Branch

**Commit `45f5972` merges `organize-files` into main.** This branch contains destructive deletions:
- `c77b834` — "Delete FLOWSTATION — Sovereign Build System (1)"
- `b991f18` — "Delete AiZQuad Lab - Sovereign PEU"

These deletions may have removed core implementations that exist only in earlier commits.

---

## 4. TRIAGE_MONITUS- (Division 3) — DETAILED INVENTORY

### 4.1 Branches

| Branch | Type | Commit Hash | Commit Message |
|--------|------|-------------|----------------|
| `main` | Local (HEAD) | `b43483d9748e46f0bf3e50b4d8034eb1bd657610` | Update README.md |

### 4.2 Tags

| Tag | Commit Hash | Notes |
|-----|-------------|-------|
| `v1.0.0` | *Not resolved* | Release tag |

### 4.3 Key Commits (Last 20)

| Commit Hash | Message | Significance |
|-------------|---------|--------------|
| `b43483d` | Update README.md | HEAD |
| `9b8e0af` | Update README.md | Documentation |
| `7644700` | Update README.md | Documentation |
| `494e928` | Update CLINICAL_DOCTORINE(not a official medical product) .md | Documentation |
| `1a3ad72` | Merge branch 'main' of https://github.com/BadMFBox/Triage_Monitus- | Merge |
| `6986886` | fix: update GitHub Actions to v4 (deprecated v3) | CI/CD |
| `c1adff5` | Update ARCHITECTURE.md | Architecture doc |
| `e284ce6` | Fix build: Complete FDA additions, silence OpenSSL warnings, all tests passing (6/6) | **Build fix + test validation** |
| `c60795a` | feat: FDA 2026 compliance features - audit logging, SBOM, CVD process, version metadata | Compliance |
| `2943774` | Update LICENSE.MD | License |
| `da725b3` | Create LICENSE.MD | License |
| `423a05f` | Update Build.MD | Build doc |
| `673f041` | Update ATTACK_SCENARIOS.md | Attack docs |
| `5724e09` | Update ARCHITECTURE.md | Architecture doc |
| `d4b409a` | Update README.md | Documentation |
| `3209ad4` | docs: add battle-tested attack suite results | Test evidence |
| `87bcda5` | feat: 20-second torture test - 900,867 attacks blocked (100% success) | **Security validation** |
| `662c6a7` | feat: add minimal proof test (replaces test_dialysis_system) | Testing |
| `50504ce` | feat: working crypto engine with glibc/OpenSSL fixes | Crypto fix |
| `3c7f206` | Create ATTACK_SCENARIOS.md | Documentation |

### 4.4 Key Components (Evidence Status)

| Component | Source Path | Status | Evidence Classification |
|-----------|-------------|--------|------------------------|
| MonitusProofEngine | `src/sectors/s0_monitus/monitus_proof_engine.cpp` | SOURCE_PRESENT, IMPLEMENTED | HMAC-SHA256 generation |
| ExecutorNode | `src/sectors/s5_executor/executor_node.cpp` | SOURCE_PRESENT, IMPLEMENTED | **XOR verification (mismatch)** |
| CrossoverNode | `src/sectors/s3_crossover/crossover_node.cpp` | SOURCE_PRESENT | SHA-256 challenge |
| Dual Lock | `src/sectors/s0_monitus/monitus_proof_engine.cpp` | IMPLEMENTED | 2-of-2 witness |

---

## 5. FC_FLOW- (Division 4) — DETAILED INVENTORY

### 5.1 Branches

| Branch | Type | Commit Hash | Commit Message |
|--------|------|-------------|----------------|
| `main` | Local (HEAD) | `31a6b68dd131da8c937665b6b78bc29cc093c59f` | Add core engine - FlowStation integration ready |

### 5.2 Tags: None

### 5.3 Commits

| Commit Hash | Message | Significance |
|-------------|---------|--------------|
| `31a6b68` | Add core engine - FlowStation integration ready | HEAD - only 2 commits total |
| `f5e9cdb` | Initial commit: FC_FLOW core engine | Foundation |

### 5.4 Local Changes vs Commit 31a6b68

| File | Changes |
|------|---------|
| `core_engine/src/enforcement/censor.cpp` | 1. Warrant/GL validation split into variables<br>2. Added TOKEN_FORGE, FUEL_DRAIN, REPLAY_ATTACK to zero-tolerance incidents |

---

## 6. AI-FLOWSTATION (Division 5) — DETAILED INVENTORY

### 6.1 Branches

| Branch | Type | Commit Hash | Notes |
|--------|------|-------------|-------|
| `main` | Local (HEAD) | `6100fdf5eb69af4519c6680f553826228b64009e` | Primary |
| `mission/001-foundation` | Local/Remote | *Not checked out* | Foundation mission |
| `website/public-launch` | Local/Remote | *Not checked out* | Website |
| `website/research-founding50` | Local/Remote | *Not checked out* | Website |

### 6.2 Tags: None

### 6.3 Key Commits (Last 15)

| Commit Hash | Message | Significance |
|-------------|---------|--------------|
| `6100fdf` | MISSION R-004: Native Operator Terminal Integration | HEAD |
| `15131f0` | Add MISSION R-003 Flow Operations report | Reporting |
| `e6196cc` | feat(alas): finalize Commander's Choice Tecuani Imperial founding collection | Branding |
| `ff6c44f` | MISSION 025: MexiFLOW Industrial boot & showcase | Industrial demo |
| `4c45280` | feat: add AI-FlowStation public website and Pages deployment | Website |
| `d69936e` | Mission 001: checkpoint 2 — corrected report with original-mission mapping | Reconciliation |
| `a8b2424` | Mission 001: add completion report | Reporting |
| `5516c98` | Mission 001: AI-FlowStation foundation build | Foundation |
| `8c36653` | Update issue templates | CI/CD |
| `9956a58` | Update FUNDING.yml with funding model placeholders | Funding |
| `c6174dd` | Update README.md | Documentation |
| `bac1d3d` | Update README.md | Documentation |
| `5ce15e0` | Update README.md | Documentation |
| `c06be3c` | Initial commit | Foundation |

---

## 7. COMMIT RELATIONSHIP MATRIX

| Division | Repository | Key Divergences |
|----------|------------|-----------------|
| 1 | Sovereign_PEU | `feature/rebrand` deletes LawGic; `mesh/socket-layer` has enhanced transport |
| 2 | Sovereign_FC_FLOWStation | `organize-files` merged - deleted core build system and AiZQuad |
| 3 | Triage_Monitus- | Single branch; FDA compliance focus |
| 4 | FC_FLOW- | Only 2 commits; minimal history |
| 5 | AI-FlowStation | Mission branches; report/documentation focused |

---

## 8. UNREACHABLE/DANGLING COMMITS

| Repository | `git fsck --full` | Notes |
|------------|-------------------|-------|
| Sovereign_PEU | Clean | No unreachable objects |
| Others | Not executed | Would require separate execution |

---

*Prepared by: W3-P0 Baseline Preservation Agent*  
*Date: 2026-12-04*  
*Authority: Founder retains sole final authority*  
*File: `/root/FlowStation-CommandCenter/repos/AI-FlowStation/w3_p0_reports/W3_P0_BRANCH_TAG_AND_COMMIT_INVENTORY.md`*