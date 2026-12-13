#include "cah_coordinator.hpp"
#include "../rooms/room2_lawgic/room_core.h"
#include <cstdio>
#include <cstring>
#include <sstream>
#include <iostream>

namespace mesh {

CAHCoordinator::CAHCoordinator(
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
    , incident_counter_(0)
{
    printf("[CAH] Coordinator initialized — Room %u\n", room_id_);
}

CAHCoordinator::~CAHCoordinator() {
    // No owned resources to clean up — all components owned by daemon
}

void CAHCoordinator::handle_relay_message(const RelayMsg& msg) {
    // ORDER 03 — CAH Incident Intake
    // Handle ALARM messages from Room 3 (Retribution) — token failure detected
    // Handle CUSTOM messages for incident reports from any room

    if (msg.type == RelayMsgType::ALARM) {
        // ALARM payload: target_id|incident_type|evidence|threat_level
        std::string payload = msg.get_payload();
        std::istringstream iss(payload);

        std::string target_id;
        std::string incident_type_str;
        std::string evidence;
        std::string threat_level_str;

        std::getline(iss, target_id, '|');
        std::getline(iss, incident_type_str, '|');
        std::getline(iss, evidence, '|');
        std::getline(iss, threat_level_str, '|');

        if (target_id.empty()) {
            log("DROPPED — ALARM with empty target_id", "WARN");
            return;
        }

        IncidentRecord incident;
        incident.incident_id = ++incident_counter_;
        incident.target_id = target_id;
        incident.session_id = "sess_" + std::to_string(incident.incident_id);
        incident.reporting_room = msg.from_room;
        incident.evidence_hash = "evd_" + std::to_string(incident.incident_id);

        // Parse incident type
        int it = 0;
        try { it = std::stoi(incident_type_str); } catch (...) { it = 0; }
        incident.incident_type = static_cast<IncidentType>(it);

        // Parse threat level
        int tl = 0;
        try { tl = std::stoi(threat_level_str); } catch (...) { tl = 0; }
        incident.threat_level = static_cast<ThreatLevel>(tl);

        // Copy evidence
        strncpy(incident.evidence, evidence.c_str(),
                sizeof(incident.evidence) - 1);
        incident.evidence[sizeof(incident.evidence) - 1] = '\0';

        incident.detected_ms = now_ms();

        log("INCIDENT CREATED — id=" + std::to_string(incident.incident_id)
            + " target=" + target_id
            + " type=" + std::to_string(it)
            + " level=" + std::to_string(tl), "INFO");

        metrics_.incidents_created.fetch_add(1);

        // Store and process
        {
            std::lock_guard<std::mutex> lock(incidents_lock_);
            incidents_[target_id] = incident;
        }

        process_incident(incidents_[target_id]);
    }
}

void CAHCoordinator::process_incident(IncidentRecord& incident) {
    // Store incident in tracking map
    {
        std::lock_guard<std::mutex> lock(incidents_lock_);
        incidents_[incident.target_id] = incident;
    }
    metrics_.incidents_created.fetch_add(1);

    // ORDER 03 — CAH Operational Lifecycle
    // Stage 1: Evaluate threat
    // Stage 2: Request authorization (warrant + green light)
    // Stage 3: Execute enforcement
    // Stage 4: Monitor and escalate
    // Stage 5: Report

    IncidentStatus eval_result = evaluate_threat(incident);
    if (eval_result == IncidentStatus::DENIED) {
        incident.status = IncidentStatus::DENIED;
        metrics_.incidents_denied.fetch_add(1);
        log("INCIDENT DENIED — id=" + std::to_string(incident.incident_id)
            + " target=" + incident.target_id, "WARN");
        return;
    }

    // Stage 2: Authorization — LawGic issues warrant + green light
    if (!request_authorization(incident)) {
        incident.status = IncidentStatus::DENIED;
        metrics_.incidents_denied.fetch_add(1);
        return;
    }

    // Stage 3: Execution — Buzzkill enforces
    if (!execute_enforcement(incident)) {
        incident.status = IncidentStatus::FAILED;
        metrics_.incidents_failed.fetch_add(1);
        return;
    }

    // Stage 4: Monitor — check escalation
    monitor_incident(incident);

    // Stage 5: Report — verdict archive
    report_incident(incident);
}

IncidentStatus CAHCoordinator::evaluate_threat(IncidentRecord& incident) {
    // Use LawGic's threat scoring to evaluate the incident
    int64_t ts = now_ms();

    // Map ThreatLevel to court points
    int points = 0;
    switch (incident.threat_level) {
        case ThreatLevel::LOW:      points = 5;  break;
        case ThreatLevel::MEDIUM:   points = 15; break;
        case ThreatLevel::HIGH:     points = 25; break;
        case ThreatLevel::CRITICAL: points = 50; break;
        default:                    points = 10; break;
    }

    // Add zero-tolerance bonus
    if (incident.incident_type == IncidentType::ROOM_FALL ||
        incident.incident_type == IncidentType::ACCOUNT_TAKEOVER) {
        points += 25;
    }

    // Update LawGic's threat scoreboard
    WarrantLevel level = lawgic_.add_court_points(
        incident.target_id, points, ts);

    incident.evaluated_ms = ts;
    metrics_.incidents_evaluated.fetch_add(1);

    log("INCIDENT EVALUATED — id=" + std::to_string(incident.incident_id)
        + " target=" + incident.target_id
        + " points=" + std::to_string(points)
        + " level=L" + std::to_string(static_cast<int>(level)), "INFO");

    // Determine if authorization is warranted
    // WARRANT_LEVEL (L5) = 50 points → authorize enforcement
    if (level >= WarrantLevel::WARRANT) {
        return IncidentStatus::EVALUATED;
    }

    // Below threshold — monitor but don't authorize
    return IncidentStatus::EVALUATED;
}

bool CAHCoordinator::request_authorization(IncidentRecord& incident) {
    // ORDER 03 — Authorization stage
    // LawGic (Room 2) is SOLE authority for warrants and Green Lights
    // CAH does NOT issue warrants itself — it requests LawGic to do so

    int64_t ts = now_ms();

    // Step 1: LawGic issues warrant
    std::string warrant_id = lawgic_.issue_warrant(
        incident.session_id,
        incident.target_id,
        incident.reason.empty() ? "CAH incident" : incident.reason,
        incident.evidence_hash,
        ts
    );

    if (warrant_id.empty()) {
        log("AUTHORIZATION DENIED — LawGic rejected warrant — target="
            + incident.target_id, "WARN");
        return false;
    }

    incident.warrant_id = warrant_id;

    // Step 2: Store warrant in ERM (so Buzzkill can validate via has_warrant)
    // Build ERM warrant from LawGic's result
    // Extract numeric ID from warrant_id format: "WRT_<counter>_<timestamp>"
    uint64_t erm_warrant_id = ts;  // Use timestamp as unique ID
    Warrant erm_warrant;
    erm_warrant.warrant_id = std::to_string(erm_warrant_id);
    erm_warrant.session_id = incident.session_id;
    erm_warrant.target_id = incident.target_id;
    erm_warrant.target_room = "2";
    erm_warrant.crime = incident.reason.empty() ? "CAH incident" : incident.reason;
    erm_warrant.evidence_hash = incident.evidence_hash;
    erm_warrant.judge_signature = warrant_id;  // Non-empty for Warrant::valid()
    erm_warrant.issued_by = 2;  // Room 2 = Judge
    erm_warrant.copy_to = 0;     // Room 0 gets copy
    erm_warrant.issued_at_ms = ts;
    erm_warrant.expires_at_ms = ts + 86400000;  // 24 hours
    erm_warrant.executed = false;
    erm_warrant.threat_level = incident.threat_level;

    if (erm_) {
        erm_->receive_warrant(erm_warrant, ts);
    }

    // Step 3: LawGic issues Green Light
    bool gl_result = lawgic_.issue_green_light(
        warrant_id,
        "neutralize",
        ts
    );

    if (!gl_result) {
        log("GREEN LIGHT DENIED — target=" + incident.target_id, "WARN");
        return false;
    }

    incident.green_light_id = "GL_" + warrant_id.substr(
        warrant_id.find_last_of('-') + 1);

    // Step 4: Store green light in ERM
    GreenLight erm_gl;
    erm_gl.gl_id = incident.green_light_id;
    erm_gl.session_id = incident.session_id;
    erm_gl.target_id = incident.target_id;
    erm_gl.action = "neutralize";
    erm_gl.judge_signature = erm_warrant.warrant_id;  // Use warrant ID as sig
    erm_gl.warrant_id = warrant_id;
    erm_gl.issued_by = 2;
    erm_gl.issued_at_ms = ts;
    erm_gl.expires_at_ms = ts + 300000;  // 5 min window

    if (erm_) {
        erm_->receive_green_light(erm_gl, ts);
    }

    incident.authorized_ms = ts;
    incident.status = IncidentStatus::AUTHORIZED;
    metrics_.incidents_authorized.fetch_add(1);

    log("AUTHORIZATION GRANTED — id=" + std::to_string(incident.incident_id)
        + " target=" + incident.target_id
        + " warrant=" + warrant_id, "INFO");

    return true;
}

bool CAHCoordinator::execute_enforcement(IncidentRecord& incident) {
    // ORDER 03 — Execution stage
    // Buzzkill executes enforcement — requires valid warrant + green light
    // Buzzkill::execute() validates via ERM::has_warrant() and ERM::has_green_light()
    // Fail-closed: NO_WARRANT returned if either missing

    if (!buzzkill_) {
        log("EXECUTION FAILED — no Buzzkill instance", "ERROR");
        return false;
    }

    int64_t ts = now_ms();

    // Determine enforcement mode based on threat level
    BuzzMode mode;
    switch (incident.threat_level) {
        case ThreatLevel::LOW:      mode = BuzzMode::SOFT;   break;
        case ThreatLevel::MEDIUM:   mode = BuzzMode::FIRM;   break;
        case ThreatLevel::HIGH:     mode = BuzzMode::STRIKE; break;
        case ThreatLevel::CRITICAL: mode = BuzzMode::ZAP;    break;
        default:                    mode = BuzzMode::FIRM;   break;
    }

    // Zero tolerance for specific incidents — no warrant needed
    bool zero_tolerance = (incident.incident_type == IncidentType::ROOM_FALL ||
                          incident.incident_type == IncidentType::ACCOUNT_TAKEOVER ||
                          incident.incident_type == IncidentType::HOSTILE_CONNECT);

    BuzzResult result;
    if (zero_tolerance) {
        result = buzzkill_->execute_zero_tolerance(
            incident.target_id,
            incident.incident_type,
            incident.evidence,
            ts
        );
    } else {
        result = buzzkill_->execute(
            incident.target_id,
            mode,
            incident.reason.c_str(),
            ts
        );
    }

    incident.last_buzz_result = result;
    incident.executed_ms = ts;
    incident.enforcement_count++;

    if (result == BuzzResult::OK || result == BuzzResult::TARGET_ALREADY_DOWN) {
        incident.status = IncidentStatus::EXECUTED;
        metrics_.incidents_executed.fetch_add(1);
        log("ENFORCEMENT EXECUTED — id=" + std::to_string(incident.incident_id)
            + " target=" + incident.target_id
            + " result=OK", "INFO");
        return true;
    } else if (result == BuzzResult::ESCALATED) {
        incident.status = IncidentStatus::ESCALATED;
        incident.sit_escalated = true;
        metrics_.incidents_escalated.fetch_add(1);
        log("ENFORCEMENT ESCALATED — id=" + std::to_string(incident.incident_id)
            + " target=" + incident.target_id, "WARN");
        return true;
    } else if (result == BuzzResult::NO_WARRANT) {
        log("ENFORCEMENT DENIED — no warrant — target=" + incident.target_id, "WARN");
        incident.status = IncidentStatus::DENIED;
        metrics_.incidents_denied.fetch_add(1);
        return false;
    } else {
        log("ENFORCEMENT FAILED — result=" + std::to_string(static_cast<int>(result))
            + " target=" + incident.target_id, "ERROR");
        incident.status = IncidentStatus::FAILED;
        metrics_.incidents_failed.fetch_add(1);
        return false;
    }
}

void CAHCoordinator::monitor_incident(IncidentRecord& incident) {
    // ORDER 03 — Monitoring stage
    // Check escalation status via Buzzkill
    // If escalated to SIT, coordinate with Room 5

    if (buzzkill_ && buzzkill_->is_escalated(incident.target_id)) {
        incident.sit_escalated = true;

        // LawGic escalates to Room 5 (SIT Doom Squad)
        lawgic_.escalate_to_room5(
            incident.target_id,
            "CAH incident escalated — " + std::to_string(incident.enforcement_count)
            + " enforcements",
            now_ms()
        );

        log("INCIDENT ESCALATED TO SIT — target=" + incident.target_id, "WARN");
    }
}

void CAHCoordinator::report_incident(IncidentRecord& incident) {
    // ORDER 03 — Reporting stage
    // Record Art.16 verdict via LawGic
    // Buzzkill already reported to Judge via report_zap_to_judge()

    int64_t ts = now_ms();

    // Record verdict in LawGic's Art.16 archive
    WarrantLevel level = WarrantLevel::OBSERVE;
    switch (incident.threat_level) {
        case ThreatLevel::LOW:      level = WarrantLevel::OBSERVE; break;
        case ThreatLevel::MEDIUM:   level = WarrantLevel::CHALLENGE; break;
        case ThreatLevel::HIGH:     level = WarrantLevel::ENGAGE; break;
        case ThreatLevel::CRITICAL: level = WarrantLevel::WARRANT; break;
        default:                    level = WarrantLevel::OBSERVE; break;
    }

    lawgic_.record_verdict(
        incident.target_id,
        "CAH incident resolution",
        "CAH_Coordinator",
        level,
        ts
    );

    incident.resolved_ms = ts;
    incident.status = IncidentStatus::RESOLVED;
    metrics_.incidents_resolved.fetch_add(1);

    log("INCIDENT RESOLVED — id=" + std::to_string(incident.incident_id)
        + " target=" + incident.target_id, "INFO");
}

const IncidentRecord* CAHCoordinator::get_incident(
    const std::string& target_id) const
{
    std::lock_guard<std::mutex> lock(incidents_lock_);
    auto it = incidents_.find(target_id);
    if (it != incidents_.end()) {
        return &it->second;
    }
    return nullptr;
}

size_t CAHCoordinator::incident_count() const {
    std::lock_guard<std::mutex> lock(incidents_lock_);
    return incidents_.size();
}

void CAHCoordinator::print_status() const {
    printf("\n╔═══════════════════════════════════════════════════╗\n");
    printf("║             CAH COORDINATOR — STATUS              ║\n");
    printf("╠═══════════════════════════════════════════════════╣\n");
    printf("║ Room: %u                                            ║\n", room_id_);
    printf("║ Incidents Created:  %lu                            ║\n",
           metrics_.incidents_created.load());
    printf("║ Incidents Evaluated: %lu                           ║\n",
           metrics_.incidents_evaluated.load());
    printf("║ Incidents Authorized: %lu                          ║\n",
           metrics_.incidents_authorized.load());
    printf("║ Incidents Executed:   %lu                          ║\n",
           metrics_.incidents_executed.load());
    printf("║ Incidents Denied:     %lu                          ║\n",
           metrics_.incidents_denied.load());
    printf("║ Incidents Escalated:  %lu                          ║\n",
           metrics_.incidents_escalated.load());
    printf("║ Incidents Resolved:   %lu                          ║\n",
           metrics_.incidents_resolved.load());
    printf("║ Incidents Failed:     %lu                          ║\n",
           metrics_.incidents_failed.load());
    printf("╚═══════════════════════════════════════════════════╝\n\n");
}

bool CAHCoordinator::is_enforcement_successful(BuzzResult result) const {
    return (result == BuzzResult::OK ||
            result == BuzzResult::TARGET_ALREADY_DOWN);
}

std::string CAHCoordinator::incident_status_to_string(IncidentStatus s) const {
    switch (s) {
        case IncidentStatus::CREATED:    return "CREATED";
        case IncidentStatus::EVALUATED:  return "EVALUATED";
        case IncidentStatus::AUTHORIZED: return "AUTHORIZED";
        case IncidentStatus::EXECUTING:  return "EXECUTING";
        case IncidentStatus::EXECUTED:   return "EXECUTED";
        case IncidentStatus::DENIED:     return "DENIED";
        case IncidentStatus::ESCALATED:  return "ESCALATED";
        case IncidentStatus::RESOLVED:   return "RESOLVED";
        case IncidentStatus::FAILED:     return "FAILED";
        default:                         return "UNKNOWN";
    }
}

std::string CAHCoordinator::threat_level_to_string(ThreatLevel t) const {
    switch (t) {
        case ThreatLevel::LOW:      return "LOW";
        case ThreatLevel::MEDIUM:   return "MEDIUM";
        case ThreatLevel::HIGH:     return "HIGH";
        case ThreatLevel::CRITICAL: return "CRITICAL";
        default:                    return "UNKNOWN";
    }
}

int64_t CAHCoordinator::now_ms() const {
    return std::chrono::duration_cast<std::chrono::milliseconds>(
        std::chrono::system_clock::now().time_since_epoch()
    ).count();
}

void CAHCoordinator::log(
    const std::string& msg,
    const std::string& level
) {
    std::cout << "[CAH][R" << (int)room_id_
              << "] [" << level << "] " << msg << "\n";
}

} // namespace mesh
