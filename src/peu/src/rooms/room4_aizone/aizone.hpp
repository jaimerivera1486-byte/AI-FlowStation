#pragma once

#include "room_core.h"
#include "tank_doctrine.hpp"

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

// ═══════════════════════════════════════════════════════════
// ROOM 4 — AiZone (AiZquaD Intelligence Layer)
//
// Mission:
//   Detect threats Room 3 cannot see.
//   Track network intel via /proc/net/tcp (NO subprocess).
//   Provide targeting data when Judge deploys us.
//   Operate under Room 3 command when Judge on probation.
//
// Target State Machine:
//   GHOST   → passive observation, no action
//   PAINTED → evidence threshold reached, warrant requested
//   SNIPER  → warrant received, cleared to engage
//
// Tank Doctrine (fused):
//   CookieMonster + IP Flasher + 8CV Core Sector
//   3-10 Rule: 3 pinches = HOT ZONE, 10 = WAR MODE
//   Green Light = ZAP + DROP + redeploy safety net
//
// AiZQuaD — Undisputed_True 2025
// ═══════════════════════════════════════════════════════════

namespace aizone {

// ── TARGET STATE ─────────────────────────────────────────
enum class TargetState : uint8_t {
    GHOST   = 0,  // Observing — no action
    PAINTED = 1,  // Evidence collected — warrant pending
    SNIPER  = 2   // Warrant received — cleared to engage
};

// ── INTEL PACKAGE ─────────────────────────────────────────
struct IntelPackage {
    uint32_t    target_id;
    std::string target_ip;
    TargetState state;

    uint32_t    connection_count;
    uint32_t    port_scan_score;
    uint32_t    rapid_connect_score;
    uint32_t    protocol_anomaly;

    int64_t     first_seen_ms;
    int64_t     last_seen_ms;
    int64_t     painted_at_ms;
    int64_t     sniper_at_ms;

    std::vector<std::string> observed_ports;
    std::vector<std::string> evidence_log;

    uint16_t    threat_score;
    bool        warrant_requested;
    bool        sit_escalated;
};

// ── TARGET REGISTRY ───────────────────────────────────────
class TargetRegistry {
public:
    TargetRegistry()  = default;
    ~TargetRegistry() = default;

    void observe_connection(uint32_t           target_id,
                            const std::string& target_ip,
                            uint16_t           port,
                            int64_t            now_ms);

    bool paint_target(uint32_t           target_id,
                      const std::string& reason,
                      int64_t            now_ms);

    bool arm_sniper(uint32_t target_id, int64_t now_ms);

    const IntelPackage* get_intel(uint32_t target_id) const;

    std::vector<uint32_t> get_targets_in_state(TargetState state) const;

    uint16_t calculate_threat_score(uint32_t target_id) const;

    void clear_target(uint32_t target_id);

    size_t ghost_count()   const;
    size_t painted_count() const;
    size_t sniper_count()  const;

private:
    void add_evidence(uint32_t target_id, const std::string& evidence);
    bool should_paint(const IntelPackage& intel) const;

    std::map<uint32_t, IntelPackage> registry_;
    mutable std::mutex               registry_lock_;

    static constexpr uint32_t PORT_SCAN_THRESHOLD     = 10;
    static constexpr uint32_t RAPID_CONNECT_THRESHOLD = 50;
    static constexpr uint16_t PAINT_THRESHOLD         = 400;
    static constexpr uint16_t ESCALATE_THRESHOLD      = 700;
};

// ── AiZquaD INTERCEPT ─────────────────────────────────────
class AiZquaDIntercept {
public:
    AiZquaDIntercept()  = default;
    ~AiZquaDIntercept() = default;

    std::vector<std::pair<std::string, uint16_t>> scan_connections();

private:
    std::string hex_to_ip(const std::string& hex_ip)     const;
    uint16_t    hex_to_port(const std::string& hex_port) const;
};

// ── AIZONE METRICS ────────────────────────────────────────
struct AiZoneMetrics {
    std::atomic<uint64_t> connections_observed {0};
    std::atomic<uint64_t> targets_painted      {0};
    std::atomic<uint64_t> warrants_received    {0};
    std::atomic<uint64_t> engagements_executed {0};
    std::atomic<uint64_t> sit_escalations      {0};
    std::atomic<int64_t>  last_scan_ms         {0};

    // Tank doctrine metrics
    std::atomic<uint64_t> tanks_deployed       {0};
    std::atomic<uint64_t> tanks_expired        {0};
    std::atomic<uint64_t> port_hops_followed   {0};
    std::atomic<uint64_t> hot_zones_declared   {0};
    std::atomic<uint64_t> cookies_eaten        {0};
    std::atomic<uint64_t> flasher_fires        {0};
};

} // namespace aizone

// ═══════════════════════════════════════════════════════════
// ROOM 4 AiZone — EXTENSION of RoomCore
// ═══════════════════════════════════════════════════════════
class Room4AiZone : public RoomCore {
public:
    Room4AiZone(uint8_t              room_id,
                const std::string&   room_name,
                mesh::TokenEngine*   token_engine,
                mesh::FuelFlow*      fuel_flow,
                mesh::GateStats*     gate_stats,
                mesh::PredatorGate*  predator_gate);

    ~Room4AiZone() = default;

    // ── AIZONE IGNITION ───────────────────────────────────
    bool ignite_aizone(int64_t now_ms);

    // ── GHOST SCAN ────────────────────────────────────────
    void ghost_scan(int64_t now_ms);

    // ── PAINT TARGET ──────────────────────────────────────
    // ── OBSERVE CONNECTION ────────────────────────────────
    void observe_connection(uint32_t           target_id,
                            const std::string& target_ip,
                            uint16_t           port,
                            int64_t            now_ms);

    void paint_target(uint32_t           target_id,
                      const std::string& reason,
                      int64_t            now_ms);

    // ── RECEIVE WARRANT ───────────────────────────────────
    void receive_sniper_warrant(uint32_t target_id,
                                int64_t  now_ms);

    // ── ENGAGE TARGET ─────────────────────────────────────
    mesh::BuzzResult engage_target(uint32_t target_id,
                                   int64_t  now_ms);

    // ── ESCALATE TO SIT ───────────────────────────────────
    void escalate_to_sit(uint32_t           target_id,
                         const std::string& reason,
                         int64_t            now_ms);

    // ── ROOM 3 COMMAND HANDLER ────────────────────────────
    void handle_room3_command(const std::string& directive,
                              int64_t            now_ms);

    // ── GHOST HEARTBEAT ───────────────────────────────────
    void ghost_heartbeat(int64_t now_ms);

    // ════════════════════════════════════════════════════════
    // TANK DOCTRINE — Core 2-6
    // ════════════════════════════════════════════════════════

    // Core 2: Deploy tank on target
    uint64_t deploy_tank(uint32_t             target_id,
                         const std::string&   target_ip,
                         uint16_t             port,
                         aizone::HostileLevel level,
                         int64_t              now_ms);

    // Core 5: Follow target when they port-hop
    bool follow_port_hop(uint32_t target_id,
                         uint16_t new_port,
                         int64_t  now_ms);

    // Core 3: Receive CookieMonster hijack report
    void receive_cookie_report(const aizone::CookieAnomalyReport& report,
                               int64_t now_ms);

    // Core 6: Judge green light → ZAP + DROP + safety net
    void receive_judge_green_light(uint32_t target_id,
                                   uint64_t tank_id,
                                   int64_t  now_ms);

    // Core 4: Flasher toggle — energy control per tank
    void set_flasher(uint64_t tank_id, bool enabled);

    // Print full threat history for target
    void print_threat_history(uint32_t target_id) const;

    // Operation mode control
    void                  set_operation_mode(aizone::OperationMode mode);
    aizone::OperationMode get_operation_mode() const;

    // Tank counts
    size_t active_tank_count()  const;
    size_t expired_tank_count() const;

    // ── STATUS ────────────────────────────────────────────
    const aizone::AiZoneMetrics& aizone_metrics() const {
        return aizone_metrics_;
    }

    size_t ghost_count()   const { return registry_->ghost_count();   }
    size_t painted_count() const { return registry_->painted_count(); }
    size_t sniper_count()  const { return registry_->sniper_count();  }

private:
    void    log_aizone(const std::string& msg,
                       const std::string& level = "INFO");
    int64_t calculate_next_heartbeat(int64_t now_ms);

    // ── AIZONE CORE SYSTEMS ───────────────────────────────
    std::unique_ptr<aizone::TargetRegistry>   registry_;
    std::unique_ptr<aizone::AiZquaDIntercept> intercept_;

    // ── TANK DOCTRINE SYSTEMS ─────────────────────────────
    std::unique_ptr<aizone::TankManager> tank_manager_;
    aizone::R4CoreSector                 core_sector_;
    aizone::OperationMode                op_mode_;

    // ── METRICS + TIMING ─────────────────────────────────
    aizone::AiZoneMetrics aizone_metrics_;
    int64_t               next_heartbeat_ms_;
    std::mutex            aizone_lock_;
};
