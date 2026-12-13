#include "integration/integration.hpp"
#include <cstdio>
#include <cassert>
#include <iostream>

using namespace integration;

int main() {
    std::cout << "=== Integration Tests ===" << std::endl;

    auto adapter = create_integration_adapter();

    // Test 1: Authority chain
    {
        auto r = adapter->verify_authority_chain();
        assert(r.success);
        std::cout << "[PASS] Authority chain: " << r.message << std::endl;
    }

    // Test 2: CrossBolt integrity
    {
        auto r = adapter->verify_crossbolt_integrity();
        assert(r.success);
        std::cout << "[PASS] CrossBolt: " << r.message << std::endl;
    }

    // Test 3: Reflex halt
    {
        auto r = adapter->verify_reflex_halt();
        assert(r.success);
        std::cout << "[PASS] Reflex: " << r.message << std::endl;
    }

    // Test 4: System health
    {
        auto r = adapter->get_system_health();
        assert(r.success);
        std::cout << "[PASS] System health: " << r.message << std::endl;
    }

    std::cout << "\nAll Integration tests PASSED" << std::endl;
    return 0;
}
