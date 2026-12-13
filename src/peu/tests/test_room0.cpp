// ============================================================
// TEST — Room 0 The Nation
// ============================================================

#include "../src/room0/room0.hpp"
#include <iostream>
#include <thread>
#include <chrono>
#include <cassert>

void test_room0_boot() {
    std::cout << "\n── TEST: Room 0 Boot ──\n";
    Room0 nation;
    nation.start();

    assert(nation.is_running());
    assert(!nation.is_war_mode());
    assert(!nation.is_locked());

    std::this_thread::sleep_for(
        std::chrono::milliseconds(300)
    );

    nation.stop();
    std::cout << "✓ Room 0 boot PASSED\n";
}

void test_key_vault() {
    std::cout << "\n── TEST: Key Vault ──\n";
    Room0 nation;
    nation.start();

    bool issued = nation.issue_key(
        RoomID::ROOM_3, "hash_room3_abc123"
    );
    assert(issued);

    bool valid = nation.validate_key(
        RoomID::ROOM_3, "hash_room3_abc123"
    );
    assert(valid);

    bool invalid = nation.validate_key(
        RoomID::ROOM_3, "wrong_hash"
    );
    assert(!invalid);

    std::string flex = nation.get_flex_token(RoomID::ROOM_3);
    assert(!flex.empty());

    nation.revoke_key(RoomID::ROOM_3);
    bool after_revoke = nation.validate_key(
        RoomID::ROOM_3, "hash_room3_abc123"
    );
    assert(!after_revoke);

    nation.stop();
    std::cout << "✓ Key vault PASSED\n";
}

void test_war_mode() {
    std::cout << "\n── TEST: War Mode ──\n";
    Room0 nation;
    nation.start();

    nation.update_room_status(
        RoomID::ROOM_3, RoomStatus::FALLEN
    );
    std::this_thread::sleep_for(
        std::chrono::milliseconds(100)
    );
    assert(!nation.is_war_mode());
    std::cout << "✓ One room fallen — war mode NOT triggered\n";

    nation.update_room_status(
        RoomID::ROOM_4, RoomStatus::FALLEN
    );
    std::this_thread::sleep_for(
        std::chrono::milliseconds(100)
    );
    assert(nation.is_war_mode());
    std::cout << "✓ Two rooms fallen — WAR MODE triggered\n";

    nation.update_room_status(
        RoomID::ROOM_3, RoomStatus::SECURE
    );
    nation.update_room_status(
        RoomID::ROOM_4, RoomStatus::SECURE
    );
    std::this_thread::sleep_for(
        std::chrono::milliseconds(100)
    );
    assert(!nation.is_war_mode());
    std::cout << "✓ Rooms recovered — war mode DEACTIVATED\n";

    nation.stop();
    std::cout << "✓ War mode PASSED\n";
}

void test_federal_warrant() {
    std::cout << "\n── TEST: Federal Warrant ──\n";
    Room0 nation;
    nation.start();

    auto warrant = nation.issue_federal_warrant(
        RoomID::ROOM_4,
        "Target ID: hostile_vector_001",
        ThreatLevel::HIGH,
        false
    );
    assert(warrant.warrant_id == 1);
    assert(warrant.issued_to  == RoomID::ROOM_4);
    assert(!warrant.requires_commander);

    auto warrant2 = nation.issue_federal_warrant(
        RoomID::ROOM_5,
        "Honeypot operation — complex",
        ThreatLevel::CRITICAL,
        true
    );
    assert(warrant2.warrant_id == 2);
    assert(warrant2.requires_commander);

    nation.stop();
    std::cout << "✓ Federal warrant PASSED\n";
}

void test_soc_dashboard() {
    std::cout << "\n── TEST: SOC Dashboard ──\n";
    Room0 nation;
    nation.start();

    nation.soc_receive_intel(
        "Test intel from Room 3",
        RoomID::ROOM_3,
        ThreatLevel::ELEVATED
    );

    nation.soc_receive_intel(
        "Critical event detected",
        RoomID::ROOM_4,
        ThreatLevel::CRITICAL
    );

    nation.get_soc().print_dashboard();

    assert(nation.get_soc().total_intel_count() > 0);
    assert(nation.get_soc().critical_count()    > 0);

    nation.stop();
    std::cout << "✓ SOC dashboard PASSED\n";
}

int main() {
    std::cout << "\n";
    std::cout << "╔══════════════════════════════════════╗\n";
    std::cout << "║   ROOM 0 — THE NATION — TESTS        ║\n";
    std::cout << "╚══════════════════════════════════════╝\n";

    test_room0_boot();
    test_key_vault();
    test_war_mode();
    test_federal_warrant();
    test_soc_dashboard();

    std::cout << "\n";
    std::cout << "╔══════════════════════════════════════╗\n";
    std::cout << "║   ALL ROOM 0 TESTS PASSED  ✓         ║\n";
    std::cout << "╚══════════════════════════════════════╝\n\n";

    return 0;
}
