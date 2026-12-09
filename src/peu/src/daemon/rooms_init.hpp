#pragma once
#include <cstdint>
#include <string>

// Forward declarations of shared mesh types
namespace mesh {
    class TokenEngine;
    class FuelFlow;
    class GateStats;
    class PredatorGate;
    enum class RoomStatus : uint8_t;
}

// Order 04 — PEU Reconnection: per-room initialization
// Each function instantiates and ignites one room group.
// Defined in separate .cpp files to avoid namespace collisions
// between RoomCore, PortState, RecoveryShard definitions.

// Room 0 — Apex (separate Room0 class, not RoomCore)
void init_room0();

// Rooms 1, 4, 5 — share identical RoomCore (same md5), instantiated with different IDs
void init_rooms_1_4_5(
    mesh::TokenEngine*  token_engine,
    mesh::FuelFlow*     fuel_flow,
    mesh::GateStats*    gate_stats,
    mesh::PredatorGate* predator_gate,
    int64_t             boot_ts
);

// Room 3 — Retribution (namespaced room3_impl::RoomCore)
void init_room3(
    mesh::TokenEngine*  token_engine,
    mesh::FuelFlow*     fuel_flow,
    mesh::GateStats*    gate_stats,
    mesh::PredatorGate* predator_gate,
    int64_t             boot_ts
);
