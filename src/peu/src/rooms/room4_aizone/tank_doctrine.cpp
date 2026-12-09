#include "tank_doctrine.hpp"
#include <sstream>
#include <iomanip>
#include <iostream>

namespace aizone {

// ═══════════════════════════════════════════════════════════
// IP FLASHER
// ═══════════════════════════════════════════════════════════

IpFlashRecord IpFlasher::fire(uint32_t pinch_count, int64_t now_ms) {
    IpFlashRecord rec{};
    rec.fired_at_ms        = now_ms;
    rec.pinch_count_at_fire = pinch_count;

    // Generate new fake IP — always different from last
    std::string fake;
    do { fake = generate_fake_ip(); } while (fake == last_fake_ip_);
    last_fake_ip_ = fake;

    // Random letter — always different from last
    char letter;
    do { letter = random_letter(); } while (letter == last_letter_);
    last_letter_ = letter;

    rec.fake_ip      = fake + std::string(1, letter); // e.g. "172.47.198.Xm"
    rec.random_letter = letter;
    rec.timelock     = make_timelock(now_ms, letter);

    total_flashes_++;
    return rec;
}

std::string IpFlasher::generate_fake_ip() {
    // Use non-routable ranges — never a real public IP
    // 172.16.x.x - 172.31.x.x (private) but we scramble it
    // Format: NNN.NN.NNN.X — last octet replaced by "X" + letter
    std::uniform_int_distribution<int> first_dist{100, 199};
    std::uniform_int_distribution<int> mid_dist  {10,  99};

    int a = first_dist(rng_);
    int b = octet_dist_(rng_);
    int c = mid_dist(rng_);

    // Last octet is always "X" + random letter — never numeric
    // This makes it visually obvious it's a flash AND never routes
    return std::to_string(a) + "." +
           std::to_string(b) + "." +
           std::to_string(c) + ".X";
}

char IpFlasher::random_letter() {
    return static_cast<char>(letter_dist_(rng_));
}

std::string IpFlasher::make_timelock(int64_t now_ms, char letter) {
    // Timelock format: EPOCH_MS:LETTER:CHECKSUM
    // Checksum = (epoch_ms XOR letter) mod 9999
    // This lets Room 4 verify flash authenticity
    uint32_t checksum = static_cast<uint32_t>(
        (now_ms ^ static_cast<int64_t>(letter)) % 9999);

    return std::to_string(now_ms) + ":" +
           std::string(1, letter)     + ":" +
           std::to_string(checksum);
}

// ═══════════════════════════════════════════════════════════
// COOKIE MONSTER
// ═══════════════════════════════════════════════════════════

void CookieMonster::bind_cookie(const std::string& session_id,
                                const std::string& ip,
                                const std::string& device_fp,
                                const std::string& browser_fp,
                                int64_t            now_ms)
{
    std::lock_guard<std::mutex> lock(bindings_lock_);

    CookieBinding b{};
    b.session_id    = session_id;
    b.bound_ip      = ip;
    b.bound_device  = device_fp;
    b.bound_browser = browser_fp;
    b.created_at_ms = now_ms;
    b.expires_at_ms = now_ms + COOKIE_TTL_MS;
    b.alive         = true;

    bindings_[session_id] = std::move(b);
}

std::optional<CookieAnomalyReport>
CookieMonster::validate_cookie(uint64_t           tank_id,
                               uint32_t           target_id,
                               const std::string& session_id,
                               const std::string& ip,
                               const std::string& device_fp,
                               const std::string& browser_fp,
                               int64_t            now_ms)
{
    std::lock_guard<std::mutex> lock(bindings_lock_);

    auto it = bindings_.find(session_id);
    if (it == bindings_.end()) return std::nullopt;

    CookieBinding& b = it->second;
    if (!b.alive || now_ms > b.expires_at_ms) {
        b.alive = false;
        return std::nullopt;
    }

    // IP mismatch — strongest hijack signal
    if (b.bound_ip != ip) {
        CookieAnomalyReport r{};
        r.target_id        = target_id;
        r.target_ip        = ip;
        r.tank_id          = tank_id;
        r.session_id       = session_id;
        r.anomaly_type     = "IP_MISMATCH";
        r.original_binding = b.bound_ip;
        r.observed_value   = ip;
        r.detected_at_ms   = now_ms;
        r.severity         = 90;
        return r;
    }

    if (!device_fp.empty() && b.bound_device != device_fp) {
        CookieAnomalyReport r{};
        r.target_id        = target_id;
        r.target_ip        = ip;
        r.tank_id          = tank_id;
        r.session_id       = session_id;
        r.anomaly_type     = "DEVICE_MISMATCH";
        r.original_binding = b.bound_device;
        r.observed_value   = device_fp;
        r.detected_at_ms   = now_ms;
        r.severity         = 75;
        return r;
    }

    if (!browser_fp.empty() && b.bound_browser != browser_fp) {
        CookieAnomalyReport r{};
        r.target_id        = target_id;
        r.target_ip        = ip;
        r.tank_id          = tank_id;
        r.session_id       = session_id;
        r.anomaly_type     = "BROWSER_MISMATCH";
        r.original_binding = b.bound_browser;
        r.observed_value   = browser_fp;
        r.detected_at_ms   = now_ms;
        r.severity         = 60;
        return r;
    }

    return std::nullopt; // Clean
}

bool CookieMonster::eat_cookie(const std::string& session_id) {
    std::lock_guard<std::mutex> lock(bindings_lock_);
    auto it = bindings_.find(session_id);
    if (it == bindings_.end()) return false;
    it->second.alive = false;
    bindings_.erase(it);
    return true;
}

void CookieMonster::purge_expired(int64_t now_ms) {
    std::lock_guard<std::mutex> lock(bindings_lock_);
    for (auto it = bindings_.begin(); it != bindings_.end(); ) {
        if (!it->second.alive || now_ms > it->second.expires_at_ms)
            it = bindings_.erase(it);
        else
            ++it;
    }
}

size_t CookieMonster::active_bindings() const {
    std::lock_guard<std::mutex> lock(bindings_lock_);
    size_t n = 0;
    for (const auto& p : bindings_)
        if (p.second.alive) n++;
    return n;
}

// ═══════════════════════════════════════════════════════════
// TANK MANAGER
// ═══════════════════════════════════════════════════════════

int64_t TankManager::calculate_ttl_ms(uint8_t redeploy_count,
                                      HostileLevel level)
{
    // HIGH/CRITICAL → immediate cap (no ladder)
    if (level == HostileLevel::CRITICAL ||
        level == HostileLevel::HIGH)
        return TTL_CAP_MS;

    // Ladder: 5 → 10 → 20 (hard cap)
    if (redeploy_count == 0) return TTL_FIRST_MS;
    if (redeploy_count == 1) return TTL_SECOND_MS;
    return TTL_CAP_MS;
}

// ── CORE 2: DEPLOY ─────────────────────────────────────────

uint64_t TankManager::deploy_tank(uint32_t           target_id,
                                  const std::string& target_ip,
                                  uint16_t           port,
                                  HostileLevel       level,
                                  int64_t            now_ms)
{
    std::lock_guard<std::mutex> lock(tank_lock_);

    uint64_t tid = next_tank_id_++;

    TankToken tank{};
    tank.tank_id                 = tid;
    tank.target_id               = target_id;
    tank.target_ip               = target_ip;
    tank.state                   = TankState::ACTIVE;
    tank.hostile_level           = level;
    tank.bound_port              = port;
    tank.deployed_at_ms          = now_ms;
    tank.redeploy_count          = 0;
    tank.expires_at_ms           = now_ms + calculate_ttl_ms(0, level);
    tank.cookie_monster_active   = true;
    tank.cookies_eaten           = 0;
    tank.hijack_attempts_blocked = 0;
    tank.flasher_enabled         = false; // OFF by default — save energy
    tank.warnings_issued         = 0;
    tank.last_warning_ms         = 0;
    tank.tank_threat_score       = 0;

    MovementEvent evt{};
    evt.timestamp_ms = now_ms;
    evt.event_type   = "TANK_DEPLOYED";
    evt.from_port    = 0;
    evt.to_port      = port;
    evt.detail       = "Deployed on " + target_ip + ":" +
                       std::to_string(port) +
                       " hostile=" +
                       std::to_string(static_cast<uint8_t>(level));
    evt.score_delta  = 0;
    tank.movement_history.push_back(evt);

    // Initialize pinch count if new target
    if (pinch_counts_.find(target_id) == pinch_counts_.end())
        pinch_counts_[target_id] = 0;

    tanks_[tid] = std::move(tank);
    return tid;
}

uint64_t TankManager::redeploy_tank(uint64_t old_tank_id, int64_t now_ms) {
    std::lock_guard<std::mutex> lock(tank_lock_);

    auto it = tanks_.find(old_tank_id);
    if (it == tanks_.end()) return 0;

    TankToken& old = it->second;
    old.state = TankState::REDEPLOYED;

    // Count existing tanks for this target to find ladder rung
    uint8_t rung = 0;
    for (const auto& p : tanks_)
        if (p.second.target_id == old.target_id) rung++;
    if (rung > 2) rung = 2; // Cap at 2 (20 min)

    uint64_t new_id = next_tank_id_++;

    TankToken fresh{};
    fresh.tank_id                 = new_id;
    fresh.target_id               = old.target_id;
    fresh.target_ip               = old.target_ip;
    fresh.state                   = TankState::ACTIVE;
    fresh.hostile_level           = old.hostile_level;
    fresh.bound_port              = old.bound_port;
    fresh.deployed_at_ms          = now_ms;
    fresh.redeploy_count          = rung;
    fresh.expires_at_ms           = now_ms +
                                    calculate_ttl_ms(rung, old.hostile_level);
    fresh.cookie_monster_active   = true;
    fresh.cookies_eaten           = 0;
    fresh.hijack_attempts_blocked = 0;
    fresh.flasher_enabled         = old.flasher_enabled; // Carry setting
    fresh.warnings_issued         = 0;
    fresh.last_warning_ms         = 0;
    fresh.tank_threat_score       = old.tank_threat_score; // Carry score

    // Full history continuity
    fresh.movement_history = old.movement_history;

    MovementEvent evt{};
    evt.timestamp_ms = now_ms;
    evt.event_type   = "TANK_REDEPLOYED";
    evt.from_port    = 0;
    evt.to_port      = fresh.bound_port;
    evt.detail       = "Redeploy rung=" + std::to_string(rung) +
                       " TTL=" +
                       std::to_string(calculate_ttl_ms(rung,
                           fresh.hostile_level) / 60000) + "min";
    evt.score_delta  = 0;
    fresh.movement_history.push_back(evt);

    tanks_[new_id] = std::move(fresh);
    return new_id;
}

void TankManager::expire_tanks(int64_t now_ms) {
    std::lock_guard<std::mutex> lock(tank_lock_);
    for (auto& p : tanks_) {
        if (p.second.state == TankState::ACTIVE &&
            now_ms > p.second.expires_at_ms)
        {
            p.second.state = TankState::EXPIRED;

            MovementEvent evt{};
            evt.timestamp_ms = now_ms;
            evt.event_type   = "TANK_EXPIRED";
            evt.from_port    = p.second.bound_port;
            evt.to_port      = 0;
            evt.detail       = "TTL elapsed";
            evt.score_delta  = 0;
            p.second.movement_history.push_back(evt);
        }
    }
}

void TankManager::recall_tank(uint64_t tank_id) {
    std::lock_guard<std::mutex> lock(tank_lock_);
    auto it = tanks_.find(tank_id);
    if (it != tanks_.end())
        it->second.state = TankState::RECALLED;
}

// ── CORE 3: COOKIE MONSTER ─────────────────────────────────

void TankManager::bind_session(uint64_t           tank_id,
                               const std::string& session_id,
                               const std::string& ip,
                               const std::string& device_fp,
                               const std::string& browser_fp,
                               int64_t            now_ms)
{
    std::lock_guard<std::mutex> lock(tank_lock_);
    monsters_[tank_id].bind_cookie(session_id, ip,
                                   device_fp, browser_fp, now_ms);
}

bool TankManager::process_cookie_report(
    const CookieAnomalyReport& report,
    int64_t now_ms)
{
    std::lock_guard<std::mutex> lock(tank_lock_);

    auto it = tanks_.find(report.tank_id);
    if (it != tanks_.end()) {
        it->second.hijack_attempts_blocked++;
        it->second.warnings_issued++;
        it->second.last_warning_ms = now_ms;

        MovementEvent evt{};
        evt.timestamp_ms = now_ms;
        evt.event_type   = "COOKIE_" + report.anomaly_type;
        evt.from_port    = 0;
        evt.to_port      = 0;
        evt.detail       = "session=" + report.session_id +
                           " orig="   + report.original_binding +
                           " saw="    + report.observed_value;
        evt.score_delta  = report.severity;
        it->second.tank_threat_score += report.severity;
        it->second.movement_history.push_back(evt);
    }

    pinch_counts_[report.target_id]++;
    uint8_t pinches = pinch_counts_[report.target_id];

    // 3-10 Rule: 3 pinches = hot zone, 10 = war mode
    return (pinches >= HOT_ZONE_THRESHOLD);
}

// ── CORE 4: IP FLASHER ─────────────────────────────────────

void TankManager::set_flasher(uint64_t tank_id, bool enabled) {
    std::lock_guard<std::mutex> lock(tank_lock_);
    auto it = tanks_.find(tank_id);
    if (it != tanks_.end())
        it->second.flasher_enabled = enabled;
}

std::optional<IpFlashRecord> TankManager::fire_flasher(
    uint64_t tank_id,
    int64_t  now_ms)
{
    std::lock_guard<std::mutex> lock(tank_lock_);

    auto it = tanks_.find(tank_id);
    if (it == tanks_.end())            return std::nullopt;
    if (!it->second.flasher_enabled)   return std::nullopt; // Off = no energy waste
    if (it->second.state != TankState::ACTIVE) return std::nullopt;

    // Fire the flash
    uint32_t pinches = pinch_counts_[it->second.target_id];
    IpFlashRecord rec = flashers_[tank_id].fire(pinches, now_ms);

    it->second.flash_history.push_back(rec);

    // Log as movement event — scored
    MovementEvent evt{};
    evt.timestamp_ms = now_ms;
    evt.event_type   = "FLASH_FIRED";
    evt.from_port    = 0;
    evt.to_port      = 0;
    evt.detail       = "fake_ip=" + rec.fake_ip +
                       " timelock=" + rec.timelock;
    evt.score_delta  = 15; // Flash costs them score — NOISE
    it->second.tank_threat_score += 15;
    it->second.movement_history.push_back(evt);

    return rec;
}

std::vector<IpFlashRecord> TankManager::get_flash_history(
    uint32_t target_id) const
{
    std::lock_guard<std::mutex> lock(tank_lock_);
    std::vector<IpFlashRecord> out;
    for (const auto& p : tanks_) {
        if (p.second.target_id == target_id) {
            for (const auto& f : p.second.flash_history)
                out.push_back(f);
        }
    }
    return out;
}

// ── CORE 5: PORT HOP FOLLOWER ──────────────────────────────

bool TankManager::move_tank(uint64_t tank_id,
                            uint16_t new_port,
                            int64_t  now_ms)
{
    std::lock_guard<std::mutex> lock(tank_lock_);

    auto it = tanks_.find(tank_id);
    if (it == tanks_.end())                     return false;
    if (it->second.state != TankState::ACTIVE)  return false;

    uint16_t old_port = it->second.bound_port;
    it->second.bound_port = new_port;

    MovementEvent evt{};
    evt.timestamp_ms = now_ms;
    evt.event_type   = "PORT_HOP_FOLLOWED";
    evt.from_port    = old_port;
    evt.to_port      = new_port;
    evt.detail       = it->second.target_ip +
                       " hop: " + std::to_string(old_port) +
                       " → "    + std::to_string(new_port);
    evt.score_delta  = 25;
    it->second.tank_threat_score += 25;
    it->second.movement_history.push_back(evt);

    return true;
}

void TankManager::record_movement(uint64_t           tank_id,
                                  const std::string& event_type,
                                  uint16_t           from_port,
                                  uint16_t           to_port,
                                  const std::string& detail,
                                  uint16_t           score_delta,
                                  int64_t            now_ms)
{
    std::lock_guard<std::mutex> lock(tank_lock_);
    auto it = tanks_.find(tank_id);
    if (it == tanks_.end()) return;

    MovementEvent evt{};
    evt.timestamp_ms = now_ms;
    evt.event_type   = event_type;
    evt.from_port    = from_port;
    evt.to_port      = to_port;
    evt.detail       = detail;
    evt.score_delta  = score_delta;
    it->second.tank_threat_score += score_delta;
    it->second.movement_history.push_back(evt);
}

// ── CORE 6: HOT ZONE + JUDGE ───────────────────────────────

void TankManager::receive_judge_green_light(uint32_t target_id,
                                            uint64_t tank_id,
                                            int64_t  now_ms)
{
    // Fire the judge callback — Room 4 wired this to
    // engage_target() which calls zap_zero_tolerance()
    // GREEN LIGHT = ZAP + DROP immediately
    if (judge_callback_) {
        judge_callback_(target_id, tank_id, now_ms);
    }

    // Deploy safety net tank regardless
    redeploy_tank(tank_id, now_ms);
}

void TankManager::add_pinch(uint32_t target_id) {
    std::lock_guard<std::mutex> lock(tank_lock_);
    pinch_counts_[target_id]++;
}

uint8_t TankManager::get_pinch_count(uint32_t target_id) const {
    std::lock_guard<std::mutex> lock(tank_lock_);
    auto it = pinch_counts_.find(target_id);
    return (it != pinch_counts_.end()) ? it->second : 0;
}

// ── INTEL ACCESS ───────────────────────────────────────────

std::vector<MovementEvent>
TankManager::get_threat_history(uint32_t target_id) const {
    std::lock_guard<std::mutex> lock(tank_lock_);

    std::vector<MovementEvent> history;
    for (const auto& p : tanks_) {
        if (p.second.target_id == target_id) {
            for (const auto& evt : p.second.movement_history)
                history.push_back(evt);
        }
    }

    std::sort(history.begin(), history.end(),
              [](const MovementEvent& a, const MovementEvent& b) {
                  return a.timestamp_ms < b.timestamp_ms;
              });

    return history;
}

std::vector<const TankToken*>
TankManager::get_active_tanks(uint32_t target_id) const {
    std::lock_guard<std::mutex> lock(tank_lock_);
    std::vector<const TankToken*> out;
    for (const auto& p : tanks_) {
        if (p.second.target_id  == target_id &&
            p.second.state      == TankState::ACTIVE)
            out.push_back(&p.second);
    }
    return out;
}

const TankToken* TankManager::get_tank(uint64_t tank_id) const {
    std::lock_guard<std::mutex> lock(tank_lock_);
    auto it = tanks_.find(tank_id);
    return (it != tanks_.end()) ? &it->second : nullptr;
}

size_t TankManager::active_tank_count() const {
    std::lock_guard<std::mutex> lock(tank_lock_);
    size_t n = 0;
    for (const auto& p : tanks_)
        if (p.second.state == TankState::ACTIVE) n++;
    return n;
}

size_t TankManager::expired_tank_count() const {
    std::lock_guard<std::mutex> lock(tank_lock_);
    size_t n = 0;
    for (const auto& p : tanks_)
        if (p.second.state == TankState::EXPIRED) n++;
    return n;
}

size_t TankManager::total_tank_count() const {
    std::lock_guard<std::mutex> lock(tank_lock_);
    return tanks_.size();
}

} // namespace aizone
