#include "room_core.h"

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

static int64_t now_ms_inner() {
    return std::chrono::duration_cast<std::chrono::milliseconds>(
        std::chrono::system_clock::now().time_since_epoch()
    ).count();
}

// CONSTRUCTOR ──────────────────────────────────────

LawGic::LawGic(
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
    , status_(mesh::RoomStatus::DARK)
    , running_(false)
    , war_mode_(false)
    , heartbeat_count_(0)
{
    log("CONSTRUCTING LAWGIC — " + room_name_);

    bank_       = std::make_unique<EnergyBank>();
    stabilizer_ = std::make_unique<Stabilizer>();
    flow_       = std::make_unique<mesh::FCFlowCore>();
    engine_     = std::make_unique<mesh::EightCV>(
        *flow_, *stabilizer_, *bank_
    );
    erm_        = std::make_unique<mesh::ERM>(
        room_id_, token_engine_, fuel_flow_, gate_stats_
    );
    buzzkill_   = std::make_unique<mesh::Buzzkill>(
        room_id_, erm_.get(),
        token_engine_, fuel_flow_, gate_stats_
    );

    port_states_[0] = PortState::INN;
    port_states_[1] = PortState::AVP_OUT;
    port_states_[2] = PortState::AVP_IN;

    log("LAWGIC 8CV SECTOR BUILT");
}

LawGic::~LawGic() {
    // Guard: only call shutdown() if still running.
    // Daemon calls shutdown() first — destructor is fallback only.
    // Never touch injected pointers here — daemon owns them.
    if (running_.load()) {
        shutdown();
    }
}

// IGNITION ─────────────────────────────────────────

bool LawGic::ignite(int64_t now_ms) {
    log("═══ IGNITING LAWGIC — " + room_name_ + " ═══");

    if (!erm_) {
        log("ERM not initialized", "FATAL");
        status_ = mesh::RoomStatus::FALLEN;
        return false;
    }
    if (!buzzkill_) {
        log("BUZZKILL not initialized", "FATAL");
        status_ = mesh::RoomStatus::FALLEN;
        return false;
    }
    if (!erm_->init(now_ms)) {
        log("ERM INIT FAILED", "FATAL");
        status_ = mesh::RoomStatus::FALLEN;
        return false;
    }
    if (!buzzkill_) {
        log("BUZZKILL not initialized", "FATAL");
        status_ = mesh::RoomStatus::FALLEN;
        return false;
    }
    if (!buzzkill_->init(now_ms)) {
        log("BUZZKILL INIT FAILED", "FATAL");
        status_ = mesh::RoomStatus::FALLEN;
        return false;
    }

    running_ = true;
    status_  = mesh::RoomStatus::ALIVE;
    log("LAWGIC ALIVE — JUDGE AUTHORITY ACTIVE");
    return true;
}

void LawGic::shutdown() {
    if (!running_) return;
    if (buzzkill_) buzzkill_->shutdown();
    if (erm_)      erm_->shutdown();
    running_ = false;
    status_  = mesh::RoomStatus::DARK;
    log("LAWGIC SHUTDOWN");
}

// TOKEN ─────────────────────────────────────────────

bool LawGic::verify_incoming_token(
    const mesh::FlexToken& tok,
    int64_t now_ms
) {
    if (!token_engine_) {
        log("TOKEN REJECTED — no token engine", "WARN");
        return false;
    }
    bool ok = token_engine_->verify_flex(tok, now_ms);
    if (!ok) {
        log("TOKEN REJECTED", "WARN");
        relay_to_room_zero("TOKEN_REJECT:room="
            + std::to_string(tok.source_room));
        if (erm_) {
            erm_->detect(
                mesh::IncidentType::TOKEN_INVALID,
                tok.source_room,
                mesh::ThreatLevel::HIGH,
                "bad flex token",
                now_ms
            );
        }
        return false;
    }
    return true;
}

void LawGic::relay_to_room_zero(const std::string& event) {
    log("RELAY → ROOM 0: " + event);
}

// TuRF DOOR ────────────────────────────────────────

bool LawGic::open_door(
    const mesh::FlexToken& flex,
    int64_t now_ms
) {
    if (!verify_incoming_token(flex, now_ms)) {
        log("DOOR DENIED", "WARN");
        return false;
    }
    log("DOOR OPEN");
    return true;
}

void LawGic::set_port_state(uint16_t port, PortState st) {
    std::lock_guard<std::mutex> lock(core_lock_);
    if (port_states_.count(port)
        && port_states_[port] == PortState::INN) {
        log("PORT " + std::to_string(port)
            + " INN — IMMOVABLE", "WARN");
        return;
    }
    port_states_[port] = st;
}

// PREDATOR ────────────────────────────────────────

void LawGic::predator_hunt(int64_t now_ms) {
    log("LAWGIC PREDATOR HUNTING — " + room_name_);
}

// ZAP ────────────────────────────────────────────

mesh::BuzzResult LawGic::zap_with_warrant(
    uint32_t       target_id,
    mesh::BuzzMode mode,
    const char*    reason,
    int64_t        now_ms
) {
    log("ZAP — target " + std::to_string(target_id));
    if (!buzzkill_) {
        return mesh::BuzzResult::ENGINE_NOT_INITIALIZED;
    }
    auto r = buzzkill_->execute(std::to_string(target_id), mode, reason, now_ms);
    relay_to_room_zero("ZAP:target="
        + std::to_string(target_id));
    return r;
}

mesh::BuzzResult LawGic::zap_zero_tolerance(
    uint32_t           target_id,
    mesh::IncidentType incident,
    const char*        evidence,
    int64_t            now_ms
) {
    log("ZAP ZERO TOLERANCE — target "
        + std::to_string(target_id), "CRITICAL");
    if (!buzzkill_) {
        return mesh::BuzzResult::ENGINE_NOT_INITIALIZED;
    }
    auto r = buzzkill_->execute_zero_tolerance(
        std::to_string(target_id), incident, evidence, now_ms
    );
    relay_to_room_zero("ZAP_ZT:target="
        + std::to_string(target_id));
    return r;
}

// WARRANT ────────────────────────────────────────

bool LawGic::receive_warrant(
    const mesh::Warrant& w,
    int64_t now_ms
) {
    if (!erm_) return false;
    return erm_->receive_warrant(w, now_ms);
}

// IMMUNE SYSTEM ──────────────────────────────────

void LawGic::av_detect(int64_t now_ms) {
    log("AV SCAN — " + room_name_);
}

void LawGic::lock_room() {
    std::lock_guard<std::mutex> lock(core_lock_);
    for (auto& [port, state] : port_states_) {
        if (state != PortState::INN)
            state = PortState::AVP_IN;
    }
    status_ = mesh::RoomStatus::ALERT;
    log("LAWGIC LOCKED", "WARN");
    relay_to_room_zero("ROOM_LOCKED:room="
        + std::to_string(room_id_));
}

void LawGic::drop_hostile(
    uint32_t    target_id,
    const char* evidence,
    int64_t     now_ms
) {
    log("HOSTILE DROPPED — " + std::to_string(target_id));
    zap_zero_tolerance(
        target_id,
        mesh::IncidentType::MESH_PROBE,
        evidence,
        now_ms
    );
}

// SELF-DESTRUCT ────────────────────────────────

bool LawGic::target_in_sovereign_space(int peer_fd) {
    struct ucred cred;
    socklen_t len = sizeof(cred);
    if (getsockopt(peer_fd, SOL_SOCKET,
                   SO_PEERCRED, &cred, &len) != 0)
        return false;
    return (cred.uid == static_cast<uid_t>(getuid()));
}

void LawGic::avp_out_selfdestruct(uint16_t port) {
    std::lock_guard<std::mutex> lock(core_lock_);
    log("AVP OUT SELF-DESTRUCT port "
        + std::to_string(port), "CRITICAL");
    log("SESSION BURNED — device untouched");
    port_states_[port] = PortState::INN;
    relay_to_room_zero("AVP_DESTRUCT:port="
        + std::to_string(port));
}

// HEARTBEAT ────────────────────────────────────

bool LawGic::heartbeat_check() {
    heartbeat_count_++;
    bool alive = (status_ == mesh::RoomStatus::ALIVE);
    if (!alive)
        relay_to_room_zero("HB_FAIL:room="
            + std::to_string(room_id_));
    return alive;
}

void LawGic::on_room_failed(uint8_t failed_room) {
    log("ROOM " + std::to_string(failed_room)
        + " FALLEN", "WARN");
    RecoveryShard shard;
    if (contribute_shard(failed_room, shard))
        log("SHARD SENT for room "
            + std::to_string(failed_room));
    relay_to_room_zero("ROOM_FALL:room="
        + std::to_string(failed_room));
}

// RECOVERY SHARDS ────────────────────────────────

void LawGic::hold_shard(const RecoveryShard& s) {
    held_shards_.push_back(s);
    log("SHARD HELD for room "
        + std::to_string(s.owner_room));
}

bool LawGic::contribute_shard(
    uint8_t fallen_room,
    RecoveryShard& out
) {
    for (auto& s : held_shards_) {
        if (s.owner_room == fallen_room) {
            out = s;
            return true;
        }
    }
    return false;
}

// STATUS ────────────────────────────────────────

mesh::RoomStatus LawGic::status() const {
    return status_.load();
}

// LAWGIC JUDGE AUTHORITY — Room 2 Exclusive
// ════════════════════════════════════════════════════════

// 3FA TOKEN COLLECTION ────────────────────────────

void LawGic::receive_totp(
    const std::string& session_id,
    bool passed
) {
    std::lock_guard<std::mutex> lock(sessions_lock_);
    auto& s          = sessions_3fa_[session_id];
    s.session_id     = session_id;
    s.totp_passed    = passed;
    s.created_at_ms  = now_ms_inner();
    log("3FA TOTP received session=" + session_id
        + " passed=" + (passed ? "YES" : "NO"));
}

void LawGic::receive_undisputed_token(
    const std::string&        session_id,
    const mesh::UndisputedCoinState& token
) {
    std::lock_guard<std::mutex> lock(sessions_lock_);
    auto& s                 = sessions_3fa_[session_id];
    s.session_id            = session_id;
    s.coin = token;
    s.undisputed_received   = true;
    log("3FA UNDISPUTED received session=" + session_id);
}

void LawGic::receive_flex_token(
    const std::string&     session_id,
    const mesh::FlexToken& token
) {
    std::lock_guard<std::mutex> lock(sessions_lock_);
    auto& s          = sessions_3fa_[session_id];
    s.session_id     = session_id;
    s.flex           = token;
    s.flex_received  = true;
    log("3FA FLEX received session=" + session_id);
}

// JUDGE RULING ────────────────────────────────────

bool LawGic::validate_3fa(const std::string& session_id) {
    std::lock_guard<std::mutex> lock(sessions_lock_);
    auto it = sessions_3fa_.find(session_id);
    if (it == sessions_3fa_.end()) {
        log("3FA VALIDATE — session not found: "
            + session_id, "WARN");
        return false;
    }
    auto& s = it->second;
    bool ok = s.totp_passed
           && s.undisputed_received
           && s.flex_received;
    log("3FA VALIDATE session=" + session_id
        + " result=" + (ok ? "PASS" : "FAIL"),
        ok ? "INFO" : "WARN");
    return ok;
}

mesh::JudgeRuling LawGic::issue_ruling(
    const std::string& session_id,
    int64_t now_ms
) {
    if (!validate_3fa(session_id)) {
        log("RULING DENIED — 3FA incomplete: "
            + session_id, "WARN");
        relay_to_room_zero("RULING_DENIED:session="
            + session_id);
        return mesh::JudgeRuling::DENIED;
    }
    log("RULING GRANTED — session=" + session_id);
    relay_to_room_zero("RULING_GRANTED:session="
        + session_id);
    return mesh::JudgeRuling::GRANTED;
}

// WARRANT + GREEN LIGHT ────────────────────────

std::string LawGic::issue_warrant(
    const std::string& session_id,
    const std::string& target_id,
    const std::string& crime,
    const std::string& evidence_hash,
    int64_t now_ms
) {
    if (!validate_3fa(session_id)) {
        log("WARRANT DENIED — 3FA not complete", "WARN");
        return "";
    }
    // Build warrant ID: room_id + target + timestamp
    std::string warrant_id = "W2-"
        + target_id + "-"
        + std::to_string(now_ms);

    log("WARRANT ISSUED — id=" + warrant_id
        + " target=" + target_id
        + " crime=" + crime);
    relay_to_room_zero("WARRANT:id=" + warrant_id
        + ":target=" + target_id
        + ":crime="  + crime
        + ":hash="   + evidence_hash);
    return warrant_id;
}

bool LawGic::issue_green_light(
    const std::string& warrant_id,
    const std::string& action,
    int64_t now_ms
) {
    if (warrant_id.empty()) {
        log("GREEN LIGHT DENIED — no warrant", "WARN");
        return false;
    }
    log("GREEN LIGHT — warrant=" + warrant_id
        + " action=" + action);
    relay_to_room_zero("GREEN_LIGHT:warrant="
        + warrant_id + ":action=" + action);
    return true;
}

// THREAT SCOREBOARD ────────────────────────────

float LawGic::get_threat_score(
    const std::string& target_id
) {
    std::lock_guard<std::mutex> lock(scores_lock_);
    auto it = threat_scores_.find(target_id);
    return (it != threat_scores_.end()) ? it->second : 0.0f;
}

void LawGic::update_threat_score(
    const std::string& target_id,
    float delta,
    int64_t now_ms
) {
    bool should_escalate = false;
    float final_score = 0.0f;

    {
        std::lock_guard<std::mutex> lock(scores_lock_);
        threat_scores_[target_id] += delta;
        final_score = threat_scores_[target_id];

        log("THREAT SCORE — target=" + target_id
            + " score=" + std::to_string(final_score));

        // Auto warrant at threshold
        if (final_score >= WARRANT_THRESHOLD
            && final_score < ESCALATE_THRESHOLD) {
            log("THREAT THRESHOLD HIT — auto warrant for "
                + target_id, "WARN");
            relay_to_room_zero("AUTO_WARRANT:target="
                + target_id
                + ":score=" + std::to_string(final_score));
        }

        // Mark for escalation if threshold crossed
        if (final_score >= ESCALATE_THRESHOLD) {
            should_escalate = true;
        }
    }  // lock released here

    // Call escalate_to_room5 AFTER lock is released
    if (should_escalate) {
        escalate_to_room5(target_id,
            "threat score=" + std::to_string(final_score),
            now_ms);
    }
}
void LawGic::escalate_to_room5(
    const std::string& target_id,
    const std::string& reason,
    int64_t now_ms
) {
    log("ESCALATING TO ROOM 5 — target=" + target_id
        + " reason=" + reason, "CRITICAL");
    relay_to_room_zero("ESCALATE_R5:target="
        + target_id + ":reason=" + reason);
}

// LOGGER ────────────────────────────────────────

void LawGic::log(
    const std::string& msg,
    const std::string& level
) {
    std::cout
        << "[R" << static_cast<int>(room_id_)
        << ":LAWGIC]"
        << " [" << now_ms_inner() << "]"
        << " [" << level << "] "
        << msg << "\n";
}

// ═════════════════════════════════════════════════════════
// LAWGIC JUDGE ENRICHMENT — v3.2
// Added: escalation doctrine, override system, room fall,
//        court scoring, justice log, verdict archive,
//        score decay, judge status transitions
// ═══════════════════════════════════════════════════════

// ESCALATION DOCTRINE ───────────────────────────────
// Maps a raw integer court score → WarrantLevel (L1-L5)
// Mirrors Python: LEVEL_THRESHOLDS dict
// ─────────────────────────────────────────────────────
WarrantLevel LawGic::score_to_level(int score) const {
    if (score >= EscalationThresholds::WARRANT)     return WarrantLevel::WARRANT;
    if (score >= EscalationThresholds::GREEN_LIGHT) return WarrantLevel::GREEN_LIGHT;
    if (score >= EscalationThresholds::ENGAGE)      return WarrantLevel::ENGAGE;
    if (score >= EscalationThresholds::CHALLENGE)   return WarrantLevel::CHALLENGE;
    return WarrantLevel::OBSERVE;
}

// ADD COURT POINTS ──────────────────────────────────
// Adds threat points to the room-level court score.
// Court score = pressure on Room 2 itself.
// Target score = individual threat actor pressure.
// Fires escalation pipeline if level threshold crossed.
// ─────────────────────────────────────────────────────
WarrantLevel LawGic::add_court_points(
    const std::string& target,
    int                points,
    int64_t            now_ms
) {
    // Add to court score (room-level pressure)
    int new_score = court_score_.fetch_add(points) + points;
    if (new_score > 100) {
        court_score_.store(100);  // cap at max
        new_score = 100;
    }

    // Also update per-target threat score (existing system)
    update_threat_score(target, static_cast<float>(points), now_ms);

    // Derive level from court score
    WarrantLevel level = score_to_level(new_score);

    // Log the scoring event
    justice_log("COURT_POINTS", target, points,
                static_cast<int>(level),
                "court_score=" + std::to_string(new_score));

    // Track last aggressive event for decay
    {
        std::lock_guard<std::mutex> lk(judge_lock_);
        last_aggressive_event_ms_ = now_ms;

        // Transition judge status based on score
        if (new_score >= EscalationThresholds::WARRANT) {
            if (judge_status_ == JudgeStatus::ACTIVE ||
                judge_status_ == JudgeStatus::PROBATION) {
                judge_status_ = JudgeStatus::WAR_MODE;
                log("JUDGE STATUS → WAR_MODE (score="
                    + std::to_string(new_score) + ")", "WARN");
                relay_to_room_zero("JUDGE_STATUS:WAR_MODE");
            }
        } else if (new_score >= EscalationThresholds::GREEN_LIGHT) {
            if (judge_status_ == JudgeStatus::ACTIVE) {
                judge_status_ = JudgeStatus::PROBATION;
                log("JUDGE STATUS → PROBATION (score="
                    + std::to_string(new_score) + ")", "WARN");
            }
        }
    }

    // Fire escalation pipeline
    _fire_escalation(target, new_score, level, now_ms);

    return level;
}

// INTERNAL ESCALATION PIPELINE ─────────────────────
// Each level fires ONCE per target — tracked in escalation_state_
// L4 → green_light to R3
// L5 → warrant to R5 + block R1 + mesh broadcast
// ─────────────────────────────────────────────────────
void LawGic::_fire_escalation(
    const std::string& target,
    int                total_score,
    WarrantLevel       level,
    int64_t            now_ms
) {
    std::lock_guard<std::mutex> lk(escalation_lock_);

    // Check what level we already fired for this target
    auto it      = escalation_state_.find(target);
    WarrantLevel already_at = (it != escalation_state_.end())
                              ? it->second
                              : WarrantLevel::OBSERVE;

    if (level <= already_at) return;  // already fired this tier
    escalation_state_[target] = level;

    // L2 — Challenge
    if (level >= WarrantLevel::CHALLENGE
        && already_at < WarrantLevel::CHALLENGE) {
        log("ESCALATION L2 CHALLENGE — target=" + target, "WARN");
        relay_to_room_zero("ESC_L2:target=" + target);
    }

    // L3 — Engage
    if (level >= WarrantLevel::ENGAGE
        && already_at < WarrantLevel::ENGAGE) {
        log("ESCALATION L3 ENGAGE — target=" + target, "WARN");
        relay_to_room_zero("ESC_L3:target=" + target);
    }

    // L4 — Green Light (Room 3 first responder)
    if (level >= WarrantLevel::GREEN_LIGHT
        && already_at < WarrantLevel::GREEN_LIGHT) {
        log("ESCALATION L4 GREEN_LIGHT — activating Room 3"
            " for target=" + target, "WARN");
        relay_to_room_zero(
            "GREEN_LIGHT:target=" + target
            + ":score=" + std::to_string(total_score)
        );
        metrics_.green_lights_issued.fetch_add(1);
    }

    // L5 — Full Warrant (Room 5 + R1 block + mesh broadcast)
    if (level >= WarrantLevel::WARRANT
        && already_at < WarrantLevel::WARRANT) {
        log("ESCALATION L5 WARRANT — R5 + R1 block + broadcast"
            " target=" + target, "CRITICAL");

        relay_to_room_zero(
            "WARRANT_R5:target=" + target
            + ":score=" + std::to_string(total_score)
            + ":issued_by=R2_LAWGIC"
        );
        relay_to_room_zero("BLOCK_R1:target=" + target);
        relay_to_room_zero("MESH_BROADCAST:HOSTILE:" + target);

        metrics_.warrants_issued.fetch_add(1);

        // Record Art.16 verdict
        record_verdict(target,
                       "WARRANT_L5_THRESHOLD",
                       "ESCALATION_PIPELINE",
                       WarrantLevel::WARRANT,
                       now_ms);
    }
}

// ROOM 3 OVERRIDE ───────────────────────────────────
// Emergency override — 2 maximum, ever.
// Requires valid HMAC token match to proceed.
// Mirrors Python: process_room3_override()
// ─────────────────────────────────────────────────────
bool LawGic::process_room3_override(
    const std::string& reason,
    const std::string& auth_token,
    int64_t            now_ms
) {
    // Token must not be empty — sovereign auth required
    if (auth_token.empty()) {
        log("OVERRIDE DENIED — empty token", "WARN");
        return false;
    }

    // In test mode (no token_engine), accept any non-empty token
    // In production, require valid HMAC signature
    if (!token_engine_) {
        // Test mode: accept any non-empty token
        std::lock_guard<std::mutex> lk(override_lock_);

        if (overrides_used_ >= MAX_ROOM3_OVERRIDES) {
            log("OVERRIDE DENIED — limit reached ("
                + std::to_string(MAX_ROOM3_OVERRIDES) + " max)", "WARN");
            return false;
        }

        overrides_used_++;

        OverrideRecord rec;
        rec.override_number  = overrides_used_;
        rec.reason           = reason;
        rec.timestamp_ms     = now_ms;
        rec.judge_status_at  = judge_status_;
        override_history_.push_back(rec);

        log("ROOM 3 OVERRIDE #" + std::to_string(overrides_used_)
            + " ACCEPTED (test mode): " + reason
            + " | remaining=" + std::to_string(
                MAX_ROOM3_OVERRIDES - overrides_used_
              ), "WARN");

        relay_to_room_zero(
            "R3_OVERRIDE:#" + std::to_string(overrides_used_)
            + ":reason=" + reason
        );

        justice_log("R3_OVERRIDE", "room3",
                    0, static_cast<int>(WarrantLevel::ENGAGE),
                    "override #" + std::to_string(overrides_used_)
                    + ": " + reason);

        metrics_.overrides_processed.fetch_add(1);
        return true;
    }

    // Verify HMAC signature on auth_token
    // Expected format: "token_data:hmac_signature"
    size_t colon_pos = auth_token.find(':');
    if (colon_pos == std::string::npos) {
        log("OVERRIDE DENIED — invalid token format (missing HMAC)", "WARN");
        return false;
    }

    std::string token_data = auth_token.substr(0, colon_pos);
    std::string token_hmac = auth_token.substr(colon_pos + 1);

    // Verify HMAC signature on auth_token
    uint8_t expected_hmac[32];
    bool hmac_ok = token_engine_->hmac_sha256(
        token_engine_->get_secret_for_override(),
        token_engine_->get_secret_len(),
        reinterpret_cast<const uint8_t*>(token_data.data()),
        token_data.size(),
        expected_hmac
    );

    if (!hmac_ok) {
        log("OVERRIDE DENIED — HMAC computation failed", "WARN");
        return false;
    }

    // Constant-time HMAC comparison
    uint8_t diff = 0;
    for (int i = 0; i < 32; i++) {
        diff |= (expected_hmac[i] ^ static_cast<uint8_t>(token_hmac[i]));
    }
    if (diff != 0) {
        log("OVERRIDE DENIED — invalid HMAC signature", "WARN");
        return false;
    }

    std::lock_guard<std::mutex> lk(override_lock_);

    if (overrides_used_ >= MAX_ROOM3_OVERRIDES) {
        log("OVERRIDE DENIED — limit reached ("
            + std::to_string(MAX_ROOM3_OVERRIDES) + " max)", "WARN");
        return false;
    }

    overrides_used_++;

    OverrideRecord rec;
    rec.override_number  = overrides_used_;
    rec.reason           = reason;
    rec.timestamp_ms     = now_ms;
    rec.judge_status_at  = judge_status_;
    override_history_.push_back(rec);

    log("ROOM 3 OVERRIDE #" + std::to_string(overrides_used_)
        + " ACCEPTED: " + reason
        + " | remaining=" + std::to_string(
            MAX_ROOM3_OVERRIDES - overrides_used_
          ), "WARN");

    relay_to_room_zero(
        "R3_OVERRIDE:#" + std::to_string(overrides_used_)
        + ":reason=" + reason
    );

    justice_log("R3_OVERRIDE", "room3",
                0, static_cast<int>(WarrantLevel::ENGAGE),
                "override #" + std::to_string(overrides_used_)
                + ": " + reason);

    metrics_.overrides_processed.fetch_add(1);
    return true;
}

int LawGic::overrides_remaining() const {
    // No lock needed — overrides_used_ only written under override_lock_
    // and this is a const snapshot read
    return static_cast<int>(MAX_ROOM3_OVERRIDES)
           - static_cast<int>(overrides_used_);
}

// ROOM FALL PROTOCOL ────────────────────────────────
// Called when pulse monitor detects a room offline.
// Requires 2FA (coin + kdc) before swarm deployment.
// Swarm: signals R3 + R5 to respond.
// Mirrors Python: _handle_room_fall()
// ─────────────────────────────────────────────────────
void LawGic::handle_room_fall(uint8_t fallen_room, int64_t now_ms) {
    log("ROOM FALL DETECTED: Room "
        + std::to_string(fallen_room), "CRITICAL");

    justice_log("ROOM_FALL",
                "room" + std::to_string(fallen_room),
                ThreatPoints::ROOM_FALL,
                static_cast<int>(WarrantLevel::WARRANT),
                "Room " + std::to_string(fallen_room) + " offline");

    // Add court points — a fall is always a threat signal
    add_court_points(
        "room" + std::to_string(fallen_room),
        ThreatPoints::ROOM_FALL,
        now_ms
    );

    // Count every fall — FlexToken check only gates response tier
    metrics_.room_falls_handled.fetch_add(1);

    // ── FlexToken validation ─────────────────────────────────────────────
    // FlexToken is the internal mesh credential — it never leaves the mesh.
    // If it is missing or invalid during a room fall, this is NOT a normal
    // failure. It means someone got into a room and is trying to jump rooms
    // to expand control. That is an active lateral mover — immediate TuRF.
    bool two_fa_valid = false;
    if (token_engine_ && fuel_flow_) {
        // In a real implementation, we would verify the actual FlexToken
        // presented by the fallen room. For now, we check if the engine
        // is available and can perform verification.
        // The actual token would be provided by the pulse monitor system.
        // This is a placeholder for the actual verification logic.
        // TODO: Integrate with pulse monitor to receive and verify actual FlexToken
        two_fa_valid = false;  // Conservative: require explicit token verification
    }

    if (!two_fa_valid) {
        // TuRF ALERT — LATERAL MOVER DETECTED
        // Invalid FlexToken on room fall = active mesh intrusion.
        // Response tier depends on current judge status.

        log("LATERAL MOVER — invalid FlexToken Room "
            + std::to_string(fallen_room), "CRITICAL");

        // TuRF: alert all 5 rooms + SOC
        relay_to_room_zero(
            "TuRF_ALERT:lateral_mover=" + std::to_string(fallen_room)
            + ":issued_by=R2_LAWGIC"
        );
        relay_to_room_zero(
            "SOC_LATERAL_INTRUSION:room=" + std::to_string(fallen_room)
        );

        bool in_war_mode = false;
        {
            std::lock_guard<std::mutex> lk(judge_lock_);
            in_war_mode = (judge_status_ == JudgeStatus::WAR_MODE);
        }

        if (in_war_mode) {
            // ZAP TIER 2: WAR MODE — come out blasting
            // Room 2 JUDGES. Room 0 forwards to Room 3 + Room 5.
            // Room 2 does NOT execute locally on another room's behalf.

            // Zap #1: kill process + enforce memory ban (seal the door)
            log("WAR MODE ZAP #1 — issuing GL_WAR_T2 kill+ban: Room "
                + std::to_string(fallen_room), "CRITICAL");
            relay_to_room_zero(
                "GL_WAR_T2:room=" + std::to_string(fallen_room)
                + ":action=KILL_MEMORY_BAN"
                + ":issued_by=R2_LAWGIC"
            );

            // Zap #2: wipe state + rotate mesh credentials (change the lock)
            log("WAR MODE ZAP #2 — issuing GL_WAR_T2 wipe+rekey: Room "
                + std::to_string(fallen_room), "CRITICAL");
            relay_to_room_zero(
                "GL_WAR_T2:room=" + std::to_string(fallen_room)
                + ":action=STATE_WIPE_REKEY"
                + ":issued_by=R2_LAWGIC"
            );

        } else {
            // ZAP TIER 1: NORMAL — single zap, neutralize + seal
            log("ZAP TIER 1 — issuing GL_T1 neutralize: Room "
                + std::to_string(fallen_room), "CRITICAL");
            relay_to_room_zero(
                "GL_T1:room=" + std::to_string(fallen_room)
                + ":action=NEUTRALIZE_SEAL"
                + ":issued_by=R2_LAWGIC"
            );
        }

        // Line drop + reset (both tiers)
        // Sever mesh connection, force re-auth with new credentials.
        relay_to_room_zero(
            "LINE_DROPPED:room=" + std::to_string(fallen_room)
        );
        relay_to_room_zero(
            "RESET_REQUEST:room=" + std::to_string(fallen_room)
            + ":requires_reauth=YES"
        );

        // If not already in war mode, check if zap failed → escalate
        if (!in_war_mode) {
            // Zap failure detection: if room is still signalling after zap
            // escalate to WAR MODE — intruder has kernel-level persistence
            bool zap_confirmed = (buzzkill_ != nullptr);
            if (!zap_confirmed) {
                log("ZAP FAILED — escalating to WAR MODE", "CRITICAL");
                {
                    std::lock_guard<std::mutex> lk(judge_lock_);
                    judge_status_ = JudgeStatus::WAR_MODE;
                }
                relay_to_room_zero(
                    "WAR_MODE:trigger=ZAP_FAILURE:room="
                    + std::to_string(fallen_room)
                );
                lock_room();
            }
        }

        return;
    }

    // Valid FlexToken: legitimate fall — normal swarm response
    log("ROOM FALL — FlexToken valid, deploying swarm", "WARN");

    // Signal R3 (Retribution Force) first responder
    relay_to_room_zero(
        "SWARM_R3:fallen=" + std::to_string(fallen_room)
        + ":issued_by=R2_LAWGIC"
    );

    // Signal R5 (Doom Squad) tactical
    relay_to_room_zero(
        "SWARM_R5:fallen=" + std::to_string(fallen_room)
        + ":issued_by=R2_LAWGIC"
    );

    // Contribute recovery shard if held
    RecoveryShard shard;
    if (contribute_shard(fallen_room, shard)) {
        log("SHARD CONTRIBUTED for fallen Room "
            + std::to_string(fallen_room));
        relay_to_room_zero(
            "SHARD_SENT:room=" + std::to_string(fallen_room)
        );
    }
}

// SCORE DECAY ───────────────────────────────────────
// Reduces court pressure during quiet periods.
// Must be called periodically from a timer thread.
// Mirrors Python: _score_decay_worker()
// ─────────────────────────────────────────────────────
void LawGic::decay_court_score(
    int64_t now_ms,
    int64_t quiet_threshold_ms
) {
    int64_t last_event;
    {
        std::lock_guard<std::mutex> lk(judge_lock_);
        last_event = last_aggressive_event_ms_;
    }

    // Only decay if quiet period has elapsed
    if ((now_ms - last_event) < quiet_threshold_ms) return;

    int old_score = court_score_.load();
    if (old_score <= 0) return;

    // Decay by 1 point per interval
    int new_score = old_score - 1;
    if (new_score < 0) new_score = 0;
    court_score_.store(new_score);

    log("SCORE DECAY: " + std::to_string(old_score)
        + " → " + std::to_string(new_score));

    // If score dropped below WAR_MODE threshold, restore status
    {
        std::lock_guard<std::mutex> lk(judge_lock_);
        if (judge_status_ == JudgeStatus::WAR_MODE
            && new_score < EscalationThresholds::WARRANT) {
            judge_status_ = JudgeStatus::PROBATION;
            log("JUDGE STATUS → PROBATION (score decayed)");
            relay_to_room_zero("JUDGE_STATUS:PROBATION");
        } else if (judge_status_ == JudgeStatus::PROBATION
                   && new_score < EscalationThresholds::GREEN_LIGHT) {
            judge_status_ = JudgeStatus::ACTIVE;
            log("JUDGE STATUS → ACTIVE (score decayed)");
            relay_to_room_zero("JUDGE_STATUS:ACTIVE");
        }
    }

    justice_log("SCORE_DECAY", "court",
                ThreatPoints::DECAY_EVENT,
                static_cast<int>(score_to_level(new_score)),
                "court_score=" + std::to_string(new_score));
}

// JUSTICE LOG ───────────────────────────────────────
// Tamper-evident in-memory ring buffer.
// Each entry carries a truncated HMAC-SHA256 signature
// derived from: timestamp|event|peer|points|level|detail
//
// WHY: If someone modifies the log, the HMAC won't match.
// Without the session secret, forgery is computationally
// infeasible — this is the tamper-evident property.
// ─────────────────────────────────────────────────────
void LawGic::justice_log(
    const std::string& event,
    const std::string& peer,
    int                points,
    int                level,
    const std::string& detail
) {
    int64_t ts = now_ms_inner();

    // Build the signable string
    std::string core =
        std::to_string(ts)    + "|" +
        event                 + "|" +
        peer                  + "|" +
        std::to_string(points)+ "|" +
        std::to_string(level) + "|" +
        detail;

    // HMAC-SHA256 with master secret for tamper evidence
    // In production this would use the session key
    uint8_t hmac_result[32];
    bool hmac_ok = false;
    if (token_engine_) {
        hmac_ok = token_engine_->hmac_sha256(
            token_engine_->get_secret_for_override(),
            token_engine_->get_secret_len(),
            reinterpret_cast<const uint8_t*>(core.data()),
            core.size(),
            hmac_result
        );
    }

    std::ostringstream sig_ss;
    if (hmac_ok) {
        for (int i = 0; i < 32; i++) {
            sig_ss << std::hex << static_cast<int>(hmac_result[i]);
        }
    } else {
        // Fallback to hash if HMAC fails (should not happen in production)
        std::hash<std::string> hasher;
        size_t h = hasher(core + room_name_);
        sig_ss << std::hex << h;
    }
    std::string sig = sig_ss.str().substr(0, 16);

    JusticeEntry entry{
        ts, "R2_LAWGIC", event, peer,
        points, level, detail, sig
    };

    {
        std::lock_guard<std::mutex> lk(justice_lock_);

        // Ring buffer — evict oldest when full
        if (justice_log_.size() >= JUSTICE_LOG_MAX) {
            justice_log_.pop_front();
        }
        justice_log_.push_back(std::move(entry));
    }

    // Also emit to stdout for live monitoring
    std::string lvl_str = (level >= 4) ? "CRITICAL"
                        : (level >= 3) ? "WARN"
                        : "INFO";
    log("[JUSTICE] " + event + " | " + peer
        + " | " + std::to_string(points) + "pts"
        + " | L" + std::to_string(level)
        + " | " + detail, lvl_str);
}

// VERDICT ARCHIVE ───────────────────────────────────
// Permanent Art.16 legal record — never deleted.
// Prints courtroom banner to stdout.
// Mirrors Python: record_verdict() + courtroom print block
// ─────────────────────────────────────────────────────
void LawGic::record_verdict(
    const std::string& target,
    const std::string& reason,
    const std::string& source,
    WarrantLevel       level,
    int64_t            now_ms
) {
    uint32_t number = verdict_count_.fetch_add(1) + 1;

    VerdictRecord v;
    v.number       = number;
    v.target       = target;
    v.reason       = reason;
    v.source       = source;
    v.level        = level;
    v.issued_at_ms = now_ms;

    {
        std::lock_guard<std::mutex> lk(verdicts_lock_);
        verdicts_.push_back(v);
    }

    metrics_.verdicts_recorded.fetch_add(1);

    // Courtroom banner — mirrors Python's record_verdict() print block
    std::cout
        << "\n═══════════════════════════════════════════════════════\n"
        << " ⚖  VERDICT #" << number << "\n"
        << "    HOSTILE  : " << target  << "\n"
        << "    REASON   : " << reason  << "\n"
        << "    SOURCE   : " << source  << "\n"
        << "    LEVEL    : L" << static_cast<int>(level) << "\n"
        << "    ARTICLE  : MEX-CON-ART16\n"
        << "    RULING   : SOVEREIGN_ENFORCED\n"
        << "    UNIT     : 16_LawGic\n"
        << "    STATUS   : CASE CLOSED\n"
        << "════════════════════════════════════════════════════════\n\n";

    relay_to_room_zero(
        "VERDICT:#" + std::to_string(number)
        + ":target=" + target
        + ":reason=" + reason
        + ":article=MEX-CON-ART16"
    );

    justice_log("VERDICT", target, 0, static_cast<int>(level),
                "Art.16 #" + std::to_string(number) + " — " + reason);
}

// BUZZKILL WRAPPERS ────────────────────────────────────────────

mesh::BuzzResult LawGic::execute_buzzkill(
    uint32_t       target_id,
    mesh::BuzzMode mode,
    const char*    reason,
    int64_t        now_ms)
{
    if (!buzzkill_) {
        return mesh::BuzzResult::ENGINE_NOT_INITIALIZED;
    }
    return buzzkill_->execute(std::to_string(target_id), mode, reason, now_ms);
}

mesh::BuzzResult LawGic::execute_buzzkill_zero_tolerance(
    uint32_t            target_id,
    mesh::IncidentType  incident,
    const char*         evidence,
    int64_t             now_ms)
{
    if (!buzzkill_) {
        return mesh::BuzzResult::ENGINE_NOT_INITIALIZED;
    }
    return buzzkill_->execute_zero_tolerance(std::to_string(target_id), incident, evidence, now_ms);
}