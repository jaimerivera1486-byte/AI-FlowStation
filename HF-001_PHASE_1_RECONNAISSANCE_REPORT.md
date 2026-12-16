# HF-001 — HUBBER FLEX INTELLIGENT WORKFLOW ENGINE

**Mission:** HF-001 — Hubber Flex Intelligent Workflow Engine  
**Product:** FlowStation Main — Hubber Flex (repository intelligence, mission staging, twin-desk workflow)  
**Agent:** OpenCode (Execution Agent)  
**Authority:** Founder / Operator  
**Date:** Mon Dec 14 2026  
**Phase:** PHASE 1 — Read-only repository and architecture reconnaissance (NO implementation performed)  
**Status:** RECONNAISSANCE COMPLETE — ARCHITECTURE & BUILD PLAN REPORT  
**Classification:** VERIFIED / IMPLEMENTED / PARTIAL / INCOMPLETE / BLOCKED / PROPOSED  
**Governance:** Read-only reconnaissance. No commits, pushes, merges, deletes, publishes, enterprise-setting changes, or public exposure. No implementation performed in this phase.

---

## 1. EXECUTIVE SUMMARY

Hubber Flex does not yet exist anywhere in the repository. Confirmed by exhaustive search — zero matches for "hubber flex", "hubberflex", "hubber_flex", "workflow engine", or "twin desk" in source, markdown, or config files.

**Key finding:** HF-001 must build ON, not duplicate, substantial existing infrastructure:

1. **`workstation/correlation/`** — a four-sector, two-desk correlation engine (sector adapters, async event bus, fail-closed PEU auth, SQLite+JSONL record store, async TaskEngine, 10-test benchmark). Version `1.0.0-flowzone-001`.
2. **`command_deck/`** — FM-002 Command Deck with twin-desk analog (Desk A planning/activation via `tasks.py` TaskBoard; Desk B execution via `deck/ai.py` runs + `terminal.py` PTY). Includes `context.py` (explicit selection/provenance/redaction), `config.py` (path sandboxing), `system.py` (metrics/governance).
3. **PEU C++** (`src/peu/`) — TokenEngine HMAC-SHA256, ScrambleBoot, PredatorGate, fc_flow_core figure-8 topology, eight_cv 0.27s tick, LawGic Judge (Room 2), Sector 5 SIT (phantom terminal/coin/pinch).
4. **C++ Python bindings** in `build/` — `peu_adapter_python`, `operator_shell_python`, `execution_console_python` (sources missing; only `.so` artifacts).

**Critical gap:** The correlation engine's `Sector` Literal contains only `[peu, fc_flow, eightcv, monitus]` — **Sector 5 SIT is absent** and must be added per HF-001 Section D.

**No implementation performed.** This report establishes the baseline and prioritized build plan.

---

## 2. REPOSITORY STATE (READ-ONLY)

| Item | Value |
|------|-------|
| Repository | `/root/FlowStation-CommandCenter/repos/AI-FlowStation` |
| Branch | `review/fm-web-001-flow-mission-presentation` (uncommitted staged files present) |
| Last commit | `9f0d98f` D5: Preserve PEU reconstruction and WP4 evidence |
| Working tree | Staged + modified files (uncommitted) from prior sessions |
| Build toolchain | cmake 3.31.6, g++ 14.2.0, OpenSSL, GTest, nlohmann/json |
| Build status | Prior `make` completed 100% (burners, tests, native_ai, peu_bridge) |
| Python | 3.13 (venvs present) |

**No Hubber Flex / workflow engine / twin-desk workflow code exists.** Confirmed via grep across `.py`, `.md`, `.cpp`, `.hpp`, `.js`, `.ts`.

---

## 3. EXISTING INFRASTRUCTURE TO BUILD ON (DO NOT DUPLICATE)

### 3.1 Correlation engine — `workstation/correlation/`

| File | Purpose | Status |
|------|---------|--------|
| `contracts.py` | `Sector` Literal `[peu, fc_flow, eightcv, monitus]`; `Desk` Literal `[command, ai_ops]`; `EIGHT_PATHS`; `PERMISSION_POLICIES`; `Event`/`TaskRecord`/`SectorRegistration`/`InteractionResult` | IMPLEMENTED |
| `bus.py` | `AsyncEventBus` — dotted-topic pub/sub, wildcard, history (1000 max) | IMPLEMENTED |
| `auth.py` | `PEUAuthorization` — fail-closed gate wrapping `peu_adapter_python` | IMPLEMENTED |
| `adapters.py` | `BaseSectorAdapter` + `PEUSectorAdapter`, `FCFlowSectorAdapter`, `EightCVSectorAdapter`, `MonitusSectorAdapter` + `build_sector_adapters()` | IMPLEMENTED (4 sectors) |
| `records.py` | `RecordStore` — SQLite `flowzone.db` + JSONL `correlation_audit.jsonl` | IMPLEMENTED |
| `task_engine.py` | `TaskEngine` — asyncio loop thread, PEU auth first (fail-closed), error isolation, task persistence | IMPLEMENTED |
| `benchmark.py` | `FlowZoneBenchmark` — 10 tests, baseline vs optimized, real latency/RAM/CPU | IMPLEMENTED |
| `cpp_interop.py` | `CppInterop` — wraps `peu_adapter_python`, `operator_shell_python`, `execution_console_python` | IMPLEMENTED |
| `__init__.py` | version `1.0.0-flowzone-001` | IMPLEMENTED |

**Critical gap:** `Sector` Literal and `SECTOR_REGISTRY` contain only 4 sectors — **Sector 5 SIT is absent** and must be added per HF-001 Section D (five-sector correlation).

**Verified:** All 8 modules import cleanly as `correlation.*` package (read-only test passed).

### 3.2 Command deck (twin-desk analog) — `command_deck/`

| Component | File | Purpose | Status |
|-----------|------|---------|--------|
| Entry | `command_deck/run.py` | port 8770, `--backend pty|native|auto` | IMPLEMENTED |
| Config | `deck/config.py` | `DeckConfig` — workspace layout, path sandboxing (`can_read_path`/`can_write_path`/`can_use_cwd`), `writable_repo_subdirs` | IMPLEMENTED |
| Context | `deck/context.py` | `ContextStore` — explicit selection, provenance, redaction, `build_bundle()` | IMPLEMENTED |
| Tasks | `deck/tasks.py` | `TaskBoard` — dependencies, cycle detection, `import_plan()` (preview vs apply), DESKS = architect/engineer/inspector/scribe/researcher/orchestrator | IMPLEMENTED |
| System | `deck/system.py` | `SystemService` — metrics, governance (PEU external), mission_view | IMPLEMENTED |
| Terminal | `deck/terminal.py` | real PTY (native `operator_shell_python` bindings + `pty` fail-safe) | IMPLEMENTED |
| Store/AI/HTTP | `deck/store.py`, `deck/ai.py`, `deck/httpd.py`, `deck/server.py` | persistence, AI desks, HTTP server | IMPLEMENTED |
| Workspace | `command_deck/workspace/` | notes, drawings, exports, missions, ai/desks, audit, context | IMPLEMENTED |

**Relevance to HF-001:** `command_deck` already implements a twin-desk pattern (Desk A = planning/activation via `TaskBoard` + mission intake; Desk B = execution/verification via AI runs + terminal). HF-001's twin desk (Desk A planning/activation, Desk B execution/verification) is a close analog. HF-001 should unify with or extend `command_deck` rather than build a parallel twin-desk system.

### 3.3 PEU C++ authorization — `src/peu/`

| Component | File | Purpose | Status |
|-----------|------|---------|--------|
| Auth flow | `src/peu/src/auth/auth_flow.cpp/.hpp` | auth flow | IMPLEMENTED |
| Judge bridge | `src/peu/src/auth/judge_bridge.cpp/.hpp` | Room 2 LawGic bridge | IMPLEMENTED |
| Token | `src/peu/src/burners/token.cpp` | TokenEngine HMAC-SHA256 FlexToken | IMPLEMENTED |
| ScrambleBoot | `src/peu/src/burners/scramble_boot.cpp` | mesh rotation (init/rotate/halt, WAR mode) | IMPLEMENTED |
| PredatorGate | `src/peu/src/burners/predator_gate.cpp` | token enforcement (FAIL_EXPIRED/FAIL_SIGNATURE/FAIL_ROOM/FAIL_FUEL) | IMPLEMENTED |
| Buzzkill | `src/peu/src/burners/buzzkill.cpp` | enforcement tiers | IMPLEMENTED |
| ERM | `src/peu/src/burners/erm.cpp` | evidence scoring | IMPLEMENTED |
| FuelFlow | `src/peu/src/burners/fuel_flow.cpp` | energy regulation | IMPLEMENTED |
| GateStats | `src/peu/src/burners/gate_stats.cpp` | hit/miss, WARNING/CRITICAL/NOMINAL | IMPLEMENTED |
| FCFlowCore | `src/peu/src/core/fc_flow_core.cpp` | figure-8 token topology | IMPLEMENTED |
| 8CV | `src/peu/src/core/eight_cv.cpp` | 0.27s tick, 6 rooms × 300 energy | IMPLEMENTED |
| LawGic | `src/peu/src/rooms/room2_lawgic/` | Room 2 Judge, 1457 lines | IMPLEMENTED |
| Room 0 | `src/peu/src/room0/` | Sovereign Fuel / SOC | IMPLEMENTED |
| Sector 5 SIT | `src/peu/src/rooms/room5_sit/sit.{cpp,hpp}` | phantom terminal, coin forge, pinch defense | IMPLEMENTED |

**Gaps:** `av_in/av_out/turf/withholding` are 0-byte stubs. Rooms 1, 3, 4 are stubs/not implemented.

---

## 4. BINDING / NATIVE AVAILABILITY MATRIX

| Binding | Source in tree? | Compiled `.so` in `build/`? | Wrapped by cpp_interop? |
|---------|-----------------|----------------------------|-------------------------|
| `peu_adapter_python` | ❌ MISSING | ✅ `peu_adapter_python*.so` | ✅ |
| `operator_shell_python` | ❌ MISSING | ✅ `operator_shell_python*.so` | ✅ |
| `execution_console_python` | ❌ MISSING | ✅ `execution_console_python*.so` | ✅ |
| `memory_bank_python` | ❌ NOT FOUND | ❌ NOT FOUND | ❌ |
| `triage` (Monitus) | ❌ NOT FOUND | ❌ NOT FOUND | ❌ |

**Implication:** HF-001's PEU authorization can be PEU-backed (via `peu_adapter_python`). FC-FLOW, 8CV, Monitus adapters report `cpp_backed=False` (no native backing) — HF-001 must document this and not simulate sector capabilities (per Section D: "Do not simulate missing sector capabilities").

---

## 5. HF-001 REQUIREMENTS vs EXISTING INFRASTRUCTURE

| HF-001 Requirement | Existing Equivalent | Gap |
|-------------------|---------------------|-----|
| A.1 Authorized repo/dir discovery | `command_deck/deck/gitutil.py` (GitService), `config.py` path sandboxing | PARTIAL — needs file intelligence layer |
| A.2 File classification & metadata indexing | None | MISSING |
| A.3 Project/dependency relationship mapping | None | MISSING |
| A.4 Logical file organization/collections | None | MISSING |
| A.5 Mission workspace staging | `command_deck/workspace/` + `DeckConfig.ensure_layout()` | PARTIAL |
| A.6 Approved file transfer between workspaces | None | MISSING |
| A.7 Version tracking & recovery | `flow_lock.py` (Phase 1 Forge/Lock) in Sovereign_FC_FLOWStation | PARTIAL |
| A.8 Context packaging for AI helpers | `command_deck/deck/context.py` `build_bundle()` | PARTIAL — exists, reusable |
| A.9 File integrity verification | None | MISSING |
| A.10 Search across authorized spaces | None | MISSING |
| B. Desk A planning/activation | `command_deck/deck/tasks.py` TaskBoard + `system.py` mission_view | PARTIAL — reusable |
| B. Desk B execution/verification | `command_deck/deck/ai.py` + `terminal.py` PTY | PARTIAL — reusable |
| C. Process ID / mission ID / status queue | `correlation/task_engine.py` TaskRecord + `command_deck/deck/tasks.py` | PARTIAL |
| D. Five-sector correlation | `correlation/` engine (4 sectors; SIT missing) | BLOCKED — SIT must be added |
| E. Room Zero interface | `command_deck/` static HTML + `workstation/` SPA | PARTIAL — needs Hubber Flex views |
| F. Performance testing | `correlation/benchmark.py` FlowZoneBenchmark | PARTIAL — reusable pattern |
| G. Security/governance | `correlation/auth.py` PEUAuthorization (fail-closed), `config.py` sandboxing | PARTIAL — reusable |

---

## 6. GAPS & BLOCKING ITEMS

| ID | Gap | Severity | Classification |
|----|-----|----------|----------------|
| G-01 | Sector 5 SIT absent from correlation `Sector` Literal / `SECTOR_REGISTRY` / `EIGHT_PATHS` | CRITICAL | BLOCKED (must be added before five-sector correlation) |
| G-02 | `peu_adapter_python` / `execution_console_python` binding sources missing (only `.so`) | HIGH | BLOCKED |
| G-03 | Monitus source missing (only `.o` artifact); `triage` binding absent | HIGH | BLOCKED |
| G-04 | `memory_bank_python` binding absent (8CV native not detected) | MEDIUM | INCOMPLETE |
| G-05 | No file intelligence / classification / indexing layer | HIGH | MISSING |
| G-06 | No file integrity verification (hash chain) | MEDIUM | MISSING |
| G-07 | No approved cross-workspace file transfer | MEDIUM | MISSING |
| G-08 | Hubber Flex package does not exist | CRITICAL | MISSING |
| G-09 | Two overlapping desk implementations (`workstation/` vs `command_deck/`) — unify or pick one | MEDIUM | PROPOSED |
| G-10 | No Hubber Flex benchmarks (indexing/prep/transfer/recovery latency) | MEDIUM | PROPOSED |

---

## 7. HF-001 TARGET ARCHITECTURE (PROPOSED)

**Hubber Flex = File Intelligence + Twin-Desk Workflow + Five-Sector Correlation + Room Zero Interface.**

```
OPERATOR (Room Zero / Command Desk)
    │
    ├─ Hubber Flex File Intelligence (read-only virtual index first)
    │   ├─ discovery & classification
    │   ├─ dependency mapping
    │   ├─ collections / staging
    │   ├─ integrity verification (SHA-256)
    │   └─ context packaging for AI helpers
    │
    ├─ Desk A — Planning & Activation
    │   ├─ mission intake & requirements
    │   ├─ file selection & dependency planning
    │   ├─ resource estimation
    │   ├─ execution plan generation (preview → operator approval)
    │   └─ monitoring & review
    │
    └─ Desk B — Execution & Verification
        ├─ approved step execution
        ├─ builds & tests (real PTY via operator_shell bindings)
        ├─ log/output capture
        ├─ failure reporting
        └─ evidence return to Desk A
    │
    FIVE-SECTOR CORRELATION (peu, fc_flow, eightcv, monitus, sit)
    │   ├─ PEU: authorization (fail-closed)
    │   ├─ FC-FLOW: routing/orchestration
    │   ├─ 8CV: memory reuse/resource optimization
    │   ├─ Monitus: monitoring/diagnostics/evidence
    │   └─ SIT: inspect & integrate verified responsibilities
    │
    ROOM ZERO INTERFACE (expose Hubber Flex via Tecuani Force Sector Operations)
```

**Authority rules (must be preserved):**
- Virtual organization & indexing BEFORE any physical file operation.
- Never silently move, overwrite, rename, or delete original files.
- PEU permission checks on all privileged operations; fail-closed.
- Workspace isolation; explicit file-operation authorization.
- Audit logs; credential protection; recoverable operations.
- No automatic public network exposure; localhost-only.
- Do not overwrite existing FlowStation components.
- Do not simulate missing sector capabilities (Section D).

---

## 8. PRIORITIZED BUILD PLAN (READ-ONLY THIS PHASE; IMPLEMENTATION REQUIRES FOUNDER APPROVAL)

Milestones are PROPOSED — none implemented. Each requires reproducible tests + evidence before completion.

| # | Milestone | Deliverable | Depends On | Classification |
|---|-----------|-------------|------------|----------------|
| HF-001a | Desk unification decision | Choose `command_deck` or `workstation/` as twin-desk foundation; document rationale | G-09 | PROPOSED |
| HF-001b | Sector 5 SIT correlation | Add `sit` to `Sector` Literal, `SECTOR_REGISTRY`, `EIGHT_PATHS`; build `SITSectorAdapter` | G-01 | PROPOSED |
| HF-001c | Binding source recovery | Restore `peu_adapter_python` / `execution_console_python` source (or document binary-only) | G-02 | PROPOSED (BLOCKED) |
| HF-001d | File intelligence engine | Discovery, classification, metadata indexing, dependency mapping, collections | G-05 | PROPOSED |
| HF-001e | Mission staging & context packaging | Workspace staging, context bundles for AI helpers, integrity verification | G-05, G-06, A.8 | PROPOSED |
| HF-001f | Twin-desk planning & execution | Desk A plan generation (preview→approve), Desk B execution (real PTY) + verification | B, C | PROPOSED |
| HF-001g | Five-sector integration | Wire all 5 sectors through adapters + TaskEngine; verify fail-closed auth | HF-001b, D | PROPOSED |
| HF-001h | Room Zero interface | Hubber Flex views in Room Zero (workspace selector, explorer, desk activity, timeline, staging, dependency viz, controls, evidence/benchmarks) | E | PROPOSED |
| HF-001i | Performance benchmarks | Indexing/prep/transfer/recovery latency; baseline manual vs Hubber Flex | F, G-10 | PROPOSED |
| HF-001j | Release candidate + verified report | Functional engine + tests + measurements + architecture doc | all above | PROPOSED |

**Suggested execution order:** HF-001a → HF-001b → HF-001d → HF-001e → HF-001f → HF-001g → HF-001h → HF-001i → HF-001j, with HF-001c as an unblocking item requiring founder decision.

---

## 9. PERFORMANCE & VALIDATION APPROACH (REPRODUCIBLE, NO FABRICATED TELEMETRY)

Per HF-001 Section F — all measurements real, none fabricated:

- **File indexing time** — timed walk + classify of authorized project trees.
- **Workspace preparation time** — staged workspace creation + context bundle assembly.
- **Memory overhead** — `resource.getrusage(RUSAGE_SELF)` before/after indexing.
- **CPU consumption** — `ru_utime`/`ru_stime` delta per operation.
- **File transfer integrity** — SHA-256 hash chain before/after approved transfer.
- **Context retrieval latency** — context bundle build + retrieval time.
- **Process execution latency** — task start→completion via `TaskRecord.latency_ms`.
- **Recovery & rollback** — version-tracked file operation reversal timing.
- **Twin-desk coordination overhead** — Desk A→Desk B handoff latency.

**Baseline vs Hubber Flex:** identical workloads run manually vs via Hubber Flex; compare in Markdown + JSON report (pattern from `correlation/benchmark.py`).

---

## 10. SECURITY & GOVERNANCE NOTES

- PEU authorization fail-closed (`correlation/auth.py` `PEUAuthorization.check`: deny when PEU not ready/unavailable).
- Context engine redacts secrets before leaving workspace (`command_deck/deck/context.py` `build_bundle`, `redact_secrets`); sensitive items require explicit per-request `allow_sensitive`.
- `DeckConfig` path sandboxing restricts reads/writes to workspace + repo; `writable_repo_subdirs` limited to {reports, docs, command_deck/workspace}.
- Command deck binds to `127.0.0.1` only (no public exposure).
- Access key token; no credentials in source.
- Virtual index first; physical operations only with explicit operator approval; recoverable file operations.
- No commits/pushes/deploys in this phase.

---

## 11. DELIVERABLES & NEXT STEPS

**This report** (`HF-001_PHASE_1_RECONNAISSANCE_REPORT.md`) establishes:
1. ✅ Hubber Flex does not exist — confirmed zero matches
2. ✅ Existing infrastructure to build on (correlation engine, command deck, PEU)
3. ✅ Binding/native availability matrix
4. ✅ Requirements-to-existing mapping (9 gaps identified)
5. ✅ Target architecture (file intelligence + twin desk + five-sector + Room Zero)
6. ✅ Prioritized build plan (HF-001a–j)

**Next step (requires founder approval):** Proceed to implementation beginning with HF-001a (desk unification) and HF-001b (Sector 5 SIT correlation). Address BLOCKED items G-01/G-02/G-03 via founder decision (recover source vs. document as binary-only).

**No repository files were modified in this phase.** All findings read-only. Awaiting founder direction.

---

**End of HF-001 Phase 1 reconnaissance report.**
