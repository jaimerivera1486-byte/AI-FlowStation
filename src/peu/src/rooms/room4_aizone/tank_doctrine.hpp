#pragma once
#include <iostream>
#include <iostream>

#include <cstdint>
#include <string>
#include <vector>
#include <map>
#include <mutex>
#include <atomic>
#include <optional>
#include <random>
#include <chrono>
#include <algorithm>
#include <thread>
#include <functional>
#include <array>

// ═══════════════════════════════════════════════════════════
// TANK TOKEN DOCTRINE
// Room 4 — Mobile Turf Control
//
// Chain of Command:
//   CookieMonster → Room 4 (TankManager) → Room 2 (Judge)
//   Judge green light → ZAP + DROP + redeploy safety net
//
// Anti-Pinch Weapon:
//   IP Flasher — fake IP + random letter injected on pinch
//   Never a real IP — always changing — timestamp baked in
//   TankManager toggles ON/OFF per tank (energy control)
//
// Mobile 3-10 Rule:
//   3  pinches → HOT ZONE + Flasher fires
//   10 pinches → WAR MODE + full engagement
//
// AiZQuaD — Undisputed_True 2025
// ═══════════════════════════════════════════════════════════

namespace aizone {

// ── HOSTILE LEVEL ──────────────────────────────────────────
// Judge sets this — determines TTL rung
enum class HostileLevel : uint8_t {
    LOW      = 0,
    MEDIUM   = 1,
    HIGH     = 2,
    CRITICAL = 3
};

// ── TANK STATE ─────────────────────────────────────────────
enum class TankState : uint8_t {
    ACTIVE     = 0,
    EXPIRED    = 1,
    RECALLED   = 2,
    REDEPLOYED = 3
};

// ── OPERATION MODE ─────────────────────────────────────────
enum class OperationMode : uint8_t {
    NORMAL = 0,  // Paint → report → wait for warrant
    WAR    = 1   // Drop on sight + block simultaneously
};

// ── MOVEMENT EVENT ─────────────────────────────────────────
// Every scored moment — builds threat history Room 4 can read
struct MovementEvent {
    int64_t     timestamp_ms;
    std::string event_type;    // PORT_HOP / COOKIE_HIT / FLASH_FIRED / etc
    uint16_t    from_port;
    uint16_t    to_port;
    std::string detail;
    uint16_t    score_delta;
};

// ── IP FLASH RECORD ────────────────────────────────────────
// What was injected, when, and the timelock stamp
struct IpFlashRecord {
    int64_t     fired_at_ms;
    std::string fake_ip;        // e.g. "192.168.47.Xm" — never real
    char        random_letter;  // Changes every flash — anti-pinch
    std::string timelock;       // Timestamp baked into the flash
    uint32_t    pinch_count_at_fire; // Which pinch triggered this
};

// ── TANK TOKEN ─────────────────────────────────────────────
// The Mobile Turf Control Unit
struct TankToken {
    uint64_t    tank_id;
    uint32_t    target_id;
    std::string target_ip;

    TankState    state;
    HostileLevel hostile_level;

    uint16_t    bound_port;
    std::string bound_session;
    std::string bound_device;
    std::string bound_browser;

    // TTL ladder: 5 → 10 → 20 min, hard cap at 20
    int64_t  deployed_at_ms;
    int64_t  expires_at_ms;
    uint8_t  redeploy_count;   // 0=5min, 1=10min, 2+=20min

    // CookieMonster
    bool     cookie_monster_active;
    uint32_t cookies_eaten;
    uint32_t hijack_attempts_blocked;

    // IP Flasher toggle — TankManager controls per tank
    bool     flasher_enabled;
    std::vector<IpFlashRecord> flash_history;

    // Threat history — Room 4 reads this to react
    std::vector<MovementEvent> movement_history;

    // Warnings and scoring
    uint32_t warnings_issued;
    int64_t  last_warning_ms;
    uint16_t tank_threat_score;
};

// ── COOKIE ANOMALY REPORT ──────────────────────────────────
// CookieMonster → Room 4
struct CookieAnomalyReport {
    uint32_t    target_id;
    std::string target_ip;
    uint64_t    tank_id;
    std::string session_id;
    std::string anomaly_type;   // IP_MISMATCH / DEVICE_MISMATCH / BROWSER_MISMATCH
    std::string original_binding;
    std::string observed_value;
    int64_t     detected_at_ms;
    uint16_t    severity;       // 0–100
};

// ═══════════════════════════════════════════════════════════
// IP FLASHER
// Anti-pinch weapon — fires fake IP + random letter
// Format: "NNN.NNN.NN.Xc" where c is always random
// Never a real routable IP
// Timelock baked into every flash
// TankManager toggles ON/OFF — no energy wasted
// ═══════════════════════════════════════════════════════════
class IpFlasher {
public:
    IpFlasher() : rng_(std::random_device{}()) {}

    // Fire a flash — returns the record
    // Called when pinch threshold crossed
    IpFlashRecord fire(uint32_t pinch_count, int64_t now_ms);

    // Generate a fresh fake IP — never the same twice
    std::string generate_fake_ip();

    // Random letter — changes every fire
    char random_letter();

    // Timelock string — timestamp encoded into flash
    std::string make_timelock(int64_t now_ms, char letter);

    size_t total_flashes() const { return total_flashes_; }

private:
    std::mt19937                          rng_;
    std::uniform_int_distribution<int>    octet_dist_  {10,  254};
    std::uniform_int_distribution<int>    letter_dist_ {97,  122}; // a-z
    std::atomic<size_t>                   total_flashes_{0};

    // Last generated — ensures next is always different
    std::string last_fake_ip_;
    char        last_letter_ = 0;
};

// ═══════════════════════════════════════════════════════════
// COOKIE MONSTER
// Rides inside a TankToken
// Binds session cookie to IP + device + browser
// Detects hijack → reports to TankManager → Room 4
// ═══════════════════════════════════════════════════════════
class CookieMonster {
public:
    CookieMonster() = default;

    void bind_cookie(const std::string& session_id,
                     const std::string& ip,
                     const std::string& device_fp,
                     const std::string& browser_fp,
                     int64_t            now_ms);

    std::optional<CookieAnomalyReport> validate_cookie(
        uint64_t           tank_id,
        uint32_t           target_id,
        const std::string& session_id,
        const std::string& ip,
        const std::string& device_fp,
        const std::string& browser_fp,
        int64_t            now_ms);

    // Eat the cookie — kill the session dead
    bool eat_cookie(const std::string& session_id);

    void   purge_expired(int64_t now_ms);
    size_t active_bindings() const;

private:
    struct CookieBinding {
        std::string session_id;
        std::string bound_ip;
        std::string bound_device;
        std::string bound_browser;
        int64_t     created_at_ms;
        int64_t     expires_at_ms;
        bool        alive;
    };

    std::map<std::string, CookieBinding> bindings_;
    mutable std::mutex                   bindings_lock_;

    static constexpr int64_t COOKIE_TTL_MS = 300000; // 5 min base
};

// ═══════════════════════════════════════════════════════════
// TANK MANAGER
// Room 4's command and control
// 8-core aware — each operation routes to its core
//
// Core assignments:
//   Core 2: Deploy + TTL watchdog
//   Core 3: CookieMonster
//   Core 4: IP Flasher engine
//   Core 5: Port-hop follower
//   Core 6: Hot zone + Judge relay
// ═══════════════════════════════════════════════════════════
class TankManager {
public:
    // Judge callback — fires when green light received
    // Room 4 wires this to engage_target()
    using JudgeCallback = std::function<void(uint32_t target_id,
                                             uint64_t tank_id,
                                             int64_t  now_ms)>;

    explicit TankManager(JudgeCallback judge_cb = nullptr)
        : judge_callback_(std::move(judge_cb)) {}

    ~TankManager() = default;

    // ── CORE 2: DEPLOY + TTL ───────────────────────────────
    uint64_t deploy_tank(uint32_t           target_id,
                         const std::string& target_ip,
                         uint16_t           port,
                         HostileLevel       level,
                         int64_t            now_ms);

    uint64_t redeploy_tank(uint64_t tank_id, int64_t now_ms);

    void expire_tanks(int64_t now_ms);
    void recall_tank(uint64_t tank_id);

    // TTL ladder — static so tests can call directly
    static int64_t calculate_ttl_ms(uint8_t redeploy_count,
                                    HostileLevel level);

    // ── CORE 3: COOKIE MONSTER ─────────────────────────────
    void bind_session(uint64_t           tank_id,
                      const std::string& session_id,
                      const std::string& ip,
                      const std::string& device_fp,
                      const std::string& browser_fp,
                      int64_t            now_ms);

    // Returns true if pinch threshold crossed
    bool process_cookie_report(const CookieAnomalyReport& report,
                               int64_t now_ms);

    // ── CORE 4: IP FLASHER ─────────────────────────────────
    // Enable/disable flasher per tank — energy control
    void set_flasher(uint64_t tank_id, bool enabled);

    // Fire flasher on a tank — returns flash record
    std::optional<IpFlashRecord> fire_flasher(uint64_t tank_id,
                                              int64_t  now_ms);

    // Get all flash history for a target
    std::vector<IpFlashRecord> get_flash_history(uint32_t target_id) const;

    // ── CORE 5: PORT HOP FOLLOWER ──────────────────────────
    bool move_tank(uint64_t tank_id,
                   uint16_t new_port,
                   int64_t  now_ms);

    void record_movement(uint64_t           tank_id,
                         const std::string& event_type,
                         uint16_t           from_port,
                         uint16_t           to_port,
                         const std::string& detail,
                         uint16_t           score_delta,
                         int64_t            now_ms);

    // ── CORE 6: HOT ZONE + JUDGE ───────────────────────────
    // Judge sends green light → ZAP + DROP via callback
    void receive_judge_green_light(uint32_t target_id,
                                   uint64_t tank_id,
                                   int64_t  now_ms);

    void add_pinch(uint32_t target_id);
    uint8_t get_pinch_count(uint32_t target_id) const;

    // ── INTEL ACCESS ───────────────────────────────────────
    // Room 4 reads this — full history — react accordingly
    std::vector<MovementEvent> get_threat_history(
        uint32_t target_id) const;

    std::vector<const TankToken*> get_active_tanks(
        uint32_t target_id) const;

    const TankToken* get_tank(uint64_t tank_id) const;

    size_t active_tank_count()  const;
    size_t expired_tank_count() const;
    size_t total_tank_count()   const;

private:
    uint64_t next_tank_id_ = 1;

    std::map<uint64_t, TankToken>      tanks_;
    std::map<uint32_t, uint8_t>        pinch_counts_;
    std::map<uint64_t, CookieMonster>  monsters_;   // tank_id → monster
    std::map<uint64_t, IpFlasher>      flashers_;   // tank_id → flasher

    mutable std::mutex tank_lock_;

    JudgeCallback judge_callback_;

    // Mobile 3-10 Rule
    static constexpr uint8_t HOT_ZONE_THRESHOLD = 3;
    static constexpr uint8_t WAR_THRESHOLD      = 10;

    // TTL ladder (ms)
    static constexpr int64_t TTL_FIRST_MS  =  300000; //  5 min
    static constexpr int64_t TTL_SECOND_MS =  600000; // 10 min
    static constexpr int64_t TTL_CAP_MS    = 1200000; // 20 min cap
};

// ═══════════════════════════════════════════════════════════
// ROOM 4 — 8CV CORE SECTOR
// Each core handles one domain — parallel, non-blocking
// Wired into Room4AiZone on ignition
// ═══════════════════════════════════════════════════════════
struct R4CoreSector {
    // Core assignments (logical — not OS thread pinning)
    // Core 0: Ghost scan          → AiZquaDIntercept
    // Core 1: Target registry     → TargetRegistry
    // Core 2: Tank deploy/TTL     → TankManager::deploy/expire
    // Core 3: CookieMonster       → TankManager::process_cookie
    // Core 4: IP Flasher          → TankManager::fire_flasher
    // Core 5: Port-hop follower   → TankManager::move_tank
    // Core 6: Hot zone / Judge    → TankManager::receive_judge
    // Core 7: Heartbeat / jitter  → Room4AiZone::ghost_heartbeat

    std::array<std::string, 8> core_names = {
        "GHOST_SCAN",
        "TARGET_REGISTRY",
        "TANK_DEPLOY_TTL",
        "COOKIE_MONSTER",
        "IP_FLASHER",
        "PORT_HOP_FOLLOW",
        "HOT_ZONE_JUDGE",
        "HEARTBEAT_JITTER"
    };

    std::array<std::atomic<uint64_t>, 8> core_ops{};
    std::array<std::atomic<bool>,     8> core_active{};

    void mark_op(uint8_t core) {
        if (core < 8) {
            core_ops[core]++;
            core_active[core] = true;
        }
    }

    void print_status() const {
        std::cout << "\n╔══════════════════════════════════════════╗\n";
        std::cout << "║  ROOM 4 — 8CV CORE STATUS               ║\n";
        std::cout << "╠══════════════════════════════════════════╣\n";
        for (uint8_t i = 0; i < 8; i++) {
            std::cout << "║  Core " << (int)i << " ["
                      << core_names[i] << "]"
                      << " ops=" << core_ops[i].load()
                      << (core_active[i] ? " ACTIVE" : " IDLE")
                      << "\n";
        }
        std::cout << "╚══════════════════════════════════════════╝\n";
    }
};

} // namespace aizone
