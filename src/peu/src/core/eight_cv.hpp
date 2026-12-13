#pragma once

#include <cstdint>
#include <map>
#include <atomic>
#include <mutex>
#include <thread>
#include "mesh_types.h"
#include "mesh_constants.h"
#include "energy_bank.hpp"
#include "stabilizer.hpp"
#include "fc_flow_core.hpp"

// ═══════════════════════════════════════════════════════
// 8CV — 8 CORE VELOCITY ENGINE
// The heartbeat of the sovereign mesh
// Tick: 0.27 seconds — live reactive
// Each room: 300 units energy
// Stabilizer tax: 50 per room per tick
// Net active per room: 250 units
// Total mesh capacity: 1,800 units (6 x 300)
// ═══════════════════════════════════════════════════════

namespace mesh {

// ── TICK CONSTANTS ───────────────────────────────────
static constexpr int64_t  TICK_INTERVAL_US      = 270000; // 0.27s

static constexpr uint32_t TICK_REPLENISH = 30u;
static constexpr uint32_t ROOM_CRITICAL_THRESH  = 50;
static constexpr uint32_t BUZZKILL_ZAP_COST     = 10;
static constexpr uint8_t  TOTAL_ROOMS           = 6;

class EightCV {
public:
    EightCV(
        FCFlowCore&  flow,
        Stabilizer&  stabilizer,
        EnergyBank&  bank
    );
    ~EightCV();

    // ── LIFECYCLE ────────────────────────────────────
    void ignite();       // Start the engine — blocking loop
    void ignite_async(); // Start in background thread
    void shutdown();     // Stop the engine

    // ── ENERGY ACCESS ────────────────────────────────
    uint32_t get_room_energy(uint8_t room_id);
    uint32_t get_tick_count() const { return tick_count_.load(); }
    bool     is_running()     const { return running_.load(); }

    // ── STATUS ───────────────────────────────────────
    void print_status();

private:
    // ── CORE REFS ────────────────────────────────────
    FCFlowCore&  flow_;
    Stabilizer&  stabilizer_;
    EnergyBank&  bank_;

    // ── STATE ────────────────────────────────────────
    std::atomic<bool>     running_;
    std::atomic<uint32_t> tick_count_;
    uint8_t               grace_ticks_;  // Warmup before validation
    std::thread           engine_thread_;

    // ── ROOM ENERGY POOLS ────────────────────────────
    std::map<uint8_t, uint32_t> room_energy_;
    std::mutex                  energy_lock_;

    // ── TICK PIPELINE ────────────────────────────────
    void tick();
    void replenish_energy();
    void validate_tokens();
    void check_room_health();

    void log(const std::string& msg);
};

} // namespace mesh
