#pragma once

#ifndef EXECUTION_CONSOLE_HPP
#define EXECUTION_CONSOLE_HPP

#include <cstdint>
#include <string>
#include <vector>
#include <map>
#include <memory>
#include <chrono>
#include <expected>
#include <functional>
#include <atomic>
#include <mutex>

// Forward declaration for PEU adapter
namespace peu { class PEUAdapter; }

namespace execution_console {

// ============================================================================
// FlowStation Execution Console
// Governed FORGE → LOCK → SPLIT → SORT → INTEGRATE → VERIFY workflow
// Execution progress, logs, validation, approvals, and audit history
// Separate from the actual operator terminal
// ============================================================================

// -- Pipeline Phases --
enum class PipelinePhase : uint8_t {
    IDLE = 0,
    FORGE = 1,      // Code preparation, room selection
    LOCK = 2,       // Cryptographic sealing, immutability
    SPLIT = 3,      // Logic decomposition
    SORT = 4,       // Organization, validation
    INTEGRATE = 5,  // Final assembly
    VERIFY = 6,     // Validation, testing
    COMPLETE = 7,
    FAILED = 255,
};

// -- Phase Status --
enum class PhaseStatus : uint8_t {
    PENDING = 0,
    RUNNING = 1,
    AWAITING_APPROVAL = 2,
    COMPLETED = 3,
    FAILED = 4,
    SKIPPED = 5,
};

// -- Room Selection --
enum class RoomId : uint8_t {
    ROOM_0_SOVEREIGN_FUEL = 0,  // Core power, entropy source
    ROOM_1_LOGIC_LOCK = 1,      // Auth & access control
    ROOM_2_EVOFUSE = 2,         // HUB, AI fusion brain
    ROOM_3_PASSPATROL = 3,      // Shared node, crossover
    ROOM_4_FLOW_CONTROL = 4,    // Bottom loop giver
    ROOM_5_AIZQUAD = 5,         // Bottom loop giver
};

// -- Execution Step --
struct ExecutionStep {
    std::string step_id;
    PipelinePhase phase;
    RoomId room;
    std::string description;
    std::string command;
    std::vector<std::string> prerequisites;
    PhaseStatus status = PhaseStatus::PENDING;
    std::chrono::system_clock::time_point started_at;
    std::chrono::system_clock::time_point completed_at;
    std::string output;
    std::string error;
    bool requires_operator_approval = false;
    std::string approved_by;
    std::chrono::system_clock::time_point approved_at;
};

// -- Pipeline Execution --
struct PipelineExecution {
    std::string execution_id;
    std::string name;
    std::string description;
    std::vector<ExecutionStep> steps;
    PipelinePhase current_phase = PipelinePhase::IDLE;
    PhaseStatus overall_status = PhaseStatus::PENDING;
    std::chrono::system_clock::time_point created_at;
    std::chrono::system_clock::time_point started_at;
    std::chrono::system_clock::time_point completed_at;
    std::string operator_id;
    std::map<std::string, std::string> metadata;
};

// -- Validation Result --
struct ValidationResult {
    bool passed = false;
    std::string validator_name;
    std::string details;
    std::chrono::system_clock::time_point validated_at;
    std::string validated_by;
    std::map<std::string, std::string> metrics;
};

// -- Approval Request --
struct ApprovalRequest {
    std::string request_id;
    std::string execution_id;
    std::string step_id;
    std::string description;
    std::string required_role;  // "operator", "room2_judge", "undisputed"
    std::chrono::system_clock::time_point requested_at;
    std::chrono::system_clock::time_point expires_at;
    enum class State { PENDING, APPROVED, DENIED, EXPIRED } state = State::PENDING;
    std::string decided_by;
    std::chrono::system_clock::time_point decided_at;
    std::string reason;
};

// -- Execution Console Interface --
class ExecutionConsole {
public:
    virtual ~ExecutionConsole() = default;
    
    // Pipeline management
    virtual std::expected<std::string, std::string> create_execution(
        const std::string& name,
        const std::string& description,
        const std::string& operator_id
    ) = 0;
    
    virtual void cancel_execution(const std::string& execution_id) = 0;
    virtual const PipelineExecution* get_execution(const std::string& execution_id) const = 0;
    virtual PipelineExecution* get_mutable_execution(const std::string& execution_id) = 0;
    virtual std::vector<PipelineExecution> list_executions(
        const std::string& operator_id = "",
        PipelinePhase phase_filter = PipelinePhase::IDLE
    ) const = 0;
    
    // Step execution
    virtual std::expected<void, std::string> execute_step(
        const std::string& execution_id,
        const std::string& step_id
    ) = 0;
    
    virtual std::expected<void, std::string> approve_step(
        const std::string& execution_id,
        const std::string& step_id,
        const std::string& approver_id,
        const std::string& role
    ) = 0;
    
    virtual std::expected<void, std::string> deny_step(
        const std::string& execution_id,
        const std::string& step_id,
        const std::string& denier_id,
        const std::string& reason
    ) = 0;
    
    // Phase transitions
    virtual std::expected<void, std::string> advance_phase(
        const std::string& execution_id,
        PipelinePhase next_phase
    ) = 0;
    
    virtual std::expected<void, std::string> retry_step(
        const std::string& execution_id,
        const std::string& step_id
    ) = 0;
    
    // Validation
    virtual std::expected<ValidationResult, std::string> run_validation(
        const std::string& execution_id,
        const std::string& validator_name
    ) = 0;
    
    virtual std::vector<ValidationResult> get_validations(const std::string& execution_id) const = 0;
    
    // Approval requests
    virtual std::expected<std::string, std::string> request_approval(
        const std::string& execution_id,
        const std::string& step_id,
        const std::string& description,
        const std::string& required_role,
        std::chrono::minutes timeout = std::chrono::minutes(30)
    ) = 0;
    
    virtual std::vector<ApprovalRequest> get_pending_approvals(const std::string& role = "") const = 0;
    
    // Audit & logs
    virtual std::vector<std::string> get_audit_log(const std::string& execution_id) const = 0;
    virtual std::string get_execution_log(const std::string& execution_id) const = 0;
    
    // Room management
    virtual std::expected<void, std::string> assign_room(const std::string& execution_id, RoomId room) = 0;
    virtual RoomId get_assigned_room(const std::string& execution_id) const = 0;
    
    // Status
    virtual bool is_execution_active(const std::string& execution_id) const = 0;
    virtual double get_execution_progress(const std::string& execution_id) const = 0; // 0.0 - 1.0
};

// -- Factory --
std::unique_ptr<ExecutionConsole> create_execution_console(std::shared_ptr<peu::PEUAdapter> peu_adapter = nullptr);

} // namespace execution_console

#endif // EXECUTION_CONSOLE_HPP