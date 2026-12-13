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

// Forward declaration — LawGic is defined globally in room_core.h (outside namespace mesh)
class LawGic;

namespace mesh {

// Forward declarations — classes defined in other modules
class GreenLightTrigger;
class ErmBridge;

// ════════════════════════════════════════════════════════
// CAH COORDINATOR — Central Arbitrator Hub
//
// ORDER 03 — CAH Runtime: Complete operational lifecycle
//
// Incident → Evaluation → Authorization → Execution → Monitoring → Reporting
//
// The CAH coordinator orchestrates EXISTING components into a complete
// operational lifecycle. It does NOT replace any component:
//   - LawGic remains sole Green Light authorization authority (Room 2 only)
//   - Buzzkill remains enforcement execution engine
//   - ERM remains warrant/green light store
//   - UnixRelay remains authenticated IPC transport (Order 05)
//   - CrossBolt provides dual-witness verification only — NO authorization
// ════════════════════════════════════════════════════════

// ── INCIDENT STATUS ────────────────────────────────────
enum class IncidentStatus : uint8_t {
    CREATED      = 0,   // Incident received, not yet evaluated
    EVALUATED    = 1,   // Threat score computed
    AUTHORIZED   = 2,   // Warrant + Green Light issued
    EXECUTING    = 3,   // Enforcement in progress
    EXECUTED     = 4,   // Enforcement complete
    DENIED       = 5,   // Authorization denied (insufficient evidence)
    ESCALATED    = 6,   // Escalated to SIT / Room 5
    RESOLVED     = 7,   // Incident resolved, no further action
    FAILED       = 8    // Processing failed
};

// ── INCIDENT RECORD ────────────────────────────────────
// Complete audit trail for each incident processed by CAH
struct IncidentRecord {
    uint32_t     incident_id;
    std::string  target_id;
    std::string  session_id;
    uint8_t      reporting_room;
    IncidentType incident_type;
    ThreatLevel  threat_level;
    IncidentStatus status;
    int64_t      detected_ms;
    int64_t      evaluated_ms;
    int64_t      authorized_ms;
    int64_t      executed_ms;
    int64_t      resolved_ms;
    std::string  warrant_id;
    std::string  green_light_id;
    std::string  evidence_hash;
    std::string  reason;
    bool         zero_tolerance;
    bool         judge_notified;
    bool         sit_escalated;
    uint8_t      enforcement_count;
    BuzzResult   last_buzz_result;
    char         evidence[256];

    IncidentRecord()
        : incident_id(0)
        , reporting_room(0)
        , target_id()
        , incident_type(IncidentType::TOKEN_INVALID)
        , threat_level(ThreatLevel::LOW)
        , status(IncidentStatus::CREATED)
        , detected_ms(0)
        , evaluated_ms(0)
        , authorized_ms(0)
        , executed_ms(0)
        , resolved_ms(0)
        , zero_tolerance(false)
        , judge_notified(false)
        , sit_escalated(false)
        , enforcement_count(0)
        , last_buzz_result(BuzzResult::DENIED)
    {
        evidence[0] = '\0';
    }
};

// ── CAH METRICS ────────────────────────────────────────
struct CAHMetrics {
    std::atomic<uint64_t> incidents_created   {0};
    std::atomic<uint64_t> incidents_evaluated {0};
    std::atomic<uint64_t> incidents_authorized{0};
    std::atomic<uint64_t> incidents_executed  {0};
    std::atomic<uint64_t> incidents_denied    {0};
    std::atomic<uint64_t> incidents_escalated {0};
    std::atomic<uint64_t> incidents_resolved  {0};
    std::atomic<uint64_t> incidents_failed    {0};
};

// ════════════════════════════════════════════════════════
// CAHCoordinator — Central Arbitrator Hub Coordinator
//
// Coordinates existing components into the complete CAH lifecycle.
// Does NOT create new authority mechanisms — uses LawGic, ERM,
// Buzzkill, UnixRelay, ErmBridge as-is.
// ════════════════════════════════════════════════════════
class CAHCoordinator {
public:
    CAHCoordinator(
        uint8_t           room_id,
        LawGic&           lawgic,
        UnixRelay&        relay,
        GreenLightTrigger& gl_trigger,
        ErmBridge&        erm_bridge,
        Buzzkill*         buzzkill   = nullptr,
        ERM*              erm        = nullptr
    );
    ~CAHCoordinator();

    // ── INCIDENT INTAKE ────────────────────────────────
    // Called by relay callback for ALARM and TOKEN_PASS messages
    void handle_relay_message(const RelayMsg& msg);

    // ── INCIDENT PROCESSING ────────────────────────────
    // Process an incident through the complete lifecycle
    void process_incident(IncidentRecord& incident);

    // ── QUERY ──────────────────────────────────────────
    const IncidentRecord* get_incident(const std::string& target_id) const;
    size_t incident_count() const;
    const CAHMetrics& metrics() const { return metrics_; }

    // ── STATUS ─────────────────────────────────────────
    void print_status() const;

private:
    // ── LIFECYCLE STAGES ───────────────────────────────
    IncidentStatus evaluate_threat(IncidentRecord& incident);
    bool request_authorization(IncidentRecord& incident);
    bool execute_enforcement(IncidentRecord& incident);
    void monitor_incident(IncidentRecord& incident);
    void report_incident(IncidentRecord& incident);

    int64_t now_ms() const;

    // ── HELPERS ────────────────────────────────────────
    void log(const std::string& msg, const std::string& level = "INFO");
    bool is_enforcement_successful(BuzzResult result) const;
    std::string incident_status_to_string(IncidentStatus s) const;
    std::string threat_level_to_string(ThreatLevel t) const;

    // ── STATE ──────────────────────────────────────────
    uint8_t           room_id_;
    LawGic&           lawgic_;
    UnixRelay&        relay_;
    GreenLightTrigger& gl_trigger_;
    ErmBridge&        erm_bridge_;
    Buzzkill*         buzzkill_;
    ERM*              erm_;

    std::map<std::string, IncidentRecord> incidents_;
    mutable std::mutex              incidents_lock_;
    uint32_t                        incident_counter_;

    CAHMetrics                      metrics_;
};

} // namespace mesh
