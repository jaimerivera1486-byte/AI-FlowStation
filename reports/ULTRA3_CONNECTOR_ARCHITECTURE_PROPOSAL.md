# ULTRA3_CONNECTOR_ARCHITECTURE_PROPOSAL.md
## Proposed Reusable Connector Architecture for PEU Reconstruction

**Mission**: ULTRA 3 — Connector Archaeology & Integration Discovery  
**Date**: 2026-12-03  
**Classification**: INDEPENDENT INVESTIGATION — READ-ONLY  

---

## EXECUTIVE SUMMARY

This proposal defines a **minimal, reusable connector architecture** that reconnects the fragmented PEU ecosystem (D1–D6) based on discovered connectors, historical implementations, and integration gaps. The architecture prioritizes:

1. **Native-first integration** — C++ core with explicit interfaces
2. **Explicit interface contracts** — Versioned, documented, testable
3. **Clear authority boundaries** — No implicit trust between divisions
4. **Consistent authentication** — HMAC-SHA256 everywhere, libsodium for PIN A/B
5. **Fail-closed behavior** — All failures deny by default
6. **Observable message flows** — Structured logging, tracing, audit
7. **Version compatibility** — Semantic versioning, backward compatibility
8. **Minimal dependencies** — No unnecessary centralization
9. **Operator control** — Human-in-the-loop for all authority decisions
10. **Independent testing** — Every connector testable in isolation

**Core Principle**: **"Connect what belongs together. Prove compatibility. Preserve evidence. Do not centralize unnecessarily."**

---

## ARCHITECTURAL PRINCIPLES

### 1. Native-First, Adapter-Second
- Core connectors implemented in C++ with explicit header interfaces
- Cross-language adapters (Python, TypeScript) are thin wrappers over C++ core
- No business logic in adapters — only serialization/transport

### 2. Explicit Interface Contracts
- Every connector has a `.hpp` defining exact interface (classes, methods, enums, structs)
- Semantic versioning in header comments (`// v1.0.0 - 2026-12-03`)
- Breaking changes require major version bump; adapters handle translation

### 3. Explicit Authority Boundaries
- **D1 (Sovereign_PEU)**: Sole Green Light authority, Judge, 8CV, ERM, enforcement
- **D2**: Burner deployment only (no authority)
- **D3**: Dual Lock proof verification only (no authority)
- **D4**: Rebranded enforcement/crypto (consumes D1 authority)
- **D5**: Development platform (consumes D1/D3/D4 via adapters)
- **D6**: Orchestration/tooling (no architectural authority)

### 4. Consistent Authentication
- **HMAC-SHA256** for all token derivation, ruling signatures, warrant/GL signing
- **libsodium** (`crypto_auth_hmacsha256`) for PIN A/B cross-verification (D4 CrossBolt)
- **Constant-time comparison** mandatory for all secret comparisons
- **No TEST_MODE, no hardcoded keys, no PLACEHOLDER fallbacks**

### 5. Fail-Closed by Default
- All connector failures → deny/deny/close
- No mock fallbacks, no TEST_MODE bypasses
- Explicit `Result<T, Error>` returns; no exceptions across boundaries

### 6. Observable Message Flows
- Structured logging: `timestamp, component, level, message, correlation_id`
- Message tracing: `correlation_id` propagated across all connectors
- Audit logging: All authority decisions (warrants, GLs, rulings) to append-only store

### 7. Version Compatibility
- Connector interfaces versioned: `v1`, `v2`, etc. in namespace
- Adapters handle version translation; core never breaks backward compatibility
- Deprecation policy: 2 minor versions before removal

### 8. Minimal Dependencies
- Core connectors: POSIX, OpenSSL, libsodium, pthread only
- No Boost, no protobuf, no heavy frameworks
- Adapters may have additional deps (pybind11, JSON libs)

### 9. Operator Control
- All authority decisions (warrants, GLs, rulings) require operator approval
- Green Light actions require explicit operator grant
- Emergency overrides logged, audited, time-limited

### 10. Independent Testing
- Every connector has unit tests (C++ GoogleTest, Python pytest)
- Integration tests for every division boundary
- Contract tests for every interface version

---

## PROPOSED CONNECTOR ARCHITECTURE

### LAYER 0: TRANSPORT LAYER

#### Connector: `transport::UnixSocketTransport`
- **Purpose**: Abstract Unix domain socket communication
- **Interface**:
  ```cpp
  class UnixSocketTransport {
      virtual Result<void> connect(const std::string& path) = 0;
      virtual Result<void> send(const Message& msg) = 0;
      virtual Result<Message> recv() = 0;
      virtual void close() = 0;
      virtual bool is_connected() const = 0;
  };
  ```
- **Implementations**:
  - `UnixDatagramTransport` (SOCK_DGRAM) — for low-latency broadcasts
  - `UnixStreamTransport` (SOCK_STREAM) — for reliable ordered delivery
- **Configuration**: Socket path, permissions (0600), abstract namespace support
- **Security**: Credential passing (SCM_CREDENTIALS) for peer verification

#### Connector: `transport::MessageFrame`
- **Purpose**: Framed message protocol for stream sockets
- **Format**: `[opcode:1][length:4][payload:N]` (big-endian)
- **OpCodes**: `PING=0x01`, `REQUEST=0x10`, `RESPONSE=0x11`, `BROADCAST=0x20`, `ERROR=0xFF`

---

### LAYER 1: MESSAGE BUS LAYER

#### Connector: `bus::MessageBus`
- **Purpose**: Typed message routing with pub/sub and request/response
- **Interface**:
  ```cpp
  class MessageBus {
      virtual Result<void> publish(const Topic& topic, const Message& msg) = 0;
      virtual Result<void> subscribe(const Topic& topic, Handler handler) = 0;
      virtual Result<Response> request(const Topic& topic, const Request& req, Duration timeout) = 0;
      virtual void unsubscribe(const Topic& topic) = 0;
  };
  ```
- **Topics**: `warrant`, `green_light`, `alarm`, `evidence`, `ruling`, `token`, `bolt`, `audit`
- **Implementations**:
  - `UnixRelayMessageBus` — uses `UnixSocketTransport` + `UnixRelay` protocol
  - `InProcessMessageBus` — for testing (in-memory)
- **Authority**: Only Room 2 (Judge) publishes to `warrant`/`green_light`; Room 0 (Apex) subscribes to all

---

### LAYER 2: AUTHORITY LAYER (D1 CORE)

#### Connector: `authority::JudgeAuthority`
- **Purpose**: Sole Green Light authority — warrant issuance, GL issuance, rulings
- **Interface**:
  ```cpp
  class JudgeAuthority {
      virtual Result<Ruling> issue_ruling(const SessionId&, const UndisputedToken&, const FlexToken&) = 0;
      virtual Result<WarrantId> issue_warrant(const SessionId&, const TargetId&, const Crime&, const EvidenceHash&) = 0;
      virtual Result<GreenLightId> issue_green_light(const WarrantId&, const Action&) = 0;
      virtual Result<void> process_override(const OverrideReason&, const AuthToken&) = 0;
      virtual Result<void> handle_room_fall(const RoomId&, Timestamp) = 0;
      virtual ThreatScore get_threat_score(const TargetId&) = 0;
      virtual void update_threat_score(const TargetId&, float delta) = 0;
  };
  ```
- **Implementation**: `LawGic` (Room 2) — C++ native
- **Python Bridge**: `JudgeBridge` → `JudgeServer` (HMAC-SHA256 rulings)
- **Authority**: **Sole** Green Light issuer; all divisions must route through this

#### Connector: `authority::GreenLightManager`
- **Purpose**: Warrant/GL lifecycle, validation, broadcast
- **Interface**:
  ```cpp
  class GreenLightManager {
      virtual Result<GreenLightId> issue_green_light(const SessionId&, const TargetId&, const Action&, const WarrantId&, const JudgeSignature&) = 0;
      virtual Result<WarrantId> issue_warrant(const SessionId&, const TargetId&, const TargetRoom&, const Crime&, const EvidenceHash&, const JudgeSignature&) = 0;
      virtual bool validate_green_light(const GreenLight&) const = 0;
      virtual bool validate_warrant(const Warrant&) const = 0;
      virtual bool has_warrant(const WarrantId&) const = 0;
      virtual void on_green_light(const GreenLight&); // callback
      virtual void on_warrant(const Warrant&); // callback
  };
  ```
- **Implementation**: `GreenLightTrigger` (Room 2)
- **War Mode**: Separate mode flag; does NOT bypass validation

#### Connector: `authority::EvidenceRiskManager`
- **Purpose**: Evidence scoring → warrant pipeline
- **Interface**:
  ```cpp
  class EvidenceRiskManager {
      virtual Result<EvidenceBundle> submit_evidence(const SessionId&, const TargetId&, const EvidenceItems&) = 0;
      virtual void on_scored(const EvidenceBundle&); // callback
      virtual float score_evidence(const EvidenceItems&) = 0; // internal or remote
  };
  ```
- **Implementation**: `ErmBridge` → Python ERM Server (remote scoring)
- **Fail-Closed**: No mock fallback; connection failure → error

#### Connector: `authority::AuthenticationFlow`
- **Purpose**: 3FA orchestration across rooms
- **Interface**:
  ```cpp
  class AuthenticationFlow {
      virtual Result<SessionId> request_auth(const UserId&, const Email&, const LocationHint&) = 0;
      virtual void set_email_checker(EmailCheckCallback);
      virtual void set_location_checker(LocationCheckCallback);
      virtual void set_judge_ruling(JudgeRulingCallback);
      virtual void set_fuel_issuer(FuelIssueCallback);
      virtual bool is_granted(const SessionId&);
      virtual bool is_denied(const SessionId&);
      virtual TOTPPass get_totp_pass(const SessionId&);
  };
  ```
- **Implementation**: `AuthFlow` (per-room instance)
- **Callbacks**: Implemented by each room (Room 1→3→4→2→0→1)

---

### LAYER 3: ENFORCEMENT LAYER

#### Connector: `enforcement::EnforcementEngine`
- **Purpose**: ERM-gated enforcement (warrant + GL required)
- **Interface**:
  ```cpp
  class EnforcementEngine {
      virtual Result<EnforcementResult> enforce(const TargetId&, EnforcementMode, const Reason&, Timestamp) = 0;
      virtual Result<EnforcementResult> enforce_zero_tolerance(const TargetId&, IncidentType, const Evidence&, Timestamp) = 0;
      virtual Result<void> purge(const TargetId&, Timestamp) = 0; // Sector 0 only
      virtual uint8_t get_enforcement_count(const TargetId&) = 0;
      virtual bool is_escalated(const TargetId&) = 0;
  };
  ```
- **Implementations**:
  - `Buzzkill` (D1) — ERM-gated, 7 modes, SIT at 3
  - `Censor` (D4) — Rebranded Buzzkill, same modes, requires real ERM

#### Connector: `enforcement::TokenEnforcement`
- **Purpose**: Token lifecycle (birth, admit, replay, strike, burn)
- **Interface**:
  ```cpp
  class TokenEnforcement {
      virtual GateResult birth_token(RoomId) = 0;
      virtual GateResult admit(RoomId, TokenValue) = 0;
      virtual void burn_all() = 0;
      virtual bool verify_hmac(TokenValue, RoomId, Timestamp) = 0;
  };
  ```
- **Implementations**:
  - `PredatorGate` (D1/D2/D4) — identical C++ API, C API for Python
  - `BurnerGate` (Python) — legacy, incomplete HMAC verify

#### Connector: `enforcement::IsolationManager`
- **Purpose**: Sector isolation, quarantine, fuel cut
- **Interface**:
  ```cpp
  class IsolationManager {
      virtual Result<void> isolate(SectorMask) = 0;
      virtual Result<void> quarantine(SectorId) = 0;
      virtual Result<void> cut_fuel(SectorId) = 0;
      virtual Result<void> restore(SectorId) = 0;
  };
  ```
- **Implementation**: `BlackSeal` (D4)

#### Connector: `enforcement::ResponseEscalator`
- **Purpose**: Automated response escalation (ADVISE → TERMINATE)
- **Interface**:
  ```cpp
  class ResponseEscalator {
      virtual EnforcementMode escalate(TargetId, EnforcementMode current, ThreatLevel) = 0;
  };
  ```
- **Implementation**: `React` (D4)

#### Connector: `enforcement::AutonomousResponse`
- **Purpose**: Sub-millisecond autonomous response
- **Interface**:
  ```cpp
  class AutonomousResponse {
      virtual void trigger(TargetId, Evidence) = 0;
  };
  ```
- **Implementation**: `Reflex` (D4)

#### Connector: `enforcement::CpuPinnedValidator`
- **Purpose**: CPU-affinitized validation worker
- **Interface**:
  ```cpp
  class CpuPinnedValidator {
      virtual void queue_token(Token) = 0;
      virtual void ignite() = 0;
      virtual void shutdown() = 0;
  };
  ```
- **Implementation**: `SlingshotValidator` (D4) — `sched_setaffinity`

---

### LAYER 4: CRYPTO LAYER

#### Connector: `crypto::HmacEngine`
- **Purpose**: HMAC-SHA256 operations (token derivation, signing, verification)
- **Interface**:
  ```cpp
  class HmacEngine {
      virtual TokenHash hmac_sha256(const Key&, const Data&) = 0;
      virtual bool verify_hmac(const Key&, const Data&, const TokenHash&) = 0; // constant-time
      virtual TokenHash derive_token(const Key&, RoomId src, RoomId dst, Timestamp) = 0;
      virtual bool verify_token(const Token&, Timestamp) = 0;
  };
  ```
- **Implementation**: `TokenEngine` (D1) — OpenSSL HMAC-SHA256, SecureBuffer for keys

#### Connector: `crypto::PinVerifier`
- **Purpose**: PIN A/B cross-verification (libsodium)
- **Interface**:
  ```cpp
  class PinVerifier {
      enum class Error { OK, INVALID_PIN, REPLAY, STALE, HMAC_FAIL };
      virtual Error verify(PinA, PinB, Lock, Timestamp) = 0;
  };
  ```
- **Implementation**: `CrossBolt` (D4) — libsodium `crypto_auth_hmacsha256`

#### Connector: `crypto::TokenVault`
- **Purpose**: Secure token storage, derivation, invalidation
- **Interface**:
  ```cpp
  class TokenVault {
      virtual UndisputedToken mint_undisputed(Seed, Timestamp) = 0;
      virtual FlexToken mint_flex(RoomId src, RoomId dst, Timestamp) = 0;
      virtual void invalidate(TargetId) = 0;
      virtual bool verify_undisputed(const UndisputedToken&, Timestamp) = 0;
      virtual bool verify_flex(const FlexToken&, Timestamp) = 0;
  };
  ```
- **Implementations**: `UndisputedCoin`, `FlexToken` (D1/D4)

#### Connector: `crypto::SecureWiper`
- **Purpose**: Secure memory zeroization
- **Interface**:
  ```cpp
  class SecureWiper {
      virtual void wipe(void* ptr, size_t len) = 0; // sodium_memzero + mlock
      virtual void mlock_region(void* ptr, size_t len) = 0;
      virtual void munlock_region(void* ptr, size_t len) = 0;
  };
  ```
- **Implementation**: `RamWiper` (D1/D2/D4) — `sodium_memzero`, `mlock`

---

### LAYER 5: MESH TIMING LAYER

#### Connector: `mesh::MeshTimingEngine`
- **Purpose**: 8CV distributed timing, energy accounting, token validation
- **Interface**:
  ```cpp
  class MeshTimingEngine {
      virtual Result<void> tick(Timestamp) = 0; // 0.27s interval
      virtual bool validate_token(const FlexToken&, RoomId, Timestamp) = 0;
      virtual Energy get_room_energy(RoomId) = 0;
      virtual bool has_fuel(const std::string& action) = 0;
      virtual void spend_fuel(RoomId, Amount) = 0;
  };
  ```
- **Implementation**: `EightCV` (D1) — 6-room, 0.27s tick, EnergyBank, Stabilizer, FCFlowCore
- **D4**: `EightCV` stub — must be replaced with ported D1 implementation

#### Connector: `mesh::CrossValidator`
- **Purpose**: Cross-validates PIN A/B tokens across sectors
- **Interface**:
  ```cpp
  class CrossValidator {
      virtual bool validate(TokenA, TokenB) = 0;
  };
  ```
- **Implementation**: `CrossValidator` (D4) — uses PredatorGate + CrossBolt

---

### LAYER 6: PROOF/VERIFICATION LAYER (D3)

#### Connector: `proof::ProofEngine`
- **Purpose**: HMAC-SHA256 proof generation (6-component)
- **Interface**:
  ```cpp
  class ProofEngine {
      virtual MSF_VectorA generate_vector_a(FlowCycle, SectorId, Entropy) = 0;
      virtual ProofSignature generate_proof_signature(VectorA, VectorB, FlowCycle) = 0; // HMAC-SHA256
  };
  ```
- **Implementation**: `MonitusProofEngine` (D3) — 6-component HMAC-SHA256

#### Connector: `proof::CrossoverValidator`
- **Purpose**: Heterogeneous witness validation (SHA-256 + HMAC)
- **Interface**:
  ```cpp
  class CrossoverValidator {
      virtual void ingest_vector_a(const VectorA&) = 0;
      virtual VectorB generate_vector_b(FlowCycle, SectorId, Challenge) = 0;
      virtual bool validate_crossover(const VectorA&, const VectorB&) = 0; // HMAC + timing
  };
  ```
- **Implementation**: `CrossoverNode` (D3) — **FIX: add HMAC verification of witness A**

#### Connector: `proof::Executor`
- **Purpose**: Order-bound hardware execution gatekeeper
- **Interface**:
  ```cpp
  class Executor {
      virtual ExecutionStatus execute_order(Command, VectorA, VectorB) = 0; // HMAC verify
      virtual bool is_command_fresh(Timestamp) = 0; // 500ms window
      virtual void register_callback(CommandType, Callback) = 0;
  };
  ```
- **Implementation**: `ExecutorNode` (D3) — **FIX: change XOR to HMAC-SHA256 verify**

---

### LAYER 7: CROSS-DIVISION ADAPTERS (D5)

#### Connector: `adapter::PeuAdapter`
- **Purpose**: D5 ↔ D1 authority bridge
- **Protocol**: Unix socket + JSON (matching JudgeBridge/ERMBridge)
- **Endpoints**:
  - `/tmp/sovereign/judge_python.sock` — `RULING_REQUEST`/`PING`
  - `/tmp/sovereign/erm_python.sock` — `SCORE_EVIDENCE`
- **Interface**:
  ```python
  class PeuAdapter:
      def request_ruling(self, session_id: str, undisputed: Token, flex: Token) -> JudgeRuling
      def judge_alive(self) -> bool
      def score_evidence(self, bundle_id: str, session_id: str, target_id: str, items: List[str]) -> EvidenceBundle
      def health_check(self) -> AdapterHealth
  ```

#### Connector: `adapter::FcFlowAdapter`
- **Purpose**: D5 ↔ D4 crypto/enforcement/isolation
- **Protocol**: C++ shared library + pybind11 bindings
- **Dependencies**: D4 `core_engine` library
- **Interface**:
  ```python
  class FcFlowAdapter:
      def crossbolt_verify(self, pin_a: bytes, pin_b: bytes, lock: bytes, ts: int) -> CrossBoltResult
      def censor_enforce(self, target: str, mode: str, reason: str) -> CensorResult
      def blackseal_isolate(self, sector_mask: int) -> bool
      def react_escalate(self, target: str, mode: str, level: int) -> EnforcementMode
      def reflex_trigger(self, target: str, evidence: bytes) -> bool
      def fuel_deposit(self, room: int, amount: int) -> bool
  ```

#### Connector: `adapter::TriageAdapter`
- **Purpose**: D5 ↔ D3 Dual Lock proof verification
- **Protocol**: C++ shared library + pybind11 bindings
- **Dependencies**: D3 `triage` library
- **Interface**:
  ```python
  class TriageAdapter:
      def generate_vector_a(self, cycle: int, sector: int, entropy: str) -> VectorA
      def generate_proof(self, witness_a: VectorA, witness_b: VectorB, cycle: int) -> bytes
      def crossover_ingest(self, vector_a: VectorA) -> None
      def generate_vector_b(self, cycle: int, sector: int, challenge: str) -> VectorB
      def validate_crossover(self, vec_a: VectorA, vec_b: VectorB) -> bool
      def execute_order(self, command: Command, witness_a: VectorA, witness_b: VectorB) -> ExecutionStatus
  ```

#### Connector: `adapter::NativeAiProvider`
- **Purpose**: Local/remote AI inference
- **Priority**: 1. llama.cpp (local) 2. OpenAI 3. Anthropic
- **Interface**:
  ```python
  class NativeAiProvider:
      def generate(self, prompt: str, model: str, params: Dict) -> str
      async def stream_generate(self, prompt: str, model: str, params: Dict) -> AsyncIterator[str]
      def embed(self, text: str, model: str) -> List[float]
      def health_check(self) -> ProviderHealth
  ```

---

### LAYER 8: MONITORING/DIAGNOSTICS LAYER

#### Connector: `monitoring::HealthCheck`
- **Purpose**: Standardized health reporting for all connectors
- **Interface**:
  ```cpp
  class HealthCheck {
      virtual AdapterHealth health_check() = 0;
  };
  ```
- **Struct**:
  ```cpp
  struct AdapterHealth {
      enum Status { HEALTHY, DEGRADED, UNHEALTHY, UNKNOWN };
      Status status;
      std::string message;
      std::map<std::string, std::string> metrics;
      Timestamp last_check;
  };
  ```

#### Connector: `monitoring::AuditLogger`
- **Purpose**: Append-only audit trail for authority decisions
- **Interface**:
  ```cpp
  class AuditLogger {
      virtual void log_warrant(const Warrant&) = 0;
      virtual void log_green_light(const GreenLight&) = 0;
      virtual void log_ruling(const JudgeRuling&) = 0;
      virtual void log_enforcement(const EnforcementRecord&) = 0;
      virtual void log_override(const OverrideRecord&) = 0;
  };
  ```
- **Storage**: Append-only file (JSONL) + optional syslog

#### Connector: `monitoring::MessageTracer`
- **Purpose**: Distributed tracing for message flows
- **Interface**:
  ```cpp
  class MessageTracer {
      virtual CorrelationId start_trace(const std::string& operation) = 0;
      virtual void add_span(CorrelationId, const std::string& component, const std::string& operation) = 0;
      virtual void end_trace(CorrelationId, Status) = 0;
  };
  ```
- **Propagation**: `correlation_id` header in all messages

---

## INTEGRATION PATTERNS

### Pattern 1: Native Core + Adapter Shell
```
┌─────────────────────────────────────┐
│        Python Adapter (D5)          │  ← Thin wrapper
├─────────────────────────────────────┤
│        C++ Core (D1/D3/D4)          │  ← Business logic
├─────────────────────────────────────┤
│     Transport (Unix Socket)         │  ← Layer 0
└─────────────────────────────────────┘
```
- C++ core owns all logic, state, security
- Adapter handles: serialization, transport, language mapping
- No business logic in adapter

### Pattern 2: Callback-Based Room Coordination
```
Room 1 (AuthFlow) ──request_auth──► Room 3 (EmailCheck)
                                      │
                                      ▼
Room 1 ◄────UndisputedToken──── Room 4 (LocationCheck)
                                      │
                                      ▼
Room 1 ◄────FlexToken────────── Room 2 (JudgeRuling)
                                      │
                                      ▼
Room 1 ◄────TOTPPass──────────── Room 0 (FuelIssue)
```
- UnixRelay broadcasts typed messages
- Each room implements its callback
- AuthFlow orchestrates state machine

### Pattern 3: Warrant → Green Light → Enforcement Pipeline
```
Room 3 (Evidence) ──submit_evidence──► ERMBridge ──Python ERM──► Score
                                                              │
                                                              ▼ (score ≥ 0.75)
Room 2 (LawGic) ──issue_warrant──► GreenLightTrigger ──issue_green_light──► Buzzkill
                                                              │
                                                              ▼ (warrant + GL)
Buzzkill ──execute──► ERM (mark_executed) ──Relay────► Room 0 (Apex)
```

---

## SECURITY ARCHITECTURE

### Authentication Hierarchy
```
Operator (Level 5)          ← Ultimate authority
    ↓
UNDISPUTED (Level 4)        ← Root PEU authority
    ↓
Room 2 / Judge (Level 3)    ← Sole Green Light authority
    ↓
FLEX (Level 2)              ← Subordinate validation
    ↓
PEU Integration (Level 1)   ← Permission-scoped
```

### Cryptographic Standards
| Operation | Algorithm | Library | Key Management |
|-----------|-----------|---------|----------------|
| Token HMAC | HMAC-SHA256 | OpenSSL | `SOVEREIGN_MASTER_KEY` env |
| Ruling Signature | HMAC-SHA256 | OpenSSL | `SOVEREIGN_JUDGE_SECRET_KEY` env |
| PIN A/B | HMAC-SHA256 | libsodium | Per-session keys |
| FlexToken | HMAC-SHA256 | OpenSSL | `SOVEREIGN_MASTER_KEY` env |
| UndisputedCoin | HMAC-SHA256 | libsodium | Per-session keys |
| Proof Signature | HMAC-SHA256 | OpenSSL | `master_secret` config |
| Secure Wipe | sodium_memzero | libsodium | N/A |

### Key Rotation
- **Master Key**: Rotated via `ScrambleBoot::rotate()` on hostile MDM detection
- **Judge Key**: Manual rotation via env var update + SIGHUP
- **Session Keys**: Ephemeral per-session (derived from master + entropy)

### Fail-Closed Policies
| Failure | Policy |
|---------|--------|
| Judge Server unreachable | Deny ruling |
| ERM Server unreachable | Deny warrant/GL (no mock fallback) |
| Transport failure | Deny/close connection |
| Signature verification fail | Deny |
| Replay detected | Deny, increment strikes |
| Crypto operation fail | Deny, secure wipe |

---

## DEPLOYMENT ARCHITECTURE

### Process Topology
```
┌─────────────────────────────────────────────────────────────────────┐
│                        HOST MACHINE                                  │
├─────────────────────────────────────────────────────────────────────┤
│  ┌──────────────┐  ┌──────────────┐  ┌──────────────┐              │
│  │  D1 Daemon   │  │  D5 Dashboard│  │  D3 Triage   │              │
│  │  (sovereign_ │  │  (FlowServer)│  │  (Monitus)   │              │
│  │   _daemon)   │  │  (Python)    │  │  (C++ lib)   │              │
│  └──────┬───────┘  └──────┬───────┘  └──────┬───────┘              │
│         │                 │                 │                      │
│  Unix Sockets (abstract namespace or /var/run/sovereign/)          │
│         │                 │                 │                      │
│  ┌──────▼─────────────────▼─────────────────▼───────┐             │
│  │              SHARED MEMORY / FILESYSTEM             │             │
│  │  /tmp/sovereign/judge_python.sock                 │             │
│  │  /tmp/sovereign/erm_python.sock                   │             │
│  │  /tmp/burner_gate.sock                            │             │
│  │  /tmp/operator_shell_ipc.sock                     │             │
│  │  /var/run/sovereign/room<N>.sock                  │             │
│  └────────────────────────────────────────────────────┘             │
└─────────────────────────────────────────────────────────────────────┘
```

### Socket Configuration
| Socket | Path | Permissions | Namespace |
|--------|------|-------------|-----------|
| Judge Server | `/tmp/sovereign/judge_python.sock` | 0600 | Abstract or filesystem |
| ERM Server | `/tmp/sovereign/erm_python.sock` | 0600 | Abstract or filesystem |
| Relay (Room N) | `@sovereign/room<N>` | N/A | **Abstract namespace** |
| Burner IPC | `@sovereign/burner_gate` | N/A | **Abstract namespace** |
| Operator Shell | `@sovereign/operator_shell` | N/A | **Abstract namespace** |

**Prefer abstract namespace sockets** (`@name`) for:
- No filesystem permissions needed
- Automatic cleanup on process exit
- Namespace isolation

---

## VERSIONING & COMPATIBILITY

### Connector Versioning
- **Format**: `MAJOR.MINOR.PATCH` in header comment
- **Breaking Change**: MAJOR bump (interface change)
- **Feature Addition**: MINOR bump (backward compatible)
- **Bug Fix**: PATCH bump

### Adapter Version Translation
```cpp
namespace adapter::v1 {
    struct JudgeRuling_v1 { ... };
}
namespace adapter::v2 {
    struct JudgeRuling_v2 { 
        JudgeRuling_v1 base;
        std::string additional_field; // new field
    };
    
    // Translation
    JudgeRuling_v2 upgrade(const JudgeRuling_v1& v1) { ... }
    JudgeRuling_v1 downgrade(const JudgeRuling_v2& v2) { ... }
}
```

### Deprecation Policy
- Deprecated in MINOR version
- Removed after 2 MINOR versions
- Adapter handles translation during transition

---

## TESTING ARCHITECTURE

### Test Layers
1. **Unit Tests** — Each connector in isolation (mock dependencies)
2. **Contract Tests** — Interface compliance for each version
3. **Integration Tests** — Division boundaries (D1↔D5, D1↔D4, D5↔D3)
4. **End-to-End Tests** — Full authority chain (Operator → Judge → Warrant → GL → Buzzkill → ERM → Room 0)
4. **Security Tests** — Crypto verification, fail-closed, replay, tamper
5. **Chaos Tests** — Network partition, process crash, resource exhaustion

### Test Organization
```
tests/
├── unit/
│   ├── transport/
│   ├── crypto/
│   ├── authority/
│   ├── enforcement/
│   └── mesh/
├── contract/
│   ├── v1/
│   └── v2/
├── integration/
│   ├── d1_d5_peu/
│   ├── d1_d4_enforcement/
│   ├── d5_d3_triage/
│   └── d5_d4_fcflow/
├── e2e/
│   ├── authority_chain/
│   ├── war_mode/
│   └── room_fall/
├── security/
│   ├── crypto/
│   ├── replay/
│   ├── tamper/
│   └── fail_closed/
└── chaos/
    ├── network_partition/
    ├── process_crash/
    └── resource_exhaustion/
```

### CI/CD Integration
- All tests run on every commit
- Contract tests gate merges
- E2E tests gate releases
- Security tests gate production deployment

---

## MIGRATION STRATEGY

### Phase 1: Foundation (Week 1-2)
- [ ] Implement `transport::UnixSocketTransport` with abstract namespace
- [ ] Implement `bus::MessageBus` over UnixRelay protocol
- [ ] Fix D1 daemon: compile all rooms, wire JudgeBridge, remove mocks
- [ ] Harden Python Judge/ERM servers (remove TEST_MODE, rotate keys, 0600 perms)

### Phase 2: Core Authority (Week 2-3)
- [ ] Wire AuthFlow callbacks for all rooms
- [ ] Wire ApexPredator in daemon
- [ ] Fix LawGic placeholder checks → crypto
- [ ] Replace LawGic std::hash with HMAC-SHA256 justice log
- [ ] Remove TokenEngine PLACEHOLDER fallback

### Phase 3: D4 Activation (Week 3-4)
- [ ] Remove ERM stub from D4 CMake
- [ ] Add all 9 D4 components to CMakeLists.txt
- [ ] Wire D4 Censor to real ERM
- [ ] Wire D4 BurnerBridge to BurnerIPC socket
- [ ] Activate CrossBolt, SlingshotValidator, BlackSeal, React, Reflex, Monitus

### Phase 4: Cross-Division Adapters (Week 4-6)
- [ ] Implement PEU Adapter (D5→D1)
- [ ] Implement FC_FLOW Adapter (D5→D4)
- [ ] Implement Triage Adapter (D5→D3)
- [ ] Implement Native AI Provider (llama.cpp)

### Phase 5: D3 Crypto Fix (Week 5)
- [ ] Fix ExecutorNode XOR→HMAC mismatch
- [ ] Add HMAC verification to CrossoverNode
- [ ] Wire D3 MonitusProofEngine → D4 CrossBolt

### Phase 6: Hardening (Week 6+)
- [ ] Add replay protection (nonce stores) to all connectors
- [ ] Implement key rotation API
- [ ] Add audit logging for all authority decisions
- [ ] Add distributed tracing (correlation_id)
- [ ] Chaos testing (network partition, crash, exhaustion)

---

## ALTERNATIVE ARCHITECTURES CONSIDERED

### Alternative 1: Centralized Message Broker (Redis/NATS)
- **Pros**: Decoupled, scalable, built-in pub/sub
- **Cons**: External dependency, single point of failure, added complexity
- **Decision**: **REJECTED** — Unix sockets + abstract namespace sufficient for local deployment

### Alternative 2: gRPC/Protobuf for All Inter-Division Communication
- **Pros**: Strong typing, code generation, HTTP/2
- **Cons**: Heavy dependencies, overkill for local IPC, adds latency
- **Decision**: **REJECTED** — Unix sockets + JSON sufficient for local deployment

### Alternative 3: Centralized Config Service (etcd/Consul)
- **Pros**: Dynamic config, service discovery
- **Cons**: External dependency, added complexity
- **Decision**: **REJECTED** — File-based config + env vars sufficient

### Alternative 4: Single Process Monolith
- **Pros**: No IPC complexity, maximum performance
- **Cons**: No fault isolation, no language flexibility, deployment coupling
- **Decision**: **REJECTED** — Division boundaries are architectural requirements

### Alternative 5: Message Broker per Division (Kafka per division)
- **Pros**: Isolation, replay, durability
- **Cons**: Massive overhead for local deployment
- **Decision**: **REJECTED** — Over-engineered

---

## TRADE-OFF ANALYSIS

| Decision | Trade-off | Rationale |
|----------|-----------|-----------|
| **Unix sockets vs gRPC** | Performance vs standardization | Local deployment → Unix sockets win |
| **Abstract namespace vs filesystem sockets** | Cleanup vs visibility | Abstract wins for auto-cleanup |
| **JSON vs Protobuf** | Readability vs efficiency | JSON for debuggability; Protobuf only if needed |
| **C++ core + Python adapters vs pure Python** | Performance vs velocity | C++ for crypto/performance; Python for orchestration |
| **Abstract namespace vs filesystem** | Auto-cleanup vs debuggability | Abstract wins for production |
| **Fail-closed vs fail-open** | Safety vs availability | Fail-closed mandatory for authority |
| **Native-first vs adapter-first** | Performance vs flexibility | Native-first for security-critical paths |

---

## RISK REGISTER

| Risk | Likelihood | Impact | Mitigation |
|------|------------|--------|------------|
| D1 LawGic crypto refactor introduces bugs | Medium | High | Comprehensive tests, staged rollout |
| D3 ExecutorNode crypto fix breaks compatibility | Low | High | Dual-mode during transition |
| D5 adapter performance overhead | Low | Medium | Benchmark, optimize hot paths |
| Abstract namespace socket cleanup on crash | Low | Medium | SO_REUSEPORT, proper signal handling |
| D4 sector implementation scope creep | Medium | Medium | Strict scope, timeboxed sprints |
| Key rotation breaks existing sessions | Low | High | Graceful rotation with overlap period |

---

## FINAL RECOMMENDATION

**Adopt this connector architecture as the reconstruction blueprint.**

**Minimum Viable Connector Set for Functional Authority Chain**:
1. `transport::UnixSocketTransport` (abstract namespace)
2. `bus::MessageBus` (UnixRelay protocol)
3. `authority::JudgeAuthority` (LawGic + JudgeBridge + Python Judge)
4. `authority::GreenLightManager` (GreenLightTrigger)
5. `authority::EvidenceRiskManager` (ERMBridge + Python ERM)
6. `authority::AuthenticationFlow` (AuthFlow + Rooms 1,3,4,5)
7. `enforcement::EnforcementEngine` (Buzzkill/Censor + ERM)
8. `enforcement::TokenEnforcement` (PredatorGate)
8. `crypto::HmacEngine` (TokenEngine)
9. `crypto::PinVerifier` (CrossBolt)
10. `mesh::MeshTimingEngine` (EightCV)
11. `adapter::PeuAdapter` (D5→D1)
12. `adapter::FcFlowAdapter` (D5→D4)
13. `adapter::TriageAdapter` (D5→D3)
14. `monitoring::AuditLogger` (all authority decisions)
15. `monitoring::HealthCheck` (all connectors)

**Total: 15 connectors** — minimal set for functional, secure, observable authority chain across D1–D5.

**D6 (MexiFLOW/FF-002)** remains orchestration/tooling layer — no architectural connectors required.

---

**Report Complete**: ULTRA3_CONNECTOR_ARCHITECTURE_PROPOSAL.md  
**Classification**: INDEPENDENT INVESTIGATION — READ-ONLY  
**Status**: ✅ COMPLETE