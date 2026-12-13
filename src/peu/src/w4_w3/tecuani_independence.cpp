#include "tecuani_independence.hpp"
#include <random>
#include <fstream>
#include <filesystem>
#include <algorithm>
#include <iostream>
#include <cstring>

namespace mesh {

// ═══════════════════════════════════════════════════════════
// TECUANI/FLOWSTATION INDEPENDENCE ENGINE IMPLEMENTATION
// ════════════════════════════════════════════════════════════

TecuaniIndependenceEngine::TecuaniIndependenceEngine(const Config& config)
    : config_(config), running_(false), fs_state_(FlowStationConnectionState::DISCONNECTED),
      fs_endpoint_(config.flowstation_endpoint), threads_running_(false) {
}

TecuaniIndependenceEngine::~TecuaniIndependenceEngine() {
    shutdown();
}

bool TecuaniIndependenceEngine::initialize() {
    std::filesystem::create_directories(config_.local_storage_path);

    // Register all local capabilities
    register_local_capability(LocalCapability::LOCAL_EVIDENCE_STORAGE, "local_evidence_store");
    register_local_capability(LocalCapability::LOCAL_REGISTRY, "local_component_registry");
    register_local_capability(LocalCapability::LOCAL_RECOVERY_COORDINATION, "local_recovery_coordinator");
    register_local_capability(LocalCapability::LOCAL_VERIFICATION, "local_verification_engine");
    register_local_capability(LocalCapability::LOCAL_AUTHORITY_VALIDATION, "local_authority_validator");
    register_local_capability(LocalCapability::LOCAL_DECISION_MAKING, "local_decision_maker");

    running_ = true;
    threads_running_ = true;

    // Start background threads
    capability_check_thread_ = std::thread(&TecuaniIndependenceEngine::capability_check_thread_main, this);
    heartbeat_thread_ = std::thread(&TecuaniIndependenceEngine::heartbeat_thread_main, this);
    sync_thread_ = std::thread(&TecuaniIndependenceEngine::sync_thread_main, this);

    return true;
}


void TecuaniIndependenceEngine::shutdown() {
    if (!running_.exchange(false)) return;

    threads_running_ = false;
    threads_cv_.notify_all();

    if (capability_check_thread_.joinable()) {
        capability_check_thread_.join();
    }
    if (heartbeat_thread_.joinable()) {
        heartbeat_thread_.join();
    }
    if (sync_thread_.joinable()) {
        sync_thread_.join();
    }

    running_ = false;
}

std::string TecuaniIndependenceEngine::generate_operation_id() {
    std::random_device rd;
    std::mt19937_64 gen(rd());
    std::uniform_int_distribution<uint64_t> dist(0, UINT64_MAX);

    uint64_t part1 = dist(gen);
    uint64_t part2 = dist(gen);

    std::stringstream ss;
    ss << std::hex << std::setfill('0') << std::setw(16) << part1
       << std::setw(16) << part2;
    return ss.str();
}

bool TecuaniIndependenceEngine::connect_to_flowstation(const std::string& endpoint) {
    std::lock_guard<std::mutex> lock(fs_mutex_);

    if (!endpoint.empty()) {
        fs_endpoint_ = endpoint;
    }

    // In a real implementation, this would establish a TCP/WebSocket connection
    // For now, simulate successful connection
    fs_state_ = FlowStationConnectionState::CONNECTED;
    last_heartbeat_ms_ = std::chrono::duration_cast<std::chrono::milliseconds>(
        std::chrono::system_clock::now().time_since_epoch()).count();
    last_successful_communication_ms_ = last_heartbeat_ms_;
    consecutive_failures_ = 0;

    return true;
}

bool TecuaniIndependenceEngine::disconnect_from_flowstation() {
    std::lock_guard<std::mutex> lock(fs_mutex_);

    fs_state_ = FlowStationConnectionState::DISCONNECTED;
    stats_.flowstation_disconnects++;

    return true;
}

bool TecuaniIndependenceEngine::is_flowstation_connected() const {
    return fs_state_.load() == FlowStationConnectionState::CONNECTED;
}

FlowStationStatus TecuaniIndependenceEngine::get_flowstation_status() const {
    FlowStationStatus status;
    std::lock_guard<std::mutex> lock(fs_mutex_);

    status.state = fs_state_.load();
    status.last_heartbeat_ms = last_heartbeat_ms_;
    status.last_successful_communication_ms = last_successful_communication_ms_;
    status.consecutive_failures = consecutive_failures_;
    status.endpoint = fs_endpoint_;
    status.authenticated = (fs_state_.load() == FlowStationConnectionState::CONNECTED);

    return status;
}

bool TecuaniIndependenceEngine::register_local_capability(LocalCapability capability,
                                                           const std::string& implementation_name) {
    std::lock_guard<std::mutex> lock(capabilities_mutex_);

    LocalCapabilityStatus status;
    status.capability = capability;
    status.functional = true;
    status.last_verified_ms = std::chrono::duration_cast<std::chrono::milliseconds>(
        std::chrono::system_clock::now().time_since_epoch()).count();
    status.status_details = "Registered: " + implementation_name;
    status.failure_reason = "";

    capabilities_[capability] = status;
    return true;
}

bool TecuaniIndependenceEngine::verify_local_capability(LocalCapability capability) {
    std::lock_guard<std::mutex> lock(capabilities_mutex_);

    auto it = capabilities_.find(capability);
    if (it == capabilities_.end()) {
        return false;
    }

    // In a real implementation, this would run actual capability tests
    // For now, assume all registered capabilities are functional
    it->second.functional = true;
    it->second.last_verified_ms = std::chrono::duration_cast<std::chrono::milliseconds>(
        std::chrono::system_clock::now().time_since_epoch()).count();
    it->second.status_details = "Verified";
    it->second.failure_reason = "";

    return true;
}

LocalCapabilityStatus TecuaniIndependenceEngine::get_capability_status(
    LocalCapability capability) const {
    std::lock_guard<std::mutex> lock(capabilities_mutex_);

    auto it = capabilities_.find(capability);
    if (it == capabilities_.end()) {
        return LocalCapabilityStatus{};
    }
    return it->second;
}

std::vector<LocalCapabilityStatus> TecuaniIndependenceEngine::get_all_capability_status() const {
    std::lock_guard<std::mutex> lock(capabilities_mutex_);
    std::vector<LocalCapabilityStatus> result;
    for (const auto& [cap, status] : capabilities_) {
        result.push_back(status);
    }
    return result;
}

bool TecuaniIndependenceEngine::store_evidence_locally(const std::string& evidence_id,
                                                        const std::string& evidence_data) {
    std::lock_guard<std::mutex> lock(evidence_mutex_);

    local_evidence_[evidence_id] = evidence_data;
    stats_.local_evidence_stored++;

    // Queue sync operation
    queue_sync_operation("evidence", evidence_id + "|" + evidence_data);

    return true;
}

bool TecuaniIndependenceEngine::retrieve_evidence_locally(const std::string& evidence_id,
                                                           std::string& evidence_data) const {
    std::lock_guard<std::mutex> lock(evidence_mutex_);

    auto it = local_evidence_.find(evidence_id);
    if (it == local_evidence_.end()) {
        return false;
    }

    evidence_data = it->second;
    // Note: stats_ is mutable, but we can't modify it from const method
    // In real implementation, use mutable stats_ or separate counter
    return true;
}

std::vector<std::string> TecuaniIndependenceEngine::list_local_evidence() const {
    std::lock_guard<std::mutex> lock(evidence_mutex_);
    std::vector<std::string> result;
    for (const auto& [id, data] : local_evidence_) {
        result.push_back(id);
    }
    return result;
}

bool TecuaniIndependenceEngine::register_component_locally(const std::string& component_id,
                                                            const std::string& component_data) {
    std::lock_guard<std::mutex> lock(registry_mutex_);

    local_registry_[component_id] = component_data;
    stats_.local_registrations++;

    // Queue sync operation
    queue_sync_operation("registry", component_id + "|" + component_data);

    return true;
}

bool TecuaniIndependenceEngine::query_local_registry(const std::string& component_id,
                                                      std::string& component_data) const {
    std::lock_guard<std::mutex> lock(registry_mutex_);

    auto it = local_registry_.find(component_id);
    if (it == local_registry_.end()) {
        return false;
    }

    component_data = it->second;
    return true;
}

bool TecuaniIndependenceEngine::unregister_component_locally(const std::string& component_id) {
    std::lock_guard<std::mutex> lock(registry_mutex_);

    auto it = local_registry_.find(component_id);
    if (it == local_registry_.end()) {
        return false;
    }

    local_registry_.erase(it);

    // Queue sync operation
    queue_sync_operation("registry", "unregister|" + component_id);

    return true;
}

bool TecuaniIndependenceEngine::initiate_local_recovery(const std::string& target_id,
                                                         const std::string& recovery_params) {
    std::lock_guard<std::mutex> lock(recoveries_mutex_);

    std::string recovery_id = generate_operation_id();

    LocalRecovery recovery;
    recovery.recovery_id = recovery_id;
    recovery.target_id = target_id;
    recovery.params = recovery_params;
    recovery.status = "INITIATED";
    recovery.started_ms = std::chrono::duration_cast<std::chrono::milliseconds>(
        std::chrono::system_clock::now().time_since_epoch()).count();
    recovery.updated_ms = recovery.started_ms;

    local_recoveries_[recovery_id] = recovery;
    stats_.local_recoveries_initiated++;

    // Queue sync operation
    queue_sync_operation("recovery", recovery_id + "|" + target_id + "|" + recovery_params);

    return true;
}

bool TecuaniIndependenceEngine::get_local_recovery_status(const std::string& recovery_id,
                                                           std::string& status) const {
    std::lock_guard<std::mutex> lock(recoveries_mutex_);

    auto it = local_recoveries_.find(recovery_id);
    if (it == local_recoveries_.end()) {
        return false;
    }

    status = it->second.status;
    return true;
}

bool TecuaniIndependenceEngine::run_local_verification(const std::string& component_id,
                                                        const std::string& verification_params) {
    // In a real implementation, this would run local verification
    stats_.local_verifications_run++;
    return true;
}

bool TecuaniIndependenceEngine::validate_authority_locally(const std::string& authority_id,
                                                            const std::string& validation_params) {
    // In a real implementation, this would validate authority locally
    stats_.local_authority_validations++;
    return true;
}

bool TecuaniIndependenceEngine::make_local_decision(const std::string& decision_type,
                                                     const std::string& decision_params,
                                                     std::string& decision_result) {
    // In a real implementation, this would make local decisions
    decision_result = "LOCAL_DECISION_MADE";
    stats_.local_decisions_made++;
    return true;
}

bool TecuaniIndependenceEngine::sync_with_flowstation() {
    // Push local changes and pull remote changes
    bool push_ok = push_local_changes();
    bool pull_ok = pull_remote_changes();
    return push_ok && pull_ok;
}

bool TecuaniIndependenceEngine::push_local_changes() {
    std::lock_guard<std::mutex> lock(sync_mutex_);

    for (auto& op : pending_sync_) {
        if (!op.synced) {
            if (execute_sync_operation(op)) {
                op.synced = true;
                stats_.sync_operations++;
            } else {
                stats_.sync_failures++;
            }
        }
    }

    return true;
}

bool TecuaniIndependenceEngine::pull_remote_changes() {
    // In a real implementation, this would pull changes from FlowStation
    // For now, return true
    return true;
}

std::vector<std::string> TecuaniIndependenceEngine::get_pending_sync_operations() const {
    std::lock_guard<std::mutex> lock(sync_mutex_);
    std::vector<std::string> result;
    for (const auto& op : pending_sync_) {
        if (!op.synced) {
            result.push_back(op.operation_id + ": " + op.type);
        }
    }
    return result;
}

void TecuaniIndependenceEngine::on_flowstation_heartbeat() {
    std::lock_guard<std::mutex> lock(fs_mutex_);

    int64_t now = std::chrono::duration_cast<std::chrono::milliseconds>(
        std::chrono::system_clock::now().time_since_epoch()).count();

    last_heartbeat_ms_ = now;
    last_successful_communication_ms_ = now;
    consecutive_failures_ = 0;

    if (fs_state_.load() != FlowStationConnectionState::CONNECTED) {
        fs_state_ = FlowStationConnectionState::CONNECTED;
        stats_.flowstation_reconnects++;
    }
}

void TecuaniIndependenceEngine::on_flowstation_disconnect() {
    std::lock_guard<std::mutex> lock(fs_mutex_);

    fs_state_ = FlowStationConnectionState::DISCONNECTED;
    stats_.flowstation_disconnects++;
}

void TecuaniIndependenceEngine::on_flowstation_reconnect() {
    std::lock_guard<std::mutex> lock(fs_mutex_);

    fs_state_ = FlowStationConnectionState::RECONNECTING;
    stats_.flowstation_reconnects++;

    // Trigger sync
    threads_cv_.notify_all();
}

void TecuaniIndependenceEngine::capability_check_thread_main() {
    while (threads_running_) {
        std::unique_lock<std::mutex> lock(threads_mutex_);
        threads_cv_.wait_for(lock, config_.capability_check_interval,
                            [this] { return !threads_running_; });

        if (!threads_running_) break;

        // Check all capabilities
        std::lock_guard<std::mutex> cap_lock(capabilities_mutex_);
        for (auto& [cap, status] : capabilities_) {
            // In a real implementation, this would run actual health checks
            verify_local_capability(cap);
        }
    }
}

void TecuaniIndependenceEngine::heartbeat_thread_main() {
    while (threads_running_) {
        std::unique_lock<std::mutex> lock(threads_mutex_);
        threads_cv_.wait_for(lock, config_.heartbeat_interval,
                            [this] { return !threads_running_; });

        if (!threads_running_) break;

        check_flowstation_health();
    }
}

void TecuaniIndependenceEngine::sync_thread_main() {
    while (threads_running_) {
        std::unique_lock<std::mutex> lock(threads_mutex_);
        threads_cv_.wait_for(lock, std::chrono::seconds(30),
                            [this] { return !threads_running_; });

        if (!threads_running_) break;

        // Sync if connected
        if (fs_state_.load() == FlowStationConnectionState::CONNECTED) {
            sync_with_flowstation();
        }
    }
}

void TecuaniIndependenceEngine::check_flowstation_health() {
    std::lock_guard<std::mutex> lock(fs_mutex_);

    int64_t now = std::chrono::duration_cast<std::chrono::milliseconds>(
        std::chrono::system_clock::now().time_since_epoch()).count();

    int64_t time_since_heartbeat = now - last_heartbeat_ms_;

    if (fs_state_.load() == FlowStationConnectionState::CONNECTED) {
        if (time_since_heartbeat > config_.disconnected_threshold.count()) {
            fs_state_ = FlowStationConnectionState::DISCONNECTED;
            stats_.flowstation_disconnects++;
        } else if (time_since_heartbeat > config_.degraded_threshold.count()) {
            fs_state_ = FlowStationConnectionState::DEGRADED;
        }
    }
}

bool TecuaniIndependenceEngine::update_capability_status(LocalCapability capability,
                                                          bool functional,
                                                          const std::string& details,
                                                          const std::string& failure_reason) {
    std::lock_guard<std::mutex> lock(capabilities_mutex_);

    auto it = capabilities_.find(capability);
    if (it == capabilities_.end()) {
        return false;
    }

    it->second.functional = functional;
    it->second.last_verified_ms = std::chrono::duration_cast<std::chrono::milliseconds>(
        std::chrono::system_clock::now().time_since_epoch()).count();
    if (!details.empty()) it->second.status_details = details;
    if (!failure_reason.empty()) it->second.failure_reason = failure_reason;

    return true;
}

void TecuaniIndependenceEngine::queue_sync_operation(const std::string& type,
                                                      const std::string& payload) {
    std::lock_guard<std::mutex> lock(sync_mutex_);

    SyncOperation op;
    op.operation_id = generate_operation_id();
    op.type = type;
    op.payload = payload;
    op.created_ms = std::chrono::duration_cast<std::chrono::milliseconds>(
        std::chrono::system_clock::now().time_since_epoch()).count();
    op.synced = false;

    pending_sync_.push_back(op);
}

bool TecuaniIndependenceEngine::execute_sync_operation(const SyncOperation& op) {
    // In a real implementation, this would execute the sync operation
    // For now, simulate success
    return true;
}

TecuaniIndependenceEngine::Stats TecuaniIndependenceEngine::get_stats() const {
    Stats s;
    s.local_evidence_stored = stats_.local_evidence_stored.load();
    s.local_evidence_retrieved = stats_.local_evidence_retrieved.load();
    s.local_registrations = stats_.local_registrations.load();
    s.local_recoveries_initiated = stats_.local_recoveries_initiated.load();
    s.local_verifications_run = stats_.local_verifications_run.load();
    s.local_authority_validations = stats_.local_authority_validations.load();
    s.local_decisions_made = stats_.local_decisions_made.load();
    s.sync_operations = stats_.sync_operations.load();
    s.sync_failures = stats_.sync_failures.load();
    s.flowstation_disconnects = stats_.flowstation_disconnects.load();
    s.flowstation_reconnects = stats_.flowstation_reconnects.load();
    return s;
}

} // namespace mesh