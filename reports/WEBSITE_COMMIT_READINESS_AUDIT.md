# AI-FlowStation Website Commit Readiness Audit

**Classification**: READ-ONLY INSPECTION
**Audit Date**: 2026-11-29
**Branch**: website/research-founding50
**Independent of**: PEU architecture investigation (R-012C)

---

## 1. Correct Website Branch

The public website source lives on the **`website/research-founding50`** branch.

The repository contains three relevant branches:

| Branch | Description |
|---|---|
| `website/research-founding50` | **Current branch** — full research headquarters website with multi-page layout, CSS custom properties, JavaScript interactions, and content sections |
| `website/public-launch` | Minimal website — only `docs/index.html` and `docs/.nojekyll`; intended for simple GitHub Pages deployment |
| `main` | Baseline branch — no `docs/` directory, only core repository files |

The current HEAD (`5ac5011230aa3759ca5f8fb1a40f7892e80082b2` — "MISSION R-012: GitHub Preservation Checkpoint") is **on** `website/research-founding50`. The `website/public-launch` branch is **behind** at commit `47d46a6` ("ci: enable Pages deployment from public launch branch"), with its founding commit at `16845f6` ("feat: add AI-FlowStation public website and Pages deployment").

**The current website is NOT behind the latest approved website work** — `website/research-founding50` contains the latest approved website content, exceeding the minimal `website/public-launch` version in both page count and structural complexity.

---

## 2. Current Branch and HEAD

| Item | Value |
|---|---|
| **Current branch** | `website/research-founding50` |
| **HEAD commit** | `5ac5011230aa3759ca5f8fb1a40f7892e80082b2` |
| **HEAD commit message** | MISSION R-012: GitHub Preservation Checkpoint |
| **Branch ancestry** | HEAD is tip of `website/research-founding50`; not a descendant of `website/public-launch` |
| **Remote tracking** | `remotes/origin/website/research-founding50` exists |

---

## 3. Exact Website File List

The website source directory is **`docs/`** at the repository root. Below is the complete file listing, categorized by status:

### Tracked Files (in git, committed on `website/research-founding50`)

```
docs/
├── .nojekyll                # GitHub Pages: disables Jekyll processing
├── index.html               # Homepage — hero, ecosystem, governance, industrial, status, partners, CTA, footer
├── commanders-choice.html   # Founding 50 collection page
├── founding-50/index.html   # Crown seats / vault / partnership / evolution
├── founding-50/             # Directory (assets, sub-pages)
│   └── index.html
├── funding/                 # Directory (funding & collaboration page)
│   └── index.html
└── research/                # Directory (research overview page)
    └── index.html
```

### Untracked Files (new, not yet committed — `docs/` only)

| File | Size | Notes |
|---|---|---|
| `docs/MISSION_IDENTITY_AND_RECOVERY_REGISTER.md` | — | New markdown file, not yet staged |
| `docs/flow-operations.html` | — | New HTML file, not yet staged |
| `docs/peu_adapter_stub_limitations.md` | — | New markdown file, not yet staged |

### Full Index of `docs/` Directory (current working tree)

```
docs/.nojekyll
docs/FOUNDING_ARCHIVE.md
docs/MISSION_IDENTITY_AND_RECOVERY_REGISTER.md    (untracked)
docs/commanders-choice.html
docs/flow-operations.html                         (untracked)
docs/founding-50.html
docs/founding-50/index.html
docs/funding/index.html
docs/index.html
docs/peu_adapter_stub_limitations.md              (untracked)
docs/research/index.html
```

---

## 4. Proposed Website-Only Change Set

The following file groups constitute a **website-only** change set. All other files in the repository (source code, PEU, FC_FLOW, reports, backups, build artifacts, dashboard, tests) are **excluded** by strict boundary.

### A. Website HTML & Markup (ready for deployment)

| File | Path | Description |
|---|---|---|
| `index.html` | `docs/index.html` | Homepage — primary entry point |
| `commanders-choice.html` | `docs/commanders-choice.html` | Founding 50 collection showcase |
| `founding-50/index.html` | `docs/founding-50/index.html` | Crown seats, vault, partnership, evolution pages |
| `funding/index.html` | `docs/funding/index.html` | Funding & collaboration page |
| `research/index.html` | `docs/research/index.html` | Research overview page |

### B. Static Assets (embedded in HTML, no separate asset directory)

- CSS: Inline `<style>` blocks in each HTML file (CSS custom properties: `--bg`, `--panel`, `--line`, `--text`, `--muted`, `--mint`, `--gold`, `--imperial-gold`, `--obsidian`, `--turquoise`, `--neon-magenta`, `--border`, `--radius-*`, `--font-*`, `--glow-*`)
- SVG: Embedded in `index.html` hero emblem and footer graphics
- No external `.css` or `.js` files referenced (all self-contained)

### C. Documentation & Supporting Content

| File | Path | Category |
|---|---|---|
| `FOUNDING_ARCHIVE.md` | `docs/FOUNDING_ARCHIVE.md` | Markdown archive (GitHub Pages `.nojekyll` allows raw markdown serving, but not currently linked from navigation) |
| `MISSION_IDENTITY_AND_RECOVERY_REGISTER.md` | `docs/MISSION_IDENTITY_AND_RECOVERY_REGISTER.md` | Untracked — new mission identity register |
| `peu_adapter_stub_limitations.md` | `docs/peu_adapter_stub_limitations.md` | Untracked — PEU stub limitations (crosses into PEU domain; include only if website‑focused) |

---

## 5. Excluded Files and Reasons

| File/Path | Reason for Exclusion |
|---|---|
| `src/`, `include/`, `engine/` | Application source code and C++ headers (PEU adapter, FC_FLOW, pipeline, native AI) — not website assets |
| `peu_adapter.hpp`, `peu_adapter.cpp`, `peu_adapter_real.hpp`, `peu_adapter_real.cpp` | PEU technology — separate architecture deliverable (R-012C) |
| `fc_flow_adapter.cpp`, `fc_flow_adapter.hpp` | FC_FLOW technology — separate architecture deliverable |
| `reports/` | Mission reports and analysis documents — not website content |
| `build/`, `build_test/` | CMake build artifacts — not website assets |
| `dashboard/`, `dashboard/` | Operator IDE/dashboard application — not website |
| `tests/` | Unit test suites — not website assets |
| `backups/`, `incoming/`, `integration/` | Data and incoming feeds — not website content |
| `mexiflow_industrial/` | Separate industrial application — distinct project scope |
| `.github/FUNDING.yml` | GitHub Fundings file — not part of website HTML |
| `.github/workflows/pages.yml` | Deployment workflow config — not website content (kept separate) |
| `.texflow.pid`, `.tmux.conf` | Runtime environment configs — not website assets |
| `Testing/`, `Tests/` | Test directories — not website assets |
| `shared/`, `sorter/`, `splitter/` | Utility libraries — not website assets |
| `EVIDENCE_MANIFEST.md`, `HANDOFF_REPORT*.md`, `MEXIFLOW_*.md` | Project handoff and evidence records — not website content |
| `mission_station/`, `division_registry/`, `intelligence_feed/` | Core subsystem directories — not website assets |
| `start_*.sh`, `stop_*.sh` | Operational startup/shutdown scripts — not website assets |

---

## 6. GitHub Pages Configuration

**File**: `.github/workflows/pages.yml`

| Configuration | Value |
|---|---|
| **Workflow name** | Deploy AI-FlowStation website |
| **Trigger branches** | `main`, `mission/001-foundation` |
| **Trigger paths** | `docs/**`, `.github/workflows/pages.yml` |
| **Artifact path** | `docs` (entire directory uploaded as Pages artifact) |
| **Deployment target** | GitHub Pages (`actions/deploy-pages@v4`) |
| **Concurrency group** | `pages` (cancel-in-progress: true) |
| **Environment** | `github-pages` |
| **URL format** | `https://<username>.github.io/AI-FlowStation/` (or custom domain if configured) |

**Important**: The workflow does **not** currently include `website/research-founding50` or `website/public-launch` as deployment branches. Only `main` and `mission/001-foundation` trigger deployment. To deploy the current website changes, the workflow trigger branches must be updated **or** the `docs/` directory must be pushed to one of the existing trigger branches.

---

## 7. Deployment Verification Procedure

After a website commit and push, verify deployment with the following steps:

1. **Confirm the push** reached the remote:
   ```bash
   git push origin <branch>:<target-branch>
   ```

2. **Trigger the workflow** (if not automatic):
   - Go to GitHub Actions tab
   - Manual dispatch or push to a triggering branch (`main` or `mission/001-foundation`)

3. **Check the Pages deployment**:
   - Navigate to the repository's **Settings → Pages**
   - Verify the source branch and folder (`docs/` on `main` or `mission/001-foundation`)
   - Check the deployment status (Successful/Failed)
   - View the live URL under "GitHub Pages"

4. **Verify the live website**:
   - Open the Pages URL in a browser
   - Confirm `index.html` renders correctly
   - Check navigation links (`<nav>` section)
   - Verify responsive behavior (browser devtools, viewport < 600px)
   - Confirm `.nojekyll` is honored (no Jekyll errors, all pages accessible)

5. **Smoke test critical pages**:
   - `index.html` — homepage hero and navigation
   - `founding-50/index.html` — crown seats section
   - `funding/index.html` — funding & collaboration section
   - `research/index.html` — research overview section

---

## 8. Exact Commands for a Later Approved Commit and Push

**NOTE**: These commands are documented for later execution. Do **not** run them now (read-only inspection). Stage and commit only website files in `docs/`.

### Step 1: Verify current state (read-only, confirm)

```bash
cd /root/FlowStation-CommandCenter/repos/AI-FlowStation
git status -- docs/
git log --oneline -3
```

### Step 2: Stage only website files (do not stage PEU, FC_FLOW, reports, build artifacts)

```bash
# Stage all files under docs/ (website source only)
git add docs/

# Verify only website files are staged
git status --short -- docs/
# Expected: A docs/ followed by tracked website filenames
# No src/, include/, reports/, build/ entries should appear
```

### Step 3: Create the website-only commit

```bash
git commit -m "chore(website): publish research headquarters v1.0

- Homepage (index.html) with hero, ecosystem, governance, industrial,
  status, and partner sections
- Founding 50 collection (commanders-choice.html, founding-50/index.html)
- Funding & collaboration page (funding/index.html)
- Research overview page (research/index.html)
- CSS custom properties and SVG emblems embedded in HTML
- .nojekyll root file for GitHub Pages compatibility"

# Verify the commit
git log --oneline -1
```

### Step 4: Push the website branch (or merge into a Pages-triggering branch)

**Option A — Push `website/research-founding50` branch** (if GitHub Pages is configured to track it):

```bash
git push origin website/research-founding50
```

**Option B — Merge into `mission/001-foundation`** (which triggers the existing GitHub Pages workflow):

```bash
# Ensure we're on the correct branch (already on website/research-founding50)
git checkout mission/001-foundation
# Merge only the website changes
git merge --no-ff website/research-founding50 -- docs/
# Or cherry-pick the website commit
git cherry-pick <website-commit-hash>

# Push the updated branch
git push origin mission/001-foundation
```

**Option C — Push `website/public-launch` branch** (minimal website, already configured for Pages):

```bash
# If updating the public-launch website content:
git checkout website/public-launch
# Copy new index.html and .nojekyll into docs/
git add docs/
git commit -m "chore(website): update homepage"
git push origin website/public-launch
```

### Step 5: Verify deployment

```bash
# Check GitHub Actions status
# Visit: https://github.com/jaimerivera1486-byte/AI-FlowStation/actions
# Visit: https://github.com/jaimerivera1486-byte/AI-FlowStation/settings/pages

# Open the live URL
open https://jaimerivera1486-byte.github.io/AI-FlowStation/
# Or: open the GitHub Pages URL from the Settings → Pages section
```

---

## 9. Conflicts, Missing Assets, and Deployment Risks

| Risk | Classification | Mitigation |
|---|---|---|
| **Branch trigger mismatch** | **HIGH** | GitHub Pages workflow only triggers on `main` and `mission/001-foundation`. Current website is on `website/research-founding50`. Solution: merge into `mission/001-foundation` or update workflow trigger branches. |
| **Untracked website files** | **MEDIUM** | Three untracked files in `docs/` (`MISSION_IDENTITY_AND_RECOVERY_REGISTER.md`, `flow-operations.html`, `peu_adapter_stub_limitations.md`) may be omitted from commit. Solution: `git add docs/` before committing to include all website files. |
| **PEU/FC_FLOW bleed** | **LOW** | Some untracked files (`peu_adapter_stub_limitations.md`) reside in `docs/` but concern PEU technology. Include only if website‑focused; otherwise exclude and document reason. |
| **CSS/JS inline-only** | **LOW** | No external `.css` or `.js` files; all styling is inline `<style>`. No risk of missing asset 404s, but future edits must keep CSS self-contained or reference correct paths. |
| **`.nojekyll` compliance** | **LOW** | `.nojekyll` is present in `docs/`, ensuring all HTML files are served without Jekyll processing. Risk if file is accidentally deleted. |
| **Navigation link rot** | **MEDIUM** | Internal navigation links reference paths like `../founding-50/index.html`, `../funding/index.html`, `research/index.html`. These are relative to the `docs/` root and must remain consistent when files are moved or renamed. |
| **GitHub Pages URL change** | **LOW** | If the deployment branch changes from `main` to `mission/001-foundation` (or vice versa), the live URL may change. Document the URL after each deployment. |

---

## Appendix A: Branch-to-Branch Comparison Summary

| Comparison | `website/public-launch` vs `website/research-founding50` |
|---|---|
| **Homepage (`index.html`)** | Single hero sentence + minimal description | Full hero with tecuani emblem, hero-badge, hero-stats, 5-section layout |
| **Page count** | 1 HTML file + `.nojekyll` | 6+ HTML files across 4 top-level directories |
| **Navigation** | Home only | Home, Research HQ, Founding 50, Funding with sub-navigation |
| **Styling** | Minimal inline CSS | Full CSS custom property theming, responsive breakpoints, animated emblems |
| **Status badges** | None | Implemented/In Development/Planned/Experimental classification per feature |
| **Sovereign PEU references** | None | PEU capabilities woven into architecture lineage and status sections |
| **FC_FLOW references** | None | FC_FLOW CrossBolt/Reflex/Censor/Monitus featured in status badges |
| **Mobile responsiveness** | Basic | Full media queries (768px, 480px) with toggled navigation layout |

---

## Appendix B: Workflow Branch Incompatibility

The GitHub Pages workflow `.github/workflows/pages.yml` is configured to trigger on:

```
branches: [main, mission/001-foundation]
```

But the current website work is on `website/research-founding50`, which is **not** a triggering branch. This is the primary deployment risk — any commits to `website/research-founding50` will NOT auto-deploy to GitHub Pages until the workflow is updated or the branch is merged into `mission/001-foundation`.

**Resolution**: After the website commit, either:
1. Merge `website/research-founding50` into `mission/001-foundation` (preserving `docs/` changes), **or**
2. Update the workflow `branches` to include `website/research-founding50` or `website/public-launch`, **or**
3. Cherry-pick the website `docs/` changes into `mission/001-foundation` and push.

---