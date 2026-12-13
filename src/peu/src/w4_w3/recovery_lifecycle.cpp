#include "recovery_lifecycle.hpp"
#include <random>
#include <fstream>
#include <filesystem>
#include <algorithm>
#include <iostream>
#include <cstring>

namespace mesh {

// ═══════════════════════════════════════════════════════════
// RECOVERY LIFECYCLE ENGINE IMPLEMENTATION
// ════════════════════════════════════════════════════════════

RecoveryLifecycleEngine::RecoveryLifecycleEngine(const Config& config)
    : config_(config), running_(false) {
    initialize_transition_rules();
}

RecoveryLifecycleEngine::~RecoveryLifecycleEngine() {
    shutdown();
}

void RecoveryLifecycleEngine::initialize_transition_rules() {
    // NORMAL -> SUSPECTED_FAILURE
    transition_rules_[RecoveryState::NORMAL] = {RecoveryState::SUSPECTED_FAILURE};

    // SUSPECTED_FAILURE -> FAILURE_VERIFICATION or NORMAL
    transition_rules_[RecoveryState::SUSPECTED_FAILURE] = {
        RecoveryState::FAILURE_VERIFICATION, RecoveryState::NORMAL
    };

    // FAILURE_VERIFICATION -> DEGRADED, UNAVAILABLE, or NORMAL
    transition_rules_[RecoveryState::FAILURE_VERIFICATION] = {
        RecoveryState::DEGRADED, RecoveryState::UNAVAILABLE, RecoveryState::NORMAL
    };

    // DEGRADED -> UNAVAILABLE, RECOVERY_REQUESTED, or NORMAL
    transition_rules_[RecoveryState::DEGRADED] = {
        RecoveryState::UNAVAILABLE, RecoveryState::RECOVERY_REQUESTED, RecoveryState::NORMAL
    };

    // UNAVAILABLE -> RECOVERY_REQUESTED
    transition_rules_[RecoveryState::UNAVAILABLE] = {RecoveryState::RECOVERY_REQUESTED};

    // RECOVERY_REQUESTED -> AUTHORIZATION_PENDING
    transition_rules_[RecoveryState::RECOVERY_REQUESTED] = {RecoveryState::AUTHORIZATION_PENDING};

    // AUTHORIZATION_PENDING -> RECOVERY_AUTHORIZED or DEGRADED/UNAVAILABLE (timeout)
    transition_rules_[RecoveryState::AUTHORIZATION_PENDING] = {
        RecoveryState::RECOVERY_AUTHORIZED, RecoveryState::DEGRADED, RecoveryState::UNAVAILABLE
    };

    // RECOVERY_AUTHORIZED -> RECOVERY_IN_PROGRESS
    transition_rules_[RecoveryState::RECOVERY_AUTHORIZED] = {RecoveryState::RECOVERY_IN_PROGRESS};

    // RECOVERY_IN_PROGRESS -> POST_RECOVERY_VALIDATION or RECOVERY_FAILED
    transition_rules_[RecoveryState::RECOVERY_IN_PROGRESS] = {
        RecoveryState::POST_RECOVERY_VALIDATION, RecoveryState::RECOVERY_FAILED
    };

    // POST_RECOVERY_VALIDATION -> RECOVERED or RECOVERY_FAILED
    transition_rules_[RecoveryState::POST_RECOVERY_VALIDATION] = {
        RecoveryState::RECOVERED, RecoveryState::RECOVERY_FAILED
    };

    // RECOVERED -> NORMAL
    transition_rules_[RecoveryState::RECOVERED] = {RecoveryState::NORMAL};

    // RECOVERY_FAILED -> QUARANTINED_OR_ESCALATED or RECOVERY_REQUESTED (retry)
    transition_rules_[RecoveryState::RECOVERY_FAILED] = {
        RecoveryState::QUARANTINED_OR_ESCALATED, RecoveryState::RECOVERY_REQUESTED
    };

    // QUARANTINED_OR_ESCALATED -> RECOVERY_REQUESTED (manual intervention)
    transition_rules_[RecoveryState::QUARANTINED_OR_ESCALATED] = {RecoveryState::RECOVERY_REQUESTED};
}

bool RecoveryLifecycleEngine::initialize() {
    std::filesystem::create_directories(config_.evidence_storage_path);
    load_recoveries();
    running_ = true;
    return true;
}

void RecoveryLifecycleEngine::shutdown() {
    running_ = false;

    // Save all recoveries
    {
        std::lock_guard<std::mutex> lock(recoveries_mutex_);
        for (const auto& [id, record] : recoveries_) {
            save_recovery(record);
        }
    }

    running_ = false;
}

std::string RecoveryLifecycleEngine::generate_recovery_id() {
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

bool RecoveryLifecycleEngine::validate_transition_internal(RecoveryState from, RecoveryState to) const {
    auto it = transition_rules_.find(from);
    if (it == transition_rules_.end()) {
        return false;
    }

    const auto& allowed = it->second;
    return std::find(allowed.begin(), allowed.end(), to) != allowed.end();
}

bool RecoveryLifecycleEngine::is_valid_transition(RecoveryState from, RecoveryState to) const {
    return validate_transition_internal(from, to);
}

bool RecoveryLifecycleEngine::validate_transition(RecoveryState from, RecoveryState to) const {
    return validate_transition_internal(from, to);
}

std::string RecoveryLifecycleEngine::record_failure(const std::string& target_id,
                                                     const std::string& component_id,
                                                     FailureClass failure_class,
                                                     const std::string& failure_evidence,
                                                     const std::string& correlation_id) {
    std::string recovery_id = generate_recovery_id();

    RecoveryRecord record;
    record.recovery_id = recovery_id;
    record.target_id = target_id;
    record.component_id = component_id;
    record.failure_class = failure_class;
    record.failure_evidence = failure_evidence;
    record.failure_timestamp_ms = std::chrono::duration_cast<std::chrono::milliseconds>(
        std::chrono::system_clock::now().time_since_epoch()).count();
    record.current_state = RecoveryState::SUSPECTED_FAILURE;
    record.state_entered_ms = std::chrono::duration_cast<std::chrono::milliseconds>(
        std::chrono::system_clock::now().time_since_epoch()).count();
    record.attempt_count = 0;
    record.max_attempts = config_.max_recovery_attempts;
    record.created_ms = std::chrono::duration_cast<std::chrono::milliseconds>(
        std::chrono::system_clock::now().time_since_epoch()).count();
    record.updated_ms = record.created_ms;
    record.is_quarantined = false;

    // Record initial transition
    record.transition_history.push_back({
        RecoveryState::NORMAL,
        RecoveryState::SUSPECTED_FAILURE,
        std::chrono::duration_cast<std::chrono::milliseconds>(
            std::chrono::system_clock::now().time_since_epoch()).count(),
        "Failure detected: " + failure_evidence,
        "",
        "system"
    });

    {
        std::lock_guard<std::mutex> lock(recoveries_mutex_);
        recoveries_[recovery_id] = std::move(record);
    }

    update_target_mapping(recovery_id, target_id);

    stats_.total_failures++;

    return recovery_id;
}

bool RecoveryLifecycleEngine::transition_state(const std::string& recovery_id,
                                                RecoveryState new_state,
                                                const std::string& trigger_evidence,
                                                const std::string& triggered_by) {
    std::lock_guard<std::mutex> lock(recoveries_mutex_);

    auto it = recoveries_.find(recovery_id);
    if (it == recoveries_.end()) {
        return false;
    }

    RecoveryRecord& record = it->second;

    if (!validate_transition_internal(record.current_state, new_state)) {
        return false;
    }

    RecoveryState old_state = record.current_state;
    record.current_state = new_state;
    record.state_entered_ms = std::chrono::duration_cast<std::chrono::milliseconds>(
        std::chrono::system_clock::now().time_since_epoch()).count();
    record.updated_ms = record.state_entered_ms;

    // Record transition
    record.transition_history.push_back({
        old_state,
        new_state,
        std::chrono::duration_cast<std::chrono::milliseconds>(
            std::chrono::system_clock::now().time_since_epoch()).count(),
        trigger_evidence,
        "",
        triggered_by
    });

    record.updated_ms = std::chrono::duration_cast<std::chrono::milliseconds>(
        std::chrono::system_clock::now().time_since_epoch()).count();

    // Handle special state transitions
    if (new_state == RecoveryState::RECOVERY_AUTHORIZED) {
        stats_.authorization_granted++;
    } else if (new_state == RecoveryState::AUTHORIZATION_PENDING) {
        // Authorization requested
    } else if (new_state == RecoveryState::RECOVERY_FAILED) {
        stats_.failed_recoveries++;
    } else if (new_state == RecoveryState::RECOVERED) {
        stats_.successful_recoveries++;
        stats_.total_recoveries++;
    } else if (new_state == RecoveryState::QUARANTINED_OR_ESCALATED) {
        stats_.quarantined++;
    }

    record.updated_ms = std::chrono::duration_cast<std::chrono::milliseconds>(
        std::chrono::system_clock::now().time_since_epoch()).count();

    return true;
}

bool RecoveryLifecycleEngine::request_authorization(const std::string& recovery_id,
                                                     const std::string& authorization_evidence,
                                                     const std::string& authorized_by) {
    std::lock_guard<std::mutex> lock(recoveries_mutex_);

    auto it = recoveries_.find(recovery_id);
    if (it == recoveries_.end()) {
        return false;
    }

    // Only allow authorization request from AUTHORIZATION_PENDING state
    if (it->second.current_state != RecoveryState::AUTHORIZATION_PENDING) {
        return false;
    }

    it->second.authorization_evidence = authorization_evidence;
    it->second.authorized_by = authorized_by;
    it->second.authorized_ms = std::chrono::duration_cast<std::chrono::milliseconds>(
        std::chrono::system_clock::now().time_since_epoch()).count();
    it->second.updated_ms = it->second.authorized_ms;

    return true;
}

bool RecoveryLifecycleEngine::grant_authorization(const std::string& recovery_id,
                                                   const std::string& authorization_evidence,
                                                   const std::string& authorized_by) {
    std::lock_guard<std::mutex> lock(recoveries_mutex_);

    auto it = recoveries_.find(recovery_id);
    if (it == recoveries_.end()) {
        return false;
    }

    if (it->second.current_state != RecoveryState::AUTHORIZATION_PENDING) {
        return false;
    }

    it->second.authorization_evidence = authorization_evidence;
    it->second.authorized_by = authorized_by;
    it->second.authorized_ms = std::chrono::duration_cast<std::chrono::milliseconds>(
        std::chrono::system_clock::now().time_since_epoch()).count();

    // Transition to RECOVERY_AUTHORIZED
    return transition_state(recovery_id, RecoveryState::RECOVERY_AUTHORIZED,
                           "Authorization granted by " + authorized_by, authorized_by);
}

bool RecoveryLifecycleEngine::reject_authorization(const std::string& recovery_id,
                                                    const std::string& reason) {
    std::lock_guard<std::mutex> lock(recoveries_mutex_);

    auto it = recoveries_.find(recovery_id);
    if (it == recoveries_.end()) {
        return false;
    }

    it->second.updated_ms = std::chrono::duration_cast<std::chrono::milliseconds>(
        std::chrono::system_clock::now().time_since_epoch()).count();

    stats_.authorization_denied++;

    // Transition back to DEGRADED or UNAVAILABLE
    return transition_state(recovery_id, RecoveryState::DEGRADED,
                           "Authorization rejected: " + reason, "system");
}

bool RecoveryLifecycleEngine::record_recovery_start(const std::string& recovery_id,
                                                     const std::string& recovery_action) {
    std::lock_guard<std::mutex> lock(recoveries_mutex_);

    auto it = recoveries_.find(recovery_id);
    if (it == recoveries_.end()) {
        return false;
    }

    if (it->second.current_state != RecoveryState::RECOVERY_AUTHORIZED) {
        return false;
    }

    it->second.recovery_action = recovery_action;
    it->second.recovery_started_ms = std::chrono::duration_cast<std::chrono::milliseconds>(
        std::chrono::system_clock::now().time_since_epoch()).count();
    it->second.current_state = RecoveryState::RECOVERY_IN_PROGRESS;
    it->second.state_entered_ms = std::chrono::duration_cast<std::chrono::milliseconds>(
        std::chrono::system_clock::now().time_since_epoch()).count();
    it->second.updated_ms = it->second.recovery_started_ms;

    return true;
}

bool RecoveryLifecycleEngine::record_recovery_completion(const std::string& recovery_id,
                                                          const std::string& outcome,
                                                          const std::string& evidence) {
    std::lock_guard<std::mutex> lock(recoveries_mutex_);

    auto it = recoveries_.find(recovery_id);
    if (it == recoveries_.end()) {
        return false;
    }

    it->second.recovery_outcome = outcome;
    it->second.recovery_evidence = evidence;
    it->second.recovery_completed_ms = std::chrono::duration_cast<std::chrono::milliseconds>(
        std::chrono::system_clock::now().time_since_epoch()).count();
    it->second.updated_ms = it->second.recovery_completed_ms;

    // Transition to POST_RECOVERY_VALIDATION
    return transition_state(recovery_id, RecoveryState::POST_RECOVERY_VALIDATION,
                           "Recovery completed: " + outcome, "recovery_engine");
}

bool RecoveryLifecycleEngine::record_validation_result(const std::string& recovery_id,
                                                        bool validated,
                                                        const std::string& result,
                                                        const std::string& evidence) {
    std::lock_guard<std::mutex> lock(recoveries_mutex_);

    auto it = recoveries_.find(recovery_id);
    if (it == recoveries_.end()) {
        return false;
    }

    it->second.post_recovery_validated = validated;
    it->second.validation_result = result;
    it->second.verification_evidence = evidence;
    it->second.validated_ms = std::chrono::duration_cast<std::chrono::milliseconds>(
        std::chrono::system_clock::now().time_since_epoch()).count();
    it->second.post_recovery_verified = validated;
    it->second.verification_evidence = evidence;

    if (validated) {
        it->second.post_recovery_validated = true;
        it->second.current_state = RecoveryState::RECOVERED;
        it->second.post_recovery_verified = true;
    } else {
        it->second.current_state = RecoveryState::RECOVERY_FAILED;
    }

    return true;
}

bool RecoveryLifecycleEngine::record_recovery_failure(const std::string& recovery_id,
                                                       const std::string& reason) {
    std::lock_guard<std::mutex> lock(recoveries_mutex_);

    auto it = recoveries_.find(recovery_id);
    if (it == recoveries_.end()) {
        return false;
    }

    it->second.failure_reason = reason;
    it->second.current_state = RecoveryState::RECOVERY_FAILED;
    it->second.state_entered_ms = std::chrono::duration_cast<std::chrono::milliseconds>(
        std::chrono::system_clock::now().time_since_epoch()).count();

    stats_.failed_recoveries++;

    return true;
}

bool RecoveryLifecycleEngine::quarantine(const std::string& recovery_id, const std::string& reason) {
    std::lock_guard<std::mutex> lock(recoveries_mutex_);

    auto it = recoveries_.find(recovery_id);
    if (it == recoveries_.end()) {
        return false;
    }

    it->second.is_quarantined = true;
    it->second.quarantine_reason = reason;
    it->second.current_state = RecoveryState::QUARANTINED_OR_ESCALATED;
    it->second.state_entered_ms = std::chrono::duration_cast<std::chrono::milliseconds>(
        std::chrono::system_clock::now().time_since_epoch()).count();

    stats_.quarantined++;

    return true;
}

std::optional<RecoveryRecord> RecoveryLifecycleEngine::get_recovery(
    const std::string& recovery_id) const {
    std::lock_guard<std::mutex> lock(recoveries_mutex_);

    auto it = recoveries_.find(recovery_id);
    if (it == recoveries_.end()) {
        return std::nullopt;
    }

    return it->second;
}

std::vector<RecoveryRecord> RecoveryLifecycleEngine::get_recoveries_by_target(
    const std::string& target_id) const {
    std::lock_guard<std::mutex> lock(target_map_mutex_);

    auto it = target_to_recoveries_.find(target_id);
    if (it == target_to_recoveries_.end()) {
        return {};
    }

    std::vector<RecoveryRecord> results;
    std::lock_guard<std::mutex> lock2(recoveries_mutex_);

    for (const auto& rid : it->second) {
        auto it_rec = recoveries_.find(rid);
        if (it_rec != recoveries_.end()) {
            results.push_back(it_rec->second);
        }
    }

    return results;
}

std::vector<RecoveryRecord> RecoveryLifecycleEngine::get_recoveries_by_state(
    RecoveryState state) const {
    std::lock_guard<std::mutex> lock(recoveries_mutex_);

    std::vector<RecoveryRecord> results;
    for (const auto& [id, record] : recoveries_) {
        if (record.current_state == state) {
            results.push_back(record);
        }
    }
    return results;
}

std::vector<RecoveryRecord> RecoveryLifecycleEngine::get_active_recoveries() const {
    std::lock_guard<std::mutex> lock(recoveries_mutex_);

    std::vector<RecoveryRecord> results;
    for (const auto& [id, record] : recoveries_) {
        if (record.current_state != RecoveryState::NORMAL &&
            record.current_state != RecoveryState::RECOVERED &&
            record.current_state != RecoveryState::RECOVERY_FAILED &&
            record.current_state != RecoveryState::QUARANTINED_OR_ESCALATED) {
            results.push_back(record);
        }
    }
    return results;
}

std::vector<RecoveryRecord> RecoveryLifecycleEngine::get_failed_recoveries() const {
    return get_recoveries_by_state(RecoveryState::RECOVERY_FAILED);
}

std::vector<RecoveryRecord> RecoveryLifecycleEngine::get_quarantined() const {
    return get_recoveries_by_state(RecoveryState::QUARANTINED_OR_ESCALATED);
}

bool RecoveryLifecycleEngine::can_attempt_recovery(const std::string& target_id) const {
    std::lock_guard<std::mutex> lock(target_map_mutex_);

    auto it = target_to_recoveries_.find(target_id);
    if (it == target_to_recoveries_.end()) {
        return true;  // No previous attempts
    }

    std::lock_guard<std::mutex> lock2(recoveries_mutex_);

    for (const auto& rid : it->second) {
        auto it_rec = recoveries_.find(rid);
        if (it_rec != recoveries_.end()) {
            const auto& record = it_rec->second;
            if (record.current_state == RecoveryState::RECOVERY_IN_PROGRESS ||
                record.current_state == RecoveryState::RECOVERY_AUTHORIZED ||
                record.current_state == RecoveryState::AUTHORIZATION_PENDING) {
                return false;  // Active recovery in progress
            }
            if (record.attempt_count >= record.max_attempts) {
                return false;  // Max attempts reached
            }
        }
    }

    return true;
}

uint32_t RecoveryLifecycleEngine::get_attempt_count(const std::string& target_id) const {
    std::lock_guard<std::mutex> lock(target_map_mutex_);

    auto it = target_to_recoveries_.find(target_id);
    if (it == target_to_recoveries_.end()) {
        return 0;
    }

    std::lock_guard<std::mutex> lock2(recoveries_mutex_);
    uint32_t count = 0;
    for (const auto& rid : it->second) {
        auto it_rec = recoveries_.find(rid);
        if (it_rec != recoveries_.end()) {
            if (it_rec->second.current_state != RecoveryState::NORMAL &&
                it_rec->second.current_state != RecoveryState::RECOVERED) {
                count++;
            }
        }
    }
    return count;
}

bool RecoveryLifecycleEngine::force_state(const std::string& recovery_id,
                                           RecoveryState state,
                                           const std::string& reason) {
    std::lock_guard<std::mutex> lock(recoveries_mutex_);

    auto it = recoveries_.find(recovery_id);
    if (it == recoveries_.end()) {
        return false;
    }

    it->second.current_state = state;
    it->second.state_entered_ms = std::chrono::duration_cast<std::chrono::milliseconds>(
        std::chrono::system_clock::now().time_since_epoch()).count();
    it->second.updated_ms = it->second.state_entered_ms;

    // Record forced transition
    it->second.transition_history.push_back({
        it->second.current_state,
        state,
        std::chrono::duration_cast<std::chrono::milliseconds>(
            std::chrono::system_clock::now().time_since_epoch()).count(),
        "FORCED: " + reason,
        "admin",
        "admin"
    });

    return true;
}

RecoveryLifecycleEngine::Stats RecoveryLifecycleEngine::get_stats() const {
    Stats s;
    s.total_failures = stats_.total_failures.load();
    s.total_recoveries = stats_.total_recoveries.load();
    s.successful_recoveries = stats_.successful_recoveries.load();
    s.failed_recoveries = stats_.failed_recoveries.load();
    s.quarantined = stats_.quarantined.load();
    s.authorization_granted = stats_.authorization_granted.load();
    s.authorization_denied = stats_.authorization_denied.load();
    return s;
}

void RecoveryLifecycleEngine::set_evidence_engine(std::shared_ptr<void> evidence_engine) {
    evidence_engine_ = evidence_engine;
}

void RecoveryLifecycleEngine::record_transition(RecoveryRecord& record,
                                                 RecoveryState from,
                                                 RecoveryState to,
                                                 const std::string& trigger_evidence,
                                                 const std::string& triggered_by) {
    record.transition_history.push_back({
        from, to,
        std::chrono::duration_cast<std::chrono::milliseconds>(
            std::chrono::system_clock::now().time_since_epoch()).count(),
        trigger_evidence,
        "",
        triggered_by
    });
}

void RecoveryLifecycleEngine::update_target_mapping(const std::string& recovery_id,
                                                     const std::string& target_id) {
    std::lock_guard<std::mutex> lock(target_map_mutex_);
    target_to_recoveries_[target_id].push_back(recovery_id);
}

void RecoveryLifecycleEngine::remove_target_mapping(const std::string& recovery_id,
                                                     const std::string& target_id) {
    std::lock_guard<std::mutex> lock(target_map_mutex_);
    auto it = target_to_recoveries_.find(target_id);
    if (it != target_to_recoveries_.end()) {
        auto& vec = it->second;
        vec.erase(std::remove(vec.begin(), vec.end(), recovery_id), vec.end());
        if (vec.empty()) {
            target_to_recoveries_.erase(it);
        }
    }
}

bool RecoveryLifecycleEngine::save_recovery(const RecoveryRecord& record) {
    // In a real implementation, this would persist to disk
    return true;
}

bool RecoveryLifecycleEngine::load_recoveries() {
    // In a real implementation, this would load from disk
    return true;
}

void RecoveryLifecycleEngine::record_evidence(const std::string& recovery_id,
                                               const std::string& event_type,
                                               const std::string& payload) {
    // Record evidence for the recovery
    // In a real implementation, this would call the evidence engine
}

} // namespace mesh