#include <cstdio>
#include <cstdint>
#include <cstring>
#include "token.hpp"

// ═══════════════════════════════════════════════════════
// TEST — TOKEN ENGINE
// Flex token mint + verify
// ═══════════════════════════════════════════════════════

int main() {
    printf("=== TOKEN ENGINE TEST ===\n\n");

    // Master secret (in real system this comes from Room Zero)
    const char* secret_str = "SOVEREIGN_MASTER_SECRET_DO_NOT_SHARE";
    const uint8_t* secret = reinterpret_cast<const uint8_t*>(secret_str);
    size_t secret_len = strlen(secret_str);

    mesh::TokenEngine engine(secret, secret_len);

    int64_t now = 1700000000; // Fixed timestamp for testing

    // ── TEST 1: Mint a Flex token ─────────────────────
    printf("[TEST 1] Mint Flex token Room 1 → Room 2\n");
    mesh::FlexToken token = engine.mint_flex(1, 2, now);

    printf("  Source room : %d\n", token.source_room);
    printf("  Target room : %d\n", token.target_room);
    printf("  Issued at   : %lld\n", (long long)token.issued_at);
    printf("  Expires at  : %lld\n", (long long)token.expires_at);
    printf("  Valid       : %s\n", token.valid ? "YES" : "NO");
    printf("  Hash[0..3]  : %02X %02X %02X %02X\n",
        token.token_hash[0], token.token_hash[1],
        token.token_hash[2], token.token_hash[3]);

    // ── TEST 2: Verify valid token ────────────────────
    printf("\n[TEST 2] Verify valid token\n");
    bool ok = engine.verify_flex(token, now + 5); // 5s later
    printf("  Result: %s\n", ok ? "PASS ✓" : "FAIL ✗");

    // ── TEST 3: Verify expired token ──────────────────
    printf("\n[TEST 3] Verify expired token (TTL exceeded)\n");
    bool expired = engine.verify_flex(token, now + 9999);
    printf("  Result: %s\n", !expired ? "PASS ✓" : "FAIL ✗");

    // ── TEST 4: Tampered token ────────────────────────
    printf("\n[TEST 4] Tampered token (flip one byte)\n");
    mesh::FlexToken tampered = token;
    tampered.token_hash[0] ^= 0xFF; // Flip first byte
    bool tamper_caught = engine.verify_flex(tampered, now + 5);
    printf("  Result: %s\n", !tamper_caught ? "PASS ✓" : "FAIL ✗");

    // ── TEST 5: Wrong room pair ────────────────────────
    printf("\n[TEST 5] Wrong room pair (token says 1→2, check as 1→3)\n");
    mesh::FlexToken wrong_room = token;
    wrong_room.target_room = 3; // Changed target
    bool room_caught = engine.verify_flex(wrong_room, now + 5);
    printf("  Result: %s\n", !room_caught ? "PASS ✓" : "FAIL ✗");

    // ── TEST 6: UndisputedCoin mint ───────────────────
    printf("\n[TEST 6] Mint UndisputedCoin token\n");
    const char* seed_str = "BURNER_SEED_DATA";
    mesh::TokenHash coin = engine.mint_undisputed(
        reinterpret_cast<const uint8_t*>(seed_str),
        strlen(seed_str),
        now
    );
    printf("  Coin[0..3]: %02X %02X %02X %02X\n",
        coin[0], coin[1], coin[2], coin[3]);
    printf("  Result: %s\n", coin[0] != 0 ? "PASS ✓" : "FAIL ✗");

    printf("\n=== ALL TESTS COMPLETE ===\n");
    return 0;
}
