# 06_ORIGINAL_EVIDENCE/README.md

## Original Evidence Register

**Mission**: AF-INTEL-HUB-001  
**Repository**: AI-FlowStation  
**Date**: 2026-12-08  

---

## Original Evidence Preservation Policy

Original reports are evidence. They must remain unchanged.

### Rules:
1. **Never delete** original reports
2. **Never overwrite** original reports
3. **Never silently rewrite** original findings
4. **Never replace** detailed evidence with AI-generated summary
5. **Never fabricate** missing test results
5. **Never invent** dates, commit hashes, verification outcomes, or implementation status

The Intelligence Hub may contain consolidated summaries, but every substantive conclusion must point back to its original source.

Use relative Markdown links wherever possible.

For every original report, record:
- Original filename
- Original repository path
- Mission or investigation identifier
- Date, if available
- Relevant commit or branch
- Subject
- Current relevance
- Whether it is superseded, supplementary, or still authoritative

If an original report is located outside the target repository, register its known location and mark it as externally located. Do not invent a link or claim it is accessible.

---

## Evidence Categories

| Category | Description | Location |
|----------|-------------|----------|
| **Sector 2 Discovery** | 49 reports on Sector 2 capability discovery | `/sdcard/Download/SECTOR2_*.md`, `reports/SECTOR2_*.md` |
| **PEU Reconstruction** | 6 core PEU reconstruction reports | `reports/PEU_REPORT1-6_*.md` |
| **LawGic/W3** | LawGic authority, W3 build targets | `docs/peu-rebuild/W3_*.md` |
| **CAH Architecture** | CAH architecture and authority boundary | `docs/peu-rebuild/W4_P1_002_CAH_*.md` |
| **Security/Wargame** | Wargame results, security audits | `reports/S2-E01-L_*.md`, `reports/S2-E04_*.md` |
| **WP6 Evidence** | Division 5 audit (6 reports) | `D5_R5_WP6/D5-WP6-*.md` |
| **R5 Corrective** | Corrective changes and final report | `/sdcard/Download/R5_*.md` |
| **Triage** | Triage reports (7) | `reports/TRIAGE_REPORT_*.md` |
| **ULTRA3** | Connector architecture (7 reports) | `reports/ULTRA3_*.md` |
| **OP Reports** | Operations reports (11) | `reports/OP-*.md` |
| **PEU Reports** | Core PEU reports (6) | `reports/PEU_REPORT1-6_*.md` |
| **Sector 2 Reports** | Core Sector 2 reports (9) | `reports/SECTOR2_*.md` |
| **Architectural** | Architecture evolution, layer mapping | `reports/ARCHITECTURAL_*.md` |
| **W3 Token/Crypto** | Token and crypto audits (16) | `reports/W3_*.md` |
| **TI-WEB-001** | Tecuani Imperial web (11) | `repo root/TI_WEB_001_*.md` |
| **Other** | Asset maps, authority audit, etc. | `repo root/*.md` |

---

## Evidence Traceability Standard

Every material finding must contain:

| Field | Required Information |
|-------|---------------------|
| Evidence ID | Unique identifier |
| Claim | What the evidence supports |
| Source | Original report path |
| Mission | Related mission identifier |
| Commit | Relevant commit, if known |
| Status | Verification category |
| Limitations | What the evidence does not prove |

---

## Verification Categories

| Category | Definition |
|----------|------------|
| **VERIFIED** | Supported by reproducible evidence (test pass, source inspection, diff) |
| **PARTIALLY VERIFIED** | Some required behavior demonstrated, gaps remain |
| **IDENTIFIED — NOT YET RESOLVED** | Known issue, fix not yet implemented |
| **PROPOSED — NOT IMPLEMENTED** | Design exists, not in code |
| **FOUNDER AUTHORIZATION REQUIRED** | Requires explicit Founder approval |
| **UNKNOWN — INSUFFICIENT EVIDENCE** | Cannot determine from available evidence |

---

## Preservation Rules

1. **Never delete** original reports
2. **Never overwrite** original reports
3. **Never silently rewrite** original findings
4. **Never replace** detailed evidence with AI-generated summary
6. **Never fabricate** missing test results
7. **Never invent** dates, commit hashes, verification outcomes, or implementation status

The Intelligence Hub may contain consolidated summaries, but every substantive conclusion must point back to its original source.

Use relative Markdown links wherever possible.

---

## Original Report Register

See [ORIGINAL_REPORT_REGISTER.md](ORIGINAL_REPORT_REGISTER.md) for the complete catalog of 180+ original reports with metadata.

---

**Authority**: Founder — Sole Final Decision-Maker  
**Classification**: FOUNDER-AUTHORIZED DOCUMENTATION  
**Document ID**: 06_ORIGINAL_EVIDENCE/README.md