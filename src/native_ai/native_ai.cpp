#include "native_ai/native_ai.hpp"
#include <cstdio>
#include <chrono>
#include <string>

namespace native_ai {

NativeAIDesk::NativeAIDesk(const std::string& desk_name)
    : desk_name_(desk_name), session_active_(false), tokens_used_(0), token_budget_(200000) {}

NativeAIDesk::~NativeAIDesk() {
    if (session_active_) {
        clock_out();
    }
}

bool NativeAIDesk::clock_in(const std::string& operator_id,
                             const std::vector<std::string>& approved_surfaces) {
    if (session_active_) {
        return false;
    }
    session_id_ = "session_" + std::to_string(std::chrono::duration_cast<std::chrono::milliseconds>(
        std::chrono::system_clock::now().time_since_epoch()).count());
    operator_id_ = operator_id;
    approved_surfaces_ = approved_surfaces;
    session_active_ = true;
    tokens_used_ = 0;
    started_at_ = std::chrono::system_clock::now();
    expires_at_ = started_at_ + std::chrono::hours(8); // 8-hour session
    std::printf("[NATIVE_AI] Desk %s clocked in — operator %s — 8h session\n",
                desk_name_.c_str(), operator_id.c_str());
    return true;
}

bool NativeAIDesk::clock_out() {
    if (!session_active_) {
        return false;
    }
    session_active_ = false;
    std::printf("[NATIVE_AI] Desk %s clocked out — tokens used: %lu/%lu\n",
                desk_name_.c_str(), tokens_used_, token_budget_);
    return true;
}

bool NativeAIDesk::is_session_active() const {
    return session_active_;
}

bool NativeAIDesk::is_surface_approved(const std::string& surface) const {
    for (const auto& s : approved_surfaces_) {
        if (s == surface) return true;
    }
    return false;
}

NativeAIResponse NativeAIDesk::process_request(const NativeAIRequest& request) {
    NativeAIResponse response;
    response.request_id = request.request_id;
    response.desk_name = desk_name_;
    response.timestamp = std::chrono::system_clock::now();
    response.tokens_used = 0;
    response.simulated = true; // No live model connection yet

    if (!session_active_) {
        response.status = "error";
        response.content = "No active session";
        return response;
    }

    if (!is_surface_approved(request.surface)) {
        response.status = "denied";
        response.content = "Surface not approved: " + request.surface;
        return response;
    }

    // Simulated response — no live inference yet
    response.status = "simulated";
    response.content = "Simulated response from " + desk_name_ + " desk";
    response.tokens_used = static_cast<uint64_t>(request.content.size() / 4);
    tokens_used_ += response.tokens_used;

    return response;
}

uint64_t NativeAIDesk::tokens_used() const {
    return tokens_used_;
}

uint64_t NativeAIDesk::token_budget() const {
    return token_budget_;
}

std::string NativeAIDesk::desk_name() const {
    return desk_name_;
}

// ═══════════════════════════════════════════════════════════════════════════════
// Provider Registry
// ═══════════════════════════════════════════════════════════════════════════════

ProviderRegistry::ProviderRegistry() {}

void ProviderRegistry::register_provider(const std::string& name,
                                          const std::string& endpoint,
                                          const std::string& auth_token,
                                          bool local) {
    ProviderInfo info;
    info.name = name;
    info.endpoint = endpoint;
    info.auth_token = auth_token;
    info.local = local;
    info.available = true;
    info.last_check = std::chrono::system_clock::now();
    providers_[name] = info;
}

bool ProviderRegistry::is_provider_available(const std::string& name) const {
    auto it = providers_.find(name);
    if (it == providers_.end()) return false;
    return it->second.available;
}

std::vector<std::string> ProviderRegistry::list_providers() const {
    std::vector<std::string> names;
    for (const auto& p : providers_) {
        names.push_back(p.first);
    }
    return names;
}

ProviderInfo ProviderRegistry::get_provider_info(const std::string& name) const {
    auto it = providers_.find(name);
    if (it != providers_.end()) return it->second;
    return ProviderInfo{};
}

void ProviderRegistry::set_provider_available(const std::string& name, bool available) {
    auto it = providers_.find(name);
    if (it != providers_.end()) {
        it->second.available = available;
        it->second.last_check = std::chrono::system_clock::now();
    }
}

// ═══════════════════════════════════════════════════════════════════════════════
// Model Router
// ═══════════════════════════════════════════════════════════════════════════════

ModelRouter::ModelRouter(ProviderRegistry& registry) : registry_(registry) {}

NativeAIResponse ModelRouter::route_request(const NativeAIRequest& request,
                                             NativeAIDesk& desk) {
    // Route to the desk for processing
    return desk.process_request(request);
}

bool ModelRouter::check_model_availability(const std::string& model_name) const {
    // Check if any registered provider can serve this model
    for (const auto& name : registry_.list_providers()) {
        if (registry_.is_provider_available(name)) {
            return true;
        }
    }
    return false;
}

} // namespace native_ai
