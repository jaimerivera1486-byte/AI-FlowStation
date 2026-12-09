#pragma once

#include "unix_relay.hpp"
#include <atomic>
#include <mutex>
#include <set>
#include <functional>
#include <string>
#include <cstdint>

// ═══════════════════════════════════════════════════════
// WAR MODE ENGINE
//
// TRIGGERS:
//   ├─ Room 0 falls → WAR IMMEDIATE
//   ├─ Room 2 falls → WAR IMMEDIATE
//   ├─ Any 2 rooms fall → WAR IMMEDIATE
//   └─ 1 room falls → LAST STAND (Room 1 leads)
//
// WAR MODE STATE:
//   ├─ No warrant required
//   ├─ No green light required
//   ├─ Room 4 stops painting — starts dropping
//   ├─ ALL rooms trigger happy
//   └─ Anything failing auth = DROPPED
//
// WAR ENDS:
//   └─ Asset secured — automatic
//        └─ Rooms 3+5 recertify token
//             └─ Room 0 issues new token
//                  └─ Room 1 comes back
//                       └─ War stops — broadcast WAR_STOP
// ═══════════════════════════════════════════════════════

namespace mesh {

enum class WarTrigger : uint8_t {
    ROOM_ZERO_FALLEN  = 0x01,
    JUDGE_FALLEN      = 0x02,
    TWO_ROOMS_FALLEN  = 0x03,
    TOKEN_STOLEN      = 0x04,
    ACCOUNT_TAKEOVER  = 0x05,
    MDM_ROOT_DETECTED = 0x06,
};

enum class WarState : uint8_t {
    PEACE      = 0,
    LAST_STAND = 1,   // 1 room down — Room 3 responds
    WAR        = 2,   // full war — all trigger happy
};

// What rooms do when in war mode
using DropCallback    = std::function<void(const std::string&)>;
using LastStandCallback = std::function<void(uint8_t fallen_room)>;

class WarModeEngine {
public:
    WarModeEngine(
        uint8_t      room_id,
        UnixRelay&   relay,
        DropCallback on_drop,
        LastStandCallback on_last_stand
    );

    // ── Room fall reporting ──
    void report_room_fall(uint8_t fallen_room,
                          const std::string& reason);
    void report_room_restored(uint8_t room);

    // ── Direct war triggers ──
    void trigger_war(WarTrigger reason,
                     const std::string& detail);

    // ── Auth gate — call on EVERY incoming packet ──
    // Returns true = let through, false = DROP
    bool auth_gate(const std::string& token,
                   const std::string& coin,
                   const std::string& source_id);

    // ── War end — asset secured ──
    void asset_secured(const std::string& detail);

    // ── State queries ──
    bool     in_war()        const { return state_ == WarState::WAR; }
    bool     in_last_stand() const { return state_ == WarState::LAST_STAND; }
    WarState state()         const { return state_.load(); }
    int      rooms_fallen()  const;

private:
    uint8_t       room_id_;
    UnixRelay&    relay_;
    DropCallback  on_drop_;
    LastStandCallback on_last_stand_;

    std::atomic<WarState> state_;
    std::set<uint8_t>     fallen_rooms_;
    std::mutex            fallen_lock_;

    void evaluate_state();
    void enter_war(WarTrigger trigger, const std::string& detail);
    void enter_last_stand(uint8_t fallen_room);

    void log(const std::string& msg,
             const std::string& level = "INFO");
};

} // namespace mesh
