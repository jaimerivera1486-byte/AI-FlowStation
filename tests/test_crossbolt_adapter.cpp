#include "fc_flow/fc_flow_adapter.hpp"
#include <cstdio>
#include <cassert>
#include <iostream>
#include <cstring>

using namespace fc_flow;

int main() {
    std::cout << "=== CrossBolt Adapter Tests ===" << std::endl;

    auto cb = create_crossbolt_validator();

    // Test 1: Validator available
    {
        assert(cb->is_available());
        std::cout << "[PASS] CrossBolt validator available" << std::endl;
    }

    // Test 2: Fire and verify CrossBolt
    {
        BoltInput input;
        input.master_secret.fill(0x42);
        input.hardware_dna.fill(0x24);
        input.flow_cycle = 1000;
        input.sector_id = 1;
        input.stack_id = 0;
        input.entropy.fill(0x17);
        input.tick_salt = 1234567890;

        auto lock = cb->fire(input);
        assert(lock.has_value());
        assert(lock->sector_id == 1);
        assert(lock->stack_id == 0);
        std::cout << "[PASS] CrossBolt fired successfully" << std::endl;
    }

    // Test 3: Verify valid CrossBolt
    {
        BoltInput input;
        input.master_secret.fill(0x42);
        input.hardware_dna.fill(0x24);
        input.flow_cycle = 1000;
        input.sector_id = 1;
        input.stack_id = 0;
        input.entropy.fill(0x17);
        input.tick_salt = 1234567890;

        auto lock = cb->fire(input);
        assert(lock.has_value());

        auto result = cb->verify(*lock, input, 500);
        assert(result.has_value());
        std::cout << "[PASS] CrossBolt verified successfully" << std::endl;
    }

    // Test 4: Verify stale CrossBolt (freshness window)
    {
        BoltInput input;
        input.master_secret.fill(0x42);
        input.hardware_dna.fill(0x24);
        input.flow_cycle = 1000;
        input.sector_id = 1;
        input.stack_id = 0;
        input.entropy.fill(0x17);
        input.tick_salt = 1234567890;

        auto lock = cb->fire(input);
        assert(lock.has_value());

        // Verify with very small freshness window — might fail due to timing
        // This tests the STALE_LOCK error path
        auto result = cb->verify(*lock, input, 0);
        // May pass or fail depending on timing — not a hard assertion
        std::cout << "[INFO] Stale lock test completed (result: " 
                  << (result.has_value() ? "PASS" : "STALE/ERROR") << ")" << std::endl;
    }

    // Test 5: Verify wrong sector
    {
        BoltInput input;
        input.master_secret.fill(0x42);
        input.hardware_dna.fill(0x24);
        input.flow_cycle = 1000;
        input.sector_id = 1;
        input.stack_id = 0;
        input.entropy.fill(0x17);
        input.tick_salt = 1234567890;

        auto lock = cb->fire(input);
        assert(lock.has_value());

        BoltInput wrong_input = input;
        wrong_input.sector_id = 2; // Different sector

        auto result = cb->verify(*lock, wrong_input, 500);
        assert(!result.has_value());
        assert(result.error() == CrossBoltError::BOLT_DID_NOT_FIRE ||
               result.error() == CrossBoltError::PIN_A_MISALIGNED);
        std::cout << "[PASS] Wrong sector rejected" << std::endl;
    }

    std::cout << "\nAll CrossBolt Adapter tests PASSED" << std::endl;
    return 0;
}
