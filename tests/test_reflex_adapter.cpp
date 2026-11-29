#include "fc_flow/fc_flow_adapter.hpp"
#include <cstdio>
#include <cassert>
#include <iostream>

using namespace fc_flow;

int main() {
    std::cout << "=== Reflex Engine Tests ===" << std::endl;

    auto reflex = create_reflex_engine();

    // Test 1: Halt a sector
    {
        HaltEvent event = reflex->fire(3, 1, HaltReason::CROSSBOLT_MISFIRE);
        assert(event.sector_id == 3);
        assert(event.stack_id == 1);
        assert(event.reason == HaltReason::CROSSBOLT_MISFIRE);
        assert(event.sector_stopped);
        assert(event.keys_wiped);
        std::cout << "[PASS] Sector halted — latency: " << event.halt_latency_us << " µs" << std::endl;
    }

    // Test 2: Check sector is halted
    {
        assert(reflex->is_halted(3));
        std::cout << "[PASS] Sector 3 is halted" << std::endl;
    }

    // Test 3: Check different sector is NOT halted
    {
        assert(!reflex->is_halted(4));
        std::cout << "[PASS] Sector 4 is not halted" << std::endl;
    }

    // Test 4: Invalid sector (>= 7)
    {
        [[maybe_unused]] HaltEvent event = reflex->fire(9, 1, HaltReason::MANUAL_OVERRIDE);
        assert(!event.sector_stopped);
        assert(!event.keys_wiped);
        std::cout << "[PASS] Invalid sector rejected" << std::endl;
    }

    // Test 5: Reset sector
    {
        reflex->reset(3);
        assert(!reflex->is_halted(3));
        std::cout << "[PASS] Sector 3 reset" << std::endl;
    }

    // Test 6: Emergency halt all
    {
        reflex->emergency_halt_all();
        assert(reflex->is_broadcast_halted());
        assert(reflex->is_halted(0));
        assert(reflex->is_halted(1));
        assert(reflex->is_halted(6));
        std::cout << "[PASS] Emergency halt all" << std::endl;
    }

    // Test 7: Clear broadcast
    {
        reflex->clear_broadcast();
        assert(!reflex->is_broadcast_halted());
        std::cout << "[PASS] Broadcast cleared" << std::endl;
    }

    std::cout << "\nAll Reflex Engine tests PASSED" << std::endl;
    return 0;
}
