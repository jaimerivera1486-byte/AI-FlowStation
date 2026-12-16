# RZ-001 — Room Zero: Prioritized Working Build Plan

**Mission:** RZ-001 | **Priority:** Founder Directive | **Branch:** `review/fm-web-001-flow-mission-presentation` | **Commit:** `9f0d98f5119acaaadab679f110a5dd6ed0e01f34` | **Repo:** `AI-FlowStation`  
**Date:** Mon Dec 14 2026 | **Status:** Plan only — no modifications, no commits, no exposure without founder approval

---

## 0. Governing Constraints (founder control)

- Read-only reconnaissance first; preserve all existing implementations and historical evidence.
- **No commits, pushes, merges, deletions, publication, enterprise-settings changes, or service exposure** without explicit founder approval.
- Do not duplicate native C++ engine logic in Python; adapt around verified bindings, degrade gracefully when absent.
- Fail-closed PEU authorization on every privileged interaction path.
- No automatic public network exposure; no mock functionality represented as complete.
- All benchmark numbers must come from reproducible real measurements.

---

## 1. Build Sequence (prioritized)

### Phase A — Wire Sector 5 SIT into the correlation engine (BLOCKER for five-sector RZ-001)
SIT is the only sector missing from the correlation registry. This is the highest priority because RZ-001 explicitly requires five sectors and "inspect and preserve Sector 5 SIT's actual implementation."

**A1. Extend `workstation/correlation/contracts.py`**
- Add `"sit"` to the `Sector` literal.
- Add `SectorRegistry["sit"]` entry: name "Sector 5 SIT", responsibility "Inspection, preservation, threat containment, phantom honeypot, coin forge, pinch defense, intel feed".
- Add `sit.command` and `sit.ai_ops` to `Path` literal and `EIGHT_PATHS` (→ 10 paths).
- Add `PERMISSION_POLICIES` for `sit.command` (operator inspection, fail-closed) and `sit.ai_ops` (ai read-only intel query, fail-closed).

**A2. Add `SITSectorAdapter` to `workstation/correlation/adapters.py`**
- Extends `BaseSectorAdapter` with sector `"sit"`.
- Capabilities: `phantom_terminal`, `coin_forge`, `pinch_defense`, `blackout`, `room3_blackseal_tag`, `room2_intel_feed`, `heartbeat`, `rat_registry`, `metrics`.
- `cpp_backed()` → `False` (no `sit_python` binding exists; do not invent one). Degrades to a read-only status/metrics adapter that exposes SIT's defined responsibilities without spawning sockets (preserve, don't activate the honeypot listener).
- `_execute` handles: `diagnostics` (return SIT metrics/defined responsibilities), `status` (rats, blacklist, coin rotations, blackout mode), `intel_feed` (query Room 2 intel log read-only). No socket binding, no port binding — read-only preservation.

**A3. Register SIT in `TaskEngine.start()` / `build_sector_adapters()`**
- Add `"sit": SITSectorAdapter()` to `build_sector_adapters()` so it registers on the bus and appears in `/api/correlation/sectors`.

**A4. Expose SIT in the server `interact` endpoint**
- Allow `sector="sit"` in `/api/correlation/interact` validation (currently restricted to peu/fc_flow/eightcv/monitus).

**Acceptance (A):** `/api/correlation/sectors` returns 5 sectors including `sit`; `/api/correlation/paths` returns 10 paths; a `sit.command` task completes and is persisted to `flowzone.db` + audit journal; no ports are bound by the adapter.

---

### Phase B — Connect native C++ bindings for 8CV and Monitus (quality improvement)
Currently 8CV and Monitus degrade to Python in-memory. RZ-001 wants the actual implementations preserved and used where available.

**B1. Verify whether `memory_bank_python` and `triage_python` can be built**
- Inspect `build/` CMake configuration for 8CV/memory-bank and triage targets.
- If source + CMake targets exist, build them (local, no commit). If not, document that no native binding source is present and keep the graceful Python degradation.

**B2. Update `EightCVSectorAdapter.cpp_backed()` and `MonitusSectorAdapter.cpp_backed()`**
- Return `True` only when the corresponding binding is importable; otherwise `False` with graceful in-memory fallback (current behavior).

**Acceptance (B):** 8CV/Monitus `cpp_backed` accurately reflects binding availability; no crash when binding absent.

---

### Phase C — Wire the Division 5 mission registry into correlation tasks (universal mission engine)
RZ-001 requires mission intake, intended-vs-implemented comparison, hypothesis generation, execution plans, and persistent evidence.

**C1. Persist RZ-001 mission in `mission_station/registry.py`**
- Register mission `RZ-001` with objectives, acceptance criteria, and evidence references (this report, build plan, source paths).
- Use `MissionRegistry.register()`; optionally persist to JSON.

**C2. Record each correlation interaction against the mission**
- Extend task records / audit entries to carry `mission_id` so all sector↔desk work is attributable to RZ-001.

**C3. Add intended-vs-implemented comparison endpoint**
- Read-only comparison endpoint that lists a sector's declared responsibility (from `SECTOR_REGISTRY`/SIT header docs) vs. its observed behavior (adapter output + audit evidence). No fabrication.

**Acceptance (C):** Mission RZ-001 registered; interaction audit entries reference the mission; comparison endpoint returns declared vs. observed per sector.

---

### Phase D — Benchmark & validate the five-sector system (reproducible)
RZ-001 requires reproducible tests: startup latency, RAM/CPU, event throughput, correlation latency, cache hit rate, baseline vs optimized, failure detection/recovery, five-sector synchronization.

**D1. Extend `FlowZoneBenchmark` to cover Sector 5 SIT**
- Add `sit_sector_registration`, `sit_intel_feed_preservation`, `sit_no_socket_activation` (verify adapter does not bind ports) tests.
- Keep the 10 existing tests; all real measurements, baseline vs optimized.

**D2. Run benchmark and save raw + markdown report**
- `/api/correlation/benchmark/run` → `workstation/shared/benchmark/flowzone_benchmark_raw.json` + `.md`.
- Verify all 5 sectors appear healthy; PEU fail-closed enforced; SIT task completes without port binding.

**Acceptance (D):** Benchmark report exists with real measurements; five-sector synchronization demonstrated; no fabricated telemetry.

---

### Phase E — UI surface (Room Zero visual identity)
RZ-001 specifies obsidian-black foundation, metallic gold command architecture, turquoise active-flow, magenta AI, amber warnings, red critical states, responsive/touchscreen layout, state-driven color transitions.

**E1. Update `workstation/index.html` + `app.css` + `app.js`**
- Rebrand header to "TECUANI FORCE SECTOR OPERATIONS — Room Zero" with the five-sector color palette.
- Add a five-sector command strip (replacing/extending the current four-sector strip) showing per-sector health, cpp_backed status, and active-flow color.
- Add Sector 5 SIT panel (read-only metrics: rats, blacklist, coin rotations, blackout).
- Touchscreen-friendly controls; mission status pill showing RZ-001.

**Acceptance (E):** UI loads, five sectors visible with state-driven colors, SIT panel read-only, responsive layout preserved.

---

## 2. Definition of Done (verifiable, no exposure)

All of the following must hold **without** binding listening ports, without exposing services publicly, and without any git commit:

1. `/api/correlation/sectors` returns exactly 5 sectors: peu, fc_flow, eightcv, monitus, sit.
2. `/api/correlation/paths` returns 10 interaction paths (5 sectors × 2 desks).
3. A `sit.command` task submits, completes, and is persisted in `flowzone.db` + `correlation_audit.jsonl` with a correlation ID.
4. PEU authorization remains fail-closed on every path (denied when PEU unavailable).
5. Benchmark raw + markdown report exist with real measurements; no fabricated numbers.
6. Mission RZ-001 registered in `mission_station` registry; audit entries carry mission attribution.
7. No new listening ports introduced by the SIT adapter (read-only preservation).
8. All existing FM-002 functionality (terminal, notepad, canvas, 6 desks, shared context) continues to work.

---

## 3. What must NOT be done (founder control)

- Do **not** build or activate the SIT phantom terminal listener (port 7777) or coin forge listener (port 7778) — those are C++ runtime concerns; the Python adapter preserves SIT read-only.
- Do **not** create a `sit_python` binding or claim C++ backing for SIT unless a verified binding source is found.
- Do **not** commit, push, merge, or publish any of the above changes.
- Do **not** expose `workstation/server.py` (port 8090) to any public network.
- Do **not** modify enterprise settings or expose services without explicit founder approval.

---

## 4. Deliverables

1. `RZ-001_ARCHITECTURE_AND_IMPLEMENTATION_REPORT.md` — this report's companion (already written): baseline mapping, gaps, evidence locations.
2. `RZ-001_PRIORITIZED_BUILD_PLAN.md` — this document.
3. Upon founder approval, implement Phase A first (Sector 5 SIT wiring), then B–E in order, verifying each phase against its acceptance criteria before proceeding.
