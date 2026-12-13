#include "erm_bridge.hpp"
#include <sys/socket.h>
#include <sys/un.h>
#include <unistd.h>
#include <sstream>
#include <iostream>
#include <numeric>
#include <cstring>
#include <functional>

namespace mesh {

ErmBridge::ErmBridge(
    uint8_t            room_id,
    UnixRelay&         relay,
    GreenLightTrigger& gl_trigger,
    const std::string& erm_sock_path
)
    : room_id_(room_id)
    , relay_(relay)
    , gl_trigger_(gl_trigger)
    , erm_sock_path_(erm_sock_path)
    , bundle_counter_(0)
{
    log("ERM Bridge online — " + erm_sock_path_);
}

// ── Submit evidence (Room 3) ──────────────────────────

void ErmBridge::submit_evidence(
    const std::string& session_id,
    const std::string& target_id,
    const std::vector<std::string>& items
) {
    EvidenceBundle bundle;
    bundle.bundle_id          = "EVD_"
                                + std::to_string(++bundle_counter_)
                                + "_"
                                + std::to_string(now_ms());
    bundle.session_id         = session_id;
    bundle.target_id          = target_id;
    bundle.collected_by       = "Retribution";
    bundle.collected_by_room  = room_id_;
    bundle.evidence_items     = items;
    bundle.evidence_hash      = hash_evidence(items);
    bundle.collected_at_ms    = now_ms();
    bundle.score              = 0.0f;
    bundle.score_passed       = false;

    log("Evidence submitted: " + bundle.bundle_id
        + " items:" + std::to_string(items.size()));

    // Score it via Python ERM
    EvidenceBundle scored = score_with_erm(bundle);

    // Fire callback
    if (on_scored_) on_scored_(scored);

    // If score passes — start warrant pipeline
    if (scored.score_passed) {
        process_scored_bundle(scored);
    } else {
        log("Evidence scored below threshold: "
            + std::to_string(scored.score)
            + " < "
            + std::to_string(WARRANT_SCORE_THRESHOLD),
            "SCORED");
    }
}

// ── Score → Warrant → GL → Buzzkill ──────────────────

void ErmBridge::process_scored_bundle(
    const EvidenceBundle& bundle
) {
    log("✅ SCORE PASSED: " + std::to_string(bundle.score)
        + " — requesting warrant", "PIPELINE");

    // Issue warrant (only Room 2/Judge does this)
    // Send evidence to Judge via relay
    std::ostringstream payload;
    payload << bundle.bundle_id << "|"
            << bundle.session_id << "|"
            << bundle.target_id << "|"
            << bundle.evidence_hash << "|"
            << bundle.score;

    // Room 3 sends evidence summary to Judge
    relay_.send_to(2, RelayMsgType::WARRANT,
                   "EVIDENCE_REQUEST|" + payload.str());
}

// ── Score with Python ERM ─────────────────────────────

EvidenceBundle ErmBridge::score_with_erm(
    const EvidenceBundle& raw
) {
    // Build JSON for Python ERM
    std::ostringstream json;
    json << "{"
         << "\"type\":\"SCORE_EVIDENCE\","
         << "\"bundle_id\":\"" << raw.bundle_id << "\","
         << "\"session_id\":\"" << raw.session_id << "\","
         << "\"target_id\":\"" << raw.target_id << "\","
         << "\"evidence_hash\":\"" << raw.evidence_hash << "\","
         << "\"items\":[";

    for (size_t i = 0; i < raw.evidence_items.size(); i++) {
        json << "\"" << raw.evidence_items[i] << "\"";
        if (i + 1 < raw.evidence_items.size()) json << ",";
    }
    json << "]}";

    std::string response = send_to_erm(json.str());

    EvidenceBundle scored = raw;

    // Parse score from response
    size_t pos = response.find("\"score\":");
    if (pos != std::string::npos) {
        pos += 8;
        size_t end = response.find_first_of(",}", pos);
        try {
            scored.score = std::stof(response.substr(pos, end - pos));
        } catch (...) {
            scored.score = 0.0f;
        }
    }

    scored.score_passed = scored.score >= WARRANT_SCORE_THRESHOLD;

    log("ERM scored: " + std::to_string(scored.score)
        + (scored.score_passed ? " PASS" : " FAIL"));

    return scored;
}

// ── Send to Python ERM ────────────────────────────────

std::string ErmBridge::send_to_erm(const std::string& request) {
    int fd = ::socket(AF_UNIX, SOCK_STREAM, 0);
    if (fd < 0) {
        log("Cannot reach Python ERM", "ERROR");
        return "{}";
    }

    struct sockaddr_un addr{};
    addr.sun_family = AF_UNIX;
    std::strncpy(addr.sun_path, erm_sock_path_.c_str(),
                 sizeof(addr.sun_path) - 1);

    if (::connect(fd, reinterpret_cast<struct sockaddr*>(&addr),
                  sizeof(addr)) < 0) {
        log("Python ERM unreachable", "ERROR");
        ::close(fd);
        // FAIL-CLOSED: Return failure on connection failure
        return "{\"score\":0.0,\"passed\":false}";
    }

    ::send(fd, request.c_str(), request.size(), 0);

    char buffer[4096] = {0};
    ssize_t bytes = ::recv(fd, buffer, sizeof(buffer) - 1, 0);
    ::close(fd);

    if (bytes > 0) return std::string(buffer, bytes);
    return "{}";
}

// ── Evidence hash (simple FNV-1a) ─────────────────────

std::string ErmBridge::hash_evidence(
    const std::vector<std::string>& items
) const {
    // FNV-1a — fast, deterministic, no external deps
    uint64_t hash = 14695981039346656037ULL;
    for (const auto& item : items) {
        for (char c : item) {
            hash ^= static_cast<uint64_t>(c);
            hash *= 1099511628211ULL;
        }
    }

    std::ostringstream oss;
    oss << std::hex << hash;
    return "evd_" + oss.str();
}

// ── Helpers ───────────────────────────────────────────

int64_t ErmBridge::now_ms() const {
    return std::chrono::duration_cast<std::chrono::milliseconds>(
        std::chrono::system_clock::now().time_since_epoch()
    ).count();
}

void ErmBridge::log(
    const std::string& msg,
    const std::string& level
) {
    std::cout << "[ERM_BRIDGE][R" << (int)room_id_
              << "] [" << level << "] " << msg << "\n";
}

} // namespace mesh