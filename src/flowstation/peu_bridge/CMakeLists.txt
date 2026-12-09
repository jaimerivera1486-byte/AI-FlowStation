# FlowStation ↔ PEU Bridge
# Provides controlled communication between FlowStation and Sovereign PEU

cmake_minimum_required(VERSION 3.16)

# Find nlohmann_json for C++ bridge
find_package(nlohmann_json 3.9.0 REQUIRED)

# C++ Bridge Library
add_library(peu_bridge STATIC
    peu_bridge.cpp
)

target_include_directories(peu_bridge PUBLIC
    ${CMAKE_CURRENT_SOURCE_DIR}
    ${CMAKE_SOURCE_DIR}/src/peu/include
    ${CMAKE_SOURCE_DIR}/src/peu/src
)

target_link_libraries(peu_bridge PUBLIC
    nlohmann_json::nlohmann_json
    Threads::Threads
    burners
)

# Install headers
install(FILES 
    ${CMAKE_CURRENT_SOURCE_DIR}/peu_bridge.hpp
    DESTINATION include/flowstation/peu_bridge
)

# Python bridge is deployed separately (no CMake needed)

# Tests for bridge
if(BUILD_TESTING)
    enable_testing()
    # Add bridge tests here when implemented
endif()
