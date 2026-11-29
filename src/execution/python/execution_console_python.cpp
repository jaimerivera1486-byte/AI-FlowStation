// pybind11 bindings for FlowStation Execution Console
// Provides Python access to the real FORGE→LOCK→SPLIT→SORT→INTEGRATE→VERIFY pipeline

#include <pybind11/pybind11.h>
#include <pybind11/stl.h>
#include <pybind11/chrono.h>
#include <pybind11/functional.h>

#include "execution/console.hpp"
#include "peu/peu_adapter.hpp"

namespace py = pybind11;
using namespace execution_console;

// Helper to convert PipelinePhase to string
static std::string pipeline_phase_to_string(PipelinePhase phase) {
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

// Helper to convert PhaseStatus to string
static std::string phase_status_to_string(PhaseStatus status) {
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

// Helper to convert RoomId to string
static std::string room_id_to_string(RoomId room) {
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

// Helper to convert ApprovalRequest::State to string
static std::string approval_state_to_string(const ApprovalRequest::State& state) {
    switch (state) {
        case ApprovalRequest::State::PENDING: return "PENDING";
        case ApprovalRequest::State::APPROVED: return "APPROVED";
        case ApprovalRequest::State::DENIED: return "DENIED";
        case ApprovalRequest::State::EXPIRED: return "EXPIRED";
        default: return "UNKNOWN";
    }
}

// Helper to convert time_point to milliseconds since epoch
static int64_t time_point_to_ms(const std::chrono::system_clock::time_point& tp) {
    return std::chrono::duration_cast<std::chrono::milliseconds>(
        tp.time_since_epoch()).count();
}

// Helper to convert ExecutionStep to dict
static py::dict execution_step_to_dict(const ExecutionStep& step) {
    py::dict d;
    d["step_id"] = step.step_id;
    d["phase"] = pipeline_phase_to_string(step.phase);
    d["room"] = room_id_to_string(step.room);
    d["description"] = step.description;
    d["command"] = step.command;
    d["prerequisites"] = step.prerequisites;
    d["status"] = phase_status_to_string(step.status);
    d["started_at"] = time_point_to_ms(step.started_at);
    d["completed_at"] = time_point_to_ms(step.completed_at);
    d["output"] = step.output;
    d["error"] = step.error;
    d["requires_operator_approval"] = step.requires_operator_approval;
    d["approved_by"] = step.approved_by;
    d["approved_at"] = time_point_to_ms(step.approved_at);
    return d;
}

// Helper to convert PipelineExecution to dict
static py::dict pipeline_execution_to_dict(const PipelineExecution& exec) {
    py::dict d;
    d["execution_id"] = exec.execution_id;
    d["name"] = exec.name;
    d["description"] = exec.description;
    d["operator_id"] = exec.operator_id;
    d["current_phase"] = pipeline_phase_to_string(exec.current_phase);
    d["overall_status"] = phase_status_to_string(exec.overall_status);
    d["created_at"] = time_point_to_ms(exec.created_at);
    d["started_at"] = time_point_to_ms(exec.started_at);
    d["completed_at"] = time_point_to_ms(exec.completed_at);
    d["metadata"] = exec.metadata;
    
    py::list steps;
    for (const auto& step : exec.steps) {
        steps.append(execution_step_to_dict(step));
    }
    d["steps"] = steps;
    return d;
}

// Helper to convert ValidationResult to dict
static py::dict validation_result_to_dict(const ValidationResult& val) {
    py::dict d;
    d["passed"] = val.passed;
    d["validator_name"] = val.validator_name;
    d["details"] = val.details;
    d["validated_at"] = time_point_to_ms(val.validated_at);
    d["validated_by"] = val.validated_by;
    d["metrics"] = val.metrics;
    return d;
}

// Helper to convert ApprovalRequest to dict
static py::dict approval_request_to_dict(const ApprovalRequest& req) {
    py::dict d;
    d["request_id"] = req.request_id;
    d["execution_id"] = req.execution_id;
    d["step_id"] = req.step_id;
    d["description"] = req.description;
    d["required_role"] = req.required_role;
    d["requested_at"] = time_point_to_ms(req.requested_at);
    d["expires_at"] = time_point_to_ms(req.expires_at);
    d["state"] = approval_state_to_string(req.state);
    d["decided_by"] = req.decided_by;
    d["decided_at"] = time_point_to_ms(req.decided_at);
    d["reason"] = req.reason;
    return d;
}

PYBIND11_MODULE(execution_console_python, m) {
    m.doc() = "FlowStation Execution Console - FORGE→LOCK→SPLIT→SORT→INTEGRATE→VERIFY pipeline";

    // PipelinePhase enum
    py::enum_<PipelinePhase>(m, "PipelinePhase")
        .value("IDLE", PipelinePhase::IDLE)
        .value("FORGE", PipelinePhase::FORGE)
        .value("LOCK", PipelinePhase::LOCK)
        .value("SPLIT", PipelinePhase::SPLIT)
        .value("SORT", PipelinePhase::SORT)
        .value("INTEGRATE", PipelinePhase::INTEGRATE)
        .value("VERIFY", PipelinePhase::VERIFY)
        .value("COMPLETE", PipelinePhase::COMPLETE)
        .value("FAILED", PipelinePhase::FAILED)
        .export_values();

    // PhaseStatus enum
    py::enum_<PhaseStatus>(m, "PhaseStatus")
        .value("PENDING", PhaseStatus::PENDING)
        .value("RUNNING", PhaseStatus::RUNNING)
        .value("AWAITING_APPROVAL", PhaseStatus::AWAITING_APPROVAL)
        .value("COMPLETED", PhaseStatus::COMPLETED)
        .value("FAILED", PhaseStatus::FAILED)
        .value("SKIPPED", PhaseStatus::SKIPPED)
        .export_values();

    // RoomId enum
    py::enum_<RoomId>(m, "RoomId")
        .value("ROOM_0_SOVEREIGN_FUEL", RoomId::ROOM_0_SOVEREIGN_FUEL)
        .value("ROOM_1_LOGIC_LOCK", RoomId::ROOM_1_LOGIC_LOCK)
        .value("ROOM_2_EVOFUSE", RoomId::ROOM_2_EVOFUSE)
        .value("ROOM_3_PASSPATROL", RoomId::ROOM_3_PASSPATROL)
        .value("ROOM_4_FLOW_CONTROL", RoomId::ROOM_4_FLOW_CONTROL)
        .value("ROOM_5_AIZQUAD", RoomId::ROOM_5_AIZQUAD)
        .export_values();

    // ApprovalRequest::State enum
    py::enum_<ApprovalRequest::State>(m, "ApprovalState")
        .value("PENDING", ApprovalRequest::State::PENDING)
        .value("APPROVED", ApprovalRequest::State::APPROVED)
        .value("DENIED", ApprovalRequest::State::DENIED)
        .value("EXPIRED", ApprovalRequest::State::EXPIRED)
        .export_values();

    // ExecutionStep
    py::class_<ExecutionStep>(m, "ExecutionStep")
        .def(py::init<>())
        .def_readwrite("step_id", &ExecutionStep::step_id)
        .def_readwrite("phase", &ExecutionStep::phase)
        .def_readwrite("room", &ExecutionStep::room)
        .def_readwrite("description", &ExecutionStep::description)
        .def_readwrite("command", &ExecutionStep::command)
        .def_readwrite("prerequisites", &ExecutionStep::prerequisites)
        .def_readwrite("status", &ExecutionStep::status)
        .def_readwrite("started_at", &ExecutionStep::started_at)
        .def_readwrite("completed_at", &ExecutionStep::completed_at)
        .def_readwrite("output", &ExecutionStep::output)
        .def_readwrite("error", &ExecutionStep::error)
        .def_readwrite("requires_operator_approval", &ExecutionStep::requires_operator_approval)
        .def_readwrite("approved_by", &ExecutionStep::approved_by)
        .def_readwrite("approved_at", &ExecutionStep::approved_at);

    // PipelineExecution
    py::class_<PipelineExecution>(m, "PipelineExecution")
        .def(py::init<>())
        .def_readwrite("execution_id", &PipelineExecution::execution_id)
        .def_readwrite("name", &PipelineExecution::name)
        .def_readwrite("description", &PipelineExecution::description)
        .def_readwrite("operator_id", &PipelineExecution::operator_id)
        .def_readwrite("current_phase", &PipelineExecution::current_phase)
        .def_readwrite("overall_status", &PipelineExecution::overall_status)
        .def_readwrite("created_at", &PipelineExecution::created_at)
        .def_readwrite("started_at", &PipelineExecution::started_at)
        .def_readwrite("completed_at", &PipelineExecution::completed_at)
        .def_readwrite("steps", &PipelineExecution::steps)
        .def_readwrite("metadata", &PipelineExecution::metadata);

    // ValidationResult
    py::class_<ValidationResult>(m, "ValidationResult")
        .def(py::init<>())
        .def_readwrite("passed", &ValidationResult::passed)
        .def_readwrite("validator_name", &ValidationResult::validator_name)
        .def_readwrite("details", &ValidationResult::details)
        .def_readwrite("validated_at", &ValidationResult::validated_at)
        .def_readwrite("validated_by", &ValidationResult::validated_by)
        .def_readwrite("metrics", &ValidationResult::metrics);

    // ApprovalRequest
    py::class_<ApprovalRequest>(m, "ApprovalRequest")
        .def(py::init<>())
        .def_readwrite("request_id", &ApprovalRequest::request_id)
        .def_readwrite("execution_id", &ApprovalRequest::execution_id)
        .def_readwrite("step_id", &ApprovalRequest::step_id)
        .def_readwrite("description", &ApprovalRequest::description)
        .def_readwrite("required_role", &ApprovalRequest::required_role)
        .def_readwrite("requested_at", &ApprovalRequest::requested_at)
        .def_readwrite("expires_at", &ApprovalRequest::expires_at)
        .def_readwrite("state", &ApprovalRequest::state)
        .def_readwrite("decided_by", &ApprovalRequest::decided_by)
        .def_readwrite("decided_at", &ApprovalRequest::decided_at)
        .def_readwrite("reason", &ApprovalRequest::reason);

    // ExecutionConsole
    py::class_<ExecutionConsole>(m, "ExecutionConsole")
        .def("get_execution", &ExecutionConsole::get_execution, py::arg("execution_id"), py::return_value_policy::reference)
        .def("get_mutable_execution", &ExecutionConsole::get_mutable_execution, py::arg("execution_id"), py::return_value_policy::reference)
        .def("list_executions", &ExecutionConsole::list_executions,
            py::arg("operator_id") = "", py::arg("phase_filter") = PipelinePhase::IDLE)
        .def("execute_step", &ExecutionConsole::execute_step,
            py::arg("execution_id"), py::arg("step_id"))
        .def("approve_step", &ExecutionConsole::approve_step,
            py::arg("execution_id"), py::arg("step_id"), py::arg("approver_id"), py::arg("role"))
        .def("deny_step", &ExecutionConsole::deny_step,
            py::arg("execution_id"), py::arg("step_id"), py::arg("denier_id"), py::arg("reason"))
        .def("advance_phase", &ExecutionConsole::advance_phase,
            py::arg("execution_id"), py::arg("next_phase"))
        .def("retry_step", &ExecutionConsole::retry_step,
            py::arg("execution_id"), py::arg("step_id"))
        .def("run_validation", &ExecutionConsole::run_validation,
            py::arg("execution_id"), py::arg("validator_name"))
        .def("get_validations", &ExecutionConsole::get_validations, py::arg("execution_id"))
        .def("request_approval", &ExecutionConsole::request_approval,
            py::arg("execution_id"), py::arg("step_id"), py::arg("description"),
            py::arg("required_role"), py::arg("timeout") = std::chrono::minutes(30))
        .def("get_pending_approvals", &ExecutionConsole::get_pending_approvals, py::arg("role") = "")
        .def("get_audit_log", &ExecutionConsole::get_audit_log, py::arg("execution_id"))
        .def("get_execution_log", &ExecutionConsole::get_execution_log, py::arg("execution_id"))
        .def("assign_room", &ExecutionConsole::assign_room,
            py::arg("execution_id"), py::arg("room"))
        .def("get_assigned_room", &ExecutionConsole::get_assigned_room, py::arg("execution_id"))
        .def("is_execution_active", &ExecutionConsole::is_execution_active, py::arg("execution_id"))
        .def("get_execution_progress", &ExecutionConsole::get_execution_progress, py::arg("execution_id"));

    // Helper functions to handle std::expected return types
    m.def("create_execution", [](ExecutionConsole& console, const std::string& name, const std::string& description, const std::string& operator_id) {
        auto result = console.create_execution(name, description, operator_id);
        if (result.has_value()) {
            return py::make_tuple(true, *result);
        } else {
            return py::make_tuple(false, result.error());
        }
    }, py::arg("console"), py::arg("name"), py::arg("description"), py::arg("operator_id"),
        "Create an execution. Returns (success, execution_id_or_error).");

    m.def("execute_step", [](ExecutionConsole& console, const std::string& execution_id, const std::string& step_id) {
        auto result = console.execute_step(execution_id, step_id);
        if (result.has_value()) {
            return py::make_tuple(true, "");
        } else {
            return py::make_tuple(false, result.error());
        }
    }, py::arg("console"), py::arg("execution_id"), py::arg("step_id"));

    m.def("advance_phase", [](ExecutionConsole& console, const std::string& execution_id, PipelinePhase next_phase) {
        auto result = console.advance_phase(execution_id, next_phase);
        if (result.has_value()) {
            return py::make_tuple(true, "");
        } else {
            return py::make_tuple(false, result.error());
        }
    }, py::arg("console"), py::arg("execution_id"), py::arg("next_phase"));

    m.def("run_validation", [](ExecutionConsole& console, const std::string& execution_id, const std::string& validator_name) {
        auto result = console.run_validation(execution_id, validator_name);
        if (result.has_value()) {
            return py::make_tuple(true, *result);
        } else {
            return py::make_tuple(false, result.error());
        }
    }, py::arg("console"), py::arg("execution_id"), py::arg("validator_name"));

    m.def("request_approval", [](ExecutionConsole& console, const std::string& execution_id, const std::string& step_id, const std::string& description, const std::string& required_role, std::chrono::minutes timeout) {
        auto result = console.request_approval(execution_id, step_id, description, required_role, timeout);
        if (result.has_value()) {
            return py::make_tuple(true, *result);
        } else {
            return py::make_tuple(false, result.error());
        }
    }, py::arg("console"), py::arg("execution_id"), py::arg("step_id"), py::arg("description"), py::arg("required_role"), py::arg("timeout") = std::chrono::minutes(30));

    m.def("approve_step", [](ExecutionConsole& console, const std::string& execution_id, const std::string& step_id, const std::string& approver_id, const std::string& role) {
        auto result = console.approve_step(execution_id, step_id, approver_id, role);
        if (result.has_value()) {
            return py::make_tuple(true, "");
        } else {
            return py::make_tuple(false, result.error());
        }
    }, py::arg("console"), py::arg("execution_id"), py::arg("step_id"), py::arg("approver_id"), py::arg("role"));

    m.def("deny_step", [](ExecutionConsole& console, const std::string& execution_id, const std::string& step_id, const std::string& denier_id, const std::string& reason) {
        auto result = console.deny_step(execution_id, step_id, denier_id, reason);
        if (result.has_value()) {
            return py::make_tuple(true, "");
        } else {
            return py::make_tuple(false, result.error());
        }
    }, py::arg("console"), py::arg("execution_id"), py::arg("step_id"), py::arg("denier_id"), py::arg("reason"));

    m.def("retry_step", [](ExecutionConsole& console, const std::string& execution_id, const std::string& step_id) {
        auto result = console.retry_step(execution_id, step_id);
        if (result.has_value()) {
            return py::make_tuple(true, "");
        } else {
            return py::make_tuple(false, result.error());
        }
    }, py::arg("console"), py::arg("execution_id"), py::arg("step_id"));

    m.def("cancel_execution", [](ExecutionConsole& console, const std::string& execution_id) {
        console.cancel_execution(execution_id);
    }, py::arg("console"), py::arg("execution_id"));

    m.def("get_execution", [](ExecutionConsole& console, const std::string& execution_id) -> PipelineExecution* {
        return console.get_mutable_execution(execution_id);
    }, py::arg("console"), py::arg("execution_id"), py::return_value_policy::reference);

    m.def("list_executions", [](ExecutionConsole& console, const std::string& operator_id = "", PipelinePhase phase_filter = PipelinePhase::IDLE) {
        return console.list_executions(operator_id, phase_filter);
    }, py::arg("console"), py::arg("operator_id") = "", py::arg("phase_filter") = PipelinePhase::IDLE);

    m.def("get_audit_log", [](ExecutionConsole& console, const std::string& execution_id) {
        return console.get_audit_log(execution_id);
    }, py::arg("console"), py::arg("execution_id"));

    m.def("get_execution_log", [](ExecutionConsole& console, const std::string& execution_id) {
        return console.get_execution_log(execution_id);
    }, py::arg("console"), py::arg("execution_id"));

    m.def("assign_room", [](ExecutionConsole& console, const std::string& execution_id, RoomId room) {
        auto result = console.assign_room(execution_id, room);
        if (result.has_value()) {
            return py::make_tuple(true, "");
        } else {
            return py::make_tuple(false, result.error());
        }
    }, py::arg("console"), py::arg("execution_id"), py::arg("room"));

    m.def("get_assigned_room", [](ExecutionConsole& console, const std::string& execution_id) {
        return console.get_assigned_room(execution_id);
    }, py::arg("console"), py::arg("execution_id"));

    m.def("is_execution_active", [](ExecutionConsole& console, const std::string& execution_id) {
        return console.is_execution_active(execution_id);
    }, py::arg("console"), py::arg("execution_id"));

    m.def("get_execution_progress", [](ExecutionConsole& console, const std::string& execution_id) {
        return console.get_execution_progress(execution_id);
    }, py::arg("console"), py::arg("execution_id"));

    // Factory function
    m.def("create_execution_console", [](py::object peu_adapter_obj) {
        std::shared_ptr<peu::PEUAdapter> adapter;
        if (!peu_adapter_obj.is_none()) {
            adapter = peu_adapter_obj.cast<std::shared_ptr<peu::PEUAdapter>>();
        }
        return create_execution_console(adapter);
    }, py::arg("peu_adapter") = py::none(),
        "Create an ExecutionConsole instance. PEU adapter is optional for testing.");

    // --- Helper wrapper functions for std::expected return types ---
    
    m.def("create_execution", [](ExecutionConsole& console, const std::string& name, const std::string& description, const std::string& operator_id) {
        auto result = console.create_execution(name, description, operator_id);
        if (result.has_value()) {
            return py::make_tuple(true, *result);
        } else {
            return py::make_tuple(false, result.error());
        }
    }, py::arg("console"), py::arg("name"), py::arg("description"), py::arg("operator_id"),
        "Create an execution. Returns (success, execution_id_or_error).");

    m.def("execute_step", [](ExecutionConsole& console, const std::string& execution_id, const std::string& step_id) {
        auto result = console.execute_step(execution_id, step_id);
        if (result.has_value()) {
            return py::make_tuple(true, "");
        } else {
            return py::make_tuple(false, result.error());
        }
    }, py::arg("console"), py::arg("execution_id"), py::arg("step_id"),
        "Execute a step. Returns (success, error_message).");

    m.def("approve_step", [](ExecutionConsole& console, const std::string& execution_id, const std::string& step_id, const std::string& approver_id, const std::string& role) {
        auto result = console.approve_step(execution_id, step_id, approver_id, role);
        if (result.has_value()) {
            return py::make_tuple(true, "");
        } else {
            return py::make_tuple(false, result.error());
        }
    }, py::arg("console"), py::arg("execution_id"), py::arg("step_id"), py::arg("approver_id"), py::arg("role"),
        "Approve a step. Returns (success, error_message).");

    m.def("deny_step", [](ExecutionConsole& console, const std::string& execution_id, const std::string& step_id, const std::string& denier_id, const std::string& reason) {
        auto result = console.deny_step(execution_id, step_id, denier_id, reason);
        if (result.has_value()) {
            return py::make_tuple(true, "");
        } else {
            return py::make_tuple(false, result.error());
        }
    }, py::arg("console"), py::arg("execution_id"), py::arg("step_id"), py::arg("denier_id"), py::arg("reason"),
        "Deny a step. Returns (success, error_message).");

    m.def("advance_phase", [](ExecutionConsole& console, const std::string& execution_id, PipelinePhase next_phase) {
        auto result = console.advance_phase(execution_id, next_phase);
        if (result.has_value()) {
            return py::make_tuple(true, "");
        } else {
            return py::make_tuple(false, result.error());
        }
    }, py::arg("console"), py::arg("execution_id"), py::arg("next_phase"),
        "Advance phase. Returns (success, error_message).");

    m.def("retry_step", [](ExecutionConsole& console, const std::string& execution_id, const std::string& step_id) {
        auto result = console.retry_step(execution_id, step_id);
        if (result.has_value()) {
            return py::make_tuple(true, "");
        } else {
            return py::make_tuple(false, result.error());
        }
    }, py::arg("console"), py::arg("execution_id"), py::arg("step_id"),
        "Retry a failed step. Returns (success, error_message).");

    m.def("run_validation", [](ExecutionConsole& console, const std::string& execution_id, const std::string& validator_name) {
        auto result = console.run_validation(execution_id, validator_name);
        if (result.has_value()) {
            return py::make_tuple(true, *result);
        } else {
            return py::make_tuple(false, result.error());
        }
    }, py::arg("console"), py::arg("execution_id"), py::arg("validator_name"),
        "Run validation. Returns (success, ValidationResult_or_error).");

    m.def("request_approval", [](ExecutionConsole& console, const std::string& execution_id, const std::string& step_id, const std::string& description, const std::string& required_role, std::chrono::minutes timeout) {
        auto result = console.request_approval(execution_id, step_id, description, required_role, timeout);
        if (result.has_value()) {
            return py::make_tuple(true, *result);
        } else {
            return py::make_tuple(false, result.error());
        }
    }, py::arg("console"), py::arg("execution_id"), py::arg("step_id"), py::arg("description"), py::arg("required_role"), py::arg("timeout") = std::chrono::minutes(30),
        "Request approval. Returns (success, request_id_or_error).");

    m.def("assign_room", [](ExecutionConsole& console, const std::string& execution_id, RoomId room) {
        auto result = console.assign_room(execution_id, room);
        if (result.has_value()) {
            return py::make_tuple(true, "");
        } else {
            return py::make_tuple(false, result.error());
        }
    }, py::arg("console"), py::arg("execution_id"), py::arg("room"),
        "Assign room. Returns (success, error_message).");

    // Utility functions
    m.def("pipeline_phase_to_string", &pipeline_phase_to_string);
    m.def("phase_status_to_string", &phase_status_to_string);
    m.def("room_id_to_string", &room_id_to_string);
    m.def("approval_state_to_string", &approval_state_to_string);
    m.def("execution_step_to_dict", &execution_step_to_dict);
    m.def("pipeline_execution_to_dict", &pipeline_execution_to_dict);
    m.def("validation_result_to_dict", &validation_result_to_dict);
    m.def("approval_request_to_dict", &approval_request_to_dict);
}