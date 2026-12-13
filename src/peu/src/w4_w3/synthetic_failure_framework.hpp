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
#include <queue>
#include <thread>
#include <condition_variable>

#include "../core/mesh_types.h"
#include "../core/mesh_constants.h"
#include "recovery_lifecycle.hpp"
#include "verification_engine.hpp"

namespace mesh {

// ═══════════════════════════════════════════════════════════
// SYNTHETIC FAILURE TESTING FRAMEWORK
// Automated testing environment for simulating ecosystem failures
// ════════════════════════════════════════════════════════════

enum class FailureInjectionType : uint8_t {
    COMPONENT_UNAVAILABLE      = 1,
    COMPONENT_DEGRADED         = 2,
    CONTRADICTORY_HEALTH       = 3,
    COMMUNICATION_INTERRUPTED  = 4,
    UNVERIFIED_IDENTITY        = 5,
    STALE_HEARTBEAT            = 6,
    DUPLICATE_EVENT            = 7,
    OUT_OF_ORDER_OBSERVATION   = 8,
    LAWGIC_UNAVAILABLE         = 9,
    ERM_UNAVAILABLE            = 10,
    CAH_UNAVAILABLE            = 11,
    TECUANI_UNAVAILABLE        = 12,
    BUZZKILL_UNAVAILABLE       = 13,
    APEX_UNTRUSTED             = 14,
    TRIAGE_UNAVAILABLE         = 15,
    FLOWSTATION_UNAVAILABLE    = 16,
    RECOVERY_INTERRUPTED       = 17,
    DUPLICATE_RECOVERY_REQUEST = 18,
    RECOVERY_FALSE_SUCCESS     = 19,
    UNEXPECTED_STATE_CHANGE    = 20,
    EVIDENCE_STORAGE_UNAVAILABLE = 21,
    POST_RECOVERY_IDENTITY_FAIL = 22,
    RECOVERY_LIMIT_EXCEEDED    = 23,
    RECOVERY_COORDINATOR_UNAVAILABLE = 24,
    MULTIPLE_SIMULTANEOUS_FAILURES = 25,
    CONFLICTING_OBSERVATIONS   = 26,
    COMMUNICATION_LOSS         = 27,
    AUDIT_INTERRUPTION         = 28,
    EVIDENCE_CORRUPTION        = 29,
    PARTIAL_MULTI_COMPONENT_RECOVERY = 30,
    REPEATED_INCIDENT_DETECTION = 31,
    RECOVERY_SUCCESS_EVIDENCE_UNAVAILABLE = 32
};

enum class TestSeverity : uint8_t {
    LOW      = 1,
    MEDIUM   = 2,
    HIGH     = 3,
    CRITICAL = 4
};

struct TestScenario {
    std::string test_id;
    std::string name;
    std::string description;
    FailureInjectionType failure_type;
    TestSeverity severity;

    // Initial state
    std::map<std::string, std::string> initial_component_states;

    // Injected failure
    FailureInjectionType injected_failure;
    std::string target_component;
    std::string failure_parameters;  // JSON parameters

    // Expected outcomes
    std::map<std::string, std::string> expected_observations;
    std::map<std::string, std::string> expected_component_states;
    std::map<std::string, std::string> expected_authority_behavior;
    std::map<std::string, std::string> expected_evidence_records;
    std::map<std::string, std::string> expected_recovery_behavior;

    // Acceptance criteria
    std::vector<std::string> acceptance_criteria;

    // Test metadata
    TestSeverity severity_level;
    std::string test_group;  // A, B, C, D
    bool mandatory_invariant;  // Must pass for all builds

    TestScenario()
        : test_id(""), name(""), description(""),
          failure_type(FailureInjectionType::COMPONENT_UNAVAILABLE),
          severity(TestSeverity::MEDIUM),
          initial_component_states(),
          injected_failure(FailureInjectionType::COMPONENT_UNAVAILABLE),
          target_component(""),
          failure_parameters(""),
          expected_observations(),
          expected_component_states(),
          expected_authority_behavior(),
          expected_evidence_records(),
          expected_recovery_behavior(),
          acceptance_criteria(),
          severity_level(TestSeverity::MEDIUM),
          test_group(""),
          mandatory_invariant(false) {}
};

struct TestResult {
    std::string test_id;
    std::string test_name;
    bool passed;
    int64_t started_ms;
    int64_t completed_ms;
    std::string failure_reason;
    std::map<std::string, std::string> observations;
    std::map<std::string, std::string> actual_component_states;
    std::map<std::string, std::string> actual_authority_behavior;
    std::map<std::string, std::string> actual_evidence_records;
    std::map<std::string, std::string> actual_recovery_behavior;
    std::vector<std::string> failed_criteria;
    std::string error_message;

    TestResult()
        : test_id(""), test_name(""), passed(false),
          started_ms(0), completed_ms(0),
          failure_reason(""),
          observations(), actual_component_states(),
          actual_authority_behavior(), actual_evidence_records(),
          actual_recovery_behavior(), failed_criteria(),
          error_message("") {}
};

class SyntheticFailureFramework {
public:
    struct Config {
        std::string test_results_path;
        bool enable_parallel_execution;
        size_t max_parallel_tests;
        std::chrono::milliseconds test_timeout;
        bool continue_on_failure;
        bool generate_junit_xml;

        Config()
            : test_results_path("/var/lib/sovereign/test_results"),
              enable_parallel_execution(true),
              max_parallel_tests(4),
              test_timeout(std::chrono::milliseconds(30000)),
              continue_on_failure(true),
              generate_junit_xml(true) {}
    };

    explicit SyntheticFailureFramework(const Config& config = Config());
    ~SyntheticFailureFramework();

    // Initialize
    bool initialize();

    // Register a test scenario
    bool register_test(const TestScenario& scenario);

    // Register multiple tests
    bool register_tests(const std::vector<TestScenario>& scenarios);

    // Run a single test
    TestResult run_test(const std::string& test_id);

    // Run all registered tests
    std::vector<TestResult> run_all_tests();

    // Run tests by group
    std::vector<TestResult> run_tests_by_group(const std::string& group);

    // Run mandatory invariant tests
    std::vector<TestResult> run_invariant_tests();

    // Get test results
    std::optional<TestResult> get_result(const std::string& test_id) const;
    std::vector<TestResult> get_all_results() const;
    std::vector<TestResult> get_failed_tests() const;
    std::vector<TestResult> get_passed_tests() const;

    // Test execution control
    void stop_all_tests();
    bool is_running() const;

    // Test fixtures and simulation adapters
    class TestFixture {
    public:
        virtual ~TestFixture() = default;
        virtual bool setup() = 0;
        virtual void teardown() = 0;
        virtual bool inject_failure(const std::string& component, const std::string& failure_type,
                                   const std::string& parameters) = 0;
        virtual std::string observe_component(const std::string& component) = 0;
        virtual bool inject_authority_failure(const std::string& authority,
                                             const std::string& failure_type) = 0;
        virtual bool inject_recovery_failure(const std::string& recovery_id,
                                           const std::string& failure_type) = 0;
        virtual bool inject_ecosystem_failure(const std::string& failure_type) = 0;
        virtual std::map<std::string, std::string> get_component_states() = 0;
        virtual std::map<std::string, std::string> get_authority_behavior() = 0;
        virtual std::map<std::string, std::string> get_evidence_records() = 0;
        virtual std::map<std::string, std::string> get_recovery_behavior() = 0;
    };

    // Register a test fixture
    bool register_fixture(const std::string& name, std::unique_ptr<TestFixture> fixture);

    // Get registered fixture
    TestFixture* get_fixture(const std::string& name);

    // Built-in test fixtures
    class EcosystemTestFixture : public TestFixture {
    public:
        bool setup() override;
        void teardown() override;
        bool inject_failure(const std::string& component, const std::string& failure_type,
                           const std::string& parameters) override;
        std::string observe_component(const std::string& component) override;
        bool inject_authority_failure(const std::string& authority,
                                     const std::string& failure_type) override;
        bool inject_recovery_failure(const std::string& recovery_id,
                                    const std::string& failure_type) override;
        bool inject_ecosystem_failure(const std::string& failure_type) override;
        std::map<std::string, std::string> get_component_states() override;
        std::map<std::string, std::string> get_authority_behavior() override;
        std::map<std::string, std::string> get_evidence_records() override;
        std::map<std::string, std::string> get_recovery_behavior() override;
    };

    // Generate JUnit XML report
    bool generate_junit_report(const std::string& filepath) const;

    // Get test statistics
    struct Stats {
        uint64_t total_tests;
        uint64_t passed;
        uint64_t failed;
        uint64_t skipped;
        uint64_t mandatory_failed;

        Stats()
            : total_tests(0), passed(0), failed(0), skipped(0), mandatory_failed(0) {}
    };
    Stats get_stats() const;

    void shutdown();

private:
    Config config_;
    std::atomic<bool> running_{false};
    std::atomic<bool> stop_requested_{false};

    std::map<std::string, TestScenario> tests_;
    mutable std::mutex tests_mutex_;

    std::map<std::string, TestResult> results_;
    mutable std::mutex results_mutex_;

    std::map<std::string, std::unique_ptr<TestFixture>> fixtures_;
    mutable std::mutex fixtures_mutex_;

    std::atomic<bool> runner_running_{false};
    std::thread runner_thread_;
    std::mutex runner_mutex_;
    std::condition_variable runner_cv_;

    struct StatsInternal {
        std::atomic<uint64_t> total_tests{0};
        std::atomic<uint64_t> passed{0};
        std::atomic<uint64_t> failed{0};
        std::atomic<uint64_t> skipped{0};
        std::atomic<uint64_t> mandatory_failed{0};
    } stats_;

    // Test runner
    void runner_thread_main();
    void run_test_async(const std::string& test_id);
    TestResult execute_test(const TestScenario& scenario);
    bool execute_failure_injection(const TestScenario& scenario);
    bool verify_expectations(const TestScenario& scenario, TestResult& result);
    bool verify_observations(const TestScenario& scenario, TestResult& result);
    bool verify_component_states(const TestScenario& scenario, TestResult& result);
    bool verify_authority_behavior(const TestScenario& scenario, TestResult& result);
    bool verify_evidence_records(const TestScenario& scenario, TestResult& result);
    bool verify_recovery_behavior(const TestScenario& scenario, TestResult& result);
    bool check_acceptance_criteria(const TestScenario& scenario, TestResult& result);
    void record_result(const TestResult& result);

    // Built-in invariant tests
    bool test_01_no_authority_transfer(TestResult& result);
    bool test_02_intelligence_separation(TestResult& result);
    bool test_03_coordination_separation(TestResult& result);
    bool test_04_evidence_preservation(TestResult& result);
    bool test_05_recovery_authorization(TestResult& result);
    bool test_06_flowstation_independence(TestResult& result);
    bool test_07_fail_closed(TestResult& result);
    bool test_08_identity_verification(TestResult& result);
    bool test_09_evidence_failure(TestResult& result);
    bool test_10_contradictory_evidence(TestResult& result);

    // Helper methods
    std::string generate_test_id();
    bool setup_test_environment(const TestScenario& scenario);
    void cleanup_test_environment(const TestScenario& scenario);
    bool inject_component_failure(const std::string& component, const std::string& failure_type,
                                 const std::string& parameters);
    bool inject_authority_failure(const std::string& authority, const std::string& failure_type);
    bool inject_recovery_failure(const std::string& recovery_id, const std::string& failure_type);
    bool inject_ecosystem_failure(const std::string& failure_type);
    std::map<std::string, std::string> observe_all_components();
    std::map<std::string, std::string> observe_authority_behavior();
    std::map<std::string, std::string> observe_evidence_records();
    std::map<std::string, std::string> observe_recovery_behavior();
    void update_stats(const TestResult& result);
};

} // namespace mesh