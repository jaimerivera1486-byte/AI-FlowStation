#pragma once

#ifndef PIPELINE_AUTH_HPP
#define PIPELINE_AUTH_HPP

#include <cstdint>
#include <string>
#include <vector>
#include <memory>
#include <chrono>
#include <expected>
#include <functional>

// Forward declarations for existing components
namespace operator_auth { class OperatorAuth; }
namespace memory_bank { class MemoryBank; }
namespace ai_access_control { class AIAccessControl; }
namespace peu { class PEUAdapter; }

namespace pipeline_auth {

// ============================================================================
// Pipeline Authorization Wrappers — WP4
// Integrate native authorization with existing Python execution tools
// Prevent bypass of native authorization gate
// ============================================================================

// -- Protected Operation Types --
enum class ProtectedOperation : uint8_t {
    NONE = 0,
    PIPELINE_FORGE = 1,         // FORGE phase
    PIPELINE_LOCK = 2,          // LOCK phase (requires Green Light)
    PIPELINE_SPLIT = 3,         // SPLIT phase
    PIPELINE_SORT = 4,          // SORT phase
    PIPELINE_INTEGRATE = 5,     // INTEGRATE phase (requires Green Light)
    PIPELINE_VERIFY = 6,        // VERIFY phase
    SHELL_COMMAND = 7,          // Shell command execution
    MEMORY_WRITE = 8,           // Memory bank write
    MEMORY_APPROVE = 9,         // Memory approval
    AI_INFERENCE = 10,          // AI inference request
    CROSSBOLT_SIGN = 11,        // CrossBolt signing
    REFLEX_HALT = 12,           // Reflex halt
    CENSOR_ENFORCE = 13         // Censor enforcement
};

// -- Authorization Context --
struct AuthContext {
    std::string operator_id;           // Authenticated operator
    std::string session_id;            // Active session ID
    std::string client_info;           // IP, user-agent, etc.
    std::chrono::system_clock::time_point authenticated_at;
    bool has_green_light = false;      // Room 2 Green Light granted
};

// -- Authorization Result --
struct AuthResult {
    bool authorized = false;
    std::string reason;
    std::string approval_request_id;   // If approval needed
    std::string execution_token_id;    // If authorized
    std::chrono::system_clock::time_point expires_at;
};

// -- Pipeline Authorization Interface --
class PipelineAuth {
public:
    virtual ~PipelineAuth() = default;

    // Initialize with required dependencies
    virtual std::expected<void, std::string> initialize(
        std::shared_ptr<operator_auth::OperatorAuth> operator_auth,
        std::shared_ptr<memory_bank::MemoryBank> memory_bank,
        std::shared_ptr<ai_access_control::AIAccessControl> ai_access_control,
        std::shared_ptr<peu::PEUAdapter> peu_adapter) = 0;

    // Check if initialized
    virtual bool is_initialized() const = 0;

    // Authorize a protected operation
    virtual std::expected<AuthResult, std::string> authorize(
        ProtectedOperation operation,
        const AuthContext& context,
        const std::string& payload = "",
        const std::string& justification = "") = 0;

    // Execute a protected operation (after authorization)
    virtual std::expected<std::string, std::string> execute_protected(
        ProtectedOperation operation,
        const AuthContext& context,
        const std::string& payload,
        const std::string& execution_token_id) = 0;

    // Validate execution token
    virtual std::expected<void, std::string> validate_execution_token(
        const std::string& token_id,
        const std::string& payload) = 0;

    // Get operator auth for session management
    virtual std::shared_ptr<operator_auth::OperatorAuth> get_operator_auth() = 0;
    virtual std::shared_ptr<memory_bank::MemoryBank> get_memory_bank() = 0;
    virtual std::shared_ptr<ai_access_control::AIAccessControl> get_ai_access_control() = 0;
    virtual std::shared_ptr<peu::PEUAdapter> get_peu_adapter() = 0;

    // Health check
    virtual bool is_healthy() const = 0;
    virtual std::string get_status() const = 0;
};

// -- Factory --
std::unique_ptr<PipelineAuth> create_pipeline_auth();

} // namespace pipeline_auth

#endif // PIPELINE_AUTH_HPP