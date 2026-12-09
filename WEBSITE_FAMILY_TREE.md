WEBSITE FAMILY TREE — COMPLETE LINEAGE MAP
==========================================

Foundational Commits (chronological):

1. c06be3c383193e8d3ed1fbacabd8b7fcae0ed6c7 — Initial commit
   (base repository structure)

2. 5516c98fbd1d419b37401ec1499cccf8f7bca2e0 — Mission 001: AI-FlowStation foundation build
   Files added: EVIDENCE_MANIFEST.md, README.md

3. d69936ef5f025d0feab10572dfc8fd1af3e70f5f — Mission 001: checkpoint 2
   Files: corrected report with original-mission mapping, capability classification labeling,
   verified declarations

4. 4c4528011c527a87c99870354b65d5390bbb4e17 — feat: add AI-FlowStation public website and Pages deployment
   (initial website commit with docs/index.html — AI-FlowStation × MexiFLOW Industrial)
   Same as 16845f648c48b016ecf94a4466cbbb9a17fd32d3

5. 16845f648c48b016ecf94a4466cbbb9a17fd32d3 — feat: add AI-FlowStation public website and Pages deployment
   (identical to 4c45280 — initial public website commit)

6. ff6c44f0a41992729edc9d179ced6e4b2ab615f4 — MISSION 025: MexiFLOW Industrial boot & showcase
   Files: start_mexiflow.sh, stop_mexiflow.sh, mexiflow_dashboard.py, 10 pipeline test files,
   README.md updates

7. e6196cc7a2ee940540e6f6637f50611c08750dfe — feat(alas): finalize Commander's Choice Tecuani Imperial founding collection
   Files: docs/commanders-choice.html, docs/FOUNDING_ARCHIVE.md (2274 insertions)
   This is the TECUANI IMPERIAL / ALAS Crown Seats website version

8. 3f8f2a761c5aadacf7e510ebeb249a01b8a881f1 — R-014 PUBLIC WEBSITE: Implement public homepage
   and ecosystem sections
   Files: docs/index.html (2292 insertions, 64 deletions from previous)
   This is the AI-FlowStation × MexiFLOW Industrial public website version

9. 5ac5011230aa3759ca5f8fb1a40f7892e80082b2 — MISSION R-012: GitHub Preservation Checkpoint

10. 5ec3e52150ca95969cd4dcc50dbae243b8cfbeab — R-014 FINAL VERIFICATION

11. 394697c9143fbb4437141bec15e08a0f8405a93a — R-014 BASELINE

12. f03630ad774e2629eb34ad48c7b79362af6fd091 — R-014 VAULT AWAKENING

13. 1242083b9c514b8552a4358993e737c8c86edb15 — R-014 PLAY MODE

14. 57c4b53b36ba2513d195cce0a5ec93839319fc07 — feat(flowstation): publish recovery and integration artifacts

Website Branch Lineage:

================================================================
BRANCH: main
================================================================
- Represents the merged/central line of development
- Contains commits from all website versions merged together
- Latest: 57c4b53 feat(flowstation): publish recovery and integration artifacts
- Historical website commits: 4c45280, 16845f6, 3f8f2a7, e6196cc
- Also contains: R-014 verification reports, mission reports, MexiFLOW Industrial docs
- Does NOT contain website/ directory as a subdirectory at root level
- Contains .github/, dashboard/, docs/, backups/, reports/, etc. at root

================================================================
BRANCH: website/public-launch
================================================================
- Origin: origin/website/public-launch
- Key content: docs/index.html (AI-FlowStation × MexiFLOW Industrial public website)
- Commit 16845f6: initial "add AI-FlowStation public website and Pages deployment"
- Commit 47d46a6: "ci: enable Pages deployment from public launch branch" (child of 16845f6)
- Contains: .github/workflows/pages.yml, docs/.nojekyll, docs/index.html
- Does NOT contain TECUANI IMPERIAL / ALAS content
- Does NOT contain founding-50.html

================================================================
BRANCH: website/research-founding50
================================================================
- Origin: origin/website/research-founding50
- Key content: docs/commanders-choice.html, docs/index.html, docs/founding-50.html,
  docs/funding/index.html (TECUANI IMPERIAL / ALAS variants)
- Commit e6196cc: "feat(alas): finalize Commander's Choice Tecuani Imperial founding collection"
- Contains: ALAS 2027, Crown Seats, Founding Archive, provenance classification
- Also: docs/founding-50.html (gold/cyan variant), docs/funding/index.html

================================================================
BRANCH: mission/001-foundation
================================================================
- Origin: origin/mission/001-foundation
- Key content: docs/commanders-choice.html, docs/index.html (same as website/research-founding50)
- Contains founding archive and Crown Seat content
- Part of the foundational mission lineage

================================================================
COMMIT CORRELATION ACROSS BRANCHES:

================================================================
KEY COMMIT TIMELINE:

c06be3c → 5516c98 → d69936e → 4c45280/16845f6 (initial website)
       → ff6c44f (MexiFLOW Industrial mission)
       → e6196cc (TECUANI IMPERIAL / ALAS Crown Seats)
       → 3f8f2a7 (R-014 PUBLIC WEBSITE)
       → 5ac5011 (R-012 Preservation Checkpoint)
       → 5ec3e52 (R-014 Final Verification)
       → 394697c (R-014 Baseline)
       → f03630a (R-014 Vault Awakening)
       → 1242083 (R-014 Play Mode)
       → 57c4b53 (Flowstation recovery/integration)

================================================================
HTML FILE LOCATION ACROSS BRANCHES:

docs/commanders-choice.html — present in: website/research-founding50, main, mission/001-foundation
  - Git commit e6196cc: TECUANI IMPERIAL / ALAS Crown Seats version (2119 lines)
  - Git commit mission/001-foundation: Same TECUANI IMPERIAL content
  - Physical: /root/tecuani-imperial/index.html (911 lines — THIS IS THE INDEX.HTML, NOT commanders-choice)
  - Note: The physical /root/tecuani-imperial/index.html is the SAME FILE as the FIRST 911 lines of
    the git docs/commanders-choice.html (byte-identical MD5: 1e7180f1b093973bb25125d8417640e3)

docs/index.html — present in: website/public-launch, main, ff6c44f, 4c45280, 16845f6
  - Git commit 3f8f2a7: AI-FlowStation × MexiFLOW Industrial public website (2301 lines)
  - Git commit 16845f6/4c45280: Initial version (74 lines — very early prototype)
  - Git commit ff6c44f: Same 3f8f2a7 content (MISSION 025)
  - Physical: /root/FlowStation-CommandCenter/repos/AI-FlowStation/incoming/tecuani-imperial/website/index.html
  - Physical: /root/tecuani-imperial/index.html (911 lines — but this is the TECUANI IMPERIAL version!)
  - IMPORTANT: The physical /root/tecuani-imperial/index.html (911 lines, MD5: 1e7180f1b093973bb25125d8417640e3)
    matches the Git e6196cc TECUANI IMPERIAL version, NOT the AI-FlowStation version.
  - The incoming/tecuani-imperial/website/index.html (56321 bytes, MD5: 1e7180f1b093973bb25125d8417640e3)
    also matches the TECUANI IMPERIAL version.

docs/founding-50.html — present in: website/research-founding50, main
  - 1844 lines, gold/cyan color scheme
  - Alternative "Founding 50" presentation version

docs/funding/index.html — present in: website/research-founding50, main
  - Funding & Collaboration presentation version

================================================================
GIT BRANCH SUMMARY TABLE:

+-------------------+----------------------+--------------------------+-----------------------+
| Branch            | Origin Remote        | Key Content              | Website Version       |
+-------------------+----------------------+--------------------------+-----------------------+
| main              | origin/main          | All merged content        | Multiple (2+ versions)|
| website/public-launch| origin/website/public-launch | AI-FlowStation × MexiFLOW Industrial | Version 2             |
| website/research-founding50| origin/website/research-founding50 | TECUANI IMPERIAL / ALAS | Version 1             |
| mission/001-foundation| origin/mission/001-foundation | Founding archive, Crown Seats | Version 1             |
+-------------------+----------------------+--------------------------+-----------------------+

================================================================
PHYSICAL FILE SYSTEM LAYOUT:

/root/tecuani-imperial/                          /root/FlowStation-CommandCenter/repos/AI-FlowStation/incoming/tecuani-imperial/website/
├── index.html (911B, MD5: 1e7180f1...)           ├── index.html (56321B, MD5: 1e7180f1...)
├── css/main.css (62896B, MD5: 2128a489...)       └── css/main.css (62896B, MD5: 2128a489...)
└── js/main.js (24026B, MD5: 8da35729...)         └── js/main.js (24026B, MD5: 8da35729...)

NOTE: Both physical website directories are byte-identical (same MD5 hashes)
and contain the TECUANI IMPERIAL / ALAS version content.

The AI-FlowStation × MexiFLOW Industrial version exists ONLY in git branches
(website/public-launch, main) and in /root/FlowStation-CommandCenter/repos/AI-FlowStation/docs/ directory.

================================================================
WEBSITE FAMILY TREE VISUALIZATION:

                                    c06be3c (initial commit)
                                          |
          +-----------------------+-----------------------+
          |                       |                       |
      5516c98                 d69936e                 4c45280/16845f6
  (Mission 001 build)   (checkpoint 2)   (initial website commit)
          |                       |                       |
          +-----------+-----------+-----------+-----------+
                      |           |           |
                      ff6c44f     |           e6196cc
            (MexiFLOW Industrial)  (TECUANI IMPERIAL / ALAS)
                      |           |
                      |           3f8f2a7
                (R-014 PUBLIC WEBSITE)
                      |
              AI-FlowStation × MexiFLOW Industrial (Version 2)
                    (website/public-launch branch)

Secondary branch:
            website/research-founding50
              (TECUANI IMPERIAL / ALAS Crown Seats,
               Founding Archive, provenance classification)
              Also: docs/founding-50.html (gold/cyan variant)

================================================================
DEPENDENCY AND EVOLUTION NOTES:

- Commit 4c45280/16845f6 (initial website) → ff6c44f (MexiFLOW Industrial mission) → 3f8f2a7 (R-014 PUBLIC WEBSITE)
  represents the AI-FlowStation × MexiFLOW Industrial website evolution path.

- Commit e6196cc (TECUANI IMPERIAL / ALAS) exists in parallel branch website/research-founding50
  and was NOT derived from the MexiFLOW Industrial website path.

- The physical /root/tecuani-imperial/ directory contains the TECUANI IMPERIAL version,
  which also appears in git branches website/research-founding50 and mission/001-foundation.

- The incoming/tecuani-imperial/website/ directory is a transfer package containing the same
  TECUANI IMPERIAL version, presumably sent for external processing.

- The /root/FlowStation-CommandCenter/repos/AI-FlowStation/docs/ directory contains BOTH website
  versions: docs/index.html (MexiFLOW Industrial) and docs/founding-50.html (alternative Founding 50).

- No git tags exist in this repository; version tracking is via commits and branches only.