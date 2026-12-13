#include "unix_relay.hpp"
#include "mesh_kek.hpp"
#include <sys/socket.h>
#include <sys/un.h>
#include <unistd.h>
#include <cstring>
#include <iostream>
#include <sstream>
#include <openssl/hmac.h>
#include <openssl/evp.h>

namespace mesh {

// ── RelayMsg ──────────────────────────────────────────

RelayMsg::RelayMsg(
    uint8_t from_room,
    uint8_t to_room,
    RelayMsgType msg_type,
    const std::string& payload
)
    : from_room(from_room)
    , to_room(to_room)
    , type(msg_type)
    , payload_(payload)
{}

// ── UnixRelay ─────────────────────────────────────────

UnixRelay::UnixRelay(
    uint8_t room_id,
    const std::string& sock_dir,
    RelayCallback on_message
)
    : room_id_(room_id)
    , sock_path_(sock_dir + "/room" + std::to_string(room_id) + ".sock")
    , on_message_(on_message)
    , running_(false)
    , listen_fd_(-1)
{
    log("Relay constructed — " + sock_path_);
}

UnixRelay::~UnixRelay() {
    stop();
}

void UnixRelay::set_kek(const std::array<uint8_t, 32>& kek) {
    std::lock_guard<std::mutex> lock(kek_mutex_);
    kek_ = kek;
    auth_enabled_ = true;
    log("KEK set — authenticated IPC enabled", "INFO");
}

std::string UnixRelay::sign_wire_message(
    uint8_t from_room, uint8_t to_room, uint8_t type_val,
    const std::string& payload
) const {
    std::lock_guard<std::mutex> lock(kek_mutex_);
    if (!auth_enabled_) {
        // Legacy mode — no signature
        std::string wire;
        wire.push_back(static_cast<char>(from_room));
        wire.push_back(static_cast<char>(to_room));
        wire.push_back(static_cast<char>(type_val));
        wire += payload;
        return wire;
    }

    // Build header
    std::string header;
    header.push_back(static_cast<char>(from_room));
    header.push_back(static_cast<char>(to_room));
    header.push_back(static_cast<char>(type_val));

    // Compute HMAC-SHA256(kek, header | payload)
    std::string signed_data = header + payload;
    unsigned int mac_len = 32;
    uint8_t mac[32];
    if (!HMAC(EVP_sha256(),
              kek_.data(), static_cast<int>(kek_.size()),
              reinterpret_cast<const unsigned char*>(signed_data.data()),
              static_cast<int>(signed_data.size()),
              mac, &mac_len)) {
        // HMAC failed — return unsigned (should not happen)
        std::string wire = header + payload;
        return wire;
    }

    // Wire: header | payload | hmac(32)
    std::string wire = header + payload;
    wire.append(reinterpret_cast<const char*>(mac), mac_len);
    return wire;
}

bool UnixRelay::verify_wire_message(
    const std::string& wire,
    uint8_t& out_from_room, uint8_t& out_to_room, uint8_t& out_type,
    std::string& out_payload
) const {
    std::lock_guard<std::mutex> lock(kek_mutex_);
    if (!auth_enabled_) {
        // Legacy mode — parse without signature
        if (wire.size() < 3) return false;
        out_from_room = static_cast<uint8_t>(wire[0]);
        out_to_room = static_cast<uint8_t>(wire[1]);
        out_type = static_cast<uint8_t>(wire[2]);
        out_payload = wire.substr(3);
        return true;
    }

    // Authenticated mode — wire: header(3) | payload | hmac(32)
    if (wire.size() < 3 + 32) return false;  // Need at least header + HMAC

    size_t payload_len = wire.size() - 3 - 32;

    // Extract header
    out_from_room = static_cast<uint8_t>(wire[0]);
    out_to_room = static_cast<uint8_t>(wire[1]);
    out_type = static_cast<uint8_t>(wire[2]);

    // Extract payload and received HMAC
    out_payload = wire.substr(3, payload_len);
    const uint8_t* received_mac = reinterpret_cast<const uint8_t*>(wire.data() + 3 + payload_len);

    // Compute expected HMAC
    std::string signed_data = wire.substr(0, 3 + payload_len);
    unsigned int mac_len = 32;
    uint8_t expected_mac[32];
    if (!HMAC(EVP_sha256(),
              kek_.data(), static_cast<int>(kek_.size()),
              reinterpret_cast<const unsigned char*>(signed_data.data()),
              static_cast<int>(signed_data.size()),
              expected_mac, &mac_len)) {
        return false;
    }

    // Constant-time comparison
    int mismatch = 0;
    for (unsigned int i = 0; i < mac_len; i++) {
        mismatch |= (expected_mac[i] ^ received_mac[i]);
    }
    OPENSSL_cleanse(expected_mac, sizeof(expected_mac));

    return (mismatch == 0);
}

bool UnixRelay::start() {
    ::unlink(sock_path_.c_str());

    listen_fd_ = ::socket(AF_UNIX, SOCK_STREAM, 0);
    if (listen_fd_ < 0) {
        log("Failed to create socket", "ERROR");
        return false;
    }

    struct sockaddr_un addr{};
    addr.sun_family = AF_UNIX;
    std::strncpy(addr.sun_path, sock_path_.c_str(),
                 sizeof(addr.sun_path) - 1);

    if (::bind(listen_fd_, reinterpret_cast<struct sockaddr*>(&addr),
               sizeof(addr)) < 0) {
        log("Failed to bind socket", "ERROR");
        ::close(listen_fd_);
        return false;
    }

    if (::listen(listen_fd_, 10) < 0) {
        log("Failed to listen", "ERROR");
        ::close(listen_fd_);
        return false;
    }

    running_ = true;
    listener_thread_ = std::thread(&UnixRelay::listen_loop, this);

    log("Relay ONLINE — listening on " + sock_path_
        + (auth_enabled_ ? " [AUTHENTICATED]" : " [LEGACY-NOAUTH]"));
    return true;
}

void UnixRelay::stop() {
    if (!running_) return;

    running_ = false;

    if (listen_fd_ >= 0) {
        ::close(listen_fd_);
        listen_fd_ = -1;
    }

    if (listener_thread_.joinable()) {
        listener_thread_.join();
    }

    ::unlink(sock_path_.c_str());
    log("Relay OFFLINE");
}

void UnixRelay::listen_loop() {
    while (running_) {
        int client_fd = ::accept(listen_fd_, nullptr, nullptr);
        if (client_fd < 0) {
            if (running_) log("Accept failed", "WARN");
            continue;
        }
        std::thread(&UnixRelay::handle_client, this, client_fd).detach();
    }
}

void UnixRelay::handle_client(int client_fd) {
    char buffer[8192] = {0};
    ssize_t bytes = ::recv(client_fd, buffer, sizeof(buffer) - 1, 0);
    ::close(client_fd);

    if (bytes <= 0) return;

    std::string wire(buffer, bytes);

    uint8_t from_room, to_room, type_val;
    std::string payload;

    // ORDER 05 — Verify HMAC signature (fail-closed)
    if (!verify_wire_message(wire, from_room, to_room, type_val, payload)) {
        log("DROPPED — invalid HMAC signature from room " + std::to_string(from_room), "WARN");
        return;
    }

    RelayMsgType type = static_cast<RelayMsgType>(type_val);
    RelayMsg msg(from_room, to_room, type, payload);

    if (on_message_) on_message_(msg);
}

// ── Broadcast helpers ─────────────────────────────────

void UnixRelay::warrant(const std::string& payload) {
    log("📜 WARRANT BROADCAST", "WARRANT");
    broadcast(RelayMsgType::WARRANT, payload);
}

void UnixRelay::green_light(const std::string& payload) {
    log("✅ GREEN LIGHT BROADCAST", "GL");
    broadcast(RelayMsgType::GREEN_LIGHT, payload);
}

void UnixRelay::alarm(const std::string& payload) {
    log("🚨 ALARM BROADCAST — ALL ROOMS", "ALARM");
    broadcast(RelayMsgType::ALARM, payload);
}

void UnixRelay::broadcast(RelayMsgType type, const std::string& payload) {
    // Broadcast = send to all rooms (0-4)
    for (uint8_t target = 0; target <= 4; ++target) {
        if (target == room_id_) continue;  // Don't send to self
        send_to(target, type, payload);
    }
}

void UnixRelay::send_to(
    uint8_t target_room,
    RelayMsgType type,
    const std::string& payload
) {
    std::string target_sock = sock_path_.substr(0, sock_path_.rfind("room"))
                            + "room" + std::to_string(target_room) + ".sock";

    int fd = ::socket(AF_UNIX, SOCK_STREAM, 0);
    if (fd < 0) return;

    struct sockaddr_un addr{};
    addr.sun_family = AF_UNIX;
    std::strncpy(addr.sun_path, target_sock.c_str(),
                 sizeof(addr.sun_path) - 1);

    if (::connect(fd, reinterpret_cast<struct sockaddr*>(&addr),
                  sizeof(addr)) < 0) {
        ::close(fd);
        return;
    }

    // ORDER 05 — Sign the wire message
    uint8_t type_val = static_cast<uint8_t>(type);
    std::string msg = sign_wire_message(room_id_, target_room, type_val, payload);

    ::send(fd, msg.c_str(), msg.size(), 0);
    ::close(fd);
}

void UnixRelay::log(const std::string& msg, const std::string& level) {
    std::cout << "[RELAY][R" << (int)room_id_
              << "] [" << level << "] " << msg << "\n";
}

} // namespace mesh

// ── War mode broadcasts ───────────────────────────────────────
void mesh::UnixRelay::war_mode(const std::string& reason) {
    broadcast(RelayMsgType::WAR_MODE, reason);
    log("WAR_MODE broadcast — " + reason, "WAR");
}

void mesh::UnixRelay::war_stop(const std::string& detail) {
    broadcast(RelayMsgType::WAR_STOP, detail);
    log("WAR_STOP broadcast — " + detail, "WAR");
}
