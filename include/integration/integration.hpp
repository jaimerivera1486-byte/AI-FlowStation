#pragma once

#ifndef INTEGRATION_ADAPTER_HPP
#define INTEGRATION_ADAPTER_HPP

#include <cstdint>
#include <string>
#include <memory>
#include <vector>

namespace integration {

// ── Integration Result ──
struct IntegrationResult {
    bool success;
    ::std::string message;
    ::std::string component;
};

// ── Cross-Division Integration Interface ──
class IntegrationAdapter {
public:
    virtual ~IntegrationAdapter() = default;

    // Verify PEU authority chain is intact
    virtual IntegrationResult verify_authority_chain() = 0;

    // Verify CrossBolt dual-witness crypto works
    virtual IntegrationResult verify_crossbolt_integrity() = 0;

    // Verify Reflex halt mechanism
    virtual IntegrationResult verify_reflex_halt() = 0;

    // Get overall system health
    virtual IntegrationResult get_system_health() = 0;
};

// Factory
::std::unique_ptr<IntegrationAdapter> create_integration_adapter();

} // namespace integration

#endif // INTEGRATION_ADAPTER_HPP