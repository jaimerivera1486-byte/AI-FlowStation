#pragma once

#include <cstdint>
#include <string>
#include <vector>
#include <map>
#include <mutex>
#include <atomic>
#include <chrono>
#include <functional>
#include <memory>
#include <optional>
#include <variant>

#include "../core/mesh_types.h"
#include "../core/mesh_constants.h"
#include "recovery_lifecycle.hpp"

namespace mesh {

// ════════════════════════════════════════════════════════════
// POST-RECOVERY VERIFICATION ENGINE
// Verifies whether a component actually recovered
// Distinguishes L0-L6 verification levels
// ════════════════════════════════════════════════════════════

enum class VerificationLevel : uint8_t {
    L0_IMPLEMENTATION_IDENTIFIED = 0,  // Code exists
    L1_BUILD_SUCCEEDS               = 1,  // Build succeeds
    L2_PROCESS_STARTS               = 2,  // Process starts
    L3_COMMUNICATION_SUCCEEDS       = 3,  // Communication succeeds
    L4_FUNCTIONAL_TESTS_PASS        = 4,  // Functional tests pass
    L5_DECLARED_RESPONSIBILITIES    = 5,  // Declared responsibilities verified
    L6_AUTHORITY_SECURITY_VERIFIED  = 6   // Authority and security boundaries verified
};

enum class VerificationStatus : uint8_t {
    UNKNOWN = 0,
    PENDING = 1,
    IN_PROGRESS = 2,
    PASSED = 3,
    FAILED = 4,
    SKIPPED = 5
};

struct VerificationProfile {
    std::string component_id;
    std::string component_name;
    std::string component_type;  // "room", "service", "component", "bridge"

    // Verification requirements per level
    struct LevelRequirement {
        VerificationLevel level;
        std::string description;
        std::function<bool()> test_function;  // Custom test
        std::vector<std::string> required_evidence;
        bool required;  // If false, failure doesn't block overall verification

        LevelRequirement()
            : level(VerificationLevel::L0_IMPLEMENTATION_IDENTIFIED),
              description(""),
              test_function(nullptr),
              required_evidence(),
              required(true) {}
    };

    std::map<VerificationLevel, LevelRequirement> requirements;
    VerificationLevel required_level = VerificationLevel::L4_FUNCTIONAL_TESTS_PASS;
};

struct VerificationResult {
    std::string component_id;
    std::string verification_id;
    VerificationLevel level_tested;
    VerificationStatus status;
    int64_t started_ms;
    int64_t completed_ms;
    std::string details;
    std::vector<std::string> evidence;
    std::vector<std::string> failed_checks;
    std::map<VerificationLevel, VerificationStatus> level_results;

    VerificationResult()
        : component_id(""),
          verification_id(""),
          level_tested(VerificationLevel::L0_IMPLEMENTATION_IDENTIFIED),
          status(VerificationStatus::UNKNOWN),
          started_ms(0),
          completed_ms(0),
          details(""),
          evidence(),
          failed_checks(),
          level_results() {}
};

struct ComponentProfile {
    std::string component_id;
    std::string component_name;
    std::string component_type;
    VerificationProfile profile;
    std::map<VerificationLevel, VerificationStatus> current_status;
    int64_t last_verified_ms;
    int64_t next_verification_due_ms;
    bool verification_active;
    std::string last_verification_id;

    ComponentProfile()
        : component_id(""),
          component_name(""),
          component_type(""),
          profile(),
          current_status(),
          last_verified_ms(0),
          next_verification_due_ms(0),
          verification_active(false),
          last_verification_id("") {}
};

class VerificationEngine {
public:
    struct Config {
        std::chrono::milliseconds verification_interval;
        std::chrono::milliseconds stale_result_threshold;
        size_t max_concurrent_verifications;
        bool enable_continuous_verification;
        std::string verification_profiles_path;

        Config()
            : verification_interval(std::chrono::milliseconds(60000)),
              stale_result_threshold(std::chrono::milliseconds(300000)),
              max_concurrent_verifications(4),
              enable_continuous_verification(true),
              verification_profiles_path("/var/lib/sovereign/verification") {}
    };

    explicit VerificationEngine(const Config& config = Config());
    ~VerificationEngine();

    // Initialize
    bool initialize();

    // Register a component for verification
    bool register_component(const std::string& component_id,
                            const std::string& component_name,
                            const std::string& component_type,
                            const VerificationProfile& profile);

    // Unregister a component
    bool unregister_component(const std::string& component_id);

    // Run verification for a component
    std::string run_verification(const std::string& component_id,
                                  VerificationLevel level = VerificationLevel::L4_FUNCTIONAL_TESTS_PASS);

    // Run verification at specific level
    VerificationResult run_verification_level(const std::string& component_id,
                                               VerificationLevel level);

    // Get verification result
    std::optional<VerificationResult> get_verification_result(const std::string& verification_id) const;
    std::vector<VerificationResult> get_verification_history(const std::string& component_id) const;

    // Get component status
    std::optional<ComponentProfile> get_component_profile(const std::string& component_id) const;
    std::vector<ComponentProfile> get_all_components() const;

    // Get component health status
    enum class HealthStatus {
        HEALTHY,      // All required levels passed
        DEGRADED,     // Some optional levels failed
        DEGRADED_UNKNOWN,  // Unknown status
        DEGRADED_FAILED,   // Required level failed
        UNKNOWN       // Not verified
    };
    HealthStatus get_component_health(const std::string& component_id) const;

    // Verification levels
    bool is_healthy(const std::string& component_id) const;
    bool is_degraded(const std::string& component_id) const;

    // Stale result detection
    bool is_result_stale(const std::string& component_id) const;

    // Verification profiles
    static VerificationProfile create_room_profile(uint8_t room_id);
    static VerificationProfile create_service_profile(const std::string& service_name);
    static VerificationProfile create_component_profile(const std::string& component_type);

    // Test functions
    bool run_test(const std::string& test_name,
                  const std::function<bool()>& test_func,
                  const std::string& component_id,
                  VerificationLevel level);

    // Built-in test functions
    static bool test_process_exists(const std::string& process_name);
    static bool test_port_listening(uint16_t port);
    static bool test_socket_connectivity(const std::string& socket_path);
    static bool test_health_endpoint(const std::string& url);
    static bool test_component_communication(uint8_t source_room, uint8_t target_room);
    static bool test_hmac_verification(const std::string& component_id);
    static bool test_replay_protection(const std::string& component_id);
    static bool test_authority_boundaries(const std::string& component_id);

    // Stale result detection
    void mark_result_stale(const std::string& component_id);

    // Configuration
    void set_verification_interval(std::chrono::milliseconds interval);
    void set_stale_threshold(std::chrono::milliseconds threshold);

    // Statistics
    struct Stats {
        uint64_t total_verifications;
        uint64_t passed;
        uint64_t failed;
        uint64_t skipped;
        uint64_t stale_results;

        Stats()
            : total_verifications(0), passed(0), failed(0), skipped(0), stale_results(0) {}
    };
    Stats get_stats() const;

    void shutdown();

private:
    Config config_;
    std::atomic<bool> running_{false};

    // Component profiles
    std::map<std::string, ComponentProfile> components_;
    mutable std::mutex components_mutex_;

    // Verification results
    std::map<std::string, VerificationResult> results_;
    mutable std::mutex results_mutex_;

    // Running verifications
    std::map<std::string, std::string> running_verifications_;  // verification_id -> component_id
    mutable std::mutex running_mutex_;

    // Statistics
    struct StatsInternal {
        std::atomic<uint64_t> total_verifications{0};
        std::atomic<uint64_t> passed{0};
        std::atomic<uint64_t> failed{0};
        std::atomic<uint64_t> skipped{0};
        std::atomic<uint64_t> stale_results{0};
    } stats_;

    // Background verification thread
    std::thread verification_thread_;
    std::atomic<bool> verification_running_{false};
    std::mutex verification_mutex_;
    std::condition_variable verification_cv_;

    // Internal methods
    std::string generate_verification_id();
    void verification_thread_main();
    void run_scheduled_verifications();
    void run_verification_async(const std::string& component_id,
                                VerificationLevel level,
                                const std::string& verification_id);
    VerificationResult run_level_tests(const ComponentProfile& profile,
                                        VerificationLevel level);
    bool run_level_test(const ComponentProfile& profile,
                        const VerificationProfile::LevelRequirement& req);
    bool execute_test(const std::string& test_name,
                      const std::function<bool()>& test_func);
    bool evaluate_result(const std::string& component_id,
                         VerificationLevel level,
                         const std::vector<std::pair<std::string, bool>>& test_results);

    void mark_result_stale_internal(const std::string& component_id);
    void cleanup_stale_results();
    void cleanup_old_results();
    void register_default_profiles();
};

} // namespace mesh