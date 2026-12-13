cmake_minimum_required(VERSION 3.20)
project(AI-FlowStation VERSION 1.0.0 LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 23)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_POSITION_INDEPENDENT_CODE ON)
set(CMAKE_EXPORT_COMPILE_COMMANDS ON)

# Dependencies
find_package(Threads REQUIRED)
find_package(OpenSSL REQUIRED)

# Find SQLite3
find_package(SQLite3 REQUIRED)

# Find libsodium
find_package(PkgConfig REQUIRED)
pkg_check_modules(SODIUM REQUIRED libsodium)
if(NOT SODIUM_FOUND)
    message(FATAL_ERROR "libsodium not found - required for Memory Bank encryption")
endif()

# Find nlohmann/json (system package installed)
find_package(nlohmann_json 3.11 REQUIRED)

# Include directories
include_directories(${CMAKE_SOURCE_DIR}/include)
include_directories(${CMAKE_SOURCE_DIR}/src)

# ═════════════════════════════════════════════════════════════════════════════════
# FC_FLOW Core Engine (Division 4 reference implementation)
# ═════════════════════════════════════════════════════════════════════════════════
# Add Division 4 FC_FLOW core_engine as subdirectory for CrossBolt, REFLEX, etc.
# Path: ../FC_FLOW-/core_engine (relative to AI-FlowStation source)
if(EXISTS "${CMAKE_SOURCE_DIR}/../FC_FLOW-/core_engine/CMakeLists.txt")
    add_subdirectory(${CMAKE_SOURCE_DIR}/../FC_FLOW-/core_engine fc_flow_core_build)
    set(FC_FLOW_CORE_AVAILABLE TRUE)
    message(STATUS "FC_FLOW Core Engine found at ${CMAKE_SOURCE_DIR}/../FC_FLOW-/core_engine")
else()
    set(FC_FLOW_CORE_AVAILABLE FALSE)
    message(WARNING "FC_FLOW Core Engine not found - CrossBolt will use fallback implementation")
endif()

# ═════════════════════════════════════════════════════════════════════════════════
# PEU Security Adapter Library (Division 1 integration)
# ═════════════════════════════════════════════════════════════════════════════════
add_library(peu_adapter STATIC
    src/peu/peu_adapter.cpp
    src/peu/peu_adapter_real.cpp
)

target_include_directories(peu_adapter PUBLIC
    ${CMAKE_SOURCE_DIR}/include
)

target_link_libraries(peu_adapter PUBLIC
    nlohmann_json::nlohmann_json
    OpenSSL::Crypto
    Threads::Threads
)

# ═════════════════════════════════════════════════════════════════════════════════
# FC_FLOW Adapter Library (Division 4 integration)
# ════════════════════════════════════════════════════════════════════════════════
add_library(fc_flow_adapter STATIC
    src/fc_flow/fc_flow_adapter.cpp
)

target_include_directories(fc_flow_adapter PUBLIC
    ${CMAKE_SOURCE_DIR}/include/fc_flow
)

target_link_libraries(fc_flow_adapter PUBLIC
    Threads::Threads
)

# Link against FC_FLOW Core Engine (Division 4 reference implementation)
if(FC_FLOW_CORE_AVAILABLE)
    target_link_libraries(fc_flow_adapter PUBLIC fc_flow_core)
    target_include_directories(fc_flow_adapter PUBLIC ${CMAKE_SOURCE_DIR}/../FC_FLOW-/core_engine/include)
    target_compile_definitions(fc_flow_adapter PUBLIC FC_FLOW_DIV4_AVAILABLE)
    message(STATUS "FC_FLOW Adapter linked with Division 4 fc_flow_core")
else()
    # Fallback: check for libsodium (required for CrossBolt fallback)
    find_package(PkgConfig REQUIRED)
    pkg_check_modules(SODIUM QUIET libsodium)
    if(SODIUM_FOUND)
        target_link_libraries(fc_flow_adapter PUBLIC ${SODIUM_LIBRARIES})
        target_include_directories(fc_flow_adapter PUBLIC ${SODIUM_INCLUDE_DIRS})
        add_definitions(-DHAVE_SODIUM)
        message(STATUS "FC_FLOW Adapter using fallback with libsodium")
    else()
        message(WARNING "libsodium not found - CrossBolt will be unavailable")
    endif()
endif()

# ════════════════════════════════════════════════════════════════════════════════
# Native AI Library (Division 5)
# ════════════════════════════════════════════════════════════════════════════════
add_library(native_ai STATIC
    src/native_ai/native_ai.cpp
    src/native_ai/model_provider.cpp
    src/native_ai/compute_resource.cpp
)

target_include_directories(native_ai PUBLIC
    ${CMAKE_SOURCE_DIR}/include/native_ai
)

target_link_libraries(native_ai PUBLIC
    Threads::Threads
    OpenSSL::Crypto
)

# ════════════════════════════════════════════════════════════════════════════════
# Triage Monitus Adapter Library (Division 3 integration)
# ═══════════════════════════════════════════════════════════════════════════════
add_library(triage_adapter STATIC
    src/triage/triage_adapter.cpp
)

target_include_directories(triage_adapter PUBLIC
    ${CMAKE_SOURCE_DIR}/include/triage
)

target_link_libraries(triage_adapter PUBLIC
    Threads::Threads
)

# ════════════════════════════════════════════════════════════════════════════════
# Operator Shell Library (MF Operator Shell — Real PTY Terminal)
# ════════════════════════════════════════════════════════════════════════════════
add_library(operator_shell STATIC
    src/operator/shell.cpp
)

target_include_directories(operator_shell PUBLIC
    ${CMAKE_SOURCE_DIR}/include/operator
)

target_link_libraries(operator_shell PUBLIC
    Threads::Threads
)

# ════════════════════════════════════════════════════════════════════════════════
# Execution Console Library (FORGE → LOCK → SPLIT → SORT → INTEGRATE → VERIFY)
# ════════════════════════════════════════════════════════════════════════════════
add_library(execution_console STATIC
    src/execution/console.cpp
)

target_include_directories(execution_console PUBLIC
    ${CMAKE_SOURCE_DIR}/include/execution
)

target_link_libraries(execution_console PUBLIC
    Threads::Threads
)

# ════════════════════════════════════════════════════════════════════════════════
# pybind11 Python Bindings
# ═══════════════════════════════════════════════════════════════════════════════
find_package(pybind11 REQUIRED)

# Operator Shell Python Module
pybind11_add_module(operator_shell_python
    src/operator/python/operator_shell_python.cpp
)
target_link_libraries(operator_shell_python PRIVATE operator_shell peu_adapter pybind11::module)
set_target_properties(operator_shell_python PROPERTIES PREFIX "")

# Execution Console Python Module
pybind11_add_module(execution_console_python
    src/execution/python/execution_console_python.cpp
)
target_link_libraries(execution_console_python PRIVATE execution_console peu_adapter pybind11::module)
set_target_properties(execution_console_python PROPERTIES PREFIX "")

# PEU Adapter Python Module
pybind11_add_module(peu_adapter_python
    src/peu/python/peu_adapter_python.cpp
)
target_link_libraries(peu_adapter_python PRIVATE peu_adapter pybind11::module)
set_target_properties(peu_adapter_python PROPERTIES PREFIX "")

# ════════════════════════════════════════════════════════════════════════════════
# Operator Auth Library (WP1 - Native Operator Authentication)
# ═══════════════════════════════════════════════════════════════════════════════
# Operator Auth Library (WP1 - Native Operator Authentication)
# ════════════════════════════════════════════════════════════════════════════════
add_library(operator_auth STATIC
    src/operator_auth/operator_auth.cpp
)

target_include_directories(operator_auth PUBLIC
    ${CMAKE_SOURCE_DIR}/include/operator_auth
)

target_link_libraries(operator_auth PUBLIC
    OpenSSL::Crypto
    Threads::Threads
)

# ═════════════════════════════════════════════════════════════════════════════════
# Memory Bank Library (WP2 - AI Memory Bank)
# ═══════════════════════════════════════════════════════════════════════════════
add_library(memory_bank STATIC
    src/memory_bank/memory_bank.cpp
)

target_include_directories(memory_bank PUBLIC
    ${CMAKE_SOURCE_DIR}/include/memory_bank
)

target_link_libraries(memory_bank PUBLIC
    SQLite::SQLite3
    ${SODIUM_LIBRARIES}
    OpenSSL::Crypto
    Threads::Threads
)
target_include_directories(memory_bank PUBLIC ${SODIUM_INCLUDE_DIRS})

# ════════════════════════════════════════════════════════════════════════════════
# AI Access Control Library (WP3 - AI Access Control)
# ═══════════════════════════════════════════════════════════════════════════════
add_library(ai_access_control STATIC
    src/ai_access_control/ai_access_control.cpp
)

target_include_directories(ai_access_control PUBLIC
    ${CMAKE_SOURCE_DIR}/include/ai_access_control
)

target_link_libraries(ai_access_control PUBLIC
    OpenSSL::Crypto
    Threads::Threads
)

# ═══════════════════════════════════════════════════════════════════════════════
# Pipeline Auth Library (WP4 - Pipeline Authorization Wrappers)
# ══════════════════════════════════════════════════════════════════════════════
add_library(pipeline_auth STATIC
    src/pipeline_auth/pipeline_auth.cpp
)

target_include_directories(pipeline_auth PUBLIC
    ${CMAKE_SOURCE_DIR}/include/pipeline_auth
)

target_link_libraries(pipeline_auth PUBLIC
    operator_auth
    memory_bank
    ai_access_control
    peu_adapter
    Threads::Threads
)

# ════════════════════════════════════════════════════════════════════════════════
# Integration Library (cross-division adapters)
# ════════════════════════════════════════════════════════════════════════════════
add_library(integration_adapter STATIC
    src/integration/integration.cpp
)

target_include_directories(integration_adapter PUBLIC
    ${CMAKE_SOURCE_DIR}/include/integration
)

target_link_libraries(integration_adapter PUBLIC
    peu_adapter
    fc_flow_adapter
    triage_adapter
    native_ai
    operator_shell
    execution_console
    Threads::Threads
)

# ════════════════════════════════════════════════════════════════════════════════
# Tests
# ════════════════════════════════════════════════════════════════════════════════
enable_testing()

# Test: PEU Governance
add_executable(test_peu_governance tests/test_peu_governance.cpp)
target_link_libraries(test_peu_governance PRIVATE peu_adapter)
add_test(NAME test_peu_governance COMMAND test_peu_governance)

# Test: Turf Control
add_executable(test_turf_control tests/test_turf_control.cpp)
target_link_libraries(test_turf_control PRIVATE peu_adapter)
add_test(NAME test_turf_control COMMAND test_turf_control)

# Test: CrossBolt
add_executable(test_crossbolt_adapter tests/test_crossbolt_adapter.cpp)
if(FC_FLOW_CORE_AVAILABLE)
    target_link_libraries(test_crossbolt_adapter PRIVATE fc_flow_adapter fc_flow_core)
else()
    target_link_libraries(test_crossbolt_adapter PRIVATE fc_flow_adapter ${SODIUM_LIBRARIES})
endif()
add_test(NAME test_crossbolt_adapter COMMAND test_crossbolt_adapter)

# Test: Reflex Engine
add_executable(test_reflex_adapter tests/test_reflex_adapter.cpp)
target_link_libraries(test_reflex_adapter PRIVATE fc_flow_adapter)
add_test(NAME test_reflex_adapter COMMAND test_reflex_adapter)

# Test: Integration
add_executable(test_integration tests/test_integration.cpp)
target_link_libraries(test_integration PRIVATE integration_adapter)
add_test(NAME test_integration COMMAND test_integration)

# Test: Triage Monitus
add_executable(test_triage_adapter tests/test_triage_adapter.cpp)
target_link_libraries(test_triage_adapter PRIVATE triage_adapter)
add_test(NAME test_triage_adapter COMMAND test_triage_adapter)

# Test: Native AI Model Provider (WP3)
add_executable(test_native_ai_model_provider tests/test_native_ai_model_provider.cpp)
target_link_libraries(test_native_ai_model_provider PRIVATE native_ai peu_adapter)
add_test(NAME test_native_ai_model_provider COMMAND test_native_ai_model_provider)

# Test: Compute Resource (WP4)
add_executable(test_compute_resource tests/test_compute_resource.cpp)
target_link_libraries(test_compute_resource PRIVATE native_ai)
add_test(NAME test_compute_resource COMMAND test_compute_resource)

# Test: Operator Shell
add_executable(test_operator_shell tests/test_operator_shell.cpp)
target_link_libraries(test_operator_shell PRIVATE operator_shell peu_adapter)
add_test(NAME test_operator_shell COMMAND test_operator_shell)

# Test: Execution Console
add_executable(test_execution_console tests/test_execution_console.cpp)
target_link_libraries(test_execution_console PRIVATE execution_console peu_adapter)
add_test(NAME test_execution_console COMMAND test_execution_console)


# Test: Operator Auth (WP1)
add_executable(test_operator_auth tests/test_operator_auth.cpp)
target_link_libraries(test_operator_auth PRIVATE operator_auth)
add_test(NAME test_operator_auth COMMAND test_operator_auth)

# Test: Memory Bank (WP2)
add_executable(test_memory_bank tests/test_memory_bank.cpp)
target_link_libraries(test_memory_bank PRIVATE memory_bank operator_auth)
add_test(NAME test_memory_bank COMMAND test_memory_bank)

# Test: AI Access Control (WP3)
add_executable(test_ai_access_control tests/test_ai_access_control.cpp)
target_link_libraries(test_ai_access_control PRIVATE ai_access_control operator_auth)
add_test(NAME test_ai_access_control COMMAND test_ai_access_control)

# Test: Pipeline Auth (WP4)
add_executable(test_pipeline_auth tests/test_pipeline_auth.cpp)
target_link_libraries(test_pipeline_auth PRIVATE pipeline_auth operator_auth memory_bank ai_access_control peu_adapter)
add_test(NAME test_pipeline_auth COMMAND test_pipeline_auth)

# Test: Real PEU Adapter (Mission 028)
add_executable(test_peu_adapter_real tests/test_peu_adapter_real.cpp)
target_link_libraries(test_peu_adapter_real PRIVATE peu_adapter)
add_test(NAME test_peu_adapter_real COMMAND test_peu_adapter_real)

# ════════════════════════════════════════════════════════════════════════════════
# Build options
# ════════════════════════════════════════════════════════════════════════════════
if(NOT CMAKE_BUILD_TYPE)
    set(CMAKE_BUILD_TYPE Release CACHE STRING "Build type" FORCE)
endif()

# Per-target strict warnings for AI-FlowStation libraries
function(apply_strict_warnings target)
    target_compile_options(${target} PRIVATE
        -Wall -Wextra -Wpedantic -Werror
        -Wno-unused-parameter
        -Wno-unused-variable
        -Wno-missing-field-initializers
    )
endfunction()

# Apply to our libraries
apply_strict_warnings(peu_adapter)
apply_strict_warnings(fc_flow_adapter)
apply_strict_warnings(native_ai)
apply_strict_warnings(triage_adapter)
apply_strict_warnings(operator_shell)
apply_strict_warnings(execution_console)
apply_strict_warnings(integration_adapter)
apply_strict_warnings(operator_auth)
apply_strict_warnings(memory_bank)
apply_strict_warnings(ai_access_control)
apply_strict_warnings(pipeline_auth)

# Apply to our tests
apply_strict_warnings(test_peu_governance)
apply_strict_warnings(test_turf_control)
apply_strict_warnings(test_crossbolt_adapter)
apply_strict_warnings(test_reflex_adapter)
apply_strict_warnings(test_integration)
apply_strict_warnings(test_triage_adapter)
apply_strict_warnings(test_native_ai_model_provider)
apply_strict_warnings(test_compute_resource)
apply_strict_warnings(test_operator_shell)
apply_strict_warnings(test_execution_console)
apply_strict_warnings(test_operator_auth)
apply_strict_warnings(test_memory_bank)
apply_strict_warnings(test_ai_access_control)
apply_strict_warnings(test_pipeline_auth)

# Sovereign PEU foundation is subordinate to no FlowStation component:
# LawGic (Room 2) remains the sole judge and Room 0 retains SOC authority.
add_subdirectory(src/peu)
add_subdirectory(src/flowstation/peu_bridge)
