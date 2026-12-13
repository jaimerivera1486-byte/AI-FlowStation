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

#include "../core/mesh_types.h"
#include "../core/mesh_constants.h"
#include "evidence_continuity.hpp"
#include "recovery_lifecycle.hpp"
#include "verification_engine.hpp"

namespace mesh {

// ═══════════════════════════════════════════════════════════
// TECUANI/FLOWSTATION INDEPENDENCE
// Ensures Tecuani preserves defined local operation when FlowStation is unavailable
// ════════════════════════════════════════════════════════════

enum class FlowStationConnectionState : uint8_t {
    CONNECTED = 0,
    DISCONNECTED = 1,
    RECONNECTING = 2,
    DEGRADED = 3
};

enum class LocalCapability : uint8_t {
    LOCAL_EVIDENCE_STORAGE = 1,
    LOCAL_REGISTRY = 2,
    LOCAL_RECOVERY_COORDINATION = 3,
    LOCAL_VERIFICATION = 4,
    LOCAL_AUTHORITY_VALIDATION = 5,
    LOCAL_DECISION_MAKING = 6
};

struct FlowStationStatus {
    FlowStationConnectionState state;
    int64_t last_heartbeat_ms;
    int64_t last_successful_communication_ms;
    uint32_t consecutive_failures;
    std::string endpoint;
    bool authenticated;

    FlowStationStatus()
        : state(FlowStationConnectionState::DISCONNECTED),
          last_heartbeat_ms(0),
          last_successful_communication_ms(0),
          consecutive_failures(0),
          endpoint(""),
          authenticated(false) {}
};

struct LocalCapabilityStatus {
    LocalCapability capability;
    bool functional;
    int64_t last_verified_ms;
    std::string status_details;
    std::string failure_reason;

    LocalCapabilityStatus()
        : capability(LocalCapability::LOCAL_EVIDENCE_STORAGE),
          functional(false),
          last_verified_ms(0),
          status_details(""),
          failure_reason("") {}
};

class TecuaniIndependenceEngine {
public:
    struct Config {
        std::chrono::milliseconds heartbeat_interval;
        std::chrono::milliseconds degraded_threshold;
        std::chrono::milliseconds disconnected_threshold;
        std::chrono::milliseconds capability_check_interval;
        bool auto_recover;
        std::string flowstation_endpoint;
        std::string local_storage_path;

        Config()
            : heartbeat_interval(std::chrono::milliseconds(5000)),
              degraded_threshold(std::chrono::milliseconds(15000)),
              disconnected_threshold(std::chrono::milliseconds(30000)),
              capability_check_interval(std::chrono::milliseconds(10000)),
              auto_recover(true),
              flowstation_endpoint("tcp://flowstation:8080"),
              local_storage_path("/var/lib/sovereign/tecuani") {}
    };

    explicit TecuaniIndependenceEngine(const Config& config = Config());
    ~TecuaniIndependenceEngine();

    // Initialize
    bool initialize();

    // FlowStation connection management
    bool connect_to_flowstation(const std::string& endpoint = "");
    bool disconnect_from_flowstation();
    bool is_flowstation_connected() const;
    FlowStationStatus get_flowstation_status() const;

    // Local capability management
    bool register_local_capability(LocalCapability capability,
                                    const std::string& implementation_name);
    bool verify_local_capability(LocalCapability capability);
    LocalCapabilityStatus get_capability_status(LocalCapability capability) const;
    std::vector<LocalCapabilityStatus> get_all_capability_status() const;

    // Evidence continuity during disconnection
    bool store_evidence_locally(const std::string& evidence_id,
                                 const std::string& evidence_data);
    bool retrieve_evidence_locally(const std::string& evidence_id,
                                    std::string& evidence_data) const;
    std::vector<std::string> list_local_evidence() const;

    // Local registry operations
    bool register_component_locally(const std::string& component_id,
                                     const std::string& component_data);
    bool query_local_registry(const std::string& component_id,
                               std::string& component_data) const;
    bool unregister_component_locally(const std::string& component_id);

    // Local recovery coordination
    bool initiate_local_recovery(const std::string& target_id,
                                  const std::string& recovery_params);
    bool get_local_recovery_status(const std::string& recovery_id,
                                    std::string& status) const;

    // Local verification
    bool run_local_verification(const std::string& component_id,
                                 const std::string& verification_params);

    // Local authority validation
    bool validate_authority_locally(const std::string& authority_id,
                                     const std::string& validation_params);

    // Local decision making
    bool make_local_decision(const std::string& decision_type,
                              const std::string& decision_params,
                              std::string& decision_result);

    // Synchronization when reconnected
    bool sync_with_flowstation();
    bool push_local_changes();
    bool pull_remote_changes();
    std::vector<std::string> get_pending_sync_operations() const;

    // State management
    void on_flowstation_heartbeat();
    void on_flowstation_disconnect();
    void on_flowstation_reconnect();

    // Statistics
    struct Stats {
        uint64_t local_evidence_stored;
        uint64_t local_evidence_retrieved;
        uint64_t local_registrations;
        uint64_t local_recoveries_initiated;
        uint64_t local_verifications_run;
        uint64_t local_authority_validations;
        uint64_t local_decisions_made;
        uint64_t sync_operations;
        uint64_t sync_failures;
        uint64_t flowstation_disconnects;
        uint64_t flowstation_reconnects;

        Stats()
            : local_evidence_stored(0), local_evidence_retrieved(0),
              local_registrations(0), local_recoveries_initiated(0),
              local_verifications_run(0), local_authority_validations(0),
              local_decisions_made(0), sync_operations(0), sync_failures(0),
              flowstation_disconnects(0), flowstation_reconnects(0) {}
    };
    Stats get_stats() const;

    void shutdown();

private:
    Config config_;
    std::atomic<bool> running_{false};

    // FlowStation connection
    std::atomic<FlowStationConnectionState> fs_state_{FlowStationConnectionState::DISCONNECTED};
    std::string fs_endpoint_;
    int64_t last_heartbeat_ms_{0};
    int64_t last_successful_communication_ms_{0};
    uint32_t consecutive_failures_{0};
    mutable std::mutex fs_mutex_;

    // Local capabilities
    std::map<LocalCapability, LocalCapabilityStatus> capabilities_;
    mutable std::mutex capabilities_mutex_;

    // Local evidence storage
    std::map<std::string, std::string> local_evidence_;
    mutable std::mutex evidence_mutex_;

    // Local registry
    std::map<std::string, std::string> local_registry_;
    mutable std::mutex registry_mutex_;

    // Local recovery tracking
    struct LocalRecovery {
        std::string recovery_id;
        std::string target_id;
        std::string params;
        std::string status;
        int64_t started_ms;
        int64_t updated_ms;

        LocalRecovery()
            : recovery_id(""), target_id(""), params(""), status(""),
              started_ms(0), updated_ms(0) {}
    };
    std::map<std::string, LocalRecovery> local_recoveries_;
    mutable std::mutex recoveries_mutex_;

    // Pending sync operations
    struct SyncOperation {
        std::string operation_id;
        std::string type;  // "evidence", "registry", "recovery", "verification"
        std::string payload;
        int64_t created_ms;
        bool synced;

        SyncOperation()
            : operation_id(""), type(""), payload(""), created_ms(0), synced(false) {}
    };
    std::vector<SyncOperation> pending_sync_;
    mutable std::mutex sync_mutex_;

    // Statistics
    struct StatsInternal {
        std::atomic<uint64_t> local_evidence_stored{0};
        std::atomic<uint64_t> local_evidence_retrieved{0};
        std::atomic<uint64_t> local_registrations{0};
        std::atomic<uint64_t> local_recoveries_initiated{0};
        std::atomic<uint64_t> local_verifications_run{0};
        std::atomic<uint64_t> local_authority_validations{0};
        std::atomic<uint64_t> local_decisions_made{0};
        std::atomic<uint64_t> sync_operations{0};
        std::atomic<uint64_t> sync_failures{0};
        std::atomic<uint64_t> flowstation_disconnects{0};
        std::atomic<uint64_t> flowstation_reconnects{0};
    } stats_;

    // Internal methods
    std::string generate_operation_id();
    void capability_check_thread_main();
    void heartbeat_thread_main();
    void sync_thread_main();
    void check_flowstation_health();
    bool update_capability_status(LocalCapability capability, bool functional,
                                   const std::string& details = "",
                                   const std::string& failure_reason = "");
    void queue_sync_operation(const std::string& type, const std::string& payload);
    bool execute_sync_operation(const SyncOperation& op);

    // Threads
    std::thread capability_check_thread_;
    std::thread heartbeat_thread_;
    std::thread sync_thread_;
    std::atomic<bool> threads_running_{false};
    std::mutex threads_mutex_;
    std::condition_variable threads_cv_;

    // Evidence engine integration
    std::shared_ptr<void> evidence_engine_;
    std::shared_ptr<void> recovery_engine_;
    std::shared_ptr<void> verification_engine_;
};

} // namespace mesh