#pragma once

#include <string>
#include <vector>
#include <mutex>
#include <functional>
#include <unordered_map>
#include <atomic>
#include <cstdint>
#include <iostream>
#include <iomanip>

enum class RoomStatus : uint8_t {
    SECURE      = 0x00,
    ELEVATED    = 0x01,
    COMPROMISED = 0x02,
    FALLEN      = 0x03,
    WAR_MODE    = 0x04,
};

enum class ThreatLevel : uint8_t {
    NONE     = 0,
    LOW      = 1,
    ELEVATED = 2,
    HIGH     = 3,
    CRITICAL = 4,
};

enum class RoomID : uint8_t {
    ROOM_0 = 0,
    ROOM_1 = 1,
    ROOM_2 = 2,
    ROOM_3 = 3,
    ROOM_4 = 4,
    ROOM_5 = 5,
};

struct SocIntel {
    uint32_t    id;
    RoomID      from_room;
    ThreatLevel level;
    std::string message;
    uint64_t    timestamp;
    bool        acknowledged;
};

struct RoomPanel {
    RoomID      room_id;
    std::string codename;
    RoomStatus  status;
    int         zap_bank;
    int         threat_count;
    std::string last_intel;
    uint64_t    last_update;
};

class Room0SOC {
public:
    Room0SOC();
    ~Room0SOC() = default;

    void receive_intel(const SocIntel& intel);
    void update_room_panel(const RoomPanel& panel);

    std::vector<RoomPanel> get_dashboard()       const;
    std::vector<SocIntel>  get_intel_log()       const;
    std::vector<SocIntel>  get_unacknowledged()  const;

    void acknowledge_intel(uint32_t intel_id);

    using AlertCallback = std::function<void(const SocIntel&)>;
    void set_alert_callback(AlertCallback cb);

    void print_dashboard() const;

    int total_intel_count() const;
    int critical_count()    const;

private:
    std::vector<SocIntel>                  intel_log_;
    std::unordered_map<uint8_t, RoomPanel> room_panels_;
    std::atomic<uint32_t>                  intel_counter_;
    mutable std::mutex                     soc_mutex_;
    AlertCallback                          alert_cb_;

    void init_room_panels();
};
