// Operator Auth Tests — WP1
// Tests for PIN authentication, session management, lockout, revocation

#include "operator_auth/operator_auth.hpp"
#include <cstdio>
#include <cassert>
#include <iostream>
#include <string>
#include <thread>
#include <chrono>

using namespace operator_auth;

int main() {
    std::cout << "=== Operator Auth Tests ===" << std::endl;

    auto auth = create_operator_auth();
    assert(auth != nullptr);

    // Test 1: Initialize with default policy
    {
        PinPolicy policy;
        policy.min_length = 6;
        policy.max_length = 12;
        policy.require_digits = true;
        policy.max_attempts = 3;
        policy.lockout_duration = std::chrono::minutes(5);
        policy.session_ttl = std::chrono::hours(1);
        policy.idle_timeout = std::chrono::minutes(10);
        policy.pbkdf2_iterations = 100000; // Lower for faster tests
        
        auto result = auth->initialize(policy);
        assert(result.has_value());
        std::cout << "[PASS] Initialize with custom policy" << std::endl;
    }

    // Test 2: Set PIN
    {
        auto result = auth->set_pin("operator1", "123456");
        assert(result.has_value());
        std::cout << "[PASS] Set PIN for operator" << std::endl;
    }

    // Test 3: Set PIN with invalid policy (too short)
    {
        auto result = auth->set_pin("operator2", "123");
        assert(!result.has_value());
        assert(result.error().find("too short") != std::string::npos);
        std::cout << "[PASS] Reject too short PIN" << std::endl;
    }

    // Test 4: Set PIN with invalid policy (no digits)
    {
        auto result = auth->set_pin("operator3", "abcdef");
        assert(!result.has_value());
        assert(result.error().find("digit") != std::string::npos);
        std::cout << "[PASS] Reject PIN without digits" << std::endl;
    }

    // Test 5: Successful authentication
    {
        auto result = auth->authenticate("operator1", "123456", "test-client");
        assert(result.has_value());
        assert(result->operator_id == "operator1");
        assert(result->state == SessionState::ACTIVE);
        assert(!result->session_id.empty());
        std::cout << "[PASS] Successful authentication creates session" << std::endl;
    }

    // Test 6: Failed authentication (wrong PIN)
    {
        auto result = auth->authenticate("operator1", "wrongpin");
        assert(!result.has_value());
        assert(result.error() == AuthResult::INVALID_CREDENTIALS);
        std::cout << "[PASS] Reject wrong PIN" << std::endl;
    }

    // Test 7: Account lockout after max attempts
    {
        // Already have 1 failed attempt from Test 6
        // Need 2 more to reach max_attempts=3
        for (int i = 0; i < 2; ++i) {
            auto result = auth->authenticate("operator1", "wrongpin");
            assert(!result.has_value());
        }
        
        // Next attempt should be locked
        auto result = auth->authenticate("operator1", "wrongpin");
        assert(!result.has_value());
        assert(result.error() == AuthResult::ACCOUNT_LOCKED);
        std::cout << "[PASS] Account locked after max attempts" << std::endl;
    }

    // Test 8: Valid PIN still rejected when locked
    {
        auto result = auth->authenticate("operator1", "123456");
        assert(!result.has_value());
        assert(result.error() == AuthResult::ACCOUNT_LOCKED);
        std::cout << "[PASS] Valid PIN rejected when locked" << std::endl;
    }

    // Test 9: Lockout expiration (wait for lockout to expire)
    {
        // In a real test we'd wait, but here we test cleanup_expired_lockouts
        auto result = auth->cleanup_expired_lockouts();
        assert(result.has_value());
        // Lockout is 5 minutes, so it won't expire in test
        // But the function should succeed
        std::cout << "[PASS] Cleanup expired lockouts succeeds" << std::endl;
    }

    // Test 10: Session validation
    {
        // First create a new operator without lockout
        auth->set_pin("operator4", "123456");
        auto auth_result = auth->authenticate("operator4", "123456");
        assert(auth_result.has_value());
        
        auto session = *auth_result;
        auto validate_result = auth->validate_session(session.session_id);
        assert(validate_result.has_value());
        assert(validate_result->session_id == session.session_id);
        assert(validate_result->operator_id == "operator4");
        std::cout << "[PASS] Validate active session" << std::endl;
    }

    // Test 11: Invalid session
    {
        auto result = auth->validate_session("invalid-session-id");
        assert(!result.has_value());
        assert(result.error() == AuthResult::INVALID_SESSION);
        std::cout << "[PASS] Reject invalid session" << std::endl;
    }

    // Test 12: Revoke session
    {
        auth->set_pin("operator5", "123456");
        auto auth_result = auth->authenticate("operator5", "123456");
        assert(auth_result.has_value());
        
        auto revoke_result = auth->revoke_session(auth_result->session_id);
        assert(revoke_result.has_value());
        
        auto validate_result = auth->validate_session(auth_result->session_id);
        assert(!validate_result.has_value());
        assert(validate_result.error() == AuthResult::SESSION_REVOKED);
        std::cout << "[PASS] Revoke session" << std::endl;
    }

    // Test 13: Revoke all sessions for operator
    {
        auth->set_pin("operator6", "123456");
        auto auth_result = auth->authenticate("operator6", "123456");
        assert(auth_result.has_value());
        
        auto revoke_result = auth->revoke_all_sessions("operator6");
        assert(revoke_result.has_value());
        
        auto validate_result = auth->validate_session(auth_result->session_id);
        assert(!validate_result.has_value());
        std::cout << "[PASS] Revoke all sessions for operator" << std::endl;
    }

    // Test 14: List sessions
    {
        auth->set_pin("operator7", "123456");
        auto auth_result = auth->authenticate("operator7", "123456");
        assert(auth_result.has_value());
        
        auto sessions = auth->list_sessions("operator7");
        assert(sessions.size() >= 1);
        [[maybe_unused]] bool found = false;
        for (const auto& s : sessions) {
            if (s.session_id == auth_result->session_id) {
                found = true;
                break;
            }
        }
        assert(found);
        std::cout << "[PASS] List sessions for operator" << std::endl;
    }

    // Test 15: Change PIN
    {
        auth->set_pin("operator8", "123456");
        auto result = auth->change_pin("operator8", "123456", "654321");
        assert(result.has_value());
        
        // Old PIN should not work
        auto auth_result = auth->authenticate("operator8", "123456");
        assert(!auth_result.has_value());
        
        // New PIN should work
        auth_result = auth->authenticate("operator8", "654321");
        assert(auth_result.has_value());
        std::cout << "[PASS] Change PIN" << std::endl;
    }

    // Test 16: Change PIN with wrong old PIN
    {
        auto result = auth->change_pin("operator8", "wrong", "111111");
        assert(!result.has_value());
        assert(result.error().find("Invalid current PIN") != std::string::npos);
        std::cout << "[PASS] Reject change PIN with wrong old PIN" << std::endl;
    }

    // Test 17: Remove operator
    {
        auth->set_pin("operator9", "123456");
        assert(auth->operator_exists("operator9"));
        
        auto result = auth->remove_operator("operator9");
        assert(result.has_value());
        assert(!auth->operator_exists("operator9"));
        
        // Sessions should also be revoked
        auto sessions = auth->list_sessions("operator9");
        assert(sessions.empty());
        std::cout << "[PASS] Remove operator and revoke sessions" << std::endl;
    }

    // Test 18: Get credentials (verify hash is stored, not plaintext)
    {
        auth->set_pin("operator10", "123456");
        auto creds_result = auth->get_credentials("operator10");
        assert(creds_result.has_value());
        assert(creds_result->pin_hash != "123456");
        assert(creds_result->pin_hash.length() == 64); // SHA-256 hex
        assert(!creds_result->salt.empty());
        assert(creds_result->iterations > 0);
        std::cout << "[PASS] Credentials stored securely (hashed + salted)" << std::endl;
    }

    // Test 19: Session refresh
    {
        auth->set_pin("operator11", "123456");
        auto auth_result = auth->authenticate("operator11", "123456");
        assert(auth_result.has_value());
        
        auto session = *auth_result;
        [[maybe_unused]] auto old_expires = session.expires_at;
        
        auto refresh_result = auth->refresh_session(session.session_id);
        assert(refresh_result.has_value());
        
        auto validate_result = auth->validate_session(session.session_id);
        assert(validate_result.has_value());
        assert(validate_result->expires_at > old_expires);
        std::cout << "[PASS] Refresh session extends expiry" << std::endl;
    }

    // Test 20: Statistics
    {
        [[maybe_unused]] auto stats = auth->get_stats();
        assert(stats.total_attempts > 0);
        assert(stats.successful_auths > 0);
        assert(stats.failed_auths > 0);
        assert(stats.locked_out > 0);
        assert(stats.sessions_created > 0);
        assert(stats.sessions_revoked > 0);
        std::cout << "[PASS] Statistics tracked correctly" << std::endl;
    }

    // Test 21: Cleanup expired sessions
    {
        auth->set_pin("operator12", "123456");
        auto auth_result = auth->authenticate("operator12", "123456");
        assert(auth_result.has_value());
        
        // Manually expire the session by revoking
        auth->revoke_session(auth_result->session_id);
        
        auto cleanup_result = auth->cleanup_expired_sessions();
        assert(cleanup_result.has_value());
        std::cout << "[PASS] Cleanup expired sessions" << std::endl;
    }

    // Test 22: Policy update
    {
        PinPolicy new_policy = auth->get_policy();
        new_policy.max_attempts = 10;
        new_policy.session_ttl = std::chrono::hours(2);
        auth->update_policy(new_policy);
        
        [[maybe_unused]] auto updated = auth->get_policy();
        assert(updated.max_attempts == 10);
        assert(updated.session_ttl == std::chrono::hours(2));
        std::cout << "[PASS] Update policy" << std::endl;
    }

    // Test 23: Invalid policy rejected
    {
        PinPolicy bad_policy = auth->get_policy();
        bad_policy.min_length = 2; // Too short
        // update_policy silently rejects invalid policies
        auth->update_policy(bad_policy);
        [[maybe_unused]] auto updated = auth->get_policy();
        assert(updated.min_length >= 4); // Should remain unchanged
        std::cout << "[PASS] Reject invalid policy" << std::endl;
    }

    // Test 24: Concurrent sessions for different operators
    {
        auth->set_pin("op_a", "111111");
        auth->set_pin("op_b", "222222");
        
        auto s1 = auth->authenticate("op_a", "111111");
        auto s2 = auth->authenticate("op_b", "222222");
        assert(s1.has_value());
        assert(s2.has_value());
        assert(s1->session_id != s2->session_id);
        assert(s1->operator_id == "op_a");
        assert(s2->operator_id == "op_b");
        std::cout << "[PASS] Multiple operators have independent sessions" << std::endl;
    }

    // Test 25: Session idle timeout (simulated via validate)
    {
        auth->set_pin("operator13", "123456");
        auto auth_result = auth->authenticate("operator13", "123456");
        assert(auth_result.has_value());
        
        // Validate should succeed
        auto validate_result = auth->validate_session(auth_result->session_id);
        assert(validate_result.has_value());
        std::cout << "[PASS] Active session validates correctly" << std::endl;
    }

    std::cout << "\n=== All Operator Auth Tests PASSED ===" << std::endl;
    return 0;
}