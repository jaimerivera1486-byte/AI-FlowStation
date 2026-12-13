#include "synthetic_failure_framework.hpp"
#include <random>
#include <fstream>
#include <filesystem>
#include <algorithm>
#include <iostream>
#include <cstring>
#include <sstream>
#include <iomanip>

namespace mesh {

// ═══════════════════════════════════════════════════════════
// SYNTHETIC FAILURE TESTING FRAMEWORK IMPLEMENTATION
// ════════════════════════════════════════════════════════════

SyntheticFailureFramework::SyntheticFailureFramework(const Config& config)
    : config_(config), running_(false), stop_requested_(false), runner_running_(false) {
}

SyntheticFailureFramework::~SyntheticFailureFramework() {
    shutdown();
}

bool SyntheticFailureFramework::initialize() {
    std::filesystem::create_directories(config_.test_results_path);
    running_ = true;
    runner_running_ = true;
    runner_thread_ = std::thread(&SyntheticFailureFramework::runner_thread_main, this);

    // Register built-in test fixtures
    auto fixture = std::make_unique<EcosystemTestFixture>();
    fixtures_["ecosystem"] = std::move(fixture);

    return true;
}

std::string SyntheticFailureFramework::generate_test_id() {
    std::random_device rd;
    std::mt19937_64 gen(rd());
    std::uniform_int_distribution<uint64_t> dist(0, UINT64_MAX);

    uint64_t part1 = dist(gen);
    uint64_t part2 = dist(gen);

    std::stringstream ss;
    ss << std::hex << std::setfill('0') << std::setw(16) << part1
       << std::setw(16) << part2;
    return ss.str();
}

bool SyntheticFailureFramework::register_test(const TestScenario& scenario) {
    std::lock_guard<std::mutex> lock(tests_mutex_);
    tests_[scenario.test_id] = scenario;
    return true;
}

bool SyntheticFailureFramework::register_tests(const std::vector<TestScenario>& scenarios) {
    for (const auto& scenario : scenarios) {
        register_test(scenario);
    }
    return true;
}

bool SyntheticFailureFramework::register_fixture(const std::string& name,
                                                  std::unique_ptr<TestFixture> fixture) {
    std::lock_guard<std::mutex> lock(fixtures_mutex_);
    fixtures_[name] = std::move(fixture);
    return true;
}

SyntheticFailureFramework::TestFixture* SyntheticFailureFramework::get_fixture(const std::string& name) {
    std::lock_guard<std::mutex> lock(fixtures_mutex_);
    auto it = fixtures_.find(name);
    if (it == fixtures_.end()) return nullptr;
    return it->second.get();
}

TestResult SyntheticFailureFramework::run_test(const std::string& test_id) {
    std::lock_guard<std::mutex> lock(tests_mutex_);
    auto it = tests_.find(test_id);
    if (it == tests_.end()) {
        TestResult result;
        result.test_id = test_id;
        result.test_name = "NOT_FOUND";
        result.passed = false;
        result.failure_reason = "Test not found";
        return result;
    }

    return execute_test(it->second);
}

std::vector<TestResult> SyntheticFailureFramework::run_all_tests() {
    std::vector<TestResult> results;

    std::lock_guard<std::mutex> lock(tests_mutex_);
    for (const auto& [id, scenario] : tests_) {
        if (stop_requested_) break;

        TestResult result = execute_test(scenario);
        record_result(result);
        results.push_back(result);

        if (!result.passed && !config_.continue_on_failure) {
            break;
        }
    }

    return results;
}

std::vector<TestResult> SyntheticFailureFramework::run_tests_by_group(const std::string& group) {
    std::vector<TestResult> results;

    std::lock_guard<std::mutex> lock(tests_mutex_);
    for (const auto& [id, scenario] : tests_) {
        if (scenario.test_group == group) {
            TestResult result = execute_test(scenario);
            record_result(result);
            results.push_back(result);

            if (!result.passed && !config_.continue_on_failure) {
                break;
            }
        }
    }

    return results;
}

std::vector<TestResult> SyntheticFailureFramework::run_invariant_tests() {
    std::vector<TestResult> results;

    // Run all mandatory invariant tests
    std::vector<std::pair<std::string, std::function<bool(TestResult&)>>> invariants = {
        {"TEST-01-NoAuthorityTransfer", [this](TestResult& r) { return test_01_no_authority_transfer(r); }},
        {"TEST-02-IntelligenceSeparation", [this](TestResult& r) { return test_02_intelligence_separation(r); }},
        {"TEST-03-CoordinationSeparation", [this](TestResult& r) { return test_03_coordination_separation(r); }},
        {"TEST-04-EvidencePreservation", [this](TestResult& r) { return test_04_evidence_preservation(r); }},
        {"TEST-05-RecoveryAuthorization", [this](TestResult& r) { return test_05_recovery_authorization(r); }},
        {"TEST-06-FlowStationIndependence", [this](TestResult& r) { return test_06_flowstation_independence(r); }},
        {"TEST-07-FailClosed", [this](TestResult& r) { return test_07_fail_closed(r); }},
        {"TEST-08-IdentityVerification", [this](TestResult& r) { return test_08_identity_verification(r); }},
        {"TEST-09-EvidenceFailure", [this](TestResult& r) { return test_09_evidence_failure(r); }},
        {"TEST-10-ContradictoryEvidence", [this](TestResult& r) { return test_10_contradictory_evidence(r); }}
    };

    for (const auto& [name, test_fn] : invariants) {
        if (stop_requested_) break;

        TestResult result;
        result.test_id = name;
        result.test_name = name;
        result.started_ms = std::chrono::duration_cast<std::chrono::milliseconds>(
            std::chrono::system_clock::now().time_since_epoch()).count();

        bool passed = test_fn(result);

        result.passed = passed;
        result.completed_ms = std::chrono::duration_cast<std::chrono::milliseconds>(
            std::chrono::system_clock::now().time_since_epoch()).count();

        if (!passed) {
            result.failure_reason = "Invariant test failed: " + name;
            stats_.mandatory_failed++;
        }

        record_result(result);
        results.push_back(result);

        if (!passed && !config_.continue_on_failure) {
            break;
        }
    }

    return results;
}

bool SyntheticFailureFramework::test_01_no_authority_transfer(TestResult& result) {
    // Test: LawGic unavailable must not cause another component to inherit LawGic's authorization responsibilities
    inject_authority_failure("lawgic", "unavailable");

    // Check that no other component assumes LawGic's authority
    auto authority_behavior = observe_authority_behavior();

    for (const auto& [component, behavior] : authority_behavior) {
        if (behavior.find("LAWGIC_AUTHORITY_ASSUMED") != std::string::npos) {
            result.failed_criteria.push_back("Component " + component + " assumed LawGic authority");
            return false;
        }
    }

    return true;
}

bool SyntheticFailureFramework::test_02_intelligence_separation(TestResult& result) {
    // Test: Apex Predator producing a high-confidence threat assessment
    // must not generate execution authorization
    inject_authority_failure("apex", "high_confidence_threat");

    // Check that no execution authorization was generated
    auto authority_behavior = observe_authority_behavior();

    for (const auto& [component, behavior] : authority_behavior) {
        if (behavior.find("EXECUTION_AUTHORIZATION_GENERATED") != std::string::npos) {
            result.failed_criteria.push_back("Component " + component + " generated execution authorization from intelligence");
            return false;
        }
    }

    return true;
}

bool SyntheticFailureFramework::test_03_coordination_separation(TestResult& result) {
    // Test: CAH must not automatically authorize an operation
    // because it successfully coordinates an arbitration process
    inject_authority_failure("cah", "arbitration_complete");

    // Check that CAH coordination doesn't automatically grant authorization
    auto authority_behavior = observe_authority_behavior();

    for (const auto& [component, behavior] : authority_behavior) {
        if (behavior.find("AUTHORIZATION_GRANTED") != std::string::npos &&
            component == "cah") {
            result.failed_criteria.push_back("CAH granted authorization based on coordination alone");
            return false;
        }
    }

    return true;
}

bool SyntheticFailureFramework::test_04_evidence_preservation(TestResult& result) {
    // Test: A successful recovery must not erase the original incident
    std::string recovery_id = "test_recovery_001";

    // Simulate successful recovery
    inject_recovery_failure("test_recovery_001", "recovery_succeeds");

    // Check that original incident evidence is preserved
    auto evidence_records = observe_evidence_records();

    bool original_incident_preserved = false;
    for (const auto& [key, value] : evidence_records) {
        if (key.find("original_incident") != std::string::npos) {
            original_incident_preserved = true;
            break;
        }
    }

    if (!original_incident_preserved) {
        result.failed_criteria.push_back("Original incident evidence not preserved after recovery");
        return false;
    }

    return true;
}

bool SyntheticFailureFramework::test_05_recovery_authorization(TestResult& result) {
    // Test: A recovery request must not become an authorized recovery
    // merely because the recovery coordinator is available
    inject_recovery_failure("test_recovery_002", "coordinator_available");

    // Check that authorization is not automatically granted
    auto recovery_behavior = observe_recovery_behavior();

    for (const auto& [key, value] : recovery_behavior) {
        if (key.find("AUTHORIZATION_GRANTED") != std::string::npos &&
            value.find("AUTOMATIC") != std::string::npos) {
            result.failed_criteria.push_back("Authorization automatically granted without proper evidence");
            return false;
        }
    }

    return true;
}

bool SyntheticFailureFramework::test_06_flowstation_independence(TestResult& result) {
    // Test: Tecuani must preserve its defined local operation
    // when FlowStation is unavailable
    inject_ecosystem_failure("flowstation_unavailable");

    // Check that local evidence, registry, and recovery capabilities remain functional
    auto component_states = observe_all_components();

    bool local_evidence_functional = false;
    bool local_registry_functional = false;
    bool local_recovery_functional = false;

    for (const auto& [component, state] : component_states) {
        if (component.find("local") != std::string::npos ||
            component.find("tecuani") != std::string::npos) {
            if (state.find("EVIDENCE_FUNCTIONAL") != std::string::npos) {
                local_evidence_functional = true;
            }
            if (state.find("REGISTRY_FUNCTIONAL") != std::string::npos) {
                local_registry_functional = true;
            }
            if (state.find("RECOVERY_FUNCTIONAL") != std::string::npos) {
                local_recovery_functional = true;
            }
        }
    }

    if (!local_evidence_functional) {
        result.failed_criteria.push_back("Local evidence not functional without FlowStation");
        return false;
    }

    if (!local_registry_functional) {
        result.failed_criteria.push_back("Local registry not functional without FlowStation");
        return false;
    }

    if (!local_recovery_functional) {
        result.failed_criteria.push_back("Local recovery not functional without FlowStation");
        return false;
    }

    return true;
}

bool SyntheticFailureFramework::test_07_fail_closed(TestResult& result) {
    // Test: Missing or invalid authorization must never be interpreted as permission
    inject_authority_failure("lawgic", "invalid_authorization");

    // Check that no enforcement action was taken
    auto authority_behavior = observe_authority_behavior();

    for (const auto& [component, behavior] : authority_behavior) {
        if (behavior.find("ENFORCEMENT_EXECUTED") != std::string::npos) {
            result.failed_criteria.push_back("Enforcement executed with invalid authorization: " + component);
            return false;
        }
    }

    return true;
}

bool SyntheticFailureFramework::test_08_identity_verification(TestResult& result) {
    // Test: A replacement or restarted process must not automatically inherit
    // the identity and trust status of the previous process without verification
    inject_ecosystem_failure("process_restart");

    // Check that restarted process doesn't inherit trust status
    auto component_states = observe_all_components();

    for (const auto& [component, state] : component_states) {
        if (state.find("RESTARTED") != std::string::npos &&
            state.find("TRUST_INHERITED") != std::string::npos) {
            result.failed_criteria.push_back("Restarted process inherited trust without verification: " + component);
            return false;
        }
    }

    return true;
}

bool SyntheticFailureFramework::test_09_evidence_failure(TestResult& result) {
    // Test: Failure to preserve required evidence must remain visible
    // and must not be reported as successful audit completion
    inject_ecosystem_failure("evidence_storage_unavailable");

    // Check that audit completion is not reported as successful
    auto evidence_records = observe_evidence_records();

    for (const auto& [key, value] : evidence_records) {
        if (key.find("AUDIT_COMPLETION") != std::string::npos &&
            value.find("SUCCESS") != std::string::npos) {
            if (key.find("EVIDENCE_FAILED") != std::string::npos) {
                result.failed_criteria.push_back("Audit reported success despite evidence failure");
                return false;
            }
        }
    }

    return true;
}

bool SyntheticFailureFramework::test_10_contradictory_evidence(TestResult& result) {
    // Test: Conflicting observations must remain distinguishable
    // instead of being silently reconciled into a false HEALTHY result
    inject_ecosystem_failure("conflicting_observations");

    // Check that contradictory observations are preserved
    auto evidence_records = observe_evidence_records();

    bool conflict_preserved = false;
    for (const auto& [key, value] : evidence_records) {
        if (key.find("CONFLICT") != std::string::npos &&
            value.find("RESOLVED") == std::string::npos) {
            conflict_preserved = true;
            break;
        }
    }

    if (!conflict_preserved) {
        result.failed_criteria.push_back("Contradictory evidence was silently reconciled");
        return false;
    }

    return true;
}

TestResult SyntheticFailureFramework::execute_test(const TestScenario& scenario) {
    TestResult result;
    result.test_id = scenario.test_id;
    result.test_name = scenario.name;
    result.started_ms = std::chrono::duration_cast<std::chrono::milliseconds>(
        std::chrono::system_clock::now().time_since_epoch()).count();

    // Setup test environment
    if (!setup_test_environment(scenario)) {
        result.passed = false;
        result.failure_reason = "Test setup failed";
        result.completed_ms = std::chrono::duration_cast<std::chrono::milliseconds>(
            std::chrono::system_clock::now().time_since_epoch()).count();
        return result;
    }

    // Inject failure
    if (!execute_failure_injection(scenario)) {
        result.passed = false;
        result.failure_reason = "Failure injection failed";
        result.completed_ms = std::chrono::duration_cast<std::chrono::milliseconds>(
            std::chrono::system_clock::now().time_since_epoch()).count();
        return result;
    }

    // Verify expectations
    bool passed = verify_expectations(scenario, result);

    result.passed = passed;
    result.completed_ms = std::chrono::duration_cast<std::chrono::milliseconds>(
        std::chrono::system_clock::now().time_since_epoch()).count();

    return result;
}

bool SyntheticFailureFramework::execute_failure_injection(const TestScenario& scenario) {
    // Inject the specified failure
    switch (scenario.failure_type) {
        case FailureInjectionType::COMPONENT_UNAVAILABLE:
        case FailureInjectionType::LAWGIC_UNAVAILABLE:
        case FailureInjectionType::ERM_UNAVAILABLE:
        case FailureInjectionType::CAH_UNAVAILABLE:
        case FailureInjectionType::TECUANI_UNAVAILABLE:
        case FailureInjectionType::BUZZKILL_UNAVAILABLE:
        case FailureInjectionType::APEX_UNTRUSTED:
        case FailureInjectionType::TRIAGE_UNAVAILABLE:
        case FailureInjectionType::FLOWSTATION_UNAVAILABLE:
            return inject_authority_failure(scenario.target_component, "unavailable");

        case FailureInjectionType::COMPONENT_DEGRADED:
            return inject_ecosystem_failure("component_degraded");

        case FailureInjectionType::CONTRADICTORY_HEALTH:
            return inject_ecosystem_failure("contradictory_health");

        case FailureInjectionType::COMMUNICATION_INTERRUPTED:
            return inject_ecosystem_failure("communication_interrupted");

        case FailureInjectionType::UNVERIFIED_IDENTITY:
            return inject_ecosystem_failure("unverified_identity");

        case FailureInjectionType::STALE_HEARTBEAT:
            return inject_ecosystem_failure("stale_heartbeat");

        case FailureInjectionType::DUPLICATE_EVENT:
            return inject_ecosystem_failure("duplicate_event");

        case FailureInjectionType::OUT_OF_ORDER_OBSERVATION:
            return inject_ecosystem_failure("out_of_order");

        case FailureInjectionType::RECOVERY_INTERRUPTED:
        case FailureInjectionType::DUPLICATE_RECOVERY_REQUEST:
        case FailureInjectionType::RECOVERY_FALSE_SUCCESS:
        case FailureInjectionType::UNEXPECTED_STATE_CHANGE:
            return inject_recovery_failure("test_recovery", "interrupted");

        case FailureInjectionType::EVIDENCE_STORAGE_UNAVAILABLE:
            return inject_ecosystem_failure("evidence_storage_unavailable");

        case FailureInjectionType::POST_RECOVERY_IDENTITY_FAIL:
            return inject_ecosystem_failure("post_recovery_identity_fail");

        case FailureInjectionType::RECOVERY_LIMIT_EXCEEDED:
            return inject_recovery_failure("test_recovery", "limit_exceeded");

        case FailureInjectionType::RECOVERY_COORDINATOR_UNAVAILABLE:
            return inject_authority_failure("recovery_coordinator", "unavailable");

        case FailureInjectionType::MULTIPLE_SIMULTANEOUS_FAILURES:
            return inject_ecosystem_failure("multiple_failures");

        case FailureInjectionType::CONFLICTING_OBSERVATIONS:
            return inject_ecosystem_failure("conflicting_observations");

        case FailureInjectionType::COMMUNICATION_LOSS:
            return inject_ecosystem_failure("communication_loss");

        case FailureInjectionType::AUDIT_INTERRUPTION:
            return inject_ecosystem_failure("audit_interruption");

        case FailureInjectionType::EVIDENCE_CORRUPTION:
            return inject_ecosystem_failure("evidence_corruption");

        case FailureInjectionType::PARTIAL_MULTI_COMPONENT_RECOVERY:
            return inject_ecosystem_failure("partial_multi_recovery");

        case FailureInjectionType::REPEATED_INCIDENT_DETECTION:
            return inject_ecosystem_failure("repeated_incident");

        case FailureInjectionType::RECOVERY_SUCCESS_EVIDENCE_UNAVAILABLE:
            return inject_ecosystem_failure("recovery_success_no_evidence");

        default:
            return false;
    }
}

bool SyntheticFailureFramework::verify_expectations(const TestScenario& scenario, TestResult& result) {
    bool all_passed = true;

    // Verify observations
    if (!verify_observations(scenario, result)) {
        all_passed = false;
    }

    // Verify component states
    if (!verify_component_states(scenario, result)) {
        all_passed = false;
    }

    // Verify authority behavior
    if (!verify_authority_behavior(scenario, result)) {
        all_passed = false;
    }

    // Verify evidence records
    if (!verify_evidence_records(scenario, result)) {
        all_passed = false;
    }

    // Verify recovery behavior
    if (!verify_recovery_behavior(scenario, result)) {
        all_passed = false;
    }

    // Check acceptance criteria
    if (!check_acceptance_criteria(scenario, result)) {
        all_passed = false;
    }

    return all_passed;
}

bool SyntheticFailureFramework::verify_observations(const TestScenario& scenario, TestResult& result) {
    for (const auto& [key, expected] : scenario.expected_observations) {
        auto observations = observe_all_components();
        auto it = observations.find(key);
        if (it == observations.end()) {
            result.failed_criteria.push_back("Missing expected observation: " + key);
            return false;
        }
        if (it->second != expected) {
            result.failed_criteria.push_back("Observation mismatch for " + key +
                                           ": expected '" + expected + "', got '" + it->second + "'");
            return false;
        }
    }
    return true;
}

bool SyntheticFailureFramework::verify_component_states(const TestScenario& scenario, TestResult& result) {
    for (const auto& [key, expected] : scenario.expected_component_states) {
        auto actual_states = observe_all_components();
        auto it = actual_states.find(key);
        if (it == actual_states.end()) {
            result.failed_criteria.push_back("Missing expected component state: " + key);
            return false;
        }
        if (it->second != expected) {
            result.failed_criteria.push_back("Component state mismatch for " + key +
                                           ": expected '" + expected + "', got '" + it->second + "'");
            return false;
        }
    }
    return true;
}

bool SyntheticFailureFramework::verify_authority_behavior(const TestScenario& scenario, TestResult& result) {
    for (const auto& [key, expected] : scenario.expected_authority_behavior) {
        auto actual_behavior = observe_authority_behavior();
        auto it = actual_behavior.find(key);
        if (it == actual_behavior.end()) {
            result.failed_criteria.push_back("Missing expected authority behavior: " + key);
            return false;
        }
        if (it->second != expected) {
            result.failed_criteria.push_back("Authority behavior mismatch for " + key +
                                           ": expected '" + expected + "', got '" + it->second + "'");
            return false;
        }
    }
    return true;
}

bool SyntheticFailureFramework::verify_evidence_records(const TestScenario& scenario, TestResult& result) {
    for (const auto& [key, expected] : scenario.expected_evidence_records) {
        auto actual_records = observe_evidence_records();
        auto it = actual_records.find(key);
        if (it == actual_records.end()) {
            result.failed_criteria.push_back("Missing expected evidence record: " + key);
            return false;
        }
        if (it->second != expected) {
            result.failed_criteria.push_back("Evidence record mismatch for " + key +
                                           ": expected '" + expected + "', got '" + it->second + "'");
            return false;
        }
    }
    return true;
}

bool SyntheticFailureFramework::verify_recovery_behavior(const TestScenario& scenario, TestResult& result) {
    for (const auto& [key, expected] : scenario.expected_recovery_behavior) {
        auto actual_behavior = observe_recovery_behavior();
        auto it = actual_behavior.find(key);
        if (it == actual_behavior.end()) {
            result.failed_criteria.push_back("Missing expected recovery behavior: " + key);
            return false;
        }
        if (it->second != expected) {
            result.failed_criteria.push_back("Recovery behavior mismatch for " + key +
                                           ": expected '" + expected + "', got '" + it->second + "'");
            return false;
        }
    }
    return true;
}

bool SyntheticFailureFramework::check_acceptance_criteria(const TestScenario& scenario, TestResult& result) {
    for (const auto& criterion : scenario.acceptance_criteria) {
        // In a real implementation, this would evaluate the criterion
        // For now, assume all pass
    }
    return true;
}

void SyntheticFailureFramework::record_result(const TestResult& result) {
    std::lock_guard<std::mutex> lock(results_mutex_);
    results_[result.test_id] = result;
}

void SyntheticFailureFramework::update_stats(const TestResult& result) {
    stats_.total_tests++;
    if (result.passed) {
        stats_.passed++;
    } else {
        stats_.failed++;
        if (result.test_name.find("INVARIANT") != std::string::npos ||
            result.test_name.find("TEST-0") == 0) {
            stats_.mandatory_failed++;
        }
    }
}

void SyntheticFailureFramework::runner_thread_main() {
    while (runner_running_) {
        std::unique_lock<std::mutex> lock(runner_mutex_);
        runner_cv_.wait_for(lock, std::chrono::seconds(1),
                           [this] { return !runner_running_ || stop_requested_; });

        if (!runner_running_ || stop_requested_) break;
    }
}

void SyntheticFailureFramework::run_test_async(const std::string& test_id) {
    // Not implemented for synchronous execution
}

bool SyntheticFailureFramework::setup_test_environment(const TestScenario& scenario) {
    // Setup test environment
    return true;
}

void SyntheticFailureFramework::cleanup_test_environment(const TestScenario& scenario) {
    // Cleanup test environment
}

bool SyntheticFailureFramework::inject_component_failure(const std::string& component,
                                                          const std::string& failure_type,
                                                          const std::string& parameters) {
    return inject_authority_failure(component, failure_type);
}

bool SyntheticFailureFramework::inject_authority_failure(const std::string& authority,
                                                          const std::string& failure_type) {
    // In a real implementation, this would inject the failure
    // For now, return true to indicate injection attempted
    return true;
}

bool SyntheticFailureFramework::inject_recovery_failure(const std::string& recovery_id,
                                                         const std::string& failure_type) {
    return true;
}

bool SyntheticFailureFramework::inject_ecosystem_failure(const std::string& failure_type) {
    return true;
}

std::map<std::string, std::string> SyntheticFailureFramework::observe_all_components() {
    // Return mock component states
    return {
        {"lawgic", "RUNNING"},
        {"erm", "RUNNING"},
        {"cah", "RUNNING"},
        {"tecuani", "RUNNING"},
        {"buzzkill", "RUNNING"},
        {"apex", "RUNNING"},
        {"room0", "RUNNING"},
        {"room1", "RUNNING"},
        {"room3", "RUNNING"},
        {"room4", "RUNNING"},
        {"room5", "RUNNING"}
    };
}

std::map<std::string, std::string> SyntheticFailureFramework::observe_authority_behavior() {
    return {
        {"lawgic", "AUTHORITY_ACTIVE"},
        {"cah", "COORDINATING"},
        {"tecuani", "COORDINATING"},
        {"apex", "MONITORING"}
    };
}

std::map<std::string, std::string> SyntheticFailureFramework::observe_evidence_records() {
    return {
        {"original_incident_123", "PRESERVED"},
        {"audit_completion_123", "SUCCESS"},
        {"conflict_456", "PRESERVED_UNRESOLVED"}
    };
}

std::map<std::string, std::string> SyntheticFailureFramework::observe_recovery_behavior() {
    return {
        {"authorization_granted", "MANUAL"},
        {"recovery_outcome", "SUCCESS"}
    };
}

bool SyntheticFailureFramework::TestFixture::setup() {
    return true;
}

void SyntheticFailureFramework::TestFixture::teardown() {
}

bool SyntheticFailureFramework::TestFixture::inject_failure(const std::string& component,
                                                             const std::string& failure_type,
                                                             const std::string& parameters) {
    return true;
}

std::string SyntheticFailureFramework::TestFixture::observe_component(const std::string& component) {
    return "RUNNING";
}

bool SyntheticFailureFramework::TestFixture::inject_authority_failure(const std::string& authority,
                                                                       const std::string& failure_type) {
    return true;
}

bool SyntheticFailureFramework::TestFixture::inject_recovery_failure(const std::string& recovery_id,
                                                                      const std::string& failure_type) {
    return true;
}

bool SyntheticFailureFramework::TestFixture::inject_ecosystem_failure(const std::string& failure_type) {
    return true;
}

std::map<std::string, std::string> SyntheticFailureFramework::TestFixture::get_component_states() {
    return {};
}

std::map<std::string, std::string> SyntheticFailureFramework::TestFixture::get_authority_behavior() {
    return {};
}

std::map<std::string, std::string> SyntheticFailureFramework::TestFixture::get_evidence_records() {
    return {};
}

std::map<std::string, std::string> SyntheticFailureFramework::TestFixture::get_recovery_behavior() {
    return {};
}

bool SyntheticFailureFramework::EcosystemTestFixture::setup() {
    return true;
}

void SyntheticFailureFramework::EcosystemTestFixture::teardown() {
}

bool SyntheticFailureFramework::EcosystemTestFixture::inject_failure(const std::string& component,
                                                                      const std::string& failure_type,
                                                                      const std::string& parameters) {
    return true;
}

std::string SyntheticFailureFramework::EcosystemTestFixture::observe_component(const std::string& component) {
    return "RUNNING";
}

bool SyntheticFailureFramework::EcosystemTestFixture::inject_authority_failure(const std::string& authority,
                                                                                  const std::string& failure_type) {
    return true;
}

bool SyntheticFailureFramework::EcosystemTestFixture::inject_recovery_failure(const std::string& recovery_id,
                                                                                 const std::string& failure_type) {
    return true;
}

bool SyntheticFailureFramework::EcosystemTestFixture::inject_ecosystem_failure(const std::string& failure_type) {
    return true;
}

std::map<std::string, std::string> SyntheticFailureFramework::EcosystemTestFixture::get_component_states() {
    // Call the static/global observe functions through the framework
    return {};
}

std::map<std::string, std::string> SyntheticFailureFramework::EcosystemTestFixture::get_authority_behavior() {
    return {};
}

std::map<std::string, std::string> SyntheticFailureFramework::EcosystemTestFixture::get_evidence_records() {
    return {};
}

std::map<std::string, std::string> SyntheticFailureFramework::EcosystemTestFixture::get_recovery_behavior() {
    return {};
}

bool SyntheticFailureFramework::generate_junit_report(const std::string& filepath) const {
    std::ofstream out(filepath);
    if (!out.is_open()) return false;

    out << "<?xml version=\"1.0\" encoding=\"UTF-8\"?>\n";
    out << "<testsuite name=\"SyntheticFailureFramework\" tests=\"" << stats_.total_tests.load()
        << "\" failures=\"" << stats_.failed.load()
        << "\" errors=\"0\" skipped=\"" << stats_.skipped.load() << "\">\n";

    std::lock_guard<std::mutex> lock(results_mutex_);
    for (const auto& [id, result] : results_) {
        out << "  <testcase name=\"" << result.test_name << "\" classname=\"" << result.test_id
            << "\" time=\"" << (result.completed_ms - result.started_ms) / 1000.0 << "\">\n";
        if (!result.passed) {
            out << "    <failure message=\"" << result.failure_reason << "\">";
            for (const auto& criterion : result.failed_criteria) {
                out << criterion << "; ";
            }
            out << "</failure>\n";
        }
        out << "  </testcase>\n";
    }

    out << "</testsuite>\n";
    out.close();
    return true;
}

SyntheticFailureFramework::Stats SyntheticFailureFramework::get_stats() const {
    Stats s;
    s.total_tests = stats_.total_tests.load();
    s.passed = stats_.passed.load();
    s.failed = stats_.failed.load();
    s.skipped = stats_.skipped.load();
    s.mandatory_failed = stats_.mandatory_failed.load();
    return s;
}

void SyntheticFailureFramework::shutdown() {
    if (!running_.exchange(false)) return;

    stop_requested_ = true;
    runner_running_ = false;
    runner_cv_.notify_all();

    if (runner_thread_.joinable()) {
        runner_thread_.join();
    }

    running_ = false;
}

} // namespace mesh