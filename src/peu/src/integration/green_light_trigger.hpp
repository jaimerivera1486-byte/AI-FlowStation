#pragma once

#include "../relay/unix_relay.hpp"
#include "../core/mesh_types.h"
#include <string>
#include <map>
#include <mutex>
#include <functional>

namespace mesh {

// Forward declarations — actual structs in mesh_types.h
struct GreenLight;
struct Warrant;

// ── What Buzzkill does when GL arrives ──
using BuzzkillCallback = std::function<void(
    const GreenLight&,
    const Warrant&
)>;

// ── What warrant handler does ──
using WarrantCallback = std::function<void(const Warrant&)>;

class GreenLightTrigger {
public:
    GreenLightTrigger(
        uint8_t          room_id,
        UnixRelay&       relay,
        BuzzkillCallback on_buzzkill,
        WarrantCallback  on_warrant
    );

    // ── Called when GL arrives on relay ──
    void on_green_light(const RelayMsg& msg);

    // ── Called when warrant arrives on relay ──
    void on_warrant(const RelayMsg& msg);

    // ── Judge issues GL (Room 2 calls this) ──
    bool issue_green_light(
        const std::string& session_id,
        const std::string& target_id,
        const std::string& action,
        const std::string& warrant_id,
        const std::string& judge_signature
    );

    // ── Judge issues warrant (Room 2 calls this) ──
    std::string issue_warrant(
        const std::string& session_id,
        const std::string& target_id,
        const std::string& target_room,
        const std::string& crime,
        const std::string& evidence_hash,
        const std::string& judge_signature
    );

    // ── Look up open warrants ──
    bool    has_warrant(const std::string& warrant_id) const;
    Warrant get_warrant(const std::string& warrant_id) const;

private:
    uint8_t          room_id_;
    UnixRelay&       relay_;
    BuzzkillCallback on_buzzkill_;
    WarrantCallback  on_warrant_;

    // Open warrants
    std::map<std::string, Warrant> warrants_;
    mutable std::mutex             warrants_lock_;

    uint32_t gl_counter_;
    uint32_t warrant_counter_;

    // ── Validation ──
    bool validate_green_light(const GreenLight& gl) const;
    bool validate_warrant(const Warrant& w) const;

    // ── Parse GL from relay payload ──
    GreenLight parse_gl(const std::string& payload) const;
    Warrant    parse_warrant(const std::string& payload) const;

    int64_t now_ms() const;
    void log(const std::string& msg,
             const std::string& level = "INFO");
};

} // namespace mesh