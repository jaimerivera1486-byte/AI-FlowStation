# RECONSTRUCTION_WORK_PACKAGES.md
## PEU-P4-000 — Reconstruction Work Packages

**Mission:** PEU-P4-000 — Reconstruction Preservation & Authority Charter  
**Date:** 2026-12-05  
**Authority:** Founder — Juan Jaime Rivera Zamorano  

---

## 1. WORK PACKAGE OVERVIEW

| WP | Title | Duration | Dependencies | Founder Gate |
|----|-------|----------|--------------|--------------|
| **WP-001** | Preservation & Baseline Lock | Week 1 | None | FD-001 to FD-007 |
| **WP-002** | Critical Security Remediation | Week 1-2 | WP-001 | FD-006, FD-007 |
| **WP-003** | S2 LawGic Restoration | Week 2 | WP-001, WP-002 | FD-001, FD-009 |
| **WP-004** | S3 Retribution Restoration | Week 2-3 | WP-001, WP-002 | FD-001 |
| **WP-005** | Sector Architecture Migration | Week 3-4 | WP-003, WP-004 | FD-010 |
| **WP-006** | Transport & Mesh Integration | Week 4-5 | WP-005 | FD-002 |
| **WP-007** | Advanced Capabilities & Hardening | Week 5-6 | WP-005, WP-006 | FD-011 to FD-015 |

---

## 2. DETAILED WORK PACKAGES

### WP-001 — Preservation & Baseline Lock (Week 1)

**Objective:** Immutable baseline for reconstruction

| Task | Owner | Deliverable | Acceptance Criteria |
|------|-------|-------------|---------------------|
| Archive `feature/rebrand` branch | Eng | Tag `archive/rebrand-20261205` + branch protection | Tag exists, branch protected |
| Archive `mesh/socket-layer` branch | Eng | Tag `archive/mesh-socket-layer-20261205` + branch protection | Tag exists, branch protected |
| Archive `organize-files` branch | Eng | Tag on `45f5972^` (parent of merge) | Tag exists |
| Create `w4-reconstruction` branch from `main` (6957962) | Eng | New branch `w4-reconstruction` | Branch exists at 6957962 |
| Commit `tests/CMakeLists.txt` (adds `test_room2` — 36 tests) | Eng | PR + CI pass | 36 LawGic tests discoverable |
| Commit FC_FLOW `censor.cpp` local changes | Eng | PR + CI pass | Security hardening committed |
| Remove Python Judge `TEST_MODE` bypass | Eng | PR + security review | `TEST_MODE` removed entirely |
| Externalize Python Judge `SECRET_KEY` to env var | Eng | PR + security review | `SECRET_KEY` from env |
| Fix Python Judge/ERM socket permissions (0666→0700) | Eng | PR + security review | Sockets 0700 |
| Remove ERM Bridge mock fallback (fail closed) | Eng | PR + security review | Connection failure → reject |
| Remove GreenLightTrigger War Mode bypass | Eng | PR + security review | War mode bypass removed |
| Fix LawGic `validate_3fa()` — require crypto | Eng | PR + security review | Calls `TokenEngine::verify_flex()` + UndisputedCoin HMAC |
| Implement Warrant/GL signature verification | Eng | PR + security review | `judge_signature` HMAC verified on both |

**Exit Criteria:** All archives tagged; `w4-reconstruction` branch created; critical security fixes committed; CI green.

**Founder Gate:** FD-001 through FD-007 must be resolved.

---

### WP-002 — Critical Security Remediation (Week 1-2)

**Objective:** Eliminate all fail-open paths

| Task | Source | Target | Priority |
|------|--------|--------|----------|
| Remove Python Judge `TEST_MODE` entirely | `python/sovereign/judge_server.py` | Remove `TEST_MODE` logic entirely | P0 |
| Externalize `SECRET_KEY` to environment variable | `python/sovereign/judge_server.py:23` | `std::getenv("SOVEREIGN_JUDGE_SECRET")` | P0 |
| Fix socket permissions (0666→0700) | `judge_server.py:47`, `erm_server.py:51` | `os.chmod(socket_path, 0o700)` | P0 |
| Remove ERM Bridge mock fallback (fail closed) | `src/integration/erm_bridge.cpp:140-157` | Return failure on connection error | P0 |
| Remove GreenLightTrigger War Mode bypass | `src/integration/green_light_trigger.cpp:173-179` | Remove bypass block | P0 |
| Fix LawGic `validate_3fa()` — require crypto | `src/rooms/room2_lawgic/room_core.cpp` | Call `TokenEngine::verify_flex()` + UndisputedCoin HMAC | P0 |
| Implement Warrant/GL signature verification | `src/integration/green_light_trigger.cpp` | Verify `judge_signature` HMAC on both | P0 |
| Fix FCFlowCore `mint_token()` regression | `src/core/fc_flow_core.cpp:97-120` | Use `TokenEngine::mint_flex()` | P0 |
| Fix ExecutorNode XOR→HMAC | `Triage_Monitus-/src/sectors/s5_executor/executor_node.cpp` | Align with `ProofEngine` HMAC | P0 |

**Exit Criteria:** All fail-open paths eliminated; security review passed; regression tests pass.

---

### WP-003 — S2 LawGic Restoration (Week 2)

**Objective:** Restore complete Judge authority from main to rebrand sector model

| Task | Source | Target | Dependencies |
|------|--------|--------|--------------|
| Extract `LawGic` class from `src/rooms/room2_lawgic/room_core.cpp` | `main:src/rooms/room2_lawgic/` | `w4-reconstruction:src/sectors/s2_lawgic/` | TokenEngine, ERM, Buzzkill, UnixRelay, GreenLightTrigger |
| Migrate `LawGic` → `LawGicSector` (inherit `Sector` base) | | | Sector base class |
| Preserve: `issue_warrant()`, `issue_green_light()`, `validate_3fa()`, `on_room_failed()`, `process_room3_override()` | | | |
| **FIX:** `validate_3fa()` → call `TokenEngine::verify_flex()` + UndisputedCoin HMAC verify | | | TokenEngine, UndisputedCoin |
| **FIX:** `issue_green_light()` → verify warrant signature + GL signature | | | GreenLightTrigger |
| **FIX:** `process_room3_override()` → require valid auth token HMAC | | | |
| **FIX:** Justice logging → HMAC-SHA256 (not `std::hash`) | | | |
| Wire `JudgeBridge` into daemon main loop | | | Python Judge fixed |
| Wire `ERMBridge` into daemon main loop | | | Python ERM fixed |

**Exit Criteria:** S2 LawGic sector compiles; Judge authority restored; Judge/ERM bridges wired; crypto validation enforced.

**Founder Gate:** FD-001, FD-009 must be resolved.

---

### WP-004 — S3 Retribution Restoration (Week 2-3)

**Objective:** Restore complete first responder from archive

| Task | Source | Target | Dependencies |
|------|--------|--------|--------------|
| Extract `Retribution` class from `archive/room_core_reference/room_core.cpp` | `archive/room_core_reference/` | `w4-reconstruction:src/sectors/s3_vortex/` | TokenEngine, ERM, Buzzkill, UnixRelay, S2 |
| Migrate `Retribution` → `VortexSector` (inherit `Sector` base) | | | Sector base class |
| Preserve: `respond_to_token_failure()`, `mark_unresolved()`, `notify_judge()`, `on_judge_deployed()`, `on_target_resolved()` | | | |
| Preserve: `on_judge_probation()` → COMMANDING mode, `command_s4/5()` | | | S4, S5 |
| Preserve: `on_judge_restored()` → stand down S4+S5 | | | |
| Preserve: `zap_with_warrant()`, `zap_zero_tolerance()`, `drop_hostile()` | | | Buzzkill |
| Preserve: Recovery shards (`hold_shard()`, `contribute_shard()`) | | | |
| Preserve: Metrics (7 counters) + Audit trail (500-entry ring buffer) | | | |
| Preserve: `command_s4()`, `command_s5()` (COMMANDING mode only) | | | S4, S5 |

**Exit Criteria:** S3 Vortex sector compiles; first responder logic restored; Judge probation/command functional.

---

### WP-005 — Sector Architecture Migration (Week 3-4)

**Objective:** Adopt rebrand's sector architecture and build system

| Task | Description | Dependencies |
|------|-------------|--------------|
| Create `src/core/sector.cpp/h` base class | Extract common RoomCore logic | RoomCore refactor |
| Migrate Room 1 → S1 Logic Lock | Rename + move to `src/sectors/s1_logic_lock/` | Sector base |
| Migrate Room 4 → S4 Interceptor | Merge tank doctrine into interceptor | Sector base |
| Migrate Room 5 → S5 AiZQuaD | Rename + move to `src/sectors/s5_aizquad/` | Sector base |
| Adopt rebrand CMake structure | Monolithic `CMakeLists.txt` with 4 executables | All sectors |
| Link all 6 sectors in `sovereign` executable | Root `CMakeLists.txt` | All sectors |
| Add new executables: `unleashed`, `sovereign_shield`, `decoy_adapter` | Root `CMakeLists.txt` | Build system |
| Add sector CMakeLists.txt per sector | Each `src/sectors/s*/CMakeLists.txt` | Build system |
| Migrate tests to rebrand structure | `tests/CMakeLists.txt` + new sector tests | Tests |

**Exit Criteria:** All 6 sectors compile and link in `sovereign` executable; 4 executables build; tests pass.

---

### WP-006 — Transport & Mesh Integration (Week 4-5)

**Objective:** Integrate `mesh/socket-layer` transport enhancements

| Task | Source | Target | Dependencies |
|------|--------|--------|--------------|
| Integrate `mesh_socket.hpp` (HKDF, AEAD, NonceStore) | `mesh/socket-layer:include/mesh_socket.hpp` | `src/transport/` | OpenSSL 3.0 |
| Integrate `mesh_kek.hpp` (HKDF key derivation) | `mesh/socket-layer:include/mesh_kek.hpp` | `src/crypto/` | OpenSSL 3.0 EVP |
| Integrate `mesh_transfer_token.hpp` (transfer tokens) | `mesh/socket-layer:include/mesh_transfer_token.hpp` | `src/crypto/` | |
| Replace `UnixRelay` with enhanced `MeshSocket` | `src/relay/unix_relay.cpp` | `src/transport/mesh_socket.cpp` | Transport layer |
| Add priority dispatcher (AUTHORITY>EMERGENCY>STANDARD>GATE) | | | Mesh transport |
| Add per-core epoll sharding | | | Mesh transport |
| Add ChaCha20-Poly1305 AEAD for all mesh traffic | | | OpenSSL 3.0 |

**Exit Criteria:** All mesh traffic encrypted/authenticated; replay protection active; priority dispatch functional; daemon integrates enhanced transport.

---

### WP-007 — Advanced Capabilities & Hardening (Week 5-6)

**Objective:** Implement missing capabilities and harden

| Task | Description | Dependencies |
|------|-------------|--------------|
| Implement AV_IN / AV_OUT (TuRF) | `src/core/av_in.cpp`, `av_out.cpp` (currently 0 bytes) | Sector base, Room 0 |
| Implement 8CV Tick Scheduler | 8-core loops at 3.7Hz, zero heap allocation | `eight_cv.cpp`, `sector.cpp` |
| Replace D4 ERM stub with real ERM | `FC_FLOW-/core_engine/include/fc_flow/enforcement/erm_stub.hpp` | Real ERM from main |
| Implement S0-S6 sectors (D4) | Replace all stubs in `FC_FLOW-/core_engine/include/fc_flow/sectors/` | Real implementations |
| Fix D4 Censor — 4 variants → 1 canonical | Consolidate `censor.cpp`, `.bak`, `.simple`, `.backup` | Real ERM |
| Implement AV_IN/AV_OUT sector coordination | TuRF protocol | Room 0, all sectors |
| Implement sector-by-sector recovery orchestration | AV_OUT coordination | AV_IN/OUT |
| Integrate Buzzkill fixes from rebrand | `origin/feature/rebrand:src/burners/buzzkill_*_fix.cpp` | Buzzkill |

---

## 3. FOUNDER DECISIONS REQUIRED (Before WP-001 Complete)

| Decision ID | Decision | Options | Recommendation |
|-------------|----------|---------|----------------|
| **FD-001** | Archive `feature/rebrand`? | Archive / Merge / Discard | **Archive** — Preserves deleted LawGic/Retribution |
| **FD-002** | Archive `mesh/socket-layer`? | Archive / Merge / Discard | **Archive** — Valuable transport; integrate selectively |
| **FD-003** | Archive `organize-files`? | Archive (already merged) | **Archive** — Preserves deleted D2 build system |
| **FD-004** | Commit `tests/CMakeLists.txt` (test_room2)? | Yes / No | **Yes** — Restores 36 LawGic tests |
| **FD-005** | Commit `censor.cpp` local changes? | Yes / No | **Yes** — Security hardening |
| **FD-006** | Remove Python Judge `TEST_MODE`? | Yes / No | **Yes** — Critical security |
| **FD-007** | Archive dangerous branches? | Archive / Keep | **Archive** — All three |
| **FD-008** | Hardware procurement (2 ARM64 + 1 GPU)? | Approve / Defer | **Approve** — Per FD-004 |
| **FD-009** | Evo Fuse rename strategy? | Rename all / Document / Defer | **Rename all** — Document each |
| **FD-010** | Room numbering standardization? | Standardize / Map / Defer | **Document mapping** — 4 meanings/room |
| **FD-011** | Replace D4 ERM stub? | Yes / No | **Yes** — Censor non-functional |
| **FD-012** | Fix ExecutorNode XOR→HMAC? | Yes / No | **Yes** — Align with ProofEngine |
| **FD-013** | Implement 8CV Tick Scheduler? | Yes / No | **Yes** — Core architecture claim |
| **FD-014** | Implement AV_IN / AV_OUT? | Yes / No | **Yes** — TuRF missing |
| **FD-015** | Link all 6 rooms in daemon? | Yes / No | **Yes** — 5/6 disconnected |

---

## 4. RISK MITIGATION

| Risk | Probability | Impact | Mitigation |
|------|-------------|--------|------------|
| S2/S3 restoration fails | Medium | High | Archive recovery verified; incremental commits |
| Sector migration breaks build | Medium | High | Incremental migration; feature flags |
| Transport integration breaks daemon | Medium | High | Isolated transport layer; fallback to UnixRelay |
| Python service fixes break compatibility | Low | High | Isolated test environment; protocol versioning |
| Hardware procurement delay | Medium | Medium | Cloud CI/CD fallback; simulation mode |
| Architectural scope creep | High | Medium | Strict WP gates; Founder approval for scope changes |

---

## 5. TIMELINE SUMMARY

| Week | Work Packages | Key Milestones |
|------|---------------|----------------|
| **1** | WP-001, WP-002 | Baseline frozen; critical security fixed |
| **2** | WP-003, WP-004 | S2 LawGic + S3 Retribution restored |
| **3-4** | WP-005 | Sector architecture migrated; 4 executables building |
| **4-5** | WP-006 | Mesh transport integrated; encrypted mesh |
| **5-6** | WP-007 | Advanced capabilities; hardening complete |
| **6+** | Validation | Full test suite; security audit; Founder review |

---

## 6. RESOURCE REQUIREMENTS

| Resource | Quantity | Purpose |
|----------|----------|---------|
| **Engineering** | 2-3 FTE | Core restoration, migration, hardening |
| **Security Review** | 1 FTE (part-time) | WP-002, WP-007 validation |
| **Hardware** | 2 ARM64 + 1 GPU | Per FD-008; native build/test |
| **CI/CD** | GitHub Actions / GitLab CI | Automated build/test on `w4-reconstruction` |
| **Founder Reviews** | 2-3 sessions | FD decisions + final handoff |

---

*Prepared by: PEU-P4-000 Reconstruction Agent*  
*Date: 2026-12-05*  
*Authority: Founder — Juan Jaime Rivera Zamorano*  
*File: `/root/FlowStation-CommandCenter/repos/AI-FlowStation/docs/missions/PEU-P4-000/RECONSTRUCTION_WORK_PACKAGES.md`*