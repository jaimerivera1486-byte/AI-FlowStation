#include <cstdio>
#include <cstring>
#include "buzzkill.hpp"

int main() {
    printf("=== BUZZKILL TEST — Better than SIGKILL ===\n");

    const char* secret_str = "SOVEREIGN_MASTER_SECRET";
    const uint8_t* secret  =
        reinterpret_cast<const uint8_t*>(secret_str);

    mesh::TokenEngine token_engine(secret, strlen(secret_str));
    mesh::FuelFlow    fuel;
    mesh::GateStats   stats;

    int64_t now = 1700000000LL * 1000LL;

    // ── Setup ERM for Room 3 ──────────────────────────
    mesh::ERM erm(3, &token_engine, &fuel, &stats);
    erm.init(now);

    // ── Setup Buzzkill ────────────────────────────────
    mesh::Buzzkill buzz(3, &erm, &token_engine, &fuel, &stats);
    buzz.init(now);

    // ── TEST 1: Fire without warrant — DENIED ─────────
    printf("\n[TEST 1] Fire without warrant — must be DENIED\n");
    mesh::BuzzResult r = buzz.execute(
        9001, mesh::BuzzMode::ZAP, "test", now
    );
    printf("  Denied: %s\n",
           r == mesh::BuzzResult::DENIED ? "PASS ✓" : "FAIL ✗");

    // ── TEST 2: Add warrant + green light ─────────────
    printf("\n[TEST 2] Load warrant + green light\n");
    mesh::Warrant w;
    memset(&w, 0, sizeof(w));
    w.warrant_id   = 1001;
    w.target_id    = 9001;
    w.issued_by    = mesh::ROOM_JUDGE;
    w.room_scope   = 0xFF;
    w.issued_ms    = now;
    w.expires_ms   = 0;
    w.threat_level = mesh::ThreatLevel::HIGH;
    w.active       = true;
    strncpy(w.reason, "Repeat brute force", 127);
    erm.receive_warrant(w, now);

    mesh::GreenLight gl;
    memset(&gl, 0, sizeof(gl));
    gl.gl_id          = 2001;
    gl.target_id      = 9001;
    gl.authorized_by  = mesh::ROOM_JUDGE;
    gl.executing_room = 3;
    gl.issued_ms      = now;
    gl.expires_ms     = 0;
    gl.active         = true;
    gl.executed       = false;
    strncpy(gl.reason, "Judge authorized — zap", 127);
    erm.receive_green_light(gl, now);

    printf("  Warrant + GL loaded ✓\n");

    // ── TEST 3: First ZAP ─────────────────────────────
    printf("\n[TEST 3] First ZAP — Target 9001\n");
    r = buzz.execute(9001, mesh::BuzzMode::ZAP,
                     "First offense", now);
    printf("  Result OK: %s\n",
           r == mesh::BuzzResult::OK ? "PASS ✓" : "FAIL ✗");
    printf("  Zap count: %d %s\n",
           buzz.get_zap_count(9001),
           buzz.get_zap_count(9001) == 1 ? "PASS ✓" : "FAIL ✗");

    // ── TEST 4: Target comes back — RE_ENGAGED ────────
    // Green light still valid — history preserved
    printf("\n[TEST 4] Target comes back — RE_ENGAGED\n");

    // Reload green light (target came back)
    gl.executed = false;
    erm.receive_green_light(gl, now);

    r = buzz.execute(9001, mesh::BuzzMode::ZAP,
                     "Came back — RE_ENGAGED", now);
    printf("  Zap count: %d %s\n",
           buzz.get_zap_count(9001),
           buzz.get_zap_count(9001) == 2 ? "PASS ✓" : "FAIL ✗");

    // ── TEST 5: Third hit — SIT ESCALATION ───────────
    printf("\n[TEST 5] Third hit — SIT escalation\n");

    gl.executed = false;
    erm.receive_green_light(gl, now);

    r = buzz.execute(9001, mesh::BuzzMode::ZAP,
                     "Third offense — SIT time", now);
    printf("  Escalated: %s\n",
           r == mesh::BuzzResult::ESCALATED ? "PASS ✓" : "FAIL ✗");
    printf("  SIT ops: %d %s\n",
           buzz.get_sit_op_count(),
           buzz.get_sit_op_count() == 1 ? "PASS ✓" : "FAIL ✗");

    // ── TEST 6: Zero tolerance — account takeover ─────
    printf("\n[TEST 6] Zero tolerance — account takeover\n");
    r = buzz.execute_zero_tolerance(
        8888,
        mesh::IncidentType::ACCOUNT_TAKEOVER,
        "Account takeover detected",
        now
    );
    printf("  Self defense: %s\n",
           r == mesh::BuzzResult::SELF_DEFENSE ? "PASS ✓" : "FAIL ✗");

    // ── TEST 7: Zero tolerance — room fall ───────────
    printf("\n[TEST 7] Zero tolerance — room fall\n");
    r = buzz.execute_zero_tolerance(
        0,
        mesh::IncidentType::ROOM_FALL,
        "Room 3 fall detected",
        now
    );
    printf("  Self defense: %s\n",
           r == mesh::BuzzResult::SELF_DEFENSE ? "PASS ✓" : "FAIL ✗");

    // ── TEST 8: NUKE — Room Zero only ─────────────────
    printf("\n[TEST 8] NUKE from non-apex — must be DENIED\n");
    r = buzz.execute(9001, mesh::BuzzMode::NUKE,
                     "trying to nuke", now);
    printf("  Denied: %s\n",
           r == mesh::BuzzResult::DENIED ? "PASS ✓" : "FAIL ✗");

    // ── FINAL STATUS ─────────────────────────────────
    buzz.print_status();
    buzz.print_zap_log();

    printf("=== ALL BUZZKILL TESTS COMPLETE ===\n");
    return 0;
}
