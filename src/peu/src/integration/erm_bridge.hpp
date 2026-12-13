#pragma once

#include "../relay/unix_relay.hpp"
#include "green_light_trigger.hpp"
#include <string>
#include <functional>
#include <vector>

// ═══════════════════════════════════════════════════════
// ERM BRIDGE — Evidence + Ruling Manager ↔ Relay
//
// ERM (Python side) produces evidence + rulings
// This bridge:
//   ├─ Receives evidence from Room 3 (Retribution)
//   ├─ Forwards to Python ERM for scoring
//   ├─ Receives score back
//   ├─ If score passes → Judge issues warrant
//   ├─ Judge issues green light
//   └─ Green light triggers Buzzkill
//
// EVIDENCE PIPELINE:
//   Room 3 collects
//        │
//        └─ ERM scores it (Python)
//             │
//             └─ Score ≥ threshold
//                  │
//                  └─ Judge issues warrant
//                       │
//                       └─ Judge issues GL
//                            │
//                            └─ Buzzkill executes
// ═══════════════════════════════════════════════════════

namespace mesh {

struct EvidenceBundle {
    std::string bundle_id;
    std::string session_id;
    std::string target_id;
    std::string collected_by;     // Room name
    uint8_t     collected_by_room;
    std::vector<std::string> evidence_items;
    std::string evidence_hash;
    int64_t     collected_at_ms;
    float       score;            // ERM score 0.0 - 1.0
    bool        score_passed;     // >= threshold
};

// ── Score threshold — what ERM needs to issue warrant ──
constexpr float WARRANT_SCORE_THRESHOLD = 0.75f;

using ErmScoredCallback = std::function<void(const EvidenceBundle&)>;

class ErmBridge {
public:
    ErmBridge(
        uint8_t      room_id,
        UnixRelay&   relay,
        GreenLightTrigger& gl_trigger,
        const std::string& erm_sock_path  // Python ERM socket
    );

    // ── Room 3 submits evidence ──
    void submit_evidence(
        const std::string& session_id,
        const std::string& target_id,
        const std::vector<std::string>& items
    );

    // ── Receive evidence from relay (any room) ──
    void on_evidence_received(const RelayMsg& msg);

    // ── Set callback for when ERM scores evidence ──
    void set_scored_callback(ErmScoredCallback cb) {
        on_scored_ = cb;
    }

    // ── Pipeline: score → warrant → GL → Buzzkill ──
    void process_scored_bundle(const EvidenceBundle& bundle);

private:
    uint8_t            room_id_;
    UnixRelay&         relay_;
    GreenLightTrigger& gl_trigger_;
    std::string        erm_sock_path_;
    ErmScoredCallback  on_scored_;

    uint32_t bundle_counter_;

    // ── Send evidence to Python ERM for scoring ──
    EvidenceBundle score_with_erm(
        const EvidenceBundle& raw_bundle
    );

    // ── Hash evidence items ──
    std::string hash_evidence(
        const std::vector<std::string>& items
    ) const;

    std::string send_to_erm(const std::string& request);
    int64_t now_ms() const;
    void log(const std::string& msg,
             const std::string& level = "INFO");
};

} // namespace mesh
