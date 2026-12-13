#pragma once

#include "room0_soc.hpp"
#include <unordered_map>
#include <vector>
#include <memory>
#include <string>
#include <mutex>
#include <atomic>
#include <thread>
#include <iostream>

struct FederalWarrant {
    uint32_t    warrant_id;
    RoomID      issued_to;
    std::string target_intel;
    ThreatLevel threat_level;
    bool        requires_commander;
    uint64_t    timestamp;
};

struct RoomKey {
    RoomID      room_id;
    std::string key_hash;
    bool        is_active;
    uint64_t    issued_at;
};

class Room0 {
public:
    Room0();
    ~Room0();

    void start();
    void stop();

    bool is_running() const { return running_.load(); }
    bool is_locked()  const { return locked_.load();  }
    bool is_war_mode() const { return war_mode_active_.load(); }

    // Key vault
    bool        issue_key(RoomID room_id, const std::string& key_hash);
    bool        validate_key(RoomID room_id, const std::string& key_hash);
    void        revoke_key(RoomID room_id);
    std::string get_flex_token(RoomID requesting_room);

    // Room status
    void       update_room_status(RoomID room, RoomStatus status);
    RoomStatus get_room_status(RoomID room) const;
    int        count_fallen_rooms() const;

    // War mode
    void activate_war_mode();
    void deactivate_war_mode();

    // Warrants
    FederalWarrant issue_federal_warrant(
        RoomID target_room,
        const std::string& intel,
        ThreatLevel level,
        bool needs_commander = false
    );

    // SOC
    void     soc_receive_intel(const std::string& intel,
                               RoomID from_room,
                               ThreatLevel level);
    Room0SOC& get_soc();

    void lock_room()   { locked_ = true;  }
    void unlock_room() { locked_ = false; }

private:
    std::atomic<bool>                    running_;
    std::atomic<bool>                    locked_;
    std::atomic<bool>                    war_mode_active_;
    std::atomic<uint32_t>                warrant_counter_;

    std::unordered_map<uint8_t, RoomKey>     key_vault_;
    std::unordered_map<uint8_t, RoomStatus>  room_status_board_;
    std::vector<FederalWarrant>              warrant_registry_;
    std::vector<std::string>                 intel_log_;

    std::unique_ptr<Room0SOC>            soc_;

    mutable std::mutex vault_mutex_;
    mutable std::mutex board_mutex_;
    mutable std::mutex intel_mutex_;

    std::thread federal_predator_thread_;

    void init_room_status_board();
    void init_key_vault();
    void check_war_mode_condition();
    void federal_predator_loop();

    static constexpr int WAR_MODE_THRESHOLD = 2;
};
