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
#include "verification_engine.hpp"
#include "recovery_lifecycle.hpp"

namespace mesh {

// ════════════════════════════════════════════════════════════
// INDEPENDENT ASSURANCE AND REGRESSION SYSTEM
// Independent validation of Window 1 and Window 2 implementations
// ════════════════════════════════════════════════════════════

// Integration test targets
enum class IntegrationTarget : uint8_t {
    WINDOW_1_PREDATOR_REGISTRY    = 1,
    WINDOW_1_COMPONENT_IDENTITY  = 2,
    WINDOW_1_HEALTH_STATE        = 3,
    WINDOW_1_EVENT_INTERFACES    = 4,
    WINDOW_1_COORDINATOR_COMM    = 5,
    WINDOW_1_VERIFICATION_PROFILES = 6,
    WINDOW_2_LAWGIC_AUTH         = 7,
    WINDOW_2_ERM_PROVENANCE      = 8,
    WINDOW_2_CAH_ARBITRATION     = 9,
    WINDOW_2_BUZZKILL_EXECUTION  = 10,
    WINDOW_2_AUTHORITY_SEPARATION = 11,
    WINDOW_2_FAIL_CLOSED         = 12,
    WINDOW_2_PERMISSION_VALIDATION = 13
};

struct IntegrationTestCase {
    std::string test_id;
    std::string name;
    IntegrationTarget target;
    std::string description;
    std::function<bool()> test_function;
    std::vector<std::string> prerequisites;
    bool mandatory = true;

    IntegrationTestCase()
        : test_id(""), name(""), target(IntegrationTarget::WINDOW_1_PREDATOR_REGISTRY),
          description(""), test_function(nullptr), prerequisites(), mandatory(true) {}
};

struct IntegrationTestResult {
    std::string test_id;
    std::string name;
    IntegrationTarget target;
    bool passed;
    int64_t started_ms;
    int64_t completed_ms;
    std::string failure_reason;
    std::string details;

    IntegrationTestResult()
        : test_id(""), name(""), target(IntegrationTarget::WINDOW_1_PREDATOR_REGISTRY),
          passed(false), started_ms(0), completed_ms(0),
          failure_reason(""), details("") {}
};

class IndependentAssuranceSystem {
public:
    struct Config {
        std::string test_results_path;
        bool enable_continuous_testing;
        std::chrono::milliseconds test_interval;
        bool fail_fast;

        Config()
            : test_results_path("/var/lib/sovereign/integration_tests"),
              enable_continuous_testing(true),
              test_interval(std::chrono::milliseconds(300000)),
              fail_fast(false) {}
    };

    explicit IndependentAssuranceSystem(const Config& config = Config());
    ~IndependentAssuranceSystem();

    // Initialize
    bool initialize();

    // Window 1 integration verification
    bool verify_predator_registry_interfaces();
    bool verify_component_identity();
    bool verify_health_state_definitions();
    bool verify_event_interfaces();
    bool verify_coordinator_communication();
    bool verify_verification_profiles();

    // Window 2 integration verification
    bool verify_lawgic_authorization();
    bool verify_erm_provenance();
    bool verify_cah_arbitration();
    bool verify_buzzkill_execution();
    bool verify_authority_separation();
    bool verify_fail_closed();
    bool verify_permission_validation_w2();

    // Run all integration tests
    std::vector<bool> run_all_integration_tests();

    // Run specific target tests
    std::vector<bool> run_target_tests(IntegrationTarget target);

    // Regression testing
    bool register_regression_test(const std::string& test_id,
                                   const std::function<bool()>& test_func,
                                   const std::string& description);

    bool run_regression_tests();

    // Test result management
    struct TestResult {
        std::string test_id;
        std::string name;
        bool passed;
        int64_t timestamp_ms;
        std::string failure_reason;
    };

    std::vector<std::string> get_failed_tests() const;
    std::vector<std::string> get_passed_tests() const;

    // Evidence collection
    struct EvidenceRecord {
        std::string test_id;
        int64_t timestamp_ms;
        std::string component;
        std::string observation;
        std::string evidence_data;
    };

    bool record_evidence(const EvidenceRecord& record);
    std::vector<EvidenceRecord> get_evidence_for_test(const std::string& test_id) const;

    void shutdown();

private:
    Config config_;
    std::atomic<bool> running_{false};

    // Test registry
    struct TestEntry {
        std::string test_id;
        std::string name;
        std::function<bool()> test_func;
        std::string description;
        bool mandatory;
    };

    std::map<std::string, std::function<bool()>> integration_tests_;
    mutable std::mutex integration_tests_mutex_;

    std::map<std::string, std::function<bool()>> regression_tests_;
    mutable std::mutex regression_tests_mutex_;

    // Results
    struct TestResultInternal {
        std::string test_id;
        std::string name;
        bool passed;
        int64_t timestamp_ms;
        std::string failure_reason;
    };

    std::map<std::string, TestResultInternal> results_;
    mutable std::mutex results_mutex_;

    // Evidence records
    std::vector<EvidenceRecord> evidence_records_;
    mutable std::mutex evidence_mutex_;

    // Statistics
    struct Stats {
        std::atomic<uint64_t> total_tests{0};
        std::atomic<uint64_t> passed{0};
        std::atomic<uint64_t> failed{0};
    } stats_;

    std::thread runner_thread_;
    std::atomic<bool> runner_running_{false};

    // Internal methods
    bool run_test(const std::string& test_id);
    void record_result(const std::string& test_id, bool passed, const std::string& failure_reason);

    // Window 1 verification methods
    bool verify_predator_registry_schema();
    bool verify_component_identity_uniqueness();
    bool verify_health_state_enumeration();
    bool verify_event_interface_contracts();
    bool verify_coordinator_message_handling();
    bool verify_verification_profile_registration();

    // Window 2 verification methods
    bool verify_lawgic_3fa_validation();
    bool verify_lawgic_warrant_issuance();
    bool verify_lawgic_gl_issuance();
    bool verify_erm_evidence_scoring();
    bool verify_erm_warrant_storage();
    bool verify_cah_arbitration_decision();
    bool verify_cah_last_stand_protocol();
    bool verify_buzzkill_warrant_gl_requirement();
    bool verify_buzzkill_zero_tolerance();
    bool verify_authority_separation_lawgic_cah();
    bool verify_authority_separation_lawgic_tecuani();
    bool verify_fail_closed_judgebridge();
    bool verify_fail_closed_ermbridge();
    bool verify_fail_closed_gl_trigger();
    bool verify_fail_closed_buzzkill();
    bool verify_permission_validation();

    void shutdown_internal();
};

} // namespace mesh