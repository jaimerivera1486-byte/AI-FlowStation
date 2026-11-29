#pragma once

#ifndef NATIVE_AI_HPP
#define NATIVE_AI_HPP

#include <cstdint>
#include <cstddef>
#include <string>
#include <vector>
#include <map>
#include <memory>
#include <atomic>
#include <mutex>
#include <chrono>
#include <expected>

namespace native_ai {

// ═══════════════════════════════════════════════════════════════════════════════
// Native AI Desk — Division 5
// Provider-independent AI orchestration foundation
// AI assists; operator commands — no autonomous execution
// ═══════════════════════════════════════════════════════════════════════════════

// ── AI Request ──
struct NativeAIRequest {
    std::string request_id;
    std::string surface;           // Approved surface the request targets
    std::string content;           // Request content
    std::string model_preference;  // Preferred model (optional)
    uint64_t timestamp_ns;
    bool require_green_light = false; // Whether Room 2 GL is needed
};

// ── AI Response ──
struct NativeAIResponse {
    std::string request_id;
    std::string desk_name;
    std::string status;            // "simulated", "live", "denied", "error"
    std::string content;
    uint64_t tokens_used;
    std::chrono::system_clock::time_point timestamp;
    bool simulated;                // True if no live model connection
};

// ── Specialist Desk Types ──
enum class DeskType : uint8_t {
    ARCHITECT,
    DEVELOPER,
    RESEARCH,
    SECURITY,
    VALIDATOR,
    INDUSTRIAL_INTELLIGENCE,
    COORDINATOR
};

// ── Native AI Desk ──
class NativeAIDesk {
public:
    NativeAIDesk(const std::string& desk_name);
    ~NativeAIDesk();

    // Session lifecycle
    bool clock_in(const std::string& operator_id,
                   const std::vector<std::string>& approved_surfaces);
    bool clock_out();
    bool is_session_active() const;
    bool is_surface_approved(const std::string& surface) const;

    // Process an AI request (simulated or live)
    NativeAIResponse process_request(const NativeAIRequest& request);

    // Token accounting
    uint64_t tokens_used() const;
    uint64_t token_budget() const;

    // Desk identification
    std::string desk_name() const;

private:
    std::string desk_name_;
    std::string session_id_;
    std::string operator_id_;
    std::vector<std::string> approved_surfaces_;
    bool session_active_;
    uint64_t tokens_used_;
    uint64_t token_budget_;
    std::chrono::system_clock::time_point started_at_;
    std::chrono::system_clock::time_point expires_at_;
};

// ── Provider Info ──
struct ProviderInfo {
    std::string name;
    std::string endpoint;
    std::string auth_token;
    bool local;
    bool available;
    std::chrono::system_clock::time_point last_check;
};

// ── Provider Registry ──
class ProviderRegistry {
public:
    ProviderRegistry();

    void register_provider(const std::string& name,
                            const std::string& endpoint,
                            const std::string& auth_token,
                            bool local);

    bool is_provider_available(const std::string& name) const;
    std::vector<std::string> list_providers() const;
    ProviderInfo get_provider_info(const std::string& name) const;
    void set_provider_available(const std::string& name, bool available);

private:
    std::map<std::string, ProviderInfo> providers_;
    mutable std::mutex registry_mutex_;
};

// ── Model Router ──
class ModelRouter {
public:
    explicit ModelRouter(ProviderRegistry& registry);

    NativeAIResponse route_request(const NativeAIRequest& request,
                                    NativeAIDesk& desk);

    bool check_model_availability(const std::string& model_name) const;

private:
    ProviderRegistry& registry_;
};

// ── Factory Functions ──
std::unique_ptr<NativeAIDesk> create_native_ai_desk(const std::string& desk_name,
                                                     DeskType type);
std::unique_ptr<ProviderRegistry> create_provider_registry();
std::unique_ptr<ModelRouter> create_model_router(ProviderRegistry& registry);

} // namespace native_ai

#endif // NATIVE_AI_HPP
