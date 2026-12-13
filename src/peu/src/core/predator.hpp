#pragma once

#include "eight_cv.hpp"
#include "fc_flow_core.hpp"
#include "energy_bank.hpp"
#include "stabilizer.hpp"
#include "../burners/token.hpp"
#include "../burners/erm.hpp"
#include "../burners/buzzkill.hpp"
#include "../burners/fuel_flow.hpp"
#include "../burners/gate_stats.hpp"
#include "../integration/green_light_trigger.hpp"
#include "../relay/unix_relay.hpp"
#include "mesh_types.h"
#include "mesh_constants.h"

#include <cstdint>
#include <atomic>
#include <mutex>
#include <map>
#include <string>

namespace mesh {

// ═══════════════════════════════════════════════════════
// APEX PREDATOR — Room 0 only
//
// Every room has a Predator that enforces that room's logic.
// Apex is different — it is the SOC hunter:
//   — collects GREEN LIGHT copies from ALL rooms
//   — sees cross-room threat picture no single room sees
//   — moves through mesh and commands any room predator
//   — requires 8CV fuel to act (energy-gated by design)
//
// Apex does NOT judge.        Room 2 judges.
// Apex does NOT issue GLs.    Room 2 issues them.
// Apex READS confirmed GLs and ENFORCES across the mesh.
// ═══════════════════════════════════════════════════════

static constexpr uint32_t APEX_MIN_FUEL     = 100u;
static constexpr uint8_t  APEX_GL_THRESHOLD = 3u;
static constexpr uint8_t  APEX_ROOM_COUNT   = 6u;

// One record per tracked target — cross-room view
struct ApexThreatRecord {
    uint32_t target_id      = 0;
    uint8_t  rooms_flagged  = 0;    // bitmask — which rooms
    uint8_t  gl_copies      = 0;    // GL copies received
    float    combined_score = 0.0f;
    int64_t  first_seen_ms  = 0;
    int64_t  last_seen_ms   = 0;
    bool     hunted         = false;
};

class ApexPredator {
public:
    ApexPredator(
        EightCV&            engine,
        FCFlowCore&         flow,
        EnergyBank&         bank,
        TokenEngine*        token_engine,
        FuelFlow*           fuel_flow,
        GateStats*          gate_stats,
        GreenLightTrigger&  gl_trigger,
        UnixRelay&          relay
    );
    ~ApexPredator();

    // ── LIFECYCLE ────────────────────────────────────
    bool ignite(int64_t now_ms);
    void shutdown();

    // ── INPUTS — fed by mesh relay ───────────────────
    void on_green_light(
        const GreenLight& gl,
        uint8_t           source_room,
        int64_t           now_ms
    );

    void on_room_alert(
        uint8_t            source_room,
        uint32_t           target_id,
        float              threat_score,
        const std::string& detail,
        int64_t            now_ms
    );

    void on_warrant(
        uint32_t           target_id,
        uint8_t            issuing_room,
        const std::string& crime,
        int64_t            now_ms
    );

    // ── APEX ACTIONS ─────────────────────────────────
    void hunt(uint32_t target_id, int64_t now_ms);
    void command_room(uint8_t room_id, uint32_t target_id,
                      const std::string& action, int64_t now_ms);
    void mesh_sweep(uint32_t target_id, int64_t now_ms);

    // ── STATUS ───────────────────────────────────────
    bool     is_running() const { return running_.load(); }
    uint32_t fuel()             { return engine_.get_room_energy(0); }

private:
    EightCV&            engine_;
    FCFlowCore&         flow_;
    EnergyBank&         bank_;
    TokenEngine*        token_engine_;
    FuelFlow*           fuel_flow_;
    GateStats*          gate_stats_;
    GreenLightTrigger&  gl_trigger_;
    UnixRelay&          relay_;

    std::atomic<bool>                    running_;
    std::map<uint32_t, ApexThreatRecord> threats_;
    std::mutex                           threats_lock_;

    bool gl_threshold_met(uint32_t target_id) const;
    void react(uint32_t target_id, int64_t now_ms);
    bool has_fuel(const std::string& action);
    void log(const std::string& msg,
             const std::string& level = "INFO");
};

} // namespace mesh
