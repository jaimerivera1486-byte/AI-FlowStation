#pragma once

#include <array>
#include <cstdint>
#include <string>
#include <vector>

namespace mesh::crypto {

// ════════════════════════════════════════════════════════
// CROSSBOLT — Dual-Witness Proof Verification
//
// Adapted from D4 (fc_flow::crypto) for D1 (mesh::crypto, OpenSSL).
//
// CrossBolt provides dual-witness proof verification ONLY.
// It does NOT issue warrants, Green Lights, or any authorization.
// LawGic (Room 2) retains sole authorization authority.
//
// Architecture:
//   PIN_A  = HMAC-SHA256(master_secret, [master_secret|hardware_dna|flow_cycle|sector|stack|entropy|tick_salt])
//   PIN_B  = SHA-256([flow_cycle|sector|stack|entropy|timestamp_ns])
//   BOLT   = HMAC-SHA256(master_secret, [pin_a|pin_b|timestamp_ns|sector|stack])
//
// CrossBolt is used to verify that two witnesses (ProofEngine + CrossoverNode,
// or equivalent dual-witness sources) agree on a proof signature before
// LawGic acts on it.
// ════════════════════════════════════════════════════════

enum class CrossBoltError : uint8_t {
    NONE             = 0,
    PIN_A_MISALIGNED = 1,
    PIN_B_MISALIGNED = 2,
    BOLT_DID_NOT_FIRE = 3,
    CRYPTO_ENGINE_FAILURE = 4,
    STALE_LOCK       = 5,
    REPLAY_DETECTED  = 6,
};

struct CrossBolt {
    std::array<uint8_t, 32> pin_a;
    std::array<uint8_t, 32> pin_b;
    std::array<uint8_t, 32> bolt;
    uint64_t timestamp_ns;
    uint8_t sector_id;
    uint8_t stack_id;
    uint8_t reserved[6];

    CrossBolt();
    void wipe();
};

struct BoltInput {
    std::array<uint8_t, 32> master_secret;
    std::array<uint8_t, 64> hardware_dna;
    uint64_t flow_cycle;
    uint8_t sector_id;
    uint8_t stack_id;
    std::array<uint8_t, 32> entropy;
    uint64_t tick_salt;

    void wipe();
};

// fire_crossbolt — generates a dual-witness lock (PIN A + PIN B + BOLT)
// Returns error on crypto failure
std::pair<CrossBolt, CrossBoltError> fire_crossbolt(const BoltInput& input) noexcept;

// verify_crossbolt — verifies a CrossBolt lock against expected input
// freshness_window_ms: max age of the lock in milliseconds (default 500ms)
// Returns CrossBoltError::NONE on success
CrossBoltError verify_crossbolt(
    const CrossBolt& lock,
    const BoltInput& expected_input,
    uint64_t freshness_window_ms = 500
) noexcept;

const char* crossbolt_error_to_string(CrossBoltError err) noexcept;

} // namespace mesh::crypto
