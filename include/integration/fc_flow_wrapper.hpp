#ifndef INTEGRATION_FC_FLOW_WRAPPER_HPP
#define INTEGRATION_FC_FLOW_WRAPPER_HPP

// Forward declarations for FC_FLOW types to avoid namespace pollution
namespace fc_flow {
    struct BoltInput;
    struct CrossBolt;
    enum class CrossBoltError;
    class CrossBoltValidator;
    struct HaltEvent;
    enum class HaltReason;
    class ReflexEngine;
}

// Include FC_FLOW adapter OUTSIDE any namespace to avoid namespace pollution
// This must be included BEFORE entering the integration namespace
#include "../fc_flow/fc_flow_adapter.hpp"

#endif // INTEGRATION_FC_FLOW_WRAPPER_HPP