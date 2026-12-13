#include "peu/peu_adapter.hpp"
#include <cstdio>
#include <cassert>
#include <iostream>

using namespace peu;

int main() {
    std::cout << "=== Turf Control Tests ===" << std::endl;

    auto turf = create_turf_control(SectorId::EVOFUSE);

    // Test 1: Allowed boundary crossing (FLEX valid, no GL required)
    {
        // Set destination sector policy to allow FLEX without heartbeat requirement
        turf->set_sector_policy(SectorId::EVOFUSE, true, true, false, false);
        ConnectionIdentity conn;
        conn.source_sector = SectorId::LOGIC_LOCK;
        conn.destination_sector = SectorId::EVOFUSE;
        conn.process_id = 1001;
        conn.session_id = "sess_001";
        conn.timestamp_ns = 1700000000000000000LL;
        conn.token = TokenType::FLEX;
        conn.is_authenticated = true;

        auto action = turf->evaluate(conn);
        assert(action == WithholdAction::ALLOW);
        std::cout << "[PASS] Permitted boundary crossing (FLEX valid)" << std::endl;
    }

    // Test 2: Denied boundary crossing (no valid credential)
    {
        ConnectionIdentity conn;
        conn.source_sector = SectorId::LOGIC_LOCK;
        conn.destination_sector = SectorId::EVOFUSE;
        conn.process_id = 1002;
        conn.session_id = "sess_002";
        conn.timestamp_ns = 1700000000000000000LL;
        conn.token = TokenType::NONE;
        conn.is_authenticated = false;

        auto action = turf->evaluate(conn);
        assert(action == WithholdAction::DENY);
        std::cout << "[PASS] Denied boundary crossing (no credential)" << std::endl;
    }

    // Test 3: Unknown source sector
    {
        turf->set_sector_policy(SectorId::PASSPATROL, true, true, false, true);
        ConnectionIdentity conn;
        conn.source_sector = static_cast<SectorId>(99);
        conn.destination_sector = SectorId::EVOFUSE;
        conn.process_id = 1003;
        conn.session_id = "sess_003";
        conn.timestamp_ns = 1700000000000000000LL;
        conn.token = TokenType::FLEX;
        conn.is_authenticated = true;

        auto action = turf->evaluate(conn);
        assert(action == WithholdAction::DENY);
        std::cout << "[PASS] Unknown source sector denied" << std::endl;
    }

    // Test 4: Unknown destination sector
    {
        ConnectionIdentity conn;
        conn.source_sector = SectorId::LOGIC_LOCK;
        conn.destination_sector = static_cast<SectorId>(99);
        conn.process_id = 1004;
        conn.session_id = "sess_004";
        conn.timestamp_ns = 1700000000000000000LL;
        conn.token = TokenType::FLEX;
        conn.is_authenticated = true;

        auto action = turf->evaluate(conn);
        assert(action == WithholdAction::DENY);
        std::cout << "[PASS] Unknown destination sector denied" << std::endl;
    }

    // Test 5: Malformed connection identity
    {
        ConnectionIdentity conn;
        conn.source_sector = SectorId::LOGIC_LOCK;
        conn.destination_sector = SectorId::EVOFUSE;
        conn.process_id = 0;
        conn.session_id = "";
        conn.timestamp_ns = 0;
        conn.token = TokenType::NONE;
        conn.is_authenticated = false;

        auto action = turf->evaluate(conn);
        assert(action == WithholdAction::DENY);
        std::cout << "[PASS] Malformed connection identity denied" << std::endl;
    }

    // Test 6: Missing or expired movement authorization
    {
        turf->set_sector_policy(SectorId::FLOW_CONTROL, false, false, true, true);
        ConnectionIdentity conn;
        conn.source_sector = SectorId::LOGIC_LOCK;
        conn.destination_sector = SectorId::FLOW_CONTROL;
        conn.process_id = 1005;
        conn.session_id = "sess_005";
        conn.timestamp_ns = 1700000000000000000LL;
        conn.token = TokenType::FLEX;
        conn.is_authenticated = true;

        auto action = turf->evaluate(conn);
        assert(action == WithholdAction::ESCALATE);
        std::cout << "[PASS] Green Light required — escalated to Room 2" << std::endl;
    }

    // Test 7: FLEX unavailable (fail-closed)
    {
        turf->set_sector_policy(SectorId::LOGIC_LOCK, false, true, false, true);
        ConnectionIdentity conn;
        conn.source_sector = SectorId::LOGIC_LOCK;
        conn.destination_sector = SectorId::EVOFUSE;
        conn.process_id = 1006;
        conn.session_id = "sess_006";
        conn.timestamp_ns = 1700000000000000000LL;
        conn.token = TokenType::UNDISPUTED; // Not FLEX
        conn.is_authenticated = true;

        auto action = turf->evaluate(conn);
        assert(action == WithholdAction::DENY);
        std::cout << "[PASS] FLEX unavailable — fail-closed DENY" << std::endl;
    }

    // Test 8: Unexpected listener (no token)
    {
        // Set destination sector policy to not require heartbeat
        turf->set_sector_policy(SectorId::LOGIC_LOCK, true, true, false, false);
        ConnectionIdentity conn;
        conn.source_sector = SectorId::SOVEREIGN_FUEL;
        conn.destination_sector = SectorId::LOGIC_LOCK;
        conn.process_id = 1007;
        conn.session_id = "sess_007";
        conn.timestamp_ns = 1700000000000000000LL;
        conn.token = TokenType::NONE;
        conn.is_authenticated = false;

        auto action = turf->evaluate(conn);
        assert(action == WithholdAction::DENY);
        std::cout << "[PASS] Unexpected listener (no token) denied" << std::endl;
    }

    // Test 9: Missing sector heartbeat (treated as unavailable)
    {
        turf->set_sector_policy(SectorId::PASSPATROL, true, true, true, true);
        ConnectionIdentity conn;
        conn.source_sector = SectorId::LOGIC_LOCK;
        conn.destination_sector = SectorId::PASSPATROL;
        conn.process_id = 1008;
        conn.session_id = "sess_008";
        conn.timestamp_ns = 1700000000000000000LL;
        conn.token = TokenType::FLEX;
        conn.is_authenticated = true;

        auto action = turf->evaluate(conn);
        assert(action == WithholdAction::ESCALATE);
        std::cout << "[PASS] Missing sector heartbeat — escalated" << std::endl;
    }

    // Test 10: Confirmed suspicious boundary activity (requires Green Light)
    {
        turf->set_sector_policy(SectorId::FLOW_CONTROL, false, false, true, true);
        ConnectionIdentity conn;
        conn.source_sector = SectorId::LOGIC_LOCK;
        conn.destination_sector = SectorId::FLOW_CONTROL;
        conn.process_id = 1009;
        conn.session_id = "sess_009";
        conn.timestamp_ns = 1700000000000000000LL;
        conn.token = TokenType::NONE;
        conn.is_authenticated = false;

        auto action = turf->evaluate(conn);
        // Green Light required -> ESCALATE to Room 2
        assert(action == WithholdAction::ESCALATE);
        std::cout << "[PASS] Confirmed suspicious boundary activity — escalated for Green Light" << std::endl;
    }

    // Test 11: SOC reporting failure (audit log works)
    {
        std::string log = turf->get_audit_log();
        assert(!log.empty());
        assert(log.find("Turf Control Audit Log") != std::string::npos);
        std::cout << "[PASS] SOC audit log generated" << std::endl;
    }

    std::cout << "\nAll Turf Control tests PASSED" << std::endl;
    return 0;
}
