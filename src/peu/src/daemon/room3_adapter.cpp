// Order 04 — PEU Reconnection: Room 3 adapter
// Room 3's room_core.cpp has extended retribution logic and defines RoomCore,
// PortState, RecoveryShard in global namespace — colliding with room1/room2_lawgic.
// Use preprocessor renaming to avoid symbol collisions without modifying originals.
// std:: references are NOT affected (no namespace wrapping).
#define RoomCore Room3RetributionCore
#define PortState Room3RetributionPortState
#define RecoveryShard Room3RetributionRecoveryShard

#include "../../rooms/room3_retribution/room_core.h"
#include "../../rooms/room3_retribution/room_core.cpp"

// Order 04 — PEU Reconnection: Room 3 (Retribution)
// First responder, ERM bridge submission, command doctrine
void init_room3(
    mesh::TokenEngine*  token_engine,
    mesh::FuelFlow*     fuel_flow,
    mesh::GateStats*    gate_stats,
    mesh::PredatorGate* predator_gate,
    int64_t             boot_ts
) {
    static Room3RetributionCore room3(
        3, "Room3_Retribution",
        token_engine, fuel_flow, gate_stats, predator_gate, false
    );
    if (!room3.ignite(boot_ts)) {
        fprintf(stderr, "[DAEMON] Room 3 ignition FAILED\n");
    } else {
        printf("[DAEMON] Room 3 (Retribution) online\n");
    }
}
