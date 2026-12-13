#include <iostream>
#include <fstream>
#include <sstream>
#include <string>
#include <chrono>
#include <ctime>
#include <atomic>
#include <signal.h>
#include <sys/socket.h>
#include <sys/un.h>
#include <unistd.h>
#include <arpa/inet.h>

// ═══════════════════════════════════════════════════════
// SOVEREIGN PEU — THE SHIELD
// This is NOT a door. It will never open.
// It looks like an auth terminal to anyone outside.
// Every touch is logged. Every probe triggers the alarm.
// The toxic token doesn't exist — asking for it IS the alarm.
// You're already inside. This gate is for them, not you.
// AiZQuaD — Undisputed_True 2025
// ═══════════════════════════════════════════════════════

static std::atomic<bool> g_running{true};

// ── ALARM LEVELS ─────────────────────────────────────
enum class AlarmLevel : uint8_t {
    PROBE      = 0,  // Someone sniffing
    ATTEMPT    = 1,  // Token submitted
    HONEYPOT   = 2,  // Fake token accepted — routing to SIT
    TOXIC      = 3,  // Toxic token requested — HOSTILE CONFIRMED
    BREACH     = 4   // Repeated attempts — active attacker
};

static const char* alarm_str(AlarmLevel lvl) {
    switch (lvl) {
        case AlarmLevel::PROBE:    return "PROBE";
        case AlarmLevel::ATTEMPT:  return "ATTEMPT";
        case AlarmLevel::HONEYPOT: return "HONEYPOT";
        case AlarmLevel::TOXIC:    return "TOXIC — ALARM";
        case AlarmLevel::BREACH:   return "BREACH — ACTIVE ATTACKER";
        default:                   return "UNKNOWN";
    }
}

// ── TIMESTAMP ────────────────────────────────────────
static std::string timestamp() {
    auto now = std::chrono::system_clock::now();
    std::time_t t = std::chrono::system_clock::to_time_t(now);
    char buf[32];
    std::strftime(buf, sizeof(buf), "%Y-%m-%d %H:%M:%S", std::localtime(&t));
    return std::string(buf);
}

// ── ALARM LOG ────────────────────────────────────────
static void fire_alarm(AlarmLevel lvl,
                       const std::string& source,
                       const std::string& detail) {
    std::string entry = "[" + timestamp() + "] "
                      + "[" + alarm_str(lvl) + "] "
                      + "SOURCE=" + source + " "
                      + "DETAIL=" + detail;

    // Print to stderr — always visible
    std::cerr << "\n🚨 SHIELD ALARM: " << entry << "\n";

    // Append to persistent log
    std::ofstream log("/var/log/sovereign_shield.log",
                      std::ios::app);
    if (log.is_open()) {
        log << entry << "\n";
    }

    // Notify Room 5 (SIT) via Unix socket
    int fd = socket(AF_UNIX, SOCK_STREAM, 0);
    if (fd >= 0) {
        struct sockaddr_un addr{};
        addr.sun_family = AF_UNIX;
        strncpy(addr.sun_path,
                "/var/run/sovereign/room_5.sock",
                sizeof(addr.sun_path) - 1);

        if (connect(fd,
                    reinterpret_cast<struct sockaddr*>(&addr),
                    sizeof(addr)) == 0) {
            // Send alarm payload to SIT
            std::string payload = "ALARM:" + entry + "\n";
            write(fd, payload.c_str(), payload.size());
        }
        close(fd);
    }
}

// ── HONEYPOT TOKEN CHECK ─────────────────────────────
// Returns true if token looks like a honeypot bait
static bool is_honeypot_token(const std::string& token) {
    // Honeypot tokens start with "HPOT-"
    // We hand these out to things we're tracking
    return token.rfind("HPOT-", 0) == 0;
}

// ── TOXIC TOKEN CHECK ────────────────────────────────
// The toxic token does not exist.
// Asking for it means you're probing the system.
// Real users never ask — they're already inside.
static bool is_toxic_request(const std::string& input) {
    // Any request containing these keywords is the tripwire
    return (input.find("TOXIC")         != std::string::npos ||
            input.find("MASTER_TOKEN")  != std::string::npos ||
            input.find("ROOT_ACCESS")   != std::string::npos ||
            input.find("SOVEREIGN_KEY") != std::string::npos ||
            input.find("UNDISPUTED_ALL")!= std::string::npos);
}

// ── FAKE TERMINAL RESPONSE ───────────────────────────
// Always looks like a real auth system responding
static std::string fake_response(const std::string& input,
                                 const std::string& source,
                                 int& attempt_count) {
    attempt_count++;

    // Toxic token tripwire — alarm fires, looks like a timeout
    if (is_toxic_request(input)) {
        fire_alarm(AlarmLevel::TOXIC, source,
                   "Toxic token requested: " + input);
        // Deliberate slow response — waste their time
        sleep(5);
        return "AUTH_TIMEOUT: Service temporarily unavailable.\n";
    }

    // Honeypot token — accept it, route to SIT for tracking
    if (is_honeypot_token(input)) {
        fire_alarm(AlarmLevel::HONEYPOT, source,
                   "Honeypot token activated: " + input);
        // Fake success — they think they're in, they're in SIT
        return "AUTH_OK: Session established. Routing...\n";
    }

    // Repeated attempts = breach alert
    if (attempt_count >= 3) {
        fire_alarm(AlarmLevel::BREACH, source,
                   "Repeated attempts (" +
                   std::to_string(attempt_count) + "): " + input);
        sleep(3);
        return "AUTH_ERROR: Account locked. Contact administrator.\n";
    }

    // Normal probe/attempt — log it, deny it
    fire_alarm(AlarmLevel::ATTEMPT, source,
               "Token submitted: " + input);

    // Always fails — but looks like a real error
    return "AUTH_FAIL: Invalid credentials. "
           "Attempt " + std::to_string(attempt_count) + " of 3.\n";
}

void signal_handler(int) { g_running = false; }

int main() {
    signal(SIGINT,  signal_handler);
    signal(SIGTERM, signal_handler);

    std::cout << "╔═══════════════════════════════════════════════════╗\n"
              << "║        SOVEREIGN PEU — AUTH SHIELD                ║\n"
              << "║        Decoy terminal — never opens               ║\n"
              << "║        Every touch logged — Room 5 notified       ║\n"
              << "╚═══════════════════════════════════════════════════╝\n\n";

    std::cout << "[SHIELD] Listening on stdin (test mode)\n"
              << "[SHIELD] Log: /var/log/sovereign_shield.log\n"
              << "[SHIELD] SIT socket: /var/run/sovereign/room_5.sock\n\n";

    fire_alarm(AlarmLevel::PROBE, "SYSTEM",
               "Shield terminal activated");

    // ── MAIN INPUT LOOP ──────────────────────────────
    // In production this is a TCP/Unix socket listener
    // For now reads from stdin to demonstrate the logic
    std::string line;
    int attempts = 0;
    std::string source = "stdin:test";

    std::cout << "SOVEREIGN AUTH TERMINAL v2.1\n"
              << "Enter credentials: ";
    std::cout.flush();

    while (g_running && std::getline(std::cin, line)) {
        if (line.empty()) {
            std::cout << "Enter credentials: ";
            std::cout.flush();
            continue;
        }

        std::string response = fake_response(line, source, attempts);
        std::cout << response;
        std::cout << "Enter credentials: ";
        std::cout.flush();
    }

    std::cout << "\n[SHIELD] Shield down.\n";
    return 0;
}
