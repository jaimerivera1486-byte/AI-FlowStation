# CRYPTOGRAPHY_AND_AUTHORITY_AUDIT.md
## PEU-P4-000 — Cryptography and Authority Audit

**Mission:** PEU-P4-000 — Reconstruction Preservation & Authority Charter  
**Date:** 2026-12-05  
**Authority:** Founder — Juan Jaime Rivera Zamorano  

---

## 1. CRYPTOGRAPHIC PRIMITIVES AUDIT

### 1.1 Token System Cryptography

| Component | Algorithm | Implementation | Status | Location |
|-----------|-----------|----------------|--------|----------|
| **FlexToken** | HMAC-SHA256 | `TokenEngine::mint_flex()` / `verify_flex()` | ✅ Correct | `src/burners/token.cpp` |
| | Message Format | `[source(1)][target(1)][timestamp(8)]` = 10 bytes | ✅ | `token.cpp:60-82` |
| | TTL | 30 seconds (`FLEX_TTL_SECONDS`) | ✅ | `token.hpp` |
| | Two-Factor Design | `factor_one` (mint) + `factor_two` (verify) | ✅ Design | `token.hpp:74-93` |
| **UndisputedCoin** | 6-Component HMAC-SHA256 | `TokenEngine::mint_undisputed()` | ✅ Correct | `token.cpp:184-220` |
| | Components | Master Secret + HW DNA + Flow Cycle + Sector + Entropy + Tick Salt | ✅ | `token.cpp:193-214` |
| | Separator | `0xFF, 0xFE` between components | ✅ | `token.cpp:203` |
| **UndisputedCoin (Python)** | HMAC-SHA256 | `judge_server.py:_compute_sig()` | ✅ Algorithm | `judge_server.py:_compute_sig()` |
| **ProofEngine** | HMAC-SHA256 (6-component) | `MonitusProofEngine::generate_proof_signature()` | ✅ Correct | `monitus_proof_engine.cpp:122-160` |
| **ExecutorNode** | **XOR** | `executor_node.cpp:71-91` | ❌ **MISMATCH** | `executor_node.cpp:71-91` |
| **FCFlowCore.mint_token()** | **REGRESSION**: `simple_hash()` deterministic | `factor_two=true` at mint | ❌ **BROKEN** | `fc_flow_core.cpp:97-120` |

### 1.2 Transport Cryptography

| Component | Algorithm | Implementation | Status | Location |
|-----------|-----------|----------------|--------|----------|
| **UnixRelay (main)** | None | Raw AF_UNIX sockets | ❌ NAKED | `src/relay/unix_relay.cpp` |
| **MeshSocket (mesh/socket-layer)** | ChaCha20-Poly1305 AEAD | `mesh_socket.hpp` | ✅ In branch | `mesh/socket-layer:include/mesh_socket.hpp` |
| **Mesh HKDF** | HKDF-SHA256 | `mesh_kek.hpp` | ✅ In branch | `mesh/socket-layer:include/mesh_kek.hpp` |
| **Mesh AEAD** | ChaCha20-Poly1305 | `mesh_socket.hpp` | ✅ In branch | `mesh/socket-layer:include/mesh_socket.hpp` |
| **Mesh NonceStore** | 30s window / 8192 entries | `mesh_socket.hpp` | ✅ In branch | `mesh/socket-layer:include/mesh_socket.hpp` |
| **Mesh Transfer Tokens** | HMAC-SHA256 + serialize | `mesh_transfer_token.hpp` | ✅ In branch | `mesh/socket-layer:include/mesh_transfer_token.hpp` |
| **Mesh Priority Dispatch** | 4-tier priority | `mesh_socket.hpp` | ✅ In branch | `mesh/socket-layer:include/mesh_socket.hpp` |

### 1.3 Authorization Cryptography

| Component | Algorithm | Implementation | Status | Location |
|-----------|-----------|----------------|--------|----------|
| **Warrant Signatures** | HMAC-SHA256 | `judge_signature` field in struct | ⚠️ **NOT VERIFIED** | `green_light_trigger.cpp` |
| **Green Light Signatures** | HMAC-SHA256 | `judge_signature` field in struct | ⚠️ **NOT VERIFIED** | `green_light_trigger.cpp` |
| **Warrant/GL Validation** | Structural only | `GreenLightTrigger::validate_green_light()` | ❌ **NO SIGNATURE VERIFY** | `green_light_trigger.cpp:236-249` |
| **Justice Log** | `std::hash` | `justice_log()` in LawGic | ❌ **NOT HMAC** | `room2_lawgic/room_core.cpp` |
| **Python Judge HMAC** | HMAC-SHA256 | `hmac.new(SECRET_KEY, msg, hashlib.sha256)` | ✅ Algorithm | `judge_server.py:_compute_sig()` |
| **Python Judge TEST_MODE** | Bypass | `TEST_MODE` bypasses all HMAC | ❌ **BYPASS** | `judge_server.py:26,150-153` |
| **Python Judge SECRET_KEY** | Hardcoded | `b"SOVEREIGN_JUDGE_MASTER_KEY_CHANGE_IN_PRODUCTION"` | ❌ **HARDCODED** | `judge_server.py:23` |
| **Python Judge Socket** | None | `os.chmod(socket_path, 0o666)` | ❌ **0666** | `judge_server.py:47` |
| **Python ERM Socket** | None | `os.chmod(socket_path, 0o666)` | ❌ **0666** | `erm_server.py:51` |
| **Python ERM Mock Fallback** | Returns PASS | `erm_bridge.cpp:140-157` | ❌ **FAIL-OPEN** | `erm_bridge.cpp:140-157` |

### 1.4 Triage Monitus Cryptography

| Component | Algorithm | Implementation | Status | Location |
|-----------|-----------|----------------|--------|----------|
| **ProofEngine** | HMAC-SHA256 (6-component) | `generate_vector_a()`, `generate_vector_b()`, `generate_proof_signature()` | ✅ Correct | `monitus_proof_engine.cpp` |
| **ExecutorNode** | **XOR** | `verify_proof_signature()` uses XOR | ❌ **MISMATCH** | `executor_node.cpp:71-91` |
| **ProofEngine** | HMAC-SHA256 | `generate_proof_signature()` uses HMAC | ✅ Correct | `monitus_proof_engine.cpp:122-160` |
| **ExecutorNode** | XOR | `verify_proof_signature()` uses XOR | ❌ **MISMATCH** | `executor_node.cpp:71-91` |

### 1.5 FCFlowCore Regression

| Aspect | TokenEngine::mint_flex() | FCFlowCore::mint_token() |
|--------|-------------------------|-------------------------|
| **Algorithm** | HMAC-SHA256 | `simple_hash()` deterministic |
| **factor_one** | Set at mint (source vouched) | Not used |
| **factor_two** | Set to `false` at mint, `true` on verify | **Hardcoded `true` at mint** |
| **Hash** | HMAC-SHA256(master_secret, message) | `simple_hash()` deterministic `(room_id * 17 + ts + i) & 0xFF` |
| **Security** | ✅ Correct | ❌ **REGRESSION — Bypasses 2-factor** |

---

## 2. AUTHORITY MODEL AUDIT

### 2.1 Canonical Authority Hierarchy

```
OPERATOR (Human) ── Ultimate Authority
     │
     ▼
S0 — SOVEREIGN FUEL (Apex)
     │
     ▼
S1 — LOGIC LOCK (3FA Auth Gate)
     │
     ▼
S2 — LAWGIC (Sole Green Light Authority) ◄─── CANONICAL
     │
     ├──► WARRANT + GREEN LIGHT
     │       │
     │       ├──► GREEN LIGHT TRIGGER ──fires──► BUZZKILL (Enforcement)
     │       │
     │       ├──► ERM (per sector) ──stores──► Warrant + GL
     │       │
     │       └──► S0 (Apex) ──receives copies──► Mesh coordination
     │
     ▼
S3 — VORTEX (First Responder)
     │
     ├──► S4 — INTERCEPTOR (Threat Radar)
     │       • Threat classification, zone intelligence
     │       • Escalation to S5
     │
     └──► S5 — AIZQUAD (Special Intel & Tactics)
             • Phantom terminal honeypot
             • Coin Forge (token rotation)
             • Pinch Defense (rate limiting)
             • S3 BLACKSEAL tag (hard response)
             • S2 Intel feed
             • Flex Beacon to S0
```

### 2.2 Authority Rules (Immutable)

| Rule | Description | Enforcement |
|------|-------------|-------------|
| **R1** | Operator retains ultimate authority | Constitutional |
| **R2** | S2 LawGic = Sole Green Light Authority | Architectural (code-enforced) |
| **R3** | UNDISPUTED = Root auth; FLEX = Subordinate | Cryptographic (HMAC hierarchy) |
| **R4** | Coordination components ≠ Authorization authority | Architectural (no code path) |
| **R5** | Transport/SOC/Predator ≠ Bypass authority chain | Architectural (code-enforced) |
| **R6** | No automatic production authorization | Fail-closed design |
| **R7** | No live industrial actuation | Policy (not implemented) |

### 2.3 Authority Violations Found

| Violation | Location | Severity |
|-----------|----------|----------|
| **LawGic 3FA = Boolean Only** | `room2_lawgic/room_core.cpp:405-420` | CRITICAL |
| **GL Issuance = warrant_id.empty() Only** | `green_light_trigger.cpp:129` | CRITICAL |
| **GL Validation = Structural Only** | `green_light_trigger.cpp:236-249` | CRITICAL |
| **War Mode Bypass** | `green_light_trigger.cpp:173-179` | HIGH |
| **Room 3 Override = auth_token.empty()** | `room2_lawgic/room_core.cpp` | HIGH |
| **Justice Log = std::hash** | `room2_lawgic/room_core.cpp` | HIGH |
| **JudgeBridge Not Wired** | `sovereign_daemon.cpp:98` | HIGH |
| **ERMBridge Not Wired** | `sovereign_daemon.cpp` | HIGH |
| **Python Judge TEST_MODE Bypass** | `judge_server.py:26,150-153` | CRITICAL |
| **Python Judge Hardcoded SECRET_KEY** | `judge_server.py:23` | CRITICAL |
| **Python Sockets 0666** | `judge_server.py:47`, `erm_server.py:51` | CRITICAL |
| **ERM Bridge Mock Fallback** | `erm_bridge.cpp:140-157` | CRITICAL |
| **UnixRelay No Auth/Encrypt/Replay** | `unix_relay.cpp` | HIGH |

---

## 3. AUTHORIZATION CHAIN AUDIT

### 3.1 Current (Main Branch) Authorization Flow

```
CLIENT REQUEST
     │
     ▼
Room 1 (3FA) ──collects──► Room 2 (LawGic) ──issues──► Warrant + Green Light
     │                            │
     │                            ├──► GreenLightTrigger ──fires──► Buzzkill
     │                            │
     │                            ├──► ERM (per room) ──stores──► Warrant/GL
     │                            │
     │                            └──► Python Judge (DISCONNECTED)
     │
     ▼
Room 3 (Retribution) ──first responder──► Token failure response
     │
     ├──► Unresolved ──escalates──► Room 2 (Judge) ──warrant──► Room 4+5
     │
     └──► Judge Probation ──commands──► Room 4 + Room 5
```

### 3.2 Proposed (Rebrand) Authorization Flow

```
Client Request
     │
     ▼
S1 Logic Lock (3FA) ──collects──► S2 Evo Fuse (Judge) ──issues──► Warrant + GL
     │                            │
     │                            ├──► S3 Vortex (First Responder)
     │                            ├──► S4 Interceptor (Threat Radar)
     │                            ├──► S5 AiZQuaD (Intel/Honeypot)
     │                            │
     │                            └──► Shared: ERM, Buzzkill, GL Trigger, UnixRelay
```

### 3.3 Authorization Gaps

| Gap | Current State | Required |
|-------|--------------|----------|
| **LawGic 3FA Crypto** | Boolean flags only | Call `TokenEngine::verify_flex()` + UndisputedCoin HMAC |
| **Warrant Signature Verify** | Not implemented | Verify `judge_signature` HMAC on Warrant |
| **GL Signature Verify** | Not implemented | Verify `judge_signature` HMAC on GreenLight |
| **Warrant/GL Binding** | GL only checks `warrant_id.empty()` | Verify GL `warrant_id` matches valid Warrant |
| **Judge Override Auth** | `auth_token.empty()` only | Require HMAC on override token |
| **Justice Log** | `std::hash` | HMAC-SHA256 with session key |
| **Python Judge** | TEST_MODE bypass, hardcoded key, 0666 socket | Remove TEST_MODE, externalize key, 0700 perms |
| **Python ERM** | Mock fallback = PASS | Fail closed on connection failure |
| **ERM Bridge** | Mock fallback = PASS | Fail closed on connection failure |
| **GreenLightTrigger War Mode** | Bypasses ALL validation | Remove bypass |
| **UnixRelay** | No auth/encrypt/replay | Integrate MeshSocket (HKDF, AEAD, NonceStore) |

---

## 4. CRYPTOGRAPHIC KEY MANAGEMENT

### 4.1 Key Hierarchy

```
MASTER SECRET (Room 0 / S0)
     │
     ├──► UNDISPUTED COIN KEY (6-component HMAC derivation)
     │       │
     │       ├──► FlexToken HMAC Key (TokenEngine)
     │       │
     │       ├──► Warrant/GL Signing Key (LawGic)
     │       │
     │       ├──► ProofEngine HMAC Key (Triage)
     │       │
     │       └──► Mesh Transport KEK (HKDF derivation)
     │
     ├──► FUEL/ENERGY KEYS (FuelFlow)
     │
     └──► SCRAMBLE BOOT KEYS (per-room, per-rotation)
```

### 4.2 Key Management Issues

| Issue | Location | Severity | Fix |
|-------|----------|----------|-----|
| Hardcoded SECRET_KEY in Python Judge | `judge_server.py:23` | CRITICAL | Externalize to env var / vault |
| TEST_MODE bypasses all crypto | `judge_server.py:26,150-153` | CRITICAL | Remove TEST_MODE entirely |
| Socket permissions 0666 | `judge_server.py:47`, `erm_server.py:51` | CRITICAL | Change to 0700 |
| No key rotation policy | All components | HIGH | Implement rotation |
| No key identifiers/provenance | All components | HIGH | Add key IDs, provenance, rotation policy |
| FCFlowCore uses simple_hash | `fc_flow_core.cpp:225-235` | HIGH | Use TokenEngine HMAC |

---

## 4. AUTHORIZATION RECONCILIATION MATRIX

| Authority Rule | Main Branch | Rebrand Branch | Triage Monitus | FC_FLOW | Compliant |
|----------------|-------------|----------------|----------------|---------|-----------|
| **Operator Ultimate Authority** | Doctrine only | Doctrine only | Doctrine only | Doctrine only | ✅ Doctrine |
| **LawGic Sole GL Authority** | ✅ (crypto broken) | ❌ Stub | N/A | N/A | ⚠️ Partial |
| **UNDISPUTED Root / FLEX Subordinate** | ⚠️ Boolean only | ❌ Stub | ✅ HMAC | N/A | ⚠️ Partial |
| **Coordination ≠ Authority** | ❌ Python bypasses | ❌ Python bypasses | N/A | N/A | ❌ |
| **Transport ≠ Authority** | ❌ Naked relay | ❌ Naked relay | N/A | N/A | ❌ |
| **No Auto Authorization** | ❌ TEST_MODE, War Mode | ❌ War Mode | N/A | N/A | ❌ |
| **No Live Actuation** | ✅ Not implemented | ✅ Not implemented | ✅ | ✅ | ✅ |
| **Fail-Closed Default** | ❌ Multiple bypasses | ❌ War Mode | ✅ ProofEngine | ❌ ERM stub | ❌ |
| **Crypto Verification** | ❌ Boolean 3FA | ❌ Stub | ❌ XOR mismatch | ❌ Stubs | ❌ |

---

*Prepared by: PEU-P4-000 Cryptography & Authority Agent*  
*Date: 2026-12-05*  
*Authority: Founder — Juan Jaime Rivera Zamorano*  
*File: `/root/FlowStation-CommandCenter/repos/AI-FlowStation/docs/missions/PEU-P4-000/CRYPTOGRAPHY_AND_AUTHORITY_AUDIT.md`*