#pragma once

#include <cstdint>
#include <cstddef>
#include <string>
#include <array>
#include <mutex>
#include "ram_wiper.hpp"
// mesh_types included via room_core

// ═══════════════════════════════════════════════════════
// SOVEREIGN PEU — UNDISPUTED COIN
// 6-Component Live Derivation Engine
// 
// The decoy flies visible on the wire
// Undisputed flies hidden inside the mesh
// Predator doesn't wait — it already moved
// 
// AiZQuaD — Undisputed_True 2026
// ═══════════════════════════════════════════════════════

namespace mesh {

// ── DECOY MASTER KEY ─────────────────────────────────
// Visible bait — looks like full access
// Using it = check-in to Room 5 (SIT)
struct DecoyMasterKey {
    std::array<uint8_t, 32> key_hash;
    int64_t issued_at;
    int64_t expires_at;
    std::string sovereign_tag;
    
    bool is_alive(int64_t now) const {
        return (now >= issued_at) && (now <= expires_at);
    }
};

// ── UNDISPUTED CORE ──────────────────────────────────
// Hidden derivation — lives 0.27s per cycle
struct UndisputedCore {
    uint64_t cycle_id;
    uint8_t  room_binding;
    std::array<uint8_t, 32> live_hash;
    bool     valid;
    
    UndisputedCore() : cycle_id(0), room_binding(0), valid(false) {
        live_hash.fill(0);
    }
};

// ── UNDISPUTED COIN ENGINE ───────────────────────────
class UndisputedCoin {
public:
    static constexpr int64_t COIN_ROTATION_SECONDS = 10800; // 3 hours
    static constexpr int64_t TICK_SALT_LIFESPAN_MS = 270;   // 0.27s
    
    UndisputedCoin(
        const uint8_t* master_secret,
        size_t         master_len,
        const uint8_t* termux_dna,
        size_t         termux_len,
        const uint8_t* sovereign_orcid,
        size_t         orcid_len
    );
    
    ~UndisputedCoin();
    
    // ── DECOY LAYER ──────────────────────────────────
    DecoyMasterKey mint_decoy();
    DecoyMasterKey get_current_decoy() const;
    void rotate_decoy();
    void force_rotate();
    
    // ── UNDISPUTED CORE ──────────────────────────────
    // 6-component derivation:
    // 1. master_secret
    // 2. termux_dna
    // 3. cycle_id
    // 4. room_id
    // 5. cycle_entropy
    // 6. tick_salt (lives 0.27s)
    UndisputedCore derive(
        uint64_t           cycle_id,
        uint8_t            room_id,
        const uint8_t*     cycle_entropy,
        size_t             entropy_len
    );
    
    // Validate a core against expected values
    bool validate(
        const UndisputedCore& core,
        uint64_t              expected_cycle,
        uint8_t               expected_room
    );
    
    // ── DISSOLVE / DENY ──────────────────────────────
    void dissolve(UndisputedCore& core);
    void deny(UndisputedCore& core, bool route_to_sit = true);
    
    // ── SIT OPS ──────────────────────────────────────
    void set_sit_ops(bool active);
    bool is_sit_active() const;
    
    // ── HARDENING ────────────────────────────────────────
    public:
        // Hardened daemon startup (PRNG seeding, mlock limit, core dump disable)
        static void harden();

private:
    // 6-component hidden derivation
    std::array<uint8_t, 32> derive_hidden_core(
        uint64_t       cycle_id,
        uint8_t        room_id,
        const uint8_t* entropy,
        size_t         entropy_len,
        const uint8_t* tick_salt,
        size_t         salt_len
    );
    
    // Decoy hash builder
    std::array<uint8_t, 32> build_decoy_hash(int64_t timestamp);
    
    // Tick salt generator (0.27s lifespan)
    std::array<uint8_t, 16> generate_tick_salt();
    
    // Locked memory for secrets
    SecureBuffer<64> master_secret_;
    SecureBuffer<64> termux_dna_;
    SecureBuffer<64> sovereign_orcid_;
    size_t master_len_;
    size_t termux_len_;
    size_t orcid_len_;
    
    // Current decoy
    DecoyMasterKey current_decoy_;
    
    // State
    bool sit_ops_active_;
    mutable std::mutex lock_;
};

} // namespace mesh
