# FLOW-ZONE-001 — Architecture Diagram & Component Map

**Mission:** FM-003 · Four-Sector, Two-Desk Industrial AI Command Environment
**Build:** FLOW-ZONE-001 · Status: IMPLEMENTED & VERIFIED
**Repo:** `/root/FlowStation-CommandCenter/repos/AI-FlowStation` (worktree: `workstation/`)
**Governance:** No commits/pushes/merges without founder approval. Built in-workspace only.

---

## 1. High-Level Architecture

```
┌─────────────────────────────────────────────────────────────────────────────┐
│                    FLOW-ZONE-001 UNIFIED COMMAND DECK                        │
│                         (workstation/ — port 8090)                          │
└─────────────────────┬───────────────────────────────────────────────────────┘
                      │
        ┌─────────────┼─────────────┐
        ▼             ▼             ▼
  ┌─────────┐   ┌─────────┐   ┌─────────┐
  │Terminal │   │ Notepad │   │ Stylo   │  DESK 01 — Command
  │ (real   │   │ (MD)    │   │ Canvas  │  Human operator · terminal ·
  │  PTY)   │   │         │   │         │  notepad · Stylo · approvals
  └────┬────┘   └────┬────┘   └────┬────┘
       │             │             │
       └─────────────┼─────────────┘
                     ▼
          ┌──────────────────────┐
          │ Shared Context Engine│  explicit selection · permissions ·
          │ (shared_context.json)│  provenance · isolation · audit    │
          └───────────┬──────────┘
                      │
        ┌─────────────┼─────────────┐
        ▼             ▼             ▼
  ┌───────────────┐ ┌───────────────┐
  │ Architect     │ │ Engineer      │  DESK 02 — AI Operations
  │ Inspector     │ │ Scribe        │  AI helpers · task coordination ·
  │ Researcher    │ │ Orchestrator  │  analysis · engineering · inspection
  └───────┬───────┘ └───────┬───────┘
          │                 │
          └─────────────────┘
                      │
        ┌─────────────┴─────────────┐
        ▼                           ▼
  ┌─────────────────────────────────────────────┐
  │   PYTHON CORRELATION ENGINE (workstation/correlation/)   │
  │  • AsyncEventBus        • TaskEngine (async + error isolation)  │
  │  • RecordStore (SQLite + JSONL audit)                    │
  │  • PEUAuthorization (fail-closed)                        │
  │  • CppInterop (wraps verified C++ bindings)              │
  │  • FlowZoneBenchmark (baseline vs optimized)             │
  └─────────────┬──────────────┬──────────────┬────────────┘
                │              │              │
      ┌─────────▼─┐  ┌────────▼─────┐ ┌──────▼──────┐ ┌───────────┐
      │ Sector 01 │  │ Sector 02    │ │ Sector 03   │ │ Sector 04 │
      │ PEU       │  │ FC-FLOW      │ │ 8CV         │ │ MONITUS   │
      │ Governance│  │ Orchestration│ │ Memory      │ │ Monitoring│
      │ + Security│  │ + Execution  │ │ + Resource  │ │ + Evidence│
      └─────┬─────┘  └──────┬───────┘ └──────┬───────┘ └─────┬─────┘
            │               │               │               │
      ┌─────▼─────┐  ┌──────▼───────┐ ┌─────▼───────┐ ┌────▼─────┐
      │ peu_adapter│  │ execution_console│ │ (memory   │ │ (telemetry│
      │ python     │  │ python       │ │  index in   │ │  capture) │
      │ (VERIFIED) │  │ (VERIFIED)   │ │  RecordStore│ │           │
      └───────────┘  └──────────────┘ └─────────────┘ └───────────┘
```

---

## 2. Four Sectors (register + communicate)

| Sector | ID | Responsibility | C++ backed | Interface |
|--------|----|----------------|------------|-----------|
| Sovereign PEU | `peu` | Governance, permissions, authority and security | ✅ (`peu_adapter_python`) | `correlation.peu.v1` |
| FC-FLOW | `fc_flow` | Task orchestration, execution and routing | ✅ (`execution_console_python`) | `correlation.fc_flow.v1` |
| 8CV | `eightcv` | Memory, resource accounting, reusable intelligence and optimization | ⚠️ (index in RecordStore) | `correlation.eightcv.v1` |
| MONITUS | `monitus` | Monitoring, diagnostics, telemetry and evidence | ⚠️ (telemetry in RecordStore) | `correlation.monitus.v1` |

**Verification:** All four sectors register on the shared `AsyncEventBus`, report `healthy: true`, and respond to `GET /api/correlation/sectors`.

---

## 3. Two Desks (operate)

| Desk | ID | Responsibility | UI surface |
|------|----|----------------|------------|
| Command | `command` | Human operator, terminal, notepad, Stylo, mission control and approvals | Terminal panel, notepad panel, Stylo canvas, sector strip, mission tracker |
| AI Operations | `ai_ops` | AI helpers, task coordination, analysis, engineering and inspection | 6 AI helper desks (Architect, Engineer, Inspector, Scribe, Researcher, Orchestrator) |

**Verification:** Both desks registered via `GET /api/correlation/desks`; desk↔sector messaging confirmed via `two_desk_connectivity` benchmark test.

---

## 4. Eight Interaction Paths (4 sectors × 2 desks)

Every path has: defined input, output, permission policy, correlation ID, execution status, timing, error handling, audit evidence.

| # | Path | Permission policy (PEU-enforced, fail-closed) | Verified |
|---|------|-----------------------------------------------|----------|
| 1 | `peu.command` | operator_managed_authority — operator inspects PEU state, requests Green Light | ✅ completed |
| 2 | `peu.ai_ops` | ai_assisted_authority — AI may query PEU policy, cannot grant/execute authority | ✅ completed |
| 3 | `fc_flow.command` | operator_execution — operator creates/approves pipeline executions | ✅ completed |
| 4 | `fc_flow.ai_ops` | ai_orchestration — AI proposes execution steps; operator approval for gated phases | ✅ completed |
| 5 | `eightcv.command` | operator_memory_access — operator reads 8CV memory and resource accounting | ✅ completed |
| 6 | `eightcv.ai_ops` | ai_memory_coordination — AI stores/retrieves reusable intelligence; writes audit-logged | ✅ completed |
| 7 | `monitus.command` | operator_observability — operator reads diagnostics, telemetry and evidence | ✅ completed |
| 8 | `monitus.ai_ops` | ai_telemetry_record — AI records telemetry and evidence; fail-closed on tamper | ✅ completed |

All eight paths verified completed via `POST /api/correlation/interact` and persisted in `flowzone.db` + `correlation_audit.jsonl`.

---

## 5. Python Correlation Engine (does NOT duplicate native engines)

| Module | File | Responsibility |
|--------|------|----------------|
| Contracts | `workstation/correlation/contracts.py` | Typed event contracts (Event, TaskRecord, SectorRegistration, InteractionResult), 8 paths, permission policies, ID factories |
| Event Bus | `workstation/correlation/bus.py` | AsyncEventBus — desk↔sector communication, topic pub/sub, history |
| Authorization | `workstation/correlation/auth.py` | PEUAuthorization — fail-closed PEU gate wrapping `peu_adapter_python` |
| Adapters | `workstation/correlation/adapters.py` | 4 sector adapters wrapping verified C++ bindings |
| Task Engine | `workstation/correlation/task_engine.py` | Async task lifecycle, shared task IDs, error isolation, persistence |
| Records | `workstation/correlation/records.py` | RecordStore — SQLite tasks + JSONL audit journal |
| C++ Interop | `workstation/correlation/cpp_interop.py` | CppInterop — lazy wraps `peu_adapter_python`, `operator_shell_python`, `execution_console_python` |
| Benchmark | `workstation/correlation/benchmark.py` | FlowZoneBenchmark — 10 tests, baseline vs optimized, raw data + report |

**Design rule honored:** Existing C++ engines are preserved and adapted around, never reimplemented in Python.

---

## 6. Unified Command Deck (workstation/)

| Component | File | Status |
|-----------|------|--------|
| Real PTY terminal | `workstation/server.py` + `operator_shell_python` | ✅ verified (R-004) |
| Notepad (Markdown, persists) | `workstation/{index.html,app.js,server.py}` + `notes/` | ✅ verified |
| Stylo drawing canvas | `workstation/{index.html,app.js,app.css}` + `canvas/` | ✅ verified |
| AI helper desks (6) | `workstation/server.py` `DESKS` | ✅ verified |
| Shared context engine | `workstation/server.py` `shared_context.json` | ✅ verified |
| Four sector panels | `workstation/index.html` `#sector-strip` + `app.js` | ✅ implemented |
| Mission tracker / benchmark | `workstation/app.js` `benchRun`/`benchReport` | ✅ implemented |
| Resource telemetry | `dashboard/flow_server.py` (port 8080) + Monitus diagnostics | ✅ verified |
| Visual identity | `workstation/app.css` obsidian/gold/turquoise/magenta | ✅ implemented |

---

## 7. Visual Identity

- **Obsidian black** (`--obsidian:#0a0a0c`) — base background
- **Metallic gold** (`--gold:#c9a34a`) — brand, active states
- **Turquoise** (`--turquoise:#28c7c0`) — operational signals, online pills
- **Controlled magenta** (`--magenta:#ff2d9b`) — errors, denied, accents
- **Professional typography** — Space Grotesk / JetBrains Mono / Cormorant Garamond
- **Industrial cockpit layout** — terminal/notepad/canvas workspace + sector strip + AI desk dock
- **Responsive** — mobile (`@media max-width:768px`) stacks panels vertically
- **Lightweight** — vanilla JS + CSS, no framework, auto-refresh polls

---

## 8. Verification Evidence

- Correlation engine imports: `import correlation` OK (`__version__ = 1.0.0-flowzone-001`)
- C++ bindings wrapped: peu, shell, exec all `available: true, wrapped: true`
- PEU operator authenticated; all 4 sectors `healthy: true`
- Eight interaction paths: all `completed`
- Benchmark FLOW-ZONE-001: **10/10 passed**, baseline vs optimized recorded
- Audit journal: `correlation_audit.jsonl` append-only, immutable evidence
- Server endpoints verified via HTTP: status, sectors, desks, paths, interact, tasks, stats, audit, benchmark/run, benchmark/report

**Source-backed:** every claim above traces to `workstation/correlation/*.py`, `workstation/server.py`, `workstation/{index.html,app.js,app.css}`, and the persisted `workstation/shared/flowzone.db` / `correlation_audit.jsonl`.
