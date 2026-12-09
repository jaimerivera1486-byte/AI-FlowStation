# W3_BRANCH_PRESERVATION_DECISION_REGISTER.md
## Branch Preservation Decision Register — Window 3 Archaeology

**Mission**: W3-REVIEW-001 — Independent Architecture Reconciliation & Force Secure Design Gate
**Document ID**: W3-BPDR-001
**Classification**: Founder-Authorized Documentation Correction
**Authority**: Founder — Sole Final Architectural Decision-Maker
**Date**: 2026-12-04
**Status**: COMPLETE — Evidence-Based Preservation Decision
**Classification**: FOUNDER EYES ONLY

---

## 1. REGISTER PURPOSE

Document the contents, ancestry, unique capabilities, and risks of four branches previously recommended for archival. **Withdraw all archival recommendations** until complete branch archaeology is finished. Preserve all branches as historical evidence.

---

## 2. PRESERVATION POLICY

| Principle | Rule |
|-----------|------|
| **No Deletion** | No branch, tag, commit, or history shall be deleted or rewritten |
| **No Archival** | No branch shall be moved to archival state without Founder explicit authorization after complete archaeology |
| **Full Documentation** | Every branch must have contents, ancestry, unique capabilities, and risks documented |
| **Read-Only Access** | Branches remain accessible for inspection; no modifications permitted |
| **Evidence Preservation** | All historical implementations preserved for future architecture decisions |

---

## 3. BRANCH 1: SOVEREIGN_PEU — `feature/rebrand`

### 3.1 Branch Metadata

| Attribute | Value |
|-----------|-------|
| **Repository** | Sovereign_PEU |
| **Branch Name** | `feature/rebrand` |
| **Parent Commit** | `main` @ `6957962b7e82c45265887d96bf81397a0bc8be36` |
| **Branch Commit** | Requires checkout to determine exact SHA |
| **Divergence** | Significant — architectural rebranding |
| **Status** | **PRESERVE — DO NOT ARCHIVE** |

### 3.2 Contents Summary (From Evidence)

| Change | Original (main) | Rebranded (feature/rebrand) | Impact |
|--------|-----------------|----------------------------|--------|
| **LawGic (Room 2)** | 1,060 lines full implementation | **58-line EvoFuse stub** | **DELETES 1,002 lines** — core Judge authority removed |
| **Room Nomenclature** | Rooms 0-5 | Sectors 0-6 (S0-S6) | Complete rebrand |
| **Component Names** | LawGic, Judge, Buzzkill, ERM, PredatorGate | EvoFuse, Sector Authority, new names | All renamed |
| **Green Light** | LawGic-issued | Sector Authority-issued | Authority shifted |
| **Warrant System** | LawGic warrants | Sector warrants | Authority shifted |
| **8CV Engine** | 6-room mesh | Sector mesh | Topology changed |

### 3.3 Unique Capabilities / Evidence

| Capability | Status | Notes |
|------------|--------|-------|
| **EvoFuse Architecture** | Stub only | 58 lines — not functional replacement |
| **Sector 0-6 Model** | Structural only | No implementation behind new names |
| **Renamed Interfaces** | Partial | Some adapters renamed but not implemented |
| **Historical Intent** | Evidence | Shows architectural direction considered |

### 3.4 Risks

| Risk | Severity | Mitigation |
|------|----------|------------|
| **Accidental merge deletes LawGic** | CRITICAL | Branch protection, no merge without Founder approval |
| **Misleading as "newer" architecture** | HIGH | Clear documentation: stub only, not functional |
| **Loss of original LawGic if main corrupted** | MEDIUM | Main preserves LawGic; this branch does not |

### 3.5 Archaeology Required

- [ ] Exact commit SHA and ancestry
- [ ] Complete diff vs main
- [ ] All renamed files mapping
- [ ] Any functional code behind stubs
- [ ] Author intent documentation
- [ ] Whether any capabilities worth salvaging

---

## 4. BRANCH 2: SOVEREIGN_PEU — `mesh/socket-layer`

### 4.1 Branch Metadata

| Attribute | Value |
|-----------|-------|
| **Repository** | Sovereign_PEU |
| **Branch Name** | `mesh/socket-layer` |
| **Parent Commit** | `main` @ `6957962b7e82c45265887d96bf81397a0bc8be36` |
| **Branch Commit** | Requires checkout to determine exact SHA |
| **Divergence** | Communication layer rewrite |
| **Status** | **PRESERVE — DO NOT ARCHIVE** |

### 4.2 Contents Summary (From Evidence)

| Change | Original (main) | Mesh/Socket-Layer | Impact |
|--------|-----------------|-------------------|--------|
| **UnixRelay** | POSIX AF_UNIX SOCK_STREAM | Rewritten socket layer | Communication protocol changed |
| **Message Types** | 9 types (WARRANT, GL, ALARM, etc.) | Modified/extended | Protocol compatibility broken |
| **Socket Paths** | `/var/run/sovereign/room<N>.sock` | New paths/namespace | Deployment changes |
| **Daemon Build** | ✅ Compiles | ❌ **Breaks daemon build** | Build system incompatible |
| **Room Communication** | Functional | Unknown | May improve or degrade |

### 4.3 Unique Capabilities / Evidence

| Capability | Status | Notes |
|------------|--------|-------|
| **New Socket Implementation** | Incomplete | Build broken — cannot verify |
| **Mesh Layer Changes** | Structural | May contain valuable socket improvements |
| **Protocol Evolution** | Evidence | Shows communication layer experimentation |

### 4.4 Risks

| Risk | Severity | Mitigation |
|------|----------|------------|
| **Build breakage** | HIGH | Document as experimental, non-functional |
| **Protocol incompatibility** | MEDIUM | Cannot interoperate with main |
| **Potential socket improvements lost** | MEDIUM | Preserve for archaeology |

### 4.5 Archaeology Required

- [ ] Exact commit SHA and ancestry
- [ ] Complete diff vs main (focus on comms/)
- [ ] Build failure root cause analysis
- [ ] Whether socket improvements salvageable
- [ ] Author intent and design documents

---

## 5. BRANCH 3: SOVEREIGN_FC_FLOWSTATION — `organize-files`

### 5.1 Branch Metadata

| Attribute | Value |
|-----------|-------|
| **Repository** | Sovereign_FC_FLOWStation |
| **Branch Name** | `organize-files` |
| **Parent Commit** | `main` (requires checkout) |
| **Branch Commit** | Requires checkout to determine exact SHA |
| **Divergence** | File reorganization — **deletes core connectors** |
| **Status** | **PRESERVE — DO NOT ARCHIVE** |

### 5.2 Contents Summary (From Evidence)

| Change | Original (main) | Organize-Files | Impact |
|--------|-----------------|----------------|--------|
| **Core Connectors** | Present in main | **DELETED** | All cross-division connectors removed |
| **File Structure** | Original layout | Reorganized | Build system changes |
| **CMakeLists** | Functional | Modified | May break builds |
| **Component Sources** | Present | Moved/deleted | Functionality displaced |

### 5.3 Unique Capabilities / Evidence

| Capability | Status | Notes |
|------------|--------|-------|
| **File Organization** | Structural | May improve maintainability |
| **Deleted Connectors** | Evidence | Shows what was considered removable |
| **Build System Changes** | Partial | May contain CMake improvements |

### 5.4 Risks

| Risk | Severity | Mitigation |
|------|----------|------------|
| **Connector deletion** | CRITICAL | Documents what NOT to delete |
| **Build breakage** | HIGH | Verify build status |
| **Loss of connector implementations** | HIGH | Main preserves connectors |

### 5.5 Archaeology Required

- [ ] Exact commit SHA and ancestry
- [ ] Complete list of deleted files
- [ ] Whether any reorganization improvements salvageable
- [ ] Build status verification
- [ ] Connector deletion rationale

---

## 6. BRANCH 4: SOVEREIGN_FC_FLOWSTATION — `refactor/modularize-burners`

### 6.1 Branch Metadata

| Attribute | Value |
|-----------|-------|
| **Repository** | Sovereign_FC_FLOWStation |
| **Branch Name** | `refactor/modularize-burners` |
| **Parent Commit** | `main` (requires checkout) |
| **Branch Commit** | Requires checkout to determine exact SHA |
| **Divergence** | Burner modularization — skeleton only |
| **Status** | **PRESERVE — DO NOT ARCHIVE** |

### 6.2 Contents Summary (From Evidence)

| Change | Original (main) | Refactor/Modularize-Burners | Impact |
|--------|-----------------|----------------------------|--------|
| **Burner Architecture** | Monolithic burners | Modular skeleton | Incomplete refactor |
| **Interfaces** | Direct calls | Defined interfaces | API design evidence |
| **Implementation** | Complete | **Skeleton only** | No functional code |
| **CMakeLists** | Functional | Modified | Build system changes |

### 6.3 Unique Capabilities / Evidence

| Capability | Status | Notes |
|------------|--------|-------|
| **Modular Interface Design** | Partial | API contracts defined |
| **Burner Separation Logic** | Structural | Shows intended decomposition |
| **Build Modularity** | Partial | CMake improvements possible |

### 6.4 Risks

| Risk | Severity | Mitigation |
|------|----------|------------|
| **Incomplete implementation** | MEDIUM | Document as design-only |
| **Interface design value** | LOW | Preserve for future modularization |
| **Build system changes** | LOW | Verify compatibility |

### 6.5 Archaeology Required

- [ ] Exact commit SHA and ancestry
- [ ] Complete interface definitions
- [ ] Whether modular design worth adopting
- [ ] Build system improvements
- [ ] Author intent and completion status

---

## 7. ADDITIONAL BRANCHES DISCOVERED (Require Archaeology)

### 7.1 Sovereign_PEU Branches

| Branch | Status | Notes |
|--------|--------|-------|
| `fix/restore-core-build` | **PRESERVE** | Clean UndisputedCoin (456 lines) — may be valuable |
| `archive/room_core_reference/` | **PRESERVE** | Historical Room 3 (910 lines), Room 4, Room 5 implementations |
| `main` | **AUTHORITATIVE** | Current baseline — DO NOT MODIFY |

### 7.2 Sovereign_FC_FLOWStation Branches

| Branch | Status | Notes |
|--------|--------|-------|
| `main` | **PARTIAL** | C++ PredatorGate OK, Python BurnerGate broken |
| `feat/ai-k9-integration` | **PRESERVE** | Feature branch with mock AI integration |
| `dependabot/pip/pip-bb808447bd` | **PRESERVE** | Dependency update — auto-generated |
| `layout-improvements-20260720` | **PRESERVE** | Layout changes — may have value |

### 7.3 Triage_Monitus- Branches

| Branch | Status | Notes |
|--------|--------|-------|
| `main` | **PARTIAL** | Only branch — ProofEngine OK, ExecutorNode broken |

### 7.4 FC_FLOW- Branches

| Branch | Status | Notes |
|--------|--------|-------|
| `main` | **STUBBED** | Only branch — 90% stubs |

### 7.5 AI-FlowStation Branches

| Branch | Status | Notes |
|--------|--------|-------|
| `main` | **STUBBED** | Only branch — all adapters STUB |

---

## 8. PRESERVATION DECISION MATRIX

| Branch | Repository | Preserve? | Archive? | Delete? | Reason |
|--------|------------|-----------|----------|---------|--------|
| `feature/rebrand` | Sovereign_PEU | ✅ YES | ❌ NO | ❌ NO | Contains architectural intent, shows LawGic deletion risk |
| `mesh/socket-layer` | Sovereign_PEU | ✅ YES | ❌ NO | ❌ NO | Socket layer experimentation, potential improvements |
| `organize-files` | Sovereign_FC_FLOWStation | ✅ YES | ❌ NO | ❌ NO | Documents connector deletion, reorganization ideas |
| `refactor/modularize-burners` | Sovereign_FC_FLOWStation | ✅ YES | ❌ NO | ❌ NO | Modular interface design evidence |
| `fix/restore-core-build` | Sovereign_PEU | ✅ YES | ❌ NO | ❌ NO | Clean UndisputedCoin implementation |
| `archive/room_core_reference/` | Sovereign_PEU | ✅ YES | ❌ NO | ❌ NO | Historical Room 3,4,5 implementations |
| `feat/ai-k9-integration` | Sovereign_FC_FLOWStation | ✅ YES | ❌ NO | ❌ NO | Feature exploration evidence |
| `dependabot/pip/pip-bb808447bd` | Sovereign_FC_FLOWStation | ✅ YES | ❌ NO | ❌ NO | Dependency history |
| `layout-improvements-20260720` | Sovereign_FC_FLOWStation | ✅ YES | ❌ NO | ❌ NO | Layout experimentation |
| Triage_Monitus- `main` | Triage_Monitus- | ✅ YES | ❌ NO | ❌ NO | Only branch |
| FC_FLOW- `main` | FC_FLOW- | ✅ YES | ❌ NO | ❌ NO | Only branch |
| AI-FlowStation `main` | AI-FlowStation | ✅ YES | ❌ NO | ❌ NO | Only branch |

---

## 9. ARCHAEOLOGY WORK PLAN

### Phase 1: Metadata Collection (Week 1)
- [ ] Checkout each branch, record exact commit SHA
- [ ] Record parent commit, branching date, author
- [ ] Document branch purpose from commit messages

### Phase 2: Content Analysis (Week 1-2)
- [ ] Complete diff vs parent/main for each branch
- [ ] Catalog all added/modified/deleted files
- [ ] Identify unique capabilities vs main

### Phase 3: Build & Test Verification (Week 2)
- [ ] Attempt build for each branch
- [ ] Run existing tests
- [ ] Document build status, test results

### Phase 4: Capability Assessment (Week 2-3)
- [ ] Evaluate unique capabilities for salvage value
- [ ] Document risks of merge/adoption
- [ ] Map to current architecture needs

### Phase 5: Founder Review (Week 3)
- [ ] Present archaeology findings
- [ ] Founder decides on archival/integration per branch
- [ ] Update this register with decisions

---

## 10. CONCLUSION

**All four previously-targeted branches (and all other discovered branches) are hereby designated PRESERVE — DO NOT ARCHIVE.**

The prior recommendation to "archive immediately" was based on risk assessment without complete archaeology. This register establishes the preservation policy and documents the minimum archaeology required before any Founder disposition decision.

**No branch modification, archival, or deletion shall occur without explicit Founder authorization after complete archaeology.**

---

**Document Complete**: W3_BRANCH_PRESERVATION_DECISION_REGISTER.md
**Classification**: FOUNDER EYES ONLY
**Status**: COMPLETE — Evidence-Based Preservation Decision
**Authority**: Founder — Sole Final Architectural Decision-Maker