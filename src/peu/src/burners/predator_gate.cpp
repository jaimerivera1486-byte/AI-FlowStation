#include "predator_gate.hpp"
#include <cstdio>
#include <cstring>

// ═══════════════════════════════════════════════════════
// SOVEREIGN PEU — PREDATOR GATE IMPLEMENTATION
// Token enforcement engine
// AiZQuaD — Undisputed_True 2025
// ═══════════════════════════════════════════════════════

namespace mesh {

// ── CONSTRUCTOR ──────────────────────────────────────
PredatorGate::PredatorGate(TokenEngine* token_engine,
                           FuelFlow*    fuel_flow,
                           GateStats*   gate_stats)
    : token_engine_(token_engine)
    , fuel_flow_(fuel_flow)
    , gate_stats_(gate_stats)
{
}

// ── CHECK FUEL ───────────────────────────────────────
// Ensure room has fuel to validate token
bool PredatorGate::check_fuel(uint8_t room_id) {
    if (!fuel_flow_->spend(room_id, COST_FLEX_VERIFY)) {
        printf("[PREDATOR] Room %d — insufficient fuel for validation\n",
               room_id);
        return false;
    }
    return true;
}

// ── RECORD RESULT ────────────────────────────────────
// Track hit/miss in GateStats
void PredatorGate::record_result(uint8_t room_id,
                                  bool    passed,
                                  int64_t now_ms)
{
    if (passed) {
        gate_stats_->record_hit(room_id, now_ms);
    } else {
        gate_stats_->record_miss(room_id, now_ms);
    }
}

// ── VALIDATE FLEX ────────────────────────────────────
// Room-to-room Flex token validation
ValidationResult PredatorGate::validate_flex(const FlexToken& token,
                                              uint8_t          room_id,
                                              int64_t          now_ms)
{
    // Step 1 — Check fuel
    if (!check_fuel(room_id)) {
        record_result(room_id, false, now_ms);
        return ValidationResult::FAIL_FUEL;
    }

    // Step 2 — Verify token is alive
    if (!token.is_alive(now_ms)) {
        printf("[PREDATOR] Room %d — token EXPIRED\n", room_id);
        record_result(room_id, false, now_ms);
        
        // Wipe the token after check
        FlexToken temp = token;
        RAMWiper::secure_zero(&temp, sizeof(temp));
        
        return ValidationResult::FAIL_EXPIRED;
    }

    // Step 3 — Verify target room matches
    if (token.target_room != room_id) {
        printf("[PREDATOR] Room %d — token target mismatch "
               "(expected %d, got %d)\n",
               room_id, room_id, token.target_room);
        record_result(room_id, false, now_ms);
        
        // Wipe the token
        FlexToken temp = token;
        RAMWiper::secure_zero(&temp, sizeof(temp));
        
        return ValidationResult::FAIL_ROOM;
    }

    // Step 4 — Verify HMAC signature
    FlexToken mutable_token = token;
    bool signature_valid = token_engine_->verify_flex(mutable_token, now_ms);

    if (!signature_valid) {
        printf("[PREDATOR] Room %d — token SIGNATURE INVALID\n", room_id);
        record_result(room_id, false, now_ms);
        
        // Wipe the token
        FlexToken temp = token;
        RAMWiper::secure_zero(&temp, sizeof(temp));
        
        return ValidationResult::FAIL_SIGNATURE;
    }

    // ✓ PASS — token valid
    record_result(room_id, true, now_ms);
    
    // Wipe after successful validation too
    FlexToken temp = token;
    RAMWiper::secure_zero(&temp, sizeof(temp));
    
    return ValidationResult::PASS;
}

// ── VALIDATE UNDISPUTED ──────────────────────────────
// External burner UndisputedCoin validation
ValidationResult PredatorGate::validate_undisputed(
    const uint8_t*    seed,
    size_t            seed_len,
    const TokenHash&  expected,
    int64_t           timestamp,
    uint8_t           room_id,
    int64_t           now_ms)
{
    // Step 1 — Check fuel
    if (!check_fuel(room_id)) {
        record_result(room_id, false, now_ms);
        return ValidationResult::FAIL_FUEL;
    }

    // Step 2 — Check timestamp window (±30 seconds)
    int64_t time_diff = (now_ms / 1000) - timestamp;
    if (time_diff < -30 || time_diff > 30) {
        printf("[PREDATOR] Room %d — UndisputedCoin timestamp out of range\n",
               room_id);
        record_result(room_id, false, now_ms);
        return ValidationResult::FAIL_EXPIRED;
    }

    // Step 3 — Mint expected coin and compare
    TokenHash computed = token_engine_->mint_undisputed(
        seed, seed_len, timestamp
    );

    // Constant-time compare
    uint8_t diff = 0;
    for (size_t i = 0; i < 32; i++) {
        diff |= (computed[i] ^ expected[i]);
    }

    // Wipe computed hash
    RAMWiper::secure_zero(computed.data(), computed.size());

    if (diff != 0) {
        printf("[PREDATOR] Room %d — UndisputedCoin SIGNATURE INVALID\n",
               room_id);
        record_result(room_id, false, now_ms);
        return ValidationResult::FAIL_SIGNATURE;
    }

    // ✓ PASS — coin valid
    record_result(room_id, true, now_ms);
    return ValidationResult::PASS;
}

// ── SHOULD ZAP ───────────────────────────────────────
// Check if CRITICAL alert triggered
bool PredatorGate::should_zap() const {
    return gate_stats_->has_criticals();
}

// ── PRINT STATUS ─────────────────────────────────────
void PredatorGate::print_status() const {
    gate_stats_->print_status();

    if (should_zap()) {
        printf("\n⚡ PREDATOR RECOMMENDATION: BUZZKILL ZAP AUTHORIZED ⚡\n\n");
    }
}

} // namespace mesh
