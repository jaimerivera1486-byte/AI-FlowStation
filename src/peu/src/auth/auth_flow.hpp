#pragma once

#include "../relay/unix_relay.hpp"
#include "../core/mesh_types.h"
#include <string>
#include <map>
#include <mutex>
#include <functional>
#include <chrono>
#include <cstdint>

// ════════════════════════════════════════════════════════
// 3FA AUTHENTICATION FLOW
//
// NORMAL FLOW:
//   User → Room 1 (TOTP request)
//        → Room 2 (Judge)
//             ├─ Room 3: Email check → Undisputed Token
//             └─ Room 4: Location check → Flex Token
//        → Room 2: Both verified → Ruling issued
//        → Room 0: Issues TOTP pass + patrol 3FA token
//        → Room 1: ACCESS GRANTED
//
// ACCOUNT TAKEOVER / TOKEN THEFT:
//   Alarm → WAR MODE IMMEDIATE
//        → Room 1: SHUTS DOWN (door closed)
//        → Room 3: LEADS recertification
//        → Room 4: WATCHES for re-entry
//        → Room 5: SIT ready to assist
//        → Rooms 3+5 request new token → Room 2
//        → Room 0: Issues new token
//        → Room 1: Comes back online
//        → WAR STOPS (asset secured)
// ════════════════════════════════════════════════════════

namespace mesh {

// ── 3FA request states ──
enum class AuthState : uint8_t {
    PENDING_EMAIL    = 0x01,
    PENDING_LOCATION = 0x02,
    PENDING_JUDGE    = 0x03,
    PENDING_FUEL     = 0x04,
    GRANTED          = 0x05,
    DENIED           = 0x06,
    TIMEOUT          = 0x07,
};

// ── Token types in the 3FA flow (Auth-layer, JSON-serializable) ──
// These are distinct from the internal mesh::FlexToken / mesh::JudgeRuling

struct AuthUndisputedToken {
    std::string token_data;
    std::string signature;
    int64_t     issued_at_ms;
    int64_t     expires_at_ms;
    uint8_t     issued_by_room;  // Room 3
    bool        valid() const;
};

struct AuthFlexToken {
    std::string token_data;
    std::string signature;
    int64_t     issued_at_ms;
    int64_t     expires_at_ms;
    uint8_t     issued_by_room;  // Room 4
    bool        valid() const;
};

struct AuthJudgeRuling {
    std::string ruling_id;
    std::string session_id;
    std::string user_id;
    std::string signature;
    int64_t     issued_at_ms;
    int64_t     expires_at_ms;
    bool        coin_verified;
    bool        flex_verified;
    bool        factors_complete;
    bool        valid() const;
};

struct AuthTOTPPass {
    std::string totp_code;       // 6-digit code
    std::string patrol_token;    // 3FA patrol token
    std::string signature;
    int64_t     issued_at_ms;
    int64_t     expires_at_ms;
    uint8_t     issued_by_room;  // Room 0
    bool        valid() const;
};

// ── Auth request tracking ──
struct AuthRequest {
    std::string         session_id;
    std::string         user_id;
    std::string         email;
    std::string         location_hint;
    AuthState           state;
    int64_t             created_at_ms;
    
    AuthUndisputedToken undisputed;
    AuthFlexToken       flex;
    AuthJudgeRuling     ruling;
    AuthTOTPPass        totp_pass;
};

// ── Callbacks for each room's role ──
using EmailCheckCallback    = std::function<AuthUndisputedToken(const std::string& email)>;
using LocationCheckCallback = std::function<AuthFlexToken(const std::string& location)>;
using JudgeRulingCallback   = std::function<AuthJudgeRuling(const AuthUndisputedToken&, const AuthFlexToken&)>;
using FuelIssueCallback     = std::function<AuthTOTPPass(const AuthJudgeRuling&)>;
using CertCheckCallback     = std::function<AuthUndisputedToken(const std::string& cert_data)>;
using SitCheckCallback      = std::function<AuthFlexToken(const std::string& session_data)>;

// ═════════════════════════════════════════════════════════
// AuthFlow — runs on each room, handles its part
// ════════════════════════════════════════════════════════
class AuthFlow {
public:
    AuthFlow(
        uint8_t      room_id,
        UnixRelay&   relay
    );

    // Room 1: Initiate auth request
    std::string request_auth(
        const std::string& user_id,
        const std::string& email,
        const std::string& location_hint
    );

    // Room 3: Email check handler
    void set_email_checker(std::function<AuthUndisputedToken(const std::string& email)> cb) {
        email_checker_ = cb;
    }

    // Room 4: Location check handler
    void set_location_checker(std::function<AuthFlexToken(const std::string& location)> cb) {
        location_checker_ = cb;
    }

    // Room 5: Session integrity check handler
    void set_sit_checker(std::function<AuthFlexToken(const std::string& session_data)> cb) {
        sit_checker_ = cb;
    }

    // Room 1: Cert check handler
    void set_cert_checker(std::function<AuthUndisputedToken(const std::string& cert_data)> cb) {
        cert_checker_ = cb;
    }

    // Room 2: Judge ruling handler
    void set_judge_ruling(std::function<AuthJudgeRuling(const AuthUndisputedToken&, const AuthFlexToken&)> cb) {
        judge_ruling_ = cb;
    }

    // Room 0: Fuel TOTP issuer
    void set_fuel_issuer(std::function<AuthTOTPPass(const AuthJudgeRuling&)> cb) {
        fuel_issuer_ = cb;
    }

    // Poll for result (Room 1 waits for this)
    bool is_granted(const std::string& session_id);
    bool is_denied(const std::string& session_id);
    AuthTOTPPass get_totp_pass(const std::string& session_id);

    // Recertification (war mode recovery)
    std::string recertify_token(
        const std::string& user_id,
        const std::string& reason
    );

private:
    uint8_t      room_id_;
    UnixRelay&   relay_;

    std::map<std::string, AuthRequest> requests_;
    std::mutex                         requests_lock_;

    std::function<AuthUndisputedToken(const std::string& email)>       email_checker_;
    std::function<AuthFlexToken(const std::string& location)>          location_checker_;
    std::function<AuthUndisputedToken(const std::string& cert_data)>   cert_checker_;
    std::function<AuthFlexToken(const std::string& session_data)>      sit_checker_;
    std::function<AuthJudgeRuling(const AuthUndisputedToken&, const AuthFlexToken&)> judge_ruling_;
    std::function<AuthTOTPPass(const AuthJudgeRuling&)>                fuel_issuer_;

public:
    // Public relay message handler — called by UnixRelay callback
    void handle_auth_request(const RelayMsg& msg);

private:
    // Internal handlers
    void handle_undisputed_token(const RelayMsg& msg);
    void handle_flex_token(const RelayMsg& msg);
    void handle_judge_ruling(const RelayMsg& msg);
    void handle_totp_pass(const RelayMsg& msg);

    // Timeout cleanup
    void cleanup_expired();

    int64_t now_ms() const;
    void log(const std::string& msg, const std::string& level = "INFO");
};

} // namespace mesh