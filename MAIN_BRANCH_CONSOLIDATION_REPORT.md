# Main Branch Consolidation Report

**Audit date:** 2026-12-13  
**Repository audited:** `jaimerivera1486-byte/AI-FlowStation` (public)  
**Default branch:** `main`  
**Founder named in mission:** Juan Jaime Rivera Zamorano  
**Requested organization:** `MexiFLOW-Industrial` — this is not the GitHub owner of the repository found. The repository is under the `jaimerivera1486-byte` user account.

## Executive finding

`main` is the configured default branch, but it is not yet a complete authoritative project state. Two remote branches contain 24 commits and hundreds of files absent from `main`, including PEU/security and MexiFLOW/website, tests, reports, historical evidence, and Tecuani Imperial materials. Those branches must not be deleted before their contents are reviewed, selectively integrated or explicitly archived, and verified. A separate public-launch branch has two unique historical commits, although its site files are already present on `main`.

No merges, deletions, force-pushes, or branch-setting changes were made during this audit. The report itself is the only requested project change. Existing remote branch refs currently preserve all audited branch histories.

## 1. Branch inventory

There is one local branch (`main`) and five remote branch heads. `origin/HEAD` is a symbolic reference to `origin/main`, not an additional branch.

| Branch | Last commit (date; subject) | Merged into/equivalent to `main`? | Commits unique vs `main` | Unique content and preservation status | Recommendation |
|---|---|---|---:|---|---|
| `main` (local and remote) | `6100fdf5eb69af4519c6680f553826228b64009e` (2026-11-28; “MISSION R-004: Native Operator Terminal Integration”) | Authoritative default branch | 0 | Current baseline; 48 tracked files at audited commit. | Keep as the sole active development branch after consolidation. |
| `mission/001-foundation` | `6100fdf5eb69af4519c6680f553826228b64009e` (same commit as `main`) | Yes: identical commit and tree | 0 | Fully preserved by `main`; appears to be a redundant alias. The Pages workflow still lists this branch as a push trigger. | Delete only after approval and after removing its redundant workflow trigger. |
| `rebuild/peu-evidence-baseline` | `190ff9997a3642c5b867aa74387a23cf6325b2fd` (2026-12-09; “chore: update .gitignore with comprehensive exclusions for build artifacts, runtime files, and IDE files”) | No; based on `main`, 16 commits ahead | 16 | 677 changed paths relative to `main` (673 added, 4 modified); 721 files / about 74.6 MB at tip. Adds PEU source and integration material, a PEU intelligence hub, security/authority documentation, reports and evidence, SEU proof-of-concept plus root CMake configuration, MexiFLOW/Tecuani website and assets, and archived documents. Not present on `main`; commits are reachable only through this branch among the current remote heads. | Preserve and review before any deletion. Reconcile code/build/test work, website material, and evidence in separate reviewed changes; retain any excluded history with an archival tag/reference. |
| `website/public-launch` | `47d46a66de410a03d48b4c372f0a8e66e8494793` (2026-11-22; “ci: enable Pages deployment from public launch branch”) | No at commit level; 8 commits behind `main`, 2 commits unique | 2 | Its `docs/index.html` and `docs/.nojekyll` blobs are identical to those on `main`; its workflow and README differ. The current website is therefore represented on `main`, but the two original commits are not reachable from `main`. | Preserve the two commit IDs in an archive tag or by merging history before deleting, after approval. Do not retain as an active development branch. |
| `website/research-founding50` | `57c4b53b36ba2513d195cce0a5ec93839319fc07` (2026-11-29; “feat(flowstation): publish recovery and integration artifacts”) | No; based on `main`, 8 commits ahead | 8 | 424 changed paths relative to `main` (417 added, 7 modified); 465 files / about 7.2 MB at tip. Adds MexiFLOW Industrial/integration and domain material, C++ includes, PEU adapter/authentication and other tests, R-014 public website/operations material, reports, backups, and preservation artifacts. Not present on `main`; commits are reachable only through this branch among current remote heads. | Preserve and review before any deletion. Integrate with the PEU baseline selectively; resolve conflicting files rather than merging blindly. |

**Branch comparison:** `rebuild/peu-evidence-baseline` and `website/research-founding50` each add a distinct body of work. Both change `CMakeLists.txt` and `docs/index.html` relative to `main`, and their versions differ. The candidate lines therefore require an explicit choice/reconciliation for these paths. Their branch histories are not otherwise reachable from one another or `main`.

## 2. Unmerged commit inventory

These 26 commits are not ancestors of `main`; each is currently preserved by its named remote branch only. Full hashes are listed so they can be independently recovered.

### `rebuild/peu-evidence-baseline` — 16 commits

| Commit | Date | Subject |
|---|---|---|
| `032bfcf1405697a507095e7b4e2571ed7885ad30` | 2026-12-04 | W3-EVIDENCE-HUB-001: Create centralized PEU evidence hub for ChatGPT review |
| `bde8ea7e54b78135437c56c74f3302beebe647db` | 2026-12-04 | MEXIFLOW WEBSITE: Add TECUANI IMPERIAL — THE FOUNDING 50 landing page |
| `b7c31bc26ce6937a760b42a723c15c2ae65de6db` | 2026-12-04 | MEXIFLOW WEBSITE: Add Tecuani Imperial link to main navigation |
| `5a71afe48a323d13cabdb89dc9022025783581f6` | 2026-12-04 | TI-WEB-001: Fix Tecuani Imperial landing page - 50 unique seats, proposed benefits, working Express Interest, legal links marked forthcoming |
| `767704e8f6305ed2148f176adcd99f7c2527dbc4` | 2026-12-04 | CI: Add rebuild/peu-evidence-baseline branch to GitHub Pages deployment triggers |
| `924df55b9b3178345d063aca4fb61d602e1efa18` | 2026-12-04 | CI: Make GitHub Pages artifact naming robust against job re-runs (include run_attempt) |
| `4948eee8bfee6ce43f6bac31dab79f620644fa03` | 2026-12-04 | Add AI-FlowStation promotional social banner |
| `e660777c42be6f0a2135d0daa62c8a9a925b361e` | 2026-12-04 | VENTURA DOSSIER + TECUANI COMMEMORATIVE: Both PDFs produced (22 pages each), asset manifest, source HTML preserved |
| `f1c4379c707f26858cff43b0f5f96bf70801c923` | 2026-12-09 | PEU Foundation: complete Sovereign PEU source + PEU-FlowStation bridge |
| `d4ad61d4ce52cb681896e19caaa3fe10540eeb86` | 2026-12-09 | PEU documentation: reconstruction reports and capability maps |
| `3bf617dda4750a26ee8ec27e90aabaead1c7c162` | 2026-12-09 | Reports: architectural analysis, capability maps, and mission reports |
| `e4071344d4d8f798f37ea179944515da2362486a` | 2026-12-09 | Reports: W3 archaeology, capability maps, and mission reports |
| `7238a8f617b290eb86cf0f1930a9db598fe30805` | 2026-12-09 | Docs and reports: mission docs, phase 3 reports, invention portfolio |
| `9643d7094a2204b53e733b7469133abbee636be8` | 2026-12-09 | Reports: D5 recovery, PEU intelligence hub, Tecuani venture dossiers |
| `84393e4493009ad89896ca85426704b051ba7e87` | 2026-12-09 | SEU PoC and root configs: SEU PoC source, root CMakeLists, README |
| `190ff9997a3642c5b867aa74387a23cf6325b2fd` | 2026-12-09 | chore: update .gitignore with comprehensive exclusions for build artifacts, runtime files, and IDE files |

### `website/research-founding50` — 8 commits

| Commit | Date | Subject |
|---|---|---|
| `5ac5011230aa3759ca5f8fb1a40f7892e80082b2` | 2026-11-29 | MISSION R-012: GitHub Preservation Checkpoint |
| `394697c9143fbb4437141bec15e08a0f8405a93a` | 2026-11-29 | R-014 BASELINE: Record mission baseline and preservation archive |
| `3f8f2a761c5aadacf7e510ebeb249a01b8a881f1` | 2026-11-29 | R-014 PUBLIC WEBSITE: Implement public homepage and ecosystem sections |
| `f03630ad774e2629eb34ad48c7b79362af6fd091` | 2026-11-29 | R-014 VAULT AWAKENING: Document public activation experience |
| `1242083b9c514b8552a4358993e737c8c86edb15` | 2026-11-29 | R-014 PLAY MODE: Document working sector rooms, safe simulations, controls, evidence inspection |
| `5ec3e52150ca95969cd4dcc50dbae243b8cfbeab` | 2026-11-29 | R-014 FINAL VERIFICATION: Mission-specific fixes, tests, and documentation |
| `36d32ee7d746c68ef81061a9335a5978c6326f62` | 2026-11-29 | feat(peu): integrate adapter implementation |
| `57c4b53b36ba2513d195cce0a5ec93839319fc07` | 2026-11-29 | feat(flowstation): publish recovery and integration artifacts |

### `website/public-launch` — 2 commits

| Commit | Date | Subject |
|---|---|---|
| `16845f648c48b016ecf94a4466cbbb9a17fd32d3` | 2026-11-22 | feat: add AI-FlowStation public website and Pages deployment |
| `47d46a66de410a03d48b4c372f0a8e66e8494793` | 2026-11-22 | ci: enable Pages deployment from public launch branch |

No unique commits exist on `mission/001-foundation`; it is exactly at `main`'s tip.

## 3. Pull requests, tags, releases, protections, and Actions

- **Pull requests:** GitHub returned no open or closed PRs for this repository at audit time.
- **Tags/releases:** No Git tags or releases were returned. No existing archival tag protects the unique commit histories.
- **Branch protection:** The branch-protection API returned HTTP 403 (“Resource not accessible by integration”) for the audited branches. Protection status is therefore **unknown**, not confirmed absent. The repository rulesets query returned no entries, but does not resolve the inaccessible branch-protection endpoint.
- **GitHub Actions:** One active workflow, `.github/workflows/pages.yml`, named “Deploy AI-FlowStation website.” On `main` it runs for pushes to `main` or `mission/001-foundation` when `docs/**` or the workflow changes, and for manual dispatch. It uploads `docs/` and deploys Pages. The `mission/001-foundation` trigger is redundant once that branch is retired. The rebuild branch's version additionally enabled pushes on that branch; that trigger is not in current `main`'s workflow.
- **Observed workflow runs:** The latest listed successful run was on `rebuild/peu-evidence-baseline` at `190ff999` on 2026-12-09; the listed successful `main` run was on `6100fdf` on 2026-11-30. These are run results, not proof that the current live website is correct.
- **Pages configuration:** GitHub reports Pages `build_type: workflow`, source branch `main`, path `/`, HTTPS enforced. The workflow itself publishes the `docs/` directory.
- **Live website:** A direct fetch could not resolve the Pages hostname in the audit environment (DNS failure; HTTP status unavailable). Live rendering and deployment freshness remain unverified.

## 4. `main` validation and discrepancies

### Repository and presentation

At audited commit `6100fdf`, `main` has 48 tracked files across `.github`, `dashboard`, Python registry/governance/feed/depot/station modules, `docs`, `reports`, `src/pipeline`, and tests. The README presents a broad FlowStation/PEU/FC_FLOW/MexiFLOW architecture, but its Quick Start and file map do not match the checked-in source tree.

### Build and tests

- Python `compileall` for the tracked Python areas completed successfully.
- `python -m pytest src/pipeline/tests -q` (using an isolated test-runner environment) produced **74 passed, 9 failed**.
- The 9 failures are: 2 dependency-topological-sort ordering assertions; 3 `NameError: ast` failures; 2 `Path.write_text(..., mode="a")` API failures; and 2 file-classification expectation failures (`test_utils.py` and `token_util.py`).
- No root `CMakeLists.txt`, `pyproject.toml`, requirements manifest, or build directory is present at the audited `main` tree, so the README's C++ build/CTest instructions cannot be followed from `main` as checked out.
- `tests/test_pty_binding.py` imports `operator_shell_python` and `peu_adapter_python` from a build directory that is absent. It is also an imperative class named `PTYBindingTests`, not a class pytest will collect under its default `Test*` class convention. Its native binding and dashboard-integration claims were not validated.
- `start_mexiflow.sh --help` returns successfully, but the normal launcher references absent `CMakeLists.txt`, `src/pipeline/flow_lock.py`, `flow_split.py`, `flow_sort.py`, `flow_integrate.py`, and `lab_status.py`. Therefore the advertised full pipeline startup is not verified and cannot run as documented from the current `main` tree.

### Website and documentation

- `docs/index.html` and `.nojekyll` are present on `main`; the launch branch's corresponding blobs are identical.
- The site HTML is present and includes project status/safety caveats, but the externally served page could not be checked in this environment.
- README architecture text itself cautions that descriptions do not imply implementation. Current source and test results support that caution; the project presentation should make missing/in-progress functionality explicit and correct the obsolete Quick Start/file map.

### Security and authentication boundaries

- `main` contains architectural descriptions and a native PTY test script, but the advertised PEU/native authorization path is not verifiable from the missing CMake configuration and binding modules. No security certification or end-to-end authentication behavior is established by this audit.
- The startup script defaults the dashboard host to `0.0.0.0` and uses a fixed demonstration PIN in its demo setup. Treat these as demonstration behavior, not a production security boundary; do not expose the current launcher on an untrusted network without reviewed authentication and network-binding behavior.
- The Pages workflow grants `contents: read`, `pages: write`, and `id-token: write`; it is limited to publication. Branch protection remains unknown because of the API 403.

## 5. Missing work and preservation priorities

The following requested material is absent from `main` and remains on the two substantive candidate branches:

1. **Sovereign PEU/security work:** PEU source/bridge, architecture and authority boundary material, security findings, integration and authentication tests.
2. **Build/test infrastructure:** root CMake configuration, C++ source/interfaces, native adapter work, and branch test sets. The candidate branches have two different `CMakeLists.txt` versions; neither has been validated as the canonical build.
3. **MexiFLOW Industrial and website work:** research branch integration/domain components and R-014 materials, plus rebuild branch website/launch assets.
4. **Tecuani Imperial:** Founding 50 landing page/navigation, dossier source/PDFs, revised editions, and asset manifests on the rebuild branch.
5. **Historical evidence and technical reports:** PEU hub, archaeology/recovery evidence, capability maps, mission reports, preservation bundles/backups, and other report collections. These are not on `main` and are not represented by Git tags.
6. **Test reliability:** 9 failures in the current Python pipeline test set; native binding tests cannot be built/run from `main`.

The report identifies repository paths and commit ownership but does not independently validate the factual claims inside the branch's reports, PDFs, or test evidence. Review large/generated and potentially sensitive material for accuracy, licensing, privacy, and intended public visibility before adding it under the Pages-published `docs/` tree.

## 6. Consolidation plan

1. **Freeze and preserve first.** Keep all candidate branch refs. Before any future deletion, create and verify annotated archive tags (or equivalent immutable recovery refs) for `rebuild/peu-evidence-baseline`, `website/research-founding50`, and `website/public-launch`; record their full tip hashes and verify the tags resolve to them. Do not rely on a filename-only copy of the reports as a substitute for Git history.
2. **Review and classify content.** Compare PEU/source and test implementations against one another; inventory generated binaries, PDFs, bundles, large assets, duplicate reports, and public/private evidence. Preserve originals and manifests; decide which documents belong in public docs, which belong in a clearly labeled archive, and which should not be published.
3. **Choose canonical implementations.** Reconcile the two different `CMakeLists.txt` and `docs/index.html` versions; inspect source/test overlaps and resolve conflicts intentionally. Do not merge either candidate branch wholesale before this review.
4. **Integrate in reviewable units into `main`.** Bring in approved PEU/security implementation, MexiFLOW and Tecuani website materials, tests/build infrastructure, and historical evidence in separate, attributable PRs or commits. Maintain the intended architecture while labeling implemented, experimental, planned, and archived material accurately.
5. **Restore verifiable project entry points.** Add/restore the actual runtime files or revise Quick Start and launcher instructions to match supported code. Establish reproducible Python/C++ dependencies and CI, make the pipeline test suite pass, and run C++/auth tests where applicable. Add Pages checks and ensure only the chosen public site directory is deployed.
6. **Verify reachability and deployment.** Confirm every approved commit/file is reachable from `main` or an explicitly documented archive tag, rerun builds/tests, check links/assets, confirm a successful Pages deployment from `main`, and review protection settings with a principal that can read them.
7. **Request Founder approval before cleanup.** Only after these gates, present the exact deletion plan and ask for approval. Then delete only approved refs; do not rewrite history or change default branch/protection without separate explicit approval.

## 7. Proposed branch deletion list (not executed)

| Remote branch | Proposal | Preconditions |
|---|---|---|
| `origin/mission/001-foundation` | Delete as redundant | Founder approval; remove its Pages trigger; confirm `main` deployment works. No archive tag needed for unique commits because there are none. |
| `origin/website/public-launch` | Delete as superseded | Founder approval; preserve its two unique commit IDs in an archive tag/reference; confirm website history and current Pages deployment are retained. |
| `origin/rebuild/peu-evidence-baseline` | Delete only after consolidation | Founder approval; review and integrate/archive valuable code, assets, reports, and all 16 unique commits; verify recovery tags and tests. **Not safe to delete now.** |
| `origin/website/research-founding50` | Delete only after consolidation | Founder approval; review and integrate/archive valuable code, tests, website, reports, and all 8 unique commits; verify recovery tags and tests. **Not safe to delete now.** |
| Local branches | None | Only local `main` exists. |

## 8. Recommended target structure

A clean eventual layout should distinguish executable code, public material, and historical evidence without dropping provenance:

```text
.github/workflows/       CI, tests, and Pages deployment
src/                     Python and C++ implementation by subsystem
include/                  Public C++ interfaces
 tests/                   Python/C++ tests and fixtures (one consistent convention)
docs/                     User, architecture, security, and operations docs
website/                  Deliberately published static site and assets
archive/                  Reviewed historical evidence, reports, and manifests
CMakeLists.txt            Canonical C++ build definition
pyproject.toml            Python project/test/dependency configuration
README.md                 Accurate project status and verified quick start
```

The leading space before `tests/` above is illustrative only; the directory should be a normal root-level `tests/`. If `docs/` remains the Pages artifact, keep non-public historical evidence outside the published artifact path. Build artifacts, runtime data, and secrets should remain excluded from Git.

## Approval boundary

This audit/report does not authorize or perform branch deletion, history rewriting, force-push, default-branch changes, protection changes, or wholesale merges. `main` is the default branch today, but making it the only remote branch is contingent on the preservation, integration, validation, and Founder-approval gates above.
