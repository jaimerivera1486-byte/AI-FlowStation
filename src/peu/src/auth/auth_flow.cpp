#include "auth_flow.hpp"
#include <iostream>
#include <sstream>
#include <iomanip>

namespace mesh {

// ── Token validation helpers ─────────────────────────

bool AuthUndisputedToken::valid() const {
    int64_t now = std::chrono::duration_cast<std::chrono::milliseconds>(
        std::chrono::system_clock::now().time_since_epoch()
    ).count();
    return !token_data.empty() &&
           !signature.empty() &&
           now < expires_at_ms &&
           issued_by_room == 3;
}

bool AuthFlexToken::valid() const {
    int64_t now = std::chrono::duration_cast<std::chrono::milliseconds>(
        std::chrono::system_clock::now().time_since_epoch()
    ).count();
    return !token_data.empty() &&
           !signature.empty() &&
           now < expires_at_ms &&
           issued_by_room == 4;
}

bool AuthJudgeRuling::valid() const {
    int64_t now = std::chrono::duration_cast<std::chrono::milliseconds>(
        std::chrono::system_clock::now().time_since_epoch()
    ).count();
    return !ruling_id.empty() &&
           !signature.empty() &&
           now < expires_at_ms &&
           coin_verified &&
           flex_verified &&
           factors_complete;
}

bool AuthTOTPPass::valid() const {
    int64_t now = std::chrono::duration_cast<std::chrono::milliseconds>(
        std::chrono::system_clock::now().time_since_epoch()
    ).count();
    return totp_code.size() == 6 &&
           !patrol_token.empty() &&
           !signature.empty() &&
           now < expires_at_ms &&
           issued_by_room == 0;
}


// ── Constructor ───────────────────────────────────────

AuthFlow::AuthFlow(
    uint8_t    room_id,
    UnixRelay& relay
)
    : room_id_(room_id)
    , relay_(relay)
{
    log("Auth flow initialized");
}

// ── Room 1: Initiate auth ─────────────────────────────

std::string AuthFlow::request_auth(
    const std::string& user_id,
    const std::string& email,
    const std::string& location_hint
) {
    std::string session_id = "sess_" + std::to_string(now_ms());

    AuthRequest req;
    req.session_id    = session_id;
    req.user_id       = user_id;
    req.email         = email;
    req.location_hint = location_hint;
    req.state         = AuthState::PENDING_EMAIL;
    req.created_at_ms = now_ms();

    {
        std::lock_guard<std::mutex> lock(requests_lock_);
        requests_[session_id] = req;
    }

    log("AUTH REQUEST initiated: " + session_id + " for " + user_id);

    // Send to Judge (Room 2)
    std::ostringstream payload;
    payload << session_id << "|"
            << user_id << "|"
            << email << "|"
            << location_hint;

    relay_.send_to(2, RelayMsgType::AUTH_REQUEST, payload.str());

    return session_id;
}

// ── Room 3: Email check ───────────────────────────────

void AuthFlow::handle_auth_request(const RelayMsg& msg) {
    if (room_id_ != 1 && room_id_ != 2 &&
        room_id_ != 3 && room_id_ != 4 && room_id_ != 5) {
        return; // Only rooms 1–5 handle this
    }

    std::string payload = msg.get_payload();
    std::istringstream iss(payload);
    std::string session_id, user_id, email, location, cert_data, session_data;

    std::getline(iss, session_id, '|');
    std::getline(iss, user_id, '|');
    std::getline(iss, email, '|');
    std::getline(iss, location,     '|');
    std::getline(iss, cert_data,    '|');
    std::getline(iss, session_data, '|');

    if (room_id_ == 3 && email_checker_) {
        // Room 3: Email check
        log("Checking email for session: " + session_id);
        AuthUndisputedToken token = email_checker_(email);

        // Send token back to Judge
        std::ostringstream tok_payload;
        tok_payload << session_id << "|"
                    << token.token_data << "|"
                    << token.signature << "|"
                    << token.issued_at_ms << "|"
                    << token.expires_at_ms;

        relay_.send_to(2, RelayMsgType::TOKEN_PASS, tok_payload.str());
    }

    if (room_id_ == 4 && location_checker_) {
        // Room 4: Location check
        log("Checking location for session: " + session_id);
        AuthFlexToken token = location_checker_(location);

        // Send token back to Judge
        std::ostringstream tok_payload;
        tok_payload << session_id << "|"
                    << token.token_data << "|"
                    << token.signature << "|"
                    << token.issued_at_ms << "|"
                    << token.expires_at_ms;

        relay_.send_to(2, RelayMsgType::TOKEN_PASS, tok_payload.str());
    }
    // Room 1: 3FA Certificate Check
    if (room_id_ == 1 && cert_checker_) {
        log("Checking cert for session: " + session_id);
        AuthUndisputedToken token = cert_checker_(cert_data);

        std::ostringstream tok_payload;
        tok_payload << session_id      << "|"
                    << token.token_data << "|"
                    << token.signature  << "|"
                    << token.issued_at_ms   << "|"
                    << token.expires_at_ms;

        relay_.send_to(2, RelayMsgType::TOKEN_PASS, tok_payload.str());
    }

    // Room 5: Session Integrity Check
    if (room_id_ == 5 && sit_checker_) {
        log("Checking session integrity for session: " + session_id);
        AuthFlexToken token = sit_checker_(session_data);

        std::ostringstream tok_payload;
        tok_payload << session_id      << "|"
                    << token.token_data << "|"
                    << token.signature  << "|"
                    << token.issued_at_ms   << "|"
                    << token.expires_at_ms;

        relay_.send_to(2, RelayMsgType::TOKEN_PASS, tok_payload.str());
    }

    // Judge receives both tokens and issues ruling
    // (handled by Python bridge — we'll add that next)
}

// ── Poll for result ───────────────────────────────────

bool AuthFlow::is_granted(const std::string& session_id) {
    std::lock_guard<std::mutex> lock(requests_lock_);
    auto it = requests_.find(session_id);
    return it != requests_.end() && it->second.state == AuthState::GRANTED;
}

bool AuthFlow::is_denied(const std::string& session_id) {
    std::lock_guard<std::mutex> lock(requests_lock_);
    auto it = requests_.find(session_id);
    return it != requests_.end() && it->second.state == AuthState::DENIED;
}

AuthTOTPPass AuthFlow::get_totp_pass(const std::string& session_id) {
    std::lock_guard<std::mutex> lock(requests_lock_);
    auto it = requests_.find(session_id);
    if (it != requests_.end()) {
        return it->second.totp_pass;
    }
    return AuthTOTPPass{};
}

// Recertification ───────────────────────────────────

std::string AuthFlow::recertify_token(
    const std::string& user_id,
    const std::string& reason
) {
    log("RECERTIFICATION requested for " + user_id + ": " + reason);

    // War mode flow:
    // Rooms 3+5 → Room 2 → Room 0 → Room 1
    std::string session_id = "recert_" + std::to_string(now_ms());

    std::ostringstream payload;
    payload << session_id << "|"
            << user_id << "|"
            << reason;

    relay_.send_to(2, RelayMsgType::CERTIFY_REQ, payload.str());

    return session_id;
}

// Helpers ───────────────────────────────────────────

int64_t AuthFlow::now_ms() const {
    return std::chrono::duration_cast<std::chrono::milliseconds>(
        std::chrono::system_clock::now().time_since_epoch()
    ).count();
}

void AuthFlow::log(
    const std::string& msg,
    const std::string& level
) {
    std::cout << "[AUTH][R" << (int)room_id_ << "] ["
              << level << "] " << msg << "\n";
}

} // namespace mesh