#include "rooms/room4_aizone/aizone.hpp"
#include "burners/token.hpp"
#include "burners/fuel_flow.hpp"
#include "burners/gate_stats.hpp"
#include "burners/predator_gate.hpp"

#include <iostream>
#include <cassert>
#include <chrono>
#include <thread>

// ═══════════════════════════════════════════════════════════════════
// ROOM 4 — AiZone TEST SUITE
// Validates AiZquaD intelligence layer
// ═══════════════════════════════════════════════════════════════════

using namespace std::chrono;

int64_t now_ms() {
    return duration_cast<milliseconds>(
        system_clock::now().time_since_epoch()
    ).count();
}

// ── Test secret for TokenEngine ───────────────────────────────────
static const uint8_t TEST_SECRET[32] = {
    0x01, 0x02, 0x03, 0x04, 0x05, 0x06, 0x07, 0x08,
    0x09, 0x0A, 0x0B, 0x0C, 0x0D, 0x0E, 0x0F, 0x10,
    0x11, 0x12, 0x13, 0x14, 0x15, 0x16, 0x17, 0x18,
    0x19, 0x1A, 0x1B, 0x1C, 0x1D, 0x1E, 0x1F, 0x20
};

void test_aizone_ignition() {
    std::cout << "\n╔════════════════════════════════════════════════╗\n";
    std::cout << "║  TEST: AiZone Ignition                         ║\n";
    std::cout << "╚════════════════════════════════════════════════╝\n";

    mesh::TokenEngine  token_engine(TEST_SECRET, 32);
    mesh::FuelFlow     fuel_flow;
    mesh::GateStats    gate_stats;
    mesh::PredatorGate predator_gate(&token_engine, &fuel_flow, &gate_stats);

    Room4AiZone room4(
        4, "AIZone",
        &token_engine, &fuel_flow,
        &gate_stats, &predator_gate
    );

    bool ignited = room4.ignite_aizone(now_ms());
    assert(ignited && "Room 4 ignition failed");
    assert(room4.is_running() && "Room 4 not running after ignition");

    std::cout << "✓ Room 4 ignited successfully\n";
    std::cout << "✓ Ghost count: " << room4.ghost_count() << "\n";
    std::cout << "✓ Painted count: " << room4.painted_count() << "\n";
    std::cout << "✓ Sniper count: " << room4.sniper_count() << "\n";

    room4.shutdown();
    std::cout << "✓ PASS: AiZone Ignition\n";
}

void test_ghost_scan() {
    std::cout << "\n╔════════════════════════════════════════════════╗\n";
    std::cout << "║  TEST: Ghost Scan (Passive Observation)        ║\n";
    std::cout << "╚════════════════════════════════════════════════╝\n";

    mesh::TokenEngine  token_engine(TEST_SECRET, 32);
    mesh::FuelFlow     fuel_flow;
    mesh::GateStats    gate_stats;
    mesh::PredatorGate predator_gate(&token_engine, &fuel_flow, &gate_stats);

    Room4AiZone room4(
        4, "AIZone",
        &token_engine, &fuel_flow,
        &gate_stats, &predator_gate
    );

    assert(room4.ignite_aizone(now_ms()));

    std::cout << "Running ghost scan...\n";
    room4.ghost_scan(now_ms());

    const auto& metrics = room4.aizone_metrics();
    std::cout << "✓ Connections observed: " << metrics.connections_observed << "\n";
    std::cout << "✓ Last scan: " << metrics.last_scan_ms << " ms\n";

    room4.shutdown();
    std::cout << "✓ PASS: Ghost Scan\n";
}

void test_target_painting() {
    std::cout << "\n╔════════════════════════════════════════════════╗\n";
    std::cout << "║  TEST: Target Painting (GHOST → PAINTED)       ║\n";
    std::cout << "╚════════════════════════════════════════════════╝\n";

    mesh::TokenEngine  token_engine(TEST_SECRET, 32);
    mesh::FuelFlow     fuel_flow;
    mesh::GateStats    gate_stats;
    mesh::PredatorGate predator_gate(&token_engine, &fuel_flow, &gate_stats);

    Room4AiZone room4(
        4, "AIZone",
        &token_engine, &fuel_flow,
        &gate_stats, &predator_gate
    );

    assert(room4.ignite_aizone(now_ms()));

    // Simulate observing a suspicious target
    uint32_t hostile_ip = 0x0A000001; // 10.0.0.1
    std::cout << "Painting target: 0x" << std::hex << hostile_ip << std::dec << "\n";

    room4.observe_connection(hostile_ip, "10.0.0.1", 4444, now_ms());
    room4.paint_target(hostile_ip, "PORT_SCAN_DETECTED", now_ms());

    assert(room4.painted_count() == 1 && "Target not painted");
    std::cout << "✓ Target painted successfully\n";

    const auto& metrics = room4.aizone_metrics();
    assert(metrics.targets_painted == 1);
    std::cout << "✓ Metrics updated: targets_painted=" << metrics.targets_painted << "\n";

    room4.shutdown();
    std::cout << "✓ PASS: Target Painting\n";
}

void test_sniper_warrant() {
    std::cout << "\n╔════════════════════════════════════════════════╗\n";
    std::cout << "║  TEST: Sniper Warrant (PAINTED → SNIPER)       ║\n";
    std::cout << "╚════════════════════════════════════════════════╝\n";

    mesh::TokenEngine  token_engine(TEST_SECRET, 32);
    mesh::FuelFlow     fuel_flow;
    mesh::GateStats    gate_stats;
    mesh::PredatorGate predator_gate(&token_engine, &fuel_flow, &gate_stats);

    Room4AiZone room4(
        4, "AIZone",
        &token_engine, &fuel_flow,
        &gate_stats, &predator_gate
    );

    assert(room4.ignite_aizone(now_ms()));

    uint32_t target = 0x0A000002; // 10.0.0.2

    // GHOST → PAINTED
    room4.observe_connection(target, "10.0.0.2", 4444, now_ms());
    room4.paint_target(target, "HIGH_THREAT_SCORE", now_ms());
    assert(room4.painted_count() == 1);
    std::cout << "✓ Target in PAINTED state\n";

    // PAINTED → SNIPER (warrant received)
    room4.receive_sniper_warrant(target, now_ms());
    assert(room4.sniper_count() == 1);
    assert(room4.painted_count() == 0);
    std::cout << "✓ Target armed for engagement (SNIPER)\n";

    const auto& metrics = room4.aizone_metrics();
    assert(metrics.warrants_received == 1);
    std::cout << "✓ Metrics: warrants_received=" << metrics.warrants_received << "\n";

    room4.shutdown();
    std::cout << "✓ PASS: Sniper Warrant\n";
}

void test_room3_command_handling() {
    std::cout << "\n╔════════════════════════════════════════════════╗\n";
    std::cout << "║  TEST: Room 3 Command Handling                 ║\n";
    std::cout << "╚════════════════════════════════════════════════╝\n";

    mesh::TokenEngine  token_engine(TEST_SECRET, 32);
    mesh::FuelFlow     fuel_flow;
    mesh::GateStats    gate_stats;
    mesh::PredatorGate predator_gate(&token_engine, &fuel_flow, &gate_stats);

    Room4AiZone room4(
        4, "AIZone",
        &token_engine, &fuel_flow,
        &gate_stats, &predator_gate
    );

    assert(room4.ignite_aizone(now_ms()));

    // Room 3 command: SCAN
    std::cout << "Executing R3 command: SCAN\n";
    room4.handle_room3_command("SCAN", now_ms());
    std::cout << "✓ SCAN command processed\n";

    // Room 3 command: PAINT
    uint32_t target = 0x0A000003;
    room4.observe_connection(target, "10.0.0.3", 4444, now_ms());
    std::string cmd = "PAINT:" + std::to_string(target) + ":R3_DIRECTIVE";
    std::cout << "Executing R3 command: " << cmd << "\n";
    room4.handle_room3_command(cmd, now_ms());
    assert(room4.painted_count() == 1);
    std::cout << "✓ PAINT command processed\n";

    // Room 3 command: SNIPER
    cmd = "SNIPER:" + std::to_string(target);
    std::cout << "Executing R3 command: " << cmd << "\n";
    room4.handle_room3_command(cmd, now_ms());
    assert(room4.sniper_count() == 1);
    std::cout << "✓ SNIPER command processed\n";

    room4.shutdown();
    std::cout << "✓ PASS: Room 3 Command Handling\n";
}

void test_ghost_heartbeat() {
    std::cout << "\n╔════════════════════════════════════════════════╗\n";
    std::cout << "║  TEST: Ghost Heartbeat (Randomized Timing)     ║\n";
    std::cout << "╚════════════════════════════════════════════════╝\n";

    mesh::TokenEngine  token_engine(TEST_SECRET, 32);
    mesh::FuelFlow     fuel_flow;
    mesh::GateStats    gate_stats;
    mesh::PredatorGate predator_gate(&token_engine, &fuel_flow, &gate_stats);

    Room4AiZone room4(
        4, "AIZone",
        &token_engine, &fuel_flow,
        &gate_stats, &predator_gate
    );

    assert(room4.ignite_aizone(now_ms()));

    std::cout << "Running 3 heartbeats with 100ms sleep...\n";
    for (int i = 0; i < 3; ++i) {
        room4.ghost_heartbeat(now_ms());
        std::this_thread::sleep_for(milliseconds(100));
    }

    std::cout << "✓ Ghost heartbeat executed without crash\n";
    std::cout << "✓ (Anti-fingerprinting: timing is randomized)\n";

    room4.shutdown();
    std::cout << "✓ PASS: Ghost Heartbeat\n";
}

void test_sit_escalation() {
    std::cout << "\n╔════════════════════════════════════════════════╗\n";
    std::cout << "║  TEST: SIT Escalation (Room 4 → Room 5)        ║\n";
    std::cout << "╚════════════════════════════════════════════════╝\n";

    mesh::TokenEngine  token_engine(TEST_SECRET, 32);
    mesh::FuelFlow     fuel_flow;
    mesh::GateStats    gate_stats;
    mesh::PredatorGate predator_gate(&token_engine, &fuel_flow, &gate_stats);

    Room4AiZone room4(
        4, "AIZone",
        &token_engine, &fuel_flow,
        &gate_stats, &predator_gate
    );

    assert(room4.ignite_aizone(now_ms()));

    uint32_t target = 0x0A000004;
    std::cout << "Escalating target to SIT (Room 5)...\n";
    room4.escalate_to_sit(target, "ADVANCED_PERSISTENT_THREAT", now_ms());

    const auto& metrics = room4.aizone_metrics();
    assert(metrics.sit_escalations == 1);
    std::cout << "✓ SIT escalation recorded\n";
    std::cout << "✓ Metrics: sit_escalations=" << metrics.sit_escalations << "\n";

    room4.shutdown();
    std::cout << "✓ PASS: SIT Escalation\n";
}

int main() {
    std::cout << "\n";
    std::cout << "╔═══════════════════════════════════════════════════════╗\n";
    std::cout << "║                                                       ║\n";
    std::cout << "║        ROOM 4 — AiZone TEST SUITE                     ║\n";
    std::cout << "║        AiZquaD Intelligence Layer Validation          ║\n";
    std::cout << "║                                                       ║\n";
    std::cout << "╚═══════════════════════════════════════════════════════╝\n";

    try {
        test_aizone_ignition();
        test_ghost_scan();
        test_target_painting();
        test_sniper_warrant();
        test_room3_command_handling();
        test_ghost_heartbeat();
        test_sit_escalation();

        std::cout << "\n";
        std::cout << "╔═══════════════════════════════════════════════════════╗\n";
        std::cout << "║                                                       ║\n";
        std::cout << "║        ✓ ALL ROOM 4 TESTS PASSED                     ║\n";
        std::cout << "║                                                       ║\n";
        std::cout << "╚═══════════════════════════════════════════════════════╝\n";
        std::cout << "\n";

        return 0;

    } catch (const std::exception& e) {
        std::cerr << "\n✗ TEST FAILED: " << e.what() << "\n";
        return 1;
    }
}
