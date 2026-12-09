#pragma once

#include <cstdint>
#include <array>
#include <string>
#include <chrono>

// ═══════════════════════════════════════════════════════
// SOVEREIGN PEU — MESH TYPES
// Single source of truth for ALL shared structs/enums
// AiZQuaD — Undisputed_True 2025
// ═══════════════════════════════════════════════════════

namespace mesh {

// ── TYPE ALIASES ─────────────────────────────────────
using TokenHash    = std::array<uint8_t, 32>;
using SovereignKey = std::array<uint8_t, 32>;

// ── THREAT LEVEL ─────────────────────────────────────
enum class ThreatLevel : uint8_t {
    LOW      = 0,
    MEDIUM   = 1,
    HIGH     = 2,
    CRITICAL = 3
};

// ── INCIDENT TYPE ────────────────────────────────────
enum class IncidentType : uint8_t {
    TOKEN_INVALID      = 0,
    REPLAY_ATTACK      = 1,
    RATE_EXCEEDED      = 2,
    MESH_PROBE         = 3,
    AUTH_FAILURE       = 4,
    WARRANT_BREACH     = 5,
    HOSTILE_CONNECT    = 6,
    ROOM_FALL          = 7,
    ACCOUNT_TAKEOVER   = 8,
    BRUTE_FORCE        = 9
};

// ── BUZZ MODE + RESULT ───────────────────────────────
enum class BuzzMode : uint8_t {
    SOFT   = 0,   // Warning push
    FIRM   = 1,   // Active response
    HARD   = 2,   // Full rail
    STRIKE = 3,   // Surgical
    STUN   = 4,   // Firm stun
    ZAP    = 5,   // Zap
    NUKE   = 6    // Total destruction
};

enum class BuzzResult : uint8_t {
    OK                      = 0,
    DENIED                  = 1,
    ESCALATED               = 2,
    FAILED                  = 3,
    SELF_DEFENSE            = 4,
    NO_WARRANT              = 5,
    TARGET_ALREADY_DOWN     = 6,
    ENGINE_NOT_INITIALIZED  = 7,
    INVALID                 = 255
};

// ── FLEX TOKEN (Internal Room-to-Room) ───────────────
// ── FLEX TOKEN (Internal Room-to-Room) ───────────────
struct FlexToken {
    uint8_t   source_room;
    uint8_t   target_room;
    int64_t   issued_at;
    int64_t   expires_at;
    TokenHash token_hash;
    
    // ── TWO FACTOR VALIDATION ─────────────────────────
    // factor_one: source room vouched for this token
    //             set by the ROOM when it mints the token
    // factor_two: HMAC hash verified
    //             set by TokenEngine::verify_flex()
    // BOTH must be true — one factor is not enough
    // If either fails on a room hop = lateral mover
    bool factor_one;  // Source room verified
    mutable bool factor_two;  // Token hash valid — set by verify_flex() — set by verify_flex()
    
    bool is_alive(int64_t now_ms) const {
        return (now_ms >= issued_at)
            && (now_ms <= expires_at);
    }
    
    bool is_valid(int64_t now_ms) const {
        return factor_one
            && factor_two
            && is_alive(now_ms);
    }
};

// ── UNDISPUTED COIN (Outside → Room Zero only) ───────
struct UndisputedCoinState {
    std::array<uint8_t, 32> seed;        // Disposable — wiped on deny
    std::array<uint8_t, 32> master_key;  // SURVIVES — routes to SIT on deny
    bool dissolved = false;
    bool denied    = false;              // True = attacker path → SIT

    // GRANT path — coin used legitimately, seed wiped, key retained
    void dissolve() {
        seed.fill(0x00);
        dissolved = true;
        // master_key intentionally NOT wiped
    }

    // DENY path — attacker detected, seed poisoned, SIT activated
    void deny() {
        seed.fill(0x00);
        dissolved = true;
        denied    = true;
        // master_key survives → SIT routing key intact
    }

    bool is_sit_route() const {
        return denied && dissolved;
    }
};

// ── BOOT KEY PACKET (ScrambleBoot) ───────────────────
struct BootKeyPacket {
    uint8_t      room_id;
    uint8_t      sequence_index;
    int64_t      timestamp;
    SovereignKey encrypted_key;
    std::array<uint8_t, 32> hmac;
};

// ── PING RECORD (ThreePingRule) ──────────────────────
struct PingRecord {
    std::string ip;
    uint32_t    count;
    std::chrono::steady_clock::time_point window_start;
};

// ── WARRANT (Room 2 Judge Issues) ─────────────────────
// Room 3 struggles → Room 2 escalates → Warrant issued.
// Think of it as a wanted level — each field is evidence.
// Room 0 (Apex) receives a copy of every warrant.
// warrant_id    = human-readable "WRT_001_<timestamp>"
// target_id     = string session/IP/entity identifier
// issued_by     = room number (always 2 = Judge)
// copy_to       = room that also receives it (0 = Apex)
// executed      = true once Buzzkill acts on it
struct Warrant {
    std::string warrant_id;       // "WRT_001_<ms>"
    std::string session_id;       // session being targeted
    std::string target_id;        // IP / entity / session
    std::string target_room;      // which room acts on it
    std::string crime;            // what they did
    std::string evidence_hash;    // SHA of evidence packet
    std::string judge_signature;  // Room 2 auth signature
    uint8_t     issued_by;        // Must be Room 2
    uint8_t     copy_to;          // Room 0 always gets copy
    int64_t     issued_at_ms;
    int64_t     expires_at_ms;    // 24hr default
    bool        executed;         // Has Buzzkill acted?
    ThreatLevel threat_level;     // LOW → CRITICAL

    bool valid() const;           // Defined in green_light_trigger.cpp
};

// ── GREEN LIGHT (ERM execution authorization) ─────────
// Room 2 issues GL after warrant is confirmed.
// GL = permission for Buzzkill to fire in a specific room.
// Without a GL, Buzzkill cannot execute — safety interlock.
// gl_id          = human-readable "GL_001_<timestamp>"
// issued_by      = must be Room 2
// warrant_id     = links back to the originating warrant
struct GreenLight {
    std::string gl_id;            // "GL_001_<ms>"
    std::string session_id;
    std::string target_id;
    std::string action;           // ZAP / LOCK / HONEYPOT / CERTIFY
    std::string judge_signature;  // Room 2 auth signature
    std::string warrant_id;       // Links to originating warrant
    uint8_t     issued_by;        // Must be Room 2
    int64_t     issued_at_ms;
    int64_t     expires_at_ms;

    bool valid() const;           // Defined in green_light_trigger.cpp
};

// ── ROOM STATUS ──────────────────────────────────────
enum class RoomStatus : uint8_t {
    DARK   = 0,
    ALIVE  = 1,
    ALERT  = 2,
    FALLEN = 3,
    WAR    = 4
};

// ── BUZZKILL TIERS ───────────────────────────────────
enum class BuzzkillTier : uint8_t {
    SURGICAL  = 0,
    SCORCHED  = 1,
    LIVE_BURN = 2
};

// ── REJECT REASONS (PredatorGate) ────────────────────
enum class RejectReason : uint8_t {
    EXPIRED      = 0,
    REPLAYED     = 1,
    RATE_LIMIT   = 2,
    INVALID_HMAC = 3,
    MAX_STRIKES  = 4,
    UNKNOWN      = 255
};

// ── SYSTEM MODE ──────────────────────────────────────
enum class SystemMode : uint8_t {
    PEACE = 0,
    ALERT = 1,
    WAR   = 2
};

// ── AV RELAY STATE (TuRF) ────────────────────────────
enum class AVState : uint8_t {
    NORMAL     = 0,
    LOCKED     = 1,
    SOC_REPORT = 2
};

// ── ROOM REPORT (Heartbeat to Room Zero) ─────────────
struct RoomReport {
    uint8_t    room_id;
    RoomStatus status;
    uint32_t   energy;
    uint32_t   tokens_in_flight;
    uint8_t    threat_level;
    AVState    av_state;
    int64_t    timestamp;
};

// ── UN EVENT (Mesh-wide Defense Trigger) ─────────────
struct UNEvent {
    uint8_t     trigger_room;
    std::string threat_ip;
    SystemMode  escalation_level;
    int64_t     timestamp;
};

// ── JUDGE RULING (Room 2 LawGic) ──────────────────
enum class JudgeRuling : uint8_t {
    PENDING = 0,
    GRANTED = 1,
    DENIED  = 2,
    EXPIRED = 3
};

}  // namespace mesh
