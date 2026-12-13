#include "fc_flow_core.hpp"
#include <algorithm>
#include <numeric>
#include "../burners/ram_wiper.hpp"

namespace mesh {

FCFlowCore::FCFlowCore() {
    // Pre-init inboxes for all 6 rooms
    for (uint8_t i = 0; i <= 5; i++) {
        inbox_[i] = std::queue<FlexToken>{};
    }
    log("FC FLOW CORE ONLINE — figure-8 topology ready");
}

void FCFlowCore::run_cycle(
    std::map<uint8_t, uint32_t>& room_energy
) {
    run_bottom_loop(room_energy);
    run_top_loop(room_energy);
    cross_flow(room_energy);
}

// ── BOTTOM LOOP: R4+R5 → R2 → R0 → R3 → R1+R3 ───────
void FCFlowCore::run_bottom_loop(
    std::map<uint8_t, uint32_t>& energy
) {
    std::lock_guard<std::mutex> lock(flow_lock_);

    FlexToken t4 = mint_token(4, energy[4]);
    FlexToken t5 = mint_token(5, energy[5]);

    if (!t4.is_alive(std::chrono::duration_cast<std::chrono::seconds>(std::chrono::system_clock::now().time_since_epoch()).count()) || !t5.is_alive(std::chrono::duration_cast<std::chrono::seconds>(std::chrono::system_clock::now().time_since_epoch()).count())) {
        log("BOTTOM LOOP — R4/R5 energy too low to mint");
        return;
    }

    // R2 fuses both tokens + adds encoding
    FlexToken fused = room2_fuse(t4, t5);
    deliver_to_room(0, fused);

    // R3 decides — crossover validation
    FlexToken decided = room3_decide(fused, energy[3]);
    deliver_to_room(1, decided);
    deliver_to_room(3, decided);

    log("BOTTOM LOOP ✓");
}

// ── TOP LOOP: R1+R3 → R2 → R1 (opposite dir) ─────────
void FCFlowCore::run_top_loop(
    std::map<uint8_t, uint32_t>& energy
) {
    std::lock_guard<std::mutex> lock(flow_lock_);

    FlexToken t1 = mint_token(1, energy[1]);
    FlexToken t3 = mint_token(3, energy[3]);

    if (!t1.is_alive(std::chrono::duration_cast<std::chrono::seconds>(std::chrono::system_clock::now().time_since_epoch()).count()) || !t3.is_alive(std::chrono::duration_cast<std::chrono::seconds>(std::chrono::system_clock::now().time_since_epoch()).count())) {
        log("TOP LOOP — R1/R3 energy too low to mint");
        return;
    }

    FlexToken fused = room2_fuse(t1, t3);
    deliver_to_room(1, fused);

    log("TOP LOOP ✓");
}

// ── CROSS FLOW — creates the figure-8 ─────────────────
void FCFlowCore::cross_flow(
    std::map<uint8_t, uint32_t>& energy
) {
    std::lock_guard<std::mutex> lock(flow_lock_);

    // Need at least 2 tokens in R1 and R3 inboxes
    if (inbox_[1].empty() || inbox_[3].empty()) return;

    FlexToken cross_t1 = inbox_[1].front(); inbox_[1].pop();
    FlexToken cross_t3 = inbox_[3].front(); inbox_[3].pop();

    // Cross — R1 goes to R5, R3 goes to R4 (opposite)
    deliver_to_room(5, cross_t1);
    deliver_to_room(4, cross_t3);

    // Boost energy on cross completion
    energy[4] = std::min(energy[4] + CROSS_FLOW_BOOST,
                         (uint32_t)ROOM_ENERGY_UNITS);
    energy[5] = std::min(energy[5] + CROSS_FLOW_BOOST,
                         (uint32_t)ROOM_ENERGY_UNITS);

    log("CROSS FLOW ✓ — FIGURE-8 ALIVE");
}

// ── TOKEN OPS ─────────────────────────────────────────

FlexToken FCFlowCore::mint_token(
    uint8_t room_id,
    uint32_t energy
) {
    FlexToken token{};
    if (energy < TOKEN_MINT_COST) return token;

    auto now = std::chrono::system_clock::now();
    int64_t ts = std::chrono::duration_cast<
        std::chrono::seconds>(
            now.time_since_epoch()).count();

    token.source_room = room_id;
    token.target_room = 2;           // Always routes to R2 first
    token.issued_at   = ts;
    token.expires_at  = ts + TOKEN_TTL_SECONDS;
    token.factor_one = true;   // Source room vouched at mint
    token.factor_two = true;   // Hash valid at mint
    token.token_hash  = simple_hash(room_id, ts);
    // factor_two field removed — .is_valid is the single flag

    tokens_in_flight_.push_back(token);
    return token;
}

FlexToken FCFlowCore::room2_fuse(
    const FlexToken& a,
    const FlexToken& b
) {
    FlexToken fused{};
    fused.source_room = 2;
    fused.target_room = 0;
    fused.issued_at   = a.issued_at;
    fused.expires_at  = std::min(a.expires_at, b.expires_at);
    auto now_ms = std::chrono::duration_cast<std::chrono::milliseconds>(std::chrono::system_clock::now().time_since_epoch()).count();
    fused.factor_one = a.is_alive(now_ms) && b.is_alive(now_ms);
    fused.factor_two = fused.factor_one;   // Fuse inherits both factors
    // factor_two field removed — .is_valid is the single flag

    // XOR both hashes together as fused signature
    for (size_t i = 0; i < 32; i++) {
        fused.token_hash[i] =
            a.token_hash[i] ^ b.token_hash[i];
    }
    return fused;
}

FlexToken FCFlowCore::room3_decide(
    const FlexToken& fused,
    uint32_t energy
) {
    FlexToken decided  = fused;
    decided.source_room = 3;
    auto now_ms = std::chrono::duration_cast<std::chrono::milliseconds>(std::chrono::system_clock::now().time_since_epoch()).count();
    decided.factor_one = fused.is_alive(now_ms);
    decided.factor_two = decided.factor_one;   // Decision inherits validity
    // factor_two field removed — .is_valid is the single flag
    return decided;
}

void FCFlowCore::deliver_to_room(
    uint8_t room_id,
    const FlexToken& token
) {
    inbox_[room_id].push(token);
}

std::vector<FlexToken> FCFlowCore::get_tokens_in_flight() {
    std::lock_guard<std::mutex> lock(flow_lock_);
    // Purge expired tokens in a way that securely wipes removed entries
    auto now = std::chrono::system_clock::now();
    int64_t ts = std::chrono::duration_cast<
        std::chrono::seconds>(
            now.time_since_epoch()).count();

    std::vector<FlexToken> survivors;
    survivors.reserve(tokens_in_flight_.size());

    for (auto &t : tokens_in_flight_) {
        if (ts > t.expires_at) {
            // wipe the expired token's memory before dropping
            RAMWiper::secure_zero(&t, sizeof(FlexToken));
        } else {
            survivors.push_back(t);
        }
    }

    // replace with survivors (which contains only non-expired tokens)
    tokens_in_flight_.swap(survivors);

    return tokens_in_flight_;
}

int FCFlowCore::token_count() const {
    std::lock_guard<std::mutex> lock(flow_lock_);
    return (int)tokens_in_flight_.size();
}

void FCFlowCore::print_status() const {
    std::lock_guard<std::mutex> lock(flow_lock_);
    std::cout << "[FC_FLOW] Tokens in flight: "
              << tokens_in_flight_.size() << "\n";
    for (uint8_t i = 0; i <= 5; i++) {
        auto it = inbox_.find(i);
        if (it != inbox_.end()) {
            std::cout << "  Room " << (int)i
                      << " inbox: "
                      << it->second.size() << "\n";
        }
    }
}

// Simple deterministic hash — replace with SHA256 in prod
std::array<uint8_t,32> FCFlowCore::simple_hash(
    uint8_t room_id,
    int64_t ts
) {
    std::array<uint8_t,32> h{};
    for (size_t i = 0; i < 32; i++) {
        h[i] = static_cast<uint8_t>(
            (room_id * 17 + ts + i) & 0xFF
        );
    }
    return h;
}

void FCFlowCore::log(const std::string& msg) {
    std::cout << "[FC_FLOW] " << msg << "\n";
}

} // namespace mesh
