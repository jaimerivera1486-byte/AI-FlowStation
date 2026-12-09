# PEU_BRANCH_AND_COMMIT_EVIDENCE.md
## Phase 3 — Branch and Commit Evidence

**Mission:** PEU-P3-AIR-001 — Sovereign PEU Architecture Identity & Functional Reconciliation  
**Date:** 2026-12-05  
**Authority:** Founder — Juan Jaime Rivera Zamorano  

---

## 1. REPOSITORY BASELINE VERIFICATION

### 1.1 Sovereign PEU (Primary)

| Property | Value |
|----------|-------|
| **Repository** | `jaimerivera1486-byte/Sovereign_PEU` |
| **Local Path** | `/root/FlowStation-CommandCenter/repos/Sovereign_PEU` |
| **Remote URL** | `https://github.com/BadMFBox/Sovereign_PEU.git` |
| **Current Branch** | `main` (HEAD: `6957962b7e82c45265887d96bf81397a0bc8be36`) |
| **Working Tree** | Modified: `tests/CMakeLists.txt`; Untracked: `Testing/`, `build_test/` |

### 1.2 Related Repositories

| Repository | Local Path | Current HEAD | Remote |
|------------|------------|--------------|--------|
| Sovereign_FC_FLOWStation | `/root/FlowStation-CommandCenter/repos/Sovereign_FC_FLOWStation` | `b29ef02` | `BadMFBox/Sovereign_FC_FLOWStation` |
| Triage_Monitus- | `/root/FlowStation-CommandCenter/repos/Triage_Monitus-` | `b43483d` | `BadMFBox/Triage_Monitus-` |
| FC_FLOW- | `/root/FlowStation-CommandCenter/repos/FC_FLOW-` | `31a6b68` | `BadMFBox/FC_FLOW-` |
| AI-FlowStation | `/root/FlowStation-CommandCenter/repos/AI-FlowStation` | `6100fdf` | `jaimerivera1486-byte/AI-FlowStation` |

---

## 2. BRANCH INVENTORY — SOVEREIGN PEU

### 2.1 Local Branches

| Branch | Commit | Message | Relationship |
|--------|--------|---------|--------------|
| `main` * | `6957962` | fix: restore two-factor token system and core build | Primary baseline |
| `fix/restore-core-build` | `9f2be87` | fix: restore two-factor token system and core build | Merged at `46e671e` |
| `w4-reconstruction` | `6957962` | (same as main) | W4 worktree |

### 2.2 Remote-Tracking Branches

| Branch | Remote Commit | Message | Status |
|--------|---------------|---------|--------|
| `origin/feature/rebrand` | `f83c5e0` | WIP: Pre-rebrand checkpoint | **DIVERGENT — Major rebrand** |
| `origin/fix/restore-core-build` | `9f2be87` | fix: restore two-factor token system and core build | MERGED at `46e671e` |
| `origin/mesh/socket-layer` | (not checked out) | Enhanced transport (HKDF, AEAD, NonceStore) | FEATURE — Missing daemon |
| `origin/main` | `6957962` | Same as local main | SYNCED |

### 2.3 Branch Comparison — `main` vs `feature/rebrand`

| Aspect | `main` (6957962) | `feature/rebrand` (f83c5e0) |
|--------|------------------|-----------------------------|
| **Architecture** | 5-room daemon-centric | 6-sector standalone |
| **Rooms/Sectors** | Room 0-5 (Room 0 implicit) | S0-S5 explicit |
| **Build Targets** | `sovereign_daemon` + tests | `unleashed`, `sovereign`, `sovereign_shield`, `decoy_adapter` |
| **Room 2 (LawGic)** | 38KB complete | 93-line stub (S2 Evo Fuse) |
| **Room 3 (Retribution)** | 37KB complete | 527-byte stub (S3 Vortex) |
| **Room 4 (AiZone)** | 58KB complete | 26KB interceptor |
| **Room 5 (SIT)** | 37KB complete | 26KB AiZQuaD |
| **Room 0 (S0)** | Implicit in daemon | Explicit S0 sector + SOC panel |
| **Build System** | Modular CMake (subdirs) | Monolithic CMakeLists.txt (4 stages) |
| **Python Services** | Disconnected | Same (disconnected) |
| **Tests** | 18 test executables | 28+ tests (includes Room 0-5) |
| **Mesh Transport** | Basic UnixRelay | Enhanced (HKDF, AEAD, NonceStore, Transfer Tokens) |
| **Archived Room 3** | N/A | `archive/room_core_reference/` |

---

## 3. KEY COMMITS — MAIN BRANCH (Last 20)

| Commit | Date | Message | Significance |
|--------|------|---------|--------------|
| `6957962` | — | fix: restore two-factor token system and core build | **HEAD** — Current baseline |
| `b276980` | — | fix: restore two-factor token system and core build | Duplicate |
| `9f2be87` | — | fix: restore two-factor token system and core build | Duplicate |
| `35a12eb` | — | Merge branch 'main' of github.com:BadMFBox/Sovereign_PEU | Merge |
| `46e671e` | — | merge: fix/restore-core-build → main | Merge of fix branch |
| `b369b1e` | — | feat: wire harden() into daemon startup | Hardening |
| `4c57dc3` | — | feat: EVP_MAC migration + undisputed_coin hardening | Crypto upgrade |
| `c485db9` | — | fix: restore two-factor token system and core build | Earlier fix |
| `dfa9f1c` | — | build: add complete CMake infrastructure for all targets and tests | Build system complete |
| `e54c8a1` | — | Add files via upload | Bulk upload |
| `06d5cc0` | — | Update README.md | Documentation |
| `f0666e9` | — | feat(mesh): add HKDF helpers, transfer token signing/verif, decoy adapter | Mesh crypto |
| `b91dc89` | — | chore(mesh): add sovereign_tune script, examples mesh_example, unit tests | Testing |
| `83bacb1` | — | feat(mesh): add mesh_socket.hpp with deque-based NonceStore, AEAD, tuning, priority dispatcher | **Transport enhancements** |
| `6cd35b2` | — | Add files via upload | Bulk upload |
| `d666c3a` | — | perf(bench): add bench server/client, run script, CMake entries | Benchmarks |
| `742ec5a` | — | feat(transport): add lightweight TCP transport server + client example | Transport |
| `562ef1b` | — | Fix brace placement in sovereign_daemon.cpp boot error path | Bug fix |
| `a9c274e` | — | fix(fc_flow): securely wipe expired tokens before erasure | Token cleanup |
| `73f0590` | — | chore: update ram_wiper.hpp (no functional change) | Maintenance |

---

## 4. KEY COMMITS — FEATURE/REBRAND BRANCH

| Commit | Message | Significance |
|--------|---------|--------------|
| `f83c5e0` | WIP: Pre-rebrand checkpoint | **HEAD** — Latest rebrand |
| `cb7f8e1` | WIP: Pre-rebrand checkpoint | Previous checkpoint |
| `de8737d` | WIP: mid-refactor snapshot before recovering room_core/fc_flow_core from history | Mid-refactor |
| `344938b` | feat: wire harden() into daemon startup + restore core build | Hardening + build restore |
| `6957962` | fix: restore two-factor token system and core build | Common ancestor with main |

**Key Divergence Point**: `6957962` — After this, rebrand diverges with major architectural restructuring.

---

## 5. KEY COMMITS — MESH/SOCKET-LAYER BRANCH

| Commit | Message | Significance |
|--------|---------|--------------|
| (HEAD) | Enhanced transport layer | HKDF, AEAD, NonceStore, transfer tokens, priority dispatch, per-core epoll |
| `83bacb1` (main) | feat(mesh): add mesh_socket.hpp with deque-based NonceStore, AEAD, tuning, priority dispatcher | Common ancestor — mesh transport work |

**Status**: Missing daemon integration; cannot run standalone.

---

## 6. KEY COMMITS — FIX/RESTORE-CORE-BUILD BRANCH

| Commit | Message | Significance |
|--------|---------|--------------|
| `9f2be87` | fix: restore two-factor token system and core build | HEAD of fix branch |
| `46e671e` | merge: fix/restore-core-build → main | **MERGED** into main |
| `4c57dc3` | feat: EVP_MAC migration + undisputed_coin hardening | **Crypto upgrade** (OpenSSL 3.0 EVP_MAC) |
| `b369b1e` | feat: wire harden() into daemon startup | Hardening integration |

---

## 6. COMMIT ANCESTRY — KEY RELATIONSHIPS

```
                                    ┌── fix/restore-core-build (9f2be87) ──┐
                                    │                                      │
         ┌──────────────────────────┴──────────────────────────┐          │
         │                                                       │          │
    ┌────┴────┐                                           ┌─────┴─────┐   │
    │         │                                           │           │   │
6957962 ◄────┤                    ┌──────────────────────┘           │
(main)       │                    │                                  │
             │                    ▼                                  │
             │              ┌─────────────┐                          │
             │              │ 46e671e     │                          │
             │              │ (merge fix) │                          │
             │              └──────┬──────┘                          │
             │                     │                                 │
             │              ┌────────┴────────┐                      │
             │              │                 │                      │
             ▼              ▼                 ▼                      ▼
        feature/rebrand   mesh/socket-    main (6957962)        W4 worktree
        (f83c5e0)         layer                    (HEAD)
```

**Key Insight**: `feature/rebrand` diverged from `6957962` (current main HEAD) and has not been merged back. The `fix/restore-core-build` branch was merged into main at `46e671e`.

---

## 7. TAG INVENTORY

| Tag | Commit | Repository | Notes |
|-----|--------|------------|-------|
| `v0.1.0-stable` | (not resolved) | Sovereign_PEU | Early stable |
| `v1.0-SOVEREIGN-LIVE` | (not resolved) | Sovereign_PEU | Production milestone |
| `v1.0-mesh-live` | (not resolved) | Sovereign_PEU | Mesh activation |
| `v1.1-FIRST-GRANTED` | (not resolved) | Sovereign_PEU | First grant issuance |
| `v1.0.0` | (not resolved) | Triage_Monitus- | Release tag |

---

## 7. WORKING TREE STATE

### 7.1 Sovereign PEU (Main)
- **Modified**: `tests/CMakeLists.txt` — Added `test_room2` target (36 tests)
- **Untracked**: `Testing/` (CTest output), `build_test/` (build artifacts)

### 7.2 Sovereign PEU (Feature/Rebrand Worktree)
- **Clean** — No modifications

### 7.3 Related Repositories
- **Sovereign_FC_FLOWStation**: Clean
- **Triage_Monitus-**: Untracked `build_test/`
- **FC_FLOW-**: Modified build artifacts; `censor.cpp` local changes; untracked `censor.cpp.bak`
- **AI-FlowStation**: Modified `README.md`, `docs/index.html`; 100+ untracked reports

---

## 8. UNREACHABLE/DANGLING OBJECTS

### 7.1 Git FSck Results
- **Sovereign PEU (main)**: Clean (no output from `git fsck --full`)
- **Other repos**: Not checked

### 7.2 Historical Recovery Sources

| Artifact | Location | Recovery Command |
|----------|----------|------------------|
| LawGic (pre-rebrand, 38KB) | `origin/feature/rebrand:src/rooms/room2_lawgic/` | `git show origin/feature/rebrand:src/rooms/room2_lawgic/` |
| Room 3 Retribution (archive) | `origin/feature/rebrand:archive/room_core_reference/` | `git show origin/feature/rebrand:archive/room_core_reference/` |
| Buzzkill Fixes (4 files) | `origin/feature/rebrand:src/burners/buzzkill_*_fix.cpp` | `git show origin/feature/rebrand:src/burners/buzzkill_*_fix.cpp` |
| Mesh Socket Enhancements | `origin/mesh/socket-layer:include/mesh_socket.hpp` | `git show origin/mesh/socket-layer:include/mesh_socket.hpp` |
| HKDF / Transfer Tokens | `origin/mesh/socket-layer:include/mesh_kek.hpp` | `git show origin/mesh/socket-layer:include/mesh_kek.hpp` |
| Deleted D2 Build System | Parent of `45f5972` (organize-files merge) | `git show 45f5972^:path` |
| Deleted D2 AiZQuad Lab | Parent of `45f5972` | `git show 45f5972^:path` |

---

## 8. SUBMODULES

**None** in any of the 5 repositories.

---

*Prepared by: Phase 3 Architecture Investigation Agent*  
*Date: 2026-12-05*  
*Authority: Founder — Juan Jaime Rivera Zamorano*  
*File: `/root/FlowStation-CommandCenter/repos/AI-FlowStation/phase3_reports/PEU_BRANCH_AND_COMMIT_EVIDENCE.md`*