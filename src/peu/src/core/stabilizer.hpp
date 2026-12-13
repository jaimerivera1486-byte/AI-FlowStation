#pragma once

#include "energy_bank.hpp"
#include <cstdint>
#include <map>
#include <mutex>
#include <iostream>

// ═══════════════════════════════════════════════════════
// STABILIZER — OPTIMIZER FLIPPED AS RATE LIMITER
// Takes 50 units from each room every tick
// Feeds AI at controlled rate — live but chill
// Not a flood — not text and wait — controlled reactive
// Juan Rivera — invented this
// ═══════════════════════════════════════════════════════

#define STABILIZER_TAX   50    // Per room per tick
#define AI_FEED_RATE     30    // Fed to bank per cycle

class Stabilizer {
public:
    Stabilizer();

    void collect_tax(std::map<uint8_t, uint32_t>& room_energy);
    void stabilize(std::map<uint8_t, uint32_t>& room_energy,
                   EnergyBank& bank);

    uint32_t get_pool() const;

private:
    uint32_t           pool_;
    const uint32_t     tax_per_room_;
    mutable std::mutex lock_;

    void log(const std::string& msg);
};
