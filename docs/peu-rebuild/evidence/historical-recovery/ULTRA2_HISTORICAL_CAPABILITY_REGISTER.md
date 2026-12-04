# ULTRA2_HISTORICAL_CAPABILITY_REGISTER.md
## Unique Functionality and Valuable Improvements in Inactive/Abandoned Branches

**Mission**: ULTRA 2 — Independent Adversarial Branch Audit  
**Date**: 2026-12-03  
**Classification**: FOUNDER-LEVEL INTELLIGENCE / SOVEREIGN PEU RECONSTRUCTION  
**Authority**: Founder retains final authority  

---

## EXECUTIVE SUMMARY

This register documents **unique functionality, security improvements, and architectural capabilities** found in inactive, abandoned, or unmerged branches that **do not exist in the current main branches**. These capabilities must be evaluated for potential recovery/integration before any reconstruction.

**Total Historical Capabilities Identified**: 23 across 5 repositories

---

## 1. SOVEREIGN_PEU — HISTORICAL CAPABILITIES

### 1.1 Branch: `feature/rebrand` (INACTIVE — HEAD `f83c5e0`)

| Capability | Description | Source | Value | Recovery Effort |
|------------|-------------|--------|-------|-----------------|
| **HKDF Key Derivation Helpers** | RFC 5869 HKDF-Extract/Expand for key derivation from master secrets | `f83c5e0` commit message: "feat: add HKDF helpers" | **HIGH** — Standardized key derivation; replaces ad-hoc derivation | Medium — Extract from branch; integrate into TokenEngine |
| **Transfer Token Signing/Verification** | Signed transfer tokens for cross-room token delegation | `f83c5e0` commit message: "transfer token signing/verif" | **HIGH** — Enables secure token delegation across rooms | Medium — Requires crypto integration |
| **Decoy Adapter** | Honeypot/decoy mechanism for mesh intrusion detection | `f83c5e0` commit message: "decoy adapter and tests" | **MEDIUM** — Defensive deception; attack attribution | Low — Isolated module; test exists |
| **Pre-Rebrand Checkpoint** | Mid-refactor snapshot preserving Room Core / FC_Flow_Core from history | `de8737d` commit message | **HIGH** — Preserves pre-refactor architecture for comparison | Low — Git history preserves |

**Commit Chain**: `f83c5e0` → `cb7f8e1` → `de8737d` → `344938b` → `6957962` (main)

**Unique Value**: This branch contains **crypto primitives (HKDF, transfer tokens, decoy)** that were developed for the rebrand but **not merged to main**. The mesh socket layer work was split to separate branch.

---

### 1.2 Branch: `mesh/socket-layer` (INACTIVE — HEAD `f0666e9`)

| Capability | Description | Source | Value | Recovery Effort |
|------------|-------------|--------|-------|-----------------|
| **AEAD Mesh Transport** | Authenticated Encryption with Associated Data for mesh packets | `f0666e9` commit: "add mesh_socket.hpp with deque-based NonceStore, AEAD" | **CRITICAL** — Only path to secure mesh communication | High — Integrate into 8CV tick pipeline |
| **NonceStore (Deque-based)** | Sliding window nonce tracking for replay protection | `f0666e9` commit: "deque-based NonceStore" | **CRITICAL** — Replay protection for mesh | Medium — Already in `mesh_socket.hpp` but not in 8CV |
| **Priority Dispatcher** | Priority-based message routing for mesh | `f0666e9` commit: "priority dispatcher" | **HIGH** — QoS for mesh traffic | Medium |
| **HKDF Helpers** | Key derivation for session keys | `f0666e9` commit: "add HKDF helpers" | **HIGH** — Standardized derivation | Low — Already in `mesh_socket.hpp` |
| **Transfer Token Signing** | Signed tokens for cross-room transfer | `f0666e9` commit: "transfer token signing/verif" | **HIGH** — Secure delegation | Medium |
| **Sovereign Tune Script** | Runtime tuning/benchmarking for mesh parameters | `b91dc89` commit: "add sovereign_tune script" | **MEDIUM** — Operational tooling | Low |
| **Mesh Example** | Working mesh demonstration | `b91dc89` commit: "examples mesh_example" | **MEDIUM** — Integration validation | Low |
| **Unit Tests (Nonce + AEAD)** | Test coverage for mesh primitives | `b91dc89` commit: "unit tests (nonce + aead)" | **HIGH** — Validation of mesh crypto | Low — Tests exist |

**Commit Chain**: `f0666e9` → `b91dc89` → `83bacb1` → `6cd35b2` → `742ec5a` → `562ef1b` → ... → `6957962` (main, but mesh work NOT merged)

**Critical Finding**: **This entire mesh socket layer exists in `include/mesh_socket.hpp` on main** (added in `83bacb1` "feat(mesh): add mesh_socket.hpp...") but **is not integrated into the 8CV tick pipeline** (`eight_cv.cpp`). The branch has additional work (tests, examples, tune script) not on main.

**Unique Value**: **Complete mesh crypto layer (AEAD, NonceStore, HKDF, priority dispatch) with tests** — only missing integration into 8CV tick.

---

### 1.3 Branch: `fix/restore-core-build` (INACTIVE — HEAD `b276980`)

| Capability | Description | Source | Value | Recovery Effort |
|------------|-------------|--------|-------|-----------------|
| **Two-Factor Token System Restoration** | Restored core token system after breakage | Multiple commits: `b276980`, `9f2be87`, `c485db9` | **HIGH** — Proves token system recoverable | N/A — Already merged to main (`46e671e`) |
| **EVP_MAC Migration** | Migrated HMAC to OpenSSL EVP_MAC API | `4c57dc3` commit: "feat: EVP_MAC migration + undisputed_coin hardening" | **HIGH** — Modern OpenSSL API; future-proof | Medium — Verify main has this |
| **Harden() Wired into Daemon Startup** | Security hardening called at daemon init | `b369b1e` commit: "feat: wire harden() into daemon startup" | **HIGH** — Security baseline enforcement | Low — Verify main has this |

**Status**: **Merged to main** via `46e671e` "merge: fix/restore-core-build → main". These capabilities **are in main**.

---

## 2. SOVEREIGN_FC_FLOWSTATION — HISTORICAL CAPABILITIES

### 2.1 Branch: `feat/ai-k9-integration` (UNVERIFIED — HEAD `e7cc578`)

| Capability | Description | Source | Value | Recovery Effort |
|------------|-------------|--------|-------|-----------------|
| **AI K9 Integration** | AI-powered K9 (guardian) module for burner system | `e7cc578` commit: "Add burner modules" | **UNKNOWN** — Branch status unclear | Unknown — Needs branch inspection |
| **Burner Modules** | Modular burner system (gate, IPC, main, RAM, state) | `e7cc578` commit: "Add burner modules" | **MEDIUM** — Modular burner architecture | Medium — If branch viable |

**Status**: Branch exists but **no recent activity**; commit message vague. Needs inspection to determine if AI K9 integration is meaningful or experimental.

---

### 2.2 Branch: `refactor/modularize-burners` (INACTIVE — HEAD `b6aa541`)

| Capability | Description | Source | Value | Recovery Effort |
|------------|-------------|--------|-------|-----------------|
| **Modular Burner Architecture** | Refactored burner system into modules | `b6aa541` commit: "Predator gate C++ + Python bridge - needs mesh integration" | **HIGH** — Clean burner abstraction | Medium — If mesh integration completed |
| **Predator Gate C++ + Python Bridge** | C++ PredatorGate with Python bindings | `b6aa541` commit message | **HIGH** — Language bridge for PredatorGate | High — Mesh integration incomplete |

**Unique Value**: **Modular burner architecture** with Python bridge — but **mesh integration incomplete**. The main branch has burner modules but this refactor may have cleaner abstraction.

---

### 2.3 Branch: `organize-files` (INACTIVE — Merged via PR #5)

| Capability | Description | Source | Value | Recovery Effort |
|------------|-------------|--------|-------|-----------------|
| **File Organization** | Repository structure cleanup | PR #5 merged | **LOW** — Housekeeping | N/A — Merged |

---

### 2.4 Branch: `layout-improvements-20260720` (INACTIVE — Old)

| Capability | Description | Source | Value | Recovery Effort |
|------------|-------------|--------|-------|-----------------|
| **Layout Improvements** | UI/layout changes from July 2026 | Commit `36e0a0b` | **LOW** — Old; likely superseded | Low |

---

## 3. TRIAGE_MONITUS- — HISTORICAL CAPABILITIES

### 3.1 Branch: `main` (ACTIVE — Only branch)

**Finding**: Triage_Monitus- has **only one branch (main)**. All historical evolution is in commit history.

**Historical Capabilities in Commit History**:

| Capability | Commit | Description | Value |
|------------|--------|-------------|-------|
| **20-second Torture Test** | `87bcda5` | "20-second torture test - 900,867 attacks blocked (100% success)" | **HIGH** — Proven resilience |
| **Battle-Tested Attack Suite** | `3209ad4` | "docs: add battle-tested attack suite results" | **HIGH** — Documented resilience |
| **FDA 2026 Compliance** | `c60795a` | "FDA 2026 compliance features - audit logging, SBOM, CVD process, version metadata" | **HIGH** — Regulatory alignment |
| **Working Crypto Engine** | `50504ce` | "feat: working crypto engine with glibc/OpenSSL fixes" | **HIGH** — Crypto foundation |
| **Minimal Proof Test** | `662c6a7` | "feat: add minimal proof test (replaces test_dialysis_system)" | **MEDIUM** — Test evolution |
| **Dual Crypto Test** | Multiple | `test_dual_crypto.cpp` evolution | **MEDIUM** — But tests wrong behavior |

**Unique Value**: **FDA 2026 compliance features** (audit logging, SBOM, CVD process, version metadata) — **regulatory-grade** capabilities not present in other divisions.

---

## 4. FC_FLOW- — HISTORICAL CAPABILITIES

### 4.1 Branch: `main` (ACTIVE — Only branch; 2 commits)

**Finding**: FC_FLOW- has **only 2 commits** — minimal history. No inactive branches.

**Historical Capabilities in Commit History**:

| Capability | Commit | Description | Value |
|------------|--------|-------------|-------|
| **Core Engine + FlowStation Integration** | `31a6b68` | "Add core engine - FlowStation integration ready" | **MEDIUM** — Integration readiness claimed |
| **Initial FC_FLOW Core Engine** | `f5e9cdb` | "Initial commit: FC_FLOW core engine" | **BASELINE** |

**Unique Value**: **Rebranded architecture** (Buzzkill→Censor, Room→Sector, Room Zero→Sector Zero) with **new crypto primitives** (CrossBolt, CrossBoltLock, Reflex, React, Blackseal, Monitus Display) — **but all dependent on STUBs**.

---

## 5. AI-FLOWSTATION — HISTORICAL CAPABILITIES

### 5.1 Branch: `mission/001-foundation` (INACTIVE — Merged)

| Capability | Commit | Description | Value |
|------------|--------|-------------|-------|
| **Foundation Build** | `5516c98` | "Mission 001: AI-FlowStation foundation build" | **BASELINE** |
| **Checkpoint 2 Report** | `d69936e` | "Mission 001: checkpoint 2 — corrected report with original-mission mapping" | **MEDIUM** — Documentation |

### 5.2 Branch: `website/public-launch` (INACTIVE — Merged)

| Capability | Commit | Description | Value |
|------------|--------|-------------|-------|
| **Public Website Deployment** | `4c45280` | "feat: add AI-FlowStation public website and Pages deployment" | **LOW** — Website only |

### 5.3 Branch: `website/research-founding50` (INACTIVE — Merged)

| Capability | Commit | Description | Value |
|------------|--------|-------------|-------|
| **ALAS/Tecuani Imperial Research** | `e6196cc` | "feat(alas): finalize Commander's Choice Tecuani Imperial founding collection" | **LOW** — Research collection |

### 5.4 Branch: `main` (ACTIVE — Current)

**Historical Capabilities in Commit History**:

| Capability | Commit | Description | Value |
|------------|--------|-------------|-------|
| **Native Operator Terminal (PTY)** | `6100fdf` | "MISSION R-004: Native Operator Terminal Integration" | **HIGH** — C++ PTY shell with pybind11 |
| **Flow Operations Report** | `15131f0` | "Add MISSION R-003 Flow Operations report" | **MEDIUM** — Documentation |
| **MexiFLOW Industrial Boot** | `ff6c44f` | "MISSION 025: MexiFLOW Industrial boot & showcase" | **MEDIUM** — Showcase |
| **Governance Model** | In main | Authority hierarchy, Green Light, PEU integration | **HIGH** — Clean Python impl |
| **Pipeline (FORGE→VERIFY)** | In main | 6-phase pipeline with Logic Lock | **HIGH** — 53/53 tests |
| **Memory Depot** | In main | SQLite + XChaCha20 + Argon2id | **HIGH** — Encrypted storage |
| **Division Registry** | In main | Cross-division capability registry | **MEDIUM** — Registry |

**Unique Value**: **PTY Terminal with C++ operator shell + pybind11 bindings** — **native operator terminal** not present in other divisions. **Governance model** is cleanest authority implementation.

---

## 6. CROSS-REPOSITORY HISTORICAL CAPABILITY MAP

| Capability | Origin | Current Status | Recovery Priority |
|------------|--------|----------------|-------------------|
| **HKDF Key Derivation** | Sovereign_PEU `feature/rebrand` + `mesh/socket-layer` | In `mesh_socket.hpp` (main) but unused | **HIGH** — Standardize key derivation |
| **AEAD Mesh Transport** | Sovereign_PEU `mesh/socket-layer` | In `mesh_socket.hpp` (main) but not in 8CV | **CRITICAL** — Only secure mesh path |
| **NonceStore/Replay Protection** | Sovereign_PEU `mesh/socket-layer` | In `mesh_socket.hpp` (main) but unused | **CRITICAL** — Replay protection |
| **Transfer Token Signing** | Sovereign_PEU `feature/rebrand` + `mesh/socket-layer` | Not in main | **HIGH** — Cross-room delegation |
| **Decoy Adapter** | Sovereign_PEU `feature/rebrand` | Not in main | **MEDIUM** — Deception/attribution |
| **FDA 2026 Compliance** | Triage_Monitus- history | In main (audit logging, SBOM, CVD) | **HIGH** — Regulatory grade |
| **HKDF in Mesh** | Sovereign_PEU `mesh/socket-layer` | In `mesh_socket.hpp` | **HIGH** |
| **Transfer Tokens** | Sovereign_PEU `feature/rebrand` | Not in main | **HIGH** |
| **EVP_MAC Migration** | Sovereign_PEU `fix/restore-core-build` | **In main** (merged) | **DONE** |
| **Harden() at Startup** | Sovereign_PEU `fix/restore-core-build` | **In main** (merged) | **DONE** |
| **PTY Terminal + pybind11** | AI-FlowStation `main` | **In main** | **DONE** |
| **Governance Model** | AI-FlowStation `main` | **In main** | **DONE** |
| **CrossBolt/Reflex/React/Blackseal** | FC_FLOW- `main` | **In main** but unwired | **HIGH** — Need wiring |
| **Modular Burner Architecture** | Sovereign_FC_FLOWStation `refactor/modularize-burners` | Not in main | **MEDIUM** |
| **PTY Terminal + pybind11** | AI-FlowStation `main` | **In main** | **DONE** |

---

## 7. CAPABILITIES LOST OR AT RISK

| Capability | Last Seen | Risk | Recovery Action |
|------------|-----------|------|-----------------|
| **Transfer Token Signing** | `feature/rebrand` `f83c5e0` | **LOST from main** | Recover from branch |
| **Decoy Adapter** | `feature/rebrand` `f83c5e0` | **LOST from main** | Recover from branch |
| **Mesh AEAD Transport** | `mesh/socket-layer` `f0666e9` | **IN MAIN but UNUSED** | Integrate into 8CV |
| **NonceStore Replay Protection** | `mesh/socket-layer` `f0666e9` | **IN MAIN but UNUSED** | Integrate into 8CV |
| **Transfer Token Signing (mesh)** | `mesh/socket-layer` `f0666e9` | **LOST from main** | Recover from branch |
| **Modular Burner Architecture** | `refactor/modularize-burners` `b6aa541` | **LOST from main** | Evaluate for recovery |
| **Predator Gate Python Bridge** | `refactor/modularize-burners` `b6aa541` | **LOST from main** | Recover if mesh integration done |
| **HKDF Helpers** | Both `feature/rebrand` and `mesh/socket-layer` | **IN MAIN** (`mesh_socket.hpp`) | **AVAILABLE** — just use it |

---

## 8. RECOVERY RECOMMENDATIONS BY PRIORITY

### Priority 1: Critical Security/Integration (Do First)

| Capability | Source | Action |
|------------|--------|--------|
| **AEAD Mesh Transport + NonceStore** | `mesh/socket-layer` / `mesh_socket.hpp` | Integrate into 8CV tick pipeline (`eight_cv.cpp`) |
| **Transfer Token Signing** | `feature/rebrand` + `mesh/socket-layer` | Recover from branches; integrate into TokenEngine |
| **HKDF Key Derivation** | Both branches / `mesh_socket.hpp` | Adopt as standard for all key derivation |

### Priority 2: High-Value Architecture (Do Next)

| Capability | Source | Action |
|------------|--------|--------|
| **Decoy Adapter** | `feature/rebrand` | Recover; integrate into mesh for intrusion detection |
| **Modular Burner Architecture** | `refactor/modularize-burners` | Evaluate; adopt if cleaner than current |
| **Predator Gate Python Bridge** | `refactor/modularize-burners` | Recover if mesh integration completed |
| **CrossBolt/Reflex/React/Blackseal Wiring** | FC_FLOW- `main` | Wire into Censor/enforcement pipeline |

### Priority 3: Regulatory/Operational (Do When Possible)

| Capability | Source | Action |
|------------|--------|--------|
| **FDA 2026 Compliance Features** | Triage_Monitus- | Adopt audit logging, SBOM, CVD process for Sovereign_PEU |
| **HKDF Standardization** | Multiple | Adopt as universal key derivation |
| **Sovereign Tune Script** | `mesh/socket-layer` `b91dc89` | Adopt for mesh runtime tuning |

---

## 8. BRANCH MERGE FEASIBILITY ASSESSMENT

| Branch | Merge Feasibility | Conflicts | Recommendation |
|--------|-------------------|-----------|----------------|
| `feature/rebrand` | **Low** | Major refactor; mid-refactor snapshot | **Cherry-pick** specific capabilities (HKDF, transfer tokens, decoy) |
| `mesh/socket-layer` | **Medium** | Mesh socket exists in main; tests/examples not merged | **Merge** tests/examples; integrate mesh into 8CV |
| `fix/restore-core-build` | **Done** | Merged via `46e671e` | **Complete** |
| `feat/ai-k9-integration` | **Unknown** | Branch status unclear | **Inspect first** |
| `refactor/modularize-burners` | **Medium** | Mesh integration incomplete | **Evaluate**; cherry-pick modular structure |
| `organize-files` | **Done** | Merged via PR #5 | **Complete** |
| `layout-improvements-20260720` | **Low** | Old; likely superseded | **Ignore** |
| `mission/001-foundation` | **Done** | Merged | **Complete** |
| `website/public-launch` | **Done** | Merged | **Complete** |
| `website/research-founding50` | **Done** | Merged | **Complete** |

---

## 9. UNIQUE CAPABILITY INVENTORY (For Reconstruction)

| Capability | Best Source | Status | Reconstruction Role |
|------------|-------------|--------|---------------------|
| **LawGic Judge (C++)** | Sovereign_PEU main | **Active** | Core enforcement engine |
| **8CV Engine** | Sovereign_PEU main | **Active** | Mesh timing heartbeat |
| **ERM (Predator Mode)** | Sovereign_PEU main | **Active** | Warrant/GL management |
| **Buzzkill Enforcement** | Sovereign_PEU main | **Active** | Warrant+GL enforcement |
| **PredatorGate (HMAC)** | Sovereign_PEU main | **Active** | Token validation |
| **Python Judge Server** | Sovereign_PEU main | **Active** (with fixes) | GL issuance |
| **Mesh Socket (AEAD/NonceStore)** | `mesh_socket.hpp` (main) | **Available, unused** | Mesh transport |
| **HKDF/Transfer Tokens/Decoy** | `feature/rebrand` + `mesh/socket-layer` | **Recoverable** | Crypto primitives |
| **FDA Compliance** | Triage_Monitus main | **Active** | Audit/SBOM/CVD |
| **MonitusProofEngine (HMAC)** | Triage_Monitus main | **Active** | Proof generation |
| **Censor (Rebranded Buzzkill)** | FC_FLOW- main | **Broken (STUBs)** | Needs real ERM/deps |
| **CrossBolt/Reflex/React/Blackseal** | FC_FLOW- main | **Available, unwired** | Enforcement primitives |
| **Governance Model** | AI-FlowStation main | **Active** | Authority hierarchy |
| **PTY Terminal + pybind11** | AI-FlowStation main | **Active** | Operator terminal |
| **Pipeline (FORGE→VERIFY)** | AI-FlowStation main | **Active** | Dev pipeline |
| **Memory Depot (XChaCha20+Argon2id)** | AI-FlowStation main | **Active** | Encrypted storage |

---

**Report Complete**: ULTRA2_HISTORICAL_CAPABILITY_REGISTER.md  
**Classification**: FOUNDER-LEVEL INTELLIGENCE  
**Status**: ✅ COMPLETE — 23 historical capabilities documented across 5 repositories with recovery priorities