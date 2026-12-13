#pragma once

#include "mesh_types.h"
#include "energy_bank.hpp"
#include <vector>
#include <queue>
#include <map>
#include <mutex>
#include <atomic>
#include <iostream>
#include <chrono>

// ═══════════════════════════════════════════════════════
// FIGURE-8 FLOW — FC_FLOW TOKEN TOPOLOGY
//
// BOTTOM LOOP: R4+R5 → R2 → R0 → R3 → R1+R3
// TOP LOOP:    R1+R3 → R2 → R1 (opposite direction)
// CROSS FLOW:  R1→R5, R3→R4 — creates the figure-8
//
// Tokens never stop moving — live reactive mesh
// Every token cross-validated every 8CV tick
// ═══════════════════════════════════════════════════════

#define TOKEN_TTL_SECONDS    30
#define TOKEN_MINT_COST      10
#define CROSS_FLOW_BOOST      5
#define ROOM_ENERGY_UNITS   300

namespace mesh {

class FCFlowCore {
public:
    FCFlowCore();

    // Main cycle — called every 8CV tick
    void run_cycle(std::map<uint8_t, uint32_t>& room_energy);

    // Token validation — called by 8CV
    std::vector<FlexToken> get_tokens_in_flight();

    // Stats
    int  token_count()  const;
    void print_status() const;

private:
    // Per-room inbox queues
    std::map<uint8_t, std::queue<FlexToken>> inbox_;

    // All tokens currently in flight
    std::vector<FlexToken> tokens_in_flight_;

    mutable std::mutex flow_lock_;

    // Loop runners
    void run_bottom_loop(std::map<uint8_t,uint32_t>& energy);
    void run_top_loop   (std::map<uint8_t,uint32_t>& energy);
    void cross_flow     (std::map<uint8_t,uint32_t>& energy);

    // Token operations
    FlexToken mint_token  (uint8_t room_id, uint32_t energy);
    FlexToken room2_fuse  (const FlexToken& a,
                           const FlexToken& b);
    FlexToken room3_decide(const FlexToken& fused,
                           uint32_t energy);

    void deliver_to_room(uint8_t room_id,
                         const FlexToken& token);

    // Simple hash — production replaces with SHA256
    std::array<uint8_t,32> simple_hash(
        uint8_t room_id, int64_t ts);

    void log(const std::string& msg);
};

} // namespace mesh
