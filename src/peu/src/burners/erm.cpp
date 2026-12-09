
#include "erm.hpp"
#include <cstdio>
#include <cstring>
#include <sys/socket.h>
#include <sys/un.h>
#include <unistd.h>

// ═══════════════════════════════════════════════════════
// SOVEREIGN PEU — ERM IMPLEMENTATION
// Ecosystem Reactive Mesh — Predator Mode
// AiZQuaD — Undisputed_True 2025
// ═══════════════════════════════════════════════════════

namespace mesh {

// ── INCIDENT TYPE STRINGS ────────────────────────────
static const char* INCIDENT_NAMES[] = {
    "UNKNOWN",
    "RATE_EXCEEDED",
    "TOKEN_INVALID",
    "TOKEN_REPLAY",
    "PATTERN_SUSPECT",
    "ROOM_FALL",
    "ACCOUNT_TAKEOVER",
    "BRUTE_FORCE",
    "MESH_PROBE",
    "WARRANT_MATCH"
};

// ── VERDICT STRINGS ──────────────────────────────────
[[maybe_unused]] static const char* VERDICT_NAMES[] = {
    "NONE", "WATCH", "STRIKE", "ZAP"
};

// ── ROOM NAMES ───────────────────────────────────────
static const char* ROOM_NAMES[] = {
    "Sovereign Fuel",
    "CypheReignTrigger",
    "16_LawGic",
    "Retribution Force",
    "AiZone Contr",
    "SIT Doom Squad"
};

// ── CONSTRUCTOR ──────────────────────────────────────
ERM::ERM(uint8_t      room_id,
         TokenEngine* token_engine,
         FuelFlow*    fuel_flow,
         GateStats*   gate_stats)
    : room_id_(room_id)
    , state_(PredatorState::DORMANT)
    , version_(1)
    , init_ms_(0)
    , token_engine_(token_engine)
    , fuel_flow_(fuel_flow)
    , gate_stats_(gate_stats)
    , warrant_count_(0)
    , greenlight_count_(0)
    , incident_count_(0)
    , watchlist_count_(0)
    , incident_id_counter_(1000)
{
    // Zero all lists
    warrants_.fill(Warrant{});
    greenlights_.fill(GreenLight{});
    incidents_.fill(Incident{});
    watchlist_.fill(0);
}

// ── DESTRUCTOR ───────────────────────────────────────
ERM::~ERM() {
    wipe_all();
}

// ── INIT ─────────────────────────────────────────────
bool ERM::init(int64_t now_ms) {
    init_ms_ = now_ms;
    state_   = PredatorState::WATCHING;

    printf("\n[ERM] Room %d — %s — Predator online\n",
           room_id_,
           room_id_ < 6 ? ROOM_NAMES[room_id_] : "Unknown");

    if (is_apex()) {
        printf("[ERM] ⚡ APEX PREDATOR — Room Zero owns the mesh\n");
    }

    printf("[ERM] Version: %u\n", version_);
    return true;
}

// ── DETECT INCIDENT ──────────────────────────────────
uint32_t ERM::detect(IncidentType type,
                     uint32_t     target_id,
                     ThreatLevel  threat,
                     const char*  evidence,
                     int64_t      now_ms)
{
    if (incident_count_ >= MAX_INCIDENTS) {
        printf("[ERM] WARNING — incident buffer full Room %d\n", room_id_);
        return 0;
    }

    uint32_t id = next_incident_id();
    Incident& inc = incidents_[incident_count_++];

    inc.incident_id    = id;
    inc.reporting_room = room_id_;
    inc.target_id      = target_id;
    inc.incident_type  = type;
    inc.threat_level   = threat;
    inc.detected_ms    = now_ms;
    inc.reported       = false;

    // Zero tolerance check
    inc.zero_tolerance = (type == IncidentType::ROOM_FALL ||
                          type == IncidentType::ACCOUNT_TAKEOVER);

    strncpy(inc.evidence, evidence, sizeof(inc.evidence) - 1);

    printf("[ERM] Room %d — Incident #%u — %s — Target: %u\n",
           room_id_, id,
           INCIDENT_NAMES[static_cast<uint8_t>(type)],
           target_id);

    // State update
    state_ = PredatorState::HUNTING;

    // Check watchlist
    if (is_on_watchlist(target_id)) {
        printf("[ERM] ⚠ Target %u is on WATCHLIST — escalating\n",
               target_id);
    }

    // Check active warrant
    if (has_warrant(std::to_string(target_id), now_ms)) {
        printf("[ERM] ⚠ Target %u has ACTIVE WARRANT\n", target_id);
    }

    return id;
}

// ── REPORT TO JUDGE ──────────────────────────────────
bool ERM::report_to_judge(uint32_t incident_id, int64_t now_ms) {
    // Find incident
    Incident* inc = nullptr;
    for (uint8_t i = 0; i < incident_count_; i++) {
        if (incidents_[i].incident_id == incident_id) {
            inc = &incidents_[i];
            break;
        }
    }

    if (!inc) {
        printf("[ERM] Cannot find incident #%u\n", incident_id);
        return false;
    }

    if (inc->reported) {
        printf("[ERM] Incident #%u already reported\n", incident_id);
        return false;
    }

    // Send via Unix socket to Judge (Room 2)
    // In production — write to /var/run/sovereign/room_2.sock
    printf("[ERM] Room %d → Judge — Incident #%u — %s\n",
           room_id_,
           incident_id,
           INCIDENT_NAMES[static_cast<uint8_t>(inc->incident_type)]);
    printf("[ERM]   Target: %u | Threat: %d | Evidence: %s\n",
           inc->target_id,
           static_cast<uint8_t>(inc->threat_level),
           inc->evidence);

    inc->reported = true;
           
    // Gate stats update
    gate_stats_->record_hit(room_id_, now_ms);    

    return true;
}

// ── ZERO TOLERANCE CHECK ─────────────────────────────
// Self defense — no warrant needed
// Room fall + account takeover = immediate action
VerdictLevel ERM::zero_tolerance_check(IncidentType type,
                                        uint32_t     target_id,
                                        int64_t      now_ms)
{
    if (type == IncidentType::ROOM_FALL) {
        printf("[ERM] ⚡ ZERO TOLERANCE — ROOM FALL — Room %d\n",
               room_id_);
        printf("[ERM] Self defense — no warrant required\n");
        state_ = PredatorState::STRIKING;
        return VerdictLevel::ZAP;
    }

    if (type == IncidentType::ACCOUNT_TAKEOVER) {
        printf("[ERM] ⚡ ZERO TOLERANCE — ACCOUNT TAKEOVER — Target %u\n",
               target_id);
        printf("[ERM] Self defense — no warrant required\n");
        state_ = PredatorState::STRIKING;
        return VerdictLevel::ZAP;
    }

    // Everything else goes to Judge
    printf("[ERM] Incident requires Judge warrant — reporting\n");
    return VerdictLevel::NONE;
}

// ── RECEIVE WARRANT ──────────────────────────────────
bool ERM::receive_warrant(const Warrant& w, int64_t now_ms) {
    if (warrant_count_ >= MAX_WARRANTS) {
        printf("[ERM] WARNING — warrant buffer full Room %d\n", room_id_);
        return false;
    }

    // Scope check: empty target_room = broadcast to all rooms
    std::string my_room = "ROOM_" + std::to_string(room_id_);
    if (!w.target_room.empty() && w.target_room != my_room) {
        return false;
    }

    if (!w.valid()) {
        printf("[ERM] WARNING — invalid warrant rejected Room %d\n", room_id_);
        return false;
    }

    warrants_[warrant_count_++] = w;

    printf("[ERM] Room %d — Warrant %s received — Target: %s\n",
           room_id_,
           w.warrant_id.c_str(),
           w.target_id.c_str());
    printf("[ERM]   Issued by: Judge | Threat: %d | Crime: %s\n",
           static_cast<uint8_t>(w.threat_level),
           w.crime.c_str());

    state_ = PredatorState::HUNTING;
    return true;
}

// ── HAS WARRANT ──────────────────────────────────────
bool ERM::has_warrant(const std::string& target_id, int64_t now_ms) const {
    for (uint8_t i = 0; i < warrant_count_; i++) {
        const Warrant& w = warrants_[i];
        if (w.target_id == target_id && !w.executed) {
            if (w.expires_at_ms == 0 || w.expires_at_ms > now_ms) {
                return true;
            }
        }
    }
    return false;
}

// ── GET WARRANT ──────────────────────────────────────
const Warrant* ERM::get_warrant(const std::string& target_id) const {
    for (uint8_t i = 0; i < warrant_count_; i++) {
        if (warrants_[i].target_id == target_id &&
            !warrants_[i].executed) {
            return &warrants_[i];
        }
    }
    return nullptr;
}

// ── RECEIVE GREEN LIGHT ──────────────────────────────
bool ERM::receive_green_light(const GreenLight& gl, int64_t now_ms) {
    if (greenlight_count_ >= MAX_GREENLIGHTS) {
        printf("[ERM] WARNING — green light buffer full\n");
        return false;
    }

    // Only accept if scoped for this room
    if (gl.issued_by != room_id_ && !is_apex()) {
        return false;
    }

    greenlights_[greenlight_count_++] = gl;

    printf("[ERM] Room %d — Green Light %s received — Target: %s\n",
           room_id_, gl.gl_id.c_str(), gl.target_id.c_str());
    printf("[ERM]   Authorized by: Judge | Action: %s\n", gl.action.c_str());

    state_ = PredatorState::STRIKING;
    return true;
}

// ── HAS GREEN LIGHT ──────────────────────────────────
bool ERM::has_green_light(const std::string& target_id, int64_t now_ms) const {
    for (uint8_t i = 0; i < greenlight_count_; i++) {
        const GreenLight& gl = greenlights_[i];
        if (gl.target_id == target_id) {
            if (gl.expires_at_ms == 0 || gl.expires_at_ms > now_ms) {
                return true;
            }
        }
    }
    return false;
}

// ── MARK EXECUTED ────────────────────────────────────
void ERM::mark_executed(const std::string& target_id, int64_t now_ms) {
    for (uint8_t i = 0; i < greenlight_count_; i++) {
        if (greenlights_[i].target_id == target_id) {
            // GreenLight is immutable — log execution, remove from active list
            printf("[ERM] Green Light executed — Target: %s\n",
                   target_id.c_str());
            // Shift array to remove executed GL
            for (uint8_t j = i; j + 1 < greenlight_count_; j++) {
                greenlights_[j] = greenlights_[j + 1];
            }
            greenlight_count_--;
            return;
        }
    }
}

// ── WATCH LIST ───────────────────────────────────────
void ERM::add_to_watchlist(uint32_t target_id, int64_t now_ms) {
    if (watchlist_count_ >= MAX_WATCHLIST) {
        printf("[ERM] WARNING — watchlist full Room %d\n", room_id_);
        return;
    }

    // Check if already on list
    if (is_on_watchlist(target_id)) return;

    watchlist_[watchlist_count_++] = target_id;
    printf("[ERM] Room %d — Target %u added to watchlist\n",
           room_id_, target_id);
}

bool ERM::is_on_watchlist(uint32_t target_id) const {
    for (uint8_t i = 0; i < watchlist_count_; i++) {
        if (watchlist_[i] == target_id) return true;
    }
    return false;
}

// ── ROOM ZERO — COMMAND ROOM ─────────────────────────
bool ERM::command_room(uint8_t target_room,
                       uint8_t command,
                       int64_t now_ms)
{
    if (!is_apex()) {
        printf("[ERM] DENIED — only Room Zero can command rooms\n");
        return false;
    }

    printf("[ERM] ⚡ Room Zero → Room %d — Command: %d\n",
           target_room, command);

    // Send command via Unix socket
    // In production — write to /var/run/sovereign/room_X.sock
    return true;
}

// ── ROOM ZERO — TRIGGER AV ALARM ─────────────────────
bool ERM::trigger_av_alarm(uint8_t room_id, int64_t now_ms) {
    if (!is_apex()) {
        printf("[ERM] DENIED — only Room Zero can trigger alarms\n");
        return false;
    }

    printf("[ERM] ⚡ APEX — AV ALARM triggered — Room %d\n", room_id);
    return true;
}

// ── ROOM ZERO — PUSH UPDATE ──────────────────────────
bool ERM::push_update(uint8_t        target_rooms,
                      const uint8_t* payload,
                      size_t         payload_len,
                      int64_t        now_ms)
{
    if (!is_apex()) {
        printf("[ERM] DENIED — only Room Zero can push updates\n");
        return false;
    }

    PredatorUpdate update;
    update.version      = version_ + 1;
    update.from_room    = ROOM_ZERO;
    update.target_rooms = target_rooms;
    update.issued_ms    = now_ms;

    size_t copy_len = payload_len < 512 ? payload_len : 512;
    memcpy(update.payload, payload, copy_len);

    printf("[ERM] ⚡ APEX — Pushing evolution v%u to rooms: 0x%02X\n",
           update.version, target_rooms);

    return true;
}

// ── RECEIVE UPDATE FROM ROOM ZERO ────────────────────
bool ERM::receive_update(const PredatorUpdate& update,
                         int64_t now_ms)
{
    if (update.from_room != ROOM_ZERO) {
        printf("[ERM] DENIED — update not from Room Zero\n");
        return false;
    }

    // Check if this room is in the target bitmask
    if (!(update.target_rooms & (1 << room_id_))) {
        return false;
    }

    version_ = update.version;
    state_   = PredatorState::EVOLVED;

    printf("[ERM] Room %d — Evolution received — v%u\n",
           room_id_, version_);
    return true;
}

// ── RECEIVE WARRANT COPY (ROOM ZERO) ─────────────────
bool ERM::receive_warrant_copy(const Warrant& w, int64_t now_ms) {
    if (!is_apex()) {
        printf("[ERM] DENIED — warrant copies to Room Zero only\n");
        return false;
    }

    if (warrant_count_ >= MAX_WARRANTS) return false;

    warrants_[warrant_count_++] = w;

    printf("[ERM] ⚡ APEX — Warrant copy %s — Target: %s\n",
           w.warrant_id.c_str(), w.target_id.c_str());
    return true;
}

// ── RECEIVE GREEN LIGHT COPY (ROOM ZERO) ─────────────
bool ERM::receive_gl_copy(const GreenLight& gl, int64_t now_ms) {
    if (!is_apex()) {
        printf("[ERM] DENIED — green light copies to Room Zero only\n");
        return false;
    }

    if (greenlight_count_ >= MAX_GREENLIGHTS) return false;

    greenlights_[greenlight_count_++] = gl;

    printf("[ERM] ⚡ APEX — Green Light copy %s — Target: %s\n",
           gl.gl_id.c_str(), gl.target_id.c_str());
    return true;
}

// ── SHUTDOWN ─────────────────────────────────────────
void ERM::shutdown() {
    printf("[ERM] Room %d — Predator shutting down\n", room_id_);
    wipe_all();
    state_ = PredatorState::DORMANT;
}

// ── WIPE ALL ─────────────────────────────────────────
void ERM::wipe_all() {
    RAMWiper::secure_zero(warrants_.data(),
                          sizeof(Warrant) * MAX_WARRANTS);
    RAMWiper::secure_zero(greenlights_.data(),
                          sizeof(GreenLight) * MAX_GREENLIGHTS);
    RAMWiper::secure_zero(incidents_.data(),
                          sizeof(Incident) * MAX_INCIDENTS);
    RAMWiper::secure_zero(watchlist_.data(),
                          sizeof(uint32_t) * MAX_WATCHLIST);

    warrant_count_    = 0;
    greenlight_count_ = 0;
    incident_count_   = 0;
    watchlist_count_  = 0;
}

// ── NEXT INCIDENT ID ─────────────────────────────────
uint32_t ERM::next_incident_id() {
    return incident_id_counter_++;
}

// ── PRINT STATUS ─────────────────────────────────────
void ERM::print_status() const {
    const char* state_str[] = {
        "DORMANT ", "WATCHING", "HUNTING ",
        "STRIKING", "EVOLVED "
    };

    printf("\n╔═══════════════════════════════════════════════════╗\n");
    printf("║              ERM — PREDATOR STATUS                ║\n");
    printf("╠═══════════════════════════════════════════════════╣\n");
    printf("║ Room: %d — %-20s                    ║\n",
           room_id_,
           room_id_ < 6 ? ROOM_NAMES[room_id_] : "Unknown");

    if (is_apex()) {
    printf("║ ⚡ APEX PREDATOR — OWNS THE MESH                  ║\n");
    }

    printf("║ State: %-8s │ Version: %4u                    ║\n",
           state_str[static_cast<uint8_t>(state_)],
           version_);
    printf("╠═══════════════════════════════════════════════════╣\n");
    printf("║ Warrants:   %3d │ Green Lights: %3d              ║\n",
           warrant_count_, greenlight_count_);
    printf("║ Incidents:  %3d │ Watchlist:    %3d              ║\n",
           incident_count_, watchlist_count_);
    printf("╚═══════════════════════════════════════════════════╝\n\n");
}

} // namespace mesh
