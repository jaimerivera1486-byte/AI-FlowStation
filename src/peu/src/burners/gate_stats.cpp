#include "gate_stats.hpp"
#include "alert_ring.hpp"
#include <cstdio>
#include <cstring>

// ═══════════════════════════════════════════════════════
// SOVEREIGN PEU — GATE STATS IMPLEMENTATION
// PredatorGate performance tracking
// AiZQuaD — Undisputed_True 2025
// ═══════════════════════════════════════════════════════

namespace mesh {

// ── CONSTRUCTOR ──────────────────────────────────────────────────────────
GateStats::GateStats() {
    for (uint8_t i = 0; i < ROOM_COUNT; i++) {
        rooms_[i].room_id          = i;
        rooms_[i].hits             = 0;
        rooms_[i].misses           = 0;
        rooms_[i].total_checks     = 0;
        rooms_[i].hit_rate         = 0.0;
        rooms_[i].miss_rate        = 0.0;
        rooms_[i].window_start_ms  = 0;
        rooms_[i].last_check_ms    = 0;
        rooms_[i].last_alert_ms    = 0;
        rooms_[i].status           = GateStatus::NOMINAL;
    }
}

// ── RECORD HIT ───────────────────────────────────────────────────────────
// Fast path: arithmetic only, no I/O, no locks
void GateStats::record_hit(uint8_t room_id, int64_t now_ms) {
    if (__builtin_expect(room_id >= ROOM_COUNT, 0)) return;

    RoomGateStats& room = rooms_[room_id];

    if (__builtin_expect(room.window_expired(now_ms), 0)) {
        reset_room(room_id, now_ms);
    }

    room.hits++;
    room.last_check_ms = now_ms;
    room.update_rates();
    update_status(room_id);
}

// ── RECORD MISS ──────────────────────────────────────────────────────────
// Fast path: arithmetic + one atomic push to ring (no syscall).
// Alerts are drained outside the hot path via drain_alerts().
void GateStats::record_miss(uint8_t room_id, int64_t now_ms) {
    if (__builtin_expect(room_id >= ROOM_COUNT, 0)) return;

    RoomGateStats& room = rooms_[room_id];

    if (__builtin_expect(room.window_expired(now_ms), 0)) {
        reset_room(room_id, now_ms);
    }

    room.misses++;
    room.last_check_ms = now_ms;
    room.update_rates();
    update_status(room_id);

    // Push to ring — no printf here, no syscall, no stall
    if (room.status >= GateStatus::WARNING) {
        if (room.should_alert(now_ms)) {
            global_alert_ring().push(
                room_id,
                static_cast<uint8_t>(room.status),
                static_cast<float>(room.miss_rate)
            );
        }
    }
}

// ── DRAIN ALERTS ─────────────────────────────────────────────────────────
// Call this from your main loop / telemetry thread — NOT from the hot path.
void GateStats::drain_alerts() {
    global_alert_ring().drain();
}

// ── RESET ROOM ───────────────────────────────────────────────────────────
void GateStats::reset_room(uint8_t room_id, int64_t now_ms) {
    if (room_id >= ROOM_COUNT) return;

    RoomGateStats& room  = rooms_[room_id];
    room.hits            = 0;
    room.misses          = 0;
    room.total_checks    = 0;
    room.hit_rate        = 0.0;
    room.miss_rate       = 0.0;
    room.window_start_ms = now_ms;
    room.status          = GateStatus::NOMINAL;
    // Keep last_alert_ms — cooldown persists across windows
}

// ── CHECK WINDOWS ────────────────────────────────────────────────────────
void GateStats::check_windows(int64_t now_ms) {
    for (uint8_t i = 0; i < ROOM_COUNT; i++) {
        if (rooms_[i].window_expired(now_ms)) {
            reset_room(i, now_ms);
        }
    }
}

// ── UPDATE STATUS ────────────────────────────────────────────────────────
void GateStats::update_status(uint8_t room_id) {
    if (room_id >= ROOM_COUNT) return;

    RoomGateStats& room = rooms_[room_id];

    if (room.total_checks < 10) {
        room.status = GateStatus::NOMINAL;
        return;
    }

    if      (room.miss_rate >= MISS_CRIT_THRESHOLD) room.status = GateStatus::CRITICAL;
    else if (room.miss_rate >= MISS_WARN_THRESHOLD) room.status = GateStatus::WARNING;
    else                                             room.status = GateStatus::NOMINAL;
}

// ── GET STATUS / GET ROOM ─────────────────────────────────────────────────
GateStatus GateStats::get_status(uint8_t room_id) const {
    if (room_id >= ROOM_COUNT) return GateStatus::OFFLINE;
    return rooms_[room_id].status;
}

const RoomGateStats& GateStats::get_room(uint8_t room_id) const {
    return rooms_[room_id];
}

// ── HAS WARNINGS / CRITICALS ─────────────────────────────────────────────
bool GateStats::has_warnings() const {
    for (uint8_t i = 0; i < ROOM_COUNT; i++) {
        if (rooms_[i].status == GateStatus::WARNING ||
            rooms_[i].status == GateStatus::CRITICAL) return true;
    }
    return false;
}

bool GateStats::has_criticals() const {
    for (uint8_t i = 0; i < ROOM_COUNT; i++) {
        if (rooms_[i].status == GateStatus::CRITICAL) return true;
    }
    return false;
}

// ── PRINT STATUS ─────────────────────────────────────────────────────────
void GateStats::print_status() const {
    printf("\n╔═══════════════════════════════════════════════════╗\n");
    printf(  "║         PREDATOR GATE — PERFORMANCE STATUS        ║\n");
    printf(  "╠═══════════════════════════════════════════════════╣\n");

    static const char* status_str[] = {
        "NOMINAL ", "WARNING ", "CRITICAL", "OFFLINE "
    };

    for (uint8_t i = 0; i < ROOM_COUNT; i++) {
        const RoomGateStats& r = rooms_[i];
        printf("║ Room %d │ Hit: %4llu │ Miss: %4llu │ "
               "Rate: %5.1f%% │ %s ║\n",
               i,
               (unsigned long long)r.hits,
               (unsigned long long)r.misses,
               r.miss_rate * 100.0,
               status_str[static_cast<uint8_t>(r.status)]);
    }

    printf("╚═══════════════════════════════════════════════════╝\n");

    if      (has_criticals()) printf("\n⚠️  MESH CRITICAL — Attack detected\n\n");
    else if (has_warnings())  printf("\n⚠️  MESH WARNING — Elevated miss rate\n\n");
    else                      printf("\n✓ MESH NOMINAL — All gates operating normally\n\n");
}

} // namespace mesh
