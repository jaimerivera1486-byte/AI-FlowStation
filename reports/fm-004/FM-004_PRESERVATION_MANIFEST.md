# FM-004 Preservation Manifest

**Mission:** FM-004 — AI-FlowStation Repository Recovery & Main Publication  
**Date:** Wed Dec 16 2026  
**Authority:** Founder — Jaime Rivera  
**Status:** INITIAL STATE CAPTURE — Before any modifications

---

## 1. Repository Identity

- **Local path:** /root/FlowStation-CommandCenter/repos/AI-FlowStation
- **Remote:** https://github.com/jaimerivera1486-byte/AI-FlowStation.git
- **Remote name:** origin

---

## 2. Branch & HEAD State (Pre-Action)

```
Local HEAD (main):           d629846956080f3c94cbc8c34a1335201329c3d5
Local branch:                main (currently checked out)
Review branch:               review/fm-web-001-flow-mission-presentation @ 9f0d98f
Origin/main:                 0b28e39d75a065d06e6d2acb497a70a01c92334a
Origin/HEAD:                 -> origin/main
```

**Divergence:** Local main is **ahead 18, behind 7** commits from origin/main.

**Merge base analysis:**
```
git merge-base main origin/main
```

---

## 3. Working Tree Status (Porcelain v2)

```
# branch.oid d629846956080f3c94cbc8c34a1335201329c3d5
# branch.head main
# branch.upstream origin/main
# branch.ab +18 -7
```

### 3.1 Staged Changes (index vs HEAD)

**18 files, 1716 insertions(+), 212 deletions(-)**

| File | Status |
|------|--------|
| CMakeLists.txt | Modified |
| dashboard/flow_server.py | Modified |
| docs/index.html | Modified |
| src/flowstation/peu_bridge/CMakeLists.txt | Modified |
| src/flowstation/peu_bridge/peu_bridge.cpp | Modified |
| src/flowstation/peu_bridge/peu_bridge.hpp | Modified |
| src/peu/src/CMakeLists.txt | Modified |
| src/peu/src/auth/auth_flow.cpp | Modified |
| src/peu/src/auth/auth_flow.hpp | Modified |
| src/peu/src/auth/judge_bridge.cpp | Modified |
| src/peu/src/auth/judge_bridge.hpp | Modified |
| src/peu/src/daemon/sovereign_daemon.cpp | Modified |
| src/peu/src/relay/unix_relay.hpp | Modified |
| src/peu/src/room0/room0.cpp | Modified |
| src/peu/src/room0/room0.hpp | Modified |
| src/peu/src/w4_w3/recovery_lifecycle.cpp | Modified |
| src/peu/src/w4_w3/recovery_lifecycle.hpp | Modified |
| src/peu/tests/CMakeLists.txt | Modified |

### 3.2 Unstaged Changes (working tree vs index)

**Same 18 files as staged — ongoing edits not yet added**

### 3.3 Untracked Files (307 total)

**Key categories:**

| Category | Count | Examples |
|----------|-------|----------|
| **Root-level reports/docs** | ~60 | OH-001_REGISTER.md, FM-002_STYLO_WORKSTATION_REPORT.md, FM-004-*.md, IMPLEMENTATION_STATUS_MATRIX.md, OPEN_DECISIONS.md |
| **Build directories** | 3 dirs, 1049 files | build_auth/, build_rcl/, build_wp4/ — **GENERATED OUTPUT, DO NOT PUBLISH** |
| **Application source** | | command_deck/ (47 files), workstation/ (34 files) |
| **Native AI** | 1 file | src/native_ai/ (CMakeLists.txt only — source in archive) |
| **PEU source additions** | | src/peu/src/daemon/rooms_init.cpp, src/peu/tests/test_recovery_lifecycle.cpp |
| **Test binary** | | src/flowstation/peu_bridge/test_peu_bridge_auth.cpp |
| **Suspicious filenames** | 2 | "tash list", "tatus --short --branch" — **GARBLED GIT DIFF OUTPUT, NOT SOURCE** |
| **PDF assets** | 1 | FLOW-MISSION_DEMON_MODE_FOUR_PAGE_PORTFOLIO.pdf |

**Full untracked list:** See `git ls-files --others --exclude-standard` output preserved in mission log.

---

## 4. Backup & Checksums

### 4.1 Full Repository Archive (Pre-Action)

```bash
tar czf /root/FlowStation-CommandCenter/AI-FlowStation_FM004_PRE_PRESERVATION_$(date +%Y%m%d_%H%M%S).tar.gz \
  -C /root/FlowStation-CommandCenter/repos AI-FlowStation \
  --exclude='build_auth' --exclude='build_rcl' --exclude='build_wp4' \
  --exclude='.git' --exclude='*.pyc' --exclude='__pycache__'
```

### 4.2 Critical File Checksums (SHA-256)

| File | SHA-256 |
|------|---------|
| CMakeLists.txt | 6c18bf3b7e0324df00891d1215c57e175bcccf736e4458f9e8095bc82d617e15 |
| src/flowstation/peu_bridge/peu_bridge.cpp | 57dcdf8984384e78af9c8ef8a9e7268f36e3124926bb683371dadca93941f132 |
| src/peu/src/auth/auth_flow.cpp | 0be0caa86df571a53adad7f8473e48a4f62931216ceff09db12c66941dbc64f9 |
| src/peu/src/auth/judge_bridge.cpp | 21dfe752a894d734fa6344f521d25fa0327819cdf7136c5ba2907d9cc3f8a6f2 |
| src/peu/src/daemon/sovereign_daemon.cpp | 20152889755a251e44656bff9686b06b9a4765db52faf098d9ef739ee8f54d16 |
| src/peu/src/room0/room0.cpp | e29dac263dac5249ce91b0cef1f2324a6eaac612d668a739c46524bdd1afd622 |
| dashboard/flow_server.py | 781ca2e7ce9e99f30852e9c66ac757f6dd470ea87b966e64df5149ea425cf70f |
| command_deck/run.py | c5675a65e2dafa7df6b1f5513615448e51e76ef5b2dffd52d324169e49282b82 |
| workstation/server.py | 171e0b377c4186a3d0f2f970cb1142e9fe16d9d1dfca1f5fd76a8c4f8f19ae65 |

*Computed at preservation checkpoint: 2026-12-16*

---

## 5. Preservation Decisions

| Item | Decision | Reason |
|------|----------|--------|
| build_auth/, build_rcl/, build_wp4/ | **EXCLUDE** | Generated build artifacts, binaries, CTest files — not source |
| "tash list", "tatus --short --branch" | **EXCLUDE** | Garbled git diff output, not project source |
| *.pyc, __pycache__/ | **EXCLUDE** | Python bytecode cache |
| .git/ | **EXCLUDE** | Version control metadata (handled by git) |
| command_deck/ | **INCLUDE** | FM-002 Stylo workstation — functional prototype |
| workstation/ | **INCLUDE** | Correlation engine + workstation — functional |
| src/native_ai/ | **INCLUDE** | CMakeLists.txt + headers (source recovered from archive) |
| Root-level *.md reports | **INCLUDE** | Mission evidence, deliverables, audit reports |
| FLOW-MISSION_DEMON_MODE_FOUR_PAGE_PORTFOLIO.pdf | **INCLUDE** | Design asset |
| Dashboard expansion_portal/ | **INCLUDE** | Dashboard assets |
| src/flowstation/peu_bridge/test_peu_bridge_auth.cpp | **INCLUDE** | Test source |
| src/peu/src/daemon/rooms_init.cpp | **INCLUDE** | New PEU daemon source |
| src/peu/tests/test_recovery_lifecycle.cpp | **INCLUDE** | New test source |

---

## 6. Recovery Points

If recovery needed:

1. **Git reset to pre-mission HEAD:** `git reset --hard d629846956080f3c94cbc8c34a1335201329c3d5`
2. **Restore from archive:** Extract `AI-FlowStation_FM004_PRE_PRESERVATION_*.tar.gz`
3. **Review branch preserved:** `review/fm-web-001-flow-mission-presentation` @ 9f0d98f (unchanged)

---

## 7. Mission Log Reference

This manifest is part of FM-004 deliverables:
- FM-004_PRESERVATION_MANIFEST.md (this file)
- FM-004_FULL_REPOSITORY_AUDIT.md
- FM-004_BUILD_AND_TEST_REPORT.md
- FM-004_MAIN_PUBLICATION_REPORT.md

**Authority:** Founder retains final authority over all publication decisions.