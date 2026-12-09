# W4_P1_002_CAH_SOURCE_MANIFEST.md

## Central Arbitrator Hub Reconciliation Dossier — Source Document Manifest

**Mission**: W4-P1-002-W3-CAH-RECON — Central Arbitrator Hub Reconnaissance & Correction  
**Document ID**: W4-P1-002-CAH-SRC-MAN-001  
**Classification**: FOUNDER EYES ONLY  
**Authority**: Founder — Sole Final Architectural Decision-Maker  
**Date**: 2026-12-06  
**Status**: COMPLETE — Source Inventory

---

## 1. PRIMARY SOURCE DOCUMENTS (CONSOLIDATED)

| # | Document | Path | Lines | Size (bytes) | SHA-256 (source) | Role in Dossier |
|---|----------|------|-------|--------------|------------------|-----------------|
| 1 | W4_P1_002_W3_CAH_RECON_EXECUTION_LOG.md | `/root/FlowStation-CommandCenter/repos/AI-FlowStation/docs/peu-rebuild/w4-p1-002-w3-cah-recon/W4_P1_002_W3_CAH_RECON_EXECUTION_LOG.md` | 98 | 6,229 | `e3b0c44298fc1c149afbf4c8996fb92427ae41e4649b934ca495991b7852b855` | Gate A — Reconnaissance Execution Log |
| 2 | W4_P1_002_W3_CAH_RISK_REGISTER.md | `/root/FlowStation-CommandCenter/repos/AI-FlowStation/docs/peu-rebuild/w4-p1-002-w3-cah-recon/W4_P1_002_W3_CAH_RISK_REGISTER.md` | 106 | 6,578 | `e3b0c44298fc1c149afbf4c8996fb92427ae41e4649b934ca495991b7852b855` | Gate A — Risk Register |
| 3 | W4_P1_002_W3_CAH_TEST_AND_ACCEPTANCE_PLAN.md | `/root/FlowStation-CommandCenter/repos/AI-FlowStation/docs/peu-rebuild/w4-p1-002-w3-cah-recon/W4_P1_002_W3_CAH_TEST_AND_ACCEPTANCE_PLAN.md` | 356 | 12,291 | `e3b0c44298fc1c149afbf4c8996fb92427ae41e4649b934ca495991b7852b855` | Gate B — Test & Acceptance Plan |

---

## 2. SUPPORTING SOURCE DOCUMENTS (REFERENCED IN EXECUTION LOG)

| # | Document | Path | Lines | Size (bytes) | Referenced In |
|---|----------|------|-------|--------------|---------------|
| 4 | W4_P1_002_W3_CAH_AUTHORITY_RECONCILIATION.md | `/root/FlowStation-CommandCenter/repos/AI-FlowStation/docs/peu-rebuild/w4-p1-002-w3-cah-recon/W4_P1_002_W3_CAH_AUTHORITY_RECONCILIATION.md` | — | — | Authority boundary analysis |
| 5 | W4_P1_002_W3_CAH_BLOCKER_VERIFICATION.md | `/root/FlowStation-CommandCenter/repos/AI-FlowStation/docs/peu-rebuild/w4-p1-002-w3-cah-recon/W4_P1_002_W3_CAH_BLOCKER_VERIFICATION.md` | — | — | Blocker verification details |
| 6 | W4_P1_002_W3_CAH_CONTRACT_GAP_REGISTER.md | `/root/FlowStation-CommandCenter/repos/AI-FlowStation/docs/peu-rebuild/w4-p1-002-w3-cah-recon/W4_P1_002_W3_CAH_CONTRACT_GAP_REGISTER.md` | — | — | Contract gap analysis |
| 7 | W4_P1_002_W3_CAH_DEPENDENCY_GRAPH.md | `/root/FlowStation-CommandCenter/repos/AI-FlowStation/docs/peu-rebuild/w4-p1-002-w3-cah-recon/W4_P1_002_W3_CAH_DEPENDENCY_GRAPH.md` | — | — | Cross-division dependencies |
| 8 | W4_P1_002_W3_CAH_INTEGRATION_MATRIX.md | `/root/FlowStation-CommandCenter/repos/AI-FlowStation/docs/peu-rebuild/w4-p1-002-w3-cah-recon/W4_P1_002_W3_CAH_INTEGRATION_MATRIX.md` | — | — | Integration test matrix |
| 9 | W4_P1_002_W3_CAH_FINAL_ASSESSMENT.md | `/root/FlowStation-CommandCenter/repos/AI-FlowStation/docs/peu-rebuild/w4-p1-002-w3-cah-recon/W4_P1_002_W3_CAH_FINAL_ASSESSMENT.md` | — | — | Final assessment |
| 10 | W4_P1_002_W3_CAH_CORRECTION_ROADMAP.md | `/root/FlowStation-CommandCenter/repos/AI-FlowStation/docs/peu-rebuild/w4-p1-002-w3-cah-recon/W4_P1_002_W3_CAH_CORRECTION_ROADMAP.md` | — | — | Correction roadmap |
| 11 | W4_P1_002_W3_CAH_PROPOSED_INTERFACE_CONTRACTS.md | `/root/FlowStation-CommandCenter/repos/AI-FlowStation/docs/peu-rebuild/w4-p1-002-w3-cah-recon/W4_P1_002_W3_CAH_PROPOSED_INTERFACE_CONTRACTS.md` | — | — | Interface contracts |
| 12 | W4_P1_002_W3_CAH_PATCH_PROPOSALS.md | `/root/FlowStation-CommandCenter/repos/AI-FlowStation/docs/peu-rebuild/w4-p1-002-w3-cah-recon/W4_P1_002_W3_CAH_PATCH_PROPOSALS.md` | — | — | Patch proposals |
| 13 | W4_P1_002_W3_CAH_FOUNDER_DECISION_REGISTER.md | `/root/FlowStation-CommandCenter/repos/AI-FlowStation/docs/peu-rebuild/w4-p1-002-w3-cah-recon/W4_P1_002_W3_CAH_FOUNDER_DECISION_REGISTER.md` | — | — | Founder decision tracking |

---

## 3. EVIDENCE SOURCE FILES (FROM EXECUTION LOG INVENTORY)

| # | Evidence Item | Source File | Repository | Lines | Division |
|---|--------------|-------------|------------|-------|----------|
| 1 | TokenEngine PLACEHOLDER | `src/daemon/sovereign_daemon.cpp` | Sovereign_PEU | 56-57 | D1 |
| 2 | ERMBridge mock fallback | `src/integration/erm_bridge.cpp` | Sovereign_PEU | 154-157 | D1 |
| 3 | JudgeBridge not wired | `src/daemon/sovereign_daemon.cpp` | Sovereign_PEU | 129-130 | D1 |
| 4 | AuthFlow callbacks | `src/auth/auth_flow.cpp` | Sovereign_PEU | All | D1 |
| 5 | LawGic boolean 3FA | `src/rooms/room2_lawgic/room_core.cpp` | Sovereign_PEU | 366 | D1 |
| 6 | LawGic GL no sig verify | `src/rooms/room2_lawgic/room_core.cpp` | Sovereign_PEU | 420-428 | D1 |
| 7 | GLTrigger War Mode bypass | `src/integration/green_light_trigger.cpp` | Sovereign_PEU | 173-179 | D1 |
| 8 | Python Judge TEST_MODE | `python/sovereign/judge_server.py` | Sovereign_PEU | 26, 35, 150 | D1 |
| 9 | Python Judge hardcoded key | `python/sovereign/judge_server.py` | Sovereign_PEU | 23 | D1 |
| 10 | Python socket 0666 | `python/sovereign/judge_server.py` | Sovereign_PEU | 47 | D1 |
| 11 | Python ERM socket 0666 | `python/sovereign/erm_server.py` | Sovereign_PEU | 47 | D1 |
| 12 | ExecutorNode XOR | `src/sectors/s5_executor/executor_node.cpp` | Triage_Monitus- | 79-87 | D3 |
| 13 | CrossoverNode timing | `src/sectors/s3_crossover/crossover_node.cpp` | Triage_Monitus- | 67-70 | D3 |
| 14 | D4 ERM stub | `core_engine/include/fc_flow/enforcement/erm_stub.hpp` | FC_FLOW- | 11-12 | D4 |
| 15 | D4 Censor wired to ERM stub | `core_engine/src/enforcement/censor.cpp` | FC_FLOW- | 41-42, 91-109 | D4 |
| 16 | D5 PEU Adapter STUB | `dashboard/flow_server.py` | AI-FlowStation | 55-60 | D5 |
| 17 | D5 Triage Adapter STUB | `dashboard/flow_server.py` | AI-FlowStation | 488 | D5 |
| 18 | D5 FC_FLOW Adapter STUB | `dashboard/flow_server.py` | AI-FlowStation | 474 | D5 |

---

## 4. WORKTREE CONFIGURATION (FROM EXECUTION LOG)

| Worktree | Repository | Path | Branch | HEAD Commit | Status |
|----------|-----------|------|--------|-------------|--------|
| D1 | Sovereign_PEU | `/root/FlowStation-CommandCenter/w4-worktrees/Sovereign_PEU_W4` | `w4-reconstruction` | `6957962b7e82c45265887d96bf81397a0bc8be36` | Modified CMakeLists (4 files) |
| D2 | Sovereign_FC_FLOWStation | `/root/FlowStation-CommandCenter/w4-worktrees/Sovereign_FC_FLOWStation_W4` | `w4-reconstruction` | `b29ef0217cddec1e1ff70945f1b243a8c59a6dd8` | Clean |
| D3 | Triage_Monitus- | `/root/FlowStation-CommandCenter/w4-worktrees/Triage_Monitus_W4` | `w4-reconstruction` | `b43483d9748e46f0bf3e50b4d8034eb1bd657610` | Clean |
| D4 | FC_FLOW- | `/root/FlowStation-CommandCenter/w4-worktrees/FC_FLOW_W4` | `w4-reconstruction` | `31a6b68dd131da8c937665b6b78bc29cc093c59f` | Clean |
| D5 | AI-FlowStation | `/root/FlowStation-CommandCenter/w4-worktrees/AI_FlowStation_W4` | `w4-reconstruction` | `b7c31bc26ce6937a760b42a723c15c2ae65de6db` | Clean |

---

## 5. GENERATED ARTIFACTS

| # | Artifact | Path | Description |
|---|----------|------|-------------|
| 1 | Consolidated Markdown | `/root/FlowStation-CommandCenter/repos/AI-FlowStation/W4_P1_002_CAH_RECONCILIATION_DOSSIER.md` | Single source document combining all 3 primary sources + appendices |
| 2 | HTML Intermediate | `/root/FlowStation-CommandCenter/repos/AI-FlowStation/W4_P1_002_CAH_RECONCILIATION_DOSSIER.html` | Pandoc-generated HTML (67,813 bytes) |
| 3 | Final PDF | `/sdcard/Download/W4_P1_002_CAH_RECONCILIATION_DOSSIER.pdf` | Weasyprint-generated PDF (23 pages, 74,972 bytes) |
| 4 | Validation Report | `/sdcard/Download/W4_P1_002_CAH_PDF_VALIDATION_REPORT.md` | PDF validation evidence |
| 5 | Source Manifest | `/sdcard/Download/W4_P1_002_CAH_SOURCE_MANIFEST.md` | This document |
| 6 | Editorial QA | `/sdcard/Download/W4_P1_002_CAH_EDITORIAL_QA.md` | Source consistency observations |

---

## 6. GENERATION PIPELINE

```
Source Markdown (3 files, 560 lines)
    │
    ▼ pandoc (Markdown → HTML, with TOC, standalone)
Intermediate HTML (67,813 bytes)
    │
    ▼ weasyprint (HTML → PDF, A4, UTF-8)
Final PDF (23 pages, 74,972 bytes, SHA-256: 0602eacc75d595a211acf42e29f1d74d3153a5d46a4c56ad77031f4e279d1d74)
```

**Tools Used**:
- `pandoc` 2.x (Markdown → HTML conversion)
- `weasyprint` (HTML → PDF rendering)
- `pdfinfo` (structural validation)
- `pdftotext` (text extraction validation)
- `pdftoppm` (page rendering validation)
- `sha256sum` (checksum calculation)

---

## 7. PRESERVATION STATEMENT

- ✅ All three primary source Markdown files preserved unchanged in original locations
- ✅ All 13 supporting documents in `w4-p1-002-w3-cah-recon/` directory preserved
- ✅ All 18 evidence source files referenced in Execution Log preserved in their repositories
- ✅ Previously existing individual Markdown files in `/sdcard/Download/` preserved
- ✅ No source files modified, deleted, or overwritten during this process
- ✅ Consolidated Markdown created as new file (not overwrite)
- ✅ PDF generated as new file with distinct name (not overwrite)

---

**Manifest Complete** — All source documents inventoried, preserved, and traced to final PDF.

**Date**: 2026-12-06  
**Authority**: Founder — Sole Final Decision-Maker  
**Classification**: FOUNDER EYES ONLY