# BRANCH_AND_COMMIT_ANCESTRY.md
## PEU-P4-000 — Branch and Commit Ancestry

**Mission:** PEU-P4-000 — Reconstruction Preservation & Authority Charter  
**Date:** 2026-12-05  
**Authority:** Founder — Juan Jaime Rivera Zamorano  

---

## 1. REPOSITORY BASELINE VERIFICATION

### 1.1 Sovereign_PEU (Primary)

| Property | Value |
|----------|-------|
| **Repository** | `BadMFBox/Sovereign_PEU` |
| **Local Path** | `/root/FlowStation-CommandCenter/repos/Sovereign_PEU` |
| **Remote URL** | `https://github.com/BadMFBox/Sovereign_PEU.git` |
| **Current Branch** | `main` |
| **HEAD Commit** | `6957962b7e82c45265887d96bf81397a0bc8be36` |
| **Commit Message** | `fix: restore two-factor token system and core build` |
| **Working Tree Status** | Modified: `tests/CMakeLists.txt`; Untracked: `Testing/`, `build_test/` |

### 1.2 Related Repositories

| Repository | Local Path | Current HEAD | Remote |
|------------|------------|--------------|--------|
| **Sovereign_FC_FLOWStation** | `/root/FlowStation-CommandCenter/repos/Sovereign_FC_FLOWStation` | `b29ef02` | `BadMFBox/Sovereign_FC_FLOWStation` |
| **Triage_Monitus-** | `/root/FlowStation-CommandCenter/repos/Triage_Monitus-` | `b43483d` | `BadMFBox/Triage_Monitus-` |
| **FC_FLOW-** | `/root/FlowStation-CommandCenter/repos/FC_FLOW-` | `31a6b68` | `BadMFBox/FC_FLOW-` |
| **AI-FlowStation** | `/root/FlowStation-CommandCenter/repos/AI-FlowStation` | `e660777` | `jaimerivera1486-byte/AI-FlowStation` |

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
| `origin/mesh/socket-layer` | `f0666e9` | Enhanced transport (HKDF, AEAD, NonceStore) | FEATURE — Missing daemon |
| `origin/main` | `6957962` | Same as local main | SYNCED |

### 2.3 Branch Comparison — `main` vs `feature/rebrand`

| Aspect | `main` (6957962) | `feature/rebrand` (f83c5e0) |
|--------|------------------|-----------------------------|
| **Architecture** | 5-room daemon-centric | 6-sector explicit |
| **Room 2 (LawGic)** | 1,060 lines — Complete | 58 lines — STUB (Evo Fuse) |
| **Room 3 (Retribution)** | 910 lines — Complete | 23 lines — STUB (Vortex) |
| **Room 4 (AiZone)** | 58 KB — Complete | 26 KB — Interceptor |
| **Room 5 (SIT)** | 37 KB — Complete | 26 KB — AiZQuaD |
| **Room 0 (S0)** | Implicit in daemon | Explicit S0 sector + SOC panel |
| **Build System** | Modular CMake (subdirs) | Monolithic CMakeLists.txt (4 stages) |
| **Python Services** | Disconnected | Same (disconnected) |
| **Tests** | 18 test targets (test_room2 missing) | 28+ tests (includes Room 0-5) |
| **Mesh Transport** | Basic UnixRelay | Enhanced (HKDF, AEAD, NonceStore, Transfer Tokens) |
| **Archived Room 3** | N/A | `archive/room_core_reference/` |

---

## 2.4 Branch Comparison — `main` vs `mesh/socket-layer`

| Aspect | `main` | `mesh/socket-layer` |
|--------|--------|---------------------|
| **Transport** | Basic UnixRelay (AF_UNIX, no crypto) | Enhanced (HKDF, AEAD, NonceStore, Transfer Tokens, Priority Dispatch, Per-core epoll) |
| **Daemon Integration** | Complete | **MISSING** — daemon not integrated |
| **Crypto** | None on transport | HKDF-SHA256, ChaCha20-Poly1305 AEAD, NonceStore (30s/8192) |

---

## 2.4 Branch Comparison — `main` vs `fix/restore-core-build`

| Aspect | `main` | `fix/restore-core-build` |
|--------|--------|-------------------------|
| **Status** | Current baseline | Merged at `46e671e` |
| **Key Changes** | Current baseline | EVP_MAC migration, core build fixes, hardening |

---

## 3. KEY COMMITS — MAIN BRANCH (Last 20)

| Commit | Date | Message | Significance |
|--------|------|---------|--------------|
| `6957962` | — | fix: restore two-factor token system and core build | **HEAD** — Current baseline |
| `b276980` | — | fix: restore two-factor token system and core build | Duplicate |
| `9f2be87` | — | fix: restore two-factor token system and core build | Duplicate |
| `35a12eb` | — | Merge branch 'main' of github.com:BadMFBox/Sovereign_PEU | Merge |
| `46e671e` | — | merge: fix/restore-core-build → main | Merge of fix branch |
| `b369b1e` | — | feat: wire harden() into daemon startup | Hardening integration |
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
| `f0666e9` | feat(mesh): add HKDF helpers, transfer token signing/verif, decoy adapter | Mesh crypto |
| `b91dc89` | chore(mesh): add sovereign_tune script, examples mesh_example, unit tests | Testing |
| `83bacb1` | feat(mesh): add mesh_socket.hpp with deque-based NonceStore, AEAD, tuning, priority dispatcher | **Transport enhancements** |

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

## 6. TAG INVENTORY

| Tag | Commit | Repository | Notes |
|-----|--------|------------|-------|
| `v0.1.0-stable` | (not resolved) | Sovereign_PEU | Early stable |
| `v1.0-SOVEREIGN-LIVE` | (not resolved) | Sovereign_PEU | Production milestone |
| `v1.0-mesh-live` | (not resolved) | Sovereign_PEU | Mesh activation |
| `v1.1-FIRST-GRANTED` | (not resolved) | Sovereign_PEU | First grant issuance |
| `v1.0.0` | (not resolved) | Triage_Monitus- | Release tag |

---

## 7. WORKING TREE STATE

### 7.1 Sovereign_PEU (Main)
- **Modified**: `tests/CMakeLists.txt` — Added `test_room2` target (36 tests)
- **Untracked**: `Testing/` (CTest output), `build_test/` (build artifacts)

### 7.2 Sovereign_PEU (Feature/Rebrand Worktree)
- **Clean** — No modifications

### 7.3 Related Repositories
- **Sovereign_FC_FLOWStation**: Clean
- **Triage_Monitus-**: Untracked `build_test/`
- **FC_FLOW-**: Modified build artifacts; `censor.cpp` local changes; untracked `censor.cpp.bak`
- **AI-FlowStation**: Modified `README.md`, `docs/index.html`; 100+ untracked reports

---

## 8. GIT BUNDLE VERIFICATION

All 5 repositories bundled and verified:

| Repository | Bundle | SHA256 | Status |
|-----------|--------|--------|--------|
| Sovereign_PEU | `sovereign_peu.bundle` | `57fac8d2efd0697830bf1db8507021b04eebd834459e6e9b97cfeaa78ddae150` | ✅ Verified |
| Sovereign_FC_FLOWStation | `sovereign_fc_flowstation.bundle` | `43158f89710480be6514d2e7b75fb6bf7d63eaa7b88b3085ebcf24179d5418bd` | ✅ Verified |
| Triage_Monitus- | `triage_monitus.bundle` | `3143fe2acc30a967fcd6b95d452b06b916b1ab3130c0e96d99a3b69cbfbe58e3` | ✅ Verified |
| FC_FLOW- | `fc_flow.bundle` | `3ff23292739c23c2a42ea9858fb470dde752a7d4c6a14192d5e2612291d32ea2` | ✅ Verified |
| AI-FlowStation | `ai_flowstation.bundle` | `687727d17c17253836e01951c6982f48dc9ba7a34d6f54efbc5c176022ce20ce` | ✅ Verified |

---

*Prepared by: PEU-P4-000 Architecture Agent*  
*Date: 2026-12-05*  
*Authority: Founder — Juan Jaime Rivera Zamorano*  
*File: `/root/FlowStation-CommandCenter/repos/AI-FlowStation/docs/missions/PEU-P4-000/BRANCH_AND_COMMIT_ANCESTRY.md`*