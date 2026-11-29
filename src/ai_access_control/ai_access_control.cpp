// AI Access Control Implementation — WP3
// Operator approval governance for AI-generated action proposals
// AI requests permission; it cannot authorize itself

#include "ai_access_control/ai_access_control.hpp"
#include <openssl/evp.h>
#include <openssl/rand.h>
#include <cstdio>
#include <cstring>
#include <iostream>
#include <sstream>
#include <iomanip>
#include <algorithm>
#include <random>
#include <chrono>
#include <thread>
#include <mutex>
#include <map>
#include <unordered_map>
#include <vector>
#include <string>

namespace ai_access_control {

// ════════════════════════════════════════════════════════════════════════════════════
// Crypto Utilities
// ════════════════════════════════════════════════════════════════════════════════════

static std::string generate_id() {
    std::vector<unsigned char> bytes(16);
    RAND_bytes(bytes.data(), static_cast<int>(bytes.size()));
    
    std::stringstream ss;
    ss << std::hex << std::setfill('0');
    for (size_t i = 0; i < bytes.size(); ++i) {
        if (i == 4 || i == 6 || i == 8 || i == 10) ss << "-";
        ss << std::setw(2) << static_cast<int>(bytes[i]);
    }
    return ss.str();
}

static std::string generate_nonce(size_t length = 32) {
    std::vector<unsigned char> bytes(length);
    RAND_bytes(bytes.data(), static_cast<int>(bytes.size()));
    
    std::stringstream ss;
    ss << std::hex << std::setfill('0');
    for (unsigned char b : bytes) {
        ss << std::setw(2) << static_cast<int>(b);
    }
    return ss.str();
}

static std::string sha256_hex(const std::string& data) {
    EVP_MD_CTX* ctx = EVP_MD_CTX_new();
    unsigned char hash[32];
    unsigned int len = 0;
    
    EVP_DigestInit_ex(ctx, EVP_sha256(), nullptr);
    EVP_DigestUpdate(ctx, data.data(), data.size());
    EVP_DigestFinal_ex(ctx, hash, &len);
    EVP_MD_CTX_free(ctx);
    
    std::stringstream ss;
    ss << std::hex << std::setfill('0');
    for (unsigned int i = 0; i < len; ++i) {
        ss << std::setw(2) << static_cast<int>(hash[i]);
    }
    return ss.str();
}

[[maybe_unused]] static std::string to_iso8601(std::chrono::system_clock::time_point tp) {
    if (tp == std::chrono::system_clock::time_point{}) return "";
    auto time_t = std::chrono::system_clock::to_time_t(tp);
    std::stringstream ss;
    ss << std::put_time(std::gmtime(&time_t), "%Y-%m-%dT%H:%M:%SZ");
    return ss.str();
}

// ════════════════════════════════════════════════════════════════════════════════════
// AIAccessControl Implementation
// ════════════════════════════════════════════════════════════════════════════════════

class AIAccessControlImpl : public AIAccessControl {
public:
    AIAccessControlImpl() : policy_() {
        // Default policies
        initialize_default_policies();
    }

    ~AIAccessControlImpl() override = default;

    std::expected<void, std::string> initialize(const AccessPolicy& policy) override {
        std::lock_guard<std::mutex> lock(mutex_);
        
        // Start with defaults, then overlay provided policy
        AccessPolicy merged_policy;
        populate_default_policies(merged_policy); // Set defaults in merged_policy
        
        // Validate and overlay provided policies
        for (const auto& [action_type, action_policy] : policy.policies) {
            if (action_policy.approval_ttl.count() < 1 || action_policy.approval_ttl.count() > 1440) {
                return std::unexpected("Invalid approval_ttl for action " + std::to_string(static_cast<int>(action_type)));
            }
            if (action_policy.execution_ttl.count() < 1 || action_policy.execution_ttl.count() > 60) {
                return std::unexpected("Invalid execution_ttl for action " + std::to_string(static_cast<int>(action_type)));
            }
            merged_policy.policies[action_type] = action_policy;
        }
        
        // Overlay global settings
        merged_policy.fail_closed = policy.fail_closed;
        merged_policy.max_approval_age = policy.max_approval_age;
        
        policy_ = merged_policy;
        return {};
    }

    std::expected<ApprovalRequest, std::string> request_approval(
        ActionType action_type,
        const std::string& action_description,
        const std::string& ai_desk,
        const std::string& ai_session_id,
        const std::string& payload) override {
        
        std::lock_guard<std::mutex> lock(mutex_);
        
        // Check if action type is recognized
        auto policy_it = policy_.policies.find(action_type);
        if (policy_it == policy_.policies.end()) {
            // Unknown action type - use default restrictive policy
            return std::unexpected("Unknown action type: " + std::to_string(static_cast<int>(action_type)));
        }
        
        const auto& action_policy = policy_it->second;
        
        // Check if AI desk is allowed
        if (!action_policy.allowed_ai_desks.empty()) {
            bool allowed = false;
            for (const auto& desk : action_policy.allowed_ai_desks) {
                if (desk == ai_desk || desk == "*") { allowed = true; break; }
            }
            if (!allowed) {
                return std::unexpected("AI desk not authorized for this action: " + ai_desk);
            }
        }
        
        // Check if approval is required
        if (!action_policy.requires_approval) {
            // Auto-approve for non-protected actions
            ApprovalRequest request;
            request.request_id = generate_id();
            request.action_type = action_type;
            request.action_description = action_description;
            request.ai_desk = ai_desk;
            request.ai_session_id = ai_session_id;
            request.payload = payload;
            request.payload_hash = sha256_hex(payload);
            request.requested_at = std::chrono::system_clock::now();
            request.expires_at = request.requested_at + action_policy.approval_ttl;
            request.status = ApprovalStatus::APPROVED;
            request.decided_by = "SYSTEM_AUTO";
            request.decided_at = request.requested_at;
            
            requests_[request.request_id] = request;
            log_audit("", ai_desk, action_type, "auto_approved", request.request_id, "", request.payload_hash);
            stats_.total_requests++;
            stats_.approved++;
            
            return request;
        }
        
        // Create pending approval request
        ApprovalRequest request;
        request.request_id = generate_id();
        request.action_type = action_type;
        request.action_description = action_description;
        request.ai_desk = ai_desk;
        request.ai_session_id = ai_session_id;
        request.payload = payload;
        request.payload_hash = sha256_hex(payload);
        request.requested_at = std::chrono::system_clock::now();
        request.expires_at = request.requested_at + action_policy.approval_ttl;
        request.status = ApprovalStatus::PENDING;
        
        requests_[request.request_id] = request;
        log_audit("", ai_desk, action_type, "requested", request.request_id, "", request.payload_hash);
        stats_.total_requests++;
        
        return request;
    }

    std::expected<void, std::string> decide(const ApprovalDecision& decision) override {
        std::lock_guard<std::mutex> lock(mutex_);
        
        auto it = requests_.find(decision.request_id);
        if (it == requests_.end()) {
            return std::unexpected("Approval request not found: " + decision.request_id);
        }
        
        ApprovalRequest& request = it->second;
        auto now = std::chrono::system_clock::now();
        
        // Check if still pending
        if (request.status != ApprovalStatus::PENDING) {
            return std::unexpected("Request already decided: " + 
                std::to_string(static_cast<int>(request.status)));
        }
        
        // Check expiration
        if (now > request.expires_at) {
            request.status = ApprovalStatus::EXPIRED;
            stats_.expired++;
            log_audit(decision.operator_id, request.ai_desk, request.action_type, 
                     "expired", request.request_id, decision.reason, request.payload_hash);
            return std::unexpected("Approval request expired");
        }
        
        // Check operator authorization
        auto policy_it = policy_.policies.find(request.action_type);
        if (policy_it != policy_.policies.end()) {
            const auto& action_policy = policy_it->second;
            if (!action_policy.allowed_operators.empty()) {
                bool allowed = false;
                for (const auto& op : action_policy.allowed_operators) {
                    if (op == decision.operator_id || op == "*") { allowed = true; break; }
                }
                if (!allowed) {
                    return std::unexpected("Operator not authorized for this action: " + decision.operator_id);
                }
            }
        }
        
        if (decision.approved) {
            request.status = ApprovalStatus::APPROVED;
            stats_.approved++;
            log_audit(decision.operator_id, request.ai_desk, request.action_type,
                     "approved", request.request_id, decision.reason, request.payload_hash);
        } else {
            request.status = ApprovalStatus::DENIED;
            request.denial_reason = decision.reason;
            stats_.denied++;
            log_audit(decision.operator_id, request.ai_desk, request.action_type,
                     "denied", request.request_id, decision.reason, request.payload_hash);
        }
        
        request.decided_by = decision.operator_id;
        request.decided_at = now;
        
        return {};
    }

    std::expected<ApprovalRequest, std::string> get_request(const std::string& request_id) override {
        std::lock_guard<std::mutex> lock(mutex_);
        
        auto it = requests_.find(request_id);
        if (it == requests_.end()) {
            return std::unexpected("Request not found: " + request_id);
        }
        
        return it->second;
    }

    std::vector<ApprovalRequest> list_pending(const std::string& ai_desk) override {
        std::lock_guard<std::mutex> lock(mutex_);
        
        std::vector<ApprovalRequest> result;
        auto now = std::chrono::system_clock::now();
        
        for (const auto& [id, request] : requests_) {
            if (request.status == ApprovalStatus::PENDING) {
                // Check expiration
                if (now > request.expires_at) {
                    continue; // Will be cleaned up
                }
                if (ai_desk.empty() || request.ai_desk == ai_desk) {
                    result.push_back(request);
                }
            }
        }
        
        // Sort by requested_at (oldest first)
        std::sort(result.begin(), result.end(), 
                  [](const ApprovalRequest& a, const ApprovalRequest& b) {
                      return a.requested_at < b.requested_at;
                  });
        
        return result;
    }

    std::expected<ExecutionToken, std::string> issue_token(const std::string& request_id) override {
        std::lock_guard<std::mutex> lock(mutex_);
        
        auto it = requests_.find(request_id);
        if (it == requests_.end()) {
            return std::unexpected("Request not found: " + request_id);
        }
        
        ApprovalRequest& request = it->second;
        
        // Must be approved
        if (request.status != ApprovalStatus::APPROVED) {
            return std::unexpected("Request not approved: " + 
                std::to_string(static_cast<int>(request.status)));
        }
        
        // Check if already has a token (prevent multiple tokens per request)
        for (const auto& [id, token] : tokens_) {
            if (token.request_id == request_id && !token.used) {
                return std::unexpected("Token already issued for this request");
            }
        }
        
        // Check execution TTL
        auto policy_it = policy_.policies.find(request.action_type);
        auto execution_ttl = (policy_it != policy_.policies.end()) 
            ? policy_it->second.execution_ttl 
            : std::chrono::minutes(5);
        
        ExecutionToken token;
        token.token_id = generate_id();
        token.request_id = request_id;
        token.operator_id = request.decided_by;
        token.action_type = request.action_type;
        token.payload = request.payload;
        token.issued_at = std::chrono::system_clock::now();
        token.expires_at = token.issued_at + execution_ttl;
        token.nonce = generate_nonce();
        token.used = false;
        
        tokens_[token.token_id] = token;
        
        log_audit(token.operator_id, request.ai_desk, request.action_type,
                 "token_issued", request_id, "", request.payload_hash);
        
        return token;
    }

    std::expected<void, std::string> validate_token(const std::string& token_id,
                                                     const std::string& payload) override {
        std::lock_guard<std::mutex> lock(mutex_);
        
        auto it = tokens_.find(token_id);
        if (it == tokens_.end()) {
            stats_.replay_blocked++;
            return std::unexpected("Invalid token: " + token_id);
        }
        
        ExecutionToken& token = it->second;
        auto now = std::chrono::system_clock::now();
        
        // Check if already used (replay protection)
        if (token.used) {
            stats_.replay_blocked++;
            log_audit("", "", token.action_type, "replay_blocked", token.request_id, 
                     "Token already used", sha256_hex(payload));
            return std::unexpected("Token already used (replay attempt)");
        }
        
        // Check expiration
        if (now > token.expires_at) {
            log_audit("", "", token.action_type, "token_expired", token.request_id,
                     "Execution token expired", sha256_hex(payload));
            return std::unexpected("Token expired");
        }
        
        // Verify payload integrity
        std::string payload_hash = sha256_hex(payload);
        auto request_it = requests_.find(token.request_id);
        if (request_it == requests_.end() || request_it->second.payload_hash != payload_hash) {
            stats_.integrity_failures++;
            log_audit("", "", token.action_type, "integrity_failure", token.request_id,
                     "Payload hash mismatch", payload_hash);
            return std::unexpected("Payload integrity check failed");
        }
        
        // Mark as used
        token.used = true;
        stats_.executed++;
        
        // Update request status
        if (request_it != requests_.end()) {
            request_it->second.status = ApprovalStatus::EXECUTED;
        }
        
        log_audit(token.operator_id, "", token.action_type, "executed", token.request_id,
                 "", payload_hash);
        
        return {};
    }

    std::expected<void, std::string> revoke_approval(const std::string& request_id,
                                                      const std::string& operator_id,
                                                      const std::string& reason) override {
        std::lock_guard<std::mutex> lock(mutex_);
        
        auto it = requests_.find(request_id);
        if (it == requests_.end()) {
            return std::unexpected("Request not found: " + request_id);
        }
        
        ApprovalRequest& request = it->second;
        
        // Can only revoke if approved but not executed
        if (request.status != ApprovalStatus::APPROVED && 
            request.status != ApprovalStatus::PENDING) {
            return std::unexpected("Cannot revoke request in state: " + 
                std::to_string(static_cast<int>(request.status)));
        }
        
        request.status = ApprovalStatus::REVOKED;
        request.decided_by = operator_id;
        request.decided_at = std::chrono::system_clock::now();
        request.denial_reason = reason;
        
        // Also revoke any issued tokens
        for (auto& [id, token] : tokens_) {
            if (token.request_id == request_id && !token.used) {
                token.used = true; // Prevent future use
            }
        }
        
        stats_.revoked++;
        log_audit(operator_id, request.ai_desk, request.action_type,
                 "revoked", request_id, reason, request.payload_hash);
        
        return {};
    }

    std::expected<void, std::string> cleanup_expired() override {
        std::lock_guard<std::mutex> lock(mutex_);
        
        auto now = std::chrono::system_clock::now();
        size_t cleaned = 0;
        
        // Clean expired pending requests
        for (auto it = requests_.begin(); it != requests_.end(); ) {
            if (it->second.status == ApprovalStatus::PENDING && now > it->second.expires_at) {
                it->second.status = ApprovalStatus::EXPIRED;
                stats_.expired++;
                log_audit("", it->second.ai_desk, it->second.action_type,
                         "expired", it->second.request_id, "Approval timeout", it->second.payload_hash);
                ++it;
                cleaned++;
            } else {
                ++it;
            }
        }
        
        // Clean expired tokens
        for (auto it = tokens_.begin(); it != tokens_.end(); ) {
            if (now > it->second.expires_at) {
                it = tokens_.erase(it);
                cleaned++;
            } else {
                ++it;
            }
        }
        
        return {};
    }

    std::vector<AuditEntry> get_audit_log(size_t limit, const std::string& operator_id) override {
        std::lock_guard<std::mutex> lock(mutex_);
        
        std::vector<AuditEntry> result;
        
        // Iterate in reverse (newest first)
        for (auto it = audit_log_.rbegin(); it != audit_log_.rend() && result.size() < limit; ++it) {
            if (operator_id.empty() || it->operator_id == operator_id) {
                result.push_back(*it);
            }
        }
        
        return result;
    }

    AccessStats get_stats() override {
        std::lock_guard<std::mutex> lock(mutex_);
        return stats_;
    }

    AccessPolicy get_policy() const override {
        std::lock_guard<std::mutex> lock(mutex_);
        return policy_;
    }

    void update_policy(const AccessPolicy& policy) override {
        std::lock_guard<std::mutex> lock(mutex_);
        
        // Start with current policy, then overlay provided policy
        AccessPolicy merged_policy = policy_;
        
        // Validate and overlay provided policies
        for (const auto& [action_type, action_policy] : policy.policies) {
            if (action_policy.approval_ttl.count() < 1 || action_policy.approval_ttl.count() > 1440) return;
            if (action_policy.execution_ttl.count() < 1 || action_policy.execution_ttl.count() > 60) return;
            merged_policy.policies[action_type] = action_policy;
        }
        
        // Overlay global settings
        merged_policy.fail_closed = policy.fail_closed;
        merged_policy.max_approval_age = policy.max_approval_age;
        
        policy_ = merged_policy;
    }

private:
    static void populate_default_policies(AccessPolicy& policy) {
        // Pipeline LOCK - requires approval, Room 2 Green Light
        policy.policies[ActionType::PIPELINE_LOCK] = {
            true, std::chrono::minutes(10), std::chrono::minutes(5), true
        };
        
        // Pipeline INTEGRATE - requires approval, Room 2 Green Light
        policy.policies[ActionType::PIPELINE_INTEGRATE] = {
            true, std::chrono::minutes(10), std::chrono::minutes(5), true
        };
        
        // Pipeline VERIFY - requires approval
        policy.policies[ActionType::PIPELINE_VERIFY] = {
            true, std::chrono::minutes(10), std::chrono::minutes(5), false
        };
        
        // Shell execute - requires approval
        policy.policies[ActionType::SHELL_EXECUTE] = {
            true, std::chrono::minutes(5), std::chrono::minutes(2), false
        };
        
        // Memory write trusted - requires approval
        policy.policies[ActionType::MEMORY_WRITE_TRUSTED] = {
            true, std::chrono::minutes(10), std::chrono::minutes(5), false
        };
        
        // Memory approve - requires approval
        policy.policies[ActionType::MEMORY_APPROVE] = {
            true, std::chrono::minutes(10), std::chrono::minutes(5), false
        };
        
        // AI inference protected - requires approval + Green Light
        policy.policies[ActionType::AI_INFERENCE_PROTECTED] = {
            true, std::chrono::minutes(10), std::chrono::minutes(5), true
        };
        
        // CrossBolt sign - requires approval + Green Light
        policy.policies[ActionType::CROSSBOLT_SIGN] = {
            true, std::chrono::minutes(10), std::chrono::minutes(5), true
        };
        
        // Reflex halt - requires approval (emergency)
        policy.policies[ActionType::REFLEX_HALT] = {
            true, std::chrono::minutes(1), std::chrono::minutes(1), true
        };
        
        // Censor enforce - requires approval + Green Light
        policy.policies[ActionType::CENSOR_ENFORCE] = {
            true, std::chrono::minutes(5), std::chrono::minutes(2), true
        };
        
        policy.fail_closed = true;
        policy.max_approval_age = std::chrono::hours(24);
    }

    void initialize_default_policies() {
        populate_default_policies(policy_);
    }

    void log_audit(const std::string& operator_id,
                   const std::string& ai_desk,
                   ActionType action_type,
                   const std::string& event,
                   const std::string& request_id,
                   const std::string& details,
                   const std::string& payload_hash) {
        
        AuditEntry entry;
        entry.entry_id = generate_id();
        entry.timestamp = std::chrono::system_clock::now();
        entry.operator_id = operator_id;
        entry.ai_desk = ai_desk;
        entry.action_type = action_type;
        entry.event = event;
        entry.request_id = request_id;
        entry.details = details;
        entry.payload_hash = payload_hash;
        
        audit_log_.push_back(std::move(entry));
        
        // Trim audit log if too large (keep last 10000 entries)
        if (audit_log_.size() > 10000) {
            audit_log_.erase(audit_log_.begin(), audit_log_.begin() + (audit_log_.size() - 10000));
        }
    }

    AccessPolicy policy_;
    mutable std::mutex mutex_;
    std::unordered_map<std::string, ApprovalRequest> requests_;
    std::unordered_map<std::string, ExecutionToken> tokens_;
    std::vector<AuditEntry> audit_log_;
    AccessStats stats_;
};

// ════════════════════════════════════════════════════════════════════════════════════
// Factory
// ════════════════════════════════════════════════════════════════════════════════════

std::unique_ptr<AIAccessControl> create_ai_access_control() {
    return std::make_unique<AIAccessControlImpl>();
}

} // namespace ai_access_control