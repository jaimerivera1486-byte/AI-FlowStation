#include "room0.hpp"
#include <chrono>
#include <sstream>
#include <iomanip>

static uint64_t now_ms() {
    return std::chrono::duration_cast<std::chrono::milliseconds>(
        std::chrono::steady_clock::now().time_since_epoch()
    ).count();
}

Room0::Room0()
    : running_(false)
    , locked_(false)
    , war_mode_active_(false)
    , warrant_counter_(0)
    , soc_(std::make_unique<Room0SOC>())
{
    init_key_vault();
    init_room_status_board();
    std::cout << "[ROOM0] The Nation — online\n";
}

Room0::~Room0() { stop(); }

void Room0::start() {
    running_ = true;
    federal_predator_thread_ = std::thread(
        &Room0::federal_predator_loop, this
    );
    std::cout << "[ROOM0] Started\n";
}

void Room0::stop() {
    if (!running_) return;
    running_ = false;
    if (federal_predator_thread_.joinable())
        federal_predator_thread_.join();
    std::cout << "[ROOM0] Stopped\n";
}

// ── Key vault ─────────────────────────────────────────────

void Room0::init_key_vault() {}

bool Room0::issue_key(RoomID room_id,
                      const std::string& key_hash) {
    std::lock_guard<std::mutex> lock(vault_mutex_);
    RoomKey k;
    k.room_id   = room_id;
    k.key_hash  = key_hash;
    k.is_active = true;
    k.issued_at = now_ms();
    key_vault_[static_cast<uint8_t>(room_id)] = k;
    std::cout << "[ROOM0] Key issued to Room "
              << (int)room_id << "\n";
    return true;
}

bool Room0::validate_key(RoomID room_id,
                         const std::string& key_hash) {
    std::lock_guard<std::mutex> lock(vault_mutex_);
    auto it = key_vault_.find(static_cast<uint8_t>(room_id));
    if (it == key_vault_.end()) return false;
    return it->second.is_active &&
           it->second.key_hash == key_hash;
}

void Room0::revoke_key(RoomID room_id) {
    std::lock_guard<std::mutex> lock(vault_mutex_);
    auto it = key_vault_.find(static_cast<uint8_t>(room_id));
    if (it != key_vault_.end()) {
        it->second.is_active = false;
        std::cout << "[ROOM0] Key revoked for Room "
                  << (int)room_id << "\n";
    }
}

std::string Room0::get_flex_token(RoomID requesting_room) {
    std::lock_guard<std::mutex> lock(vault_mutex_);
    std::ostringstream oss;
    oss << "flex_"
        << (int)requesting_room
        << "_"
        << std::hex << now_ms();
    return oss.str();
}

// ── Room status ───────────────────────────────────────────

void Room0::init_room_status_board() {
    for (int i = 0; i <= 5; ++i) {
        room_status_board_[i] = RoomStatus::SECURE;
    }
}

void Room0::update_room_status(RoomID room,
                               RoomStatus status) {
    {
        std::lock_guard<std::mutex> lock(board_mutex_);
        room_status_board_[static_cast<uint8_t>(room)] = status;
    }
    std::cout << "[ROOM0] Room " << (int)room
              << " status → " << (int)status << "\n";
    check_war_mode_condition();
}

RoomStatus Room0::get_room_status(RoomID room) const {
    std::lock_guard<std::mutex> lock(board_mutex_);
    auto it = room_status_board_.find(
        static_cast<uint8_t>(room)
    );
    if (it == room_status_board_.end())
        return RoomStatus::SECURE;
    return it->second;
}

int Room0::count_fallen_rooms() const {
    std::lock_guard<std::mutex> lock(board_mutex_);
    int n = 0;
    for (auto& [k,v] : room_status_board_) {
        if (v == RoomStatus::FALLEN) ++n;
    }
    return n;
}

// ── War mode ──────────────────────────────────────────────

void Room0::check_war_mode_condition() {
    int fallen = count_fallen_rooms();
    if (fallen >= WAR_MODE_THRESHOLD && !war_mode_active_) {
        activate_war_mode();
    } else if (fallen < WAR_MODE_THRESHOLD && war_mode_active_) {
        deactivate_war_mode();
    }
}

void Room0::activate_war_mode() {
    war_mode_active_ = true;
    std::cout << "[ROOM0] *** WAR MODE ACTIVATED ***\n";
}

void Room0::deactivate_war_mode() {
    war_mode_active_ = false;
    std::cout << "[ROOM0] *** WAR MODE DEACTIVATED ***\n";
}

// ── Warrants ──────────────────────────────────────────────

FederalWarrant Room0::issue_federal_warrant(
    RoomID target_room,
    const std::string& intel,
    ThreatLevel level,
    bool needs_commander
) {
    FederalWarrant w;
    w.warrant_id         = ++warrant_counter_;
    w.issued_to          = target_room;
    w.target_intel       = intel;
    w.threat_level       = level;
    w.requires_commander = needs_commander;
    w.timestamp          = now_ms();

    std::lock_guard<std::mutex> lock(intel_mutex_);
    warrant_registry_.push_back(w);

    std::cout << "[ROOM0] Federal warrant #"
              << w.warrant_id
              << " issued to Room " << (int)target_room
              << " [level=" << (int)level << "]\n";
    return w;
}

// ── SOC ───────────────────────────────────────────────────

void Room0::soc_receive_intel(const std::string& message,
                              RoomID from_room,
                              ThreatLevel level) {
    SocIntel intel;
    intel.id           = 0;
    intel.from_room    = from_room;
    intel.level        = level;
    intel.message      = message;
    intel.timestamp    = now_ms();
    intel.acknowledged = false;
    soc_->receive_intel(intel);
}

Room0SOC& Room0::get_soc() { return *soc_; }

// ── Federal predator loop ─────────────────────────────────

void Room0::federal_predator_loop() {
    while (running_) {
        std::this_thread::sleep_for(
            std::chrono::milliseconds(500)
        );
    }
}
