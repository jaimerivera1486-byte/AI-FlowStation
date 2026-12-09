#pragma once

#include "room_core.h"

#include <cstdint>
#include <string>
#include <map>
#include <vector>
#include <deque>
#include <mutex>
#include <atomic>
#include <array>
#include <chrono>
#include <iostream>
#include <memory>
#include <optional>

// ═══════════════════════════════════════════════════════════
// ROOM 5 — SIT (Special Intel & Tactics)
//
// Mission:
//   Receive escalations FROM Room 4 AiZone
//   Execute phantom terminal honeypot
//   Coin forge (cryptographic token rotation)
//   Pinch defense (rate limiting → blackout)
//   Tag Room 3 BLACKSEAL for hard response
//   Feed intel to Room 2 Judge
//
// Chain of Command:
//   Room 4 → SIT (escalation)
//   SIT → Room 3 (hard response tag-in)
//   SIT → Room 2 (intel feed)
//
// Phantom Terminal:
//   Fake shell environment on port 7777
//   Logs every command to Room 2
//   Trip wire on destructive/escalation attempts
//   Tag Room 3 when threshold crossed
//
// Coin Forge:
//   Cryptographically secure token rotation
//   32-byte entropy, unforgeable
//   Rooms fetch via secondary listener (7778)
//
// Pinch Defense:
//   10 requests in 3 seconds = BLACKOUT
//   Application-level block (no root needed)
//   Alert FUEL hub + tag Room 3
//
// AiZQuaD — Undisputed_True 2025
// ═══════════════════════════════════════════════════════════

namespace sit {

// ── RAT INTEL ──────────────────────────────────────────────
struct RatIntel {
    std::string threat_ip;
    uint16_t    threat_port;
    int64_t     connected_at_ms;
    int64_t     dropped_at_ms;
    
    std::vector<std::string> command_log;
    uint32_t escalation_attempts;
    uint32_t destructive_attempts;
    
    bool trip_wire_activated;
    bool room3_tagged;
};

// ── COIN RECORD ────────────────────────────────────────────
struct CoinRecord {
    std::string coin_value;
    int64_t     minted_at_ms;
    uint32_t    rotation_count;
    bool        active;
};

// ── PINCH DEFENSE ──────────────────────────────────────────
struct PinchRecord {
    std::string source_ip;
    int64_t     timestamp_ms;
};

// ── SIT METRICS ────────────────────────────────────────────
struct SITMetrics {
    std::atomic<uint64_t> rats_trapped         {0};
    std::atomic<uint64_t> rats_dropped         {0};
    std::atomic<uint64_t> commands_logged      {0};
    std::atomic<uint64_t> room3_tags           {0};
    std::atomic<uint64_t> room4_escalations    {0};
    std::atomic<uint64_t> coin_rotations       {0};
    std::atomic<uint64_t> pinch_blackouts      {0};
    std::atomic<uint64_t> intel_reports_sent   {0};
    std::atomic<int64_t>  last_rat_ms          {0};
};

} // namespace sit

// ═══════════════════════════════════════════════════════════
// ROOM 5 SIT — EXTENSION of RoomCore
// ═══════════════════════════════════════════════════════════
class Room5SIT : public RoomCore {
public:
    Room5SIT(uint8_t              room_id,
             const std::string&   room_name,
             mesh::TokenEngine*   token_engine,
             mesh::FuelFlow*      fuel_flow,
             mesh::GateStats*     gate_stats,
             mesh::PredatorGate*  predator_gate);
    
    ~Room5SIT() = default;

    // ── SIT IGNITION ───────────────────────────────────────
    bool ignite_sit(int64_t now_ms);

    // ── RECEIVE ESCALATION FROM ROOM 4 ─────────────────────
    // Room 4 sends: target_id, target_ip, threat_score, reason
    void receive_escalation(uint32_t           target_id,
                           const std::string& target_ip,
                           uint16_t           threat_score,
                           const std::string& reason,
                           int64_t            now_ms);

    // ── PHANTOM TERMINAL ───────────────────────────────────
    // Main honeypot listener thread
    void phantom_terminal_listener();
    
    // Handle individual RAT connection
    void handle_rat_connection(int client_fd, 
                              const std::string& threat_ip,
                              uint16_t threat_port);
    
    // Generate fake shell response
    std::string phantom_response(const std::string& command);

    // ── COIN FORGE ─────────────────────────────────────────
    // Mint new coin (32-byte entropy)
    std::string mint_coin();
    
    // Rotate active coin
    std::string rotate_coin(int64_t now_ms);
    
    // Get current coin
    std::string get_active_coin() const;
    
    // Coin listener thread (port 7778)
    void coin_forge_listener();

    // ── PINCH DEFENSE ──────────────────────────────────────
    // Check if request rate exceeds threshold
    bool check_pinch(const std::string& source_ip, int64_t now_ms);
    
    // Trigger blackout mode
    void trigger_blackout(const std::string& threat_ip, int64_t now_ms);
    
    // Check if IP is blacklisted
    bool is_blacklisted(const std::string& ip) const;

    // ── ROOM 3 TAG-IN ──────────────────────────────────────
    // Tag Room 3 BLACKSEAL for hard response
    void tag_room3_blackseal(const std::string& threat_ip,
                            const std::string& reason,
                            int64_t            now_ms);

    // ── ROOM 2 INTEL FEED ──────────────────────────────────
    // Send intel report to Room 2 Judge
    void send_intel_to_judge(const std::string& threat_ip,
                            const std::string& command,
                            int64_t            now_ms);

    // ── HEARTBEAT ──────────────────────────────────────────
    // Flex beacon to FUEL hub
    void sit_heartbeat(int64_t now_ms);

    // ── STATUS ─────────────────────────────────────────────
    const sit::SITMetrics& sit_metrics() const {
        return sit_metrics_;
    }

    size_t active_rats() const;
    size_t blacklist_size() const;
    uint32_t coin_rotation_count() const;

private:
    void log_sit(const std::string& msg,
                 const std::string& level = "INFO");

    // ── CORE SYSTEMS ───────────────────────────────────────
    std::map<std::string, sit::RatIntel> rat_registry_;
    std::deque<sit::PinchRecord>         pinch_history_;
    std::vector<std::string>             blacklist_;
    
    sit::CoinRecord                      active_coin_;
    std::vector<sit::CoinRecord>         coin_history_;

    // ── METRICS + TIMING ───────────────────────────────────
    sit::SITMetrics sit_metrics_;
    int64_t         next_heartbeat_ms_;
    
    std::atomic<bool>   blackout_mode_;
    std::atomic<size_t> active_rat_count_;
    
    mutable std::mutex  sit_lock_;
    mutable std::mutex  coin_lock_;
    mutable std::mutex  blacklist_lock_;

    // ── THRESHOLDS ─────────────────────────────────────────
    static constexpr size_t   PINCH_WINDOW_SIZE    = 10;
    static constexpr int64_t  PINCH_WINDOW_MS      = 3000;  // 3 seconds
    static constexpr uint32_t ESCALATION_THRESHOLD = 3;     // Trip wire
    static constexpr uint32_t DESTRUCTIVE_THRESHOLD = 1;    // Immediate tag
};
