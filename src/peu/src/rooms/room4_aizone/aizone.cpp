#include "aizone.hpp"
#include "../burners/token.hpp"
#include "../burners/erm.hpp"
#include "../burners/buzzkill.hpp"
#include "../burners/fuel_flow.hpp"
#include "../burners/gate_stats.hpp"
#include "../burners/predator_gate.hpp"

#include <fstream>
#include <sstream>
#include <algorithm>
#include <random>
#include <arpa/inet.h>

// ═══════════════════════════════════════════════════════════
// TARGET REGISTRY
// ═══════════════════════════════════════════════════════════

namespace aizone {

void TargetRegistry::observe_connection(
    uint32_t           target_id,
    const std::string& target_ip,
    uint16_t           port,
    int64_t            now_ms)
{
    std::lock_guard<std::mutex> lock(registry_lock_);

    auto it = registry_.find(target_id);
    if (it == registry_.end()) {
        // New target — start GHOST
        IntelPackage intel{};
        intel.target_id           = target_id;
        intel.target_ip           = target_ip;
        intel.state               = TargetState::GHOST;
        intel.connection_count    = 1;
        intel.port_scan_score     = 0;
        intel.rapid_connect_score = 0;
        intel.protocol_anomaly    = 0;
        intel.first_seen_ms       = now_ms;
        intel.last_seen_ms        = now_ms;
        intel.painted_at_ms       = 0;
        intel.sniper_at_ms        = 0;
        intel.threat_score        = 0;
        intel.warrant_requested   = false;
        intel.sit_escalated       = false;

        intel.observed_ports.push_back(std::to_string(port));
        intel.evidence_log.push_back(
            "FIRST_SEEN:" + target_ip + ":" + std::to_string(port));

        registry_[target_id] = std::move(intel);
        return;
    }

    // Existing target — update behavioral metrics
    IntelPackage& intel = it->second;
    intel.connection_count++;
    intel.last_seen_ms = now_ms;

    // Port scan detection
    std::string port_str = std::to_string(port);
    bool new_port = std::find(intel.observed_ports.begin(),
                              intel.observed_ports.end(),
                              port_str) == intel.observed_ports.end();
    if (new_port) {
        intel.observed_ports.push_back(port_str);
        intel.port_scan_score++;

        if (intel.port_scan_score > PORT_SCAN_THRESHOLD) {
            add_evidence(target_id,
                "PORT_SCAN_DETECTED:unique_ports=" +
                std::to_string(intel.observed_ports.size()));
        }
    }

    // Rapid connection detection
    int64_t elapsed = now_ms - intel.first_seen_ms;
    if (elapsed > 0) {
        uint32_t cps = static_cast<uint32_t>(
            (intel.connection_count * 1000) / elapsed);
        if (cps > RAPID_CONNECT_THRESHOLD) {
            intel.rapid_connect_score++;
            add_evidence(target_id,
                "RAPID_CONNECT:" + std::to_string(cps) + "/sec");
        }
    }

    // Recalculate threat score
    intel.threat_score = calculate_threat_score(target_id);

    // Auto-paint if threshold crossed
    if (intel.state == TargetState::GHOST && should_paint(intel)) {
        intel.state         = TargetState::PAINTED;
        intel.painted_at_ms = now_ms;
        add_evidence(target_id,
            "AUTO_PAINTED:score=" + std::to_string(intel.threat_score));
    }
}

bool TargetRegistry::paint_target(
    uint32_t           target_id,
    const std::string& reason,
    int64_t            now_ms)
{
    std::lock_guard<std::mutex> lock(registry_lock_);

    auto it = registry_.find(target_id);
    if (it == registry_.end())                      return false;
    if (it->second.state != TargetState::GHOST)     return false;

    it->second.state         = TargetState::PAINTED;
    it->second.painted_at_ms = now_ms;
    add_evidence(target_id, "PAINTED:" + reason);
    return true;
}

bool TargetRegistry::arm_sniper(uint32_t target_id, int64_t now_ms) {
    std::lock_guard<std::mutex> lock(registry_lock_);

    auto it = registry_.find(target_id);
    if (it == registry_.end())                      return false;
    if (it->second.state != TargetState::PAINTED)   return false;

    it->second.state        = TargetState::SNIPER;
    it->second.sniper_at_ms = now_ms;
    add_evidence(target_id, "SNIPER_ARMED:warrant_received");
    return true;
}

const IntelPackage* TargetRegistry::get_intel(uint32_t target_id) const {
    std::lock_guard<std::mutex> lock(registry_lock_);
    auto it = registry_.find(target_id);
    return (it != registry_.end()) ? &it->second : nullptr;
}

std::vector<uint32_t> TargetRegistry::get_targets_in_state(
    TargetState state) const
{
    std::lock_guard<std::mutex> lock(registry_lock_);
    std::vector<uint32_t> out;
    for (const auto& p : registry_) {
        if (p.second.state == state) out.push_back(p.first);
    }
    return out;
}

uint16_t TargetRegistry::calculate_threat_score(uint32_t target_id) const {
    // Caller must hold registry_lock_
    auto it = registry_.find(target_id);
    if (it == registry_.end()) return 0;

    const IntelPackage& intel = it->second;
    uint32_t score = 0;

    if (intel.port_scan_score > PORT_SCAN_THRESHOLD)
        score += 50u * (intel.port_scan_score - PORT_SCAN_THRESHOLD);

    score += 30u * intel.rapid_connect_score;

    if (intel.connection_count > 100)
        score += (intel.connection_count - 100) / 10;

    score += 100u * intel.protocol_anomaly;

    return static_cast<uint16_t>((score > 1000) ? 1000 : score);
}

void TargetRegistry::clear_target(uint32_t target_id) {
    std::lock_guard<std::mutex> lock(registry_lock_);
    registry_.erase(target_id);
}

size_t TargetRegistry::ghost_count() const {
    std::lock_guard<std::mutex> lock(registry_lock_);
    size_t n = 0;
    for (const auto& p : registry_)
        if (p.second.state == TargetState::GHOST) n++;
    return n;
}

size_t TargetRegistry::painted_count() const {
    std::lock_guard<std::mutex> lock(registry_lock_);
    size_t n = 0;
    for (const auto& p : registry_)
        if (p.second.state == TargetState::PAINTED) n++;
    return n;
}

size_t TargetRegistry::sniper_count() const {
    std::lock_guard<std::mutex> lock(registry_lock_);
    size_t n = 0;
    for (const auto& p : registry_)
        if (p.second.state == TargetState::SNIPER) n++;
    return n;
}

void TargetRegistry::add_evidence(uint32_t target_id,
                                  const std::string& evidence) {
    // Caller must hold registry_lock_
    auto it = registry_.find(target_id);
    if (it != registry_.end())
        it->second.evidence_log.push_back(evidence);
}

bool TargetRegistry::should_paint(const IntelPackage& intel) const {
    return intel.threat_score >= PAINT_THRESHOLD;
}

// ═══════════════════════════════════════════════════════════
// AiZquaD INTERCEPT
// ═══════════════════════════════════════════════════════════

std::vector<std::pair<std::string, uint16_t>>
AiZquaDIntercept::scan_connections()
{
    std::vector<std::pair<std::string, uint16_t>> connections;

    // Read /proc/net/tcp directly — no subprocess, no shell
    std::ifstream proc_tcp("/proc/net/tcp");
    if (!proc_tcp.is_open()) return connections;

    std::string line;
    std::getline(proc_tcp, line); // Skip header row

    while (std::getline(proc_tcp, line)) {
        std::istringstream iss(line);
        std::string sl, local_addr, rem_addr;
        iss >> sl >> local_addr >> rem_addr;

        // Format: "HEXIP:HEXPORT"
        size_t colon = rem_addr.find(':');
        if (colon == std::string::npos) continue;

        std::string hex_ip   = rem_addr.substr(0, colon);
        std::string hex_port = rem_addr.substr(colon + 1);

        // Skip 0.0.0.0 and localhost
        if (hex_ip == "00000000" || hex_ip == "0100007F") continue;

        std::string ip  = hex_to_ip(hex_ip);
        uint16_t    port = hex_to_port(hex_port);

        if (!ip.empty() && port > 0)
            connections.push_back({ip, port});
    }

    return connections;
}

std::string AiZquaDIntercept::hex_to_ip(const std::string& hex_ip) const {
    if (hex_ip.length() != 8) return "";

    // /proc/net/tcp stores in little-endian hex
    uint32_t ip_num = static_cast<uint32_t>(std::stoul(hex_ip, nullptr, 16));

    struct in_addr addr;
    addr.s_addr = ip_num;

    char buf[INET_ADDRSTRLEN];
    if (inet_ntop(AF_INET, &addr, buf, INET_ADDRSTRLEN))
        return std::string(buf);

    return "";
}

uint16_t AiZquaDIntercept::hex_to_port(const std::string& hex_port) const {
    if (hex_port.empty()) return 0;
    try {
        return static_cast<uint16_t>(std::stoul(hex_port, nullptr, 16));
    } catch (...) {
        return 0;
    }
}

} // namespace aizone

// ═══════════════════════════════════════════════════════════
// ROOM 4 AIZONE — IMPLEMENTATION
// ═══════════════════════════════════════════════════════════

Room4AiZone::Room4AiZone(
    uint8_t              room_id,
    const std::string&   room_name,
    mesh::TokenEngine*   token_engine,
    mesh::FuelFlow*      fuel_flow,
    mesh::GateStats*     gate_stats,
    mesh::PredatorGate*  predator_gate)
    : RoomCore(room_id, room_name,
               token_engine, fuel_flow,
               gate_stats, predator_gate, false)
    , next_heartbeat_ms_(0)
{
    registry_  = std::make_unique<aizone::TargetRegistry>();
    intercept_ = std::make_unique<aizone::AiZquaDIntercept>();
    
    // Tank doctrine — wire judge callback
    tank_manager_ = std::make_unique<aizone::TankManager>(
        [this](uint32_t tid, uint64_t tank_id, int64_t now_ms) {
            this->engage_target(tid, now_ms);
        }
    );
    
    op_mode_ = aizone::OperationMode::NORMAL;
    
    // Initialize 8CV sector
    for (uint8_t i = 0; i < 8; i++) {
        core_sector_.core_active[i] = false;
        core_sector_.core_ops[i]    = 0;
    }
}

bool Room4AiZone::ignite_aizone(int64_t now_ms) {
    // Base ignition first — ERM, Buzzkill, ports
    if (!ignite(now_ms)) {
        log_aizone("BASE IGNITION FAILED", "FATAL");
        return false;
    }

    log_aizone("╔══════════════════════════════════════════╗");
    log_aizone("║  AIZONE — AiZquaD INTELLIGENCE ONLINE    ║");
    log_aizone("║  Ghost mode  : ACTIVE                    ║");
    log_aizone("║  Registry    : ARMED                     ║");
    log_aizone("║  Intercept   : /proc/net/tcp LIVE        ║");
    log_aizone("╚══════════════════════════════════════════╝");

    next_heartbeat_ms_ = calculate_next_heartbeat(now_ms);

    relay_to_room_zero("AIZONE_ONLINE:mode=GHOST");
    return true;
}

void Room4AiZone::ghost_scan(int64_t now_ms) {
    std::lock_guard<std::mutex> lock(aizone_lock_);

    log_aizone("GHOST SCAN — passive /proc/net/tcp observation");

    auto connections = intercept_->scan_connections();

    for (const auto& conn : connections) {
        const std::string& ip   = conn.first;
        uint16_t           port = conn.second;

        struct in_addr addr;
        if (inet_pton(AF_INET, ip.c_str(), &addr) == 1) {
            registry_->observe_connection(addr.s_addr, ip, port, now_ms);
            aizone_metrics_.connections_observed++;
        }
    }

    aizone_metrics_.last_scan_ms = now_ms;

    // Check for newly painted targets — relay to Room 0
    auto painted = registry_->get_targets_in_state(
        aizone::TargetState::PAINTED);

    if (!painted.empty()) {
        log_aizone("PAINTED TARGETS: " + std::to_string(painted.size()), "WARN");

        for (uint32_t tid : painted) {
            const aizone::IntelPackage* intel = registry_->get_intel(tid);
            if (intel && !intel->warrant_requested) {
                relay_to_room_zero(
                    "TARGET_PAINTED:id=" + std::to_string(tid) +
                    ":score="            + std::to_string(intel->threat_score) +
                    ":ip="               + intel->target_ip);
            }
        }
    }
}

void Room4AiZone::observe_connection(
    uint32_t           target_id,
    const std::string& target_ip,
    uint16_t           port,
    int64_t            now_ms)
{
    registry_->observe_connection(target_id, target_ip, port, now_ms);
}

void Room4AiZone::paint_target(
    uint32_t           target_id,
    const std::string& reason,
    int64_t            now_ms)
{
    if (registry_->paint_target(target_id, reason, now_ms)) {
        log_aizone("TARGET PAINTED: " + std::to_string(target_id) +
                  " — " + reason, "WARN");

        aizone_metrics_.targets_painted++;

        relay_to_room_zero(
            "TARGET_PAINTED:id="     + std::to_string(target_id) +
            ":reason="               + reason);
    }
}

void Room4AiZone::receive_sniper_warrant(uint32_t target_id, int64_t now_ms) {
    if (registry_->arm_sniper(target_id, now_ms)) {
        log_aizone("SNIPER ARMED: target=" + std::to_string(target_id),
                  "CRITICAL");

        aizone_metrics_.warrants_received++;

        relay_to_room_zero("SNIPER_ARMED:id=" + std::to_string(target_id));
    }
}

mesh::BuzzResult Room4AiZone::engage_target(
    uint32_t target_id,
    int64_t  now_ms)
{
    const aizone::IntelPackage* intel = registry_->get_intel(target_id);
    if (!intel) {
        log_aizone("ENGAGE FAILED: target not in registry", "ERROR");
        return mesh::BuzzResult::DENIED;
    }

    if (intel->state != aizone::TargetState::SNIPER) {
        log_aizone("ENGAGE DENIED: target not in SNIPER state "
                  "(current=" + std::to_string(
                      static_cast<uint8_t>(intel->state)) + ")", "WARN");
        return mesh::BuzzResult::NO_WARRANT;
    }

    log_aizone("ENGAGING: target=" + std::to_string(target_id) +
              " score="  + std::to_string(intel->threat_score), "CRITICAL");

    // Build evidence string from intel package
    std::string evidence =
        "AIZONE:score="       + std::to_string(intel->threat_score)  +
        ";connections="       + std::to_string(intel->connection_count) +
        ";unique_ports="      + std::to_string(intel->observed_ports.size()) +
        ";port_scan_score="   + std::to_string(intel->port_scan_score) +
        ";rapid_conn_score="  + std::to_string(intel->rapid_connect_score);

    mesh::BuzzResult result = zap_zero_tolerance(
        target_id,
        mesh::IncidentType::MESH_PROBE,
        evidence.c_str(),
        now_ms
    );

    if (result == mesh::BuzzResult::OK) {
        log_aizone("TARGET ELIMINATED: " + std::to_string(target_id));
        aizone_metrics_.engagements_executed++;
        registry_->clear_target(target_id);
    }

    relay_to_room_zero(
        "ENGAGEMENT:id="     + std::to_string(target_id) +
        ":result="           + std::to_string(
            static_cast<uint8_t>(result)));

    return result;
}

void Room4AiZone::escalate_to_sit(
    uint32_t           target_id,
    const std::string& reason,
    int64_t            now_ms)
{
    log_aizone("ESCALATE → SIT: target=" + std::to_string(target_id) +
              " reason=" + reason, "CRITICAL");

    aizone_metrics_.sit_escalations++;

    relay_to_room_zero(
        "ESCALATE_SIT:id="  + std::to_string(target_id) +
        ":reason="           + reason);
}

void Room4AiZone::handle_room3_command(
    const std::string& directive,
    int64_t            now_ms)
{
    log_aizone("R3 COMMAND: " + directive, "WARN");

    // No-param commands handled before colon parsing
    if (directive == "SCAN") {
        ghost_scan(now_ms);
        return;
    }
    if (directive == "LOCK") {
        lock_room();
        return;
    }

    // Format: "ACTION:target_id" or "ACTION:target_id:param"
    size_t c1 = directive.find(":");
    if (c1 == std::string::npos) {
        log_aizone("MALFORMED R3 COMMAND: " + directive, "ERROR");
        return;
    }

    std::string action = directive.substr(0, c1);
    std::string rest   = directive.substr(c1 + 1);

    if (action == "SCAN") {
        ghost_scan(now_ms);

    } else if (action == "LOCK") {
        lock_room();

    } else if (action == "PAINT") {
        size_t c2 = rest.find(':');
        if (c2 != std::string::npos) {
            uint32_t    tid    = std::stoul(rest.substr(0, c2));
            std::string reason = rest.substr(c2 + 1);
            paint_target(tid, "R3_CMD:" + reason, now_ms);
        }

    } else if (action == "SNIPER") {
        uint32_t tid = std::stoul(rest);
        receive_sniper_warrant(tid, now_ms);

    } else if (action == "ENGAGE") {
        uint32_t tid = std::stoul(rest);
        engage_target(tid, now_ms);

    } else if (action == "ESCALATE_SIT") {
        size_t c2 = rest.find(':');
        if (c2 != std::string::npos) {
            uint32_t    tid    = std::stoul(rest.substr(0, c2));
            std::string reason = rest.substr(c2 + 1);
            escalate_to_sit(tid, reason, now_ms);
        }

    } else {
        log_aizone("UNKNOWN R3 ACTION: " + action, "WARN");
    }
}

void Room4AiZone::ghost_heartbeat(int64_t now_ms) {
    if (now_ms < next_heartbeat_ms_) return;

    log_aizone("GHOST HEARTBEAT — stealth pulse");

    ghost_scan(now_ms);

    relay_to_room_zero(
        "AIZONE_HB:"
        "ghost="   + std::to_string(registry_->ghost_count())   +
        ";painted=" + std::to_string(registry_->painted_count()) +
        ";sniper="  + std::to_string(registry_->sniper_count()));

    next_heartbeat_ms_ = calculate_next_heartbeat(now_ms);
}

int64_t Room4AiZone::calculate_next_heartbeat(int64_t now_ms) {
    // 800ms–2400ms jitter — prevents timing fingerprinting
    static std::mt19937 rng{std::random_device{}()};
    static std::uniform_int_distribution<int64_t> dist(800, 2400);
    return now_ms + dist(rng);
}

void Room4AiZone::log_aizone(
    const std::string& msg,
    const std::string& level)
{
    auto now = std::chrono::duration_cast<std::chrono::milliseconds>(
        std::chrono::system_clock::now().time_since_epoch()
    ).count();

    std::cout
        << "[R4:AIZONE]"
        << " [" << now   << "]"
        << " [" << level << "] "
        << msg << "\n";
}

// ═══════════════════════════════════════════════════════════
// ROOM 4 — TANK DOCTRINE METHODS
// Fused in — all existing methods untouched above
// ═══════════════════════════════════════════════════════════

#include "tank_doctrine.hpp"

uint64_t Room4AiZone::deploy_tank(uint32_t             target_id,
                                  const std::string&   target_ip,
                                  uint16_t             port,
                                  aizone::HostileLevel level,
                                  int64_t              now_ms)
{
    core_sector_.mark_op(2); // Core 2: Tank deploy

    uint64_t tid = tank_manager_->deploy_tank(
        target_id, target_ip, port, level, now_ms);

    log_aizone("TANK DEPLOYED: id="  + std::to_string(tid) +
               " target="            + target_ip +
               ":" + std::to_string(port), "WARN");

    relay_to_room_zero(
        "TANK_DEPLOYED:tank="  + std::to_string(tid) +
        ":target="             + std::to_string(target_id) +
        ":port="               + std::to_string(port));

    return tid;
}

bool Room4AiZone::follow_port_hop(uint32_t target_id,
                                  uint16_t new_port,
                                  int64_t  now_ms)
{
    core_sector_.mark_op(5); // Core 5: Port hop follower

    auto tanks = tank_manager_->get_active_tanks(target_id);
    if (tanks.empty()) return false;

    bool moved = false;
    for (const auto* t : tanks) {
        if (tank_manager_->move_tank(t->tank_id, new_port, now_ms)) {
            moved = true;
            log_aizone("PORT HOP FOLLOWED: tank=" +
                       std::to_string(t->tank_id) +
                       " → port " + std::to_string(new_port), "WARN");
        }
    }

    relay_to_room_zero(
        "PORT_HOP:target=" + std::to_string(target_id) +
        ":port="           + std::to_string(new_port));

    return moved;
}

void Room4AiZone::receive_cookie_report(
    const aizone::CookieAnomalyReport& report,
    int64_t now_ms)
{
    core_sector_.mark_op(3); // Core 3: CookieMonster

    bool hot_zone = tank_manager_->process_cookie_report(report, now_ms);

    log_aizone("COOKIE ANOMALY: " + report.anomaly_type +
               " target="         + report.target_ip +
               " severity="       + std::to_string(report.severity), "WARN");

    // 3-PINCH RULE → HOT ZONE
    if (hot_zone) {
        uint8_t pinches = tank_manager_->get_pinch_count(report.target_id);
        
        log_aizone("HOT ZONE DECLARED: target=" +
                   std::to_string(report.target_id) +
                   " pinches=" + std::to_string(pinches), "CRITICAL");

        // Auto-deploy tank on hot zone
        deploy_tank(report.target_id, report.target_ip,
                    443, aizone::HostileLevel::HIGH, now_ms);

        // Enable flasher on all tanks for this target
        auto tanks = tank_manager_->get_active_tanks(report.target_id);
        for (const auto* t : tanks) {
            tank_manager_->set_flasher(t->tank_id, true);
            
            // Fire immediately — NOISE weapon
            auto flash = tank_manager_->fire_flasher(t->tank_id, now_ms);
            if (flash) {
                log_aizone("FLASH FIRED: " + flash->fake_ip +
                           " timelock=" + flash->timelock, "WARN");
            }
        }

        relay_to_room_zero(
            "HOT_ZONE:target=" + std::to_string(report.target_id) +
            ":pinches="        + std::to_string(pinches));

        // 10-PINCH RULE → WAR MODE
        if (pinches >= 10) {
            op_mode_ = aizone::OperationMode::WAR;
            log_aizone("WAR MODE ACTIVATED: target=" +
                       std::to_string(report.target_id), "CRITICAL");
            
            relay_to_room_zero(
                "WAR_MODE:target=" + std::to_string(report.target_id));
        }
    }

    relay_to_room_zero(
        "COOKIE_ANOMALY:target=" + std::to_string(report.target_id) +
        ":type="                 + report.anomaly_type +
        ":severity="             + std::to_string(report.severity));
}

void Room4AiZone::receive_judge_green_light(uint32_t target_id,
                                            uint64_t tank_id,
                                            int64_t  now_ms)
{
    core_sector_.mark_op(6); // Core 6: Judge relay

    log_aizone("JUDGE GREEN LIGHT: target=" +
               std::to_string(target_id) +
               " tank=" + std::to_string(tank_id), "CRITICAL");

    // GREEN LIGHT = ZAP + DROP immediately
    // engage_target fires zap_zero_tolerance
    mesh::BuzzResult result = engage_target(target_id, now_ms);

    if (result == mesh::BuzzResult::OK) {
        log_aizone("TARGET ELIMINATED: " + std::to_string(target_id) +
                   " — warrant executed", "CRITICAL");
    }

    // Redeploy safety net tank regardless
    uint64_t new_tank = tank_manager_->redeploy_tank(tank_id, now_ms);
    
    log_aizone("SAFETY NET DEPLOYED: tank=" +
               std::to_string(new_tank), "WARN");

    relay_to_room_zero(
        "GREEN_LIGHT_EXECUTED:target=" + std::to_string(target_id) +
        ":result="                     + std::to_string(
            static_cast<uint8_t>(result)) +
        ":safety_net="                 + std::to_string(new_tank));
}

void Room4AiZone::set_flasher(uint64_t tank_id, bool enabled) {
    core_sector_.mark_op(4); // Core 4: Flasher
    tank_manager_->set_flasher(tank_id, enabled);
    
    log_aizone("FLASHER " + std::string(enabled ? "ON" : "OFF") +
               ": tank=" + std::to_string(tank_id));
}

void Room4AiZone::print_threat_history(uint32_t target_id) const {
    auto history = tank_manager_->get_threat_history(target_id);
    
    std::cout << "\n╔═══════════════════════════════════════════════════╗\n";
    std::cout << "║  THREAT HISTORY — Target " << target_id << "\n";
    std::cout << "╠═══════════════════════════════════════════════════╣\n";
    
    for (const auto& evt : history) {
        std::cout << "║  [" << evt.timestamp_ms << "] "
                  << evt.event_type << "\n"
                  << "║    " << evt.from_port << " → " << evt.to_port
                  << " | +" << evt.score_delta << "\n"
                  << "║    " << evt.detail << "\n";
    }
    
    std::cout << "╚═══════════════════════════════════════════════════╝\n";
}

void Room4AiZone::set_operation_mode(aizone::OperationMode mode) {
    op_mode_ = mode;
    log_aizone("OPERATION MODE: " +
               std::string(mode == aizone::OperationMode::WAR ? 
                          "WAR" : "NORMAL"), "WARN");
}

aizone::OperationMode Room4AiZone::get_operation_mode() const {
    return op_mode_;
}

size_t Room4AiZone::active_tank_count() const {
    return tank_manager_->active_tank_count();
}

size_t Room4AiZone::expired_tank_count() const {
    return tank_manager_->expired_tank_count();
}
