# LIGHT_BUILD_PLAN.md

**Mission:** AIZQUAD-FLOWSTATION-PREBUILD-LB-001  
**Date:** 2026-12-13  
**Authority:** Founder — Sole Final Decision-Maker  
**Repository:** `/root/FlowStation-CommandCenter/repos/Sovereign_FC_FLOWStation` (Primary)

---

## 1. LIGHT BUILD OVERVIEW

### 1.1 Objective
Implement a minimal, reversible vertical slice proving the pipeline foundation works:
- Multi-version intake with preservation
- Comparison workspace with provenance
- Founder selection with frozen snapshot
- Shift Desk with persistence

### 1.2 Scope (Authorized)
- **READ-ONLY investigation** and documentation
- **Pre-build design** and reversible light build
- **NO production implementation**
- **NO commits, pushes, merges, branch changes**

### 1.3 Success Criteria (Light Build Acceptance Tests)

| Test | Description | Pass Criteria |
|------|-------------|---------------|
| **TEST 1** | Multi-version intake | 5 versions imported, originals intact, identifiable |
| **TEST 2** | Contribution comparison | Useful logic traced to source versions |
| **TEST 3** | Fusion proposal | Combined candidate + conflict report |
| **TEST 4** | Founder selection | Frozen snapshot recoverable, integrity verified |
| **TEST 5** | Shift Desk | Load brief, record notes, close, fresh session restores |
| **TEST 6** | Preservation | Originals, history, unrelated files unchanged |

---

## 2. IMPLEMENTATION PLAN

### 2.1 Phase 1: Foundation (Week 1)

#### 2.1.1 Prerequisites Verification
```bash
# Verify environment
make install                    # Install deps
make status                     # Verify pipeline state
make test                       # Run existing tests
```

#### 2.1.2 Critical Fixes (Must Complete First)
| Fix | File | Effort | Dependency |
|-----|------|--------|------------|
| Fix BLOCKER-005 (Boolean 3FA) | `src/peu/src/rooms/room2_lawgic/room_core.cpp` | 2 days | None |
| Disable JudgeBridge delegation | `src/peu/src/auth/auth_flow.cpp` | 1 day | BLOCKER-005 fix |
| Strip Python Judge judgment logic | `Sovereign_PEU/python/sovereign/judge_server.py` | 2 days | Judge fix |
| Wire LawGic direct validation | `src/peu/src/auth/auth_flow.cpp` | 1 day | Judge fix |

### 2.2 Phase 2: Secretary Implementation (Week 2)

#### 2.2.1 SecretaryAdapter (C++)
- **File:** `src/peu/src/auth/secretary_adapter.hpp/cpp` (NEW)
- **Responsibility:** LawGic → Secretary communication
- **Methods:** `notify_green_light()`, `notify_warrant()`, `notify_alarm()`, `distribute()`

#### 2.2.2 Python Secretary (Rebuild)
- **File:** `Sovereign_PEU/python/sovereign/judge_server.py` (REBUILD)
- **Removed:** `_validate_token()`, `_sign_ruling()`, `factors_complete` decision
- **Added:** `GREEN_LIGHT_NOTIFICATION`, `WARRANT_NOTIFICATION`, `ALARM_NOTIFICATION` handlers
- **Added:** `ROOM_REGISTER`, `ROOM_HEARTBEAT`, `DELIVERY_ACK` handlers
- **Added:** Append-only HMAC log, distribution logic, ACK tracking

#### 2.2.3 UnixRelay Extension
- **File:** `src/peu/src/relay/unix_relay.hpp/cpp`
- **New Message Types:**
  ```cpp
  SECRETARY_REGISTER    = 11
  SECRETARY_HEARTBEAT   = 12
  SECRETARY_ALARM       = 13
  SECRETARY_DISTRIBUTE  = 14
  DELIVERY_ACK          = 15
  ```

### 2.2.4 TerminalBridge Updates
- **File:** `TerminalBridge.ts`
- **Changes:** Replace `JudgeBridge` with `SecretaryAdapter`, add Secretary message types

---

### 2.3 Phase 3: Missing Rooms & Integration (Week 3-4)

| Room | Implementation | AuthFlow Callback |
|------|----------------|-------------------|
| Room 1 (CypheReign) | Email check → `email_checker_` | `set_email_checker()` |
| Room 3 (Retribution) | Evidence collection, cert check | `set_cert_checker()`, `set_email_checker()` |
| Room 4 (Sniper) | Location check | `set_location_checker()` |
| Room 5 (The Forge) | Session integrity | `set_sit_checker()` |

### 2.3.5 ScrambleBoot ↔ Room 0 Integration
- **File:** `src/peu/src/burners/scramble_boot.cpp` + `src/peu/src/room0/room0.cpp`
- **Action:** Connect `ScrambleBoot::rotate()` → `Room0::revoke_key()` / `issue_key()`

### 2.3.6 ERM Bridge Rewire
- **File:** `src/peu/src/integration/erm_bridge.cpp`
- **Change:** Redirect from Python ERM → LawGic (`erm_.detect()`)

---

## 3. IMPLEMENTATION SCHEDULE

### Week 1: Critical Fixes
| Day | Task | Owner | Deliverable |
|-----|------|-------|-------------|
| Mon-Tue | Fix BLOCKER-005 (LawGic 3FA crypto) | AI | `validate_3fa()` with crypto |
| Wed | Disable JudgeBridge, wire LawGic direct | AI | AuthFlow callback change |
| Thu-Fri | Strip Python Judge judgment logic | AI | Secretary rebuild start |

### Week 2: Secretary Implementation
| Day | Task | Owner | Deliverable |
|-----|------|-------|-------------|
| Mon-Tue | SecretaryAdapter (C++) | AI | `secretary_adapter.hpp/cpp` |
| Wed-Thu | Python Secretary rebuild | AI | `judge_server.py` rewrite |
| Fri | UnixRelay message types + TerminalBridge | AI | New message types + bridge |

### Week 3: Missing Rooms & Integration
| Day | Task | Owner | Deliverable |
|-----|------|-------|-------------|
| Mon-Tue | Room 1 (CypheReign) | AI | Email check callback |
| Wed | Room 3 (Retribution) | AI | Cert/evidence callbacks |
| Thu | Room 4 (Sniper) | AI | Location callback |
| Fri | Room 5 (The Forge) | AI | Session integrity callback |

### Week 4: Integration & Testing
| Day | Task | Owner | Deliverable |
|-----|------|-------|-------------|
| Mon | ScrambleBoot ↔ Room 0 key rotation | AI | Connected rotation |
| Tue | ERM Bridge → LawGic rewire | AI | Evidence → LawGic |
| Wed | Room 0 enum unification | AI | Single RoomStatus |
| Thu | Light build acceptance tests | AI | TEST 1-6 pass |
| Fri | Final mission report | AI | Complete package |

---

## 4. LIGHT BUILD SCOPE BOUNDARIES

### 4.1 IN SCOPE (Authorized)
- ✅ Architecture documentation & analysis
- ✅ Critical bug fixes (BLOCKER-005)
- ✅ Secretary implementation (rebuild)
- ✅ Missing room implementations (1,3,4,5)
- ✅ SecretaryAdapter (C++) + Python Secretary
- ✅ UnixRelay message type extensions
- ✅ TerminalBridge updates
- ✅ Shift Desk implementation
- ✅ Light build acceptance tests (TEST 1-6)

### 4.2 OUT OF SCOPE (NOT Authorized)
- ❌ Production deployment
- ❌ C++ core engine compilation (beyond build test)
- ❌ VS Code extension packaging
- ❌ Devcontainer deployment
- ❌ Production secret management
- ❌ Load testing / benchmarks
- ❌ Documentation website
- ❌ CI/CD pipeline

### 4.2 Reversibility Requirements
- All changes in feature branch (or stashed)
- Original files preserved (git history)
- Uncommitted changes backed up (tar.gz)
- Git bundle verified (247 MB, 22 refs)
- No commits, pushes, merges without approval

---

## 5. RESOURCE REQUIREMENTS

### 5.1 Compute
- Existing build environments: `build_auth/`, `build_rcl/`, `build_wp4/`
- Python 3.11+ with `.venv/`
- CMake 3.16+, GCC/G++ 11+, CMake 3.16+
- Node.js 18+ for TypeScript bridge

### 5.2 Dependencies
| Category | Packages |
|----------|----------|
| Python Runtime | cryptography, rich, tqdm, pydantic, tomli, PyYAML, click, watchdog, pybind11 |
| Python Dev | black, ruff, mypy, pytest, pytest-cov, pytest-asyncio, pytest-rich |
| C++ | OpenSSL, nlohmann_json, GTest, pthreads |
| TypeScript | TypeScript 5+, Node 18+ |

---

## 6. RISK MITIGATION

| Risk | Probability | Impact | Mitigation |
|------|-------------|--------|------------|
| Python Judge HMAC sync fails | HIGH | Integration blocked | Sync keys before Phase 2 |
| Room 0 enum migration breaks build | MEDIUM | Build failures | Parallel enum + shim |
| Rooms 1,3,4,5 implementation | HIGH | 3FA incomplete | Parallel implementation |
| FCFlowCore authority conflict | HIGH | Architecture failure | Founder decision first |
| ScrambleBoot ↔ Room 0 sync | LOW | Key rotation failure | Event-driven sync design |
| Python Judge HMAC sync | HIGH | Integration failure | Key derivation sync |

---

## 7. GO/NO-GO CRITERIA

### Pre-Build GO Criteria
- [ ] DECISION-001 through DECISION-005 resolved
- [ ] BLOCKER-005 fix implemented and tested
- [ ] JudgeBridge delegation disabled
- [ ] Python Judge judgment logic stripped
- [ ] LawGic direct validation wired
- [ ] SecretaryAdapter skeleton compiles
- [ ] Python Secretary skeleton runs

### Light Build COMPLETE Criteria
- [ ] TEST 1: Multi-version intake (5 versions, originals intact)
- [ ] TEST 2: Contribution comparison (trace to source)
- [ ] TEST 3: Fusion proposal + conflict report
- [ ] TEST 4: Founder selection (frozen snapshot recoverable)
- [ ] TEST 5: Shift Desk (load, record, close, fresh session)
- [ ] TEST 6: Preservation (originals unchanged)
- [ ] All pre-existing tests pass (9/10 C++, Python tests runnable)
- [ ] No commits, pushes, merges without approval
- [ ] All changes in feature branch or stashed

---

## 8. FINAL DELIVERABLES (Light Build)

| Deliverable | Format | Location |
|-------------|--------|----------|
| Implementation Status Matrix | Markdown | `IMPLEMENTATION_STATUS_MATRIX.md` |
| Pre-build Architecture Report | Markdown | `PREBUILD_ARCHITECTURE_REPORT.md` |
| Branch & Source Reconciliation | Markdown | `BRANCH_AND_SOURCE_RECONCILIATION.md` |
| Founder Pipeline Specification | Markdown | `FOUNDER_PIPELINE_SPECIFICATION.md` |
| Shift Desk Specification | Markdown | `SHIFT_DESK_SPECIFICATION.md` |
| Light Build Plan | Markdown | `LIGHT_BUILD_PLAN.md` |
| Open Decisions Register | Markdown | `OPEN_DECISIONS.md` |
| Founder Decision Register | Markdown | `FOUNDER_DECISION_REGISTER.md` |
| Light Build Acceptance Test Results | Markdown | `LIGHT_BUILD_TEST_RESULTS.md` |
| Final Mission Report | Markdown | `MISSION_COMPLETION_REPORT.md` |

---

**Plan Generated:** 2026-12-13  
**Mission:** AIZQUAD-FLOWSTATION-PREBUILD-LB-001  
**Authority:** Founder — Sole Final Decision-Maker  
**Status:** READY FOR FOUNDER DECISIONS