#pragma once

#include <cstdint>
#include <cstddef>
#include <array>
#include "token.hpp"
#include "fuel_flow.hpp"
#include "gate_stats.hpp"
#include "predator_gate.hpp"
#include "ram_wiper.hpp"
#include "../core/mesh_constants.h"
#include "../core/mesh_types.h"

// ═══════════════════════════════════════════════════════
// SOVEREIGN PEU — ERM (ECOSYSTEM REACTIVE MESH)
// Predator Mode — Per room hunter engine
// Room Zero = Apex Predator — owns the mesh
// All rooms report to Judge — separation of powers
// Zero tolerance — room fall + account takeover
// AiZQuaD — Undisputed_True 2025
// ═══════════════════════════════════════════════════════

namespace mesh {

// ── ROOM IDS ─────────────────────────────────────────
static constexpr uint8_t ROOM_ZERO  = 0;  // Sovereign Fuel — Apex
static constexpr uint8_t ROOM_JUDGE = 2;  // 16_LawGic

// ── INCIDENT TYPES ───────────────────────────────────

// ── VERDICT LEVELS ───────────────────────────────────
enum class VerdictLevel : uint8_t {
    NONE    = 0,   // No action
    WATCH   = 1,   // Log + monitor
    STRIKE  = 2,   // Throttle + warn
    ZAP     = 3    // Buzzkill authorized
};

// ── THREAT LEVELS ────────────────────────────────────

// ── PREDATOR STATE ───────────────────────────────────
enum class PredatorState : uint8_t {
    DORMANT   = 0,   // Not active
    WATCHING  = 1,   // Monitoring
    HUNTING   = 2,   // Active target acquired
    STRIKING  = 3,   // Executing response
    EVOLVED   = 4    // Received update from Room Zero
};

// ── WARRANT ──────────────────────────────────────────

// ── GREEN LIGHT ──────────────────────────────────────

// ── INCIDENT ─────────────────────────────────────────
struct Incident {
    uint32_t     incident_id;
    uint8_t      reporting_room;
    uint32_t     target_id;
    IncidentType incident_type;
    ThreatLevel  threat_level;
    int64_t      detected_ms;
    bool         zero_tolerance;  // Self defense — no warrant
    bool         reported;        // Sent to Judge
    char         evidence[256];
};

// ── PREDATOR UPDATE ──────────────────────────────────
// Room Zero pushes evolution to other rooms
struct PredatorUpdate {
    uint32_t version;
    uint8_t  from_room;       // Always Room Zero
    uint8_t  target_rooms;    // Bitmask — 0xFF = all rooms
    uint8_t  payload[512];    // Evolution data
    int64_t  issued_ms;
};

// ── ERM ENGINE ───────────────────────────────────────
class ERM {
public:
    static constexpr uint8_t  MAX_WARRANTS    = 64;
    static constexpr uint8_t  MAX_GREENLIGHTS = 32;
    static constexpr uint8_t  MAX_INCIDENTS   = 128;
    static constexpr uint8_t  MAX_WATCHLIST   = 64;

    ERM(uint8_t      room_id,
        TokenEngine* token_engine,
        FuelFlow*    fuel_flow,
        GateStats*   gate_stats);

    ~ERM();

    // ── LIFECYCLE ────────────────────────────────────
    bool init(int64_t now_ms);
    void shutdown();

    // ── INCIDENT HANDLING ────────────────────────────
    // Detect + log incident
    uint32_t detect(IncidentType  type,
                    uint32_t      target_id,
                    ThreatLevel   threat,
                    const char*   evidence,
                    int64_t       now_ms);

    // Report incident to Judge
    bool report_to_judge(uint32_t incident_id, int64_t now_ms);

    // Zero tolerance — self defense — no warrant needed
    VerdictLevel zero_tolerance_check(IncidentType type,
                                      uint32_t     target_id,
                                      int64_t      now_ms);

    // ── WARRANT MANAGEMENT ───────────────────────────
    // Receive warrant from Judge
    bool receive_warrant(const Warrant& w, int64_t now_ms);

    // Check if target has active warrant
    bool has_warrant(const std::string& target_id, int64_t now_ms) const;

    // Get warrant for target
    const Warrant* get_warrant(const std::string& target_id) const;

    // ── GREEN LIGHT MANAGEMENT ───────────────────────
    // Receive green light from Judge
    bool receive_green_light(const GreenLight& gl, int64_t now_ms);

    // Check if target has active green light
    bool has_green_light(const std::string& target_id, int64_t now_ms) const;

    // Mark green light executed
    void mark_executed(const std::string& target_id, int64_t now_ms);

    // ── WATCH LIST ───────────────────────────────────
    void add_to_watchlist(uint32_t target_id, int64_t now_ms);
    bool is_on_watchlist(uint32_t target_id) const;

    // ── ROOM ZERO ONLY ───────────────────────────────
    // Command another room predator
    bool command_room(uint8_t  target_room,
                      uint8_t  command,
                      int64_t  now_ms);

    // Trigger AV alarm on room
    bool trigger_av_alarm(uint8_t room_id, int64_t now_ms);

    // Push evolution update to rooms
    bool push_update(uint8_t         target_rooms,
                     const uint8_t*  payload,
                     size_t          payload_len,
                     int64_t         now_ms);

    // Receive update from Room Zero
    bool receive_update(const PredatorUpdate& update,
                        int64_t now_ms);

    // Receive warrant copy (Room Zero only)
    bool receive_warrant_copy(const Warrant& w, int64_t now_ms);

    // Receive green light copy (Room Zero only)
    bool receive_gl_copy(const GreenLight& gl, int64_t now_ms);

    // ── STATE ────────────────────────────────────────
    PredatorState get_state()   const { return state_;   }
    uint8_t       get_room_id() const { return room_id_; }
    bool          is_apex()     const { return room_id_ == ROOM_ZERO; }
    uint32_t      get_version() const { return version_; }

    void print_status() const;

private:
    // ── INTERNAL ─────────────────────────────────────
    uint32_t next_incident_id();
    void     wipe_all();
    bool     is_room_zero_command_valid(int64_t now_ms);

    uint8_t      room_id_;
    PredatorState state_;
    uint32_t     version_;       // Evolution version
    int64_t      init_ms_;

    TokenEngine* token_engine_;
    FuelFlow*    fuel_flow_;
    GateStats*   gate_stats_;

    // ── LISTS ────────────────────────────────────────
    std::array<Warrant,    MAX_WARRANTS>    warrants_;
    std::array<GreenLight, MAX_GREENLIGHTS> greenlights_;
    std::array<Incident,   MAX_INCIDENTS>   incidents_;
    std::array<uint32_t,   MAX_WATCHLIST>   watchlist_;

    uint8_t  warrant_count_;
    uint8_t  greenlight_count_;
    uint8_t  incident_count_;
    uint8_t  watchlist_count_;
    uint32_t incident_id_counter_;
};

} // namespace mesh
