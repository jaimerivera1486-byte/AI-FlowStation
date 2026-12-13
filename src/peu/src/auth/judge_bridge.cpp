#include "judge_bridge.hpp"
#include <sys/socket.h>
#include <sys/un.h>
#include <unistd.h>
#include <iostream>
#include <sstream>
#include <cstring>

namespace mesh {

JudgeBridge::JudgeBridge(
    UnixRelay& relay,
    const std::string& judge_sock_path
)
    : relay_(relay)
    , judge_sock_path_(judge_sock_path)
{
    log("Judge bridge initialized — " + judge_sock_path_);
}

// JSON string extractor — handles "key": "value" and "key":"value"
static std::string json_str(const std::string& json,
                             const std::string& key)
{
    // Search for  "key":  (with optional space)
    std::string needle = "\"" + key + "\":";
    size_t pos = json.find(needle);
    if (pos == std::string::npos) return "";
    pos += needle.size();
    // Skip optional whitespace
    while (pos < json.size() && json[pos] == ' ') ++pos;
    if (pos >= json.size() || json[pos] != '"') return "";
    ++pos; // skip opening quote
    size_t end = json.find('"', pos);
    if (end == std::string::npos) return "";
    return json.substr(pos, end - pos);
}

// JSON bool extractor
static bool json_bool(const std::string& json,
                       const std::string& key)
{
    std::string needle = "\"" + key + "\":";
    size_t pos = json.find(needle);
    if (pos == std::string::npos) return false;
    pos += needle.size();
    while (pos < json.size() && json[pos] == ' ') ++pos;
    return json.substr(pos, 4) == "true";
}

// JSON int64 extractor
static int64_t json_int64(const std::string& json,
                           const std::string& key)
{
    std::string needle = "\"" + key + "\":";
    size_t pos = json.find(needle);
    if (pos == std::string::npos) return 0;
    pos += needle.size();
    while (pos < json.size() && json[pos] == ' ') ++pos;
    size_t end = json.find_first_of(",}", pos);
    if (end == std::string::npos) return 0;
    try { return std::stoll(json.substr(pos, end - pos)); }
    catch (...) { return 0; }
}

// Request ruling from Python Judge ──────────────────

AuthJudgeRuling JudgeBridge::request_ruling(
    const std::string& session_id,
    const AuthUndisputedToken& undisputed,
    const AuthFlexToken& flex
) {
    log("Requesting ruling for session: " + session_id);

    std::ostringstream json;
    json << "{"
         << "\"type\":\"RULING_REQUEST\","
         << "\"session_id\":\"" << session_id << "\","
         << "\"user_id\":\"test_user\","
         << "\"undisputed\":{"
         << "\"token\":\"" << undisputed.token_data << "\","
         << "\"signature\":\"" << undisputed.signature << "\","
         << "\"issued_at\":" << undisputed.issued_at_ms << ","
         << "\"expires_at\":" << undisputed.expires_at_ms
         << "},"
         << "\"flex\":{"
         << "\"token\":\"" << flex.token_data << "\","
         << "\"signature\":\"" << flex.signature << "\","
         << "\"issued_at\":" << flex.issued_at_ms << ","
         << "\"expires_at\":" << flex.expires_at_ms
         << "}"
         << "}";

    std::string response = send_to_python(json.str());

    if (response == "{}" || response.empty()) {
        log("Empty response from Judge", "ERROR");
        return AuthJudgeRuling{};
    }

    AuthJudgeRuling ruling;
    ruling.session_id       = session_id;
    ruling.ruling_id        = json_str(response,  "ruling_id");
    ruling.user_id          = json_str(response,  "user_id");
    ruling.signature        = json_str(response,  "signature");
    ruling.coin_verified    = json_bool(response, "coin_verified");
    ruling.flex_verified    = json_bool(response, "flex_verified");
    ruling.factors_complete = json_bool(response, "factors_complete");
    ruling.issued_at_ms     = json_int64(response,"issued_at");
    ruling.expires_at_ms    = json_int64(response,"expires_at");

    // Fallback timestamps if missing
    if (ruling.issued_at_ms == 0) {
        ruling.issued_at_ms  = std::chrono::duration_cast<std::chrono::milliseconds>(
            std::chrono::system_clock::now().time_since_epoch()).count();
        ruling.expires_at_ms = ruling.issued_at_ms + 3600000;
    }

    log("Ruling received: " + ruling.ruling_id
        + (ruling.factors_complete ? " [COMPLETE]" : " [INCOMPLETE]"));

    return ruling;
}

// Send to Python Judge ──────────────────────────────

std::string JudgeBridge::send_to_python(const std::string& request) {
    int fd = ::socket(AF_UNIX, SOCK_STREAM, 0);
    if (fd < 0) {
        log("Failed to create socket", "ERROR");
        return "{}";
    }

    struct sockaddr_un addr{};
    addr.sun_family = AF_UNIX;
    std::strncpy(addr.sun_path, judge_sock_path_.c_str(),
                 sizeof(addr.sun_path) - 1);

    if (::connect(fd, reinterpret_cast<struct sockaddr*>(&addr),
                  sizeof(addr)) < 0) {
        log("Python Judge unreachable", "ERROR");
        ::close(fd);
        return "{}";
    }

    ::send(fd, request.c_str(), request.size(), 0);

    char buffer[8192] = {0};
    ssize_t bytes = ::recv(fd, buffer, sizeof(buffer) - 1, 0);
    ::close(fd);

    return (bytes > 0) ? std::string(buffer, bytes) : "{}";
}

// PING — sends real JSON so server doesn't crash ────

bool JudgeBridge::judge_alive() {
    std::string response = send_to_python("{\"type\":\"PING\"}");
    return response.find("alive") != std::string::npos;
}

void JudgeBridge::log(const std::string& msg,
                      const std::string& level) {
    std::cout << "[JUDGE_BRIDGE] [" << level << "] " << msg << "\n";
}

} // namespace mesh