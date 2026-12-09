#pragma once

#include <string>
#include <functional>
#include <thread>
#include <atomic>
#include <cstdint>
#include <array>
#include <mutex>

// ════════════════════════════════════════════════════════
// UNIX RELAY — Inter-room communication bus
//
// All rooms connect to this relay for:
//   - Warrant broadcasts
//   - Green light broadcasts
//   - Alarm broadcasts (all rooms simultaneously)
//   - Point-to-point messages
//
// POSIX Unix domain sockets for instant delivery
//
// ORDER 05 — AUTHENTICATED IPC:
//   Every wire message carries an HMAC-SHA256 signature.
//   Messages without valid signatures are dropped (fail-closed).
//   KEK is derived from master secret via HKDF-SHA256 (mesh_kek.hpp).
// ════════════════════════════════════════════════════════

namespace mesh {

enum class RelayMsgType : uint8_t {
    WARRANT      = 1,
    GREEN_LIGHT  = 2,
    ALARM        = 3,     // Broadcast to all rooms
    LAST_STAND   = 4,
    TOKEN_PASS   = 7,
    AUTH_REQUEST = 8,
    CERTIFY_REQ  = 9,
    WAR_MODE     = 5,
    WAR_STOP     = 6,
    CUSTOM       = 255
};

class RelayMsg {
public:
    RelayMsg(
        uint8_t from_room,
        uint8_t to_room,
        RelayMsgType msg_type,
        const std::string& payload
    );

    uint8_t      from_room;
    uint8_t      to_room;       // 255 = broadcast
    RelayMsgType type;

    const std::string& get_payload() const { return payload_; }

private:
    std::string payload_;
};

using RelayCallback = std::function<void(const RelayMsg&)>;

class UnixRelay {
public:
    UnixRelay(
        uint8_t room_id,
        const std::string& sock_dir,
        RelayCallback on_message
    );

    ~UnixRelay();

    bool start();
    void stop();

    // ── ORDER 05 — Key management ──
    // Set the Key Encryption Key (32 bytes) for HMAC authentication.
    // Must be called before start() for authenticated mode.
    void set_kek(const std::array<uint8_t, 32>& kek);

    // Whether authenticated mode is active
    bool auth_enabled() const { return auth_enabled_; }

    // ── Broadcast methods ──
    void warrant(const std::string& payload);
    void green_light(const std::string& payload);
    void alarm(const std::string& payload);
    void war_mode(const std::string& reason);
    void war_stop(const std::string& detail);

    // ── Point-to-point ──
    void send_to(
        uint8_t target_room,
        RelayMsgType type,
        const std::string& payload
    );

    uint8_t room_id() const { return room_id_; }

private:
    uint8_t         room_id_;
    std::string     sock_path_;
    RelayCallback   on_message_;
    std::atomic<bool> running_;
    std::thread     listener_thread_;
    int             listen_fd_;

    // ── ORDER 05 — Authentication state ──
    mutable std::mutex      kek_mutex_;
    std::array<uint8_t, 32> kek_;
    bool                    auth_enabled_ = false;

    // Sign a wire message: appends HMAC-SHA256(kek, header|payload)
    std::string sign_wire_message(
        uint8_t from_room, uint8_t to_room, uint8_t type_val,
        const std::string& payload
    ) const;

    // Verify and strip HMAC from a wire message.
    // Returns false if signature invalid (fail-closed).
    bool verify_wire_message(
        const std::string& wire,
        uint8_t& out_from_room, uint8_t& out_to_room, uint8_t& out_type,
        std::string& out_payload
    ) const;

    void listen_loop();
    void handle_client(int client_fd);
    void broadcast(RelayMsgType type, const std::string& payload);
    void log(const std::string& msg, const std::string& level = "INFO");
};

} // namespace mesh
