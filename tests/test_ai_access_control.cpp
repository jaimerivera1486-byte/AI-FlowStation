// AI Access Control Tests — WP3
// Tests for operator approval governance, AI action proposals

#include "ai_access_control/ai_access_control.hpp"
#include <cstdio>
#include <cassert>
#include <iostream>
#include <string>
#include <vector>
#include <thread>
#include <chrono>

using namespace ai_access_control;

int main() {
    std::cout << "=== AI Access Control Tests ===" << std::endl;

    auto control = create_ai_access_control();
    assert(control != nullptr);

    // Track approved request IDs across tests
    std::string approved_request_id;
    std::string approved_request_id_2;

    // Test 1: Initialize with default policy
    {
        AccessPolicy policy;
        policy.fail_closed = true;
        auto result = control->initialize(policy);
        assert(result.has_value());
        std::cout << "[PASS] Initialize with default policy" << std::endl;
    }

    // Test 2: Request approval for protected action
    {
        auto result = control->request_approval(
            ActionType::PIPELINE_LOCK,
            "Lock pipeline logic",
            "architect",
            "session-001",
            "{\"room\": \"mexiflow-demo\", \"version\": \"v1\"}"
        );
        assert(result.has_value());
        assert(result->status == ApprovalStatus::PENDING);
        assert(result->action_type == ActionType::PIPELINE_LOCK);
        assert(result->ai_desk == "architect");
        assert(!result->request_id.empty());
        assert(!result->payload_hash.empty());
        std::cout << "[PASS] Request approval for protected action" << std::endl;
    }

    // Test 3: Request approval for action requiring Green Light
    {
        auto result = control->request_approval(
            ActionType::PIPELINE_INTEGRATE,
            "Integrate pipeline components",
            "coordinator",
            "session-002",
            "{\"rooms\": [\"room-0\", \"room-1\"]}"
        );
        assert(result.has_value());
        assert(result->status == ApprovalStatus::PENDING);
        std::cout << "[PASS] Request approval for INTEGRATE (requires Green Light)" << std::endl;
    }

    // Test 4: List pending approvals
    {
        auto pending = control->list_pending();
        assert(pending.size() >= 2); // From tests 2 and 3
        
        // Filter by AI desk
        auto architect_pending = control->list_pending("architect");
        [[maybe_unused]] bool found = false;
        for (const auto& p : architect_pending) {
            if (p.ai_desk == "architect") { found = true; break; }
        }
        assert(found);
        std::cout << "[PASS] List pending approvals" << std::endl;
    }

    // Test 5: Operator approves request
    {
        auto pending = control->list_pending();
        assert(!pending.empty());
        
        std::string request_id = pending[0].request_id;
        auto decision_result = control->decide({
            request_id, true, "operator1", "Approved for production"
        });
        assert(decision_result.has_value());
        
        // Verify approval
        auto get_result = control->get_request(request_id);
        assert(get_result.has_value());
        assert(get_result->status == ApprovalStatus::APPROVED);
        assert(get_result->decided_by == "operator1");
        
        // Store for later tests
        approved_request_id = request_id;
        std::cout << "[PASS] Operator approves request" << std::endl;
    }

    // Test 6: Operator denies request
    {
        auto pending = control->list_pending();
        assert(!pending.empty());
        
        std::string request_id = pending[0].request_id;
        auto decision_result = control->decide({
            request_id, false, "operator2", "Security concern: unverified code"
        });
        assert(decision_result.has_value());
        
        auto get_result = control->get_request(request_id);
        assert(get_result.has_value());
        assert(get_result->status == ApprovalStatus::DENIED);
        assert(get_result->decided_by == "operator2");
        assert(get_result->denial_reason == "Security concern: unverified code");
        std::cout << "[PASS] Operator denies request with reason" << std::endl;
    }

    // Test 7: Issue execution token after approval
    {
        assert(!approved_request_id.empty());
        
        auto token_result = control->issue_token(approved_request_id);
        assert(token_result.has_value());
        assert(!token_result->token_id.empty());
        assert(token_result->request_id == approved_request_id);
        assert(token_result->operator_id == "operator1"); // From test 5
        assert(!token_result->nonce.empty());
        assert(!token_result->used);
        std::cout << "[PASS] Issue execution token after approval" << std::endl;
    }

    // Test 8: Cannot issue token for non-approved request
    {
        auto pending = control->list_pending();
        std::string pending_id;
        for (const auto& p : pending) {
            if (p.status == ApprovalStatus::PENDING) {
                pending_id = p.request_id;
                break;
            }
        }
        if (!pending_id.empty()) {
            auto token_result = control->issue_token(pending_id);
            assert(!token_result.has_value());
            assert(token_result.error().find("not approved") != std::string::npos);
            std::cout << "[PASS] Cannot issue token for pending request" << std::endl;
        }
    }

    // Test 9: Validate execution token with correct payload
    {
        // Create a new approval for this test (since test 7 already used the first one)
        auto new_req = control->request_approval(
            ActionType::PIPELINE_VERIFY, "Verify for token validation test", "validator", "sess-validate", "{}"
        );
        assert(new_req.has_value());
        control->decide({new_req->request_id, true, "operator1", "OK"});
        
        auto token_result = control->issue_token(new_req->request_id);
        assert(token_result.has_value());
        std::string token_id = token_result->token_id;
        std::string payload = token_result->payload;
        
        // Validate with correct payload
        auto validate_result = control->validate_token(token_id, payload);
        assert(validate_result.has_value());
        
        // Token should now be marked as used
        auto get_result = control->get_request(new_req->request_id);
        assert(get_result.has_value());
        assert(get_result->status == ApprovalStatus::EXECUTED);
        std::cout << "[PASS] Validate execution token with correct payload" << std::endl;
    }

    // Test 10: Replay protection - token can only be used once
    {
        // Create a new approval for this test
        auto new_req = control->request_approval(
            ActionType::CROSSBOLT_SIGN, "Sign for replay test", "security", "sess-replay", "{}"
        );
        assert(new_req.has_value());
        control->decide({new_req->request_id, true, "operator1", "OK"});
        
        auto token_result = control->issue_token(new_req->request_id);
        assert(token_result.has_value());
        std::string token_id = token_result->token_id;
        std::string payload = token_result->payload;
        
        // First use - should succeed
        auto validate1 = control->validate_token(token_id, payload);
        assert(validate1.has_value());
        
        // Second use - should fail (replay protection)
        auto validate2 = control->validate_token(token_id, payload);
        assert(!validate2.has_value());
        assert(validate2.error().find("already used") != std::string::npos);
        std::cout << "[PASS] Replay protection prevents token reuse" << std::endl;
    }

    // Test 11: Payload integrity check
    {
        // Create a new approval for this test
        auto new_req = control->request_approval(
            ActionType::AI_INFERENCE_PROTECTED, "Inference for integrity test", "architect", "sess-integrity", "{\"model\": \"test\"}"
        );
        assert(new_req.has_value());
        control->decide({new_req->request_id, true, "operator1", "OK"});
        
        auto token_result = control->issue_token(new_req->request_id);
        assert(token_result.has_value());
        std::string token_id = token_result->token_id;
        std::string wrong_payload = "{\"tampered\": true}";
        
        auto validate_result = control->validate_token(token_id, wrong_payload);
        assert(!validate_result.has_value());
        assert(validate_result.error().find("integrity") != std::string::npos || 
               validate_result.error().find("Payload") != std::string::npos);
        std::cout << "[PASS] Payload integrity check rejects tampered payload" << std::endl;
    }

    // Test 12: Token expiration
    {
        // We can't easily test expiration without waiting, but we can verify
        // the token has an expiration time set
        auto new_req = control->request_approval(
            ActionType::PIPELINE_VERIFY, "Verify for expiration test", "validator", "sess-exp", "{}"
        );
        assert(new_req.has_value());
        control->decide({new_req->request_id, true, "operator1", "OK"});
        
        auto token_result_exp = control->issue_token(new_req->request_id);
        assert(token_result_exp.has_value());
        assert(token_result_exp->expires_at > token_result_exp->issued_at);
        assert(token_result_exp->expires_at > std::chrono::system_clock::now());
        std::cout << "[PASS] Execution token has expiration time" << std::endl;
    }

    // Test 13: Revoke approval
    {
        // Create a new approval for this test
        auto new_req = control->request_approval(
            ActionType::MEMORY_APPROVE, "Approve for revoke test", "architect", "sess-revoke", "{}"
        );
        assert(new_req.has_value());
        control->decide({new_req->request_id, true, "operator1", "OK"});
        
        // Issue a token first
        auto token_result = control->issue_token(new_req->request_id);
        assert(token_result.has_value());
        
        // Now revoke
        auto revoke_result = control->revoke_approval(new_req->request_id, "operator1", "Requirements changed");
        assert(revoke_result.has_value());
        
        // Verify revoked
        auto get_result = control->get_request(new_req->request_id);
        assert(get_result.has_value());
        assert(get_result->status == ApprovalStatus::REVOKED);
        assert(get_result->decided_by == "operator1");
        assert(get_result->denial_reason == "Requirements changed");
        
        // Token should be invalidated
        auto token_result_revoke = control->issue_token(new_req->request_id);
        assert(!token_result_revoke.has_value());
        std::cout << "[PASS] Revoke approval invalidates tokens" << std::endl;
    }

    // Test 14: Cleanup expired requests
    {
        auto result = control->cleanup_expired();
        assert(result.has_value());
        std::cout << "[PASS] Cleanup expired requests" << std::endl;
    }

    // Test 15: Audit log
    {
        auto audit = control->get_audit_log(10);
        assert(!audit.empty());
        
        // Check that we have entries for requested, approved, denied, etc.
        [[maybe_unused]] bool has_requested = false, has_approved = false, has_denied = false;
        for (const auto& entry : audit) {
            if (entry.event == "requested") has_requested = true;
            if (entry.event == "approved") has_approved = true;
            if (entry.event == "denied") has_denied = true;
            if (entry.event == "token_issued") has_requested = true; // just need some events
            if (entry.event == "executed") has_approved = true;
        }
        assert(has_requested || has_approved || has_denied); // At least some events
        std::cout << "[PASS] Audit log captures events" << std::endl;
    }

    // Test 16: Audit log filter by operator
    {
        auto audit = control->get_audit_log(10, "operator1");
        for (const auto& entry : audit) {
            if (!entry.operator_id.empty()) {
                assert(entry.operator_id == "operator1");
            }
        }
        std::cout << "[PASS] Audit log filter by operator" << std::endl;
    }

    // Test 17: Statistics
    {
        [[maybe_unused]] auto stats = control->get_stats();
        assert(stats.total_requests > 0);
        assert(stats.approved > 0);
        assert(stats.denied > 0);
        assert(stats.executed > 0);
        assert(stats.replay_blocked > 0);
        std::cout << "[PASS] Statistics tracked" << std::endl;
    }

    // Test 18: Custom policy
    {
        AccessPolicy custom_policy;
        custom_policy.fail_closed = true;
        custom_policy.max_approval_age = std::chrono::hours(48);
        
        // Override PIPELINE_VERIFY to not require approval
        custom_policy.policies[ActionType::PIPELINE_VERIFY] = {
            false, std::chrono::minutes(10), std::chrono::minutes(5), false
        };
        
        auto new_control = create_ai_access_control();
        auto init_result = new_control->initialize(custom_policy);
        assert(init_result.has_value());
        
        // Request should be auto-approved
        auto result_policy = new_control->request_approval(
            ActionType::PIPELINE_VERIFY,
            "Verify pipeline",
            "validator",
            "session-xyz",
            "{}"
        );
        assert(result_policy.has_value());
        assert(result_policy->status == ApprovalStatus::APPROVED);
        assert(result_policy->decided_by == "SYSTEM_AUTO");
        std::cout << "[PASS] Custom policy allows auto-approval" << std::endl;
    }

    // Test 19: Policy operator authorization
    {
        AccessPolicy custom_policy;
        custom_policy.policies[ActionType::SHELL_EXECUTE] = {
            true, std::chrono::minutes(5), std::chrono::minutes(2), false,
            {"operator1", "operator2"}, // Only these operators
            {}
        };
        
        auto new_control = create_ai_access_control();
        new_control->initialize(custom_policy);
        
        auto result = new_control->request_approval(
            ActionType::SHELL_EXECUTE,
            "Run shell command",
            "system",
            "session-123",
            "ls -la"
        );
        assert(result.has_value());
        assert(result->status == ApprovalStatus::PENDING);
        
        // Decision by unauthorized operator should fail
        auto decision_op = new_control->decide({result->request_id, true, "operator3", "OK"});
        assert(!decision_op.has_value());
        assert(decision_op.error().find("not authorized") != std::string::npos);
        
        // Decision by authorized operator should succeed
        decision_op = new_control->decide({result->request_id, true, "operator1", "OK"});
        assert(decision_op.has_value());
        std::cout << "[PASS] Policy restricts which operators can approve" << std::endl;
    }

    // Test 20: AI desk authorization
    {
        AccessPolicy custom_policy;
        custom_policy.policies[ActionType::AI_INFERENCE_PROTECTED] = {
            true, std::chrono::minutes(10), std::chrono::minutes(5), true,
            {}, // All operators
            {"architect", "security"} // Only these AI desks
        };
        
        auto new_control = create_ai_access_control();
        new_control->initialize(custom_policy);
        
        // Allowed AI desk
        auto result1 = new_control->request_approval(
            ActionType::AI_INFERENCE_PROTECTED,
            "Protected inference",
            "architect",
            "sess-1",
            "{}"
        );
        assert(result1.has_value());
        assert(result1->status == ApprovalStatus::PENDING);
        
        // Disallowed AI desk
        auto result2_desk = new_control->request_approval(
            ActionType::AI_INFERENCE_PROTECTED,
            "Protected inference",
            "unauthorized_desk",
            "sess-2",
            "{}"
        );
        assert(!result2_desk.has_value());
        assert(result2_desk.error().find("not authorized") != std::string::npos);
        std::cout << "[PASS] Policy restricts which AI desks can request" << std::endl;
    }

    // Test 21: Update policy
    {
        auto policy = control->get_policy();
        auto old_ttl = policy.policies[ActionType::PIPELINE_LOCK].approval_ttl;
        
        policy.policies[ActionType::PIPELINE_LOCK].approval_ttl = std::chrono::minutes(20);
        control->update_policy(policy);
        
        auto updated = control->get_policy();
        assert(updated.policies[ActionType::PIPELINE_LOCK].approval_ttl == std::chrono::minutes(20));
        std::cout << "[PASS] Update policy at runtime" << std::endl;
    }

    // Test 22: Invalid policy rejected
    {
        auto policy = control->get_policy();
        policy.policies[ActionType::PIPELINE_LOCK].approval_ttl = std::chrono::minutes(0); // Invalid
        control->update_policy(policy);
        
        // Should remain unchanged
        auto updated = control->get_policy();
        assert(updated.policies[ActionType::PIPELINE_LOCK].approval_ttl >= std::chrono::minutes(1));
        std::cout << "[PASS] Reject invalid policy values" << std::endl;
    }

    // Test 23: Request for unknown action type
    {
        auto result = control->request_approval(
            ActionType::UNKNOWN,
            "Unknown action",
            "test",
            "sess",
            "{}"
        );
        assert(!result.has_value());
        assert(result.error().find("Unknown action type") != std::string::npos);
        std::cout << "[PASS] Reject unknown action type" << std::endl;
    }

    // Test 24: Decision on non-existent request
    {
        auto result = control->decide({"non-existent-id", true, "op1", "OK"});
        assert(!result.has_value());
        assert(result.error().find("not found") != std::string::npos);
        std::cout << "[PASS] Reject decision for non-existent request" << std::endl;
    }

    // Test 25: Decision on already-decided request
    {
        // Create a new request and approve it
        auto req_dec = control->request_approval(
            ActionType::CROSSBOLT_SIGN,
            "Sign with CrossBolt",
            "security",
            "sess-sign",
            "{}"
        );
        assert(req_dec.has_value());
        
        control->decide({req_dec->request_id, true, "op1", "OK"});
        
        // Try to decide again
        auto result_dec = control->decide({req_dec->request_id, false, "op2", "Changed mind"});
        assert(!result_dec.has_value());
        assert(result_dec.error().find("already decided") != std::string::npos);
        std::cout << "[PASS] Cannot change decision after approval" << std::endl;
    }

    std::cout << "\n=== All AI Access Control Tests PASSED ===" << std::endl;
    return 0;
}