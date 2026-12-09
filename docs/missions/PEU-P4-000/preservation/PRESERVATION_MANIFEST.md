# PRESERVATION_MANIFEST.md
## PEU-P4-000 — Preservation Manifest
**Mission:** PEU-P4-000 — Reconstruction Preservation & Authority Charter  
**Date:** 2026-12-05  
**Authority:** Founder — Sole Final Architectural Decision-Maker  

---

## 1. REPOSITORY BASELINE SNAPSHOT

### 1.1 Sovereign_PEU (Primary Target)
| Property | Value |
|----------|-------|
| **Path** | `/root/FlowStation-CommandCenter/repos/Sovereign_PEU` |
| **Remote** | `https://github.com/BadMFBox/Sovereign_PEU.git` |
| **Current Branch** | `main` |
| **HEAD Commit** | `6957962b7e82c45265887d96bf81397a0bc8be36` |
| **Commit Message** | `fix: restore two-factor token system and core build` |
| **Local Branches** | `main`, `feature/rebrand`, `fix/restore-core-build`, `mesh/socket-layer`, `w4-reconstruction` |
| **Remote Branches** | `origin/main`, `origin/feature/rebrand`, `origin/fix/restore-core-build`, `origin/mesh/socket-layer` |
| **Tags** | Not yet enumerated |
| **Working Tree Status** | **MODIFIED** |
| **Modified Files** | `tests/CMakeLists.txt` |
| **Untracked Files** | `Testing/`, `build_test/` |
| **Staged Changes** | None |
| **Submodules** | None |

### 1.2 Sovereign_FC_FLOWStation (Division 2)
| Property | Value |
|----------|-------|
| **Path** | `/root/FlowStation-CommandCenter/repos/Sovereign_FC_FLOWStation` |
| **Remote** | `https://github.com/BadMFBox/Sovereign_FC_FLOWStation.git` |
| **Current Branch** | `main` |
| **HEAD Commit** | `b29ef02` |
| **Commit Message** | `Update README.md` |
| **Local Branches** | `main`, `organize-files`, `refactor/modularize-burners`, `w4-reconstruction` |
| **Remote Branches** | `origin/main`, `origin/dependabot/pip/pip-bb808447bd`, `origin/feat/ai-k9-integration`, `origin/layout-improvements-20260720`, `origin/organize-files`, `origin/refactor/modularize-burners` |
| **Working Tree Status** | **CLEAN** |
| **Submodules** | None |

### 1.3 Triage_Monitus- (Division 3)
| Property | Value |
|----------|-------|
| **Path** | `/root/FlowStation-CommandCenter/repos/Triage_Monitus-` |
| **Remote** | `https://github.com/BadMFBox/Triage_Monitus-.git` |
| **Current Branch** | `main` |
| **HEAD Commit** | `b43483d` |
| **Commit Message** | `Update README.md` |
| **Local Branches** | `main`, `w4-reconstruction` |
| **Remote Branches** | `origin/main` |
| **Working Tree Status** | **MODIFIED** (untracked `build_test/`) |
| **Submodules** | None |

### 1.4 FC_FLOW- (Division 4)
| Property | Value |
|----------|-------|
| **Path** | `/root/FlowStation-CommandCenter/repos/FC_FLOW-` |
| **Remote** | `https://github.com/BadMFBox/FC_FLOW-.git` |
| **Current Branch** | `main` |
| **HEAD Commit** | `31a6b68` |
| **Commit Message** | `Add core engine - FlowStation integration ready` |
| **Local Branches** | `main`, `w4-reconstruction` |
| **Remote Branches** | `origin/main` |
| **Working Tree Status** | **MODIFIED** |
| **Modified Files** | `core_engine/src/enforcement/censor.cpp`, numerous build artifacts in `core_engine/build/` |
| **Untracked Files** | `core_engine/build/CMakeFiles/3.31.6/`, `core_engine/src/enforcement/censor.cpp.bak` |
| **Submodules** | None |

### 1.5 AI-FlowStation (Division 5)
| Property | Value |
|----------|-------|
| **Path** | `/root/FlowStation-CommandCenter/repos/AI-FlowStation` |
| **Remote** | `https://github.com/jaimerivera1486-byte/AI-FlowStation.git` |
| **Current Branch** | `rebuild/peu-evidence-baseline` |
| **HEAD Commit** | `e660777` |
| **Commit Message** | `VENTURA DOSSIER + TECUANI COMMEMORATIVE: Both PDFs produced (22 pages each), asset manifest, source HTML preserved` |
| **Local Branches** | `main`, `mission/001-foundation`, `rebuild/peu-evidence-baseline`, `w4-reconstruction`, `website/public-launch`, `website/research-founding50` |
| **Remote Branches** | `origin/main`, `origin/mission/001-foundation`, `origin/rebuild/peu-evidence-baseline`, `origin/website/public-launch`, `origin/website/research-founding50` |
| **Working Tree Status** | **MODIFIED** |
| **Modified Files** | `README.md` |
| **Untracked Files** | Extensive (100+ files including reports, build artifacts, logs, configs) |
| **Submodules** | None |

---

## 2. GIT BUNDLE CREATION

### 2.1 Sovereign_PEU Bundle
```bash
cd /root/FlowStation-CommandCenter/repos/Sovereign_PEU
git bundle create /root/FlowStation-CommandCenter/repos/AI-FlowStation/docs/missions/PEU-P4-000/preservation/sovereign_peu.bundle --all
```

### 2.2 Sovereign_FC_FLOWStation Bundle
```bash
cd /root/FlowStation-CommandCenter/repos/Sovereign_FC_FLOWStation
git bundle create /root/FlowStation-CommandCenter/repos/AI-FlowStation/docs/missions/PEU-P4-000/preservation/sovereign_fc_flowstation.bundle --all
```

### 2.3 Triage_Monitus- Bundle
```bash
cd /root/FlowStation-CommandCenter/repos/Triage_Monitus-
git bundle create /root/FlowStation-CommandCenter/repos/AI-FlowStation/docs/missions/PEU-P4-000/preservation/triage_monitus.bundle --all
```

### 2.4 FC_FLOW- Bundle
```bash
cd /root/FlowStation-CommandCenter/repos/FC_FLOW-
git bundle create /root/FlowStation-CommandCenter/repos/AI-FlowStation/docs/missions/PEU-P4-000/preservation/fc_flow.bundle --all
```

### 2.5 AI-FlowStation Bundle
```bash
cd /root/FlowStation-CommandCenter/repos/AI-FlowStation
git bundle create /root/FlowStation-CommandCenter/repos/AI-FlowStation/docs/missions/PEU-P4-000/preservation/ai_flowstation.bundle --all
```

---

## 3. WORKING TREE PRESERVATION

### 3.1 Modified Files Archive
```bash
cd /root/FlowStation-CommandCenter/repos/Sovereign_PEU
git diff tests/CMakeLists.txt > /root/FlowStation-CommandCenter/repos/AI-FlowStation/docs/missions/PEU-P4-000/preservation/sovereign_peu_tests_cmakelists.diff
```

### 3.2 FC_FLOW Censor Local Changes Archive
```bash
cd /root/FlowStation-CommandCenter/repos/FC_FLOW-
git diff core_engine/src/enforcement/censor.cpp > /root/FlowStation-CommandCenter/repos/AI-FlowStation/docs/missions/PEU-P4-000/preservation/fc_flow_censor_local_changes.diff
```

### 3.3 Untracked Files Inventory
- Sovereign_PEU: `Testing/`, `build_test/`
- Triage_Monitus-: `build_test/`
- FC_FLOW-: `core_engine/build/CMakeFiles/3.31.6/`, `core_engine/src/enforcement/censor.cpp.bak`
- AI-FlowStation: 100+ files including reports, build artifacts, logs, configs

---

## 4. HISTORICAL BRANCH PRESERVATION

### 4.1 Sovereign_PEU Branches to Preserve
| Branch | Commit | Status | Notes |
|--------|--------|--------|-------|
| `main` | `6957962` | Baseline | Current production baseline |
| `feature/rebrand` | (remote) | Divergent | 6-sector architecture, S2/S3 stubs |
| `fix/restore-core-build` | (remote) | Merged | EVP_MAC migration, build fixes |
| `mesh/socket-layer` | (remote) | Feature | HKDF, AEAD, NonceStore, transfer tokens |
| `w4-reconstruction` | `6957962` | Local | Previously at main HEAD |

### 4.2 Sovereign_FC_FLOWStation Branches
| Branch | Commit | Status | Notes |
|--------|--------|--------|-------|
| `main` | `b29ef02` | Baseline | |
| `organize-files` | (remote) | Merged | DELETES core build system |
| `refactor/modularize-burners` | (remote) | Feature | Burner modularization |
| `feat/ai-k9-integration` | (remote) | Feature | AI K9 integration |
| `layout-improvements-20260720` | (remote) | Feature | Layout improvements |
| `w4-reconstruction` | (local) | Local | Previously at main HEAD |

### 4.3 Triage_Monitus- Branches
| Branch | Commit | Status |
|--------|--------|--------|
| `main` | `b43483d` | Baseline |
| `w4-reconstruction` | (local) | Local |

### 4.3 FC_FLOW- Branches
| Branch | Commit | Status |
|--------|--------|--------|
| `main` | `31a6b68` | Baseline |
| `w4-reconstruction` | (local) | Local |

### 4.4 AI-FlowStation Branches
| Branch | Commit | Status |
|--------|--------|--------|
| `main` | (remote) | Original baseline |
| `mission/001-foundation` | (remote) | Foundation mission |
| `rebuild/peu-evidence-baseline` | `e660777` | Current |
| `w4-reconstruction` | (local) | Local |
| `website/public-launch` | (remote) | Website |
| `website/research-founding50` | (remote) | Website |

---

## 5. COMMIT ANCESTRY - KEY RELATIONSHIPS

### Sovereign_PEU Key Commits
```
6957962 - fix: restore two-factor token system and core build (HEAD main)
├── b276980 - fix: restore two-factor token system and core build
├── 9f2be87 - fix: restore two-factor token system and core build (HEAD fix/restore-core-build)
│   └── 46e671e - merge: fix/restore-core-build → main
│       ├── 4c57dc3 - feat: EVP_MAC migration + undisputed_coin hardening
│       └── b369b1e - feat: wire harden() into daemon startup
├── 35a12eb - Merge branch 'main' of github.com:BadMFBox/Sovereign_PEU
└── dfa9f1c - build: add complete CMake infrastructure for all targets and tests

feature/rebrand (f83c5e0) - WIP: Pre-rebrand checkpoint
├── cb7f8e1 - WIP: Pre-rebrand checkpoint
├── de8737d - WIP: mid-refactor snapshot
├── 344938b - feat: wire harden() into daemon startup + restore core build
└── 6957962 - common ancestor with main
```

---

## 6. PRESERVATION VERIFICATION

### 6.1 Bundle Verification
```bash
git bundle verify /root/FlowStation-CommandCenter/repos/AI-FlowStation/docs/missions/PEU-P4-000/preservation/sovereign_peu.bundle
git bundle verify /root/FlowStation-CommandCenter/repos/AI-FlowStation/docs/missions/PEU-P4-000/preservation/sovereign_fc_flowstation.bundle
git bundle verify /root/FlowStation-CommandCenter/repos/AI-FlowStation/docs/missions/PEU-P4-000/preservation/triage_monitus.bundle
git bundle verify /root/FlowStation-CommandCenter/repos/AI-FlowStation/docs/missions/PEU-P4-000/preservation/fc_flow.bundle
git bundle verify /root/FlowStation-CommandCenter/repos/AI-FlowStation/docs/missions/PEU-P4-000/preservation/ai_flowstation.bundle
```

### 6.2 Bundle Listing Verification
```bash
git bundle list-heads /root/FlowStation-CommandCenter/repos/AI-FlowStation/docs/missions/PEU-P4-000/preservation/sovereign_peu.bundle
```

---

## 7. SHA256 CHECKSUMS

| Artifact | SHA256 |
|----------|--------|
| sovereign_peu.bundle | `57fac8d2efd0697830bf1db8507021b04eebd834459e6e9b97cfeaa78ddae150` |
| sovereign_fc_flowstation.bundle | `43158f89710480be6514d2e7b75fb6bf7d63eaa7b88b3085ebcf24179d5418bd` |
| triage_monitus.bundle | `3143fe2acc30a967fcd6b95d452b06b916b1ab3130c0e96d99a3b69cbfbe58e3` |
| fc_flow.bundle | `3ff23292739c23c2a42ea9858fb470dde752a7d4c6a14192d5e2612291d32ea2` |
| ai_flowstation.bundle | `687727d17c17253836e01951c6982f48dc9ba7a34d6f54efbc5c176022ce20ce` |
| sovereign_peu_tests_cmakelists.diff | `1e594bc88ac951007949e9acb3eda486bafb5366018d753789f51fb1cd304db5` |
| fc_flow_censor_local_changes.diff | `f55b014cbc61a18013f448fcef144040731915136eb1f6effa163534e9febfce` |

---

## 8. PRESERVATION STATUS

| Item | Status | Location |
|------|--------|----------|
| Sovereign_PEU bundle | ✅ COMPLETE | `/preservation/sovereign_peu.bundle` |
| Sovereign_FC_FLOWStation bundle | ✅ COMPLETE | `/preservation/sovereign_fc_flowstation.bundle` |
| Triage_Monitus bundle | ✅ COMPLETE | `/preservation/triage_monitus.bundle` |
| FC_FLOW bundle | ✅ COMPLETE | `/preservation/fc_flow.bundle` |
| AI-FlowStation bundle | ✅ COMPLETE | `/preservation/ai_flowstation.bundle` |
| Modified files diff (Sovereign_PEU) | ✅ COMPLETE | `/preservation/sovereign_peu_tests_cmakelists.diff` |
| Modified files diff (FC_FLOW) | ✅ COMPLETE | `/preservation/fc_flow_censor_local_changes.diff` |
| Working tree inventory | ✅ COMPLETE | This manifest |
| Branch inventory | ✅ COMPLETE | This manifest |
| Commit ancestry | COMPLETE | This manifest |

---

## 9. NEXT STEPS

✅ **Preservation phase COMPLETE**

1. **Bundle creation** — All 5 repositories bundled and verified
2. **Bundle verification** — All 5 bundles verified with `git bundle verify`
3. **SHA256 checksums** — Computed for all 7 artifacts
4. **Working tree changes archived** — Diffs for modified files captured
6. **Preservation manifest complete** — All metadata recorded

**READY TO PROCEED** to architectural investigation with preservation baseline established.

---

*Prepared by: PEU-P4-000 Preservation Agent*  
*Date: 2026-12-05*  
*Authority: Founder — Sole Final Architectural Decision-Maker*  
*File: `/root/FlowStation-CommandCenter/repos/AI-FlowStation/docs/missions/PEU-P4-000/preservation/PRESERVATION_MANIFEST.md`*