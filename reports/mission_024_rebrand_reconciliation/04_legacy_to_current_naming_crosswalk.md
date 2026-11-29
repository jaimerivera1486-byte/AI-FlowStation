# Mission 024 — Legacy-to-Current Naming Crosswalk
## WP5: Legacy-to-Current Naming Crosswalk

**Date**: 2026-11-24  
**Scope**: All 5 Divisions + AI-FlowStation Division 5  
**Purpose**: Authoritative mapping from legacy terminology to current rebrand terminology  

---

## 1. PEU (Division 1) — Rebrand Nomenclature

### 1.1 Room/ Sector Renaming

| Legacy Name | Rebrand Name | Sector ID | Notes |
|-------------|--------------|-----------|-------|
| Room 0 / S0 | **Sovereign Fuel** | 0 | Entropy, auth gateway, SOC, APEX Predator |
| Room 1 / S1 | **CypheReignTrigger** / **16_LawGic** | 1 | 3FA auth trigger / cert authority |
| Room 2 / S2 | **EvoFuse** / **16_LawGic** | 2 | Justice Py / Sole Green Light issuer |
| Room 3 / S3 | **Vortex** / **Retribution Force** | 3 | Crossover node (shared) |
| Room 4 / S4 | **Interceptor** / **AiZone Contr** | 4 | Network monitor / bottom loop |
| Room 5 / S5 | **AizQuad** / **SIT Doom Squad** | 5 | Special forces / recovery |

### 1.2 Core Components

| Legacy Term | Rebrand Term | Notes |
|-------------|--------------|-------|
| Undisputed Coin v3 | **Undisputed Coin v4** | OpenSSL 3.x EVP_MAC upgrade |
| HMAC_CTX | **EVP_MAC / EVP_MAC_CTX** | OpenSSL 3.x native |
| HMAC-SHA256 (HMAC_CTX) | **EVP_MAC / EVP_MAC_CTX** | OpenSSL 3.x native |
| Decoy Master Key | **Decoy Master Key** | Unchanged (visible bait) |
| Undisputed Core | **Undisputed Core** | Hidden derivation, 0.27s tick |
| Tick Salt | **Tick Salt** | 0.27s lifespan, 16 bytes |
| Decoy Master Key | **MasterKey** (Bait Token) | New: `MK-` prefix, Room 5 honeypot |
| Buzzkill | **RETIRED** | Do not resurrect — Mission 021 Authority #13 |
| BuzzkillTier | **RETIRED** | SURGICAL/SCORCHED/LIVE_BURN retired |
| BuzzResult | **RETIRED** | OK/DENIED/ESCALATED/FAILED/SELF_DEFENSE/NO_WARRANT/TARGET_ALREADY_DOWN/ENGINE_NOT_INITIALIZED/INVALID |
| Buzzkill Tier | **Surgical Halt / Emergency Halt** | Replaces Buzzkill terminology |
| `harden()` | **New** | prctl + ptrace hardening |
| `on_auth_fail()` | **New** | DIE/LIVE fork with bait mint |
| `MasterKey` | **New** | Bait token (MK-), Room 5 honeypot |
| `on_auth_fail()` | **New** | DIE/LIVE fork with bait mint |
| `MintKey` | **MasterKey** | Renamed |
| `BaitToken` | **MasterKey** | Renamed |

### 1.3 Token System

| Legacy Term | Rebrand Term | Notes |
|-------------|--------------|-------|
| Flex Token | **Flex Token** | Unchanged (HMAC-SHA256, 30s TTL, 2-factor) |
| FlexToken | **FlexToken** | Unchanged structure |
| Factor One | **Factor One** | Source room vouches |
| Factor Two | **Factor Two** | HMAC verified |
| TokenHash | **TokenHash** | `std::array<uint8_t, 32>` |
| UndisputedCoinState | **UndisputedCoinState** | Seed + master_key, dissolve/deny |
| TokenHash | **TokenHash** | `std::array<uint8_t, 32>` |
| SovereignKey | **SovereignKey** | `std::array<uint8_t, 32>` |

### 1.4 Authority & Governance

| Legacy Term | Rebrand Term | Notes |
|-------------|--------------|-------|
| Room 2 | **Justice Py** | Sole Green Light issuer |
| Green Light | **Green Light** | Unchanged (Room 2 only) |
| Warrant | **Warrant** | Room 2 only, Room 0 copy |
| GreenLight | **GreenLight** | Struct unchanged |
| Warrant | **Warrant** | Struct unchanged |
| JudgeRuling | **JudgeRuling** | PENDING/GRANTED/DENIED/EXPIRED |
| Buzzkill | **RETIRED** | Mission 021 Authority #13 |
| BuzzkillTier | **RETIRED** | SURGICAL/SCORCHED/LIVE_BURN |
| BuzzResult | **RETIRED** | |
| BuzzMode | **RETIRED** | |
| BuzzkillTier | **Surgical Halt / Emergency Halt** | Replacement terms |
| Buzzkill | **Surgical Halt / Emergency Halt** | Replacement terms |

### 1.5 Threat & Incident Types

| Legacy Term | Rebrand Term | Notes |
|-------------|--------------|-------|
| ThreatLevel | **ThreatLevel** | LOW/MEDIUM/HIGH/CRITICAL |
| IncidentType | **IncidentType** | Added: WARRANT_BREACH, HOSTILE_CONNECT, ROOM_FALL, ACCOUNT_TAKEOVER, BRUTE_FORCE |
| TOKEN_INVALID | **TOKEN_INVALID** | |
| REPLAY_ATTACK | **REPLAY_ATTACK** | |
| RATE_EXCEEDED | **RATE_EXCEEDED** | |
| MESH_PROBE | **MESH_PROBE** | |
| AUTH_FAILURE | **AUTH_FAILURE** | |

### 1.6 System State & Mode

| Legacy Term | Rebrand Term | Notes |
|-------------|--------------|-------|
| RoomStatus | **RoomStatus** | DARK/ALIVE/ALERT/FALLEN/WAR |
| SystemMode | **SystemMode** | PEACE/ALERT/WAR |
| AVState | **AVState** | NORMAL/LOCKED/SOC_REPORT |
| FlowStage | **FlowStage** | NOMINAL/STAGE_1/STAGE_2/STAGE_3/SATURATION |
| GearState | **GearState** | STANDBY/ACTIVE/UNDISPUTED |
| LoopStatus | **LoopStatus** | HEALTHY/DEGRADED/CRITICAL/FAILED |
| BuzzkillTier | **BuzzkillTier** | SURGICAL/SCORCHED/LIVE_BURN (legacy) |

### 1.7 System Components

| Legacy Term | Rebrand Term | Notes |
|-------------|--------------|-------|
| RamWiper | **RAMWiper** | Capitalization |
| SecureBuffer | **SecureBuffer** | mlock'd, auto-wipe |
| TokenEngine | **TokenEngine** | Unchanged |
| UndisputedCoin | **UndisputedCoin** | v4 upgrade |
| UndisputedCore | **UndisputedCore** | Hidden derivation |
| DecoyMasterKey | **DecoyMasterKey** | Visible bait |
| DecoyMasterKey | **MasterKey** (Bait Token) | New: `MK-` prefix |
| MasterKey | **MasterKey** | Bait token system |
| Decoy | **Bait** | Terminology shift |
| Decoy | **Bait** | Terminology shift |

---

## 2. FC_FLOW Division 4 — Rebrand Naming

### 2.1 Sector Topology (7 Sectors + 2 Stacks)

| Legacy | Rebrand | Sector ID | Stack ID |
|--------|---------|-----------|----------|
| S0 | **Sovereign Fuel** | 0 | 0x01 (PEU) |
| S1 | **Logic Lock** | 1 | 0x01 (PEU) |
| S2 | **EvoFuse** | 2 | 0x01 (PEU) |
| S3 | **Vortex** | 3 | 0x01/0x02 (shared) |
| S4 | **Interceptor** | 4 | 0x02 (FLOWSTATION) |
| S5 | **AizQuad** | 5 | 0x02 (FLOWSTATION) |
| S6 | **FlowStation** | 6 | 0x02 (FLOWSTATION) |

### 2.2 Stack IDs

| Legacy | Rebrand | Value |
|--------|---------|-------|
| PEU Stack | **PEU Stack** | 0x01 |
| FlowStation Stack | **FLOWSTATION Stack** | 0x02 |

### 2.3 Core Components

| Legacy | Rebrand | Notes |
|--------|---------|-------|
| CrossBolt | **CrossBolt** | Dual-witness (Pin A + Pin B + Bolt) |
| Pin A | **Pin A** | HMAC-SHA256 (keyed) |
| Pin B | **Pin B** | SHA-256 (unkeyed) — heterogeneous |
| Bolt | **Bolt** | Binding HMAC |
| CrossBoltError | **CrossBoltError** | PIN_A_MISALIGNED, PIN_B_MISALIGNED, BOLT_DID_NOT_FIRE, CRYPTO_ENGINE_FAILURE, STALE_LOCK, REPLAY_DETECTED |
| REFLEX | **REFLEX** | Surgical halt |
| HaltReason | **HaltReason** | CROSSBOLT_MISFIRE, BLACKSEAL_TRIGGERED, SILENCE_DETECTED, REPLAY_DETECTED, MANUAL_OVERRIDE |
| HaltEvent | **HaltEvent** | Added: halt_latency_us, keys_wiped, sector_stopped |
| REFLEX | **REFLEX** | Sub-5ms, atomic bitmask |
| EightCV | **EightCV** | 8-Core Velocity Engine |
| EightCV | **EightCV** | 0.27s tick, 6 rooms |
| CrossBoltError | **CrossBoltError** | Enum unchanged |
| BoltInput | **BoltInput** | 7 components (added stack_id) |
| CrossBolt | **CrossBolt** | 112 bytes, 8-byte aligned |
| FlexToken | **FlexToken** | Pin B only (SHA-256) |
| FlexInput | **FlexInput** | 7 components (added stack_id) |
| UndisputedCoin | **UndisputedCoin** | 7-comp, Pin A only |
| CoinInput | **CoinInput** | 7 components (added stack_id) |
| CrossBoltError | **CrossBoltError** | PIN_A_MISALIGNED, PIN_B_MISALIGNED, BOLT_DID_NOT_FIRE, CRYPTO_ENGINE_FAILURE, STALE_LOCK, REPLAY_DETECTED |

### 2.4 Cryptographic Primitives

| Legacy | Rebrand | Notes |
|--------|---------|-------|
| HMAC-SHA256 (keyed) | **HMAC-SHA256 (keyed)** | Pin A, Bolt, Undisputed |
| SHA-256 (unkeyed) | **SHA-256 (unkeyed)** | Pin B, FlexToken Pin B |
| HMAC-SHA256 (keyed) | **HMAC-SHA256 (keyed)** | Pin A, Bolt, Undisputed Coin |
| SHA-256 (unkeyed) | **SHA-256 (unkeyed)** | Pin B, FlexToken Pin B |
| libsodium | **libsodium** | crypto_auth_hmacsha256, crypto_hash_sha256 |
| crypto_auth_hmacsha256 | **crypto_auth_hmacsha256** | libsodium HMAC-SHA256 |
| crypto_hash_sha256 | **crypto_hash_sha256** | libsodium SHA-256 |
| sodium_memcmp | **sodium_memcmp** | Constant-time compare |
| sodium_memzero | **sodium_memzero** | Secure zero |

### 2.5 Structures & Types

| Legacy | Rebrand | Notes |
|--------|---------|-------|
| CrossBolt | **CrossBolt** | 112 bytes, 8-byte aligned |
| BoltInput | **BoltInput** | 7 components (added stack_id) |
| FlexToken | **FlexToken** | Pin B only (48 bytes) |
| FlexInput | **FlexInput** | 7 components |
| UndisputedCoin | **UndisputedCoin** | 48 bytes, Pin A only |
| CoinInput | **CoinInput** | 7 components |
| FlexToken | **FlexToken** | 48 bytes, Pin B only |
| CrossBolt | **CrossBolt** | 112 bytes, 8-byte aligned |
| CrossBoltError | **CrossBoltError** | Enum unchanged |
| HaltReason | **HaltReason** | Added CROSSBOLT_MISFIRE, etc. |
| HaltEvent | **HaltEvent** | Added halt_latency_us, keys_wiped, sector_stopped |
| REFLEX | **REFLEX** | Namespace REACT |
| EightCV | **EightCV** | Module name |

### 2.6 Error Codes & Enums

| Legacy | Rebrand | Notes |
|--------|---------|-------|
| CrossBoltError | **CrossBoltError** | PIN_A_MISALIGNED, PIN_B_MISALIGNED, BOLT_DID_NOT_FIRE, CRYPTO_ENGINE_FAILURE, STALE_LOCK, REPLAY_DETECTED |
| HaltReason | **HaltReason** | CROSSBOLT_MISFIRE, BLACKSEAL_TRIGGERED, SILENCE_DETECTED, REPLAY_DETECTED, MANUAL_OVERRIDE |
| BuzzkillTier | **RETIRED** | Replaced by Surgical Halt / Emergency Halt |
| BuzzResult | **RETIRED** | Replaced by validation results |
| BuzzMode | **RETIRED** | Replaced by Security/Response levels |

---

## 3. Division 2 (FlowStation Volume One) — Naming

### 3.1 Pipeline Phases (Unchanged)

| Legacy | Current | Notes |
|--------|---------|-------|
| FORGE | **FORGE** | Code preparation, room selection |
| LOCK | **LOCK** | Cryptographic sealing, immutability |
| SPLIT | **SPLIT** | Logic decomposition |
| SORT | **SORT** | Organization, validation |
| INTEGRATE | **INTEGRATE** | Final assembly |
| VERIFY | **VERIFY** | Validation, testing |

### 3.2 Rooms

| Legacy | Current | Notes |
|--------|---------|-------|
| Room 0 | **Room 0** | Sovereign Fuel (auth, entropy) |
| Room 1 | **Room 1** | Command Post |
| Room 2 | **Room 2** | File Center (≠ PEU Room 2 Justice Py) |
| Room 3 | **Room 3** | Terminal |
| Room 4 | **Room 4** | AI Partner |

### 3.3 Pipeline Tools

| Legacy | Current | Notes |
|--------|---------|-------|
| flow_lock.py | **flow_lock.py** | Phase 1: SHA-256 logic lock |
| flow_split.py | **flow_split.py** | Phase 2: AST/regex decomposition |
| flow_sort.py | **flow_sort.py** | Phase 3: 11-category classification |
| flow_integrate.py | **flow_integrate.py** | Phase 4: Merge, LogicLock, mesh wiring |
| lab_status.py | **lab_status.py** | Pipeline status dashboard |

### 3.4 TypeScript Extensions

| Legacy | Current | Notes |
|--------|---------|-------|
| TerminalBridge | **TerminalBridge** | WebSocket PTY |
| TerminalBridgeFactory | **TerminalBridgeFactory** | Factory pattern |
| SessionManager | **SessionManager** | Session lifecycle |
| CommandRegistry | **CommandRegistry** | Command registration |
| Room1Panel | **Room1Panel** | Command Post |
| Room2Panel | **Room2Panel** | File Center |
| Room3Panel | **MISSING** | Terminal panel missing |
| Room4Panel | **MISSING** | AI Partner panel missing |
| LayoutManager | **MISSING** | Layout manager missing |
| PipelineState | **MISSING** | Pipeline state missing |
| SessionManager | **SessionManager** | Session lifecycle |
| SessionPanel | **SessionPanel** | Session panel |
| DialogPanel | **DialogPanel** | Dialog panel |
| StatusBarManager | **StatusBarManager** | Status bar |
| FluidDisplay | **FluidDisplay** | Fluid display |
| FluidDialog | **FluidDialog** | Fluid dialog |
| FluidScanner | **FluidScanner** | Fluid scanner |
| BridgeConnector | **BridgeConnector** | Bridge connector |
| MeshTreeView | **MeshTreeView** | Mesh tree view |
| RoomTreeView | **RoomTreeView** | Room tree view |
| AuditTreeView | **AuditTreeView** | Audit tree view |
| MessageBus | **MessageBus** | Inter-component messaging |

### 3.7 Python Server (Missing/Unverified)

| Component | Status | Notes |
|-----------|---------|-------|
| server.py | **MISSING** | Main entry not found |
| auth.py | **VERIFIED** | PBKDF2-SHA256, 260K iter |
| memory_bank.py | **VERIFIED** | SQLite + Fernet |
| access_control.py | **VERIFIED** | Interactive approval |
| terminal_bridge.py | **REFERENCED** | WebSocket PTY bridge |
| session_manager.py | **REFERENCED** | Session management |
| pipeline_state.py | **REFERENCED** | Pipeline state |
| room1_command.py | **VERIFIED** | Room 1 logic |
| room2_files.py | **VERIFIED** | Room 2 logic |
| room3_terminal.py | **VERIFIED** | Python only, no TS panel |
| room4_ai.py | **VERIFIED** | Python only, no TS panel |
| server.py | **MISSING** | Main entry not found |

---

## 4. Division 3 (Triage Monithus) — Naming

### 4.1 Sectors

| Legacy | Current | Notes |
|--------|---------|-------|
| S0 | **MONITUS** | Core orchestration |
| S1 | **GUARDIAN** | Authority manager |
| S2 | **NEXUS** | Data nexus |
| S3 | **CROSSOVER** | Heterogeneous validator |
| S4 | **MONITOR** | Patient vitals/monitoring |
| S5 | **EXECUTOR** | Command execution |

### 4.2 Core Types

| Legacy | Current | Notes |
|--------|---------|-------|
| MSF_VectorA | **MSF_VectorA** | HMAC-SHA256 witness |
| MSF_VectorB | **MSF_VectorB** | SHA-256 witness |
| CryptoProof | **CryptoProof** | Proof structure |
| MonitusAlert | **MonitusAlert** | Alert packet |
| VitalSign | **VitalSign** | 32 bytes |
| DialysisReading | **DialysisReading** | 32 bytes |
| KeyMaterial | **KeyMaterial** | 80 bytes |

### 4.3 Proof/Execution

| Legacy | Current | Notes |
|--------|---------|-------|
| MonitusProofEngine | **MonitusProofEngine** | HMAC-SHA256 |
| CrossoverNode | **CrossoverNode** | SHA-256 based |
| ExecutorNode | **ExecutorNode** | Order-bound relay |
| MSF_VectorA | **MSF_VectorA** | HMAC-SHA256 witness |
| MSF_VectorB | **MSF_VectorB** | SHA-256 witness |
| CryptoProof | **CryptoProof** | Proof structure |
| ExecutorCommand | **ExecutorCommand** | Command structure |
| CommandType | **CommandType** | DIALYSIS_START, DIALYSIS_STOP, etc. |
| ExecutionStatus | **ExecutionStatus** | SUCCESS, REJECTED_*, HARDWARE_FAILURE |

---

## 4. Division 3 (Triage Monithus) — Naming

### 4.1 Sectors (6 Sectors)

| Sector ID | Name | Role |
|-----------|------|-------|
| MONITUS = 0 | **MONITUS** | Core orchestration |
| GUARDIAN = 1 | **GUARDIAN** | Authority manager |
| NEXUS = 2 | **NEXUS** | Data nexus |
| CROSSOVER = 3 | **CROSSOVER** | Heterogeneous validator |
| MONITOR = 4 | **MONITOR** | Patient vitals/monitoring |
| EXECUTOR = 5 | **EXECUTOR** | Command execution |

### 4.2 Core Types

| Legacy | Current | Notes |
|--------|---------|-------|
| MSF_VectorA | **MSF_VectorA** | HMAC-SHA256 witness (top loop) |
| MSF_VectorB | **MSF_VectorB** | SHA-256 witness (bottom loop) |
| CryptoProof | **CryptoProof** | 48-byte proof structure |
| MonitusAlert | **MonitusAlert** | Alert packet |
| VitalSign | **VitalSign** | 32 bytes |
| DialysisReading | **DialysisReading** | 32 bytes |
| KeyMaterial | **KeyMaterial** | 80 bytes |

### 4.3 Proof/Execution

| Legacy | Current | Notes |
|--------|---------|-------|
| MonitusProofEngine | **MonitusProofEngine** | HMAC-SHA256 (authority_id key) |
| CrossoverNode | **CrossoverNode** | SHA-256 (heterogeneous) |
| ExecutorNode | **ExecutorNode** | Order-bound relay |
| MSF_VectorA | **MSF_VectorA** | HMAC-SHA256 witness |
| MSF_VectorB | **MSF_VectorB** | SHA-256 witness |
| CryptoProof | **CryptoProof** | Proof structure |
| ExecutorCommand | **ExecutorCommand** | Command structure |
| CommandType | **CommandType** | DIALYSIS_START, etc. |
| ExecutionStatus | **ExecutionStatus** | SUCCESS, REJECTED_*, HARDWARE_FAILURE |
| XOR Verification Bug | **XOR Signature Bug** | HMAC gen vs XOR verify mismatch |

---

## 5. Division 5 (AI-FlowStation) — Naming

### 5.1 Core Components

| Component | Status | Notes |
|-----------|--------|-------|
| MF Operator Shell | ✅ VERIFIED | Real PTY/IPC |
| Execution Console | ✅ VERIFIED | FORGE→LOCK→SPLIT→SORT→INTEGRATE→VERIFY |
| Hardware Detection | ✅ VERIFIED | Real CPU/RAM/GPU detection |
| Model Registry | 🟡 SIMULATED | Architecture complete |
| Inference Engine | 🟡 SIMULATED | Architecture complete, providers STUB |
| PEU Adapter | 🔴 STUB | Operation-name matching |
| FC_FLOW Adapter | 🔴 CONFLICTING | Buffer overruns |
| Triage Adapter | 🟡 SIMULATED | |
| CrossBolt Adapter | 🔴 CONFLICTING | Buffer overruns |

### 5.2 Key Structures

| Component | Status | Notes |
|-----------|--------|-------|
| InferenceRequest | 🟡 SIMULATED | request_id, model_name, prompt, etc. |
| InferenceResponse | 🟡 SIMULATED | request_id, content, tokens, latency |
| InferenceOptions | 🟡 SIMULATED | preferred_model, fallback_model, require_green_light |
| ModelProvider | 🟡 SIMULATED | Interface complete |
| ProviderFactory | 🟡 SIMULATED | 3 providers (stubs) |
| ModelRegistry | 🟡 SIMULATED | Architecture complete |
| InferenceEngine | 🟡 SIMULATED | Auth fixed (Mission 021) |
| ComputeResourceManager | ✅ VERIFIED | Real detection |
| ExecutionConsole | ✅ VERIFIED | Pipeline phases |
| OperatorShell | ✅ VERIFIED | Real PTY |

---

## 6. Cross-Division Protocol Mapping

### 6.1 FLEX Token — Division 1 vs Division 4

| Aspect | Div 1 (PEU) | Div 4 (FC_FLOW) |
|--------|-------------|-----------------|
| **Name** | Flex Token | FlexToken (Pin B only) |
| **Primitive** | HMAC-SHA256 (keyed) | SHA-256 (unkeyed) |
| **TTL** | 30 seconds | Cycle-based |
| **Two-Factor** | Yes (source vouches + HMAC) | No (unkeyed) |
| **Structure** | Variable (source, target, timestamps, hash, factors) | Fixed 48 bytes (Pin B only) |
| **Purpose** | Room-to-room auth (subordinate) | Crossover witness (heterogeneous) |
| **Verification** | HMAC-SHA256 + TTL + 2-factor | SHA-256 + cycle match |

**Rule**: Do NOT treat as interchangeable. Different primitives, different purposes.

### 6.2 Undisputed Coin — Division 1 vs Division 4

| Aspect | Div 1 (PEU) | Div 4 (FC_FLOW) |
|--------|-------------|-----------------|
| Components | 6 (secret, DNA, cycle, room, entropy, tick_salt) | 7 (adds stack_id) |
| Binding | room_id (0-5) | sector_id (0-6) + stack_id (0x01/0x02) |
| Structure | UndisputedCore (live_hash, cycle_id, room_binding) | UndisputedCoin (pin_a, timestamp_ns, sector_id, stack_id) |
| Output | 32-byte live_hash | 32-byte pin_a |
| Derivation | 6-comp HMAC-SHA256 (keyed by sovereign_orcid) | 7-comp HMAC-SHA256 (keyed by master_secret) |
| Tick Salt | 16 bytes, 0.27s lifespan | timestamp_ns (self-destructs) |
| Binding | room_binding (0-5) | sector_id (0-6) + stack_id (0x01/0x02) |

### 6.3 FLEX Token — Division 1 vs Division 4

| Aspect | Div 1 (PEU) | Div 4 (FC_FLOW) |
|--------|-------------|-----------------|
| Primitive | HMAC-SHA256 (keyed) | SHA-256 (unkeyed) |
| TTL | 30 seconds | Cycle-based |
| Two-Factor | factor_one + factor_two | None (unkeyed) |
| Structure | Full metadata (source, target, timestamps, hash, factors) | Pin B only (48 bytes) |
| Purpose | Room-to-room auth (subordinate) | Crossover witness (heterogeneous) |

---

## 7. Critical Renames Summary (Quick Reference)

| Legacy | Current | Domain |
|---------|---------|--------|
| **Room 0-5** | **Sovereign Fuel / Logic Lock / EvoFuse / Vortex / Interceptor / AizQuad** | PEU/FC_FLOW |
| **Buzzkill** | **RETIRED** (use Surgical Halt / Emergency Halt) | All |
| **BuzzkillTier** | **RETIRED** | All |
| **BuzzResult** | **RETIRED** | All |
| **BuzzMode** | **RETIRED** | All |
| **BuzzkillTier** | **Surgical Halt / Emergency Halt** | All |
| **Room 0** | **Sovereign Fuel** | PEU/FC_FLOW |
| **Room 1** | **Logic Lock / CypheReignTrigger** | PEU/FC_FLOW |
| **Room 2** | **EvoFuse / Justice Py** | PEU/FC_FLOW |
| **Room 3** | **Vortex / Retribution Force** | PEU/FC_FLOW |
| **Room 4** | **Interceptor / AiZone Contr** | PEU/FC_FLOW |
| **Room 5** | **AizQuad / SIT Doom Squad** | PEU/FC_FLOW |
| **Buzzkill** | **RETIRED** | All |
| **BuzzkillTier** | **Surgical Halt / Emergency Halt** | All |
| **CrossBolt Pin A** | **Pin A (HMAC-SHA256)** | FC_FLOW |
| **CrossBolt Pin B** | **Pin B (SHA-256)** | FC_FLOW |
| **CrossBolt Bolt** | **Bolt (HMAC-SHA256)** | FC_FLOW |
| **FLEX (Div 1)** | **FLEX Token (HMAC-SHA256, 30s, 2-factor)** | PEU |
| **FLEX (Div 4)** | **FlexToken Pin B (SHA-256, 48 bytes)** | FC_FLOW |
| **Undisputed (Div 1)** | **Undisputed Coin v4 (6-comp HMAC)** | PEU |
| **Undisputed (Div 4)** | **Undisputed Coin (7-comp, Pin A only)** | FC_FLOW |
| **FLEX (Div 1)** | **FLEX Token (HMAC-SHA256, 30s, 2-factor)** | PEU |
| **FLEX (Div 4)** | **FlexToken Pin B (SHA-256, 48 bytes)** | FC_FLOW |
| **CrossBolt** | **Pin A (HMAC) + Pin B (SHA-256) + Bolt (HMAC)** | FC_FLOW |
| **REFLEX** | **Surgical Halt (<5ms)** | FC_FLOW |
| **8CV** | **8-Core Velocity** | PEU/FC_FLOW |
| **LogicLock AI** | **LogicLock AI** | AI-FlowStation |
| **Memory Depot** | **Memory Depot** | Proposed (unverified) |
| **LogicLock** | **LogicLock** | Provenance (unverified) |
| **Memory Bank** | **AI Memory Bank** | Div 2 |
| **Memory Depot** | **Memory Depot** | Proposed (unverified) |

---

## 8. Buzzkill Retirement — Termination Notice

| Legacy Term | Replacement | Notes |
|-------------|-------------|-------|
| Buzzkill | **Surgical Halt** / **Emergency Halt** | Mission 021 Authority #13 |
| BuzzkillTier | **Surgical Halt** / **Emergency Halt** | Levels of response |
| BuzzResult | **Validation Result** / **Halt Result** | Outcome enumeration |
| BuzzMode | **Response Level** / **Containment Level** | Response classification |
| Buzzkill (feature) | **Surgical Halt Capability** | Feature name |

**Mission 021 Authority #13**: "Buzzkill is retired. Do not resurrect the old feature name. Preserve only any still-required recovery behavior under the current architecture."

---

## 9. Buzzkill → Surgical Halt Migration

| Legacy BuzzkillTier | New Terminology | Description |
|---------------------|-----------------|-------------|
| SURGICAL (0) | **Surgical Halt** | Targeted key rotation |
| SCORCHED (1) | **Scorched Halt** | Aggressive wipe + restart |
| LIVE_BURN (2) | **Live Burn Halt** | Total key destruction + shutdown |

| Legacy BuzzResult | New Terminology | Description |
|-------------------|-----------------|-------------|
| OK | **OK** / **SUCCESS** | Operation succeeded |
| DENIED | **DENIED** | Authorization denied |
| ESCALATED | **ESCALATED** | Escalated to higher authority |
| FAILED | **FAILED** | Operation failed |
| SELF_DEFENSE | **SELF_DEFENSE** | Autonomous protective action |
| NO_WARRANT | **NO_WARRANT** | Missing warrant |
| TARGET_ALREADY_DOWN | **TARGET_ALREADY_DOWN** | Target already neutralized |
| ENGINE_NOT_INITIALIZED | **ENGINE_NOT_INITIALIZED** | Engine not ready |
| INVALID | **INVALID** | Invalid input |

---

## 10. Quick Reference Card

```
PEU (Div 1)                    FC_FLOW (Div 4)              Monithus (Div 3)
├─ Undisputed v4 (6-comp)      ├─ Undisputed (7-comp)       ├─ S0: Proof (HMAC)
│  6-comp HMAC                  │  7-comp (sector+stack)     │  HMAC-SHA256
│  Room binding (0-5)           │  Sector+Stack binding      ├─ S3: Crossover (SHA-256)
│  Tick salt (0.27s)            │  Sector+Stack binding      │  SHA-256
│  Decoy MasterKey              ├─ CrossBolt                 ├─ S5: Executor
├─ FLEX Token                   │  Pin A: HMAC-SHA256        │  Order-bound
│  HMAC-SHA256 (keyed)          │  Pin A: HMAC-SHA256        │  XOR bug (fix req)
│  30s TTL                      │  Pin B: SHA-256            │  HW callbacks
│  2-factor (source+HMAC)       │  Bolt: HMAC                │  Surgical halt
│  Room-to-room                 ├─ REFLEX (<5ms)             │  HW callbacks
├─ Green Light (Room 2)         ├─ 8CV (simplified)          │
│  Room 2 only                  │  0.27s tick                │
│  Ed25519 sig                  │  6 rooms                   │
│  Warrant-linked               │  Figure-8 flow             │
├─ Warrant (Room 2)             │  Stabilizer tax            │
│  Room 2 only                  │  Background refill         │
│  Evidence hash                │  Predator validation       │
│  Room 0 copy                  │  (simplified)              │
├─ Room 0 oversight             │                            │
│  Copy of all Warrants/GLs     │                            │
├─ Room 0 = Auth/SOC/APEX       │                            │
│  Not Judge                    │                            │
├─ Startup Emergency            │                            │
│  Room 0 leads                 │                            │
│  No Green Light authority     │                            │
```

---

## 11. Verification Status Legend

| Symbol | Meaning |
|--------|---------|
| ✅ VERIFIED | Directly supported by inspected source or reproducible tests |
| 🟡 PARTIALLY VERIFIED | Some implementation exists, but completeness unproven |
| 🟡 SIMULATED | Placeholder, mock, or synthetic behavior |
| 🔴 STUB | Interface exists, no real implementation |
| 🔴 CONFLICTING | Sources/reports disagree or implementation has defects |
| ❌ MISSING | Expected capability not located |
| 🔴 RETIRED | Feature retired, do not use |

---

## 12. Quick Reference: Do Not Merge

| Don't Merge | Reason |
|-------------|--------|
| Div 1 FLEX (HMAC) + Div 4 FLEX Pin B (SHA-256) | Different primitives, different purposes |
| Div 1 Undisputed (6-comp) + Div 4 Undisputed (7-comp) | Different components, different bindings |
| Div 1 FLEX (30s TTL) + Div 4 FLEX Pin B (cycle-based) | Different TTL models, different primitives |
| PEU Room 2 (Justice Py) + Div 2 Room 2 (File Center) | Different authorities, different layers |
| Div 1 Room 0 (Auth) + Div 4 S0 (Sovereign Fuel) | Different architectures, different roles |
| Div 3 S3 (Crossover) + Div 4 S3 (Vortex) | Different sector meanings, different topologies |
| Div 1 6-room + Div 4 7-sector | Different topologies, different purposes |

---

**Crosswalk Version**: 1.0 (Mission 024)  
**Status**: COMPLETE — All divisions crosswalked  
**Next**: Component Lineage Inventory (WP5)