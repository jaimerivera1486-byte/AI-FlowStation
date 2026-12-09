#include "sit.hpp"
#include "mesh_constants.h"

#include <iostream>
#include <sstream>
#include <iomanip>
#include <random>
#include <chrono>
#include <cstring>
#include <algorithm>

// POSIX socket includes
#include <sys/socket.h>
#include <sys/un.h>
#include <netinet/in.h>
#include <arpa/inet.h>
#include <unistd.h>

// ═══════════════════════════════════════════════════════════
// ROOM 5 SIT — IMPLEMENTATION
// AiZQuaD — Undisputed_True 2025
// ═══════════════════════════════════════════════════════════

// ── CONSTRUCTOR ────────────────────────────────────────────
Room5SIT::Room5SIT(uint8_t              room_id,
                   const std::string&   room_name,
                   mesh::TokenEngine*   token_engine,
                   mesh::FuelFlow*      fuel_flow,
                   mesh::GateStats*     gate_stats,
                   mesh::PredatorGate*  predator_gate)
    : RoomCore(room_id, room_name,
               token_engine, fuel_flow,
               gate_stats, predator_gate)
    , next_heartbeat_ms_(0)
    , blackout_mode_(false)
    , active_rat_count_(0)
{
    // Mint first coin on construction
    active_coin_.coin_value     = mint_coin();
    active_coin_.minted_at_ms   = 0;
    active_coin_.rotation_count = 0;
    active_coin_.active         = true;

    log_sit("Room 5 SIT constructed — Coin forged");
}

// ═══════════════════════════════════════════════════════════
// IGNITION
// ═══════════════════════════════════════════════════════════
bool Room5SIT::ignite_sit(int64_t now_ms)
{
    active_coin_.minted_at_ms = now_ms;
    next_heartbeat_ms_        = now_ms + 5000;

    log_sit("SIT ignition complete — Phantom Terminal ARMED");
    log_sit("Coin Forge ONLINE — Port " 
            + std::to_string(PORT_ROOM_5 + 1));
    log_sit("Pinch Defense ACTIVE — threshold=10/3s");

    return true;
}

// ═══════════════════════════════════════════════════════════
// RECEIVE ESCALATION FROM ROOM 4
// ═══════════════════════════════════════════════════════════
void Room5SIT::receive_escalation(uint32_t           target_id,
                                  const std::string& target_ip,
                                  uint16_t           threat_score,
                                  const std::string& reason,
                                  int64_t            now_ms)
{
    sit_metrics_.room4_escalations++;

    std::ostringstream oss;
    oss << "ESCALATION RECEIVED — target=" << target_ip
        << " id=" << target_id
        << " score=" << threat_score
        << " reason=" << reason;
    log_sit(oss.str(), "ALERT");

    // If threat score is critical — immediate Room 3 tag
    if (threat_score >= 700) {
        tag_room3_blackseal(target_ip,
            "ROOM4_ESCALATION score=" 
            + std::to_string(threat_score),
            now_ms);
    }

    // Feed to Room 2 Judge
    send_intel_to_judge(target_ip,
        "ESCALATION:" + reason, now_ms);

    // Register in rat registry for tracking
    {
        std::lock_guard<std::mutex> lock(sit_lock_);
        if (rat_registry_.find(target_ip) 
            == rat_registry_.end())
        {
            sit::RatIntel intel;
            intel.threat_ip             = target_ip;
            intel.threat_port           = 0;
            intel.connected_at_ms       = now_ms;
            intel.dropped_at_ms         = 0;
            intel.escalation_attempts   = 0;
            intel.destructive_attempts  = 0;
            intel.trip_wire_activated   = false;
            intel.room3_tagged          = (threat_score >= 700);
            rat_registry_[target_ip]    = intel;
        }
    }
}

// ═══════════════════════════════════════════════════════════
// PHANTOM TERMINAL LISTENER
// Honeypot on PORT_ROOM_5 (7777)
// ═══════════════════════════════════════════════════════════
void Room5SIT::phantom_terminal_listener()
{
    int server_fd = socket(AF_INET, SOCK_STREAM, 0);
    if (server_fd < 0) {
        log_sit("Phantom listener socket failed", "ERROR");
        return;
    }

    int opt = 1;
    setsockopt(server_fd, SOL_SOCKET, 
               SO_REUSEADDR, &opt, sizeof(opt));

    struct sockaddr_in addr{};
    addr.sin_family      = AF_INET;
    addr.sin_addr.s_addr = INADDR_ANY;
    addr.sin_port        = htons(PORT_ROOM_5);

    if (bind(server_fd, 
             reinterpret_cast<struct sockaddr*>(&addr),
             sizeof(addr)) < 0)
    {
        log_sit("Phantom bind failed on port "
                + std::to_string(PORT_ROOM_5), "ERROR");
        close(server_fd);
        return;
    }

    listen(server_fd, 5);
    log_sit("Phantom Terminal LISTENING on port "
            + std::to_string(PORT_ROOM_5));

    while (is_running()) {
        struct sockaddr_in client_addr{};
        socklen_t client_len = sizeof(client_addr);

        struct timeval tv{};
        tv.tv_sec  = 1;
        tv.tv_usec = 0;
        setsockopt(server_fd, SOL_SOCKET,
                   SO_RCVTIMEO, &tv, sizeof(tv));

        int client_fd = accept(
            server_fd,
            reinterpret_cast<struct sockaddr*>(&client_addr),
            &client_len
        );
        if (client_fd < 0) continue;

        std::string threat_ip = 
            inet_ntoa(client_addr.sin_addr);
        uint16_t threat_port = 
            ntohs(client_addr.sin_port);

        // Blacklist check
        if (is_blacklisted(threat_ip)) {
            close(client_fd);
            continue;
        }

        // Pinch defense check
        auto now_ms = std::chrono::duration_cast<
            std::chrono::milliseconds>(
            std::chrono::steady_clock::now()
            .time_since_epoch()).count();

        if (check_pinch(threat_ip, now_ms)) {
            trigger_blackout(threat_ip, now_ms);
            close(client_fd);
            continue;
        }

        // Handle RAT in same thread (simple model)
        // Production: spawn thread per connection
        handle_rat_connection(client_fd, 
                             threat_ip, threat_port);
    }

    close(server_fd);
}

// ═══════════════════════════════════════════════════════════
// HANDLE RAT CONNECTION
// Full phantom terminal illusion
// ═══════════════════════════════════════════════════════════
void Room5SIT::handle_rat_connection(
    int                client_fd,
    const std::string& threat_ip,
    uint16_t           threat_port)
{
    active_rat_count_++;
    sit_metrics_.rats_trapped++;
    sit_metrics_.last_rat_ms = std::chrono::duration_cast<
        std::chrono::milliseconds>(
        std::chrono::steady_clock::now()
        .time_since_epoch()).count();

    // Register intel entry
    {
        std::lock_guard<std::mutex> lock(sit_lock_);
        sit::RatIntel intel;
        intel.threat_ip            = threat_ip;
        intel.threat_port          = threat_port;
        intel.connected_at_ms      = sit_metrics_.last_rat_ms.load();
        intel.dropped_at_ms        = 0;
        intel.escalation_attempts  = 0;
        intel.destructive_attempts = 0;
        intel.trip_wire_activated  = false;
        intel.room3_tagged         = false;
        rat_registry_[threat_ip]   = intel;
    }

    log_sit("RAT TRAPPED: " + threat_ip + ":"
            + std::to_string(threat_port), "ALERT");

    // Send fake Ubuntu banner
    const std::string banner =
        "Ubuntu 22.04.3 LTS\r\n"
        "Last login: Mon Jan 15 03:22:11 2024"
        " from 192.168.1.100\r\n"
        "root@prod-db-01:~# ";

    send(client_fd, banner.c_str(), banner.size(), 0);

    // Set receive timeout
    struct timeval tv{};
    tv.tv_sec  = 30;
    tv.tv_usec = 0;
    setsockopt(client_fd, SOL_SOCKET,
               SO_RCVTIMEO, &tv, sizeof(tv));

    char buffer[1024];
    uint32_t consecutive_hostile = 0;

    while (is_running()) {
        memset(buffer, 0, sizeof(buffer));
        ssize_t n = recv(client_fd, buffer, 
                         sizeof(buffer) - 1, 0);
        if (n <= 0) break;

        std::string cmd(buffer, n);
        // Strip CR/LF
        cmd.erase(std::remove(cmd.begin(), cmd.end(), '\r'),
                  cmd.end());
        cmd.erase(std::remove(cmd.begin(), cmd.end(), '\n'),
                  cmd.end());
        if (cmd.empty()) {
            const std::string prompt = "root@prod-db-01:~# ";
            send(client_fd, prompt.c_str(), 
                 prompt.size(), 0);
            continue;
        }

        // Log everything
        {
            std::lock_guard<std::mutex> lock(sit_lock_);
            rat_registry_[threat_ip].command_log
                .push_back(cmd);
        }
        sit_metrics_.commands_logged++;

        // Feed to Room 2
        auto now_ms = std::chrono::duration_cast<
            std::chrono::milliseconds>(
            std::chrono::steady_clock::now()
            .time_since_epoch()).count();
        send_intel_to_judge(threat_ip, cmd, now_ms);

        // Score hostility
        static const std::vector<std::string> escalation_cmds = {
            "su", "sudo", "passwd", "ssh", "wget",
            "curl", "python", "perl", "ruby",
            "nc ", "netcat", "bash -i"
        };
        static const std::vector<std::string> destructive_cmds = {
            "rm ", "chmod", "chown",
            "mkfs", "dd if", "shred"
        };

        bool is_escalation = false;
        bool is_destructive = false;

        for (const auto& e : escalation_cmds) {
            if (cmd.find(e) != std::string::npos) {
                is_escalation = true;
                break;
            }
        }
        for (const auto& d : destructive_cmds) {
            if (cmd.find(d) != std::string::npos) {
                is_destructive = true;
                break;
            }
        }

        {
            std::lock_guard<std::mutex> lock(sit_lock_);
            if (is_escalation) {
                rat_registry_[threat_ip]
                    .escalation_attempts++;
                consecutive_hostile += 3;
            }
            if (is_destructive) {
                rat_registry_[threat_ip]
                    .destructive_attempts++;
                consecutive_hostile++;
            }
        }

        // Trip wire — tag Room 3 and disconnect
        if (consecutive_hostile >= ESCALATION_THRESHOLD) {
            const std::string warn =
                "\r\n[!] INTRUSION DETECTED."
                " CONNECTION TERMINATED."
                " IP LOGGED AND REPORTED.\r\n";
            send(client_fd, warn.c_str(), warn.size(), 0);

            tag_room3_blackseal(threat_ip,
                "TRIP_WIRE hostile_score="
                + std::to_string(consecutive_hostile),
                now_ms);

            std::lock_guard<std::mutex> lock(sit_lock_);
            rat_registry_[threat_ip]
                .trip_wire_activated = true;
            rat_registry_[threat_ip]
                .room3_tagged = true;
            break;
        }

        // Send phantom response
        std::string response = phantom_response(cmd);
        send(client_fd, response.c_str(), 
             response.size(), 0);

        const std::string prompt = "root@prod-db-01:~# ";
        send(client_fd, prompt.c_str(), 
             prompt.size(), 0);
    }

    close(client_fd);
    active_rat_count_--;
    sit_metrics_.rats_dropped++;

    {
        std::lock_guard<std::mutex> lock(sit_lock_);
        auto it = rat_registry_.find(threat_ip);
        if (it != rat_registry_.end()) {
            it->second.dropped_at_ms = 
                std::chrono::duration_cast<
                std::chrono::milliseconds>(
                std::chrono::steady_clock::now()
                .time_since_epoch()).count();
        }
    }

    log_sit("RAT DROPPED: " + threat_ip);
}

// ═══════════════════════════════════════════════════════════
// PHANTOM RESPONSE
// Convincing fake shell output
// ═══════════════════════════════════════════════════════════
std::string Room5SIT::phantom_response(
    const std::string& cmd)
{
    if (cmd == "ls" || cmd == "ls -la" 
        || cmd == "ls -l") {
        return
            "total 48\r\n"
            "drwxr-xr-x 8 root root 4096 "
            "Jan 15 03:18 .\r\n"
            "drwxr-xr-x 3 root root 4096 "
            "Jan 10 12:00 ..\r\n"
            "drwxr-xr-x 2 root root 4096 "
            "Jan 14 18:22 backups\r\n"
            "-rw-r--r-- 1 root root 1247 "
            "Jan 15 02:11 config.yml\r\n"
            "drwxr-xr-x 5 root root 4096 "
            "Jan 14 22:15 database\r\n"
            "-rw------- 1 root root  512 "
            "Jan 15 03:18 .env\r\n";
    }
    if (cmd == "whoami")
        return "root\r\n";
    if (cmd == "id")
        return "uid=0(root) gid=0(root) "
               "groups=0(root)\r\n";
    if (cmd == "pwd")
        return "/root\r\n";
    if (cmd == "uname -a")
        return "Linux prod-db-01 5.15.0-91-generic "
               "#101-Ubuntu SMP x86_64 GNU/Linux\r\n";
    if (cmd == "ifconfig" || cmd == "ip a")
        return "eth0: flags=4163"
               "<UP,BROADCAST,RUNNING,MULTICAST>\r\n"
               "      inet 10.0.1.50  "
               "netmask 255.255.255.0\r\n";
    if (cmd == "ps aux")
        return "USER  PID %CPU %MEM COMMAND\r\n"
               "root    1  0.0  0.1 /sbin/init\r\n"
               "root  412  0.0  0.2 "
               "/usr/sbin/sshd\r\n"
               "root  891  2.1  4.3 postgres\r\n"
               "www    92  0.3  1.2 nginx\r\n";
    if (cmd == "history")
        return "  1  apt update\r\n"
               "  2  systemctl status postgresql\r\n"
               "  3  ls /var/lib/postgresql\r\n";

    // cat → permission denied
    if (cmd.find("cat") != std::string::npos)
        return "Permission denied\r\n";

    // Default: command not found
    return "bash: " + cmd + ": command not found\r\n";
}

// ═══════════════════════════════════════════════════════════
// COIN FORGE
// ═══════════════════════════════════════════════════════════
std::string Room5SIT::mint_coin()
{
    static std::mt19937_64 rng(
        std::chrono::steady_clock::now()
        .time_since_epoch().count()
    );
    static std::uniform_int_distribution<uint64_t> dist;

    std::ostringstream oss;
    oss << "COIN_";
    for (int i = 0; i < 4; i++) {
        oss << std::hex << std::setw(16)
            << std::setfill('0') << dist(rng);
    }
    return oss.str();
}

std::string Room5SIT::rotate_coin(int64_t now_ms)
{
    std::lock_guard<std::mutex> lock(coin_lock_);

    // Archive old coin
    active_coin_.active = false;
    coin_history_.push_back(active_coin_);

    // Mint new
    sit::CoinRecord new_coin;
    new_coin.coin_value     = mint_coin();
    new_coin.minted_at_ms   = now_ms;
    new_coin.rotation_count = 
        active_coin_.rotation_count + 1;
    new_coin.active         = true;

    active_coin_ = new_coin;
    sit_metrics_.coin_rotations++;

    log_sit("COIN ROTATED — rotation #"
            + std::to_string(active_coin_.rotation_count));

    return active_coin_.coin_value;
}

std::string Room5SIT::get_active_coin() const
{
    std::lock_guard<std::mutex> lock(coin_lock_);
    return active_coin_.coin_value;
}

// ═══════════════════════════════════════════════════════════
// COIN FORGE LISTENER (port 7778)
// Rooms fetch active coin through here
// ═══════════════════════════════════════════════════════════
void Room5SIT::coin_forge_listener()
{
    int srv_fd = socket(AF_INET, SOCK_STREAM, 0);
    if (srv_fd < 0) return;

    int opt = 1;
    setsockopt(srv_fd, SOL_SOCKET,
               SO_REUSEADDR, &opt, sizeof(opt));

    struct sockaddr_in addr{};
    addr.sin_family      = AF_INET;
    addr.sin_addr.s_addr = inet_addr("127.0.0.1");
    addr.sin_port        = htons(PORT_ROOM_5 + 1); // 7778

    if (bind(srv_fd,
             reinterpret_cast<struct sockaddr*>(&addr),
             sizeof(addr)) < 0)
    {
        log_sit("Coin forge bind failed", "ERROR");
        close(srv_fd);
        return;
    }

    listen(srv_fd, 5);
    log_sit("Coin Forge LISTENING on port "
            + std::to_string(PORT_ROOM_5 + 1));

    while (is_running()) {
        struct timeval tv{};
        tv.tv_sec  = 1;
        tv.tv_usec = 0;
        setsockopt(srv_fd, SOL_SOCKET,
                   SO_RCVTIMEO, &tv, sizeof(tv));

        int client_fd = accept(srv_fd, nullptr, nullptr);
        if (client_fd < 0) continue;

        char buf[256]{};
        ssize_t n = recv(client_fd, buf, 
                         sizeof(buf) - 1, 0);

        if (n > 0) {
            std::string req(buf, n);

            if (req.find("CMD:FETCH_COIN") 
                != std::string::npos
                || req.find("CMD:GET") 
                != std::string::npos)
            {
                std::string resp = 
                    "COIN_ACK:" + get_active_coin();
                send(client_fd, resp.c_str(),
                     resp.size(), 0);
            }
            else if (req.find("CMD:ROTATE") 
                     != std::string::npos
                     || req.find("CMD:ROT") 
                     != std::string::npos)
            {
                auto now_ms = std::chrono::duration_cast<
                    std::chrono::milliseconds>(
                    std::chrono::steady_clock::now()
                    .time_since_epoch()).count();
                rotate_coin(now_ms);
                send(client_fd, "ROT_OK", 6, 0);
            }
            else {
                send(client_fd, 
                     "ACK_SECURE_FORGE", 16, 0);
            }
        }
        close(client_fd);
    }
    close(srv_fd);
}

// ═══════════════════════════════════════════════════════════
// PINCH DEFENSE
// ═══════════════════════════════════════════════════════════
bool Room5SIT::check_pinch(const std::string& source_ip,
                           int64_t            now_ms)
{
    std::lock_guard<std::mutex> lock(sit_lock_);

    // Add current request
    sit::PinchRecord rec;
    rec.source_ip    = source_ip;
    rec.timestamp_ms = now_ms;
    pinch_history_.push_back(rec);

    // Keep only last 15
    while (pinch_history_.size() > 15)
        pinch_history_.pop_front();

    // Count requests from this IP in last 3 seconds
    size_t count = 0;
    for (const auto& p : pinch_history_) {
        if (p.source_ip == source_ip
            && (now_ms - p.timestamp_ms) 
               <= PINCH_WINDOW_MS)
        {
            count++;
        }
    }

    return count >= PINCH_WINDOW_SIZE;
}

void Room5SIT::trigger_blackout(
    const std::string& threat_ip,
    int64_t            now_ms)
{
    blackout_mode_ = true;
    sit_metrics_.pinch_blackouts++;

    {
        std::lock_guard<std::mutex> lock(blacklist_lock_);
        blacklist_.push_back(threat_ip);
    }

    log_sit("PINCH DETECTED — BLACKOUT from "
            + threat_ip, "CRITICAL");

    // Tag Room 3
    tag_room3_blackseal(threat_ip, 
                       "PINCH_ATTACK", now_ms);
}

bool Room5SIT::is_blacklisted(
    const std::string& ip) const
{
    std::lock_guard<std::mutex> lock(blacklist_lock_);
    return std::find(blacklist_.begin(),
                     blacklist_.end(), ip) 
           != blacklist_.end();
}

// ═══════════════════════════════════════════════════════════
// ROOM 3 TAG-IN
// ═══════════════════════════════════════════════════════════
void Room5SIT::tag_room3_blackseal(
    const std::string& threat_ip,
    const std::string& reason,
    int64_t            now_ms)
{
    sit_metrics_.room3_tags++;

    log_sit("TAGGING ROOM 3 BLACKSEAL — "
            + threat_ip + " reason=" + reason,
            "ALERT");

    // Attempt UNIX socket relay to Room 3
    int sock_fd = socket(AF_UNIX, SOCK_STREAM, 0);
    if (sock_fd < 0) return;

    struct sockaddr_un addr{};
    addr.sun_family = AF_UNIX;
    strncpy(addr.sun_path, SOVEREIGN_SOCK_ROOM_3,
            sizeof(addr.sun_path) - 1);

    struct timeval tv{};
    tv.tv_sec  = 0;
    tv.tv_usec = 500000; // 500ms
    setsockopt(sock_fd, SOL_SOCKET,
               SO_SNDTIMEO, &tv, sizeof(tv));

    if (connect(sock_fd,
                reinterpret_cast<struct sockaddr*>(&addr),
                sizeof(addr)) == 0)
    {
        std::string msg =
            "ROOM:5|CMD:FORCE_PURGE"
            "|TARGET:" + threat_ip +
            "|REASON:" + reason;
        send(sock_fd, msg.c_str(), msg.size(), 0);
    }
    close(sock_fd);

    (void)now_ms;
}

// ═══════════════════════════════════════════════════════════
// ROOM 2 INTEL FEED
// ═══════════════════════════════════════════════════════════
void Room5SIT::send_intel_to_judge(
    const std::string& threat_ip,
    const std::string& command,
    int64_t            now_ms)
{
    sit_metrics_.intel_reports_sent++;

    int sock_fd = socket(AF_UNIX, SOCK_STREAM, 0);
    if (sock_fd < 0) return;

    struct sockaddr_un addr{};
    addr.sun_family = AF_UNIX;
    strncpy(addr.sun_path, SOVEREIGN_SOCK_ROOM_2,
            sizeof(addr.sun_path) - 1);

    struct timeval tv{};
    tv.tv_sec  = 0;
    tv.tv_usec = 500000;
    setsockopt(sock_fd, SOL_SOCKET,
               SO_SNDTIMEO, &tv, sizeof(tv));

    if (connect(sock_fd,
                reinterpret_cast<struct sockaddr*>(&addr),
                sizeof(addr)) == 0)
    {
        std::string msg =
            "ROOM:5|CMD:LOG_RAT"
            "|IP:" + threat_ip +
            "|PAYLOAD:" + command;
        send(sock_fd, msg.c_str(), msg.size(), 0);
    }
    close(sock_fd);

    (void)now_ms;
}

// ═══════════════════════════════════════════════════════════
// HEARTBEAT
// Flex beacon to FUEL hub
// ═══════════════════════════════════════════════════════════
void Room5SIT::sit_heartbeat(int64_t now_ms)
{
    if (now_ms < next_heartbeat_ms_) return;
    next_heartbeat_ms_ = now_ms + 5000;

    // TCP beacon to FUEL hub (Room 0, port 5555)
    int sock_fd = socket(AF_INET, SOCK_STREAM, 0);
    if (sock_fd < 0) return;

    struct sockaddr_in addr{};
    addr.sin_family      = AF_INET;
    addr.sin_addr.s_addr = inet_addr("127.0.0.1");
    addr.sin_port        = htons(PORT_ROOM_0);

    struct timeval tv{};
    tv.tv_sec  = 2;
    tv.tv_usec = 0;
    setsockopt(sock_fd, SOL_SOCKET,
               SO_SNDTIMEO, &tv, sizeof(tv));

    if (connect(sock_fd,
                reinterpret_cast<struct sockaddr*>(&addr),
                sizeof(addr)) == 0)
    {
        std::string pulse =
            "FLEX_BEACON|RM:5"
            "|STATUS:HEALTHY"
            "|COIN_ACTIVE:TRUE"
            "|RATS:" + std::to_string(active_rat_count_.load()) +
            "|BLACKOUT:" + (blackout_mode_ ? "TRUE" : "FALSE");
        send(sock_fd, pulse.c_str(), pulse.size(), 0);
    }
    close(sock_fd);
}

// ═══════════════════════════════════════════════════════════
// STATUS ACCESSORS
// ═══════════════════════════════════════════════════════════
size_t Room5SIT::active_rats() const
{
    return active_rat_count_.load();
}

size_t Room5SIT::blacklist_size() const
{
    std::lock_guard<std::mutex> lock(blacklist_lock_);
    return blacklist_.size();
}

uint32_t Room5SIT::coin_rotation_count() const
{
    std::lock_guard<std::mutex> lock(coin_lock_);
    return active_coin_.rotation_count;
}

// ═══════════════════════════════════════════════════════════
// INTERNAL LOG
// ═══════════════════════════════════════════════════════════
void Room5SIT::log_sit(const std::string& msg,
                       const std::string& level)
{
    std::cout << "[ROOM5][SIT][" << level << "] "
              << msg << "\n";
}
