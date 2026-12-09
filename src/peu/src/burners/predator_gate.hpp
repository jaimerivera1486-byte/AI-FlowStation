#pragma once

#include <cstdint>
#include <cstddef>
#include "token.hpp"
#include "fuel_flow.hpp"
#include "gate_stats.hpp"
#include "ram_wiper.hpp"

// ═══════════════════════════════════════════════════════
// SOVEREIGN PEU — PREDATOR GATE
// Token enforcement — Flex + UndisputedCoin validation
// Every token passes through Predator
// No exceptions — enforces the mesh with zaps
// AiZQuaD — Undisputed_True 2025
// ═══════════════════════════════════════════════════════

namespace mesh {

// ── VALIDATION RESULT ────────────────────────────────
enum class ValidationResult : uint8_t {
    PASS            = 0,   // Token valid — gate opens
    FAIL_EXPIRED    = 1,   // Token expired
    FAIL_SIGNATURE  = 2,   // HMAC mismatch
    FAIL_ROOM       = 3,   // Wrong room pair
    FAIL_FUEL       = 4,   // Not enough fuel to verify
    FAIL_UNKNOWN    = 5    // Generic failure
};

// ── PREDATOR GATE ────────────────────────────────────
class PredatorGate {
public:
    // Constructor — needs token engine, fuel, and stats
    PredatorGate(TokenEngine* token_engine,
                 FuelFlow*    fuel_flow,
                 GateStats*   gate_stats);

    ~PredatorGate() = default;

    // ── FLEX TOKEN VALIDATION ────────────────────────
    // Validate room-to-room Flex token
    // Returns true if token passes
    ValidationResult validate_flex(const FlexToken& token,
                                    uint8_t          room_id,
                                    int64_t          now_ms);

    // ── UNDISPUTED COIN VALIDATION ───────────────────
    // Validate external burner UndisputedCoin
    // seed = burner identity data
    // expected = the hash they claim
    ValidationResult validate_undisputed(const uint8_t*    seed,
                                          size_t            seed_len,
                                          const TokenHash&  expected,
                                          int64_t           timestamp,
                                          uint8_t           room_id,
                                          int64_t           now_ms);

    // ── GATE STATUS ──────────────────────────────────
    // Check if any room triggered CRITICAL
    // Returns true if Buzzkill should fire
    bool should_zap() const;

    // Print current gate status
    void print_status() const;

private:
    // Check if we have fuel to validate
    bool check_fuel(uint8_t room_id);

    // Record result in stats
    void record_result(uint8_t room_id, bool passed, int64_t now_ms);

    TokenEngine*  token_engine_;
    FuelFlow*     fuel_flow_;
    GateStats*    gate_stats_;
};

} // namespace mesh
