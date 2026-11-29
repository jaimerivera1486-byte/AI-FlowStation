#include "peu/peu_adapter.hpp"
#include <cstdio>
#include <cassert>
#include <iostream>

using namespace peu;

int main() {
    std::cout << "=== PEU Governance Tests ===" << std::endl;

    auto gov = create_governance();

    // Test 1: Operator allowed
    {
        auto r = gov->check("operator", "execute_mission");
        assert(r.allowed);
        assert(r.reason == "Operator is ultimate authority");
        std::cout << "[PASS] Operator allowed execute_mission" << std::endl;
    }

    // Test 2: UNDISPUTED root authority
    {
        auto r = gov->check("undisputed", "authorize_peu_integration");
        assert(r.allowed);
        assert(r.reason.find("root authority") != std::string::npos);
        std::cout << "[PASS] UNDISPUTED root authority" << std::endl;
    }

    // Test 3: FLEX subordinate validation
    {
        auto r = gov->check("flex", "verify_commit");
        assert(r.allowed);
        assert(r.reason.find("subordinate validation") != std::string::npos);
        std::cout << "[PASS] FLEX subordinate validation" << std::endl;
    }

    // Test 4: FLEX cannot execute without Green Light
    {
        auto r = gov->check("flex", "execute_mission");
        assert(!r.allowed);
        assert(r.requires_green_light);
        std::cout << "[PASS] FLEX denied execute_mission without Green Light" << std::endl;
    }

    // Test 5: Room 2 Green Light granted
    {
        assert(gov->grant_green_light("room2", "execute_mission"));
        std::cout << "[PASS] Room 2 granted Green Light" << std::endl;
    }

    // Test 6: Only Room 2 can grant Green Light
    {
        bool result = gov->grant_green_light("operator", "execute_mission");
        assert(!result);
        std::cout << "[PASS] Only Room 2 can grant Green Light" << std::endl;
    }

    // Test 7: Green Light status
    {
        assert(gov->green_light_granted());
        std::cout << "[PASS] Green Light status granted" << std::endl;
    }

    // Test 8: Revoke Green Light
    {
        assert(gov->revoke_green_light("room2"));
        assert(!gov->green_light_granted());
        std::cout << "[PASS] Green Light revoked" << std::endl;
    }

    // Test 9: Only Room 2 or Operator can revoke
    {
        gov->grant_green_light("room2", "merge_to_main");
        bool result = gov->revoke_green_light("flex");
        assert(!result);
        assert(gov->green_light_granted());
        std::cout << "[PASS] Only Room 2 or Operator can revoke Green Light" << std::endl;
    }

    // Test 10: PEU integration requires scope
    {
        auto r = gov->check("peu_integration", "access_security_sector");
        assert(!r.allowed);
        assert(r.reason.find("Permission-scoped") != std::string::npos);
        std::cout << "[PASS] PEU integration requires scope" << std::endl;
    }

    // Test 11: No autonomous industrial execution
    {
        assert(!gov->autonomous_industrial_execution_allowed("operator"));
        assert(!gov->autonomous_industrial_execution_allowed("undisputed"));
        assert(!gov->autonomous_industrial_execution_allowed("flex"));
        std::cout << "[PASS] No autonomous industrial execution" << std::endl;
    }

    // Test 12: Unknown role denied
    {
        auto r = gov->check("unknown_role", "execute_mission");
        assert(!r.allowed);
        assert(r.reason.find("Unknown role") != std::string::npos);
        std::cout << "[PASS] Unknown role denied" << std::endl;
    }

    std::cout << "\nAll PEU Governance tests PASSED" << std::endl;
    return 0;
}
