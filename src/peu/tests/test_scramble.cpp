#include <cstdio>
#include <cstring>
#include "scramble_boot.hpp"

int main() {
    printf("=== SCRAMBLE BOOT TEST ===\n");

    // Setup infrastructure
    const char* secret_str = "SOVEREIGN_MASTER_SECRET";
    const uint8_t* secret = reinterpret_cast<const uint8_t*>(secret_str);

    mesh::TokenEngine  token_engine(secret, strlen(secret_str));
    mesh::FuelFlow     fuel;
    mesh::GateStats    stats;
    mesh::PredatorGate predator(&token_engine, &fuel, &stats);

    int64_t now = 1700000000LL * 1000LL;

    // ── TEST 1: Normal mode boot ──────────────────────
    printf("\n[TEST 1] Normal mode boot\n");
    mesh::ScrambleBoot boot_normal(
        mesh::BootMode::NORMAL,
        &token_engine, &fuel, &stats, &predator
    );
    bool result = boot_normal.init(now);
    printf("  Boot result: %s\n", result ? "PASS ✓" : "FAIL ✗");

    // ── TEST 2: Verify mesh online ────────────────────
    printf("\n[TEST 2] Verify mesh online\n");
    printf("  Mesh online: %s\n",
           boot_normal.is_online() ? "PASS ✓" : "FAIL ✗");

    // ── TEST 3: Full rotation ─────────────────────────
    printf("\n[TEST 3] Full rotation cycle\n");
    now += 10000;
    bool rot = boot_normal.rotate(now);
    printf("  Rotation: %s\n", rot ? "PASS ✓" : "FAIL ✗");

    // ── TEST 4: War mode boot ─────────────────────────
    printf("\n[TEST 4] War mode boot\n");
    mesh::GateStats   stats2;
    mesh::PredatorGate predator2(&token_engine, &fuel, &stats2);

    mesh::ScrambleBoot boot_war(
        mesh::BootMode::WAR,
        &token_engine, &fuel, &stats2, &predator2
    );
    bool war_result = boot_war.init(now);
    printf("  War boot result: %s\n", war_result ? "PASS ✓" : "FAIL ✗");
    printf("  Is war mode: %s\n",
           boot_war.is_war_mode() ? "PASS ✓" : "FAIL ✗");

    // ── TEST 5: MDM detection ─────────────────────────
    printf("\n[TEST 5] MDM detection\n");
    bool hostile = boot_normal.detect_hostile_mdm();
    printf("  MDM check ran: PASS ✓\n");

    // ── TEST 6: Emergency halt ────────────────────────
    printf("\n[TEST 6] Emergency halt\n");
    boot_normal.halt();
    printf("  State halted: %s\n",
           boot_normal.get_state() == mesh::MeshState::HALTED
           ? "PASS ✓" : "FAIL ✗");

    // ── TEST 7: Final status ──────────────────────────
    printf("\n[TEST 7] War mode final status\n");
    boot_war.print_status();

    printf("=== ALL TESTS COMPLETE ===\n");
    return 0;
}
