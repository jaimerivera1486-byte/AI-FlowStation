#include "eight_cv.hpp"
#include <iostream>
#include <chrono>
#include <algorithm>

// ═══════════════════════════════════════════════════════
// 8CV — 8 CORE VELOCITY ENGINE IMPLEMENTATION
// Every 0.27s — replenish → flow → stabilize → validate
// This is what makes the mesh live reactive
// Not text and wait — continuous live validation
// ═══════════════════════════════════════════════════════

namespace mesh {

EightCV::EightCV(
    FCFlowCore&  flow,
    Stabilizer&  stabilizer,
    EnergyBank&  bank
)
    : flow_(flow)
    , stabilizer_(stabilizer)
    , bank_(bank)
    , running_(false)
    , tick_count_(0)
    , grace_ticks_(15)  // 15 ticks warmup = ~4 seconds
{
    // Initialize all 6 room energy pools
    for (uint8_t r = 0; r < TOTAL_ROOMS; r++) {
        room_energy_[r] = ROOM_ENERGY_UNITS;
    }
    log("8CV CONSTRUCTED — 6 rooms × 300 units = 1800 total");
}

EightCV::~EightCV() {
    shutdown();
}

// ── IGNITION — blocking loop ─────────────────────────

void EightCV::ignite() {
    running_ = true;

    log("══════════════════════════════════════");
    log("8CV ENGINE IGNITING");
    log("TICK: 0.27s | ROOMS: 6 | MESH: 1800 units");
    log("══════════════════════════════════════");

    // Collect stabilizer tax before first tick
    stabilizer_.collect_tax(room_energy_);
    log("STABILIZER TAX COLLECTED — 50/room reserved");
    log("NET ACTIVE: 250/room | BEACON ONLINE");

    while (running_) {
        auto tick_start = std::chrono::steady_clock::now();

        tick();

        // Precise 0.27s timing
        auto elapsed = std::chrono::duration_cast<
            std::chrono::microseconds>(
                std::chrono::steady_clock::now() - tick_start
            ).count();

        int64_t sleep_us = TICK_INTERVAL_US - elapsed;
        if (sleep_us > 0) {
            std::this_thread::sleep_for(
                std::chrono::microseconds(sleep_us));
        }
    }

    log("8CV ENGINE STOPPED");
}

// ── IGNITE ASYNC — non-blocking ──────────────────────

void EightCV::ignite_async() {
    engine_thread_ = std::thread([this]() {
        ignite();
    });
    engine_thread_.detach();
    log("8CV ENGINE ASYNC — running in background");
}

void EightCV::shutdown() {
    if (!running_) return;
    running_ = false;
    log("8CV ENGINE SHUTDOWN — MESH OFFLINE");
}

// ── MAIN TICK ────────────────────────────────────────

void EightCV::tick() {
    tick_count_++;

    // Grace period — let rooms warm up
    if (tick_count_ <= grace_ticks_) {
        if (tick_count_ == 1 || tick_count_ == grace_ticks_) {
            log("GRACE TICK " + std::to_string(tick_count_)
                + "/" + std::to_string(grace_ticks_));
        }
        return;
    }

    // ── PIPELINE (every tick) ────────────────────────
    // 1. Replenish room energy pools
    replenish_energy();

    // 2. Run figure-8 token flow
    flow_.run_cycle(room_energy_);

    // 3. Stabilizer taxes rooms → feeds bank → feeds AI
    stabilizer_.stabilize(room_energy_, bank_);

    // 4. Background refill — Cookie Monster + TuRF
    //    validated OFF the hot path — never blocks tick
    bank_.background_refill();

    // 5. Validate all tokens in flight
    //    Any poison = instant zap — no waiting
    validate_tokens();

    // 6. Health check — catch critical energy rooms
    check_room_health();
}

// ── REPLENISH ─────────────────────────────────────────

void EightCV::replenish_energy() {
    std::lock_guard<std::mutex> lock(energy_lock_);
    for (uint8_t r = 0; r < TOTAL_ROOMS; r++) {
        room_energy_[r] = std::min(
            room_energy_[r] + static_cast<uint32_t>(TICK_REPLENISH),
            static_cast<uint32_t>(ROOM_ENERGY_UNITS)
        );
    }
}

// ── TOKEN VALIDATION ─────────────────────────────────

void EightCV::validate_tokens() {
    int64_t now_ms = std::chrono::duration_cast<std::chrono::seconds>(
        std::chrono::system_clock::now().time_since_epoch()).count();
    // Every token in mesh validated every tick
    // This is predator mode — live not reactive
    auto tokens = flow_.get_tokens_in_flight();

    for (auto& token : tokens) {
        if (!token.is_alive(now_ms)) {
            log("⚡ INVALID TOKEN — room "
                + std::to_string(token.source_room)
                + " → BUZZKILL");

            // Draw from emergency reserve — bounded zap
            bank_.draw_emergency(BUZZKILL_ZAP_COST);
        }
    }
}

// ── ROOM HEALTH ──────────────────────────────────────

void EightCV::check_room_health() {
    std::lock_guard<std::mutex> lock(energy_lock_);
    for (uint8_t r = 0; r < TOTAL_ROOMS; r++) {
        if (room_energy_[r] < ROOM_CRITICAL_THRESH) {
            log("⚠ ROOM " + std::to_string(r)
                + " CRITICAL — "
                + std::to_string(room_energy_[r])
                + " units");
        }
    }
}

// ── ENERGY ACCESS ────────────────────────────────────

uint32_t EightCV::get_room_energy(uint8_t room_id) {
    std::lock_guard<std::mutex> lock(energy_lock_);
    auto it = room_energy_.find(room_id);
    return (it != room_energy_.end()) ? it->second : 0;
}

// ── STATUS PRINT ─────────────────────────────────────

void EightCV::print_status() {
    std::lock_guard<std::mutex> lock(energy_lock_);
    std::cout << "\n╔══════════════════════════════════╗\n";
    std::cout <<   "║     8CV ENGINE STATUS            ║\n";
    std::cout <<   "╚══════════════════════════════════╝\n";
    std::cout << "  Tick count : " << tick_count_.load() << "\n";
    std::cout << "  Running    : "
              << (running_ ? "YES" : "NO") << "\n";
    for (uint8_t r = 0; r < TOTAL_ROOMS; r++) {
        std::cout << "  Room " << (int)r
                  << " energy: " << room_energy_[r]
                  << " / " << ROOM_ENERGY_UNITS << "\n";
    }
    std::cout << "\n";
}

// ── LOG ──────────────────────────────────────────────

void EightCV::log(const std::string& msg) {
    auto ts = std::chrono::duration_cast<
        std::chrono::milliseconds>(
            std::chrono::system_clock::now()
                .time_since_epoch()).count();
    std::cout << "[8CV] [" << ts << "] " << msg << "\n";
}

} // namespace mesh
