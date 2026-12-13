#include "energy_bank.hpp"
#include <algorithm>
#include <thread>

EnergyBank::EnergyBank()
    : main_pool_(0)
    , emergency_pool_(EMERGENCY_RESERVE)
    , refill_running_(false)
{}

void EnergyBank::deposit(uint32_t amount, EnergyType type) {
    std::lock_guard<std::mutex> lock(lock_);
    if (type == EnergyType::STABILIZED) {
        uint32_t cur = main_pool_.load();
        main_pool_ = std::min(cur + amount,
                              (uint32_t)BANK_MAX_CAPACITY);
    } else {
        uint32_t cur = emergency_pool_.load();
        emergency_pool_ = std::min(cur + amount,
                                   (uint32_t)EMERGENCY_MAX);
    }
}

uint32_t EnergyBank::draw(uint32_t amount) {
    std::lock_guard<std::mutex> lock(lock_);
    uint32_t cur    = main_pool_.load();
    uint32_t actual = std::min(amount, cur);
    main_pool_      = cur - actual;
    return actual;
}

uint32_t EnergyBank::draw_emergency(uint32_t amount) {
    std::lock_guard<std::mutex> lock(lock_);
    uint32_t cur    = emergency_pool_.load();
    uint32_t actual = std::min(amount, cur);
    emergency_pool_ = cur - actual;
    log("EMERGENCY DRAW: " + std::to_string(actual)
        + " | RESERVE: " + std::to_string(cur - actual));
    return actual;
}

void EnergyBank::background_refill() {
    if (refill_running_.exchange(true)) return;
    std::thread([this]() {
        // Off hot path — deposit clean energy
        deposit(REFILL_AMOUNT, EnergyType::STABILIZED);
        log("BACKGROUND REFILL — "
            + std::to_string(REFILL_AMOUNT) + " deposited");
        refill_running_ = false;
    }).detach();
}

void EnergyBank::log(const std::string& msg) {
    std::cout << "[ENERGY_BANK] " << msg << "\n";
}
