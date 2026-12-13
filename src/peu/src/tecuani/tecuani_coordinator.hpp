#pragma once

#include <cstdint>
#include <cstddef>
#include <string>
#include <map>
#include <mutex>
#include <atomic>
#include <chrono>
#include <vector>
#include "../relay/unix_relay.hpp"
#include "../core/mesh_types.h"
#include "../burners/buzzkill.hpp"
#include "../burners/erm.hpp"

// Forward declaration — LawGic is defined globally (outside namespace mesh)
// in room_core.h. Buzzkill and ERM are defined inside namespace mesh by
// the included headers above.
class LawGic;

namespace mesh {

// Forward declarations — classes defined in other modules
class GreenLightTrigger;
class ErmBridge;

// ════════════════════════════════════════════════════════
// TECUANI — Cross-Sector Intelligence & Enforcement Coordination
//
// ORDER 06 — Tecuani: Operational Coordination with CAH
//
// Tecuani is the operational organization that coordinates
// cross-sector intelligence and enforcement. It does NOT
// replace any existing component:
//   - LawGic remains sole Green Light authorization authority
//   - Buzzkill remains enforcement execution engine
//   - ERM remains warrant/green light store
//   - Operator retains final authority
//
// Tecuani Components:
//   - Tecuani Coordinator: Cross-sector coordination hub
//   - Tecuani TurfControl: Enforcement coordination across sectors
//   - Tecuani Intelligence: Intelligence fusion from S3/S4/S5
// ════════════════════════════════════════════════════════

// ── TECUANI SECTOR ROLES ─────────────────────────────────
enum class TecuaniSectorRole : uint8_t {
    INTELLIGENCE   = 0,   // S3 Vortex — First responder, threat detection
    ENFORCEMENT    = 1,   // S4 Interceptor — Threat radar, acquisition
    SPECIAL_OPS    = 2,   // S5 AiZQuaD — SIT/Doom Squad tactical
    FEDERAL        = 3,   // Room 0 Apex — Federal warrants, war mode
    COORDINATION   = 4,   // Tecuani hub — Cross-sector coordination
};

// ── ORGANIZATIONAL STATE ─────────────────────────────────
enum class OrgState : uint8_t {
    DORMANT    = 0,   // Not active
    STANDBY    = 1,   // Ready, monitoring
    ACTIVE     = 2,   // Active coordination
    ESCALATED  = 3,   // Escalated operations
    WAR        = 4,   // War mode operations
};

// ── TECUANI OPERATION RECORD ─────────────────────────────
struct TecuaniOperation {
    uint32_t     op_id;
    std::string  target_id;
    TecuaniSectorRole primary_sector;
    TecuaniSectorRole supporting_sector;
    OrgState     org_state;
    int64_t      opened_ms;
    int64_t      closed_ms;
    bool         operator_authorized;
    bool         lawgic_authorized;
    bool         active;
    char         reason[256];

    TecuaniOperation()
        : op_id(0)
        , primary_sector(TecuaniSectorRole::COORDINATION)
        , supporting_sector(TecuaniSectorRole::COORDINATION)
        , org_state(OrgState::DORMANT)
        , opened_ms(0)
        , closed_ms(0)
        , operator_authorized(false)
        , lawgic_authorized(false)
        , active(false)
    {
        reason[0] = '\0';
    }
};

// ── TECUANI METRICS ──────────────────────────────────────
struct TecuaniMetrics {
    std::atomic<uint64_t> operations_opened   {0};
    std::atomic<uint64_t> operations_closed   {0};
    std::atomic<uint64_t> intelligence_fused  {0};
    std::atomic<uint64_t> enforcement_coordinated {0};
    std::atomic<uint64_t> operator_authorizations {0};
    std::atomic<uint64_t> lawgic_authorizations {0};
};

// ════════════════════════════════════════════════════════
// TecuaniCoordinator — Cross-Sector Coordination Hub
//
// Coordinates existing components across sectors S3, S4, S5.
// LawGic remains sole authorization authority.
// Operator retains final authority.
// ════════════════════════════════════════════════════════
class TecuaniCoordinator {
public:
    TecuaniCoordinator(
        uint8_t           room_id,
        LawGic&           lawgic,
        UnixRelay&        relay,
        GreenLightTrigger& gl_trigger,
        ErmBridge&        erm_bridge,
        Buzzkill*         buzzkill   = nullptr,
        ERM*              erm        = nullptr
    );
    ~TecuaniCoordinator();

    // ── OPERATIONAL LIFECYCLE ────────────────────────────
    // Open a Tecuani operation — requires LawGic authorization + Operator approval
    uint32_t open_operation(
        const std::string& target_id,
        TecuaniSectorRole primary_sector,
        TecuaniSectorRole supporting_sector,
        const std::string& reason,
        bool operator_authorized,
        int64_t now_ms
    );

    // Close a Tecuani operation
    bool close_operation(uint32_t op_id, int64_t now_ms);

    // ── INTELLIGENCE FUSION ──────────────────────────────
    // Fuse intelligence from S3/S4/S5 into cross-sector assessment
    void fuse_intelligence(
        TecuaniSectorRole source_sector,
        const std::string& target_id,
        ThreatLevel threat_level,
        const std::string& intelligence,
        int64_t now_ms
    );

    // ── ENFORCEMENT COORDINATION ─────────────────────────
    // Coordinate enforcement through existing Buzzkill (LawGic-authorized)
    bool coordinate_enforcement(
        uint32_t op_id,
        BuzzMode mode,
        const std::string& reason,
        int64_t now_ms
    );

    // ── QUERY ────────────────────────────────────────────
    const TecuaniOperation* get_operation(uint32_t op_id) const;
    size_t operation_count() const;
    const TecuaniMetrics& metrics() const { return metrics_; }

    // ── STATUS ───────────────────────────────────────────
    void print_status() const;

private:
    // ── HELPERS ──────────────────────────────────────────
    bool requires_operator_authorization(TecuaniSectorRole sector) const;
    std::string sector_role_to_string(TecuaniSectorRole r) const;
    std::string org_state_to_string(OrgState s) const;
    int64_t now_ms() const;
    void log(const std::string& msg, const std::string& level = "INFO");

    // ── STATE ────────────────────────────────────────────
    uint8_t           room_id_;
    LawGic&           lawgic_;
    UnixRelay&        relay_;
    GreenLightTrigger& gl_trigger_;
    ErmBridge&        erm_bridge_;
    Buzzkill*         buzzkill_;
    ERM*              erm_;

    std::map<uint32_t, TecuaniOperation> operations_;
    mutable std::mutex             operations_lock_;
    uint32_t                       op_counter_;

    TecuaniMetrics                 metrics_;
};

} // namespace mesh
