#include <cstdio>
#include <cstring>
#include "predator_gate.hpp"
#include "token.hpp"
#include "fuel_flow.hpp"
#include "gate_stats.hpp"

int main() {
    printf("=== PREDATOR GATE TEST ===\n");

    // Setup infrastructure
    const char* secret_str = "SOVEREIGN_MASTER_SECRET";
    const uint8_t* secret = reinterpret_cast<const uint8_t*>(secret_str);
    size_t secret_len = strlen(secret_str);

    mesh::TokenEngine token_engine(secret, secret_len);
    mesh::FuelFlow    fuel;
    mesh::GateStats   stats;

    mesh::PredatorGate predator(&token_engine, &fuel, &stats);

    int64_t now = 1700000000;

    // ── TEST 1: Valid Flex token ──────────────────────
    printf("\n[TEST 1] Valid Flex token — Room 1 → Room 2\n");
    mesh::FlexToken token1 = token_engine.mint_flex(1, 2, now);
    mesh::ValidationResult result1 = predator.validate_flex(
        token1, 2, now + 5000
    );
    printf("  Result: %s\n",
           result1 == mesh::ValidationResult::PASS ? "PASS ✓" : "FAIL ✗");

    // ── TEST 2: Expired token ─────────────────────────
    printf("\n[TEST 2] Expired Flex token\n");
    mesh::FlexToken token2 = token_engine.mint_flex(1, 2, now);
    mesh::ValidationResult result2 = predator.validate_flex(
        token2, 2, now + 60000  // 60 seconds later
    );
    printf("  Result: %s\n",
           result2 == mesh::ValidationResult::FAIL_EXPIRED ? "PASS ✓" : "FAIL ✗");

    // ── TEST 3: Wrong room ────────────────────────────
    printf("\n[TEST 3] Wrong target room\n");
    mesh::FlexToken token3 = token_engine.mint_flex(1, 2, now);
    mesh::ValidationResult result3 = predator.validate_flex(
        token3, 3, now + 5000  // Token says room 2, checking at room 3
    );
    printf("  Result: %s\n",
           result3 == mesh::ValidationResult::FAIL_ROOM ? "PASS ✓" : "FAIL ✗");

    // ── TEST 4: Tampered signature ────────────────────
    printf("\n[TEST 4] Tampered token signature\n");
    mesh::FlexToken token4 = token_engine.mint_flex(1, 2, now);
    token4.token_hash[0] ^= 0xFF;  // Flip a bit
    mesh::ValidationResult result4 = predator.validate_flex(
        token4, 2, now + 5000
    );
    printf("  Result: %s\n",
           result4 == mesh::ValidationResult::FAIL_SIGNATURE ? "PASS ✓" : "FAIL ✗");

    // ── TEST 5: Valid UndisputedCoin ──────────────────
    printf("\n[TEST 5] Valid UndisputedCoin\n");
    const char* burner_seed = "BURNER_IDENTITY_DATA";
    int64_t coin_time = now / 1000;
    mesh::TokenHash coin = token_engine.mint_undisputed(
        reinterpret_cast<const uint8_t*>(burner_seed),
        strlen(burner_seed),
        coin_time
    );
    mesh::ValidationResult result5 = predator.validate_undisputed(
        reinterpret_cast<const uint8_t*>(burner_seed),
        strlen(burner_seed),
        coin,
        coin_time,
        0,  // Room 0 (entry point)
        now
    );
    printf("  Result: %s\n",
           result5 == mesh::ValidationResult::PASS ? "PASS ✓" : "FAIL ✗");

    // ── TEST 6: Attack simulation ─────────────────────
    printf("\n[TEST 6] Attack simulation — flood Room 3 with invalid tokens\n");
    for (int i = 0; i < 70; i++) {
        mesh::FlexToken fake = token_engine.mint_flex(1, 3, now);
        fake.token_hash[0] ^= 0xFF;  // Corrupt it
        predator.validate_flex(fake, 3, now + i * 100);
    }
    for (int i = 0; i < 30; i++) {
        mesh::FlexToken valid = token_engine.mint_flex(1, 3, now);
        predator.validate_flex(valid, 3, now + i * 100);
    }

    predator.print_status();

    // ── TEST 7: Zap recommendation ────────────────────
    printf("[TEST 7] Check zap recommendation\n");
    printf("  Should zap: %s\n",
           predator.should_zap() ? "YES ✓" : "NO ✗");

    printf("\n=== ALL TESTS COMPLETE ===\n");
    return 0;
}
