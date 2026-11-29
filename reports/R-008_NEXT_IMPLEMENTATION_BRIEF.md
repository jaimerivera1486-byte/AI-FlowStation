# R-008 — NEXT IMPLEMENTATION BRIEF
## Evidence-Based Implementation Recommendation

**Date:** 2026-11-28  
**Branch:** mission/001-foundation  
**HEAD:** 6100fdf  
**Based on:** R-003, R-003A, R-004, R-006D1, R-007 reconciliation

---

## 1. EXECUTIVE SUMMARY

**Mission R-008 Objective:** Transform AI-FlowStation from a STUB-heavy prototype into a production-ready governed AI orchestration platform by integrating the authoritative Division 1 & 4 implementations that already exist and are tested.

**Current State:** AI-FlowStation has excellent visual frontend (R-003) and real PTY terminal (R-004), but **zero real backend integration** — all AI inference, pipeline execution, governance, and FC_FLOW capabilities are STUB/fallback.

**Root Cause:** 7/10 C++ libraries lack Python bindings; JudgeServer not deployed; FC_FLOW core_engine not linked.

**Solution:** 4-phase, 7-week implementation connecting existing, tested C++ libraries to the dashboard via Python bindings.

---

## 2. PRIORITIZED IMPLEMENTATION PLAN

### Phase 1: Foundation (Week 1) — Unblock Real Governance
| Task | Effort | Dependencies | Acceptance Criteria |
|------|--------|--------------|---------------------|
| **1.1** Deploy JudgeServer at `/tmp/sovereign/judge_python.sock` | 1 day | None | `judge_server.py` responds to PING/RULING_REQUEST |
| **1.2** Enable `FC_FLOW_CORE_AVAILABLE=TRUE` in CMake | 1 day | FC_FLOW- core_engine present | `cmake` shows `FC_FLOW_CORE_AVAILABLE=TRUE` |
| **1.3** Link `fc_flow_core` in `fc_flow_adapter` target | 1 day | Task 2 | `libfc_flow_core.a` linked in `fc_flow_adapter` |
| **1.4** Verify real Green Light flow end-to-end | 1 day | Tasks 1-3 | `PEUAdapterReal` returns real Green Light via JudgeServer |

**Deliverable:** Real Green Light authority working end-to-end.

---

### Phase 2: Python Bindings (Weeks 2-3) — Connect C++ to Dashboard
| Task | Effort | Dependencies | Acceptance Criteria |
|------|--------|--------------|---------------------|
| **2.1** Add `pybind11_add_module(native_ai_python ...)` | 3 days | Phase 1 complete | `import native_ai_python` succeeds |
| **2.2** Add `pybind11_add_module(fc_flow_python ...)` | 3 days | Phase 1 complete | `import fc_flow_python` succeeds |
| **2.3** Add `pybind11_add_module(memory_bank_python ...)` | 3 days | Phase 1 complete | `import memory_bank_python` succeeds |
| **2.4** Add `pybind11_add_module(triage_python ...)` | 2 days | Phase 1 complete | `import triage_python` succeeds |
| **2.5** Add `pybind11_add_module(operator_auth_python ...)` | 2 days | Phase 1 complete | `import operator_auth_python` succeeds |
| **2.6** Add `pybind11_add_module(ai_access_control_python ...)` | 2 days | Phase 1 complete | `import ai_access_control_python` succeeds |
| **2.7** Add `pybind11_add_module(pipeline_auth_python ...)` | 2 days | Phase 1 complete | `import pipeline_auth_python` succeeds |

**Deliverable:** All 10 C++ libraries accessible from Python dashboard.

---

### Phase 3: Dashboard Integration (Weeks 4-5) — Real Backend Operations
| Task | Effort | Dependencies | Acceptance Criteria |
|------|--------|--------------|---------------------|
| **3.1** Implement `/api/ai/inference` endpoint in `flow_server.py` | 2 days | Phase 2 complete | `POST /api/ai/inference` returns real tokens |
| **3.2** Connect AI Operations zone to real inference | 2 days | Task 10 | Zone 3 shows real provider status |
| **3.3** Connect pipeline execution to real Execution Console | 2 days | Phase 2 complete | Pipeline steps execute via C++ backend |
| **3.4** Connect governance to real PEU (Green Light, Warrant) | 2 days | Tasks 1-3 complete | Real Green Light in pipeline LOCK phase |
| **3.5** Connect AV Input/Output to dashboard | 3 days | Division 1 AV pathways | Real telemetry in Zone 2/4 |

**Deliverable:** Dashboard invokes real C++ backend for all operations.

---

### Phase 4: Production Hardening (Weeks 6-7) — Production Readiness
| Task | Effort | Dependencies | Acceptance Criteria |
|------|--------|--------------|---------------------|
| **4.1** SQLite persistence for sessions/pipelines | 3 days | Phase 3 complete | Restart server → sessions/pipelines restored |
| **4.2** Migrate to aiohttp/FastAPI + WebSocket | 1 week | Phase 3 complete | 100 concurrent requests; WebSocket terminal <50ms |
| **4.4** ANSI parser (xterm.js) for terminal | 2 days | Phase 3 complete | `ls /` renders cleanly in Zone 4 |
| **4.5** Terminal audit logging to Memory Depot | 2 days | Phase 3 complete | Commands logged to Memory Depot |
| **4.5** Dashboard Auth/TLS | 1 week | Phase 3 complete | `curl` without token → 401 |

---

## 3. DETAILED TASK BREAKDOWN

### 3.1 Task 1.1: Deploy JudgeServer (1 day)

**File:** `Sovereign_PEU/python/sovereign/judge_server.py`  
**Action:** Deploy as systemd service or background process at `/tmp/sovereign/judge_python.sock`

```bash
# Deployment steps
mkdir -p /tmp/sovereign
cd /root/FlowStation-CommandCenter/repos/Sovereign_PEU/python/sovereign
python3 judge_server.py &
```

**Verification:**
```bash
# Test PING
echo '{"type":"PING"}' | nc -U /tmp/sovereign/judge_python.sock
# Expected: {"status":"alive","mode":"test"}

# Test RULING_REQUEST
echo '{"type":"RULING_REQUEST","session_id":"test","undisputed":{"token":"test","signature":"test","expires_at":0},"flex":{"token":"test","signature":"test","expires_at":0}}' | nc -U /tmp/sovereign/judge_python.sock
# Expected: {"ruling_id":"RUL_...","coin_verified":true,"flex_verified":true,"factors_complete":true,...}
```

**Dependencies:** None  
**Risk:** Low — JudgeServer is complete and tested in Division 1

---

### 3.2 Task 1.2: Enable FC_FLOW_CORE_AVAILABLE (1 day)

**File:** `AI-FlowStation/CMakeLists.txt` (lines 35-42)

**Change:**
```cmake
# Before
if(EXISTS "${CMAKE_SOURCE_DIR}/../FC_FLOW-/core_engine/CMakeLists.txt")
    add_subdirectory(${CMAKE_SOURCE_DIR}/../FC_FLOW-/core_engine fc_flow_core_build)
    set(FC_FLOW_CORE_AVAILABLE TRUE)
else()
    set(FC_FLOW_CORE_AVAILABLE FALSE)
endif()

# After: Force enable (FC_FLOW- is at known location)
add_subdirectory(${CMAKE_SOURCE_DIR}/../FC_FLOW-/core_engine fc_flow_core_build)
set(FC_FLOW_CORE_AVAILABLE TRUE)
```

**Verification:**
```bash
cd /root/FlowStation-CommandCenter/repos/AI-FlowStation/build
cmake .. -DCMAKE_BUILD_TYPE=Release 2>&1 | grep FC_FLOW_CORE_AVAILABLE
# Expected: FC_FLOW_CORE_AVAILABLE=TRUE
```

---

### 3.3 Task 1.3: Link fc_flow_core (1 day)

**File:** `AI-FlowStation/CMakeLists.txt` (lines 65-95)

**Change:** Add `fc_flow_core` to `fc_flow_adapter` target_link_libraries

```cmake
target_link_libraries(fc_flow_adapter PUBLIC
    Threads::Threads
    fc_flow_core  # ADD THIS LINE
)
```

And in `fc_flow_adapter.cpp`, enable real implementations when `FC_FLOW_CORE_AVAILABLE`:

```cpp
#ifdef FC_FLOW_CORE_AVAILABLE
    // Use real FC_FLOW implementations
#else
    // Fallback implementations
#endif
```

---

### 3.4 Task 2.1-2.7: Python Bindings (7 bindings, ~17 days total)

**Pattern (apply to each):**

```cmake
# In CMakeLists.txt
pybind11_add_module(native_ai_python
    src/native_ai/python/native_ai_python.cpp
)
target_link_libraries(native_ai_python PRIVATE native_ai pybind11::module)
set_target_properties(native_ai_python PROPERTIES PREFIX "")
```

**Source File Template (`src/native_ai/python/native_ai_python.cpp`):**
```cpp
#include <pybind11/pybind11.h>
#include <pybind11/stl.h>
#include <pybind11/chrono.h>
#include "native_ai/native_ai.hpp"
#include "native_ai/model_provider.hpp"
#include "native_ai/compute_resource.hpp"

namespace py = pybind11;
using namespace native_ai;

PYBIND11_MODULE(native_ai_python, m) {
    m.doc() = "Native AI Inference Engine";

    // Enums
    py::enum_<ProviderType>(m, "ProviderType")
        .value("LLAMA_CPP", ProviderType::LOCAL_LLAMA_CPP)
        .value("OPENAI", ProviderType::EXTERNAL_OPENAI)
        .value("ANTHROPIC", ProviderType::EXTERNAL_ANTHROPIC)
        .export_values();

    // ComputeResourceManager
    py::class_<ComputeResourceManager>(m, "ComputeResourceManager")
        .def(py::init<>())
        .def("detect_system_resources", &ComputeResourceManager::detect_system_resources);

    // ModelProvider base + concrete providers
    py::class_<ModelProvider, std::shared_ptr<ModelProvider>>(m, "ModelProvider")
        .def("name", &ModelProvider::name)
        .def("type", &ModelProvider::type)
        .def("load_model", &ModelProvider::load_model)
        .def("generate", &ModelProvider::generate)
        .def("is_loaded", &ModelProvider::is_loaded);

    // LlamaCppProvider
    py::class_<LlamaCppProvider, ModelProvider, std::shared_ptr<LlamaCppProvider>>(m, "LlamaCppProvider")
        .def(py::init<>())
        .def("load_model", &LlamaCppProvider::load_model)
        .def("generate", &LlamaCppProvider::generate);

    // Factory
    m.def("create_provider_factory", &create_provider_factory);
    m.def("create_compute_resource_manager", &create_compute_resource_manager);

    // Helpers
    m.def("provider_type_to_string", [](ProviderType t) { return provider_type_to_string(t); });
}
```

**Binding List (7 modules):**
1. `native_ai_python` — `src/native_ai/python/native_ai_python.cpp` (3 days)
2. `fc_flow_python` — `src/fc_flow/python/fc_flow_python.cpp` (3 days)
3. `memory_bank_python` — `src/memory_bank/python/memory_bank_python.cpp` (3 days)
4. `triage_python` — `src/triage/python/triage_python.cpp` (2 days)
5. `operator_auth_python` — `src/operator_auth/python/operator_auth_python.cpp` (2 days)
6. `ai_access_control_python` — `src/ai_access_control/python/ai_access_control_python.cpp` (2 days)
7. `pipeline_auth_python` — `src/pipeline_auth/python/pipeline_auth_python.cpp` (2 days)

---

### 3.3 Dashboard Integration (Weeks 4-5)

#### 3.3.1 Task 3.1: `/api/ai/inference` Endpoint (2 days)

**File:** `dashboard/flow_server.py`

**Add to `do_POST`:**
```python
elif path == "/api/ai/inference":
    self.handle_ai_inference(data)
```

**Implementation:**
```python
def handle_ai_inference(self, data):
    try:
        import native_ai_python as nai
        
        # Create provider factory
        factory = nai.create_provider_factory()
        
        # Get/create provider
        provider = factory.create_provider(nai.ProviderType.LOCAL_LLAMA_CPP, {})
        
        # Create inference engine
        # (requires ModelRegistry + InferenceEngine bindings)
        
        # For now, use direct provider
        request = nai.InferenceRequest()
        request.request_id = f"req_{int(time.time()*1000)}"
        request.model_name = data.get("model", "phi-3-mini-q4")
        request.prompt = data.get("prompt", "")
        request.max_tokens = data.get("max_tokens", 512)
        request.temperature = data.get("temperature", 0.7)
        request.stream = data.get("stream", False)
        
        response = provider.infer(request)
        
        if response:
            self.send_json({
                "request_id": response.request_id,
                "model": response.model_name,
                "content": response.content,
                "tokens": response.total_tokens,
                "latency_ms": response.latency.count()
            })
        else:
            self.send_json_error(500, "Inference failed")
            
    except Exception as e:
        self.send_json_error(500, str(e))
```

#### 3.3.2 Task 3.2: Connect Pipeline to Real Execution Console (2 days)

**File:** `dashboard/flow_server.py` — modify `handle_execute_step`

**Current:** Falls back to Python simulation  
**Target:** Use real `execution_console_python` bindings

```python
def handle_execute_step(self, path, data):
    try:
        import execution_console_python as ecp
        
        parts = path.split("/")
        exec_id = parts[4]
        step_id = parts[6]
        
        success, result = ecp.execute_step(_real_execution_console, exec_id, step_id)
        if success:
            # Sync state from C++ backend
            exec_obj = ecp.get_execution(_real_execution_console, exec_id)
            # Update DASHBOARD_STATE...
            self.send_json({"success": True, "execution": updated_exec})
        else:
            self.send_json_error(400, result)
    except Exception as e:
        # Fallback to simulated
        self.simulated_handle_execute_step(path, data)
```

---

## 4. VERIFICATION CHECKLIST

### Phase 1 Verification
- [ ] JudgeServer responds to PING at `/tmp/sovereign/judge_python.sock`
- [ ] JudgeServer returns RULING_GRANTED for valid tokens
- [ ] `FC_FLOW_CORE_AVAILABLE=TRUE` in CMake configure output
- [ ] `fc_flow_core` linked in `fc_flow_adapter` target
- [ ] PEUAdapterReal returns real Green Light via JudgeServer
- [ ] Pipeline LOCK phase requires real Green Light

### Phase 2 Verification
- [ ] `import native_ai_python` succeeds
- [ ] `import fc_flow_python` succeeds
- [ ] `import memory_bank_python` succeeds
- [ ] `import triage_python` succeeds
- [ ] `import operator_auth_python` succeeds
- [ ] `import ai_access_control_python` succeeds
- [ ] `import pipeline_auth_python` succeeds

### Phase 3 Verification
- [ ] `POST /api/ai/inference` returns real tokens
- [ ] AI Operations zone shows real provider status
- [ ] Pipeline execute step uses real Execution Console
- [ ] Pipeline LOCK phase requires real Green Light
- [ ] Governance shows real PEU status

### Phase 4 Verification
- [ ] Server restart restores sessions/pipelines
- [ ] WebSocket terminal <50ms latency
- [ ] ANSI codes render cleanly in Zone 4
- [ ] Dashboard requires auth token

---

## 5. RISK ASSESSMENT & MITIGATION

| Risk | Probability | Impact | Mitigation |
|------|-------------|--------|------------|
| JudgeServer deployment fails | Medium | High | Test locally first; fallback to STUB |
| FC_FLOW core link fails | Low | High | Use fallback; debug CMake |
| Python binding segfaults | Medium | High | Follow existing binding patterns exactly |
| llama.cpp ARM64 build fails | Medium | High | Pre-build wheels; use q4 quantization |
| JudgeServer TEST_MODE vs PROD | Medium | Medium | Start with TEST_MODE=1 |
| Python binding segfaults on import | Medium | High | Follow existing binding patterns exactly |

---

## 6. RESOURCE REQUIREMENTS

| Resource | Quantity | Notes |
|----------|----------|-------|
| Development time | 7 weeks | 1 engineer full-time |
| llama.cpp model | 1 | phi-3-mini-q4.gguf (~2.6GB) |
| RAM for build | 4GB+ | Current: 7.6GB total, 1.1GB available |
| Storage | 5GB | Models + build artifacts |
| JudgeServer deployment | 1 | `/tmp/sovereign/judge_python.sock` |

---

## 7. SUCCESS METRICS

| Metric | Target | Measurement |
|--------|--------|-------------|
| Real Green Light latency | < 100ms | `time curl` to JudgeServer |
| AI inference latency | < 500ms (phi-3-mini) | Dashboard timing |
| Pipeline step execution | < 100ms | Dashboard timing |
| Terminal WebSocket latency | < 50ms | WebSocket ping |
| Dashboard uptime | 99.9% | 7-day continuous run |
| Test pass rate | 100% | `ctest` + `pytest` |

---

## 8. CONCLUSION

**R-008 is the critical bridge mission** that transforms AI-FlowStation from a STUB-heavy prototype into a production-ready governed AI orchestration platform.

**The path is clear:** All C++ implementations exist and are tested. The only gaps are Python bindings (7 modules), JudgeServer deployment, and FC_FLOW core linkage — all straightforward engineering tasks with no research required.

**Recommended Start:** Immediately begin Phase 1 (JudgeServer + FC_FLOW core link) to unblock real Green Light and FC_FLOW capabilities.

**Estimated Total Effort:** 7 weeks (1 engineer full-time)  
**Confidence Level:** HIGH — All C++ implementations exist and are tested

---

**Report Location:** `/root/FlowStation-CommandCenter/repos/AI-FlowStation/reports/R-008_NEXT_IMPLEMENTATION_BRIEF.md`  
**Status:** ✅ DELIVERED