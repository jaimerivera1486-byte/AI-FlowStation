#pragma once

#ifndef AI_ACCESS_CONTROL_HPP
#define AI_ACCESS_CONTROL_HPP

#include <cstdint>
#include <string>
#include <vector>
#include <memory>
#include <chrono>
#include <expected>
#include <map>
#include <functional>

namespace ai_access_control {

// ============================================================================
// AI Access Control — WP3
// Operator approval governance for AI-generated action proposals
// AI requests permission; it cannot authorize itself
// ============================================================================

// -- Action Types --
enum class ActionType : uint8_t {
    UNKNOWN = 0,
    PIPELINE_LOCK = 1,          // LOCK phase operations
    PIPELINE_INTEGRATE = 2,     // INTEGRATE phase operations
    PIPELINE_VERIFY = 3,        // VERIFY phase operations
    SHELL_EXECUTE = 4,          // Privileged shell commands
    MEMORY_WRITE_TRUSTED = 5,   // Write to trusted memory
    MEMORY_APPROVE = 6,         // Approve untrusted memory
    AI_INFERENCE_PROTECTED = 7, // Protected AI inference (requires Green Light)
    CROSSBOLT_SIGN = 8,         // CrossBolt dual-witness signing
    REFLEX_HALT = 9,            // Reflex emergency halt
    CENSOR_ENFORCE = 10,        // Censor enforcement action
    CUSTOM = 255
};

// -- Approval Status --
enum class ApprovalStatus : uint8_t {
    PENDING = 0,        // Awaiting operator decision
    APPROVED = 1,       // Operator approved
    DENIED = 2,         // Operator denied
    EXPIRED = 3,        // Approval expired
    REVOKED = 4,        // Operator revoked after approval
    EXECUTED = 5,       // Action was executed
    FAILED = 6          // Execution failed
};

// -- Approval Request --
struct ApprovalRequest {
    std::string request_id;              // UUID
    ActionType action_type;              // Type of action requested
    std::string action_description;      // Human-readable description
    std::string ai_desk;                 // Requesting AI desk (e.g., "architect", "security")
    std::string ai_session_id;           // AI session ID
    std::string payload;                 // Serialized action parameters
    std::string payload_hash;            // SHA-256 of payload for integrity
    std::chrono::system_clock::time_point requested_at;
    std::chrono::system_clock::time_point expires_at;  // Must respond before this
    ApprovalStatus status = ApprovalStatus::PENDING;
    std::string decided_by;              // Operator ID who decided
    std::chrono::system_clock::time_point decided_at;
    std::string denial_reason;           // If denied
    uint32_t retry_count = 0;            // For replay detection
};

// -- Approval Decision --
struct ApprovalDecision {
    std::string request_id;
    bool approved;                       // true = approve, false = deny
    std::string operator_id;             // Deciding operator
    std::string reason;                  // Reason for decision
};

// -- Execution Token (granted after approval) --
struct ExecutionToken {
    std::string token_id;                // UUID
    std::string request_id;              // Original approval request
    std::string operator_id;             // Approving operator
    ActionType action_type;              // Action type
    std::string payload;                 // Original payload (verified)
    std::chrono::system_clock::time_point issued_at;
    std::chrono::system_clock::time_point expires_at;  // Short TTL (e.g., 5 min)
    std::string nonce;                   // One-time use nonce
    bool used = false;                   // Prevent replay
};

// -- Access Policy --
struct AccessPolicy {
    // Per-action-type policies
    struct ActionPolicy {
        bool requires_approval = true;           // Must have operator approval
        std::chrono::minutes approval_ttl = std::chrono::minutes(10);  // How long operator has to decide
        std::chrono::minutes execution_ttl = std::chrono::minutes(5);  // How long token is valid
        bool requires_green_light = false;       // Also needs Room 2 Green Light
        std::vector<std::string> allowed_operators;  // Empty = all operators
        std::vector<std::string> allowed_ai_desks;   // Empty = all AI desks
    };
    
    std::map<ActionType, ActionPolicy> policies;
    
    // Global settings
    bool fail_closed = true;                     // Deny on system failure
    std::chrono::seconds max_approval_age = std::chrono::hours(24);  // Max age for audit
};

// -- Audit Entry --
struct AuditEntry {
    std::string entry_id;
    std::chrono::system_clock::time_point timestamp;
    std::string operator_id;           // Empty if AI-initiated
    std::string ai_desk;
    ActionType action_type;
    std::string event;                 // "requested", "approved", "denied", "executed", "revoked", "expired"
    std::string request_id;
    std::string details;
    std::string payload_hash;
};

// -- Access Control Statistics --
struct AccessStats {
    uint64_t total_requests = 0;
    uint64_t approved = 0;
    uint64_t denied = 0;
    uint64_t expired = 0;
    uint64_t revoked = 0;
    uint64_t executed = 0;
    uint64_t replay_blocked = 0;
    uint64_t integrity_failures = 0;
};

// -- AI Access Control Interface --
class AIAccessControl {
public:
    virtual ~AIAccessControl() = default;

    // Initialize with policy
    virtual std::expected<void, std::string> initialize(const AccessPolicy& policy) = 0;

    // Request approval for an action
    virtual std::expected<ApprovalRequest, std::string> request_approval(
        ActionType action_type,
        const std::string& action_description,
        const std::string& ai_desk,
        const std::string& ai_session_id,
        const std::string& payload) = 0;

    // Operator decision
    virtual std::expected<void, std::string> decide(const ApprovalDecision& decision) = 0;

    // Check approval status
    virtual std::expected<ApprovalRequest, std::string> get_request(const std::string& request_id) = 0;

    // List pending requests
    virtual std::vector<ApprovalRequest> list_pending(const std::string& ai_desk = "") = 0;

    // Issue execution token (after approval)
    virtual std::expected<ExecutionToken, std::string> issue_token(const std::string& request_id) = 0;

    // Validate and consume execution token
    virtual std::expected<void, std::string> validate_token(const std::string& token_id,
                                                             const std::string& payload) = 0;

    // Revoke approval
    virtual std::expected<void, std::string> revoke_approval(const std::string& request_id,
                                                              const std::string& operator_id,
                                                              const std::string& reason) = 0;

    // Cleanup expired requests/tokens
    virtual std::expected<void, std::string> cleanup_expired() = 0;

    // Audit log
    virtual std::vector<AuditEntry> get_audit_log(size_t limit = 100,
                                                   const std::string& operator_id = "") = 0;

    // Statistics
    virtual AccessStats get_stats() = 0;

    // Policy
    virtual AccessPolicy get_policy() const = 0;
    virtual void update_policy(const AccessPolicy& policy) = 0;
};

// -- Factory --
std::unique_ptr<AIAccessControl> create_ai_access_control();

} // namespace ai_access_control

#endif // AI_ACCESS_CONTROL_HPP