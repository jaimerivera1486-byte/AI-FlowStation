#include "rooms_init.hpp"
#include "room3_namespaced.hpp"

// Order 04 — PEU Reconnection: Room 3 (Retribution)
// First responder, ERM bridge submission, command doctrine
// Uses room3_impl::RoomCore (namespaced to avoid collision with room1's identical RoomCore)
void init_room3(
    mesh::TokenEngine*  token_engine,
    mesh::FuelFlow*     fuel_flow,
    mesh::GateStats*    gate_stats,
    mesh::PredatorGate* predator_gate,
    int64_t             boot_ts
) {
    static room3_impl::RoomCore room3(
        3, "Room3_Retribution",
        token_engine, fuel_flow, gate_stats, predator_gate, false
    );
    if (!room3.ignite(boot_ts)) {
        fprintf(stderr, "[DAEMON] Room 3 ignition FAILED\n");
    } else {
        printf("[DAEMON] Room 3 (Retribution) online\n");
    }
}
