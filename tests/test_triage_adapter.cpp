// Triage Monitus Adapter Tests
// Tests for Division 3 integration

#include "triage/triage_adapter.hpp"
#include <cstdio>
#include <cassert>
#include <iostream>
#include <array>

using namespace triage;

int main() {
    std::cout << "=== Triage Monitus Adapter Tests ===" << std::endl;

    // Test 1: Monitus Engine Creation
    {
        auto engine = create_monitus_engine();
        assert(engine != nullptr);
        std::cout << "[PASS] Monitus engine created" << std::endl;
        
        // Verify experimental classification
        const char* classification = engine->get_classification();
        assert(classification != nullptr);
        assert(std::string(classification).find("EXPERIMENTAL") != std::string::npos);
        assert(std::string(classification).find("NON-MEDICAL") != std::string::npos);
        std::cout << "[PASS] Experimental/Non-medical classification present" << std::endl;
    }

    // Test 2: Bolt Witness (S0 + S3)
    {
        auto engine = create_monitus_engine();
        assert(engine != nullptr);
        
        BoltWitness witness;
        witness.hmac_witness.fill(0xAA);  // S0 HMAC
        witness.sha256_witness.fill(0xBB); // S3 SHA-256
        witness.timestamp_ns = 1234567890;
        witness.sector_id = 2;
        witness.flow_cycle = 1000;
        witness.valid = true;
        
        bool result = engine->verify_dual_witness(witness);
        assert(result == true);
        std::cout << "[PASS] Dual-witness verification (S0 HMAC + S3 SHA-256)" << std::endl;
        
        // Test invalid witness (all zeros)
        BoltWitness invalid_witness;
        invalid_witness.hmac_witness.fill(0x00);
        invalid_witness.sha256_witness.fill(0x00);
        invalid_witness.timestamp_ns = 0;
        invalid_witness.sector_id = 2;
        invalid_witness.flow_cycle = 1000;
        invalid_witness.valid = false;
        
        bool invalid_result = engine->verify_dual_witness(invalid_witness);
        assert(invalid_result == false);
        std::cout << "[PASS] Invalid dual-witness correctly rejected" << std::endl;
    }

    // Test 3: Bolt Events
    {
        auto engine = create_monitus_engine();
        assert(engine != nullptr);
        
        std::array<uint8_t, 32> bolt_sig;
        bolt_sig.fill(0xCC);
        
        engine->witness_bolt_fired(1, 1000, bolt_sig);
        engine->witness_bolt_failed(2, 1001, MonitusEventType::BOLT_FAILED);
        engine->witness_silence(3, 1002);
        
        assert(engine->get_event_count(MonitusEventType::BOLT_FIRED) == 1);
        assert(engine->get_event_count(MonitusEventType::BOLT_FAILED) == 1);
        assert(engine->get_event_count(MonitusEventType::SILENCE) == 1);
        std::cout << "[PASS] Bolt event witnessing and counting" << std::endl;
    }

    // Test 4: Crossover Witness (S5)
    {
        auto engine = create_monitus_engine();
        assert(engine != nullptr);
        
        CrossoverWitness crossover;
        crossover.executor_signature.fill(0xDD);
        crossover.timestamp_ns = 987654321;
        crossover.source_sector = 1;
        crossover.target_sector = 3;
        crossover.flow_cycle = 2000;
        crossover.valid = true;
        
        bool result = engine->verify_crossover_witness(crossover);
        assert(result == true);
        std::cout << "[PASS] Crossover witness verification (S5 Executor)" << std::endl;
    }

    // Test 5: Proof Engine
    {
        auto proof_engine = create_proof_engine();
        assert(proof_engine != nullptr);
        
        BoltWitness witness;
        witness.hmac_witness.fill(0xAA);
        witness.sha256_witness.fill(0xBB);
        witness.timestamp_ns = 1234567890;
        witness.sector_id = 2;
        witness.flow_cycle = 1000;
        witness.valid = true;
        
        std::string proof = proof_engine->generate_proof(witness);
        assert(!proof.empty());
        assert(proof.rfind("MONITUS_PROOF:", 0) == 0);
        std::cout << "[PASS] Proof generation" << std::endl;
        
        bool verified = proof_engine->verify_proof(proof);
        assert(verified == true);
        std::cout << "[PASS] Proof verification" << std::endl;
        
        // Invalid proof
        bool invalid_verified = proof_engine->verify_proof("INVALID_PROOF");
        assert(invalid_verified == false);
        std::cout << "[PASS] Invalid proof correctly rejected" << std::endl;
    }

    // Test 6: Crossover Node
    {
        auto crossover_node = create_crossover_node();
        assert(crossover_node != nullptr);
        
        bool result = crossover_node->process_crossover(1, 3, 2000, "test_payload");
        assert(result == true);
        assert(crossover_node->is_active() == true);
        std::cout << "[PASS] Crossover node processing" << std::endl;
        
        CrossoverWitness crossover;
        crossover.executor_signature.fill(0xDD);
        crossover.timestamp_ns = 987654321;
        crossover.source_sector = 1;
        crossover.target_sector = 3;
        crossover.flow_cycle = 2000;
        crossover.valid = true;
        
        bool verified = crossover_node->verify_crossover(crossover);
        assert(verified == true);
        std::cout << "[PASS] Crossover verification" << std::endl;
    }

    // Test 7: Executor Node
    {
        auto executor_node = create_executor_node();
        assert(executor_node != nullptr);
        assert(executor_node->is_ready() == true);
        std::cout << "[PASS] Executor node ready" << std::endl;
        
        CrossoverWitness crossover;
        crossover.executor_signature.fill(0xDD);
        crossover.timestamp_ns = 987654321;
        crossover.source_sector = 1;
        crossover.target_sector = 3;
        crossover.flow_cycle = 2000;
        crossover.valid = true;
        
        // Valid action
        bool result = executor_node->execute_action(crossover, "QUARANTINE_SECTOR");
        assert(result == true);
        std::cout << "[PASS] Executor action execution" << std::endl;
        
        // Invalid action
        bool invalid_result = executor_node->execute_action(crossover, "INVALID_ACTION");
        assert(invalid_result == false);
        std::cout << "[PASS] Invalid action correctly rejected" << std::endl;
        
        // Check supported actions
        auto actions = executor_node->get_supported_actions();
        assert(!actions.empty());
        assert(std::find(actions.begin(), actions.end(), "QUARANTINE_SECTOR") != actions.end());
        std::cout << "[PASS] Supported actions listed" << std::endl;
    }

    // Test 8: Invalid witness handling
    {
        auto engine = create_monitus_engine();
        assert(engine != nullptr);
        
        // Zero timestamp should fail
        BoltWitness zero_ts_witness;
        zero_ts_witness.hmac_witness.fill(0xAA);
        zero_ts_witness.sha256_witness.fill(0xBB);
        zero_ts_witness.timestamp_ns = 0;  // Invalid
        zero_ts_witness.sector_id = 2;
        zero_ts_witness.flow_cycle = 1000;
        
        [[maybe_unused]] bool result = engine->verify_dual_witness(zero_ts_witness);
        assert(result == false);
        std::cout << "[PASS] Zero timestamp witness rejected" << std::endl;
        
        // Invalid sector
        BoltWitness bad_sector_witness;
        bad_sector_witness.hmac_witness.fill(0xAA);
        bad_sector_witness.sha256_witness.fill(0xBB);
        bad_sector_witness.timestamp_ns = 1234567890;
        bad_sector_witness.sector_id = 10;  // Invalid sector
        bad_sector_witness.flow_cycle = 1000;
        
        result = engine->verify_dual_witness(bad_sector_witness);
        assert(result == false);
        std::cout << "[PASS] Invalid sector witness rejected" << std::endl;
    }

    std::cout << "\n=== All Triage Monitus Adapter Tests PASSED ===" << std::endl;
    return 0;
}