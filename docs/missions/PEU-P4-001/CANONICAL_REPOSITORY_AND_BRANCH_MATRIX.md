# CANONICAL_REPOSITORY_AND_BRANCH_MATRIX.md
## PEU-P4-001 Canonical Repository and Branch Matrix
**Mission**: PEU-P4-001 — Sovereign PEU Architecture Identity & Functional Reconciliation  
**Date**: 2026-12-05  
**Authority**: Founder — Juan Jaime Rivera Zamorano  
**Classification**: FOUNDER-LEVEL ARCHITECTURE INTELLIGENCE  

---

## 1. REPOSITORY BASELINE MATRIX

| Repository | Division | Local Path | Remote URL | Current Branch | HEAD Commit | Status |
|------------|----------|------------|------------|----------------|-------------|--------|
| **Sovereign_PEU** | 1 (Primary) | `/root/FlowStation-CommandCenter/repos/Sovereign_PEU` | `https://github.com/BadMFBox/Sovereign_PEU.git` | `main` | `6957962b7e82c45265887d96bf81397a0bc8be36` | **Baseline** |
| **Sovereign_FC_FLOWStation** | 2 | `/root/FlowStation-CommandCenter/repos/Sovereign_FC_FLOWStation` | `https://github.com/BadMFBox/Sovereign_FC_FLOWStation.git` | `main` | `b29ef02` | Division 2 |
| **Triage_Monitus-** | 3 | `/root/FlowStation-CommandCenter/repos/Triage_Monitus-` | `b43483d` | Division 3 |
| **FC_FLOW-** | 4 | `/root/FlowStation-CommandCenter/repos/FC_FLOW-` | `31a6b68` | Division 4 |
| **AI-FlowStation** | 5 | `/root/FlowStation-CommandCenter/repos/AI-FlowStation` | `e660777` | Division 5 (Reports) |

---

## 2. SOVEREIGN_PEU (D1) — BRANCH MATRIX

### 2.1 Local Branches

| Branch | Commit | Message | Status | Key Characteristics |
|--------|--------|---------|--------|---------------------|
| `main` * | `6957962` | fix: restore two-factor token system and core build | **Baseline** | Current production baseline; 6 rooms complete |
| `fix/restore-core-build` | `9f2be87` | fix: restore two-factor token system and core build | Merged | EVP_MAC migration, core build fixes |
| `w4-reconstruction` | `6957962` | (same as main) | Local | W4 worktree |

### 2.2 Remote-Tracking Branches

| Branch | Remote Commit | Message | Status | Key Characteristics |
|--------|---------------|---------|--------|---------------------|
| `origin/feature/rebrand` | `f83c5e0` | WIP: Pre-rebrand checkpoint | **DIVERGENT** | 6-sector architecture; S2/S3 stubs; LawGic deleted |
| `origin/fix/restore-core-build` | `9f2be87` | fix: restore two-factor token system and core build | **MERGED** | EVP_MAC migration, core build fixes |
| `origin/mesh/socket-layer` | `f0666e9` | Enhanced transport | **FEATURE** | HKDF, AEAD, NonceStore, transfer tokens, priority dispatch |
| `origin/main` | `6957962` | Same as local main | SYNCED | Baseline |

### 2.3 Branch Comparison: `main` vs `feature/rebrand`

| Aspect | `main` (6957962) | `feature/rebrand` (f83c5e0) |
|--------|------------------|-----------------------------|
| **Architecture** | 5-room daemon-centric | 6-sector explicit |
| **Room 2 (LawGic)** | 1,060 lines — **Complete** | 58 lines — **STUB** (Evo Fuse) |
| **Room 3 (Retribution)** | 910 lines — **Complete** | 23 lines — **STUB** (Vortex) |
| **Room 4 (AiZone)** | 58 KB — **Complete** | 26 KB — **Complete** |
| **Room 5 (SIT)** | 37 KB — **Complete** | 26 KB — **Complete** |
| **Build Targets** | `sovereign_daemon` (1) | 4 executables |
| **Room Linkage** | Only Room 2 linked | All 6 sectors linked |
| **Tests** | 18 targets (Room 2 test MISSING) | 28+ targets (all rooms) |
| **Mesh Transport** | Basic UnixRelay | Enhanced (HKDF, AEAD, NonceStore) |

### 2.4 Branch Comparison: `main` vs `mesh/socket-layer`

| Aspect | `main` | `mesh/socket-layer` |
|--------|--------|---------------------|
| **Transport** | Basic UnixRelay (AF_UNIX, no crypto) | Enhanced (HKDF, AEAD, NonceStore) |
| **Daemon Integration** | Complete | **MISSING** — daemon not integrated |
| **Crypto** | None on transport | HKDF-SHA256, ChaCha20-Poly1305 AEAD |
| **Replay Protection** | None | NonceStore (30s/8192 entries) |
| **Priority Dispatch** | None | AUTHORITY > EMERGENCY > STANDARD > GATE |

### 2.3 Branch Comparison: `main` vs `fix/restore-core-build`

| Aspect | `main` | `fix/restore-core-build` |
|--------|--------|-------------------------|
| **Status** | Current baseline | **MERGED** at `46e671e` |
| **Key Changes** | Current baseline | EVP_MAC migration, core build fixes |

---

## 2. SOVEREIGN_FC_FLOWSTATION (D2) — BRANCH MATRIX

### 2.1 Local Branches

| Branch | Commit | Message | Status | Key Characteristics |
|--------|--------|---------|--------|---------------------|
| `main` * | `b29ef02` | Update README.md | **Baseline** | Clean working tree |
| `organize-files` | (remote) | File reorganization | **MERGED** | DELETES core build system, AiZQuad Lab |
| `refactor/modularize-burners` | (remote) | Burner modularization | Feature | Burner modularization |
| `feat/ai-k9-integration` | (remote) | AI K9 integration | Feature | AI K9 integration |
| `layout-improvements-20260720` | (remote) | Layout improvements | Feature | Layout improvements |
| `w4-reconstruction` | (local) | — | Local | Previously at main HEAD |

### 2.2 Remote-Tracking Branches

| Branch | Remote Commit | Message | Status |
|--------|---------------|---------|--------|
| `origin/dependabot/pip/pip-bb808447bd` | (not checked out) | Dependency update | Automated |
| `origin/feat/ai-k9-integration` | (remote) | AI K9 integration | Feature |
| `origin/layout-improvements-20260720` | (remote) | Layout improvements | Feature |
| `origin/organize-files` | (remote) | File reorganization | **MERGED** — DELETES core build |
| `origin/refactor/modularize-burners` | (remote) | Burner modularization | Feature |
| `origin/main` | `b29ef02` | Same as local main | SYNCED |

---

## 3. TRIAGE_MONITUS- (D3) — BRANCH MATRIX

### 3.1 Local Branches

| Branch | Commit | Message | Status |
|--------|--------|---------|--------|
| `main` * | `b43483d` | Update README.md | **Baseline** |
| `w4-reconstruction` | (local) | — | Local |

### 3.2 Remote-Tracking Branches

| Branch | Remote Commit | Message | Status |
|--------|---------------|---------|--------|
| `origin/main` | `b43483d` | Same as local main | SYNCED |

---

## 4. FC_FLOW- (D4) — BRANCH MATRIX

### 4.1 Local Branches

| Branch | Commit | Message | Status |
|--------|--------|---------|--------|
| `main` * | `31a6b68` | Add core engine - FlowStation integration ready | **Baseline** |
| `w4-reconstruction` | (local) | — | Local |

### 4.2 Remote-Tracking Branches

| Branch | Remote Commit | Message | Status |
|--------|---------------|---------|--------|
| `origin/main` | `31a6b68` | Same as local main | SYNCED |

### 4.2 Key Local Changes (Uncommitted)

| File | Status | Description |
|------|--------|-------------|
| `core_engine/src/enforcement/censor.cpp` | Modified | Local security hardening changes |
| `core_engine/build/*` | Modified/Deleted | Build artifacts (CMakeFiles, binaries, etc.) |
| `core_engine/src/enforcement/censor.cpp.bak` | Untracked | Backup of censor.cpp |

---

## 5. AI-FLOWSTATION (D5) — BRANCH MATRIX

### 5.1 Local Branches

| Branch | Commit | Message | Status |
|--------|--------|---------|--------|
| `main` | (remote) | Original baseline | Remote |
| `mission/001-foundation` | (remote) | Foundation mission | Remote |
| `rebuild/peu-evidence-baseline` * | `e660777` | VENTURA DOSSIER + TECUANI COMMEMORATIVE | **Current** |
| `w4-reconstruction` | (local) | — | Local |
| `website/public-launch` | (remote) | Website | Remote |
| `website/research-founding50` | (remote) | Website | Remote |

### 5.2 Remote-Tracking Branches

| Branch | Remote Commit | Message | Status |
|--------|---------------|---------|--------|
| `origin/main` | (remote) | Original baseline | SYNCED |
| `origin/mission/001-foundation` | (remote) | Foundation mission | SYNCED |
| `origin/rebuild/peu-evidence-baseline` | `e660777` | Current | SYNCED |
| `origin/website/public-launch` | (remote) | Website | SYNCED |
| `origin/website/research-founding50` | (remote) | Website | SYNCED |

---

## 3. COMMIT ANCESTRY — KEY RELATIONSHIPS

### Sovereign_PEU Key Commits

```
6957962 - fix: restore two-factor token system and core build (HEAD main)
├── b276980 - fix: restore two-factor token system and core build
├── 9f2be87 - fix: restore two-factor token system and core build
├── 35a12eb - Merge branch 'main' of github.com:BadMFBox/Sovereign_PEU
├── 46e671e - merge: fix/restore-core-build → main
│   ├── b369b1e - feat: wire harden() into daemon startup
│   └── 4c57dc3 - feat: EVP_MAC migration + undisputed_coin hardening
├── c485db9 - fix: restore two-factor token system and core build
├── dfa9f1c - build: add complete CMake infrastructure for all targets and tests
├── e54c8a1 - Add files via upload
├── 06d5cc0 - Update README.md
├── f0666e9 - feat(mesh): add HKDF helpers, transfer token signing/verif, decoy adapter
├── b91dc89 - chore(mesh): add sovereign_tune script, examples mesh_example, unit tests
├── 83bacb1 - feat(mesh): add mesh_socket.hpp with deque-based NonceStore, AEAD, tuning, priority dispatcher
├── 6cd35b2 - Add files via upload
├── d666c3a - perf(bench): add bench server/client, run script, CMake entries
├── 742ec5a - feat(transport): add lightweight TCP transport server + client example
├── 562ef1b - Fix brace placement in sovereign_daemon.cpp boot error path
├── a9c274e - fix(fc_flow): securely wipe expired tokens before erasure
├── 73f0590 - chore: update ram_wiper.hpp (no functional change)

feature/rebrand (f83c5e0) - WIP: Pre-rebrand checkpoint
├── cb7f8e1 - WIP: Pre-rebrand checkpoint
├── de8737d - WIP: mid-refactor snapshot before recovering room_core/fc_flow_core from history
├── 344938b - feat: wire harden() into daemon startup + restore core build
└── 6957962 - common ancestor with main
```

### Key Divergence Point

**`6957962`** — Common ancestor of `main` and `feature/rebrand`. After this commit, `feature/rebrand` diverges with major architectural restructuring (deletes LawGic, Retribution; adds sector model).

### Key Merge Points

| Merge Commit | Merged Branch | Into | Date | Significance |
|--------------|---------------|------|------|--------------|
| `46e671e` | `fix/restore-core-build` | `main` | — | EVP_MAC migration, build fixes |
| `35a12eb` | `origin/main` | `main` | — | Upstream merge |

---

## 5. TAG INVENTORY

### Sovereign_PEU Tags

| Tag | Commit | Date | Notes |
|-----|--------|------|-------|
| `v0.1.0-stable` | (not resolved) | — | Early stable |
| `v1.0-SOVEREIGN-LIVE` | (not resolved) | — | Production milestone |
| `v1.0-mesh-live` | (not resolved) | — | Mesh activation |
| `v1.1-FIRST-GRANTED` | (not resolved) | — | First grant issuance |

### Triage_Monitus- Tags

| Tag | Commit | Date | Notes |
|-----|--------|------|-------|
| `v1.0.0` | (not resolved) | — | Release tag |

### Other Repositories

| Repository | Tags |
|------------|------|
| Sovereign_FC_FLOWStation | None |
| Triage_Monitus- | `v1.0.0` |
| FC_FLOW- | None |
| AI-FlowStation | None |

---

## 4. WORKING TREE STATE

### 3.1 Sovereign_PEU (Main)
- **Modified**: `tests/CMakeLists.txt` (+test_room2 target)
- **Untracked**: `Testing/`, `build_test/`

### 3.2 Sovereign_PEU (Feature/Rebrand Worktree)
- **Clean** — No modifications

### 3.2 Sovereign_FC_FLOWStation
- **Clean** — No modifications

### 3.3 Triage_Monitus-
- **Untracked**: `build_test/`

### 3.4 FC_FLOW-
- **Modified**: `core_engine/build/*` (build artifacts), `core_engine/src/enforcement/censor.cpp`
- **Untracked**: `core_engine/build/CMakeFiles/3.31.6/`, `core_engine/src/enforcement/censor.cpp.bak`

### 3.5 AI-FlowStation
- **Modified**: `README.md`
- **Untracked**: 100+ files (reports, builds, logs, configs)

---

## 5. GIT BUNDLE VERIFICATION

All 5 repositories bundled and verified:

| Repository | Bundle | SHA256 | Status |
|-----------|--------|--------|--------|
| Sovereign_PEU | `sovereign_peu.bundle` | `57fac8d2efd0697830bf1db8507021b04eebd834459e6e9b97cfeaa78ddae150` | ✅ Verified |
| Sovereign_FC_FLOWStation | `sovereign_fc_flowstation.bundle` | `43158f89710480be6514d2e7b75fb6bf7d63eaa7b88b3085ebcf24179d5418bd` | ✅ Verified |
| Triage_Monitus- | `triage_monitus.bundle` | `3143fe2acc30a967fcd6b95d452b06b916b1ab3130c0e96d99a3b69cbfbe58e3` | ✅ Verified |
| FC_FLOW- | `fc_flow.bundle` | `3ff23292739c23c2a42ea9858fb470dde752a7d4c6a14192d5e2612291d32ea2` | ✅ Verified |
| AI-FlowStation | `ai_flowstation.bundle` | `687727d17c17253836e01951c6982f48dc9ba7a34d6f54efbc5c176022ce20ce` | ✅ Verified |

---

## 6. HISTORICAL BRANCH PRESERVATION STATUS

| Branch | Repository | Status | Key Content | Recovery Command |
|--------|------------|--------|-------------|------------------|
| `feature/rebrand` | Sovereign_PEU | **PRESERVED** | LawGic deleted, Room 3 archived, 6-sector arch | `git show origin/feature/rebrand:src/rooms/room2_lawgic/` |
| `mesh/socket-layer` | Sovereign_PEU | **PRESERVED** | HKDF, AEAD, NonceStore, transfer tokens | `git show origin/mesh/socket-layer:include/mesh_socket.hpp` |
| `fix/restore-core-build` | Sovereign_PEU | **MERGED** | EVP_MAC migration, core build fixes | Parent of `46e671e` |
| `organize-files` | Sovereign_FC_FLOWStation | **MERGED** | Deleted core build system, AiZQuad Lab | `git show 45f5972^:path` |
| `refactor/modularize-burners` | Sovereign_FC_FLOWStation | **FEATURE** | Burner modularization | `git show origin/refactor/modularize-burners` |
| `feat/ai-k9-integration` | Sovereign_FC_FLOWStation | **FEATURE** | AI K9 integration | `git show origin/feat/ai-k9-integration` |
| `mesh/socket-layer` | Sovereign_PEU | **FEATURE** | HKDF, AEAD, NonceStore, transfer tokens | `git show origin/mesh/socket-layer:include/mesh_socket.hpp` |

---

*Prepared by: PEU-P4-001 Architecture Agent*  
*Date: 2026-12-05*  
*Authority: Founder — Juan Jaime Rivera Zamorano*  
*File: `/root/FlowStation-CommandCenter/repos/AI-FlowStation/docs/missions/PEU-P4-001/CANONICAL_REPOSITORY_AND_BRANCH_MATRIX.md`*