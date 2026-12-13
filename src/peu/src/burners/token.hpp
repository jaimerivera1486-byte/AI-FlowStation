#pragma once

#include <cstdint>
#include <cstddef>
#include <array>
#include <string>
#include "ram_wiper.hpp"
#include "../core/mesh_types.h"

// ════════════════════════════════════════════════════════
// SOVEREIGN PEU — TOKEN ENGINE
// HMAC-SHA256 Flex Token Derivation Engine
// SecureBuffer lives in ram_wiper.hpp
// FlexToken/TokenHash live in mesh_types.h
// AiZQuaD — Undisputed_True 2025
// ═══════════════════════════════════════════════════════

namespace mesh {

class TokenEngine {
public:
    static constexpr int64_t FLEX_TTL_SECONDS = 30;

    // Constructor — secret loaded into locked SecureBuffer immediately
    TokenEngine(const uint8_t* secret, size_t secret_len);
    ~TokenEngine();

    // Mint a FlexToken for a room-to-room hop
    FlexToken mint_flex(
        uint8_t source_room,
        uint8_t target_room,
        int64_t timestamp
    ) const;

    // Verify incoming FlexToken — constant-time compare
    bool verify_flex(
        const FlexToken& token,
        int64_t          now
    ) const;

    // Mint UndisputedCoin hash (external entry → Room Zero only)
    TokenHash mint_undisputed(
        const uint8_t* seed,
        size_t         seed_len,
        int64_t        timestamp
    ) const;

    // Burn all tokens for a target
    void invalidate(uint32_t target_id);

    // Get secret pointer for HMAC operations (override, justice_log, etc.)
    const uint8_t* get_secret() const { return secret_.data(); }
    const uint8_t* get_secret_for_override() const { return secret_.data(); }
    size_t get_secret_len() const { return secret_len_; }

    // HMAC-SHA256 via OpenSSL — public for use by LawGic (override, justice_log)
    bool hmac_sha256(
        const uint8_t* key,
        size_t         key_len,
        const uint8_t* data,
        size_t         data_len,
        uint8_t*       out
    ) const;

private:
    // Pack [source | target | timestamp] into byte buffer
    void build_flex_message(
        uint8_t  source_room,
        uint8_t  target_room,
        int64_t  timestamp,
        uint8_t* out,
        size_t&  out_len
    ) const;

    // SecureBuffer from ram_wiper.hpp — mlock'd, auto-wipes on destroy
    SecureBuffer<64> secret_;
    size_t           secret_len_;
};

}  // namespace mesh