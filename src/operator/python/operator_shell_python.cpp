// pybind11 bindings for MF Operator Shell
// Provides Python access to the real PTY terminal implementation

#include <pybind11/pybind11.h>
#include <pybind11/stl.h>
#include <pybind11/chrono.h>
#include <pybind11/functional.h>

#include "operator/shell.hpp"
#include "peu/peu_adapter.hpp"

namespace py = pybind11;
using namespace operator_shell;

// Helper to convert SessionStatus to string
static std::string session_status_to_string(SessionStatus status) {
    switch (status) {
        case SessionStatus::CREATED: return "CREATED";
        case SessionStatus::ACTIVE: return "ACTIVE";
        case SessionStatus::DETACHED: return "DETACHED";
        case SessionStatus::RECONNECTING: return "RECONNECTING";
        case SessionStatus::TERMINATED: return "TERMINATED";
        case SessionStatus::ERROR: return "ERROR";
        default: return "UNKNOWN";
    }
}

// Helper to convert SessionType to string
static std::string session_type_to_string(SessionType type) {
    switch (type) {
        case SessionType::PTY_TERMINAL: return "PTY_TERMINAL";
        case SessionType::SERIAL_CONSOLE: return "SERIAL_CONSOLE";
        case SessionType::WEBSOCKET_TERM: return "WEBSOCKET_TERM";
        default: return "UNKNOWN";
    }
}

// Helper to convert TerminalSize to dict
static py::dict terminal_size_to_dict(const TerminalSize& size) {
    py::dict d;
    d["cols"] = size.cols;
    d["rows"] = size.rows;
    d["pixel_width"] = size.pixel_width;
    d["pixel_height"] = size.pixel_height;
    return d;
}

// Helper to convert SessionInfo to dict
static py::dict session_info_to_dict(const SessionInfo& info) {
    py::dict d;
    d["session_id"] = info.session_id;
    d["owner_id"] = info.owner_id;
    d["type"] = session_type_to_string(info.type);
    d["status"] = session_status_to_string(info.status);
    d["size"] = terminal_size_to_dict(info.size);
    d["created_at"] = std::chrono::duration_cast<std::chrono::milliseconds>(
        info.created_at.time_since_epoch()).count();
    d["last_activity"] = std::chrono::duration_cast<std::chrono::milliseconds>(
        info.last_activity.time_since_epoch()).count();
    d["working_directory"] = info.working_directory;
    d["command"] = info.command;
    d["env"] = info.env;
    d["scrollback_lines"] = info.scrollback_lines;
    return d;
}

// Helper to convert dict to SessionInfo
static SessionInfo dict_to_session_info(const py::dict& dict) {
    SessionInfo info;
    info.session_id = dict.contains("session_id") ? dict["session_id"].cast<std::string>() : "";
    info.owner_id = dict.contains("owner_id") ? dict["owner_id"].cast<std::string>() : "";
    info.type = SessionType::PTY_TERMINAL;
    info.status = SessionStatus::CREATED;
    if (dict.contains("size")) {
        auto size_dict = dict["size"].cast<py::dict>();
        info.size.cols = size_dict.contains("cols") ? size_dict["cols"].cast<uint16_t>() : 80;
        info.size.rows = size_dict.contains("rows") ? size_dict["rows"].cast<uint16_t>() : 24;
        info.size.pixel_width = size_dict.contains("pixel_width") ? size_dict["pixel_width"].cast<uint16_t>() : 0;
        info.size.pixel_height = size_dict.contains("pixel_height") ? size_dict["pixel_height"].cast<uint16_t>() : 0;
    }
    info.working_directory = dict.contains("working_directory") ? dict["working_directory"].cast<std::string>() : "/root";
    info.command = dict.contains("command") ? dict["command"].cast<std::string>() : "/bin/bash";
    if (dict.contains("env")) {
        info.env = dict["env"].cast<std::vector<std::string>>();
    }
    info.scrollback_lines = dict.contains("scrollback_lines") ? dict["scrollback_lines"].cast<uint64_t>() : 10000;
    return info;
}

PYBIND11_MODULE(operator_shell_python, m) {
    m.doc() = "MF Operator Shell - Real PTY terminal with authenticated Unix-socket IPC";

    // SessionType enum
    py::enum_<SessionType>(m, "SessionType")
        .value("PTY_TERMINAL", SessionType::PTY_TERMINAL)
        .value("SERIAL_CONSOLE", SessionType::SERIAL_CONSOLE)
        .value("WEBSOCKET_TERM", SessionType::WEBSOCKET_TERM)
        .export_values();

    // SessionStatus enum
    py::enum_<SessionStatus>(m, "SessionStatus")
        .value("CREATED", SessionStatus::CREATED)
        .value("ACTIVE", SessionStatus::ACTIVE)
        .value("DETACHED", SessionStatus::DETACHED)
        .value("RECONNECTING", SessionStatus::RECONNECTING)
        .value("TERMINATED", SessionStatus::TERMINATED)
        .value("ERROR", SessionStatus::ERROR)
        .export_values();

    // TerminalSize
    py::class_<TerminalSize>(m, "TerminalSize")
        .def(py::init<>())
        .def_readwrite("cols", &TerminalSize::cols)
        .def_readwrite("rows", &TerminalSize::rows)
        .def_readwrite("pixel_width", &TerminalSize::pixel_width)
        .def_readwrite("pixel_height", &TerminalSize::pixel_height)
        .def("__repr__", [](const TerminalSize& s) {
            return "<TerminalSize " + std::to_string(s.cols) + "x" + std::to_string(s.rows) + ">";
        });

    // SessionInfo
    py::class_<SessionInfo>(m, "SessionInfo")
        .def(py::init<>())
        .def_readwrite("session_id", &SessionInfo::session_id)
        .def_readwrite("owner_id", &SessionInfo::owner_id)
        .def_readwrite("type", &SessionInfo::type)
        .def_readwrite("status", &SessionInfo::status)
        .def_readwrite("size", &SessionInfo::size)
        .def_readwrite("created_at", &SessionInfo::created_at)
        .def_readwrite("last_activity", &SessionInfo::last_activity)
        .def_readwrite("working_directory", &SessionInfo::working_directory)
        .def_readwrite("command", &SessionInfo::command)
        .def_readwrite("env", &SessionInfo::env)
        .def_readwrite("scrollback_lines", &SessionInfo::scrollback_lines)
        .def("__repr__", [](const SessionInfo& s) {
            return "<SessionInfo id=" + s.session_id + " owner=" + s.owner_id + " status=" + session_status_to_string(s.status) + ">";
        });

    // Session interface
    py::class_<Session, std::shared_ptr<Session>>(m, "Session")
        .def("start", &Session::start)
        .def("stop", &Session::stop)
        .def("is_running", &Session::is_running)
        .def("write_input", &Session::write_input)
        .def("read_output", &Session::read_output, py::arg("max_bytes") = 4096)
        .def("resize", &Session::resize)
        .def("get_info", &Session::get_info, py::return_value_policy::reference)
        .def("get_mutable_info", &Session::get_mutable_info, py::return_value_policy::reference)
        .def("get_scrollback", &Session::get_scrollback, py::arg("start_line") = 0, py::arg("count") = 100)
        .def("clear_scrollback", &Session::clear_scrollback)
        .def("reconnect", &Session::reconnect)
        .def("catch_up_cursor", &Session::catch_up_cursor)
        .def("claim_ownership", &Session::claim_ownership)
        .def("release_ownership", &Session::release_ownership)
        .def("is_owned_by", &Session::is_owned_by);

    // ShellManager
    py::class_<ShellManager>(m, "ShellManager")
        .def("create_session", &ShellManager::create_session, py::arg("operator_id"), py::arg("config"))
        .def("destroy_session", &ShellManager::destroy_session, py::arg("session_id"))
        .def("get_session", 
            static_cast<Session* (ShellManager::*)(const std::string&)>(&ShellManager::get_session),
            py::arg("session_id"), py::return_value_policy::reference)
        .def("get_session_const", 
            static_cast<const Session* (ShellManager::*)(const std::string&) const>(&ShellManager::get_session),
            py::arg("session_id"), py::return_value_policy::reference)
        .def("list_sessions", &ShellManager::list_sessions, py::arg("operator_id") = "")
        .def("set_max_sessions", &ShellManager::set_max_sessions)
        .def("set_default_scrollback", &ShellManager::set_default_scrollback)
        .def("start_ipc_server", &ShellManager::start_ipc_server, py::arg("socket_path"))
        .def("stop_ipc_server", &ShellManager::stop_ipc_server)
        .def("is_ipc_running", &ShellManager::is_ipc_running);

    // Factory function
    // Factory function with proper std::expected handling
    m.def("create_shell_manager", [](py::object peu_adapter_obj) {
        std::shared_ptr<peu::PEUAdapter> adapter;
        if (!peu_adapter_obj.is_none()) {
            adapter = peu_adapter_obj.cast<std::shared_ptr<peu::PEUAdapter>>();
        }
        return create_shell_manager(adapter);
    }, py::arg("peu_adapter") = py::none(),
        "Create a ShellManager instance. PEU adapter is optional for testing.");

    // Helper functions to handle std::expected return types
    m.def("create_session", [](ShellManager& manager, const std::string& operator_id, const SessionInfo& config) {
        auto result = manager.create_session(operator_id, config);
        if (result.has_value()) {
            return py::make_tuple(true, *result);
        } else {
            return py::make_tuple(false, result.error());
        }
    }, py::arg("manager"), py::arg("operator_id"), py::arg("config"),
        "Create a session. Returns (success, session_id_or_error).");

    m.def("destroy_session", [](ShellManager& manager, const std::string& session_id) {
        manager.destroy_session(session_id);
    }, py::arg("manager"), py::arg("session_id"));

    m.def("get_session", [](ShellManager& manager, const std::string& session_id) -> Session* {
        return manager.get_session(session_id);
    }, py::arg("manager"), py::arg("session_id"), py::return_value_policy::reference);

    m.def("list_sessions", [](ShellManager& manager, const std::string& operator_id = "") {
        return manager.list_sessions(operator_id);
    }, py::arg("manager"), py::arg("operator_id") = "");

    m.def("set_max_sessions", [](ShellManager& manager, size_t max) {
        manager.set_max_sessions(max);
    }, py::arg("manager"), py::arg("max"));

    m.def("set_default_scrollback", [](ShellManager& manager, size_t lines) {
        manager.set_default_scrollback(lines);
    }, py::arg("manager"), py::arg("lines"));

    m.def("start_ipc_server", [](ShellManager& manager, const std::string& socket_path) {
        auto result = manager.start_ipc_server(socket_path);
        if (result.has_value()) {
            return py::make_tuple(true, "");
        } else {
            return py::make_tuple(false, result.error());
        }
    }, py::arg("manager"), py::arg("socket_path"));

    m.def("stop_ipc_server", [](ShellManager& manager) {
        manager.stop_ipc_server();
    }, py::arg("manager"));

    m.def("is_ipc_running", [](ShellManager& manager) {
        return manager.is_ipc_running();
    }, py::arg("manager"));

    // Utility functions
    m.def("session_status_to_string", &session_status_to_string);
    m.def("session_type_to_string", &session_type_to_string);
    m.def("terminal_size_to_dict", &terminal_size_to_dict);
    m.def("session_info_to_dict", &session_info_to_dict);
    m.def("dict_to_session_info", &dict_to_session_info);
}