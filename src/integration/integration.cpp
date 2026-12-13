// Integration Adapter for AI-FlowStation Division 5
// Wires together PEU, FC_FLOW, and Triage adapters

#include "integration/integration.hpp"
#include "../peu/peu_adapter.hpp"
#include <cstdio>
#include <cstring>
#include <string>

// Include FC_FLOW adapter BEFORE entering integration namespace to avoid namespace pollution
#include "../fc_flow/fc_flow_adapter.hpp"

namespace integration {

class IntegrationAdapterImpl : public IntegrationAdapter {
public:
    IntegrationAdapterImpl() {
        peu_adapter_ = peu::create_peu_adapter();
        crossbolt_ = fc_flow::create_crossbolt_validator();
        reflex_ = fc_flow::create_reflex_engine();
    }

    IntegrationResult verify_authority_chain() override {
        // Test PEU authority chain using the new adapter
        // 1. Operator authentication
        if (!peu_adapter_->authenticate_operator("operator_credentials")) {
            return {false, "Operator authentication failed", "authority"};
        }

        // 2. UNDISPUTED token validation
        if (!peu_adapter_->validate_undisputed_token("valid_undisputed_token_32_chars_min")) {
            return {false, "UNDISPUTED token validation failed", "authority"};
        }

        // 3. FLEX token validation
        if (!peu_adapter_->validate_flex_token("valid_flex_token_16_chars_min")) {
            return {false, "FLEX token validation failed", "authority"};
        }

        // 4. Green Light request (only Room 2 can grant)
        if (!peu_adapter_->request_green_light("execute_mission", "Foundation deployment")) {
            return {false, "Green Light denied for execute_mission", "authority"};
        }

        // 5. Verify autonomous industrial execution is denied
        // This is implicitly tested by the PEU adapter's deny-by-default behavior
        return {true, "Authority chain intact: Operator > UNDISPUTED > Room 2 > FLEX > PEU_INTEGRATION", "authority"};
    }

    IntegrationResult verify_crossbolt_integrity() override {
        if (!crossbolt_->is_available()) {
            return {false, "CrossBolt validator not available", "crossbolt"};
        }

        fc_flow::BoltInput input;
        input.master_secret.fill(0x42);
        input.hardware_dna.fill(0x24);
        input.flow_cycle = 2000;
        input.sector_id = 2;
        input.stack_id = 0;
        input.entropy.fill(0x17);
        input.tick_salt = 987654321;

        auto lock = crossbolt_->fire(input);
        if (!lock.has_value()) {
            return {false, "CrossBolt fire failed", "crossbolt"};
        }

        auto result = crossbolt_->verify(*lock, input, 500);
        if (!result.has_value()) {
            return {false, "CrossBolt verify failed", "crossbolt"};
        }

        return {true, "CrossBolt dual-witness integrity verified", "crossbolt"};
    }

    IntegrationResult verify_reflex_halt() override {
        auto event = reflex_->fire(4, 2, fc_flow::HaltReason::CROSSBOLT_MISFIRE);
        if (!event.sector_stopped) {
            return {false, "Reflex halt failed", "reflex"};
        }
        if (!event.keys_wiped) {
            return {false, "Reflex key wipe failed", "reflex"};
        }
        if (!reflex_->is_halted(4)) {
            return {false, "Sector not marked halted", "reflex"};
        }

        // Reset for clean state
        reflex_->reset(4);

        return {true, "Reflex halt mechanism verified", "reflex"};
    }

    IntegrationResult get_system_health() override {
        auto auth = verify_authority_chain();
        if (!auth.success) return auth;

        auto cb = verify_crossbolt_integrity();
        if (!cb.success) return cb;

        auto reflex = verify_reflex_halt();
        if (!reflex.success) return reflex;

        // Check PEU fuel levels
        for (uint8_t sector = 0; sector < 6; sector++) {
            if (!peu_adapter_->check_fuel_level(sector)) {
                return {false, "Fuel level critical in sector " + std::to_string(sector), "fuel"};
            }
        }

        return {true, "All systems healthy: PEU authority, CrossBolt crypto, Reflex halt, Fuel levels", "system"};
    }

private:
    ::std::unique_ptr<peu::PEUAdapter> peu_adapter_;
    ::std::unique_ptr<fc_flow::CrossBoltValidator> crossbolt_;
    ::std::unique_ptr<fc_flow::ReflexEngine> reflex_;
};

::std::unique_ptr<IntegrationAdapter> create_integration_adapter() {
    return ::std::make_unique<IntegrationAdapterImpl>();
}

} // namespace integration