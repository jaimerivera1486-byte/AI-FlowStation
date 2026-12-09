#include <iostream>
#include <cassert>
#include <ctime>
#include <cstring>
#include "rooms/room3_retribution/room_core.h"
#include "burners/token.hpp"
#include "burners/fuel_flow.hpp"
#include "burners/gate_stats.hpp"
#include "burners/predator_gate.hpp"

// ── Shared test secret (matches Room 2 pattern) ──────────────────────────
static const uint8_t TEST_SECRET[] = "sovereign_r3_test_secret_key_x32";
static const size_t  TEST_SECRET_LEN = sizeof(TEST_SECRET) - 1;

int64_t now_ms() {
    return static_cast<int64_t>(time(nullptr)) * 1000;
}

// ── Helper: build a fresh set of engine deps ─────────────────────────────
struct TestDeps {
    mesh::TokenEngine    token_engine;
    mesh::FuelFlow       fuel_flow;
    mesh::GateStats      gate_stats;
    mesh::PredatorGate   predator_gate;

    TestDeps()
        : token_engine(TEST_SECRET, TEST_SECRET_LEN)
        , predator_gate(&token_engine, &fuel_flow, &gate_stats)
    {}
};

// ─────────────────────────────────────────────────────────────────────────

void test_room3_construction() {
    std::cout << "[ Room 3 Construction Test ]" << std::endl;

    TestDeps d;
    RoomCore room3(3, "Retribution",
                   &d.token_engine, &d.fuel_flow,
                   &d.gate_stats,   &d.predator_gate, false);

    assert(room3.id()   == 3);
    assert(room3.name() == "Retribution");
    assert(!room3.is_running());
    assert(room3.mode() == RetributionMode::STANDBY);

    std::cout << "  ✓ Room 3 constructed in STANDBY mode" << std::endl;
}

void test_room3_ignition() {
    std::cout << "[ Room 3 Ignition Test ]" << std::endl;

    TestDeps d;
    RoomCore room3(3, "Retribution",
                   &d.token_engine, &d.fuel_flow,
                   &d.gate_stats,   &d.predator_gate, false);

    bool ignited = room3.ignite(now_ms());
    assert(ignited);
    assert(room3.is_running());
    std::cout << "  ✓ Room 3 ignited successfully" << std::endl;

    room3.shutdown();
    assert(!room3.is_running());
    std::cout << "  ✓ Room 3 shutdown cleanly" << std::endl;
}

void test_judge_probation_takeover() {
    std::cout << "[ Judge Probation → R3 Command Test ]" << std::endl;

    TestDeps d;
    RoomCore room3(3, "Retribution",
                   &d.token_engine, &d.fuel_flow,
                   &d.gate_stats,   &d.predator_gate, false);
    room3.ignite(now_ms());

    assert(room3.mode() == RetributionMode::STANDBY);

    room3.on_judge_probation(now_ms());
    assert(room3.mode() == RetributionMode::COMMANDING);
    assert(room3.is_commanding());
    std::cout << "  ✓ Room 3 assumed command after Judge probation" << std::endl;

    room3.command_room4("THREAT_SCAN:full",    now_ms());
    room3.command_room5("STANDBY:tactical",    now_ms());
    std::cout << "  ✓ Commands issued to R4 and R5" << std::endl;

    room3.on_judge_restored(now_ms());
    assert(room3.mode() == RetributionMode::ACTIVE);
    assert(!room3.is_commanding());
    std::cout << "  ✓ Authority returned to Judge" << std::endl;

    room3.shutdown();
}

void test_unresolved_target_pipeline() {
    std::cout << "[ Unresolved Target Pipeline Test ]" << std::endl;

    TestDeps d;
    RoomCore room3(3, "Retribution",
                   &d.token_engine, &d.fuel_flow,
                   &d.gate_stats,   &d.predator_gate, false);
    room3.ignite(now_ms());

    room3.mark_unresolved(12345, "TOKEN_FAILURE", now_ms());
    assert(room3.metrics().escalated_to_judge.load() == 1);
    std::cout << "  ✓ Unresolved target marked and Judge notified" << std::endl;

    room3.on_judge_deployed(12345, now_ms());
    assert(room3.metrics().judge_deployments.load() == 1);
    std::cout << "  ✓ Rooms 4+5 deployed on target" << std::endl;

    room3.on_target_resolved(12345, now_ms());
    assert(room3.metrics().hostiles_dropped.load() == 1);
    std::cout << "  ✓ Target resolved and removed from tracking" << std::endl;

    room3.shutdown();
}

int main() {
    std::cout << "\n╔═══════════════════════════════════════════╗" << std::endl;
    std::cout << "║  ROOM 3 — RETRIBUTION CORE TEST SUITE    ║" << std::endl;
    std::cout << "╚═══════════════════════════════════════════╝\n" << std::endl;

    test_room3_construction();
    test_room3_ignition();
    test_judge_probation_takeover();
    test_unresolved_target_pipeline();

    std::cout << "\n✓ All Room 3 tests passed\n" << std::endl;
    return 0;
}
