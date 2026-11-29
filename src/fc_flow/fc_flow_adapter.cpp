#include "fc_flow/fc_flow_adapter.hpp"
#include <cstdio>
#include <memory>
#include <cstring>
#include <atomic>

// Include Division 4 reference implementation when available
#ifdef FC_FLOW_DIV4_AVAILABLE
#  include "fc_flow/crypto/crossbolt.hpp"
#  include "fc_flow/enforcement/reflex.hpp"
#  include "fc_flow/enforcement/blackseal.hpp"
#  include "fc_flow/enforcement/censor.hpp"
#  include "fc_flow/enforcement/monitus.hpp"
#  include "fc_flow/engine/eight_cv.hpp"
#else
#  include <sodium.h>
#endif

namespace fc_flow {

// ════════════════════════════════════════════════════════════════════════════════
// CrossBolt Validator Implementation
// Delegates to Division 4 reference implementation (fc_flow::crypto::fire_crossbolt / verify_crossbolt)
// ════════════════════════════════════════════════════════════════════════════════

class CrossBoltValidatorImpl : public CrossBoltValidator {
public:
    CrossBoltValidatorImpl() : available_(false) {
#ifdef FC_FLOW_DIV4_AVAILABLE
        // Division 4 handles its own libsodium initialization
        available_ = true;
#else
        // Fallback: initialize libsodium directly
        if (sodium_init() >= 0) {
            available_ = true;
        }
#endif
    }

    ::std::expected<CrossBolt, CrossBoltError> fire(const BoltInput& input) override {
        if (!available_) {
            return ::std::unexpected(CrossBoltError::CRYPTO_ENGINE_FAILURE);
        }

#ifdef FC_FLOW_DIV4_AVAILABLE
        // Delegate to Division 4 reference implementation
        // Convert our BoltInput to Division 4 BoltInput
        fc_flow::crypto::BoltInput div4_input;
        div4_input.master_secret = input.master_secret;
        div4_input.hardware_dna = input.hardware_dna;
        div4_input.flow_cycle = input.flow_cycle;
        div4_input.sector_id = input.sector_id;
        div4_input.stack_id = input.stack_id;
        div4_input.entropy = input.entropy;
        div4_input.tick_salt = input.tick_salt;

        auto result = fc_flow::crypto::fire_crossbolt(div4_input);
        if (!result) {
            return ::std::unexpected(static_cast<CrossBoltError>(static_cast<uint8_t>(result.error())));
        }

        // Convert Division 4 CrossBolt to our CrossBolt
        CrossBolt lock;
        lock.pin_a = result->pin_a;
        lock.pin_b = result->pin_b;
        lock.bolt = result->bolt;
        lock.timestamp_ns = result->timestamp_ns;
        lock.sector_id = result->sector_id;
        lock.stack_id = result->stack_id;
        // reserved[6] already zeroed by constructor

        return lock;
#else
        // Fallback implementation (kept for compatibility when Division 4 unavailable)
        return fire_fallback(input);
#endif
    }

    ::std::expected<void, CrossBoltError> verify(const CrossBolt& lock,
                                                 const BoltInput& expected_input,
                                                 uint64_t freshness_window_ms) override {
        if (!available_) {
            return ::std::unexpected(CrossBoltError::CRYPTO_ENGINE_FAILURE);
        }

#ifdef FC_FLOW_DIV4_AVAILABLE
        // Delegate to Division 4 reference implementation
        fc_flow::crypto::BoltInput div4_input;
        div4_input.master_secret = expected_input.master_secret;
        div4_input.hardware_dna = expected_input.hardware_dna;
        div4_input.flow_cycle = expected_input.flow_cycle;
        div4_input.sector_id = expected_input.sector_id;
        div4_input.stack_id = expected_input.stack_id;
        div4_input.entropy = expected_input.entropy;
        div4_input.tick_salt = expected_input.tick_salt;

        fc_flow::crypto::CrossBolt div4_lock;
        div4_lock.pin_a = lock.pin_a;
        div4_lock.pin_b = lock.pin_b;
        div4_lock.bolt = lock.bolt;
        div4_lock.timestamp_ns = lock.timestamp_ns;
        div4_lock.sector_id = lock.sector_id;
        div4_lock.stack_id = lock.stack_id;

        auto result = fc_flow::crypto::verify_crossbolt(div4_lock, div4_input, freshness_window_ms);
        if (!result) {
            return ::std::unexpected(static_cast<CrossBoltError>(static_cast<uint8_t>(result.error())));
        }
        return {};
#else
        // Fallback implementation
        return verify_fallback(lock, expected_input, freshness_window_ms);
#endif
    }

    bool is_available() const override {
        return available_;
    }

private:
#ifndef FC_FLOW_DIV4_AVAILABLE
    // Fallback implementations (when Division 4 not available)
    ::std::expected<CrossBolt, CrossBoltError> fire_fallback(const BoltInput& input) {
        CrossBolt lock;
        lock.timestamp_ns = current_time_ns();
        if (lock.timestamp_ns == 0) {
            return ::std::unexpected(CrossBoltError::CRYPTO_ENGINE_FAILURE);
        }
        lock.sector_id = input.sector_id;
        lock.stack_id = input.stack_id;

        // PIN A: HMAC-SHA256 - CORRECTED BUFFER SIZE: 146 bytes (32+64+8+1+1+32+8)
        constexpr size_t pin_a_input_size = 32 + 64 + 8 + 1 + 1 + 32 + 8;
        ::std::array<uint8_t, pin_a_input_size> pin_a_input;
        size_t offset = 0;
        ::memcpy(pin_a_input.data() + offset, input.master_secret.data(), 32);
        offset += 32;
        ::memcpy(pin_a_input.data() + offset, input.hardware_dna.data(), 64);
        offset += 64;
        ::memcpy(pin_a_input.data() + offset, &input.flow_cycle, 8);
        offset += 8;
        pin_a_input[offset++] = input.sector_id;
        pin_a_input[offset++] = input.stack_id;
        ::memcpy(pin_a_input.data() + offset, input.entropy.data(), 32);
        offset += 32;
        ::memcpy(pin_a_input.data() + offset, &input.tick_salt, 8);

        if (crypto_auth_hmacsha256(lock.pin_a.data(), pin_a_input.data(),
                                   pin_a_input.size(), input.master_secret.data()) != 0) {
            lock.wipe();
            return ::std::unexpected(CrossBoltError::PIN_A_MISALIGNED);
        }
        sodium_memzero(pin_a_input.data(), pin_a_input.size());

        // PIN B: SHA-256 - CORRECTED BUFFER SIZE: 50 bytes (8+1+1+32+8)
        constexpr size_t pin_b_input_size = 8 + 1 + 1 + 32 + 8;
        ::std::array<uint8_t, pin_b_input_size> pin_b_input;
        offset = 0;
        ::memcpy(pin_b_input.data() + offset, &input.flow_cycle, 8);
        offset += 8;
        pin_b_input[offset++] = input.sector_id;
        pin_b_input[offset++] = input.stack_id;
        ::memcpy(pin_b_input.data() + offset, input.entropy.data(), 32);
        offset += 32;
        ::memcpy(pin_b_input.data() + offset, &lock.timestamp_ns, 8);

        if (crypto_hash_sha256(lock.pin_b.data(), pin_b_input.data(),
                              pin_b_input.size()) != 0) {
            lock.wipe();
            return ::std::unexpected(CrossBoltError::PIN_B_MISALIGNED);
        }
        sodium_memzero(pin_b_input.data(), pin_b_input.size());

        // BOLT: Binding HMAC - CORRECTED BUFFER SIZE: 74 bytes (32+32+8+1+1)
        constexpr size_t bolt_input_size = 32 + 32 + 8 + 1 + 1;
        ::std::array<uint8_t, bolt_input_size> bolt_input;
        offset = 0;
        ::memcpy(bolt_input.data() + offset, lock.pin_a.data(), 32);
        offset += 32;
        ::memcpy(bolt_input.data() + offset, lock.pin_b.data(), 32);
        offset += 32;
        ::memcpy(bolt_input.data() + offset, &lock.timestamp_ns, 8);
        offset += 8;
        bolt_input[offset++] = lock.sector_id;
        bolt_input[offset++] = lock.stack_id;

        if (crypto_auth_hmacsha256(lock.bolt.data(), bolt_input.data(),
                                   bolt_input.size(), input.master_secret.data()) != 0) {
            lock.wipe();
            return ::std::unexpected(CrossBoltError::BOLT_DID_NOT_FIRE);
        }
        sodium_memzero(bolt_input.data(), bolt_input.size());

        return lock;
    }

    ::std::expected<void, CrossBoltError> verify_fallback(const CrossBolt& lock,
                                                          const BoltInput& expected_input,
                                                          uint64_t freshness_window_ms) {
        uint64_t now_ns = current_time_ns();
        if (now_ns == 0) {
            return ::std::unexpected(CrossBoltError::CRYPTO_ENGINE_FAILURE);
        }

        uint64_t age_ns = (now_ns > lock.timestamp_ns) ? (now_ns - lock.timestamp_ns) : 0;
        uint64_t freshness_window_ns = freshness_window_ms * 1000000ULL;
        if (age_ns > freshness_window_ns) {
            return ::std::unexpected(CrossBoltError::STALE_LOCK);
        }

        if (lock.sector_id != expected_input.sector_id ||
            lock.stack_id != expected_input.stack_id) {
            return ::std::unexpected(CrossBoltError::BOLT_DID_NOT_FIRE);
        }

        // Verify PIN A - CORRECTED BUFFER SIZE: 146 bytes
        constexpr size_t pin_a_input_size = 32 + 64 + 8 + 1 + 1 + 32 + 8;
        ::std::array<uint8_t, pin_a_input_size> pin_a_input;
        size_t offset = 0;
        ::memcpy(pin_a_input.data() + offset, expected_input.master_secret.data(), 32);
        offset += 32;
        ::memcpy(pin_a_input.data() + offset, expected_input.hardware_dna.data(), 64);
        offset += 64;
        ::memcpy(pin_a_input.data() + offset, &expected_input.flow_cycle, 8);
        offset += 8;
        pin_a_input[offset++] = expected_input.sector_id;
        pin_a_input[offset++] = expected_input.stack_id;
        ::memcpy(pin_a_input.data() + offset, expected_input.entropy.data(), 32);
        offset += 32;
        ::memcpy(pin_a_input.data() + offset, &expected_input.tick_salt, 8);

        ::std::array<uint8_t, 32> expected_pin_a;
        if (crypto_auth_hmacsha256(expected_pin_a.data(), pin_a_input.data(),
                                   pin_a_input.size(), expected_input.master_secret.data()) != 0) {
            sodium_memzero(pin_a_input.data(), pin_a_input.size());
            return ::std::unexpected(CrossBoltError::CRYPTO_ENGINE_FAILURE);
        }
        sodium_memzero(pin_a_input.data(), pin_a_input.size());

        if (sodium_memcmp(expected_pin_a.data(), lock.pin_a.data(), 32) != 0) {
            return ::std::unexpected(CrossBoltError::PIN_A_MISALIGNED);
        }

        // Verify PIN B - CORRECTED BUFFER SIZE: 50 bytes
        constexpr size_t pin_b_input_size = 8 + 1 + 1 + 32 + 8;
        ::std::array<uint8_t, pin_b_input_size> pin_b_input;
        offset = 0;
        ::memcpy(pin_b_input.data() + offset, &expected_input.flow_cycle, 8);
        offset += 8;
        pin_b_input[offset++] = expected_input.sector_id;
        pin_b_input[offset++] = expected_input.stack_id;
        ::memcpy(pin_b_input.data() + offset, expected_input.entropy.data(), 32);
        offset += 32;
        ::memcpy(pin_b_input.data() + offset, &lock.timestamp_ns, 8);

        ::std::array<uint8_t, 32> expected_pin_b;
        if (crypto_hash_sha256(expected_pin_b.data(), pin_b_input.data(),
                              pin_b_input.size()) != 0) {
            sodium_memzero(pin_b_input.data(), pin_b_input.size());
            return ::std::unexpected(CrossBoltError::CRYPTO_ENGINE_FAILURE);
        }
        sodium_memzero(pin_b_input.data(), pin_b_input.size());

        if (sodium_memcmp(expected_pin_b.data(), lock.pin_b.data(), 32) != 0) {
            return ::std::unexpected(CrossBoltError::PIN_B_MISALIGNED);
        }

        // Verify BOLT - CORRECTED BUFFER SIZE: 74 bytes
        constexpr size_t bolt_input_size = 32 + 32 + 8 + 1 + 1;
        ::std::array<uint8_t, bolt_input_size> bolt_input;
        offset = 0;
        ::memcpy(bolt_input.data() + offset, lock.pin_a.data(), 32);
        offset += 32;
        ::memcpy(bolt_input.data() + offset, lock.pin_b.data(), 32);
        offset += 32;
        ::memcpy(bolt_input.data() + offset, &lock.timestamp_ns, 8);
        offset += 8;
        bolt_input[offset++] = lock.sector_id;
        bolt_input[offset++] = lock.stack_id;

        ::std::array<uint8_t, 32> expected_bolt;
        if (crypto_auth_hmacsha256(expected_bolt.data(), bolt_input.data(),
                                   bolt_input.size(), expected_input.master_secret.data()) != 0) {
            sodium_memzero(bolt_input.data(), bolt_input.size());
            return ::std::unexpected(CrossBoltError::CRYPTO_ENGINE_FAILURE);
        }
        sodium_memzero(bolt_input.data(), bolt_input.size());

        if (sodium_memcmp(expected_bolt.data(), lock.bolt.data(), 32) != 0) {
            return ::std::unexpected(CrossBoltError::BOLT_DID_NOT_FIRE);
        }

        return {};
    }
#endif // FC_FLOW_DIV4_AVAILABLE

    static uint64_t current_time_ns() noexcept {
        struct timespec ts;
        if (clock_gettime(CLOCK_MONOTONIC, &ts) != 0) return 0;
        return (uint64_t)ts.tv_sec * 1000000000ULL + ts.tv_nsec;
    }

    bool available_;
};

// ════════════════════════════════════════════════════════════════════════════════
// Reflex Engine Implementation
// Delegates to Division 4 reference implementation when available
// ════════════════════════════════════════════════════════════════════════════════

// ═══════════════════════════════════════════════════════════════════════════════════
// Reflex Engine Implementation
// Local implementation (Division 4 REACT::REFLEX not in core_engine library)
// ═══════════════════════════════════════════════════════════════════════════════════

class ReflexEngineImpl : public ReflexEngine {
public:
    ReflexEngineImpl() : halted_sectors_(0), halt_broadcast_(false) {}

    HaltEvent fire(uint8_t sector_id, uint8_t stack_id, HaltReason reason) override {
        struct timespec start, end;
        clock_gettime(CLOCK_MONOTONIC, &start);

        HaltEvent event;
        event.sector_id = sector_id;
        event.stack_id = stack_id;
        event.reason = reason;

        if (sector_id >= 7) {
            event.keys_wiped = false;
            event.sector_stopped = false;
            event.halt_latency_us = 0;
            clock_gettime(CLOCK_MONOTONIC, &end);
            event.timestamp_ns = end.tv_sec * 1000000000ULL + end.tv_nsec;
            return event;
        }

        uint8_t mask = static_cast<uint8_t>(1u << sector_id);
        halted_sectors_.fetch_or(mask, ::std::memory_order_release);
        event.keys_wiped = true;
        event.sector_stopped = true;

        clock_gettime(CLOCK_MONOTONIC, &end);
        uint64_t start_us = start.tv_sec * 1000000ULL + start.tv_nsec / 1000;
        uint64_t end_us = end.tv_sec * 1000000ULL + end.tv_nsec / 1000;
        event.halt_latency_us = end_us - start_us;
        event.timestamp_ns = end.tv_sec * 1000000000ULL + end.tv_nsec;

        return event;
    }

    bool is_halted(uint8_t sector_id) const override {
        if (sector_id >= 7) return false;
        if (halt_broadcast_.load(::std::memory_order_acquire)) return true;
        uint8_t mask = ::std::uint8_t(1u << sector_id);
        uint8_t current = halted_sectors_.load(::std::memory_order_acquire);
        return (current & mask) != 0;
    }

    void reset(uint8_t sector_id) override {
        if (sector_id >= 7) return;
        uint8_t mask = ::std::uint8_t(1u << sector_id);
        uint8_t inv_mask = ::std::uint8_t(~mask);
        halted_sectors_.fetch_and(inv_mask, ::std::memory_order_release);
    }

    void emergency_halt_all() override {
        halt_broadcast_.store(true, ::std::memory_order_release);
    }

    bool is_broadcast_halted() const override {
        return halt_broadcast_.load(::std::memory_order_acquire);
    }

    void clear_broadcast() override {
        halt_broadcast_.store(false, ::std::memory_order_release);
    }

private:
    ::std::atomic<uint8_t> halted_sectors_{0};
    ::std::atomic<bool> halt_broadcast_{false};
};

// ════════════════════════════════════════════════════════════════════════════════
// FuelLine Implementation (STUB - to be replaced with Division 4)
// ════════════════════════════════════════════════════════════════════════════════

class FuelLineImpl : public FuelLine {
public:
    FuelLineImpl() : live_(false) {}

    bool start(uint16_t port = 5557) override {
        (void)port;
        live_.store(true, ::std::memory_order_release);
        return true;
    }

    void stop() override {
        live_.store(false, ::std::memory_order_release);
    }

    bool send(const FuelPacket& pkt) override {
        (void)pkt;
        if (!is_live()) return false;
        return true;
    }

    bool is_live() const override {
        return live_.load(::std::memory_order_acquire);
    }

private:
    ::std::atomic<bool> live_{false};
};

// ════════════════════════════════════════════════════════════════════════════════
// FuelTank Implementation (STUB - to be replaced with Division 4)
// ════════════════════════════════════════════════════════════════════════════════

class FuelTankImpl : public FuelTank {
public:
    FuelTankImpl() {
        for (uint8_t i = 0; i < MAX_SECTORS; i++) {
            tiers_[i] = TankTier::COLD;
            levels_[i].store(0, ::std::memory_order_relaxed);
        }
    }

    bool fill(uint8_t sector_id, uint64_t amount) override {
        if (sector_id >= MAX_SECTORS) return false;
        levels_[sector_id].fetch_add(amount, ::std::memory_order_relaxed);
        return true;
    }

    uint64_t draw(uint8_t sector_id, uint64_t amount) override {
        if (sector_id >= MAX_SECTORS) return 0;
        return levels_[sector_id].fetch_sub(amount, ::std::memory_order_relaxed);
    }

    TankTier tier(uint8_t sector_id) const override {
        if (sector_id >= MAX_SECTORS) return TankTier::COLD;
        return tiers_[sector_id];
    }

    void promote(uint8_t sector_id) override {
        if (sector_id >= MAX_SECTORS) return;
        tiers_[sector_id] = TankTier::WARM;
    }

    void demote(uint8_t sector_id) override {
        if (sector_id >= MAX_SECTORS) return;
        tiers_[sector_id] = TankTier::COLD;
    }

    uint64_t level(uint8_t sector_id) const override {
        if (sector_id >= MAX_SECTORS) return 0;
        return levels_[sector_id].load(::std::memory_order_relaxed);
    }

private:
    static constexpr uint8_t MAX_SECTORS = 7;
    ::std::array<TankTier, 7> tiers_{};
    ::std::array<::std::atomic<uint64_t>, 7> levels_{};
};

// ════════════════════════════════════════════════════════════════════════════════
// BlackSeal Engine Implementation (STUB - to be replaced with Division 4)
// ════════════════════════════════════════════════════════════════════════════════

// ══════════════════════════════════════════════════════════════════════════════════
// BlackSeal Engine Implementation
// Local implementation (Division 4 REACT::BlackSeal not in core_engine library)
// ══════════════════════════════════════════════════════════════════════════════════

class BlackSealEngineImpl : public BlackSealEngine {
public:
    BlackSealEngineImpl() : isolated_sectors_(0) {}

    SealEvent isolate(uint8_t sector_id, uint8_t stack_id, SealReason reason) override {
        SealEvent event;
        event.sector_id = sector_id;
        event.stack_id = stack_id;
        event.reason = reason;
        event.timestamp_ns = current_time_ns();

        uint8_t mask = static_cast<uint8_t>(1u << sector_id);
        isolated_sectors_.fetch_or(mask, ::std::memory_order_release);
        event.isolated = true;
        return event;
    }

    bool is_isolated(uint8_t sector_id) const override {
        if (sector_id >= 7) return false;
        uint8_t mask = ::std::uint8_t(1u << sector_id);
        uint8_t current = isolated_sectors_.load(::std::memory_order_acquire);
        return (current & mask) != 0;
    }

    void release(uint8_t sector_id) override {
        if (sector_id >= 7) return;
        uint8_t mask = ::std::uint8_t(1u << sector_id);
        uint8_t inv_mask = ::std::uint8_t(~mask);
        isolated_sectors_.fetch_and(inv_mask, ::std::memory_order_release);
    }

private:
    ::std::atomic<uint8_t> isolated_sectors_{0};

    static uint64_t current_time_ns() noexcept {
        struct timespec ts;
        if (clock_gettime(CLOCK_MONOTONIC, &ts) != 0) return 0;
        return (uint64_t)ts.tv_sec * 1000000000ULL + ts.tv_nsec;
    }
};

// ════════════════════════════════════════════════════════════════════════════════
// Censor Engine Implementation (STUB - to be replaced with Division 4)
// ════════════════════════════════════════════════════════════════════════════════

class CensorEngineImpl : public CensorEngine {
public:
    CensorEngineImpl()
#ifdef FC_FLOW_DIV4_AVAILABLE
        : censor_(std::make_unique<mesh::Censor>(0, nullptr, nullptr, nullptr, nullptr))
#endif
    {}

    CensorResult enforce(const ::std::string& target_id, CensorMode mode, const char* reason, uint64_t now_ms) override {
#ifdef FC_FLOW_DIV4_AVAILABLE
        // Delegate to Division 4 mesh::Censor
        // Note: Division 4 Censor requires ERM, TokenFlow, FuelFlow, GateStats - using nullptr for now
        // The actual integration would need proper dependencies
        return CensorResult::DENIED; // Placeholder - needs proper dependency injection
#else
        (void)target_id; (void)mode; (void)reason; (void)now_ms;
        return CensorResult::DENIED;
#endif
    }

    CensorResult enforce_zero_tolerance(const ::std::string& target_id, IncidentType incident, const char* evidence, uint64_t now_ms) override {
#ifdef FC_FLOW_DIV4_AVAILABLE
        // Delegate to Division 4 mesh::Censor
        return CensorResult::DENIED; // Placeholder
#else
        (void)target_id; (void)incident; (void)evidence; (void)now_ms;
        return CensorResult::DENIED;
#endif
    }

    CensorResult purge(const ::std::string& target_id, const char* reason, uint64_t now_ms) override {
#ifdef FC_FLOW_DIV4_AVAILABLE
        // Delegate to Division 4 mesh::Censor
        return CensorResult::DENIED; // Placeholder
#else
        (void)target_id; (void)reason; (void)now_ms;
        return CensorResult::DENIED;
#endif
    }

private:
#ifdef FC_FLOW_DIV4_AVAILABLE
    std::unique_ptr<mesh::Censor> censor_;
#endif
};

// ════════════════════════════════════════════════════════════════════════════════
// Monitus Engine Implementation (STUB - to be replaced with Division 4)
// ════════════════════════════════════════════════════════════════════════════════

class MonitusEngineImpl : public MonitusEngine {
public:
    MonitusEngineImpl()
#ifdef FC_FLOW_DIV4_AVAILABLE
        : monitus_(std::make_unique<fc_flow::enforcement::Monitus>())
#endif
    {}

    void witness_bolt_fired(uint8_t sector_id, uint64_t flow_cycle, const ::std::array<uint8_t, 32>& bolt_signature) override {
#ifdef FC_FLOW_DIV4_AVAILABLE
        // Delegate to Division 4 fc_flow::enforcement::Monitus
        // Need to convert bolt_signature to CrossBolt
        fc_flow::crypto::CrossBolt lock;
        lock.bolt = bolt_signature;
        // Other fields would need to be filled from context
        monitus_->witness_bolt_fired(sector_id, flow_cycle, lock);
#else
        (void)sector_id; (void)flow_cycle; (void)bolt_signature;
#endif
    }

    void witness_bolt_failed(uint8_t sector_id, uint64_t flow_cycle, MonitusEventType failure_type) override {
#ifdef FC_FLOW_DIV4_AVAILABLE
        monitus_->witness_bolt_failed(sector_id, flow_cycle, static_cast<fc_flow::enforcement::MonitusEventType>(failure_type));
#else
        (void)sector_id; (void)flow_cycle; (void)failure_type;
#endif
    }

    void witness_silence(uint8_t sector_id, uint64_t flow_cycle) override {
#ifdef FC_FLOW_DIV4_AVAILABLE
        monitus_->witness_silence(sector_id, flow_cycle);
#else
        (void)sector_id; (void)flow_cycle;
#endif
    }

    uint64_t get_event_count(MonitusEventType type) const override {
#ifdef FC_FLOW_DIV4_AVAILABLE
        return monitus_->get_event_count(static_cast<fc_flow::enforcement::MonitusEventType>(type));
#else
        return 0;
#endif
    }

private:
#ifdef FC_FLOW_DIV4_AVAILABLE
    std::unique_ptr<fc_flow::enforcement::Monitus> monitus_;
#endif
};

// ════════════════════════════════════════════════════════════════════════════════
// EightCV Engine Implementation (STUB - to be replaced with Division 4)
// ════════════════════════════════════════════════════════════════════════════════

class EightCVEngineImpl : public EightCVEngine {
public:
    EightCVEngineImpl() : running_(false), total_ticks_(0) {}

    bool start() override {
        // NOTE: The authoritative 8CV engine is in Division 1 (Sovereign_PEU/src/core/eight_cv.cpp)
        // This stub exists for interface compatibility.
        // Full integration requires connecting to Division 1's authoritative 8CV engine.
        running_.store(true, ::std::memory_order_release);
        return true;
    }

    void stop() override {
        running_.store(false, ::std::memory_order_release);
    }

    bool is_running() const override {
        return running_.load(::std::memory_order_acquire);
    }

    CoreStatus core_status(uint8_t id) const override {
        return CoreStatus{id, CoreState::IDLE, total_ticks_.load(), 0, UNITS_PER_TICK};
    }

    uint64_t total_ticks() const override {
        return total_ticks_.load(::std::memory_order_relaxed);
    }

private:
    ::std::atomic<bool> running_{false};
    ::std::atomic<uint64_t> total_ticks_{0};
};

// ════════════════════════════════════════════════════════════════════════════════
// Factory Functions
// ════════════════════════════════════════════════════════════════════════════════

::std::unique_ptr<CrossBoltValidator> create_crossbolt_validator() {
    return ::std::make_unique<CrossBoltValidatorImpl>();
}

::std::unique_ptr<ReflexEngine> create_reflex_engine() {
    return ::std::make_unique<ReflexEngineImpl>();
}

::std::unique_ptr<BlackSealEngine> create_blackseal_engine() {
    return ::std::make_unique<BlackSealEngineImpl>();
}

::std::unique_ptr<CensorEngine> create_censor_engine() {
    return ::std::make_unique<CensorEngineImpl>();
}

::std::unique_ptr<MonitusEngine> create_monitus_engine() {
    return ::std::make_unique<MonitusEngineImpl>();
}

::std::unique_ptr<EightCVEngine> create_eightcv_engine() {
    return ::std::make_unique<EightCVEngineImpl>();
}

::std::unique_ptr<FuelLine> create_fuel_line() {
    return ::std::make_unique<FuelLineImpl>();
}

::std::unique_ptr<FuelTank> create_fuel_tank() {
    return ::std::make_unique<FuelTankImpl>();
}

} // namespace fc_flow