# sovereign_daemon — live mesh orchestrator
add_executable(sovereign_daemon
    sovereign_daemon.cpp
    rooms_init.hpp
    room0_init.cpp
    rooms_145_init.cpp
    room3_adapter.cpp

    # rooms — all 6 rooms linked per Order 04 (PEU Reconnection)
    # Rooms 1, 4, 5 share identical RoomCore (same md5) — compile once, instantiate with different IDs
    ${CMAKE_SOURCE_DIR}/src/rooms/room2_lawgic/room_core.cpp
    ${CMAKE_SOURCE_DIR}/src/room0/room0.cpp
    ${CMAKE_SOURCE_DIR}/src/room0/room0_soc.cpp
    ${CMAKE_SOURCE_DIR}/src/rooms/room1_3fa_cert/room_core.cpp
    ${CMAKE_SOURCE_DIR}/src/rooms/room1_3fa_cert/room1.cpp
    # Room 3 (retribution) compiled via adapter with renamed symbols
    # Rooms 4, 5: reuse room1's identical RoomCore — do NOT recompile their room_core.cpp
    ${CMAKE_SOURCE_DIR}/src/rooms/room4_aizone/aizone.cpp
    ${CMAKE_SOURCE_DIR}/src/rooms/room4_aizone/tank_doctrine.cpp
    ${CMAKE_SOURCE_DIR}/src/rooms/room5_sit/sit.cpp

    # relay
    ${CMAKE_SOURCE_DIR}/src/relay/unix_relay.cpp

    # integration
    ${CMAKE_SOURCE_DIR}/src/integration/green_light_trigger.cpp
    ${CMAKE_SOURCE_DIR}/src/integration/erm_bridge.cpp

    # auth
    ${CMAKE_SOURCE_DIR}/src/auth/auth_flow.cpp
    ${CMAKE_SOURCE_DIR}/src/auth/judge_bridge.cpp

    # core — pulled in by room2_lawgic
    ${CMAKE_SOURCE_DIR}/src/core/eight_cv.cpp
    ${CMAKE_SOURCE_DIR}/src/core/fc_flow_core.cpp
    ${CMAKE_SOURCE_DIR}/src/core/energy_bank.cpp
    ${CMAKE_SOURCE_DIR}/src/core/stabilizer.cpp
)

target_link_libraries(sovereign_daemon
    burners
    OpenSSL::SSL
    OpenSSL::Crypto
    pthread
)

target_include_directories(sovereign_daemon PRIVATE
    ${CMAKE_SOURCE_DIR}/include
    ${CMAKE_SOURCE_DIR}/src
    ${CMAKE_SOURCE_DIR}/src/core
    ${CMAKE_SOURCE_DIR}/src/rooms/room2_lawgic
    ${CMAKE_SOURCE_DIR}/src/room0
    ${CMAKE_SOURCE_DIR}/src/rooms/room1_3fa_cert
    ${CMAKE_SOURCE_DIR}/src/rooms/room3_retribution
    ${CMAKE_SOURCE_DIR}/src/rooms/room4_aizone
    ${CMAKE_SOURCE_DIR}/src/rooms/room5_sit
    ${CMAKE_SOURCE_DIR}/src/relay
    ${CMAKE_SOURCE_DIR}/src/integration
    ${CMAKE_SOURCE_DIR}/src/auth
)

install(TARGETS sovereign_daemon DESTINATION bin)
