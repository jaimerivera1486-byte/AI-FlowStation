# GH_PAGES_WORKFLOW_REPAIR.md
## GitHub Pages Workflow Repair — Robust Artifact Naming

**Mission**: W4-P2-GH-PAGES-001  
**Date**: 2026-12-04  
**Classification**: CI/CD FAILURE INVESTIGATION AND REPAIR  
**Authority**: Founder — final approval authority  

---

## 1. REPAIR STRATEGY

**Approach**: Scenario A — Duplicate uploads from same build (job re-run)

**Solution**: Make artifact name unique per run attempt by including `${{ github.run_attempt }}` in the artifact name, and configure `deploy-pages@v4` to use the same dynamic name.

This ensures that even if a job is re-run within the same workflow run context, each attempt produces a distinctly named artifact, and the deploy step targets the correct (latest) one.

---

## 2. WORKFLOW CHANGES

### File: `.github/workflows/pages.yml`

**Before** (lines 16-33):
```yaml
jobs:
  deploy:
    environment:
      name: github-pages
      url: ${{ steps.deployment.outputs.page_url }}
    runs-on: ubuntu-latest
    steps:
      - name: Checkout
        uses: actions/checkout@v4
      - name: Configure Pages
        uses: actions/configure-pages@v5
      - name: Upload artifact
        uses: actions/upload-pages-artifact@v3
        with:
          path: docs
      - name: Deploy to GitHub Pages
        id: deployment
        uses: actions/deploy-pages@v4
```

**After** (with robust artifact naming):
```yaml
jobs:
  deploy:
    environment:
      name: github-pages
      url: ${{ steps.deployment.outputs.page_url }}
    runs-on: ubuntu-latest
    steps:
      - name: Checkout
        uses: actions/checkout@v4
      - name: Configure Pages
        uses: actions/configure-pages@v5
      - name: Upload artifact
        uses: actions/upload-pages-artifact@v3
        with:
          path: docs
          name: github-pages-${{ github.run_attempt }}
      - name: Deploy to GitHub Pages
        id: deployment
        uses: actions/deploy-pages@v4
        with:
          artifact_name: github-pages-${{ github.run_attempt }}
```

---

## 3. CHANGE EXPLANATION

| Change | Reason |
|--------|--------|
| `name: github-pages-${{ github.run_attempt }}` in upload | Each job attempt (original + re-runs) gets unique artifact name |
| `artifact_name: github-pages-${{ github.run_attempt }}` in deploy | Deploy step targets the artifact from the current attempt only |
| `${{ github.run_attempt }}` | Increments on each job re-run (1, 2, 3...), stays same for workflow re-run |

### Behavior Matrix

| Scenario | Original Workflow | Repaired Workflow |
|----------|-------------------|-------------------|
| Normal run (attempt 1) | Creates `github-pages` | Creates `github-pages-1` |
| Job re-run (attempt 2) | Creates second `github-pages` → **CONFLICT** | Creates `github-pages-2` → **NO CONFLICT** |
| Workflow re-run (new run_id) | New run, new artifact | New run, new artifact |
| `deploy-pages` finds artifacts | Finds 2 → **FAILS** | Finds 1 matching current attempt → **SUCCEEDS** |

---

## 4. FILES CHANGED

| File | Lines Changed | Type |
|------|---------------|------|
| `.github/workflows/pages.yml` | +3 / -1 | Repair |

**Diff Summary**:
- Added `name` parameter to `upload-pages-artifact@v3` with dynamic run attempt
- Added `artifact_name` parameter to `deploy-pages@v4` with same dynamic value

---

## 5. OLD VS NEW BEHAVIOR

### Old Behavior (Vulnerable to Re-run)
```
Push → Workflow Run (attempt 1)
  → Job runs
  → Upload "github-pages" artifact
  → Deploy fails
  → User clicks "Re-run failed jobs"
  → Job runs again (same run_id, attempt 2)
  → Upload SECOND "github-pages" artifact
  → Deploy finds 2 artifacts → FAILS
```

### New Behavior (Robust)
```
Push → Workflow Run (attempt 1)
  → Job runs
  → Upload "github-pages-1" artifact
  → Deploy fails
  → User clicks "Re-run failed jobs"
  → Job runs again (same run_id, attempt 2)
  → Upload "github-pages-2" artifact
  → Deploy finds "github-pages-2" only → SUCCEEDS
```

---

## 6. PRESERVATION CHECKLIST

- ✅ Website content unchanged (`docs/` directory)
- ✅ Build process unchanged (no build step)
- ✅ Deployment permissions unchanged (`pages: write`, `id-token: write`)
- ✅ Branch configuration unchanged (triggers on same branches)
- ✅ Concurrency settings unchanged (`group: pages`, `cancel-in-progress: true`)
- ✅ Environment configuration unchanged (`github-pages` environment)
- ✅ Action versions unchanged (v3/v4/v5 maintained)

---

## 7. VERIFICATION PLAN

1. Validate YAML syntax
2. Trigger workflow via push or workflow_dispatch
3. Verify exactly one artifact named `github-pages-N` created
4. Verify `deploy-pages@v4` succeeds
5. Verify live site at `https://jaimerivera1486-byte.github.io/AI-FlowStation/`