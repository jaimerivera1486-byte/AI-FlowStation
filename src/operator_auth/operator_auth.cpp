// Operator Authentication Implementation — WP1
// PIN authentication, PBKDF2-HMAC-SHA256, session TTL, revocation, lockout

#include "operator_auth/operator_auth.hpp"
#include <openssl/evp.h>
#include <openssl/rand.h>
#include <openssl/kdf.h>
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

namespace operator_auth {

// ════════════════════════════════════════════════════════════════════════════════════
// Crypto Utilities
// ════════════════════════════════════════════════════════════════════════════════════

static std::string generate_salt(size_t length = 32) {
    std::vector<unsigned char> salt(length);
    if (RAND_bytes(salt.data(), static_cast<int>(length)) != 1) {
        // Fallback to time-based randomness if RAND_bytes fails
        std::random_device rd;
        std::mt19937_64 gen(rd());
        std::uniform_int_distribution<unsigned char> dist(0, 255);
        for (size_t i = 0; i < length; ++i) {
            salt[i] = dist(gen);
        }
    }
    
    std::stringstream ss;
    ss << std::hex << std::setfill('0');
    for (unsigned char b : salt) {
        ss << std::setw(2) << static_cast<int>(b);
    }
    return ss.str();
}

static std::string hex_encode(const std::vector<unsigned char>& data) {
    std::stringstream ss;
    ss << std::hex << std::setfill('0');
    for (unsigned char b : data) {
        ss << std::setw(2) << static_cast<int>(b);
    }
    return ss.str();
}

static std::vector<unsigned char> hex_decode(const std::string& hex) {
    std::vector<unsigned char> data;
    data.reserve(hex.length() / 2);
    for (size_t i = 0; i < hex.length(); i += 2) {
        std::string byte_str = hex.substr(i, 2);
        data.push_back(static_cast<unsigned char>(std::stoul(byte_str, nullptr, 16)));
    }
    return data;
}

static bool constant_time_compare(const std::string& a, const std::string& b) {
    if (a.length() != b.length()) return false;
    int result = 0;
    for (size_t i = 0; i < a.length(); ++i) {
        result |= a[i] ^ b[i];
    }
    return result == 0;
}

static std::string pbkdf2_sha256(const std::string& password, const std::string& salt, uint32_t iterations) {
    std::vector<unsigned char> key(32); // 256 bits
    auto salt_bytes = hex_decode(salt);
    
    if (PKCS5_PBKDF2_HMAC(password.c_str(), static_cast<int>(password.length()),
                          salt_bytes.data(), static_cast<int>(salt_bytes.size()),
                          static_cast<int>(iterations), EVP_sha256(),
                          static_cast<int>(key.size()), key.data()) != 1) {
        return "";
    }
    
    return hex_encode(key);
}

static std::string generate_session_id() {
    std::vector<unsigned char> bytes(32);
    RAND_bytes(bytes.data(), static_cast<int>(bytes.size()));
    return hex_encode(bytes);
}

// ═════════════════════════════════════════════════════════════════════════════════════
// OperatorAuth Implementation
// ════════════════════════════════════════════════════════════════════════════════════

class OperatorAuthImpl : public OperatorAuth {
public:
    OperatorAuthImpl() : policy_(), initialized_(false) {
        policy_.pbkdf2_iterations = 0; // 0 = not initialized
    }

    ~OperatorAuthImpl() override = default;

    std::expected<void, std::string> initialize(const PinPolicy& policy) override {
        std::lock_guard<std::mutex> lock(mutex_);
        
        // Validate policy
        if (policy.min_length < 4 || policy.min_length > 64) {
            return std::unexpected("Invalid min_length: must be 4-64");
        }
        if (policy.max_length < policy.min_length || policy.max_length > 128) {
            return std::unexpected("Invalid max_length");
        }
        if (policy.max_attempts == 0 || policy.max_attempts > 100) {
            return std::unexpected("Invalid max_attempts: must be 1-100");
        }
        if (policy.lockout_duration.count() < 1 || policy.lockout_duration.count() > 1440) {
            return std::unexpected("Invalid lockout_duration: must be 1-1440 minutes");
        }
        if (policy.session_ttl.count() < 1 || policy.session_ttl.count() > 168) {
            return std::unexpected("Invalid session_ttl: must be 1-168 hours");
        }
        if (policy.idle_timeout.count() < 1 || policy.idle_timeout.count() > policy.session_ttl.count() * 60) {
            return std::unexpected("Invalid idle_timeout");
        }
        if (policy.pbkdf2_iterations < 100000 || policy.pbkdf2_iterations > 1000000) {
            return std::unexpected("Invalid pbkdf2_iterations: must be 100000-1000000");
        }
        
        policy_ = policy;
        initialized_ = true;
        return {};
    }

    std::expected<void, std::string> set_pin(const std::string& operator_id, const std::string& pin) override {
        std::lock_guard<std::mutex> lock(mutex_);
        
        // Validate PIN against policy
        auto validation = validate_pin(pin);
        if (!validation) {
            return std::unexpected(validation.error());
        }
        
        // Generate salt and hash
        std::string salt = generate_salt();
        std::string pin_hash = pbkdf2_sha256(pin, salt, policy_.pbkdf2_iterations);
        if (pin_hash.empty()) {
            return std::unexpected("Failed to hash PIN");
        }
        
        auto now = std::chrono::system_clock::now();
        StoredCredentials creds;
        creds.operator_id = operator_id;
        creds.pin_hash = pin_hash;
        creds.salt = salt;
        creds.iterations = policy_.pbkdf2_iterations;
        creds.failed_attempts = 0;
        creds.is_locked = false;
        creds.created_at = now;
        creds.last_successful_auth = now;
        
        credentials_[operator_id] = std::move(creds);
        return {};
    }

    std::expected<void, std::string> change_pin(const std::string& operator_id,
                                                 const std::string& old_pin,
                                                 const std::string& new_pin) override {
        std::lock_guard<std::mutex> lock(mutex_);
        
        auto it = credentials_.find(operator_id);
        if (it == credentials_.end()) {
            return std::unexpected("Operator not found");
        }
        
        // Verify old PIN
        std::string old_hash = pbkdf2_sha256(old_pin, it->second.salt, it->second.iterations);
        if (!constant_time_compare(old_hash, it->second.pin_hash)) {
            stats_.failed_auths++;
            return std::unexpected("Invalid current PIN");
        }
        
        // Validate new PIN
        auto validation = validate_pin(new_pin);
        if (!validation) {
            return std::unexpected(validation.error());
        }
        
        // Generate new salt and hash
        std::string new_salt = generate_salt();
        std::string new_hash = pbkdf2_sha256(new_pin, new_salt, policy_.pbkdf2_iterations);
        if (new_hash.empty()) {
            return std::unexpected("Failed to hash new PIN");
        }
        
        it->second.pin_hash = new_hash;
        it->second.salt = new_salt;
        it->second.iterations = policy_.pbkdf2_iterations;
        it->second.last_successful_auth = std::chrono::system_clock::now();
        
        return {};
    }

    std::expected<void, std::string> remove_operator(const std::string& operator_id) override {
        std::lock_guard<std::mutex> lock(mutex_);
        
        // Revoke all sessions for this operator
        revoke_all_sessions_impl(operator_id);
        
        // Remove credentials
        credentials_.erase(operator_id);
        return {};
    }

    bool operator_exists(const std::string& operator_id) const override {
        std::lock_guard<std::mutex> lock(mutex_);
        return credentials_.find(operator_id) != credentials_.end();
    }

    std::expected<SessionInfo, AuthResult> authenticate(const std::string& operator_id,
                                                         const std::string& pin,
                                                         const std::string& client_info) override {
        std::lock_guard<std::mutex> lock(mutex_);
        
        stats_.total_attempts++;
        
        auto it = credentials_.find(operator_id);
        if (it == credentials_.end()) {
            stats_.failed_auths++;
            return std::unexpected(AuthResult::INVALID_CREDENTIALS);
        }
        
        auto& creds = it->second;
        auto now = std::chrono::system_clock::now();
        
        // Check if locked
        if (creds.is_locked) {
            if (now < creds.locked_until) {
                stats_.locked_out++;
                return std::unexpected(AuthResult::ACCOUNT_LOCKED);
            } else {
                // Lockout expired, reset
                creds.is_locked = false;
                creds.failed_attempts = 0;
            }
        }
        
        // Verify PIN
        std::string pin_hash = pbkdf2_sha256(pin, creds.salt, creds.iterations);
        if (pin_hash.empty() || !constant_time_compare(pin_hash, creds.pin_hash)) {
            // Increment failed attempts
            creds.failed_attempts++;
            creds.last_failed_attempt = now;
            stats_.failed_auths++;
            
            // Check if should lock
            if (creds.failed_attempts >= policy_.max_attempts) {
                creds.is_locked = true;
                creds.locked_until = now + policy_.lockout_duration;
                stats_.locked_out++;
                return std::unexpected(AuthResult::ACCOUNT_LOCKED);
            }
            
            return std::unexpected(AuthResult::INVALID_CREDENTIALS);
        }
        
        // Success - create session
        creds.failed_attempts = 0;
        creds.is_locked = false;
        creds.last_successful_auth = now;
        
        SessionInfo session;
        session.session_id = generate_session_id();
        session.operator_id = operator_id;
        session.created_at = now;
        session.expires_at = now + policy_.session_ttl;
        session.last_activity = now;
        session.state = SessionState::ACTIVE;
        session.client_info = client_info;
        session.activity_count = 1;
        
        sessions_[session.session_id] = session;
        stats_.successful_auths++;
        stats_.sessions_created++;
        
        return session;
    }

    std::expected<SessionInfo, AuthResult> validate_session(const std::string& session_id) override {
        std::lock_guard<std::mutex> lock(mutex_);
        
        auto it = sessions_.find(session_id);
        if (it == sessions_.end()) {
            return std::unexpected(AuthResult::INVALID_SESSION);
        }
        
        auto& session = it->second;
        auto now = std::chrono::system_clock::now();
        
        // Check session state
        if (session.state == SessionState::REVOKED) {
            return std::unexpected(AuthResult::SESSION_REVOKED);
        }
        if (session.state == SessionState::LOCKED) {
            return std::unexpected(AuthResult::SESSION_REVOKED);
        }
        
        // Check expiration
        if (now > session.expires_at) {
            session.state = SessionState::EXPIRED;
            stats_.sessions_expired++;
            return std::unexpected(AuthResult::SESSION_EXPIRED);
        }
        
        // Check idle timeout
        auto idle_duration = std::chrono::duration_cast<std::chrono::minutes>(now - session.last_activity);
        if (idle_duration >= policy_.idle_timeout) {
            session.state = SessionState::EXPIRED;
            stats_.sessions_expired++;
            return std::unexpected(AuthResult::SESSION_EXPIRED);
        }
        
        // Update activity
        session.last_activity = now;
        session.activity_count++;
        
        return session;
    }

    std::expected<void, AuthResult> refresh_session(const std::string& session_id) override {
        std::lock_guard<std::mutex> lock(mutex_);
        
        auto it = sessions_.find(session_id);
        if (it == sessions_.end()) {
            return std::unexpected(AuthResult::INVALID_SESSION);
        }
        
        auto& session = it->second;
        auto now = std::chrono::system_clock::now();
        
        if (session.state != SessionState::ACTIVE) {
            return std::unexpected(AuthResult::SESSION_REVOKED);
        }
        
        // Extend expiration
        session.expires_at = now + policy_.session_ttl;
        session.last_activity = now;
        
        return {};
    }

    std::expected<void, AuthResult> revoke_session(const std::string& session_id) override {
        std::lock_guard<std::mutex> lock(mutex_);
        return revoke_session_impl(session_id);
    }

    std::expected<void, AuthResult> revoke_all_sessions(const std::string& operator_id) override {
        std::lock_guard<std::mutex> lock(mutex_);
        return revoke_all_sessions_impl(operator_id);
    }

    std::vector<SessionInfo> list_sessions(const std::string& operator_id) const override {
        std::lock_guard<std::mutex> lock(mutex_);
        std::vector<SessionInfo> result;
        
        for (const auto& [id, session] : sessions_) {
            if (operator_id.empty() || session.operator_id == operator_id) {
                result.push_back(session);
            }
        }
        return result;
    }

    std::expected<void, std::string> cleanup_expired_sessions() override {
        std::lock_guard<std::mutex> lock(mutex_);
        
        auto now = std::chrono::system_clock::now();
        size_t cleaned = 0;
        
        for (auto it = sessions_.begin(); it != sessions_.end(); ) {
            if (it->second.state == SessionState::EXPIRED || 
                it->second.state == SessionState::REVOKED ||
                now > it->second.expires_at) {
                it = sessions_.erase(it);
                cleaned++;
            } else {
                ++it;
            }
        }
        
        return {};
    }

    std::expected<void, std::string> cleanup_expired_lockouts() override {
        std::lock_guard<std::mutex> lock(mutex_);
        
        auto now = std::chrono::system_clock::now();
        
        for (auto& [id, creds] : credentials_) {
            if (creds.is_locked && now >= creds.locked_until) {
                creds.is_locked = false;
                creds.failed_attempts = 0;
            }
        }
        
        return {};
    }

    AuthStats get_stats() const override {
        std::lock_guard<std::mutex> lock(mutex_);
        return stats_;
    }

    std::expected<StoredCredentials, std::string> get_credentials(const std::string& operator_id) const override {
        std::lock_guard<std::mutex> lock(mutex_);
        
        auto it = credentials_.find(operator_id);
        if (it == credentials_.end()) {
            return std::unexpected("Operator not found");
        }
        
        // Return copy without sensitive operations
        return it->second;
    }

    PinPolicy get_policy() const override {
        std::lock_guard<std::mutex> lock(mutex_);
        return policy_;
    }

    void update_policy(const PinPolicy& policy) override {
        std::lock_guard<std::mutex> lock(mutex_);
        
        // Validate policy (same as initialize)
        if (policy.min_length < 4 || policy.min_length > 64) return;
        if (policy.max_length < policy.min_length || policy.max_length > 128) return;
        if (policy.max_attempts == 0 || policy.max_attempts > 100) return;
        if (policy.lockout_duration.count() < 1 || policy.lockout_duration.count() > 1440) return;
        if (policy.session_ttl.count() < 1 || policy.session_ttl.count() > 168) return;
        if (policy.idle_timeout.count() < 1 || policy.idle_timeout.count() > policy.session_ttl.count() * 60) return;
        if (policy.pbkdf2_iterations < 100000 || policy.pbkdf2_iterations > 1000000) return;
        
        policy_ = policy;
    }

    bool is_initialized() const override {
        std::lock_guard<std::mutex> lock(mutex_);
        return initialized_;
    }

private:
    std::expected<void, std::string> validate_pin(const std::string& pin) const {
        if (pin.length() < policy_.min_length) {
            return std::unexpected("PIN too short (minimum " + std::to_string(policy_.min_length) + " characters)");
        }
        if (pin.length() > policy_.max_length) {
            return std::unexpected("PIN too long (maximum " + std::to_string(policy_.max_length) + " characters)");
        }
        
        if (policy_.require_digits) {
            bool has_digit = false;
            for (char c : pin) {
                if (c >= '0' && c <= '9') { has_digit = true; break; }
            }
            if (!has_digit) {
                return std::unexpected("PIN must contain at least one digit");
            }
        }
        
        if (policy_.require_letters) {
            bool has_letter = false;
            for (char c : pin) {
                if ((c >= 'a' && c <= 'z') || (c >= 'A' && c <= 'Z')) { has_letter = true; break; }
            }
            if (!has_letter) {
                return std::unexpected("PIN must contain at least one letter");
            }
        }
        
        if (policy_.require_special) {
            bool has_special = false;
            const char* specials = "!@#$%^&*()_+-=[]{}|;:,.<>?";
            for (char c : pin) {
                if (strchr(specials, c)) { has_special = true; break; }
            }
            if (!has_special) {
                return std::unexpected("PIN must contain at least one special character");
            }
        }
        
        return {};
    }

    std::expected<void, AuthResult> revoke_session_impl(const std::string& session_id) {
        auto it = sessions_.find(session_id);
        if (it == sessions_.end()) {
            return std::unexpected(AuthResult::INVALID_SESSION);
        }
        
        it->second.state = SessionState::REVOKED;
        stats_.sessions_revoked++;
        return {};
    }

    std::expected<void, AuthResult> revoke_all_sessions_impl(const std::string& operator_id) {
        size_t revoked = 0;
        for (auto& [id, session] : sessions_) {
            if (session.operator_id == operator_id && session.state == SessionState::ACTIVE) {
                session.state = SessionState::REVOKED;
                revoked++;
            }
        }
        stats_.sessions_revoked += revoked;
        return {};
    }

    PinPolicy policy_;
    mutable std::mutex mutex_;
    std::unordered_map<std::string, StoredCredentials> credentials_;
    std::unordered_map<std::string, SessionInfo> sessions_;
    AuthStats stats_;
    bool initialized_;
};

// ════════════════════════════════════════════════════════════════════════════════════
// Factory
// ════════════════════════════════════════════════════════════════════════════════════

std::unique_ptr<OperatorAuth> create_operator_auth() {
    return std::make_unique<OperatorAuthImpl>();
}

} // namespace operator_auth