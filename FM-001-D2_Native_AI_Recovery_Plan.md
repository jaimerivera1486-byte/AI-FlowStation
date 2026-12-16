# FM-001-D2: Native AI Source Reconstruction Plan

**Mission**: FM-DEMON-001 — Native AI Scout & First Working Build  
**Phase**: Phase 2 — Source Code Reconstruction  
**Classification**: FOUNDER-DIRECTED ENGINEERING MISSION — READ-ONLY INVESTIGATION + AUTHORIZED BUILD  
**Date**: 2026-12-14  
**Authority**: Founder / Sole Final Decision-Maker  

---

## 1. EXECUTIVE SUMMARY

The Native AI subsystem source files were deleted from the working tree. Build artifacts (`.o` object files and `.d` dependency files) remain intact. This report documents the reconstruction plan for the deleted source files.

**Key finding**: The Native AI subsystem existed as a working C++ implementation compiled into `libnative_ai.a` static library with a corresponding test executable `test_native_ai_model_provider`. All source files are deleted but can be reconstructed from build artifacts and dependency information.

---

## 2. RECONSTRUCTION PLAN

### 2.1 Files to Reconstruct

| File | Path | Status | Purpose |
|------|------|--------|---------|
| `src/native_ai/native_ai.cpp` | Deleted | Main Native AI daemon — coordinates all sub-components |
| `src/native_ai/compute_resource.cpp` | Deleted | Compute resource management |
| `src/native_ai/model_provider.cpp` | Deleted | AI model provider abstraction |
| `include/native_ai/native_ai.hpp` | Deleted | NativeAI class header |
| `include/native_ai/compute_resource.hpp` | Deleted | RecoveryLifecycleEngine header |
| `include/native_ai/model_provider.hpp` | Deleted | ModelProvider class header |

### 2.2 Build System Changes

| File | Change |
|------|--------|
| `src/peu/src/CMakeLists.txt` | Add `src/native_ai/` subdirectory or add source files to burners library |
| `src/peu/src/CMakeLists.txt` | Add `include/native_ai/` to include directories |

---

## 3. RECONSTRUCTION STRATEGY

### 3.1 Evidence Sources

1. **Build artifacts**: `.o` files confirm source files existed and compiled successfully
2. **Dependency files** (`.d`): Record exact include paths and header dependencies
3. **Existing headers**: `mesh_types.h`, `erm_arbitrator.hpp`, `buzzkill.hpp`, `peu_bridge.hpp`, `peer_bridge.hpp` provide API contracts
4. **Build configuration**: `CMAKE_CXX_STANDARD=20`, GCC 14.2, specific include paths

### 3.2 Reconstruction Approach

For each deleted source file:

1. **Header files**: Reconstruct based on `.d` dependency includes and known class names from component naming conventions
2. **Source files**: Implement based on class names, method names inferred from usage patterns, and integration with existing PEU components
3. **Build integration**: Add to CMakeLists.txt with same compile flags as original

---

## 4. COMPONENT SPECIFICATIONS

### 4.1 NativeAI (`native_ai.cpp` / `native_ai.hpp`)

**Purpose**: Main Native AI entry point — coordinates all sub-components

**Methods** (inferred from usage):
- `NativeAI()` — constructor
- `~NativeAI()` — destructor
- `initialize()` — initialize all sub-components
- `shutdown()` — clean shutdown
- `is_ready()` — check if ready for inference
- `process()` — process a request through the pipeline

**Dependencies**: TokenEngine, FuelFlow, GateStats, PredatorGate, ERMArbitrator

### 4.2 RecoveryLifecycleEngine (`compute_resource.cpp` / `compute_resource.hpp`)

**Purpose**: Manage recovery lifecycle for compute resources

**Methods** (inferred from usage):
- `RecoveryLifecycleEngine()` — constructor
- `~RecoveryLifecycleEngine()` — destructor
- `initialize()` — initialize recovery state
- `shutdown()` — clean shutdown
- `is_ready()` — check readiness
- `recover()` — initiate recovery process

**Dependencies**: ERMArbitrator, PredatorGate

### 4.3 ModelProvider (`model_provider.cpp` / `model_provider.hpp`)

**Purpose**: Provide AI model inference capabilities

**Methods** (inferred from usage):
- `ModelProvider()` — constructor
- `~ModelProvider()` — destructor
- `initialize()` — initialize model provider
- `shutdown()` — clean shutdown
- `is_available()` — check if provider is available
- `predict()` — run inference
- `get_capabilities()` — return supported capabilities

**Dependencies**: ERMArbitrator, PredatorGate, PEUBridge

---

## 5. BUILD INTEGRATION

### 5.1 CMakeLists.txt Changes

Add to `src/peu/src/CMakeLists.txt`:

```cmake
# ─── Native AI Foundation ───
# Native AI — local AI inference engine
# PEU comes first — sovereign security, authority, containment, evidence, verification, recovery
add_subdirectory(src/native_ai)
```

Create `src/native_ai/CMakeLists.txt`:

```cmake
# Native AI Foundation
# Provides local AI inference capabilities
# PEU comes first — sovereign security, authority, containment, evidence, verification, recovery
add_library(native_ai STATIC
    native_ai.cpp
    compute_resource.cpp
    model_provider.cpp
)

target_include_directories(native_ai PUBLIC
    ${CMAKE_SOURCE_DIR}/include/native_ai
    ${CMAKE_SOURCE_DIR}/src/peu/src
    ${CMAKE_SOURCE_DIR}/src/peu/include
)

target_link_libraries(native_ai PUBLIC
    burners
    OpenSSL::Crypto
    Threads::Threads
)

enable_perf(native_ai)
```

Add to root `CMakeLists.txt`:
```cmake
add_subdirectory(src/native_ai)
```

---

## 6. IMPLEMENTATION PLAN

| Step | Action | Est. Time |
|------|--------|-----------|
| 1 | Create directory structure (`src/native_ai/`, `include/native_ai/`) | 5 min |
| 2 | Create header files (`native_ai.hpp`, `compute_resource.hpp`, `model_provider.hpp`) | 30 min |
| 3 | Create source files (`native_ai.cpp`, `compute_resource.cpp`, `model_provider.cpp`) | 1 hour |
| 4 | Update CMakeLists.txt (root + src/peu/src/) | 15 min |
| 5 | Build and fix compilation errors | 30 min |
| 6 | Run existing tests | 10 min |
| 7 | Add small improvement (e.g., add a missing feature or improve error handling) | 1 hour |
| 8 | Rebuild and retest | 30 min |

**Total estimated effort: 3-4 hours**

---

## 7. SOURCE EVIDENCE INDEX

| Ref | File | Repository | Commit |
|-----|------|------------|--------|
| R-01 | `build/CMakeFiles/native_ai.dir/src/native_ai/native_ai.cpp.o.d` | AI-FlowStation | Build artifacts |
| R-02 | `build/CMakeFiles/native_ai.dir/src/native_ai/compute_resource.cpp.o.d` | AI-FlowStation | Build artifacts |
| R-03 | `build/CMakeFiles/native_ai.dir/src/native_ai/model_provider.cpp.o.d` | AI-FlowStation | Build artifacts |
| R-04 | `build/CMakeFiles/test_native_ai_model_provider.dir/tests/test_native_ai_model_provider.cpp.o.d` | AI-FlowStation | Build artifacts |
| R-05 | `build/libnative_ai.a` | AI-FlowStation | Build artifacts |
| R-06 | `build/test_native_ai_model_provider` | AI-FlowStation | Build artifacts |
| R-07 | `src/peu/src/CMakeLists.txt` | AI-FlowStation | `9f0d98f` |

---

**End of Report FM-001-D2 — Native AI Source Reconstruction Plan**

**Next: FM-001-D3 — Source Code Reconstruction Implementation**