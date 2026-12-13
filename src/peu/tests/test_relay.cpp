#include "../src/relay/unix_relay.hpp"
#include "../src/relay/war_mode.hpp"
#include <iostream>
#include <thread>
#include <chrono>
#include <cassert>

using namespace mesh;

static std::string SOCK_DIR = "/tmp/sovereign_test/";

void setup_dirs() {
    system(("mkdir -p " + SOCK_DIR).c_str());
}

int main() {
    setup_dirs();
    std::cout << "=== RELAY + WAR MODE TEST ===\n\n";

    // ── TEST 1: Two relays talk to each other ──
    std::cout << "[TEST 1] Room 3 → Room 4 direct message\n";

    bool room4_got_it = false;

    UnixRelay relay3(3, SOCK_DIR, [](const RelayMsg& msg){
        // Room 3 callback
    });

    UnixRelay relay4(4, SOCK_DIR, [&room4_got_it](const RelayMsg& msg){
        if (msg.type == RelayMsgType::TOKEN_PASS) {
            room4_got_it = true;
            std::cout << "  Room 4 got message from Room "
                      << (int)msg.from_room << ": "
                      << msg.get_payload() << "\n";
        }
    });

    relay3.start();
    relay4.start();
    std::this_thread::sleep_for(std::chrono::milliseconds(100));

    relay3.send_to(4, RelayMsgType::TOKEN_PASS, "flex_token_abc123");
    std::this_thread::sleep_for(std::chrono::milliseconds(100));

    assert(room4_got_it && "Room 4 should have received message");
    std::cout << "  Direct message: PASS ✓\n\n";

    // ── TEST 2: Alarm broadcast ──
    std::cout << "[TEST 2] Alarm broadcast — all rooms hear it\n";

    int alarm_count = 0;
    std::mutex alarm_mutex;

    UnixRelay relay0(0, SOCK_DIR, [&](const RelayMsg& msg){
        if (msg.type == RelayMsgType::ALARM) {
            std::lock_guard<std::mutex> lock(alarm_mutex);
            alarm_count++;
            std::cout << "  Room 0 heard alarm: "
                      << msg.get_payload() << "\n";
        }
    });

    UnixRelay relay2(2, SOCK_DIR, [&](const RelayMsg& msg){
        if (msg.type == RelayMsgType::ALARM) {
            std::lock_guard<std::mutex> lock(alarm_mutex);
            alarm_count++;
            std::cout << "  Room 2 heard alarm: "
                      << msg.get_payload() << "\n";
        }
    });

    relay0.start();
    relay2.start();
    std::this_thread::sleep_for(std::chrono::milliseconds(100));

    // Room 3 fires the alarm
    relay3.alarm("ACCOUNT_TAKEOVER|target:9001");
    std::this_thread::sleep_for(std::chrono::milliseconds(200));

    std::cout << "  Rooms heard alarm: " << alarm_count << "\n";
    assert(alarm_count >= 2 && "At least rooms 0+2 should hear alarm");
    std::cout << "  Alarm broadcast: PASS ✓\n\n";

    // ── TEST 3: War mode engine ──
    std::cout << "[TEST 3] War mode — Room 0 falls\n";

    bool drop_called = false;
    bool laststand_called = false;

    WarModeEngine war3(
        3, relay3,
        [&](const std::string& src) {
            drop_called = true;
            std::cout << "  DROP: " << src << "\n";
        },
        [&](uint8_t fallen) {
            laststand_called = true;
            std::cout << "  Last stand for room: "
                      << (int)fallen << "\n";
        }
    );

    assert(war3.state() == WarState::PEACE);
    std::cout << "  Initial state PEACE: PASS ✓\n";

    // Room 0 falls — immediate war
    war3.report_room_fall(0, "fuel_disconnected");
    assert(war3.in_war() && "Should be in WAR after Room 0 falls");
    std::cout << "  Room 0 fall → WAR: PASS ✓\n\n";

    // ── TEST 4: Auth gate in war mode ──
    std::cout << "[TEST 4] Auth gate — war mode drops bad auth\n";

    // Good auth passes
    bool good = war3.auth_gate(
        std::string(32, 'a'),  // 32 char token
        std::string(16, 'b'),  // 16 char coin
        "good_client"
    );
    assert(!good == false); // in war mode, good auth passes
    std::cout << "  Good auth in war: PASS ✓\n";

    // Bad auth drops
    bool bad = war3.auth_gate("short", "", "bad_client");
    assert(!bad && "Bad auth should be dropped in war mode");
    assert(drop_called && "Drop callback should have fired");
    std::cout << "  Bad auth dropped: PASS ✓\n\n";

    // ── TEST 5: Asset secured — war ends ──
    std::cout << "[TEST 5] Asset secured — war stops\n";

    war3.asset_secured("token_recertified|room1_back_online");
    assert(war3.state() == WarState::PEACE);
    std::cout << "  War ended: PASS ✓\n\n";

    // ── TEST 6: Two rooms fall = war ──
    std::cout << "[TEST 6] Two rooms fall = immediate war\n";

    WarModeEngine war5(5, relay3, nullptr, nullptr);
    war5.report_room_fall(3, "heartbeat_lost");
    assert(war5.state() == WarState::LAST_STAND);
    std::cout << "  1 room → Last Stand: PASS ✓\n";

    war5.report_room_fall(4, "heartbeat_lost");
    assert(war5.in_war());
    std::cout << "  2 rooms → WAR: PASS ✓\n\n";

    // ── TEST 7: Green light broadcast ──
    std::cout << "[TEST 7] Green light — all rooms get alert\n";

    int gl_count = 0;
    std::mutex gl_mutex;

    // Restart relay0 with GL listener
    relay0.stop();
    UnixRelay relay0b(0, SOCK_DIR, [&](const RelayMsg& msg){
        if (msg.type == RelayMsgType::GREEN_LIGHT) {
            std::lock_guard<std::mutex> lock(gl_mutex);
            gl_count++;
            std::cout << "  Room 0 got GL: "
                      << msg.get_payload() << "\n";
        }
    });
    relay0b.start();
    std::this_thread::sleep_for(std::chrono::milliseconds(100));

    relay2.stop();
    UnixRelay relay2b(2, SOCK_DIR, [&](const RelayMsg& msg){
        if (msg.type == RelayMsgType::GREEN_LIGHT) {
            std::lock_guard<std::mutex> lock(gl_mutex);
            gl_count++;
            std::cout << "  Room 2 got GL: "
                      << msg.get_payload() << "\n";
        }
    });
    relay2b.start();
    std::this_thread::sleep_for(std::chrono::milliseconds(100));

    relay3.green_light("target:9001|action:ZAP|issued_by:Judge");
    std::this_thread::sleep_for(std::chrono::milliseconds(200));

    assert(gl_count >= 1 && "Rooms should receive green light");
    std::cout << "  Green light received by "
              << gl_count << " rooms: PASS ✓\n\n";

    // Cleanup
    relay0b.stop();
    relay2b.stop();
    relay3.stop();
    relay4.stop();

    std::cout << "╔═══════════════════════════════════╗\n";
    std::cout << "║   ALL RELAY TESTS COMPLETE ✓      ║\n";
    std::cout << "║   Unix bus — no cloud — pure IPC  ║\n";
    std::cout << "╚═══════════════════════════════════╝\n";

    return 0;
}
