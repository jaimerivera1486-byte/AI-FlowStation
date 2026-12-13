add_library(room4_aizone STATIC
    aizone.cpp
    tank_doctrine.cpp
)

target_include_directories(room4_aizone PUBLIC
    ${CMAKE_CURRENT_SOURCE_DIR}
    ${CMAKE_SOURCE_DIR}/src/core
    ${CMAKE_SOURCE_DIR}/src/burners
    ${CMAKE_SOURCE_DIR}/src/rooms/room_core
)

target_link_libraries(room4_aizone
    room_core
    token_engine
    fuel_flow
    gate_stats
    predator_gate
    erm
    buzzkill
)
