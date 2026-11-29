// Real PEU Adapter Implementation
// Connects to Sovereign PEU JudgeServer (Room 2 / Justice Py) via Unix socket
// Provides cryptographic Green Light verification

#include "peu/peu_adapter.hpp"
#include <sys/socket.h>
#include <sys/un.h>
#include <unistd.h>
#include <openssl/hmac.h>
#include <openssl/sha.h>
#include <cstdio>
#include <cstring>
#include <iostream>
#include <sstream>
#include <iomanip>
#include <chrono>
#include <thread>
#include <mutex>
#include <expected>
#include <nlohmann/json.hpp>

namespace peu {

// Use nlohmann/json for JSON parsing
using json = nlohmann::json;

PEUAdapterReal::PEUAdapterReal(const std::string& judge_socket_path,
                               const std::string& secret_key)
    : judge_socket_path_(judge_socket_path)
    , secret_key_(secret_key)
    , initialized_(false) {
    
    std::fprintf(stderr, "[PEU_REAL] Constructor: socket_path=%s\n", judge_socket_path_.c_str());
    
    // Test connection on construction
    int sock = socket(AF_UNIX, SOCK_STREAM, 0);
    std::fprintf(stderr, "[PEU_REAL] socket() returned %d\n", sock);
    if (sock >= 0) {
        struct sockaddr_un addr{};
        addr.sun_family = AF_UNIX;
        strncpy(addr.sun_path, judge_socket_path_.c_str(), sizeof(addr.sun_path) - 1);
        std::fprintf(stderr, "[PEU_REAL] Attempting connect to %s\n", judge_socket_path_.c_str());
        
        if (connect(sock, reinterpret_cast<struct sockaddr*>(&addr), sizeof(addr)) == 0) {
            initialized_ = true;
            close(sock);
            std::fprintf(stderr, "[PEU_REAL] Connected to JudgeServer at %s\n", judge_socket_path_.c_str());
        } else {
            int err = errno;
            close(sock);
            std::fprintf(stderr, "[PEU_REAL] JudgeServer not available at %s (errno=%d: %s)\n", 
                         judge_socket_path_.c_str(), err, strerror(err));
        }
    } else {
        std::fprintf(stderr, "[PEU_REAL] socket() failed: errno=%d\n", errno);
    }
}

PEUAdapterReal::~PEUAdapterReal() {
    shutdown();
}

std::string PEUAdapterReal::hmac_sha256(const std::string& data) const {
    unsigned char hash[SHA256_DIGEST_LENGTH];
    HMAC(EVP_sha256(),
         secret_key_.data(), secret_key_.size(),
         reinterpret_cast<const unsigned char*>(data.data()), data.size(),
         hash, nullptr);
    
    std::stringstream ss;
    ss << std::hex << std::setfill('0');
    for (int i = 0; i < SHA256_DIGEST_LENGTH; ++i) {
        ss << std::setw(2) << static_cast<int>(hash[i]);
    }
    return ss.str();
}

std::expected<RulingGrant, PEUResult> PEUAdapterReal::send_ruling_request(const std::string& json_request) const {
    int sock = socket(AF_UNIX, SOCK_STREAM, 0);
    if (sock < 0) {
        return std::unexpected(PEUResult::UNAVAILABLE);
    }
    
    struct sockaddr_un addr{};
    addr.sun_family = AF_UNIX;
    strncpy(addr.sun_path, judge_socket_path_.c_str(), sizeof(addr.sun_path) - 1);
    
    // Set connection timeout
    struct timeval timeout{};
    timeout.tv_sec = 5;
    timeout.tv_usec = 0;
    setsockopt(sock, SOL_SOCKET, SO_RCVTIMEO, &timeout, sizeof(timeout));
    setsockopt(sock, SOL_SOCKET, SO_SNDTIMEO, &timeout, sizeof(timeout));
    
    if (connect(sock, reinterpret_cast<struct sockaddr*>(&addr), sizeof(addr)) != 0) {
        close(sock);
        return std::unexpected(PEUResult::UNAVAILABLE);
    }
    
    // Send request
    std::string request = json_request + "\n";
    if (send(sock, request.data(), request.size(), 0) < 0) {
        close(sock);
        return std::unexpected(PEUResult::UNAVAILABLE);
    }
    
    // Receive response
    char buffer[8192];
    ssize_t received = recv(sock, buffer, sizeof(buffer) - 1, 0);
    close(sock);
    
    if (received <= 0) {
        return std::unexpected(PEUResult::UNAVAILABLE);
    }
    
    buffer[received] = '\0';
    std::string response(buffer);
    
    try {
        auto json_response = json::parse(response);
        
        // Check for error
        if (json_response.contains("error")) {
            std::fprintf(stderr, "[PEU_REAL] JudgeServer error: %s\n", json_response["error"].get<std::string>().c_str());
            return std::unexpected(PEUResult::INVALID);
        }
        
        RulingGrant ruling;
        ruling.ruling_id = json_response.value("ruling_id", "");
        ruling.session_id = json_response.value("session_id", "");
        ruling.user_id = json_response.value("user_id", "");
        ruling.coin_verified = json_response.value("coin_verified", false);
        ruling.flex_verified = json_response.value("flex_verified", false);
        ruling.factors_complete = json_response.value("factors_complete", false);
        ruling.signature = json_response.value("signature", "");
        ruling.issued_at = json_response.value("issued_at", 0ULL);
        ruling.expires_at = json_response.value("expires_at", 0ULL);
        ruling.issued_by = json_response.value("issued_by", "");
        ruling.room = json_response.value("room", 0);
        
        return ruling;
    } catch (const std::exception& e) {
        std::fprintf(stderr, "[PEU_REAL] JSON parse error: %s\n", e.what());
        return std::unexpected(PEUResult::INVALID);
    }
}

bool PEUAdapterReal::verify_ruling_signature(const RulingGrant& ruling) const {
    // Verify: HMAC(ruling_id:session_id:coin_valid:flex_valid:issued_at, secret_key) == signature
    std::string msg = ruling.ruling_id + ":" + 
                      ruling.session_id + ":" + 
                      (ruling.coin_verified ? "true" : "false") + ":" + 
                      (ruling.flex_verified ? "true" : "false") + ":" + 
                      std::to_string(ruling.issued_at);
    
    std::string expected_sig = hmac_sha256(msg);
    return expected_sig == ruling.signature;
}

std::expected<RulingGrant, PEUResult> PEUAdapterReal::request_ruling(
    const std::string& operation,
    const std::string& session_id,
    const std::string& user_id,
    const std::string& payload_hash,
    const TokenBundle& tokens) {
    
    std::lock_guard<std::mutex> lock(mutex_);
    
    if (!initialized_) {
        return std::unexpected(PEUResult::UNAVAILABLE);
    }
    
    if (tokens.undisputed_token.empty() || tokens.flex_token.empty()) {
        return std::unexpected(PEUResult::INVALID);
    }
    
    // Build request
    json request;
    request["type"] = "RULING_REQUEST";
    request["session_id"] = session_id;
    request["user_id"] = user_id;
    request["operation"] = operation;
    request["payload_hash"] = payload_hash;
    request["request_id"] = "REQ_" + std::to_string(
        std::chrono::duration_cast<std::chrono::milliseconds>(
            std::chrono::steady_clock::now().time_since_epoch()).count());
    
    request["undisputed"]["token"] = tokens.undisputed_token;
    request["undisputed"]["signature"] = tokens.undisputed_signature;
    request["undisputed"]["expires_at"] = tokens.undisputed_expires;
    
    request["flex"]["token"] = tokens.flex_token;
    request["flex"]["signature"] = tokens.flex_signature;
    request["flex"]["expires_at"] = tokens.flex_expires;
    
    std::string json_request = request.dump();
    
    std::fprintf(stderr, "[PEU_REAL] Requesting ruling for operation: %s\n", operation.c_str());
    
    return send_ruling_request(json_request);
}

PEUResult PEUAdapterReal::verify_ruling(const RulingGrant& ruling, const std::string& expected_payload_hash) {
    // Check factors complete
    if (!ruling.factors_complete || !ruling.coin_verified || !ruling.flex_verified) {
        std::fprintf(stderr, "[PEU_REAL] Ruling factors incomplete: coin=%d flex=%d complete=%d\n",
                     ruling.coin_verified, ruling.flex_verified, ruling.factors_complete);
        return PEUResult::DENIED;
    }
    
    // Verify signature
    if (!verify_ruling_signature(ruling)) {
        std::fprintf(stderr, "[PEU_REAL] Ruling signature verification FAILED\n");
        return PEUResult::INVALID;
    }
    
    // Check expiry
    auto now_ms = std::chrono::duration_cast<std::chrono::milliseconds>(
        std::chrono::system_clock::now().time_since_epoch()).count();
    if (now_ms >= static_cast<long long>(ruling.expires_at)) {
        std::fprintf(stderr, "[PEU_REAL] Ruling EXPIRED\n");
        return PEUResult::EXPIRED;
    }
    
    // Check issuer
    if (ruling.issued_by != "Judge" || ruling.room != 2) {
        std::fprintf(stderr, "[PEU_REAL] Invalid issuer: %s room %d\n", ruling.issued_by.c_str(), ruling.room);
        return PEUResult::INVALID;
    }
    
    std::fprintf(stderr, "[PEU_REAL] Ruling VERIFIED: %s\n", ruling.ruling_id.c_str());
    return PEUResult::AUTHORIZED;
}

bool PEUAdapterReal::request_green_light(const std::string& operation, const std::string& justification) {
    // This is the STUB interface - for real integration use request_ruling + verify_ruling
    // For backward compatibility, we attempt a real ruling if tokens are set
    std::lock_guard<std::mutex> lock(mutex_);
    
    if (!initialized_) {
        std::fprintf(stderr, "[PEU_REAL] Green Light request denied: not initialized\n");
        return false;
    }
    
    if (tokens_.undisputed_token.empty() || tokens_.flex_token.empty()) {
        std::fprintf(stderr, "[PEU_REAL] Green Light request denied: tokens not set\n");
        return false;
    }
    
    // Generate payload hash from justification
    std::string payload_hash = hmac_sha256(operation + ":" + justification);
    
    // Use a default session/user for backward compatibility
    std::string session_id = "session_" + std::to_string(
        std::chrono::duration_cast<std::chrono::milliseconds>(
            std::chrono::steady_clock::now().time_since_epoch()).count());
    std::string user_id = "operator";
    
    auto ruling_result = this->request_ruling(operation, session_id, user_id, payload_hash, tokens_);
    if (!ruling_result) {
        std::fprintf(stderr, "[PEU_REAL] Green Light request failed: %d\n", static_cast<int>(ruling_result.error()));
        return false;
    }
    
    auto verify_result = verify_ruling(*ruling_result, payload_hash);
    if (verify_result == PEUResult::AUTHORIZED) {
        std::fprintf(stderr, "[PEU_REAL] Green Light GRANTED for: %s (Room 2)\n", operation.c_str());
        return true;
    }
    
    std::fprintf(stderr, "[PEU_REAL] Green Light DENIED for: %s (result: %d)\n", operation.c_str(), static_cast<int>(verify_result));
    return false;
}

void PEUAdapterReal::set_tokens(const TokenBundle& tokens) {
    std::lock_guard<std::mutex> lock(mutex_);
    tokens_ = tokens;
}

void PEUAdapterReal::set_secret_key(const std::string& key) {
    std::lock_guard<std::mutex> lock(mutex_);
    secret_key_ = key;
}

bool PEUAdapterReal::is_connected() const {
    std::lock_guard<std::mutex> lock(mutex_);
    return initialized_;
}

// Stubbed methods for interface compatibility
bool PEUAdapterReal::authenticate_operator(const std::string& credentials) {
    (void)credentials;
    return false; // Use operator_auth for authentication
}

bool PEUAdapterReal::validate_undisputed_token(const std::string& token) {
    (void)token;
    return false; // Validation happens in JudgeServer
}

bool PEUAdapterReal::validate_flex_token(const std::string& token) {
    (void)token;
    return false; // Validation happens in JudgeServer
}

bool PEUAdapterReal::report_incident(uint8_t sector_id, const std::string& incident_type, const std::string& evidence) {
    (void)sector_id; (void)incident_type; (void)evidence;
    return false; // Not implemented
}

bool PEUAdapterReal::request_warrant(const std::string& target, const std::string& evidence) {
    (void)target; (void)evidence;
    return false; // Not implemented
}

bool PEUAdapterReal::verify_warrant(const std::string& warrant_id) {
    (void)warrant_id;
    return false; // Not implemented
}

bool PEUAdapterReal::trigger_buzzkill(const std::string& target, const std::string& reason) {
    (void)target; (void)reason;
    return false; // Not implemented
}

bool PEUAdapterReal::check_buzzkill_status(const std::string& target) {
    (void)target;
    return false; // Not implemented
}

bool PEUAdapterReal::send_to_room(uint8_t room_id, const std::string& message) {
    (void)room_id; (void)message;
    return false; // Not implemented
}

bool PEUAdapterReal::broadcast_alarm(const std::string& message) {
    (void)message;
    return false; // Not implemented
}

bool PEUAdapterReal::get_sector_status(uint8_t sector_id, std::string& status) {
    (void)sector_id;
    status = "UNKNOWN";
    return false; // Not implemented
}

bool PEUAdapterReal::is_sector_healthy(uint8_t sector_id) {
    (void)sector_id;
    return false; // Not implemented
}

bool PEUAdapterReal::initiate_scramble_boot() {
    return false; // Not implemented
}

bool PEUAdapterReal::verify_boot_integrity() {
    return false; // Not implemented
}

void PEUAdapterReal::shutdown() {
    // Nothing to clean up for socket-based adapter
}

bool PEUAdapterReal::check_fuel_level(uint8_t sector_id) {
    (void)sector_id;
    return true; // Assume sufficient
}

bool PEUAdapterReal::consume_fuel(uint8_t sector_id, uint64_t amount) {
    (void)sector_id; (void)amount;
    return true; // Stubbed
}

uint64_t PEUAdapterReal::get_fuel_level(uint8_t sector_id) {
    (void)sector_id;
    return 300; // Stubbed
}

// Factory functions
std::unique_ptr<PEUAdapterReal> create_peu_adapter_real(
    const std::string& judge_socket_path,
    const std::string& secret_key) {
    std::fprintf(stderr, "[PEU_REAL] create_peu_adapter_real called\n");
    auto ptr = std::make_unique<PEUAdapterReal>(judge_socket_path, secret_key);
    std::fprintf(stderr, "[PEU_REAL] create_peu_adapter_real returning\n");
    return ptr;
}

std::unique_ptr<PEUAdapter> create_peu_adapter(PEUAdapterType type,
                                               const std::string& judge_socket_path,
                                               const std::string& secret_key) {
    if (type == PEUAdapterType::REAL) {
        return std::make_unique<PEUAdapterReal>(judge_socket_path, secret_key);
    }
    // For STUB, call the dedicated stub factory function
    return create_peu_adapter_stub(); // Returns STUB adapter
}

} // namespace peu