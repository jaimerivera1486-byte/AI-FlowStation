// PEU Adapter for AI-FlowStation Division 5
// Integrates Sovereign PEU (Division 1) components
// LEGACY INTERFACE - Kept for backward compatibility with existing tests

#pragma once

#include <cstdint>
#include <string>
#include <memory>
#include <vector>
#include <expected>

namespace peu {

// ═════════════════════════════════════════════════════════════════════════════════════════════════════════════════════════════════

enum class SectorId : uint8_t {
    EVOFUSE = 0,
    LOGIC_LOCK = 1,
    FLOW_CONTROL = 2,
    PASSPATROL = 3,
    SOVEREIGN_FUEL = 4,
    MISSION_STATION = 5
};

enum class TokenType : uint8_t {
    NONE = 0,
    FLEX = 1,
    UNDISPUTED = 2,
    OPERATOR = 3
};

enum class WithholdAction : uint8_t {
    ALLOW = 0,
    DENY = 1,
    ESCALATE = 2
};

struct ConnectionIdentity {
    SectorId source_sector;
    SectorId destination_sector;
    uint32_t process_id;
    std::string session_id;
    uint64_t timestamp_ns;
    TokenType token;
    bool is_authenticated;
};

struct SectorPolicy {
    bool flex_enabled;
    bool flex_required;
    bool green_light_required;
    bool heartbeat_required;
};

struct PolicyEntry {
    bool allowed;
    std::string reason;
    bool requires_green_light;
};

struct GovernanceCheckResult {
    bool allowed;
    std::string reason;
    bool requires_green_light;
};

class Governance {
public:
    virtual ~Governance() = default;
    virtual GovernanceCheckResult check(const std::string& role, const std::string& action) = 0;
    virtual bool autonomous_industrial_execution_allowed(const std::string& role) = 0;
    virtual bool grant_green_light(const std::string& role, const std::string& action) = 0;
    virtual bool revoke_green_light(const std::string& role) = 0;
    virtual bool green_light_granted() const = 0;
};

class TurfControl {
public:
    virtual ~TurfControl() = default;
    virtual WithholdAction evaluate(const ConnectionIdentity& conn) = 0;
    virtual void set_sector_policy(SectorId sector, bool flex_enabled, bool flex_required, 
                                    bool green_light_required, bool heartbeat_required) = 0;
    virtual std::string get_audit_log() = 0;
};

enum class PEUAdapterType : uint8_t {
    STUB = 0,      // Simulated allow-list (test only)
    REAL = 1       // Connects to JudgeServer (production)
};

enum class PEUResult : uint8_t {
    AUTHORIZED      = 0,
    DENIED          = 1,
    UNAVAILABLE     = 2,
    INVALID         = 3,
    EXPIRED         = 4,
    REPLAYED        = 5,
    UNSUPPORTED     = 6,
    UNINITIALIZED   = 7
};

struct RulingGrant {
    std::string ruling_id;
    std::string session_id;
    std::string user_id;
    bool coin_verified = false;
    bool flex_verified = false;
    bool factors_complete = false;
    std::string signature;
    uint64_t issued_at = 0;
    uint64_t expires_at = 0;
    std::string issued_by;
    int room = 0;
};

struct TokenBundle {
    std::string undisputed_token;
    std::string undisputed_signature;
    uint64_t undisputed_expires = 0;
    std::string flex_token;
    std::string flex_signature;
    uint64_t flex_expires = 0;
};

class PEUAdapter {
public:
    virtual ~PEUAdapter() = default;

    virtual bool authenticate_operator(const std::string& credentials) = 0;
    virtual bool validate_undisputed_token(const std::string& token) = 0;
    virtual bool validate_flex_token(const std::string& token) = 0;
    virtual bool request_green_light(const std::string& operation, const std::string& justification) = 0;

    virtual bool check_fuel_level(uint8_t sector_id) = 0;
    virtual bool consume_fuel(uint8_t sector_id, uint64_t amount) = 0;
    virtual uint64_t get_fuel_level(uint8_t sector_id) = 0;

    virtual bool report_incident(uint8_t sector_id, const std::string& incident_type, const std::string& evidence) = 0;
    virtual bool request_warrant(const std::string& target, const std::string& evidence) = 0;
    virtual bool verify_warrant(const std::string& warrant_id) = 0;

    virtual bool trigger_buzzkill(const std::string& target, const std::string& reason) = 0;
    virtual bool check_buzzkill_status(const std::string& target) = 0;

    virtual bool send_to_room(uint8_t room_id, const std::string& message) = 0;
    virtual bool broadcast_alarm(const std::string& message) = 0;

    virtual bool get_sector_status(uint8_t sector_id, std::string& status) = 0;
    virtual bool is_sector_healthy(uint8_t sector_id) = 0;

    virtual bool initiate_scramble_boot() = 0;
    virtual bool verify_boot_integrity() = 0;

    virtual void shutdown() = 0;

    virtual bool is_real_adapter() const { return false; }
    
    virtual std::expected<RulingGrant, PEUResult> request_ruling(
        const std::string& operation,
        const std::string& session_id,
        const std::string& user_id,
        const std::string& payload_hash,
        const TokenBundle& tokens) {
        (void)operation; (void)session_id; (void)user_id; (void)payload_hash; (void)tokens;
        return std::unexpected(PEUResult::UNSUPPORTED);
    }
    
    virtual PEUResult verify_ruling(const RulingGrant& ruling, const std::string& expected_payload_hash) {
        (void)ruling; (void)expected_payload_hash;
        return PEUResult::UNSUPPORTED;
    }
};

// Factory Functions
std::unique_ptr<Governance> create_governance();
std::unique_ptr<TurfControl> create_turf_control(SectorId sector);
std::unique_ptr<PEUAdapter> create_peu_adapter();
std::unique_ptr<PEUAdapter> create_peu_adapter_stub();
std::unique_ptr<PEUAdapter> create_peu_adapter(PEUAdapterType type,
                                               const std::string& judge_socket_path = "",
                                               const std::string& secret_key = "");

// Forward declaration for PEUAdapterReal
class PEUAdapterReal;

} // namespace peu

#include "peu/peu_adapter_real.hpp"

namespace peu {

std::unique_ptr<PEUAdapterReal> create_peu_adapter_real(
    const std::string& judge_socket_path = "/tmp/sovereign/judge_python.sock",
    const std::string& secret_key = "");

} // namespace peu
