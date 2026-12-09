#include "war_mode.hpp"
#include <iostream>
#include <chrono>
#include <sstream>

namespace mesh {

WarModeEngine::WarModeEngine(
    uint8_t           room_id,
    UnixRelay&        relay,
    DropCallback      on_drop,
    LastStandCallback on_last_stand
)
    : room_id_(room_id)
    , relay_(relay)
    , on_drop_(on_drop)
    , on_last_stand_(on_last_stand)
    , state_(WarState::PEACE)
{
    log("War Mode Engine online — PEACE");
}

// ── Room fall ─────────────────────────────────────────

void WarModeEngine::report_room_fall(
    uint8_t fallen_room,
    const std::string& reason
) {
    {
        std::lock_guard<std::mutex> lock(fallen_lock_);
        fallen_rooms_.insert(fallen_room);
    }

    log("ROOM " + std::to_string(fallen_room)
        + " FALLEN — " + reason, "CRITICAL");

    // Room 0 or Room 2 fall = immediate war
    if (fallen_room == 0 || fallen_room == 2) {
        enter_war(
            fallen_room == 0
                ? WarTrigger::ROOM_ZERO_FALLEN
                : WarTrigger::JUDGE_FALLEN,
            reason
        );
        return;
    }

    evaluate_state();
}

void WarModeEngine::report_room_restored(uint8_t room) {
    {
        std::lock_guard<std::mutex> lock(fallen_lock_);
        fallen_rooms_.erase(room);
    }

    log("ROOM " + std::to_string(room) + " RESTORED");
    evaluate_state();
}

// ── Evaluate state ────────────────────────────────────

void WarModeEngine::evaluate_state() {
    int fallen = rooms_fallen();

    if (fallen == 0 && state_ != WarState::PEACE) {
        // All rooms back — but war ends via asset_secured()
        // not automatically here
        return;
    }

    if (fallen >= 2 && state_ != WarState::WAR) {
        enter_war(WarTrigger::TWO_ROOMS_FALLEN,
                  std::to_string(fallen) + " rooms fallen");
        return;
    }

    if (fallen == 1 && state_ == WarState::PEACE) {
        // Find which room fell
        std::lock_guard<std::mutex> lock(fallen_lock_);
        uint8_t fallen_room = *fallen_rooms_.begin();
        enter_last_stand(fallen_room);
    }
}

// ── Enter Last Stand ──────────────────────────────────

void WarModeEngine::enter_last_stand(uint8_t fallen_room) {
    state_ = WarState::LAST_STAND;

    log("⚔ LAST STAND — Room 3 responds to Room "
        + std::to_string(fallen_room), "WAR");

    // Notify relay — Room 3 takes command
    relay_.send_to(3, RelayMsgType::LAST_STAND,
                   "fallen:" + std::to_string(fallen_room));

    // Call room's last stand handler
    if (on_last_stand_) {
        on_last_stand_(fallen_room);
    }
}

// ── Enter War ─────────────────────────────────────────

void WarModeEngine::enter_war(
    WarTrigger trigger,
    const std::string& detail
) {
    state_ = WarState::WAR;

    std::string reason;
    switch (trigger) {
        case WarTrigger::ROOM_ZERO_FALLEN:
            reason = "ROOM_ZERO_FALLEN"; break;
        case WarTrigger::JUDGE_FALLEN:
            reason = "JUDGE_FALLEN"; break;
        case WarTrigger::TWO_ROOMS_FALLEN:
            reason = "TWO_ROOMS_FALLEN"; break;
        case WarTrigger::TOKEN_STOLEN:
            reason = "TOKEN_STOLEN"; break;
        case WarTrigger::ACCOUNT_TAKEOVER:
            reason = "ACCOUNT_TAKEOVER"; break;
        case WarTrigger::MDM_ROOT_DETECTED:
            reason = "MDM_ROOT_DETECTED"; break;
    }

    log("🔴 WAR MODE — " + reason + " — " + detail, "WAR");

    // Broadcast war mode to ALL rooms
    relay_.war_mode(reason + "|" + detail);
}

// ── Direct trigger ────────────────────────────────────

void WarModeEngine::trigger_war(
    WarTrigger reason,
    const std::string& detail
) {
    enter_war(reason, detail);
}

// ── Auth gate ─────────────────────────────────────────

bool WarModeEngine::auth_gate(
    const std::string& token,
    const std::string& coin,
    const std::string& source_id
) {
    if (state_ != WarState::WAR) {
        return true; // Normal mode — auth handled by rooms
    }

    // WAR MODE — strict gate
    // Must have BOTH token and coin
    bool token_ok = !token.empty() && token.size() >= 32;
    bool coin_ok  = !coin.empty()  && coin.size()  >= 16;

    if (!token_ok || !coin_ok) {
        log("⚡ WAR GATE DROP — " + source_id
            + " failed auth", "DROP");

        // Drop callback — room handles the actual drop
        if (on_drop_) {
            on_drop_(source_id);
        }

        return false; // DROP
    }

    return true; // Let through
}

// ── Asset secured — war ends ──────────────────────────

void WarModeEngine::asset_secured(const std::string& detail) {
    if (state_ == WarState::PEACE) return;

    state_ = WarState::PEACE;

    {
        std::lock_guard<std::mutex> lock(fallen_lock_);
        fallen_rooms_.clear();
    }

    log("🟢 ASSET SECURED — War over — " + detail, "WAR");

    // Broadcast war stop
    relay_.war_stop(detail);
}

// ── Rooms fallen count ────────────────────────────────

int WarModeEngine::rooms_fallen() const {
    std::lock_guard<std::mutex> lock(
        const_cast<std::mutex&>(fallen_lock_)
    );
    return static_cast<int>(fallen_rooms_.size());
}

// ── Log ───────────────────────────────────────────────

void WarModeEngine::log(
    const std::string& msg,
    const std::string& level
) {
    std::cout << "[WAR][R" << (int)room_id_ << "] ["
              << level << "] " << msg << "\n";
}

} // namespace mesh
