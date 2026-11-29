# Mission 024 — Security Authority and Trust Boundary Specification
## WP7: Security Authority and Trust Boundary Specification

**Date**: 2026-11-24  
**Mission**: 024 — Sovereign Ecosystem Rebrand Reconciliation & Fusion  
**Authority**: Creator / Operator (Final Authority)  

---

## 1. Root Trust Anchor: Sovereign PEU

### 1.1 Undisputed Coin — Single Root Authority

**Location**: Division 1 (Sovereign PEU) — `origin/feature/rebrand` branch  
**Implementation**: `src/burners/undisputed_coin.cpp/hpp` (v4)

**Cryptographic Properties**:
- **Primitive**: HMAC-SHA256 (keyed via OpenSSL 3.x EVP_MAC)
- **Components**: 6 (master_secret, termux_dna, cycle_id, room_id, entropy, tick_salt)
- **Derivation**: 6-component HMAC-SHA256 keyed by `sovereign_orcid`
- **Binding**: `room_id` (0-5) — room-bound
- **Lifetime**: 0.27s tick_salt → self-destructs
- **Rotation**: 3-hour decoy rotation (`COIN_ROTATION_SECONDS = 10800`)
- **Decoy Layer**: `DecoyMasterKey` (visible bait, 3-hour rotation)

**Authority Rules**:
- **Single Root Authority**: Undisputed is the SOLE root authority
- **No Peer Authority**: FLEX is subordinate, never peer
- **Room 0 Entry Only**: External → Room 0 ONLY
- **Decoy Layer**: Visible bait (DecoyMasterKey), using it = Room 5 honeypot check-in

### 1.2 FLEX Token — Subordinate Verification

**Location**: Division 1 — `src/burners/token.cpp/hpp` (rebrand branch)

**Cryptographic Properties**:
- **Primitive**: HMAC-SHA256 (keyed by master_secret)
- **TTL**: 30 seconds (`FLEX_TTL_SECONDS = 30`)
- **Two-Factor Validation**:
  - `factor_one`: Source room vouched (set at mint by room)
  - `factor_two`: HMAC hash verified (set by `verify_flex()`)
- **Binding**: Source room → Target room (room-to-room hops)
- **Lifetime**: 30 seconds absolute
- **Verification**: Constant-time compare (XOR diff)

**Authority Rules**:
- **Subordinate Only**: Never root authority
- **Room-to-Room Only**: Internal mesh hops only
- **Two-Factor Mandatory**: BOTH factors required for validity
- **No Autonomous Authority**: Cannot issue grants or warrants

### 1.3 Green Light — Sole Issuer: Room 2 / Justice Py

**Location**: Division 1 — `src/integration/green_light_trigger.cpp`

**Cryptographic Properties**:
- **Issuer**: Room 2 / Justice Py ONLY (`issued_by == 2`)
- **Signature**: Ed25519 (Room 2 private key)
- **Warrant Linkage**: `warrant_id` links to originating warrant
- **Scope**: `action` field (specific operation/target)
- **Expiry**: `expires_at_ms` (configurable)
- **Replay Protection**: Nonce/sequence in grant
- **Revocation**: Explicit revocation API

**Authority Rules**:
- **Sole Issuer**: ONLY Room 2 / Justice Py can issue
- **Warrant-Linked**: Every Green Light references a Warrant
- **Scope-Bounded**: Grant for specific action/target only
- **Time-Bounded**: Expiry enforced
- **Revocable**: Revocation API exists
- **Negative Tests**: Forged/expired/wrong-scope/wrong-issuer → DENY

### 1.4 Warrant System

**Location**: Division 1 — `src/core/mesh_types.h` (Warrant struct)

**Properties**:
- **Issuer**: Room 2 ONLY (`issued_by == 2`)
- **Evidence**: `evidence_hash` (SHA-256 of evidence packet)
- **Signature**: Room 2 judge signature
- **Oversight**: Room 0 ALWAYS receives copy (`copy_to = 0`)
- **Expiry**: 24-hour default, configurable
- **Execution Tracking**: `executed` flag (Buzzkill action tracking)

**Authority Rules**:
- **Issuer**: Room 2 ONLY (`issued_by == 2`)
- **Oversight**: Room 0 receives copy (`copy_to = 0`)
- **Evidence Required**: `evidence_hash` (SHA-256 of evidence packet)
- **Execution Tracking**: `executed` flag tracks Buzzkill action

### 1.5 Room Authority Matrix

| Room | Rebrand Name | Authority | Green Light | Warrant | Notes |
|------|--------------|-----------|-------------|---------|-------|
| **Room 0** | Sovereign Fuel | Auth gateway, entropy, SOC, APEX Predator | **NO** | Receives copy | **NOT Judge** |
| **Room 1** | CypheReignTrigger / 16_LawGic | 3FA auth trigger / cert authority | NO | NO | 3FA cert authority |
| **Room 2** | EvoFuse / Justice Py | **Sole Green Light issuer** | **YES** | **YES** (sole issuer) | Justice Py |
| **Room 3** | Vortex / Retribution Force | Police / first response | NO | NO | Last Stand responder |
| **Room 4** | Interceptor / AiZone Contr | Threat intelligence/location | NO | NO | Threat intelligence |
| **Room 5** | AizQuad / SIT Doom Squad | Special forces / recovery | NO | NO | Monithus Recovery |

**Critical Rules**:
1. **Room 2 = Sole Green Light Issuer** — No other room issues Green Lights
2. **Room 0 ≠ Judge** — Startup emergency only, NO Green Light authority
3. **Room 0 Oversight** — Receives copy of ALL Warrants and Green Lights
3. **AI Cannot Self-Authorize** — No autonomous Green Light generation

---

## 2. FC_FLOW MESH — Governance Backbone

### 2.1 CrossBolt — Mesh Integrity

**Location**: Division 4 — `core_engine/src/crypto/crossbolt.cpp`

**Cryptographic Properties**:
- **Pin A**: HMAC-SHA256 (keyed) — 146-byte input
- **Pin B**: SHA-256 (unkeyed) — 50-byte input  
- **Bolt**: HMAC-SHA256 (keyed) — 74-byte input
- **Library**: libsodium (`crypto_auth_hmacsha256`, `crypto_hash_sha256`)
- **Freshness**: 500ms default window
- **Verification**: `sodium_memcmp` (constant-time)

**Buffer Sizes (CRITICAL)**:
| Buffer | Required | Div 5 Adapter (Bug) | Fix |
|-------|-----------|---------------------|-----|
| `pin_a_input` | 146 bytes | 145 (bug) | 146 |
| `pin_b_input` | 50 bytes | 50 (OK) | - |
| `bolt_input` | 74 bytes | 73 (bug) | 74 |

**Trust Boundary**: Mesh integrity verification — does NOT replace PEU Green Light.

### 2.2 REFLEX — Surgical Halt

**Location**: Division 4 — `core_engine/src/enforcement/reflex.cpp`

**Properties**:
- **Latency**: Sub-5ms guaranteed
- **Mechanism**: Atomic bitmask (7 sectors) + key wipe (`sodium_memzero`)
- **Trigger**: CrossBolt misfire, BlackSeal, silence, replay, manual
- **Recovery**: Manual reset ONLY (no auto-recovery)
- **Emergency Broadcast**: All sectors halt

**Trust Boundary**: Mesh containment — does NOT replace PEU authority.

### 2.2 8CV Resource Engine

**Location**: Division 4 (simplified) / Division 1 (full)

**PEU 8CV (Full)**:
- 0.27s tick, 6 rooms, figure-8 flow
- Energy Bank (6×300 = 1800 units)
- Stabilizer tax (50/room/tick) → Energy Bank → AI fuel
- Figure-8 token flow (Top↔Bottom, S3 shared)
- Background refill (Cookie Monster + TuRF)
- Predator validation every tick

**FC_FLOW 8CV (Simplified)**:
- 0.27s tick, 6 rooms, figure-8 flow
- Simplified: No Stabilizer, EnergyBank, FCFlowCore deps
- No figure-8 flow, no stabilizer tax, no background refill
- No predator validation

---

## 3. Triage Monithus — Proof/Execution Layer

### 3.1 Architecture (6 Sectors)

| Sector | Name | Role |
|--------|------|------|
| S0 (MONITUS) | Proof Orchestration | HMAC-SHA256 witness generation |
| S1 (GUARDIAN) | Authority Manager | |
| S2 (NEXUS) | Data Nexus | |
| S3 (CROSSOVER) | Heterogeneous Validator | SHA-256 witness |
| S4 (MONITOR) | Patient Vitals/Monitoring | |
| S5 (EXECUTOR) | Order-Bound Execution | Hardware callbacks |

### 3.2 Witness Architecture (Heterogeneous)

| Witness | Primitive | Keyed | Purpose |
|---------|-----------|-------|---------|
| **Vector A (S0)** | HMAC-SHA256 | YES (authority_id) | Top loop proof |
| **Vector B (S3)** | SHA-256 | NO | Bottom loop witness |

**Heterogeneous Security**: Compromising `master_secret` cannot forge Vector B (different primitive).

### 3.3 Proof Signature — XOR BUG (CRITICAL)

**Location**: `src/sectors/s5_executor/executor_node.cpp:71-91`

**Current (BUGGY)**:
```cpp
// Executor verifies via XOR (BROKEN)
expected_signature[i] = witness_a.undisputed_coin[i] ^ witness_b.challenge_hash[i];
```

**Required Fix** (in Division 3 source):
```cpp
// Proof Engine generates:
proof_signature = HMAC(master_secret, 
    "MONITHUS_PROOF_V1" || VectorA || VectorB || cycle || command_hash)

// Executor verifies same construction
expected = HMAC(master_secret, "MONITHUS_PROOF_V1" || A || B || cycle || command_hash)
```

**Required Fixes**:
1. Command-payload binding in proof signature
4. Domain separation ("MONITHUS_PROOF_V1")
5. Canonical serialization + endianness
6. Nonce/sequence replay protection
7. Hardware callback failure behavior
8. Persistent halt + authorized recovery

### 3.4 Architecture Boundaries

| Monithus | Does NOT Replace |
|----------|------------------|
| Proof/Execution | PEU Green Light authority |
| Containment | FC_FLOW CrossBolt/REFLEX |
| Recovery | Scramble Boot / War Mode |
| 900K Benchmark | Historical evidence only |

---

## 4. Division 5 (AI-FlowStation) Trust Boundaries

### 4.1 Current State (Mission 022/023 Baseline)

| Adapter | Status | Trust Level |
|---------|--------|-------------|
| **PEU Adapter** | STUB | Operation-name matching only — NO crypto |
| **FC_FLOW Adapter** | CONFLICTING | Buffer overruns, NIH reimplementation |
| **Triage Adapter** | SIMULATED | No real crypto |
| **Model Providers** | SIMULATED | All providers stubbed |
| **Inference Engine** | ARCHITECTURE ONLY | No real inference |

### 4.2 Mission 021 Fixes (Structural Only)

| Fix | Status | Limitation |
|-----|--------|------------|
| InferenceEngine `check_authorization()` | ✅ Fail-closed | PEU still STUB |
| ExecutionConsole LOCK/INTEGRATE | ✅ Requires Green Light | PEU still STUB |
| ShellManager `create_session()` | ✅ Requires PEU auth | PEU still STUB |
| ShellManager IPC | ✅ Requires PEU auth | PEU still STUB |
| Negative Tests | ✅ 3 tests pass | PEU still STUB |

**Critical Gap**: Structural fail-closed ≠ Cryptographic authority.

---

## 5. Trust Boundary Matrix

| Boundary | Enforcement | Verification | Violation = |
|----------|-------------|--------------|-------------|
| **PEU Root Authority** | Undisputed Coin (6-comp HMAC) | Room 2 only Green Light issuer | DENY |
| **FLEX Subordination** | 30s TTL + 2-factor (source + HMAC) | Room-to-room only | DENY |
| **Green Light Authority** | Room 2 Ed25519 + Warrant link | Scope, expiry, nonce, revocation | DENY |
| **Warrant Validation** | Room 2 sig + evidence hash + Room 0 cc | Expiry, signature, evidence | DENY |
| **CrossBolt Integrity** | Pin A (HMAC) + Pin B (SHA-256) + Bolt | 500ms freshness, constant-time | DENY |
| **REFLEX Halt** | Atomic bitmask + key wipe (<5ms) | Manual reset only | CONTAIN |
| **Monithus Proof** | HMAC (S0) + SHA-256 (S3) + HMAC fix | Command binding, replay protection | DENY |
| **AI/Operator Boundary** | AI proposes, operator decides | Negative tests (no self-auth) | DENY |
| **Physical Safety** | PLC/hardware interlocks independent | Independent validation | CONTAIN |

---

## 6. Authority Flow Diagram

```
┌─────────────────────────────────────────────────────────────────────┐
│                    AUTHORITY FLOW                                    │
├─────────────────────────────────────────────────────────────────────┤
│                                                                     │
│  OPERATOR (Final Authority)                                         │
│       │                                                             │
│       ▼                                                             │
│  SOVEREIGN PEU (Root Trust Anchor)                                  │
│  ┌─────────────────────────────────────────────────────────────┐   │
│  │ UNDISPUTED COIN (Root Authority)                              │   │
│  │   ├── 6-comp HMAC-SHA256 (master_secret + DNA + cycle +      │   │
│  │   │     room + entropy + tick_salt)                          │   │
│  │   ├── Decoy Layer (DecoyMasterKey, 3hr rotation)             │   │
│  │   ├── Tick Salt (0.27s, self-destruct)                       │   │
│  │   └── Dissolve/Deny → SIT routing (Room 5)                   │   │
│  ├──────────────────────────────────────────────────────────────┤   │
│  │ FLEX TOKEN (Subordinate)                                      │   │
│  │   ├── HMAC-SHA256 (keyed), 30s TTL                           │   │
│  │   ├── Two-Factor: factor_one (source) + factor_two (HMAC)    │   │
│  │   └── Room-to-room hops ONLY                                 │   │
│  ├──────────────────────────────────────────────────────────────┤   │
│  │ GREEN LIGHT (Room 2 / Justice Py)                            │   │
│  │   ├── Sole Issuer: Room 2 / Justice Py                       │   │
│  │   ├── Ed25519 Signature + Warrant Linkage                    │   │
│  │   ├── Scope-Bounded (action + target)                        │   │
│  │   ├── Expiry + Nonce/Sequence Replay Protection              │   │
│  │   └── Revocation API                                         │   │
│  ├──────────────────────────────────────────────────────────────┤   │
│  │ WARRANT (Room 2 Only)                                        │   │
│  │   ├── Issuer: Room 2 ONLY                                    │   │
│  │   ├── Evidence Hash (SHA-256)                                │   │
│  │   ├── Room 0 Copy (Oversight)                                │   │
│  │   └── Judge Signature (Ed25519)                              │   │
│  └──────────────────────────────────────────────────────────────┘   │
│         │                    │                    │                │
│         ▼                    ▼                    ▼                │
│  ┌─────────────────┐ ┌─────────────────┐ ┌─────────────────┐    │
│  │  AI-FlowStation │ │  MexiFLOW       │ │  FC_FLOW MESH   │    │
│  │  (Platform)     │ │  (Application)  │ │  (Governance)   │    │
│  │                 │ │                 │ │                 │    │
│  │ PEU Adapter     │ │ PEU Adapter     │ │ CrossBolt       │    │
│  │ (STUB → Stage 2)│ │ (STUB → Stage 2)│ │ (Div 4 ref)     │    │
│  │ FC_FLOW Adapter │ │ FC_FLOW Adapter │ │ REFLEX          │    │
│  │ (BUGGY → Stage 3)│ │ (STUB → Stage 2)│ │ 8CV (optional)  │    │
│  │ Triage Adapter  │ │ Triage Adapter  │ │                 │    │
│  │ (SIM → Stage 3b)│ │ (SIM → Stage 2) │ │                 │    │
│  └─────────────────┘ └─────────────────┘ └─────────────────┘    │
│                                                                     │
└─────────────────────────────────────────────────────────────────────┘
```

---

## 4. Critical Security Invariants

| Invariant | Enforcement Point | Violation Response |
|-----------|-------------------|---------------------|
| **Undisputed = Single Root** | PEU `undisputed_coin.cpp` | DENY any peer authority claim |
| **FLEX Subordinate** | PEU `token.cpp` | DENY autonomous authority |
| **Room 2 Sole Green Light** | PEU `green_light_trigger.cpp` | DENY other issuers |
| **Room 0 ≠ Judge** | PEU architecture | DENY Green Light issuance |
| **AI ≠ Self-Authorize** | Division 5 adapters | DENY self-granted Green Light |
| **CrossBolt Integrity** | FC_FLOW `crossbolt.cpp` | DENY on verify fail |
| **REFLEX Halt** | FC_FLOW `reflex.cpp` | CONTAIN (halt + manual override) |
| **Monithus Proof** | Division 3 `executor_node.cpp` | DENY (after XOR fix) |
| **AI/Operator** | Division 5 adapters | DENY self-granted execution |
| **Physical Safety** | PLC/hardware independent | CONTAIN (hardware interlocks) |

---

## 5. Authorization Flow

```
PROTECTED OPERATION REQUEST
         │
         ▼
┌─────────────────────────────────────────┐
│  AI-FlowStation InferenceEngine         │
│  check_authorization()                  │
│  (Fail-closed if PEU missing)           │
└─────────────────────────────────────────┘
         │
         ▼
┌─────────────────────────────────────────┐
│  PEU Adapter                            │
│  request_green_light(operation, scope)  │
│  → Returns GRANT/DENY                   │
└─────────────────────────────────────────┘
         │
         ▼
┌─────────────────────────────────────────┐
│  Sovereign PEU (Room 2 / Justice Py)    │
│  1. Validate Warrant (if provided)      │
│  2. Verify Evidence Hash                │
│  3. Check Scope + Expiry                │
│  4. Check Nonce/Sequence (Replay)       │
│  5. Sign Grant (Ed25519)                │
│  6. Return Signed Grant                 │
└─────────────────────────────────────────┘
         │
         ▼
┌─────────────────────────────────────────┐
│  Division 5 Verifies Grant              │
│  - Signature (Ed25519, Room 2 pubkey)   │
│  - Warrant Linkage                      │
│  - Scope Match                          │
│  - Expiry Check                         │
│  - Nonce/Sequence Check                 │
│  - Revocation Check                     │
└─────────────────────────────────────────┘
         │
         ▼
    EXECUTE / DENY
```

---

## 5. Physical Execution Safety

| Layer | Protection | Independence |
|-------|------------|--------------|
| **AI/Software** | Green Light required | Denied without grant |
| **Firmware/Controller** | Hardware interlocks | Independent of LLM |
| **Physical** | Mechanical/electrical interlocks | No software override |
| **Emergency** | Scramble Boot / War Mode | Hardware-triggered |

---

## 6. Key Custody & Rotation

| Key | Custodian | Storage | Rotation | Recovery |
|-----|-----------|---------|----------|----------|
| **Undisputed Master Secret** | PEU Room 0 | mlock'd SecureBuffer | 3-hour decoy rotation | SIT routing on deny |
| **Room 2 Ed25519** | PEU Room 2 | mlock'd, hardware-backed | Policy-defined | Room 0 backup |
| **FLEX Master Secret** | PEU Room 0 | mlock'd SecureBuffer | Policy-defined | SIT routing |
| **CrossBolt Master Secret** | FC_FLOW | mlock'd | Policy-defined | Mesh rotation |
| **Monithus Master Secret** | Division 3 | mlock'd | Policy-defined | Recovery protocol |

---

## 7. Negative Test Requirements (Mandatory)

| Test | Scenario | Expected Result |
|------|----------|-----------------|
| **Forged Grant** | Invalid Ed25519 signature | DENY |
| **Expired Grant** | `expires_at_ms` < now | DENY |
| **Replayed Grant** | Same nonce/sequence reused | DENY |
| **Wrong Issuer** | `issued_by != 2` | DENY |
| **Scope Mismatch** | Grant for "A", request for "B" | DENY |
| **Missing Warrant** | Grant without warrant linkage | DENY |
| **Revoked Grant** | Revocation API called | DENY |
| **Self-Authorization** | AI attempts own Green Light | DENY |
| **Missing PEU Adapter** | PEU Adapter unavailable | DENY (fail-closed) |
| **Expired Warrant** | Warrant `expires_at_ms` < now | DENY |
| **Wrong Warrant** | Grant references invalid warrant | DENY |
| **Evidence Tampering** | `evidence_hash` mismatch | DENY |

---

## 8. Compliance Checklist

| Requirement | Status | Verification |
|-------------|--------|--------------|
| **Single Root Authority** | ✅ Undisputed Coin v4 | Source inspection |
| **FLEX Subordinate** | ✅ 30s TTL + 2-factor | Source inspection |
| **Room 2 Sole Green Light** | ✅ `issued_by == 2` enforced | Source inspection |
| **Room 0 ≠ Judge** | ✅ Architecture | Architecture review |
| **AI ≠ Self-Authorize** | ✅ Negative tests (3) | Test execution |
| **Fail-Closed** | ✅ Structural (Mission 021) | Test execution |
| **Cryptographic Grants** | ❌ STUB (Stage 2) | Pending Stage 2 |
| **Warrant Validation** | ❌ STUB (Stage 2) | Pending Stage 2 |
| **CrossBolt Production** | 🔴 BUGGY (Stage 3) | Pending Stage 3 |
| **REFLEX Production** | 🔴 STUB (Stage 3) | Pending Stage 3 |
| **Monithus XOR Fix** | 🔴 CONFLICTING (Stage 3b) | Pending Div 3 fix |
| **Resource-Aware Inference** | 🟡 PLANNED (Stage 4) | Pending Stage 4 |
| **Negative Tests** | ✅ 3 added (Mission 021) | Test execution |
| **Physical Safety Independence** | ✅ Architecture | Architecture review |

---

**Document Version**: 1.0 (Mission 024)  
**Classification**: SECURITY AUTHORITY SPECIFICATION  
**Authority**: Creator / Operator (Final)  
**Implementation**: NOT AUTHORIZED — Requires Stage 1+ explicit approval