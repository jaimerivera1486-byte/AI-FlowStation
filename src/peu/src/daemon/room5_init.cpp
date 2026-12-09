#include "rooms_init.hpp"
#include "rooms/room5_sit/room_core.h"

// Order 04 — PEU Reconnection: Room 5 (SIT)
// Honeypot deployment, active drop operations, commander authorization
void init_room5(
    mesh::TokenEngine*  token_engine,
    mesh::FuelFlow*     fuel_flow,
    mesh::GateStats*    gate_stats,
    mesh::PredatorGate* predator_gate,
    int64_t             boot_ts
) {
    static RoomCore room5(
        5, "Room5_SIT",
        token_engine, fuel_flow, gate_stats, predator_gate, false
    );
    if (!room5.ignite(boot_ts)) {
        fprintf(stderr, "[DAEMON] Room 5 ignition FAILED\n");
    } else {
        printf("[DAEMON] Room 5 (SIT) online\n");
    }
}
