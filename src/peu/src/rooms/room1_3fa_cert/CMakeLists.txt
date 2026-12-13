set(ROOM1_SOURCES
    room1.cpp
)

add_library(room1_3fa_cert STATIC ${ROOM1_SOURCES})

target_include_directories(room1_3fa_cert PUBLIC
    ${CMAKE_SOURCE_DIR}/src/core
    ${CMAKE_SOURCE_DIR}/src/burners
    ${CMAKE_SOURCE_DIR}/src/auth
    ${CMAKE_SOURCE_DIR}/src/rooms/room1_3fa_cert
)

target_link_libraries(room1_3fa_cert
    fc_flow_core
    OpenSSL::SSL
    OpenSSL::Crypto
    Threads::Threads
)

target_compile_features(room1_3fa_cert PUBLIC cxx_std_20)
target_compile_options(room1_3fa_cert PRIVATE
    -O3
    -march=native
    -fstack-protector-strong
    -D_FORTIFY_SOURCE=2
)
