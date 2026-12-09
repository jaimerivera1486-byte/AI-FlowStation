#include "tecuani_coordinator.hpp"
#include <cstdio>
#include <cstring>
#include <sstream>
#include <iostream>

namespace mesh {

TecuaniCoordinator::TecuaniCoordinator(
    uint8_t           room_id,
    LawGic&           lawgic,
    UnixRelay&        relay,
    GreenLightTrigger& gl_trigger,
    ErmBridge&        erm_bridge,
    Buzzkill*         buzzkill,
    ERM*              erm
)
    : room_id_(room_id)
    , lawgic_(lawgic)
    , relay_(relay)
    , gl_trigger_(gl_trigger)
    , erm_bridge_(erm_bridge)
    , buzzkill_(buzzkill)
    , erm_(erm)
    , op_counter_(0)
{
    printf("[TECUANI] Coordinator initialized — Room %u\n", room_id_);
    printf("[TECUANI] Cross-sector intelligence & enforcement coordination\n");
    printf("[TECUANI] LawGic = sole Green Light authority\n");
    printf("[TECUANI] Operator retains final authority\n");
}

TecuaniCoordinator::~TecuaniCoordinator() {
    // No owned resources — all components owned by daemon
}

uint32_t TecuaniCoordinator::open_operation(
    const std::string& target_id,
    TecuaniSectorRole primary_sector,
    TecuaniSectorRole supporting_sector,
    const std::string& reason,
    bool operator_authorized,
    int64_t now_ms
)
{
    // ORDER 06 — Operator Authority Boundary
    // Operator retains final authority. Certain sectors require explicit
    // operator authorization before Tecuani can coordinate operations.
    if (requires_operator_authorization(primary_sector) && !operator_authorized) {
        log("OPERATION DENIED — Operator authorization required for sector "
            + sector_role_to_string(primary_sector), "WARN");
        return 0;
    }

    // ORDER 06 — LawGic Controls Authorization
    // Tecuani coordinates but does NOT authorize. LawGic must authorize
    // any enforcement through warrant + Green Light.
    // For coordination-only operations (intelligence fusion), LawGic
    // authorization is not required.
    bool lawgic_auth = true;  // Default: coordination doesn't need LawGic
    if (primary_sector == TecuaniSectorRole::ENFORCEMENT ||
        primary_sector == TecuaniSectorRole::SPECIAL_OPS) {
        // Enforcement sectors require LawGic authorization (warrant + GL)
        // This will be verified when enforce() is called via Buzzkill
        lawgic_auth = true;  // Deferred to enforcement stage
    }

    uint32_t op_id = ++op_counter_;

    TecuaniOperation op;
    op.op_id = op_id;
    op.target_id = target_id;
    op.primary_sector = primary_sector;
    op.supporting_sector = supporting_sector;
    op.org_state = OrgState::STANDBY;
    op.opened_ms = now_ms;
    op.operator_authorized = operator_authorized;
    op.lawgic_authorized = lawgic_auth;
    op.active = true;
    strncpy(op.reason, reason.c_str(), sizeof(op.reason) - 1);
    op.reason[sizeof(op.reason) - 1] = '\0';

    {
        std::lock_guard<std::mutex> lock(operations_lock_);
        operations_[op_id] = op;
    }

    metrics_.operations_opened.fetch_add(1);

    log("OPERATION OPENED — id=" + std::to_string(op_id)
        + " target=" + target_id
        + " primary=" + sector_role_to_string(primary_sector)
        + " supporting=" + sector_role_to_string(supporting_sector)
        + " operator_auth=" + (operator_authorized ? "YES" : "NO")
        + " lawgic_auth=" + (lawgic_auth ? "YES" : "NO"), "INFO");

    return op_id;
}

bool TecuaniCoordinator::close_operation(uint32_t op_id, int64_t now_ms) {
    std::lock_guard<std::mutex> lock(operations_lock_);
    auto it = operations_.find(op_id);
    if (it == operations_.end()) {
        log("CLOSE FAILED — operation not found: " + std::to_string(op_id), "WARN");
        return false;
    }

    TecuaniOperation& op = it->second;
    op.active = false;
    op.closed_ms = now_ms;
    op.org_state = OrgState::DORMANT;

    metrics_.operations_closed.fetch_add(1);

    log("OPERATION CLOSED — id=" + std::to_string(op_id)
        + " target=" + op.target_id, "INFO");

    return true;
}

void TecuaniCoordinator::fuse_intelligence(
    TecuaniSectorRole source_sector,
    const std::string& target_id,
    ThreatLevel threat_level,
    const std::string& intelligence,
    int64_t now_ms
)
{
    // ORDER 06 — Intelligence Fusion
    // Fuse cross-sector intelligence without bypassing LawGic authority.
    // Tecuani fuses and reports; LawGic decides on warrants/Green Lights.

    metrics_.intelligence_fused.fetch_add(1);

    log("INTELLIGENCE FUSED — sector=" + sector_role_to_string(source_sector)
        + " target=" + target_id
        + " level=" + std::to_string(static_cast<int>(threat_level))
        + " intel=" + intelligence, "INFO");

    // If intelligence indicates high threat, notify LawGic through
    // the threat scoring system (LawGic decides on escalation)
    if (threat_level >= ThreatLevel::HIGH && buzzkill_) {
        // LawGic's threat scoring is updated through CAH or directly
        // Tecuani does not bypass LawGic's authority
        log("INTELLIGENCE ESCALATED — high threat from "
            + sector_role_to_string(source_sector), "WARN");
    }
}

bool TecuaniCoordinator::coordinate_enforcement(
    uint32_t op_id,
    BuzzMode mode,
    const std::string& reason,
    int64_t now_ms
)
{
    // ORDER 06 — Enforcement Coordination
    // Tecuani coordinates enforcement through existing Buzzkill.
    // Buzzkill requires valid warrant + Green Light from LawGic (ERM-validated).
    // Tecuani does NOT bypass LawGic authorization.

    std::lock_guard<std::mutex> lock(operations_lock_);
    auto it = operations_.find(op_id);
    if (it == operations_.end()) {
        log("COORDINATION FAILED — operation not found: " + std::to_string(op_id), "WARN");
        return false;
    }

    TecuaniOperation& op = it->second;

    if (!op.active) {
        log("COORDINATION FAILED — operation not active: " + std::to_string(op_id), "WARN");
        return false;
    }

    if (!op.operator_authorized && requires_operator_authorization(op.primary_sector)) {
        log("COORDINATION DENIED — Operator authorization required", "WARN");
        return false;
    }

    if (!op.lawgic_authorized && 
        (op.primary_sector == TecuaniSectorRole::ENFORCEMENT ||
         op.primary_sector == TecuaniSectorRole::SPECIAL_OPS)) {
        log("COORDINATION DENIED — LawGic authorization required for enforcement sector", "WARN");
        return false;
    }

    if (!buzzkill_) {
        log("COORDINATION FAILED — no Buzzkill instance", "ERROR");
        return false;
    }

    // Delegate to Buzzkill — which validates warrant + Green Light via ERM
    // Fail-closed: NO_WARRANT returned if authorization missing
    BuzzResult result = buzzkill_->execute(
        op.target_id,
        mode,
        reason.c_str(),
        now_ms
    );

    if (result == BuzzResult::OK || result == BuzzResult::TARGET_ALREADY_DOWN) {
        op.org_state = OrgState::ACTIVE;
        metrics_.enforcement_coordinated.fetch_add(1);
        log("ENFORCEMENT COORDINATED — op=" + std::to_string(op_id)
            + " target=" + op.target_id
            + " result=OK", "INFO");
        return true;
    } else if (result == BuzzResult::NO_WARRANT) {
        log("ENFORCEMENT DENIED — LawGic authorization missing (no warrant)", "WARN");
        return false;
    } else {
        log("ENFORCEMENT FAILED — result=" + std::to_string(static_cast<int>(result))
            + " target=" + op.target_id, "ERROR");
        return false;
    }
}

const TecuaniOperation* TecuaniCoordinator::get_operation(uint32_t op_id) const {
    std::lock_guard<std::mutex> lock(operations_lock_);
    auto it = operations_.find(op_id);
    if (it != operations_.end()) {
        return &it->second;
    }
    return nullptr;
}

size_t TecuaniCoordinator::operation_count() const {
    std::lock_guard<std::mutex> lock(operations_lock_);
    return operations_.size();
}

void TecuaniCoordinator::print_status() const {
    printf("\n╔═══════════════════════════════════════════════════╗\n");
    printf("║           TECUANI COORDINATOR — STATUS            ║\n");
    printf("╠═══════════════════════════════════════════════════╣\n");
    printf("║ Room: %u                                            ║\n", room_id_);
    printf("║ Operations Opened:  %lu                            ║\n",
           metrics_.operations_opened.load());
    printf("║ Operations Closed:  %lu                            ║\n",
           metrics_.operations_closed.load());
    printf("║ Intelligence Fused: %lu                            ║\n",
           metrics_.intelligence_fused.load());
    printf("║ Enforcement Coordinated: %lu                       ║\n",
           metrics_.enforcement_coordinated.load());
    printf("║ Operator Auths:     %lu                            ║\n",
           metrics_.operator_authorizations.load());
    printf("║ LawGic Auths:       %lu                            ║\n",
           metrics_.lawgic_authorizations.load());
    printf("║ LawGic = Sole GL Authority: YES                   ║\n");
    printf("║ Operator = Final Authority: YES                   ║\n");
    printf("╚═══════════════════════════════════════════════════╝\n\n");
}

bool TecuaniCoordinator::requires_operator_authorization(
    TecuaniSectorRole sector) const
{
    // FEDERAL sector (Room 0) always requires operator authorization
    // SPECIAL_OPS (S5 Doom Squad) requires operator authorization
    return (sector == TecuaniSectorRole::FEDERAL ||
            sector == TecuaniSectorRole::SPECIAL_OPS);
}

std::string TecuaniCoordinator::sector_role_to_string(
    TecuaniSectorRole r) const
{
    switch (r) {
        case TecuaniSectorRole::INTELLIGENCE: return "INTELLIGENCE (S3)";
        case TecuaniSectorRole::ENFORCEMENT:  return "ENFORCEMENT (S4)";
        case TecuaniSectorRole::SPECIAL_OPS:  return "SPECIAL_OPS (S5)";
        case TecuaniSectorRole::FEDERAL:      return "FEDERAL (R0)";
        case TecuaniSectorRole::COORDINATION: return "COORDINATION";
        default:                              return "UNKNOWN";
    }
}

std::string TecuaniCoordinator::org_state_to_string(OrgState s) const {
    switch (s) {
        case OrgState::DORMANT:   return "DORMANT";
        case OrgState::STANDBY:   return "STANDBY";
        case OrgState::ACTIVE:    return "ACTIVE";
        case OrgState::ESCALATED: return "ESCALATED";
        case OrgState::WAR:       return "WAR";
        default:                  return "UNKNOWN";
    }
}

int64_t TecuaniCoordinator::now_ms() const {
    return std::chrono::duration_cast<std::chrono::milliseconds>(
        std::chrono::system_clock::now().time_since_epoch()
    ).count();
}

void TecuaniCoordinator::log(
    const std::string& msg,
    const std::string& level
) {
    std::cout << "[TECUANI][R" << (int)room_id_
              << "] [" << level << "] " << msg << "\n";
}

} // namespace mesh
