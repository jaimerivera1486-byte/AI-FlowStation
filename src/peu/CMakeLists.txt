cmake_minimum_required(VERSION 3.16)
project(Sovereign_PEU VERSION 0.1 LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_POSITION_INDEPENDENT_CODE ON)

# Default build type
if(NOT CMAKE_BUILD_TYPE)
  set(CMAKE_BUILD_TYPE Release CACHE STRING "Build type" FORCE)
endif()

# Dependencies
find_package(OpenSSL REQUIRED)
find_package(Threads REQUIRED)
find_package(GTest REQUIRED)

# Global include path
include_directories(${CMAKE_SOURCE_DIR}/include)

# Perf macro (extend with -O3 -march=native if desired)
macro(enable_perf target)
  target_compile_options(${target} PRIVATE -O2)
endmacro()

# CTest must be enabled BEFORE add_subdirectory calls
enable_testing()

# Subdirectories
add_subdirectory(src)
add_subdirectory(tests)

# Daemon executable
if(EXISTS ${CMAKE_SOURCE_DIR}/src/daemon/CMakeLists.txt)
  add_subdirectory(src/daemon)
endif()
