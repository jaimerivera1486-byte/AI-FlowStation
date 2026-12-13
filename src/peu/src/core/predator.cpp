#include "predator.hpp"
#include <iostream>
#include <chrono>

namespace mesh {

// ── CONSTRUCTOR ───────────────────────────────────────────
ApexPredator::ApexPredator(
    EightCV&            engine,
    FCFlowCore&         flow,
    EnergyBank&         bank,
    TokenEngine*        token_engine,
    FuelFlow*           fuel_flow,
    GateStats*          gate_stats,
    GreenLightTrigger&  gl_trigger,
    UnixRelay&          relay
)
    : engine_(engine)
    , flow_(flow)
    , bank_(bank)
    , token_engine_(token_engine)
    , fuel_flow_(fuel_flow)
    , gate_stats_(gate_stats)
    , gl_trigger_(gl_trigger)
    , relay_(relay)
    , running_(false)
{
    log("APEX PREDATOR CONSTRUCTED — Room 0");
}

ApexPredator::~ApexPredator() { shutdown(); }

// ── LIFECYCLE ─────────────────────────────────────────────

bool ApexPredator::ignite(int64_t now_ms) {
    log("APEX PREDATOR IGNITING");
    if (!has_fuel("IGNITE")) {
        log("IGNITE FAILED — insufficient fuel", "WARN");
        return false;
    }
    running_ = true;
    log("APEX PREDATOR ALIVE — mesh hunting active");
    return true;
}

void ApexPredator::shutdown() {
    if (!running_) return;
    running_ = false;
    log("APEX PREDATOR SHUTDOWN");
}

// ── FUEL GATE ─────────────────────────────────────────────
// All Apex actions are energy-gated.
// 8CV replenishes Room 0 energy on every 0.27s tick.
// If fuel is low — Apex waits. Never acts on empty tank.

bool ApexPredator::has_fuel(const std::string& action) {
    uint32_t f = engine_.get_room_energy(0);
    if (f < APEX_MIN_FUEL) {
        log("INSUFFICIENT FUEL for " + action
            + " — have " + std::to_string(f)
            + " need "   + std::to_string(APEX_MIN_FUEL),
            "WARN");
        return false;
    }
    return true;
}

// ── GREEN LIGHT INTAKE ────────────────────────────────────
// Apex collects GL copies from all rooms.
// Needs APEX_GL_THRESHOLD copies from DIFFERENT rooms
// before reacting. One compromised room cannot trigger
// Apex alone — requires cross-room consensus.
//
// MUTEX SAFETY: react() is called OUTSIDE the lock.
// Never call relay_ or hunt() while holding threats_lock_.
// Deadlock would occur — relay callbacks re-enter this path.

void ApexPredator::on_green_light(
    const GreenLight& gl,
    uint8_t           source_room,
    int64_t           now_ms
) {
    if (!running_) return;
    if (!has_fuel("GL_INTAKE")) return;

    bool     should_react = false;
    uint32_t react_target = 0;

    {
        std::lock_guard<std::mutex> lock(threats_lock_);

        const uint32_t tid = static_cast<uint32_t>(std::stoull(gl.target_id));
        auto& rec = threats_[tid];
        rec.target_id    = tid;
        rec.last_seen_ms = now_ms;
        if (rec.first_seen_ms == 0)
            rec.first_seen_ms = now_ms;

        // Only count each room once per target
        uint8_t room_bit = static_cast<uint8_t>(1u << source_room);
        bool    new_room = !(rec.rooms_flagged & room_bit);
        rec.rooms_flagged |= room_bit;

        if (new_room) {
            rec.gl_copies++;
            log("GL COPY — target=" + gl.target_id
                + " room="   + std::to_string(source_room)
                + " copies=" + std::to_string(rec.gl_copies));
        }

        if (gl_threshold_met(tid)) {
            should_react = true;
            react_target = tid;
        }
    } // ← mutex released HERE, before react()

    if (should_react)
        react(react_target, now_ms);
}

// ── ROOM ALERT INTAKE ────────────────────────────────────
// Accumulates threat scores across rooms.
// A target active in multiple rooms simultaneously
// = coordinated attack. Apex sees it. Rooms do not.

void ApexPredator::on_room_alert(
    uint8_t            source_room,
    uint32_t           target_id,
    float              threat_score,
    const std::string& detail,
    int64_t            now_ms
) {
    if (!running_) return;

    {
        std::lock_guard<std::mutex> lock(threats_lock_);
        auto& rec = threats_[target_id];
        rec.target_id       = target_id;
        rec.combined_score += threat_score;
        rec.rooms_flagged  |= static_cast<uint8_t>(1u << source_room);
        rec.last_seen_ms    = now_ms;
        if (rec.first_seen_ms == 0)
            rec.first_seen_ms = now_ms;

        log("ROOM ALERT — room="   + std::to_string(source_room)
            + " target="  + std::to_string(target_id)
            + " score="   + std::to_string(rec.combined_score)
            + " detail="  + detail);
    }
}

// ── WARRANT INTAKE ────────────────────────────────────────

void ApexPredator::on_warrant(
    uint32_t           target_id,
    uint8_t            issuing_room,
    const std::string& crime,
    int64_t            now_ms
) {
    if (!running_) return;

    log("WARRANT — target=" + std::to_string(target_id)
        + " room="  + std::to_string(issuing_room)
        + " crime=" + crime);

    {
        std::lock_guard<std::mutex> lock(threats_lock_);
        auto& rec          = threats_[target_id];
        rec.target_id      = target_id;
        rec.rooms_flagged |= static_cast<uint8_t>(1u << issuing_room);
        rec.gl_copies++;       // warrant counts toward threshold
        rec.last_seen_ms   = now_ms;
    }
}

// ── GL THRESHOLD ─────────────────────────────────────────
// Called while threats_lock_ is HELD — do not lock again

bool ApexPredator::gl_threshold_met(uint32_t target_id) const {
    auto it = threats_.find(target_id);
    if (it == threats_.end()) return false;
    return it->second.gl_copies >= APEX_GL_THRESHOLD;
}

// ── REACT ─────────────────────────────────────────────────
// 3 GL copies confirmed — Apex moves.
// Called OUTSIDE threats_lock_

void ApexPredator::react(uint32_t target_id, int64_t now_ms) {
    if (!has_fuel("REACT")) return;

    log("APEX REACTING — target="
        + std::to_string(target_id), "CRITICAL");

    // Use public API — broadcast() is private in UnixRelay
    relay_.warrant(
        "APEX_HOSTILE:target=" + std::to_string(target_id)
    );

    hunt(target_id, now_ms);
}

// ── HUNT ──────────────────────────────────────────────────
// Apex moves into every room that flagged this target.
// Sets hunted=true so this target is only hunted once.

void ApexPredator::hunt(uint32_t target_id, int64_t now_ms) {
    if (!has_fuel("HUNT")) return;

    uint8_t rooms = 0;
    {
        std::lock_guard<std::mutex> lock(threats_lock_);
        auto it = threats_.find(target_id);
        if (it == threats_.end()) return;
        if (it->second.hunted) return;    // already handled
        it->second.hunted = true;
        rooms = it->second.rooms_flagged;
    } // ← release before command_room() which calls relay_

    log("APEX HUNT — target="    + std::to_string(target_id)
        + " rooms_mask=" + std::to_string(rooms), "CRITICAL");

    for (uint8_t r = 0; r < APEX_ROOM_COUNT; r++) {
        if (rooms & (1u << r))
            command_room(r, target_id, "NEUTRALIZE", now_ms);
    }
}

// ── COMMAND ROOM ──────────────────────────────────────────
// Apex reaches INTO a specific room via relay.
// Uses warrant() — the public broadcast API.

void ApexPredator::command_room(
    uint8_t            room_id,
    uint32_t           target_id,
    const std::string& action,
    int64_t            now_ms
) {
    log("COMMANDING Room " + std::to_string(room_id)
        + " target=" + std::to_string(target_id)
        + " action=" + action, "CRITICAL");

    relay_.warrant(
        "APEX_CMD:room="   + std::to_string(room_id)
        + ":target="       + std::to_string(target_id)
        + ":action="       + action
        + ":authority=R0_APEX"
    );
}

// ── MESH SWEEP ────────────────────────────────────────────
// Broadcasts to ALL rooms — find this target anywhere.

void ApexPredator::mesh_sweep(uint32_t target_id, int64_t now_ms) {
    if (!has_fuel("MESH_SWEEP")) return;

    log("MESH SWEEP — target=" + std::to_string(target_id), "WARN");

    relay_.warrant(
        "APEX_SWEEP:target=" + std::to_string(target_id)
        + ":authority=R0_APEX"
    );
}

// ── LOGGER ────────────────────────────────────────────────

void ApexPredator::log(
    const std::string& msg,
    const std::string& level
) {
    auto now = std::chrono::duration_cast<
        std::chrono::milliseconds>(
        std::chrono::system_clock::now().time_since_epoch()
    ).count();

    std::cout
        << "[R0:APEX][" << now << "]["
        << level << "] " << msg << "\n";
}

} // namespace mesh
