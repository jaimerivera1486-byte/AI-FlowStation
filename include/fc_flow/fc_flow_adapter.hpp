#pragma once

// ════════════════════════════════════════════════════════════════════════════════
// AI-FlowStation Division 5 — FC_FLOW Adapter
// Wraps Division 4 (FC_FLOW) fuel lifecycle and 8CV engineering components
// Components: CrossBolt, REFLEX, BlackSeal, Censor, Monitus, REACT, Slingshot,
//             EightCV, FuelLine, FuelTank, SovereignFuel, LogicLock, EvoFuse,
//             Vortex, Interceptor, AiZQuaD
// ════════════════════════════════════════════════════════════════════════════════

#ifndef FC_FLOW_ADAPTER_HPP
#define FC_FLOW_ADAPTER_HPP

#include <cstdint>
#include <cstddef>
#include <string>
#include <array>
#include <memory>
#include <atomic>
#include <mutex>
#include <chrono>
#include <vector>
#include <expected>
#include <map>

namespace fc_flow {

// ── Sector IDs (matches fc_flow/engine/eight_cv.hpp) ──
enum class SectorId : uint8_t {
    S0_SOVEREIGN_FUEL = 0,
    S1_LOGIC_LOCK = 1,
    S2_EVOFUSE = 2,
    S3_VORTEX = 3,
    S4_INTERCEPTOR = 4,
    S5_AIZQUAD = 5,
    S6_FLOWSTATION = 6
};

// ── CrossBolt Types (matching Division 4 fc_flow/crypto/crossbolt_lock.hpp) ──
enum class CrossBoltError : uint8_t {
    PIN_A_MISALIGNED = 1,
    PIN_B_MISALIGNED = 2,
    BOLT_DID_NOT_FIRE = 3,
    CRYPTO_ENGINE_FAILURE = 4,
    STALE_LOCK = 5,
    REPLAY_DETECTED = 6
};

struct BoltInput {
    ::std::array<uint8_t, 32> master_secret;
    ::std::array<uint8_t, 64> hardware_dna;
    uint64_t flow_cycle;
    uint8_t sector_id;
    uint8_t stack_id;
    ::std::array<uint8_t, 32> entropy;
    uint64_t tick_salt;

    void wipe() noexcept {
        master_secret.fill(0);
        hardware_dna.fill(0);
        flow_cycle = 0;
        sector_id = 0;
        stack_id = 0;
        entropy.fill(0);
        tick_salt = 0;
    }
};

// Division 4 CrossBolt layout (112 bytes, 8-byte aligned)
struct alignas(8) CrossBolt {
    ::std::array<uint8_t, 32> pin_a;
    ::std::array<uint8_t, 32> pin_b;
    ::std::array<uint8_t, 32> bolt;
    uint64_t timestamp_ns;
    uint8_t sector_id;
    uint8_t stack_id;
    uint8_t reserved[6];

    CrossBolt() noexcept {
        wipe();
    }

    void wipe() noexcept {
        pin_a.fill(0);
        pin_b.fill(0);
        bolt.fill(0);
        timestamp_ns = 0;
        sector_id = 0;
        stack_id = 0;
        for (int i = 0; i < 6; ++i) reserved[i] = 0;
    }
};

static_assert(sizeof(CrossBolt) == 112, "CrossBolt must be 112 bytes");
static_assert(alignof(CrossBolt) == 8, "CrossBolt must be 8-byte aligned");

// ── CrossBolt Validator Interface ──
class CrossBoltValidator {
public:
    virtual ~CrossBoltValidator() = default;

    // Fire a CrossBolt (dual-witness: HMAC-SHA256 + SHA-256)
    virtual ::std::expected<CrossBolt, CrossBoltError> fire(
        const BoltInput& input) = 0;

    // Verify a CrossBolt lock
    virtual ::std::expected<void, CrossBoltError> verify(
        const CrossBolt& lock,
        const BoltInput& expected_input,
        uint64_t freshness_window_ms = 500) = 0;

    virtual bool is_available() const = 0;
};

// ── REFLEX Types (from fc_flow/enforcement/reflex.hpp) ──
enum class HaltReason : uint8_t {
    CROSSBOLT_MISFIRE = 0,
    BLACKSEAL_TRIGGERED = 1,
    SILENCE_DETECTED = 2,
    REPLAY_DETECTED = 3,
    MANUAL_OVERRIDE = 4
};

struct HaltEvent {
    uint8_t sector_id;
    uint8_t stack_id;
    HaltReason reason;
    uint64_t timestamp_ns;
    uint64_t halt_latency_us;
    bool keys_wiped;
    bool sector_stopped;
};

// ── REFLEX Interface ──
class ReflexEngine {
public:
    virtual ~ReflexEngine() = default;

    // Autonomous surgical halt — sub-5ms
    virtual HaltEvent fire(uint8_t sector_id, uint8_t stack_id,
                            HaltReason reason) = 0;

    virtual bool is_halted(uint8_t sector_id) const = 0;
    virtual void reset(uint8_t sector_id) = 0;
    virtual void emergency_halt_all() = 0;
    virtual bool is_broadcast_halted() const = 0;
    virtual void clear_broadcast() = 0;
};

// ── BlackSeal Types (from fc_flow/enforcement/blackseal.hpp) ──
enum class SealReason : uint8_t {
    MISFIRE_PIN_A = 0,
    MISFIRE_PIN_B = 1,
    MISFIRE_BOLT = 2,
    SILENCE = 3,
    REPLAY = 4
};

struct SealEvent {
    uint8_t sector_id;
    uint8_t stack_id;
    SealReason reason;
    uint64_t timestamp_ns;
    bool isolated;
};

// ── BlackSeal Interface ──
class BlackSealEngine {
public:
    virtual ~BlackSealEngine() = default;

    // Isolate sector on misfire — sub-2ms
    virtual SealEvent isolate(uint8_t sector_id, uint8_t stack_id,
                               SealReason reason) = 0;

    virtual bool is_isolated(uint8_t sector_id) const = 0;
    virtual void release(uint8_t sector_id) = 0;
};

// ── Censor Types (from fc_flow/enforcement/censor.hpp) ──
enum class CensorMode : uint8_t {
    ADVISE = 0,
    REPRIMAND = 1,
    SUSPEND = 2,
    STRIKE = 3,
    STUN = 4,
    TERMINATE = 5,
    PURGE = 6
};

enum class CensorResult : uint8_t {
    CLEAR = 0,
    DENIED = 1,
    NO_TARGET = 2,
    ALREADY_TERMINATED = 3,
    ESCALATED = 4,
    SELF_DEFENSE = 5,
    NO_WARRANT = 6
};

enum class IncidentType : uint8_t {
    ROOM_FALL = 0,
    ACCOUNT_TAKEDOWN = 1,
    HOSTILE_CONNECT = 2,
    MESH_PROBE = 3,
    TOKEN_FORGE = 4,
    FUEL_DRAIN = 5,
    REPLAY_ATTACK = 6,
    OTHER = 255
};

// ── Censor Interface ──
class CensorEngine {
public:
    virtual ~CensorEngine() = default;

    // Main enforcement — needs warrant + green light
    virtual CensorResult enforce(const ::std::string& target_id,
                                  CensorMode mode,
                                  const char* reason,
                                  uint64_t now_ms) = 0;

    // Zero tolerance — self defense, no warrant needed
    virtual CensorResult enforce_zero_tolerance(const ::std::string& target_id,
                                                 IncidentType incident,
                                                 const char* evidence,
                                                 uint64_t now_ms) = 0;

    // Sector Zero only — cascade purge
    virtual CensorResult purge(const ::std::string& target_id,
                                const char* reason,
                                uint64_t now_ms) = 0;
};

// ── Monitus Event Types ──
enum class MonitusEventType : uint8_t {
    BOLT_FIRED = 0,
    PIN_A_MISALIGNED = 1,
    PIN_B_MISALIGNED = 2,
    BOLT_FAILED = 3,
    STALE_LOCK = 4,
    SILENCE = 5
};

struct MonitusEvent {
    MonitusEventType type;
    uint8_t sector_id;
    uint64_t timestamp_ms;
    uint64_t flow_cycle;
    ::std::array<uint8_t, 32> bolt_signature;
};

// ── Monitus Interface ──
class MonitusEngine {
public:
    virtual ~MonitusEngine() = default;

    virtual void witness_bolt_fired(uint8_t sector_id, uint64_t flow_cycle,
                                      const ::std::array<uint8_t, 32>& bolt_signature) = 0;
    virtual void witness_bolt_failed(uint8_t sector_id, uint64_t flow_cycle,
                                      MonitusEventType failure_type) = 0;
    virtual void witness_silence(uint8_t sector_id, uint64_t flow_cycle) = 0;

    virtual uint64_t get_event_count(MonitusEventType type) const = 0;
};

// ── EightCV Types ──
enum class CoreState : uint8_t {
    IDLE = 0,
    RUNNING = 1,
    HALTED = 2,
    ERROR = 3
};

struct CoreStatus {
    uint8_t core_id;
    CoreState state;
    uint64_t tick_count;
    uint64_t last_tick_ns;
    float velocity; // units per tick
};

// ── EightCV Interface (1.8 units/tick, 8 cores, 3.7Hz) ──
class EightCVEngine {
public:
    virtual ~EightCVEngine() = default;

    virtual bool start() = 0;
    virtual void stop() = 0;
    virtual bool is_running() const = 0;
    virtual CoreStatus core_status(uint8_t id) const = 0;
    virtual uint64_t total_ticks() const = 0;

    static constexpr uint8_t CORE_COUNT = 8;
    static constexpr uint32_t TICK_INTERVAL_US = 270000; // 3.7Hz
    static constexpr float UNITS_PER_TICK = 1.8f;
};

// ── FuelLine Interface ──
struct FuelPacket {
    uint8_t src_sector;
    uint8_t dst_sector;
    uint8_t stack_id;
    uint8_t loop;
    uint64_t timestamp_ns;
    ::std::array<uint8_t, 32> payload;
};

class FuelLine {
public:
    virtual ~FuelLine() = default;
    virtual bool start(uint16_t port = 5557) = 0;
    virtual void stop() = 0;
    virtual bool send(const FuelPacket& pkt) = 0;
    virtual bool is_live() const = 0;
};

// ── FuelTank Interface ──
enum class TankTier : uint8_t { WARM = 0, COLD = 1, REACTIVE = 2, STABLE = 3 };

class FuelTank {
public:
    virtual ~FuelTank() = default;
    virtual bool fill(uint8_t sector_id, uint64_t amount) = 0;
    virtual uint64_t draw(uint8_t sector_id, uint64_t amount) = 0;
    virtual TankTier tier(uint8_t sector_id) const = 0;
    virtual void promote(uint8_t sector_id) = 0;
    virtual void demote(uint8_t sector_id) = 0;
    virtual uint64_t level(uint8_t sector_id) const = 0;
};

// ── Factory Functions ──
::std::unique_ptr<CrossBoltValidator> create_crossbolt_validator();
::std::unique_ptr<ReflexEngine> create_reflex_engine();
::std::unique_ptr<BlackSealEngine> create_blackseal_engine();
::std::unique_ptr<CensorEngine> create_censor_engine();
::std::unique_ptr<MonitusEngine> create_monitus_engine();
::std::unique_ptr<EightCVEngine> create_eightcv_engine();
::std::unique_ptr<FuelLine> create_fuel_line();
::std::unique_ptr<FuelTank> create_fuel_tank();

} // namespace fc_flow

#endif // FC_FLOW_ADAPTER_HPP