// Order 04 — PEU Reconnection: Room 3 adapter header
// Declares Room3RetributionCore (renamed RoomCore from room3_retribution).
#pragma once

#include <cstdint>
#include <string>

namespace mesh {
    class TokenEngine;
    class FuelFlow;
    class GateStats;
    class PredatorGate;
}

// Renamed types (see room3_adapter.cpp for the #define mapping)
using Room3RetributionCore = class Room3RetributionCore;

// Forward declaration of the renamed class
class Room3RetributionCore {
public:
    Room3RetributionCore(
        uint8_t              room_id,
        const std::string&   room_name,
        mesh::TokenEngine*   token_engine,
        mesh::FuelFlow*      fuel_flow,
        mesh::GateStats*     gate_stats,
        mesh::PredatorGate*  predator_gate,
        bool                 is_room_zero = false
    );
    ~Room3RetributionCore();

    bool ignite(int64_t now_ms);
    void shutdown();
    bool verify_incoming_token(const mesh::FlexToken& tok, int64_t now_ms);
    void relay_to_room_zero(const std::string& event);
    bool respond_to_token_failure(const mesh::FlexToken& tok, int64_t now_ms);
    void mark_unresolved(uint32_t target_id, const std::string& evidence, int64_t now_ms);
    void notify_judge(uint32_t target_id, int64_t now_ms);
    void on_judge_deployed(uint32_t target_id, int64_t now_ms);
    void on_target_resolved(uint32_t target_id, int64_t now_ms);
    void on_judge_probation(int64_t now_ms);
    void on_judge_restored(int64_t now_ms);
    void command_room4(const std::string& directive, int64_t now_ms);
    void command_room5(const std::string& directive, int64_t now_ms);
    bool open_door(const mesh::FlexToken& flex, int64_t now_ms);
    void set_port_state(uint16_t port, uint8_t st);
    void predator_hunt(int64_t now_ms);
    mesh::BuzzResult zap_with_warrant(uint32_t target_id, mesh::BuzzMode mode, const char* reason, int64_t now_ms);
    mesh::BuzzResult zap_zero_tolerance(uint32_t target_id, mesh::IncidentType incident, const char* evidence, int64_t now_ms);
    bool receive_warrant(const mesh::Warrant& w, int64_t now_ms);
    void av_detect(int64_t now_ms);
    void lock_room();
    void drop_hostile(uint32_t target_id, const char* evidence, int64_t now_ms);
    bool target_in_sovereign_space(int peer_fd);
    void avp_out_selfdestruct(uint16_t port);
    bool heartbeat_check();
    void on_room_failed(uint8_t failed_room);
    void hold_shard(const struct Room3RetributionRecoveryShard& s);
    bool contribute_shard(uint8_t fallen_room, struct Room3RetributionRecoveryShard& out);
    mesh::RoomStatus status() const;
    uint8_t id() const;
    const std::string& name() const;
    bool is_running() const;

private:
    // Opaque — actual implementation in room3_adapter.cpp
    void* impl_;
};

// Renamed RecoveryShard (matches room3's struct layout)
struct Room3RetributionRecoveryShard {
    uint8_t  owner_room;
    uint8_t  holder_room;
    uint8_t  shard_index;
    std::array<uint8_t, 32> encrypted_shard;
};

// Renamed PortState (matches room3's enum)
enum class Room3RetributionPortState : uint8_t {
    AVP_OUT = 0,
    AVP_IN  = 1,
    INN     = 2
};
