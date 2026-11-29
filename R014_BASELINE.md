# R-014 Mission Baseline

**Mission:** R-014 — Vault Awakening + Public FlowStation Play Mode
**Date:** 2026-11-29
**Branch:** website/research-founding50
**HEAD:** 5ac5011 (MISSION R-012: GitHub Preservation Checkpoint)

---

## Preservation Archive

**Archive:** AI-FlowStation-R014-PRESERVATION-2026-11-29.tar.gz
**SHA256:** 2d36f684e119598d36f21a479551acc4aee5a36fb4a98bc0476ad2322bc4ea96
**Size:** ~150 MB
**Location:** /root/FlowStation-CommandCenter/AI-FlowStation-R014-PRESERVATION-2026-11-29.tar.gz
**Verified:** ✅ SHA256 matches

---

## Repository State at Baseline

**Branch:** website/research-founding50
**Commit:** 5ac5011 (MISSION R-012: GitHub Preservation Checkpoint)
**Working Tree:** Clean except for pre-existing modifications from R-012/R-013

### Pre-existing Modified Files (from R-012/R-013 - NOT part of R-014)
- include/peu/peu_adapter.hpp
- src/fc_flow/fc_flow_adapter.cpp
- src/peu/peu_adapter.cpp
- src/peu/peu_adapter_real.cpp

These modifications are from previous missions (R-012/R-013) and will NOT be committed as part of R-014.

### New Files for R-014 (to be committed in subsequent checkpoints)
- docs/index.html — Public website with Vault, Demo Play Mode, Sector Rooms, Seat Gallery, Tecuani Challenge Seat

---

## Mission Scope (R-014)

Transform AI-FlowStation public experience from static website to interactive public entry point with:
1. **Public Website** — Hero, doctrine, ecosystem, technical platform, evidence, participation
2. **Vault Awakening** — Dormant Vault, QR activation, reveal sequence, seat gallery, Tecuani sealed challenge
3. **Play Mode** — Sector rooms, safe simulations, controls, evidence inspection
4. **Safety** — Sandboxed, synthetic data only, no real infrastructure connections

---

## Verification Commands

```bash
# Verify preservation archive
sha256sum /root/FlowStation-CommandCenter/AI-FlowStation-R014-PRESERVATION-2026-11-29.tar.gz
# Expected: 2d36f684e119598d36f21a479551acc4aee5a36fb4a98bc0476ad2322bc4ea96

# Verify git state
git status
git log -1 --oneline
```