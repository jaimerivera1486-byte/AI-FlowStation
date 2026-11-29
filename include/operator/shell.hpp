#pragma once

#ifndef OPERATOR_SHELL_HPP
#define OPERATOR_SHELL_HPP

#include <cstdint>
#include <string>
#include <vector>
#include <memory>
#include <functional>
#include <atomic>
#include <mutex>
#include <chrono>
#include <expected>

// Forward declaration for PEU adapter
namespace peu { class PEUAdapter; }

namespace operator_shell {

// ============================================================================
// MF Operator Shell — Real PTY Terminal Interface
// Genuine interactive PTY terminal with authenticated Unix-socket IPC
// Multiple sessions, session ownership, terminal resizing, ANSI output
// Reconnect, cursor catch-up, bounded scrollback
// Operator-controlled commands — AI must never silently execute commands
// ============================================================================

// -- Session Types --
enum class SessionType : uint8_t {
    PTY_TERMINAL = 0,     // Full PTY terminal
    SERIAL_CONSOLE = 1,   // Serial console
    WEBSOCKET_TERM = 2,   // WebSocket terminal (browser)
};

// -- Session Status --
enum class SessionStatus : uint8_t {
    CREATED = 0,
    ACTIVE = 1,
    DETACHED = 2,
    RECONNECTING = 3,
    TERMINATED = 4,
    ERROR = 5,
};

// -- Terminal Size --
struct TerminalSize {
    uint16_t cols = 80;
    uint16_t rows = 24;
    uint16_t pixel_width = 0;
    uint16_t pixel_height = 0;
};

// -- Session Info --
struct SessionInfo {
    std::string session_id;
    std::string owner_id;
    SessionType type;
    SessionStatus status;
    TerminalSize size;
    std::chrono::system_clock::time_point created_at;
    std::chrono::system_clock::time_point last_activity;
    std::string working_directory;
    std::string command;           // Shell command (e.g., "/bin/bash")
    std::vector<std::string> env;  // Environment variables
    uint64_t scrollback_lines = 10000;
};

// -- PTY Process --
struct PtyProcess {
    int pty_fd = -1;               // PTY master file descriptor
    pid_t child_pid = -1;          // Child process PID
    std::string tty_name;          // PTY slave name (e.g., /dev/pts/3)
    bool running = false;
};

// -- Output Buffer --
struct OutputBuffer {
    std::vector<std::string> lines;
    size_t max_lines = 10000;
    mutable std::mutex mutex;
    
    void add_line(const std::string& line) {
        std::lock_guard<std::mutex> lock(mutex);
        lines.push_back(line);
        if (lines.size() > max_lines) {
            lines.erase(lines.begin(), lines.begin() + (lines.size() - max_lines));
        }
    }
    
    std::vector<std::string> get_lines(size_t start, size_t count) const {
        std::lock_guard<std::mutex> lock(mutex);
        if (start >= lines.size()) return {};
        size_t end = std::min(start + count, lines.size());
        return std::vector<std::string>(lines.begin() + start, lines.begin() + end);
    }
    
    size_t size() const {
        std::lock_guard<std::mutex> lock(mutex);
        return lines.size();
    }
};

// -- Session Interface --
class Session {
public:
    virtual ~Session() = default;
    
    // Session lifecycle
    virtual bool start() = 0;
    virtual void stop() = 0;
    virtual bool is_running() const = 0;
    
    // Terminal I/O
    virtual bool write_input(const std::string& data) = 0;
    virtual std::string read_output(size_t max_bytes = 4096) = 0;
    virtual bool resize(const TerminalSize& size) = 0;
    
    // Session info
    virtual const SessionInfo& get_info() const = 0;
    virtual SessionInfo& get_mutable_info() = 0;
    
    // Scrollback
    virtual std::vector<std::string> get_scrollback(size_t start_line, size_t count) const = 0;
    virtual void clear_scrollback() = 0;
    
    // Reconnection
    virtual bool reconnect() = 0;
    virtual bool catch_up_cursor() = 0;
    
    // Ownership
    virtual bool claim_ownership(const std::string& operator_id) = 0;
    virtual bool release_ownership() = 0;
    virtual bool is_owned_by(const std::string& operator_id) const = 0;
};

// -- Shell Manager --
class ShellManager {
public:
    virtual ~ShellManager() = default;
    
    // Session management
    virtual std::expected<std::string, std::string> create_session(
        const std::string& operator_id,
        const SessionInfo& config
    ) = 0;
    
    virtual void destroy_session(const std::string& session_id) = 0;
    virtual Session* get_session(const std::string& session_id) = 0;
    virtual const Session* get_session(const std::string& session_id) const = 0;
    virtual std::vector<SessionInfo> list_sessions(const std::string& operator_id = "") const = 0;
    
    // Global limits
    virtual void set_max_sessions(size_t max) = 0;
    virtual void set_default_scrollback(size_t lines) = 0;
    
    // IPC socket
    virtual std::expected<void, std::string> start_ipc_server(const std::string& socket_path) = 0;
    virtual void stop_ipc_server() = 0;
    virtual bool is_ipc_running() const = 0;
};

// -- Factory --
std::unique_ptr<ShellManager> create_shell_manager(std::shared_ptr<peu::PEUAdapter> peu_adapter = nullptr);

} // namespace operator_shell

#endif // OPERATOR_SHELL_HPP