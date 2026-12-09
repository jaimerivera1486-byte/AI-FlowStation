#include "stabilizer.hpp"
#include <algorithm>

Stabilizer::Stabilizer()
    : pool_(0)
    , tax_per_room_(STABILIZER_TAX)
{}

void Stabilizer::collect_tax(
    std::map<uint8_t, uint32_t>& room_energy
) {
    std::lock_guard<std::mutex> lock(lock_);
    uint32_t collected = 0;
    for (auto& [id, energy] : room_energy) {
        if (energy >= tax_per_room_) {
            energy    -= tax_per_room_;
            collected += tax_per_room_;
        }
    }
    pool_ += collected;
    log("TAX COLLECTED: " + std::to_string(collected)
        + " | POOL: "     + std::to_string(pool_));
}

void Stabilizer::stabilize(
    std::map<uint8_t, uint32_t>& room_energy,
    EnergyBank& bank
) {
    collect_tax(room_energy);
    std::lock_guard<std::mutex> lock(lock_);
    if (pool_ >= AI_FEED_RATE) {
        pool_ -= AI_FEED_RATE;
        bank.deposit(AI_FEED_RATE, EnergyType::STABILIZED);
        log("AI FEED: " + std::to_string(AI_FEED_RATE)
            + " | POOL: " + std::to_string(pool_));
    }
}

uint32_t Stabilizer::get_pool() const {
    std::lock_guard<std::mutex> lock(lock_);
    return pool_;
}

void Stabilizer::log(const std::string& msg) {
    std::cout << "[STABILIZER] " << msg << "\n";
}
