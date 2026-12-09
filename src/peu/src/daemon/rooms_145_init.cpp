#include "rooms_init.hpp"
#include "rooms/room1_3fa_cert/room_core.h"

// Order 04 — PEU Reconnection: Rooms 1, 4, 5
// All three share the identical RoomCore implementation (verified md5 match).
// Compile room_core.cpp once (from room1_3fa_cert), instantiate with different IDs.
// This avoids multiple-definition linker errors from duplicate RoomCore symbols.
void init_rooms_1_4_5(
    mesh::TokenEngine*  token_engine,
    mesh::FuelFlow*     fuel_flow,
    mesh::GateStats*    gate_stats,
    mesh::PredatorGate* predator_gate,
    int64_t             boot_ts
) {
    // Room 1 — 3FA Cert Gate: TOTP certification, Undisputed/Flex collection
    static RoomCore room1(
        1, "Room1_3FA",
        token_engine, fuel_flow, gate_stats, predator_gate, false
    );
    if (!room1.ignite(boot_ts)) {
        fprintf(stderr, "[DAEMON] Room 1 ignition FAILED\n");
    } else {
        printf("[DAEMON] Room 1 (3FA Cert) online\n");
    }

    // Room 4 — AiZone: tank doctrine, threat acquisition, warrant receiver
    // Reuses identical RoomCore with room_id=4
    static RoomCore room4(
        4, "Room4_AiZone",
        token_engine, fuel_flow, gate_stats, predator_gate, false
    );
    if (!room4.ignite(boot_ts)) {
        fprintf(stderr, "[DAEMON] Room 4 ignition FAILED\n");
    } else {
        printf("[DAEMON] Room 4 (AiZone) online\n");
    }

    // Room 5 — SIT: honeypot deployment, active drop operations, commander authorization
    // Reuses identical RoomCore with room_id=5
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
