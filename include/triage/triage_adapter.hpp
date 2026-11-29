// Triage Monitus Adapter for AI-FlowStation Division 5
// Integrates Triage Monitus (Division 3) components
// Double-witness verification: S0 HMAC + S3 SHA-256 + S5 Executor
// EXPERIMENTAL / NON-MEDICAL CLASSIFICATION - Do not connect to medical hardware

#pragma once

#include <cstdint>
#include <string>
#include <memory>
#include <vector>
#include <array>
#include <chrono>

namespace triage {

// ── Event Types ──
enum class MonitusEventType : uint8_t {
    BOLT_FIRED = 0,
    BOLT_FAILED = 1,
    SILENCE = 2,
    CROSSOVER = 3,
    EXECUTOR_ACTION = 4,
    HEARTBEAT = 5
};

// ── Witness Layers (S0, S3, S5) ──
enum class WitnessLayer : uint8_t {
    S0_HMAC = 0,      // HMAC-SHA256 witness
    S3_SHA256 = 1,    // SHA-256 witness
    S5_EXECUTOR = 2   // Executor witness
};

// ── Bolt Witness (S0 + S3) ──
struct BoltWitness {
    std::array<uint8_t, 32> hmac_witness;   // S0: HMAC-SHA256
    std::array<uint8_t, 32> sha256_witness; // S3: SHA-256
    uint64_t timestamp_ns;
    uint8_t sector_id;
    uint64_t flow_cycle;
    bool valid;
};

// ── Crossover Witness (S5) ──
struct CrossoverWitness {
    std::array<uint8_t, 32> executor_signature;
    uint64_t timestamp_ns;
    uint8_t source_sector;
    uint8_t target_sector;
    uint64_t flow_cycle;
    bool valid;
};

// ── Monitus Engine Interface ──
class MonitusEngine {
public:
    virtual ~MonitusEngine() = default;

    // Witness a CrossBolt firing (S0 + S3 layers)
    virtual void witness_bolt_fired(uint8_t sector_id, uint64_t flow_cycle, 
                                     const std::array<uint8_t, 32>& bolt_signature) = 0;

    // Witness a CrossBolt failure
    virtual void witness_bolt_failed(uint8_t sector_id, uint64_t flow_cycle, 
                                      MonitusEventType failure_type) = 0;

    // Witness sector silence (no bolt in cycle)
    virtual void witness_silence(uint8_t sector_id, uint64_t flow_cycle) = 0;

    // Verify dual-witness integrity (S0 HMAC + S3 SHA-256)
    virtual bool verify_dual_witness(const BoltWitness& witness) = 0;

    // Verify crossover witness (S5 Executor)
    virtual bool verify_crossover_witness(const CrossoverWitness& witness) = 0;

    // Get event count for monitoring
    virtual uint64_t get_event_count(MonitusEventType type) const = 0;

    // Experimental classification - MUST be present
    virtual const char* get_classification() const = 0;
};

// ── Proof Engine Interface ──
class ProofEngine {
public:
    virtual ~ProofEngine() = default;

    // Generate proof for a bolt
    virtual std::string generate_proof(const BoltWitness& witness) = 0;

    // Verify proof
    virtual bool verify_proof(const std::string& proof) = 0;

    // Get proof type
    virtual const char* get_proof_type() const = 0;
};

// ── Crossover Node Interface ──
class CrossoverNode {
public:
    virtual ~CrossoverNode() = default;

    // Process crossover between sectors
    virtual bool process_crossover(uint8_t source_sector, uint8_t target_sector, 
                                    uint64_t flow_cycle, const std::string& payload) = 0;

    // Verify crossover integrity
    virtual bool verify_crossover(const CrossoverWitness& witness) = 0;

    // Get crossover status
    virtual bool is_active() const = 0;
};

// ── Executor Node Interface ──
class ExecutorNode {
public:
    virtual ~ExecutorNode() = default;

    // Execute action based on witness
    virtual bool execute_action(const CrossoverWitness& witness, const std::string& action) = 0;

    // Get executor status
    virtual bool is_ready() const = 0;

    // Get supported actions
    virtual std::vector<std::string> get_supported_actions() const = 0;
};

// ── Factory Functions ──
std::unique_ptr<MonitusEngine> create_monitus_engine();
std::unique_ptr<ProofEngine> create_proof_engine();
std::unique_ptr<CrossoverNode> create_crossover_node();
std::unique_ptr<ExecutorNode> create_executor_node();

} // namespace triage