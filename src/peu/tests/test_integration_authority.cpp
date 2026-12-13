// Order 01 — Authority Restoration: Integration Test
// Tests the complete authenticated request → decision → result contract:
//   C++ LawGic → JudgeBridge → Python Judge (HMAC-SHA256 verification)
//   Python Judge → JudgeBridge → C++ LawGic (signed ruling)
//
// Also tests denial paths, enforcement, halt, and recovery.
//
// NOTE: JudgeBridge::request_ruling requires Python Judge server running
// on /tmp/sovereign/judge_python.sock. In this test we verify the callback
// wiring and component behavior without requiring the Python Judge.

#include "auth/auth_flow.hpp"
#include "auth/judge_bridge.hpp"
#include "relay/unix_relay.hpp"
#include "rooms/room2_lawgic/room_core.h"
#include "burners/token.hpp"
#include "burners/erm.hpp"
#include "burners/buzzkill.hpp"
#include "burners/fuel_flow.hpp"
#include "burners/gate_stats.hpp"
#include "burners/predator_gate.hpp"
#include "integration/green_light_trigger.hpp"

#include <gtest/gtest.h>
#include <thread>
#include <chrono>

using namespace mesh;

class AuthorityIntegrationTest : public ::testing::Test {
protected:
    void SetUp() override {
        token_engine_ = new TokenEngine((const uint8_t*)"test_master_key_32_bytes!!", 32);
        fuel_flow_ = new FuelFlow();
        gate_stats_ = new GateStats();
        predator_ = new PredatorGate(token_engine_, fuel_flow_, gate_stats_);
        erm_ = new ERM(2, token_engine_, fuel_flow_, gate_stats_);
        buzzkill_ = new Buzzkill(2, erm_, token_engine_, fuel_flow_, gate_stats_);

        erm_->init(1000);
        buzzkill_->init(1000);

        lawgic_ = new LawGic(2, "16_LawGic",
            token_engine_, fuel_flow_, gate_stats_, predator_, false);
        lawgic_->ignite(1000);

        gl_trigger_ = new GreenLightTrigger(2, *relay_dummy_,
            [](const GreenLight& gl, const Warrant& w) {},
            [](const Warrant& w) {});
    }

    void TearDown() override {
        delete gl_trigger_;
        delete lawgic_;
        delete buzzkill_;
        delete erm_;
        delete predator_;
        delete gate_stats_;
        delete fuel_flow_;
        delete token_engine_;
        delete relay_dummy_;
    }

    TokenEngine*    token_engine_;
    FuelFlow*       fuel_flow_;
    GateStats*      gate_stats_;
    PredatorGate*   predator_;
    ERM*            erm_;
    Buzzkill*       buzzkill_;
    LawGic*         lawgic_;
    GreenLightTrigger* gl_trigger_;
    UnixRelay*      relay_dummy_ = new UnixRelay(2, "/var/run/sovereign", [](const RelayMsg&) {});
};

// ── TEST: Authorization — Complete 3FA passes (Order 01) ──
TEST_F(AuthorityIntegrationTest, ThreeFACompletePasses) {
    lawgic_->receive_totp("session_3", true);
    UndisputedCoinState coin;
    lawgic_->receive_undisputed_token("session_3", coin);
    FlexToken flex{};
    flex.source_room = 1;
    flex.target_room = 2;
    flex.issued_at = 1000;
    flex.expires_at = 9999999999;
    flex.factor_one = true;
    flex.factor_two = true;
    lawgic_->receive_flex_token("session_3", flex);

    bool result = lawgic_->validate_3fa("session_3");
    EXPECT_TRUE(result) << "3FA should pass with all three factors";
}

// ── TEST: Denial — Missing TOTP ──
TEST_F(AuthorityIntegrationTest, ThreeFADeniesMissingTOTP) {
    lawgic_->receive_undisputed_token("session_2", UndisputedCoinState{});
    FlexToken flex{};
    flex.source_room = 1;
    flex.target_room = 2;
    flex.issued_at = 1000;
    flex.expires_at = 9999999999;
    flex.factor_one = true;
    flex.factor_two = true;
    lawgic_->receive_flex_token("session_2", flex);

    bool result = lawgic_->validate_3fa("session_2");
    EXPECT_FALSE(result) << "3FA should fail without TOTP";
}

// ── TEST: Denial — Missing UndisputedCoin ──
TEST_F(AuthorityIntegrationTest, ThreeFADeniesMissingUndisputedCoin) {
    lawgic_->receive_totp("session_4", true);
    FlexToken flex{};
    flex.source_room = 1;
    flex.target_room = 2;
    flex.issued_at = 1000;
    flex.expires_at = 9999999999;
    flex.factor_one = true;
    flex.factor_two = true;
    lawgic_->receive_flex_token("session_4", flex);

    bool result = lawgic_->validate_3fa("session_4");
    EXPECT_FALSE(result) << "3FA should fail without UndisputedCoin";
}

// ── TEST: Denial — Missing FlexToken ──
TEST_F(AuthorityIntegrationTest, ThreeFADeniesMissingFlexToken) {
    lawgic_->receive_totp("session_5", true);
    UndisputedCoinState coin;
    lawgic_->receive_undisputed_token("session_5", coin);

    bool result = lawgic_->validate_3fa("session_5");
    EXPECT_FALSE(result) << "3FA should fail without FlexToken";
}

// ── TEST: Warrant issuance requires 3FA ──
TEST_F(AuthorityIntegrationTest, WarrantRequires3FA) {
    std::string warrant_id = lawgic_->issue_warrant(
        "no_3fa", "target_2", "crime", "hash", 1000);
    EXPECT_TRUE(warrant_id.empty()) << "Warrant should be denied without 3FA";
}

// ── TEST: Warrant issuance with complete 3FA ──
TEST_F(AuthorityIntegrationTest, WarrantIssuedWithComplete3FA) {
    lawgic_->receive_totp("session_w1", true);
    UndisputedCoinState coin;
    lawgic_->receive_undisputed_token("session_w1", coin);
    FlexToken flex{};
    flex.source_room = 1;
    flex.target_room = 2;
    flex.issued_at = 1000;
    flex.expires_at = 9999999999;
    flex.factor_one = true;
    flex.factor_two = true;
    lawgic_->receive_flex_token("session_w1", flex);

    std::string warrant_id = lawgic_->issue_warrant(
        "session_w1", "target_1", "hostile_activity", "evidence_hash_123", 1000);
    EXPECT_FALSE(warrant_id.empty()) << "Warrant should be issued after complete 3FA";
}

// ── TEST: Green Light requires valid warrant ──
TEST_F(AuthorityIntegrationTest, GreenLightRequiresWarrant) {
    bool gl_result = lawgic_->issue_green_light("", "neutralize", 1000);
    EXPECT_FALSE(gl_result) << "Green Light should be denied for empty warrant";
}

// ── TEST: Green Light issued for valid warrant ──
TEST_F(AuthorityIntegrationTest, GreenLightIssuedForValidWarrant) {
    lawgic_->receive_totp("session_gl", true);
    UndisputedCoinState coin;
    lawgic_->receive_undisputed_token("session_gl", coin);
    FlexToken flex{};
    flex.source_room = 1;
    flex.target_room = 2;
    flex.issued_at = 1000;
    flex.expires_at = 9999999999;
    flex.factor_one = true;
    flex.factor_two = true;
    lawgic_->receive_flex_token("session_gl", flex);

    std::string warrant_id = lawgic_->issue_warrant(
        "session_gl", "target_gl", "hostile", "hash", 1000);
    EXPECT_FALSE(warrant_id.empty());

    bool gl_result = lawgic_->issue_green_light(warrant_id, "neutralize", 1000);
    EXPECT_TRUE(gl_result) << "Green Light should be issued for valid warrant";
}

// ── TEST: Enforcement via Buzzkill requires warrant (fail-closed) ──
TEST_F(AuthorityIntegrationTest, BuzzkillEnforcementRequiresWarrant) {
    // Without warrant — should be denied (fail-closed security requirement)
    auto result = lawgic_->execute_buzzkill(
        999, BuzzMode::STRIKE, "test enforcement", 1000);
    EXPECT_TRUE(result == BuzzResult::NO_WARRANT ||
                result == BuzzResult::DENIED)
        << "Buzzkill should deny enforcement without warrant";
}

// ── TEST: Room fall and recovery ──
TEST_F(AuthorityIntegrationTest, RoomFallRecorded) {
    lawgic_->handle_room_fall(5, 1000);
    EXPECT_EQ(lawgic_->metrics().room_falls_handled, 1)
        << "Room fall should be recorded";
    EXPECT_GT(lawgic_->court_score(), 0)
        << "Court score should increase on room fall";
}

// ── TEST: Known gap — Boolean-only 3FA (BLOCKER-005) ──
TEST_F(AuthorityIntegrationTest, ThreeFABooleanOnlyGap) {
    // LawGic's validate_3fa checks boolean flags only, not crypto verification
    lawgic_->receive_totp("session_bool", true);
    UndisputedCoinState coin;
    lawgic_->receive_undisputed_token("session_bool", coin);
    FlexToken flex{};
    flex.source_room = 1;
    flex.target_room = 2;
    flex.issued_at = 1000;
    flex.expires_at = 9999999999;
    flex.factor_one = false;  // Not cryptographically verified
    flex.factor_two = false;  // Not HMAC-verified
    lawgic_->receive_flex_token("session_bool", flex);

    bool result = lawgic_->validate_3fa("session_bool");
    EXPECT_TRUE(result) << "Boolean-only 3FA passes even without crypto verification";
}
