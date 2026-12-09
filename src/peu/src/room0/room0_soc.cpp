#include "room0_soc.hpp"
#include <chrono>
#include <algorithm>

static uint64_t now_ms() {
    return std::chrono::duration_cast<std::chrono::milliseconds>(
        std::chrono::steady_clock::now().time_since_epoch()
    ).count();
}

Room0SOC::Room0SOC() : intel_counter_(0) {
    init_room_panels();
}

void Room0SOC::init_room_panels() {
    std::vector<std::pair<RoomID,std::string>> rooms = {
        { RoomID::ROOM_0, "The Nation"   },
        { RoomID::ROOM_1, "The Grid"     },
        { RoomID::ROOM_2, "The Court"    },
        { RoomID::ROOM_3, "The Arsenal"  },
        { RoomID::ROOM_4, "The Field"    },
        { RoomID::ROOM_5, "The Vault"    },
    };
    for (auto& [id, name] : rooms) {
        RoomPanel p;
        p.room_id      = id;
        p.codename     = name;
        p.status       = RoomStatus::SECURE;
        p.zap_bank     = 100;
        p.threat_count = 0;
        p.last_intel   = "none";
        p.last_update  = now_ms();
        room_panels_[static_cast<uint8_t>(id)] = p;
    }
}

void Room0SOC::receive_intel(const SocIntel& intel) {
    std::lock_guard<std::mutex> lock(soc_mutex_);
    intel_log_.push_back(intel);
    if (alert_cb_ &&
        intel.level >= ThreatLevel::HIGH) {
        alert_cb_(intel);
    }
}

void Room0SOC::update_room_panel(const RoomPanel& panel) {
    std::lock_guard<std::mutex> lock(soc_mutex_);
    room_panels_[static_cast<uint8_t>(panel.room_id)] = panel;
}

std::vector<RoomPanel> Room0SOC::get_dashboard() const {
    std::lock_guard<std::mutex> lock(soc_mutex_);
    std::vector<RoomPanel> out;
    for (auto& [k,v] : room_panels_) out.push_back(v);
    return out;
}

std::vector<SocIntel> Room0SOC::get_intel_log() const {
    std::lock_guard<std::mutex> lock(soc_mutex_);
    return intel_log_;
}

std::vector<SocIntel> Room0SOC::get_unacknowledged() const {
    std::lock_guard<std::mutex> lock(soc_mutex_);
    std::vector<SocIntel> out;
    for (auto& i : intel_log_) {
        if (!i.acknowledged) out.push_back(i);
    }
    return out;
}

void Room0SOC::acknowledge_intel(uint32_t intel_id) {
    std::lock_guard<std::mutex> lock(soc_mutex_);
    for (auto& i : intel_log_) {
        if (i.id == intel_id) { i.acknowledged = true; break; }
    }
}

void Room0SOC::set_alert_callback(AlertCallback cb) {
    std::lock_guard<std::mutex> lock(soc_mutex_);
    alert_cb_ = cb;
}

void Room0SOC::print_dashboard() const {
    std::lock_guard<std::mutex> lock(soc_mutex_);
    std::cout << "\n╔══════════════════════════════════════╗\n";
    std::cout <<   "║       ROOM 0 — SOC DASHBOARD         ║\n";
    std::cout <<   "╚══════════════════════════════════════╝\n";
    for (auto& [k,p] : room_panels_) {
        std::cout << "  Room " << (int)k
                  << " [" << p.codename << "] "
                  << " Status=" << (int)p.status
                  << " Threats=" << p.threat_count
                  << " Last: " << p.last_intel << "\n";
    }
    std::cout << "  Intel log entries: "
              << intel_log_.size() << "\n\n";
}

int Room0SOC::total_intel_count() const {
    std::lock_guard<std::mutex> lock(soc_mutex_);
    return static_cast<int>(intel_log_.size());
}

int Room0SOC::critical_count() const {
    std::lock_guard<std::mutex> lock(soc_mutex_);
    int n = 0;
    for (auto& i : intel_log_) {
        if (i.level == ThreatLevel::CRITICAL) ++n;
    }
    return n;
}
