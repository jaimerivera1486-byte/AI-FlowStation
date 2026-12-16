# RZ-001 — Room Zero: Tecuani Force Sector Operations
## Architecture & Implementation Report

**Mission:** RZ-001 | **Priority:** Founder Directive | **Branch:** `review/fm-web-001-flow-mission-presentation` | **Commit:** `9f0d98f5119acaaadab679f110a5dd6ed0e01f34` | **Repo:** `AI-FlowStation`  
**Date:** Mon Dec 14 2026 | **Status:** Read-only reconnaissance — no modifications, no commits, no exposure

---

## 1. Executive Summary

Room Zero (RZ-001) is the unified operational environment energized by five correlated sectors:
1. Sovereign PEU — authority, permissions, enforcement
2. FC-FLOW — orchestration, event routing, correlation
3. 8CV — memory reuse, resource optimization, contextual intelligence
4. Monitus — live observation, diagnostics, evidence
5. Sector 5 SIT — inspect and preserve its actual implementation

**Finding:** A substantial foundation already exists: the FM-002 unified workstation (real PTY terminal, Markdown notepad, Stylo canvas, six AI helper desks, shared context engine) plus the FLOW-ZONE-001 correlation engine (four-sector, two-desk, eight-path interaction bus with PEU fail-closed authorization, SQLite+JSONL audit, and a reproducible benchmark harness). **Sector 5 SIT is the one missing piece** — it exists as real C++ in `src/peu/src/rooms/room5_sit/` but is not registered in the correlation engine, has no adapter, no permission policy, and no Python binding.

All claims below are traceable to actual source paths and the current commit.

---

## 2. Five-Sector Mapping (evidence-backed)

| Sector | Role | Actual implementation | Native binding built? | Correlation status |
|---|---|---|---|---|
| Sovereign PEU | Authority, permissions, enforcement | `src/peu/` (`peu_adapter_python`, `auth/`, `judge_bridge/`, `burners/`, `core/`) | `peu_adapter_python` ✓ | Registered ✓ (`peu`) |
| FC-FLOW | Orchestration, routing, correlation | `src/peu/src/core/fc_flow_core.cpp` (figure-8 token flow) | `execution_console_python` ✓ | Registered ✓ (`fc_flow`) |
| 8CV | Memory reuse, resource optimization | `src/peu/src/core/eight_cv.cpp` (0.27s tick, 6-room energy) | `memory_bank_python` ✗ (not built) | Registered ✓ (`eightcv`, degrades to in-memory) |
| Monitus | Observation, diagnostics, evidence | `intelligence_feed/feed.py`, `memory_depot/depot.py` | `triage_python` ✗ (not built) | Registered ✓ (`monitus`, degrades) |
| Sector 5 SIT | Phantom honeypot, coin forge, pinch defense, intel feed | `src/peu/src/rooms/room5_sit/sit.cpp` + `sit.hpp` | **None — no binding exists** | **✗ MISSING from correlation engine** |

**Sector 5 SIT details** (from `sit.hpp` / `sit.cpp`):
- Mission: receive escalations from Room 4 AiZone; execute phantom terminal honeypot; coin forge (cryptographic token rotation); pinch defense (rate-limit → blackout); tag Room 3 BLACKSEAL; feed intel to Room 2 Judge.
- Phantom terminal: fake Ubuntu shell on port 7777; logs every command to Room 2; trip wire on destructive/escalation commands.
- Coin forge: 32-byte entropy token rotation on port 7778 (`CMD:FETCH_COIN`, `CMD:ROTATE`).
- Pinch defense: 10 requests in 3 seconds → BLACKOUT + blacklist + Room 3 tag.
- Room 2 intel feed via UNIX socket (`SOVEREIGN_SOCK_ROOM_2`); Room 3 blackseal via `SOVEREIGN_SOCK_ROOM_3`; heartbeat beacon to Room 0 FUEL hub on port 5555 (`PORT_ROOM_0`).
- Metrics: rats trapped/dropped, commands logged, room3 tags, room4 escalations, coin rotations, pinch blackouts, intel reports sent.

---

## 3. Existing Correlation Engine — FLOW-ZONE-001 (what is built)

Located in `workstation/correlation/`, served by `workstation/server.py` on port 8090.

### 3.1 Contracts (`correlation/contracts.py`)
- `Sector = Literal["peu", "fc_flow", "eightcv", "monitus"]` — **only 4 sectors; SIT absent**
- `Desk = Literal["command", "ai_ops"]` — Desk 01 Command, Desk 02 AI Ops
- `EIGHT_PATHS` — 8 sector↔desk paths (4 sectors × 2 desks)
- `SECTOR_REGISTRY`, `DESK_REGISTRY`, `PERMISSION_POLICIES` (per-path policy with `requires_peu` / `fail_closed`)
- `Event`, `TaskRecord`, `SectorRegistration`, `InteractionResult` typed dataclasses

### 3.2 Authorization (`correlation/auth.py`)
- `PEUAuthorization` — fail-closed gate wrapping `peu_adapter_python` (STUB mode). If PEU is not ready/available → all checks `allowed=False`.
- Each path maps to a PEU operation `"{sector}.{desk}"`.

### 3.3 Adapters (`correlation/adapters.py`)
Four adapters: `PEUSectorAdapter`, `FCFlowSectorAdapter`, `EightCVSectorAdapter`, `MonitusSectorAdapter`. Each wraps verified C++ bindings via `cpp_interop` and never duplicates native logic. **No SIT adapter exists.**

### 3.4 Task engine, bus, records (`correlation/task_engine.py`, `bus.py`, `records.py`)
- `TaskEngine` — asyncio event loop on a daemon thread; routes each interaction through PEU auth then the sector adapter; error isolation per task.
- `AsyncEventBus` — typed event bus with wildcard topics and history.
- `RecordStore` — SQLite (`workstation/shared/flowzone.db`) task table + events table + immutable JSONL audit journal (`workstation/shared/correlation_audit.jsonl`).

### 3.5 Benchmark (`correlation/benchmark.py`)
- `FlowZoneBenchmark` — 10 reproducible tests (baseline vs optimized): sector registration, desk connectivity, eight interaction paths, task routing, shared context, 8CV memory retrieval, PEU permission enforcement, Monitus diagnostics, failure recovery, concurrent execution.
- Real measurements only (latency, RAM, CPU, throughput, cache hits, errors, recovery_ms). No fabricated numbers.
- Outputs `workstation/shared/benchmark/flowzone_benchmark_raw.json` + `flowzone_benchmark_report.md`.

### 3.6 Server API (`workstation/server.py`)
- Terminal: real PTY via `operator_shell_python` (`forkpty()`)
- Notepad, canvas, shared context, six AI desks (graceful degradation: no provider → `ai_used: false`)
- Correlation API: `/api/correlation/{status,sectors,desks,paths,tasks,audit,stats,benchmark/report,benchmark/run,interact,paths}`
- `interact` validates sector ∈ {peu, fc_flow, eightcv, monitus} and desk ∈ {command, ai_ops} — **SIT rejected**.

---

## 4. Gaps vs. RZ-001 Requirements

| RZ-001 requirement | Current state | Gap |
|---|---|---|
| Five sectors (PEU, FC-FLOW, 8CV, Monitus, SIT) | 4 sectors registered; SIT absent | Add Sector 5 SIT adapter + registration |
| Sector 5 SIT "preserve its actual implementation" | C++ exists, not exposed to correlation | Build SIT adapter wrapping `sit.cpp` semantics (no new native binding required; adapt via C++ interop or read-only status) |
| Desk 01 Human Command + Desk 02 AI Ops | Both exist in workstation | None |
| Shared context explicit/permission-aware/auditable | `shared_context.json`, provenance log | None |
| Universal mission engine (intake, observation, correlation, analysis, intended-vs-implemented, hypothesis, plans, authorization gates, testing, evidence) | Correlation engine provides interaction + audit + benchmark; mission intake/registry exists in `mission_station/registry.py` | Wire mission registry into correlation tasks |
| Reproducible benchmarking | `FlowZoneBenchmark` (10 tests) | None |
| PEU authorization, fail-closed | Implemented | None |
| No destructive ops without approval | Design rule in server.py | None |

**Critical gap:** Sector 5 SIT is not part of the correlation engine. The `Path` literal, `SECTOR_REGISTRY`, `EIGHT_PATHS`, `PERMISSION_POLICIES`, and `adapters.py` all exclude `sit`. The `interact` endpoint rejects `sector="sit"`.

**Secondary gap:** 8CV and Monitus lack native Python bindings (`memory_bank_python`, `triage_python` not built). Their adapters degrade gracefully to Python in-memory implementations — functional but not C++-backed.

---

## 5. Supporting Evidence Locations

- C++ sector sources: `src/peu/src/core/eight_cv.cpp`, `src/peu/src/core/fc_flow_core.cpp`, `src/peu/src/room0/room0.{cpp,hpp}` (Room 0: key vault, warrants, 3FA TOTP, war mode, SOC), `src/peu/src/rooms/room5_sit/sit.{cpp,hpp}` (Sector 5 SIT)
- Bindings built: `build/peu_adapter_python.*.so`, `build/operator_shell_python.*.so`, `build/execution_console_python.*.so`
- Workstation: `workstation/server.py`, `workstation/index.html`, `workstation/app.js`, `workstation/app.css`
- Correlation: `workstation/correlation/{contracts,adapters,task_engine,auth,bus,records,cpp_interop,benchmark}.py`
- Durable evidence: `workstation/shared/flowzone.db`, `workstation/shared/correlation_audit.jsonl`, `workstation/shared/benchmark/`
- Mission registry (Division 5): `mission_station/registry.py`; `memory_depot/depot.py`; `intelligence_feed/feed.py`

---

## 6. Conclusion

RZ-001's foundation is real and partially built: Desk 01/Desk 02, the shared context engine, real PTY terminal, and a four-sector correlation engine with PEU fail-closed authorization and reproducible benchmarking all exist and are verified functional (tested against `localhost:8090`). **The single blocking gap for the five-sector Room Zero architecture is Sector 5 SIT**, which exists as verified C++ but is absent from the correlation registry, adapter layer, permission policies, and interact endpoint. The build plan in the companion document addresses this first.
