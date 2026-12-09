#include "green_light_trigger.hpp"
#include <sstream>
#include <iostream>
#include <chrono>

namespace mesh {

// ── Validity checks ───────────────────────────────────

bool GreenLight::valid() const {
    int64_t now = std::chrono::duration_cast<std::chrono::milliseconds>(
        std::chrono::system_clock::now().time_since_epoch()
    ).count();
    return !gl_id.empty()
        && !target_id.empty()
        && !judge_signature.empty()
        && !warrant_id.empty()
        && issued_by == 2          // MUST come from Judge
        && now < expires_at_ms;
}

bool Warrant::valid() const {
    int64_t now = std::chrono::duration_cast<std::chrono::milliseconds>(
        std::chrono::system_clock::now().time_since_epoch()
    ).count();
    return !warrant_id.empty()
        && !target_id.empty()
        && !judge_signature.empty()
        && issued_by == 2          // MUST come from Judge
        && !executed
        && now < expires_at_ms;
}

// ── Constructor ───────────────────────────────────────

GreenLightTrigger::GreenLightTrigger(
    uint8_t          room_id,
    UnixRelay&       relay,
    BuzzkillCallback on_buzzkill,
    WarrantCallback  on_warrant
)
    : room_id_(room_id)
    , relay_(relay)
    , on_buzzkill_(on_buzzkill)
    , on_warrant_(on_warrant)
    , gl_counter_(0)
    , warrant_counter_(0)
{
    log("GreenLight Trigger online");
}

// ── Issue warrant (Room 2) ────────────────────────────

std::string GreenLightTrigger::issue_warrant(
    const std::string& session_id,
    const std::string& target_id,
    const std::string& target_room,
    const std::string& crime,
    const std::string& evidence_hash,
    const std::string& judge_signature
) {
    if (room_id_ != 2) {
        // wrong room — return empty string = failure
        log("Only Judge (Room 2) can issue warrants", "ERROR");
        return "";
    }

    Warrant w;
    w.warrant_id      = "WRT_" + std::to_string(++warrant_counter_)
                        + "_" + std::to_string(now_ms());
    w.session_id      = session_id;
    w.target_id       = target_id;
    w.target_room     = target_room;
    w.crime           = crime;
    w.evidence_hash   = evidence_hash;
    w.judge_signature = judge_signature;
    w.issued_by       = 2;
    w.copy_to         = 0;            // Room 0 always gets copy
    w.issued_at_ms    = now_ms();
    w.expires_at_ms   = now_ms() + 86400000; // 24 hours
    w.executed        = false;

    // Store it
    {
        std::lock_guard<std::mutex> lock(warrants_lock_);
        warrants_[w.warrant_id] = w;
    }

    log("📜 WARRANT ISSUED: " + w.warrant_id
        + " → " + target_id);

    // Broadcast on warrant bus
    std::ostringstream payload;
    payload << w.warrant_id << "|"
            << session_id << "|"
            << target_id << "|"
            << target_room << "|"
            << crime << "|"
            << evidence_hash << "|"
            << judge_signature << "|"
            << w.issued_at_ms << "|"
            << w.expires_at_ms;

    relay_.warrant(payload.str());

    // Send copy to Room 0 directly
    relay_.send_to(0, RelayMsgType::WARRANT, payload.str());

    return w.warrant_id;
}

// ── Issue green light (Room 2) ────────────────────────

bool GreenLightTrigger::issue_green_light(
    const std::string& session_id,
    const std::string& target_id,
    const std::string& action,
    const std::string& warrant_id,
    const std::string& judge_signature
) {
    if (room_id_ != 2) {
        // wrong room — return empty string = failure
        log("Only Judge (Room 2) can issue green lights", "ERROR");
        return false;
    }

    // Warrant must exist
    if (!has_warrant(warrant_id)) {
        log("GL denied — no warrant: " + warrant_id, "ERROR");
        return false;
    }

    GreenLight gl;
    gl.gl_id           = "GL_" + std::to_string(++gl_counter_)
                         + "_" + std::to_string(now_ms());
    gl.session_id      = session_id;
    gl.target_id       = target_id;
    gl.action          = action;
    gl.judge_signature = judge_signature;
    gl.warrant_id      = warrant_id;
    gl.issued_by       = 2;
    gl.issued_at_ms    = now_ms();
    gl.expires_at_ms   = now_ms() + 300000; // 5 min window

    log("✅ GREEN LIGHT ISSUED: " + gl.gl_id
        + " action:" + action
        + " target:" + target_id);

    // Broadcast on green light bus
    std::ostringstream payload;
    payload << gl.gl_id << "|"
            << session_id << "|"
            << target_id << "|"
            << action << "|"
            << judge_signature << "|"
            << warrant_id << "|"
            << "2|"
            << gl.issued_at_ms << "|"
            << gl.expires_at_ms;

    relay_.green_light(payload.str());

    return true;
}

// ── Receive GL from relay ─────────────────────────────

void GreenLightTrigger::on_green_light(const RelayMsg& msg) {
    GreenLight gl = parse_gl(msg.get_payload());

    // Normal mode — strict validation
    if (!validate_green_light(gl)) {
        log("GL REJECTED — invalid: " + gl.gl_id, "REJECT");
        return;
    }

    // Get associated warrant
    Warrant w = get_warrant(gl.warrant_id);

    if (!validate_warrant(w)) {
        log("GL REJECTED — warrant invalid: "
            + gl.warrant_id, "REJECT");
        return;
    }

    log("✅ GL VALIDATED — firing Buzzkill: " + gl.action);

    // Mark warrant as executed
    {
        std::lock_guard<std::mutex> lock(warrants_lock_);
        warrants_[gl.warrant_id].executed = true;
    }

    // Fire Buzzkill
    if (on_buzzkill_) {
        on_buzzkill_(gl, w);
    }
}

// ── Receive warrant from relay ────────────────────────

void GreenLightTrigger::on_warrant(const RelayMsg& msg) {
    Warrant w = parse_warrant(msg.get_payload());

    if (!validate_warrant(w)) {
        log("WARRANT REJECTED — invalid: " + w.warrant_id, "REJECT");
        return;
    }

    // Store it
    {
        std::lock_guard<std::mutex> lock(warrants_lock_);
        warrants_[w.warrant_id] = w;
    }

    log("📜 WARRANT RECEIVED + STORED: " + w.warrant_id);

    // Fire warrant callback
    if (on_warrant_) {
        on_warrant_(w);
    }
}

// ── Validation ────────────────────────────────────────

bool GreenLightTrigger::validate_green_light(
    const GreenLight& gl
) const {
    if (!gl.valid()) {
        return false;
    }

    // GL must reference an open warrant
    if (!has_warrant(gl.warrant_id)) {
        return false;
    }

    return true;
}

bool GreenLightTrigger::validate_warrant(
    const Warrant& w
) const {
    return w.valid();
}

// ── Warrant lookups ───────────────────────────────────

bool GreenLightTrigger::has_warrant(
    const std::string& warrant_id
) const {
    std::lock_guard<std::mutex> lock(warrants_lock_);
    return warrants_.find(warrant_id) != warrants_.end();
}

Warrant GreenLightTrigger::get_warrant(
    const std::string& warrant_id
) const {
    std::lock_guard<std::mutex> lock(warrants_lock_);
    auto it = warrants_.find(warrant_id);
    if (it != warrants_.end()) return it->second;
    return Warrant{};
}

// ── Parse helpers ─────────────────────────────────────

GreenLight GreenLightTrigger::parse_gl(
    const std::string& payload
) const {
    GreenLight gl;
    std::istringstream iss(payload);

    std::getline(iss, gl.gl_id, '|');
    std::getline(iss, gl.session_id, '|');
    std::getline(iss, gl.target_id, '|');
    std::getline(iss, gl.action, '|');
    std::getline(iss, gl.judge_signature, '|');
    std::getline(iss, gl.warrant_id, '|');

    std::string issued_by_str;
    std::getline(iss, issued_by_str, '|');
    gl.issued_by = static_cast<uint8_t>(std::stoi(issued_by_str));

    std::string issued_str, expires_str;
    std::getline(iss, issued_str, '|');
    std::getline(iss, expires_str, '|');
    gl.issued_at_ms  = std::stoll(issued_str);
    gl.expires_at_ms = std::stoll(expires_str);

    return gl;
}

Warrant GreenLightTrigger::parse_warrant(
    const std::string& payload
) const {
    Warrant w;
    std::istringstream iss(payload);

    std::getline(iss, w.warrant_id, '|');
    std::getline(iss, w.session_id, '|');
    std::getline(iss, w.target_id, '|');
    std::getline(iss, w.target_room, '|');
    std::getline(iss, w.crime, '|');
    std::getline(iss, w.evidence_hash, '|');
    std::getline(iss, w.judge_signature, '|');

    std::string issued_str, expires_str;
    std::getline(iss, issued_str, '|');
    std::getline(iss, expires_str, '|');
    w.issued_at_ms  = std::stoll(issued_str);
    w.expires_at_ms = std::stoll(expires_str);
    w.issued_by     = 2;
    w.copy_to       = 0;
    w.executed      = false;

    return w;
}

// ── Helpers ───────────────────────────────────────────

int64_t GreenLightTrigger::now_ms() const {
    return std::chrono::duration_cast<std::chrono::milliseconds>(
        std::chrono::system_clock::now().time_since_epoch()
    ).count();
}

void GreenLightTrigger::log(
    const std::string& msg,
    const std::string& level
) {
    std::cout << "[GL_TRIGGER][R" << (int)room_id_
              << "] [" << level << "] " << msg << "\n";
}

} // namespace mesh