# R-010 NEXT INTEGRATION REQUISITION
## Single Best Candidate for Next Integration Mission

**Date:** 2026-11-28  
**Repository:** `/root/FlowStation-CommandCenter/repos/AI-FlowStation`  
**Branch:** `website/research-founding50` @ `6100fdf`  

**Source:** Cross-referenced from `R-010_SECURITY_CONTAINMENT_REPORT.md` (Section 5) and `R-010_RUNTIME_AND_INTEGRATION_MATRIX.md`

---

## 1. EXECUTIVE RECOMMENDATION

**RECOMMENDED NEXT INTEGRATION TARGET: None — Execution Console Already Integrated**

The Execution Console (`execution_console_python.so`) is **already connected and operational** in the dashboard. The binding is built, tested, and the dashboard API routes (`/execute`, `/approve`, `/deny`, `/validate`, `/request_approval`) already route through the real C++ backend.

**No new integration mission required for Execution Console.**

---

## 2. CANDIDATE EVALUATION FOR NEXT MISSION

### 2.1 Prioritized Candidates

| Priority | Target | Binding | Test Coverage | Dashboard Ready | Authority Risk | Effort | Recommendation |
|----------|--------|---------|---------------|-----------------|----------------|--------|----------------|
| **P0** | **JudgeServer Deployment** | ✅ Built (PEU REAL) | ⚠️ Needs live test | ❌ Not connected | CRITICAL | 1 day | **DEPLOY NOW** |
| **P1** | **FC_FLOW Core Link** | ❌ Missing | ✅ Div 4 95% | ❌ Not linked | MEDIUM | 2 days | **LINK NOW** |
| **P2** | **Memory Bank Python Binding** | ❌ Missing | ✅ C++ 100% | ❌ Dashboard uses Python Depot | MEDIUM | 1 week | **BUILD NEXT** |
| **P3** | **Native AI Python Binding** | ❌ Missing | ⚠️ Architecture only | ❌ All providers STUB | MEDIUM | 2-3 weeks | **BUILD AFTER** |
| **P4** | **Triage Monitus Python Binding** | ❌ Missing | ✅ C++ 100% | ❌ Dashboard STUB | LOW | 3 days | **PARALLEL** |
| **P5** | **WP1/WP3/WP4 Python Bindings** | ❌ Missing | ✅ C++ 100% | ❌ Not in dashboard | MEDIUM | 2 weeks | **PARALLEL** |

---

## 3. DETAILED REQUISITION: JUDGESERVER DEPLOYMENT (P0)

### 3.1 Why This Is the Highest Priority

| Factor | Assessment |
|--------|------------|
| **Unblocks** | Real Green Light for all pipeline LOCK/INTEGRATE phases |
| **Enables** | Real PEU authority chain (Room 2 → JudgeServer → PEU → Execution Console) |
| **Current State** | PEU STUB grants for known ops; PEU REAL fails closed (JudgeServer not deployed) |
| **Risk** | CRITICAL — No real sovereign authority without it |
| **Effort** | 1 day (deploy existing code) |
| **Dependencies** | None — JudgeServer code complete in `Sovereign_PEU/python/sovereign/judge_server.py` |

### 3.2 Deployment Steps

```bash
# 1. Create socket directory
mkdir -p /tmp/sovereign

# 2. Deploy JudgeServer (TEST_MODE for development)
cd /root/FlowStation-CommandCenter/repos/Sovereign_PEU/python/sovereign
SOVEREIGN_TEST_MODE=1 python3 judge_server.py &

# 3. Verify deployment
echo '{"type":"PING"}' | nc -U /tmp/sovereign/judge_python.sock
# Expected: {"status":"alive","mode":"test"}

# 4. Test Green Light flow
echo '{"type":"RULING_REQUEST","session_id":"test","undisputed":{"token":"test","signature":"test","expires_at":0},"flex":{"token":"test","signature":"test","expires_at":0}}' | nc -U /tmp/sovereign/judge_python.sock
# Expected: {"ruling_id":"RUL_...","coin_verified":true,"flex_verified":true,"factors_complete":true,...}
```

### 3.3 Integration Verification

After deployment, the dashboard's PEU Adapter REAL will:
1. Connect to `/tmp/sovereign/judge_python.sock` on initialization
2. `request_green_light()` will send real RULING_REQUEST to JudgeServer
3. Real HMAC-SHA256 validation with 1-hour token expiry
4. Dashboard governance display will show `judge_connected: true`

### 3.4 Rollback
```bash
pkill -f judge_server.py
# PEU Adapter REAL falls back to UNAVAILABLE; STUB mode resumes
```

---

## 4. DETAILED REQUISITION: FC_FLOW CORE LINK (P1)

### 4.1 Why This Is the Second Priority

| Factor | Assessment |
|--------|------------|
| **Unblocks** | Real CrossBolt (146/50/74 byte buffers), Reflex (sub-5ms halt), Censor |
| **Current State** | `FC_FLOW_CORE_AVAILABLE=FALSE`; `fc_flow_core` not linked |
| **Risk** | MEDIUM — Div 4 CensorTest has 3/10 pre-existing failures |
| **Effort** | 2 days (CMake changes) |
| **Dependencies** | FC_FLOW- repo at `../FC_FLOW-` |

### 4.2 Implementation Steps

**File: `CMakeLists.txt` lines 35-42**
```cmake
# Change from:
if(EXISTS "${CMAKE_SOURCE_DIR}/../FC_FLOW-/core_engine/CMakeLists.txt")
    add_subdirectory(${CMAKE_SOURCE_DIR}/../FC_FLOW-/core_engine fc_flow_core_build)
    set(FC_FLOW_CORE_AVAILABLE TRUE)
else()
    set(FC_FLOW_CORE_AVAILABLE FALSE)
endif()

# To (force enable):
add_subdirectory(${CMAKE_SOURCE_DIR}/../FC_FLOW-/core_engine fc_flow_core_build)
set(FC_FLOW_CORE_AVAILABLE TRUE)
```

**File: `CMakeLists.txt` lines 65-95 (fc_flow_adapter target)**
```cmake
target_link_libraries(fc_flow_adapter PUBLIC
    Threads::Threads
    fc_flow_core  # ADD THIS LINE
)

# In fc_flow_adapter.cpp, wrap real implementations:
#ifdef FC_FLOW_CORE_AVAILABLE
    // Use real FC_FLOW CrossBolt, Reflex, Censor
#else
    // Fallback implementations
#endif
```

### 4.3 Verification
```bash
cd /root/FlowStation-CommandCenter/repos/AI-FlowStation/build
cmake .. -DCMAKE_BUILD_TYPE=Release 2>&1 | grep FC_FLOW_CORE_AVAILABLE
# Expected: FC_FLOW_CORE_AVAILABLE=TRUE

# Run Div 4 tests
./test_crossbolt      # 6/6 PASS
./test_reflex         # 7/7 PASS
./test_censor         # 7/10 PASS (3 pre-existing)
```

### 4.4 Risk Mitigation
- **CensorTest 3/10 failures** are pre-existing in Division 4 core_engine (documented in R-005, R-007, R-008A)
- Fallback implementations remain as safety net
- Dashboard validation endpoints will show `_meta.simulated: false` when real FC_FLOW used

---

## 5. DETAILED REQUISITION: MEMORY BANK PYTHON BINDING (P2)

### 5.1 Why This Is the Third Priority

| Factor | Assessment |
|--------|------------|
| **Unblocks** | Unified encrypted evidence storage (XChaCha20 + Argon2id) |
| **Current Gap** | Python Depot (plaintext) vs C++ Bank (encrypted) — security divergence |
| **C++ Status** | Complete: SQLite + XChaCha20-Poly1305 + Argon2id, all tests PASS |
| **Risk** | MEDIUM — Evidence integrity divergence |
| **Effort** | 1 week (pybind11 module) |

### 5.2 Implementation

**File: `CMakeLists.txt` (add after line 184)**
```cmake
# Memory Bank Python Module
pybind11_add_module(memory_bank_python
    src/memory_bank/python/memory_bank_python.cpp
)
target_link_libraries(memory_bank_python PRIVATE memory_bank pybind11::module)
set_target_properties(memory_bank_python PROPERTIES PREFIX "")
```

**File: `src/memory_bank/python/memory_bank_python.cpp` (new)**
```cpp
#include <pybind11/pybind11.h>
#include <pybind11/stl.h>
#include "memory_bank/memory_bank.hpp"

namespace py = pybind11;
using namespace memory_bank;

PYBIND11_MODULE(memory_bank_python, m) {
    m.doc() = "AI Memory Bank - Encrypted SQLite Storage";

    py::class_<MemoryBank>(m, "MemoryBank")
        .def(py::init<>())
        .def("initialize", &MemoryBank::initialize)
        .def("store", &MemoryBank::store)
        .def("retrieve", &MemoryBank::retrieve)
        .def("query", &MemoryBank::query)
        .def("remove", &MemoryBank::remove)
        .def("approve_entry", &MemoryBank::approve_entry)
        .def("revoke_approval", &MemoryBank::revoke_approval)
        .def("verify_integrity", &MemoryBank::verify_integrity)
        .def("get_statistics", &MemoryBank::get_statistics);

    py::class_<Record>(m, "Record")
        .def(py::init<>())
        .def_readwrite("id", &Record::id)
        .def_readwrite("namespace", &Record::namespace_)
        .def_readwrite("key", &Record::key)
        .def_readwrite("value", &Record::value)
        .def_readwrite("type", &Record::type)
        .def_readwrite("version", &Record::version)
        .def_readwrite("created_at", &Record::created_at)
        .def_readwrite("modified_at", &Record::modified_at)
        .def_readwrite("approved", &Record::approved)
        .def_readwrite("tags", &Record::tags);

    m.def("create_memory_bank", []() { return std::make_unique<MemoryBankImpl>(); });
}
```

### 5.3 Migration Path
1. Build binding → `memory_bank_python.so`
2. Update `flow_server.py` `/api/memory` endpoints to use C++ Bank
3. Deprecate Python Depot write paths (keep read for compatibility)
4. One-way migration: Python Depot → C++ Bank

---

## 6. IMPLEMENTATION SEQUENCE (DEPENDENCY-AWARE)

```mermaid
graph TD
    A[JudgeServer Deploy<br/>1 day] --> B[FC_FLOW Core Link<br/>2 days]
    B --> C[Memory Bank Binding<br/>1 week]
    C --> D[Native AI Binding<br/>2-3 weeks]
    C --> E[Triage Binding<br/>3 days]
    C --> F[WP1/WP3/WP4 Bindings<br/>2 weeks]
    D --> G[Persistence + WebSocket<br/>1-2 weeks]
    G --> H[Sector 4 Dual Lock<br/>1 week]
```

**Parallel Tracks:**
- JudgeServer deploy (independent, P0)
- FC_FLOW core link (independent, P1)
- Memory Bank binding (depends on P1 for FC_FLOW integration)
- Native AI binding (can start after Memory Bank binding starts)

---

## 7. RESOURCE REQUIREMENTS

| Resource | Quantity | Notes |
|----------|----------|-------|
| Development time | 7-10 weeks | Solo developer, ARM64 Android/Termux |
| JudgeServer deployment | 1 day | Zero code changes |
| FC_FLOW core link | 2 days | CMake only |
| Memory Bank binding | 1 week | pybind11 |
| Native AI binding | 2-3 weeks | llama.cpp linkage + pybind11 |
| Triage binding | 3 days | pybind11 |
| WP1/WP3/WP4 bindings | 2 weeks | 3 parallel pybind11 modules |
| Persistence + WebSocket | 1-2 weeks | aiohttp/FastAPI + SQLite |

---

## 7. SUCCESS METRICS

| Metric | Target | Measurement |
|--------|--------|-------------|
| Real Green Light latency | < 100ms | `time curl` to JudgeServer |
| CrossBolt validation | Real 146/50/74 buffers | Dashboard shows `_meta.simulated: false` |
| Reflex halt | < 5ms | Dashboard validation returns real latency |
| Memory Bank encryption | XChaCha20 verified | Integrity verification passes |
| Native AI inference | < 500ms (gemma-2b) | Dashboard timing |
| Persistence | Survives restart | Sessions/pipelines restored |
| WebSocket terminal | < 50ms latency | WebSocket ping |

---

## 8. COMMANDER APPROVAL REQUIRED

Before proceeding with any implementation mission, the following decisions require explicit approval:

| Decision | Options | Recommendation |
|----------|---------|----------------|
| **JudgeServer mode** | TEST_MODE vs PRODUCTION | TEST_MODE first (1 hour) |
| **FC_FLOW CensorTest failures** | Accept pre-existing 3/10 vs fix first | Accept (documented) |
| **Native AI model** | Local (gemma-2b-q4) vs External first | External first (no RAM risk) |
| **Persistence backend** | SQLite vs Redis | SQLite (simpler) |
| **Async framework** | aiohttp vs FastAPI | FastAPI (OpenAPI) |
| **ANSI parser** | xterm.js vs custom | xterm.js (battle-tested) |

---

## 9. CONCLUSION

**No new integration mission needed for Execution Console — already complete.**

**Immediate action authorized:** Deploy JudgeServer (TEST_MODE) — 1 day, zero code changes, unblocks real Green Light.

**Next build mission:** FC_FLOW Core Link — 2 days, CMake only, unblocks real CrossBolt/Reflex/Censor.

**Following build mission:** Memory Bank Python Binding — 1 week, pybind11, unifies evidence storage.

**All security containment (R-010) complete.** Ready for Commander approval on next mission sequence.

---

**Report Location:** `/root/FlowStation-CommandCenter/repos/AI-FlowStation/reports/R-010_NEXT_INTEGRATION_REQUISITION.md`  
**Cross-Reference:** `R-010_SECURITY_CONTAINMENT_REPORT.md` (Section 5), `R-010_RUNTIME_AND_INTEGRATION_MATRIX.md`  
**Status:** ✅ DELIVERED — FOR COMMANDER APPROVAL