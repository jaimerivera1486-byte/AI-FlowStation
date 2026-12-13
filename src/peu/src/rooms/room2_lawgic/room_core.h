#pragma once

#include <cstdint>
#include <string>
#include <vector>
#include <map>
#include <memory>
#include <atomic>
#include <mutex>
#include <array>
#include <deque>
#include <functional>

#include "mesh_types.h"

// ── Forward declarations ──────────────────────────────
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

// ═══════════════════════════════════════════════════════
// TuRF PORT STATES
// INN     = immovable anchor — cannot be changed
// AVP_OUT = outward facing — self-destruct capable
// AVP_IN  = internal relay — never leaves, protects core
// ═══════════════════════════════════════════════════════
enum class PortState : uint8_t {
    AVP_OUT = 0,
    AVP_IN  = 1,
    INN     = 2   // immovable — set_port_state() will reject changes
};

// ═══════════════════════════════════════════════════════
// JUDGE STATUS — 4 operational states
// ═══════════════════════════════════════════════════════
enum class JudgeStatus : uint8_t {
    ACTIVE    = 0,  // Normal ops — full authority
    PROBATION = 1,  // Degraded — limited authority
    WAR_MODE  = 2,  // High threat — aggressive posture
    SUSPENDED = 3   // No coin — authority revoked
};

// ═══════════════════════════════════════════════════════
// WARRANT LEVELS — Escalation doctrine (Marine Discipline)
// L1 OBSERVE    — Log and watch
// L2 CHALLENGE  — Rate limit triggered
// L3 ENGAGE     — Active threat response
// L4 GREEN_LIGHT— Room 3 first responder
// L5 WARRANT    — Room 5 + R1 block + full mesh broadcast
// ═══════════════════════════════════════════════════════
enum class WarrantLevel : uint8_t {
    OBSERVE    = 1,
    CHALLENGE  = 2,
    ENGAGE     = 3,
    GREEN_LIGHT= 4,
    WARRANT    = 5
};

// ═══════════════════════════════════════════════════════
// THREAT POINT VALUES — Justice scoring table
// ═══════════════════════════════════════════════════════
struct ThreatPoints {
    static constexpr int RAT_SIGNATURE      = 15;
    static constexpr int INVALID_KEY        = 10;
    static constexpr int MISSING_COIN       =  8;
    static constexpr int EXPIRED_COIN       =  8;
    static constexpr int REPEATED_CONN      =  3;
    static constexpr int UNAUTHORIZED_BURN  = 20;
    static constexpr int MALFORMED_PACKET   =  5;
    static constexpr int SILENT_PROBE       =  4;
    static constexpr int DNA_MISMATCH       = 12;
    static constexpr int THREE_FA_SEALED    = -5;  // reward
    static constexpr int ROOM_FALL          = 25;
    static constexpr int ROOM_RESTORED      =-10;  // reward
    static constexpr int DECAY_EVENT        = -1;
    static constexpr int RAT_TRAPPED        = 10;
    static constexpr int RAT_ESCALATION     = 15;
    static constexpr int INCOMPLETE_3FA     =  5;
    static constexpr int FOREIGN_UID        = 25;  // outside sovereign space
};

// ═══════════════════════════════════════════════════════
// ESCALATION THRESHOLDS
// ═══════════════════════════════════════════════════════
struct EscalationThresholds {
    static constexpr int OBSERVE     =  0;
    static constexpr int CHALLENGE   = 10;
    static constexpr int ENGAGE      = 20;
    static constexpr int GREEN_LIGHT = 40;
    static constexpr int WARRANT     = 50;
};

// ═══════════════════════════════════════════════════════
// VERDICT RECORD — Art.16 permanent legal record
// ═══════════════════════════════════════════════════════
struct VerdictRecord {
    uint32_t    number;
    std::string target;
    std::string reason;
    std::string source;
    WarrantLevel level;
    int64_t     issued_at_ms;
    std::string article  = "MEX-CON-ART16";
    std::string ruling   = "SOVEREIGN_ENFORCED";
    std::string unit     = "16_LawGic";
};

// ═══════════════════════════════════════════════════════
// OVERRIDE RECORD — Room 3 emergency override log
// ═══════════════════════════════════════════════════════
struct OverrideRecord {
    uint8_t      override_number;
    std::string  reason;
    int64_t      timestamp_ms;
    JudgeStatus  judge_status_at;
};

// ═══════════════════════════════════════════════════════
// RECOVERY SHARD
// ═══════════════════════════════════════════════════════
struct RecoveryShard {
    uint8_t  owner_room;
    uint8_t  holder_room;
    uint8_t  shard_index;
    std::array<uint8_t, 32> encrypted_shard;
};

// ═══════════════════════════════════════════════════════
// JUSTICE LOG ENTRY — HMAC-signed tamper-evident record
// ═══════════════════════════════════════════════════════
struct JusticeEntry {
    int64_t     timestamp_ms;
    std::string source;
    std::string event;
    std::string peer;
    int         points;
    int         level;
    std::string detail;
    std::string hmac_sig;   // first 16 bytes of HMAC-SHA256
};

// ═══════════════════════════════════════════════════════
// PERFORMANCE METRICS
// ═══════════════════════════════════════════════════════
struct JudgeMetrics {
    std::atomic<uint64_t> rulings_issued      {0};
    std::atomic<uint64_t> warrants_issued     {0};
    std::atomic<uint64_t> green_lights_issued {0};
    std::atomic<uint64_t> verdicts_recorded   {0};
    std::atomic<uint64_t> foreign_uid_blocked {0};
    std::atomic<uint64_t> room_falls_handled  {0};
    std::atomic<uint64_t> overrides_processed {0};
    std::atomic<int64_t>  last_ruling_ms      {0};
};

// ═══════════════════════════════════════════════════════
// LAWGIC — Room 2 Judge Core
// Independent after boot. Owns its own 8CV sector.
// Reports up to Room 0 via relay sockets.
//
// JUDGE AUTHORITY:
//   - Issues RULINGS (not keys — Fuel issues keys)
//   - Warrants + Green Lights
//   - 3FA merge (TOTP + UndisputedCoin + FlexToken)
//   - Threat scoring + escalation doctrine (L1-L5)
//   - Room 3 Override (2 max, emergency only)
//   - Room Fall Protocol (2FA check → swarm R3+R5)
//   - AVP_OUT self-destruct (session only, device untouched)
//   - Art.16 verdict archive (tamper-evident)
// ═══════════════════════════════════════════════════════
class LawGic {
public:
    LawGic(
        uint8_t              room_id,
        const std::string&   room_name,
        mesh::TokenEngine*   token_engine,
        mesh::FuelFlow*      fuel_flow,
        mesh::GateStats*     gate_stats,
        mesh::PredatorGate*  predator_gate,
        bool                 is_room_zero = false
    );
    ~LawGic();

    // ── IGNITION ─────────────────────────────────────
    bool ignite(int64_t now_ms);
    void shutdown();

    // ── TOKEN ────────────────────────────────────────
    bool verify_incoming_token(const mesh::FlexToken& tok,
                               int64_t now_ms);
    void relay_to_room_zero(const std::string& event);

    // ── TuRF DOOR ────────────────────────────────────
    bool open_door(const mesh::FlexToken& flex,
                   int64_t now_ms);

    // INN cannot be changed — immovable anchor
    // AVP_OUT → INN seals the channel (self-destruct path)
    void set_port_state(uint16_t port, PortState st);

    // ── PREDATOR ─────────────────────────────────────

    // ── BUZZKILL ─────────────────────────────────────
    mesh::BuzzResult execute_buzzkill(
        uint32_t           target_id,
        mesh::BuzzMode     mode,
        const char*        reason,
        int64_t            now_ms);

    mesh::BuzzResult execute_buzzkill_zero_tolerance(
        uint32_t            target_id,
        mesh::IncidentType  incident,
        const char*         evidence,
        int64_t             now_ms);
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

    // ── WARRANT (raw mesh warrant) ────────────────────
    bool receive_warrant(const mesh::Warrant& w,
                         int64_t now_ms);

    // ── IMMUNE ───────────────────────────────────────
    void av_detect(int64_t now_ms);
    void lock_room();
    void drop_hostile(uint32_t target_id,
                      const char* evidence,
                      int64_t now_ms);

    // ── SELF-DESTRUCT ─────────────────────────────────
    // Burns socket + session ONLY — device untouched
    // Fires the MOMENT target is outside sovereign space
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
    mesh::RoomStatus   status()       const;
    uint8_t            id()           const { return room_id_;      }
    const std::string& name()         const { return room_name_;    }
    bool               is_running()   const { return running_;      }
    JudgeStatus        judge_status() const { return judge_status_; }
    uint32_t           verdict_count()const { return verdict_count_;}
    int                court_score()  const { return court_score_;  }
    const JudgeMetrics& metrics()     const { return metrics_;      }

    // ── ORDER 03 — CAH Access ──
    // Expose internally-owned ERM and Buzzkill for CAH coordination.
    // LawGic remains sole owner; getters provide access for the CAH
    // coordinator to coordinate enforcement through existing components.
    mesh::ERM*   get_erm()   const { return erm_.get();   }
    mesh::Buzzkill* get_buzzkill() const { return buzzkill_.get(); }

    // ═══════════════════════════════════════════════════
    // LAWGIC JUDGE AUTHORITY — Room 2 Exclusive
    // ═══════════════════════════════════════════════════

    // ── 3FA TOKEN COLLECTION ─────────────────────────
    void receive_totp(const std::string& session_id,
                      bool passed);
    void receive_undisputed_token(
                      const std::string& session_id,
                      const mesh::UndisputedCoinState& token);
    void receive_flex_token(
                      const std::string& session_id,
                      const mesh::FlexToken& token);

    // ── JUDGE RULING ──────────────────────────────────
    // Judge issues RULINGS — Fuel issues keys. Not the same.
    // Ruling chain: Judge → Ruling → Fuel → Fuel issues key to R1
    bool               validate_3fa(const std::string& session_id);
    mesh::JudgeRuling  issue_ruling(const std::string& session_id,
                                    int64_t now_ms);

    // ── WARRANT + GREEN LIGHT ────────────────────────
    std::string issue_warrant(const std::string& session_id,
                              const std::string& target_id,
                              const std::string& crime,
                              const std::string& evidence_hash,
                              int64_t now_ms);
    bool issue_green_light(const std::string& warrant_id,
                           const std::string& action,
                           int64_t now_ms);

    // ── THREAT SCOREBOARD ────────────────────────────
    float get_threat_score(const std::string& target_id);
    void  update_threat_score(const std::string& target_id,
                              float delta,
                              int64_t now_ms);
    void  escalate_to_room5(const std::string& target_id,
                            const std::string& reason,
                            int64_t now_ms);

    // ── ESCALATION DOCTRINE (L1-L5) ──────────────────
    // Returns the WarrantLevel for a given court score
    WarrantLevel score_to_level(int score) const;

    // Add points to court score, fire escalation if threshold crossed
    // Returns new level
    WarrantLevel add_court_points(const std::string& target,
                                  int points,
                                  int64_t now_ms);

    // ── ROOM 3 OVERRIDE (emergency — 2 max) ──────────
    // Room 3 can override Judge twice total — emergency only
    // Returns false if limit reached or token invalid
    bool process_room3_override(const std::string& reason,
                                const std::string& auth_token,
                                int64_t now_ms);
    int  overrides_remaining() const;

    // ── ROOM FALL PROTOCOL ────────────────────────────
    // 2FA validation → swarm deployment to R3 + R5
    // Called when pulse monitor detects a room offline
    void handle_room_fall(uint8_t fallen_room, int64_t now_ms);

    // ── SCORE DECAY ───────────────────────────────────
    // Call periodically — decays court score during quiet periods
    // quiet_period_ms: time since last aggressive event
    void decay_court_score(int64_t now_ms,
                           int64_t quiet_threshold_ms = 300000);

    // ── JUSTICE LOG ───────────────────────────────────
    // Record tamper-evident entry
    void justice_log(const std::string& event,
                     const std::string& peer,
                     int points,
                     int level,
                     const std::string& detail);

    // Record Art.16 verdict (permanent)
    void record_verdict(const std::string& target,
                        const std::string& reason,
                        const std::string& source,
                        WarrantLevel level,
                        int64_t now_ms);

private:
    void log(const std::string& msg,
             const std::string& level = "INFO");

    // Internal escalation pipeline — fires each tier once per target
    void _fire_escalation(const std::string& target,
                          int total_score,
                          WarrantLevel level,
                          int64_t now_ms);

    uint8_t     room_id_;
    std::string room_name_;
    bool        is_room_zero_;

    // ── Shared mesh resources ─────────────────────────
    mesh::TokenEngine*  token_engine_;
    mesh::FuelFlow*     fuel_flow_;
    mesh::GateStats*    gate_stats_;
    mesh::PredatorGate* predator_gate_;

    // ── Own 8CV sector — fully independent ──────────
    std::unique_ptr<EnergyBank>       bank_;
    std::unique_ptr<Stabilizer>       stabilizer_;
    std::unique_ptr<mesh::FCFlowCore> flow_;
    std::unique_ptr<mesh::EightCV>    engine_;
    std::unique_ptr<mesh::ERM>        erm_;
    std::unique_ptr<mesh::Buzzkill>   buzzkill_;

    std::map<uint16_t, PortState>  port_states_;
    std::vector<RecoveryShard>     held_shards_;

    std::atomic<mesh::RoomStatus>  status_;
    std::atomic<bool>              running_;
    std::atomic<bool>              war_mode_;
    std::atomic<uint64_t>          heartbeat_count_;
    std::mutex                     core_lock_;

    // ── Judge authority state ─────────────────────────
    JudgeStatus                    judge_status_  = JudgeStatus::ACTIVE;
    std::atomic<int>               court_score_   {0};
    std::atomic<uint32_t>          verdict_count_ {0};
    int64_t                        last_aggressive_event_ms_ = 0;
    std::mutex                     judge_lock_;

    // ── Room 3 override system ────────────────────────
    static constexpr uint8_t      MAX_ROOM3_OVERRIDES = 2;
    uint8_t                        overrides_used_     = 0;
    std::vector<OverrideRecord>    override_history_;
    std::mutex                     override_lock_;

    // ── Escalation tracking (fire each level once per target) ─
    std::map<std::string, WarrantLevel> escalation_state_;
    std::mutex                          escalation_lock_;

    // ── Justice log (in-memory ring, HMAC-signed) ─────
    static constexpr size_t        JUSTICE_LOG_MAX = 1000;
    std::deque<JusticeEntry>       justice_log_;
    std::mutex                     justice_lock_;

    // ── Verdict archive (Art.16) ──────────────────────
    std::vector<VerdictRecord>     verdicts_;
    std::mutex                     verdicts_lock_;

    // ── Performance metrics ───────────────────────────
    JudgeMetrics                   metrics_;

    // ── 3FA Session tracking ─────────────────────────
    struct Session3FA {
        std::string          session_id;
        bool                 totp_passed         = false;
        bool                 undisputed_received  = false;
        bool                 flex_received        = false;
        mesh::UndisputedCoinState coin;
        mesh::FlexToken      flex;
        int64_t              created_at_ms        = 0;
    };

    std::map<std::string, Session3FA> sessions_3fa_;
    std::mutex                        sessions_lock_;

    // ── Warrant tracking (judge-issued) ──────────────
    struct JudgeWarrant {
        std::string  warrant_id;
        std::string  target_id;
        std::string  crime;
        std::string  evidence_hash;
        WarrantLevel level;
        int64_t      issued_at_ms;
        bool         green_lit = false;
    };

    std::map<std::string, JudgeWarrant> active_warrants_;
    std::mutex                          warrants_lock_;

    // ── Threat scoreboard ────────────────────────────
    std::map<std::string, float>      threat_scores_;
    std::mutex                        scores_lock_;

    static constexpr float WARRANT_THRESHOLD  = 75.0f;
    static constexpr float ESCALATE_THRESHOLD = 90.0f;
};
