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

// ── Sector IDs ──
enum class SectorId : uint8_t {
    EVOFUSE = 0,
    LOGIC_LOCK = 1,
    FLOW_CONTROL = 2,
    PASSPATROL = 3,
    SOVEREIGN_FUEL = 4,
    MISSION_STATION = 5
};

// ── Token Types ──
enum class TokenType : uint8_t {
    NONE = 0,
    FLEX = 1,
    UNDISPUTED = 2,
    OPERATOR = 3
};

// ── Withhold Actions ──
enum class WithholdAction : uint8_t {
    ALLOW = 0,
    DENY = 1,
    ESCALATE = 2
};

// ── Connection Identity ──
struct ConnectionIdentity {
    SectorId source_sector;
    SectorId destination_sector;
    uint32_t process_id;
    std::string session_id;
    uint64_t timestamp_ns;
    TokenType token;
    bool is_authenticated;
};

// ── Governance Policy ──
struct SectorPolicy {
    bool flex_enabled;
    bool flex_required;
    bool green_light_required;
    bool heartbeat_required;
};

// ── Governance Check Result ──
struct GovernanceCheckResult {
    bool allowed;
    std::string reason;
    bool requires_green_light;
};

// ── Governance Interface ──
class Governance {
public:
    virtual ~Governance() = default;

    // Check if a role is allowed to perform an action
    virtual GovernanceCheckResult check(const std::string& role, const std::string& action) = 0;

    // Check if autonomous industrial execution is allowed
    virtual bool autonomous_industrial_execution_allowed(const std::string& role) = 0;

    // Green Light management
    virtual bool grant_green_light(const std::string& role, const std::string& action) = 0;
    virtual bool revoke_green_light(const std::string& role) = 0;
    virtual bool green_light_granted() const = 0;
};

// ── Turf Control Interface ──
class TurfControl {
public:
    virtual ~TurfControl() = default;

    // Evaluate a connection request
    virtual WithholdAction evaluate(const ConnectionIdentity& conn) = 0;

    // Set sector policy
    virtual void set_sector_policy(SectorId sector, bool flex_enabled, bool flex_required, 
                                    bool green_light_required, bool heartbeat_required) = 0;

    // Get audit log
    virtual std::string get_audit_log() = 0;
};

// ── Factory Functions (Legacy) ──
std::unique_ptr<Governance> create_governance();
std::unique_ptr<TurfControl> create_turf_control(SectorId sector);

// ════════════════════════════════════════════════════════════════════════════════
// Real PEU Adapter Types (must be defined before PEUAdapter)
// ════════════════════════════════════════════════════════════════════════════════

enum class PEUAdapterType : uint8_t {
    STUB = 0,      // Simulated allow-list (test only)
    REAL = 1       // Connects to JudgeServer (production)
};

enum class PEUResult : uint8_t {
    AUTHORIZED      = 0,  // Real Green Light verified
    DENIED          = 1,  // Explicitly denied by Room 2
    UNAVAILABLE     = 2,  // JudgeServer unreachable
    INVALID         = 3,  // Malformed request/response, bad signature
    EXPIRED         = 4,  // Token or ruling expired
    REPLAYED        = 5,  // Ruling ID already used
    UNSUPPORTED     = 6,  // Operation not supported / mock adapter
    UNINITIALIZED   = 7   // PEU adapter not initialized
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

// ════════════════════════════════════════════════════════════════════════════════
// NEW PEU Adapter Interface
// ════════════════════════════════════════════════════════════════════════════════

class PEUAdapter {
public:
    virtual ~PEUAdapter() = default;

    // Authentication & Authorization
    virtual bool authenticate_operator(const std::string& credentials) = 0;
    virtual bool validate_undisputed_token(const std::string& token) = 0;
    virtual bool validate_flex_token(const std::string& token) = 0;
    virtual bool request_green_light(const std::string& operation, const std::string& justification) = 0;

    // Fuel & Energy Management
    virtual bool check_fuel_level(uint8_t sector_id) = 0;
    virtual bool consume_fuel(uint8_t sector_id, uint64_t amount) = 0;
    virtual uint64_t get_fuel_level(uint8_t sector_id) = 0;

    // ERM (Ecosystem Reactive Mesh) Interface
    virtual bool report_incident(uint8_t sector_id, const std::string& incident_type, const std::string& evidence) = 0;
    virtual bool request_warrant(const std::string& target, const std::string& evidence) = 0;
    virtual bool verify_warrant(const std::string& warrant_id) = 0;

    // Buzzkill / Buzzkill Integration
    virtual bool trigger_buzzkill(const std::string& target, const std::string& reason) = 0;
    virtual bool check_buzzkill_status(const std::string& target) = 0;

    // Unix Relay / Communication
    virtual bool send_to_room(uint8_t room_id, const std::string& message) = 0;
    virtual bool broadcast_alarm(const std::string& message) = 0;

    // Status & Monitoring
    virtual bool get_sector_status(uint8_t sector_id, std::string& status) = 0;
    virtual bool is_sector_healthy(uint8_t sector_id) = 0;

    // Scramble Boot / Recovery
    virtual bool initiate_scramble_boot() = 0;
    virtual bool verify_boot_integrity() = 0;

    // Shutdown
    virtual void shutdown() = 0;

    // Check if this is a real PEU adapter (connects to JudgeServer)
    virtual bool is_real_adapter() const { return false; }
    
    // Real PEU methods (return empty/error on STUB)
    virtual std::expected<RulingGrant, PEUResult> request_ruling(
        const std::string& operation,
        const std::string& session_id,
        const std::string& user_id,
        const std::string& payload_hash,
        const TokenBundle& tokens) {
        (void)operation; (void)session_id; (void)user_id; (void)payload_hash; (void)tokens;
        return std::unexpected(PEUResult::UNSUPPORTED);
    }
    
    virtual PEUResult verify_ruling(const RulingGrant& ruling, const std::string& payload_hash) {
        (void)ruling; (void)payload_hash;
        return PEUResult::UNSUPPORTED;
    }
};

// ════════════════════════════════════════════════════════════════════════════════
// Real PEU Adapter Implementation
// ════════════════════════════════════════════════════════════════════════════════

class PEUAdapterReal : public PEUAdapter {
public:
    explicit PEUAdapterReal(const std::string& judge_socket_path = "/tmp/sovereign/judge_python.sock",
                            const std::string& secret_key = "SOVEREIGN_JUDGE_MASTER_KEY_CHANGE_IN_PRODUCTION");
    ~PEUAdapterReal() override;

    // Override only the methods needed for real integration
    bool request_green_light(const std::string& operation, const std::string& justification) override;
    
    // Real PEU specific methods
    std::expected<RulingGrant, PEUResult> request_ruling(
        const std::string& operation,
        const std::string& session_id,
        const std::string& user_id,
        const std::string& payload_hash,
        const TokenBundle& tokens);
    
    PEUResult verify_ruling(const RulingGrant& ruling, const std::string& expected_payload_hash);
    
    bool is_connected() const;
    void set_tokens(const TokenBundle& tokens);
    void set_secret_key(const std::string& key);
    
    // Fuel & Energy Management (stubbed for now)
    bool check_fuel_level(uint8_t sector_id) override;
    bool consume_fuel(uint8_t sector_id, uint64_t amount) override;
    uint64_t get_fuel_level(uint8_t sector_id) override;

    // Other methods return false/stubbed
    bool authenticate_operator(const std::string& credentials) override;
    bool validate_undisputed_token(const std::string& token) override;
    bool validate_flex_token(const std::string& token) override;
    bool report_incident(uint8_t sector_id, const std::string& incident_type, const std::string& evidence) override;
    bool request_warrant(const std::string& target, const std::string& evidence) override;
    bool verify_warrant(const std::string& warrant_id) override;
    bool trigger_buzzkill(const std::string& target, const std::string& reason) override;
    bool check_buzzkill_status(const std::string& target) override;
    bool send_to_room(uint8_t room_id, const std::string& message) override;
    bool broadcast_alarm(const std::string& message) override;
    bool get_sector_status(uint8_t sector_id, std::string& status) override;
    bool is_sector_healthy(uint8_t sector_id) override;
    bool initiate_scramble_boot() override;
    bool verify_boot_integrity() override;
    void shutdown() override;

    bool is_real_adapter() const override { return true; }

private:
    std::string judge_socket_path_;
    std::string secret_key_;
    TokenBundle tokens_;
    mutable std::mutex mutex_;
    bool initialized_ = false;
    
    std::string hmac_sha256(const std::string& data) const;
    std::expected<RulingGrant, PEUResult> send_ruling_request(const std::string& json_request) const;
    bool verify_ruling_signature(const RulingGrant& ruling) const;
};

// ════════════════════════════════════════════════════════════════════════════════
// Factory Functions
// ════════════════════════════════════════════════════════════════════════════════

std::unique_ptr<Governance> create_governance();
std::unique_ptr<TurfControl> create_turf_control(SectorId sector);

std::unique_ptr<PEUAdapter> create_peu_adapter(PEUAdapterType type = PEUAdapterType::STUB,
                                               const std::string& judge_socket_path = "/tmp/sovereign/judge_python.sock",
                                               const std::string& secret_key = "SOVEREIGN_JUDGE_MASTER_KEY_CHANGE_IN_PRODUCTION");

std::unique_ptr<PEUAdapter> create_peu_adapter_stub();

std::unique_ptr<PEUAdapterReal> create_peu_adapter_real(
    const std::string& judge_socket_path = "/tmp/sovereign/judge_python.sock",
    const std::string& secret_key = "SOVEREIGN_JUDGE_MASTER_KEY_CHANGE_IN_PRODUCTION");

} // namespace peu