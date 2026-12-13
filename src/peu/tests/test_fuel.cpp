#include <cstdio>
#include "fuel_flow.hpp"

int main() {
    printf("=== FUEL FLOW TEST ===\n");

    mesh::FuelFlow fuel;

    // ── TEST 1: Boot state ────────────────────────────
    printf("\n[TEST 1] Boot state — all rooms full\n");
    fuel.print_status();

    // ── TEST 2: Spend fuel ────────────────────────────
    printf("[TEST 2] Spend fuel — Room 0 mints 10 tokens\n");
    for (int i = 0; i < 10; i++) {
        fuel.spend(0, mesh::COST_FLEX_MINT);
    }
    fuel.print_status();

    // ── TEST 3: Burn rate spike ───────────────────────
    printf("[TEST 3] Burn rate spike — drain Room 1\n");
    for (int i = 0; i < 100; i++) {
        fuel.spend(1, mesh::COST_FLEX_VERIFY);
    }
    fuel.print_status();

    // ── TEST 4: Request zap ───────────────────────────
    printf("[TEST 4] Request Buzzkill zap\n");
    bool zap = fuel.request_zap();
    printf("  Zap result: %s\n", zap ? "FIRED ✓" : "DENIED ✗");
    fuel.print_status();

    // ── TEST 5: Regen tick ────────────────────────────
    printf("[TEST 5] Regen tick — 2 seconds pass\n");
    fuel.regen_tick(1000);
    fuel.regen_tick(2000);
    fuel.print_status();

    // ── TEST 6: 3/10 Rule ────────────────────────────
    printf("[TEST 6] 3/10 Rule — source 42 spamming\n");
    int64_t now = 5000;
    for (int i = 0; i < 5; i++) {
        bool ignored = fuel.track_ping(42, now + i * 100);
        printf("  Ping %d: %s\n",
               i + 1, ignored ? "IGNORED" : "ALLOWED");
    }
    printf("  Points for source 42: %u\n",
           fuel.get_points(42));

    // ── TEST 7: Points → Judge report ────────────────
    printf("\n[TEST 7] Accumulate points → Judge report\n");
    for (int i = 0; i < 30; i++) {
        // Each window = 3 pings → 1 point
        fuel.track_ping(99, i * 2000);
        fuel.track_ping(99, i * 2000 + 100);
        fuel.track_ping(99, i * 2000 + 200);
    }
    printf("  Points for source 99: %u\n",
           fuel.get_points(99));
    printf("  Should report: %s\n",
           fuel.should_report(99) ? "YES ✓" : "NO ✗");

    printf("\n=== ALL TESTS COMPLETE ===\n");
    return 0;
}
