#pragma once

#include <cstdint>
#include <cstddef>
#include <array>
#include "token.hpp"
#include "fuel_flow.hpp"
#include "gate_stats.hpp"
#include "predator_gate.hpp"
#include "ram_wiper.hpp"
#include <mutex>
#include "../core/mesh_constants.h"

// ═══════════════════════════════════════════════════════
// SOVEREIGN PEU — SCRAMBLE BOOT
// Mesh rotation engine — bunker level security
// Unix socket delivery — /var/run/sovereign/
// Normal mode  → halt on hostile MDM
// War mode     → force recover + loop forever
// AiZQuaD — Undisputed_True 2025
// ═══════════════════════════════════════════════════════

namespace mesh {

// ── BOOT MODE ────────────────────────────────────────
enum class BootMode : uint8_t {
    NORMAL = 0,
    WAR    = 1
};

// ── MESH STATE ───────────────────────────────────────
enum class MeshState : uint8_t {
    OFFLINE   = 0,
    BOOTING   = 1,
    ONLINE    = 2,
    ROTATING  = 3,
    WAR       = 4,
    HALTED    = 5
};

// ── ROOM BOOT RECORD ─────────────────────────────────
struct RoomBootRecord {
    uint8_t  room_id;
    uint16_t port;
    char     sock_path[64];
    uint8_t  boot_key[32];
    bool     online;
    bool     validated;
    int64_t  last_boot_ms;
};

// ── SCRAMBLE BOOT ENGINE ─────────────────────────────
class ScrambleBoot {
public:
    static constexpr uint8_t ROOM_COUNT = 6;

    ScrambleBoot(BootMode      mode,
                 TokenEngine*  token_engine,
                 FuelFlow*     fuel_flow,
                 GateStats*    gate_stats,
                 PredatorGate* predator);

    ~ScrambleBoot();

    // ── LIFECYCLE ────────────────────────────────────
    bool init(int64_t now_ms);
    bool rotate(int64_t now_ms);
    void halt();

    // ── MDM DETECTION ────────────────────────────────
    bool detect_hostile_mdm();
    void force_recover(uint8_t room_id, int64_t now_ms);

    // ── STATE ────────────────────────────────────────
    MeshState get_state()   const { return state_; }
    BootMode  get_mode()    const { return mode_;  }
    bool      is_online()   const { return state_ == MeshState::ONLINE;  }
    bool      is_war_mode() const { return mode_  == BootMode::WAR;      }

    void print_status() const;
    void reinject_token_engine(TokenEngine* te) { std::lock_guard<std::mutex> lock(token_mutex_); token_engine_ = te; }
    void set_war_mode() { mode_ = BootMode::WAR; }

private:
    // ── SOCKET MANAGEMENT ────────────────────────────
    bool create_socket_dir();
    bool create_room_socket(uint8_t room_id);
    void destroy_room_socket(uint8_t room_id);
    void destroy_all_sockets();
    bool check_socket_permissions(uint8_t room_id);

    // ── KEY MANAGEMENT ───────────────────────────────
    void generate_boot_key(uint8_t room_id);
    bool deliver_boot_key(uint8_t room_id);
    void wipe_boot_keys();

    // ── ROOM MANAGEMENT ──────────────────────────────
    bool boot_room(uint8_t room_id, int64_t now_ms);
    bool validate_room(uint8_t room_id, int64_t now_ms);
    void scramble_boot_order(std::array<uint8_t, ROOM_COUNT>& order);
    void restore_room_records();

    // ── ENCRYPTED ENV ────────────────────────────────
    bool write_encrypted_env(uint8_t room_id);
    void wipe_encrypted_env(uint8_t room_id);

    BootMode      mode_;
    MeshState     state_;

    TokenEngine*  token_engine_;
    FuelFlow*     fuel_flow_;
    GateStats*    gate_stats_;
    PredatorGate* predator_;

    std::array<RoomBootRecord, ROOM_COUNT> rooms_;

    uint32_t hostile_detections_;
    int64_t  last_detection_ms_;
    std::mutex token_mutex_;
};

} // namespace mesh
