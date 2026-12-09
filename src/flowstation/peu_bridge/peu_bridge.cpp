#include "peu_bridge.hpp"
#include <chrono>
#include <iostream>

namespace flowstation {
namespace peu {

PEUBridge::PEUBridge(const fs::path& repo_root)
    : repo_root_(fs::absolute(repo_root))
    , shared_dir_(repo_root_ / "shared") {
    ensure_shared_dir();
}

void PEUBridge::ensure_shared_dir() {
    std::lock_guard<std::mutex> lock(mutex_);
    if (!fs::exists(shared_dir_)) {
        fs::create_directories(shared_dir_);
    }
}

PEUStatus PEUBridge::get_status(bool force_refresh) const {
    std::lock_guard<std::mutex> lock(mutex_);
    
    auto now = std::chrono::steady_clock::now();
    if (!force_refresh && cached_status_ != PEUStatus::UNKNOWN &&
        (now - cache_time_) < cache_ttl_) {
        return cached_status_;
    }
    
    fs::path pin_file = shared_dir_ / ".pin";
    fs::path session_file = shared_dir_ / ".session";
    
    if (fs::exists(pin_file)) {
        PEUSession session = read_session_impl();
        cached_status_ = session.is_valid() ? PEUStatus::ACTIVE : PEUStatus::CONFIGURED;
    } else {
        cached_status_ = PEUStatus::NOT_CONFIGURED;
    }
    
    cache_time_ = std::chrono::steady_clock::now();
    return cached_status_;
}

PEUSession PEUBridge::read_session_impl() const {
    fs::path session_file = shared_dir_ / ".session";
    if (!fs::exists(session_file)) {
        return PEUSession{};
    }
    
    try {
        std::ifstream ifs(session_file);
        json data = json::parse(ifs);
        
        PEUSession session;
        session.active = data.value("active", false);
        session.session_id = data.value("session_id", "");
        session.permissions = data.value("permissions", std::vector<std::string>{});
        
        if (auto expires = data.find("expires_at"); expires != data.end()) {
            session.expires_at = std::chrono::system_clock::from_time_t(expires->get<int64_t>());
        }
        
        return session;
    } catch (const std::exception&) {
        return PEUSession{};
    }
}

PEUSession PEUBridge::get_session() {
    std::lock_guard<std::mutex> lock(mutex_);
    return read_session_impl();
}

bool PEUBridge::is_peu_operational() const {
    return get_status() == PEUStatus::ACTIVE;
}

std::vector<PEUAuditEntry> PEUBridge::get_audit_log(size_t limit) {
    std::lock_guard<std::mutex> lock(mutex_);
    std::vector<PEUAuditEntry> entries;
    
    fs::path audit_file = shared_dir_ / "audit.log";
    if (!fs::exists(audit_file)) {
        return entries;
    }
    
    try {
        std::ifstream ifs(audit_file);
        std::string line;
        std::vector<std::string> lines;
        
        while (std::getline(ifs, line)) {
            if (!line.empty()) lines.push_back(line);
        }
        
        size_t start = (lines.size() > limit) ? lines.size() - limit : 0;
        for (size_t i = start; i < lines.size(); ++i) {
            const auto& l = lines[i];
            if (l.empty()) continue;
            
            try {
                auto parts = json::parse("[" + l + "]"); // Try JSON array
                if (parts.is_array() && parts.size() >= 3) {
                    entries.push_back({
                        std::chrono::system_clock::from_time_t(parts[0].get<int64_t>()),
                        parts[1].get<std::string>(),
                        parts[2],
                        l
                    });
                    continue;
                }
            } catch (...) {}
            
            // Fallback: pipe-delimited format
            size_t p1 = l.find('|');
            size_t p2 = l.find('|', p1 + 1);
            if (p1 != std::string::npos && p2 != std::string::npos) {
                try {
                    entries.push_back({
                        std::chrono::system_clock::from_time_t(std::stoll(l.substr(0, p1))),
                        l.substr(p1 + 1, p2 - p1 - 1),
                        json::parse(l.substr(p2 + 1)),
                        l
                    });
                    continue;
                } catch (...) {}
            }
            
            // Raw fallback
            entries.push_back({
                std::chrono::system_clock::now(),
                "raw",
                {{"line", l}},
                l
            });
        }
    } catch (const std::exception&) {
        // Return empty on error
    }
    
    return entries;
}

size_t PEUBridge::get_audit_count() {
    std::lock_guard<std::mutex> lock(mutex_);
    fs::path audit_file = shared_dir_ / "audit.log";
    if (!fs::exists(audit_file)) return 0;
    
    try {
        std::ifstream ifs(audit_file);
        std::string line;
        size_t count = 0;
        while (std::getline(ifs, line)) {
            if (!line.empty()) ++count;
        }
        return count;
    } catch (...) {
        return 0;
    }
}

std::optional<std::string> PEUBridge::read_pin() {
    std::lock_guard<std::mutex> lock(mutex_);
    fs::path pin_file = shared_dir_ / ".pin";
    if (!fs::exists(pin_file)) return std::nullopt;
    
    try {
        std::ifstream ifs(pin_file);
        std::string pin;
        std::getline(ifs, pin);
        return pin;
    } catch (...) {
        return std::nullopt;
    }
}

bool PEUBridge::write_pin(const std::string& pin) {
    std::lock_guard<std::mutex> lock(mutex_);
    fs::path pin_file = shared_dir_ / ".pin";
    try {
        std::ofstream ofs(pin_file);
        ofs << pin;
        return true;
    } catch (...) {
        return false;
    }
}

bool PEUBridge::request_verification(const std::string& component, const std::string& level) {
    std::lock_guard<std::mutex> lock(mutex_);
    try {
        json request = {
            {"type", "verification_request"},
            {"component", component},
            {"level", level},
            {"requested_by", "flowstation"},
            {"timestamp", std::chrono::system_clock::to_time_t(std::chrono::system_clock::now())}
        };
        
        fs::path req_file = shared_dir_ / ("verification_req_" + 
            std::to_string(std::chrono::duration_cast<std::chrono::milliseconds>(
                std::chrono::system_clock::now().time_since_epoch()).count()) + ".json");
        
        std::ofstream ofs(req_file);
        ofs << request.dump(2);
        return true;
    } catch (...) {
        return false;
    }
}

bool PEUBridge::request_recovery(const std::string& target, const std::string& reason) {
    std::lock_guard<std::mutex> lock(mutex_);
    try {
        json request = {
            {"type", "recovery_request"},
            {"target", target},
            {"reason", reason},
            {"requested_by", "flowstation"},
            {"timestamp", std::chrono::system_clock::to_time_t(std::chrono::system_clock::now())}
        };
        
        fs::path req_file = shared_dir_ / ("recovery_req_" + 
            std::to_string(std::chrono::duration_cast<std::chrono::milliseconds>(
                std::chrono::system_clock::now().time_since_epoch()).count()) + ".json");
        
        std::ofstream ofs(req_file);
        ofs << request.dump(2);
        return true;
    } catch (...) {
        return false;
    }
}

json PEUBridge::get_pipeline_state() {
    std::lock_guard<std::mutex> lock(mutex_);
    fs::path state_file = shared_dir_ / "pipeline_state.json";
    if (!fs::exists(state_file)) return json{};
    
    try {
        std::ifstream ifs(state_file);
        return json::parse(ifs);
    } catch (...) {
        return json{};
    }
}

bool PEUBridge::update_pipeline_state(const json& state) {
    std::lock_guard<std::mutex> lock(mutex_);
    try {
        fs::path state_file = shared_dir_ / "pipeline_state.json";
        std::ofstream ofs(state_file);
        ofs << state.dump(2);
        return true;
    } catch (...) {
        return false;
    }
}

} // namespace peu
} // namespace flowstation
