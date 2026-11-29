// Execution Console Tests — FORGE → LOCK → SPLIT → SORT → INTEGRATE → VERIFY
// Tests for pipeline execution, validation, approvals, audit logs

#include "execution/console.hpp"
#include "peu/peu_adapter.hpp"
#include <cstdio>
#include <cassert>
#include <iostream>
#include <string>
#include <vector>
#include <thread>
#include <chrono>

using namespace execution_console;

int main() {
    std::cout << "=== Execution Console Tests ===" << std::endl;

    // Create PEU adapter for Green Light validation (required for LOCK/INTEGRATE phases)
    auto peu_adapter = std::shared_ptr<peu::PEUAdapter>(peu::create_peu_adapter().release());

    // Test 1: Console Creation
    {
        auto console = create_execution_console(peu_adapter);
        assert(console != nullptr);
        std::cout << "[PASS] Execution console creation" << std::endl;
    }

    // Test 2: Execution Creation
    {
        auto console = create_execution_console(peu_adapter);

        auto result = console->create_execution(
            "Test Pipeline",
            "Test pipeline execution",
            "test_operator"
        );
        assert(result.has_value());
        std::string execution_id = *result;
        std::cout << "[PASS] Execution created: " << execution_id << std::endl;

        const auto* exec = console->get_execution(execution_id);
        assert(exec != nullptr);
        assert(exec->name == "Test Pipeline");
        assert(exec->operator_id == "test_operator");
        assert(exec->current_phase == PipelinePhase::FORGE);
        assert(exec->overall_status == PhaseStatus::PENDING);
        assert(!exec->steps.empty());
        std::cout << "[PASS] Execution initialized with " << exec->steps.size() << " steps" << std::endl;

        // Check phases present
        [[maybe_unused]] bool has_forge = false, has_lock = false, has_split = false, has_sort = false;
        [[maybe_unused]] bool has_integrate = false, has_verify = false;
        for (const auto& step : exec->steps) {
            if (step.phase == PipelinePhase::FORGE) has_forge = true;
            else if (step.phase == PipelinePhase::LOCK) has_lock = true;
            else if (step.phase == PipelinePhase::SPLIT) has_split = true;
            else if (step.phase == PipelinePhase::SORT) has_sort = true;
            else if (step.phase == PipelinePhase::INTEGRATE) has_integrate = true;
            else if (step.phase == PipelinePhase::VERIFY) has_verify = true;
        }
        assert(has_forge && has_lock && has_split && has_sort && has_integrate && has_verify);
        std::cout << "[PASS] All pipeline phases present (FORGE→LOCK→SPLIT→SORT→INTEGRATE→VERIFY)" << std::endl;
    }

    // Test 3: Step Execution
    {
        auto console = create_execution_console(peu_adapter);

        auto result = console->create_execution("Step Test", "Test step execution", "operator");
        assert(result.has_value());
        std::string execution_id = *result;

        // Execute first step (should be FORGE phase)
        const auto* exec = console->get_execution(execution_id);
        assert(exec != nullptr);
        std::string first_step_id = exec->steps[0].step_id;

        auto exec_result = console->execute_step(execution_id, first_step_id);
        assert(exec_result.has_value());
        std::cout << "[PASS] Step executed: " << first_step_id << std::endl;

        // Verify step completed
        exec = console->get_execution(execution_id);
        [[maybe_unused]] auto step_it = std::find_if(exec->steps.begin(), exec->steps.end(),
            [&first_step_id](const ExecutionStep& s) { return s.step_id == first_step_id; });
        assert(step_it != exec->steps.end());
        assert(step_it->status == PhaseStatus::COMPLETED);
        assert(!step_it->output.empty());
        std::cout << "[PASS] Step marked completed with output" << std::endl;
    }

    // Test 4: Step Approval Flow
    {
        auto console = create_execution_console(peu_adapter);

        auto result = console->create_execution("Approval Test", "Test approval flow", "operator");
        assert(result.has_value());
        std::string execution_id = *result;

        // Find a LOCK phase step (requires room2_judge approval)
        const auto* exec = console->get_execution(execution_id);
        assert(exec != nullptr);
        std::string lock_step_id;
        for (const auto& step : exec->steps) {
            if (step.phase == PipelinePhase::LOCK && step.requires_operator_approval) {
                lock_step_id = step.step_id;
                break;
            }
        }
        assert(!lock_step_id.empty());

        // First complete the FORGE phase prerequisites
        for (const auto& step : exec->steps) {
            if (step.phase == PipelinePhase::FORGE) {
                auto forge_result = console->execute_step(execution_id, step.step_id);
                assert(forge_result.has_value());
            }
        }

        // Try to execute without approval (should fail)
        auto exec_result = console->execute_step(execution_id, lock_step_id);
        if (!exec_result.has_value()) {
            std::cout << "DEBUG: execute_step error = " << exec_result.error() << std::endl;
        }
        assert(!exec_result.has_value());
        assert(exec_result.error().find("requires operator approval") != std::string::npos);
        std::cout << "[PASS] LOCK step correctly requires approval" << std::endl;

        // Approve with correct role
        auto approve_result = console->approve_step(execution_id, lock_step_id, "judge_1", "room2_judge");
        assert(approve_result.has_value());
        std::cout << "[PASS] Step approved by room2_judge" << std::endl;

        // Now execute should work
        exec_result = console->execute_step(execution_id, lock_step_id);
        assert(exec_result.has_value());
        std::cout << "[PASS] Approved step executes successfully" << std::endl;

        // Verify approval recorded
        exec = console->get_execution(execution_id);
        [[maybe_unused]] auto step_it = std::find_if(exec->steps.begin(), exec->steps.end(),
            [&lock_step_id](const ExecutionStep& s) { return s.step_id == lock_step_id; });
        assert(step_it != exec->steps.end());
        assert(step_it->approved_by == "judge_1");
        assert(!step_it->approved_at.time_since_epoch().count() == 0);
    }

    // Test 5: Step Denial
    {
        auto console = create_execution_console(peu_adapter);

        auto result = console->create_execution("Denial Test", "Test step denial", "operator");
        assert(result.has_value());
        std::string execution_id = *result;

        const auto* exec = console->get_execution(execution_id);
        assert(exec != nullptr);
        std::string lock_step_id;
        for (const auto& step : exec->steps) {
            if (step.phase == PipelinePhase::LOCK && step.requires_operator_approval) {
                lock_step_id = step.step_id;
                break;
            }
        }

        // Deny the step
        auto deny_result = console->deny_step(execution_id, lock_step_id, "judge_1", "Security concern");
        assert(deny_result.has_value());
        std::cout << "[PASS] Step denied" << std::endl;

        // Verify step marked failed
        exec = console->get_execution(execution_id);
        [[maybe_unused]] auto step_it = std::find_if(exec->steps.begin(), exec->steps.end(),
            [&lock_step_id](const ExecutionStep& s) { return s.step_id == lock_step_id; });
        assert(step_it != exec->steps.end());
        assert(step_it->status == PhaseStatus::FAILED);
        assert(step_it->error.find("Security concern") != std::string::npos);
    }

    // Test 6: Phase Transitions
    {
        auto console = create_execution_console(peu_adapter);

        auto result = console->create_execution("Phase Test", "Test phase transitions", "operator");
        assert(result.has_value());
        std::string execution_id = *result;

        // Check initial phase
        const auto* exec = console->get_execution(execution_id);
        assert(exec != nullptr);
        assert(exec->current_phase == PipelinePhase::FORGE);
        std::cout << "DEBUG: Initial phase = " << static_cast<int>(exec->current_phase) << std::endl;

        // Complete all FORGE steps
        for (const auto& step : exec->steps) {
            if (step.phase == PipelinePhase::FORGE) {
                auto forge_result = console->execute_step(execution_id, step.step_id);
                assert(forge_result.has_value());
            }
        }

        // Check phase after FORGE (should auto-advance to LOCK)
        exec = console->get_execution(execution_id);
        assert(exec != nullptr);
        std::cout << "DEBUG: Phase after FORGE = " << static_cast<int>(exec->current_phase) << std::endl;
        assert(exec->current_phase == PipelinePhase::LOCK);
        std::cout << "[PASS] Phase auto-advanced to LOCK after FORGE completion" << std::endl;

        // Complete LOCK phase steps (need approval for lock_seal_logic)
        exec = console->get_execution(execution_id);
        assert(exec != nullptr);
        for (const auto& step : exec->steps) {
            if (step.phase == PipelinePhase::LOCK) {
                if (step.requires_operator_approval) {
                    // Approve first
                    auto approve_result = console->approve_step(execution_id, step.step_id, "judge_1", "room2_judge");
                    assert(approve_result.has_value());
                }
                auto lock_result = console->execute_step(execution_id, step.step_id);
                assert(lock_result.has_value());
            }
        }

        // Check phase after LOCK (should auto-advance to SPLIT)
        exec = console->get_execution(execution_id);
        assert(exec != nullptr);
        std::cout << "DEBUG: Phase after LOCK = " << static_cast<int>(exec->current_phase) << std::endl;
        assert(exec->current_phase == PipelinePhase::SPLIT);
        std::cout << "[PASS] Phase auto-advanced to SPLIT after LOCK completion" << std::endl;

        // Complete SPLIT phase steps
        for (const auto& step : exec->steps) {
            if (step.phase == PipelinePhase::SPLIT) {
                auto split_result = console->execute_step(execution_id, step.step_id);
                assert(split_result.has_value());
            }
        }

        // Check phase after SPLIT (should auto-advance to SORT)
        exec = console->get_execution(execution_id);
        assert(exec != nullptr);
        std::cout << "DEBUG: Phase after SPLIT = " << static_cast<int>(exec->current_phase) << std::endl;
        assert(exec->current_phase == PipelinePhase::SORT);
        std::cout << "[PASS] Phase auto-advanced to SORT after SPLIT completion" << std::endl;

        // Complete SORT phase steps
        for (const auto& step : exec->steps) {
            if (step.phase == PipelinePhase::SORT) {
                auto sort_result = console->execute_step(execution_id, step.step_id);
                assert(sort_result.has_value());
            }
        }

        // Check phase after SORT (should auto-advance to INTEGRATE)
        exec = console->get_execution(execution_id);
        assert(exec != nullptr);
        std::cout << "DEBUG: Phase after SORT = " << static_cast<int>(exec->current_phase) << std::endl;
        assert(exec->current_phase == PipelinePhase::INTEGRATE);
        std::cout << "[PASS] Phase auto-advanced to INTEGRATE after SORT completion" << std::endl;

        // Complete INTEGRATE phase steps (requires approval)
        for (const auto& step : exec->steps) {
            if (step.phase == PipelinePhase::INTEGRATE) {
                if (step.requires_operator_approval) {
                    auto approve_result = console->approve_step(execution_id, step.step_id, "judge_1", "room2_judge");
                    assert(approve_result.has_value());
                }
                auto integrate_result = console->execute_step(execution_id, step.step_id);
                assert(integrate_result.has_value());
            }
        }

        // Check phase after INTEGRATE (should auto-advance to VERIFY)
        exec = console->get_execution(execution_id);
        assert(exec != nullptr);
        std::cout << "DEBUG: Phase after INTEGRATE = " << static_cast<int>(exec->current_phase) << std::endl;
        assert(exec->current_phase == PipelinePhase::VERIFY);
        std::cout << "[PASS] Phase auto-advanced to VERIFY after INTEGRATE completion" << std::endl;

        // Complete VERIFY phase steps
        for (const auto& step : exec->steps) {
            if (step.phase == PipelinePhase::VERIFY) {
                auto verify_result = console->execute_step(execution_id, step.step_id);
                assert(verify_result.has_value());
            }
        }

        // Check final phase (should auto-advance to COMPLETE)
        exec = console->get_execution(execution_id);
        assert(exec != nullptr);
        std::cout << "DEBUG: Final phase = " << static_cast<int>(exec->current_phase) << std::endl;
        assert(exec->current_phase == PipelinePhase::COMPLETE);
        assert(exec->overall_status == PhaseStatus::COMPLETED);
        std::cout << "[PASS] Phase auto-advanced to COMPLETE after VERIFY completion" << std::endl;
        std::cout << "[PASS] Full pipeline execution completed successfully" << std::endl;

        // Invalid transition from COMPLETE should fail
        auto invalid_result = console->advance_phase(execution_id, PipelinePhase::VERIFY);
        assert(!invalid_result.has_value());
        std::cout << "[PASS] Invalid phase transition from COMPLETE rejected" << std::endl;
    }

    // Test 7: Validation
    {
        auto console = create_execution_console(peu_adapter);

        auto result = console->create_execution("Validation Test", "Test validations", "operator");
        assert(result.has_value());
        std::string execution_id = *result;

        // Run various validations
        auto val1 = console->run_validation(execution_id, "crossbolt_integrity");
        assert(val1.has_value());
        assert(val1->passed);
        assert(val1->validator_name == "crossbolt_integrity");
        std::cout << "[PASS] CrossBolt validation" << std::endl;

        auto val2 = console->run_validation(execution_id, "reflex_halt");
        assert(val2.has_value());
        assert(val2->passed);
        std::cout << "[PASS] Reflex validation" << std::endl;

        auto val3 = console->run_validation(execution_id, "peu_authority");
        assert(val3.has_value());
        assert(val3->passed);
        std::cout << "[PASS] PEU authority validation" << std::endl;

        auto val4 = console->run_validation(execution_id, "triage_witness");
        assert(val4.has_value());
        assert(val4->passed);
        std::cout << "[PASS] Triage witness validation" << std::endl;

        auto val5 = console->run_validation(execution_id, "memory_provenance");
        assert(val5.has_value());
        assert(val5->passed);
        std::cout << "[PASS] Memory provenance validation" << std::endl;

        // Unknown validator
        auto val_unknown = console->run_validation(execution_id, "unknown_validator");
        assert(val_unknown.has_value());
        assert(!val_unknown->passed);
        std::cout << "[PASS] Unknown validator rejected" << std::endl;

        // Check validations stored
        auto validations = console->get_validations(execution_id);
        assert(validations.size() == 6);
        std::cout << "[PASS] Validations stored: " << validations.size() << std::endl;
    }

    // Test 8: Approval Requests
    {
        auto console = create_execution_console(peu_adapter);

        auto result = console->create_execution("Approval Request Test", "Test approval requests", "operator");
        assert(result.has_value());
        std::string execution_id = *result;

        // Request approval
        auto appr_result = console->request_approval(
            execution_id, "step_001", "Deploy to production", "room2_judge", std::chrono::minutes(30)
        );
        assert(appr_result.has_value());
        std::string request_id = *appr_result;
        std::cout << "[PASS] Approval requested: " << request_id << std::endl;

        // Get pending approvals
        auto pending = console->get_pending_approvals("room2_judge");
        assert(!pending.empty());
        [[maybe_unused]] bool found = false;
        for (const auto& req : pending) {
            if (req.request_id == request_id) {
                found = true;
                assert(req.required_role == "room2_judge");
                assert(req.state == ApprovalRequest::State::PENDING);
                break;
            }
        }
        assert(found);
        std::cout << "[PASS] Pending approvals retrieved" << std::endl;

        // Get all pending (no role filter)
        auto all_pending = console->get_pending_approvals("");
        assert(all_pending.size() >= pending.size());
    }

    // Test 9: Audit Log
    {
        auto console = create_execution_console(peu_adapter);

        auto result = console->create_execution("Audit Test", "Test audit logging", "operator");
        assert(result.has_value());
        std::string execution_id = *result;

        // Execute a step to generate audit entries
        const auto* exec = console->get_execution(execution_id);
        assert(exec != nullptr);
        console->execute_step(execution_id, exec->steps[0].step_id);

        // Get audit log
        auto audit = console->get_audit_log(execution_id);
        assert(!audit.empty());
        [[maybe_unused]] bool has_created = false, has_started = false, has_completed = false;
        for (const auto& entry : audit) {
            if (entry.find("EXECUTION_CREATED") != std::string::npos) has_created = true;
            if (entry.find("STEP_STARTED") != std::string::npos) has_started = true;
            if (entry.find("STEP_COMPLETED") != std::string::npos) has_completed = true;
        }
        assert(has_created && has_started && has_completed);
        std::cout << "[PASS] Audit log entries present" << std::endl;

        // Get execution log
        std::string log = console->get_execution_log(execution_id);
        assert(!log.empty());
        assert(log.find("Audit Test") != std::string::npos);
        std::cout << "[PASS] Execution log generated" << std::endl;
    }

    // Test 10: Room Assignment
    {
        auto console = create_execution_console(peu_adapter);

        auto result = console->create_execution("Room Test", "Test room assignment", "operator");
        assert(result.has_value());
        std::string execution_id = *result;

        // Assign room
        auto room_result = console->assign_room(execution_id, RoomId::ROOM_2_EVOFUSE);
        assert(room_result.has_value());
        std::cout << "[PASS] Room assigned: ROOM_2_EVOFUSE" << std::endl;

        // Get assigned room
        RoomId assigned = console->get_assigned_room(execution_id);
        assert(assigned == RoomId::ROOM_2_EVOFUSE);
        std::cout << "[PASS] Room assignment retrieved" << std::endl;

        // Default room
        auto result2 = console->create_execution("Default Room", "Test default room", "operator");
        assert(result2.has_value());
        RoomId default_room = console->get_assigned_room(*result2);
        assert(default_room == RoomId::ROOM_0_SOVEREIGN_FUEL);
        std::cout << "[PASS] Default room is ROOM_0_SOVEREIGN_FUEL" << std::endl;
    }

    // Test 11: Execution Status & Progress
    {
        auto console = create_execution_console(peu_adapter);

        auto result = console->create_execution("Progress Test", "Test progress tracking", "operator");
        assert(result.has_value());
        std::string execution_id = *result;

        // Initially not active (PENDING)
        assert(!console->is_execution_active(execution_id));

        // Execute first step
        const auto* exec = console->get_execution(execution_id);
        assert(exec != nullptr);
        console->execute_step(execution_id, exec->steps[0].step_id);

        // Now active
        assert(console->is_execution_active(execution_id));

        // Check progress
        double progress = console->get_execution_progress(execution_id);
        assert(progress > 0.0 && progress <= 1.0);
        std::cout << "[PASS] Progress: " << (progress * 100) << "%" << std::endl;

        // Execute a few more steps to increase progress
        for (const auto& step : exec->steps) {
            if (step.status != PhaseStatus::COMPLETED && step.phase == PipelinePhase::FORGE) {
                console->execute_step(execution_id, step.step_id);
            }
        }

        progress = console->get_execution_progress(execution_id);
        assert(progress > 0.0 && progress <= 1.0);
        std::cout << "[PASS] Progress after FORGE: " << (progress * 100) << "%" << std::endl;

        // Check current phase (should be LOCK after auto-advance)
        exec = console->get_execution(execution_id);
        std::cout << "DEBUG: Current phase = " << static_cast<int>(exec->current_phase) << std::endl;
        
        // Verify execution is active
        assert(console->is_execution_active(execution_id));
        std::cout << "[PASS] Execution status and progress tracking works" << std::endl;
        
        // Test advance_phase with invalid transition (should fail)
        auto invalid_result = console->advance_phase(execution_id, PipelinePhase::VERIFY);
        assert(!invalid_result.has_value());
        std::cout << "[PASS] Invalid phase transition rejected" << std::endl;
    }

    // Test 12: Retry Failed Step
    {
        auto console = create_execution_console(peu_adapter);

        auto result = console->create_execution("Retry Test", "Test step retry", "operator");
        assert(result.has_value());
        std::string execution_id = *result;

        const auto* exec = console->get_execution(execution_id);
        assert(exec != nullptr);

        // Deny a step
        std::string step_id = exec->steps[0].step_id;
        console->deny_step(execution_id, step_id, "operator", "Test denial");

        // Verify failed
        exec = console->get_execution(execution_id);
        [[maybe_unused]] auto step_it = std::find_if(exec->steps.begin(), exec->steps.end(),
            [&step_id](const ExecutionStep& s) { return s.step_id == step_id; });
        assert(step_it != exec->steps.end());
        assert(step_it->status == PhaseStatus::FAILED);

        // Retry
        auto retry_result = console->retry_step(execution_id, step_id);
        assert(retry_result.has_value());

        // Verify reset to PENDING
        exec = console->get_execution(execution_id);
        step_it = std::find_if(exec->steps.begin(), exec->steps.end(),
            [&step_id](const ExecutionStep& s) { return s.step_id == step_id; });
        assert(step_it != exec->steps.end());
        assert(step_it->status == PhaseStatus::PENDING);
        assert(step_it->error.empty());
        std::cout << "[PASS] Failed step retried and reset to PENDING" << std::endl;
    }

    // Test 13: Execution Listing
    {
        auto console = create_execution_console(peu_adapter);

        // Create multiple executions
        auto result1 = console->create_execution("Pipeline A", "First pipeline", "operator_1");
        assert(result1.has_value());
        auto result2 = console->create_execution("Pipeline B", "Second pipeline", "operator_2");
        assert(result2.has_value());
        auto result3 = console->create_execution("Pipeline C", "Third pipeline", "operator_1");
        assert(result3.has_value());

        // List all
        auto all = console->list_executions("");
        std::cout << "DEBUG: list_executions returned " << all.size() << " executions" << std::endl;
        assert(all.size() >= 3);
        std::cout << "[PASS] All executions listed: " << all.size() << std::endl;

        // Filter by operator
        auto op1 = console->list_executions("operator_1");
        std::cout << "DEBUG: operator_1 executions: " << op1.size() << std::endl;
        assert(op1.size() >= 2);
        std::cout << "[PASS] Operator-filtered executions: " << op1.size() << std::endl;

        // Filter by phase
        auto forge_phase = console->list_executions("", PipelinePhase::FORGE);
        std::cout << "DEBUG: FORGE phase executions: " << forge_phase.size() << std::endl;
        assert(forge_phase.size() >= 3);
    }

    // Test 14: Cancellation
    {
        auto console = create_execution_console(peu_adapter);

        auto result = console->create_execution("Cancel Test", "Test cancellation", "operator");
        assert(result.has_value());
        std::string execution_id = *result;

        console->cancel_execution(execution_id);

        const auto* exec = console->get_execution(execution_id);
        assert(exec != nullptr);
        assert(exec->overall_status == PhaseStatus::FAILED);
        assert(exec->completed_at.time_since_epoch().count() != 0);
        std::cout << "[PASS] Execution cancelled" << std::endl;
    }

    std::cout << "\n=== All Execution Console Tests PASSED ===" << std::endl;
    return 0;
}