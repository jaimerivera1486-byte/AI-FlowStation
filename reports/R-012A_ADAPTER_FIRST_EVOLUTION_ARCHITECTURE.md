# R-012A — ADAPTER-FIRST EVOLUTION ARCHITECTURE
## Sector 3 Integration via Adapter Layer — Preserving Original Implementations

**Date:** 2026-11-29  
**Philosophy:** ADAPTERS FIRST — Original components remain pristine; adapters translate between independently implemented components.

---

## 1. ARCHITECTURAL PRINCIPLES

### 1.1 Core Principles

| Principle | Description |
|-----------|-------------|
| **Preserve Originals** | Never modify Division 1, 2, 4 source. Adapters bridge only. |
| **Explicit Contracts** | Every adapter has explicit input/output types, error modes, timeouts. |
| **Evidence ≠ Authorization** | Evidence (logs, proofs, metrics) separate from authorization (Green Light, warrants). |
| **Defined Failure Modes** | Every component has documented fail-closed behavior. |
| **Testable Integration** | Adapters testable without production authority (mock/stub backends). |
| **No Privilege Escalation** | Adapters cannot elevate their own privileges; authority flows one-way. |

### 1.2 Adapter-First Integration Pattern

```
┌─────────────────┐     Adapter      ┌─────────────────┐
│  Division 1     │ ◄──────────────► │  Division 5     │
│  (Sovereign_PEU)│  TurfAdapter     │  (AI-FlowStation)│
└─────────────────┘                  └─────────────────┘
        │                                      │
        ▼                                      ▼
┌─────────────────┐     Adapter      ┌─────────────────┐
│  Division 4     │ ◄──────────────► │  Division 5     │
│  (FC_FLOW-)     │  FC_FlowAdapter  │  (AI-FlowStation)│
└─────────────────┘                  └─────────────────┘
        │                                      │
        ▼                                      ▼
┌─────────────────┐     Adapter      ┌─────────────────┐
│  Division 2     │ ◄──────────────► │  Division 5     │
│  (Triage_Monitus)│ TriageAdapter   │  (AI-FlowStation)│
└─────────────────┘                  └─────────────────┘
```

---

## 2. ADAPTER SPECIFICATIONS

### 2.1 Adapter Interface Contract Template

```cpp
// Every adapter implements this contract
struct AdapterContract {
    // Metadata
    std::string adapter_name;
    std::string source_division;
    std::string target_division;
    std::string version;
    
    // Capabilities
    struct Capability {
        std::string name;
        bool read_only;           // Evidence only, no authority
        bool requires_authority;  // Needs Green Light/warrant
        std::vector<std::string> prerequisites;
    };
    std::vector<Capability> capabilities;
    
    // Failure Modes
    enum class FailureMode {
        FAIL_CLOSED,      // Deny/abort on any error
        FAIL_OPEN,        // Allow/degrade gracefully (DANGEROUS)
        DEGRADE_GRACEFULLY // Reduced functionality, logged
    };
    
    // Contracts
    struct Contract {
        std::string input_type;
        std::string output_type;
        std::chrono::milliseconds timeout;
        std::vector<std::string> error_codes;
    };
    std::map<std::string, Contract> method_contracts;
    
    // Authority
    bool can_grant_authority = false;  // MUST be false for adapters
    std::string authority_delegation;  // Empty = no delegation
};
```

---

## 3. ADAPTER SPECIFICATIONS

### 3.1 TurfAdapter — Sector Boundary Enforcement

**Source Division:** Division 1 (via PEU Adapter)  
**Target Division:** Division 5 (AI-FlowStation Dashboard)  
**Status:** ✅ IMPLEMENTED (in `AI-FlowStation/src/peu/peu_adapter.cpp`)

| Aspect | Specification |
|--------|---------------|
| **Adapter Name** | `TurfAdapter` (via `peu_adapter_python.so`) |
| **Source Division** | Division 1 (via PEU Adapter) |
| **Target Division** | Division 5 (Dashboard) |
| **Interface** | `TurfControl` (Legacy) + `PEUAdapter` (New) |
| **Binding** | `peu_adapter_python.so` (397 KB) |
| **Test Coverage** | 11/11 PASS |

**Contract:**

| Method | Input | Output | Timeout | Failure Mode | Auth Required |
|--------|-------|--------|---------|--------------|---------------|
| `evaluate(conn)` | `ConnectionIdentity` | `WithholdAction` | 100ms | FAIL_CLOSED | No (read) |
| `set_sector_policy()` | `SectorId, 4 bools` | `void` | 50ms | FAIL_CLOSED | Yes (admin) |
| `get_audit_log()` | `void` | `string` | 50ms | FAIL_CLOSED | No |

**Authority:** ❌ Cannot grant Green Light; only evaluates → ESCALATE for Green Light

---

### 3.2 FC_FlowAdapter — FC_FLOW Core Integration

**Status:** 🟡 PARTIAL (Fallback only — Div 4 core not linked)

| Aspect | Specification |
|--------|---------------|
| **Adapter Name** | `FC_FlowAdapter` |
| **Source Division** | Division 4 (FC_FLOW-) |
| **Target Division** | Division 5 |
| **Binding** | ❌ MISSING (`fc_flow_python.so` not built) |
| **CMake Flag** | `FC_FLOW_CORE_AVAILABLE=FALSE` |

**Required Contract:**

| Method | Input | Output | Timeout | Failure Mode | Auth Required |
|--------|-------|--------|---------|--------------|---------------|
| `crossbolt_sign()` | `payload_hash` | `CrossBoltLock` | 10ms | FAIL_CLOSED | Green Light |
| `reflex_halt()` | `sector_mask` | `bool` | 5ms | FAIL_CLOSED | Green Light |
| `censor_enforce()` | `warrant_id, target` | `CensorResult` | 100ms | FAIL_CLOSED | Warrant + GL |
| `monitus_verify()` | `witness_bundle` | `MonitusResult` | 50ms | FAIL_CLOSED | Green Light |
| `fuel_consume()` | `sector_id, amount` | `bool` | 10ms | FAIL_CLOSED | No |
| `get_sector_fuel()` | `sector_id` | `uint64_t` | 10ms | FAIL_CLOSED | No |

**Prerequisites for Integration:**
1. Set `FC_FLOW_CORE_AVAILABLE=TRUE` in CMake
2. Link `fc_flow_core` target in `fc_flow_adapter`
3. Build `fc_flow_python.so` pybind11 module
4. Replace fallback implementations with real calls

---

### 3.3 MemoryBankAdapter — Encrypted Evidence Storage

**Status:** ❌ MISSING (No Python binding)

**Source:** Division 1 (`src/memory_bank/memory_bank.cpp`)  
**Target:** Division 5 Dashboard (`memory_depot/depot.py`)

**Required Contract:**

| Method | Input | Output | Timeout | Failure Mode |
|--------|-------|--------|---------|--------------|
| `initialize()` | `db_path, passphrase` | `bool` | 5s | FAIL_CLOSED |
| `store()` | `namespace, key, value, type, tags` | `RecordID` | 100ms | FAIL_CLOSED |
| `retrieve()` | `namespace, key, version` | `Record` | 50ms | FAIL_CLOSED |
| `query()` | `namespace, pattern, type` | `vector<Record>` | 200ms | FAIL_CLOSED |
| `approve_entry()` | `record_id` | `bool` | 50ms | FAIL_CLOSED |
| `verify_integrity()` | `namespace` | `IntegrityReport` | 1s | FAIL_CLOSED |

**Crypto:** XChaCha20-Poly1305 + Argon2id (Division 1 implementation)

---

### 3.4 NativeAIAdapter — Local Inference Engine

**Status:** ❌ MISSING (no llama.cpp linkage, no binding)

**Source:** Division 5 (`src/native_ai/`)  
**Target:** Division 5 Dashboard (AI Operations Zone)

**Contract:**

| Method | Input | Output | Timeout | Failure Mode |
|--------|-------|--------|---------|--------------|
| `create_provider()` | `ProviderType, config` | `ProviderHandle` | 10s | FAIL_CLOSED |
| `load_model()` | `handle, model_path` | `bool` | 30s | FAIL_CLOSED |
| `generate()` | `handle, prompt, params` | `InferenceResult` | 30s | FAIL_CLOSED |
| `stream_generate()` | `handle, prompt, params` | `Stream<Token>` | N/A | FAIL_CLOSED |
| `get_compute_resources()` | `void` | `ComputeResources` | 100ms | DEGRADE_GRACEFULLY |

**Prerequisites:** llama.cpp linkage, model management, `native_ai_python` binding

---

### 3.4 TriageAdapter — Witness Verification

**Status:** ❌ MISSING (no Python binding)

**Source:** Division 2 (`Triage_Monitus-`)  
**Target:** Division 5 Dashboard (Governance Display)

**Contract:**

| Method | Input | Output | Timeout | Failure Mode |
|--------|-------|--------|---------|--------------|
| `verify_witness()` | `MSF_VectorA, MSF_VectorB, command_cycle` | `bool` | 50ms | FAIL_CLOSED |
| `generate_vector_a()` | `flow_cycle, sector, entropy` | `MSF_VectorA` | 10ms | FAIL_CLOSED |
| `generate_proof_signature()` | `vector_a, vector_b, command_cycle` | `32 bytes` | 10ms | FAIL_CLOSED |
| `verify_dual_crypto()` | `dialysis_pump_data` | `bool` | 100ms | FAIL_CLOSED |

---

### 3.5 AuthAdapters (WP1/WP3/WP4)

| Adapter | Source | Status | Key Methods |
|---------|--------|--------|-------------|
| `OperatorAuthAdapter` | Div 1 (`src/operator_auth/`) | ❌ MISSING | `authenticate()`, `authorize()`, `rotate_credentials()` |
| `AIAccessControlAdapter` | Div 1 (`src/ai_access_control/`) | ❌ MISSING | `check_permission()`, `grant_capability()`, `revoke()` |
| `PipelineAuthAdapter` | Div 1 (`src/pipeline_auth/`) | ❌ MISSING | `request_approval()`, `verify_approval()`, `audit_pipeline()` |

---

## 4. INTEGRATION SEQUENCE — ADAPTER-FIRST

### 4.1 Dependency Graph

```
                    ┌─────────────────┐
                    │  JudgeServer    │
                    │  Deployment     │
                    └────────┬────────┘
                             │
                    ┌────────▼────────┐
                    │  PEU REAL       │
                    │  Adapter        │
                    └────────┬────────┘
                             │
              ┌──────────────┼──────────────┐
              ▼              ▼              ▼
       ┌─────────────┐ ┌───────────┐ ┌─────────────┐
       │  Turf       │ │  FC_Flow  │ │  Memory     │
       │  Adapter    │ │  Adapter  │ │  Bank       │
       └──────┬──────┘ └─────┬─────┘ └──────┬──────┘
              │              │              │
              ▼              ▼              ▼
       ┌─────────────────────────────────────────┐
       │         AI-FlowStation Dashboard        │
       │  (Turf + FC_Flow + Memory + Auth APIs)  │
       └─────────────────────────────────────────┘
                             │
                             ▼
                    ┌─────────────────┐
                    │  Native AI      │
                    │  Adapter        │
                    └─────────────────┘
```

### 4.2 Phase-Gated Integration

| Phase | Duration | Adapters | Prerequisites | Validation Gate |
|-------|----------|----------|---------------|-----------------|
| **Phase 0** | 1 day | JudgeServer Deploy | None | PING + RULING_REQUEST |
| **Phase 1** | 2 days | PEU REAL, TurfAdapter | Phase 0 | Real Green Light flow |
| **Phase 2** | 2 days | FC_FlowAdapter | Phase 1 | Real CrossBolt/Reflex/Censor |
| **Phase 3** | 1 week | MemoryBankAdapter | Phase 1 | Encrypted evidence round-trip |
| **Phase 4** | 1 week | NativeAIAdapter (external API first) | Phase 1 | External AI inference |
| **Phase 5** | 1 week | TriageAdapter, AuthAdapters | Phase 2 | Real witness verification |
| **Phase 6** | 1 week | NativeAIAdapter (local llama.cpp) | Phase 4 | Local inference <500ms |
| **Phase 7** | 1 week | Persistence + WebSocket | All adapters | State survives restart |

---

## 5. ADAPTER CONTRACTS — FORMAL SPECIFICATIONS

### 5.1 Universal Adapter Error Codes

```cpp
enum class AdapterError {
    OK = 0,
    TIMEOUT = 1,
    INVALID_INPUT = 2,
    AUTH_FAILED = 3,
    GREEN_LIGHT_DENIED = 4,
    WARRANT_REQUIRED = 5,
    TOKEN_EXPIRED = 6,
    TOKEN_INVALID = 7,
    BACKEND_UNAVAILABLE = 8,
    BACKEND_ERROR = 9,
    INSUFFICIENT_AUTHORITY = 10,
    RATE_LIMITED = 11,
    INTERNAL_ERROR = 99
};
```

### 5.2 Adapter Result Wrapper

```cpp
template<typename T>
struct AdapterResult {
    AdapterError error = AdapterError::OK;
    std::optional<T> value;
    std::string error_message;
    std::string backend_source;  // "native C++ backend" | "in-memory fallback"
    bool simulated = false;
    
    bool ok() const { return error == AdapterError::OK && value.has_value(); }
    T unwrap() const { 
        if (!ok()) throw std::runtime_error(error_message);
        return *value;
    }
};
```

### 5.3 Universal Adapter Interface

```cpp
template<typename AdapterInterface>
class UniversalAdapter {
public:
    virtual ~UniversalAdapter() = default;
    
    // Health
    virtual AdapterResult<bool> health_check() = 0;
    virtual AdapterResult<std::string> get_version() = 0;
    
    // Capability discovery
    virtual AdapterResult<std::vector<std::string>> list_capabilities() = 0;
    
    // Lifecycle
    virtual AdapterResult<bool> initialize(const JsonConfig& config) = 0;
    virtual AdapterResult<bool> shutdown() = 0;
    
    // Evidence vs Authority separation
    virtual AdapterResult<Evidence> query_evidence(const Query& q) = 0;  // Read-only
    virtual AdapterResult<Authorization> request_authorization(const AuthRequest& req) = 0;  // Mutating
    
    // Testing
    virtual AdapterResult<bool> self_test() = 0;
    virtual AdapterResult<TestReport> run_diagnostics() = 0;
};
```

---

## 6. EVIDENCE vs AUTHORIZATION SEPARATION

### 6.1 Design Principle

| Category | Operations | Adapter Methods | Authority Required |
|----------|------------|-----------------|-------------------|
| **Evidence** | Query, read, list, monitor, audit | `query_*()`, `get_*()`, `list_*()`, `stream_*()` | **None** (read-only) |
| **Authorization** | Execute, approve, deny, grant, revoke, mutate | `request_*()`, `execute_*()`, `approve_*()`, `grant_*()` | **Required** (Green Light, Warrant, Operator auth) |

### 6.2 Enforcement in Adapters

```cpp
// Evidence methods — NO auth required
AdapterResult<std::vector<Record>> query_evidence(const Query& q) {
    // Read-only, no auth check
    return backend_->query(q);
}

// Authorization methods — AUTH REQUIRED
AdapterResult<Authorization> request_authorization(const AuthRequest& req) {
    // 1. Validate operator auth (Bearer token)
    if (!validate_operator_token(req.operator_token)) {
        return AdapterError::AUTH_FAILED;
    }
    // 2. Check Green Light for protected operations
    if (req.requires_green_light) {
        auto gl = peu_adapter_->request_green_light(req.operation, req.justification);
        if (!gl) return AdapterError::GREEN_LIGHT_DENIED;
    }
    // 3. Execute authorization
    return backend_->authorize(req);
}
```

---

## 7. FAILURE MODES — EXPLICIT CONTRACTS

| Component | Fail-Closed | Fail-Open | Degrade Gracefully | Notes |
|-----------|-------------|-----------|-------------------|-------|
| **PEU REAL** | ✅ | ❌ | ❌ | JudgeServer down = DENY |
| **PEU STUB** | ❌ | ✅ | ❌ | Grants for known ops |
| **TurfAdapter** | ✅ | ❌ | ❌ | DENY on any error |
| **FC_FlowAdapter** | ✅ | ❌ | ❌ | FAIL_CLOSED on any error |
| **MemoryBankAdapter** | ✅ | ❌ | ❌ | Encryption failure = DENY |
| **NativeAIAdapter** | ❌ | ❌ | ✅ | Model load failure = fallback to external |
| **TriageAdapter** | ✅ | ❌ | ❌ | Witness failure = DENY |
| **AuthAdapters** | ✅ | ❌ | ❌ | Auth failure = DENY |

---

## 8. TESTABILITY CONTRACTS

### 8.1 Adapter Test Interface

```cpp
class TestableAdapter {
public:
    // Mock backends for testing without production deps
    virtual void inject_mock_backend(std::unique_ptr<MockBackend> mock) = 0;
    
    // Scenario testing
    virtual AdapterResult<bool> simulate_failure(FailureType type) = 0;
    virtual AdapterResult<bool> simulate_timeout() = 0;
    virtual AdapterResult<bool> simulate_auth_failure() = 0;
    
    // Verification
    virtual AdapterResult<bool> verify_contract(const ContractTest& test) = 0;
};
```

### 8.2 Required Test Scenarios per Adapter

| Adapter | Happy Path | Failure Paths | Security Tests |
|---------|------------|---------------|----------------|
| **TurfAdapter** | All 11 test cases | Policy corruption, race | Impersonation, token forge |
| **FC_FlowAdapter** | CrossBolt sign, Reflex halt | Backend down, timeout | GL bypass, warrant forge |
| **MemoryBankAdapter** | Store/retrieve/query | Encryption failure, corruption | Key rotation, tamper |
| **NativeAIAdapter** | Generate, stream | Model OOM, load fail | Prompt injection, data leak |
| **TriageAdapter** | Witness verify | Crypto failure, replay | Proof forgery, sector spoof |
| **AuthAdapters** | Auth/authorize | Credential stuffing, replay | Privilege escalation |

---

## 9. MINIMAL VIABLE SECTOR 3 PROTOTYPE

### 9.1 Smallest Useful Integration Boundary

**Scope:** TurfAdapter + PEU REAL + Dashboard Terminal + Pipeline Execute

**Why This Boundary:**
- ✅ TurfAdapter already implemented and tested (11/11 PASS)
- ✅ PEU REAL only needs JudgeServer deployment (1 day)
- ✅ Dashboard terminal already uses real PTY (11/11 PASS)
- ✅ Execution Console already connected (ALL PASS)
- ✅ No new Python bindings required
- ✅ Tests exist and pass

**Deliverable:** Real Green Light flow for pipeline LOCK/INTEGRATE phases with sector-boundary enforcement.

---

## 10. CONCLUSION

The **Adapter-First Architecture** enables Sector 3 evolution without modifying original Division 1, 2, or 4 implementations. All adapters follow explicit contracts with:

- **Evidence/Authority separation** — Read-only vs mutating operations
- **Explicit failure modes** — Fail-closed by default
- **Testable contracts** — Mock backends, scenario testing
- **Explicit authority boundaries** — Adapters never grant authority
- **Testable without production** — Mock backends for all adapters

**Next Phase (R-012B):** Implement missing adapters in priority order:
1. JudgeServer deployment → PEU REAL activation
2. FC_FlowAdapter (link Div 4 core)
3. MemoryBankAdapter (unify evidence storage)
4. NativeAIAdapter (external API first, then local)
5. TriageAdapter + AuthAdapters

---

**Report Location:** `/root/FlowStation-CommandCenter/repos/AI-FlowStation/reports/R-012A_ADAPTER_FIRST_EVOLUTION_ARCHITECTURE.md`  
**Status:** ✅ DELIVERED