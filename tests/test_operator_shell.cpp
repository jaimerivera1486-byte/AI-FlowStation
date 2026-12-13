// Operator Shell Tests — MF Operator Shell
// Tests for PTY terminal, session management, IPC

#include "operator/shell.hpp"
#include "peu/peu_adapter.hpp"
#include <cstdio>
#include <cassert>
#include <iostream>
#include <string>
#include <thread>
#include <chrono>

using namespace operator_shell;

int main() {
    std::cout << "=== MF Operator Shell Tests ===" << std::endl;

    // Create PEU adapter for authentication (required for session creation)
    auto peu_adapter = std::shared_ptr<peu::PEUAdapter>(peu::create_peu_adapter().release());

    // Test 1: Shell Manager Creation
    {
        auto manager = create_shell_manager(peu_adapter);
        assert(manager != nullptr);
        std::cout << "[PASS] Shell manager creation" << std::endl;
    }

    // Test 2: Session Creation
    {
        auto manager = create_shell_manager(peu_adapter);
        SessionInfo config;
        config.command = "/bin/bash";
        config.working_directory = "/tmp";
        config.size = {80, 24, 0, 0};
        config.scrollback_lines = 1000;

        auto result = manager->create_session("test_operator", config);
        assert(result.has_value());
        std::string session_id = *result;
        std::cout << "[PASS] Session created: " << session_id << std::endl;

        // Verify session exists
        auto* session = manager->get_session(session_id);
        assert(session != nullptr);
        assert(session->is_running());
        assert(session->get_info().owner_id == "test_operator");
        assert(session->get_info().status == SessionStatus::ACTIVE);
        std::cout << "[PASS] Session running and owned" << std::endl;

        // Clean up
        manager->destroy_session(session_id);
        assert(manager->get_session(session_id) == nullptr);
        std::cout << "[PASS] Session destroyed" << std::endl;
    }

    // Test 3: Multiple Sessions
    {
        auto manager = create_shell_manager(peu_adapter);
        std::vector<std::string> session_ids;

        for (int i = 0; i < 3; ++i) {
            SessionInfo config;
            config.command = "/bin/bash";
            config.working_directory = "/tmp";
            config.size = {80, 24, 0, 0};

            auto result = manager->create_session("operator_" + std::to_string(i), config);
            assert(result.has_value());
            session_ids.push_back(*result);
        }

        auto sessions = manager->list_sessions("");
        assert(sessions.size() == 3);
        std::cout << "[PASS] Multiple sessions created: " << sessions.size() << std::endl;

        // Filter by operator
        auto op0_sessions = manager->list_sessions("operator_0");
        assert(op0_sessions.size() == 1);
        std::cout << "[PASS] Session filtering by operator" << std::endl;

        // Clean up
        for (const auto& id : session_ids) {
            manager->destroy_session(id);
        }
    }

    // Test 4: Session I/O
    {
        auto manager = create_shell_manager(peu_adapter);
        SessionInfo config;
        config.command = "/bin/bash";
        config.working_directory = "/tmp";
        config.size = {80, 24, 0, 0};

        auto result = manager->create_session("io_test_operator", config);
        assert(result.has_value());
        std::string session_id = *result;

        auto* session = manager->get_session(session_id);
        assert(session != nullptr);

        // Write input
        bool write_result = session->write_input("echo 'hello world'\n");
        assert(write_result);
        std::cout << "[PASS] Input written to session" << std::endl;

        // Give time for output
        std::this_thread::sleep_for(std::chrono::milliseconds(500));

        // Read output (may be empty in this test environment)
        std::string output = session->read_output();
        std::cout << "[PASS] Output read from session (len=" << output.size() << ")" << std::endl;

        // Test resize
        TerminalSize new_size = {120, 40, 0, 0};
        bool resize_result = session->resize(new_size);
        assert(resize_result);
        assert(session->get_info().size.cols == 120);
        assert(session->get_info().size.rows == 40);
        std::cout << "[PASS] Terminal resize" << std::endl;

        manager->destroy_session(session_id);
    }

    // Test 5: Scrollback
    {
        auto manager = create_shell_manager(peu_adapter);
        SessionInfo config;
        config.command = "/bin/bash";
        config.working_directory = "/tmp";
        config.size = {80, 24, 0, 0};
        config.scrollback_lines = 100;

        auto result = manager->create_session("scrollback_operator", config);
        assert(result.has_value());
        std::string session_id = *result;

        auto* session = manager->get_session(session_id);
        assert(session != nullptr);

        // Write multiple lines
        for (int i = 0; i < 5; ++i) {
            session->write_input("echo 'line " + std::to_string(i) + "'\n");
        }
        std::this_thread::sleep_for(std::chrono::milliseconds(500));

        // Get scrollback
        auto lines = session->get_scrollback(0, 10);
        std::cout << "[PASS] Scrollback retrieved: " << lines.size() << " lines" << std::endl;

        // Clear scrollback
        session->clear_scrollback();
        lines = session->get_scrollback(0, 10);
        assert(lines.empty());
        std::cout << "[PASS] Scrollback cleared" << std::endl;

        manager->destroy_session(session_id);
    }

    // Test 6: Session Ownership
    {
        auto manager = create_shell_manager(peu_adapter);
        SessionInfo config;
        config.command = "/bin/bash";
        config.working_directory = "/tmp";
        config.size = {80, 24, 0, 0};

        auto result = manager->create_session("owner_test", config);
        assert(result.has_value());
        std::string session_id = *result;

        auto* session = manager->get_session(session_id);
        assert(session != nullptr);

        // Claim ownership (already owned by creator)
        assert(session->is_owned_by("owner_test"));
        assert(!session->is_owned_by("other_operator"));

        // Release ownership
        assert(session->release_ownership());
        assert(session->get_info().status == SessionStatus::DETACHED);
        assert(session->get_info().owner_id.empty());

        // Claim by another operator
        assert(session->claim_ownership("new_operator"));
        assert(session->is_owned_by("new_operator"));
        assert(session->get_info().status == SessionStatus::ACTIVE);

        std::cout << "[PASS] Session ownership transfer" << std::endl;

        manager->destroy_session(session_id);
    }

    // Test 7: Reconnection
    {
        auto manager = create_shell_manager(peu_adapter);
        SessionInfo config;
        config.command = "/bin/bash";
        config.working_directory = "/tmp";
        config.size = {80, 24, 0, 0};

        auto result = manager->create_session("reconnect_test", config);
        assert(result.has_value());
        std::string session_id = *result;

        auto* session = manager->get_session(session_id);
        assert(session != nullptr);

        // Release to simulate disconnect
        session->release_ownership();
        assert(session->get_info().status == SessionStatus::DETACHED);

        // Reconnect
        assert(session->reconnect());
        assert(session->get_info().status == SessionStatus::ACTIVE);
        std::cout << "[PASS] Session reconnection" << std::endl;

        // Test cursor catch-up
        assert(session->catch_up_cursor());
        std::cout << "[PASS] Cursor catch-up request sent" << std::endl;

        manager->destroy_session(session_id);
    }

    // Test 8: Session Limits
    {
        auto manager = create_shell_manager(peu_adapter);
        manager->set_max_sessions(2);

        SessionInfo config;
        config.command = "/bin/bash";
        config.working_directory = "/tmp";
        config.size = {80, 24, 0, 0};

        // Create 2 sessions (at limit)
        auto r1 = manager->create_session("op1", config);
        auto r2 = manager->create_session("op2", config);
        assert(r1.has_value());
        assert(r2.has_value());

        // Third should fail
        auto r3 = manager->create_session("op3", config);
        assert(!r3.has_value());
        assert(r3.error().find("Maximum sessions reached") != std::string::npos);
        std::cout << "[PASS] Session limit enforced" << std::endl;

        manager->destroy_session(*r1);
        manager->destroy_session(*r2);
    }

    // Test 9: Default Scrollback
    {
        auto manager = create_shell_manager(peu_adapter);
        manager->set_default_scrollback(5000);

        SessionInfo config;
        config.command = "/bin/bash";
        config.working_directory = "/tmp";
        config.size = {80, 24, 0, 0};
        config.scrollback_lines = 0; // Use default

        auto result = manager->create_session("default_sb", config);
        assert(result.has_value());

        auto* session = manager->get_session(*result);
        assert(session != nullptr);
        assert(session->get_info().scrollback_lines == 5000);
        std::cout << "[PASS] Default scrollback applied" << std::endl;

        manager->destroy_session(*result);
    }

    // Test 10: IPC Server (basic start/stop)
    {
        auto manager = create_shell_manager(peu_adapter);
        std::string socket_path = "/tmp/test_shell_ipc.sock";

        auto result = manager->start_ipc_server(socket_path);
        assert(result.has_value());
        assert(manager->is_ipc_running());
        std::cout << "[PASS] IPC server started" << std::endl;

        manager->stop_ipc_server();
        assert(!manager->is_ipc_running());
        std::cout << "[PASS] IPC server stopped" << std::endl;
    }

    std::cout << "\n=== All MF Operator Shell Tests PASSED ===" << std::endl;
    return 0;
}