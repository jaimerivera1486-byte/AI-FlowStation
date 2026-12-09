#include <iostream>
#include <thread>
#include <chrono>
#include "core/eight_cv.hpp"
#include "core/fc_flow_core.hpp"
#include "core/energy_bank.hpp"
#include "core/stabilizer.hpp"

using namespace mesh;

int main() {
    std::cout << "\n╔══════════════════════════════════════╗\n";
    std::cout <<   "║     8CV ENGINE TEST SUITE            ║\n";
    std::cout <<   "╚══════════════════════════════════════╝\n\n";

    int passed = 0;
    int failed = 0;

    EnergyBank  bank;
    Stabilizer  stabilizer;
    FCFlowCore  flow;
    EightCV     engine(flow, stabilizer, bank);

    // ── TEST 1: Construction ─────────────────────────
    std::cout << "── TEST 1: Engine construction ──\n";
    {
        bool ok = !engine.is_running()
               && engine.get_tick_count() == 0;

        bool energy_ok = true;
        for (uint8_t r = 0; r < 6; r++) {
            if (engine.get_room_energy(r) != 300) {
                energy_ok = false;
            }
        }

        if (ok && energy_ok) {
            std::cout << "  Rooms: 6 x 300 units\n";
            std::cout << "  PASS\n\n";
            passed++;
        } else {
            std::cout << "  FAIL\n\n";
            failed++;
        }
    }

    // ── TEST 2: Async tick ───────────────────────────
    std::cout << "── TEST 2: Async tick ──\n";
    {
        engine.ignite_async();
        std::this_thread::sleep_for(
            std::chrono::milliseconds(2000));

        uint32_t ticks = engine.get_tick_count();
        std::cout << "  Ticks fired: " << ticks << "\n";

        if (ticks >= 5) {
            std::cout << "  PASS\n\n";
            passed++;
        } else {
            std::cout << "  FAIL\n\n";
            failed++;
        }
    }

    // ── TEST 3: Stabilizer pool ──────────────────────
    std::cout << "── TEST 3: Stabilizer pool ──\n";
    {
        uint32_t stab_pool = stabilizer.get_pool();
        std::cout << "  Stabilizer pool: " << stab_pool << "\n";

        if (stab_pool > 0) {
            std::cout << "  PASS\n\n";
            passed++;
        } else {
            std::cout << "  FAIL\n\n";
            failed++;
        }
    }

    // ── TEST 4: Emergency reserve ────────────────────
    std::cout << "── TEST 4: Emergency reserve ──\n";
    {
        uint32_t reserve = bank.emergency_pool();
        std::cout << "  Emergency pool: " << reserve << "\n";

        if (reserve > 0) {
            std::cout << "  PASS\n\n";
            passed++;
        } else {
            std::cout << "  FAIL\n\n";
            failed++;
        }
    }

    // ── TEST 5: Room energy bounded ──────────────────
    std::cout << "── TEST 5: Room energy bounded ──\n";
    {
        bool bounded = true;
        for (uint8_t r = 0; r < 6; r++) {
            uint32_t e = engine.get_room_energy(r);
            std::cout << "  Room " << (int)r
                      << ": " << e << " / 300\n";
            if (e > 300) bounded = false;
        }

        if (bounded) {
            std::cout << "  PASS\n\n";
            passed++;
        } else {
            std::cout << "  FAIL\n\n";
            failed++;
        }
    }

    // ── TEST 6: Engine still alive ───────────────────
    std::cout << "── TEST 6: Engine alive after 5s ──\n";
    {
        std::this_thread::sleep_for(
            std::chrono::milliseconds(3000));

        if (engine.is_running()) {
            std::cout << "  Ticks: "
                      << engine.get_tick_count() << "\n";
            std::cout << "  PASS\n\n";
            passed++;
        } else {
            std::cout << "  FAIL\n\n";
            failed++;
        }
    }

    // ── TEST 7: Clean shutdown ───────────────────────
    std::cout << "── TEST 7: Clean shutdown ──\n";
    {
        engine.shutdown();
        std::this_thread::sleep_for(
            std::chrono::milliseconds(500));

        if (!engine.is_running()) {
            std::cout << "  PASS\n\n";
            passed++;
        } else {
            std::cout << "  FAIL\n\n";
            failed++;
        }
    }

    engine.print_status();

    std::cout << "╔══════════════════════════════════════╗\n";
    if (failed == 0) {
        std::cout << "║  ALL 8CV TESTS PASSED  ✓             ║\n";
    } else {
        std::cout << "║  " << passed << " passed  "
                  << failed << " failed                   ║\n";
    }
    std::cout << "╚══════════════════════════════════════╝\n\n";

    return failed == 0 ? 0 : 1;
}
