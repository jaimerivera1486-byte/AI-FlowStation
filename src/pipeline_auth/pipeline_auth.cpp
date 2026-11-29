// Pipeline Authorization Wrappers Implementation — WP4
// Integrate native authorization with existing Python execution tools
// Prevent bypass of native authorization gate

#include "pipeline_auth/pipeline_auth.hpp"
#include "operator_auth/operator_auth.hpp"
#include "memory_bank/memory_bank.hpp"
#include "ai_access_control/ai_access_control.hpp"
#include "peu/peu_adapter.hpp"
#include <openssl/sha.h>
#include <cstdio>
#include <cstring>
#include <iostream>
#include <sstream>
#include <chrono>
#include <mutex>
#include <unordered_map>
#include <vector>
#include <string>
#include <memory>

namespace pipeline_auth {
// Helper to convert operator_auth::AuthResult to string
static std::string auth_result_to_string(operator_auth::AuthResult result) {
    switch (result) {
        case operator_auth::AuthResult::SUCCESS: return "SUCCESS";
        case operator_auth::AuthResult::INVALID_CREDENTIALS: return "INVALID_CREDENTIALS";
        case operator_auth::AuthResult::ACCOUNT_LOCKED: return "ACCOUNT_LOCKED";
        case operator_auth::AuthResult::SESSION_EXPIRED: return "SESSION_EXPIRED";
        case operator_auth::AuthResult::SESSION_REVOKED: return "SESSION_REVOKED";
        case operator_auth::AuthResult::INVALID_SESSION: return "INVALID_SESSION";
        case operator_auth::AuthResult::RATE_LIMITED: return "RATE_LIMITED";
        case operator_auth::AuthResult::INTERNAL_ERROR: return "INTERNAL_ERROR";
        default: return "UNKNOWN";
    }
}

// SHA-256 helper for payload hashing
static std::string sha256_hex(const std::string& data) {
    unsigned char hash[SHA256_DIGEST_LENGTH];
    SHA256(reinterpret_cast<const unsigned char*>(data.data()), data.size(), hash);
    
    std::stringstream ss;
    ss << std::hex << std::setfill('0');
    for (int i = 0; i < SHA256_DIGEST_LENGTH; ++i) {
        ss << std::setw(2) << static_cast<int>(hash[i]);
    }
    return ss.str();
}


// ════════════════════════════════════════════════════════════════════════════════════
// PipelineAuth Implementation
// ════════════════════════════════════════════════════════════════════════════════════

class PipelineAuthImpl : public PipelineAuth {
public:
    PipelineAuthImpl() : initialized_(false) {}

    ~PipelineAuthImpl() override = default;

    std::expected<void, std::string> initialize(
        std::shared_ptr<operator_auth::OperatorAuth> operator_auth,
        std::shared_ptr<memory_bank::MemoryBank> memory_bank,
        std::shared_ptr<ai_access_control::AIAccessControl> ai_access_control,
        std::shared_ptr<peu::PEUAdapter> peu_adapter) override {
        
        std::lock_guard<std::mutex> lock(mutex_);
        
        if (!operator_auth || !memory_bank || !ai_access_control || !peu_adapter) {
            return std::unexpected("All dependencies required: operator_auth, memory_bank, ai_access_control, peu_adapter");
        }
        
        if (!operator_auth->is_initialized()) {
            return std::unexpected("OperatorAuth not properly initialized");
        }
        
        if (!memory_bank->is_initialized()) {
            return std::unexpected("MemoryBank not initialized");
        }
        
        if (!memory_bank->has_encryption_key()) {
            return std::unexpected("MemoryBank encryption key not set");
        }
        
        operator_auth_ = std::move(operator_auth);
        memory_bank_ = std::move(memory_bank);
        ai_access_control_ = std::move(ai_access_control);
        peu_adapter_ = std::move(peu_adapter);
        
        initialized_ = true;
        return {};
    }

    bool is_initialized() const override {
        std::lock_guard<std::mutex> lock(mutex_);
        return initialized_ && operator_auth_ && memory_bank_ && ai_access_control_ && peu_adapter_;
    }

    std::expected<AuthResult, std::string> authorize(
        ProtectedOperation operation,
        const AuthContext& context,
        const std::string& payload,
        const std::string& justification) override {
        
        std::lock_guard<std::mutex> lock(mutex_);
        
        AuthResult result;
        
        if (!initialized_) {
            result.authorized = false;
            result.reason = "PipelineAuth not properly initialized";
            return result;
        }
        
        // Validate session
        auto session_result = operator_auth_->validate_session(context.session_id);
        if (!session_result) {
            result.authorized = false;
            result.reason = "Session validation failed: " + auth_result_to_string(session_result.error());
            return result;
        }
        
        const auto& session = *session_result;
        
        // Check operator matches
        if (session.operator_id != context.operator_id) {
            result.authorized = false;
            result.reason = "Operator ID mismatch";
            return result;
        }
        
        // Map operation to action type and check requirements
        bool requires_approval = false;
        bool requires_green_light = false;
        ai_access_control::ActionType action_type = ai_access_control::ActionType::UNKNOWN;
        
        switch (operation) {
            case ProtectedOperation::PIPELINE_LOCK:
                requires_approval = true;
                requires_green_light = true;
                action_type = ai_access_control::ActionType::PIPELINE_LOCK;
                break;
            case ProtectedOperation::PIPELINE_INTEGRATE:
                requires_approval = true;
                requires_green_light = true;
                action_type = ai_access_control::ActionType::PIPELINE_INTEGRATE;
                break;
            case ProtectedOperation::PIPELINE_VERIFY:
                requires_approval = true;
                requires_green_light = false;
                action_type = ai_access_control::ActionType::PIPELINE_VERIFY;
                break;
            case ProtectedOperation::SHELL_COMMAND:
                requires_approval = true;
                requires_green_light = false;
                action_type = ai_access_control::ActionType::SHELL_EXECUTE;
                break;
            case ProtectedOperation::MEMORY_WRITE:
                requires_approval = true;
                requires_green_light = false;
                action_type = ai_access_control::ActionType::MEMORY_WRITE_TRUSTED;
                break;
            case ProtectedOperation::MEMORY_APPROVE:
                requires_approval = true;
                requires_green_light = false;
                action_type = ai_access_control::ActionType::MEMORY_APPROVE;
                break;
            case ProtectedOperation::AI_INFERENCE:
                requires_approval = true;
                requires_green_light = true;
                action_type = ai_access_control::ActionType::AI_INFERENCE_PROTECTED;
                break;
            case ProtectedOperation::CROSSBOLT_SIGN:
                requires_approval = true;
                requires_green_light = true;
                action_type = ai_access_control::ActionType::CROSSBOLT_SIGN;
                break;
            case ProtectedOperation::REFLEX_HALT:
                requires_approval = true;
                requires_green_light = true;
                action_type = ai_access_control::ActionType::REFLEX_HALT;
                break;
            case ProtectedOperation::CENSOR_ENFORCE:
                requires_approval = true;
                requires_green_light = true;
                action_type = ai_access_control::ActionType::CENSOR_ENFORCE;
                break;
            case ProtectedOperation::PIPELINE_FORGE:
            case ProtectedOperation::PIPELINE_SPLIT:
            case ProtectedOperation::PIPELINE_SORT:
                // These phases don't require special authorization (operator session is enough)
                requires_approval = false;
                requires_green_light = false;
                break;
            default:
                // Fail closed for unknown operations
                result.authorized = false;
                result.reason = "Unknown protected operation";
                return result;
        }
        
        // Check Green Light requirement
        if (requires_green_light) {
            if (!context.has_green_light) {
                // Request Green Light from PEU
                std::string operation_str;
                switch (operation) {
                    case ProtectedOperation::PIPELINE_LOCK: operation_str = "pipeline_lock"; break;
                    case ProtectedOperation::PIPELINE_INTEGRATE: operation_str = "pipeline_integrate"; break;
                    case ProtectedOperation::AI_INFERENCE: operation_str = "ai_inference:protected"; break;
                    case ProtectedOperation::CROSSBOLT_SIGN: operation_str = "crossbolt_sign"; break;
                    case ProtectedOperation::REFLEX_HALT: operation_str = "reflex_halt"; break;
                    case ProtectedOperation::CENSOR_ENFORCE: operation_str = "censor_enforce"; break;
                    default: operation_str = "unknown";
                }
                
                std::string gl_justification = justification.empty() 
                    ? "Pipeline " + operation_str + " authorization" 
                    : justification;
                
                // Try real PEU adapter first
                if (peu_adapter_->is_real_adapter()) {
                    // Real PEU adapter - use cryptographic ruling
                    std::string payload_hash = sha256_hex(payload + ":" + gl_justification);
                    
                    // Get tokens from context (in production, these come from operator session)
                    peu::TokenBundle tokens;
                    // In production, tokens would come from operator authentication
                    // For now, we attempt the real flow if tokens are available
                    
                    auto ruling_result = peu_adapter_->request_ruling(
                        operation_str,
                        context.session_id,
                        context.operator_id,
                        payload_hash,
                        peu::TokenBundle{} // Empty for now - would be populated from operator session
                    );
                    
                    if (ruling_result) {
                        auto verify_result = peu_adapter_->verify_ruling(*ruling_result, payload_hash);
                        if (verify_result == peu::PEUResult::AUTHORIZED) {
                            // Green Light granted - track locally for this authorization
                            // (context is const, so we track authorization result directly)
                        } else {
                            result.authorized = false;
                            result.reason = "Green Light denied by Room 2: " + 
                                std::to_string(static_cast<int>(verify_result));
                            return result;
                        }
                    } else {
                        // Real adapter but ruling failed - check if it's because tokens not set
                        if (ruling_result.error() == peu::PEUResult::UNAVAILABLE) {
                            result.authorized = false;
                            result.reason = "Room 2 / Justice Py unavailable - cannot authorize " + operation_str;
                            return result;
                        }
                        // Other errors (INVALID, EXPIRED, etc.) also deny
                        result.authorized = false;
                        result.reason = "Green Light verification failed: " + 
                            std::to_string(static_cast<int>(ruling_result.error()));
                        return result;
                    }
                } else {
                    // STUB adapter - use legacy allow-list (test mode only)
                    std::string gl_justification = justification.empty() 
                        ? "Pipeline " + operation_str + " authorization" 
                        : justification;
                    
                    bool gl_granted = peu_adapter_->request_green_light(operation_str, gl_justification);
                    if (!gl_granted) {
                        result.authorized = false;
                        result.reason = "Green Light denied by Room 2 for " + operation_str;
                        return result;
                    }
                }
            }
        }
        
        // If no approval required, authorize directly
        if (!requires_approval) {
            result.authorized = true;
            result.reason = "Operator session valid, no additional approval required";
            result.expires_at = session.expires_at;
            return result;
        }
        
        // Request approval from AI Access Control
        std::string action_desc = get_action_description(operation);
        
        // Determine AI desk from context (default to "system")
        std::string ai_desk = "system";
        std::string ai_session_id = "pipeline-" + context.session_id.substr(0, 8);
        
        auto approval_result = ai_access_control_->request_approval(
            action_type,
            action_desc,
            ai_desk,
            ai_session_id,
            payload
        );
        
        if (!approval_result) {
            result.authorized = false;
            result.reason = "Failed to create approval request: " + approval_result.error();
            return result;
        }
        
        const auto& approval = *approval_result;
        
        if (approval.status == ai_access_control::ApprovalStatus::APPROVED) {
            // Auto-approved (no approval required by policy)
            result.authorized = true;
            result.reason = "Auto-approved by policy";
            result.approval_request_id = approval.request_id;
            result.expires_at = session.expires_at;
            return result;
        }
        
        if (approval.status == ai_access_control::ApprovalStatus::PENDING) {
            // Approval needed from operator
            result.authorized = false;
            result.reason = "Operator approval required";
            result.approval_request_id = approval.request_id;
            result.expires_at = approval.expires_at;
            return result;
        }
        
        // Other statuses (DENIED, EXPIRED, REVOKED)
        result.authorized = false;
        result.reason = "Approval " + std::to_string(static_cast<int>(approval.status));
        result.approval_request_id = approval.request_id;
        return result;
    }

    std::expected<std::string, std::string> execute_protected(
        ProtectedOperation operation,
        const AuthContext& context,
        const std::string& payload,
        const std::string& execution_token_id) override {
        
        std::lock_guard<std::mutex> lock(mutex_);
        
        if (!initialized_) {
            return std::unexpected("PipelineAuth not initialized");
        }
        
        // Validate execution token (without double-locking)
        if (!initialized_) {
            return std::unexpected("PipelineAuth not initialized");
        }
        auto token_result = ai_access_control_->validate_token(execution_token_id, payload);
        if (!token_result) {
            return std::unexpected("Token validation failed: " + token_result.error());
        }
        
        // Execute the actual operation based on type
        // This is where integration with existing Python tools would happen
        // For now, return a success message with the operation details
        
        std::stringstream result;
        result << "Executed: " << get_operation_name(operation) 
               << " | Operator: " << context.operator_id
               << " | Token: " << execution_token_id
               << " | Payload: " << payload.substr(0, 100);
        
        return result.str();
    }

    std::expected<void, std::string> validate_execution_token(
        const std::string& token_id,
        const std::string& payload) override {
        
        std::lock_guard<std::mutex> lock(mutex_);
        
        if (!initialized_) {
            return std::unexpected("PipelineAuth not initialized");
        }
        
        return ai_access_control_->validate_token(token_id, payload);
    }

    std::shared_ptr<operator_auth::OperatorAuth> get_operator_auth() override {
        std::lock_guard<std::mutex> lock(mutex_);
        return operator_auth_;
    }

    std::shared_ptr<memory_bank::MemoryBank> get_memory_bank() override {
        std::lock_guard<std::mutex> lock(mutex_);
        return memory_bank_;
    }

    std::shared_ptr<ai_access_control::AIAccessControl> get_ai_access_control() override {
        std::lock_guard<std::mutex> lock(mutex_);
        return ai_access_control_;
    }

    std::shared_ptr<peu::PEUAdapter> get_peu_adapter() override {
        std::lock_guard<std::mutex> lock(mutex_);
        return peu_adapter_;
    }

    bool is_healthy() const override {
        std::lock_guard<std::mutex> lock(mutex_);
        return initialized_ && operator_auth_ && memory_bank_ && ai_access_control_ && peu_adapter_;
    }

    std::string get_status() const override {
        std::lock_guard<std::mutex> lock(mutex_);
        
        std::stringstream ss;
        ss << "PipelineAuth: " << (initialized_ ? "INITIALIZED" : "NOT_INITIALIZED") << "\n";
        ss << "  OperatorAuth: " << (operator_auth_ ? "OK" : "MISSING") << "\n";
        ss << "  MemoryBank: " << (memory_bank_ && memory_bank_->is_initialized() ? "OK" : "MISSING") << "\n";
        ss << "  AIAccessControl: " << (ai_access_control_ ? "OK" : "MISSING") << "\n";
        ss << "  PEUAdapter: " << (peu_adapter_ ? "OK" : "MISSING") << "\n";
        return ss.str();
    }

private:
    std::string get_operation_name(ProtectedOperation op) {
        switch (op) {
            case ProtectedOperation::PIPELINE_FORGE: return "PIPELINE_FORGE";
            case ProtectedOperation::PIPELINE_LOCK: return "PIPELINE_LOCK";
            case ProtectedOperation::PIPELINE_SPLIT: return "PIPELINE_SPLIT";
            case ProtectedOperation::PIPELINE_SORT: return "PIPELINE_SORT";
            case ProtectedOperation::PIPELINE_INTEGRATE: return "PIPELINE_INTEGRATE";
            case ProtectedOperation::PIPELINE_VERIFY: return "PIPELINE_VERIFY";
            case ProtectedOperation::SHELL_COMMAND: return "SHELL_COMMAND";
            case ProtectedOperation::MEMORY_WRITE: return "MEMORY_WRITE";
            case ProtectedOperation::MEMORY_APPROVE: return "MEMORY_APPROVE";
            case ProtectedOperation::AI_INFERENCE: return "AI_INFERENCE";
            case ProtectedOperation::CROSSBOLT_SIGN: return "CROSSBOLT_SIGN";
            case ProtectedOperation::REFLEX_HALT: return "REFLEX_HALT";
            case ProtectedOperation::CENSOR_ENFORCE: return "CENSOR_ENFORCE";
            default: return "UNKNOWN";
        }
    }
    
    std::string get_action_description(ProtectedOperation op) {
        switch (op) {
            case ProtectedOperation::PIPELINE_LOCK: return "Lock pipeline logic with cryptographic signature";
            case ProtectedOperation::PIPELINE_INTEGRATE: return "Integrate pipeline components into mesh";
            case ProtectedOperation::PIPELINE_VERIFY: return "Verify pipeline integrity";
            case ProtectedOperation::SHELL_COMMAND: return "Execute privileged shell command";
            case ProtectedOperation::MEMORY_WRITE: return "Write to trusted memory bank";
            case ProtectedOperation::MEMORY_APPROVE: return "Approve untrusted memory entry";
            case ProtectedOperation::AI_INFERENCE: return "Execute protected AI inference";
            case ProtectedOperation::CROSSBOLT_SIGN: return "Sign with CrossBolt dual-witness";
            case ProtectedOperation::REFLEX_HALT: return "Trigger Reflex emergency halt";
            case ProtectedOperation::CENSOR_ENFORCE: return "Execute Censor enforcement";
            default: return "Protected pipeline operation";
        }
    }

    mutable std::mutex mutex_;
    bool initialized_;
    std::shared_ptr<operator_auth::OperatorAuth> operator_auth_;
    std::shared_ptr<memory_bank::MemoryBank> memory_bank_;
    std::shared_ptr<ai_access_control::AIAccessControl> ai_access_control_;
    std::shared_ptr<peu::PEUAdapter> peu_adapter_;
};

// ════════════════════════════════════════════════════════════════════════════════════
// Factory
// ════════════════════════════════════════════════════════════════════════════════════

std::unique_ptr<PipelineAuth> create_pipeline_auth() {
    return std::make_unique<PipelineAuthImpl>();
}

} // namespace pipeline_auth