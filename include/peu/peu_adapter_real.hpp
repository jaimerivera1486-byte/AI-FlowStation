// PEU Adapter Real Implementation for AI-FlowStation Division 5
// Connects to Sovereign PEU (Division 1) JudgeServer via Unix socket

#pragma once

#include "peu/peu_adapter.hpp"
#include <string>
#include <mutex>

namespace peu {

class PEUAdapterReal : public PEUAdapter {
public:
    explicit PEUAdapterReal(const std::string& judge_socket_path,
                            const std::string& secret_key);
    ~PEUAdapterReal() override;

    std::string hmac_sha256(const std::string& data) const;
    std::expected<RulingGrant, PEUResult> send_ruling_request(const std::string& json_request) const;
    bool verify_ruling_signature(const RulingGrant& ruling) const;
    std::expected<RulingGrant, PEUResult> request_ruling(
        const std::string& operation,
        const std::string& session_id,
        const std::string& user_id,
        const std::string& payload_hash,
        const TokenBundle& tokens);
    PEUResult verify_ruling(const RulingGrant& ruling, const std::string& expected_payload_hash);
    bool request_green_light(const std::string& operation, const std::string& justification) override;
    void set_tokens(const TokenBundle& tokens);
    void set_secret_key(const std::string& key);
    bool is_connected() const;

    // Methods that override base class virtual functions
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
    bool check_fuel_level(uint8_t sector_id) override;
    bool consume_fuel(uint8_t sector_id, uint64_t amount) override;
    uint64_t get_fuel_level(uint8_t sector_id) override;

private:
    std::string judge_socket_path_;
    std::string secret_key_;
    TokenBundle tokens_;
    mutable std::mutex mutex_;
    bool initialized_;
};

} // namespace peu