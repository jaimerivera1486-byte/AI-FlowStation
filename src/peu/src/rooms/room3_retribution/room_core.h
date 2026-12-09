#pragma once

#include <cstdint>
#include <string>
#include <vector>
#include <map>
#include <deque>
#include <memory>
#include <atomic>
#include <mutex>
#include <array>

// ── ONLY safe includes in header ─────────────────────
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
// INN     = immovable sovereign anchor
// AVP_OUT = outbound — self-destruct capable
// AVP_IN  = inbound relay — never leaves core
enum class PortState : uint8_t {
    AVP_OUT = 0,
    AVP_IN  = 1,
    INN     = 2
};

// ── Room 3 operational mode ───────────────────────────
// State machine:
//   STANDBY     → loaded, passive relay
//   ACTIVE      → token fail detected, responding
//   WAR         → unresolved target, Judge notified
//   COMMANDING  → Judge on probation, Room 3 commands
//                 Rooms 4+5 assist under Room 3 authority
enum class RetributionMode : uint8_t {
    STANDBY    = 0,
    ACTIVE     = 1,
    WAR        = 2,
    COMMANDING = 3
};

// ── Unresolved target record ──────────────────────────
// Created when Room 3 cannot resolve a hostile alone
// Relayed to Judge (Room 2) for warrant issuance
// Escalated to Rooms 4+5 via Judge warrant
struct UnresolvedTarget {
    uint32_t    target_id;
    std::string evidence;
    int64_t     first_seen_ms;
    int64_t     last_attempt_ms;
    uint8_t     attempt_count;
    bool        judge_notified;
    bool        rooms_4_5_deployed;
};

// ── Retribution action record ─────────────────────────
// Audit trail for every action Room 3 takes
struct RetributionRecord {
    uint32_t    target_id;
    std::string action;       // "ZAP", "LOCK", "RELAY_JUDGE", "COMMAND"
    std::string result;
    int64_t     timestamp_ms;
    uint8_t     mode_at_time; // RetributionMode cast to uint8_t
};

// ── Retribution metrics ───────────────────────────────
struct RetributionMetrics {
    std::atomic<uint64_t> tokens_failed       {0};
    std::atomic<uint64_t> resolved_solo       {0}; // Room 3 resolved alone
    std::atomic<uint64_t> escalated_to_judge  {0}; // Sent to Room 2
    std::atomic<uint64_t> judge_deployments   {0}; // R4+R5 deployed
    std::atomic<uint64_t> commands_issued     {0}; // While commanding
    std::atomic<uint64_t> zaps_executed       {0};
    std::atomic<uint64_t> hostiles_dropped    {0};
    std::atomic<int64_t>  last_action_ms      {0};
};

// ── Recovery shard ────────────────────────────────────
struct RecoveryShard {
    uint8_t  owner_room;
    uint8_t  holder_room;
    uint8_t  shard_index;
    std::array<uint8_t, 32> encrypted_shard;
};

// ═══════════════════════════════════════════════════════
// ROOM 3 — RETRIBUTION CORE
//
// First responder on token failure.
// Resolves alone if possible.
// Escalates to Judge (Room 2) if not.
// Takes command if Judge underperforms.
//
// Command chain when Judge on probation:
//   Room 3 → issues directives to Rooms 4 + 5
//   Room 4 (AIZone) → threat location / radar
//   Room 5 (SIT)    → special ops / tactical
//   Judge restored  → authority returned to Room 2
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

    // ── IGNITION ──────────────────────────────────────
    bool ignite(int64_t now_ms);
    void shutdown();

    // ── TOKEN — first responder entry point ───────────
    // Called on EVERY token failure in the mesh
    // Room 3 is the first to respond
    bool verify_incoming_token(const mesh::FlexToken& tok,
                               int64_t now_ms);
    void relay_to_room_zero(const std::string& event);

    // ── FIRST RESPONDER ───────────────────────────────
    // Core doctrine: token fails → Room 3 responds
    // Returns true  = resolved (secured)
    // Returns false = unresolved (Judge notified)
    bool respond_to_token_failure(const mesh::FlexToken& tok,
                                  int64_t now_ms);

    // ── UNRESOLVED TARGET PIPELINE ────────────────────
    // Track targets Room 3 cannot resolve alone
    void mark_unresolved(uint32_t target_id,
                         const std::string& evidence,
                         int64_t now_ms);

    // Notify Judge (Room 2) — request warrant for R4+R5
    void notify_judge(uint32_t target_id,
                      int64_t now_ms);

    // Called by Room 0 when Judge deploys R4+R5
    void on_judge_deployed(uint32_t target_id,
                           int64_t now_ms);

    // Called by Room 0 when target is resolved by R4/R5
    void on_target_resolved(uint32_t target_id,
                            int64_t now_ms);

    // ── JUDGE STATUS HANDLING ─────────────────────────
    // Called by Room 0 when Judge goes on probation
    // Room 3 assumes command of Rooms 4 + 5
    void on_judge_probation(int64_t now_ms);

    // Called by Room 0 when Judge is restored
    // Room 3 returns authority to Judge
    void on_judge_restored(int64_t now_ms);

    // Issue directive to Room 4 (radar/location)
    // Only valid when in COMMANDING mode
    void command_room4(const std::string& directive,
                       int64_t now_ms);

    // Issue directive to Room 5 (special ops)
    // Only valid when in COMMANDING mode
    void command_room5(const std::string& directive,
                       int64_t now_ms);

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
    mesh::RoomStatus    status()     const;
    RetributionMode     mode()       const { return mode_.load();    }
    uint8_t             id()         const { return room_id_;        }
    const std::string&  name()       const { return room_name_;      }
    bool                is_running() const { return running_;        }
    bool                is_commanding() const {
        return mode_.load() == RetributionMode::COMMANDING;
    }
    const RetributionMetrics& metrics() const { return metrics_; }

private:
    void log(const std::string& msg,
             const std::string& level = "INFO");

    // Internal mode transition
    void set_mode(RetributionMode m, int64_t now_ms);

    // Record action in audit trail
    void record_action(uint32_t target_id,
                       const std::string& action,
                       const std::string& result,
                       int64_t now_ms);

    uint8_t     room_id_;
    std::string room_name_;
    bool        is_room_zero_;

    // mesh-level shared resources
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

    std::map<uint16_t, PortState>  port_states_;
    std::vector<RecoveryShard>     held_shards_;

    // ── Retribution state ─────────────────────────────
    std::atomic<RetributionMode>  mode_;
    std::atomic<mesh::RoomStatus> status_;
    std::atomic<bool>             running_;
    std::atomic<bool>             war_mode_;
    std::atomic<uint64_t>         heartbeat_count_;
    std::mutex                    core_lock_;

    // ── Unresolved target tracking ────────────────────
    std::map<uint32_t, UnresolvedTarget> unresolved_;
    std::mutex                           unresolved_lock_;

    // ── Audit trail ───────────────────────────────────
    static constexpr size_t      AUDIT_MAX = 500;
    std::deque<RetributionRecord> audit_trail_;
    std::mutex                    audit_lock_;

    // ── Metrics ───────────────────────────────────────
    RetributionMetrics metrics_;
};
