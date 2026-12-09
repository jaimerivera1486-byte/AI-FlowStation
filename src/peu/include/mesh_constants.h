#pragma once

#include <cstdint>
#include <csignal>

// --
// SOVEREIGN PEU — MESH CONSTANTS
// Global configuration — all rooms + scramble boot
// AiZQuaD — Undisputed_True 2025
// --

// -- UNIX SOCKET PATHS --
// Sovereign bunker — maximum distance from OS exposure
// MDM cannot reach without root escalation
#define SOVEREIGN_SOCK_DIR     "/var/run/sovereign"
#define SOVEREIGN_SOCK_MASTER  "/var/run/sovereign/scramble.sock"
#define SOVEREIGN_SOCK_ROOM_0  "/var/run/sovereign/room_0.sock"
#define SOVEREIGN_SOCK_ROOM_1  "/var/run/sovereign/room_1.sock"
#define SOVEREIGN_SOCK_ROOM_2  "/var/run/sovereign/room_2.sock"
#define SOVEREIGN_SOCK_ROOM_3  "/var/run/sovereign/room_3.sock"
#define SOVEREIGN_SOCK_ROOM_4  "/var/run/sovereign/room_4.sock"
#define SOVEREIGN_SOCK_ROOM_5  "/var/run/sovereign/room_5.sock"

// -- SOCKET PERMISSIONS --
#define SOVEREIGN_SOCK_PERMS   0700  // Root only

// -- ROOM EXTERNAL PORTS --
#define PORT_ROOM_0   5555   // Sovereign Fuel
#define PORT_ROOM_1   2222   // CypheReignTrigger
#define PORT_ROOM_2   3333   // 16_LawGic
#define PORT_ROOM_3   4444   // Retribution Force
#define PORT_ROOM_4   6666   // AiZone Contr
#define PORT_ROOM_5   7777   // SIT Doom Squad

// -- BEACON --
#define BEACON_PORT          8888
#define BEACON_INTERVAL_MS   5000

// -- ROTATION --
#define ROTATION_OFFLINE_MS   3000
#define ROTATION_WARN_MS      1000

// -- SCRAMBLE BOOT MODES --
#define MODE_NORMAL   0
#define MODE_WAR      1

// -- WAR MODE SETTINGS --
#define WAR_MODE_RETRY_MS     500
#define WAR_MODE_MAX_RETRIES  0

