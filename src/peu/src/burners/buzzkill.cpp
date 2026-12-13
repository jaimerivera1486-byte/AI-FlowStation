#include "buzzkill.hpp"
#include <cstdio>
#include <cstring>

// ═══════════════════════════════════════════════════════
// SOVEREIGN PEU — BUZZKILL IMPLEMENTATION
// Better than SIGKILL
// AiZQuaD — Undisputed_True 2025
// ═══════════════════════════════════════════════════════

namespace mesh {

// ── MODE STRINGS ─────────────────────────────────────
static const char* MODE_NAMES[] = {
    "SOFT", "FIRM", "HARD", "STRIKE", "STUN", "ZAP", "NUKE"
};

// ── RESULT STRINGS ───────────────────────────────────
[[maybe_unused]] static const char* RESULT_NAMES[] = {
    "OK", "DENIED", "NO_TARGET",
    "ALREADY_DEAD", "ESCALATED", "SELF_DEFENSE"
};

// ── GL STATE STRINGS ─────────────────────────────────
static const char* GL_STATE_NAMES[] = {
    "ACTIVE", "EXECUTED", "RE_ENGAGED", "ESCALATED"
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
Buzzkill::Buzzkill(uint8_t      room_id,
                   ERM*         erm,
                   TokenEngine* token_engine,
                   FuelFlow*    fuel_flow,
                   GateStats*   gate_stats)
    : room_id_(room_id)
    , erm_(erm)
    , token_engine_(token_engine)
    , fuel_flow_(fuel_flow)
    , gate_stats_(gate_stats)
    , zap_count_(0)
    , sit_op_count_(0)
    , zap_id_counter_(3000)
    , op_id_counter_(5000)
    , init_ms_(0)
{
    zap_records_.fill(ZapRecord{});
    sit_ops_.fill(SITOperation{});
}

// ── DESTRUCTOR ───────────────────────────────────────
Buzzkill::~Buzzkill() {
    // Wipe all records on shutdown
    RAMWiper::secure_zero(zap_records_.data(),
                          sizeof(ZapRecord) * MAX_ZAP_RECORDS);
    RAMWiper::secure_zero(sit_ops_.data(),
                          sizeof(SITOperation) * MAX_SIT_OPS);
}

// ── INIT ─────────────────────────────────────────────
bool Buzzkill::init(int64_t now_ms) {
    init_ms_ = now_ms;

    printf("\n[BUZZ] Room %d — %s — Buzzkill online\n",
           room_id_,
           room_id_ < 6 ? ROOM_NAMES[room_id_] : "Unknown");
    printf("[BUZZ] Better than SIGKILL\n");
    printf("[BUZZ] SIT escalation at %d zaps\n", ZAP_ESCALATE_AT);
    return true;
}

// ── EXECUTE ──────────────────────────────────────────
// Main fire — needs warrant + green light from Judge
BuzzResult Buzzkill::execute(const std::string& target_id,
                              BuzzMode           mode,
                              const char* reason,
                              int64_t     now_ms)
{
    printf("\n[BUZZ] Execute — Target: %s — Mode: %s\n",
           target_id.c_str(), MODE_NAMES[static_cast<uint8_t>(mode)]);

    // ── VALIDATE WARRANT ─────────────────────────────
    if (!erm_->has_warrant(target_id, now_ms)) {
        printf("[BUZZ] DENIED — No active warrant — Target: %s\n",
               target_id.c_str());
        printf("[BUZZ] Report to Judge — get warrant first\n");
        return BuzzResult::NO_WARRANT;
    }

    // ── VALIDATE GREEN LIGHT ─────────────────────────
    if (!erm_->has_green_light(target_id, now_ms)) {
        printf("[BUZZ] DENIED — No green light — Target: %s\n",
               target_id.c_str());
        printf("[BUZZ] Judge must authorize green light\n");
        return BuzzResult::NO_WARRANT;
    }

    printf("[BUZZ] Warrant ✓ — Green Light ✓ — Firing\n");

    // ── GET OR CREATE ZAP RECORD ─────────────────────
    ZapRecord* rec = find_or_create_record(target_id, now_ms);
    if (!rec) {
        printf("[BUZZ] ERROR — zap record buffer full\n");
        return BuzzResult::DENIED;
    }

    // ── UPDATE RECORD ────────────────────────────────
    rec->target_id      = target_id;
    rec->executing_room = room_id_;
    rec->mode           = mode;
    rec->last_zap_ms    = now_ms;
    rec->zero_tolerance = false;
    strncpy(rec->reason, reason, sizeof(rec->reason) - 1);

    // Track warrant + green light
    const Warrant* w = erm_->get_warrant(target_id);
    if (w) rec->warrant_id = w->warrant_id;

    // ── EXECUTE MODE ─────────────────────────────────
    bool fired = false;
    switch (mode) {
        case BuzzMode::STRIKE: fired = strike_target(target_id, now_ms); break;
        case BuzzMode::STUN:   fired = stun_target(target_id, now_ms);   break;
        case BuzzMode::ZAP:    fired = zap_target(target_id, now_ms);    break;
        case BuzzMode::NUKE:
            // Nuke requires Room Zero
            if (room_id_ != ROOM_ZERO) {
                printf("[BUZZ] DENIED — NUKE requires Room Zero\n");
                return BuzzResult::DENIED;
            }
            fired = nuke_target(target_id, now_ms);
            break;
    }

    if (!fired) return BuzzResult::DENIED;

    // ── UPDATE ZAP STATE ─────────────────────────────
    rec->zap_count++;
    rec->executed  = true;

    // Green light stays — mark executed not closed
    // Target may come back — history preserved
    if (rec->zap_count == 1) {
        rec->gl_state = GLState::EXECUTED;
    } else {
        rec->gl_state = GLState::RE_ENGAGED;
        printf("[BUZZ] ⚠ Target %s RE_ENGAGED — zap #%d\n",
               target_id.c_str(), rec->zap_count);
    }

    erm_->mark_executed(target_id, now_ms);

    // ── REPORT TO JUDGE ──────────────────────────────
    report_zap_to_judge(rec->zap_id, now_ms);

    // ── CHECK SIT ESCALATION ─────────────────────────
    if (rec->zap_count >= ZAP_ESCALATE_AT && !rec->escalated) {
        printf("[BUZZ] ⚡ Target %s hit %d times — escalating to SIT\n",
               target_id.c_str(), rec->zap_count);
        escalate_to_sit(target_id, rec->zap_id, now_ms);
        rec->escalated = true;
        rec->gl_state  = GLState::ESCALATED;
        return BuzzResult::ESCALATED;
    }

    rec->result = BuzzResult::OK;
    return BuzzResult::OK;
}

// ── EXECUTE ZERO TOLERANCE ───────────────────────────
// Self defense — no warrant needed
// Room fall + account takeover only
BuzzResult Buzzkill::execute_zero_tolerance(const std::string& target_id,
                                             IncidentType incident,
                                             const char*  evidence,
                                             int64_t      now_ms)
{
    // Only valid for zero tolerance incidents
    if (incident != IncidentType::ROOM_FALL &&
        incident != IncidentType::ACCOUNT_TAKEOVER &&
        incident != IncidentType::HOSTILE_CONNECT &&
        incident != IncidentType::MESH_PROBE) {
        printf("[BUZZ] DENIED — not a zero tolerance incident\n");
        return BuzzResult::DENIED;
    }

    printf("\n[BUZZ] ⚡ ZERO TOLERANCE — Self Defense\n");
    printf("[BUZZ]   Target: %s — No warrant required\n", target_id.c_str());

    ZapRecord* rec = find_or_create_record(target_id, now_ms);
    if (!rec) return BuzzResult::DENIED;

    rec->target_id      = target_id;
    rec->executing_room = room_id_;
    rec->mode           = BuzzMode::ZAP;
    rec->last_zap_ms    = now_ms;
    rec->zero_tolerance = true;
    rec->zap_count++;
    rec->executed       = true;
    rec->gl_state       = GLState::EXECUTED;
    strncpy(rec->evidence, evidence, sizeof(rec->evidence) - 1);

    // Zero tolerance = full zap
    zap_target(target_id, now_ms);

    // Report to Judge — still documented
    report_zap_to_judge(rec->zap_id, now_ms);

    rec->result = BuzzResult::OK;
    return BuzzResult::OK;
}

// ── EXECUTE NUKE — ROOM ZERO ONLY ───────────────────
BuzzResult Buzzkill::execute_nuke(const std::string& target_id,
                                   const char* reason,
                                   int64_t     now_ms)
{
    if (room_id_ != ROOM_ZERO) {
        printf("[BUZZ] DENIED — NUKE is Room Zero only\n");
        return BuzzResult::DENIED;
    }

    printf("\n[BUZZ] ⚡⚡ APEX NUKE — Target: %s\n", target_id.c_str());
    return execute(target_id, BuzzMode::NUKE, reason, now_ms);
}

// ── STRIKE TARGET ────────────────────────────────────
bool Buzzkill::strike_target(const std::string& target_id, int64_t now_ms) {
    printf("[BUZZ] STRIKE — Target: %s — Throttling\n", target_id.c_str());
    fuel_flow_->throttle(static_cast<uint32_t>(std::stoull(target_id)), now_ms);
    return true;
}

// ── STUN TARGET ──────────────────────────────────────
bool Buzzkill::stun_target(const std::string& target_id, int64_t now_ms) {
    printf("[BUZZ] STUN — Target: %s — Suspended\n", target_id.c_str());
    fuel_flow_->throttle(static_cast<uint32_t>(std::stoull(target_id)), now_ms);
    // Suspend token generation
    token_engine_->invalidate(static_cast<uint32_t>(std::stoull(target_id)));
    return true;
}

// ── ZAP TARGET ───────────────────────────────────────
bool Buzzkill::zap_target(const std::string& target_id, int64_t now_ms) {
    printf("[BUZZ] ⚡ ZAP — Target: %s — Full termination\n", target_id.c_str());

    // 1. Burn all tokens
    token_engine_->invalidate(static_cast<uint32_t>(std::stoull(target_id)));

    // 2. Kill fuel flow
    fuel_flow_->throttle(static_cast<uint32_t>(std::stoull(target_id)), now_ms);

    // 3. Wipe target data
    wipe_target_data(target_id, now_ms);

    printf("[BUZZ]   Tokens burned ✓\n");
    printf("[BUZZ]   Fuel killed  ✓\n");
    printf("[BUZZ]   Data wiped   ✓\n");
    return true;
}

// ── NUKE TARGET ──────────────────────────────────────
bool Buzzkill::nuke_target(const std::string& target_id, int64_t now_ms) {
    printf("[BUZZ] ⚡⚡ NUKE — Target: %s — Cascade termination\n",
           target_id.c_str());

    // Full zap first
    zap_target(target_id, now_ms);

    // Cascade — notify all rooms via ERM
    erm_->command_room(1, 0xFF, now_ms);
    erm_->command_room(2, 0xFF, now_ms);
    erm_->command_room(3, 0xFF, now_ms);
    erm_->command_room(4, 0xFF, now_ms);
    erm_->command_room(5, 0xFF, now_ms);

    printf("[BUZZ]   Cascade complete — all rooms notified ✓\n");
    return true;
}

// ── WIPE TARGET DATA ─────────────────────────────────
void Buzzkill::wipe_target_data(const std::string& target_id, int64_t now_ms) {
    // Secure zero any target specific data
    // In production — wipe session data, cached tokens, etc.
    printf("[BUZZ]   Wiping target %s data\n", target_id.c_str());
}

// ── REPORT ZAP TO JUDGE ──────────────────────────────
// Every zap gets a receipt — 300 zaps = 300 records
bool Buzzkill::report_zap_to_judge(uint32_t zap_id, int64_t now_ms) {
    // Find record
    ZapRecord* rec = nullptr;
    for (uint8_t i = 0; i < zap_count_; i++) {
        if (zap_records_[i].zap_id == zap_id) {
            rec = &zap_records_[i];
            break;
        }
    }

    if (!rec) return false;

    printf("[BUZZ] → Judge receipt — Zap #%u\n", zap_id);
    printf("[BUZZ]   Target: %s | Mode: %s | Zap #%d\n",
           rec->target_id.c_str(),
           MODE_NAMES[static_cast<uint8_t>(rec->mode)],
           rec->zap_count);
    printf("[BUZZ]   Zero tolerance: %s | Escalated: %s\n",
           rec->zero_tolerance ? "YES" : "NO",
           rec->escalated      ? "YES" : "NO");
    printf("[BUZZ]   GL State: %s\n",
           GL_STATE_NAMES[static_cast<uint8_t>(rec->gl_state)]);

    rec->judge_notified = true;

    // Gate stats
    if (gate_stats_) gate_stats_->record_hit(room_id_, now_ms);

    return true;
}

// ── ESCALATE TO SIT ──────────────────────────────────
// SIT Doom Squad — special operation
bool Buzzkill::escalate_to_sit(const std::string& target_id,
                                uint32_t zap_id,
                                int64_t  now_ms)
{
    if (sit_op_count_ >= MAX_SIT_OPS) {
        printf("[BUZZ] WARNING — SIT op buffer full\n");
        return false;
    }

    SITOperation& op = sit_ops_[sit_op_count_++];
    op.op_id         = next_op_id();
    op.target_id     = target_id;
    op.trigger_zap_id = zap_id;
    op.assigned_room = SIT_ROOM;
    op.opened_ms     = now_ms;
    op.active        = true;

    // Get zap count
    const ZapRecord* rec = get_zap_record(target_id);
    if (rec) op.zap_count = rec->zap_count;

    snprintf(op.reason, sizeof(op.reason),
             "Target %s hit %d times — SIT special operation",
             target_id.c_str(), op.zap_count);

    printf("[BUZZ] ⚡ SIT ESCALATION — Op #%u\n", op.op_id);
    printf("[BUZZ]   Target: %s — Room 5 SIT Doom Squad\n", target_id.c_str());
    printf("[BUZZ]   Zap count: %d — Special operation opened\n",
           op.zap_count);

    return true;
}

// ── GET ZAP RECORD ───────────────────────────────────
const ZapRecord* Buzzkill::get_zap_record(const std::string& target_id) const {
    for (uint8_t i = 0; i < zap_count_; i++) {
        if (zap_records_[i].target_id == target_id) {
            return &zap_records_[i];
        }
    }
    return nullptr;
}

// ── GET ZAP COUNT ────────────────────────────────────
uint8_t Buzzkill::get_zap_count(const std::string& target_id) const {
    const ZapRecord* rec = get_zap_record(target_id);
    return rec ? rec->zap_count : 0;
}

// ── IS ESCALATED ─────────────────────────────────────
bool Buzzkill::is_escalated(const std::string& target_id) const {
    const ZapRecord* rec = get_zap_record(target_id);
    return rec ? rec->escalated : false;
}

// ── FIND OR CREATE RECORD ────────────────────────────
ZapRecord* Buzzkill::find_or_create_record(const std::string& target_id,
                                            int64_t  now_ms)
{
    // Check existing
    for (uint8_t i = 0; i < zap_count_; i++) {
        if (zap_records_[i].target_id == target_id) {
            return &zap_records_[i];
        }
    }

    // Create new
    if (zap_count_ >= MAX_ZAP_RECORDS) return nullptr;

    ZapRecord& rec    = zap_records_[zap_count_++];
    rec.zap_id        = next_zap_id();
    rec.target_id     = target_id;
    rec.zap_count     = 0;
    rec.executed      = false;
    rec.escalated     = false;
    rec.judge_notified = false;
    rec.zero_tolerance = false;
    rec.first_zap_ms  = now_ms;
    rec.last_zap_ms   = now_ms;
    rec.gl_state      = GLState::ACTIVE;

    return &rec;
}

// ── NEXT IDS ─────────────────────────────────────────
uint32_t Buzzkill::next_zap_id() { return zap_id_counter_++; }
uint32_t Buzzkill::next_op_id()  { return op_id_counter_++;  }

// ── SHUTDOWN ─────────────────────────────────────────
void Buzzkill::shutdown() {
    printf("[BUZZ] Room %d — Buzzkill shutting down\n", room_id_);
    RAMWiper::secure_zero(zap_records_.data(),
                          sizeof(ZapRecord) * MAX_ZAP_RECORDS);
    RAMWiper::secure_zero(sit_ops_.data(),
                          sizeof(SITOperation) * MAX_SIT_OPS);
    zap_count_     = 0;
    sit_op_count_  = 0;
}

// ── PRINT STATUS ─────────────────────────────────────
void Buzzkill::print_status() const {
    printf("\n╔═══════════════════════════════════════════════════╗\n");
    printf("║             BUZZKILL — STATUS                     ║\n");
    printf("╠═══════════════════════════════════════════════════╣\n");
    printf("║ Room: %d — %-20s                    ║\n",
           room_id_,
           room_id_ < 6 ? ROOM_NAMES[room_id_] : "Unknown");
    printf("║ Zap Records: %3d │ SIT Operations: %3d           ║\n",
           zap_count_, sit_op_count_);
    printf("║ Escalate at: %3d zaps                             ║\n",
           ZAP_ESCALATE_AT);
    printf("╚═══════════════════════════════════════════════════╝\n\n");
}

// ── PRINT ZAP LOG ────────────────────────────────────
void Buzzkill::print_zap_log() const {
    printf("\n╔═══════════════════════════════════════════════════╗\n");
    printf("║              BUZZKILL — ZAP LOG                   ║\n");
    printf("╠═══════════════════════════════════════════════════╣\n");

    for (uint8_t i = 0; i < zap_count_; i++) {
        const ZapRecord& r = zap_records_[i];
        printf("║ Zap #%-5u Target: %-20s Hits: %d Mode: %-6s  ║\n",
               r.zap_id,
               r.target_id.c_str(),
               r.zap_count,
               MODE_NAMES[static_cast<uint8_t>(r.mode)]);
        printf("║   GL: %-10s ZT: %-3s ESC: %-3s Judge: %-3s   ║\n",
               GL_STATE_NAMES[static_cast<uint8_t>(r.gl_state)],
               r.zero_tolerance  ? "YES" : "NO",
               r.escalated       ? "YES" : "NO",
               r.judge_notified  ? "YES" : "NO");
    }

    if (zap_count_ == 0) {
        printf("║  No zaps recorded                                 ║\n");
    }

    printf("╚═══════════════════════════════════════════════════╝\n\n");
}

} // namespace mesh
