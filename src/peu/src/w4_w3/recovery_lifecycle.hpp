#pragma once

#include <cstdint>
#include <string>
#include <vector>
#include <map>
#include <mutex>
#include <atomic>
#include <chrono>
#include <functional>
#include <memory>
#include <optional>
#include <variant>

#include "../core/mesh_types.h"
#include "evidence_continuity.hpp"

namespace mesh {

// ════════════════════════════════════════════════════════════
// RECOVERY LIFECYCLE ENGINE
// Tracks the complete lifecycle of component failure and recovery
// Does NOT independently authorize recovery or execute enforcement
// ════════════════════════════════════════════════════════════

// Recovery lifecycle states
enum class RecoveryState : uint8_t {
    NORMAL                    = 0,   // Component operating under verified conditions
    SUSPECTED_FAILURE         = 1,   // Anomalous observation received
    FAILURE_VERIFICATION      = 2,   // Evidence being evaluated
    DEGRADED                  = 3,   // Partial operational impairment established
    UNAVAILABLE               = 4,   // Required functionality cannot be verified
    RECOVERY_REQUESTED        = 5,   // Recovery proposal recorded
    AUTHORIZATION_PENDING     = 6,   // Required authorization not yet established
    RECOVERY_AUTHORIZED       = 7,   // Valid authorization evidence supplied
    RECOVERY_IN_PROGRESS      = 8,   // Authorized recovery operation underway
    POST_RECOVERY_VALIDATION  = 9,   // Identity and functionality being checked
    RECOVERED                 = 10,  // Required verification criteria passed
    RECOVERY_FAILED           = 11,  // Recovery did not meet acceptance criteria
    QUARANTINED_OR_ESCALATED  = 12   // Unresolved conditions require intervention
};

// Failure classification
enum class FailureClass : uint8_t {
    UNKNOWN = 0,
    HEARTBEAT_TIMEOUT,
    HEARTBEAT_STALE,
    HEARTBEAT_CONTRADICTORY,
    COMMUNICATION_INTERRUPTED,
    IDENTITY_UNVERIFIED,
    STALE_HEARTBEAT,
    DUPLICATE_EVENT,
    OUT_OF_ORDER_OBSERVATION,
    LAWGIC_UNAVAILABLE,
    ERM_UNAVAILABLE,
    CAH_UNAVAILABLE,
    TECUANI_UNAVAILABLE,
    BUZZKILL_UNAVAILABLE,
    APEX_UNTRUSTED,
    TRIAGE_UNAVAILABLE,
    FLOWSTATION_UNAVAILABLE,
    EVIDENCE_STORAGE_UNAVAILABLE,
    RECOVERY_INTERRUPTED,
    DUPLICATE_RECOVERY_REQUEST,
    RECOVERY_FALSE_SUCCESS,
    UNEXPECTED_STATE_CHANGE,
    EVIDENCE_STORAGE_FAILED,
    POST_RECOVERY_IDENTITY_FAIL,
    RECOVERY_LIMIT_EXCEEDED,
    RECOVERY_COORDINATOR_UNAVAILABLE,
    MULTIPLE_SIMULTANEOUS_FAILURES,
    CONFLICTING_OBSERVATIONS,
    COMMUNICATION_LOSS,
    AUDIT_INTERRUPTION,
    EVIDENCE_CORRUPTION,
    PARTIAL_MULTI_COMPONENT_RECOVERY,
    REPEATED_INCIDENT_DETECTION,
    RECOVERY_SUCCESS_EVIDENCE_UNAVAILABLE
};

struct RecoveryRecord {
    std::string recovery_id;
    std::string target_id;
    std::string component_id;
    FailureClass failure_class;
    std::string failure_evidence;
    int64_t failure_timestamp_ms;

    RecoveryState current_state;
    int64_t state_entered_ms;

    // Transition history
    struct Transition {
        RecoveryState from_state;
        RecoveryState to_state;
        int64_t timestamp_ms;
        std::string trigger_evidence;
        std::string authorization_evidence;
        std::string triggered_by;
    };
    std::vector<Transition> transition_history;

    // Authorization
    std::string authorization_evidence;
    std::string authorized_by;
    int64_t authorized_ms;

    // Recovery execution
    std::string recovery_action;
    int64_t recovery_started_ms;
    int64_t recovery_completed_ms;
    std::string recovery_outcome;
    std::string recovery_evidence;

    // Post-recovery validation
    bool post_recovery_validated;
    std::string validation_result;
    int64_t validated_ms;

    // Failure tracking
    uint32_t attempt_count;
    uint32_t max_attempts;
    int64_t last_attempt_ms;
    std::string failure_reason;

    // Metadata
    int64_t created_ms;
    int64_t updated_ms;
    bool is_quarantined;
    std::string quarantine_reason;

    // Verification
    bool post_recovery_verified;
    std::string verification_evidence;

    RecoveryRecord()
        : failure_class(FailureClass::UNKNOWN),
          failure_timestamp_ms(0),
          current_state(RecoveryState::NORMAL),
          state_entered_ms(0),
          authorization_evidence(""),
          authorized_by(""),
          authorized_ms(0),
          recovery_action(""),
          recovery_started_ms(0),
          recovery_completed_ms(0),
          recovery_outcome(""),
          recovery_evidence(""),
          post_recovery_validated(false),
          validation_result(""),
          validated_ms(0),
          attempt_count(0),
          max_attempts(3),
          last_attempt_ms(0),
          failure_reason(""),
          created_ms(0),
          updated_ms(0),
          is_quarantined(false),
          quarantine_reason(""),
          post_recovery_verified(false),
          verification_evidence("") {}
};

class RecoveryLifecycleEngine {
public:
    struct Config {
        uint32_t max_recovery_attempts;
        std::chrono::milliseconds state_timeout;
        std::chrono::milliseconds recovery_timeout;
        uint32_t max_concurrent_recoveries;
        bool require_authorization;
        bool allow_manual_override;
        std::string evidence_storage_path;

        Config()
            : max_recovery_attempts(3),
              state_timeout(std::chrono::milliseconds(30000)),
              recovery_timeout(std::chrono::milliseconds(300000)),
              max_concurrent_recoveries(10),
              require_authorization(true),
              allow_manual_override(true),
              evidence_storage_path("/var/lib/sovereign/recovery") {}
    };

    explicit RecoveryLifecycleEngine(const Config& config = Config());
    ~RecoveryLifecycleEngine();

    // Initialize
    bool initialize();

    // Record a new failure
    std::string record_failure(const std::string& target_id,
                               const std::string& component_id,
                               FailureClass failure_class,
                               const std::string& failure_evidence,
                               const std::string& correlation_id = "");

    // State transition
    bool transition_state(const std::string& recovery_id,
                          RecoveryState new_state,
                          const std::string& trigger_evidence,
                          const std::string& triggered_by);

    // Request recovery authorization
    bool request_authorization(const std::string& recovery_id,
                               const std::string& authorization_evidence,
                               const std::string& authorized_by);

    // Grant/reject authorization
    bool grant_authorization(const std::string& recovery_id,
                             const std::string& authorization_evidence,
                             const std::string& authorized_by);
    bool reject_authorization(const std::string& recovery_id,
                              const std::string& reason);

    // Record recovery execution
    bool record_recovery_start(const std::string& recovery_id,
                               const std::string& recovery_action);
    bool record_recovery_completion(const std::string& recovery_id,
                                    const std::string& outcome,
                                    const std::string& evidence);

    // Post-recovery validation
    bool record_validation_result(const std::string& recovery_id,
                                  bool validated,
                                  const std::string& result,
                                  const std::string& evidence);

    // Record failure
    bool record_recovery_failure(const std::string& recovery_id,
                                 const std::string& reason);

    // Quarantine/escalate
    bool quarantine(const std::string& recovery_id, const std::string& reason);

    // Queries
    std::optional<RecoveryRecord> get_recovery(const std::string& recovery_id) const;
    std::vector<RecoveryRecord> get_recoveries_by_target(const std::string& target_id) const;
    std::vector<RecoveryRecord> get_recoveries_by_state(RecoveryState state) const;
    std::vector<RecoveryRecord> get_active_recoveries() const;
    std::vector<RecoveryRecord> get_failed_recoveries() const;
    std::vector<RecoveryRecord> get_quarantined() const;

    // Validation
    bool validate_transition(RecoveryState from, RecoveryState to) const;
    bool is_valid_transition(RecoveryState from, RecoveryState to) const;
    bool validate_transition_internal(RecoveryState from, RecoveryState to) const;

    // Recovery attempt tracking
    bool can_attempt_recovery(const std::string& target_id) const;
    uint32_t get_attempt_count(const std::string& target_id) const;

    // Force state (for testing/admin)
    bool force_state(const std::string& recovery_id, RecoveryState state, const std::string& reason);

    // Statistics
    struct Stats {
        uint64_t total_failures;
        uint64_t total_recoveries;
        uint64_t successful_recoveries;
        uint64_t failed_recoveries;
        uint64_t quarantined;
        uint64_t authorization_granted;
        uint64_t authorization_denied;

        Stats()
            : total_failures(0), total_recoveries(0), successful_recoveries(0),
              failed_recoveries(0), quarantined(0), authorization_granted(0),
              authorization_denied(0) {}
    };
    Stats get_stats() const;

    // Evidence integration
    void set_evidence_engine(std::shared_ptr<void> evidence_engine);

    void shutdown();

private:
    Config config_;
    std::atomic<bool> running_{false};

    // Recovery records
    std::map<std::string, RecoveryRecord> recoveries_;
    mutable std::mutex recoveries_mutex_;

    // Target to recovery ID mapping
    std::map<std::string, std::vector<std::string>> target_to_recoveries_;
    mutable std::mutex target_map_mutex_;

    // Active recoveries tracking
    std::atomic<uint32_t> active_recoveries_{0};

    // Evidence engine reference (weak)
    std::shared_ptr<void> evidence_engine_;

    // Statistics
    struct StatsInternal {
        std::atomic<uint64_t> total_failures{0};
        std::atomic<uint64_t> total_recoveries{0};
        std::atomic<uint64_t> successful_recoveries{0};
        std::atomic<uint64_t> failed_recoveries{0};
        std::atomic<uint64_t> quarantined{0};
        std::atomic<uint64_t> authorization_granted{0};
        std::atomic<uint64_t> authorization_denied{0};
    } stats_;

    // Transition rules
    std::map<RecoveryState, std::vector<RecoveryState>> transition_rules_;

    // Internal methods
    std::string generate_recovery_id();
    void initialize_transition_rules();
    void record_transition(RecoveryRecord& record,
                           RecoveryState from,
                           RecoveryState to,
                           const std::string& trigger_evidence,
                           const std::string& triggered_by);
    void update_target_mapping(const std::string& recovery_id, const std::string& target_id);
    void remove_target_mapping(const std::string& recovery_id, const std::string& target_id);

    // Persistence
    bool save_recovery(const RecoveryRecord& record);
    bool load_recoveries();

    // Evidence integration
    void record_evidence(const std::string& recovery_id,
                         const std::string& event_type,
                         const std::string& payload);
};

} // namespace mesh