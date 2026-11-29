# Mission 022 — OpenCode/Newtron Disagreement and Resolution Report
## Documented Disagreements and Resolutions

**Date**: 2026-11-24  
**Participants**: OpenCode (Primary Investigator) vs Newtron 3 Ultra (Independent Challenger)  
**Format**: Point-counterpoint with evidence-based resolution  

---

## Disagreement Register

### DISAGREEMENT 1: Fusion Feasibility

#### OpenCode Position
> Division 5 can and should fuse capabilities from all four original divisions. The Capability Selection Matrix (Report 10) identifies the strongest implementation per capability for adoption.

**Evidence Cited**:
- Report 10: 103 capabilities evaluated, 47 with ADOPT_AS_IS/ADOPT_AFTER_HARDENING
- Report 11: Clear division ownership per capability domain
- Mission 021: Division 5 already has structural integration (adapters)

#### Newtron Position
> Fusion is architecturally unsound. The four divisions have **incompatible topologies, trust models, and threat models**. Forcing fusion creates a chimera with incoherent security properties.

**Evidence Cited**:
- Report 12, C-01 to C-05: 5 cryptographic protocol contradictions
- Report 12, A-01 to A-14: 14 architectural authority contradictions
- Report 14, Challenge 1: 4 different topologies (6-room, 4-room, 6-sector, 7-sector)
- Report 14, Challenge 2: 5 different cryptographic protocols

#### Resolution: **NEWTRON PREVAILS — WITH SCOPED FUSION**

**Agreed**: Full fusion of all four divisions is architecturally unsound.

**Compromise**: **Scoped Fusion** — Division 5 adopts capabilities **selectively** into a **single coherent topology**:

| Capability | Source | Integration Method |
|------------|--------|-------------------|
| Cryptographic Authority (Undisputed/FLEX/Green Light) | Div 1 | PEU Adapter with real crypto (Phase 5) |
| Mesh Crypto (CrossBolt/REFLEX) | Div 4 | FC_FLOW Adapter with Div 4 reference impl |
| Proof/Execution (Monithus) | Div 3 | Triage Adapter with Div 3 real crypto |
| Operator Shell / Execution Console | Div 5 | **Native** (already production) |
| Hardware Detection / Model Registry | Div 5 | **Native** (already functional) |
| Browser Terminal | Div 2 | **Deferred** (Phase 8+, or minimal C++ bridge) |
| Volume One Pipeline | Div 2 | **C++ Authorization Wrappers** only (Phase 4) |
| PIN/TTL / AI Memory / AI Access | Div 2 | **C++ Ports** (Phase 4) |

**Key Principle**: Division 5 chooses **ONE topology** (flat single-process + operator shell) and adopts capabilities that fit it. No mesh lifecycle, no 6-room/7-sector hybrid.

---

## DISAGREEMENT 2: Green Light Stub Severity

#### OpenCode Position
> Mission 021 successfully closed structural fail-open paths. The PEU Adapter stub remains but "structural fix only" — fail-closed enforcement now exists at all entry points.

**Evidence Cited**:
- Report 04: 4 fail-open paths closed with fail-closed enforcement
- Report 04: 3 negative tests passing (no PEU = DENY, with PEU = ALLOW, advisory = ALLOW)
- Report 09: Structural fix complete, crypto grants deferred to Phase 5+

#### Newtron Position
> The stub IS the security model. "Structural fix with stub crypto" is security theater — the structure enforces nothing without cryptographic grants.

**Evidence Cited**:
- Report 09: `request_green_light()` matches operation name strings only
- Report 14, Challenge 3: No Room 2 Ed25519 keys, no grant structure, no warrant chain, no replay protection
- Report 14, Challenge 3: Without crypto, "fail-closed" is meaningless

#### Resolution: **NEWTRON PREVAILS — RECLASSIFY MISSION 021 STATUS**

**Agreed**: Mission 021's "Governance Gate Complete" claim is **overstated**.

**Reclassification**: 
- **Mission 021 Status**: `BUILD BASELINE ESTABLISHED — GOVERNANCE GATE STRUCTURAL ONLY (STUB PEU)`
- **Governance Gate**: `STRUCTURAL ONLY — CRYPTOGRAPHIC GRANTS DEFERRED TO PHASE 5+`
- **Risk Acceptance**: Documented — Division 5 has fail-closed STRUCTURE but stub AUTHORITY

**Required Documentation Update**:
- Report 00 (Executive Summary): Change "GOVERNANCE GATE COMPLETE" → "GOVERNANCE GATE STRUCTURAL ONLY"
- Report 04: Add disclaimer — "Cryptographic grant verification NOT implemented"
- Report 09: Explicit stub status in PEU Adapter section

---

## DISAGREEMENT 3: Division 2 Terminal Recovery Timeline

#### OpenCode Position
> Phase 4: Division 2 Terminal Recovery (4 weeks, requires authorization) — Python server, Room 3/4 panels, LayoutManager, PipelineState, HTML/JS assets.

**Evidence Cited**:
- Report 06: 22 TypeScript files, 5 Python pipeline tools, Python room modules exist
- Report 03: FORGE/SPLIT/SORT/INTEGRATE pipeline complete in Python

#### Newtron Position
> 4 weeks is unrealistic. Division 2 terminal is 15,000+ lines across Python/TypeScript with Node.js/npm dependencies, browser compatibility matrix, and complex WebSocket/PTY bridge. Realistic: 8-12 weeks.

**Evidence Cited**:
- Report 02: 22 TS files + 3 package.json + tsconfig.json + Python deps (aiohttp, websockets, cryptography)
- Report 14, Challenge 4: TypeScript compilation unverified, browser compatibility matrix, session bridging protocol needed
- Report 06: Room 3/4 TypeScript panels MISSING, LayoutManager MISSING, PipelineState MISSING, `static/` HTML/JS MISSING

#### Resolution: **NEWTRON PREVAILS — REVISE TIMELINE AND SCOPE**

**Agreed**: 4 weeks is unrealistic for full recovery.

**Revised Plan**:
| Phase | Scope | Timeline | Authorization |
|-------|-------|----------|---------------|
| **Phase 4A** | C++ PIN/TTL Auth + Pipeline Auth Wrappers | 2 weeks | Yes |
| **Phase 4B** | C++ AI Memory Bank + AI Access Control | 2 weeks | Yes |
| **Phase 4C** | Minimal C++ Terminal Bridge (WebSocket + PTY) | 3 weeks | Yes |
| **Phase 8+** | Full Division 2 Browser Terminal Recovery | 8-12 weeks | Deferred |

**Scope Reduction**: Full browser terminal (Room 3/4 panels, LayoutManager, PipelineState, HTML/JS assets) **deferred to Phase 8+**. Phase 4 delivers C++ authorization primitives and minimal terminal bridge only.

---

## DISAGREEMENT 4: WP3/WP4 Integration Complexity

#### OpenCode Position
> Phase 5: Connect WP3↔WP4 (resource-aware model selection, fallback on exhaustion) — straightforward integration.

**Evidence Cited**:
- Report 07: Both architectures exist, just not connected
- Report 10: Phase 5 task listed as "WP3↔WP4 Integration (Week 10-11)"

#### Newtron Position
> This is not integration — it's a **redesign of the inference pipeline**. Current InferenceEngine NEVER consults ComputeResourceManager.

**Evidence Cited**:
- Report 07: InferenceEngine selects model from registry only, never checks resources
- Report 14, Challenge 5: Missing `ResourceAwareInferenceEngine` architectural layer
- Report 07: ComputeResourceManager has real detection but InferenceEngine ignores it

#### Resolution: **NEWTRON PREVAILS — RECLASSIFY AS ARCHITECTURAL REDESIGN**

**Agreed**: This is not a simple integration task.

**Reclassification**:
- **Phase 5A** (Week 1-2): Design `ResourceAwareInferenceEngine` architecture
- **Phase 5B** (Week 3-4): Implement resource-aware model selection, session binding, fallback
- **Phase 5C** (Week 5-6): Real-time resource pressure feedback, token budget enforcement

**Timeline Impact**: WP3↔WP4 moves from "Week 10-11 integration" to "Week 7-12 architectural redesign".

---

## DISAGREEMENT 5: CrossBolt Buffer Fix Sufficiency

#### OpenCode Position
> Fix buffer sizes: pin_a_input 145→146, bolt_input 73→74 (Report 06, Report 12 C-06/C-07/C-08)

**Evidence Cited**:
- Build warnings show exact overrun locations
- Div 4 reference implementation has correct constexpr calculations

#### Newtron Position
> Fixing buffers is necessary but NOT sufficient. Div 5 adapter reimplements CrossBolt from scratch instead of wrapping Div 4 reference — NIH syndrome introducing bugs beyond buffers.

**Evidence Cited**:
- Report 14, Challenge 6: Div 5 `fc_flow_adapter.cpp` reimplements crypto vs Div 4 libsodium
- Missing: `tick_salt` handling, `stack_id` serialization, libsodium integration, constant-time compare
- Report 12, C-06/C-07/C-08: Buffer fix only addresses symptom, not root cause (NIH reimplementation)

#### Resolution: **NEWTRON PREVAILS — REPLACE, DON'T FIX**

**Agreed**: Replace Div 5 CrossBolt adapter with Div 4 reference implementation.

**Action**:
1. **Delete** `fc_flow_adapter.cpp` CrossBolt reimplementation
2. **Wrap** Div 4 `fc_flow::crypto::fire_crossbolt()` and `verify_crossbolt()` directly
3. **Use** libsodium via Div 4's tested implementation
4. **Inherit** Div 4's buffer size correctness, constant-time compares, libsodium audit

**Effort**: 1 day (replace) vs 3 days (fix + audit reimplementation)

---

## DISAGREEMENT 6: Monithus XOR Proof Signature

#### OpenCode Position
> Paper analysis: XOR combination is "sound IF Proof Engine's HMAC is authority" (Report 07)

#### Newtron Position
> XOR is NOT a signature construction. The Proof Engine generates HMAC(master_secret, VectorA || VectorB || cycle) but Executor verifies via XOR(VectorA, VectorB) — this is cryptographically broken.

**Evidence Cited**:
- Report 07: `executor_node.cpp` lines 71-91: `expected_signature[i] = witness_a.undisputed_coin[i] ^ witness_b.challenge_hash[i]`
- Report 14, Challenge 7: XOR is linear, no command binding, no domain separation
- Report 14, Challenge 7: Correct design = HMAC(master_secret, "DOMAIN" || VectorA || VectorB || cycle || command_hash)

#### Resolution: **NEWTRON PREVAILS — FIX PROOF ENGINE IN DIV 3 FIRST**

**Agreed**: The XOR construction is cryptographically unsound.

**Required Fix** (in Division 3 `monitus_proof_engine.cpp`):
```cpp
// Proof Engine generates:
std::vector<uint8_t> proof_message;
proof_message.insert("MONITHUS_PROOF_V1");
proof_message.insert(witness_a.undisputed_coin);
proof_message.insert(witness_b.challenge_hash);
proof_message.insert(flow_cycle_be_bytes);
proof_message.insert(hash(command_payload));  // NEW: bind to command

HMAC(EVP_sha256(), master_secret, proof_message, proof_signature);

// Executor verifies same construction
```

**Impact**: Division 5 Triage Adapter must be updated after Div 3 fix.

---

## DISAGREEMENT 7: War Mode / Scramble Boot Inclusion

#### OpenCode Position
> Phase 7+: Implement Scramble Boot, War Mode, Monithus Recovery if sovereign mesh needed (Report 10)

#### Newtron Position
> Division 5 is a single-process inference server — no 6-room mesh, no MDM threat model, no Unix socket mesh. Implementing these is cargo-cult engineering.

**Evidence Cited**:
- Report 08: Scramble Boot = 6-room mesh boot, MDM detection, force recover
- Report 08: War Mode = Room 0/2 fall triggers, Last Stand (Room 3), trigger happy
- Report 14, Challenge 8: Division 5 = single-process, Android/Termux/PRoot, no mesh

#### Resolution: **NEWTRON PREVAILS — EXPLICITLY SCOPE OUT**

**Agreed**: War Mode, Scramble Boot, Monithus Recovery are **NOT in Division 5 scope**.

**Documentation Update**:
- Report 10 (Roadmap): Remove Phase 7+ sovereign mesh items
- Report 10: Add explicit scope statement — "Division 5 = single-process inference server + operator shell"
- Report 08: Add disclaimer — "Div 1 mesh lifecycle NOT required for Div 5"

---

## DISAGREEMENT 8: Memory Depot / LogicLock

#### OpenCode Position
> Phase 7: Implement Memory Depot (LogicLock provenance) (Report 10)

#### Newtron Position
> LogicLock is mentioned in Div 1 headers but NO implementation exists in any division. Memory Depot is vaporware.

**Evidence Cited**:
- Report 11: No LogicLock implementation in Div 1/2/3/4/5
- Report 14, Challenge 9: Div 1 mentions LogicLock, no implementation
- Report 09: Div 5 simulates metrics `{"current_records": "42"}`

#### Resolution: **NEWTRON PREVAILS — REMOVE FROM ROADMAP**

**Agreed**: Remove "Memory Depot / LogicLock" from roadmap.

**Documentation Update**:
- Report 10: Remove Phase 7 Memory Depot item
- Report 09: Change "Memory Depot simulated" → "Memory Depot NOT IMPLEMENTED in any division"
- Report 05: Add disclaimer — "LogicLock mentioned in headers, no implementation found"

---

## DISAGREEMENT 9: 15-Extension Industrial Copilot

#### OpenCode Position
> Report 02: 22 TypeScript files recovered, original manifest fragmented, 15-extension ecosystem reconstructed.

#### Newtron Position
> The "15-extension Industrial Copilot" is a myth. 22 TS files ≠ 15 extensions. No manifest, no VS Marketplace IDs, Room 3/4 panels missing.

**Evidence Cited**:
- Report 02: 3 fragmented package.json, no verified manifest
- Report 06: Room 3/4 TypeScript panels MISSING
- Report 14, Challenge 10: No extension IDs, no activationEvents, no contributes points

#### Resolution: **NEWTRON PREVAILS — RECLASSIFY AS "INCOMPLETE EXTENSION SOURCE"**

**Agreed**: Stop using "15-extension Industrial Copilot" terminology.

**Reclassification**:
- **Report 02 Title**: Change from "Industrial Copilot and 15-Extension Recovery" → "Division 2 TypeScript Extension Source Recovery (Incomplete)"
- **Report 02 Content**: "22 TypeScript files recovered. Original manifest fragmented across 3 package.json files. Room 3/4 panels missing. No verified extension manifest."
- **All Reports**: Replace "Industrial Copilot" → "Division 2 TypeScript Extension Source"

---

## DISAGREEMENT 10: PRY Rebrand / 8CC / WP9

#### OpenCode Position
> Report 00 Amendment 01: PRY rebrand unverified, 8CC = misnomer, WP9 unrecovered.

#### Newtron Position
> Agreed on all three. But OpenCode still references them in roadmap/context.

**Evidence Cited**:
- Report 12: D-10 (8CC=misnomer resolved), D-11 (PRY=zero evidence resolved), D-11 (WP9=unrecovered)
- Report 14: Challenges confirm all three

#### Resolution: **FULL AGREEMENT — CLEAN UP REFERENCES**

**Action**: Remove all PRY/8CC/WP9 references from roadmaps and forward-looking text. Keep only in "Unverified/Unrecovered" sections.

---

## Summary of Resolutions

| # | Disagreement | Winner | Key Resolution |
|---|--------------|--------|----------------|
| 1 | Fusion Feasibility | **Newtron** | Scoped Fusion — single topology, selective adoption |
| 2 | Green Light Stub Severity | **Newtron** | Reclassify Mission 021: "Governance Gate Structural Only" |
| 3 | Division 2 Terminal Timeline | **Newtron** | 4 weeks → 2+2+3 weeks (C++), browser terminal deferred |
| 4 | WP3/WP4 Integration | **Newtron** | Reclassify as architectural redesign (6 weeks) |
| 5 | CrossBolt Buffer Fix | **Newtron** | Replace with Div 4 reference impl, don't fix reimplementation |
| 6 | Monithus XOR Signature | **Newtron** | Fix Proof Engine in Div 3 (HMAC with domain separation) |
| 7 | War Mode/Scramble Boot | **Newtron** | Explicitly scope OUT of Division 5 |
| 8 | Memory Depot/LogicLock | **Newtron** | Remove from roadmap (vaporware) |
| 9 | 15-Extension Industrial Copilot | **Newtron** | Reclassify as "Incomplete Extension Source" |
| 10 | PRY/8CC/WP9 Cleanup | **Agreed** | Remove from forward-looking text |

---

## Final Agreed Architecture for Division 5

```
┌─────────────────────────────────────────────────────────────────┐
│                    DIVISION 5 SCOPED ARCHITECTURE               │
├─────────────────────────────────────────────────────────────────┤
│  Core: Single-process inference server + operator shell        │
│  Topology: Flat (no mesh, no rooms, no sectors)                │
│  Crypto: ONE suite (recommend libsodium)                       │
│  Auth: PEU Adapter with REAL cryptographic grants (Phase 5)    │
│  Terminal: C++ PTY shell (existing) + minimal WebSocket bridge │
│  Pipeline: C++ Execution Console (existing)                    │
│  AI: Real llama.cpp (Phase 5) + resource-aware scheduling      │
│  Scope: NO mesh, NO War Mode, NO Memory Depot, NO 15-ext       │
└─────────────────────────────────────────────────────────────────┘
```

**This architecture is buildable, auditable, and secure.** The "fusion of all divisions" architecture is abandoned.