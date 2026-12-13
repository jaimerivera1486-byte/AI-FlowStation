#include "room_core.h"

// ── Full headers HERE in .cpp only ───────────────────
// This is safe — .cpp is not re-included anywhere
// token.hpp and erm.hpp redefine FlexToken/Warrant but
// #pragma once stops them from conflicting with each other
// as long as they are NOT included via a shared header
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

static int64_t now_ms_inner() {
    return std::chrono::duration_cast<std::chrono::milliseconds>(
        std::chrono::system_clock::now().time_since_epoch()
    ).count();
}

// ── CONSTRUCTOR ──────────────────────────────────────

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
    , status_(mesh::RoomStatus::DARK)
    , running_(false)
    , war_mode_(false)
    , heartbeat_count_(0)
{
    log("CONSTRUCTING — " + room_name_);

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

    log("8CV SECTOR BUILT");
}

RoomCore::~RoomCore() { shutdown(); }

// ── IGNITION ─────────────────────────────────────────

bool RoomCore::ignite(int64_t now_ms) {
    log("═══ IGNITING " + room_name_ + " ═══");

    if (!erm_->init(now_ms)) {
        log("ERM INIT FAILED", "FATAL");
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

    if (is_room_zero_) {
        log("ROOM ZERO — APEX PREDATOR ACTIVE");
    } else {
        log("RELAY READY — reporting to Room 0");
    }
    log(room_name_ + " ALIVE");
    return true;
}

void RoomCore::shutdown() {
    if (!running_) return;
    if (buzzkill_) buzzkill_->shutdown();
    if (erm_)      erm_->shutdown();
    running_ = false;
    status_  = mesh::RoomStatus::DARK;
    log(room_name_ + " SHUTDOWN");
}

// ── TOKEN ─────────────────────────────────────────────

bool RoomCore::verify_incoming_token(
    const mesh::FlexToken& tok,
    int64_t now_ms
) {
    bool ok = token_engine_->verify_flex(tok, now_ms);
    if (!ok) {
        log("TOKEN REJECTED", "WARN");
        relay_to_room_zero("TOKEN_REJECT:room="
            + std::to_string(tok.source_room));
        erm_->detect(
            mesh::IncidentType::TOKEN_INVALID,
            tok.source_room,
            mesh::ThreatLevel::HIGH,
            "bad flex token",
            now_ms
        );
        return false;
    }
    return true;
}

void RoomCore::relay_to_room_zero(const std::string& event) {
    // Write to Room 0 UNIX abstract socket — relay layer
    log("RELAY → ROOM 0: " + event);
}

// ── TuRF DOOR ────────────────────────────────────────

bool RoomCore::open_door(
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

void RoomCore::set_port_state(uint16_t port, PortState st) {
    std::lock_guard<std::mutex> lock(core_lock_);
    if (port_states_.count(port)
        && port_states_[port] == PortState::INN) {
        log("PORT " + std::to_string(port)
            + " INN — IMMOVABLE", "WARN");
        return;
    }
    port_states_[port] = st;
}

// ── PREDATOR ─────────────────────────────────────────

void RoomCore::predator_hunt(int64_t now_ms) {
    log("PREDATOR HUNTING — " + room_name_);
    if (is_room_zero_) {
        log("FEDERAL PREDATOR — mesh-wide command");
    }
}

// ── ZAP ──────────────────────────────────────────────

mesh::BuzzResult RoomCore::zap_with_warrant(
    uint32_t       target_id,
    mesh::BuzzMode mode,
    const char*    reason,
    int64_t        now_ms
) {
    log("ZAP — target " + std::to_string(target_id));
    auto r = buzzkill_->execute(std::to_string(target_id), mode, reason, now_ms);
    relay_to_room_zero("ZAP:target="
        + std::to_string(target_id));
    return r;
}

mesh::BuzzResult RoomCore::zap_zero_tolerance(
    uint32_t           target_id,
    mesh::IncidentType incident,
    const char*        evidence,
    int64_t            now_ms
) {
    log("ZAP ZERO TOLERANCE — target "
        + std::to_string(target_id), "CRITICAL");
    auto r = buzzkill_->execute_zero_tolerance(
        std::to_string(target_id), incident, evidence, now_ms
    );
    relay_to_room_zero("ZAP_ZT:target="
        + std::to_string(target_id));
    return r;
}

// ── WARRANT ──────────────────────────────────────────

bool RoomCore::receive_warrant(
    const mesh::Warrant& w,
    int64_t now_ms
) {
    return erm_->receive_warrant(w, now_ms);
}

// ── IMMUNE SYSTEM ────────────────────────────────────

void RoomCore::av_detect(int64_t now_ms) {
    log("AV SCAN — " + room_name_);
}

void RoomCore::lock_room() {
    std::lock_guard<std::mutex> lock(core_lock_);
    for (auto& [port, state] : port_states_) {
        if (state != PortState::INN) {
            state = PortState::AVP_IN;
        }
    }
    status_ = mesh::RoomStatus::ALERT;
    log("ROOM LOCKED", "WARN");
    relay_to_room_zero("ROOM_LOCKED:room="
        + std::to_string(room_id_));
}

void RoomCore::drop_hostile(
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

// ── SELF-DESTRUCT ────────────────────────────────────

bool RoomCore::target_in_sovereign_space(int peer_fd) {
    struct ucred cred;
    socklen_t len = sizeof(cred);
    if (getsockopt(peer_fd, SOL_SOCKET,
                   SO_PEERCRED, &cred, &len) != 0) {
        return false;
    }
    return (cred.uid == static_cast<uid_t>(getuid()));
}

void RoomCore::avp_out_selfdestruct(uint16_t port) {
    std::lock_guard<std::mutex> lock(core_lock_);
    log("AVP OUT SELF-DESTRUCT port "
        + std::to_string(port), "CRITICAL");
    log("SESSION BURNED — device untouched");
    port_states_[port] = PortState::INN;
    relay_to_room_zero("AVP_DESTRUCT:port="
        + std::to_string(port));
}

// ── HEARTBEAT ────────────────────────────────────────

bool RoomCore::heartbeat_check() {
    heartbeat_count_++;
    bool alive = (status_ == mesh::RoomStatus::ALIVE);
    if (!alive) {
        relay_to_room_zero("HB_FAIL:room="
            + std::to_string(room_id_));
    }
    return alive;
}

void RoomCore::on_room_failed(uint8_t failed_room) {
    log("ROOM " + std::to_string(failed_room)
        + " FALLEN", "WARN");
    RecoveryShard shard;
    if (contribute_shard(failed_room, shard)) {
        log("SHARD SENT for room "
            + std::to_string(failed_room));
    }
    relay_to_room_zero("ROOM_FALL:room="
        + std::to_string(failed_room));
}

// ── RECOVERY SHARDS ──────────────────────────────────

void RoomCore::hold_shard(const RecoveryShard& s) {
    held_shards_.push_back(s);
    log("SHARD HELD for room "
        + std::to_string(s.owner_room));
}

bool RoomCore::contribute_shard(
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

// ── STATUS ───────────────────────────────────────────

mesh::RoomStatus RoomCore::status() const {
    return status_.load();
}

// ── LOGGER ───────────────────────────────────────────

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
