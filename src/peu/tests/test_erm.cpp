#include <cstdio>
#include <cstring>
#include "erm.hpp"

int main() {
    printf("=== ERM PREDATOR MODE TEST ===\n");

    const char* secret_str = "SOVEREIGN_MASTER_SECRET";
    const uint8_t* secret  = reinterpret_cast<const uint8_t*>(secret_str);

    mesh::TokenEngine token_engine(secret, strlen(secret_str));
    mesh::FuelFlow    fuel;
    mesh::GateStats   stats;

    int64_t now = 1700000000LL * 1000LL;

    // ── TEST 1: Room Zero init (Apex) ─────────────────
    printf("\n[TEST 1] Room Zero — Apex Predator init\n");
    mesh::ERM apex(mesh::ROOM_ZERO, &token_engine, &fuel, &stats);
    apex.init(now);
    printf("  Is apex: %s\n", apex.is_apex() ? "PASS ✓" : "FAIL ✗");

    // ── TEST 2: Room 3 init (standard predator) ───────
    printf("\n[TEST 2] Room 3 — Standard Predator init\n");
    mesh::GateStats stats3;
    mesh::ERM room3(3, &token_engine, &fuel, &stats3);
    room3.init(now);
    printf("  Is apex: %s\n", !room3.is_apex() ? "PASS ✓" : "FAIL ✗");

    // ── TEST 3: Detect incident ───────────────────────
    printf("\n[TEST 3] Detect brute force incident\n");
    uint32_t inc_id = room3.detect(
        mesh::IncidentType::BRUTE_FORCE,
        9001,
        mesh::ThreatLevel::HIGH,
        "50 failed tokens in 2 seconds",
        now
    );
    printf("  Incident ID: %u %s\n",
           inc_id, inc_id > 0 ? "PASS ✓" : "FAIL ✗");

    // ── TEST 4: Report to Judge ───────────────────────
    printf("\n[TEST 4] Report incident to Judge\n");
    bool reported = room3.report_to_judge(inc_id, now);
    printf("  Reported: %s\n", reported ? "PASS ✓" : "FAIL ✗");

    // ── TEST 5: Zero tolerance — Account takeover ─────
    printf("\n[TEST 5] Zero tolerance — Account takeover\n");
    mesh::VerdictLevel verdict = room3.zero_tolerance_check(
        mesh::IncidentType::ACCOUNT_TAKEOVER,
        9001,
        now
    );
    printf("  Verdict ZAP: %s\n",
           verdict == mesh::VerdictLevel::ZAP ? "PASS ✓" : "FAIL ✗");

    // ── TEST 6: Zero tolerance — Room fall ───────────
    printf("\n[TEST 6] Zero tolerance — Room fall\n");
    verdict = room3.zero_tolerance_check(
        mesh::IncidentType::ROOM_FALL,
        0,
        now
    );
    printf("  Verdict ZAP: %s\n",
           verdict == mesh::VerdictLevel::ZAP ? "PASS ✓" : "FAIL ✗");

    // ── TEST 7: Receive warrant ───────────────────────
    printf("\n[TEST 7] Receive warrant from Judge\n");
    mesh::Warrant w;
    memset(&w, 0, sizeof(w));
    w.warrant_id   = 1001;
    w.target_id    = 9001;
    w.issued_by    = mesh::ROOM_JUDGE;
    w.room_scope   = 0xFF;  // All rooms
    w.issued_ms    = now;
    w.expires_ms   = 0;     // Permanent
    w.threat_level = mesh::ThreatLevel::HIGH;
    w.active       = true;
    strncpy(w.reason, "Brute force — 50 failed tokens", 127);

    bool got_warrant = room3.receive_warrant(w, now);
    printf("  Warrant received: %s\n", got_warrant ? "PASS ✓" : "FAIL ✗");
    printf("  Has warrant: %s\n",
           room3.has_warrant(9001, now) ? "PASS ✓" : "FAIL ✗");

    // ── TEST 8: Receive green light ───────────────────
    printf("\n[TEST 8] Receive green light from Judge\n");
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
    strncpy(gl.reason, "Warrant 1001 — authorized to zap", 127);

    bool got_gl = room3.receive_green_light(gl, now);
    printf("  Green light received: %s\n", got_gl ? "PASS ✓" : "FAIL ✗");
    printf("  Has green light: %s\n",
           room3.has_green_light(9001, now) ? "PASS ✓" : "FAIL ✗");

    // ── TEST 9: Mark executed ─────────────────────────
    printf("\n[TEST 9] Mark green light executed\n");
    room3.mark_executed(9001, now);
    printf("  Green light spent: %s\n",
           !room3.has_green_light(9001, now) ? "PASS ✓" : "FAIL ✗");

    // ── TEST 10: Watchlist ────────────────────────────
    printf("\n[TEST 10] Watchlist\n");
    room3.add_to_watchlist(8888, now);
    printf("  On watchlist: %s\n",
           room3.is_on_watchlist(8888) ? "PASS ✓" : "FAIL ✗");
    printf("  Not on watchlist: %s\n",
           !room3.is_on_watchlist(7777) ? "PASS ✓" : "FAIL ✗");

    // ── TEST 11: Room Zero — command room ─────────────
    printf("\n[TEST 11] Room Zero commands Room 3\n");
    bool cmd = apex.command_room(3, 1, now);
    printf("  Command sent: %s\n", cmd ? "PASS ✓" : "FAIL ✗");

    // ── TEST 12: Room Zero — AV alarm ─────────────────
    printf("\n[TEST 12] Room Zero — trigger AV alarm\n");
    bool alarm = apex.trigger_av_alarm(3, now);
    printf("  Alarm triggered: %s\n", alarm ? "PASS ✓" : "FAIL ✗");

    // ── TEST 13: Room Zero — warrant copy ─────────────
    printf("\n[TEST 13] Room Zero receives warrant copy\n");
    bool w_copy = apex.receive_warrant_copy(w, now);
    printf("  Warrant copy: %s\n", w_copy ? "PASS ✓" : "FAIL ✗");

    // ── TEST 14: Room Zero — green light copy ─────────
    printf("\n[TEST 14] Room Zero receives green light copy\n");
    bool gl_copy = apex.receive_gl_copy(gl, now);
    printf("  Green light copy: %s\n", gl_copy ? "PASS ✓" : "FAIL ✗");

    // ── TEST 15: Evolution update ─────────────────────
    printf("\n[TEST 15] Room Zero pushes evolution to Room 3\n");
    uint8_t payload[16] = { 0xDE, 0xAD, 0xBE, 0xEF };
    apex.push_update(0xFF, payload, 16, now);

    mesh::PredatorUpdate update;
    memset(&update, 0, sizeof(update));
    update.version      = 2;
    update.from_room    = mesh::ROOM_ZERO;
    update.target_rooms = 0xFF;
    update.issued_ms    = now;
    memcpy(update.payload, payload, 16);

    bool evolved = room3.receive_update(update, now);
    printf("  Room 3 evolved: %s\n", evolved ? "PASS ✓" : "FAIL ✗");
    printf("  Version: %u %s\n",
           room3.get_version(),
           room3.get_version() == 2 ? "PASS ✓" : "FAIL ✗");

    // ── TEST 16: Non-apex blocked from commands ────────
    printf("\n[TEST 16] Room 3 cannot command other rooms\n");
    bool blocked = room3.command_room(5, 1, now);
    printf("  Command blocked: %s\n", !blocked ? "PASS ✓" : "FAIL ✗");

    // ── FINAL STATUS ─────────────────────────────────
    printf("\n[STATUS] Apex Predator:\n");
    apex.print_status();

    printf("[STATUS] Room 3 Predator:\n");
    room3.print_status();

    printf("=== ALL ERM TESTS COMPLETE ===\n");
    return 0;
}
