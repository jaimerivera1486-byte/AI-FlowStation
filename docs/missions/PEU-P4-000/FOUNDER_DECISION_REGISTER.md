# FOUNDER_DECISION_REGISTER.md
## PEU-P4-000 — Founder Decision Register

**Mission:** PEU-P4-000 — Reconstruction Preservation & Authority Charter  
**Date:** 2026-12-05  
**Authority:** Founder — Juan Jaime Rivera Zamorano  

---

## 1. DECISION REGISTER

| Decision ID | Decision | Context | Options | Recommendation | Status | Resolved | Resolved By |
|-------------|----------|---------|---------|----------------|--------|----------|-------------|
| **FD-001** | Archive `feature/rebrand` branch? | Contains deleted LawGic (38KB→0), Retribution (37KB→0), adds 93-line Evo Fuse stub | Archive / Merge / Discard | **Archive** — Preserves deleted LawGic/Retribution; too divergent to merge | PENDING | | |
| **FD-002** | Archive `mesh/socket-layer` branch? | Contains HKDF, AEAD, NonceStore, transfer tokens, priority dispatch; missing daemon integration | Archive / Merge / Discard | **Archive** — Valuable transport enhancements; integrate selectively in WP-006 | PENDING | | |
| **FD-003** | Archive `organize-files` branch? | Already merged at `45f5972`; deleted FLOWSTATION build system and AiZQuad Lab | Archive (already merged) | **Archive** — Preserves deleted D2 build system and AiZQuad Lab | PENDING | | |
| **FD-004** | Commit `tests/CMakeLists.txt` (adds `test_room2` — 36 tests)? | Local fix exists in working tree; 36 LawGic tests never run on main | Yes / No | **Yes** — Restores 36 LawGic tests to CI | PENDING | | |
| **FD-005** | Commit `censor.cpp` local changes? | Local changes: warrant/GL vars; 3 new zero-tolerance incidents (TOKEN_FORGE, FUEL_DRAIN, REPLAY_ATTACK) | Yes / No | **Yes** — Security hardening | PENDING | | |
| **FD-006** | Remove Python Judge `TEST_MODE` bypass? | `SOVEREIGN_TEST_MODE=1` bypasses ALL HMAC validation | Yes / No | **Yes** — Critical security hole | PENDING | | |
| **FD-007** | Externalize Python Judge `SECRET_KEY`? | Hardcoded `b"SOVEREIGN_JUDGE_MASTER_KEY_CHANGE_IN_PRODUCTION"` in source | Yes / No | **Yes** — Externalize to env var / vault | PENDING | | |
| **FD-007b** | Fix Python Judge/ERM socket permissions (0666→0700)? | `judge_server.py:47`, `erm_server.py:51` use `os.chmod(socket_path, 0o666)` | Yes / No | **Yes** — World-writable sockets are critical vuln | PENDING | | |
| **FD-007c** | Remove ERM Bridge mock fallback? | `erm_bridge.cpp:140-157` returns `{"score":0.90,"passed":true}` on connection failure | Yes / No | **Yes** — Fail closed on connection failure | PENDING | | |
| **FD-007d** | Remove GreenLightTrigger War Mode bypass? | `green_light_trigger.cpp:173-179` bypasses ALL GL validation in war mode | Yes / No | **Yes** — War mode bypass is critical bypass | PENDING | | |
| **FD-008** | Hardware procurement (2 ARM64 + 1 GPU)? | Per FD-004 from previous mission; native build/test requires ARM64 | Approve / Defer | **Approve** — Native build/test requires ARM64 | PENDING | | |
| **FD-009** | Evo Fuse rename strategy? | 3 meanings: D1 stub, D2 8CV Hub, D4 Judge stub | Rename all / Document / Defer | **Rename all** — Document each identity separately | PENDING | | |
| **FD-010** | Room numbering standardization? | 4 different meanings per room number across divisions | Standardize / Map / Defer | **Document mapping** — 4 meanings/room; canonical = D1 Main | PENDING | | |
| **FD-011** | Replace D4 ERM stub? | `erm_stub.hpp` always returns false → Censor non-functional | Yes / No | **Yes** — Censor non-functional without real ERM | PENDING | | |
| **FD-012** | Fix ExecutorNode XOR→HMAC? | ProofEngine=HMAC, ExecutorNode=XOR — crypto mismatch | Yes / No | **Yes** — Align with ProofEngine HMAC | PENDING | | |
| **FD-013** | Implement 8CV Tick Scheduler? | Architecture claims 8-core at 3.7Hz; only counter exists | Yes / No | **Yes** — Core architecture claim unverified | PENDING | | |
| **FD-014** | Implement AV_IN / AV_OUT? | Empty files (0 bytes) — TuRF sector zero protection missing | Yes / No | **Yes** — TuRF missing | PENDING | | |
| **FD-015** | Link all 6 rooms in daemon? | Only Room 2 linked; 5/6 rooms disconnected | Yes / No | **Yes** — 5/6 rooms disconnected | PENDING | | |

---

## 2. DECISION TEMPLATES

### 2.1 FD-001: Archive `feature/rebrand` Branch

| Field | Value |
|-------|-------|
| **Decision ID** | FD-001 |
| **Question** | Archive `feature/rebrand` branch? |
| **Context** | Branch diverged from `6957962` (current main HEAD). Deletes LawGic (38KB), Retribution (37KB), adds 93-line Evo Fuse stub. Archives Room 3 to `archive/room_core_reference/`. Never merged. |
| **Options** | 1. **Archive** — Tag `archive/rebrand-20261205`, protect branch<br>2. **Merge** — Attempt to merge into main (high conflict)<br>3. **Discard** — Delete branch |
| **Recommendation** | **Archive** — Preserves deleted LawGic (38KB) and Retribution (37KB) in archive; too divergent to merge cleanly |
| **Consequences** | • Preserves 38KB LawGic + 37KB Retribution for restoration<br>• Prevents accidental merge of stub implementations<br>• Branch remains accessible for cherry-picking |
| **Risk** | Low — Archive is non-destructive |
| **Reversibility** | Full — Can un-archive anytime |
| **Required Approval** | Founder explicit approval |

### 2.2 FD-002: Archive `mesh/socket-layer` Branch

| Field | Value |
|-------|-------|
| **Decision ID** | FD-002 |
| **Question** | Archive `mesh/socket-layer` branch? |
| **Context** | Contains HKDF, AEAD, NonceStore, transfer tokens, priority dispatch, per-core epoll. Missing daemon integration. Valuable transport layer. |
| **Options** | 1. **Archive** — Tag `archive/mesh-socket-layer-20261205`, protect branch<br>2. **Merge** — Attempt to merge into main (missing daemon)<br>3. **Discard** — Delete branch |
| **Recommendation** | **Archive** — Valuable transport enhancements; integrate selectively in WP-006 |
| **Consequences** | • Preserves HKDF, AEAD, NonceStore, transfer tokens, priority dispatch<br>• Allows selective integration in WP-006<br>• Branch remains accessible for cherry-picking |
| **Risk** | Low — Archive is non-destructive |
| **Reversibility** | Full — Can un-archive anytime |

### 2.2 FD-003: Archive `organize-files` Branch

| Field | Value |
|-------|-------|
| **Decision ID** | FD-003 |
| **Question** | Archive `organize-files` branch? |
| **Context** | Already merged at `45f5972`. Deleted FLOWSTATION build system (`c77b834`) and AiZQuad Lab (`b991f18`). |
| **Options** | 1. **Archive** — Tag on `45f5972^` (parent of merge)<br>2. **Keep** — Leave as merged<br>3. **Discard** — Delete history |
| **Recommendation** | **Archive** — Preserves deleted FLOWSTATION build system and AiZQuad Lab |
| **Consequences** | • Preserves deleted build system and AiZQuad Lab for reference<br>• Documents destructive merge at `45f5972` |
| **Risk** | Low |
| **Reversibility** | Full |

### 2.4 FD-004: Commit `tests/CMakeLists.txt` (test_room2)

| Field | Value |
|-------|-------|
| **Decision ID** | FD-004 |
| **Question** | Commit `tests/CMakeLists.txt` fix adding `test_room2`? |
| **Context** | Local change in working tree adds `test_room2` target (36 LawGic tests). Currently missing from main branch CMakeLists.txt — 36 tests never run. |
| **Options** | 1. **Yes** — Commit fix, run CI<br>2. **No** — Leave broken |
| **Recommendation** | **Yes** — Restores 36 LawGic tests to CI |
| **Consequences** | • 36 LawGic tests run on every CI<br>• Catches LawGic regressions early |
| **Risk** | Low — Only adds test target |
| **Reversibility** | Full — Can revert commit |

### 2.5 FD-005: Commit `censor.cpp` Local Changes

| Field | Value |
|-------|-------|
| **Decision ID** | FD-005 |
| **Question** | Commit FC_FLOW `censor.cpp` local changes? |
| **Context** | Working tree has local changes: warrant/GL validation extracted to named variables; added TOKEN_FORGE, FUEL_DRAIN, REPLAY_ATTACK to zero-tolerance incidents. |
| **Options** | 1. **Yes** — Commit security hardening<br>2. **No** — Leave as local changes |
| **Recommendation** | **Yes** — Security hardening |
| **Consequences** | • 3 new zero-tolerance incident types enforced<br>• Clearer validation logic with named variables |
| **Risk** | Low — Only adds incident types, improves readability |
| **Reversibility** | Full — Can revert commit |

### 2.6 FD-006: Remove Python Judge TEST_MODE

| Field | Value |
|-------|-------|
| **Decision ID** | FD-006 |
| **Question** | Remove Python Judge `TEST_MODE` bypass? |
| **Context** | `SOVEREIGN_TEST_MODE=1` env var bypasses ALL HMAC validation in Judge Server. `TEST_MODE` logic at lines 26, 150-153. |
| **Options** | 1. **Yes** — Remove entirely<br>2. **No** — Keep for development |
| **Recommendation** | **Yes** — Critical security hole; production must never allow bypass |
| **Consequences** | • All Judge rulings require valid HMAC<br>• Development can use separate test config if needed |
| **Risk** | **CRITICAL** — Current production allows complete crypto bypass |
| **Reversibility** | Can re-add if needed (but shouldn't) |

### 2.7 FD-007: Externalize Python Judge SECRET_KEY

| Field | Value |
|-------|-------|
| **Decision ID** | FD-007 |
| **Question** | Externalize Python Judge `SECRET_KEY`? |
| **Context** | Hardcoded `b"SOVEREIGN_JUDGE_MASTER_KEY_CHANGE_IN_PRODUCTION"` in `judge_server.py:23`. |
| **Options** | 1. **Yes** — Externalize to environment variable / vault<br>2. **No** — Keep hardcoded |
| **Recommendation** | **Yes** — Externalize to `SOVEREIGN_JUDGE_SECRET` env var or vault |
| **Consequences** | • Key not in source control<br>• Rotation possible without code change<br>• Requires deployment config update |
| **Risk** | **CRITICAL** — Hardcoded production key in source |

### 2.8 FD-007b: Fix Python Socket Permissions (0666→0700)

| Field | Value |
|-------|-------|
| **Decision ID** | FD-007b |
| **Question** | Fix Python Judge/ERM socket permissions (0666→0700)? |
| **Context** | `judge_server.py:47` and `erm_server.py:51` use `os.chmod(socket_path, 0o666)` — world-writable. |
| **Options** | 1. **Yes** — Change to `0o700`<br>2. **No** — Keep 0666 |
| **Recommendation** | **Yes** — World-writable sockets are critical vulnerability |
| **Consequences** | • Only owner can connect to sockets<br>• Prevents local privilege escalation |
| **Risk** | **CRITICAL** — World-writable sockets = local privilege escalation |

### 2.9 FD-007c: Remove ERM Bridge Mock Fallback

| Field | Value |
|-------|-------|
| **Decision ID** | FD-007c |
| **Question** | Remove ERM Bridge mock fallback (fail closed)? |
| **Context** | `erm_bridge.cpp:140-157` returns `{"score":0.90,"passed":true}` on Python ERM connection failure — fail-open. |
| **Options** | 1. **Yes** — Return failure on connection error<br>2. **No** — Keep mock fallback |
| **Recommendation** | **Yes** — Fail closed on connection failure |
| **Consequences** | • Evidence scoring fails closed when Python ERM unreachable<br>• No warrants issued without real ERM scoring |
| **Risk** | **CRITICAL** — Mock fallback = evidence scoring bypassed |

### 2.10 FD-007d: Remove GreenLightTrigger War Mode Bypass

| Field | Value |
|-------|-------|
| **Decision ID** | FD-007d |
| **Question** | Remove GreenLightTrigger War Mode bypass? |
| **Context** | `green_light_trigger.cpp:173-179`: `if (war_mode_) { on_buzzkill_(gl, empty_warrant); return; }` — bypasses ALL GL validation. |
| **Options** | 1. **Yes** — Remove bypass block<br>2. **No** — Keep bypass |
| **Recommendation** | **Yes** — War mode bypass is critical bypass |
| **Consequences** | • War mode no longer bypasses Green Light validation<br>• Buzzkill only fires with valid warrant + GL |
| **Risk** | **HIGH** — War mode bypass = enforcement bypass |

### 2.11 FD-008: Hardware Procurement

| Field | Value |
|-------|-------|
| **Decision ID** | FD-008 |
| **Question** | Approve hardware procurement (2 ARM64 + 1 GPU)? |
| **Context** | Per FD-004 from previous mission; native build/test requires ARM64. |
| **Options** | 1. **Approve** — Procure 2 ARM64 + 1 GPU<br>2. **Defer** — Use cloud CI/CD |
| **Recommendation** | **Approve** — Native build/test requires ARM64 |
| **Consequences** | • Native ARM64 build/test capability<br>• GPU for ML/benchmark workloads |
| **Risk** | MEDIUM — Budget/timeline dependent |

### 2.12 FD-009: Evo Fuse Rename Strategy

| Field | Value |
|-------|-------|
| **Decision ID** | FD-009 |
| **Question** | Evo Fuse rename strategy? |
| **Context** | 3 meanings: D1 rebrand stub (93 lines), D2 8CV Hub (Figure-8 brain), D4 Judge stub (23 lines). |
| **Options** | 1. **Rename all** — Give each unique name<br>2. **Document** — Map current meanings<br>3. **Defer** — Decide later |
| **Recommendation** | **Rename all** — Give each unique canonical name |
| **Proposed Names** | • D1 Rebrand S2: `LawGic` (restore canonical)<br>• D2: `EvoFuse_Hub` or `Figure8Brain`<br>• D4 S2: `EvoFuse_Judge` or remove |
| **Consequences** | • Eliminates naming collision<br>• Clear architectural documentation |

### 2.13 FD-010: Room Numbering Standardization

| Field | Value |
|-------|-------|
| **Decision ID** | FD-010 |
| **Question** | Room numbering standardization? |
| **Context** | 4 different meanings per room number across divisions. |
| **Options** | 1. **Standardize** — Force single meaning<br>2. **Map** — Document cross-division mapping<br>3. **Defer** — Decide later |
| **Recommendation** | **Document mapping** — 4 meanings/room; canonical = D1 Main |
| **Proposed Mapping** | See `PEU_CANONICAL_IDENTITY_MATRIX.md` Section 3 |
| **Consequences** | • Clear cross-division reference<br>• No breaking changes to existing code |

### 2.14 FD-011: Replace D4 ERM Stub

| Field | Value |
|-------|-------|
| **Decision ID** | FD-011 |
| **Question** | Replace D4 ERM stub with real ERM? |
| **Context** | `erm_stub.hpp` always returns `false` for `has_warrant`/`has_green_light` → Censor non-functional. |
| **Options** | 1. **Yes** — Replace with real ERM from main<br>2. **No** — Keep stub |
| **Recommendation** | **Yes** — Censor non-functional without real ERM |
| **Consequences** | • Censor enforcement functional<br>• Requires FC_FLOW ERM implementation |

### 2.14 FD-012: Fix ExecutorNode XOR→HMAC

| Field | Value |
|-------|-------|
| **Decision ID** | FD-012 |
| **Question** | Fix ExecutorNode XOR→HMAC? |
| **Context** | ProofEngine=HMAC-SHA256, ExecutorNode=XOR — crypto mismatch. Tests pass only with constructed XOR. |
| **Options** | 1. **Yes** — Fix ExecutorNode to use HMAC<br>2. **No** — Keep XOR |
| **Recommendation** | **Yes** — Align with ProofEngine HMAC |
| **Consequences** | • Dual Lock crypto aligned<br>• Tests must be updated for HMAC |

### 2.15 FD-013: Implement 8CV Tick Scheduler

| Field | Value |
|-------|-------|
| **Decision ID** | FD-013 |
| **Question** | Implement 8CV Tick Scheduler? |
| **Context** | Architecture claims 8-core at 3.7Hz; only counter exists (`eight_cv.cpp`). |
| **Options** | 1. **Yes** — Implement 8-core loops at 3.7Hz<br>2. **No** — Keep counter |
| **Recommendation** | **Yes** — Core architecture claim unverified |
| **Consequences** | • 8-core loops at 3.7Hz (270ms period)<br>• Zero heap allocation in tick loop<br>• `clock_gettime(CLOCK_MONOTONIC)` timing |

### 2.16 FD-014: Implement AV_IN / AV_OUT

| Field | Value |
|-------|-------|
| **Decision ID** | FD-014 |
| **Question** | Implement AV_IN / AV_OUT? |
| **Context** | Empty files (0 bytes) — TuRF sector zero protection and recovery orchestration missing. |
| **Options** | 1. **Yes** — Implement TuRF protocol<br>2. **No** — Leave empty |
| **Recommendation** | **Yes** — TuRF missing |
| **Consequences** | • Sector zero protection (AV_IN)<br>• Recovery orchestration (AV_OUT)<br>• Sector-by-sector restoration |

### 2.16 FD-015: Link All 6 Rooms in Daemon

| Field | Value |
|-------|-------|
| **Decision ID** | FD-015 |
| **Question** | Link all 6 rooms in daemon? |
| **Context** | Only Room 2 (LawGic) linked in `sovereign_daemon`; Rooms 0,1,3,4,5 compiled but NOT linked. |
| **Options** | 1. **Yes** — Link all 6 in daemon<br>2. **No** — Keep current |
| **Recommendation** | **Yes** — 5/6 rooms disconnected |
| **Consequences** | • Full 6-room architecture active<br>• Requires CMakeLists.txt + daemon main loop changes |

---

## 3. DECISION TRACKING

| Decision ID | Status | Resolved | Resolved By | Resolved Date |
|-------------|--------|----------|-------------|---------------|
| FD-001 | PENDING | | | |
| FD-002 | PENDING | | | |
| FD-003 | PENDING | | | |
| FD-004 | PENDING | | | |
| FD-005 | PENDING | | | |
| FD-006 | PENDING | | | |
| FD-007 | PENDING | | | |
| FD-007b | PENDING | | | |
| FD-007c | PENDING | | | |
| FD-007d | PENDING | | | |
| FD-008 | PENDING | | | |
| FD-009 | PENDING | | | |
| FD-010 | PENDING | | | |
| FD-011 | PENDING | | | |
| FD-012 | PENDING | | | |
| FD-013 | PENDING | | | |
| FD-014 | PENDING | | | |
| FD-015 | PENDING | | | |

---

## 4. DECISION LOG FORMAT

For each decision, record:

```
## FD-XXX: [Decision Title]
**Date:** YYYY-MM-DD
**Status:** APPROVED / REJECTED / DEFERRED
**Decision:** [Selected option]
**Rationale:** [Brief justification]
**Approved By:** Founder — Juan Jaime Rivera Zamorano
**Implementation PR:** #XXX (if applicable)
**Verification:** [Test/commit that validates decision]
```

---

*Prepared by: PEU-P4-000 Decision Agent*  
*Date: 2026-12-05*  
*Authority: Founder — Juan Jaime Rivera Zamorano*  
*File: `/root/FlowStation-CommandCenter/repos/AI-FlowStation/docs/missions/PEU-P4-000/FOUNDER_DECISION_REGISTER.md`*