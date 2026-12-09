#include "rooms_init.hpp"
#include "room0/room0.hpp"

// Order 04 — PEU Reconnection: Room 0 (Apex)
// Key vault, federal warrants, war mode, SOC panel, retribution
// Uses static instance to persist for daemon lifetime.
void init_room0() {
    static Room0 room0;
    room0.start();
    printf("[DAEMON] Room 0 (Apex) online — key vault active\n");
    (void)room0.is_running();
}
