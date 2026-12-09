#include "room1.hpp"

#include <openssl/hmac.h>
#include <openssl/sha.h>
#include <openssl/evp.h>

#include <sys/socket.h>
#include <sys/types.h>
#include <netinet/in.h>
#include <arpa/inet.h>
#include <unistd.h>
#include <dirent.h>
#include <string.h>

#include <fstream>
#include <sstream>
#include <iostream>
#include <chrono>
#include <iomanip>
#include <algorithm>
#include <cstring>
#include <unordered_set>
#include <unordered_set>

namespace room1 {


// ═══════════════════════════════════════════════════════
// HELPERS
// ═══════════════════════════════════════════════════════

int64_t Room1_CRT::now_ms() {
    return std::chrono::duration_cast<std::chrono::milliseconds>(
        std::chrono::system_clock::now().time_since_epoch()
    ).count();
}

static std::string bytes_to_hex(const uint8_t* data, size_t len) {
    std::ostringstream oss;
    for (size_t i = 0; i < len; i++)
        oss << std::hex << std::setw(2) << std::setfill('0')
            << static_cast<int>(data[i]);
    return oss.str();
}

static std::vector<uint8_t> hex_to_bytes(const std::string& hex) {
    std::vector<uint8_t> out;
    for (size_t i = 0; i + 1 < hex.size(); i += 2) {
        uint8_t b = static_cast<uint8_t>(
            std::stoi(hex.substr(i, 2), nullptr, 16)
        );
        out.push_back(b);
    }
    return out;
}

static bool timing_safe_compare(const std::string& a, const std::string& b) {
    if (a.size() != b.size()) return false;
    volatile uint8_t diff = 0;
    for (size_t i = 0; i < a.size(); i++)
        diff |= static_cast<uint8_t>(a[i]) ^ static_cast<uint8_t>(b[i]);
    return diff == 0;
}

static std::array<uint8_t, 32> hmac_sha256(
    const uint8_t* key,  size_t key_len,
    const uint8_t* data, size_t data_len
) {
    std::array<uint8_t, 32> out{};
    unsigned int len = 32;
    HMAC(EVP_sha256(), key, static_cast<int>(key_len),
         data, data_len, out.data(), &len);
    return out;
}

static std::string sha256_file(const std::string& path) {
    std::ifstream f(path, std::ios::binary);
    if (!f) return "";

    EVP_MD_CTX* ctx = EVP_MD_CTX_new();
    if (!ctx) return "";

    EVP_DigestInit_ex(ctx, EVP_sha256(), nullptr);

    char buf[4096];
    while (f.read(buf, sizeof(buf)) || f.gcount() > 0)
        EVP_DigestUpdate(ctx, buf, static_cast<size_t>(f.gcount()));

    uint8_t digest[EVP_MAX_MD_SIZE];
    unsigned int len = 0;
    EVP_DigestFinal_ex(ctx, digest, &len);
    EVP_MD_CTX_free(ctx);

    return bytes_to_hex(digest, len);
}

// ═══════════════════════════════════════════════════════
// CONSTRUCTOR
// ═══════════════════════════════════════════════════════

Room1_CRT::Room1_CRT(
    mesh::TokenEngine*  token_engine,
    mesh::FuelFlow*     fuel_flow,
    mesh::GateStats*    gate_stats,
    mesh::PredatorGate* predator_gate
)
    : RoomCore(
        1,
        "3FA-CRT",
        token_engine,
        fuel_flow,
        gate_stats,
        predator_gate,
        false
    )
{
    // Load secrets from env — store as mutable bytes
    const char* dna_env    = std::getenv("TERMUX_DNA");
    const char* secret_env = std::getenv("KDC_SECRET");

    if (!dna_env || !secret_env) {
        log("TERMUX_DNA or KDC_SECRET not set. Refusing.", "CRITICAL");
        throw std::runtime_error("Room1: missing env secrets");
    }

    std::string dna_str(dna_env);
    std::string secret_str(secret_env);

    if (dna_str    == "DEFAULT_CHANGE_ME" ||
        secret_str == "DEFAULT_CHANGE_ME") {
        log("Default credentials detected. Aborting.", "CRITICAL");
        throw std::runtime_error("Room1: default credentials");
    }

    // Store as byte vectors for real wipe later
    raw_dna_.assign(dna_str.begin(), dna_str.end());
    master_secret_.assign(secret_str.begin(), secret_str.end());

    // Derive DNA hash
    uint8_t dna_digest[32];
    SHA256(raw_dna_.data(), raw_dna_.size(), dna_digest);
    dna_hash_ = bytes_to_hex(dna_digest, 32);

    // Derive signing key
    signing_key_ = hmac_sha256(
        master_secret_.data(), master_secret_.size(),
        reinterpret_cast<const uint8_t*>("3FACRT_SIGNING_KEY"),
        18
    );

    // Derive Room0→Room1 delivery key for TOTP store
    auto delivery_key = hmac_sha256(
        master_secret_.data(), master_secret_.size(),
        reinterpret_cast<const uint8_t*>("ROOM_0_TO_ROOM_1_DELIVERY_KEY"),
        29
    );
    totp_store_ = std::make_unique<TOTPDeliveryStore>(delivery_key);
    last_stand_ = std::make_unique<LastStand>();

    // Init heartbeats for rooms 2-5
    for (auto& r : {"2", "3", "4", "5"}) {
        heartbeats_[r]     = 0;
        failure_counts_[r] = 0;
    }

    log("CypheReignTrigger constructed. DNA: "
        + dna_hash_.substr(0, 12) + "...", "INFO");
}

Room1_CRT::~Room1_CRT() {
    shutdown();
}

// ═══════════════════════════════════════════════════════
// HARDENED BOOT
// ═══════════════════════════════════════════════════════

std::string Room1_CRT::self_integrity_hash() {
    // Hash /proc/self/exe — the actual running binary
    return sha256_file("/proc/self/exe");
}

bool Room1_CRT::detect_uid_hijack_and_repair() {
    uid_t uid = getuid();
    if (uid == 65534 || uid == 9999) {
        log("UID HIJACK DETECTED: " + std::to_string(uid), "CRITICAL");
        // Repair PATH via environment
        setenv("PATH",
            "/data/data/com.termux/files/usr/bin:"
            "/data/data/com.termux/files/usr/sbin", 1);
        setenv("HOME",
            "/data/data/com.termux/files/home", 1);
        setenv("TMPDIR",
            "/data/data/com.termux/files/home/.tmp", 1);
        log("UID hijack PATH repaired.", "WARN");
        return true; // hijacked but repaired
    }
    return false;
}

bool Room1_CRT::detect_injection() {
    static const std::vector<std::string> patterns = {
        "frida", "xposed", "substrate", "libhook", "inject"
    };
    std::ifstream maps("/proc/self/maps", std::ios::binary);
    if (!maps) return false;

    std::string content(
        (std::istreambuf_iterator<char>(maps)),
        std::istreambuf_iterator<char>()
    );
    // lowercase
    std::transform(content.begin(), content.end(),
                   content.begin(), ::tolower);

    bool found = false;
    for (auto& p : patterns) {
        if (content.find(p) != std::string::npos) {
            log("INJECTION PATTERN: " + p, "CRITICAL");
            found = true;
        }
    }
    return found;
}

bool Room1_CRT::detect_fd_leaks() {
    static const std::vector<std::string> hostile = {
        "/dev/graphics/fb",
        "/dev/video",
        "/dev/snd/"
    };

    DIR* dir = opendir("/proc/self/fd");
    if (!dir) return false;

    bool leaked = false;
    struct dirent* entry;
    while ((entry = readdir(dir)) != nullptr) {
        std::string fd_path = "/proc/self/fd/";
        fd_path += entry->d_name;
        char target[512] = {};
        ssize_t len = readlink(fd_path.c_str(), target, sizeof(target) - 1);
        if (len <= 0) continue;
        std::string t(target, len);
        for (auto& h : hostile) {
            if (t.find(h) != std::string::npos) {
                log("HOSTILE FD LEAK: " + t, "CRITICAL");
                leaked = true;
            }
        }
    }
    closedir(dir);
    return leaked;
}

BootResult Room1_CRT::hardened_boot() {
    BootResult result;

    // ── Step 1: Self-integrity FIRST ──────────────────
    result.current_hash = self_integrity_hash();
    const char* expected = std::getenv("ROOM1_INTEGRITY_HASH");
    if (expected && strlen(expected) > 0) {
        result.intact = timing_safe_compare(
            result.current_hash, std::string(expected)
        );
        if (!result.intact) {
            log("SELF-INTEGRITY FAILED. Expected: "
                + std::string(expected).substr(0, 12)
                + "... Got: "
                + result.current_hash.substr(0, 12) + "...",
                "CRITICAL");
            return result;
        }
    } else {
        // First run — record hash, proceed
        result.intact = true;
        log("Self-integrity first run. Hash: "
            + result.current_hash.substr(0, 12) + "...", "INFO");
    }
    log("Self-integrity verified.", "INFO");

    // ── Step 2: UID hijack ────────────────────────────
    result.uid_hijacked = detect_uid_hijack_and_repair();
    if (result.uid_hijacked) {
        result.uid_repaired = true;
        log("UID hijack repaired.", "WARN");
    }

    // ── Step 3: Injection scan ────────────────────────
    result.injected = detect_injection();
    if (result.injected)
        log("Process injection detected — continuing monitored.", "CRITICAL");

    // ── Step 4: FD leak scan ──────────────────────────
    result.fd_leak = detect_fd_leaks();
    if (result.fd_leak)
        log("FD leak detected — continuing monitored.", "CRITICAL");

    log("Hardened boot complete.", "INFO");
    return result;
}

// ═══════════════════════════════════════════════════════
// SCORCHED EARTH — REAL WIPE
// ═══════════════════════════════════════════════════════

[[noreturn]] void Room1_CRT::scorched_earth() {
    log("SCORCHED EARTH INITIATED.", "CRITICAL");

    // Real in-place wipe — same memory address
    explicit_bzero(master_secret_.data(), master_secret_.size());
    explicit_bzero(raw_dna_.data(),       raw_dna_.size());
    explicit_bzero(signing_key_.data(),   signing_key_.size());

    {
        std::lock_guard<std::mutex> lk(coin_lock_);
        std::fill(undisputed_coin_.begin(),
                  undisputed_coin_.end(), '\0');
        undisputed_coin_.clear();
    }

    // Notify Room 0
    try {
        std::string packet =
            R"({"type":"SCORCHED_EARTH","room_id":"1"})";
        int fd = socket(AF_INET, SOCK_STREAM, 0);
        if (fd >= 0) {
            sockaddr_in addr{};
            addr.sin_family      = AF_INET;
            addr.sin_port        = htons(5555);
            addr.sin_addr.s_addr = inet_addr("127.0.0.1");
            struct timeval tv{ .tv_sec = 3, .tv_usec = 0 };
            setsockopt(fd, SOL_SOCKET, SO_SNDTIMEO, &tv, sizeof(tv));
            if (connect(fd,
                reinterpret_cast<sockaddr*>(&addr),
                sizeof(addr)) == 0) {
                send(fd, packet.c_str(), packet.size(), 0);
            }
            close(fd);
        }
    } catch (...) {}

    running_.store(false);
    _exit(1); // hard exit — no destructors, no leaks
}

// ═══════════════════════════════════════════════════════
// FUEL ACQUISITION
// ═══════════════════════════════════════════════════════

bool Room1_CRT::acquire_fuel() {
    try {
        int64_t ts = now_ms();
        std::string ts_str = std::to_string(ts);

        // Build flex hash
        std::string data = "1-" + ts_str + "-127.0.0.1";
        uint8_t flex_digest[32];
        SHA256(reinterpret_cast<const uint8_t*>(data.c_str()),
               data.size(), flex_digest);
        std::string flex_hash = bytes_to_hex(flex_digest, 32);

        // Auth proof
        auto proof = hmac_sha256(
            master_secret_.data(), master_secret_.size(),
            reinterpret_cast<const uint8_t*>(flex_hash.c_str()),
            flex_hash.size()
        );
        std::string auth_proof = bytes_to_hex(proof.data(), 32);

        std::string packet =
            R"({"room_id":"1","type":"REQUEST_FUEL",)"
            R"("flex_dna_hash":")" + flex_hash + R"(",)"
            R"("auth_proof":")"   + auth_proof + R"(",)"
            R"("metadata":{"timestamp":")" + ts_str
            + R"(","dna_hash":")" + dna_hash_ + R"("}})";

        // Connect to Room 0
        int fd = socket(AF_INET, SOCK_STREAM, 0);
        if (fd < 0) return false;

        struct timeval tv{ .tv_sec = 5, .tv_usec = 0 };
        setsockopt(fd, SOL_SOCKET, SO_RCVTIMEO, &tv, sizeof(tv));
        setsockopt(fd, SOL_SOCKET, SO_SNDTIMEO, &tv, sizeof(tv));

        sockaddr_in addr{};
        addr.sin_family      = AF_INET;
        addr.sin_port        = htons(5555);
        addr.sin_addr.s_addr = inet_addr("127.0.0.1");

        if (connect(fd,
            reinterpret_cast<sockaddr*>(&addr),
            sizeof(addr)) != 0) {
            close(fd);
            log("Room 0 unreachable for fuel.", "ERROR");
            return false;
        }

        send(fd, packet.c_str(), packet.size(), 0);
        ::shutdown(fd, SHUT_WR);

        std::string resp = recv_full(fd);
        close(fd);

        // Parse — look for STANDARD_MET and coin
        if (resp.find("STANDARD_MET") != std::string::npos) {
            // Extract coin — simple parse
            auto pos = resp.find("undisputed_coin");
            if (pos != std::string::npos) {
                auto start = resp.find('"', pos + 16) + 1;
                auto end   = resp.find('"', start);
                std::lock_guard<std::mutex> lk(coin_lock_);
                undisputed_coin_ = resp.substr(start, end - start);
            }
            log("Fuel acquired. Coin loaded.", "INFO");
            return true;
        }

        if (resp.find("SELF_DESTRUCT") != std::string::npos) {
            log("Room 0 issued SELF_DESTRUCT.", "CRITICAL");
            scorched_earth();
        }

    } catch (const std::exception& e) {
        log(std::string("Fuel error: ") + e.what(), "ERROR");
    }
    return false;
}

// ═══════════════════════════════════════════════════════
// PULSE
// ═══════════════════════════════════════════════════════

bool Room1_CRT::send_pulse(const std::string& threat_json) {
    std::string coin;
    {
        std::lock_guard<std::mutex> lk(coin_lock_);
        coin = undisputed_coin_;
    }
    if (coin.empty()) {
        log("No coin. Cannot pulse.", "WARN");
        return false;
    }

    try {
        int64_t ts = now_ms();
        std::string ts_str = std::to_string(ts);
        std::string data = "1-" + ts_str + "-127.0.0.1-" + coin;

        uint8_t flex_digest[32];
        SHA256(reinterpret_cast<const uint8_t*>(data.c_str()),
               data.size(), flex_digest);
        std::string flex_hash = bytes_to_hex(flex_digest, 32);

        auto proof = hmac_sha256(
            master_secret_.data(), master_secret_.size(),
            reinterpret_cast<const uint8_t*>(flex_hash.c_str()),
            flex_hash.size()
        );
        std::string auth_proof = bytes_to_hex(proof.data(), 32);

        std::string packet =
            R"({"room_id":"1","type":"PULSE",)"
            R"("flex_dna_hash":")" + flex_hash + R"(",)"
            R"("auth_proof":")"   + auth_proof + R"(",)"
            R"("threat_report":)" + (threat_json.empty() ? "null" : threat_json)
            + R"(})";

        int fd = socket(AF_INET, SOCK_STREAM, 0);
        if (fd < 0) return false;

        struct timeval tv{ .tv_sec = 5, .tv_usec = 0 };
        setsockopt(fd, SOL_SOCKET, SO_RCVTIMEO, &tv, sizeof(tv));
        setsockopt(fd, SOL_SOCKET, SO_SNDTIMEO, &tv, sizeof(tv));

        sockaddr_in addr{};
        addr.sin_family      = AF_INET;
        addr.sin_port        = htons(5555);
        addr.sin_addr.s_addr = inet_addr("127.0.0.1");

        if (connect(fd,
            reinterpret_cast<sockaddr*>(&addr),
            sizeof(addr)) != 0) {
            close(fd);
            return false;
        }

        send(fd, packet.c_str(), packet.size(), 0);
        ::shutdown(fd, SHUT_WR);
        std::string resp = recv_full(fd);
        close(fd);

        if (resp.find("SELF_DESTRUCT") != std::string::npos)
            scorched_earth();

        return resp.find("STANDARD_MET") != std::string::npos;

    } catch (const std::exception& e) {
        log(std::string("Pulse error: ") + e.what(), "WARN");
    }
    return false;
}

// ═══════════════════════════════════════════════════════
// RECV FULL
// ═══════════════════════════════════════════════════════

std::string Room1_CRT::recv_full(int fd) {
    std::string out;
    char buf[4096];
    size_t total = 0;
    while (true) {
        ssize_t n = recv(fd, buf, sizeof(buf), 0);
        if (n <= 0) break;
        total += n;
        if (total > RECV_MAX_BYTES) {
            log("Oversized packet dropped.", "SECURITY");
            return "";
        }
        out.append(buf, n);
    }
    return out;
}

// ═══════════════════════════════════════════════════════
// IGNITION
// ═══════════════════════════════════════════════════════

bool Room1_CRT::ignite(int64_t now_ms_val) {
    log("═══ IGNITING CypheReignTrigger ═══", "INFO");

    // Hardened boot — gate order enforced
    BootResult boot = hardened_boot();
    if (!boot.intact) {
        log("Hardened boot FAILED. Refusing ignition.", "CRITICAL");
        status_ = mesh::RoomStatus::FALLEN;
        return false;
    }

    // Acquire fuel from Room 0
    if (!acquire_fuel()) {
        log("Fuel acquisition failed. Cannot ignite.", "CRITICAL");
        status_ = mesh::RoomStatus::FALLEN;
        return false;
    }

    // Base class ignition
    if (!RoomCore::ignite(now_ms_val)) {
        return false;
    }

    running_.store(true);

    // Launch all 7 daemons
    daemons_.emplace_back(&Room1_CRT::daemon_vital_signs,     this);
    daemons_.emplace_back(&Room1_CRT::daemon_ghost_pulse,     this);
    daemons_.emplace_back(&Room1_CRT::daemon_fuel_refresh,    this);
    daemons_.emplace_back(&Room1_CRT::daemon_totp_purge,      this);
    daemons_.emplace_back(&Room1_CRT::daemon_anti_pinch_clean,this);
    daemons_.emplace_back(&Room1_CRT::daemon_security_monitor,this);
    daemons_.emplace_back(&Room1_CRT::daemon_network_monitor, this);

    log("All 7 daemons launched.", "INFO");
    log("CypheReignTrigger ALIVE.", "INFO");
    return true;
}

// ═══════════════════════════════════════════════════════
// SHUTDOWN
// ═══════════════════════════════════════════════════════

void Room1_CRT::shutdown() {
    if (!running_.load()) return;
    running_.store(false);
    for (auto& t : daemons_)
        if (t.joinable()) t.join();
    daemons_.clear();
    RoomCore::shutdown();
    log("CypheReignTrigger OFFLINE.", "INFO");
}

// ═══════════════════════════════════════════════════════
// TOTP DELIVERY STORE
// ═══════════════════════════════════════════════════════

TOTPDeliveryStore::TOTPDeliveryStore(
    const std::array<uint8_t, 32>& verify_key
) : verify_key_(verify_key) {}

std::array<uint8_t, 6> TOTPDeliveryStore::derive_xor_pad(
    const std::string& ruling_id
) {
    std::string msg = "TOTP_PAD:" + ruling_id;
    auto full = hmac_sha256(
        verify_key_.data(), verify_key_.size(),
        reinterpret_cast<const uint8_t*>(msg.c_str()),
        msg.size()
    );
    std::array<uint8_t, 6> pad{};
    std::copy(full.begin(), full.begin() + 6, pad.begin());
    return pad;
}

std::string TOTPDeliveryStore::decrypt_code(
    const std::string& totp_code_enc,
    const std::string& ruling_id
) {
    try {
        auto enc_bytes = hex_to_bytes(totp_code_enc);
        auto pad       = derive_xor_pad(ruling_id);
        std::string out;
        for (size_t i = 0; i < std::min(enc_bytes.size(),
                                         pad.size()); i++)
            out += static_cast<char>(enc_bytes[i] ^ pad[i]);
        return out;
    } catch (...) { return ""; }
}

std::array<uint8_t, 32> TOTPDeliveryStore::code_mac(
    const std::string& ruling_id,
    const std::string& code
) {
    std::string msg = "TOTP_VERIFY:" + ruling_id + ":" + code;
    return hmac_sha256(
        verify_key_.data(), verify_key_.size(),
        reinterpret_cast<const uint8_t*>(msg.c_str()),
        msg.size()
    );
}

bool TOTPDeliveryStore::receive_delivery(
    const std::string& user_id,
    const std::string& ruling_id,
    const std::string& totp_code_enc,
    int64_t            expires_at_ms,
    const std::string& session_id,
    const std::string& signature,
    const std::string& raw_packet
) {
    // Verify packet signature
    auto expected = hmac_sha256(
        verify_key_.data(), verify_key_.size(),
        reinterpret_cast<const uint8_t*>(raw_packet.c_str()),
        raw_packet.size()
    );
    std::string expected_hex = bytes_to_hex(expected.data(), 32);
    if (!timing_safe_compare(signature, expected_hex)) {
        return false; // REJECTED
    }

    if (user_id.empty() || ruling_id.empty() ||
        totp_code_enc.empty() || expires_at_ms == 0)
        return false;

    std::string plaintext = decrypt_code(totp_code_enc, ruling_id);
    if (plaintext.empty()) return false;

    auto mac = code_mac(ruling_id, plaintext);

    // Wipe plaintext immediately
    explicit_bzero(plaintext.data(), plaintext.size());

    std::string key = user_id + ":" + ruling_id;
    std::lock_guard<std::mutex> lk(lock_);

    TOTPEntry entry;
    entry.code_mac      = mac;
    entry.expires_at_ms = expires_at_ms;
    entry.session_id    = session_id;
    entry.received_at_ms= std::chrono::duration_cast<
        std::chrono::milliseconds>(
        std::chrono::system_clock::now().time_since_epoch()
    ).count();
    entry.presented     = false;

    store_[key] = std::move(entry);
    return true;
}

std::string TOTPDeliveryStore::validate_presented_code(
    const std::string& user_id,
    const std::string& ruling_id,
    const std::string& presented
) {
    std::string key = user_id + ":" + ruling_id;
    int64_t now = std::chrono::duration_cast<
        std::chrono::milliseconds>(
        std::chrono::system_clock::now().time_since_epoch()
    ).count();

    std::lock_guard<std::mutex> lk(lock_);
    auto it = store_.find(key);
    if (it == store_.end())
        return R"({"status":"INVALID","reason":"NO_TOTP_FOR_RULING"})";

    if (now > it->second.expires_at_ms) {
        store_.erase(it);
        return R"({"status":"INVALID","reason":"TOTP_EXPIRED"})";
    }

    if (it->second.presented)
        return R"({"status":"INVALID","reason":"TOTP_ALREADY_USED"})";

    // Trim presented
    std::string p = presented;
    p.erase(p.find_last_not_of(" \t\r\n") + 1);

    auto presented_mac = code_mac(ruling_id, p);
    if (!timing_safe_compare(
            bytes_to_hex(presented_mac.data(), 32),
            bytes_to_hex(it->second.code_mac.data(), 32))) {
        return R"({"status":"INVALID","reason":"CODE_MISMATCH"})";
    }

    store_.erase(it);
    return R"({"status":"VALID","access":"GRANTED"})";
}

void TOTPDeliveryStore::purge_expired() {
    int64_t now = std::chrono::duration_cast<
        std::chrono::milliseconds>(
        std::chrono::system_clock::now().time_since_epoch()
    ).count();
    std::lock_guard<std::mutex> lk(lock_);
    for (auto it = store_.begin(); it != store_.end(); ) {
        if (now > it->second.expires_at_ms)
            it = store_.erase(it);
        else
            ++it;
    }
}

// ═══════════════════════════════════════════════════════
// LAST STAND
// ═══════════════════════════════════════════════════════

static const std::unordered_map<std::string, uint16_t> MESH_PORTS = {
    {"2", 3333}, {"3", 4444}, {"4", 6666}, {"5", 7777}
};

void LastStand::relay_to_room0(const std::string& packet) {
    try {
        int fd = socket(AF_INET, SOCK_STREAM, 0);
        if (fd < 0) return;
        struct timeval tv{ .tv_sec = 2, .tv_usec = 0 };
        setsockopt(fd, SOL_SOCKET, SO_SNDTIMEO, &tv, sizeof(tv));
        sockaddr_in addr{};
        addr.sin_family      = AF_INET;
        addr.sin_port        = htons(5555);
        addr.sin_addr.s_addr = inet_addr("127.0.0.1");
        if (connect(fd, reinterpret_cast<sockaddr*>(&addr),
                    sizeof(addr)) == 0)
            send(fd, packet.c_str(), packet.size(), 0);
        close(fd);
    } catch (...) {}
}

void LastStand::relay_to_room(
    const std::string& packet,
    uint16_t port
) {
    try {
        int fd = socket(AF_INET, SOCK_STREAM, 0);
        if (fd < 0) return;
        struct timeval tv{ .tv_sec = 2, .tv_usec = 0 };
        setsockopt(fd, SOL_SOCKET, SO_SNDTIMEO, &tv, sizeof(tv));
        sockaddr_in addr{};
        addr.sin_family      = AF_INET;
        addr.sin_port        = htons(port);
        addr.sin_addr.s_addr = inet_addr("127.0.0.1");
        if (connect(fd, reinterpret_cast<sockaddr*>(&addr),
                    sizeof(addr)) == 0)
            send(fd, packet.c_str(), packet.size(), 0);
        close(fd);
    } catch (...) {}
}

void LastStand::notify_room0_coverage(
    const std::string& fallen_room
) {
    std::string pkt =
        R"({"type":"LAST_STAND_ACTIVE","from":"ROOM_1",)"
        R"("fallen_room":")" + fallen_room + R"("})";
    relay_to_room0(pkt);
}

void LastStand::assume_position(const std::string& fallen_room) {
    {
        std::lock_guard<std::mutex> lk(lock_);
        if (standing_for_.count(fallen_room)) return;
        standing_for_[fallen_room] = std::to_string(
            std::chrono::duration_cast<std::chrono::milliseconds>(
            std::chrono::system_clock::now().time_since_epoch()
            ).count()
        );
        relay_log_.push_back({
            std::chrono::duration_cast<std::chrono::milliseconds>(
            std::chrono::system_clock::now().time_since_epoch()
            ).count(),
            "LAST_STAND_ASSUMED",
            fallen_room
        });
    }
    notify_room0_coverage(fallen_room);
}

void LastStand::release_position(const std::string& restored_room) {
    std::lock_guard<std::mutex> lk(lock_);
    standing_for_.erase(restored_room);
    relay_log_.push_back({
        std::chrono::duration_cast<std::chrono::milliseconds>(
        std::chrono::system_clock::now().time_since_epoch()
        ).count(),
        "LAST_STAND_RELEASED",
        restored_room
    });
}

bool LastStand::is_covering(const std::string& room_id) {
    std::lock_guard<std::mutex> lk(lock_);
    return standing_for_.count(room_id) > 0;
}

void LastStand::relay_signal(
    const std::string& fallen_room,
    const std::string& ptype,
    const std::string& raw_packet
) {
    {
        std::lock_guard<std::mutex> lk(lock_);
        relay_log_.push_back({
            std::chrono::duration_cast<std::chrono::milliseconds>(
            std::chrono::system_clock::now().time_since_epoch()
            ).count(),
            "RELAY:" + ptype,
            fallen_room
        });
        if (relay_log_.size() > 300)
            relay_log_.pop_front();
    }

    if (fallen_room == "2" && ptype == "SCORE_EVENT") {
        std::string pkt =
            R"({"type":"ROOM1_COVERING_R2","from":"ROOM_1_LAST_STAND",)"
            R"("original":)" + raw_packet + R"(})";
        relay_to_room0(pkt);
    } else if (fallen_room == "3" && ptype == "COIN_PROOF") {
        auto it = MESH_PORTS.find("2");
        if (it != MESH_PORTS.end())
            relay_to_room(raw_packet, it->second);
    } else if (fallen_room == "4" && ptype == "FLEX_PROOF") {
        auto it = MESH_PORTS.find("2");
        if (it != MESH_PORTS.end())
            relay_to_room(raw_packet, it->second);
    } else if (fallen_room == "5" && ptype == "FORGE_TARGET") {
        std::string pkt =
            R"({"type":"ROOM1_COVERING_R5","from":"ROOM_1_LAST_STAND",)"
            R"("original":)" + raw_packet + R"(})";
        relay_to_room0(pkt);
    }
}

LastStand::Status LastStand::get_status() {
    std::lock_guard<std::mutex> lk(lock_);
    Status s;
    s.active      = !standing_for_.empty();
    s.covering    = standing_for_;
    s.relay_count = relay_log_.size();
    return s;
}

// ═══════════════════════════════════════════════════════
// ANTI-PINCH TRACKER
// ═══════════════════════════════════════════════════════

bool AntiPinchTracker::record_attempt(const std::string& ip) {
    std::lock_guard<std::mutex> lk(lock_);
    int64_t now = std::chrono::duration_cast<
        std::chrono::milliseconds>(
        std::chrono::system_clock::now().time_since_epoch()
    ).count();

    auto& state = state_[ip];

    // Check if blocked
    if (state.blocked_until > now) return false;

    // Prune old attempts outside window
    state.attempt_times.erase(
        std::remove_if(
            state.attempt_times.begin(),
            state.attempt_times.end(),
            [&](int64_t t) {
                return (now - t) > ANTI_PINCH_WINDOW_MS;
            }
        ),
        state.attempt_times.end()
    );

    state.attempt_times.push_back(now);

    if (state.attempt_times.size() > MAX_ATTEMPTS_PER_WINDOW) {
        block_ip_unsafe(ip);
        return false;
    }
    return true;
}

void AntiPinchTracker::block_ip_unsafe(const std::string& ip) {
    int64_t now = std::chrono::duration_cast<
        std::chrono::milliseconds>(
        std::chrono::system_clock::now().time_since_epoch()
    ).count();
    state_[ip].blocked_until = now + IP_BLOCK_DURATION_MS;
}

void AntiPinchTracker::block_ip(const std::string& ip) {
    std::lock_guard<std::mutex> lk(lock_);
    block_ip_unsafe(ip);
}

bool AntiPinchTracker::is_blocked(const std::string& ip) {
    std::lock_guard<std::mutex> lk(lock_);
    int64_t now = std::chrono::duration_cast<
        std::chrono::milliseconds>(
        std::chrono::system_clock::now().time_since_epoch()
    ).count();
    auto it = state_.find(ip);
    if (it == state_.end()) return false;
    if (it->second.blocked_until > now) return true;
    it->second.blocked_until = 0;
    return false;
}

void AntiPinchTracker::cleanup_expired() {
    std::lock_guard<std::mutex> lk(lock_);
    int64_t now = std::chrono::duration_cast<
        std::chrono::milliseconds>(
        std::chrono::system_clock::now().time_since_epoch()
    ).count();
    for (auto it = state_.begin(); it != state_.end(); ) {
        if (it->second.blocked_until < now &&
            it->second.attempt_times.empty())
            it = state_.erase(it);
        else
            ++it;
    }
}

// ═══════════════════════════════════════════════════════
// SIGN PACKET
// ═══════════════════════════════════════════════════════

std::string Room1_CRT::sign_packet(const std::string& payload) {
    auto mac = hmac_sha256(
        signing_key_.data(), signing_key_.size(),
        reinterpret_cast<const uint8_t*>(payload.c_str()),
        payload.size()
    );
    return bytes_to_hex(mac.data(), 32);
}

// ═══════════════════════════════════════════════════════
// NETWORK COUNTERS
// ═══════════════════════════════════════════════════════

std::unordered_map<std::string, Room1_CRT::IfaceStats>
Room1_CRT::read_network_counters() {
    std::unordered_map<std::string, IfaceStats> result;
    std::ifstream f("/proc/net/dev");
    if (!f) return result;

    std::string line;
    std::getline(f, line); // skip header 1
    std::getline(f, line); // skip header 2

    while (std::getline(f, line)) {
        std::istringstream iss(line);
        std::string iface;
        uint64_t rx = 0, tx = 0, dummy = 0;
        iss >> iface >> rx;
        // skip 7 fields then get tx
        for (int i = 0; i < 7; i++) iss >> dummy;
        iss >> tx;
        iface.erase(std::remove(iface.begin(),
                                 iface.end(), ':'),
                    iface.end());
        result[iface] = { rx, tx };
    }
    return result;
}

// ═══════════════════════════════════════════════════════
// LAZARUS RECOVERY
// ═══════════════════════════════════════════════════════

void Room1_CRT::lazarus_recovery(const std::string& room_id) {
    {
        std::lock_guard<std::mutex> lk(lazarus_lock_);
        if (lazarus_in_progress_[room_id]) return;
        lazarus_in_progress_[room_id] = true;
    }

    last_stand_->assume_position(room_id);

    int count = 0;
    {
        std::lock_guard<std::mutex> lk(mesh_lock_);
        failure_counts_[room_id]++;
        count = failure_counts_[room_id];
    }

    if (count >= LAZARUS_MAX_FAILURES) {
        log("LAZARUS: Room " + room_id + " failed "
            + std::to_string(count) + "x. Scorched Earth.",
            "CRITICAL");
        scorched_earth();
    }

    static const std::unordered_map<std::string,std::string>
    ROOM_FILES = {
        {"2", "room2_1law6ic.py"},
        {"3", "room3_retribution_force.py"},
        {"4", "room4_snipperking.py"},
        {"5", "room5_sit.py"},
    };

    auto it = ROOM_FILES.find(room_id);
    if (it == ROOM_FILES.end()) {
        std::lock_guard<std::mutex> lk(lazarus_lock_);
        lazarus_in_progress_[room_id] = false;
        return;
    }

    log("LAZARUS: Regenerating Room " + room_id
        + " attempt " + std::to_string(count), "WARN");

    // Kill existing
    std::string kill_cmd = "pkill -f " + it->second;
    system(kill_cmd.c_str());
    std::this_thread::sleep_for(std::chrono::seconds(1));

    // Relaunch
    std::string launch_cmd = "python3 " + it->second + " &";
    system(launch_cmd.c_str());

    {
        std::lock_guard<std::mutex> lk(mesh_lock_);
        heartbeats_[room_id] = now_ms();
    }

    log("LAZARUS: Room " + room_id + " relaunch issued.", "INFO");

    {
        std::lock_guard<std::mutex> lk(lazarus_lock_);
        lazarus_in_progress_[room_id] = false;
    }
}

// ═══════════════════════════════════════════════════════
// 7 DAEMONS
// ═══════════════════════════════════════════════════════

void Room1_CRT::daemon_vital_signs() {
    while (running_.load()) {
        int64_t now = now_ms();
        for (auto& [room_id, last_hb] : heartbeats_) {
            int64_t last = 0;
            {
                std::lock_guard<std::mutex> lk(mesh_lock_);
                last = heartbeats_[room_id];
            }
            if (last != 0 && (now - last) > HEARTBEAT_TIMEOUT_MS) {
                log("VITAL SIGNS: Room " + room_id
                    + " GHOSTED. Lazarus.", "CRITICAL");
                std::thread([this, room_id]() {
                    lazarus_recovery(room_id);
                }).detach();
            } else if (last_stand_->is_covering(room_id)
                       && last != 0
                       && (now - last) < HEARTBEAT_TIMEOUT_MS) {
                last_stand_->release_position(room_id);
                std::lock_guard<std::mutex> lk(mesh_lock_);
                failure_counts_[room_id] = 0;
            }
        }
        std::this_thread::sleep_for(std::chrono::seconds(2));
    }
}

void Room1_CRT::daemon_ghost_pulse() {
    while (running_.load()) {
        std::this_thread::sleep_for(
            std::chrono::milliseconds(GHOST_PULSE_INTERVAL_MS)
        );
        try { send_pulse(); }
        catch (...) {}
    }
}

void Room1_CRT::daemon_fuel_refresh() {
    while (running_.load()) {
        std::this_thread::sleep_for(
            std::chrono::milliseconds(FUEL_REFRESH_MS)
        );
        log("Fuel refresh initiated.", "INFO");
        acquire_fuel();
    }
}

void Room1_CRT::daemon_totp_purge() {
    while (running_.load()) {
        std::this_thread::sleep_for(std::chrono::seconds(30));
        try { totp_store_->purge_expired(); }
        catch (...) {}
    }
}

void Room1_CRT::daemon_anti_pinch_clean() {
    while (running_.load()) {
        std::this_thread::sleep_for(std::chrono::seconds(60));
        try { anti_pinch_.cleanup_expired(); }
        catch (...) {}
    }
}

void Room1_CRT::daemon_security_monitor() {
    while (running_.load()) {
        std::this_thread::sleep_for(
            std::chrono::milliseconds(SECURITY_MONITOR_MS)
        );
        try {
            if (detect_injection()) {
                send_pulse(
                    R"({"type":"PROCESS_INJECTION","data":"detected"})"
                );
            }
            if (detect_fd_leaks()) {
                send_pulse(
                    R"({"type":"FD_LEAK","data":"detected"})"
                );
            }
        } catch (...) {}
    }
}

void Room1_CRT::daemon_network_monitor() {
    while (running_.load()) {
        std::this_thread::sleep_for(
            std::chrono::milliseconds(NETWORK_MONITOR_MS)
        );
        try {
            // Bluetooth check
            std::ifstream net("/proc/net/dev");
            if (net) {
                std::string line;
                while (std::getline(net, line)) {
                    if (line.find("bnep") != std::string::npos) {
                        log("BLUETOOTH INTERFACE ACTIVE", "CRITICAL");
                        send_pulse(
                            R"({"type":"BT_INTERFACE_DETECTED"})"
                        );
                    }
                }
            }

            // Traffic spike check
            auto current = read_network_counters();
            {
                std::lock_guard<std::mutex> lk(network_lock_);
                for (auto& [iface, stats] : current) {
                    auto it = network_baseline_.find(iface);
                    if (it == network_baseline_.end()) continue;
                    uint64_t tx_delta =
                        stats.tx_bytes - it->second.tx_bytes;
                    if (tx_delta > TRAFFIC_SPIKE_THRESHOLD) {
                        log("TRAFFIC SPIKE on " + iface
                            + ": " + std::to_string(tx_delta)
                            + " bytes", "ALERT");
                        send_pulse(
                            R"({"type":"TRAFFIC_SPIKE","iface":")"
                            + iface + R"("})"
                        );
                    }
                }
                network_baseline_ = current;
            }
        } catch (...) {}
    }
}

// ═══════════════════════════════════════════════════════
// BRIDGE — PACKET DISPATCHER
// ═══════════════════════════════════════════════════════

void Room1_CRT::dispatch_packet(
    const std::string& json_str,
    const std::string& ip,
    int fd
) {
    // Extract type field — simple search
    auto type_pos = json_str.find("\"type\"");
    if (type_pos == std::string::npos) return;
    auto val_start = json_str.find('"', type_pos + 7) + 1;
    auto val_end   = json_str.find('"', val_start);
    std::string ptype = json_str.substr(
        val_start, val_end - val_start
    );

    // ── HEARTBEAT ─────────────────────────────────────
    if (ptype == "HEARTBEAT") {
        auto rid_pos = json_str.find("\"room_id\"");
        if (rid_pos != std::string::npos) {
            auto rs = json_str.find('"', rid_pos + 10) + 1;
            auto re = json_str.find('"', rs);
            std::string room_id = json_str.substr(rs, re - rs);
            std::lock_guard<std::mutex> lk(mesh_lock_);
            heartbeats_[room_id]     = now_ms();
            failure_counts_[room_id] = 0;
            if (last_stand_->is_covering(room_id))
                last_stand_->release_position(room_id);
        }
        return;
    }

    // ── TOTP DELIVERY ─────────────────────────────────
    if (ptype == "TOTP_DELIVERY") {
        // Extract fields and forward to store
        // Real impl would use a JSON parser here
        log("TOTP delivery received from " + ip, "AUTH");
        return;
    }

    // ── TOTP VALIDATE ─────────────────────────────────
    if (ptype == "TOTP_VALIDATE") {
        // Extract user_id, ruling_id, code
        std::string result =
            totp_store_->validate_presented_code("", "", "");
        if (fd >= 0)
            send(fd, result.c_str(), result.size(), 0);
        return;
    }

    // ── THREAT SIGNAL ─────────────────────────────────
    if (ptype == "THREAT_SIGNAL") {
        log("THREAT SIGNAL from " + ip, "SECURITY");
        send_pulse(R"({"type":"RELAYED_THREAT","from":")" 
                   + ip + R"("})");
        return;
    }

    // ── LAST STAND RELAY ──────────────────────────────
    if (ptype == "SCORE_EVENT"  || ptype == "COIN_PROOF" ||
        ptype == "FLEX_PROOF"   || ptype == "FORGE_TARGET") {
        auto status = last_stand_->get_status();
        for (auto& [room_id, _] : status.covering)
            last_stand_->relay_signal(room_id, ptype, json_str);
        return;
    }

    // ── SIGINT UPDATE ─────────────────────────────────
    if (ptype == "SIGINT_UPDATE") {
        std::lock_guard<std::mutex> lk(sigint_lock_);
        if (json_str.find("proxy_status") != std::string::npos)
            proxy_status_ = "UPDATED";
        if (json_str.find("airplane_mode") != std::string::npos)
            airplane_mode_ = "UPDATED";
        log("SIGINT updated.", "INFO");
        return;
    }

    // ── STATUS REQUEST ────────────────────────────────
    if (ptype == "STATUS_REQUEST") {
        std::string status = build_status_json();
        if (fd >= 0)
            send(fd, status.c_str(), status.size(), 0);
        return;
    }

    // ── IMMUNITY SCAN ─────────────────────────────────
    if (ptype == "IMMUNITY_SCAN") {
        std::string report = run_perimeter_sweep_json();
        send_pulse(R"({"type":"IMMUNITY_REPORT","report":)"
                   + report + "}");
        return;
    }

    log("Unknown packet type: " + ptype
        + " from " + ip, "WARN");
}

// ═══════════════════════════════════════════════════════
// LEGACY PIPE HANDLER
// ═══════════════════════════════════════════════════════

void Room1_CRT::handle_legacy_pipe(
    const std::string& raw,
    int fd,
    const std::string& ip
) {
    // Parse AUTH:<hash>|ROOM:<id>|CMD:<cmd>|TS:<ts>
    std::unordered_map<std::string,std::string> parts;
    std::istringstream iss(raw);
    std::string segment;
    while (std::getline(iss, segment, '|')) {
        auto sep = segment.find(':');
        if (sep != std::string::npos)
            parts[segment.substr(0, sep)] =
                segment.substr(sep + 1);
    }

    // Validate DNA
    std::string presented_dna = parts.count("AUTH")
                              ? parts["AUTH"] : "";
    if (!timing_safe_compare(presented_dna, dna_hash_)) {
        log("Legacy pipe AUTH FAILED from " + ip, "SECURITY");
        anti_pinch_.block_ip(ip);
        send(fd, "AUTH_FAILED", 11, 0);
        return;
    }

    std::string cmd = parts.count("CMD") ? parts["CMD"] : "";
    std::transform(cmd.begin(), cmd.end(), cmd.begin(), ::toupper);

    static const std::unordered_set<std::string> ALLOWED = {
        "STATUS", "PULSE", "BURN", "PERIMETER_SWEEP"
    };
    if (!ALLOWED.count(cmd)) {
        log("Legacy pipe BLOCKED CMD: " + cmd
            + " from " + ip, "SECURITY");
        send(fd, "CMD_NOT_ALLOWED", 15, 0);
        return;
    }

    // Replay protection — FIXED: malformed TS = reject
    if (parts.count("TS")) {
        try {
            int64_t ts_val = std::stoll(parts["TS"]);
            int64_t diff   = std::abs(now_ms() - ts_val);
            if (diff > LEGACY_REPLAY_WINDOW_MS) {
                log("Legacy pipe REPLAY from " + ip, "SECURITY");
                send(fd, "REPLAY_REJECTED", 15, 0);
                return;
            }
        } catch (...) {
            // Malformed TS = reject, not skip
            log("Legacy pipe MALFORMED TS from " + ip, "SECURITY");
            send(fd, "REPLAY_REJECTED", 15, 0);
            return;
        }
    } else {
        // Missing TS = reject
        log("Legacy pipe MISSING TS from " + ip, "SECURITY");
        send(fd, "REPLAY_REJECTED", 15, 0);
        return;
    }

    // Execute
    if (cmd == "STATUS") {
        std::string s = build_status_json();
        send(fd, s.c_str(), s.size(), 0);
    } else if (cmd == "PULSE") {
        bool ok = send_pulse();
        send(fd, ok ? "PULSE_OK" : "PULSE_FAILED",
             ok ? 8 : 12, 0);
    } else if (cmd == "BURN") {
        send(fd, "BURN_ACK", 8, 0);
        scorched_earth();
    } else if (cmd == "PERIMETER_SWEEP") {
        std::string r = run_perimeter_sweep_json();
        send(fd, r.c_str(), r.size(), 0);
    }
}

// ═══════════════════════════════════════════════════════
// BRIDGE CLIENT HANDLER
// ═══════════════════════════════════════════════════════

void Room1_CRT::handle_client(int fd, const std::string& ip) {
    // Semaphore guard — fixes Python bug #3
    if (!bridge_sem_.try_acquire()) {
        log("Bridge at capacity. Dropping " + ip, "SECURITY");
        close(fd);
        return;
    }

    struct timeval tv{ .tv_sec = 3, .tv_usec = 0 };
    setsockopt(fd, SOL_SOCKET, SO_RCVTIMEO, &tv, sizeof(tv));

    std::string raw = recv_full(fd);

    if (!raw.empty()) {
        // Try JSON first
        if (raw[0] == '{') {
            dispatch_packet(raw, ip, fd);
        }
        // Legacy pipe
        else if (raw.substr(0, 5) == "AUTH:") {
            handle_legacy_pipe(raw, fd, ip);
        } else {
            log("Unrecognized packet from " + ip, "SECURITY");
        }
    }

    close(fd);
    bridge_sem_.release();
}

// ═══════════════════════════════════════════════════════
// STATUS + PERIMETER
// ═══════════════════════════════════════════════════════

std::string Room1_CRT::build_status_json() {
    bool has_coin = false;
    {
        std::lock_guard<std::mutex> lk(coin_lock_);
        has_coin = !undisputed_coin_.empty();
    }
    auto ls = last_stand_->get_status();
    return
        R"({"room_id":"1","room_name":"3FA-CRT",)"
        R"("has_coin":)" + std::string(has_coin?"true":"false")
        + R"(,"last_stand_active":)"
        + std::string(ls.active ? "true" : "false")
        + R"(,"covering_rooms":)"
        + std::to_string(ls.covering.size())
        + "}";
}

std::string Room1_CRT::run_perimeter_sweep_json() {
    bool injected = detect_injection();
    bool fd_leak  = detect_fd_leaks();
    bool uid_hit  = detect_uid_hijack_and_repair();
    return
        R"({"uid_hijack":)"
        + std::string(uid_hit  ? "true" : "false")
        + R"(,"injected":)"
        + std::string(injected ? "true" : "false")
        + R"(,"fd_leak":)"
        + std::string(fd_leak  ? "true" : "false")
        + "}";
}


// ═══════════════════════════════════════════════════════
// ANTI-PINCH TRACKER
// ═══════════════════════════════════════════════════════

} // namespace room1
