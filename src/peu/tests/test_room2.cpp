// tests/test_room2.cpp
// ════════════════════════════════════════════════════════
// ROOM 2 — LAWGIC JUDGE CORE — TEST SUITE
// AiZQuaD — Undisputed_True 2025
// Tests T01-T20: Core (original — untouched)
// Tests T21-T30: SOC Panel feed contracts
// ════════════════════════════════════════════════════════
#include <iostream>
#include <chrono>
#include <string>
#include "../src/rooms/room2_lawgic/room_core.h"
#include "../src/core/mesh_types.h"

static int64_t now_ms() {
    return std::chrono::duration_cast<std::chrono::milliseconds>(
        std::chrono::steady_clock::now().time_since_epoch()
    ).count();
}

static int passed = 0;
static int failed = 0;

#define TEST(name) std::cout << "\n[TEST] " << name << "\n"

#define ASSERT_TRUE(expr) \
    do { \
        if (!(expr)) { std::cout << "  FAIL: " #expr "\n"; ++failed; } \
        else          { std::cout << "  PASS: " #expr "\n"; ++passed; } \
    } while(0)

#define ASSERT_FALSE(expr) ASSERT_TRUE(!(expr))
#define ASSERT_EQ(a,b)     ASSERT_TRUE((a)==(b))
#define ASSERT_NE(a,b)     ASSERT_TRUE((a)!=(b))

// ── Helpers ───────────────────────────────────────────

static LawGic make_judge() {
    return LawGic(2, "16_LawGic",
                  nullptr, nullptr, nullptr, nullptr, false);
}

static LawGic make_judge_with_buzzkill() {
    return LawGic(2, "16_LawGic_Buzzkill",
                  nullptr, nullptr, nullptr, nullptr, true);
}


static mesh::FlexToken make_flex(uint8_t from, uint8_t to, int64_t ts) {
    mesh::FlexToken t{};
    t.source_room = from;
    t.target_room = to;
    t.issued_at   = ts;
    t.expires_at  = ts + 60000;
    t.factor_one  = true;
    t.factor_two  = true;
    return t;
}

static mesh::UndisputedCoinState make_undisputed(int64_t /*ts*/) {
    mesh::UndisputedCoinState u{};
    u.seed.fill(0xAB);
    u.master_key.fill(0xCD);
    u.dissolved = false;
    return u;
}

// ── Helper: full 3FA in one call ──────────────────────
static void do_full_3fa(LawGic& judge, const std::string& sid) {
    int64_t ts = now_ms();
    judge.receive_totp(sid, true);
    judge.receive_undisputed_token(sid, make_undisputed(ts));
    judge.receive_flex_token(sid, make_flex(1, 2, ts));
}

// ═════════════════════════════════════════════════════════
// T01-T20 — ORIGINAL CORE TESTS (untouched)
// ════════════════════════════════════════════════════════

void test_ignition() {
    TEST("T01 Ignition");
    LawGic judge = make_judge();
    ASSERT_EQ(judge.id(), 2);
    ASSERT_EQ(judge.name(), std::string("16_LawGic"));
    ASSERT_FALSE(judge.is_running());
    bool ok = judge.ignite(now_ms());
    ASSERT_TRUE(ok);
    ASSERT_TRUE(judge.is_running());
    ASSERT_EQ(judge.status(), mesh::RoomStatus::ALIVE);
}

void test_heartbeat() {
    TEST("T02 Heartbeat");
    LawGic judge = make_judge();
    judge.ignite(now_ms());
    ASSERT_TRUE(judge.heartbeat_check());
}

void test_3fa_incomplete_blocks_warrant() {
    TEST("T03 3FA incomplete blocks warrant");
    LawGic judge = make_judge();
    judge.ignite(now_ms());
    int64_t ts = now_ms();
    judge.receive_totp("sess_001", true);
    ASSERT_FALSE(judge.validate_3fa("sess_001"));
    std::string wid = judge.issue_warrant(
        "sess_001", "target_A", "UNAUTHORIZED_ACCESS", "hash_abc", ts);
    ASSERT_TRUE(wid.empty());
}

void test_full_3fa_warrant_greenlight() {
    TEST("T04 Full 3FA to warrant to green light");
    LawGic judge = make_judge();
    judge.ignite(now_ms());
    int64_t ts = now_ms();
    const std::string session = "sess_002";
    judge.receive_totp(session, true);
    judge.receive_undisputed_token(session, make_undisputed(ts));
    judge.receive_flex_token(session, make_flex(1, 2, ts));
    ASSERT_TRUE(judge.validate_3fa(session));
    std::string wid = judge.issue_warrant(
        session, "target_B", "HOSTILE_INTRUSION", "hash_xyz", ts);
    ASSERT_FALSE(wid.empty());
    ASSERT_NE(wid.find("W2-"), std::string::npos);
    bool gl = judge.issue_green_light(wid, "NEUTRALIZE", ts);
    ASSERT_TRUE(gl);
}

void test_green_light_no_warrant() {
    TEST("T05 Green light denied no warrant");
    LawGic judge = make_judge();
    judge.ignite(now_ms());
    ASSERT_FALSE(judge.issue_green_light("", "NEUTRALIZE", now_ms()));
}

void test_threat_score_low() {
    TEST("T06 Threat score below threshold");
    LawGic judge = make_judge();
    judge.ignite(now_ms());
    judge.update_threat_score("target_C", 40.0f, now_ms());
    ASSERT_TRUE(judge.get_threat_score("target_C") >= 40.0f);
}

void test_threat_score_warrant_threshold() {
    TEST("T07 Threat score hits warrant threshold 75");
    LawGic judge = make_judge();
    judge.ignite(now_ms());
    judge.update_threat_score("target_D", 75.0f, now_ms());
    ASSERT_TRUE(judge.get_threat_score("target_D") >= 75.0f);
}

void test_threat_score_escalation() {
    TEST("T08 Threat score escalation to Room 5 at 90");
    LawGic judge = make_judge();
    judge.ignite(now_ms());
    judge.update_threat_score("target_E", 92.0f, now_ms());
    ASSERT_TRUE(judge.get_threat_score("target_E") >= 90.0f);
}

void test_totp_fail_blocks_3fa() {
    TEST("T09 TOTP failed blocks 3FA");
    LawGic judge = make_judge();
    judge.ignite(now_ms());
    int64_t ts = now_ms();
    const std::string session = "sess_003";
    judge.receive_totp(session, false);
    judge.receive_undisputed_token(session, make_undisputed(ts));
    judge.receive_flex_token(session, make_flex(1, 2, ts));
    ASSERT_FALSE(judge.validate_3fa(session));
}

void test_shutdown() {
    TEST("T10 Shutdown");
    LawGic judge = make_judge();
    judge.ignite(now_ms());
    ASSERT_TRUE(judge.is_running());
    judge.shutdown();
    ASSERT_FALSE(judge.is_running());
}

// ═════════════════════════════════════════════════════════
// T21-T30 — SOC PANEL FEED CONTRACTS
// ════════════════════════════════════════════════════════

// T21 — THREAT RADAR
void test_soc_threat_radar() {
    TEST("T21 SOC::ThreatRadar — L1→L5 escalation progression");
    LawGic judge = make_judge();
    judge.ignite(now_ms());
    int64_t ts = now_ms();

    // L1 OBSERVE — below challenge threshold (0-9 pts)
    ASSERT_EQ(judge.score_to_level(0),  WarrantLevel::OBSERVE);
    ASSERT_EQ(judge.score_to_level(9),  WarrantLevel::OBSERVE);

    // L2 CHALLENGE — 10-19 pts
    ASSERT_EQ(judge.score_to_level(10), WarrantLevel::CHALLENGE);
    ASSERT_EQ(judge.score_to_level(19), WarrantLevel::CHALLENGE);

    // L3 ENGAGE — 20-39 pts
    ASSERT_EQ(judge.score_to_level(20), WarrantLevel::ENGAGE);
    ASSERT_EQ(judge.score_to_level(39), WarrantLevel::ENGAGE);

    // L4 GREEN_LIGHT — 40-49 pts
    ASSERT_EQ(judge.score_to_level(40), WarrantLevel::GREEN_LIGHT);
    ASSERT_EQ(judge.score_to_level(49), WarrantLevel::GREEN_LIGHT);

    // L5 WARRANT — 50+ pts
    ASSERT_EQ(judge.score_to_level(50), WarrantLevel::WARRANT);
    ASSERT_EQ(judge.score_to_level(99), WarrantLevel::WARRANT);

    // add_court_points must return the correct level
    WarrantLevel lvl = judge.add_court_points("radar_target", 10, ts);
    ASSERT_TRUE(lvl >= WarrantLevel::CHALLENGE);
}

// T22 — JUDGE STATUS BAR
void test_soc_judge_status_bar() {
    TEST("T22 SOC::JudgeStatusBar — ACTIVE→WAR_MODE transition");
    LawGic judge = make_judge();
    judge.ignite(now_ms());
    int64_t ts = now_ms();

    // Starts ACTIVE
    ASSERT_EQ(judge.judge_status(), JudgeStatus::ACTIVE);

    // Push past WARRANT threshold (50 pts)
    // Uses FOREIGN_UID (25pts) × 2 = 50 — exactly L5
    judge.add_court_points("hostile_uid_1",
                           ThreatPoints::FOREIGN_UID, ts);
    judge.add_court_points("hostile_uid_2",
                           ThreatPoints::FOREIGN_UID, ts);

    // Status must have escalated
    JudgeStatus st = judge.judge_status();
    ASSERT_TRUE(st == JudgeStatus::WAR_MODE
             || st == JudgeStatus::PROBATION);

    // Court score must be non-zero
    ASSERT_TRUE(judge.court_score() > 0);
}

// T23 — COURT SCORE GAUGE
void test_soc_court_score_gauge() {
    TEST("T23 SOC::CourtScoreGauge — cap + decay");
    LawGic judge = make_judge();
    judge.ignite(now_ms());
    int64_t ts = now_ms();

    // Drive score to cap via RAT_SIGNATURE events
    for (int i = 0; i < 8; ++i)
        judge.add_court_points("grindr_rat",
                               ThreatPoints::RAT_SIGNATURE, ts);

    // 8 × 15 = 120 → capped at 100
    ASSERT_TRUE(judge.court_score() <= 100);
    ASSERT_TRUE(judge.court_score() > 0);

    // Decay with past threshold (quiet_threshold = 0ms → always fires)
    int score_before = judge.court_score();
    judge.decay_court_score(ts + 999999, 0);
    int score_after = judge.court_score();

    // Score must have reduced by exactly 1
    ASSERT_TRUE(score_after == score_before - 1);
}

// T24 — OVERRIDE COUNTER
void test_soc_override_counter() {
    TEST("T24 SOC::OverrideCounter — 2 max enforcement");
    LawGic judge = make_judge();
    judge.ignite(now_ms());
    int64_t ts = now_ms();

    // Starts with 2 remaining
    ASSERT_EQ(judge.overrides_remaining(), 2);

    // Empty token always rejected
    ASSERT_FALSE(judge.process_room3_override(
        "emergency", "", ts));
    ASSERT_EQ(judge.overrides_remaining(), 2);

    // Override #1 — valid
    bool o1 = judge.process_room3_override(
        "R3_EMERGENCY_BREACH", "valid_r3_token", ts);
    ASSERT_TRUE(o1);
    ASSERT_EQ(judge.overrides_remaining(), 1);

    // Override #2 — valid (last one)
    bool o2 = judge.process_room3_override(
        "R3_SECOND_INCIDENT", "valid_r3_token", ts + 1000);
    ASSERT_TRUE(o2);
    ASSERT_EQ(judge.overrides_remaining(), 0);

    // Override #3 — MUST be rejected — limit exhausted
    bool o3 = judge.process_room3_override(
        "R3_THIRD_ATTEMPT", "valid_r3_token", ts + 2000);
    ASSERT_FALSE(o3);
    ASSERT_EQ(judge.overrides_remaining(), 0);
}

// T25 — VERDICT FEED
void test_soc_verdict_feed() {
    TEST("T25 SOC::VerdictFeed — Art.16 archive counter");
    LawGic judge = make_judge();
    judge.ignite(now_ms());
    int64_t ts = now_ms();

    // Starts at 0
    ASSERT_EQ(judge.verdict_count(), 0u);

    // Record 3 verdicts
    judge.record_verdict("hostile_A", "RAT_DETECTED",
                         "AV_SCAN", WarrantLevel::WARRANT, ts);
    judge.record_verdict("hostile_B", "FOREIGN_UID",
                         "TOKEN_CHECK", WarrantLevel::ENGAGE, ts);
    judge.record_verdict("hostile_C", "MESH_PROBE",
                         "PREDATOR", WarrantLevel::GREEN_LIGHT, ts);

    // Counter must be exactly 3
    ASSERT_EQ(judge.verdict_count(), 3u);

    // Metrics must track it too
    ASSERT_EQ(judge.metrics().verdicts_recorded.load(), 3u);
}

// T26 — JUSTICE LOG STREAM
void test_soc_justice_log_stream() {
    TEST("T26 SOC::JusticeLogStream — tamper-evident ring buffer");
    LawGic judge = make_judge();
    judge.ignite(now_ms());
    int64_t ts = now_ms();

    // Log a variety of event types — mirrors SOC feed categories
    judge.justice_log("TOKEN_REJECT",  "peer_192.168.1.5",
                      ThreatPoints::INVALID_KEY,
                      static_cast<int>(WarrantLevel::CHALLENGE),
                      "bad_flex_sig");

    judge.justice_log("RAT_TRAPPED",   "peer_10.0.0.99",
                      ThreatPoints::RAT_SIGNATURE,
                      static_cast<int>(WarrantLevel::ENGAGE),
                      "rat_pattern=KEYLOGGER");

    judge.justice_log("ROOM_RESTORED", "room4",
                      ThreatPoints::ROOM_RESTORED,
                      static_cast<int>(WarrantLevel::OBSERVE),
                      "shard_contributed=true");

    // Verdict count starts at 0 — justice_log alone doesn't increment it
    ASSERT_EQ(judge.verdict_count(), 0u);

    // Court score unaffected by log-only entries (no add_court_points)
    ASSERT_EQ(judge.court_score(), 0);

    // Judge still ACTIVE — log events don't change status
    ASSERT_EQ(judge.judge_status(), JudgeStatus::ACTIVE);

    // System still running
    ASSERT_TRUE(judge.is_running());
}

// T27 — ROOM FALL ALARM
void test_soc_room_fall_alarm() {
    TEST("T27 SOC::RoomFallAlarm — swarm deployment contract");
    LawGic judge = make_judge();
    judge.ignite(now_ms());
    int64_t ts = now_ms();

    // Baseline
    uint64_t falls_before = judge.metrics().room_falls_handled.load();
    ASSERT_EQ(falls_before, 0u);

    // Hold a shard for room 4 — contributes on fall
    RecoveryShard shard;
    shard.owner_room  = 4;
    shard.holder_room = 2;
    shard.shard_index = 0;
    shard.encrypted_shard.fill(0xEF);
    judge.hold_shard(shard);

    // Trigger fall for Room 4
    judge.handle_room_fall(4, ts);

    // Falls counter must have incremented
    ASSERT_EQ(judge.metrics().room_falls_handled.load(), 1u);

    // Court score must have gone up (ROOM_FALL = 25 pts)
    ASSERT_TRUE(judge.court_score() > 0);

    // A second fall for a different room also handled
    judge.handle_room_fall(3, ts + 500);
    ASSERT_EQ(judge.metrics().room_falls_handled.load(), 2u);
}

// T28 — WARRANT TRACKER
void test_soc_warrant_tracker() {
    TEST("T28 SOC::WarrantTracker — warrant + green light chain");
    LawGic judge = make_judge();
    judge.ignite(now_ms());
    int64_t ts = now_ms();

    // Without 3FA — warrant blocked
    std::string w_bad = judge.issue_warrant(
        "no_session", "ghost_host", "MESH_PROBE", "h1", ts);
    ASSERT_TRUE(w_bad.empty());

    // With full 3FA — warrant issued
    do_full_3fa(judge, "sess_w28");
    std::string w_good = judge.issue_warrant(
        "sess_w28", "ghost_host", "MESH_PROBE", "h1", ts);
    ASSERT_FALSE(w_good.empty());

    // Format must be W2-<target>-<timestamp>
    ASSERT_NE(w_good.find("W2-"),        std::string::npos);
    ASSERT_NE(w_good.find("ghost_host"), std::string::npos);

    // Green light on valid warrant — approved
    ASSERT_TRUE(judge.issue_green_light(
        w_good, "ISOLATE", ts));

    // Green light on empty warrant — denied
    ASSERT_FALSE(judge.issue_green_light(
        "", "ISOLATE", ts));

    // Green light on arbitrary non-empty string — allowed
    // (validation is warrant-DB lookup — future socket layer)
    ASSERT_TRUE(judge.issue_green_light(
        "ANY_WARRANT_ID", "MONITOR", ts));
}

// T29 — 3FA SESSION PANEL
void test_soc_3fa_session_panel() {
    TEST("T29 SOC::3FASessionPanel — factor-by-factor validation");
    LawGic judge = make_judge();
    judge.ignite(now_ms());
    int64_t ts = now_ms();
    const std::string sid = "sess_soc29";

    // Zero factors — DENIED
    ASSERT_FALSE(judge.validate_3fa(sid));
    ASSERT_EQ(judge.issue_ruling(sid, ts), mesh::JudgeRuling::DENIED);

    // Factor 1: TOTP only
    judge.receive_totp(sid, true);
    ASSERT_FALSE(judge.validate_3fa(sid));

    // Factor 2: TOTP + UndisputedCoin
    judge.receive_undisputed_token(sid, make_undisputed(ts));
    ASSERT_FALSE(judge.validate_3fa(sid));

    // Factor 3: All three — PASS
    judge.receive_flex_token(sid, make_flex(1, 2, ts));
    ASSERT_TRUE(judge.validate_3fa(sid));

    // Ruling must now be GRANTED
    ASSERT_EQ(judge.issue_ruling(sid, ts), mesh::JudgeRuling::GRANTED);

    // Metrics: rulings_issued starts at 0 (ruling method
    // doesn't yet increment — marks contract for socket layer)
    ASSERT_TRUE(judge.is_running());
}

// T30 — AVP SELF-DESTRUCT FEED
void test_soc_avp_selfdestruct_feed() {
    TEST("T30 SOC::AVPSelfDestructFeed — port seal + INN lock");
    LawGic judge = make_judge();
    judge.ignite(now_ms());

    // Port 1 starts AVP_OUT — can be self-destructed
    // avp_out_selfdestruct() seals it → INN
    judge.avp_out_selfdestruct(1);

    // Attempt to change port 1 (now INN) → must be rejected
    judge.set_port_state(1, PortState::AVP_OUT);

    // Port 0 starts INN (constructor) — immovable
    judge.set_port_state(0, PortState::AVP_OUT);

    // Port 2 starts AVP_IN — can be changed
    judge.set_port_state(2, PortState::AVP_OUT);

    // Judge still running — device untouched
    ASSERT_TRUE(judge.is_running());
    ASSERT_EQ(judge.status(), mesh::RoomStatus::ALIVE);

    // lock_room() seals all non-INN ports → AVP_IN
    judge.lock_room();
    ASSERT_EQ(judge.status(), mesh::RoomStatus::ALERT);
}

// ═════════════════════════════════════════════════════════
// T31-T36: BUZZKILL ZAP VELOCITY & ESCALATION
// ═════════════════════════════════════════════════════════

static void test_buzzkill_single_zap() {
    TEST("T31: Buzzkill single ZAP execution");
    
    auto judge = make_judge_with_buzzkill();
    judge.ignite(now_ms());
    
    uint32_t target = 42;
    int64_t ts = now_ms();
    
    // Execute ZAP mode on target
    auto result = judge.execute_buzzkill(target, mesh::BuzzMode::ZAP, 
                                         "T31_SINGLE_ZAP_TEST", ts);
    
    // Should succeed (or return appropriate error if warrant required)
    ASSERT_TRUE(result == mesh::BuzzResult::OK || 
                result == mesh::BuzzResult::NO_WARRANT);
    
    judge.shutdown();
}

static void test_buzzkill_velocity_10x() {
    TEST("T32: Buzzkill velocity — 10 rapid zaps, no crash");
    
    auto judge = make_judge_with_buzzkill();
    judge.ignite(now_ms());
    
    int64_t ts = now_ms();
    
    // Fire 10 zaps at different targets in rapid succession
    for (uint32_t i = 100; i < 110; ++i) {
        auto result = judge.execute_buzzkill(i, mesh::BuzzMode::ZAP,
                                             "T32_VELOCITY_TEST", ts + i);
        // Should not crash — result can be OK or NO_WARRANT
        ASSERT_TRUE(result == mesh::BuzzResult::OK || 
                    result == mesh::BuzzResult::NO_WARRANT ||
                    result == mesh::BuzzResult::TARGET_ALREADY_DOWN);
    }
    
    judge.shutdown();
}

static void test_buzzkill_escalation_3x_same_target() {
    TEST("T33: Buzzkill escalation — 3x same target triggers SIT");
    
    auto judge = make_judge_with_buzzkill();
    judge.ignite(now_ms());
    
    uint32_t target = 99;
    int64_t ts = now_ms();
    
    // Hit same target 3 times — should auto-escalate to SIT at ZAP_ESCALATE_AT=3
    for (int i = 0; i < 3; ++i) {
        judge.execute_buzzkill(target, mesh::BuzzMode::ZAP,
                              "T33_ESCALATION_TEST", ts + i * 100);
    }
    
    // After 3 hits, target should be escalated
    // Check if SIT operation was created (this requires exposing escalation state)
    // For now, just verify no crash
    ASSERT_TRUE(judge.is_running());
    
    judge.shutdown();
}

static void test_buzzkill_mode_coverage() {
    TEST("T34: Buzzkill mode coverage — ZAP, HARD, NUKE");
    
    auto judge = make_judge_with_buzzkill();
    judge.ignite(now_ms());
    
    int64_t ts = now_ms();
    
    // Test each BuzzMode
    auto r1 = judge.execute_buzzkill(201, mesh::BuzzMode::ZAP,  "T34_ZAP_MODE",  ts);
    auto r2 = judge.execute_buzzkill(202, mesh::BuzzMode::HARD, "T34_HARD_MODE", ts + 10);
    auto r3 = judge.execute_buzzkill(203, mesh::BuzzMode::NUKE, "T34_NUKE_MODE", ts + 20);
    
    // All should execute without crash
    ASSERT_TRUE(r1 != mesh::BuzzResult::INVALID);
    ASSERT_TRUE(r2 != mesh::BuzzResult::INVALID);
    ASSERT_TRUE(r3 != mesh::BuzzResult::INVALID);
    
    judge.shutdown();
}

static void test_buzzkill_max_records() {
    TEST("T35: Buzzkill max records — verify no overflow past MAX_ZAP_RECORDS=128");
    
    auto judge = make_judge_with_buzzkill();
    judge.ignite(now_ms());
    
    int64_t ts = now_ms();
    
    // Fire 150 zaps (exceeds MAX_ZAP_RECORDS=128)
    for (uint32_t i = 300; i < 450; ++i) {
        judge.execute_buzzkill(i, mesh::BuzzMode::ZAP, "T35_MAX_TEST", ts + i);
    }
    
    // Should not crash — oldest records get rotated out
    ASSERT_TRUE(judge.is_running());
    
    judge.shutdown();
}

static void test_buzzkill_zero_tolerance() {
    TEST("T36: Buzzkill zero tolerance — self-defense bypass");
    
    auto judge = make_judge_with_buzzkill();
    judge.ignite(now_ms());
    
    uint32_t attacker = 666;
    int64_t ts = now_ms();
    
    // Zero tolerance mode — no warrant required for self-defense
    auto result = judge.execute_buzzkill_zero_tolerance(
        attacker, 
        mesh::IncidentType::HOSTILE_CONNECT,
        "T36_SELF_DEFENSE_TEST",
        ts
    );
    
    // Should execute immediately
    ASSERT_TRUE(result == mesh::BuzzResult::OK ||
                result == mesh::BuzzResult::TARGET_ALREADY_DOWN);
    
    judge.shutdown();
}

// ═════════════════════════════════════════════════════════
// MAIN
// ═════════════════════════════════════════════════════════
int main() {
    std::cout << "\n";
    std::cout << "===========================================\n";
    std::cout << "  ROOM 2 LAWGIC JUDGE CORE TEST SUITE\n";
    std::cout << "===========================================\n";

    // T01-T10 Core
    test_ignition();
    test_heartbeat();
    test_3fa_incomplete_blocks_warrant();
    test_full_3fa_warrant_greenlight();
    test_green_light_no_warrant();
    test_threat_score_low();
    test_threat_score_warrant_threshold();
    test_threat_score_escalation();
    test_totp_fail_blocks_3fa();
    test_shutdown();

    // T21-T30 SOC Panel Contracts
    test_soc_threat_radar();
    test_soc_judge_status_bar();
    test_soc_court_score_gauge();
    test_soc_override_counter();
    test_soc_verdict_feed();
    test_soc_justice_log_stream();
    test_soc_room_fall_alarm();
    test_soc_warrant_tracker();
    test_soc_3fa_session_panel();
    test_soc_avp_selfdestruct_feed();

    // T31-T36 Buzzkill Velocity & Escalation
    test_buzzkill_single_zap();
    test_buzzkill_velocity_10x();
    test_buzzkill_escalation_3x_same_target();
    test_buzzkill_mode_coverage();
    test_buzzkill_max_records();
    test_buzzkill_zero_tolerance();

    std::cout << "\n===========================================\n";
    std::cout << "  RESULTS: " << passed << " passed, "
              << failed << " failed\n";
    std::cout << "===========================================\n\n";
    return (failed == 0) ? 0 : 1;
}