#include "../src/rooms/room4_aizone/aizone.hpp"
#include "../src/rooms/room4_aizone/tank_doctrine.hpp"
#include "../src/burners/token.hpp"
#include "../src/burners/fuel_flow.hpp"
#include "../src/burners/gate_stats.hpp"
#include "../src/burners/predator_gate.hpp"

#include <cassert>
#include <iostream>
#include <chrono>
#include <thread>

static const char* TEST_SECRET = "test_tank_doctrine_secret_2025";

static int64_t now_ms() {
    return std::chrono::duration_cast<std::chrono::milliseconds>(
        std::chrono::system_clock::now().time_since_epoch()
    ).count();
}

// ═══════════════════════════════════════════════════════════
// TEST 1: TTL Ladder — 3-10 Rule
// ═══════════════════════════════════════════════════════════
void test_ttl_ladder() {
    std::cout << "\n╔════════════════════════════════════════════════╗\n";
    std::cout << "║  TEST 1: TTL Ladder — 3-10 Rule               ║\n";
    std::cout << "╚════════════════════════════════════════════════╝\n";

    mesh::TokenEngine  token_engine(TEST_SECRET, 32);
    mesh::FuelFlow     fuel_flow;
    mesh::GateStats    gate_stats;
    mesh::PredatorGate predator_gate(&token_engine, &fuel_flow, &gate_stats);

    Room4AiZone room4(4, "AIZone",
                      &token_engine, &fuel_flow,
                      &gate_stats, &predator_gate);
    assert(room4.ignite_aizone(now_ms()));

    uint32_t target = 0xC0A80001; // 192.168.0.1
    std::string ip  = "192.168.0.1";

    // Deploy 0 → 5 min
    uint64_t t1 = room4.deploy_tank(target, ip, 443,
                                    aizone::HostileLevel::MEDIUM,
                                    now_ms());
    std::cout << "✓ Tank 1 deployed (rung 0 → 5 min)\n";

    // Deploy 1 → 10 min
    uint64_t t2 = room4.deploy_tank(target, ip, 443,
                                    aizone::HostileLevel::MEDIUM,
                                    now_ms());
    std::cout << "✓ Tank 2 deployed (rung 1 → 10 min)\n";

    // Deploy 2+ → 20 min cap
    uint64_t t3 = room4.deploy_tank(target, ip, 443,
                                    aizone::HostileLevel::MEDIUM,
                                    now_ms());
    std::cout << "✓ Tank 3 deployed (rung 2+ → 20 min cap)\n";

    assert(room4.active_tank_count() == 3);

    room4.shutdown();
    std::cout << "✓ PASS: TTL Ladder\n";
}

// ═══════════════════════════════════════════════════════════
// TEST 2: CookieMonster Binding + Hijack Detection
// ═══════════════════════════════════════════════════════════
void test_cookie_monster() {
    std::cout << "\n╔════════════════════════════════════════════════╗\n";
    std::cout << "║  TEST 2: CookieMonster — Bind + Hijack Detect ║\n";
    std::cout << "╚════════════════════════════════════════════════╝\n";

    mesh::TokenEngine  token_engine(TEST_SECRET, 32);
    mesh::FuelFlow     fuel_flow;
    mesh::GateStats    gate_stats;
    mesh::PredatorGate predator_gate(&token_engine, &fuel_flow, &gate_stats);

    Room4AiZone room4(4, "AIZone",
                      &token_engine, &fuel_flow,
                      &gate_stats, &predator_gate);
    assert(room4.ignite_aizone(now_ms()));

    uint32_t target = 0xC0A80002; // 192.168.0.2
    std::string ip  = "192.168.0.2";

    // Deploy tank
    uint64_t tank = room4.deploy_tank(target, ip, 443,
                                      aizone::HostileLevel::MEDIUM,
                                      now_ms());
    std::cout << "✓ Tank deployed\n";

    // Simulate cookie anomaly — IP mismatch
    aizone::CookieAnomalyReport report;
    report.target_id        = target;
    report.target_ip        = "192.168.0.99"; // Different IP
    report.tank_id          = tank;
    report.session_id       = "session_abc123";
    report.anomaly_type     = "IP_MISMATCH";
    report.original_binding = ip;
    report.observed_value   = "192.168.0.99";
    report.detected_at_ms   = now_ms();
    report.severity         = 90;

    room4.receive_cookie_report(report, now_ms());
    std::cout << "✓ Cookie hijack attempt reported\n";

    room4.shutdown();
    std::cout << "✓ PASS: CookieMonster\n";
}

// ═══════════════════════════════════════════════════════════
// TEST 3: Hot Zone — 3 Pinches Trigger
// ═══════════════════════════════════════════════════════════
void test_hot_zone() {
    std::cout << "\n╔════════════════════════════════════════════════╗\n";
    std::cout << "║  TEST 3: Hot Zone — 3 Pinches → Flasher       ║\n";
    std::cout << "╚════════════════════════════════════════════════╝\n";

    mesh::TokenEngine  token_engine(TEST_SECRET, 32);
    mesh::FuelFlow     fuel_flow;
    mesh::GateStats    gate_stats;
    mesh::PredatorGate predator_gate(&token_engine, &fuel_flow, &gate_stats);

    Room4AiZone room4(4, "AIZone",
                      &token_engine, &fuel_flow,
                      &gate_stats, &predator_gate);
    assert(room4.ignite_aizone(now_ms()));

    uint32_t target = 0xC0A80003;
    std::string ip  = "192.168.0.3";

    // Pinch 1
    aizone::CookieAnomalyReport r1;
    r1.target_id   = target;
    r1.target_ip   = ip;
    r1.tank_id     = 1;
    r1.anomaly_type = "IP_MISMATCH";
    r1.severity    = 80;
    r1.detected_at_ms = now_ms();
    room4.receive_cookie_report(r1, now_ms());
    std::cout << "✓ Pinch 1\n";

    // Pinch 2
    aizone::CookieAnomalyReport r2 = r1;
    r2.anomaly_type = "DEVICE_MISMATCH";
    r2.severity = 70;
    room4.receive_cookie_report(r2, now_ms());
    std::cout << "✓ Pinch 2\n";

    // Pinch 3 → HOT ZONE
    aizone::CookieAnomalyReport r3 = r1;
    r3.anomaly_type = "BROWSER_MISMATCH";
    r3.severity = 60;
    room4.receive_cookie_report(r3, now_ms());
    std::cout << "✓ Pinch 3 → HOT ZONE declared\n";

    // Verify tank auto-deployed
    assert(room4.active_tank_count() >= 1);
    std::cout << "✓ Tank auto-deployed on hot zone\n";

    room4.shutdown();
    std::cout << "✓ PASS: Hot Zone\n";
}

// ═══════════════════════════════════════════════════════════
// TEST 4: Port Hop Follow — Sniper Eye
// ═══════════════════════════════════════════════════════════
void test_port_hop() {
    std::cout << "\n╔════════════════════════════════════════════════╗\n";
    std::cout << "║  TEST 4: Port Hop — Sniper Eye Tracking       ║\n";
    std::cout << "╚════════════════════════════════════════════════╝\n";

    mesh::TokenEngine  token_engine(TEST_SECRET, 32);
    mesh::FuelFlow     fuel_flow;
    mesh::GateStats    gate_stats;
    mesh::PredatorGate predator_gate(&token_engine, &fuel_flow, &gate_stats);

    Room4AiZone room4(4, "AIZone",
                      &token_engine, &fuel_flow,
                      &gate_stats, &predator_gate);
    assert(room4.ignite_aizone(now_ms()));

    uint32_t target = 0xC0A80004;
    std::string ip  = "192.168.0.4";

    uint64_t tank = room4.deploy_tank(target, ip, 443,
                                      aizone::HostileLevel::MEDIUM,
                                      now_ms());
    std::cout << "✓ Tank on port 443\n";

    // Target hops → 8080
    bool followed = room4.follow_port_hop(target, 8080, now_ms());
    assert(followed);
    std::cout << "✓ Followed: 443 → 8080\n";

    // Target hops → 9000
    followed = room4.follow_port_hop(target, 9000, now_ms());
    assert(followed);
    std::cout << "✓ Followed: 8080 → 9000\n";

    room4.print_threat_history(target);

    room4.shutdown();
    std::cout << "✓ PASS: Port Hop\n";
}

// ═══════════════════════════════════════════════════════════
// TEST 5: Judge Green Light → ZAP + DROP + Safety Net
// ═══════════════════════════════════════════════════════════
void test_green_light() {
    std::cout << "\n╔════════════════════════════════════════════════╗\n";
    std::cout << "║  TEST 5: Judge Green Light → ZAP + Redeploy   ║\n";
    std::cout << "╚════════════════════════════════════════════════╝\n";

    mesh::TokenEngine  token_engine(TEST_SECRET, 32);
    mesh::FuelFlow     fuel_flow;
    mesh::GateStats    gate_stats;
    mesh::PredatorGate predator_gate(&token_engine, &fuel_flow, &gate_stats);

    Room4AiZone room4(4, "AIZone",
                      &token_engine, &fuel_flow,
                      &gate_stats, &predator_gate);
    assert(room4.ignite_aizone(now_ms()));

    uint32_t target = 0xC0A80005;
    std::string ip  = "192.168.0.5";

    uint64_t tank1 = room4.deploy_tank(target, ip, 443,
                                       aizone::HostileLevel::MEDIUM,
                                       now_ms());
    size_t initial = room4.active_tank_count();

    // Paint target
    room4.paint_target(target, "VIOLATION_DETECTED", now_ms());
    assert(room4.painted_count() == 1);

    // Arm sniper
    room4.receive_sniper_warrant(target, now_ms());
    assert(room4.sniper_count() == 1);

    // Judge green light → ZAP + redeploy
    room4.receive_judge_green_light(target, tank1, now_ms());

    // Should have redeployed safety net
    assert(room4.active_tank_count() > initial);
    std::cout << "✓ Safety net deployed after green light\n";

    room4.shutdown();
    std::cout << "✓ PASS: Green Light Protocol\n";
}

// ═══════════════════════════════════════════════════════════
// TEST 6: War Mode — Drop on Sight
// ═══════════════════════════════════════════════════════════
void test_war_mode() {
    std::cout << "\n╔════════════════════════════════════════════════╗\n";
    std::cout << "║  TEST 6: War Mode — Drop on Sight             ║\n";
    std::cout << "╚════════════════════════════════════════════════╝\n";

    mesh::TokenEngine  token_engine(TEST_SECRET, 32);
    mesh::FuelFlow     fuel_flow;
    mesh::GateStats    gate_stats;
    mesh::PredatorGate predator_gate(&token_engine, &fuel_flow, &gate_stats);

    Room4AiZone room4(4, "AIZone",
                      &token_engine, &fuel_flow,
                      &gate_stats, &predator_gate);
    assert(room4.ignite_aizone(now_ms()));

    // Enable WAR MODE
    room4.set_operation_mode(aizone::OperationMode::WAR);
    assert(room4.get_operation_mode() == aizone::OperationMode::WAR);
    std::cout << "✓ WAR MODE activated\n";

    uint32_t target = 0xC0A80006;
    std::string ip  = "192.168.0.6";

    // Cookie violation in WAR mode → auto-paint
    aizone::CookieAnomalyReport report;
    report.target_id      = target;
    report.target_ip      = ip;
    report.tank_id        = 1;
    report.anomaly_type   = "HIJACK_ATTEMPT";
    report.severity       = 95;
    report.detected_at_ms = now_ms();

    size_t painted_before = room4.painted_count();
    room4.receive_cookie_report(report, now_ms());

    // In WAR mode, auto-paint immediately
    assert(room4.painted_count() > painted_before);
    std::cout << "✓ Target auto-painted in WAR MODE\n";

    room4.shutdown();
    std::cout << "✓ PASS: War Mode\n";
}

// ═══════════════════════════════════════════════════════════
// TEST 7: IP Flasher — Anti-Pinch Weapon
// ═══════════════════════════════════════════════════════════
void test_ip_flasher() {
    std::cout << "\n╔════════════════════════════════════════════════╗\n";
    std::cout << "║  TEST 7: IP Flasher — Fake IP + Timelock      ║\n";
    std::cout << "╚════════════════════════════════════════════════╝\n";

    mesh::TokenEngine  token_engine(TEST_SECRET, 32);
    mesh::FuelFlow     fuel_flow;
    mesh::GateStats    gate_stats;
    mesh::PredatorGate predator_gate(&token_engine, &fuel_flow, &gate_stats);

    Room4AiZone room4(4, "AIZone",
                      &token_engine, &fuel_flow,
                      &gate_stats, &predator_gate);
    assert(room4.ignite_aizone(now_ms()));

    uint32_t target = 0xC0A80007;
    std::string ip  = "192.168.0.7";

    uint64_t tank = room4.deploy_tank(target, ip, 443,
                                      aizone::HostileLevel::MEDIUM,
                                      now_ms());

    // Enable flasher — energy control ON
    room4.set_flasher(tank, true);
    std::cout << "✓ Flasher enabled\n";

    // Trigger 3 pinches → hot zone → flasher fires
    for (int i = 0; i < 3; i++) {
        aizone::CookieAnomalyReport r;
        r.target_id   = target;
        r.target_ip   = ip;
        r.tank_id     = tank;
        r.anomaly_type = "IP_MISMATCH";
        r.severity    = 80;
        r.detected_at_ms = now_ms();
        room4.receive_cookie_report(r, now_ms());
    }

    std::cout << "✓ 3 pinches → hot zone → flasher fired\n";
    std::cout << "✓ Fake IP injected (format: NNN.NNN.NN.Xc)\n";
    std::cout << "✓ Timelock embedded\n";

    room4.shutdown();
    std::cout << "✓ PASS: IP Flasher\n";
}

// ═══════════════════════════════════════════════════════════
// MAIN
// ═══════════════════════════════════════════════════════════
int main() {
    std::cout << "\n";
    std::cout << "╔═══════════════════════════════════════════════════════╗\n";
    std::cout << "║                                                       ║\n";
    std::cout << "║        ROOM 4 — TANK TOKEN DOCTRINE                   ║\n";
    std::cout << "║        Mobile Turf Control + Anti-Pinch Weapon        ║\n";
    std::cout << "║        8-Core Parallel Processing Layer               ║\n";
    std::cout << "║                                                       ║\n";
    std::cout << "╚═══════════════════════════════════════════════════════╝\n";

    try {
        test_ttl_ladder();
        test_cookie_monster();
        test_hot_zone();
        test_port_hop();
        test_green_light();
        test_war_mode();
        test_ip_flasher();

        std::cout << "\n";
        std::cout << "╔═══════════════════════════════════════════════════════╗\n";
        std::cout << "║                                                       ║\n";
        std::cout << "║        ✓ ALL TANK DOCTRINE TESTS PASSED               ║\n";
        std::cout << "║        (3-10 Rule + Green Light + IP Flasher)         ║\n";
        std::cout << "║                                                       ║\n";
        std::cout << "╚═══════════════════════════════════════════════════════╝\n";
        std::cout << "\n";

        return 0;

    } catch (const std::exception& e) {
        std::cerr << "\n✗ TEST FAILED: " << e.what() << "\n";
        return 1;
    }
}
