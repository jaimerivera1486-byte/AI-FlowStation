#include "crypto/crossbolt.hpp"
#include <openssl/evp.h>
#include <openssl/hmac.h>
#include <openssl/sha.h>
#include <cstring>
#include <ctime>
#include <chrono>

namespace mesh::crypto {

CrossBolt::CrossBolt() {
    pin_a.fill(0);
    pin_b.fill(0);
    bolt.fill(0);
    timestamp_ns = 0;
    sector_id = 0;
    stack_id = 0;
    std::memset(reserved, 0, sizeof(reserved));
}

void CrossBolt::wipe() {
    pin_a.fill(0);
    pin_b.fill(0);
    bolt.fill(0);
    timestamp_ns = 0;
    sector_id = 0;
    stack_id = 0;
    std::memset(reserved, 0, sizeof(reserved));
}

void BoltInput::wipe() {
    master_secret.fill(0);
    hardware_dna.fill(0);
    flow_cycle = 0;
    sector_id = 0;
    stack_id = 0;
    entropy.fill(0);
    tick_salt = 0;
}

static uint64_t current_time_ns() noexcept {
    auto now = std::chrono::high_resolution_clock::now();
    auto ns = std::chrono::duration_cast<std::chrono::nanoseconds>(
                  now.time_since_epoch()
              ).count();
    return static_cast<uint64_t>(ns);
}

const char* crossbolt_error_to_string(CrossBoltError err) noexcept {
    switch (err) {
        case CrossBoltError::NONE:               return "NONE";
        case CrossBoltError::PIN_A_MISALIGNED:   return "PIN_A_MISALIGNED";
        case CrossBoltError::PIN_B_MISALIGNED:   return "PIN_B_MISALIGNED";
        case CrossBoltError::BOLT_DID_NOT_FIRE:  return "BOLT_DID_NOT_FIRE";
        case CrossBoltError::CRYPTO_ENGINE_FAILURE: return "CRYPTO_ENGINE_FAILURE";
        case CrossBoltError::STALE_LOCK:         return "STALE_LOCK";
        case CrossBoltError::REPLAY_DETECTED:    return "REPLAY_DETECTED";
        default:                                 return "UNKNOWN";
    }
}

std::pair<CrossBolt, CrossBoltError> fire_crossbolt(const BoltInput& input) noexcept {
    CrossBolt lock;
    lock.timestamp_ns = current_time_ns();
    if (lock.timestamp_ns == 0) {
        return {lock, CrossBoltError::CRYPTO_ENGINE_FAILURE};
    }
    lock.sector_id = input.sector_id;
    lock.stack_id = input.stack_id;

    // ── PIN A: HMAC-SHA256 (keyed witness) ──
    // Input: master_secret(32) | hardware_dna(64) | flow_cycle(8) | sector(1) | stack(1) | entropy(32) | tick_salt(8)
    constexpr size_t pin_a_input_size = 32 + 64 + 8 + 1 + 1 + 32 + 8;
    std::vector<uint8_t> pin_a_input(pin_a_input_size);
    size_t off = 0;
    std::memcpy(pin_a_input.data() + off, input.master_secret.data(), 32); off += 32;
    std::memcpy(pin_a_input.data() + off, input.hardware_dna.data(), 64); off += 64;
    std::memcpy(pin_a_input.data() + off, &input.flow_cycle, 8); off += 8;
    pin_a_input[off++] = input.sector_id;
    pin_a_input[off++] = input.stack_id;
    std::memcpy(pin_a_input.data() + off, input.entropy.data(), 32); off += 32;
    std::memcpy(pin_a_input.data() + off, &input.tick_salt, 8);

    unsigned int pin_a_len = 32;
    if (!HMAC(EVP_sha256(),
              input.master_secret.data(), static_cast<int>(input.master_secret.size()),
              pin_a_input.data(), static_cast<int>(pin_a_input.size()),
              lock.pin_a.data(), &pin_a_len)) {
        lock.wipe();
        return {lock, CrossBoltError::CRYPTO_ENGINE_FAILURE};
    }
    OPENSSL_cleanse(pin_a_input.data(), pin_a_input.size());

    // ── PIN B: SHA-256 with timestamp binding ──
    // Input: flow_cycle(8) | sector(1) | stack(1) | entropy(32) | timestamp_ns(8)
    constexpr size_t pin_b_input_size = 8 + 1 + 1 + 32 + 8;
    std::vector<uint8_t> pin_b_input(pin_b_input_size);
    off = 0;
    std::memcpy(pin_b_input.data() + off, &input.flow_cycle, 8); off += 8;
    pin_b_input[off++] = input.sector_id;
    pin_b_input[off++] = input.stack_id;
    std::memcpy(pin_b_input.data() + off, input.entropy.data(), 32); off += 32;
    std::memcpy(pin_b_input.data() + off, &lock.timestamp_ns, 8);

    unsigned int pin_b_len = 32;
    if (!SHA256(pin_b_input.data(), static_cast<int>(pin_b_input.size()),
                lock.pin_b.data())) {
        lock.wipe();
        OPENSSL_cleanse(pin_b_input.data(), pin_b_input.size());
        return {lock, CrossBoltError::CRYPTO_ENGINE_FAILURE};
    }
    OPENSSL_cleanse(pin_b_input.data(), pin_b_input.size());

    // ── BOLT: Binding HMAC ──
    // Input: pin_a(32) | pin_b(32) | timestamp_ns(8) | sector(1) | stack(1)
    constexpr size_t bolt_input_size = 32 + 32 + 8 + 1 + 1;
    std::vector<uint8_t> bolt_input(bolt_input_size);
    off = 0;
    std::memcpy(bolt_input.data() + off, lock.pin_a.data(), 32); off += 32;
    std::memcpy(bolt_input.data() + off, lock.pin_b.data(), 32); off += 32;
    std::memcpy(bolt_input.data() + off, &lock.timestamp_ns, 8); off += 8;
    bolt_input[off++] = lock.sector_id;
    bolt_input[off++] = lock.stack_id;

    unsigned int bolt_len = 32;
    if (!HMAC(EVP_sha256(),
              input.master_secret.data(), static_cast<int>(input.master_secret.size()),
              bolt_input.data(), static_cast<int>(bolt_input.size()),
              lock.bolt.data(), &bolt_len)) {
        lock.wipe();
        OPENSSL_cleanse(bolt_input.data(), bolt_input.size());
        return {lock, CrossBoltError::BOLT_DID_NOT_FIRE};
    }
    OPENSSL_cleanse(bolt_input.data(), bolt_input.size());

    return {lock, CrossBoltError::NONE};
}

CrossBoltError verify_crossbolt(
    const CrossBolt& lock,
    const BoltInput& expected_input,
    uint64_t freshness_window_ms
) noexcept {
    // Freshness check
    uint64_t now_ns = current_time_ns();
    if (now_ns == 0) {
        return CrossBoltError::CRYPTO_ENGINE_FAILURE;
    }
    uint64_t age_ns = (now_ns > lock.timestamp_ns) ? (now_ns - lock.timestamp_ns) : 0;
    uint64_t freshness_window_ns = freshness_window_ms * 1000000ULL;
    if (age_ns > freshness_window_ns) {
        return CrossBoltError::STALE_LOCK;
    }

    // Sector/stack binding
    if (lock.sector_id != expected_input.sector_id) {
        return CrossBoltError::BOLT_DID_NOT_FIRE;
    }
    if (lock.stack_id != expected_input.stack_id) {
        return CrossBoltError::BOLT_DID_NOT_FIRE;
    }

    // ── Verify PIN A ──
    constexpr size_t pin_a_input_size = 32 + 64 + 8 + 1 + 1 + 32 + 8;
    std::vector<uint8_t> pin_a_input(pin_a_input_size);
    size_t off = 0;
    std::memcpy(pin_a_input.data() + off, expected_input.master_secret.data(), 32); off += 32;
    std::memcpy(pin_a_input.data() + off, expected_input.hardware_dna.data(), 64); off += 64;
    std::memcpy(pin_a_input.data() + off, &expected_input.flow_cycle, 8); off += 8;
    pin_a_input[off++] = expected_input.sector_id;
    pin_a_input[off++] = expected_input.stack_id;
    std::memcpy(pin_a_input.data() + off, expected_input.entropy.data(), 32); off += 32;
    std::memcpy(pin_a_input.data() + off, &expected_input.tick_salt, 8);

    std::array<uint8_t, 32> expected_pin_a;
    unsigned int pin_a_len = 32;
    if (!HMAC(EVP_sha256(),
              expected_input.master_secret.data(),
              static_cast<int>(expected_input.master_secret.size()),
              pin_a_input.data(), static_cast<int>(pin_a_input.size()),
              expected_pin_a.data(), &pin_a_len)) {
        OPENSSL_cleanse(pin_a_input.data(), pin_a_input.size());
        return CrossBoltError::CRYPTO_ENGINE_FAILURE;
    }
    OPENSSL_cleanse(pin_a_input.data(), pin_a_input.size());

    if (std::memcmp(expected_pin_a.data(), lock.pin_a.data(), 32) != 0) {
        return CrossBoltError::PIN_A_MISALIGNED;
    }

    // ── Verify PIN B ──
    constexpr size_t pin_b_input_size = 8 + 1 + 1 + 32 + 8;
    std::vector<uint8_t> pin_b_input(pin_b_input_size);
    off = 0;
    std::memcpy(pin_b_input.data() + off, &expected_input.flow_cycle, 8); off += 8;
    pin_b_input[off++] = expected_input.sector_id;
    pin_b_input[off++] = expected_input.stack_id;
    std::memcpy(pin_b_input.data() + off, expected_input.entropy.data(), 32); off += 32;
    std::memcpy(pin_b_input.data() + off, &lock.timestamp_ns, 8);

    std::array<uint8_t, 32> expected_pin_b;
    if (!SHA256(pin_b_input.data(), static_cast<int>(pin_b_input.size()),
                expected_pin_b.data())) {
        OPENSSL_cleanse(pin_b_input.data(), pin_b_input.size());
        return CrossBoltError::CRYPTO_ENGINE_FAILURE;
    }
    OPENSSL_cleanse(pin_b_input.data(), pin_b_input.size());

    if (std::memcmp(expected_pin_b.data(), lock.pin_b.data(), 32) != 0) {
        return CrossBoltError::PIN_B_MISALIGNED;
    }

    // ── Verify BOLT ──
    constexpr size_t bolt_input_size = 32 + 32 + 8 + 1 + 1;
    std::vector<uint8_t> bolt_input(bolt_input_size);
    off = 0;
    std::memcpy(bolt_input.data() + off, lock.pin_a.data(), 32); off += 32;
    std::memcpy(bolt_input.data() + off, lock.pin_b.data(), 32); off += 32;
    std::memcpy(bolt_input.data() + off, &lock.timestamp_ns, 8); off += 8;
    bolt_input[off++] = lock.sector_id;
    bolt_input[off++] = lock.stack_id;

    std::array<uint8_t, 32> expected_bolt;
    unsigned int bolt_len = 32;
    if (!HMAC(EVP_sha256(),
              expected_input.master_secret.data(),
              static_cast<int>(expected_input.master_secret.size()),
              bolt_input.data(), static_cast<int>(bolt_input.size()),
              expected_bolt.data(), &bolt_len)) {
        OPENSSL_cleanse(bolt_input.data(), bolt_input.size());
        return CrossBoltError::CRYPTO_ENGINE_FAILURE;
    }
    OPENSSL_cleanse(bolt_input.data(), bolt_input.size());

    if (std::memcmp(expected_bolt.data(), lock.bolt.data(), 32) != 0) {
        return CrossBoltError::BOLT_DID_NOT_FIRE;
    }

    return CrossBoltError::NONE;
}

} // namespace mesh::crypto
