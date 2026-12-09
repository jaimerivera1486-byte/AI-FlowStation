// Order 03 — CAH Runtime: Integration Test
//
// Tests the complete operational lifecycle:
//   Incident → Evaluation → Authorization → Execution → Monitoring → Reporting
//
// Uses existing components only:
//   - LawGic (Room 2) = sole Green Light authority
//   - ERM = warrant/green light store
//   - Buzzkill = enforcement execution
//   - UnixRelay (authenticated) = IPC transport
// ════════════════════════════════════════════════════════

#include "../src/cah/cah_coordinator.hpp"
#include "../src/rooms/room2_lawgic/room_core.h"
#include "../src/auth/auth_flow.hpp"
#include "../src/relay/unix_relay.hpp"
#include "../src/integration/green_light_trigger.hpp"
#include "../src/integration/erm_bridge.hpp"
#include "../src/burners/token.hpp"
#include "../src/burners/fuel_flow.hpp"
#include "../src/burners/gate_stats.hpp"
#include "../src/burners/predator_gate.hpp"
#include "../src/burners/erm.hpp"
#include "../src/burners/buzzkill.hpp"

#include <gtest/gtest.h>
#include <thread>
#include <chrono>

using namespace mesh;

class CAHIntegrationTest : public ::testing::Test {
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

        relay_ = new UnixRelay(2, "/var/run/sovereign", [](const RelayMsg&) {});
        relay_->start();

        gl_trigger_ = new GreenLightTrigger(2, *relay_,
            [](const GreenLight& gl, const Warrant& w) {},
            [](const Warrant& w) {});

        erm_bridge_ = new ErmBridge(3, *relay_, *gl_trigger_, "/tmp/sovereign/erm.sock");

        cah_ = new CAHCoordinator(
            2, *lawgic_, *relay_, *gl_trigger_, *erm_bridge_,
            buzzkill_, erm_
        );
    }

    void TearDown() override {
        delete cah_;
        delete erm_bridge_;
        delete gl_trigger_;
        delete relay_;
        delete lawgic_;
        delete buzzkill_;
        delete erm_;
        delete predator_;
        delete gate_stats_;
        delete fuel_flow_;
        delete token_engine_;
    }

    // ── Helper: Complete 3FA for a session ──
    void setup_complete_3fa(const std::string& session_id) {
        lawgic_->receive_totp(session_id, true);
        UndisputedCoinState coin;
        lawgic_->receive_undisputed_token(session_id, coin);
        FlexToken flex{};
        flex.source_room = 1;
        flex.target_room = 2;
        flex.issued_at = 1000;
        flex.expires_at = 9999999999;
        flex.factor_one = true;
        flex.factor_two = true;
        lawgic_->receive_flex_token(session_id, flex);
    }

    TokenEngine*    token_engine_;
    FuelFlow*       fuel_flow_;
    GateStats*      gate_stats_;
    PredatorGate*   predator_;
    ERM*            erm_;
    Buzzkill*       buzzkill_;
    UnixRelay*      relay_;
    GreenLightTrigger* gl_trigger_;
    ErmBridge*      erm_bridge_;
    LawGic*         lawgic_;
    CAHCoordinator* cah_;
};

// ── TEST: Complete CAH lifecycle — authorized enforcement ──
// Uses numeric target ID (Buzzkill requires numeric for stoull)
// Zero tolerance for ROOM_FALL → no warrant needed
TEST_F(CAHIntegrationTest, FullLifecycleAuthorizedEnforcement) {
    setup_complete_3fa("sess_1");

    IncidentRecord incident;
    incident.incident_id = 1;
    incident.target_id = "1";  // Numeric — Buzzkill compatibility
    incident.session_id = "sess_1";
    incident.reporting_room = 3;
    incident.incident_type = IncidentType::HOSTILE_CONNECT;
    incident.threat_level = ThreatLevel::HIGH;
    incident.status = IncidentStatus::CREATED;
    incident.detected_ms = 1000;
    strncpy(incident.evidence, "hostile_connection_detected",
            sizeof(incident.evidence) - 1);

    cah_->process_incident(incident);

    // After processing, incident should be resolved
    EXPECT_EQ(incident.status, IncidentStatus::RESOLVED)
        << "Incident should be resolved after full lifecycle";
    EXPECT_GT(incident.enforcement_count, 0)
        << "Enforcement should have been executed";
    EXPECT_GT(cah_->metrics().incidents_created.load(), 0);
    EXPECT_GT(cah_->metrics().incidents_evaluated.load(), 0);
}

// ── TEST: Fail-closed — low threat, no enforcement ──
// Threat too low for warrant threshold
TEST_F(CAHIntegrationTest, FailClosedNoAuthorizationWithoutEvidence) {
    setup_complete_3fa("sess_2");

    IncidentRecord incident;
    incident.incident_id = 2;
    incident.target_id = "2";
    incident.session_id = "sess_2";
    incident.reporting_room = 3;
    incident.incident_type = IncidentType::TOKEN_INVALID;
    incident.threat_level = ThreatLevel::LOW;
    incident.status = IncidentStatus::CREATED;
    incident.detected_ms = 1000;
    strncpy(incident.evidence, "minor_token_issue",
            sizeof(incident.evidence) - 1);

    cah_->process_incident(incident);

    // Should NOT execute enforcement without sufficient threat
    EXPECT_NE(incident.status, IncidentStatus::EXECUTED)
        << "Enforcement should not execute without sufficient threat";
}

// ── TEST: Zero tolerance enforcement ──
// ROOM_FALL is zero tolerance — no warrant needed, but CAH still processes
TEST_F(CAHIntegrationTest, ZeroToleranceEnforcement) {
    setup_complete_3fa("sess_3");

    IncidentRecord incident;
    incident.incident_id = 3;
    incident.target_id = "3";
    incident.session_id = "sess_3";
    incident.reporting_room = 3;
    incident.incident_type = IncidentType::ROOM_FALL;
    incident.threat_level = ThreatLevel::CRITICAL;
    incident.status = IncidentStatus::CREATED;
    incident.detected_ms = 1000;
    strncpy(incident.evidence, "room_5_fallen",
            sizeof(incident.evidence) - 1);

    cah_->process_incident(incident);

    // Zero tolerance should execute enforcement and resolve
    EXPECT_EQ(incident.status, IncidentStatus::RESOLVED)
        << "Zero tolerance should execute enforcement and resolve";
    EXPECT_GT(incident.enforcement_count, 0)
        << "Enforcement count should be > 0";
}

// ── TEST: Incident tracking ──
TEST_F(CAHIntegrationTest, IncidentTracking) {
    IncidentRecord incident1;
    incident1.incident_id = 10;
    incident1.target_id = "10";
    incident1.session_id = "sess_10";
    incident1.reporting_room = 3;
    incident1.incident_type = IncidentType::MESH_PROBE;
    incident1.threat_level = ThreatLevel::MEDIUM;
    incident1.status = IncidentStatus::CREATED;
    incident1.detected_ms = 1000;

    cah_->process_incident(incident1);

    // Verify incident is tracked
    const IncidentRecord* tracked = cah_->get_incident("10");
    ASSERT_NE(tracked, nullptr) << "Incident should be tracked";
    EXPECT_EQ(tracked->target_id, "10");

    // Non-existent target
    const IncidentRecord* missing = cah_->get_incident("999");
    EXPECT_EQ(missing, nullptr) << "Non-existent incident should not be found";

    EXPECT_GT(cah_->incident_count(), 0);
}

// ── TEST: CAH metrics ──
TEST_F(CAHIntegrationTest, MetricsTracked) {
    uint64_t before = cah_->metrics().incidents_created.load();

    IncidentRecord incident;
    incident.incident_id = 20;
    incident.target_id = "20";
    incident.session_id = "sess_20";
    incident.reporting_room = 3;
    incident.incident_type = IncidentType::BRUTE_FORCE;
    incident.threat_level = ThreatLevel::MEDIUM;
    incident.status = IncidentStatus::CREATED;
    incident.detected_ms = 1000;

    cah_->process_incident(incident);

    EXPECT_GT(cah_->metrics().incidents_created.load(), before);
}

// ── TEST: Relay message handling ──
TEST_F(CAHIntegrationTest, RelayMessageHandling) {
    // Simulate an ALARM message from Room 3
    RelayMsg msg(3, 255, RelayMsgType::ALARM,
                 "target_alarm|3|evidence_alarm|2");

    // Should not crash when processing ALARM
    cah_->handle_relay_message(msg);
}

// ── TEST: LawGic accessors work ──
TEST_F(CAHIntegrationTest, LawGicAccessors) {
    // Verify LawGic getters return valid pointers
    EXPECT_NE(lawgic_->get_erm(), nullptr);
    EXPECT_NE(lawgic_->get_buzzkill(), nullptr);
}
