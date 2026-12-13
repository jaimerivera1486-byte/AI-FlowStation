#include "rooms_init.hpp"
#include "rooms/room1_3fa_cert/room_core.h"

// Order 04 — PEU Reconnection: Room 1 (3FA Cert Gate)
// TOTP certification, Undisputed/Flex collection, hardened boot
void init_room1(
    mesh::TokenEngine*  token_engine,
    mesh::FuelFlow*     fuel_flow,
    mesh::GateStats*    gate_stats,
    mesh::PredatorGate* predator_gate,
    int64_t             boot_ts
) {
    static RoomCore room1(
        1, "Room1_3FA",
        token_engine, fuel_flow, gate_stats, predator_gate, false
    );
    if (!room1.ignite(boot_ts)) {
        fprintf(stderr, "[DAEMON] Room 1 ignition FAILED\n");
    } else {
        printf("[DAEMON] Room 1 (3FA Cert) online\n");
    }
}
