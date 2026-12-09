# PEU_UNRESOLVED_CONTRADICTIONS.md
## Phase 3 — Unresolved Contradictions Register

**Mission:** PEU-P3-AIR-001 — Sovereign PEU Architecture Identity & Functional Reconciliation  
**Date:** 2026-12-05  
**Authority:** Founder — Juan Jaime Rivera Zamorano  

---

## 1. NAMING COLLISIONS (Multiple Meanings per Name)

### 1.1 Evo Fuse — 3 Different Implementations

| Division/Branch | Name | Implementation | Lines | Status |
|-----------------|------|----------------|-------|--------|
| **D1 Main** | LawGic (Room 2) | Complete Judge authority | 38,363 | ✅ Complete |
| **D1 Rebrand** | Evo Fuse (S2) | **STUB** — 93 lines | 1,494 | ❌ STUB |
| **D2 FC_FS** | Evo Fuse / 8CV Hub | Figure-8 brain (Python) | ~500 | Python only |
| **D4 FC_FLOW** | Evo Fuse (S2) | **STUB** — 23 lines | 23 | ❌ STUB |

**Contradiction**: "Evo Fuse" means three architecturally different things. Cannot merge without renaming.

**Resolution Required**: Rename all three. Suggest:
- D1 Rebrand S2: `LawGic` (restore canonical name)
- D2: `EvoFuse_Hub` or `Figure8Brain`
- D4 S2: `EvoFuse_Judge` or remove

### 1.2 Room 2 — 4 Different Meanings

| Context | Meaning | Implementation |
|---------|---------|----------------|
| **D1 Main** | LawGic / Judge (Sole GL Authority) | 38KB complete |
| **D1 Rebrand** | Evo Fuse (S2) | 93-line stub |
| **D2 FC_FS** | Evo Fuse Hub / 8CV Brain | Figure-8 Python |
| **D3 Triage** | Crossover Node | SHA-256 challenge |
| **D4 FC_FLOW** | Evo Fuse (S2) | 23-byte stub |

**Contradiction**: "Room 2" has 4 semantically different implementations across divisions.

**Resolution Required**: Document canonical mapping. Canonical = D1 Main LawGic.

### 1.3 Room Numbering — 4 Meanings per Room

| Room | D1 Main | D1 Rebrand | D2 FC_FS | D3 Triage | D4 FC_FLOW |
|------|---------|------------|----------|-----------|------------|
| **Room 0** | Apex/Sovereign Fuel (implicit) | S0 Sovereign Fuel | SovereignFuel | S0 Monitus | S0 SovereignFuel |
| **Room 1** | 3FA-CRT (CypheReignTrigger) | S1 Logic Lock | LogicLock (DELETED) | Guardian (STUB) | S1 LogicLock |
| **Room 2** | LawGic/Judge | S2 Evo Fuse (STUB) | EvoFuse Hub | Crossover | S2 EvoFuse (STUB) |
| **Room 3** | Retribution Force | S3 Vortex (STUB) | Pass Patrol (DELETED) | Crossover | S3 Vortex (STUB) |
| **Room 4** | AiZone Control | S4 Interceptor | FlowControl (DELETED) | Monitor (STUB) | S4 Interceptor |
| **Room 5** | SIT Doom Squad | S5 AiZQuaD | AiZquad (DELETED) | Executor | S5 AiZQuaD |

**Contradiction**: Same room number = 4 different semantic meanings.

**Resolution Required**: Adopt canonical sector names (S0-S5) universally. Deprecate room numbers.

### 1.4 8CV — 4 Different Implementations

| Division | 8CV Meaning | Implementation |
|----------|-------------|----------------|
| **D1 Main** | Counter only (eight_cv.cpp) | 7,475 lines — NO scheduler |
| **D2 FC_FS** | Figure-8 dual-loop brain | Python `FlowStation-v1.1.0-FC_FLOW.py` |
| **D3 Triage** | 8CV timing / sectors | Referenced in types |
| **D4 FC_FLOW** | EightCV engine | `engine.cpp` — STUB ("8 concurrent loops pending") |

**Contradiction**: "8CV" means counter, figure-8 brain, timing reference, and stub simultaneously.

### 1.5 Black Seal / Boost Secure

| Reference | Context | Status |
|-----------|---------|--------|
| **Censor Mode** | `MODE_NAMES[] = {"ADVISE","REPRIMAND","SUSPEND","STRIKE","STUN","TERMINATE","PURGE"}` | "PURGE" mode |
| **FC_FLOW Sector** | `SECTOR_NAMES[]` includes "SIT Doom Squad" | Sector name |
| **Proposed Identity** | "Boost Secure (Provisional)" for Black Seal | Proposed |

**Contradiction**: "Black Seal" = Censor PURGE mode + sector name + proposed Boost Secure identity. No actual component exists.

**Resolution**: Black Seal = Censor PURGE mode name only. Boost Secure = separate capability (not implemented). Do not finalize.

---

## 2. CRYPTOGRAPHIC CONTRADICTIONS

### 2.1 FCFlowCore.mint_token() — REGRESSION

| Aspect | TokenEngine::mint_flex() | FCFlowCore::mint_token() |
|--------|--------------------------|--------------------------|
| **Algorithm** | HMAC-SHA256 | `simple_hash()` — deterministic `(room_id * 17 + ts + i) & 0xFF` |
| **factor_two** | Set to `false` at mint; `true` on verify | **Set to `true` at mint** (bypasses verify) |
| **Security** | ✅ Correct | ❌ **BROKEN** — bypasses 2-factor design |

**Location**: `src/core/fc_flow_core.cpp:97-120` (main), same in rebrand

**Impact**: FlexToken minted by FCFlowCore bypasses entire two-factor verification.

### 2.2 Triage Monitus — HMAC vs XOR

| Component | Algorithm | Status |
|-----------|-----------|--------|
| **ProofEngine** (`monitus_proof_engine.cpp`) | HMAC-SHA256 (6-component) | ✅ Correct |
| **ExecutorNode** (`executor_node.cpp:71-91`) | XOR of witness outputs | ❌ **MISMATCH** |

**Evidence**: 
- ProofEngine generates HMAC-SHA256 signatures
- ExecutorNode verifies with XOR: `expected_signature[i] = witness_a.undisputed_coin[i] ^ witness_b.challenge_hash[i]`
- Tests pass only because test constructs XOR signatures

### 2.3 Python Judge — TEST_MODE Bypass

| Vulnerability | Code | Severity |
|---------------|------|----------|
| `TEST_MODE` bypass | `judge_server.py:26,150-153` | CRITICAL |
| Hardcoded `SECRET_KEY` | `judge_server.py:23` | CRITICAL |
| Socket 0666 | `judge_server.py:47` | CRITICAL |

**Code**:
```python
TEST_MODE = os.environ.get('SOVEREIGN_TEST_MODE', '0') == '1'
# ...
if TEST_MODE:
    print(f"[JUDGE] {token_type} — ✓ TEST MODE accepted")
    return True  # Bypasses ALL HMAC validation
```

### 2.4 Python ERM Mock Fallback

| Vulnerability | Location | Severity |
|---------------|----------|----------|
| Mock fallback returns PASS | `erm_bridge.cpp:140-157` | CRITICAL |

**Code**:
```cpp
if (::connect(...) < 0) {
    return "{\"score\":0.90,\"passed\":true}";  // FAIL-OPEN
}
```

### 2.5 FCFlowCore vs TokenEngine — Two Factor Design

| Design | TokenEngine | FCFlowCore |
|--------|-------------|------------|
| **factor_one** | Set at mint (source vouched) | Not used |
| **factor_two** | Set on `verify_flex()` success | **Hardcoded `true` at mint** |
| **Hash** | HMAC-SHA256 | `simple_hash()` deterministic |

---

## 3. ARCHITECTURAL CONTRADICTIONS

### 3.1 Main vs Rebrand — LawGic vs Evo Fuse

| Aspect | Main (Room 2 LawGic) | Rebrand (S2 Evo Fuse) |
|--------|---------------------|----------------------|
| **Implementation** | 38,363 lines — Complete | 93 lines — STUB |
| **3FA Validation** | Boolean only (defect) | STUB |
| **Warrant Issuance** | Complete | STUB |
| **Green Light Issuance** | Complete | STUB |
| **Authority** | Sole GL Authority | STUB |

**Contradiction**: Rebrand **deletes** the only complete Judge implementation and replaces with stub.

### 3.2 Main vs Rebrand — Retribution vs Vortex

| Aspect | Main (Room 3) | Rebrand (S3 Vortex) |
|--------|--------------|---------------------|
| **Implementation** | 37,622 lines — Complete | 527 bytes — STUB |
| **First Responder** | Complete | STUB |
| **Judge Escalation** | Complete | STUB |
| **Judge Probation Command** | Complete | STUB |
| **Recovery Shards** | Complete | STUB |

### 3.3 Main vs Rebrand — 5/6 Rooms Not Linked (Main)

| Room | Main Branch | Rebrand Branch |
|------|-------------|-----------------|
| Room 0 | Implicit in daemon | S0 Explicit sector |
| Room 1 | Compiled, NOT LINKED | S1 Linked in sovereign |
| Room 2 | **LINKED** in daemon | S2 Linked in sovereign |
| Room 3 | Compiled, NOT LINKED | S3 Linked in sovereign |
| Room 4 | Compiled, NOT LINKED | S4 Linked in sovereign |
| Room 5 | Compiled, NOT LINKED | S5 Linked in sovereign |

**Contradiction**: Main has complete implementations but 83% disconnected; Rebrand links all but S2/S3 are stubs.

### 3.4 Python Services — Disconnected in Both Branches

| Service | Main | Rebrand | Defects |
|---------|------|---------|---------|
| **Judge Server** | Disconnected (Bridge not wired) | Same | TEST_MODE bypass, hardcoded key, 0666 socket |
| **ERM Server** | Disconnected (Bridge not wired) | Same | Mock fallback = PASS, 0666 socket |

### 3.3 Transport — Naked in Both Branches

| Feature | Main | Rebrand | mesh/socket-layer |
|---------|------|---------|-------------------|
| Authentication | ❌ | ❌ | ✅ HKDF session keys |
| Encryption | ❌ | ❌ | ✅ ChaCha20-Poly1305 AEAD |
| Replay Protection | ❌ | ❌ | ✅ NonceStore (30s/8192) |
| Transfer Tokens | ❌ | ❌ | ✅ Signed delegation |

**Contradiction**: Secure transport exists in `mesh/socket-layer` branch but not integrated into either main or rebrand.

---

## 4. FC_FLOW CONTRADICTIONS (Division 4)

### 4.1 Censor — 4 Variants

| Variant | Lines | Status | Key Differences |
|---------|-------|--------|-----------------|
| `censor.cpp` (current) | 517 | Active + local changes | 7 zero-tolerance incidents; warrant/GL vars |
| `censor.cpp.bak` | 512 | Backup | Pre-local-changes |
| `censor.cpp.simple` | 278 | Minimal | No ERM; time-based; std::map |
| `censor.cpp.backup` | 512 | Backup | Identical to .bak |

**Contradiction**: 4 divergent implementations with no canonical version.

### 4.2 ERM Stub Breaks Censor

```cpp
// core_engine/include/fc_flow/enforcement/erm_stub.hpp
bool has_warrant(...) const { return false; }
bool has_green_light(...) const { return false; }
```

**Impact**: Censor **always denies** enforcement — ERM stub always returns false.

### 4.3 S0-S6 Sectors — All Stubs

All 7 sector headers (`s0_sovereign_fuel.hpp` through `s6_flowstation.hpp`) are **stubs only** with `boot()`, `shutdown()`, `is_live()`.

### 4.4 Advanced Enforcement — All Stubs

| Component | File | Status |
|-----------|------|--------|
| Black Seal | `blackseal.cpp` | STUB |
| React | `react.cpp` | STUB |
| Reflex | `reflex.cpp` | STUB |
| CrossBolt | `crossbolt.cpp` | STUB (libsodium only) |

---

## 5. TEST CONTRADICTIONS

### 5.1 test_room2.cpp — 36 Tests Never Run

| Test File | Main Branch | Rebrand Branch |
|-----------|-------------|----------------|
| `test_room2.cpp` | Exists, **NOT in CMakeLists.txt** | In CMakeLists.txt |
| **Test Count** | 36 tests (LawGic) | 36 tests + room0,3,4 tests |

**Impact**: LawGic (sole GL authority) has **zero test execution** on main.

### 5.2 Triage Monitus — "All Tests Passing (6/6)"

| Claim | Commit | Evidence |
|-------|--------|----------|
| "All tests passing (6/6)" | `e284ce6` | **UNVERIFIED** — No test artifacts found |
| "900,867 attacks blocked (100%)" | `87bcda5` | **UNVERIFIED** — No artifacts |
| "20-second torture test" | `87bcda5` | **UNVERIFIED** |

---

## 6. UNRESOLVED CONTRADICTIONS REGISTER

| ID | Contradiction | Severity | Status | Resolution Owner |
|----|---------------|----------|--------|------------------|
| **C-001** | Evo Fuse = 3 different things | CRITICAL | OPEN | Founder |
| **C-002** | Room 2 = 4 different meanings | CRITICAL | OPEN | Founder |
| **C-003** | Room numbering = 4 meanings/room | CRITICAL | OPEN | Founder |
| **C-004** | LawGic (38KB) vs Evo Fuse (93-line stub) | CRITICAL | OPEN | Founder |
| **C-005** | Retribution (37KB) vs Vortex (527B stub) | CRITICAL | OPEN | Founder |
| **C-006** | FCFlowCore.mint_token() REGRESSION | CRITICAL | OPEN | Engineering |
| **C-007** | ExecutorNode XOR vs ProofEngine HMAC | CRITICAL | OPEN | Engineering |
| **C-008** | Python Judge TEST_MODE bypass | CRITICAL | OPEN | Engineering |
| **C-009** | Python Judge hardcoded SECRET_KEY | CRITICAL | OPEN | Engineering |
| **C-010** | Python sockets 0666 | CRITICAL | OPEN | Engineering |
| **C-010** | ERM mock fallback = PASS | CRITICAL | OPEN | Engineering |
| **C-011** | test_room2.cpp not in CMakeLists | HIGH | OPEN | Engineering |
| **C-012** | 5/6 rooms not linked in daemon | HIGH | OPEN | Engineering |
| **C-013** | LawGic 3FA = boolean only | HIGH | OPEN | Engineering |
| **C-014** | GL issuance = warrant_id.empty() only | HIGH | OPEN | Engineering |
| **C-015** | JudgeBridge/ERMBridge not wired | HIGH | OPEN | Engineering |
| **C-016** | UnixRelay naked (no auth/encrypt/replay) | HIGH | OPEN | Engineering |
| **C-017** | 8CV counter only (no scheduler) | HIGH | OPEN | Engineering |
| **C-018** | AV_IN/AV_OUT empty (0 bytes) | HIGH | OPEN | Engineering |
| **C-019** | FCFlowCore mint_token() regression | HIGH | OPEN | Engineering |
| **C-020** | Evo Fuse = 3 meanings (name collision) | HIGH | OPEN | Founder |
| **C-021** | Black Seal = mode name + sector + proposed identity | MEDIUM | OPEN | Founder |
| **C-022** | Boost Secure = proposed, no implementation | MEDIUM | OPEN | Founder |
| **C-023** | D4 ERM stub breaks Censor | HIGH | OPEN | Engineering |
| **C-024** | D4 S0-S6 all stubs | HIGH | OPEN | Engineering |
| **C-025** | Triage "all tests passing" unverified | MEDIUM | OPEN | Engineering |

---

## 7. CONTRADICTIONS REQUIRING FOUNDER DECISION

| Decision ID | Contradiction | Options | Recommendation |
|-------------|---------------|---------|----------------|
| **FD-001** | Archive `feature/rebrand`? | Archive / Merge / Discard | **Archive** |
| **FD-002** | Archive `mesh/socket-layer`? | Archive / Merge / Discard | **Archive** |
| **FD-003** | Archive `organize-files`? | Archive (merged) | **Archive** |
| **FD-004** | Commit test_room2 CMakeLists fix? | Yes / No | **Yes** |
| **FD-005** | Commit censor.cpp local changes? | Yes / No | **Yes** |
| **FD-006** | Remove Python Judge TEST_MODE? | Yes / No | **Yes** |
| **FD-007** | Archive dangerous branches? | Archive / Keep | **Archive** |
| **FD-008** | Hardware procurement? | Approve / Defer | **Approve** |
| **FD-009** | Evo Fuse rename strategy? | Rename all / Document / Defer | **Rename all** |
| **FD-010** | Room numbering standardization? | Standardize / Map / Defer | **Document mapping** |
| **FD-011** | Replace D4 ERM stub? | Yes / No | **Yes** |
| **FD-012** | Fix ExecutorNode XOR→HMAC? | Yes / No | **Yes** |
| **FD-013** | Implement 8CV Tick Scheduler? | Yes / No | **Yes** |
| **FD-014** | Implement AV_IN/AV_OUT? | Yes / No | **Yes** |
| **FD-015** | Link all 6 rooms in daemon? | Yes / No | **Yes** |

---

*Prepared by: Phase 3 Architecture Investigation Agent*  
*Date: 2026-12-05*  
*Authority: Founder — Juan Jaime Rivera Zamorano*  
*File: `/root/FlowStation-CommandCenter/repos/AI-FlowStation/phase3_reports/PEU_UNRESOLVED_CONTRADICTIONS.md`*