#pragma once
#include <cstdint>
#include <atomic>
#include <array>
#include <chrono>

namespace mesh {

// ═══════════════════════════════════════════════════════
// SOVEREIGN PEU — GATE STATS
// PredatorGate performance tracking
// AiZQuaD — Undisputed_True 2025
// ═══════════════════════════════════════════════════════

static constexpr uint8_t  ROOM_COUNT          = 6;
static constexpr int64_t  WINDOW_MS           = 1000;     // 1s rolling window
static constexpr double   MISS_WARN_THRESHOLD = 0.20;     // 20% miss = WARNING
static constexpr double   MISS_CRIT_THRESHOLD = 0.50;     // 50% miss = CRITICAL

// Alert suppression: max 1 alert per room per interval
static constexpr int64_t  ALERT_COOLDOWN_MS   = 500;

enum class GateStatus : uint8_t {
    NOMINAL  = 0,
    WARNING  = 1,
    CRITICAL = 2,
    OFFLINE  = 3
};

struct RoomGateStats {
    uint8_t    room_id         = 0;
    uint64_t   hits            = 0;
    uint64_t   misses          = 0;
    uint64_t   total_checks    = 0;
    double     hit_rate        = 0.0;
    double     miss_rate       = 0.0;
    int64_t    window_start_ms = 0;
    int64_t    last_check_ms   = 0;
    int64_t    last_alert_ms   = 0;   // NEW: track last alert emission
    GateStatus status          = GateStatus::NOMINAL;

    void update_rates() {
        total_checks = hits + misses;
        if (total_checks > 0) {
            hit_rate  = static_cast<double>(hits)   / total_checks;
            miss_rate = static_cast<double>(misses) / total_checks;
        }
    }

    bool window_expired(int64_t now_ms) const {
        return (now_ms - window_start_ms) >= WINDOW_MS;
    }

    // Returns true if cooldown elapsed (and updates timer)
    bool should_alert(int64_t now_ms) {
        if ((now_ms - last_alert_ms) >= ALERT_COOLDOWN_MS) {
            last_alert_ms = now_ms;
            return true;
        }
        return false;
    }
};

class GateStats {
public:
    GateStats();

    // ── Hot path — called per token check ─────────────────────────────────
    void record_hit (uint8_t room_id, int64_t now_ms);
    void record_miss(uint8_t room_id, int64_t now_ms);

    // ── Maintenance ────────────────────────────────────────────────────────
    static void drain_alerts();   // Drain alert ring buffer (call outside hot path)
    void check_windows(int64_t now_ms);
    void reset_room   (uint8_t room_id, int64_t now_ms);
    void print_status () const;

    // ── Queries ────────────────────────────────────────────────────────────
    GateStatus           get_status(uint8_t room_id) const;
    const RoomGateStats& get_room  (uint8_t room_id) const;
    bool has_warnings () const;
    bool has_criticals() const;

private:
    void update_status(uint8_t room_id);

    // Aligned to cache lines to avoid false sharing between rooms
    alignas(64) RoomGateStats rooms_[ROOM_COUNT];
};

} // namespace mesh
