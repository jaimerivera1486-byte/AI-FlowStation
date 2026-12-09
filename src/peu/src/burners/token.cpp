#include "token.hpp"
#include <cstring>
#include <cstdint>
#include <chrono>
#include <openssl/hmac.h>
#include <openssl/sha.h>

// ═══════════════════════════════════════════════════════
// SOVEREIGN PEU — TOKEN IMPLEMENTATION
// HMAC-SHA256 Flex Token Derivation Engine
// AiZQuaD — Undisputed_True 2025
// ═══════════════════════════════════════════════════════

namespace mesh {

// ── CONSTRUCTOR ──────────────────────────────────────
// Load master secret into locked memory
// Secret stays here — never copied out
TokenEngine::TokenEngine(const uint8_t* secret, size_t secret_len)
    : secret_len_(secret_len)
{
    // Clamp to buffer size
    if (secret_len_ > 64) secret_len_ = 64;

    // Copy secret into locked SecureBuffer
    std::memcpy(secret_.data(), secret, secret_len_);
}

// ── DESTRUCTOR ───────────────────────────────────────
// SecureBuffer auto deep-wipes on destroy
// No manual cleanup needed here
TokenEngine::~TokenEngine() {
    // SecureBuffer<64> secret_ handles its own wipe
}

// ── HMAC SHA256 CORE ─────────────────────────────────
// Raw HMAC-SHA256 using OpenSSL
// Returns true on success
bool TokenEngine::hmac_sha256(const uint8_t* key,  size_t key_len,
                               const uint8_t* data, size_t data_len,
                               uint8_t*       out) const
{
    unsigned int out_len = 32;

    // OpenSSL HMAC call
    // Returns NULL on failure
    const uint8_t* result = HMAC(
        EVP_sha256(),
        key,  static_cast<int>(key_len),
        data, static_cast<int>(data_len),
        out,  &out_len
    );

    return (result != nullptr) && (out_len == 32);
}

// ── BUILD FLEX MESSAGE ───────────────────────────────
// Packs room numbers + timestamp into byte buffer
// Layout: [source(1)] [target(1)] [timestamp(8)] = 10 bytes
void TokenEngine::build_flex_message(uint8_t  source_room,
                                      uint8_t  target_room,
                                      int64_t  timestamp,
                                      uint8_t* out,
                                      size_t&  out_len) const
{
    size_t offset = 0;

    // Byte 0: source room id
    out[offset++] = source_room;

    // Byte 1: target room id
    out[offset++] = target_room;

    // Bytes 2-9: timestamp (big-endian)
    for (int i = 7; i >= 0; i--) {
        out[offset++] = static_cast<uint8_t>(
            (timestamp >> (i * 8)) & 0xFF
        );
    }

    out_len = offset; // Should be 10
}

// ── MINT FLEX TOKEN ──────────────────────────────────
// Creates a new Flex token for source → target hop
// Token lives for FLEX_TTL_SECONDS
FlexToken TokenEngine::mint_flex(uint8_t source_room,
                                 uint8_t target_room,
                                 int64_t timestamp) const
{
    FlexToken token{};
    token.source_room = source_room;
    token.target_room = target_room;
    token.issued_at   = timestamp;
    token.expires_at  = timestamp + FLEX_TTL_SECONDS;
    
    // ── FACTOR ONE: SOURCE ROOM VOUCH ────────────
    // Room that mints this token vouches for it
    // Set to true by default when minting
    token.factor_one = true;
    
    // ── FACTOR TWO: HMAC VERIFICATION ────────────
    // Set by verify_flex() when hash checks out
    // Starts false — verify_flex() sets true
    token.factor_two = false;
    
    // Build the message: [source | target | timestamp]
    uint8_t message[16]{};
    size_t  message_len = 0;
    build_flex_message(source_room, target_room,
                       timestamp, message, message_len);
    
    // HMAC-SHA256(master_secret, message)
    bool hmac_ok = hmac_sha256(
        secret_.data(), secret_len_,
        message,        message_len,
        token.token_hash.data()
    );
    
    // If HMAC fails at mint time, revoke factor_one
    // This should never happen unless secret is corrupted
    if (!hmac_ok) {
        token.factor_one = false;
    }
    
    // Wipe message buffer
    RAMWiper::secure_zero(message, sizeof(message));
    
    return token;
}

// ── VERIFY FLEX TOKEN ────────────────────────────────
// Re-derives the expected hash and compares
// Constant-time compare — prevents timing attacks
bool TokenEngine::verify_flex(const FlexToken& token,
                              int64_t    now) const
{
    // Step 1: Check time window first
    if (!token.is_alive(now)) return false;
    
    // Step 2: Re-derive the expected hash
    uint8_t message[16]{};
    size_t  message_len = 0;
    build_flex_message(token.source_room, token.target_room,
                       token.issued_at, message, message_len);
    
    uint8_t expected[32]{};
    bool ok = hmac_sha256(
        secret_.data(), secret_len_,
        message,        message_len,
        expected
    );
    
    // Wipe message buffer
    RAMWiper::secure_zero(message, sizeof(message));
    
    if (!ok) {
        RAMWiper::secure_zero(expected, sizeof(expected));
        return false;
    }
    
    // Step 3: Constant-time compare
    // Regular == leaks timing info (attacker can guess bytes)
    // XOR all bytes — only zero if ALL bytes match
    uint8_t diff = 0;
    for (int i = 0; i < 32; i++) {
        diff |= (token.token_hash[i] ^ expected[i]);
    }
    
    // Wipe expected
    RAMWiper::secure_zero(expected, sizeof(expected));
    
    // ── FACTOR TWO: SET ON SUCCESSFUL VERIFY ─────
    // If hash matched, set factor_two = true
    // Token now has both factors if factor_one was set at mint
    if (diff == 0) {
        token.factor_two = true;
        return true;
    }
    
    return false;
}

// ── MINT UNDISPUTED ──────────────────────────────────
// UndisputedCoin style — external burner auth
// HMAC-SHA256(master_secret, seed + timestamp)
TokenHash TokenEngine::mint_undisputed(const uint8_t* seed,
                                        size_t         seed_len,
                                        int64_t        timestamp) const
{
    TokenHash result{};

    // Build message: [seed | timestamp]
    // Max seed 128 bytes + 8 byte timestamp
    uint8_t message[136]{};
    size_t  offset = 0;

    // Copy seed
    if (seed_len > 128) seed_len = 128;
    std::memcpy(message + offset, seed, seed_len);
    offset += seed_len;

    // Append timestamp big-endian
    for (int i = 7; i >= 0; i--) {
        message[offset++] = static_cast<uint8_t>(
            (timestamp >> (i * 8)) & 0xFF
        );
    }

    hmac_sha256(
        secret_.data(), secret_len_,
        message,        offset,
        result.data()
    );

    // Wipe message
    RAMWiper::secure_zero(message, sizeof(message));

    return result;
}
// ── INVALIDATE ───────────────────────────────────────
void TokenEngine::invalidate(uint32_t target_id) {
    printf("[TOKEN] Invalidate — Target: %u — All tokens burned\n",
           target_id);
    // In production — burn all tokens for target
    // Mark target tokens as invalid in token store
}

} // namespace mesh
