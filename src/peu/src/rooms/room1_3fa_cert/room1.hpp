#pragma once

#include "room_core.h"
#include "../../src/burners/token.hpp"
#include "../../src/burners/fuel_flow.hpp"
#include "../../src/burners/gate_stats.hpp"
#include "../../src/burners/predator_gate.hpp"

#include <atomic>
#include <thread>
#include <mutex>
#include <deque>
#include <unordered_map>
#include <array>
#include <vector>
#include <string>
#include <optional>
#include <semaphore>

namespace room1 {

// ── CONSTANTS ─────────────────────────────────────────
static constexpr uint16_t ROOM1_PORT              = 2222;
static constexpr uint16_t ROOM0_PORT              = 5555;
static constexpr int64_t  PULSE_INTERVAL_MS       = 5000;
static constexpr int64_t  HEARTBEAT_TIMEOUT_MS    = 15000;
static constexpr int64_t  GHOST_PULSE_INTERVAL_MS = 30000;
static constexpr int64_t  FUEL_REFRESH_MS         = 600000;
static constexpr int64_t  IMMUNITY_SCAN_MS        = 60000;
static constexpr int64_t  SECURITY_MONITOR_MS     = 10000;
static constexpr int64_t  NETWORK_MONITOR_MS      = 15000;
static constexpr int64_t  TOTP_DELIVERY_TTL_MS    = 90000;
static constexpr int64_t  ALERT_COOLDOWN_MS       = 500;
static constexpr int64_t  ANTI_PINCH_WINDOW_MS    = 1000;
static constexpr int64_t  IP_BLOCK_DURATION_MS    = 30000;
static constexpr uint32_t MAX_ATTEMPTS_PER_WINDOW = 3;
static constexpr uint32_t BRIDGE_MAX_WORKERS      = 50;
static constexpr int64_t  LEGACY_REPLAY_WINDOW_MS = 10000;
static constexpr size_t   RECV_MAX_BYTES          = 65536;
static constexpr size_t   APK_SCAN_MAX_BYTES      = 10 * 1024 * 1024;
static constexpr uint64_t TRAFFIC_SPIKE_THRESHOLD = 1000000;
static constexpr int      LAZARUS_MAX_FAILURES    = 3;

// ── BOOT RESULT ───────────────────────────────────────
struct BootResult {
    bool    intact        = false;
    bool    uid_hijacked  = false;
    bool    uid_repaired  = false;
    bool    injected      = false;
    bool    fd_leak       = false;
    std::string current_hash;
    std::vector<std::string> suspicious_procs;
    std::vector<std::string> suspicious_fds;
};

// ── ANTI-PINCH TRACKER ────────────────────────────────
class AntiPinchTracker {
public:
    bool record_attempt(const std::string& ip);
    void block_ip(const std::string& ip);
    bool is_blocked(const std::string& ip);
    void cleanup_expired();

private:
    struct IpState {
        std::vector<int64_t> attempt_times;
        int64_t              blocked_until = 0;
    };
    std::unordered_map<std::string, IpState> state_;
    std::mutex lock_;
    void block_ip_unsafe(const std::string& ip);
};

// ── TOTP ENTRY ────────────────────────────────────────
struct TOTPEntry {
    std::array<uint8_t, 32> code_mac;
    int64_t     expires_at_ms  = 0;
    std::string session_id;
    int64_t     received_at_ms = 0;
    bool        presented      = false;
};

// ── TOTP DELIVERY STORE ───────────────────────────────
class TOTPDeliveryStore {
public:
    explicit TOTPDeliveryStore(const std::array<uint8_t, 32>& verify_key);

    bool receive_delivery(const std::string& user_id,
                          const std::string& ruling_id,
                          const std::string& totp_code_enc,
                          int64_t            expires_at_ms,
                          const std::string& session_id,
                          const std::string& signature,
                          const std::string& raw_packet);

    std::string validate_presented_code(const std::string& user_id,
                                        const std::string& ruling_id,
                                        const std::string& presented);

    void purge_expired();

private:
    std::array<uint8_t, 32> verify_key_;
    std::unordered_map<std::string, TOTPEntry> store_;
    std::mutex lock_;

    std::array<uint8_t, 6>  derive_xor_pad(const std::string& ruling_id);
    std::array<uint8_t, 32> code_mac(const std::string& ruling_id,
                                     const std::string& code);
    std::string decrypt_code(const std::string& totp_code_enc,
                             const std::string& ruling_id);
};

// ── LAST STAND ────────────────────────────────────────
struct RelayEvent {
    int64_t     ts_ms;
    std::string event;
    std::string fallen_room;
};

class LastStand {
public:
    void assume_position(const std::string& fallen_room);
    void release_position(const std::string& restored_room);
    bool is_covering(const std::string& room_id);
    void relay_signal(const std::string& fallen_room,
                      const std::string& ptype,
                      const std::string& raw_packet);

    struct Status {
        bool active = false;
        std::unordered_map<std::string, std::string> covering;
        size_t relay_count = 0;
    };
    Status get_status();

private:
    std::unordered_map<std::string, std::string> standing_for_;
    std::deque<RelayEvent>                        relay_log_;
    std::mutex                                    lock_;

    void notify_room0_coverage(const std::string& fallen_room);
    void relay_to_room(const std::string& packet, uint16_t port);
    void relay_to_room0(const std::string& packet);
};

// ── ROOM 1 — CypheReignTrigger ────────────────────────
class Room1_CRT : public RoomCore {
public:
    Room1_CRT(
        mesh::TokenEngine*  token_engine,
        mesh::FuelFlow*     fuel_flow,
        mesh::GateStats*    gate_stats,
        mesh::PredatorGate* predator_gate
    );
    ~Room1_CRT();

    bool ignite(int64_t now_ms);
    void shutdown();

private:
    // ── Secrets — stored as bytearray equivalent ──────
    std::vector<uint8_t> master_secret_;
    std::vector<uint8_t> raw_dna_;
    std::array<uint8_t, 32> signing_key_;
    std::string dna_hash_;

    // ── Sub-systems ───────────────────────────────────
    AntiPinchTracker                  anti_pinch_;
    std::unique_ptr<TOTPDeliveryStore> totp_store_;
    std::unique_ptr<LastStand>         last_stand_;

    // ── Coin ──────────────────────────────────────────
    std::string undisputed_coin_;
    std::mutex  coin_lock_;

    // ── Mesh heartbeats ───────────────────────────────
    std::unordered_map<std::string, int64_t> heartbeats_;
    std::unordered_map<std::string, int>     failure_counts_;
    std::mutex                               mesh_lock_;

    // ── Lazarus guard ─────────────────────────────────
    std::unordered_map<std::string, bool> lazarus_in_progress_;
    std::mutex                            lazarus_lock_;

    // ── Network baseline ──────────────────────────────
public:
    struct IfaceStats { uint64_t rx_bytes = 0; uint64_t tx_bytes = 0; };
private:
    std::unordered_map<std::string, IfaceStats> network_baseline_;
    std::mutex                                   network_lock_;

    // ── Threat sigs ───────────────────────────────────
    std::unordered_map<std::string, std::string> threat_sigs_;
    std::mutex                                    threat_lock_;

    // ── SIGINT ────────────────────────────────────────
    std::string proxy_status_  = "UNKNOWN";
    std::string airplane_mode_ = "UNKNOWN";
    std::mutex  sigint_lock_;

    // ── Bridge semaphore ──────────────────────────────
    std::counting_semaphore<BRIDGE_MAX_WORKERS> bridge_sem_{BRIDGE_MAX_WORKERS};

    // ── Daemon threads ────────────────────────────────
    std::vector<std::thread> daemons_;
    std::atomic<bool>        running_{false};

    // ── BOOT ──────────────────────────────────────────
    BootResult hardened_boot();
    std::string self_integrity_hash();
    bool        detect_uid_hijack_and_repair();
    bool        detect_injection();
    bool        detect_fd_leaks();

    // ── FUEL ──────────────────────────────────────────
    bool acquire_fuel();
    bool send_pulse(const std::string& threat_report_json = "");

    // ── BRIDGE ────────────────────────────────────────
    std::string recv_full(int fd);
    void handle_client(int fd, const std::string& ip);
    void dispatch_packet(const std::string& json_str,
                         const std::string& ip,
                         int fd);
    void handle_legacy_pipe(const std::string& raw,
                            int fd,
                            const std::string& ip);

    // ── DAEMONS ───────────────────────────────────────
    void daemon_vital_signs();
    void daemon_ghost_pulse();
    void daemon_fuel_refresh();
    void daemon_totp_purge();
    void daemon_anti_pinch_clean();
    void daemon_security_monitor();
    void daemon_network_monitor();

    // ── LAZARUS ───────────────────────────────────────
    void lazarus_recovery(const std::string& room_id);

    // ── SCORCHED EARTH ────────────────────────────────
    [[noreturn]] void scorched_earth();

    // ── HELPERS ───────────────────────────────────────
    std::string build_status_json();
    std::string run_perimeter_sweep_json();
    std::unordered_map<std::string, IfaceStats> read_network_counters();
    std::string sign_packet(const std::string& payload_json);
    int64_t     now_ms();
};

} // namespace room1
