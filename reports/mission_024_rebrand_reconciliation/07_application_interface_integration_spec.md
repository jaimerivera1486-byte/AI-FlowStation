# Mission 024 — Application Interface and Integration Specification
## WP8: Application Interface and Integration Specification

**Date**: 2026-11-24  
**Mission**: 024 — Sovereign Ecosystem Rebrand Reconciliation & Fusion  
**Scope**: AI-FlowStation (Platform) ↔ MexiFLOW Industrial (Application) Integration  

---

## 1. Integration Overview

```
┌─────────────────────────────────────────────────────────────────────────────┐
│                         INTEGRATION ARCHITECTURE                            │
├─────────────────────────────────────────────────────────────────────────────┤
│                                                                             │
│  ┌─────────────────────────────────────────────────────────────────────┐   │
│  │                    MEXIFLOW INDUSTRIAL (Project B)                  │   │
│  │  ┌─────────────────────────────────────────────────────────────┐    │   │
│  │  │  Industrial Application Layer                                │    │   │
│  │  │  ├── Equipment Registry                                       │    │   │
│  │  │  ├── Telemetry Ingestion (Hardware Detection + Streaming)    │    │   │
│  │  │  ├── Calibration Pipeline (Execution Console)                │    │   │
│  │  │  ├── Event Correlation (Monithus S3 + S5)                    │    │   │
│  │  │  ├── Specialist AI Analysis (WP3 llama.cpp)                  │    │   │
│  │  │  ├── Independent Validation (Monithus + CrossBolt)           │    │   │
│  │  │  ├── Memory Persistence (AI Memory Bank + LogicLock)         │    │   │
│  │  │  ├── Operator Review (Execution Console + Terminal Bridge)   │    │   │
│  │  │  └── Governed Authorization (PEU Green Light + Warrants)     │    │   │
│  │  └─────────────────────────────────────────────────────────────┘    │   │
│  └─────────────────────────────────────────────────────────────────────┘   │
│                                    │                                      │
│              ┌──────────────────────┼──────────────────────┐             │
│              ▼                      ▼                      ▼             │
│     ┌─────────────────┐    ┌─────────────────┐    ┌─────────────────┐   │
│     │   PEU Adapter   │ │  FC_FLOW Adapter  │ │  Triage Adapter │   │
│     │   (Stage 2)     │ │   (Stage 3)       │ │  (Stage 3b)     │   │
│     └─────────────────┘ └─────────────────┘ └─────────────────┘   │
│              │                      │                      │         │
│              └──────────────────────┼──────────────────────┘         │
│                                     ▼                                │
│                    ┌─────────────────────────────────┐              │
│                    │     AI-FLOWSTATION CORE         │              │
│                    │  ┌───────────────────────────┐  │              │
│                    │  │ InferenceEngine           │  │              │
│                    │  │ ModelRegistry             │  │              │
│                    │  │ ComputeResourceManager    │  │              │
│                    │  │ ExecutionConsole          │  │              │
│                    │  │ OperatorShell             │  │              │
│                    │  └───────────────────────────┘  │              │
│                    └─────────────────────────────────┘              │
│                                                                     │
└─────────────────────────────────────────────────────────────────────┘
```

---

## 2. AI-FlowStation → MexiFLOW Interfaces

### 2.1 Core Platform Interfaces

| Interface | Type | Status | Description |
|-----------|------|--------|-------------|
| **Operator Shell** | C++ API (PTY/IPC) | ✅ CONNECT | `create_session()`, `destroy_session()`, `get_session()`, `list_sessions()`, `start_ipc_server()` |
| **Execution Console** | C++ API | ✅ CONNECT | `create_execution()`, `execute_step()`, `approve_step()`, `advance_phase()`, `run_validation()` |
| **Hardware Detection** | C++ API | ✅ CONNECT | `detect_system_resources()`, `get_system_resources()`, `check_model_compatibility()` |
| **Model Registry** | C++ API | ✅ CONNECT | `register_provider()`, `register_model()`, `select_best_model()`, `select_model_for_request()` |
| **Inference Engine** | C++ API | 🟡 STUB (Phase 4) | `execute()`, `execute_stream()`, `execute_batch()`, `execute_with_fallback()` |
| **PEU Adapter** | C++ API | 🔴 STUB (Stage 2) | `authenticate_operator()`, `validate_undisputed_token()`, `validate_flex_token()`, `request_green_light()` |
| **FC_FLOW Adapter** | C++ API | 🔴 BUGGY (Stage 3) | `verify_authority_chain()`, `verify_crossbolt_integrity()`, `verify_reflex_halt()`, `get_system_health()` |
| **Triage Adapter** | C++ API | 🟡 SIMULATED (Stage 3b) | `verify_dual_witness()`, `witness_bolt_fired()`, `verify_crossover_witness()`, `execute_action()` |

---

## 2.2 Operator Shell Interface

```cpp
// src/operator/shell.hpp
class ShellManager {
public:
    virtual ~ShellManager() = default;
    
    // Session Management
    virtual std::expected<std::string, std::string> create_session(
        const std::string& operator_id,
        const SessionInfo& config
    ) = 0;
    
    virtual void destroy_session(const std::string& session_id) = 0;
    virtual Session* get_session(const std::string& session_id) = 0;
    virtual const Session* get_session(const std::string& session_id) const = 0;
    virtual std::vector<SessionInfo> list_sessions(const std::string& operator_id = "") const = 0;
    
    // Global Limits
    virtual void set_max_sessions(size_t max) = 0;
    virtual void set_default_scrollback(size_t lines) = 0;
    
    // IPC Socket
    virtual std::expected<void, std::string> start_ipc_server(const std::string& socket_path) = 0;
    virtual void stop_ipc_server() = 0;
    virtual bool is_ipc_running() const = 0;
};

struct SessionInfo {
    std::string session_id;
    std::string owner_id;
    SessionType type;
    SessionStatus status;
    TerminalSize size;
    std::chrono::system_clock::time_point created_at;
    std::chrono::system_clock::time_point last_activity;
    std::string working_directory;
    std::string command;
    std::vector<std::string> env;
    uint64_t scrollback_lines = 10000;
};
```

### Session Interface
```cpp
class Session {
public:
    virtual ~Session() = default;
    
    // Lifecycle
    virtual bool start() = 0;
    virtual void stop() = 0;
    virtual bool is_running() const = 0;
    
    // Terminal I/O
    virtual bool write_input(const std::string& data) = 0;
    virtual std::string read_output(size_t max_bytes = 4096) = 0;
    virtual bool resize(const TerminalSize& size) = 0;
    
    // Session Info
    virtual const SessionInfo& get_info() const = 0;
    virtual SessionInfo& get_mutable_info() = 0;
    
    // Scrollback
    virtual std::vector<std::string> get_scrollback(size_t start_line, size_t count) const = 0;
    virtual void clear_scrollback() = 0;
    
    // Reconnection
    virtual bool reconnect() = 0;
    virtual bool catch_up_cursor() = 0;
    
    // Ownership
    virtual bool claim_ownership(const std::string& operator_id) = 0;
    virtual bool release_ownership() = 0;
    virtual bool is_owned_by(const std::string& operator_id) const = 0;
};
```

### IPC Protocol (Line-based)
```cpp
// Commands over Unix socket (AF_UNIX, SOCK_STREAM)
"CREATE_SESSION {\"operator_id\": \"...\", \"config\": {...}}"
"DESTROY_SESSION {\"session_id\": \"...\"}"
"LIST_SESSIONS {\"operator_id\": \"...\"}"
"WRITE_INPUT {\"session_id\": \"...\", \"data\": \"...\"}"
"READ_OUTPUT {\"session_id\": \"...\", \"max_bytes\": 4096}"
"RESIZE {\"session_id\": \"...\", \"cols\": 80, \"rows\": 24}"
"GET_SCROLLBACK {\"session_id\": \"...\", \"start\": 0, \"count\": 100}"
"PING"
```

---

## 2.3 Execution Console Interface

```cpp
// src/execution/console.hpp
class ExecutionConsole {
public:
    virtual ~ExecutionConsole() = default;
    
    // Pipeline Management
    virtual std::expected<std::string, std::string> create_execution(
        const std::string& name,
        const std::string& description,
        const std::string& operator_id
    ) = 0;
    
    virtual void cancel_execution(const std::string& execution_id) = 0;
    virtual const PipelineExecution* get_execution(const std::string& execution_id) const = 0;
    virtual PipelineExecution* get_mutable_execution(const std::string& execution_id) = 0;
    virtual std::vector<PipelineExecution> list_executions(
        const std::string& operator_id = "",
        PipelinePhase phase_filter = PipelinePhase::IDLE
    ) const = 0;
    
    // Step Execution
    virtual std::expected<void, std::string> execute_step(
        const std::string& execution_id,
        const std::string& step_id
    ) = 0;
    
    virtual std::expected<void, std::string> approve_step(
        const std::string& execution_id,
        const std::string& step_id,
        const std::string& approver_id,
        const std::string& role
    ) = 0;
    
    virtual std::expected<void, std::string> deny_step(
        const std::string& execution_id,
        const std::string& step_id,
        const std::string& denier_id,
        const std::string& reason
    ) = 0;
    
    // Phase Transitions
    virtual std::expected<void, std::string> advance_phase(
        const std::string& execution_id,
        PipelinePhase next_phase
    ) = 0;
    
    virtual std::expected<void, std::string> retry_step(
        const std::string& execution_id,
        const std::string& step_id
    ) = 0;
    
    // Validation
    virtual std::expected<ValidationResult, std::string> run_validation(
        const std::string& execution_id,
        const std::string& validator_name
    ) = 0;
    
    virtual std::vector<ValidationResult> get_validations(const std::string& execution_id) const = 0;
    
    // Approval Requests
    virtual std::expected<std::string, std::string> request_approval(
        const std::string& execution_id,
        const std::string& step_id,
        const std::string& description,
        const std::string& required_role,
        std::chrono::minutes timeout = std::chrono::minutes(30)
    ) = 0;
    
    virtual std::vector<ApprovalRequest> get_pending_approvals(const std::string& role = "") const = 0;
    
    // Audit & Logs
    virtual std::vector<std::string> get_audit_log(const std::string& execution_id) const = 0;
    virtual std::string get_execution_log(const std::string& execution_id) const = 0;
    
    // Room Management
    virtual std::expected<void, std::string> assign_room(const std::string& execution_id, RoomId room) = 0;
    virtual RoomId get_assigned_room(const std::string& execution_id) const = 0;
    
    // Status
    virtual bool is_execution_active(const std::string& execution_id) const = 0;
    virtual double get_execution_progress(const std::string& execution_id) const = 0;
};
```

### Pipeline Phases
```cpp
enum class PipelinePhase : uint8_t {
    IDLE = 0,
    FORGE = 1,      // Code preparation, room selection
    LOCK = 2,       // Cryptographic sealing, immutability
    SPLIT = 3,      // Logic decomposition
    SORT = 4,       // Organization, validation
    INTEGRATE = 5,  // Final assembly
    VERIFY = 6,     // Validation, testing
    COMPLETE = 7,
    FAILED = 255,
};
```

---

## 2.3 Hardware Detection Interface

```cpp
// src/native_ai/compute_resource.hpp
class ComputeResourceManager {
public:
    ComputeResourceManager();
    
    std::expected<SystemResources, std::string> detect_system_resources();
    const SystemResources& get_system_resources() const;
    void refresh_resources();
    
    // Model Compatibility
    struct CompatibilityResult {
        bool compatible;
        int tier;  // 1=optimal, 2=acceptable, 3=insufficient
        std::vector<std::string> missing;
    };
    
    CompatibilityResult check_model_compatibility(const std::string& model_name) const;
    std::vector<CompatibilityResult> batch_compatibility_check(
        const std::vector<std::string>& model_names
    ) const;
    
    // Resource Limits
    void set_memory_limit(uint64_t bytes);
    void set_vram_limit(uint64_t bytes);
    void clear_limits();
    
    // Session Management
    std::expected<std::string, std::string> create_session(const std::string& model_name);
    std::expected<InferenceSession*, std::string> get_session(const std::string& session_id);
    std::vector<InferenceSession> list_sessions() const;
    void end_session(const std::string& session_id);
    
    // Monitoring
    void start_monitoring(std::chrono::milliseconds interval = std::chrono::seconds(1));
    void stop_monitoring();
    
    // Environment
    bool is_android() const;
    bool is_termux() const;
    bool is_proot() const;
    bool is_container() const;
    
    // Cache
    uint64_t get_cache_size() const;
    void set_cache_limit(uint64_t bytes);
};

struct SystemResources {
    Architecture architecture = Architecture::UNKNOWN;
    std::string cpu_model;
    uint32_t cpu_threads = 0;
    uint64_t total_memory_bytes = 0;
    uint64_t available_memory_bytes = 0;
    std::string os_name;
    std::string os_version;
    std::string kernel_version;
    std::vector<DeviceInfo> devices;
    uint64_t total_storage_bytes = 0;
    uint64_t available_storage_bytes = 0;
    bool is_android = false;
    bool is_termux = false;
    bool is_proot = false;
    bool is_container = false;
};
```

---

## 2.4 Model Registry & Inference Engine

```cpp
// src/native_ai/model_provider.hpp

// Provider Types
enum class ProviderType : uint8_t {
    LOCAL_LLAMA_CPP = 0,
    LOCAL_ONNX = 1,
    LOCAL_TENSORRT = 2,
    EXTERNAL_OPENAI = 10,
    EXTERNAL_ANTHROPIC = 11,
    EXTERNAL_CUSTOM = 12,
    EXTERNAL_AZURE = 13,
    EXTERNAL_GOOGLE = 14,
    UNKNOWN = 255
};

// Model Capabilities
struct ModelCapabilities {
    uint64_t max_context_tokens = 4096;
    uint64_t max_output_tokens = 2048;
    bool supports_streaming = false;
    bool supports_function_calling = false;
    bool supports_vision = false;
    bool supports_embeddings = false;
    std::vector<std::string> supported_languages;
    std::string architecture;  // "llama", "mistral", "gpt"
    std::string quantization;  // "q4_k_m", "q8_0", "fp16"
};

// Inference Request
struct InferenceRequest {
    std::string request_id;
    std::string model_name;
    std::string prompt;
    std::string system_prompt;
    std::map<std::string, std::string> parameters;
    bool stream = false;
    uint64_t max_tokens = 2048;
    float temperature = 0.7f;
    float top_p = 0.9f;
    std::vector<std::string> stop_sequences;
    std::chrono::milliseconds timeout = std::chrono::seconds(60);
    bool require_green_light = false;
};

// Inference Response
struct InferenceResponse {
    std::string request_id;
    std::string model_name;
    std::string content;
    uint64_t prompt_tokens = 0;
    uint64_t completion_tokens = 0;
    uint64_t total_tokens = 0;
    std::string finish_reason;  // "stop", "length", "error"
    bool streamed = false;
    std::chrono::milliseconds latency;
    std::string error_message;
};

// Inference Options
struct InferenceOptions {
    std::string preferred_model;
    std::string fallback_model;
    bool require_green_light = false;
    uint64_t max_retries = 2;
    std::chrono::milliseconds total_timeout = std::chrono::seconds(120);
};

// Streaming Callback
using StreamCallback = std::function<void(const std::string& token, bool is_final)>;

// Inference Engine
class InferenceEngine {
public:
    InferenceEngine(ModelRegistry* registry, std::shared_ptr<peu::PEUAdapter> peu_adapter = nullptr);
    
    std::expected<InferenceResponse, std::string> execute(
        const InferenceRequest& request, 
        const InferenceOptions& options = {}
    );
    
    std::expected<void, std::string> execute_stream(
        const InferenceRequest& request,
        StreamCallback callback,
        const InferenceOptions& options = {}
    );
    
    std::vector<std::expected<InferenceResponse, std::string>> execute_batch(
        const std::vector<InferenceRequest>& requests,
        const InferenceOptions& options = {}
    );
    
    bool is_healthy() const;
    std::string get_status() const;
    
private:
    ModelRegistry* registry_;
    std::shared_ptr<peu::PEUAdapter> peu_adapter_;
    mutable std::mutex engine_mutex_;
    
    std::expected<void, std::string> check_authorization(
        const InferenceRequest& request, 
        const InferenceOptions& options
    ) const;
};
```

---

## 2.5 PEU Adapter Interface

```cpp
// include/peu/peu_adapter.hpp

// Legacy Interface (Preserved for Backward Compatibility)
namespace peu {
    enum class SectorId : uint8_t { EVOFUSE=0, LOGIC_LOCK=1, FLOW_CONTROL=2, PASSPATROL=3, SOVEREIGN_FUEL=4, MISSION_STATION=5 };
    enum class TokenType : uint8_t { NONE=0, FLEX=1, UNDISPUTED=2, OPERATOR=3 };
    enum class WithholdAction : uint8_t { ALLOW=0, DENY=1, ESCALATE=2 };
    
    struct ConnectionIdentity {
        SectorId source_sector, destination_sector;
        uint32_t process_id;
        std::string session_id;
        uint64_t timestamp_ns;
        TokenType token;
        bool is_authenticated;
    };
    
    struct SectorPolicy {
        bool flex_enabled, flex_required, green_light_required, heartbeat_required;
    };
    
    struct GovernanceCheckResult {
        bool allowed;
        std::string reason;
        bool requires_green_light;
    };
    
    class Governance {
    public:
        virtual ~Governance() = default;
        virtual GovernanceCheckResult check(const std::string& role, const std::string& action) = 0;
        virtual bool autonomous_industrial_execution_allowed(const std::string& role) = 0;
        virtual bool grant_green_light(const std::string& role, const std::string& action) = 0;
        virtual bool revoke_green_light(const std::string& role) = 0;
        virtual bool green_light_granted() const = 0;
    };
    
    class TurfControl {
    public:
        virtual ~TurfControl() = default;
        virtual WithholdAction evaluate(const ConnectionIdentity& conn) = 0;
        virtual void set_sector_policy(SectorId sector, bool flex_enabled, bool flex_required, 
                                       bool green_light_required, bool heartbeat_required) = 0;
        virtual std::string get_audit_log() = 0;
    };
    
    std::unique_ptr<Governance> create_governance();
    std::unique_ptr<TurfControl> create_turf_control(SectorId sector);
}

// NEW PEU Adapter Interface (Rebrand v4)
namespace peu {
    enum class AuthorityLevel : uint8_t {
        OPERATOR = 5,
        UNDISPUTED = 4,
        ROOM2_JUDGE = 3,
        FLEX = 2,
        PEU_INTEGRATION = 1
    };
    
    class PEUAdapter {
    public:
        virtual ~PEUAdapter() = default;
        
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
        
        // Buzzkill (RETIRED - Mission 021 #13)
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
    
    std::unique_ptr<PEUAdapter> create_peu_adapter();
}
```

---

## 2.6 FC_FLOW Adapter Interface

```cpp
// include/fc_flow/fc_flow_adapter.hpp

namespace fc_flow {
    class CrossBoltValidator {
    public:
        virtual ~CrossBoltValidator() = default;
        virtual bool is_available() const = 0;
        virtual std::expected<CrossBolt, CrossBoltError> fire(const BoltInput& input) = 0;
        virtual std::expected<void, CrossBoltError> verify(const CrossBolt& lock, const BoltInput& expected_input, uint64_t freshness_window_ms = 500) = 0;
    };
    
    class ReflexEngine {
    public:
        virtual ~ReflexEngine() = default;
        virtual HaltEvent fire(uint8_t sector_id, uint8_t stack_id, HaltReason reason) = 0;
        virtual bool is_halted(uint8_t sector_id) const = 0;
        virtual void reset(uint8_t sector_id) = 0;
        void emergency_halt_all();
        bool is_broadcast_halted() const;
        void clear_broadcast();
    };
    
    std::unique_ptr<CrossBoltValidator> create_crossbolt_validator();
    std::unique_ptr<ReflexEngine> create_reflex_engine();
}
```

---

## 2.7 Triage Adapter Interface

```cpp
// include/triage/triage_adapter.hpp

namespace triage {
    enum class SectorId : uint8_t { MONITUS=0, GUARDIAN=1, NEXUS=2, CROSSOVER=3, MONITOR=4, EXECUTOR=5 };
    enum class AlertLevel : uint8_t { CLEAR=0, NOTICE=1, WARNING=2, CRITICAL=3, EMERGENCY=4 };
    
    struct alignas(8) MSF_VectorA {
        uint64_t flow_cycle;
        SectorId sector;
        uint8_t padding[7];
        std::array<uint8_t, 32> undisputed_coin;
        std::array<uint8_t, 32> tick_salt;
        int64_t timestamp_ms;
    };
    
    struct alignas(8) MSF_VectorB {
        uint64_t flow_cycle;
        SectorId sector;
        uint8_t padding[7];
        std::array<uint8_t, 32> challenge_hash;
        int64_t timestamp_ms;
        uint8_t padding2[24];
    };
    
    class MonitusEngine {
    public:
        virtual ~MonitusEngine() = default;
        virtual const char* get_classification() const = 0;
        virtual bool verify_dual_witness(const DualWitness& witness) = 0;
        
        // S0 - Proof Engine
        virtual MSF_VectorA generate_vector_a(uint64_t flow_cycle, SectorId sector, const std::string& entropy) = 0;
        
        // S3 - Crossover
        virtual MSF_VectorB generate_vector_b(uint64_t flow_cycle, SectorId sector, const std::string& challenge_data) = 0;
        virtual bool verify_crossover_witness(const MSF_VectorA& vec_a, const MSF_VectorB& vec_b) = 0;
        
        // Proof Generation/Verification
        virtual std::string generate_proof(const MSF_VectorA& witness_a, const MSF_VectorB& witness_b) = 0;
        virtual bool verify_proof(const std::string& proof) = 0;
        
        // S5 - Executor
        virtual bool process_crossover(uint8_t from_sector, uint8_t to_sector, uint64_t cycle, const std::string& payload) = 0;
        virtual bool verify_crossover(const MSF_Crossover& crossover) = 0;
        virtual bool execute_action(const MSF_Crossover& crossover, const std::string& action) = 0;
        virtual std::vector<std::string> get_supported_actions() const = 0;
    };
    
    std::unique_ptr<MonitusEngine> create_monitus_engine(const std::string& master_secret, const std::string& hardware_dna, const std::string& authority_id);
}
```

---

## 2.8 Terminal Bridge Interface (Stage 3b)

```cpp
// src/terminal/ws_server.hpp (Planned)

namespace terminal {
    class TerminalBridge {
    public:
        virtual ~TerminalBridge() = default;
        
        // Connection Management
        virtual bool connect(const std::string& ws_url) = 0;
        virtual void disconnect() = 0;
        virtual bool is_connected() const = 0;
        
        // Session Management
        virtual std::string create_session(const SessionConfig& config) = 0;
        virtual bool destroy_session(const std::string& session_id) = 0;
        virtual SessionInfo get_session(const std::string& session_id) = 0;
        virtual std::vector<SessionInfo> list_sessions() = 0;
        
        // PTY I/O
        virtual bool write_input(const std::string& session_id, const std::string& data) = 0;
        virtual std::string read_output(const std::string& session_id, size_t max_bytes = 4096) = 0;
        virtual bool resize(const std::string& session_id, uint16_t cols, uint16_t rows) = 0;
        
        // Events
        virtual void set_data_callback(std::function<void(const std::string& session_id, const std::string& data)> cb) = 0;
        virtual void set_close_callback(std::function<void(const std::string& session_id)> cb) = 0;
        virtual void set_resize_callback(std::function<void(const std::string& session_id, uint16_t cols, uint16_t rows)> cb) = 0;
    };
    
    class TerminalBridgeFactory {
    public:
        static std::unique_ptr<TerminalBridge> create(const BridgeConfig& config);
    };
}
```

---

## 3. MexiFLOW Industrial Internal Interfaces

### 3.1 Equipment Registry
```cpp
// Equipment Registry Interface
class EquipmentRegistry {
public:
    virtual std::string register_equipment(const EquipmentSpec& spec) = 0;
    virtual EquipmentInfo get_equipment(const std::string& equipment_id) = 0;
    virtual std::vector<EquipmentInfo> list_equipment() = 0;
    virtual bool update_equipment(const std::string& equipment_id, const EquipmentSpec& spec) = 0;
    virtual bool unregister_equipment(const std::string& equipment_id) = 0;
};

struct EquipmentSpec {
    std::string name;
    std::string type;  // "pump", "sensor", "plc", "robot", "valve"
    std::map<std::string, std::string> metadata;
    TelemetryConfig telemetry;
};

struct TelemetryConfig {
    std::vector<std::string> metrics;  // "flow", "pressure", "temperature", "vibration"
    int sampling_rate_hz;
    std::string unit;
};
```

### 3.2 Telemetry Ingestion
```cpp
class TelemetryIngestion {
public:
    virtual bool ingest(const TelemetryPoint& point) = 0;
    virtual std::vector<TelemetryPoint> query(const Query& query) = 0;
    virtual bool subscribe(const Subscription& sub, Callback cb) = 0;
};

struct TelemetryPoint {
    std::string equipment_id;
    std::string metric;
    double value;
    std::string unit;
    int64_t timestamp_ns;
    std::map<std::string, std::string> tags;
};
```

### 3.2 Calibration Pipeline
```cpp
// Uses Execution Console Pipeline
class CalibrationPipeline {
public:
    virtual std::string create_calibration(const CalibrationSpec& spec) = 0;
    virtual bool execute_step(const std::string& calibration_id, const std::string& step_id) = 0;
    virtual bool approve_step(const std::string& calibration_id, const std::string& step_id, 
                              const std::string& approver_id, const std::string& role) = 0;
    virtual CalibrationResult get_result(const std::string& calibration_id) = 0;
};

struct CalibrationSpec {
    std::string equipment_id;
    std::string metric;
    CalibrationMethod method;  // LINEAR, POLYNOMIAL, LOOKUP_TABLE
    std::vector<CalibrationPoint> reference_points;
};
```

### 3.3 Event Correlation
```cpp
// Uses Monithus S3 Crossover + S5 Executor
class EventCorrelation {
public:
    virtual CorrelationResult correlate(const EventPackage& package) = 0;
    virtual bool dispatch_to_desk(const CorrelatedEvent& event, const std::string& desk) = 0;
};

struct EventPackage {
    std::string event_id;
    std::vector<TelemetryPoint> telemetry;
    std::string sector_id;
    int64_t timestamp_ns;
    std::map<std::string, std::string> context;
};
```

### 3.3 AI Analysis & Validation
```cpp
// Specialist AI Analysis (WP3)
class SpecialistAI {
public:
    virtual AnalysisResult analyze(const IncidentPackage& incident) = 0;
};

// Independent Validation (Monithus S0/S5 + CrossBolt)
class IndependentValidator {
public:
    virtual ValidationResult validate(const IncidentReport& report) = 0;
    virtual bool verify_proof(const std::string& proof) = 0;
    virtual bool verify_crossbolt(const CrossBolt& bolt) = 0;
};
```

---

## 4. Security Integration Points

### 4.1 Protected Operation Authorization
```cpp
// All protected operations in MexiFLOW must go through:
class ProtectedOperation {
public:
    virtual std::expected<Result, AuthError> execute(
        const OperationRequest& request,
        const AuthContext& auth
    ) = 0;
};

struct AuthContext {
    std::string operator_id;
    std::string green_light_id;
    std::string warrant_id;
    std::string session_id;
    std::chrono::system_clock::time_point expires_at;
    std::vector<std::string> granted_scopes;
};
```

### 4.2 AI Access Control
```cpp
// AI access levels per room/equipment
enum class AIAccessLevel { NONE, SURFACE, READ };

class AIAccessControl {
public:
    virtual bool check_access(const std::string& room, const std::string& file_path) = 0;
    virtual bool grant_access(const std::string& room, AIAccessLevel level) = 0;
    virtual void revoke_access(const std::string& room) = 0;
    virtual AIAccessLevel get_access(const std::string& room) = 0;
    virtual bool interactive_grant(const std::string& room) = 0;  // Operator prompt
};
```

---

## 5. Data Flow Summary

```
MexiFLOW Industrial
    │
    ├─► Equipment Registry ──► Model Registry (AI-FlowStation)
    │
    ├─► Telemetry Ingestion ──► Hardware Detection (AI-FlowStation)
    │                          └─► ComputeResourceManager
    │
    ├─► Calibration Pipeline ──► Execution Console (FORGE→VERIFY)
    │
    ├─► Event Correlation ──► Monithus S3 (Crossover) + S5 (Executor)
    │
    ├─► Specialist AI Analysis ──► InferenceEngine (llama.cpp/OpenAI/Anthropic)
    │
    ├─► Independent Validation ──► Monithus S0/S5 + CrossBolt
    │
    ├─► Memory Persistence ──► AI Memory Bank (SQLite) + LogicLock (future)
    │
    ├─► Operator Review ──► Execution Console + Terminal Bridge
    │
    └─► Governed Authorization ──► PEU Adapter (Green Light + Warrants)
```

---

## 6. Configuration & Deployment

### 6.1 AI-FlowStation Config
```yaml
# ai-flowstation.yaml
peu_adapter:
  endpoint: "unix:///var/run/sovereign/peu.sock"
  timeout_ms: 5000
  
fc_flow_adapter:
  crossbolt:
    freshness_window_ms: 500
  reflex:
    enabled: true
    
compute_resource:
  memory_limit_gb: 6
  vram_limit_gb: 0
  session_timeout_min: 30

model_registry:
  default_provider: "llama.cpp"
  fallback_providers: ["openai", "anthropic"]
  
inference_engine:
  max_retries: 2
  total_timeout_sec: 120
  require_green_light: true  # For protected operations
```

### 6.2 MexiFLOW Industrial Config
```yaml
# mexiflow.yaml
equipment_registry:
  persistence: "sqlite"
  path: "/var/lib/mexiflow/equipment.db"

telemetry:
  ingestion_buffer_mb: 64
  retention_days: 30
  
calibration:
  pipeline: "execution_console"
  auto_approve: false
  
event_correlation:
  monithus_adapter: true
  crossbolt_validation: true
  
ai_analysis:
  provider: "llama.cpp"
  model: "phi-3-mini-q4_k_m"
  max_tokens: 2048
  
authorization:
  peu_endpoint: "unix:///var/run/sovereign/peu.sock"
  default_require_green_light: true
  
demonstrator:
  simulate_hardware: true
  telemetry_source: "simulated"
```

---

## 7. Version Compatibility Matrix

| Component | AI-FlowStation | MexiFLOW Industrial | FC_FLOW | PEU | Monithus |
|-----------|----------------|---------------------|---------|-----|----------|
| **C++ Standard** | C++23 | C++23 | C++20 | C++20 | C++20 |
| **CMake** | 3.16+ | 3.16+ | 3.16+ | 3.16+ | 3.16+ |
| **OpenSSL** | 3.0+ | 3.0+ | 3.0+ | 3.0+ | 3.0+ |
| **libsodium** | 1.0.18+ | 1.0.18+ | 1.0.18+ | 1.0.18+ | 1.0.18+ |
| **libcurl** | 7.80+ | 7.80+ | - | - | - |
| **SQLite** | 3.38+ | 3.38+ | - | - | - |
| **llama.cpp** | b4000+ | b4000+ | - | - | - |
| **nlohmann/json** | 3.11+ | 3.11+ | 3.11+ | - | - |

---

**Document Version**: 1.0 (Mission 024)  
**Status**: DESIGN COMPLETE — AWAITING STAGE 1 AUTHORIZATION  
**Next**: Creator Approval Package → Stage 1 Authorization