# R-009 — FIX OPTIONS AND RECOMMENDED INTEGRATION ROADMAP
## Multiple Solutions Per Disconnected Subsystem + Dependency-Aware Sequence

**Date:** 2026-11-28  
**Repository:** `/root/FlowStation-CommandCenter/repos/AI-FlowStation`  
**Branch:** `website/research-founding50` @ `6100fdf`  

**Source:** Cross-referenced from `R-009_SOVEREIGN_INTEGRATION_READINESS_AND_DEEP_CONNECTION_AUDIT.md` (Sections 7, 8)  
**Classification:** Forensic analysis — NO IMPLEMENTATION AUTHORIZED

---

## 1. FIX OPTIONS — MULTIPLE SOLUTIONS PER DISCONNECTED SUBSYSTEM

For each major disconnected subsystem, at least two feasible repair approaches are presented with full trade-off analysis.

---

### 1.1 JudgeServer / Real Green Light (CRITICAL)

| Aspect | Option A: Deploy JudgeServer (TEST_MODE) | Option B: Deploy JudgeServer (PRODUCTION) | Option C: Mock JudgeServer for CI |
|--------|------------------------------------------|-------------------------------------------|-----------------------------------|
| **Description** | Run `python3 judge_server.py &` at `/tmp/sovereign/judge_python.sock` with `SOVEREIGN_TEST_MODE=1` | Generate HMAC keys, configure signature validation, deploy with systemd | In-memory mock for testing only |
| **Solves** | Real Green Light for known operations | Production-ready Green Light with full crypto | CI/CD unblocked |
| **Files Affected** | None (deployment only) | Key management scripts, systemd unit | Test fixtures only |
| **Advantages** | Zero code changes; immediate unblock; safe for dev | Full cryptographic validation; audit trail | Fast tests; no external deps |
| **Disadvantages** | TEST_MODE bypasses signature validation | Key rotation, cert management complexity | Not real authority; dev only |
| **Risks** | LOW — TEST_MODE documented | MEDIUM — key compromise impact | LOW — test scope only |
| **Dependencies** | Python `cryptography` library | OpenSSL, keygen, systemd | None |
| **Complexity** | **LOW** | MEDIUM | LOW |
| **Effort** | 1 hour | 1 day | 2 hours |
| **Tests Needed** | PING + RULING_REQUEST integration test | Full 3FA+Green Light flow | Unit tests |
| **Rollback** | Kill process | Restore keys, stop service | Remove mock |
| **Recommendation** | **RECOMMENDED FIRST** — immediate unblock | After TEST_MODE verified | Parallel with A |

---

### 1.2 FC_FLOW Core Engine Link (CRITICAL)

| Aspect | Option A: Link Div 4 Core (Native C++) | Option B: Python Bindings for FC_FLOW | Option C: IPC Service Bridge |
|--------|----------------------------------------|---------------------------------------|------------------------------|
| **Description** | Set `FC_FLOW_CORE_AVAILABLE=TRUE`, link `fc_flow_core` in `fc_flow_adapter` | Add `fc_flow_python` pybind11 module exposing CrossBolt/Reflex/Censor | Run FC_FLOW as separate process, JSON-RPC over Unix socket |
| **Solves** | Real CrossBolt/Reflex/Censor in C++ adapter | Dashboard calls real C++ via Python | Isolation; language agnostic |
| **Files Affected** | `CMakeLists.txt`, `fc_flow_adapter.cpp` | `CMakeLists.txt`, new `fc_flow_python.cpp` | New service + protocol |
| **Advantages** | Zero Python overhead; real 146/50/74 byte buffers | Dashboard integration; testable from Python | Process isolation; independent scaling |
| **Disadvantages** | CMake path dependency; CensorTest 3/10 fail | Extra layer; memory ownership complexity | Latency; operational complexity |
| **Risks** | MEDIUM — Div 4 pre-existing Censor bug | MEDIUM — binding complexity | HIGH — new service |
| **Dependencies** | FC_FLOW- at `../FC_FLOW-` | pybind11, Div 4 linked (Option A) | aiohttp/FastAPI, protocol design |
| **Complexity** | **MEDIUM** | HIGH | VERY HIGH |
| **Effort** | 2 days | 1 week | 2-3 weeks |
| **Tests Needed** | CrossBolt/Reflex adapter tests | Binding tests + dashboard integration | Integration tests |
| **Rollback** | Revert CMake | Remove binding | Stop service |
| **Recommendation** | **RECOMMENDED** — direct, minimal | After A complete | Defer |

---

### 1.3 Native AI Inference (CRITICAL)

| Aspect | Option A: Local llama.cpp (phi-3-mini-q4) | Option B: Local llama.cpp (gemma-2b-q4 / tinyllama) | Option C: External API (OpenAI/Anthropic) | Option D: Hybrid Router |
|--------|-------------------------------------------|-----------------------------------------------------|------------------------------------------|-------------------------|
| **Description** | Link llama.cpp, add native_ai_python, deploy 2.6GB phi-3-mini-q4 model | Smaller model (~1GB / 600MB) fitting ARM64 RAM | libcurl + native_ai_python for cloud providers | Local small model + external with routing logic |
| **Solves** | Real local inference, privacy, offline | Real inference within RAM constraints | Real inference via cloud; best quality | Optimal cost/quality/latency |
| **Files Affected** | `CMakeLists.txt`, `native_ai_python.cpp`, model download | Same + model swap | `native_ai_python.cpp`, libcurl | Router in native_ai + all above |
| **Advantages** | Privacy; offline; no API costs | Fits RAM; faster inference | No local model; best quality | Best of both |
| **Disadvantages** | 2.6GB model; 1.1GB RAM tight; thermal throttle | Lower quality than phi-3-mini | API costs; network dependency; privacy | Complex routing logic |
| **Risks** | **HIGH** — OOM risk; thermal | MEDIUM — quality trade-off | MEDIUM — cost/privacy/network | MEDIUM — complexity |
| **Dependencies** | llama.cpp, pybind11, 2.6GB storage | llama.cpp, pybind11, 1GB storage | libcurl, pybind11, API keys | Both above |
| **Complexity** | **HIGH** | HIGH | MEDIUM | HIGH |
| **Effort** | 1-2 weeks | 1 week | 3-5 days | 2 weeks |
| **Tests Needed** | Inference latency, memory, thermal | Quality benchmarks | API integration tests | Routing logic tests |
| **Rollback** | Remove model | Remove model | Remove API keys | Disable router |
| **Recommendation** | **DEFER** — RAM risk | **RECOMMENDED FIRST** local | **RECOMMENDED PARALLEL** external | Phase 2 |

---

### 1.4 Memory Bank Integration (HIGH)

| Aspect | Option A: Bridge via memory_bank_python | Option B: Keep Separate, Sync | Option C: Deprecate Python Depot |
|--------|------------------------------------------|-------------------------------|----------------------------------|
| **Description** | Add pybind11 binding, migrate Dashboard to C++ Bank | Python Depot for dev, C++ Bank for prod, sync daemon | Use only C++ Bank via binding; remove Python Depot |
| **Solves** | Unified encrypted storage with provenance | Both serve purposes | Single source of truth |
| **Files Affected** | `CMakeLists.txt`, `memory_bank_python.cpp`, `flow_server.py` | Sync daemon (cron/systemd) | Remove `memory_depot/`, update imports |
| **Advantages** | Security; provenance; access control | Simplicity | Clean architecture |
| **Disadvantages** | Migration effort | Data divergence risk | Loss of dev simplicity |
| **Risks** | LOW | MEDIUM | LOW |
| **Dependencies** | pybind11, libsodium | Cron/systemd | Binding complete first |
| **Complexity** | **MEDIUM** | MEDIUM | MEDIUM |
| **Effort** | 1 week | 3 days | 1 week |
| **Tests Needed** | Encryption round-trip; provenance chain | Sync verification | Full migration test |
| **Rollback** | Keep Python Depot | Disable sync | Git revert |
| **Recommendation** | **RECOMMENDED** | Defer | After A verified |

---

### 1.5 Triage Monitus Integration (MEDIUM)

| Aspect | Option A: triage_python Binding | Option B: IPC to Triage Daemon |
|--------|--------------------------------|--------------------------------|
| **Description** | pybind11 for `triage_adapter.cpp` exposing witness verification | Run Triage_Monitus as separate service |
| **Solves** | Real witness verification in Dashboard | Isolation |
| **Files Affected** | `CMakeLists.txt`, `triage_python.cpp` | New service |
| **Advantages** | Reuses Div 2 work | Independent |
| **Disadvantages** | Div 2 separate repo | Operational complexity |
| **Risks** | LOW | HIGH |
| **Dependencies** | pybind11, Triage_Monitus- | Triage_Monitus- build |
| **Complexity** | **MEDIUM** | VERY HIGH |
| **Effort** | 3 days | 2 weeks |
| **Tests Needed** | Witness path tests | Integration tests |
| **Rollback** | Remove binding | Stop service |
| **Recommendation** | **RECOMMENDED** | Defer |

---

### 1.6 WP1/WP3/WP4 Python Bindings (MEDIUM)

| Aspect | Option A: Three Separate pybind11 Modules | Option B: Unified Auth Binding |
|--------|-------------------------------------------|--------------------------------|
| **Description** | `operator_auth_python`, `ai_access_control_python`, `pipeline_auth_python` | Single `auth_python` module |
| **Solves** | Dashboard auth integration per WP | Simpler imports |
| **Files Affected** | 3 new `.cpp` files in respective `src/*/python/` | 1 new `.cpp` file |
| **Advantages** | Clear boundaries; matches C++ structure | Simpler; fewer modules |
| **Disadvantages** | More modules to maintain | Coupling unrelated auth systems |
| **Risks** | LOW | LOW |
| **Dependencies** | pybind11 each | pybind11 |
| **Complexity** | MEDIUM each | MEDIUM |
| **Effort** | 2 weeks total (parallel) | 1 week |
| **Recommendation** | **RECOMMENDED** (parallel) | Consider after A |

---

### 1.7 8CV Engine + Sector 4 Dual Lock Integration (HIGH)

| Aspect | Option A: 8CV Python Binding | Option B: Sector 4 Dual Lock Binding |
|--------|------------------------------|--------------------------------------|
| **Description** | Expose tick status, room energy, mesh health | Expose AiZone + Tank Doctrine status |
| **Solves** | Real-time 8CV monitoring | Sector 4 visibility |
| **Files Affected** | `CMakeLists.txt`, `eight_cv_python.cpp` | `CMakeLists.txt`, `room4_aizone_python.cpp` |
| **Advantages** | Uses Div 1 authoritative 8CV | Direct Sector 4 monitoring |
| **Disadvantages** | Div 1 8CV not in D5 CMake | Requires Div 1 room4_aizone in D5 |
| **Risks** | LOW | LOW |
| **Dependencies** | pybind11, Div 1 8CV | pybind11, Div 1 Sector 4 |
| **Complexity** | **MEDIUM** | **MEDIUM** |
| **Effort** | 3 days | 3 days |
| **Recommendation** | **RECOMMENDED** (quick win) | Pair with A |

---

### 1.8 Filesystem Security Hardening (P0 — IMMEDIATE)

| Aspect | Option A: Path Sandboxing | Option B: Auth on Write/Delete | Option C: Audit Logging |
|--------|---------------------------|--------------------------------|-------------------------|
| **Description** | Restrict to project root, normalize paths | Require operator role for mutating ops | Log all file ops to Memory Depot |
| **Solves** | Path traversal prevention | Authorization | Auditability |
| **Files Affected** | `flow_server.py` handle_files_* | `flow_server.py` handle_files_write | `flow_server.py` + Memory Depot |
| **Advantages** | Immediate security fix | Defense in depth | Compliance |
| **Disadvantages** | None | Minor UX friction | Storage growth |
| **Risks** | NONE | NONE | LOW |
| **Dependencies** | Python stdlib | PEU adapter (STUB works) | Memory Depot |
| **Complexity** | **LOW** | **LOW** | **LOW** |
| **Effort** | 1 day | 1 day | 1 day |
| **Recommendation** | **RECOMMENDED IMMEDIATE** | **RECOMMENDED IMMEDIATE** | **RECOMMENDED** |

---

### 1.9 Persistence & WebSocket (HIGH)

| Aspect | Option A: SQLite + aiohttp/FastAPI + WebSocket | Option B: Redis + aiohttp/FastAPI + WebSocket |
|--------|-----------------------------------------------|-----------------------------------------------|
| **Description** | Migrate from `http.server` to async framework; SQLite for sessions/pipelines | Same but Redis for distributed scaling |
| **Solves** | Persistence across restarts; <50ms terminal latency; 100 concurrent | Same + horizontal scaling |
| **Files Affected** | `flow_server.py` (complete rewrite), new schema | `flow_server.py` (complete rewrite), Redis client |
| **Advantages** | File-based; no extra dependency; simple | Scales; pub/sub native |
| **Disadvantages** | Single-node | Extra infrastructure |
| **Risks** | HIGH — architecture change | HIGH — architecture change + Redis |
| **Dependencies** | aiohttp/FastAPI, aiosqlite | aiohttp/FastAPI, redis-py, Redis server |
| **Complexity** | **HIGH** | **HIGH** |
| **Effort** | 1-2 weeks | 1-2 weeks |
| **Recommendation** | **RECOMMENDED** (simpler) | If multi-node needed |

---

### 1.10 Website Deployment (P3)

| Aspect | Option A: Commit to `website/public-launch` | Option B: Create new Pages branch |
|--------|---------------------------------------------|-----------------------------------|
| **Description** | Add website pages to existing Pages branch | New branch for clean history |
| **Solves** | GitHub Pages deployment | GitHub Pages deployment |
| **Files Affected** | `docs/index.html`, `docs/research/`, `docs/founding-50/`, `docs/funding/` | Same |
| **Advantages** | Uses existing CI/CD | Clean separation |
| **Disadvantages** | Mixes with existing content | New branch management |
| **Risks** | LOW | LOW |
| **Effort** | 1 hour | 1 hour |
| **Recommendation** | **RECOMMENDED** — existing pipeline | If major redesign |

---

## 2. RECOMMENDED INTEGRATION SEQUENCE

### 2.1 Dependency Graph

```
                    ┌─────────────────────┐
                    │   R-009A: QUICK     │
                    │   WINS (Week 1)     │
                    └──────────┬──────────┘
                               │
              ┌────────────────┼────────────────┐
              ▼                ▼                ▼
       ┌─────────────┐  ┌──────────────┐  ┌──────────────┐
       │  R-009B:    │  │  R-009C:     │  │  R-009C:     │
       │  FC_FLOW    │  │  PYTHON      │  │  PYTHON      │
       │  CORE LINK  │  │  BINDINGS    │  │  BINDINGS    │
       │  (Week 1-2) │  │  WAVE 1      │  │  WAVE 2      │
       └──────┬──────┘  └──────┬───────┘  └──────┬───────┘
              │                │                 │
              │                ▼                 ▼
              │         ┌──────────────┐  ┌──────────────┐
              │         │  R-009D:     │  │  R-009E:     │
              │         │  NATIVE AI   │  │  NATIVE AI   │
              │         │  EXTERNAL    │  │  LOCAL       │
              │         │  (Weeks 3-4) │  │  (Weeks 4-5) │
              │         └──────┬───────┘  └──────┬───────┘
              │                │                 │
              ▼                ▼                 ▼
       ┌─────────────────────────────────────────────┐
       │           R-009F: PERSISTENCE +             │
       │           WEBSOCKET (Weeks 5-6)             │
       └────────────────────┬────────────────────────┘
                            │
                            ▼
                   ┌─────────────────┐
                   │  R-009G: SECTOR │
                   │  4 DUAL LOCK    │
                   │  (Weeks 6-7)    │
                   └─────────────────┘
```

### 2.2 Mission Definitions

| Mission | Objective | Prerequisites | Deliverables | Validation Gate | Risk |
|---------|-----------|---------------|--------------|-----------------|------|
| **R-009A: Quick Wins** | Deploy JudgeServer (TEST_MODE); Filesystem hardening; ANSI parser; Clean duplicates | None | Real Green Light for known ops; Secure file API; Clean terminal output; Single canonical dashboard | JudgeServer PING; File ops restricted; xterm.js renders `ls /`; Single HTML entry | LOW |
| **R-009B: FC_FLOW Core Link** | Enable `FC_FLOW_CORE_AVAILABLE=TRUE`; Link `fc_flow_core` | R-009A (independent) | Real CrossBolt/Reflex/Censor in C++ adapter | CrossBolt 146/50/74 buffers; Reflex sub-5ms; Censor warrant+GL | MEDIUM (Censor bug) |
| **R-009C: Python Bindings Wave 1** | `fc_flow_python`, `memory_bank_python`, `triage_python` | R-009B (for fc_flow) | Dashboard calls real FC_FLOW, Memory Bank, Triage | Binding imports; dashboard integration tests | MEDIUM |
| **R-009D: Python Bindings Wave 2** | `native_ai_python` (external APIs), `operator_auth_python`, `ai_access_control_python`, `pipeline_auth_python` | R-009C | Real AI inference (external); Dashboard auth; AI access control | OpenAI/Anthropic inference; Auth on all endpoints | MEDIUM |
| **R-009E: Native AI Local** | Link llama.cpp (gemma-2b-q4); Deploy model | R-009D (native_ai_python) | Local inference within RAM | Gemma-2b loads; generates tokens; thermal stable | HIGH (RAM/thermal) |
| **R-009F: Persistence + WebSocket** | SQLite backend; aiohttp/FastAPI migration; WebSocket terminal | R-009C (bindings stable) | Sessions/pipelines survive restart; <50ms terminal latency | Restart test; WebSocket echo; 100 concurrent | HIGH (arch change) |
| **R-009G: Sector 4 Dual Lock** | 8CV + Sector 4 Python bindings; Dashboard zone | R-009B (8CV in Div 1) | Real-time Sector 4 monitoring | AiZone scan; Tank Doctrine deploy; Judge callback | MEDIUM |

### 2.3 Why This Sequence (Evidence-Based)

1. **R-009A First** — JudgeServer deployment is **zero code changes**, immediate Green Light unblock, TEST_MODE safe. Filesystem hardening is **security P0**. ANSI parser is **pure frontend**, 2 days. These are independent, low-risk, high-impact.

2. **R-009B Parallel** — FC_FLOW core link is **CMake only** (2 days), independent of Python bindings. CensorTest pre-existing bug is documented and acceptable. Unblocks real CrossBolt/Reflex for validation pipeline.

3. **R-009C Before D/E** — `fc_flow_python` **requires** Div 4 core linked (R-009B). `memory_bank_python` and `triage_python` are independent and can start immediately.

4. **R-009D External APIs First** — Native AI external providers (OpenAI/Anthropic) work **without llama.cpp**, unblocking AI Operations zone immediately. Auth bindings (WP1/WP3/WP4) are independent and parallelizable.

5. **R-009E Local Inference Last** — RAM constraints (1.1GB available) make local llama.cpp **highest risk**. Defer until external APIs working and thermal profile understood.

6. **R-009F After Bindings Stable** — Persistence/WebSocket requires **async server rewrite** (architecture change). Must not break working bindings. Validate with 100 concurrent test.

7. **R-009G Final** — Sector 4 Dual Lock is **monitoring/observability**, not core functionality. Div 1 8CV authoritative; Div 4 8CV stub. Dashboard zone for Sector 4 is enhancement.

---

## 3. EFFORT ESTIMATION (Solo Developer, ARM64 Android/Termux/Debian)

| Mission | Effort | Cumulative | Confidence |
|---------|--------|------------|------------|
| R-009A | 3 days | 3 days | HIGH |
| R-009B | 2 days | 5 days | HIGH |
| R-009C | 1 week | 12 days | MEDIUM |
| R-009D | 1 week | 19 days | MEDIUM |
| R-009E | 1 week | 26 days | MEDIUM-HIGH |
| R-009F | 2 weeks | 40 days | MEDIUM |
| R-009G | 1 week | 47 days | MEDIUM |
| **TOTAL** | **~7 weeks** | **47 working days** | |

**Note:** R-009B can run parallel with R-009A. R-009C/D/E can overlap with binding work. Realistic solo timeline: **8-10 weeks** with debugging, testing, and ARM64 constraints.

---

## 4. ROLLBACK STRATEGIES

| Mission | Rollback Trigger | Rollback Action |
|---------|------------------|-----------------|
| R-009A | JudgeServer breaks PEU | Kill JudgeServer process; PEU falls back to STUB |
| R-009B | FC_FLOW link breaks build | Revert `FC_FLOW_CORE_AVAILABLE=FALSE`; fallback restores |
| R-009C | Binding segfaults | Remove pybind11 module from CMake; Dashboard uses fallback |
| R-009D | External API fails | Disable provider in registry; STUB returns |
| R-009E | OOM / thermal throttle | Remove model; disable local provider |
| R-009F | Async server unstable | Revert to `http.server`; SQLite read-only |
| R-009G | Sector 4 binding crashes | Disable dashboard zone; core unaffected |

---

## 5. TEST STRATEGY PER MISSION

| Mission | Unit Tests | Integration Tests | Manual Verification |
|---------|------------|-------------------|---------------------|
| R-009A | JudgeServer PING/RULING | PEUAdapterReal + Dashboard Green Light | Terminal `ls /` renders clean |
| R-009B | CrossBolt/Reflex adapter tests | Validation pipeline with real buffers | Dashboard validator shows "real" |
| R-009C | Binding import tests | Dashboard calls real C++ via binding | Memory Depot → C++ Bank round-trip |
| R-009D | Binding import tests | AI inference → proposal → approval | OpenAI/Anthropic response in Zone 3 |
| R-009E | Model load test | Inference latency <500ms | Gemma-2b generates coherent text |
| R-009F | Restart persistence test | 100 concurrent WebSocket connections | Session survives restart; <50ms latency |
| R-009G | Binding import tests | AiZone scan → Tank deploy → Judge callback | Dashboard Sector 4 zone live |

---

**Report Location:** `/root/FlowStation-CommandCenter/repos/AI-FlowStation/reports/R-009_FIX_OPTIONS_AND_RECOMMENDED_ROADMAP.md`  
**Cross-Reference:** `R-009_SOVEREIGN_INTEGRATION_READINESS_AND_DEEP_CONNECTION_AUDIT.md` (Sections 7, 8)  
**Status:** ✅ DELIVERED — FOR COMMANDER APPROVAL ONLY