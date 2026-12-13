#pragma once

#include <cstdint>
#include <mutex>
#include <atomic>
#include <iostream>

// ═══════════════════════════════════════════════════════
// ENERGY BANK
// Pre-checked clean energy — off the hot path
// Rooms draw instantly — no re-check on draw
// Emergency reserve — zap-only pool
// Naturally capped — cannot over-fire
// ═══════════════════════════════════════════════════════

#define BANK_MAX_CAPACITY   1800   // 6 rooms × 300
#define EMERGENCY_RESERVE    300   // Buzzkill only
#define EMERGENCY_MAX        300
#define REFILL_AMOUNT         50

enum class EnergyType : uint8_t {
    STABILIZED = 0,   // AI feed pool
    EMERGENCY  = 1    // Zap reserve
};

class EnergyBank {
public:
    EnergyBank();

    void     deposit(uint32_t amount, EnergyType type);
    uint32_t draw(uint32_t amount);
    uint32_t draw_emergency(uint32_t amount);
    void     background_refill();

    uint32_t main_pool()      const { return main_pool_;      }
    uint32_t emergency_pool() const { return emergency_pool_; }

private:
    std::atomic<uint32_t> main_pool_;
    std::atomic<uint32_t> emergency_pool_;
    std::atomic<bool>     refill_running_;
    mutable std::mutex    lock_;

    void log(const std::string& msg);
};
