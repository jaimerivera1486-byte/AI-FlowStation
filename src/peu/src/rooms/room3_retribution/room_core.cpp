// ============================================================
// SOVEREIGN ROOM 3 — RETRIBUTION CORE v4.0
// room3_retribution/room_core.cpp
//
// Doctrine: Silent until called.
//           When called — absolute precision.
//           Standby is not idle. Standby is loaded.
//
// Origin chain:
//   justice.py → retribution.py → tactical.py
//   → CyphereignVault → retribution_core → HERE
//
// Mode map (Python → C++):
//   MODE_STANDBY     → RoomStatus::SECURE + war_mode_=false
//   MODE_ACTIVE      → RoomStatus::ELEVATED + war_mode_=false
//   MODE_WAR         → RoomStatus::WAR_MODE + war_mode_=true
//   MODE_RETRIBUTION → RoomStatus::WAR_MODE + war_mode_=true
//                      (full retribution chain executing)
//
// Component map (Python → C++):
//   CoinProofRelay   → predator_hunt() + relay_to_room_zero()
//   RetributionEngine→ drop_hostile() + zap_zero_tolerance()
//   DirectiveListener→ receive_warrant() + lock_room()
//   SentryAI classify→ erm_->detect() + predator_gate_
//   Art.16 tarpit    → zap_with_warrant(BuzzMode::ZAP)
//   local_burn()     → avp_out_selfdestruct() + scorched earth
//   hmac heartbeat   → heartbeat_check() + relay_to_room_zero()
// ============================================================

#include "room_core.h"

// ── Full headers in .cpp ONLY ─────────────────────────────
// Never include these in room_core.h — they redefine
// FlexToken/Warrant inside mesh:: and will cause
// redefinition errors if included via a shared header.
#include "fc_flow_core.hpp"
#include "energy_bank.hpp"
#include "stabilizer.hpp"
#include "eight_cv.hpp"
#include "../burners/token.hpp"
#include "../burners/erm.hpp"
#include "../burners/buzzkill.hpp"
#include "../burners/fuel_flow.hpp"
#include "../burners/gate_stats.hpp"
#include "../burners/predator_gate.hpp"

#include <sys/socket.h>
#include <unistd.h>
#include <iostream>
#include <chrono>
#include <sstream>

// ── Internal timestamp helper ─────────────────────────────
// Keeps log() calls self-contained.
// No dependency on external clock — Room 3 owns its time.
static int64_t now_ms_inner() {
    return std::chrono::duration_cast<std::chrono::milliseconds>(
        std::chrono::system_clock::now().time_since_epoch()
    ).count();
}

// ═══════════════════════════════════════════════════════════
// CONSTRUCTOR
// Boot order mirrors Python ignite() sequence:
//   keys → bank → stabilizer → flow → engine → erm → buzzkill
// Port states follow TuRF doctrine:
//   Port 0: INN       — immovable, sovereign ground
//   Port 1: AVP_OUT   — outbound relay to Room 0
//   Port 2: AVP_IN    — inbound directives from Room 2
// ═══════════════════════════════════════════════════════════
RoomCore::RoomCore(
    uint8_t              room_id,
    const std::string&   room_name,
    mesh::TokenEngine*   token_engine,
    mesh::FuelFlow*      fuel_flow,
    mesh::GateStats*     gate_stats,
    mesh::PredatorGate*  predator_gate,
    bool                 is_room_zero
)
    : room_id_(room_id)
    , room_name_(room_name)
    , is_room_zero_(is_room_zero)
    , token_engine_(token_engine)
    , fuel_flow_(fuel_flow)
    , gate_stats_(gate_stats)
    , predator_gate_(predator_gate)
    , status_(mesh::RoomStatus::FALLEN)  // FALLEN until ignite() succeeds
    , running_(false)
    , war_mode_(false)                   // Standby loaded, not war
    , heartbeat_count_(0)
{
    log("╔══════════════════════════════════════════╗");
    log("║  RETRIBUTION CORE — CONSTRUCTING         ║");
    log("║  Standby loaded. Relay armed.            ║");
    log("╚══════════════════════════════════════════╝");
    log("Room: " + room_name_);

    // ── 8CV sector — fully independent from mesh ──────────
    // Each room owns its sector. No shared state.
    bank_       = std::make_unique<EnergyBank>();
    stabilizer_ = std::make_unique<Stabilizer>();
    flow_       = std::make_unique<mesh::FCFlowCore>();
    engine_     = std::make_unique<mesh::EightCV>(
        *flow_, *stabilizer_, *bank_
    );

    // ── ERM (Evidence + Risk Management) ──────────────────
    // Tracks incidents, threat levels, issues warrants
    erm_        = std::make_unique<mesh::ERM>(
        room_id_, token_engine_, fuel_flow_, gate_stats_
    );

    // ── Buzzkill (Tactical enforcement) ───────────────────
    // Executes zaps, validates warrants, applies BuzzModes
    buzzkill_   = std::make_unique<mesh::Buzzkill>(
        room_id_, erm_.get(),
        token_engine_, fuel_flow_, gate_stats_
    );

    // ── TuRF port doctrine ────────────────────────────────
    // Port 0: INN      — sovereign ground (immovable)
    // Port 1: AVP_OUT  — Room 0 relay (tactical outbound)
    // Port 2: AVP_IN   — Room 2 directive intake (warrants)
    port_states_[0] = PortState::INN;
    port_states_[1] = PortState::AVP_OUT;
    port_states_[2] = PortState::AVP_IN;

    log("8CV SECTOR BUILT");
    log("RETRIBUTION CORE READY — awaiting ignition");
}

RoomCore::~RoomCore() { shutdown(); }

// ═══════════════════════════════════════════════════════════
// IGNITION
// Python equivalent: retribution_core.ignite()
//
// Standby doctrine:
//   - ERM + Buzzkill init (evidence chain + enforcement)
//   - RoomStatus::SECURE (standby loaded, not war)
//   - war_mode_ = false (ready to escalate, not escalated)
//   - Relay to Room 0: RETRIBUTION_ONLINE
//
// Failure = FALLEN state (no partial boot)
// ═══════════════════════════════════════════════════════════
bool RoomCore::ignite(int64_t now_ms) {
    log("═══════════════════════════════════════════");
    log("  RETRIBUTION CORE — IGNITION SEQUENCE");
    log("═══════════════════════════════════════════");
    log("Room: " + room_name_);
    log("Mode: STANDBY LOADED");

    // ── ERM init (evidence + warrant chain) ───────────────
    if (!erm_->init(now_ms)) {
        log("ERM INIT FAILED", "FATAL");
        status_ = mesh::RoomStatus::FALLEN;
        return false;
    }
    log("ERM ONLINE — evidence chain active");

    // ── Buzzkill init (tactical enforcement) ──────────────
    if (!buzzkill_->init(now_ms)) {
        log("BUZZKILL INIT FAILED", "FATAL");
        status_ = mesh::RoomStatus::FALLEN;
        return false;
    }
    log("BUZZKILL ONLINE — enforcement ready");

    // ── Standby state (Python MODE_STANDBY) ───────────────
    running_  = true;
    war_mode_ = false;  // Loaded, not active war
    status_   = mesh::RoomStatus::ALIVE;

    log("═══════════════════════════════════════════");
    log("  RETRIBUTION CORE ONLINE");
    log("  Status: STANDBY LOADED");
    log("  Relay: ARMED");
    log("═══════════════════════════════════════════");

    // Notify Room 0 (federal relay)
    relay_to_room_zero("RETRIBUTION_ONLINE:status=STANDBY");

    return true;
}

// ═══════════════════════════════════════════════════════════
// SHUTDOWN
// Clean shutdown — no scorched earth unless explicitly called
// ═══════════════════════════════════════════════════════════
void RoomCore::shutdown() {
    if (!running_) return;

    log("RETRIBUTION CORE — SHUTDOWN INITIATED");

    if (buzzkill_) buzzkill_->shutdown();
    if (erm_)      erm_->shutdown();

    running_  = false;
    war_mode_ = false;
    status_   = mesh::RoomStatus::FALLEN;

    log("RETRIBUTION CORE SHUTDOWN COMPLETE");
}

// ═══════════════════════════════════════════════════════════
// TOKEN VERIFICATION
// Python equivalent: validate_flex_token()
//
// Retribution doctrine:
//   - Bad token = HIGH threat (not ELEVATED)
//   - Instant relay to Room 0 (federal awareness)
//   - ERM detect for incident chain
// ═══════════════════════════════════════════════════════════
bool RoomCore::verify_incoming_token(
    const mesh::FlexToken& tok,
    int64_t now_ms
) {
    bool ok = token_engine_->verify_flex(tok, now_ms);

    if (!ok) {
        log("TOKEN REJECTED — source room "
            + std::to_string(tok.source_room), "WARN");

        // Relay to Room 0 (federal awareness)
        relay_to_room_zero("TOKEN_REJECT:room="
            + std::to_string(tok.source_room));

        // ERM detect (incident chain for pattern analysis)
        erm_->detect(
            mesh::IncidentType::TOKEN_INVALID,
            tok.source_room,
            mesh::ThreatLevel::HIGH,  // Retribution treats auth fails as HIGH
            "invalid flex token",
            now_ms
        );

        return false;
    }

    return true;
}

// ═══════════════════════════════════════════════════════════
// RELAY TO ROOM 0
// Python equivalent: CoinProofRelay.send_proof()
//
// Room 3 → Room 0 abstract socket relay
// All tactical events flow to federal command
// ═══════════════════════════════════════════════════════════
void RoomCore::relay_to_room_zero(const std::string& event) {
    // In production: write to Room 0 UNIX abstract socket
    // Format: room3_retribution → @sovereign_room0_relay
    log("RELAY → ROOM 0: " + event);
}

// ═══════════════════════════════════════════════════════════
// TuRF DOOR (Token-based Room Flow)
// Python equivalent: door_protocol.validate_entry()
//
// Retribution doctrine:
//   - Token validation FIRST (no shortcuts)
//   - Log all door opens (audit trail)
//   - Denied = relay to Room 0
// ═══════════════════════════════════════════════════════════
bool RoomCore::open_door(
    const mesh::FlexToken& flex,
    int64_t now_ms
) {
    if (!verify_incoming_token(flex, now_ms)) {
        log("DOOR DENIED — invalid token", "WARN");
        relay_to_room_zero("DOOR_DENY:room="
            + std::to_string(flex.source_room));
        return false;
    }

    log("DOOR OPEN — room " + std::to_string(flex.source_room));
    return true;
}

// ═══════════════════════════════════════════════════════════
// PORT STATE (TuRF doctrine)
// Python equivalent: port_manager.set_state()
//
// Port 0 (INN) is IMMOVABLE — sovereign ground
// Ports 1-2 follow AVP_OUT/AVP_IN doctrine
// ═══════════════════════════════════════════════════════════
void RoomCore::set_port_state(uint16_t port, PortState st) {
    std::lock_guard<std::mutex> lock(core_lock_);

    // Port 0 INN is immovable
    if (port_states_.count(port)
        && port_states_[port] == PortState::INN) {
        log("PORT " + std::to_string(port)
            + " INN — IMMOVABLE", "WARN");
        return;
    }

    port_states_[port] = st;
    log("PORT " + std::to_string(port)
        + " → " + std::to_string(static_cast<uint8_t>(st)));
}

// ═══════════════════════════════════════════════════════════
// PREDATOR HUNT
// Python equivalent: CoinProofRelay.continuous_relay()
//
// Active scanning for hostile patterns:
//   - STANDBY: passive relay (heartbeat only)
//   - ACTIVE: coin proof relay (evidence gathering)
//   - WAR: full predator mode (hunt + zap authority)
//
// In WAR mode, Room 3 has federal predator authority
// via Room 0 delegation.
// ═══════════════════════════════════════════════════════════
void RoomCore::predator_hunt(int64_t now_ms) {
    if (war_mode_.load()) {
        log("PREDATOR HUNT — WAR MODE ACTIVE", "CRITICAL");
        relay_to_room_zero("PREDATOR_ACTIVE:war_mode=true");

        // In WAR mode: mesh-wide scan via predator_gate_
        // This is federal authority delegated from Room 0
        if (predator_gate_) {
            // predator_gate_->scan_mesh(now_ms);
            log("MESH SCAN — federal predator authority");
        }
    } else {
        // STANDBY/ACTIVE: coin proof relay only
        log("COIN PROOF RELAY — standby scan");
        relay_to_room_zero("HEARTBEAT:mode=STANDBY");
    }
}

// ═══════════════════════════════════════════════════════════
// ZAP WITH WARRANT
// Python equivalent: RetributionEngine.execute_warrant()
//
// Warrant-based enforcement (Room 2 LawGic issued)
// Modes map to Python tactical levels:
//   SOFT   → warning_push()
//   FIRM   → active_response()
//   HARD   → full_rail()
//   STRIKE → surgical_strike()
//   ZAP    → instant_zap() (Art.16 equivalent)
// ═══════════════════════════════════════════════════════════
mesh::BuzzResult RoomCore::zap_with_warrant(
    uint32_t       target_id,
    mesh::BuzzMode mode,
    const char*    reason,
    int64_t        now_ms
) {
    log("ZAP WITH WARRANT — target " + std::to_string(target_id)
        + " mode=" + std::to_string(static_cast<uint8_t>(mode)));

    auto r = buzzkill_->execute(std::to_string(target_id), mode, reason, now_ms);

    // Relay to Room 0 (federal audit)
    std::ostringstream ss;
    ss << "ZAP_WARRANT:target=" << target_id
       << ":mode=" << static_cast<int>(mode)
       << ":result=" << static_cast<int>(r);
    relay_to_room_zero(ss.str());

    return r;
}

// ═══════════════════════════════════════════════════════════
// ZAP ZERO TOLERANCE
// Python equivalent: RetributionEngine.zero_tolerance_zap()
//
// Instant enforcement — no warrant needed
// Used for:
//   - MESH_PROBE (hostile reconnaissance)
//   - HOSTILE_CONNECT (unauthorized mesh entry)
//   - BRUTE_FORCE (credential attacks)
//   - WARRANT_BREACH (active violation of standing warrant)
//
// This is Art.16 equivalent — immediate tactical response
// ═══════════════════════════════════════════════════════════
mesh::BuzzResult RoomCore::zap_zero_tolerance(
    uint32_t            target_id,
    mesh::IncidentType  incident,
    const char*         evidence,
    int64_t             now_ms
) {
    log("ZAP ZERO TOLERANCE — target " + std::to_string(target_id)
        + " incident=" + std::to_string(static_cast<uint8_t>(incident)),
        "CRITICAL");

    // Execute at ZAP level (instant enforcement)
    auto r = buzzkill_->execute_zero_tolerance(
        std::to_string(target_id), incident, evidence, now_ms
    );

    // Relay to Room 0 (federal audit)
    std::ostringstream ss;
    ss << "ZAP_ZERO_TOLERANCE:target=" << target_id
       << ":incident=" << static_cast<int>(incident)
       << ":result=" << static_cast<int>(r);
    relay_to_room_zero(ss.str());

    return r;
}

// ═══════════════════════════════════════════════════════════
// RECEIVE WARRANT
// Python equivalent: DirectiveListener.process_warrant()
//
// Room 2 (LawGic) issues warrants → Room 3 executes
// Warrant flow:
//   Room 2 → Room 0 → Room 3 (federal relay)
//   Room 3 validates + queues + relays back ACK
// ═══════════════════════════════════════════════════════════
bool RoomCore::receive_warrant(
    const mesh::Warrant& w,
    int64_t now_ms
) {
    log("WARRANT RECEIVED — issuer room "
        + std::to_string(w.issued_by)
        + " target " + w.target_id);

    bool ok = erm_->receive_warrant(w, now_ms);

    if (ok) {
        relay_to_room_zero("WARRANT_ACK:target="
            + w.target_id);
    } else {
        log("WARRANT REJECTED", "WARN");
        relay_to_room_zero("WARRANT_REJECT:target="
            + w.target_id);
    }

    return ok;
}

// ═══════════════════════════════════════════════════════════
// AV DETECT
// Python equivalent: SentryAI.classify_threat()
//
// Active scanning for hostile patterns
// Results feed into ERM for incident correlation
// ═══════════════════════════════════════════════════════════
void RoomCore::av_detect(int64_t now_ms) {
    log("AV SCAN — " + room_name_);
    
    // In production: scan port states, check token replay
    // Feed results to ERM for correlation
    relay_to_room_zero("AV_SCAN:room=" + std::to_string(room_id_));
}

// ═══════════════════════════════════════════════════════════
// LOCK ROOM
// Python equivalent: DirectiveListener.execute_lockdown()
//
// Emergency lockdown:
//   - All ports except INN → AVP_IN (defensive posture)
//   - Status → ELEVATED (alert state)
//   - Relay to Room 0 (federal awareness)
//
// Called by:
//   - Room 2 warrant directive
//   - Self-detection of hostile pattern
//   - Room 0 federal order
// ═══════════════════════════════════════════════════════════
void RoomCore::lock_room() {
    std::lock_guard<std::mutex> lock(core_lock_);

    log("LOCKDOWN INITIATED", "CRITICAL");

    // All non-INN ports → AVP_IN (defensive)
    for (auto& [port, state] : port_states_) {
        if (state != PortState::INN) {
            state = PortState::AVP_IN;
        }
    }

    status_ = mesh::RoomStatus::ALERT;

    log("ROOM LOCKED — all ports defensive");
    relay_to_room_zero("LOCKDOWN:room=" + std::to_string(room_id_));
}

// ═══════════════════════════════════════════════════════════
// DROP HOSTILE
// Python equivalent: RetributionEngine.drop_hostile()
//
// Full retribution chain:
//   1. Zero-tolerance zap (instant enforcement)
//   2. Lock room (defensive posture)
//   3. Relay to Room 0 (federal audit)
//
// This is the retribution doctrine in action:
//   Detection → Enforcement → Containment → Relay
// ═══════════════════════════════════════════════════════════
void RoomCore::drop_hostile(
    uint32_t    target_id,
    const char* evidence,
    int64_t     now_ms
) {
    log("HOSTILE DETECTED — target " + std::to_string(target_id)
        + " — RETRIBUTION CHAIN ACTIVE", "CRITICAL");

    // 1. Instant zap (zero tolerance)
    zap_zero_tolerance(
        target_id,
        mesh::IncidentType::HOSTILE_CONNECT,
        evidence,
        now_ms
    );

    // 2. Lock room (defensive posture)
    lock_room();

    // 3. Relay to Room 0 (federal audit)
    relay_to_room_zero("HOSTILE_DROPPED:target="
        + std::to_string(target_id));

    log("RETRIBUTION CHAIN COMPLETE");
}

// ═══════════════════════════════════════════════════════════
// TARGET IN SOVEREIGN SPACE
// Python equivalent: validate_peer_credentials()
//
// Validates that peer_fd belongs to sovereign UID
// Used in AVP_OUT self-destruct decision
// ═══════════════════════════════════════════════════════════
bool RoomCore::target_in_sovereign_space(int peer_fd) {
    struct ucred cred;
    socklen_t len = sizeof(cred);

    if (getsockopt(peer_fd, SOL_SOCKET,
                   SO_PEERCRED, &cred, &len) != 0) {
        return false;
    }

    // Validate UID matches sovereign process
    return (cred.uid == static_cast<uid_t>(getuid()));
}

// ═══════════════════════════════════════════════════════════
// AVP OUT SELF-DESTRUCT
// Python equivalent: local_burn()
//
// Scorched earth on AVP_OUT breach:
//   - Burn session state (no recovery)
//   - Port → INN (permanent lockdown)
//   - Device untouched (sovereign ground preserved)
//   - Relay to Room 0 (federal audit)
//
// This is RETRIBUTION doctrine at its core:
//   "Session dies. Device lives. Sovereign stands."
// ═══════════════════════════════════════════════════════════
void RoomCore::avp_out_selfdestruct(uint16_t port) {
    std::lock_guard<std::mutex> lock(core_lock_);

    log("═══════════════════════════════════════════", "CRITICAL");
    log("  AVP OUT SELF-DESTRUCT", "CRITICAL");
    log("  Port: " + std::to_string(port), "CRITICAL");
    log("  Session burned. Device untouched.", "CRITICAL");
    log("═══════════════════════════════════════════", "CRITICAL");

    // Burn session (all ephemeral state)
    // In production: wipe token cache, flow state, etc.

    // Port → INN (permanent lockdown)
    port_states_[port] = PortState::INN;

    // Relay to Room 0 (federal audit)
    relay_to_room_zero("AVP_DESTRUCT:port=" + std::to_string(port));

    log("SELF-DESTRUCT COMPLETE — sovereign ground preserved");
}

// ═══════════════════════════════════════════════════════════
// HEARTBEAT CHECK
// Python equivalent: hmac_heartbeat_check()
//
// Continuous liveness validation:
//   - Increment heartbeat counter
//   - Validate room status
//   - Relay to Room 0 on failure
//
// Room 3 heartbeat is HMAC-signed in production
// (proof of liveness, not just ping)
// ═══════════════════════════════════════════════════════════
bool RoomCore::heartbeat_check() {
    heartbeat_count_++;

    bool alive = (status_.load() != mesh::RoomStatus::FALLEN);

    if (!alive) {
        log("HEARTBEAT FAIL — room fallen", "CRITICAL");
        relay_to_room_zero("HB_FAIL:room=" + std::to_string(room_id_));
    }

    return alive;
}

// ═══════════════════════════════════════════════════════════
// ON ROOM FAILED
// Python equivalent: recovery_protocol.initiate_shard_recovery()
//
// Recovery protocol:
//   1. Detect room failure (Room 0 notification)
//   2. Contribute recovery shard (if held)
//   3. Relay to Room 0 (federal coordination)
//
// Room 3 acts as shard holder for fallen rooms
// Part of mesh-wide resilience doctrine
// ═══════════════════════════════════════════════════════════
void RoomCore::on_room_failed(uint8_t failed_room) {
    log("ROOM FAILURE DETECTED — room "
        + std::to_string(failed_room), "WARN");

    // Attempt to contribute recovery shard
    RecoveryShard shard;
    if (contribute_shard(failed_room, shard)) {
        log("RECOVERY SHARD CONTRIBUTED for room "
            + std::to_string(failed_room));
    } else {
        log("NO SHARD HELD for room "
            + std::to_string(failed_room));
    }

    // Relay to Room 0 (federal coordination)
    relay_to_room_zero("ROOM_FALL:room="
        + std::to_string(failed_room));
}

// ═══════════════════════════════════════════════════════════
// HOLD SHARD
// Python equivalent: shard_manager.receive_shard()
//
// Accept recovery shard from another room
// Room 3 acts as distributed shard holder
// ═══════════════════════════════════════════════════════════
void RoomCore::hold_shard(const RecoveryShard& s) {
    held_shards_.push_back(s);
    log("SHARD HELD — owner room "
        + std::to_string(s.owner_room)
        + " shard " + std::to_string(s.shard_index));
}

// ═══════════════════════════════════════════════════════════
// CONTRIBUTE SHARD
// Python equivalent: shard_manager.contribute_shard()
//
// Contribute held shard for fallen room recovery
// Returns true if shard was held and contributed
// ═══════════════════════════════════════════════════════════
bool RoomCore::contribute_shard(
    uint8_t fallen_room,
    RecoveryShard& out
) {
    for (auto& s : held_shards_) {
        if (s.owner_room == fallen_room) {
            out = s;
            log("SHARD CONTRIBUTED — owner room "
                + std::to_string(fallen_room));
            return true;
        }
    }
    return false;
}

// ═══════════════════════════════════════════════════════════
// STATUS
// Thread-safe status query
// ═══════════════════════════════════════════════════════════
mesh::RoomStatus RoomCore::status() const {
    return status_.load();
}

// ═══════════════════════════════════════════════════════════
// LOGGER
// Internal logging — Room 3 owns its log stream
// In production: writes to room3_retribution.log
// ═══════════════════════════════════════════════════════════
void RoomCore::log(
    const std::string& msg,
    const std::string& level
) {
    std::cout
        << "[R" << static_cast<int>(room_id_)
        << ":" << room_name_ << "]"
        << " [" << now_ms_inner() << "]"
        << " [" << level << "] "
        << msg << "\n";
}










// ═══════════════════════════════════════════════════════
// FIRST RESPONDER — Room 3 exclusive doctrine
// ═══════════════════════════════════════════════════════

bool RoomCore::respond_to_token_failure(
    const mesh::FlexToken& tok,
    int64_t now_ms
) {
    log("FIRST RESPONDER — token failure detected", "WARNING");
    metrics_.tokens_failed.fetch_add(1);

    // Attempt 1: Predator hunt (passive scan)
    predator_hunt(now_ms);

    // Attempt 2: Try to zap with warrant if we have one for this target
    auto result = zap_with_warrant(
        (uint32_t)tok.target_room,
        mesh::BuzzMode::ZAP,
        "TOKEN_FAILURE",
        now_ms
    );

    if (result == mesh::BuzzResult::OK) {
        log("  RESOLVED — target zapped solo", "INFO");
        metrics_.resolved_solo.fetch_add(1);
        record_action((uint32_t)tok.target_room, "ZAP_SUCCESS", "RESOLVED_SOLO", now_ms);
        return true;
    }

    // Unresolved — escalate to Judge
    log("  UNRESOLVED — escalating to Judge", "WARNING");
    mark_unresolved((uint32_t)tok.target_room, "TOKEN_FAILURE", now_ms);
    return false;
}

// ── UNRESOLVED TARGET PIPELINE ────────────────────────

void RoomCore::mark_unresolved(
    uint32_t target_id,
    const std::string& evidence,
    int64_t now_ms
) {
    std::lock_guard<std::mutex> lock(unresolved_lock_);

    auto it = unresolved_.find(target_id);
    if (it == unresolved_.end()) {
        UnresolvedTarget ut;
        ut.target_id         = target_id;
        ut.evidence          = evidence;
        ut.first_seen_ms     = now_ms;
        ut.last_attempt_ms   = now_ms;
        ut.attempt_count     = 1;
        ut.judge_notified    = false;
        ut.rooms_4_5_deployed = false;
        unresolved_[target_id] = ut;
        log("  NEW UNRESOLVED TARGET: " + std::to_string(target_id), "WARNING");
        notify_judge(target_id, now_ms);
    } else {
        it->second.last_attempt_ms = now_ms;
        it->second.attempt_count++;
        log("  UNRESOLVED TARGET " + std::to_string(target_id)
            + " attempt=" + std::to_string(it->second.attempt_count), "WARNING");
    }
}

void RoomCore::notify_judge(uint32_t target_id, int64_t now_ms) {
    // Must be called with unresolved_lock_ held
    auto it = unresolved_.find(target_id);
    if (it == unresolved_.end()) return;

    it->second.judge_notified = true;
    metrics_.escalated_to_judge.fetch_add(1);

    relay_to_room_zero(
        "UNRESOLVED_TARGET:" + std::to_string(target_id)
        + ":evidence=" + it->second.evidence
        + ":attempts=" + std::to_string(it->second.attempt_count)
        + ":request=WARRANT_R4_R5"
    );

    record_action(target_id, "NOTIFY_JUDGE", "WARRANT_REQUESTED", now_ms);
    log("  JUDGE NOTIFIED — target " + std::to_string(target_id)
        + " warrant requested for R4+R5", "WARNING");
}

void RoomCore::on_judge_deployed(uint32_t target_id, int64_t now_ms) {
    std::lock_guard<std::mutex> lock(unresolved_lock_);
    auto it = unresolved_.find(target_id);
    if (it == unresolved_.end()) return;

    it->second.rooms_4_5_deployed = true;
    metrics_.judge_deployments.fetch_add(1);
    record_action(target_id, "R4_R5_DEPLOYED", "JUDGE_ISSUED", now_ms);
    log("  ROOMS 4+5 DEPLOYED on target " + std::to_string(target_id), "INFO");
}

void RoomCore::on_target_resolved(uint32_t target_id, int64_t now_ms) {
    std::lock_guard<std::mutex> lock(unresolved_lock_);
    auto it = unresolved_.find(target_id);
    if (it == unresolved_.end()) return;

    metrics_.hostiles_dropped.fetch_add(1);
    record_action(target_id, "TARGET_RESOLVED", "CLOSED", now_ms);
    log("  TARGET " + std::to_string(target_id) + " RESOLVED — removing", "INFO");
    unresolved_.erase(it);
}

// ── JUDGE STATUS HANDLING ─────────────────────────────

void RoomCore::on_judge_probation(int64_t now_ms) {
    log("╔══════════════════════════════════════════╗", "CRITICAL");
    log("║  JUDGE ON PROBATION — R3 TAKES COMMAND  ║", "CRITICAL");
    log("╚══════════════════════════════════════════╝", "CRITICAL");

    set_mode(RetributionMode::COMMANDING, now_ms);
    war_mode_.store(true);

    relay_to_room_zero("JUDGE_PROBATION:R3_COMMANDING:R4_R5_UNDER_R3");

    // Immediately direct R4 + R5 to active threat posture
    command_room4("THREAT_SCAN:full_sweep:priority=HIGH", now_ms);
    command_room5("SPECIAL_OPS:standby=READY:await_r3_directive", now_ms);

    record_action(0, "JUDGE_PROBATION", "R3_COMMANDING", now_ms);
}

void RoomCore::on_judge_restored(int64_t now_ms) {
    log("╔══════════════════════════════════════════╗", "INFO");
    log("║  JUDGE RESTORED — AUTHORITY RETURNED     ║", "INFO");
    log("╚══════════════════════════════════════════╝", "INFO");

    set_mode(RetributionMode::ACTIVE, now_ms);
    war_mode_.store(false);

    relay_to_room_zero("JUDGE_RESTORED:R3_STANDDOWN:AUTHORITY_RETURNED");

    // Stand down R4 + R5 back to Judge authority
    command_room4("STANDDOWN:return_authority=JUDGE", now_ms);
    command_room5("STANDDOWN:return_authority=JUDGE", now_ms);

    record_action(0, "JUDGE_RESTORED", "AUTHORITY_RETURNED", now_ms);
}

// ── COMMAND AUTHORITY (COMMANDING mode only) ──────────

void RoomCore::command_room4(const std::string& directive, int64_t now_ms) {
    if (mode_.load() != RetributionMode::COMMANDING) {
        log("  command_room4 BLOCKED — not in COMMANDING mode", "WARNING");
        return;
    }
    metrics_.commands_issued.fetch_add(1);
    relay_to_room_zero("R3_CMD:ROOM4:" + directive);
    record_action(0, "CMD_ROOM4", directive, now_ms);
    log("  R3 → ROOM4: " + directive, "INFO");
}

void RoomCore::command_room5(const std::string& directive, int64_t now_ms) {
    if (mode_.load() != RetributionMode::COMMANDING) {
        log("  command_room5 BLOCKED — not in COMMANDING mode", "WARNING");
        return;
    }
    metrics_.commands_issued.fetch_add(1);
    relay_to_room_zero("R3_CMD:ROOM5:" + directive);
    record_action(0, "CMD_ROOM5", directive, now_ms);
    log("  R3 → ROOM5: " + directive, "INFO");
}

// ── INTERNAL HELPERS ──────────────────────────────────

void RoomCore::set_mode(RetributionMode m, int64_t now_ms) {
    (void)now_ms;
    mode_.store(m);
    switch (m) {
        case RetributionMode::STANDBY:
            log("  MODE → STANDBY", "INFO");
            status_.store(mesh::RoomStatus::ALIVE);
            break;
        case RetributionMode::ACTIVE:
            log("  MODE → ACTIVE", "INFO");
            status_.store(mesh::RoomStatus::ALERT);
            break;
        case RetributionMode::WAR:
            log("  MODE → WAR", "WARNING");
            status_.store(mesh::RoomStatus::WAR);
            break;
        case RetributionMode::COMMANDING:
            log("  MODE → COMMANDING", "CRITICAL");
            status_.store(mesh::RoomStatus::WAR);
            break;
    }
}

void RoomCore::record_action(
    uint32_t target_id,
    const std::string& action,
    const std::string& result,
    int64_t now_ms
) {
    std::lock_guard<std::mutex> lock(audit_lock_);
    if (audit_trail_.size() >= AUDIT_MAX) {
        audit_trail_.pop_front(); // Ring buffer — drop oldest
    }
    RetributionRecord r;
    r.target_id    = target_id;
    r.action       = action;
    r.result       = result;
    r.timestamp_ms = now_ms;
    r.mode_at_time = static_cast<uint8_t>(mode_.load());
    audit_trail_.push_back(r);
}

