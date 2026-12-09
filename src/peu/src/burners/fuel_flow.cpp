#include "fuel_flow.hpp"
#include <cstdio>
#include <cstring>

// ═══════════════════════════════════════════════════════
// SOVEREIGN PEU — FUEL FLOW IMPLEMENTATION
// AiZQuaD — Undisputed_True 2025
// ═══════════════════════════════════════════════════════

namespace mesh {

// ── CONSTRUCTOR ──────────────────────────────────────
// Boot all rooms at full fuel
FuelFlow::FuelFlow() : tracker_count_(0) {
    for (uint8_t i = 0; i < ROOM_COUNT; i++) {
        rooms_[i].room_id          = i;
        rooms_[i].live_fuel        = FUEL_LIVE_CAP;
        rooms_[i].zap_bank         = FUEL_ZAP_CAP;
        rooms_[i].burn_this_second = 0;
        rooms_[i].last_regen_ms    = 0;
        rooms_[i].status           = FuelStatus::NOMINAL;
    }

    // Zero out ping trackers
    std::memset(trackers_.data(), 0,
                sizeof(PingTracker) * trackers_.size());
}

// ── SPEND ─────────────────────────────────────────────
// Deduct cost from live line
// Returns false if room cannot afford it
bool FuelFlow::spend(uint8_t room_id, uint32_t cost) {
    if (room_id >= ROOM_COUNT) return false;

    RoomFuel& room = rooms_[room_id];

    if (!room.can_afford(cost)) {
        update_status(room_id);
        return false;
    }

    room.live_fuel        -= cost;
    room.burn_this_second += cost;

    // Burn rate spike detection
    if (room.burn_this_second > BURN_RATE_ALERT) {
        printf("[FUEL ALERT] Room %d burn rate spike: %u units/sec\n",
               room_id, room.burn_this_second);
    }

    update_status(room_id);
    return true;
}

// ── REGEN TICK ───────────────────────────────────────
// Call this every second
// Restores live fuel + trickle fills zap bank
void FuelFlow::regen_tick(int64_t now_ms) {
    for (uint8_t i = 0; i < ROOM_COUNT; i++) {
        RoomFuel& room = rooms_[i];

        int64_t elapsed_ms = now_ms - room.last_regen_ms;
        if (elapsed_ms < 1000) continue; // Not a full second yet

        // Reset burn tracker every second
        room.burn_this_second = 0;
        room.last_regen_ms    = now_ms;

        // Regen live fuel — cap at FUEL_LIVE_CAP
        room.live_fuel += FUEL_REGEN_RATE;
        if (room.live_fuel > FUEL_LIVE_CAP) {
            room.live_fuel = FUEL_LIVE_CAP;
        }

        // Trickle refill zap bank from live line
        if (room.zap_bank < FUEL_ZAP_CAP) {
            uint32_t refill = FUEL_ZAP_REFILL;

            // Don't drain live line below WARNING
            if (room.live_fuel > LIVE_WARN_THRESHOLD + refill) {
                room.live_fuel -= refill;
                room.zap_bank  += refill;

                if (room.zap_bank > FUEL_ZAP_CAP) {
                    room.zap_bank = FUEL_ZAP_CAP;
                }
            }
        }

        update_status(i);
    }
}

// ── REQUEST ZAP ──────────────────────────────────────
// Full mesh Buzzkill — all 6 rooms contribute 50
// Total = 300 unit coordinated strike
// Returns false if ANY room cannot contribute
bool FuelFlow::request_zap() {
    // Phase 1 — Check ALL rooms have enough zap fuel
    for (uint8_t i = 0; i < ROOM_COUNT; i++) {
        if (!rooms_[i].zap_ready()) {
            printf("[ZAP] DENIED — Room %d zap bank low: %u units\n",
                   i, rooms_[i].zap_bank);
            return false;
        }
    }

    // Phase 2 — Deduct 50 from each room zap bank
    for (uint8_t i = 0; i < ROOM_COUNT; i++) {
        rooms_[i].zap_bank -= FUEL_ZAP_COST;
        update_status(i);
    }

    printf("[ZAP] BUZZKILL FIRED — 300 units discharged across mesh\n");
    return true;
}

// ── REFILL ZAP BANKS ─────────────────────────────────
// Manual refill — called after confirmed threat cleared
void FuelFlow::refill_zap_banks() {
    for (uint8_t i = 0; i < ROOM_COUNT; i++) {
        RoomFuel& room = rooms_[i];

        // Pull from live line to fill zap bank
        uint32_t needed  = FUEL_ZAP_CAP - room.zap_bank;
        uint32_t can_give = (room.live_fuel > LIVE_WARN_THRESHOLD)
                          ? (room.live_fuel - LIVE_WARN_THRESHOLD)
                          : 0;

        uint32_t transfer = (needed < can_give) ? needed : can_give;
        room.live_fuel -= transfer;
        room.zap_bank  += transfer;

        update_status(i);
    }
}

// ── TRACK PING ───────────────────────────────────────
// 3/10 Rule — 3 pings in under 1 second
// Returns true = IGNORE this ping
bool FuelFlow::track_ping(uint32_t source_id, int64_t now_ms) {
    PingTracker* tracker = find_tracker(source_id);
    if (!tracker) return false; // Tracker table full

    // New window check — reset if > 1 second passed
    if ((now_ms - tracker->window_start_ms) > PING_WINDOW_MS) {
        tracker->window_start_ms = now_ms;
        tracker->ping_count      = 0;
    }

    tracker->ping_count++;

    // 3 pings in under 1 second — IGNORE + add points
    if (tracker->ping_count >= PING_LIMIT) {
        tracker->points++;

        printf("[3/10 RULE] Source %u — %u pings in window. "
               "Points: %u\n",
               source_id,
               tracker->ping_count,
               tracker->points);

        // Check if should report to Judge
        if (tracker->points >= POINT_REPORT_THRESH
            && !tracker->reported)
        {
            tracker->reported = true;
            printf("[JUDGE REPORT] Source %u hit %u points "
                   "— reporting to Judge\n",
                   source_id, tracker->points);
        }

        return true; // IGNORE this ping
    }

    return false; // Normal ping — process it
}

// ── GET POINTS ───────────────────────────────────────
uint32_t FuelFlow::get_points(uint32_t source_id) const {
    for (uint32_t i = 0; i < tracker_count_; i++) {
        if (trackers_[i].source_id == source_id) {
            return trackers_[i].points;
        }
    }
    return 0;
}

// ── SHOULD REPORT ────────────────────────────────────
bool FuelFlow::should_report(uint32_t source_id) const {
    for (uint32_t i = 0; i < tracker_count_; i++) {
        if (trackers_[i].source_id == source_id) {
            return trackers_[i].points >= POINT_REPORT_THRESH;
        }
    }
    return false;
}

// ── GET STATUS ───────────────────────────────────────
FuelStatus FuelFlow::get_status(uint8_t room_id) const {
    if (room_id >= ROOM_COUNT) return FuelStatus::DARK;
    return rooms_[room_id].status;
}

const RoomFuel& FuelFlow::get_room(uint8_t room_id) const {
    return rooms_[room_id];
}

// ── PRINT STATUS ─────────────────────────────────────
void FuelFlow::print_status() const {
    printf("\n╔══════════════════════════════════════╗\n");
    printf("║       SOVEREIGN FUEL STATUS          ║\n");
    printf("╠══════════════════════════════════════╣\n");

    const char* status_str[] = {
        "NOMINAL  ", "WARNING  ", "CRITICAL ",
        "ZAP LOW  ", "NO ZAP   ", "DARK     "
    };

    for (uint8_t i = 0; i < ROOM_COUNT; i++) {
        const RoomFuel& r = rooms_[i];
        uint8_t s = static_cast<uint8_t>(r.status);
        printf("║ Room %d │ Live: %3u │ Zap: %3u │ %s║\n",
               i, r.live_fuel, r.zap_bank, status_str[s]);
    }

    printf("╚══════════════════════════════════════╝\n\n");
}
// ── THROTTLE ─────────────────────────────────────────
void FuelFlow::throttle(uint32_t target_id, int64_t now_ms) {
    printf("[FUEL] Throttle — Target: %u — Fuel blocked\n", target_id);
    // In production — block target from fuel refills
}

// ── UPDATE STATUS ────────────────────────────────────
void FuelFlow::update_status(uint8_t room_id) {
    RoomFuel& room = rooms_[room_id];

    if (room.live_fuel == 0) {
        room.status = FuelStatus::DARK;
    } else if (room.live_fuel < LIVE_CRIT_THRESHOLD) {
        room.status = FuelStatus::CRITICAL;
    } else if (room.live_fuel < LIVE_WARN_THRESHOLD) {
        room.status = FuelStatus::WARNING;
    } else if (room.zap_bank == 0) {
        room.status = FuelStatus::NO_ZAP;
    } else if (room.zap_bank < ZAP_LOW_THRESHOLD) {
        room.status = FuelStatus::ZAP_LOW;
    } else {
        room.status = FuelStatus::NOMINAL;
    }
}

// ── FIND TRACKER ─────────────────────────────────────
// Find existing tracker or create new one
PingTracker* FuelFlow::find_tracker(uint32_t source_id) {
    // Search existing
    for (uint32_t i = 0; i < tracker_count_; i++) {
        if (trackers_[i].source_id == source_id) {
            return &trackers_[i];
        }
    }

    // Create new — check capacity
    if (tracker_count_ >= trackers_.size()) {
        printf("[FUEL] Tracker table full\n");
        return nullptr;
    }

    // Init new tracker
    PingTracker& t    = trackers_[tracker_count_++];
    t.source_id       = source_id;
    t.ping_count      = 0;
    t.window_start_ms = 0;
    t.points          = 0;
    t.reported        = false;

    return &t;
}

} // namespace mesh
