#pragma once

/**
 * Sovereign PEU — FlowStation C++ Bridge
 * 
 * Provides controlled C++ communication between FlowStation and Sovereign PEU.
 * PEU comes first — FlowStation must not acquire PEU enforcement authority
 * merely because the systems are connected.
 * 
 * Interface: shared/ directory (pin, session, audit.log, request files)
 */

#include <filesystem>
#include <string>
#include <vector>
#include <optional>
#include <chrono>
#include <mutex>
#include <fstream>
#include <nlohmann/json.hpp>

namespace flowstation {
namespace peu {

namespace fs = std::filesystem;
using json = nlohmann::json;

enum class PEUStatus {
    UNKNOWN,
    NOT_CONFIGURED,
    CONFIGURED,
    ACTIVE,
    DEGRADED,
    OFFLINE
};

struct PEUSession {
    bool active = false;
    std::chrono::system_clock::time_point expires_at{};
    std::string session_id;
    std::vector<std::string> permissions;
    
    bool is_valid() const {
        return active && std::chrono::system_clock::now() < expires_at;
    }
};

struct PEUAuditEntry {
    std::chrono::system_clock::time_point timestamp;
    std::string event_type;
    json details;
    std::string raw_line;
};

class PEUBridge {
public:
    explicit PEUBridge(const fs::path& repo_root);
    
    // ─── Status & Health ───
    PEUStatus get_status(bool force_refresh = false) const;
    PEUSession get_session();
    bool is_peu_operational() const;
    
    // ─── Evidence & Audit ───
    std::vector<PEUAuditEntry> get_audit_log(size_t limit = 100);
    size_t get_audit_count();
    
    // ─── PIN Management (Operator controlled) ───
    std::optional<std::string> read_pin();
    bool write_pin(const std::string& pin);
    
    // ─── PEU Control Requests (FlowStation requests, PEU decides) ───
    bool request_verification(const std::string& component, const std::string& level = "L4");
    bool request_recovery(const std::string& target, const std::string& reason);
    
    // ─── Pipeline State ───
    json get_pipeline_state();
    bool update_pipeline_state(const json& state);
    
private:
    fs::path repo_root_;
    fs::path shared_dir_;
    mutable std::mutex mutex_;
    mutable PEUStatus cached_status_{PEUStatus::UNKNOWN};
    mutable std::chrono::steady_clock::time_point cache_time_;
    static constexpr std::chrono::seconds cache_ttl_{2};
    
    void ensure_shared_dir();
    PEUStatus read_status_impl();
    PEUSession read_session_impl() const;
};

} // namespace peu
} // namespace flowstation
