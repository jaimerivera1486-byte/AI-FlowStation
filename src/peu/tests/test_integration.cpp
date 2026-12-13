#include "../src/auth/judge_bridge.hpp"
#include "../src/auth/auth_flow.hpp"
#include "../src/integration/erm_bridge.hpp"
#include "../src/integration/green_light_trigger.hpp"
#include "../src/relay/unix_relay.hpp"
#include <iostream>
#include <sstream>
#include <thread>
#include <chrono>
#include <string>
#include <vector>
#include <atomic>

using namespace mesh;

static const std::string TEST_SOCK_DIR = "/tmp/sovereign_test/";
static const std::string JUDGE_SOCK    = "/tmp/sovereign/judge_python.sock";
static const std::string ERM_SOCK      = "/tmp/sovereign/erm_python.sock";

void print_header(const std::string& msg) {
    std::cout << "\n" << std::string(60, '=') << "\n";
    std::cout << msg << "\n";
    std::cout << std::string(60, '=') << "\n";
}

// ──────────────────────────────────────────────────────
// TEST 1 — JudgeBridge
// ──────────────────────────────────────────────────────
void test_judge_bridge() {
    print_header("TEST 1: JudgeBridge — C++ → Python ruling");

    UnixRelay relay(2, TEST_SOCK_DIR, [](const RelayMsg&) {});
    if (!relay.start()) { std::cout << "✗ Relay failed\n"; return; }

    JudgeBridge bridge(relay, JUDGE_SOCK);

    UndisputedToken undisputed;
    undisputed.token_data     = "test_coin_token_12345";
    undisputed.signature      = "coin_signature_abc";
    undisputed.issued_at_ms   = 0;
    undisputed.expires_at_ms  = 9999999999999LL;
    undisputed.issued_by_room = 3;

    FlexToken flex;
    flex.token_data     = "test_flex_token_67890";
    flex.signature      = "flex_signature_xyz";
    flex.issued_at_ms   = 0;
    flex.expires_at_ms  = 9999999999999LL;
    flex.issued_by_room = 4;

    std::cout << "[TEST] Checking Python Judge is alive...\n";
    if (!bridge.judge_alive()) {
        std::cout << "✗ Python Judge not reachable\n";
        relay.stop();
        return;
    }
    std::cout << "✓ Python Judge alive\n";

    std::cout << "[TEST] Requesting ruling...\n";
    auto ruling = bridge.request_ruling("test_session_001", undisputed, flex);

    if (ruling.valid()) {
        std::cout << "✓ Ruling received:\n"
                  << "  - Ruling ID:        " << ruling.ruling_id        << "\n"
                  << "  - Coin verified:    " << (ruling.coin_verified    ? "YES" : "NO") << "\n"
                  << "  - Flex verified:    " << (ruling.flex_verified    ? "YES" : "NO") << "\n"
                  << "  - Factors complete: " << (ruling.factors_complete ? "YES" : "NO") << "\n";
    } else {
        std::cout << "✗ Ruling INVALID or timed out\n"
                  << "  ruling_id='" << ruling.ruling_id << "'\n";
    }

    relay.stop();
}

// ──────────────────────────────────────────────────────
// TEST 2 — ErmBridge
// ──────────────────────────────────────────────────────
void test_erm_bridge() {
    print_header("TEST 2: ErmBridge — Evidence scoring");

    UnixRelay relay(3, TEST_SOCK_DIR, [](const RelayMsg&) {});
    if (!relay.start()) { std::cout << "✗ Relay failed\n"; return; }

    GreenLightTrigger gl_trigger(3, relay, nullptr, nullptr);
    ErmBridge erm(3, relay, gl_trigger, ERM_SOCK);

    erm.set_scored_callback([](const EvidenceBundle& b) {
        std::cout << "\n[ERM RESULT]\n"
                  << "  - Bundle:   " << b.bundle_id  << "\n"
                  << "  - Target:   " << b.target_id  << "\n"
                  << "  - Score:    " << b.score      << "\n"
                  << "  - Passed:   " << (b.score_passed ? "YES ⚠" : "NO") << "\n";
    });

    std::cout << "\n[TEST] Submitting LOW severity evidence...\n";
    erm.submit_evidence("sess_low", "user_9001",
        { "FAILED_AUTH_ATTEMPT", "SUSPICIOUS_IP:192.168.1.100" });
    std::this_thread::sleep_for(std::chrono::milliseconds(500));

    std::cout << "\n[TEST] Submitting HIGH severity evidence...\n";
    erm.submit_evidence("sess_high", "user_9001",
        { "TOKEN_THEFT_DETECTED", "ACCOUNT_TAKEOVER",
          "MULTIPLE_FAILED_LOGINS:10", "PRIVILEGE_ESCALATION" });
    std::this_thread::sleep_for(std::chrono::milliseconds(500));

    relay.stop();
}

// ──────────────────────────────────────────────────────
// TEST 3 — GreenLightTrigger
// ──────────────────────────────────────────────────────
void test_green_light_trigger() {
    print_header("TEST 3: GreenLightTrigger — Warrant + GL → Buzzkill");

    UnixRelay relay(2, TEST_SOCK_DIR, [](const RelayMsg&) {});
    if (!relay.start()) { std::cout << "✗ Relay failed\n"; return; }

    bool buzzkill_fired = false;
    bool warrant_fired  = false;

    GreenLightTrigger trigger(
        2, relay,
        [&](const GreenLight& gl, const Warrant& w) {
            buzzkill_fired = true;
            std::cout << "✓ BUZZKILL FIRED\n"
                      << "  - GL ID:   " << gl.gl_id     << "\n"
                      << "  - Target:  " << gl.target_id << "\n"
                      << "  - Action:  " << gl.action    << "\n"
                      << "  - Warrant: " << w.warrant_id << "\n"
                      << "  - Crime:   " << w.crime      << "\n";
        },
        [&](const Warrant& w) {
            warrant_fired = true;
            std::cout << "✓ WARRANT RECEIVED\n"
                      << "  - ID:     " << w.warrant_id << "\n"
                      << "  - Target: " << w.target_id  << "\n"
                      << "  - Crime:  " << w.crime      << "\n";
        }
    );

    std::cout << "[TEST] Issuing warrant...\n";
    std::string warrant_id = trigger.issue_warrant(
        "test_session_001", "user_9001", "room_1",
        "TOKEN_THEFT", "evidence_hash_abc123", "judge_sig_xyz"
    );
    std::cout << (!warrant_id.empty()
        ? "✓ Warrant issued: " + warrant_id + "\n"
        : "✗ Warrant failed\n");

    std::this_thread::sleep_for(std::chrono::milliseconds(200));

    std::cout << "[TEST] Issuing green light for warrant: "
              << warrant_id << "\n";
    bool gl_ok = trigger.issue_green_light(
        "test_session_001", "user_9001", "ZAP",
        warrant_id, "judge_sig_xyz"
    );
    std::cout << (gl_ok ? "✓ Green light issued\n" : "✗ Green light failed\n");

    std::this_thread::sleep_for(std::chrono::milliseconds(300));

    std::cout << "\n[SUMMARY]\n"
              << "  - Warrant fired:  " << (warrant_fired  ? "YES" : "NO") << "\n"
              << "  - Buzzkill fired: " << (buzzkill_fired ? "YES" : "NO") << "\n";

    relay.stop();
}

// ──────────────────────────────────────────────────────
// TEST 4 — Full Pipeline: ERM → ALARM → Room 2 → Buzzkill
// ──────────────────────────────────────────────────────
void test_full_pipeline() {
    print_header("TEST 4: Full Pipeline — ERM → ALARM → Warrant → Buzzkill");

    std::cout << "\nFlow:\n"
              << "  Room 3 detects threat\n"
              << "  → ERM scores evidence (Python)\n"
              << "  → Score >= 0.75 → relay_.alarm() → ALL rooms\n"
              << "  → Room 2 alarm handler → issue_warrant() + issue_green_light()\n"
              << "  → GreenLightTrigger fires Buzzkill\n\n";

    // ── Setup ──────────────────────────────────────────
    std::atomic<bool> alarm_received{false};
    std::atomic<bool> warrant_issued{false};
    std::atomic<bool> buzzkill_fired{false};

    // Must create gl_trigger2 before relay2 callback captures it
    // so we use a pointer and set it after construction
    GreenLightTrigger* gl2_ptr = nullptr;

    // ── Room 2: Judge — receives alarm, issues warrant+GL ──
    UnixRelay relay2(2, TEST_SOCK_DIR,
        [&](const RelayMsg& msg) {

            if (msg.type == RelayMsgType::ALARM) {
                alarm_received = true;
                std::cout << "[ROOM 2] 🚨 ALARM RECEIVED from Room "
                          << (int)msg.from_room << "\n";

                // Parse pipe-delimited alarm payload
                std::string payload = msg.get_payload();
                std::istringstream iss(payload);
                std::string bundle_id, session_id, target_id, evidence_hash;
                std::getline(iss, bundle_id,     '|');
                std::getline(iss, session_id,    '|');
                std::getline(iss, target_id,     '|');
                std::getline(iss, evidence_hash, '|');

                std::cout << "[ROOM 2] Target: " << target_id
                          << "  Bundle: " << bundle_id << "\n";

                if (!gl2_ptr) {
                    std::cout << "[ROOM 2] ✗ gl_trigger not ready\n";
                    return;
                }

                // Step 1: Issue warrant
                std::string wid = gl2_ptr->issue_warrant(
                    session_id, target_id, "room_3",
                    "TOKEN_THEFT", evidence_hash, "judge_auto_sig"
                );
                if (wid.empty()) {
                    std::cout << "[ROOM 2] ✗ Warrant failed\n";
                    return;
                }
                warrant_issued = true;
                std::cout << "[ROOM 2] ✓ Warrant issued: " << wid << "\n";

                // Step 2: Issue green light
                bool gl_ok = gl2_ptr->issue_green_light(
                    session_id, target_id, "ZAP",
                    wid, "judge_auto_sig"
                );
                std::cout << (gl_ok
                    ? "[ROOM 2] ✓ Green light issued\n"
                    : "[ROOM 2] ✗ Green light failed\n");
            }

            if (msg.type == RelayMsgType::GREEN_LIGHT) {
                std::cout << "[ROOM 2] ✅ GL broadcast received\n";
            }
        }
    );

    if (!relay2.start()) {
        std::cout << "✗ Room 2 relay failed\n";
        return;
    }

    // Now safe to create gl_trigger2 and set pointer
    GreenLightTrigger gl_trigger2(
        2, relay2,
        [&](const GreenLight& gl, const Warrant& w) {
            buzzkill_fired = true;
            std::cout << "\n✓ PIPELINE COMPLETE — BUZZKILL EXECUTED\n"
                      << "  - Target:   " << gl.target_id << "\n"
                      << "  - Action:   " << gl.action    << "\n"
                      << "  - Warrant:  " << w.warrant_id << "\n"
                      << "  - Crime:    " << w.crime      << "\n";
        },
        [&](const Warrant& w) {
            std::cout << "[ROOM 2] Warrant callback: " << w.warrant_id << "\n";
        }
    );
    gl2_ptr = &gl_trigger2;

    // ── Room 3: ERM — scores evidence, broadcasts alarm ──
    UnixRelay relay3(3, TEST_SOCK_DIR, [](const RelayMsg&) {});
    if (!relay3.start()) {
        std::cout << "✗ Room 3 relay failed\n";
        relay2.stop();
        return;
    }

    GreenLightTrigger gl_trigger3(3, relay3, nullptr, nullptr);
    ErmBridge erm(3, relay3, gl_trigger3, ERM_SOCK);

    erm.set_scored_callback([](const EvidenceBundle& b) {
        std::cout << "[PIPELINE] ERM score: " << b.score
                  << (b.score_passed ? " ✓ PASS\n" : " ✗ FAIL\n");
    });

    // ── Fire ──────────────────────────────────────────
    std::cout << "[PIPELINE] Room 3 submitting evidence...\n";
    erm.submit_evidence("pipeline_session_001", "user_9001",
        { "TOKEN_THEFT_DETECTED", "ACCOUNT_TAKEOVER",
          "MULTIPLE_FAILED_LOGINS:10", "PRIVILEGE_ESCALATION" });

    // Give ALARM → warrant → GL → buzzkill chain time to complete
    std::this_thread::sleep_for(std::chrono::milliseconds(800));

    // ── Results ───────────────────────────────────────
    std::cout << "\n[PIPELINE SUMMARY]\n"
              << "  - Alarm received:  " << (alarm_received ? "YES ✓" : "NO ✗") << "\n"
              << "  - Warrant issued:  " << (warrant_issued ? "YES ✓" : "NO ✗") << "\n"
              << "  - Buzzkill fired:  " << (buzzkill_fired ? "YES ✓" : "NO ✗") << "\n";

    relay3.stop();
    relay2.stop();
}

// ──────────────────────────────────────────────────────
// MAIN
// ──────────────────────────────────────────────────────
int main() {
    // Ensure socket dir exists
    system("mkdir -p /tmp/sovereign_test");

    std::cout << R"(
╔══════════════════════════════════════════════════════════╗
║  SOVEREIGN MESH — Integration Test Suite                ║
║  C++ ↔ Python Bridge Validation                         ║
╚══════════════════════════════════════════════════════════╝
)";
    std::cout << "[INFO] Python servers must be running:\n"
              << "       python3 python/sovereign/run_servers.py &\n\n";

    test_judge_bridge();
    std::this_thread::sleep_for(std::chrono::milliseconds(300));

    test_erm_bridge();
    std::this_thread::sleep_for(std::chrono::milliseconds(300));

    test_green_light_trigger();
    std::this_thread::sleep_for(std::chrono::milliseconds(300));

    test_full_pipeline();

    std::cout << R"(
╔══════════════════════════════════════════════════════════╗
║  ALL INTEGRATION TESTS COMPLETE ✓                       ║
╚══════════════════════════════════════════════════════════╝
)";
    return 0;
}
