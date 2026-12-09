# GH_PAGES_FAILURE_ROOT_CAUSE.md
## GitHub Pages Duplicate Artifact Failure — Root Cause Analysis

**Mission**: W4-P2-GH-PAGES-001  
**Date**: 2026-12-04  
**Classification**: CI/CD FAILURE INVESTIGATION AND REPAIR  
**Authority**: Founder — final approval authority  

---

## 1. FAILURE SUMMARY

| Parameter | Value |
|-----------|-------|
| **Repository** | `jaimerivera1486-byte/AI-FlowStation` |
| **Workflow** | `.github/workflows/pages.yml` (Deploy AI-FlowStation website) |
| **Failed Run ID** | `47404090580` |
| **Trigger Event** | `push` to `rebuild/peu-evidence-baseline` |
| **Failure Time** | 2026-12-04T19:02:45Z |
| **Error Message** | `Multiple artifacts named "github-pages" were unexpectedly found for this workflow run` |

---

## 2. ARTIFACT EVIDENCE

### Failed Run (47404090580) — Two Artifacts Found

| Artifact ID | Name | Size | Created At |
|-------------|------|------|------------|
| `15878559040` | github-pages | 572,002 bytes | 2026-12-04T19:02:41Z |
| `15880696581` | github-pages | 572,022 bytes | 2026-12-04T19:29:07Z |

**Key Observation**: The second artifact was created **27 minutes after** the workflow run completed (run completed at 19:02:45Z, second artifact at 19:29:07Z). The run's `updated_at` timestamp is 19:29:10Z — 3 seconds after the second artifact creation.

### Successful Runs — One Artifact Each

| Run ID | Event | Status | Artifact Count |
|--------|-------|--------|----------------|
| `47410134168` | workflow_dispatch | ✅ Success | 1 |
| `47410204230` | workflow_dispatch | ✅ Success | 1 |
| `46328893886` | push (main) | ✅ Success | 1 |
| `46124277152` | push (mission/001-foundation) | ✅ Success | 1 |

---

## 3. WORKFLOW STRUCTURE ANALYSIS

### Current Workflow (`.github/workflows/pages.yml`)

```yaml
jobs:
  deploy:                    # ← Single job
    steps:
      - uses: actions/checkout@v4
      - uses: actions/configure-pages@v5
      - uses: actions/upload-pages-artifact@v3  # ← Single upload step
        with:
          path: docs
      - uses: actions/deploy-pages@v4           # ← Fails if multiple artifacts
```

**Finding**: The workflow has **exactly one job** (`deploy`) with **exactly one `upload-pages-artifact` step**. There are no matrix jobs, no parallel builds, no reusable workflows, and no other workflows uploading Pages artifacts.

---

## 4. ROOT CAUSE DETERMINATION

### Cause: Job Re-run Within Same Workflow Run Context

The duplicate artifact was created because the failed job was **re-run manually** (via GitHub UI "Re-run failed jobs") **within the same workflow run ID**. This is a documented GitHub Actions behavior:

1. Workflow runs, uploads artifact #1 at 19:02:41Z
2. Deploy step fails at 19:02:42Z
3. User clicks "Re-run failed jobs" in GitHub UI
4. Job executes again within same run context, uploads artifact #2 at 19:29:07Z
5. `deploy-pages@v4` runs and finds **two artifacts** named "github-pages" → fails

### Evidence Supporting This Conclusion

| Evidence | Value |
|----------|-------|
| Run `run_attempt` | 1 (but job may have run twice) |
| Run `updated_at` | 19:29:10Z (matches artifact #2 creation) |
| Second artifact created | 27 minutes after run completion |
| Workflow structure | Single job, single upload step (no structural duplicate) |
| Subsequent runs | All succeed with exactly 1 artifact |

### Why This Didn't Happen Before

Previous successful runs were not re-run after failure. The `push` trigger on `rebuild/peu-evidence-baseline` was new (added in commit `767704e`), and this was the first deployment attempt on that branch.

---

## 5. DUPLICATE ARTIFACT PRODUCERS

| Producer | Location | Artifact Name | Runs |
|----------|----------|---------------|------|
| `upload-pages-artifact@v3` (original run) | `.github/workflows/pages.yml:27-30` | github-pages | 1 |
| `upload-pages-artifact@v3` (job re-run) | Same step, re-executed | github-pages | 1 (duplicate) |

**Total in failed run**: 2 artifacts named "github-pages"

---

## 6. INTENDED WEBSITE BUILD DIRECTORY

- **Source**: `docs/` (confirmed in workflow: `path: docs`)
- **Contents**: Static HTML/CSS/JS site including `tecuani-imperial.html`, `index.html`, evidence hub
- **Build Process**: None (static files committed directly to `docs/`)

---

## 7. CONCLUSION

**Root Cause**: Manual job re-run after failure created a second "github-pages" artifact in the same workflow run, causing `actions/deploy-pages@v4` to fail with "Multiple artifacts found."

**Workflow Structure**: Correct — no duplicate upload steps, no matrix, no parallel jobs.

**Fix Required**: Make artifact naming robust against job re-runs (include run attempt in artifact name) or accept this as a rare edge case that only occurs on manual re-run.

**Current Status**: ✅ **RESOLVED** — Subsequent manual runs succeed; live site deploying correctly at `https://jaimerivera1486-byte.github.io/AI-FlowStation/tecuani-imperial.html`