#pragma once

#include <cstdint>
#include <cstddef>
#include <array>
#include <atomic>
#include "ram_wiper.hpp"

// ═══════════════════════════════════════════════════════
// SOVEREIGN PEU — FUEL FLOW
// Live line + Zap Responder Bank
// Energy regulation — NOT speed — stability + protection
// AiZQuaD — Undisputed_True 2025
// ═══════════════════════════════════════════════════════

namespace mesh {

// ── FUEL CONSTANTS ───────────────────────────────────
static constexpr uint32_t FUEL_LIVE_CAP       = 300;  // Live line max
static constexpr uint32_t FUEL_ZAP_CAP        = 300;  // Zap bank max
static constexpr uint32_t FUEL_REGEN_RATE     = 150;  // Live units/sec
static constexpr uint32_t FUEL_ZAP_REFILL     = 30;   // Zap refill/sec
static constexpr uint32_t FUEL_ZAP_COST       = 50;   // Per room per zap
static constexpr uint32_t FUEL_ZAP_TOTAL      = 300;  // Full mesh zap

// ── OPERATION COSTS (from live line) ─────────────────
static constexpr uint32_t COST_FLEX_MINT      = 2;
static constexpr uint32_t COST_FLEX_VERIFY    = 1;
static constexpr uint32_t COST_TURF_SWEEP     = 10;
static constexpr uint32_t COST_WARRANT        = 5;
static constexpr uint32_t COST_PING_CHECK     = 1;

// ── ALERT THRESHOLDS ─────────────────────────────────
static constexpr uint32_t LIVE_WARN_THRESHOLD = 100;  // WARNING
static constexpr uint32_t LIVE_CRIT_THRESHOLD = 50;   // CRITICAL
static constexpr uint32_t ZAP_LOW_THRESHOLD   = 150;  // RECHARGING
static constexpr uint32_t BURN_RATE_ALERT     = 200;  // units/sec spike

// ── 3/10 RULE ────────────────────────────────────────
static constexpr uint32_t PING_LIMIT          = 3;    // max pings
static constexpr uint32_t PING_WINDOW_MS      = 1000; // per 1 second
static constexpr uint32_t POINT_REPORT_THRESH = 10;   // points → Judge

// ── FUEL STATUS ──────────────────────────────────────
enum class FuelStatus : uint8_t {
    NOMINAL    = 0,   // All good
    WARNING    = 1,   // Live line getting low
    CRITICAL   = 2,   // Room about to go dark
    ZAP_LOW    = 3,   // Zap bank recharging
    NO_ZAP     = 4,   // Cannot fire — no zap fuel
    DARK       = 5    // Room fell — fuel exhausted
};

// ── PING TRACKER ─────────────────────────────────────
// Tracks 3/10 rule per source
struct PingTracker {
    uint32_t source_id;        // Who is pinging
    uint32_t ping_count;       // Pings in current window
    int64_t  window_start_ms;  // When window opened
    uint32_t points;           // Strike points accumulated
    bool     reported;         // Reported to Judge yet?
};

// ── ROOM FUEL STATE ───────────────────────────────────
struct RoomFuel {
    uint8_t  room_id;
    uint32_t live_fuel;        // Active operations fuel
    uint32_t zap_bank;         // Buzzkill reserve
    uint32_t burn_this_second; // Track burn rate
    int64_t  last_regen_ms;    // Last regen timestamp
    FuelStatus status;

    // Check if room can afford an operation
    bool can_afford(uint32_t cost) const {
        return live_fuel >= cost;
    }

    // Check if zap bank is ready
    bool zap_ready() const {
        return zap_bank >= FUEL_ZAP_COST;
    }
};

// ── FUEL FLOW ENGINE ──────────────────────────────────
class FuelFlow {
public:
    static constexpr uint8_t ROOM_COUNT = 6;

    FuelFlow();
    ~FuelFlow() = default;

    // ── OPERATIONS ───────────────────────────────────
    // Spend fuel from live line
    // Returns false if insufficient fuel
    bool spend(uint8_t room_id, uint32_t cost);

    // Regenerate fuel — call on tick
    void regen_tick(int64_t now_ms);

    // ── ZAP SYSTEM ───────────────────────────────────
    // Coordinate full mesh Buzzkill zap
    // Returns true if ALL rooms had enough zap fuel
    bool request_zap();

    // Refill zap banks from live line
    void refill_zap_banks();

    // ── PING TRACKER ─────────────────────────────────
    // Track incoming pings — 3/10 rule
    // Returns true if ping should be IGNORED (3 in 1s)
    bool track_ping(uint32_t source_id, int64_t now_ms);

    // Get points for a source
    uint32_t get_points(uint32_t source_id) const;

    // Check if source should be reported to Judge
    bool should_report(uint32_t source_id) const;

    // Throttle target — block fuel
    void throttle(uint32_t target_id, int64_t now_ms);

    // ── STATUS ───────────────────────────────────────
    FuelStatus get_status(uint8_t room_id) const;
    const RoomFuel& get_room(uint8_t room_id) const;
    void print_status() const;

private:
    // Update status flags based on current fuel levels
    void update_status(uint8_t room_id);

    // Find ping tracker for source (or create new)
    PingTracker* find_tracker(uint32_t source_id);

    std::array<RoomFuel, ROOM_COUNT>     rooms_;
    std::array<PingTracker, 256>         trackers_;
    uint32_t                             tracker_count_;
};

} // namespace mesh
