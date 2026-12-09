# ── Burner library — all .cpp files that back the headers ─────────────────────
add_library(burners STATIC
    burners/ram_wiper.cpp
    burners/token.cpp
    burners/fuel_flow.cpp
    burners/gate_stats.cpp
    burners/predator_gate.cpp
    burners/buzzkill.cpp
    burners/erm.cpp
    burners/scramble_boot.cpp
    burners/undisputed_coin.cpp
    rooms/room2_lawgic/room_core.cpp
    core/eight_cv.cpp
    core/energy_bank.cpp
    core/stabilizer.cpp
    core/fc_flow_core.cpp
    core/predator.cpp
    integration/green_light_trigger.cpp
    integration/erm_bridge.cpp
    relay/unix_relay.cpp
    relay/war_mode.cpp
    auth/judge_bridge.cpp
    auth/auth_flow.cpp
    crypto/crossbolt.cpp
    cah/cah_coordinator.cpp
    tecuani/tecuani_coordinator.cpp
    w4_w3/evidence_continuity.cpp
    w4_w3/recovery_lifecycle.cpp
    w4_w3/verification_engine.cpp
    w4_w3/synthetic_failure_framework.cpp
    w4_w3/independent_assurance.cpp
    w4_w3/tecuani_independence.cpp
)

# ── decoy_adapter — standalone CLI tool (has its own main) ────────────────────
add_executable(decoy_adapter
    decoy_adapter.cpp
)
target_link_libraries(decoy_adapter PRIVATE burners OpenSSL::Crypto Threads::Threads)

target_include_directories(burners PUBLIC
    ${CMAKE_SOURCE_DIR}/src/peu/src
    ${CMAKE_SOURCE_DIR}/src/peu/src/core
    ${CMAKE_SOURCE_DIR}/src/peu/src/burners
    ${CMAKE_SOURCE_DIR}/src/peu/src/rooms/room2_lawgic
    ${CMAKE_SOURCE_DIR}/src/peu/src/integration
    ${CMAKE_SOURCE_DIR}/src/peu/src/relay
    ${CMAKE_SOURCE_DIR}/src/peu/src/auth
    ${CMAKE_SOURCE_DIR}/src/peu/src/cah
    ${CMAKE_SOURCE_DIR}/src/peu/src/tecuani
    ${CMAKE_SOURCE_DIR}/src/peu/src/w4_w3
)

target_link_libraries(burners PUBLIC
    OpenSSL::Crypto
    Threads::Threads
)

enable_perf(burners)
