# SEU PoC — Sector Enforcement Unit Proof of Concept
# Builds all rooms + shared components into test executable

cmake_minimum_required(VERSION 3.16)
project(SEU_PoC LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

# Build type
if(NOT CMAKE_BUILD_TYPE)
    set(CMAKE_BUILD_TYPE Debug)
endif()

# Compiler warnings
set(CMAKE_CXX_FLAGS "${CMAKE_CXX_FLAGS} -Wall -Wextra -Wpedantic -Werror=return-type")

# Find OpenSSL
find_package(OpenSSL REQUIRED)

# Find pthread
find_package(Threads REQUIRED)

# ─────────────────────────────────────────────────────────────
# SOVEREIGN PEU SOURCE ROOT
# ─────────────────────────────────────────────────────────────
set(SOVEREIGN_PEU_ROOT "/root/FlowStation-CommandCenter/repos/Sovereign_PEU")

# ─────────────────────────────────────────────────────────────
# SHARED COMPONENTS (Burners)
# ─────────────────────────────────────────────────────────────

add_library(sovereign_burners STATIC
    ${SOVEREIGN_PEU_ROOT}/src/burners/token.cpp
    ${SOVEREIGN_PEU_ROOT}/src/burners/erm.cpp
    ${SOVEREIGN_PEU_ROOT}/src/burners/buzzkill.cpp
    ${SOVEREIGN_PEU_ROOT}/src/burners/fuel_flow.cpp
    ${SOVEREIGN_PEU_ROOT}/src/burners/gate_stats.cpp
    ${SOVEREIGN_PEU_ROOT}/src/burners/predator_gate.cpp
    ${SOVEREIGN_PEU_ROOT}/src/burners/ram_wiper.cpp
    ${SOVEREIGN_PEU_ROOT}/src/burners/undisputed_coin.cpp
)

target_include_directories(sovereign_burners PUBLIC
    ${SOVEREIGN_PEU_ROOT}/include
    ${SOVEREIGN_PEU_ROOT}/src/burners
    ${SOVEREIGN_PEU_ROOT}/src/core
)

target_link_libraries(sovereign_burners PUBLIC
    sovereign_integration
    OpenSSL::SSL OpenSSL::Crypto
    Threads::Threads
)

# ─────────────────────────────────────────────────────────────
# 8CV COMPONENTS (in src/core/)
# ─────────────────────────────────────────────────────────────

add_library(sovereign_8cv STATIC
    ${SOVEREIGN_PEU_ROOT}/src/core/energy_bank.cpp
    ${SOVEREIGN_PEU_ROOT}/src/core/stabilizer.cpp
    ${SOVEREIGN_PEU_ROOT}/src/core/fc_flow_core.cpp
    ${SOVEREIGN_PEU_ROOT}/src/core/eight_cv.cpp
)

target_include_directories(sovereign_8cv PUBLIC
    ${SOVEREIGN_PEU_ROOT}/include
    ${SOVEREIGN_PEU_ROOT}/src/core
    ${SOVEREIGN_PEU_ROOT}/src/burners
)

target_link_libraries(sovereign_8cv PUBLIC
    sovereign_burners
)

# ─────────────────────────────────────────────────────────────
# RELAY COMPONENTS
# ─────────────────────────────────────────────────────────────

add_library(sovereign_relay STATIC
    ${SOVEREIGN_PEU_ROOT}/src/relay/unix_relay.cpp
)

target_include_directories(sovereign_relay PUBLIC
    ${SOVEREIGN_PEU_ROOT}/include
    ${SOVEREIGN_PEU_ROOT}/src/relay
    ${SOVEREIGN_PEU_ROOT}/src/core
)

target_link_libraries(sovereign_relay PUBLIC
    sovereign_burners
)

# ─────────────────────────────────────────────────────────────
# INTEGRATION COMPONENTS
# ─────────────────────────────────────────────────────────────

add_library(sovereign_integration STATIC
    ${SOVEREIGN_PEU_ROOT}/src/integration/green_light_trigger.cpp
    ${SOVEREIGN_PEU_ROOT}/src/integration/erm_bridge.cpp
    ${SOVEREIGN_PEU_ROOT}/src/auth/judge_bridge.cpp
)

target_include_directories(sovereign_integration PUBLIC
    ${SOVEREIGN_PEU_ROOT}/include
    ${SOVEREIGN_PEU_ROOT}/src/integration
    ${SOVEREIGN_PEU_ROOT}/src/auth
    ${SOVEREIGN_PEU_ROOT}/src/core
    ${SOVEREIGN_PEU_ROOT}/src/burners
    ${SOVEREIGN_PEU_ROOT}/src/relay
)

target_link_libraries(sovereign_integration PUBLIC
    sovereign_burners
    sovereign_relay
)

# ─────────────────────────────────────────────────────────────
# ROOM CORES
# ─────────────────────────────────────────────────────────────

# Room 1 - 3FA-CRT
add_library(room1_3fa STATIC
    ${SOVEREIGN_PEU_ROOT}/src/rooms/room1_3fa_cert/room_core.cpp
    ${SOVEREIGN_PEU_ROOT}/src/rooms/room1_3fa_cert/room1.cpp
)

target_include_directories(room1_3fa PUBLIC
    ${SOVEREIGN_PEU_ROOT}/include
    ${SOVEREIGN_PEU_ROOT}/src/rooms/room1_3fa_cert
    ${SOVEREIGN_PEU_ROOT}/src/burners
    ${SOVEREIGN_PEU_ROOT}/src/core
    ${SOVEREIGN_PEU_ROOT}/src/relay
)

target_link_libraries(room1_3fa PUBLIC
    sovereign_burners
    sovereign_8cv
    sovereign_relay
)

# Room 2 - LawGic (Judge)
add_library(room2_lawgic STATIC
    ${SOVEREIGN_PEU_ROOT}/src/rooms/room2_lawgic/room_core.cpp
)

target_include_directories(room2_lawgic PUBLIC
    ${SOVEREIGN_PEU_ROOT}/include
    ${SOVEREIGN_PEU_ROOT}/src/rooms/room2_lawgic
    ${SOVEREIGN_PEU_ROOT}/src/burners
    ${SOVEREIGN_PEU_ROOT}/src/core
    ${SOVEREIGN_PEU_ROOT}/src/relay
    ${SOVEREIGN_PEU_ROOT}/src/integration
    ${SOVEREIGN_PEU_ROOT}/src/auth
)

target_link_libraries(room2_lawgic PUBLIC
    sovereign_burners
    sovereign_8cv
    sovereign_relay
    sovereign_integration
)

# Room 3 - Retribution Force
add_library(room3_retribution STATIC
    ${SOVEREIGN_PEU_ROOT}/src/rooms/room3_retribution/room_core.cpp
)

target_include_directories(room3_retribution PUBLIC
    ${SOVEREIGN_PEU_ROOT}/include
    ${SOVEREIGN_PEU_ROOT}/src/rooms/room3_retribution
    ${SOVEREIGN_PEU_ROOT}/src/burners
    ${SOVEREIGN_PEU_ROOT}/src/core
    ${SOVEREIGN_PEU_ROOT}/src/relay
)

target_link_libraries(room3_retribution PUBLIC
    sovereign_burners
    sovereign_8cv
    sovereign_relay
)

# Room 4 - AiZone Control
add_library(room4_aizone STATIC
    ${SOVEREIGN_PEU_ROOT}/src/rooms/room4_aizone/room_core.cpp
    ${SOVEREIGN_PEU_ROOT}/src/rooms/room4_aizone/aizone.cpp
    ${SOVEREIGN_PEU_ROOT}/src/rooms/room4_aizone/tank_doctrine.cpp
)

target_include_directories(room4_aizone PUBLIC
    ${SOVEREIGN_PEU_ROOT}/include
    ${SOVEREIGN_PEU_ROOT}/src/rooms/room4_aizone
    ${SOVEREIGN_PEU_ROOT}/src/burners
    ${SOVEREIGN_PEU_ROOT}/src/core
    ${SOVEREIGN_PEU_ROOT}/src/relay
)

target_link_libraries(room4_aizone PUBLIC
    sovereign_burners
    sovereign_8cv
    sovereign_relay
)

# Room 5 - SIT Doom Squad
add_library(room5_sit STATIC
    ${SOVEREIGN_PEU_ROOT}/src/rooms/room5_sit/room_core.cpp
    ${SOVEREIGN_PEU_ROOT}/src/rooms/room5_sit/sit.cpp
)

target_include_directories(room5_sit PUBLIC
    ${SOVEREIGN_PEU_ROOT}/include
    ${SOVEREIGN_PEU_ROOT}/src/rooms/room5_sit
    ${SOVEREIGN_PEU_ROOT}/src/burners
    ${SOVEREIGN_PEU_ROOT}/src/core
    ${SOVEREIGN_PEU_ROOT}/src/relay
    ${SOVEREIGN_PEU_ROOT}/src/integration
)

target_link_libraries(room5_sit PUBLIC
    sovereign_burners
    sovereign_8cv
    sovereign_relay
    sovereign_integration
)

# ─────────────────────────────────────────────────────────────
# SCRAMBLE BOOT
# ─────────────────────────────────────────────────────────────

add_library(sovereign_scramble STATIC
    ${SOVEREIGN_PEU_ROOT}/src/burners/scramble_boot.cpp
)

target_include_directories(sovereign_scramble PUBLIC
    ${SOVEREIGN_PEU_ROOT}/include
    ${SOVEREIGN_PEU_ROOT}/src/burners
    ${SOVEREIGN_PEU_ROOT}/src/core
)

target_link_libraries(sovereign_scramble PUBLIC
    sovereign_burners
    sovereign_8cv
)

# ─────────────────────────────────────────────────────────────
# PoC TEST EXECUTABLE
# ─────────────────────────────────────────────────────────────

# Only test_main.cpp exists - others are embedded in test_main.cpp
add_executable(seu_poc_test
    test_main.cpp
)

target_include_directories(seu_poc_test PRIVATE
    ${SOVEREIGN_PEU_ROOT}/include
    ${SOVEREIGN_PEU_ROOT}/src/burners
    ${SOVEREIGN_PEU_ROOT}/src/core
    ${SOVEREIGN_PEU_ROOT}/src/relay
    ${SOVEREIGN_PEU_ROOT}/src/integration
    ${SOVEREIGN_PEU_ROOT}/src/auth
    ${SOVEREIGN_PEU_ROOT}/src/rooms/room1_3fa_cert
    ${SOVEREIGN_PEU_ROOT}/src/rooms/room2_lawgic
    ${SOVEREIGN_PEU_ROOT}/src/rooms/room3_retribution
    ${SOVEREIGN_PEU_ROOT}/src/rooms/room4_aizone
    ${SOVEREIGN_PEU_ROOT}/src/rooms/room5_sit
    ${SOVEREIGN_PEU_ROOT}/src/rooms/room1_3fa_cert
    ${SOVEREIGN_PEU_ROOT}/src/rooms/room2_lawgic
    ${SOVEREIGN_PEU_ROOT}/src/rooms/room3_retribution
    ${SOVEREIGN_PEU_ROOT}/src/rooms/room4_aizone
    ${SOVEREIGN_PEU_ROOT}/src/rooms/room5_sit
)

target_link_libraries(seu_poc_test PRIVATE
    room1_3fa
    room2_lawgic
    room3_retribution
    room4_aizone
    room5_sit
    sovereign_integration
    sovereign_scramble
    sovereign_burners
    sovereign_8cv
    sovereign_relay
    OpenSSL::SSL OpenSSL::Crypto
    Threads::Threads
)

# ─────────────────────────────────────────────────────────────
# INSTALL (optional)
# ─────────────────────────────────────────────────────────────

install(TARGETS seu_poc_test RUNTIME DESTINATION bin)