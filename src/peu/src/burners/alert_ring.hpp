#pragma once
#include <atomic>
#include <cstdint>
#include <cstdio>
#include <array>

// ═══════════════════════════════════════════════════════════════════════════
// Lock-free Single-Producer Single-Consumer ring buffer for gate alerts.
// The hot path (record_miss) WRITES — zero syscalls, just atomic store.
// A drain call (outside hot path) READS and prints.
// ═══════════════════════════════════════════════════════════════════════════

namespace mesh {

struct AlertEntry {
    uint8_t  room_id   = 0;
    uint8_t  level     = 0;   // 1=WARNING 2=CRITICAL
    float    miss_rate = 0.f;
    bool     valid     = false;
};

// 64 slots — power-of-2 for cheap modulo via bitmask
static constexpr size_t ALERT_RING_SIZE = 64;
static constexpr size_t ALERT_RING_MASK = ALERT_RING_SIZE - 1;

class AlertRing {
public:
    // Called from hot path — NO syscalls, NO locks
    // Returns false if ring is full (alert dropped, never blocks)
    bool push(uint8_t room_id, uint8_t level, float miss_rate) noexcept {
        size_t head = head_.load(std::memory_order_relaxed);
        size_t next = (head + 1) & ALERT_RING_MASK;

        // Full — drop silently rather than stall the hot path
        if (next == tail_.load(std::memory_order_acquire)) {
            dropped_.fetch_add(1, std::memory_order_relaxed);
            return false;
        }

        buf_[head] = AlertEntry{room_id, level, miss_rate, true};
        head_.store(next, std::memory_order_release);
        return true;
    }

    // Called from drain thread / end of bench — safe to printf here
    void drain() noexcept {
        size_t tail = tail_.load(std::memory_order_relaxed);
        while (tail != head_.load(std::memory_order_acquire)) {
            AlertEntry& e = buf_[tail];
            if (e.level == 2) {
                printf("[PREDATOR CRITICAL] Room %d miss rate: %.1f%%"
                       " — ATTACK DETECTED\n",
                       e.room_id, e.miss_rate * 100.f);
            } else {
                printf("[PREDATOR WARNING] Room %d miss rate: %.1f%%\n",
                       e.room_id, e.miss_rate * 100.f);
            }
            e.valid = false;
            tail = (tail + 1) & ALERT_RING_MASK;
            tail_.store(tail, std::memory_order_release);
        }

        uint32_t d = dropped_.exchange(0, std::memory_order_relaxed);
        if (d > 0) {
            printf("[ALERT RING] %u alerts dropped (ring full)\n", d);
        }
    }

    size_t pending() const noexcept {
        size_t h = head_.load(std::memory_order_acquire);
        size_t t = tail_.load(std::memory_order_acquire);
        return (h - t) & ALERT_RING_MASK;
    }

private:
    alignas(64) std::array<AlertEntry, ALERT_RING_SIZE> buf_{};

    // Separate cache lines — prevent false sharing between producer/consumer
    alignas(64) std::atomic<size_t>   head_{0};
    alignas(64) std::atomic<size_t>   tail_{0};
    alignas(64) std::atomic<uint32_t> dropped_{0};
};

// Process-wide singleton — one ring shared across all GateStats instances
inline AlertRing& global_alert_ring() {
    static AlertRing ring;
    return ring;
}

} // namespace mesh
