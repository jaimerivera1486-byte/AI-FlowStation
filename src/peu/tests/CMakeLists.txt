# Tests CMakeLists.txt
# Paths are relative to this CMakeLists.txt location (src/peu/tests)

# ── test_nonce_store ──────────────────────────────────────────────────────────
add_executable(test_nonce_store
    test_nonce_store.cpp)
target_include_directories(test_nonce_store PRIVATE
    ${CMAKE_SOURCE_DIR}/src/peu/src
    ${CMAKE_SOURCE_DIR}/src/peu/src/core
    ${CMAKE_SOURCE_DIR}/src/peu/src/burners)
target_link_libraries(test_nonce_store PRIVATE OpenSSL::Crypto Threads::Threads)
add_test(NAME test_nonce_store COMMAND test_nonce_store)
enable_perf(test_nonce_store)

# ── test_aead ─────────────────────────────────────────────────────────────────
add_executable(test_aead
    test_aead.cpp)
target_include_directories(test_aead PRIVATE
    ${CMAKE_SOURCE_DIR}/src/peu/src
    ${CMAKE_SOURCE_DIR}/src/peu/src/core
    ${CMAKE_SOURCE_DIR}/src/peu/src/burners)
target_link_libraries(test_aead PRIVATE burners OpenSSL::Crypto Threads::Threads)
add_test(NAME test_aead COMMAND test_aead)
enable_perf(test_aead)

# ── test_transfer_token ───────────────────────────────────────────────────────
add_executable(test_transfer_token
    test_transfer_token.cpp)
target_include_directories(test_transfer_token PRIVATE
    ${CMAKE_SOURCE_DIR}/src/peu/src
    ${CMAKE_SOURCE_DIR}/src/peu/src/core
    ${CMAKE_SOURCE_DIR}/src/peu/src/burners)
target_link_libraries(test_transfer_token PRIVATE OpenSSL::Crypto Threads::Threads)
add_test(NAME test_transfer_token COMMAND test_transfer_token)
enable_perf(test_transfer_token)

# ── test_decoy_token ──────────────────────────────────────────────────────────
add_executable(test_decoy_token
    test_decoy_token.cpp)
target_include_directories(test_decoy_token PRIVATE
    ${CMAKE_SOURCE_DIR}/src/peu/src
    ${CMAKE_SOURCE_DIR}/src/peu/src/core
    ${CMAKE_SOURCE_DIR}/src/peu/src/burners)
target_link_libraries(test_decoy_token PRIVATE OpenSSL::Crypto Threads::Threads)
add_test(NAME test_decoy_token COMMAND test_decoy_token)
enable_perf(test_decoy_token)

# ── test_room2 ────────────────────────────────────────────────────────────────
add_executable(test_room2
    test_room2.cpp)
target_include_directories(test_room2 PRIVATE
    ${CMAKE_SOURCE_DIR}/src/peu/src
    ${CMAKE_SOURCE_DIR}/src/peu/src/core
    ${CMAKE_SOURCE_DIR}/src/peu/src/burners
    ${CMAKE_SOURCE_DIR}/src/peu/src/rooms/room2_lawgic
    ${CMAKE_SOURCE_DIR}/src/peu/src/integration
    ${CMAKE_SOURCE_DIR}/src/peu/src/relay
    ${CMAKE_SOURCE_DIR}/src/peu/src/auth
)
target_link_libraries(test_room2 PRIVATE burners OpenSSL::Crypto Threads::Threads GTest::gtest GTest::gtest_main)
add_test(NAME test_room2 COMMAND test_room2)
enable_perf(test_room2)

# ── test_stress_bench ─────────────────────────────────────────────────────────
add_executable(test_stress_bench
    stress_bench.cpp)
target_include_directories(test_stress_bench PRIVATE
    ${CMAKE_SOURCE_DIR}/src/peu/src
    ${CMAKE_SOURCE_DIR}/src/peu/src/core
    ${CMAKE_SOURCE_DIR}/src/peu/src/burners
    ${CMAKE_SOURCE_DIR}/src/peu/src/rooms/room2_lawgic
    ${CMAKE_SOURCE_DIR}/src/peu/src/integration
    ${CMAKE_SOURCE_DIR}/src/peu/src/relay
    ${CMAKE_SOURCE_DIR}/src/peu/src/auth
    ${CMAKE_SOURCE_DIR}/src/peu/src/cah
)
target_link_libraries(test_stress_bench PRIVATE burners OpenSSL::Crypto Threads::Threads GTest::gtest GTest::gtest_main)
add_test(NAME test_stress_bench COMMAND test_stress_bench)
enable_perf(test_stress_bench)

# ── test_integration_authority ────────────────────────────────────────────────
add_executable(test_integration_authority
    test_integration_authority.cpp)
target_include_directories(test_integration_authority PRIVATE
    ${CMAKE_SOURCE_DIR}/src/peu/src
    ${CMAKE_SOURCE_DIR}/src/peu/src/core
    ${CMAKE_SOURCE_DIR}/src/peu/src/burners
    ${CMAKE_SOURCE_DIR}/src/peu/src/rooms/room2_lawgic
    ${CMAKE_SOURCE_DIR}/src/peu/src/integration
    ${CMAKE_SOURCE_DIR}/src/peu/src/relay
    ${CMAKE_SOURCE_DIR}/src/peu/src/auth
    ${CMAKE_SOURCE_DIR}/src/peu/src/cah
)
target_link_libraries(test_integration_authority PRIVATE burners OpenSSL::Crypto Threads::Threads GTest::gtest GTest::gtest_main)
add_test(NAME test_integration_authority COMMAND test_integration_authority)
enable_perf(test_integration_authority)

# ── test_cah_integration ──────────────────────────────────────────────────────
add_executable(test_cah_integration
    test_cah_integration.cpp)
target_include_directories(test_cah_integration PRIVATE
    ${CMAKE_SOURCE_DIR}/src/peu/src
    ${CMAKE_SOURCE_DIR}/src/peu/src/core
    ${CMAKE_SOURCE_DIR}/src/peu/src/burners
    ${CMAKE_SOURCE_DIR}/src/peu/src/rooms/room2_lawgic
    ${CMAKE_SOURCE_DIR}/src/peu/src/integration
    ${CMAKE_SOURCE_DIR}/src/peu/src/relay
    ${CMAKE_SOURCE_DIR}/src/peu/src/auth
    ${CMAKE_SOURCE_DIR}/src/peu/src/cah
)
target_link_libraries(test_cah_integration PRIVATE burners OpenSSL::Crypto Threads::Threads GTest::gtest GTest::gtest_main)
add_test(NAME test_cah_integration COMMAND test_cah_integration)
enable_perf(test_cah_integration)
