#pragma once

#include <cstdint>
#include <string>
#include <vector>
#include <map>
#include <memory>
#include <atomic>
#include <mutex>
#include <array>

// ── ONLY safe includes in header ─────────────────────
// mesh_types.h is the ONE source of truth for:
//   FlexToken, Warrant, UndisputedCoin, RoomStatus, etc.
// token.hpp and erm.hpp ALSO define FlexToken + Warrant
// inside mesh:: — including them here = redefinition error
// They belong in room_core.cpp ONLY
#include "mesh_types.h"

// ── Forward declarations — no full headers needed ────
namespace mesh {
    class FCFlowCore;
    class EightCV;
    class ERM;
    class Buzzkill;
    class TokenEngine;
    class FuelFlow;
    class GateStats;
    class PredatorGate;
    enum class BuzzResult  : uint8_t;
    enum class BuzzMode    : uint8_t;
    enum class IncidentType: uint8_t;
}
class EnergyBank;
class Stabilizer;

// ── Port states (TuRF) ───────────────────────────────
enum class PortState : uint8_t {
    AVP_OUT = 0,
    AVP_IN  = 1,
    INN     = 2
};

// ── Recovery shard ───────────────────────────────────
struct RecoveryShard {
    uint8_t  owner_room;
    uint8_t  holder_room;
    uint8_t  shard_index;
    std::array<uint8_t, 32> encrypted_shard;
};

// ═══════════════════════════════════════════════════════
// ROOM CORE
// Independent after boot. Owns its own 8CV sector.
// Reports up to Room 0 via relay sockets.
// ═══════════════════════════════════════════════════════
class RoomCore {
public:
    RoomCore(
        uint8_t              room_id,
        const std::string&   room_name,
        mesh::TokenEngine*   token_engine,
        mesh::FuelFlow*      fuel_flow,
        mesh::GateStats*     gate_stats,
        mesh::PredatorGate*  predator_gate,
        bool                 is_room_zero = false
    );
    ~RoomCore();

    // ── IGNITION ─────────────────────────────────────
    bool ignite(int64_t now_ms);
    void shutdown();

    // ── TOKEN ─────────────────────────────────────────
    bool verify_incoming_token(const mesh::FlexToken& tok,
                               int64_t now_ms);
    void relay_to_room_zero(const std::string& event);

    // ── TuRF DOOR ────────────────────────────────────
    bool open_door(const mesh::FlexToken& flex,
                   int64_t now_ms);
    void set_port_state(uint16_t port, PortState st);

    // ── PREDATOR ─────────────────────────────────────
    void predator_hunt(int64_t now_ms);

    // ── ZAP ──────────────────────────────────────────
    mesh::BuzzResult zap_with_warrant(
        uint32_t       target_id,
        mesh::BuzzMode mode,
        const char*    reason,
        int64_t        now_ms
    );
    mesh::BuzzResult zap_zero_tolerance(
        uint32_t            target_id,
        mesh::IncidentType  incident,
        const char*         evidence,
        int64_t             now_ms
    );

    // ── WARRANT ──────────────────────────────────────
    bool receive_warrant(const mesh::Warrant& w,
                         int64_t now_ms);

    // ── IMMUNE ───────────────────────────────────────
    void av_detect(int64_t now_ms);
    void lock_room();
    void drop_hostile(uint32_t target_id,
                      const char* evidence,
                      int64_t now_ms);

    // ── SELF-DESTRUCT ─────────────────────────────────
    bool target_in_sovereign_space(int peer_fd);
    void avp_out_selfdestruct(uint16_t port);

    // ── HEARTBEAT ────────────────────────────────────
    bool heartbeat_check();
    void on_room_failed(uint8_t failed_room);

    // ── RECOVERY SHARDS ──────────────────────────────
    void hold_shard(const RecoveryShard& s);
    bool contribute_shard(uint8_t fallen_room,
                          RecoveryShard& out);

    // ── STATUS ───────────────────────────────────────
    mesh::RoomStatus   status()     const;
    uint8_t            id()         const { return room_id_;   }
    const std::string& name()       const { return room_name_; }
    bool               is_running() const { return running_;   }

private:
protected:
    void log(const std::string& msg,
             const std::string& level = "INFO");

    uint8_t     room_id_;
    std::string room_name_;
    bool        is_room_zero_;

    // mesh-level shared resources (fuel + auth only)
    mesh::TokenEngine*  token_engine_;
    mesh::FuelFlow*     fuel_flow_;
    mesh::GateStats*    gate_stats_;
    mesh::PredatorGate* predator_gate_;

    // own 8CV sector — fully independent
    std::unique_ptr<EnergyBank>       bank_;
    std::unique_ptr<Stabilizer>       stabilizer_;
    std::unique_ptr<mesh::FCFlowCore> flow_;
    std::unique_ptr<mesh::EightCV>    engine_;
    std::unique_ptr<mesh::ERM>        erm_;
    std::unique_ptr<mesh::Buzzkill>   buzzkill_;

    std::map<uint16_t, PortState> port_states_;
    std::vector<RecoveryShard>    held_shards_;

    std::atomic<mesh::RoomStatus> status_;
    std::atomic<bool>             running_;
    std::atomic<bool>             war_mode_;
    std::atomic<uint64_t>         heartbeat_count_;
    std::mutex                    core_lock_;
};
