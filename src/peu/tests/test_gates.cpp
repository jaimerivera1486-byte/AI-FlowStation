#include <cstdio>
#include "gate_stats.hpp"

int main() {
    printf("=== PREDATOR GATE STATS TEST ===\n");

    mesh::GateStats stats;
    int64_t now = 0;

    // ── TEST 1: Normal operation ──────────────────────
    printf("\n[TEST 1] Normal operation — all tokens valid\n");
    for (int i = 0; i < 20; i++) {
        stats.record_hit(0, now);
        now += 100;
    }
    stats.print_status();

    // ── TEST 2: Low miss rate ─────────────────────────
    printf("[TEST 2] Low miss rate — 10%% invalid\n");
    for (int i = 0; i < 90; i++) {
        stats.record_hit(1, now);
        now += 100;
    }
    for (int i = 0; i < 10; i++) {
        stats.record_miss(1, now);
        now += 100;
    }
    stats.print_status();

    // ── TEST 3: WARNING threshold ─────────────────────
    printf("[TEST 3] WARNING — 25%% miss rate\n");
    for (int i = 0; i < 75; i++) {
        stats.record_hit(2, now);
        now += 100;
    }
    for (int i = 0; i < 25; i++) {
        stats.record_miss(2, now);
        now += 100;
    }
    stats.print_status();

    // ── TEST 4: CRITICAL attack ───────────────────────
    printf("[TEST 4] CRITICAL — 60%% miss rate (attack)\n");
    for (int i = 0; i < 40; i++) {
        stats.record_hit(3, now);
        now += 100;
    }
    for (int i = 0; i < 60; i++) {
        stats.record_miss(3, now);
        now += 100;
    }
    stats.print_status();

    // ── TEST 5: Multi-room attack ─────────────────────
    printf("[TEST 5] Multi-room attack — Rooms 4 & 5 hit\n");
    for (int i = 0; i < 30; i++) {
        stats.record_hit(4, now);
        stats.record_hit(5, now);
        now += 100;
    }
    for (int i = 0; i < 70; i++) {
        stats.record_miss(4, now);
        stats.record_miss(5, now);
        now += 100;
    }
    stats.print_status();

    // ── TEST 6: Window reset ──────────────────────────
    printf("[TEST 6] Window reset — 60 seconds pass\n");
    now += 61000;  // Advance past window
    stats.check_windows(now);
    stats.record_hit(3, now);  // Should reset Room 3
    stats.print_status();

    printf("=== ALL TESTS COMPLETE ===\n");
    return 0;
}
