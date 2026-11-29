// Pipeline Authorization Wrappers Tests — WP4
// Tests for integrating native authorization with Python execution tools

#include "pipeline_auth/pipeline_auth.hpp"
#include "operator_auth/operator_auth.hpp"
#include "memory_bank/memory_bank.hpp"
#include "ai_access_control/ai_access_control.hpp"
#include "peu/peu_adapter.hpp"
#include <cstdio>
#include <cassert>
#include <iostream>
#include <string>
#include <memory>
#include <thread>
#include <chrono>

using namespace pipeline_auth;
using namespace operator_auth;
using namespace memory_bank;
using namespace ai_access_control;
using namespace peu;

int main() {
    std::cout << "=== Pipeline Auth Tests ===" << std::endl;

    // Create all dependencies as shared_ptr
    auto operator_auth = std::shared_ptr<operator_auth::OperatorAuth>(create_operator_auth());
    auto memory_bank = std::shared_ptr<memory_bank::MemoryBank>(create_memory_bank());
    auto ai_access_control = std::shared_ptr<ai_access_control::AIAccessControl>(create_ai_access_control());
    auto peu_adapter = std::shared_ptr<peu::PEUAdapter>(create_peu_adapter());
    auto pipeline_auth = std::shared_ptr<pipeline_auth::PipelineAuth>(create_pipeline_auth());

    assert(operator_auth != nullptr);
    assert(memory_bank != nullptr);
    assert(ai_access_control != nullptr);
    assert(peu_adapter != nullptr);
    assert(pipeline_auth != nullptr);

    // Initialize all components
    {
        PinPolicy pin_policy;
        pin_policy.min_length = 6;
        pin_policy.max_length = 12;
        pin_policy.require_digits = true;
        pin_policy.max_attempts = 3;
        pin_policy.lockout_duration = std::chrono::minutes(5);
        pin_policy.session_ttl = std::chrono::hours(1);
        pin_policy.idle_timeout = std::chrono::minutes(10);
        pin_policy.pbkdf2_iterations = 100000;
        
        auto result = operator_auth->initialize(pin_policy);
        assert(result.has_value());
    }

    {
        std::string db_path = "/tmp/test_pipeline_auth_" + std::to_string(std::chrono::system_clock::now().time_since_epoch().count()) + ".db";
        auto result = memory_bank->initialize(db_path, "pipeline-auth-test-key");
        assert(result.has_value());
    }

    {
        AccessPolicy policy;
        policy.fail_closed = true;
        auto result = ai_access_control->initialize(policy);
        assert(result.has_value());
    }

    {
        auto result = pipeline_auth->initialize(operator_auth, memory_bank, ai_access_control, peu_adapter);
        assert(result.has_value());
        assert(pipeline_auth->is_initialized());
        std::cout << "[PASS] Initialize all components and pipeline_auth" << std::endl;
    }

    // Test 1: Authorize FORGE phase (no special approval needed)
    {
        AuthContext ctx;
        ctx.operator_id = "operator1";
        ctx.session_id = "invalid"; // Will fail session validation
        
        // First set up operator and session
        operator_auth->set_pin("operator1", "123456");
        auto auth_result = operator_auth->authenticate("operator1", "123456");
        assert(auth_result.has_value());
        
        AuthContext valid_ctx;
        valid_ctx.operator_id = "operator1";
        valid_ctx.session_id = auth_result->session_id;
        valid_ctx.authenticated_at = auth_result->created_at;
        
        auto result = pipeline_auth->authorize(ProtectedOperation::PIPELINE_FORGE, valid_ctx, "{}", "");
        assert(result.has_value());
        assert(result->authorized);
        assert(result->approval_request_id.empty());
        std::cout << "[PASS] Authorize FORGE phase (no approval needed)" << std::endl;
    }

    // Test 2: Authorize SPLIT phase (no special approval needed)
    {
        operator_auth->set_pin("operator2", "123456");
        auto auth_result = operator_auth->authenticate("operator2", "123456");
        assert(auth_result.has_value());
        
        AuthContext ctx;
        ctx.operator_id = "operator2";
        ctx.session_id = auth_result->session_id;
        ctx.authenticated_at = auth_result->created_at;
        
        auto result = pipeline_auth->authorize(ProtectedOperation::PIPELINE_SPLIT, ctx, "{}", "");
        assert(result.has_value());
        assert(result->authorized);
        std::cout << "[PASS] Authorize SPLIT phase (no approval needed)" << std::endl;
    }

    // Test 3: Authorize SORT phase (no special approval needed)
    {
        operator_auth->set_pin("operator3", "123456");
        auto auth_result = operator_auth->authenticate("operator3", "123456");
        assert(auth_result.has_value());
        
        AuthContext ctx;
        ctx.operator_id = "operator3";
        ctx.session_id = auth_result->session_id;
        ctx.authenticated_at = auth_result->created_at;
        
        auto result = pipeline_auth->authorize(ProtectedOperation::PIPELINE_SORT, ctx, "{}", "");
        assert(result.has_value());
        assert(result->authorized);
        std::cout << "[PASS] Authorize SORT phase (no approval needed)" << std::endl;
    }

    // Test 4: Authorize LOCK phase (requires approval + Green Light)
    {
        operator_auth->set_pin("operator4", "123456");
        auto auth_result = operator_auth->authenticate("operator4", "123456");
        assert(auth_result.has_value());
        
        AuthContext ctx;
        ctx.operator_id = "operator4";
        ctx.session_id = auth_result->session_id;
        ctx.authenticated_at = auth_result->created_at;
        
        // Without Green Light, should require approval
        auto result = pipeline_auth->authorize(ProtectedOperation::PIPELINE_LOCK, ctx, "{\"room\": \"test\"}", "Test lock");
        assert(result.has_value());
        assert(!result->authorized); // Needs approval
        assert(!result->approval_request_id.empty());
        assert(result->reason.find("Operator approval required") != std::string::npos);
        std::cout << "[PASS] LOCK phase requires operator approval" << std::endl;
    }

    // Test 5: Authorize INTEGRATE phase (requires approval + Green Light)
    {
        operator_auth->set_pin("operator5", "123456");
        auto auth_result = operator_auth->authenticate("operator5", "123456");
        assert(auth_result.has_value());
        
        AuthContext ctx;
        ctx.operator_id = "operator5";
        ctx.session_id = auth_result->session_id;
        ctx.authenticated_at = auth_result->created_at;
        
        auto result = pipeline_auth->authorize(ProtectedOperation::PIPELINE_INTEGRATE, ctx, "{\"rooms\": [\"room-0\"]}", "Integrate");
        assert(result.has_value());
        assert(!result->authorized);
        assert(!result->approval_request_id.empty());
        std::cout << "[PASS] INTEGRATE phase requires operator approval" << std::endl;
    }

    // Test 6: Authorize with Green Light context
    {
        operator_auth->set_pin("operator6", "123456");
        auto auth_result = operator_auth->authenticate("operator6", "123456");
        assert(auth_result.has_value());
        
        AuthContext ctx;
        ctx.operator_id = "operator6";
        ctx.session_id = auth_result->session_id;
        ctx.authenticated_at = auth_result->created_at;
        ctx.has_green_light = true; // Simulate Green Light granted
        
        // LOCK requires Green Light, but with context.has_green_light it should still need operator approval
        auto result = pipeline_auth->authorize(ProtectedOperation::PIPELINE_LOCK, ctx, "{\"room\": \"test\"}", "With Green Light");
        assert(result.has_value());
        // Even with Green Light, operator approval is still required
        assert(!result->authorized || !result->approval_request_id.empty());
        std::cout << "[PASS] Green Light context handled" << std::endl;
    }

    // Test 7: Invalid session rejected
    {
        AuthContext ctx;
        ctx.operator_id = "operator1";
        ctx.session_id = "invalid-session";
        
        auto result = pipeline_auth->authorize(ProtectedOperation::PIPELINE_FORGE, ctx, "{}", "");
        assert(result.has_value());
        assert(!result->authorized);
        assert(result->reason.find("Session validation failed") != std::string::npos);
        std::cout << "[PASS] Reject invalid session" << std::endl;
    }

    // Test 8: Operator ID mismatch rejected
    {
        operator_auth->set_pin("operator7", "123456");
        auto auth_result = operator_auth->authenticate("operator7", "123456");
        assert(auth_result.has_value());
        
        AuthContext ctx;
        ctx.operator_id = "operator8"; // Different operator
        ctx.session_id = auth_result->session_id;
        ctx.authenticated_at = auth_result->created_at;
        
        auto result = pipeline_auth->authorize(ProtectedOperation::PIPELINE_FORGE, ctx, "{}", "");
        assert(result.has_value());
        assert(!result->authorized);
        assert(result->reason.find("Operator ID mismatch") != std::string::npos);
        std::cout << "[PASS] Reject operator ID mismatch" << std::endl;
    }

    // Test 9: Unknown operation fails closed
    {
        operator_auth->set_pin("operator9", "123456");
        auto auth_result = operator_auth->authenticate("operator9", "123456");
        assert(auth_result.has_value());
        
        AuthContext ctx;
        ctx.operator_id = "operator9";
        ctx.session_id = auth_result->session_id;
        ctx.authenticated_at = auth_result->created_at;
        
        // Use an operation value that's not in the enum
        auto result = pipeline_auth->authorize(static_cast<ProtectedOperation>(99), ctx, "{}", "");
        assert(result.has_value());
        assert(!result->authorized);
        assert(result->reason.find("Unknown protected operation") != std::string::npos);
        std::cout << "[PASS] Unknown operation fails closed" << std::endl;
    }

    // Test 10: Execute protected operation with token
    {
        // Set up approval flow
        operator_auth->set_pin("operator10", "123456");
        auto auth_result = operator_auth->authenticate("operator10", "123456");
        assert(auth_result.has_value());
        
        AuthContext ctx;
        ctx.operator_id = "operator10";
        ctx.session_id = auth_result->session_id;
        ctx.authenticated_at = auth_result->created_at;
        ctx.has_green_light = true;
        
        // Authorize LOCK (will need approval)
        auto auth_result2 = pipeline_auth->authorize(ProtectedOperation::PIPELINE_LOCK, ctx, "{\"room\": \"test\"}", "Test with token");
        assert(auth_result2.has_value());
        assert(!auth_result2->authorized);
        assert(!auth_result2->approval_request_id.empty());
        
        // Approve the request
        auto decide_result = ai_access_control->decide({
            auth_result2->approval_request_id, true, "operator10", "Approved for test"
        });
        assert(decide_result.has_value());
        
        // Issue token
        auto token_result = ai_access_control->issue_token(auth_result2->approval_request_id);
        assert(token_result.has_value());
        
        // Execute protected operation
        auto exec_result = pipeline_auth->execute_protected(
            ProtectedOperation::PIPELINE_LOCK, ctx, 
            "{\"room\": \"test\"}", token_result->token_id
        );
        assert(exec_result.has_value());
        assert(exec_result.value().find("PIPELINE_LOCK") != std::string::npos);
        assert(exec_result.value().find(token_result->token_id) != std::string::npos);
        std::cout << "[PASS] Execute protected operation with valid token" << std::endl;
    }

    // Test 11: Execute with invalid token fails
    {
        operator_auth->set_pin("operator11", "123456");
        auto auth_result = operator_auth->authenticate("operator11", "123456");
        assert(auth_result.has_value());
        
        AuthContext ctx;
        ctx.operator_id = "operator11";
        ctx.session_id = auth_result->session_id;
        ctx.authenticated_at = auth_result->created_at;
        
        auto exec_result = pipeline_auth->execute_protected(
            ProtectedOperation::PIPELINE_LOCK, ctx, "{}", "invalid-token"
        );
        assert(!exec_result.has_value());
        assert(exec_result.error().find("Token validation failed") != std::string::npos);
        std::cout << "[PASS] Reject invalid execution token" << std::endl;
    }

    // Test 12: Validate execution token directly
    {
        operator_auth->set_pin("operator12", "123456");
        auto auth_result = operator_auth->authenticate("operator12", "123456");
        assert(auth_result.has_value());
        
        AuthContext ctx;
        ctx.operator_id = "operator12";
        ctx.session_id = auth_result->session_id;
        ctx.authenticated_at = auth_result->created_at;
        ctx.has_green_light = true;
        
        auto auth_result2 = pipeline_auth->authorize(ProtectedOperation::PIPELINE_VERIFY, ctx, "{}", "");
        assert(auth_result2.has_value());
        assert(!auth_result2->authorized);
        assert(!auth_result2->approval_request_id.empty());
        
        // Approve
        ai_access_control->decide({auth_result2->approval_request_id, true, "operator12", "OK"});
        
        // Issue token
        auto token_result = ai_access_control->issue_token(auth_result2->approval_request_id);
        assert(token_result.has_value());
        
        // Validate token directly
        auto validate_result = pipeline_auth->validate_execution_token(token_result->token_id, "{}");
        assert(validate_result.has_value());
        std::cout << "[PASS] Validate execution token directly" << std::endl;
    }

    // Test 13: Replay protection in pipeline
    {
        operator_auth->set_pin("operator13", "123456");
        auto auth_result = operator_auth->authenticate("operator13", "123456");
        assert(auth_result.has_value());
        
        AuthContext ctx;
        ctx.operator_id = "operator13";
        ctx.session_id = auth_result->session_id;
        ctx.authenticated_at = auth_result->created_at;
        ctx.has_green_light = true;
        
        auto auth_result2 = pipeline_auth->authorize(ProtectedOperation::CROSSBOLT_SIGN, ctx, "{\"data\": \"test\"}", "");
        assert(auth_result2.has_value());
        
        ai_access_control->decide({auth_result2->approval_request_id, true, "operator13", "OK"});
        auto token_result = ai_access_control->issue_token(auth_result2->approval_request_id);
        assert(token_result.has_value());
        
        // First execution
        auto exec1 = pipeline_auth->execute_protected(ProtectedOperation::CROSSBOLT_SIGN, ctx, "{\"data\": \"test\"}", token_result->token_id);
        assert(exec1.has_value());
        
        // Second execution with same token should fail (replay protection)
        auto exec2 = pipeline_auth->execute_protected(ProtectedOperation::CROSSBOLT_SIGN, ctx, "{\"data\": \"test\"}", token_result->token_id);
        assert(!exec2.has_value());
        assert(exec2.error().find("Token validation failed") != std::string::npos);
        std::cout << "[PASS] Replay protection in pipeline execution" << std::endl;
    }

    // Test 14: Payload integrity in pipeline
    {
        operator_auth->set_pin("operator14", "123456");
        auto auth_result = operator_auth->authenticate("operator14", "123456");
        assert(auth_result.has_value());
        
        AuthContext ctx;
        ctx.operator_id = "operator14";
        ctx.session_id = auth_result->session_id;
        ctx.authenticated_at = auth_result->created_at;
        ctx.has_green_light = true;
        
        auto auth_result2 = pipeline_auth->authorize(ProtectedOperation::AI_INFERENCE, ctx, "{\"model\": \"llama\"}", "");
        assert(auth_result2.has_value());
        
        ai_access_control->decide({auth_result2->approval_request_id, true, "operator14", "OK"});
        auto token_result = ai_access_control->issue_token(auth_result2->approval_request_id);
        assert(token_result.has_value());
        
        // Execute with tampered payload
        auto exec_result = pipeline_auth->execute_protected(
            ProtectedOperation::AI_INFERENCE, ctx, "{\"tampered\": true}", token_result->token_id
        );
        assert(!exec_result.has_value());
        assert(exec_result.error().find("Token validation failed") != std::string::npos);
        std::cout << "[PASS] Payload integrity enforced in pipeline" << std::endl;
    }

    // Test 15: Access component getters
    {
        auto oa = pipeline_auth->get_operator_auth();
        assert(oa != nullptr);
        assert(oa == operator_auth);
        
        auto mb = pipeline_auth->get_memory_bank();
        assert(mb != nullptr);
        assert(mb == memory_bank);
        
        auto aac = pipeline_auth->get_ai_access_control();
        assert(aac != nullptr);
        assert(aac == ai_access_control);
        
        auto peu = pipeline_auth->get_peu_adapter();
        assert(peu != nullptr);
        assert(peu == peu_adapter);
        std::cout << "[PASS] Component getters return correct instances" << std::endl;
    }

    // Test 16: Health check
    {
        assert(pipeline_auth->is_healthy());
        auto status = pipeline_auth->get_status();
        assert(status.find("INITIALIZED") != std::string::npos);
        assert(status.find("OK") != std::string::npos);
        std::cout << "[PASS] Health check and status" << std::endl;
    }

    // Test 17: SHELL_COMMAND requires approval
    {
        operator_auth->set_pin("operator15", "123456");
        auto auth_result = operator_auth->authenticate("operator15", "123456");
        assert(auth_result.has_value());
        
        AuthContext ctx;
        ctx.operator_id = "operator15";
        ctx.session_id = auth_result->session_id;
        ctx.authenticated_at = auth_result->created_at;
        
        auto result = pipeline_auth->authorize(ProtectedOperation::SHELL_COMMAND, ctx, "ls -la", "");
        assert(result.has_value());
        assert(!result->authorized);
        assert(!result->approval_request_id.empty());
        std::cout << "[PASS] SHELL_COMMAND requires approval" << std::endl;
    }

    // Test 18: MEMORY_WRITE_TRUSTED requires approval
    {
        operator_auth->set_pin("operator16", "123456");
        auto auth_result = operator_auth->authenticate("operator16", "123456");
        assert(auth_result.has_value());
        
        AuthContext ctx;
        ctx.operator_id = "operator16";
        ctx.session_id = auth_result->session_id;
        ctx.authenticated_at = auth_result->created_at;
        
        auto result = pipeline_auth->authorize(ProtectedOperation::MEMORY_WRITE, ctx, "{\"key\": \"test\"}", "");
        assert(result.has_value());
        assert(!result->authorized);
        assert(!result->approval_request_id.empty());
        std::cout << "[PASS] MEMORY_WRITE requires approval" << std::endl;
    }

    // Test 19: REFLEX_HALT requires approval + Green Light
    {
        operator_auth->set_pin("operator17", "123456");
        auto auth_result = operator_auth->authenticate("operator17", "123456");
        assert(auth_result.has_value());
        
        AuthContext ctx;
        ctx.operator_id = "operator17";
        ctx.session_id = auth_result->session_id;
        ctx.authenticated_at = auth_result->created_at;
        
        auto result = pipeline_auth->authorize(ProtectedOperation::REFLEX_HALT, ctx, "{\"target\": \"123\"}", "");
        assert(result.has_value());
        assert(!result->authorized);
        assert(!result->approval_request_id.empty());
        std::cout << "[PASS] REFLEX_HALT requires approval" << std::endl;
    }

    // Test 20: CENSOR_ENFORCE requires approval + Green Light
    {
        operator_auth->set_pin("operator18", "123456");
        auto auth_result = operator_auth->authenticate("operator18", "123456");
        assert(auth_result.has_value());
        
        AuthContext ctx;
        ctx.operator_id = "operator18";
        ctx.session_id = auth_result->session_id;
        ctx.authenticated_at = auth_result->created_at;
        
        auto result = pipeline_auth->authorize(ProtectedOperation::CENSOR_ENFORCE, ctx, "{}", "");
        assert(result.has_value());
        assert(!result->authorized);
        assert(!result->approval_request_id.empty());
        std::cout << "[PASS] CENSOR_ENFORCE requires approval" << std::endl;
    }

    // Test 21: Fail closed when dependencies unavailable
    {
        // Create pipeline_auth without initializing
        auto uninit_auth = create_pipeline_auth();
        assert(uninit_auth != nullptr);
        assert(!uninit_auth->is_initialized());
        
        operator_auth->set_pin("operator19", "123456");
        auto auth_result = operator_auth->authenticate("operator19", "123456");
        assert(auth_result.has_value());
        
        AuthContext ctx;
        ctx.operator_id = "operator19";
        ctx.session_id = auth_result->session_id;
        ctx.authenticated_at = auth_result->created_at;
        
        auto result = uninit_auth->authorize(ProtectedOperation::PIPELINE_FORGE, ctx, "{}", "");
        if (!result.has_value()) {
            std::cout << "DEBUG: authorize returned error: " << result.error() << std::endl;
        } else {
            std::cout << "DEBUG: authorize reason = " << result->reason << std::endl;
        }
        assert(result.has_value());
        assert(!result->authorized);
        assert(result->reason.find("not properly initialized") != std::string::npos);
        std::cout << "[PASS] Fail closed when PipelineAuth not initialized" << std::endl;
    }

    // Test 22: Operator auth not initialized fails closed
    {
        auto bad_operator_auth = std::shared_ptr<operator_auth::OperatorAuth>(create_operator_auth());
        // Don't initialize
        
        auto bad_pipeline = std::shared_ptr<pipeline_auth::PipelineAuth>(create_pipeline_auth());
        auto init_result = bad_pipeline->initialize(bad_operator_auth, memory_bank, ai_access_control, peu_adapter);
        if (!init_result.has_value()) {
            std::cout << "DEBUG: initialize returned error: " << init_result.error() << std::endl;
        }
        assert(!bad_pipeline->is_initialized());
        
        operator_auth->set_pin("operator20", "123456");
        auto auth_result = operator_auth->authenticate("operator20", "123456");
        assert(auth_result.has_value());
        
        AuthContext ctx;
        ctx.operator_id = "operator20";
        ctx.session_id = auth_result->session_id;
        ctx.authenticated_at = auth_result->created_at;
        
        auto result = bad_pipeline->authorize(ProtectedOperation::PIPELINE_FORGE, ctx, "{}", "");
        if (!result.has_value()) {
            std::cout << "DEBUG: authorize returned error: " << result.error() << std::endl;
        }
        assert(result.has_value());
        assert(!result->authorized);
        std::cout << "DEBUG: reason = " << result->reason << std::endl;
        assert(result->reason.find("not properly initialized") != std::string::npos);
        std::cout << "[PASS] Fail closed when OperatorAuth not initialized" << std::endl;
    }

    // Test 23: Memory bank not initialized fails closed
    {
        auto bad_memory = std::shared_ptr<memory_bank::MemoryBank>(create_memory_bank());
        // Don't initialize
        
        auto bad_pipeline = std::shared_ptr<pipeline_auth::PipelineAuth>(create_pipeline_auth());
        bad_pipeline->initialize(operator_auth, bad_memory, ai_access_control, peu_adapter);
        assert(!bad_pipeline->is_initialized());
        
        operator_auth->set_pin("operator21", "123456");
        auto auth_result = operator_auth->authenticate("operator21", "123456");
        assert(auth_result.has_value());
        
        AuthContext ctx;
        ctx.operator_id = "operator21";
        ctx.session_id = auth_result->session_id;
        ctx.authenticated_at = auth_result->created_at;
        
        auto result = bad_pipeline->authorize(ProtectedOperation::PIPELINE_FORGE, ctx, "{}", "");
        assert(result.has_value());
        assert(!result->authorized);
        assert(result->reason.find("not properly initialized") != std::string::npos);
        std::cout << "[PASS] Fail closed when MemoryBank not initialized" << std::endl;
    }

    // Test 24: No encryption key fails closed
    {
        auto bad_memory = std::shared_ptr<memory_bank::MemoryBank>(create_memory_bank());
        std::string db_path = "/tmp/test_no_key_" + std::to_string(std::chrono::system_clock::now().time_since_epoch().count()) + ".db";
        bad_memory->initialize(db_path, ""); // No encryption key
        
        auto bad_pipeline = std::shared_ptr<pipeline_auth::PipelineAuth>(create_pipeline_auth());
        auto init_result = bad_pipeline->initialize(operator_auth, bad_memory, ai_access_control, peu_adapter);
        if (!init_result.has_value()) {
            std::cout << "DEBUG: initialize returned error: " << init_result.error() << std::endl;
        }
        assert(!bad_pipeline->is_initialized());
        
        operator_auth->set_pin("operator22", "123456");
        auto auth_result = operator_auth->authenticate("operator22", "123456");
        assert(auth_result.has_value());
        
        AuthContext ctx;
        ctx.operator_id = "operator22";
        ctx.session_id = auth_result->session_id;
        ctx.authenticated_at = auth_result->created_at;
        
        auto result = bad_pipeline->authorize(ProtectedOperation::PIPELINE_FORGE, ctx, "{}", "");
        if (!result.has_value()) {
            std::cout << "DEBUG: authorize returned error: " << result.error() << std::endl;
        } else {
            std::cout << "DEBUG: authorize reason = " << result->reason << std::endl;
        }
        assert(result.has_value());
        assert(!result->authorized);
        // The pipeline is not initialized, so it fails with "PipelineAuth not properly initialized"
        assert(result->reason.find("not properly initialized") != std::string::npos);
        std::cout << "[PASS] Fail closed when MemoryBank has no encryption key" << std::endl;
    }

    // Test 25: Complete workflow integration
    {
        operator_auth->set_pin("operator23", "123456");
        auto auth_result = operator_auth->authenticate("operator23", "123456");
        assert(auth_result.has_value());
        
        AuthContext ctx;
        ctx.operator_id = "operator23";
        ctx.session_id = auth_result->session_id;
        ctx.authenticated_at = auth_result->created_at;
        ctx.has_green_light = true;
        
        // Full pipeline: FORGE -> SPLIT -> SORT -> LOCK -> INTEGRATE -> VERIFY
        auto phases = {
            ProtectedOperation::PIPELINE_FORGE,
            ProtectedOperation::PIPELINE_SPLIT,
            ProtectedOperation::PIPELINE_SORT,
            ProtectedOperation::PIPELINE_LOCK,
            ProtectedOperation::PIPELINE_INTEGRATE,
            ProtectedOperation::PIPELINE_VERIFY
        };
        
        for (auto phase : phases) {
            auto result = pipeline_auth->authorize(phase, ctx, "{}", "Full pipeline test");
            assert(result.has_value());
            
            if (phase == ProtectedOperation::PIPELINE_FORGE ||
                phase == ProtectedOperation::PIPELINE_SPLIT ||
                phase == ProtectedOperation::PIPELINE_SORT) {
                // These don't require approval
                assert(result->authorized);
            } else {
                // These require approval
                assert(!result->authorized);
                assert(!result->approval_request_id.empty());
                
                // Approve
                ai_access_control->decide({result->approval_request_id, true, "operator23", "Pipeline step approved"});
                
                // Issue token
                auto token_result = ai_access_control->issue_token(result->approval_request_id);
                assert(token_result.has_value());
                
                // Execute
                auto exec_result = pipeline_auth->execute_protected(phase, ctx, "{}", token_result->token_id);
                assert(exec_result.has_value());
            }
        }
        std::cout << "[PASS] Complete pipeline workflow integration" << std::endl;
    }

    std::cout << "\n=== All Pipeline Auth Tests PASSED ===" << std::endl;
    return 0;
}