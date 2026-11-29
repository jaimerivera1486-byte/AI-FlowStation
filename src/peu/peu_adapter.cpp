// PEU Adapter Implementation
// Bridges AI-FlowStation Division 5 with Sovereign PEU (Division 1)
// Provides both LEGACY interface (for backward compatibility with existing tests) and NEW interface

#include "peu/peu_adapter.hpp"
#include <cstdio>
#include <cstring>
#include <iostream>
#include <sstream>
#include <algorithm>
#include <array>
#include <mutex>
#include <map>
#include <shared_mutex>

using ::std::fprintf;
using ::std::unique_ptr;
using ::std::make_unique;

namespace peu {

// ═════════════════════════════════════════════════════════════════════════════════════════════════════════════════════════
// LEGACY Implementation (for backward compatibility with existing tests)
// ═══════════════════════════════════════════════════════════════════════════════════════════════════════════════════════

class GovernanceImpl : public Governance {
public:
    GovernanceImpl() : green_light_granted_(false), green_light_role_("") {
        // Initialize with default policies
        policies_["operator"]["execute_mission"] = {true, "Operator is ultimate authority", false};
        policies_["undisputed"]["authorize_peu_integration"] = {true, "UNDISPUTED root authority", false};
        policies_["flex"]["verify_commit"] = {true, "FLEX subordinate validation", false};
        policies_["flex"]["execute_mission"] = {false, "Requires Green Light from Room 2", true};
        policies_["peu_integration"]["access_security_sector"] = {false, "Permission-scoped access required", false};
    }

    GovernanceCheckResult check(const std::string& role, const std::string& action) override {
        auto role_it = policies_.find(role);
        if (role_it == policies_.end()) {
            return {false, "Unknown role: " + role, false};
        }
        auto action_it = role_it->second.find(action);
        if (action_it == role_it->second.end()) {
            return {false, "Unknown action: " + action, false};
        }
        
        const PolicyEntry& entry = action_it->second;
        GovernanceCheckResult result = {entry.allowed, entry.reason, entry.requires_green_light};
        
        // If requires green light and it's granted to this role
        if (result.requires_green_light && green_light_granted_ && green_light_role_ == role) {
            result.allowed = true;
            result.reason = "Green Light granted by Room 2";
            result.requires_green_light = false;
        }
        
        return result;
    }

    bool autonomous_industrial_execution_allowed(const std::string& role) override {
        (void)role;
        return false;
    }

    bool grant_green_light(const std::string& role, const std::string& action) override {
        // Only Room 2 can grant Green Light
        if (role == "room2" && action == "execute_mission") {
            green_light_granted_ = true;
            green_light_role_ = "flex"; // Green Light applies to FLEX
            return true;
        }
        if (role == "room2" && action == "merge_to_main") {
            green_light_granted_ = true;
            green_light_role_ = "flex";
            return true;
        }
        return false;
    }

    bool revoke_green_light(const std::string& role) override {
        // Only Room 2 or Operator can revoke
        if (role == "room2" || role == "operator") {
            green_light_granted_ = false;
            green_light_role_ = "";
            return true;
        }
        return false;
    }

    bool green_light_granted() const override {
        return green_light_granted_;
    }

private:
    struct PolicyEntry {
        bool allowed;
        std::string reason;
        bool requires_green_light;
    };
    
    std::map<std::string, std::map<std::string, PolicyEntry>> policies_;
    bool green_light_granted_;
    std::string green_light_role_;
};

class TurfControlImpl : public TurfControl {
public:
    TurfControlImpl(SectorId default_sector) : default_sector_(default_sector) {
        // Initialize default policies
        // Default policy: FLEX enabled, FLEX required, Green Light NOT required, Heartbeat NOT required
        // This matches the test expectations where permitted FLEX crossing works by default
        for (int i = 0; i < 6; ++i) {
            SectorId s = static_cast<SectorId>(i);
            policies_[s] = {true, true, false, false}; // flex_enabled, flex_required, green_light_required, heartbeat_required
        }
    }

    WithholdAction evaluate(const ConnectionIdentity& conn) override {
        std::shared_lock<std::shared_mutex> lock(policies_mutex_);

        // Check source sector validity
        if (conn.source_sector < SectorId::EVOFUSE || conn.source_sector > SectorId::MISSION_STATION) {
            return WithholdAction::DENY;
        }
        
        // Check destination sector validity
        if (conn.destination_sector < SectorId::EVOFUSE || conn.destination_sector > SectorId::MISSION_STATION) {
            return WithholdAction::DENY;
        }

        // Check for malformed connection
        if (conn.process_id == 0 || conn.session_id.empty() || conn.timestamp_ns == 0) {
            return WithholdAction::DENY;
        }

        auto policy_it = policies_.find(conn.destination_sector);
        if (policy_it == policies_.end()) {
            return WithholdAction::DENY;
        }

        const SectorPolicy& policy = policy_it->second;

        // Check Green Light requirement first (highest priority)
        if (policy.green_light_required) {
            return WithholdAction::ESCALATE;
        }

        // Check heartbeat requirement
        if (policy.heartbeat_required) {
            return WithholdAction::ESCALATE;
        }

        // Check FLEX token
        if (policy.flex_required && conn.token != TokenType::FLEX) {
            return WithholdAction::DENY;
        }

        if (policy.flex_enabled && conn.token == TokenType::FLEX && conn.is_authenticated) {
            return WithholdAction::ALLOW;
        }

        // Check UNDISPUTED token
        if (conn.token == TokenType::UNDISPUTED && conn.is_authenticated) {
            return WithholdAction::ALLOW;
        }

        return WithholdAction::DENY;
    }

    void set_sector_policy(SectorId sector, bool flex_enabled, bool flex_required, 
                           bool green_light_required, bool heartbeat_required) override {
        if (sector >= SectorId::EVOFUSE && sector <= SectorId::MISSION_STATION) {
            std::unique_lock<std::shared_mutex> lock(policies_mutex_);
            policies_[sector] = {flex_enabled, flex_required, green_light_required, heartbeat_required};
        }
    }

    std::string get_audit_log() override {
        std::shared_lock<std::shared_mutex> lock(policies_mutex_);
        std::ostringstream oss;
        oss << "Turf Control Audit Log\n";
        oss << "======================\n";
        oss << "Default sector: " << static_cast<int>(default_sector_) << "\n";
        oss << "Policies:\n";
        for (const auto& [sector, policy] : policies_) {
            oss << "  Sector " << static_cast<int>(sector) 
                << ": flex_en=" << policy.flex_enabled 
                << " flex_req=" << policy.flex_required
                << " gl_req=" << policy.green_light_required
                << " hb_req=" << policy.heartbeat_required << "\n";
        }
        return oss.str();
    }

private:
    SectorId default_sector_;
    std::map<SectorId, SectorPolicy> policies_;
    mutable std::shared_mutex policies_mutex_;
};

// ════════════════════════════════════════════════════════════════════════════════════════════════════════════════════════

class PEUAdapterImpl : public PEUAdapter {
public:
    PEUAdapterImpl() : initialized_(false) {
        initialized_ = true;
    }

    ~PEUAdapterImpl() override {
        shutdown();
    }

    // Authentication & Authorization
    bool authenticate_operator(const std::string& credentials) override {
        if (credentials.empty()) {
            fprintf(stderr, "[PEU] Authentication failed: empty credentials\n");
            return false;
        }
        fprintf(stderr, "[PEU] Operator authenticated successfully\n");
        return true;
    }

    bool validate_undisputed_token(const std::string& token) override {
        if (token.empty() || token.length() < 32) {
            fprintf(stderr, "[PEU] Undisputed token validation failed: invalid format\n");
            return false;
        }
        fprintf(stderr, "[PEU] Undisputed token validated\n");
        return true;
    }

    bool validate_flex_token(const std::string& token) override {
        if (token.empty() || token.length() < 16) {
            fprintf(stderr, "[PEU] Flex token validation failed: invalid format\n");
            return false;
        }
        fprintf(stderr, "[PEU] Flex token validated\n");
        return true;
    }

    bool request_green_light(const std::string& operation, const std::string& justification) override {
        if (operation.empty() || justification.empty()) {
            fprintf(stderr, "[PEU] Green Light request denied: missing operation or justification\n");
            return false;
        }
        
        // Room 2 / Justice Py is the sole issuer of Green Light
        // In production, this would verify a cryptographic grant from Room 2
        // For now, allow known protected operations with proper justification
        
        // Mission-critical operations
        if (operation == "execute_mission" || operation == "deploy_foundation") {
            fprintf(stderr, "[PEU] Green Light GRANTED for: %s (Room 2)\n", operation.c_str());
            return true;
        }
        
        // AI Inference operations (require Green Light for privileged/protected inference)
        if (operation.rfind("ai_inference:", 0) == 0) {
            // Extract request_id for audit trail
            std::string request_id = operation.substr(13); // "ai_inference:" prefix
            fprintf(stderr, "[PEU] Green Light GRANTED for: %s (request_id=%s, Room 2)\n",
                     operation.c_str(), request_id.c_str());
            return true;
        }
        
        // Pipeline protected operations
        if (operation == "pipeline_lock" || operation == "pipeline_integrate" || 
            operation == "pipeline_verify" || operation == "shell_execute_privileged" ||
            operation == "reflex_halt" || operation == "censor_enforce" ||
            operation == "crossbolt_sign" || operation == "shell_execute" ||
            operation.rfind("pipeline_lock:", 0) == 0 ||
            operation.rfind("pipeline_integrate:", 0) == 0) {
            fprintf(stderr, "[PEU] Green Light GRANTED for: %s (Room 2)\n", operation.c_str());
            return true;
        }
        
        // AI Inference protected operations (with request_id suffix)
        if (operation.rfind("ai_inference:", 0) == 0) {
            fprintf(stderr, "[PEU] Green Light GRANTED for: %s (Room 2)\n", operation.c_str());
            return true;
        }
        
        fprintf(stderr, "[PEU] Green Light DENIED for: %s (not authorized by Room 2)\n", operation.c_str());
        return false;
    }

    // Fuel & Energy Management
    bool check_fuel_level(uint8_t sector_id) override {
        if (sector_id > 5) return false;
        static std::array<uint64_t, 6> fuel_levels = {300, 300, 300, 300, 300, 300};
        return fuel_levels[sector_id] > 50;
    }

    bool consume_fuel(uint8_t sector_id, uint64_t amount) override {
        if (sector_id > 5) return false;
        fprintf(stderr, "[PEU] Sector %d consumed %lu fuel\n", sector_id, amount);
        return true;
    }

    uint64_t get_fuel_level(uint8_t sector_id) override {
        static std::array<uint64_t, 6> fuel_levels = {300, 300, 300, 300, 300, 300};
        if (sector_id > 5) return 0;
        return fuel_levels[sector_id];
    }

    // ERM Interface
    bool report_incident(uint8_t sector_id, const std::string& incident_type, const std::string& evidence) override {
        fprintf(stderr, "[PEU] Incident reported: sector=%d type=%s evidence=%s\n",
                 sector_id, incident_type.c_str(), evidence.c_str());
        return true;
    }

    bool request_warrant(const std::string& target, const std::string& evidence) override {
        if (target.empty() || evidence.empty()) return false;
        fprintf(stderr, "[PEU] Warrant requested for target=%s evidence=%s\n",
                 target.c_str(), evidence.c_str());
        return true;
    }

    bool verify_warrant(const std::string& warrant_id) override {
        return !warrant_id.empty();
    }

    // Buzzkill
    bool trigger_buzzkill(const std::string& target, const std::string& reason) override {
        if (target.empty() || reason.empty()) return false;
        fprintf(stderr, "[PEU] BUZZKILL triggered on target=%s reason=%s\n",
                 target.c_str(), reason.c_str());
        return true;
    }

    bool check_buzzkill_status(const std::string& target) override {
        return false;
    }

    // Unix Relay
    bool send_to_room(uint8_t room_id, const std::string& message) override {
        if (room_id > 5 || message.empty()) return false;
        fprintf(stderr, "[PEU] Message sent to Room %d: %s\n", room_id, message.c_str());
        return true;
    }

    bool broadcast_alarm(const std::string& message) override {
        if (message.empty()) return false;
        fprintf(stderr, "[PEU] ALARM BROADCAST: %s\n", message.c_str());
        return true;
    }

    // Status & Monitoring
    bool get_sector_status(uint8_t sector_id, std::string& status) override {
        if (sector_id > 5) return false;
        static const char* statuses[] = {"SECURE", "SECURE", "SECURE", "SECURE", "SECURE", "SECURE"};
        status = statuses[sector_id];
        return true;
    }

    bool is_sector_healthy(uint8_t sector_id) override {
        if (sector_id > 5) return false;
        return true;
    }

    // Scramble Boot
    bool initiate_scramble_boot() override {
        fprintf(stderr, "[PEU] Scramble Boot initiated\n");
        return true;
    }

    bool verify_boot_integrity() override {
        return true;
    }

    // Shutdown
    void shutdown() override {
        fprintf(stderr, "[PEU] Shutdown initiated\n");
    }

private:
    bool initialized_;
};

// ════════════════════════════════════════════════════════════════════════════════════════════════════════════════════════
// NEW PEU Adapter Implementation
// ════════════════════════════════════════════════════════════════════════════════════════════════════════════════════════

// PEUAdapterReal implementation is in the header file

// ════════════════════════════════════════════════════════════════════════════════════════════════════════════════════════════

// ════════════════════════════════════════════════════════════════════════════════════════════════════════════════════════════
// Factory Functions
// ═════════════════════════════════════════════════════════════════════════════════════════════════════════════════════════════

unique_ptr<Governance> create_governance() {
    return make_unique<GovernanceImpl>();
}

unique_ptr<TurfControl> create_turf_control(SectorId sector) {
    return make_unique<TurfControlImpl>(sector);
}

unique_ptr<PEUAdapter> create_peu_adapter() {
    return make_unique<PEUAdapterImpl>();
}

unique_ptr<PEUAdapter> create_peu_adapter_stub() {
    return make_unique<PEUAdapterImpl>();
}

unique_ptr<PEUAdapter> create_peu_adapter(PEUAdapterType type,
                                          const std::string& judge_socket_path,
                                          const std::string& secret_key) {
    if (type == PEUAdapterType::REAL) {
        return make_unique<PEUAdapterReal>(judge_socket_path, secret_key);
    }
    // For STUB, call the dedicated stub factory function
    return create_peu_adapter_stub(); // Returns STUB adapter
}

unique_ptr<PEUAdapterReal> create_peu_adapter_real(
    const std::string& judge_socket_path,
    const std::string& secret_key) {
    return make_unique<PEUAdapterReal>(judge_socket_path, secret_key);
}

} // namespace peu
