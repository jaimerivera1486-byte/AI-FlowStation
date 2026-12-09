# KNOWN_LIMITATIONS_AND_NEXT_ACTIONS.md
## Mission TI-001-U — Known Limitations & Next Actions

**Classification**: ULTRA INTELLIGENCE — Limitations & Roadmap
**Date**: 2026-11-30
**Ultra Agent**: ULTRA (Nemotron 3 Ultra)

---

## KNOWN LIMITATIONS

### L-001: NO REAL BACKEND / API
- **Severity**: HIGH
- **Impact**: All data is static/synthetic; no real persistence, no real user accounts, no real transactions
- **Current State**: All data hardcoded in HTML/JS; localStorage only for UI preferences
- **Impact**: Cannot process real registrations, payments, or seat assignments
- **Mitigation**: Explicit disclaimers throughout; "DEMO MODE ONLY" badges; no payment processing
- **Resolution Path**: Implement backend API (Node.js/Go/Python) with PostgreSQL, integrate with PEU Adapter Real for Green Light

### L-002: NO REAL JUDGE SERVER CONNECTION
- **Severity**: HIGH
- **Impact**: PEU Adapter Real connects to `/tmp/sovereign/judge_python.sock` which doesn't exist
- **Current State**: PEUAdapterReal returns `UNAVAILABLE` for all rulings; STUB adapter used
- **Impact**: Green Light requests always fail in demo mode
- **Mitigation**: STUB adapter provides simulated Green Light for demo operations
- **Resolution Path**: Deploy Sovereign_PEU JudgeServer at `/tmp/sovereign/judge_python.sock`

### L-003: NO REAL FC_FLOW CORE INTEGRATION
- **Severity**: HIGH
- **Impact**: FC_FLOW core engine not linked (`FC_FLOW_CORE_AVAILABLE=FALSE` in CMake)
- **Current State**: CrossBolt, Reflex, Censor, BlackSeal, Monitus all STUB implementations in adapter
- **Impact**: No real CrossBolt signing, Reflex halts, Censor enforcement, Monitus witnessing
- **Resolution Path**: Enable `FC_FLOW_CORE_AVAILABLE=TRUE`, link `fc_flow_core` library

### L-004: NO REAL 8CV ENGINE IN DIVISION 5
- **Severity**: HIGH
- **Impact**: AI-FlowStation's `EightCVEngineImpl` is a stub; authoritative 8CV is in Division 1 (Sovereign_PEU)
- **Current State**: `EightCVEngineImpl.start()` returns `true` but does nothing
- **Impact**: No real 8CV tick loop, no token flow, no energy management
- **Resolution Path**: Connect to Division 1 authoritative 8CV engine via adapter

### L-005: DUPLICATE CODENAMES IN CHAPTER REGISTRY
- **Severity**: MEDIUM
- **Impact**: 4 duplicate codenames in Version 1 source data (seats 017, 027, 037, 047)
- **Current State**: Source data in `js/main.js` has duplicates
- **Impact**: Confusing for users; breaks uniqueness guarantee
- **Fix**: Deduplicate before production; assign unique codenames

### L-005: NO REAL PAYMENT PROCESSING
- **Severity**: HIGH
- **Impact**: "Registrar Interés" buttons disabled; no payment processing implemented
- **Current State**: Buttons disabled with "Próximamente" / "Coming soon"
- **Impact**: Cannot accept real founding seat reservations
- **Resolution Path**: Integrate payment provider (Stripe/MercadoPago) with PEU Green Light verification

### L-006: NO REAL USER AUTHENTICATION
- **Severity**: HIGH
- **Impact**: No real operator authentication; `OperatorAuth` is STUB
- **Current State**: `OperatorAuth` STUB accepts any non-empty credentials
- **Impact**: No real operator sessions, no session management, no audit trail
- **Resolution Path**: Deploy `OperatorAuth` with Argon2id hashing, TOTP, session tokens

### L-007: NO REAL MEMORY BANK / MEMORY DEPOT
- **Severity**: MEDIUM
- **Impact**: `MemoryBank` is STUB; no persistent storage for evidence, audit logs
- **Current State**: In-memory only; lost on reload
- **Impact**: No persistent audit trail, no evidence chain
- **Resolution Path**: Deploy `MemoryBank` with SQLite + libsodium encryption

### L-008: NO REAL TRIAGE / MONITUS INTEGRATION
- **Severity**: MEDIUM
- **Impact**: `TriageAdapter` is STUB; no real Monitus proof/execution
- **Current State**: `TriageAdapter` returns simulated witnesses
- **Impact**: No dual-witness verification, no crossover/executor nodes
- **Resolution Path**: Connect to Division 3 (Triage_Monitus) authoritative implementation

### L-009: NO REAL FC_FLOW COMPONENTS
- **Severity**: MEDIUM
- **Impact**: CrossBolt, Reflex, Censor, BlackSeal, Monitus all STUB in adapter
- **Current State**: Adapter returns DENIED/UNAVAILABLE for real operations
- **Impact**: No real CrossBolt signing, Reflex halts, Censor enforcement
- **Resolution Path**: Link to FC_FLOW Division 4 core_engine library

### L-010: NO SERVICE WORKER / OFFLINE SUPPORT
- **Severity**: LOW
- **Impact**: No offline capability, no caching strategy
- **Current State**: Pure static files, no Service Worker
- **Impact**: No offline access, no background sync
- **Resolution Path**: Add Workbox Service Worker with stale-while-revalidate

### L-011: NO INTERNATIONALIZATION (i18n)
- **Severity**: MEDIUM
- **Impact**: English/Spanish only; no framework for additional languages
- **Current State**: Hardcoded Spanish (Version 1) / English (Version 2/3)
- **Impact**: Limits global accessibility
- **Resolution Path**: Add i18n framework (i18next or similar) with JSON locales

### L-012: NO CSP / SECURITY HEADERS
- **Severity**: MEDIUM
- **Impact**: No Content Security Policy, no HSTS, no security headers
- **Current State**: Served via `python3 -m http.server` (no headers)
- **Impact**: Vulnerable to XSS, injection if deployed as-is
- **Resolution Path**: Configure CSP, HSTS, X-Frame-Options in production server (Nginx/Caddy)

### L-012: GOOGLE FONTS CDN SINGLE POINT OF FAILURE
- **Severity**: MEDIUM
- **Impact**: All versions depend on `fonts.googleapis.com` / `fonts.gstatic.com`
- **Current State**: No local font fallbacks beyond system font stack
- **Impact**: Fonts fail if CDN blocked/unavailable
- **Mitigation**: Font fallback stacks defined; consider self-hosting critical fonts

### L-013: NO CONTENT SECURITY POLICY (CSP)
- **Severity**: MEDIUM
- **Impact**: No CSP header; inline styles/scripts would violate CSP
- **Current State**: Inline `<style>` and `<script>` in HTML
- **Impact**: Would need CSP `unsafe-inline` or external files for production
- **Resolution Path**: Move inline CSS/JS to external files; configure CSP

### L-014: NO AUTOMATED TEST SUITE
- **Severity**: MEDIUM
- **Impact**: No Playwright, Cypress, or Jest tests
- **Current State**: Manual testing only
- **Impact**: Regression risk on changes
- **Resolution Path**: Add Playwright E2E tests + axe-core accessibility tests in CI

### L-015: NO CONTENT SECURITY POLICY / SECURITY HEADERS
- **Severity**: MEDIUM
- **Impact**: No CSP, HSTS, X-Frame-Options, Referrer-Policy
- **Current State**: Served via `python3 -m http.server` (no headers)
- **Resolution Path**: Configure in production reverse proxy (Nginx/Caddy)

---

## NEXT ACTIONS — PRIORITIZED ROADMAP

### PHASE 1: CRITICAL INFRASTRUCTURE (Weeks 1-4)
**Goal**: Enable real Green Light authority and 8CV engine

| Task | Owner | Effort | Dependencies |
|------|-------|--------|--------------|
| Deploy Sovereign_PEU JudgeServer at `/tmp/sovereign/judge_python.sock` | DevOps | 1 week | Sovereign_PEU repo |
| Enable `FC_FLOW_CORE_AVAILABLE=TRUE` in CMake | DevOps | 2 days | FC_FLOW- repo |
| Link `fc_flow_core` library in AI-FlowStation CMake | Backend | 3 days | FC_FLOW- core_engine |
| Port Python Judge ruling logic to C++ `LawGic::issue_ruling()` | Backend | 2 weeks | Sovereign_PEU auth_flow |
| Connect AI-FlowStation `EightCVEngineImpl` to Division 1 8CV | Backend | 2 weeks | Division 1 8CV |

### PHASE 2: AUTHENTICATION & AUTHORIZATION (Weeks 3-6)
| Task | Owner | Effort | Dependencies |
|------|-------|--------|--------------|
| Deploy `OperatorAuth` with Argon2id + TOTP | Backend | 2 weeks | — |
| Integrate `OperatorAuth` with `PipelineAuth` | Backend | 1 week | Phase 2.1 |
| Implement real `PEUAdapterReal` token validation | Backend | 2 weeks | Phase 1 complete |
| Replace STUB `PEUAdapter` with real implementation | Backend | 1 week | Phase 1 complete |

### PHASE 3: REAL FC_FLOW INTEGRATION (Weeks 5-8)
| Task | Owner | Effort | Dependencies |
|------|-------|--------|--------------|
| Replace CrossBolt STUB with Division 4 `fc_flow::crypto` | Backend | 1 week | Phase 1 complete |
| Replace Reflex STUB with Division 4 `REACT::REFLEX` | Backend | 1 week | Phase 1 complete |
| Replace Censor STUB with Division 4 `mesh::Censor` | Backend | 1 week | Phase 1 complete |
| Replace BlackSeal STUB with Division 4 `REACT::BlackSeal` | Backend | 1 week | Phase 1 complete |
| Replace Monitus STUB with Division 3 `triage::MonitusProofEngine` | Backend | 1 week | Division 3 ready |

### PHASE 4: PERSISTENCE & AUDIT (Weeks 7-10)
| Task | Owner | Effort | Dependencies |
|------|-------|--------|--------------|
| Deploy `MemoryBank` with SQLite + libsodium | Backend | 2 weeks | — |
| Deploy `OperatorAuth` sessions with Redis/PostgreSQL | Backend | 1 week | Phase 2 |
| Implement audit logging to Memory Bank | Backend | 1 week | Phase 4.1 |
| Implement evidence chain in Memory Bank | Backend | 1 week | Phase 4.1 |

### PHASE 5: PRODUCTION HARDENING (Weeks 9-12)
| Task | Owner | Effort | Dependencies |
|------|-------|--------|--------------|
| Configure Nginx/Caddy with CSP, HSTS, security headers | DevOps | 3 days | — |
| Deploy Service Worker (Workbox) for offline | Frontend | 1 week | — |
| Add Playwright E2E + axe-core in CI | QA | 1 week | — |
| Load testing (k6) | QA | 1 week | — |
| Penetration testing | Security | 1 week | — |
| Documentation & Runbooks | Tech Writer | 1 week | All phases |

### PHASE 6: ECOSYSTEM INTEGRATION (Weeks 11-14)
| Task | Owner | Effort | Dependencies |
|------|-------|--------|--------------|
| Integrate Division 3 (Triage Monitus) proof/execution | Backend | 2 weeks | Phase 3 |
| Integrate Division 4 (FC_FLOW) fuel/energy | Backend | 2 weeks | Phase 3 |
| Connect Division 1 8CV as authoritative engine | Backend | 2 weeks | Phase 1 |
| Deploy Sovereign_PEU Room 0 (Tecuani) | DevOps | 1 week | Division 1 ready |

---

## IMMEDIATE NEXT ACTIONS (This Week)

| # | Action | Owner | Command/Steps |
|---|--------|-------|---------------|
| 1 | Verify reconstructed site preview | ULTRA | `cd reconstructed-tecuani-imperial && python3 -m http.server 8090` |
| 2 | Operator review & approval | Founder | Review `OPERATOR_APPROVAL_PACKAGE.md` |
| 3 | Archive current state as R-014 tag | DevOps | `git tag -a R-014-TECUANI-RECONSTRUCTION -m "R-014 Reconstruction Complete"` |
| 4 | Create Phase 1 task tickets | PM | Create GitHub issues from Phase 1 table |
| 5 | Schedule Phase 1 kickoff | PM | Calendar invite for Monday |
| 3 | Archive current repo state | DevOps | `git bundle create R014-reconstruction.bundle --all` |

---

## DECISION REQUIRED FROM OPERATOR

### DECISION 1: COLOR SCHEME AUTHORITY
- **Option A**: Version 1 (Obsidian/Gold/Magenta/Turquoise) — Founder-originated
- **Option B**: Version 3 (Cyan/Gold) — Distinct, modern, "technology/future"
- **Option C**: Configurable theme toggle (user preference)
- **Recommendation**: Option C with Version 1 as default, Version 3 as "Golden Command" variant

### DECISION 2: CODENAME LANGUAGE
- **Option A**: Nahuatl only (Version 1) — Cultural authenticity
- **Option B**: English only (Version 3) — Global accessibility
- **Option C**: Toggle (user preference, stored in localStorage)
- **Recommendation**: Option C — Preserves heritage + accessibility

### DECISION 3: PRICING MODEL AUTHORITY
- **Option A**: $1,000 flat + bidding (Version 1) — Simple
- **Option B**: Incremental + bidding (Version 3) — Transparent
- **Recommendation**: Option B with Version 1's $1,000 base — Transparency + simplicity

### DECISION 4: TECUANI CHALLENGE SEAT MECHANIC
- **Current**: Sealed, "NOT FOR SALE", challenge mechanic undefined
- **Options**: 
  - A: Keep sealed indefinitely (mythic status)
  - B: Define challenge criteria (technical feat, community vote, founder duel)
  - C: Auction after all 49 seats filled
- **Recommendation**: Option B — Define clear, achievable challenge

---

## REPOSITORY STATE SNAPSHOT

```bash
# Current commit
git log -1 --oneline
# 5ec3e52 R-014 FINAL VERIFICATION: Mission-specific fixes, tests, and documentation

# Branch
git branch --show-current
# website/research-founding50

# Working tree status
git status --short
#  M include/peu/peu_adapter.hpp
#  M src/fc_flow/fc_flow_adapter.cpp
#  M src/peu/peu_adapter.cpp
#  M src/peu/peu_adapter_real.cpp
```

---

## RECOVERY INSTRUCTIONS

If reconstruction needs to be rolled back or re-examined:

```bash
# 1. Restore original docs/index.html (Version 2)
git restore docs/index.html

# 2. Remove reconstructed directory
rm -rf /root/FlowStation-CommandCenter/repos/AI-FlowStation/reconstructed-tecuani-imperial

# 3. Verify original state
git status
# Should show only pre-R014 modifications (peu_adapter files)

# 4. To re-apply reconstruction
git stash  # stash current changes
git apply reconstructed-tecuani-imperial.patch  # if patch file created
```

---

## BACKUP LOCATIONS

| Artifact | Location |
|----------|----------|
| Reconstruction source | `/root/FlowStation-CommandCenter/repos/AI-FlowStation/reconstructed-tecuani-imperial/` |
| Reports | `/root/FlowStation-CommandCenter/repos/AI-FlowStation/reports/` |
| Preservation Archive | `/root/FlowStation-CommandCenter/AI-FlowStation-R014-PRESERVATION-2026-11-29.tar.gz` |
| SHA256 | `2d36f684e119598d36f21a479551acc4aee5a36fb4a98bc0476ad2322bc4ea96` |
| Git Tag | `R-014-TECUANI-RECONSTRUCTION` (to be created) |

---

## FINAL NOTES

The reconstructed Tecuani Imperial website represents the **strongest possible fusion** of three parallel design directions. It preserves:

- ✅ Version 1's soul: Crown Seats, Master Token, Chapter Registry, Economy Cycle, accessibility
- ✅ Version 2's body: Mobile-first responsive, accessibility baseline, governance transparency
- ✅ Version 3's spirit: Cyan/gold identity, bidding transparency, pricing honesty

**What remains undone** is not in the website — it's in the infrastructure beneath it. The website is a faithful reflection of the architecture that *should* exist. The next phase is making the infrastructure real.

**Ultra Agent**: ULTRA (Nemotron 3 Ultra)  
**Mission**: TI-001-U — COMPLETE  
**Status**: ✅ RECONSTRUCTION COMPLETE — AWAITING OPERATOR APPROVAL

---

**Report Complete**: KNOWN_LIMITATIONS_AND_NEXT_ACTIONS.md  
**Classification**: ULTRA INTELLIGENCE  
**Status**: ✅ COMPLETE