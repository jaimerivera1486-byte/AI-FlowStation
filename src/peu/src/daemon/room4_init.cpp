#include "rooms_init.hpp"
#include "rooms/room4_aizone/room_core.h"

// Order 04 — PEU Reconnection: Room 4 (AiZone)
// Tank doctrine, threat acquisition, warrant receiver
void init_room4(
    mesh::TokenEngine*  token_engine,
    mesh::FuelFlow*     fuel_flow,
    mesh::GateStats*    gate_stats,
    mesh::PredatorGate* predator_gate,
    int64_t             boot_ts
) {
    static RoomCore room4(
        4, "Room4_AiZone",
        token_engine, fuel_flow, gate_stats, predator_gate, false
    );
    if (!room4.ignite(boot_ts)) {
        fprintf(stderr, "[DAEMON] Room 4 ignition FAILED\n");
    } else {
        printf("[DAEMON] Room 4 (AiZone) online\n");
    }
}
