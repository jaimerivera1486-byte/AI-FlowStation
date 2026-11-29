# Mission 021 — Authorization Boundary Findings

**Date**: 2026-11-24  
**Repository**: jaimerivera1486-byte/AI-FlowStation  
**Branch**: mission/001-foundation  
**HEAD**: 4c4528011c527a87c99870354b65d5390bbb4e17  

---

## Executive Summary

**CRITICAL FINDING**: Multiple fail-open authorization paths identified across Division 5. The most severe is in `InferenceEngine::check_authorization()` which **allows protected operations when PEU adapter is missing or unavailable**.

---

## 1. InferenceEngine::check_authorization() — PRIMARY FAIL-OPEN

### Location
`src/native_ai/model_provider.cpp` — Lines 805-815

### Current Implementation
```cpp
std::expected<void, std::string> InferenceEngine::check_authorization(
    const InferenceRequest& request, 
    const InferenceOptions& options) const 
{
    if (options.require_green_light && peu_adapter_) {
        // Check if operator has Green Light for this operation
        // In production, would verify against PEU
        if (request.require_green_light) {
            // STUB: For now, allow if PEU adapter exists
            // Real implementation would check: 
            // peu_adapter_->request_green_light("ai_inference", request.request_id)
        }
    }
    return {}; // ALWAYS RETURNS SUCCESS
}
```

### Fail-Open Conditions
| Condition | Result | Severity |
|-----------|--------|----------|
| `options.require_green_light == false` | **ALLOW** (no check) | 🔴 CRITICAL |
| `peu_adapter_ == nullptr` | **ALLOW** (no check) | 🔴 CRITICAL |
| `request.require_green_light == false` | **ALLOW** (no check) | 🔴 CRITICAL |
| Both flags true AND adapter present | **ALLOW** (stub) | 🟡 HIGH |

### Test Evidence (Test 13 in test_native_ai_model_provider.cpp)
```cpp
// Create engine WITHOUT PEU adapter (should fail closed)
auto engine = create_inference_engine(registry.get(), nullptr);

InferenceRequest request;
request.require_green_light = true;  // Request requires Green Light

InferenceOptions options;
options.require_green_light = true;  // Options require Green Light

auto response = engine->execute(request, options);
assert(response.has_value());  // TEST EXPECTS PASS — THIS IS THE BUG
```

**The test explicitly validates the fail-open behavior!**

---

## 2. Execution Console — LOCK Phase Authorization

### Location
`src/execution/console.cpp` — Lines 141-148, 195-199, 693-701

### Current Implementation
```cpp
// In execute_step():
if (step.requires_operator_approval && step.approved_by.empty()) {
    step.status = PhaseStatus::AWAITING_APPROVAL;
    return std::unexpected("Step requires operator approval");
}

// In approve_step():
if (!is_role_authorized(role, step)) {
    return std::unexpected("Role not authorized for this step: " + role);
}

// Role authorization logic:
bool is_role_authorized(const std::string& role, const ExecutionStep& step) {
    // Room 2 (Judge) can approve LOCK phase
    if (step.phase == PipelinePhase::LOCK && role == "room2_judge") return true;
    // Operator can approve FORGE/SPLIT/SORT/INTEGRATE
    if (role == "operator" && step.phase != PipelinePhase::LOCK) return true;
    // UNDISPUTED can approve anything
    if (role == "undisputed") return true;
    return false;
}
```

### Findings
| Aspect | Status | Notes |
|--------|--------|-------|
| LOCK phase requires Room 2 | ✅ Enforced | `room2_judge` role required |
| Other phases allow Operator | ✅ Enforced | Operator can approve non-LOCK |
| UNDISPUTED override | ✅ Enforced | Root authority |
| **PEU integration** | ❌ **Missing** | No call to PEU adapter for Green Light validation |
| **Green Light verification** | ❌ **Missing** | Role string check only, no cryptographic grant validation |
| **Replay resistance** | ❌ **Missing** | No nonce/timestamp validation |

### Test Coverage
Test `test_execution_console.cpp` validates:
- LOCK step correctly requires approval ✅
- Step approved by room2_judge ✅
- Approved step executes ✅
- Step denied ✅
- **Missing**: Test with invalid/forged role, missing PEU, replay attack

---

## 3. MF Operator Shell — IPC Authorization

### Location
`src/operator/shell.cpp` — Lines 494-525 (`process_ipc_request`)

### Current Implementation
```cpp
std::string process_ipc_request(const std::string& request) {
    if (request.find("CREATE_SESSION") != std::string::npos) {
        std::string operator_id = "operator"; // Would parse from request
        SessionInfo config;
        // ... creates session WITHOUT AUTHENTICATION
        auto result = this->create_session(operator_id, config);
        // ...
    } else if (request.find("LIST_SESSIONS") != std::string::npos) {
        // ... lists sessions WITHOUT AUTHENTICATION
    } else if (request.find("PING") != std::string::npos) {
        return "PONG\n";
    }
    return "ERROR Unknown command\n";
}
```

### Findings
| Aspect | Status | Notes |
|--------|--------|-------|
| Authentication on IPC | ❌ **Missing** | No credential validation |
| Session creation authorization | ❌ **Missing** | Any IPC client can create sessions |
| Session listing authorization | ❌ **Missing** | Any IPC client can list sessions |
| Operator identity verification | ❌ **Missing** | Hardcoded `"operator"` string |
| PEU integration | ❌ **Missing** | No call to PEU adapter |

---

## 4. Pipeline Tools (Python) — Authorization

### Location
`src/pipeline/flow_lock.py`, `flow_split.py`, `flow_sort.py`, `flow_integrate.py`

### Findings
| Tool | Authorization | Notes |
|------|---------------|-------|
| `flow_lock.py` | ❌ None | File system operations, no auth |
| `flow_split.py` | ❌ None | File operations, no auth |
| `flow_sort.py` | ❌ None | File operations, no auth |
| `flow_integrate.py` | ❌ None | File operations, no auth |
| `lab_status.py` | ❌ None | Read-only, no auth |

**No Green Light validation, no PEU integration, no operator authentication.**

---

## 5. Integration Adapter — Authority Chain

### Location
`src/integration/integration.cpp` — Lines 23-48 (`verify_authority_chain`)

### Current Implementation
```cpp
IntegrationResult verify_authority_chain() override {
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
    return {true, "Authority chain intact...", "authority"};
}
```

### Findings
| Aspect | Status | Notes |
|--------|--------|-------|
| Operator auth | ✅ Called | Uses PEU adapter |
| UNDISPUTED validation | ✅ Called | Uses PEU adapter |
| FLEX validation | ✅ Called | Uses PEU adapter |
| Green Light request | ✅ Called | Uses PEU adapter |
| **Used by inference engine?** | ❌ **No** | InferenceEngine doesn't call this |
| **Used by execution console?** | ❌ **No** | ExecutionConsole doesn't call this |
| **Used by operator shell?** | ❌ **No** | Shell doesn't call this |

**The integration adapter has the correct pattern but is not wired into the protected operation entrypoints!**

---

## 6. PEU Adapter Interface — Available Methods

### Location
`include/peu/peu_adapter.hpp` — Lines 111-149 (`PEUAdapter` class)

### Available Authorization Methods
```cpp
class PEUAdapter {
public:
    // Authentication & Authorization
    virtual bool authenticate_operator(const std::string& credentials) = 0;
    virtual bool validate_undisputed_token(const std::string& token) = 0;
    virtual bool validate_flex_token(const std::string& token) = 0;
    virtual bool request_green_light(const std::string& operation, const std::string& justification) = 0;
    
    // Fuel & Energy Management
    virtual bool check_fuel_level(uint8_t sector_id) = 0;
    virtual bool consume_fuel(uint8_t sector_id, uint64_t amount) = 0;
    virtual uint64_t get_fuel_level(uint8_t sector_id) = 0;
    
    // ERM (Ecosystem Reactive Mesh) Interface
    virtual bool report_incident(uint8_t sector_id, const std::string& incident_type, const std::string& evidence) = 0;
    virtual bool request_warrant(const std::string& target, const std::string& evidence) = 0;
    virtual bool verify_warrant(const std::string& warrant_id) = 0;
    
    // Buzzkill / Buzzkill Integration
    virtual bool trigger_buzzkill(const std::string& target, const std::string& reason) = 0;
    virtual bool check_buzzkill_status(const std::string& target) = 0;
    
    // Unix Relay / Communication
    virtual bool send_to_room(uint8_t room_id, const std::string& message) = 0;
    virtual bool broadcast_alarm(const std::string& message) = 0;
    
    // Status & Monitoring
    virtual bool get_sector_status(uint8_t sector_id, std::string& status) = 0;
    virtual bool is_sector_healthy(uint8_t sector_id) = 0;
    
    // Scramble Boot / Recovery
    virtual bool initiate_scramble_boot() = 0;
    virtual bool verify_boot_integrity() = 0;
    
    // Shutdown
    virtual void shutdown() = 0;
};
```

### Key Methods for Authorization Repair
| Method | Purpose | Available |
|--------|---------|-----------|
| `request_green_light(operation, justification)` | Request Room 2 Green Light | ✅ YES |
| `authenticate_operator(credentials)` | Verify operator identity | ✅ YES |
| `validate_undisputed_token(token)` | Validate root authority token | ✅ YES |
| `validate_flex_token(token)` | Validate subordinate token | ✅ YES |

---

## 7. Authorization Boundary Map

```
┌─────────────────────────────────────────────────────────────────────────────┐
│                         PROTECTED OPERATIONS                                │
├─────────────────────┬───────────────────────────────────────────────────────┤
│ Entry Point         │ Current Auth                              │ Required  │
├─────────────────────┼───────────────────────────────────────────────────────┤
│ InferenceEngine::   │ NONE (fail-open)                           │ Green     │
│   execute()         │                                             │ Light     │
│ InferenceEngine::   │ NONE (fail-open)                           │ Green     │
│   execute_stream()  │                                             │ Light     │
│ InferenceEngine::   │ NONE (fail-open)                           │ Green     │
│   execute_batch()   │                                             │ Light     │
├─────────────────────┼───────────────────────────────────────────────────────┤
│ ExecutionConsole::  │ Role string check only                       │ Green     │
│   approve_step()    │ (room2_judge / operator / undisputed)        │ Light +   │
│                     │                                             │ PEU grant │
├─────────────────────┼───────────────────────────────────────────────────────┤
│ ShellManager::      │ NONE (hardcoded "operator")                  │ Operator  │
│   create_session()  │                                             │ auth +    │
│   IPC handlers      │                                             │ Green     │
│                     │                                             │ Light     │
├─────────────────────┼───────────────────────────────────────────────────────┤
│ Pipeline Tools      │ NONE                                       │ Green     │
│ (Python)            │                                             │ Light     │
└─────────────────────┴───────────────────────────────────────────────────────┘
```

---

## 8. Advisory vs Protected Operations Distinction

### Current State (Broken)
- **All operations treated as advisory** — no enforcement
- **Green Light flag is advisory only** — checked but not enforced
- **PEU adapter presence is optional** — missing adapter = allow

### Required State (Per Architectural Authority)
| Operation Type | Green Light Required | Examples |
|----------------|---------------------|----------|
| **Advisory Inference** | NO (policy permitting) | Text generation, analysis, proposals |
| **Protected Operations** | YES (Room 2) | State changes, privileged execution, tool invocation, memory writes, pipeline LOCK/INTEGRATE |

### Policy Rule
> Ordinary advisory inference does not inherently require Green Light. Privileged actions, protected state changes, and governed execution do.

---

## 9. Negative Test Requirements (Per Mission 021)

| Test Case | Expected Result | Current Status |
|-----------|-----------------|----------------|
| Protected action with no PEU adapter | **DENY** | ❌ ALLOWS |
| Protected action with unavailable PEU adapter | **DENY** | ❌ ALLOWS |
| Missing Green Light | **DENY** | ❌ ALLOWS |
| Invalid/forged grant | **DENY** | ❌ NOT TESTED |
| Expired grant | **DENY** | ❌ NOT TESTED |
| Wrong issuer (not Room 2) | **DENY** | ❌ NOT TESTED |
| Scope mismatch | **DENY** | ❌ NOT TESTED |
| Replayed grant | **DENY** | ❌ NOT TESTED |
| AI self-approval attempt | **DENY** | ❌ NOT TESTED |
| Direct API without auth | **DENY** | ❌ ALLOWS |
| IPC without auth | **DENY** | ❌ ALLOWS |
| WebSocket without auth | **DENY** | ❌ N/A |
| Valid Room 2 grant for correct operation | **ALLOW** | ✅ Works in integration test |
| Advisory inference without Green Light (policy permits) | **ALLOW** | ✅ Works |

---

## 10. Conclusion

**Authorization Boundary Status**: **FAIL-OPEN** 🔴

The Division 5 codebase has **zero effective authorization enforcement** at protected operation entrypoints. The PEU adapter interface exists and is functional (verified by integration tests), but it is **not connected** to:
1. InferenceEngine (primary fail-open)
2. ExecutionConsole LOCK/INTEGRATE approvals
3. Operator Shell IPC/session creation
4. Pipeline tools

**Immediate Action Required**: Phase 2 — Authorization Repair with comprehensive negative tests.