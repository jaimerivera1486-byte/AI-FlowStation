#pragma once

#ifndef OPERATOR_AUTH_HPP
#define OPERATOR_AUTH_HPP

#include <cstdint>
#include <string>
#include <vector>
#include <memory>
#include <chrono>
#include <expected>
#include <mutex>
#include <map>

namespace operator_auth {

// ============================================================================
// Operator Authentication & Session Management — WP1
// PIN authentication, PBKDF2-HMAC-SHA256, session TTL, revocation, lockout
// ============================================================================

// -- Authentication Result --
enum class AuthResult : uint8_t {
    SUCCESS = 0,
    INVALID_CREDENTIALS = 1,
    ACCOUNT_LOCKED = 2,
    SESSION_EXPIRED = 3,
    SESSION_REVOKED = 4,
    INVALID_SESSION = 5,
    RATE_LIMITED = 6,
    INTERNAL_ERROR = 7
};

// -- Session State --
enum class SessionState : uint8_t {
    ACTIVE = 0,
    EXPIRED = 1,
    REVOKED = 2,
    LOCKED = 3
};

// -- Session Information --
struct SessionInfo {
    std::string session_id;
    std::string operator_id;
    std::chrono::system_clock::time_point created_at;
    std::chrono::system_clock::time_point expires_at;
    std::chrono::system_clock::time_point last_activity;
    SessionState state;
    std::string client_info;  // IP, user-agent, etc.
    uint32_t activity_count = 0;
};

// -- PIN Policy Configuration --
struct PinPolicy {
    size_t min_length = 6;
    size_t max_length = 12;
    bool require_digits = true;
    bool require_letters = false;
    bool require_special = false;
    uint32_t max_attempts = 5;
    std::chrono::minutes lockout_duration = std::chrono::minutes(15);
    std::chrono::hours session_ttl = std::chrono::hours(8);
    std::chrono::minutes idle_timeout = std::chrono::minutes(30);
    uint32_t pbkdf2_iterations = 260000;
};

// -- Authentication Statistics --
struct AuthStats {
    uint64_t total_attempts = 0;
    uint64_t successful_auths = 0;
    uint64_t failed_auths = 0;
    uint64_t locked_out = 0;
    uint64_t sessions_created = 0;
    uint64_t sessions_revoked = 0;
    uint64_t sessions_expired = 0;
};

// -- Operator Credentials (stored) --
struct StoredCredentials {
    std::string operator_id;
    std::string pin_hash;           // PBKDF2-HMAC-SHA256 hash
    std::string salt;               // Per-operator salt
    uint32_t iterations;            // PBKDF2 iterations used
    uint32_t failed_attempts = 0;
    std::chrono::system_clock::time_point last_failed_attempt;
    std::chrono::system_clock::time_point locked_until;
    bool is_locked = false;
    std::chrono::system_clock::time_point created_at;
    std::chrono::system_clock::time_point last_successful_auth;
};

// -- Operator Authentication Interface --
class OperatorAuth {
public:
    virtual ~OperatorAuth() = default;

    // Initialize with policy
    virtual std::expected<void, std::string> initialize(const PinPolicy& policy) = 0;

    // Credential management
    virtual std::expected<void, std::string> set_pin(const std::string& operator_id, 
                                                      const std::string& pin) = 0;
    virtual std::expected<void, std::string> change_pin(const std::string& operator_id,
                                                         const std::string& old_pin,
                                                         const std::string& new_pin) = 0;
    virtual std::expected<void, std::string> remove_operator(const std::string& operator_id) = 0;
    virtual bool operator_exists(const std::string& operator_id) const = 0;

    // Authentication
    virtual std::expected<SessionInfo, AuthResult> authenticate(const std::string& operator_id,
                                                                 const std::string& pin,
                                                                 const std::string& client_info = "") = 0;

    // Session management
    virtual std::expected<SessionInfo, AuthResult> validate_session(const std::string& session_id) = 0;
    virtual std::expected<void, AuthResult> refresh_session(const std::string& session_id) = 0;
    virtual std::expected<void, AuthResult> revoke_session(const std::string& session_id) = 0;
    virtual std::expected<void, AuthResult> revoke_all_sessions(const std::string& operator_id) = 0;
    virtual std::vector<SessionInfo> list_sessions(const std::string& operator_id = "") const = 0;

    // Cleanup
    virtual std::expected<void, std::string> cleanup_expired_sessions() = 0;
    virtual std::expected<void, std::string> cleanup_expired_lockouts() = 0;

    // Statistics & monitoring
    virtual AuthStats get_stats() const = 0;
    virtual std::expected<StoredCredentials, std::string> get_credentials(const std::string& operator_id) const = 0;

    // Policy
    virtual PinPolicy get_policy() const = 0;
    virtual void update_policy(const PinPolicy& policy) = 0;

    // Initialization status
    virtual bool is_initialized() const = 0;
};

// -- Factory --
std::unique_ptr<OperatorAuth> create_operator_auth();

} // namespace operator_auth

#endif // OPERATOR_AUTH_HPP