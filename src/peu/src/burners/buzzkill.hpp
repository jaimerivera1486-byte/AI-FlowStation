#pragma once

#include <cstdint>
#include <cstddef>
#include <array>
#include "../core/mesh_types.h"
#include "erm.hpp"
#include "token.hpp"
#include "fuel_flow.hpp"
#include "gate_stats.hpp"
#include "ram_wiper.hpp"

// ═══════════════════════════════════════════════════════
// SOVEREIGN PEU — BUZZKILL
// Better than SIGKILL
// Warrant + Green Light required — Judge authorized
// Zero tolerance — self defense exception
// Zap records kept — targets earn what they get
// SIT Doom Squad escalation — special operations
// AiZQuaD — Undisputed_True 2025
// ═══════════════════════════════════════════════════════

namespace mesh {

// ── BUZZKILL MODES ───────────────────────────────────

// ── BUZZKILL RESULT ──────────────────────────────────

// ── GREEN LIGHT STATE ────────────────────────────────
enum class GLState : uint8_t {
    ACTIVE     = 0,   // Ready to fire
    EXECUTED   = 1,   // Hit at least once
    RE_ENGAGED = 2,   // Target came back — hit again
    ESCALATED  = 3    // SIT notified — special operation
};

// ── ZAP RECORD ───────────────────────────────────────
// Every zap documented — 300 zaps = 300 records
// Judge gets receipt of each
struct ZapRecord {
    uint32_t  zap_id;
    std::string target_id;
    std::string warrant_id;
    std::string green_light_id;
    uint8_t   executing_room;
    uint8_t   zap_count;        // How many times target hit
    BuzzMode  mode;
    BuzzResult result;
    GLState   gl_state;
    int64_t   first_zap_ms;
    int64_t   last_zap_ms;
    bool      executed;         // Hit at least once
    bool      escalated;        // SIT notified
    bool      zero_tolerance;   // Self defense zap
    bool      judge_notified;   // Receipt sent to Judge
    char      reason[128];
    char      evidence[256];
};

// ── SIT OPERATION ────────────────────────────────────
// SIT Doom Squad — special operation
struct SITOperation {
    uint32_t    op_id;
    std::string target_id;
    uint32_t  trigger_zap_id;   // Zap that triggered escalation
    uint8_t   zap_count;        // How many times hit before SIT
    uint8_t   assigned_room;    // Always Room 5 — SIT Doom Squad
    int64_t   opened_ms;
    bool      active;
    char      reason[128];
};

// ── BUZZKILL ENGINE ──────────────────────────────────
class Buzzkill {
public:
    static constexpr uint8_t  MAX_ZAP_RECORDS  = 128;
    static constexpr uint8_t  MAX_SIT_OPS      = 32;
    static constexpr uint8_t  SIT_ROOM         = 5;
    static constexpr uint8_t  ZAP_ESCALATE_AT  = 3; // 3 hits = SIT

    Buzzkill(uint8_t      room_id,
             ERM*         erm,
             TokenEngine* token_engine,
             FuelFlow*    fuel_flow,
             GateStats*   gate_stats);

    ~Buzzkill();

    // ── LIFECYCLE ────────────────────────────────────
    bool init(int64_t now_ms);
    void shutdown();

    // ── EXECUTE ──────────────────────────────────────
    // Main fire function — needs warrant + green light
    BuzzResult execute(const std::string& target_id,
                       BuzzMode           mode,
                       const char* reason,
                       int64_t     now_ms);

    // Zero tolerance — self defense — no warrant needed
    BuzzResult execute_zero_tolerance(const std::string& target_id,
                                      IncidentType incident,
                                      const char*  evidence,
                                      int64_t      now_ms);

    // Room Zero only — cascade nuke
    BuzzResult execute_nuke(const std::string& target_id,
                            const char* reason,
                            int64_t     now_ms);

    // ── RECORDS ──────────────────────────────────────
    // Get zap record for target
    const ZapRecord* get_zap_record(const std::string& target_id) const;

    // Get total zap count for target
    uint8_t get_zap_count(const std::string& target_id) const;

    // Check if target is escalated to SIT
    bool is_escalated(const std::string& target_id) const;

    // ── JUDGE REPORTING ──────────────────────────────
    // Send zap receipt to Judge
    bool report_zap_to_judge(uint32_t zap_id, int64_t now_ms);

    // ── SIT ESCALATION ───────────────────────────────
    // Escalate repeat offender to SIT Doom Squad
    bool escalate_to_sit(const std::string& target_id,
                         uint32_t zap_id,
                         int64_t  now_ms);

    // ── STATE ────────────────────────────────────────
    uint8_t  get_room_id()       const { return room_id_;       }
    uint8_t  get_zap_record_count() const { return zap_count_;  }
    uint8_t  get_sit_op_count()  const { return sit_op_count_;  }

    void print_status()    const;
    void print_zap_log()   const;

private:
    // ── INTERNAL ─────────────────────────────────────
    uint32_t   next_zap_id();
    uint32_t   next_op_id();
    ZapRecord* find_or_create_record(const std::string& target_id,
                                     int64_t  now_ms);

    // Execution steps
    bool strike_target(const std::string& target_id, int64_t now_ms);
    bool stun_target  (const std::string& target_id, int64_t now_ms);
    bool zap_target   (const std::string& target_id, int64_t now_ms);
    bool nuke_target  (const std::string& target_id, int64_t now_ms);

    // Wipe target data
    void wipe_target_data(const std::string& target_id, int64_t now_ms);

    uint8_t      room_id_;
    ERM*         erm_;
    TokenEngine* token_engine_;
    FuelFlow*    fuel_flow_;
    GateStats*   gate_stats_;

    std::array<ZapRecord,    MAX_ZAP_RECORDS> zap_records_;
    std::array<SITOperation, MAX_SIT_OPS>     sit_ops_;

    uint8_t  zap_count_;
    uint8_t  sit_op_count_;
    uint32_t zap_id_counter_;
    uint32_t op_id_counter_;
    int64_t  init_ms_;
};

} // namespace mesh
