cmake_minimum_required(VERSION 3.16)
project(AI_FlowStation VERSION 1.0 LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_POSITION_INDEPENDENT_CODE ON)

if(NOT CMAKE_BUILD_TYPE)
  set(CMAKE_BUILD_TYPE Release CACHE STRING "Build type" FORCE)
endif()

# Dependencies
find_package(OpenSSL REQUIRED)
find_package(Threads REQUIRED)
find_package(GTest REQUIRED)
find_package(nlohmann_json 3.9.0 REQUIRED)

# Enable testing
enable_testing()

# ─── Sovereign PEU Foundation ───
# PEU comes first — sovereign security, authority, containment, evidence, verification, recovery
add_subdirectory(src/peu)

# ─── FlowStation Bridge ───
# Controlled communication between FlowStation and PEU
# PEU comes first. FlowStation must not acquire PEU enforcement authority.
add_subdirectory(src/flowstation/peu_bridge)

# ─── PEU Foundation Interface Library ───
# Provides FlowStation access to PEU functionality
add_library(peu_foundation INTERFACE)
target_link_libraries(peu_foundation INTERFACE burners)
target_include_directories(peu_foundation INTERFACE
    ${CMAKE_SOURCE_DIR}/src/peu/include
    ${CMAKE_SOURCE_DIR}/src/peu/src
    ${CMAKE_SOURCE_DIR}/src/flowstation/peu_bridge
)

# FlowStation Bridge Library
target_link_libraries(peu_foundation INTERFACE peu_bridge)

# ─── FlowStation Integration ───
# FlowStation: development orchestration, workflows, automation, coordination
# PEU comes first. FlowStation must not acquire PEU enforcement authority
# merely because the systems are connected.
# Communication only via shared/ directory interface (pin, session, audit.log)

# ─── Custom Targets ───
# Build PEU daemon
add_custom_target(peu_daemon DEPENDS sovereign_daemon)

# Build all PEU tests
add_custom_target(peu_tests DEPENDS
    test_room2
    test_aead
    test_integration_authority
    test_cah_integration
    test_nonce_store
    test_transfer_token
    test_decoy_token
    test_stress_bench
)

# Build FlowStation bridge tests (when implemented)
add_custom_target(flowstation_bridge_tests)

# ─── Installation ───
install(TARGETS burners
    ARCHIVE DESTINATION lib
    LIBRARY DESTINATION lib
    RUNTIME DESTINATION bin
)

install(TARGETS peu_bridge
    ARCHIVE DESTINATION lib
    LIBRARY DESTINATION lib
)

install(DIRECTORY ${CMAKE_SOURCE_DIR}/src/peu/include/
    DESTINATION include/sovereign_peu
    FILES_MATCHING PATTERN "*.h" PATTERN "*.hpp"
)

install(FILES 
    ${CMAKE_SOURCE_DIR}/src/flowstation/peu_bridge/peu_bridge.hpp
    DESTINATION include/flowstation/peu_bridge
)

# ─── Documentation ───
add_custom_target(docs_peu
    COMMAND ${CMAKE_COMMAND} -E echo "PEU Foundation documentation in docs/peu-rebuild/"
    COMMENT "PEU Foundation documentation reference"
)

# ─── Python Bridge ───
# The FlowStation Python layer (pipeline, dashboard, governance) communicates with PEU
# via the shared/ directory interface (pin, session, audit.log)
# Python bridge is deployed separately: src/flowstation/peu_bridge/__init__.py

