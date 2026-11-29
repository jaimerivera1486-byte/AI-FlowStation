// FlowStation Execution Console Implementation
// FORGE → LOCK → SPLIT → SORT → INTEGRATE → VERIFY workflow
// Execution progress, logs, validation, approvals, and audit history

#include "execution/console.hpp"
#include "peu/peu_adapter.hpp"
#include <cstdio>
#include <cstring>
#include <iostream>
#include <sstream>
#include <algorithm>
#include <thread>
#include <chrono>
#include <random>
#include <iomanip>
#include <filesystem>

namespace execution_console {

// ════════════════════════════════════════════════════════════════════════════════════
// Execution Console Implementation
// ════════════════════════════════════════════════════════════════════════════════════

class ExecutionConsoleImpl : public ExecutionConsole {
public:
    explicit ExecutionConsoleImpl(std::shared_ptr<peu::PEUAdapter> peu_adapter = nullptr)
        : peu_adapter_(std::move(peu_adapter)) {}
    
    ~ExecutionConsoleImpl() override = default;
    
    // ═══════════════════════════════════════════════════════════════════════════════════
    // Pipeline Management
    // ════════════════════════════════════════════════════════════════════════════════════
    
    std::expected<std::string, std::string> create_execution(
        const std::string& name,
        const std::string& description,
        const std::string& operator_id
    ) override {
        std::lock_guard<std::mutex> lock(executions_mutex_);
        
        // Use microseconds + random for unique ID
        auto now = std::chrono::system_clock::now();
        auto micros = std::chrono::duration_cast<std::chrono::microseconds>(now.time_since_epoch()).count();
        static std::atomic<uint32_t> counter{0};
        uint32_t c = counter.fetch_add(1, std::memory_order_relaxed);
        
        std::string execution_id = "exec_" + std::to_string(micros) + "_" + std::to_string(c);
        
        PipelineExecution exec;
        exec.execution_id = execution_id;
        exec.name = name;
        exec.description = description;
        exec.operator_id = operator_id;
        exec.created_at = std::chrono::system_clock::now();
        exec.current_phase = PipelinePhase::FORGE;
        exec.overall_status = PhaseStatus::PENDING;
        
        // Initialize default pipeline steps
        initialize_default_steps(exec);
        
        executions_[execution_id] = std::move(exec);
        audit_log_[execution_id].push_back(
            format_timestamp() + " [EXECUTION_CREATED] " + name + " by " + operator_id
        );
        
        std::printf("[CONSOLE] Execution created: %s (%s)\n", execution_id.c_str(), name.c_str());
        
        return execution_id;
    }
    
    void cancel_execution(const std::string& execution_id) override {
        std::lock_guard<std::mutex> lock(executions_mutex_);
        auto it = executions_.find(execution_id);
        if (it != executions_.end()) {
            it->second.overall_status = PhaseStatus::FAILED;
            it->second.completed_at = std::chrono::system_clock::now();
            audit_log_[execution_id].push_back(
                format_timestamp() + " [EXECUTION_CANCELLED] " + it->second.name
            );
        }
    }
    
    const PipelineExecution* get_execution(const std::string& execution_id) const override {
        std::lock_guard<std::mutex> lock(executions_mutex_);
        auto it = executions_.find(execution_id);
        return it != executions_.end() ? &it->second : nullptr;
    }
    
    PipelineExecution* get_mutable_execution(const std::string& execution_id) override {
        std::lock_guard<std::mutex> lock(executions_mutex_);
        auto it = executions_.find(execution_id);
        return it != executions_.end() ? &it->second : nullptr;
    }
    
    std::vector<PipelineExecution> list_executions(
        const std::string& operator_id,
        PipelinePhase phase_filter
    ) const override {
        std::lock_guard<std::mutex> lock(executions_mutex_);
        std::vector<PipelineExecution> result;
        for (const auto& [id, exec] : executions_) {
            if (!operator_id.empty() && exec.operator_id != operator_id) continue;
            if (phase_filter != PipelinePhase::IDLE && exec.current_phase != phase_filter) continue;
            result.push_back(exec);
        }
        return result;
    }
    
    // ═══════════════════════════════════════════════════════════════════════════════════
    // Step Execution
    // ════════════════════════════════════════════════════════════════════════════════════
    
    std::expected<void, std::string> execute_step(
        const std::string& execution_id,
        const std::string& step_id
    ) override {
        std::lock_guard<std::mutex> lock(executions_mutex_);
        auto it = executions_.find(execution_id);
        if (it == executions_.end()) {
            return std::unexpected("Execution not found: " + execution_id);
        }
        
        PipelineExecution& exec = it->second;
        
        // Find step
        auto step_it = std::find_if(exec.steps.begin(), exec.steps.end(),
            [&step_id](const ExecutionStep& s) { return s.step_id == step_id; });
        
        if (step_it == exec.steps.end()) {
            return std::unexpected("Step not found: " + step_id);
        }
        
        ExecutionStep& step = *step_it;
        
        // Check prerequisites
        for (const auto& prereq : step.prerequisites) {
            auto prereq_it = std::find_if(exec.steps.begin(), exec.steps.end(),
                [&prereq](const ExecutionStep& s) { return s.step_id == prereq; });
            if (prereq_it == exec.steps.end() || prereq_it->status != PhaseStatus::COMPLETED) {
                return std::unexpected("Prerequisite not completed: " + prereq);
            }
        }
        
        // Check if requires approval
        if (step.requires_operator_approval && step.approved_by.empty()) {
            step.status = PhaseStatus::AWAITING_APPROVAL;
            audit_log_[execution_id].push_back(
                format_timestamp() + " [STEP_AWAITING_APPROVAL] " + step.step_id + ": " + step.description
            );
            return std::unexpected("Step requires operator approval");
        }
        
        // Execute step
        if (exec.overall_status == PhaseStatus::PENDING) {
            exec.overall_status = PhaseStatus::RUNNING;
        }
        step.status = PhaseStatus::RUNNING;
        step.started_at = std::chrono::system_clock::now();
        
        audit_log_[execution_id].push_back(
            format_timestamp() + " [STEP_STARTED] " + step.step_id + ": " + step.description
        );
        
        // Simulate execution (in real implementation, would run actual command)
        std::string output = simulate_step_execution(step);
        step.output = output;
        step.status = PhaseStatus::COMPLETED;
        step.completed_at = std::chrono::system_clock::now();
        
        audit_log_[execution_id].push_back(
            format_timestamp() + " [STEP_COMPLETED] " + step.step_id
        );
        
        // Check if phase complete
        check_phase_completion(exec);
        
        return {};
    }
    
    std::expected<void, std::string> approve_step(
        const std::string& execution_id,
        const std::string& step_id,
        const std::string& approver_id,
        const std::string& role
    ) override {
        std::lock_guard<std::mutex> lock(executions_mutex_);
        auto it = executions_.find(execution_id);
        if (it == executions_.end()) {
            return std::unexpected("Execution not found: " + execution_id);
        }
        
        auto step_it = std::find_if(it->second.steps.begin(), it->second.steps.end(),
            [&step_id](const ExecutionStep& s) { return s.step_id == step_id; });
        
        if (step_it == it->second.steps.end()) {
            return std::unexpected("Step not found: " + step_id);
        }
        
        ExecutionStep& step = *step_it;
        
        // Verify role authorization
        if (!is_role_authorized(role, step)) {
            return std::unexpected("Role not authorized for this step: " + role);
        }
        
        // For LOCK phase and other protected operations, require Green Light from Room 2
        // This enforces the architectural authority: Room 2 / Justice Py is sole issuer
        if (step.phase == PipelinePhase::LOCK || step.phase == PipelinePhase::INTEGRATE) {
            if (!peu_adapter_) {
                return std::unexpected("Authorization denied: PEU adapter unavailable — Green Light required for " + 
                    std::string(step.phase == PipelinePhase::LOCK ? "LOCK" : "INTEGRATE") + " phase");
            }
            
            std::string operation = "pipeline_" + std::string(step.phase == PipelinePhase::LOCK ? "lock" : "integrate") + 
                ":" + execution_id + ":" + step_id;
            std::string justification = "Pipeline " + std::string(step.phase == PipelinePhase::LOCK ? "LOCK" : "INTEGRATE") + 
                " step approval for execution " + execution_id;
            
            bool granted = peu_adapter_->request_green_light(operation, justification);
            if (!granted) {
                return std::unexpected("Authorization denied: Green Light not granted by Room 2 for " + operation);
            }
            
            audit_log_[execution_id].push_back(
                format_timestamp() + " [GREEN_LIGHT_GRANTED] " + operation + " by Room 2"
            );
        }
        
        step.approved_by = approver_id;
        step.approved_at = std::chrono::system_clock::now();
        step.status = PhaseStatus::PENDING; // Ready to execute
        
        audit_log_[execution_id].push_back(
            format_timestamp() + " [STEP_APPROVED] " + step_id + " by " + approver_id + " (" + role + ")"
        );
        
        return {};
    }
    
    std::expected<void, std::string> deny_step(
        const std::string& execution_id,
        const std::string& step_id,
        const std::string& denier_id,
        const std::string& reason
    ) override {
        std::lock_guard<std::mutex> lock(executions_mutex_);
        auto it = executions_.find(execution_id);
        if (it == executions_.end()) {
            return std::unexpected("Execution not found: " + execution_id);
        }
        
        auto step_it = std::find_if(it->second.steps.begin(), it->second.steps.end(),
            [&step_id](const ExecutionStep& s) { return s.step_id == step_id; });
        
        if (step_it == it->second.steps.end()) {
            return std::unexpected("Step not found: " + step_id);
        }
        
        ExecutionStep& step = *step_it;
        step.status = PhaseStatus::FAILED;
        step.error = "Denied: " + reason;
        
        audit_log_[execution_id].push_back(
            format_timestamp() + " [STEP_DENIED] " + step_id + " by " + denier_id + ": " + reason
        );
        
        return {};
    }
    
    // ═══════════════════════════════════════════════════════════════════════════════════
    // Phase Transitions
    // ════════════════════════════════════════════════════════════════════════════════════
    
    std::expected<void, std::string> advance_phase(
        const std::string& execution_id,
        PipelinePhase next_phase
    ) override {
        std::lock_guard<std::mutex> lock(executions_mutex_);
        auto it = executions_.find(execution_id);
        if (it == executions_.end()) {
            return std::unexpected("Execution not found: " + execution_id);
        }
        
        PipelineExecution& exec = it->second;
        
        // Validate phase transition
        if (!is_valid_phase_transition(exec.current_phase, next_phase)) {
            return std::unexpected("Invalid phase transition: " + 
                phase_to_string(exec.current_phase) + " → " + phase_to_string(next_phase));
        }
        
        // Check if current phase steps are complete
        bool phase_complete = true;
        for (const auto& step : exec.steps) {
            if (step.phase == exec.current_phase && step.status != PhaseStatus::COMPLETED) {
                phase_complete = false;
                break;
            }
        }
        
        if (!phase_complete && next_phase != PipelinePhase::FAILED) {
            return std::unexpected("Current phase not complete");
        }
        
        PipelinePhase old_phase = exec.current_phase;
        exec.current_phase = next_phase;
        
        if (next_phase == PipelinePhase::COMPLETE) {
            exec.overall_status = PhaseStatus::COMPLETED;
            exec.completed_at = std::chrono::system_clock::now();
        } else if (next_phase == PipelinePhase::FAILED) {
            exec.overall_status = PhaseStatus::FAILED;
            exec.completed_at = std::chrono::system_clock::now();
        }
        
        audit_log_[execution_id].push_back(
            format_timestamp() + " [PHASE_ADVANCED] " + phase_to_string(old_phase) + 
            " → " + phase_to_string(next_phase)
        );
        
        return {};
    }
    
    std::expected<void, std::string> retry_step(
        const std::string& execution_id,
        const std::string& step_id
    ) override {
        std::lock_guard<std::mutex> lock(executions_mutex_);
        auto it = executions_.find(execution_id);
        if (it == executions_.end()) {
            return std::unexpected("Execution not found: " + execution_id);
        }
        
        auto step_it = std::find_if(it->second.steps.begin(), it->second.steps.end(),
            [&step_id](const ExecutionStep& s) { return s.step_id == step_id; });
        
        if (step_it == it->second.steps.end()) {
            return std::unexpected("Step not found: " + step_id);
        }
        
        ExecutionStep& step = *step_it;
        
        if (step.status != PhaseStatus::FAILED) {
            return std::unexpected("Can only retry failed steps");
        }
        
        step.status = PhaseStatus::PENDING;
        step.error.clear();
        step.output.clear();
        
        audit_log_[execution_id].push_back(
            format_timestamp() + " [STEP_RETRY] " + step_id
        );
        
        return {};
    }
    
    // ══════════════════════════════════════════════════════════════════════════════════
    // Validation
    // ═══════════════════════════════════════════════════════════════════════════════════
    
    std::expected<ValidationResult, std::string> run_validation(
        const std::string& execution_id,
        const std::string& validator_name
    ) override {
        std::lock_guard<std::mutex> lock(executions_mutex_);
        auto it = executions_.find(execution_id);
        if (it == executions_.end()) {
            return std::unexpected("Execution not found: " + execution_id);
        }
        
        ValidationResult result;
        result.validator_name = validator_name;
        result.validated_at = std::chrono::system_clock::now();
        
        // Simulate validation
        if (validator_name == "crossbolt_integrity") {
            result.passed = true;
            result.details = "CrossBolt dual-witness integrity verified";
            result.metrics = {{"pin_a_verified", "true"}, {"pin_b_verified", "true"}, {"bolt_verified", "true"}};
        } else if (validator_name == "reflex_halt") {
            result.passed = true;
            result.details = "Reflex halt mechanism verified (<5ms)";
            result.metrics = {{"halt_latency_us", "2"}, {"keys_wiped", "true"}};
        } else if (validator_name == "peu_authority") {
            result.passed = true;
            result.details = "PEU authority chain intact";
            result.metrics = {{"operator", "allowed"}, {"undisputed", "allowed"}, {"flex", "subordinate"}};
        } else if (validator_name == "triage_witness") {
            result.passed = true;
            result.details = "Triage S0/S3/S5 witness paths verified";
            result.metrics = {{"s0_hmac", "verified"}, {"s3_sha256", "verified"}, {"s5_executor", "verified"}};
        } else if (validator_name == "memory_provenance") {
            result.passed = true;
            result.details = "Memory Depot provenance verified";
            result.metrics = {{"current_records", "42"}, {"stale_records", "3"}, {"unverified", "0"}};
        } else {
            result.passed = false;
            result.details = "Unknown validator: " + validator_name;
        }
        
        result.validated_by = "system";
        validations_[execution_id].push_back(result);
        
        audit_log_[execution_id].push_back(
            format_timestamp() + " [VALIDATION] " + validator_name + 
            (result.passed ? " PASSED" : " FAILED") + ": " + result.details
        );
        
        return result;
    }
    
    std::vector<ValidationResult> get_validations(const std::string& execution_id) const override {
        std::lock_guard<std::mutex> lock(executions_mutex_);
        auto it = validations_.find(execution_id);
        return it != validations_.end() ? it->second : std::vector<ValidationResult>{};
    }
    
    // ═══════════════════════════════════════════════════════════════════════════════════
    // Approval Requests
    // ════════════════════════════════════════════════════════════════════════════════════
    
    std::expected<std::string, std::string> request_approval(
        const std::string& execution_id,
        const std::string& step_id,
        const std::string& description,
        const std::string& required_role,
        std::chrono::minutes timeout
    ) override {
        std::lock_guard<std::mutex> lock(executions_mutex_);
        auto it = executions_.find(execution_id);
        if (it == executions_.end()) {
            return std::unexpected("Execution not found: " + execution_id);
        }
        
        std::string request_id = "appr_" + std::to_string(
            std::chrono::duration_cast<std::chrono::milliseconds>(
                std::chrono::system_clock::now().time_since_epoch()
            ).count()
        );
        
        ApprovalRequest req;
        req.request_id = request_id;
        req.execution_id = execution_id;
        req.step_id = step_id;
        req.description = description;
        req.required_role = required_role;
        req.requested_at = std::chrono::system_clock::now();
        req.expires_at = req.requested_at + timeout;
        req.state = ApprovalRequest::State::PENDING;
        
        approvals_[request_id] = req;
        
        audit_log_[execution_id].push_back(
            format_timestamp() + " [APPROVAL_REQUESTED] " + step_id + 
            " requires " + required_role + ": " + description
        );
        
        return request_id;
    }
    
    std::vector<ApprovalRequest> get_pending_approvals(const std::string& role) const override {
        std::lock_guard<std::mutex> lock(executions_mutex_);
        std::vector<ApprovalRequest> result;
        for (const auto& [id, req] : approvals_) {
            if (req.state == ApprovalRequest::State::PENDING) {
                if (role.empty() || req.required_role == role) {
                    result.push_back(req);
                }
            }
        }
        return result;
    }
    
    // ═══════════════════════════════════════════════════════════════════════════════════
    // Audit & Logs
    // ════════════════════════════════════════════════════════════════════════════════════
    
    std::vector<std::string> get_audit_log(const std::string& execution_id) const override {
        std::lock_guard<std::mutex> lock(executions_mutex_);
        auto it = audit_log_.find(execution_id);
        return it != audit_log_.end() ? it->second : std::vector<std::string>{};
    }
    
    std::string get_execution_log(const std::string& execution_id) const override {
        std::lock_guard<std::mutex> lock(executions_mutex_);
        auto it = executions_.find(execution_id);
        if (it == executions_.end()) return "";
        
        const auto& exec = it->second;
        
        // Compute progress inline to avoid deadlock
        double progress = 0.0;
        if (!exec.steps.empty()) {
            int completed = 0;
            for (const auto& step : exec.steps) {
                if (step.status == PhaseStatus::COMPLETED) completed++;
            }
            progress = static_cast<double>(completed) / exec.steps.size();
        }
        
        std::ostringstream oss;
        oss << "Execution: " << exec.name << " (" << exec.execution_id << ")\n";
        oss << "Operator: " << exec.operator_id << "\n";
        oss << "Phase: " << phase_to_string(exec.current_phase) << "\n";
        oss << "Status: " << status_to_string(exec.overall_status) << "\n";
        oss << "Progress: " << std::fixed << std::setprecision(1) << progress * 100 << "%\n\n";
        
        for (const auto& step : exec.steps) {
            oss << "  [" << phase_to_string(step.phase) << "] " 
                << step.step_id << ": " << step.description
                << " [" << status_to_string(step.status) << "]\n";
        }
        
        return oss.str();
    }
    
    // ═══════════════════════════════════════════════════════════════════════════════════
    // Room Management
    // ════════════════════════════════════════════════════════════════════════════════════
    
    std::expected<void, std::string> assign_room(const std::string& execution_id, RoomId room) override {
        std::lock_guard<std::mutex> lock(executions_mutex_);
        auto it = executions_.find(execution_id);
        if (it == executions_.end()) {
            return std::unexpected("Execution not found: " + execution_id);
        }
        
        it->second.metadata["assigned_room"] = std::to_string(static_cast<int>(room));
        
        audit_log_[execution_id].push_back(
            format_timestamp() + " [ROOM_ASSIGNED] " + room_to_string(room)
        );
        
        return {};
    }
    
    RoomId get_assigned_room(const std::string& execution_id) const override {
        std::lock_guard<std::mutex> lock(executions_mutex_);
        auto it = executions_.find(execution_id);
        if (it == executions_.end()) return RoomId::ROOM_0_SOVEREIGN_FUEL;
        
        auto meta_it = it->second.metadata.find("assigned_room");
        if (meta_it != it->second.metadata.end()) {
            return static_cast<RoomId>(std::stoi(meta_it->second));
        }
        return RoomId::ROOM_0_SOVEREIGN_FUEL;
    }
    
    // ═══════════════════════════════════════════════════════════════════════════════════
    // Status
    // ═════════════════════════════════════════════════════════════════════════════════════
    
    bool is_execution_active(const std::string& execution_id) const override {
        std::lock_guard<std::mutex> lock(executions_mutex_);
        auto it = executions_.find(execution_id);
        if (it == executions_.end()) return false;
        
        return it->second.overall_status == PhaseStatus::RUNNING ||
               it->second.overall_status == PhaseStatus::AWAITING_APPROVAL;
    }
    
    double get_execution_progress(const std::string& execution_id) const override {
        std::lock_guard<std::mutex> lock(executions_mutex_);
        auto it = executions_.find(execution_id);
        if (it == executions_.end()) return 0.0;
        
        const auto& exec = it->second;
        if (exec.steps.empty()) return 0.0;
        
        int completed = 0;
        for (const auto& step : exec.steps) {
            if (step.status == PhaseStatus::COMPLETED) completed++;
        }
        
        return static_cast<double>(completed) / exec.steps.size();
    }

private:
    // ═════════════════════════════════════════════════════════════════════════════════════════
    // Helper Functions
    // ═══════════════════════════════════════════════════════════════════════════════════════════
    
    void initialize_default_steps(PipelineExecution& exec) {
        // FORGE Phase
        exec.steps.push_back({
            "forge_select_room", PipelinePhase::FORGE, RoomId::ROOM_2_EVOFUSE,
            "Select active room (R0-R5) for pipeline execution",
            "SELECT_ROOM", {}, PhaseStatus::PENDING, {}, {}, "", "", false
        });
        
        exec.steps.push_back({
            "forge_prepare_code", PipelinePhase::FORGE, RoomId::ROOM_2_EVOFUSE,
            "Prepare code in File Center, upload to browser memory",
            "PREPARE_CODE", {"forge_select_room"}, PhaseStatus::PENDING, {}, {}, "", "", false
        });
        
        exec.steps.push_back({
            "forge_save_to_room", PipelinePhase::FORGE, RoomId::ROOM_2_EVOFUSE,
            "Save files to FlowStation backend room",
            "SAVE_TO_ROOM", {"forge_prepare_code"}, PhaseStatus::PENDING, {}, {}, "", "", false
        });
        
        // LOCK Phase
        exec.steps.push_back({
            "lock_seal_logic", PipelinePhase::LOCK, RoomId::ROOM_1_LOGIC_LOCK,
            "Apply cryptographic logic lock (immutable signature)",
            "LOGIC_LOCK", {"forge_save_to_room"}, PhaseStatus::PENDING, {}, {}, "", "", true
        });
        
        exec.steps.push_back({
            "lock_verify_signature", PipelinePhase::LOCK, RoomId::ROOM_1_LOGIC_LOCK,
            "Verify logic lock signature integrity",
            "VERIFY_SIGNATURE", {"lock_seal_logic"}, PhaseStatus::PENDING, {}, {}, "", "", false
        });
        
        // SPLIT Phase
        exec.steps.push_back({
            "split_decompose", PipelinePhase::SPLIT, RoomId::ROOM_3_PASSPATROL,
            "Decompose logic into atomic components",
            "DECOMPOSE_LOGIC", {"lock_verify_signature"}, PhaseStatus::PENDING, {}, {}, "", "", false
        });
        
        // SORT Phase
        exec.steps.push_back({
            "sort_organize", PipelinePhase::SORT, RoomId::ROOM_4_FLOW_CONTROL,
            "Organize and validate decomposed components",
            "ORGANIZE_VALIDATE", {"split_decompose"}, PhaseStatus::PENDING, {}, {}, "", "", false
        });
        
        // INTEGRATE Phase
        exec.steps.push_back({
            "integrate_assemble", PipelinePhase::INTEGRATE, RoomId::ROOM_5_AIZQUAD,
            "Assemble final production-ready code",
            "ASSEMBLE_FINAL", {"sort_organize"}, PhaseStatus::PENDING, {}, {}, "", "", false
        });
        
        // VERIFY Phase
        exec.steps.push_back({
            "verify_crossbolt", PipelinePhase::VERIFY, RoomId::ROOM_2_EVOFUSE,
            "Verify CrossBolt dual-witness integrity",
            "VERIFY_CROSSBOLT", {"integrate_assemble"}, PhaseStatus::PENDING, {}, {}, "", "", false
        });
        
        exec.steps.push_back({
            "verify_reflex", PipelinePhase::VERIFY, RoomId::ROOM_1_LOGIC_LOCK,
            "Verify Reflex halt mechanism",
            "VERIFY_REFLEX", {"verify_crossbolt"}, PhaseStatus::PENDING, {}, {}, "", "", false
        });
        
        exec.steps.push_back({
            "verify_triage", PipelinePhase::VERIFY, RoomId::ROOM_3_PASSPATROL,
            "Verify Triage S0/S3/S5 witness paths",
            "VERIFY_TRIAGE", {"verify_reflex"}, PhaseStatus::PENDING, {}, {}, "", "", false
        });
        
        exec.steps.push_back({
            "verify_memory", PipelinePhase::VERIFY, RoomId::ROOM_0_SOVEREIGN_FUEL,
            "Verify Memory Depot provenance",
            "VERIFY_MEMORY", {"verify_triage"}, PhaseStatus::PENDING, {}, {}, "", "", false
        });
        
        // Generate step IDs
        for (size_t i = 0; i < exec.steps.size(); ++i) {
            if (exec.steps[i].step_id.empty()) {
                exec.steps[i].step_id = "step_" + std::to_string(i);
            }
        }
    }
    
    std::string simulate_step_execution(const ExecutionStep& step) {
        std::ostringstream oss;
        oss << "Executing: " << step.description << "\n";
        oss << "Command: " << step.command << "\n";
        oss << "Room: " << room_to_string(step.room) << "\n";
        oss << "Phase: " << phase_to_string(step.phase) << "\n";
        oss << "Status: COMPLETED\n";
        return oss.str();
    }
    
    void check_phase_completion(PipelineExecution& exec) {
        bool all_complete = true;
        for (const auto& step : exec.steps) {
            if (step.phase == exec.current_phase && step.status != PhaseStatus::COMPLETED) {
                all_complete = false;
                break;
            }
        }
        
        if (all_complete) {
            // Auto-advance if possible
            PipelinePhase next = get_next_phase(exec.current_phase);
            if (next != PipelinePhase::IDLE) {
                exec.current_phase = next;
                if (next == PipelinePhase::COMPLETE) {
                    exec.overall_status = PhaseStatus::COMPLETED;
                    exec.completed_at = std::chrono::system_clock::now();
                }
                audit_log_[exec.execution_id].push_back(
                    format_timestamp() + " [PHASE_AUTO_ADVANCED] " + phase_to_string(next)
                );
            }
        }
    }
    
    PipelinePhase get_next_phase(PipelinePhase current) {
        switch (current) {
            case PipelinePhase::FORGE: return PipelinePhase::LOCK;
            case PipelinePhase::LOCK: return PipelinePhase::SPLIT;
            case PipelinePhase::SPLIT: return PipelinePhase::SORT;
            case PipelinePhase::SORT: return PipelinePhase::INTEGRATE;
            case PipelinePhase::INTEGRATE: return PipelinePhase::VERIFY;
            case PipelinePhase::VERIFY: return PipelinePhase::COMPLETE;
            default: return PipelinePhase::IDLE;
        }
    }
    
    bool is_valid_phase_transition(PipelinePhase from, PipelinePhase to) {
        if (to == PipelinePhase::FAILED) return true;
        if (from == PipelinePhase::IDLE && to == PipelinePhase::FORGE) return true;
        PipelinePhase expected = get_next_phase(from);
        return to == expected || to == PipelinePhase::COMPLETE;
    }
    
    bool is_role_authorized(const std::string& role, const ExecutionStep& step) {
        // Room 2 (Judge) can approve LOCK phase
        if (step.phase == PipelinePhase::LOCK && role == "room2_judge") return true;
        // Operator can approve FORGE/SPLIT/SORT/INTEGRATE
        if (role == "operator" && step.phase != PipelinePhase::LOCK) return true;
        // UNDISPUTED can approve anything
        if (role == "undisputed") return true;
        return false;
    }
    
    std::string format_timestamp() const {
        auto now = std::chrono::system_clock::now();
        auto time_t = std::chrono::system_clock::to_time_t(now);
        auto ms = std::chrono::duration_cast<std::chrono::milliseconds>(
            now.time_since_epoch()
        ).count() % 1000;
        
        std::ostringstream oss;
        oss << std::put_time(std::localtime(&time_t), "%Y-%m-%d %H:%M:%S");
        oss << '.' << std::setfill('0') << std::setw(3) << ms;
        return oss.str();
    }
    
    std::string phase_to_string(PipelinePhase phase) const {
        switch (phase) {
            case PipelinePhase::IDLE: return "IDLE";
            case PipelinePhase::FORGE: return "FORGE";
            case PipelinePhase::LOCK: return "LOCK";
            case PipelinePhase::SPLIT: return "SPLIT";
            case PipelinePhase::SORT: return "SORT";
            case PipelinePhase::INTEGRATE: return "INTEGRATE";
            case PipelinePhase::VERIFY: return "VERIFY";
            case PipelinePhase::COMPLETE: return "COMPLETE";
            case PipelinePhase::FAILED: return "FAILED";
            default: return "UNKNOWN";
        }
    }
    
    std::string status_to_string(PhaseStatus status) const {
        switch (status) {
            case PhaseStatus::PENDING: return "PENDING";
            case PhaseStatus::RUNNING: return "RUNNING";
            case PhaseStatus::AWAITING_APPROVAL: return "AWAITING_APPROVAL";
            case PhaseStatus::COMPLETED: return "COMPLETED";
            case PhaseStatus::FAILED: return "FAILED";
            case PhaseStatus::SKIPPED: return "SKIPPED";
            default: return "UNKNOWN";
        }
    }
    
    std::string room_to_string(RoomId room) const {
        switch (room) {
            case RoomId::ROOM_0_SOVEREIGN_FUEL: return "ROOM_0_SOVEREIGN_FUEL";
            case RoomId::ROOM_1_LOGIC_LOCK: return "ROOM_1_LOGIC_LOCK";
            case RoomId::ROOM_2_EVOFUSE: return "ROOM_2_EVOFUSE";
            case RoomId::ROOM_3_PASSPATROL: return "ROOM_3_PASSPATROL";
            case RoomId::ROOM_4_FLOW_CONTROL: return "ROOM_4_FLOW_CONTROL";
            case RoomId::ROOM_5_AIZQUAD: return "ROOM_5_AIZQUAD";
            default: return "UNKNOWN_ROOM";
        }
    }
    
    // ═══════════════════════════════════════════════════════════════════════════════════════════════════════════════
    // Data Members
    // ═══════════════════════════════════════════════════════════════════════════════════════════════════════════════
    
    std::map<std::string, PipelineExecution> executions_;
    std::map<std::string, std::vector<ValidationResult>> validations_;
    std::map<std::string, std::vector<std::string>> audit_log_;
    std::map<std::string, ApprovalRequest> approvals_;
    mutable std::mutex executions_mutex_;
    std::shared_ptr<peu::PEUAdapter> peu_adapter_;
};

// ═════════════════════════════════════════════════════════════════════════════════════
// Factory
// ═════════════════════════════════════════════════════════════════════════════════════

std::unique_ptr<ExecutionConsole> create_execution_console(std::shared_ptr<peu::PEUAdapter> peu_adapter) {
    return std::make_unique<ExecutionConsoleImpl>(std::move(peu_adapter));
}

} // namespace execution_console