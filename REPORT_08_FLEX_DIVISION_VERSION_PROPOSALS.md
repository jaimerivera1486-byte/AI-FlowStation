# REPORT 08 — FLEX DIVISION / VERSION PROPOSALS

**Mission:** PEU-FLEX-ARCH-ARCHAEOLOGY-001  
**Date:** 2026-12-13  
**Authority:** Founder — Sole Final Decision-Maker  

---

## 1. CURRENT FLEX LANDSCAPE

### 1.1 Two Distinct FLEX Implementations Exist

| Implementation | Repository | Protocol | Purpose |
|----------------|------------|----------|---------|
| **PEU FLEX** | AI-FlowStation/src/peu/, Sovereign_PEU | HMAC-SHA256 (keyed) | Room-to-room hop auth within PEU mesh |
| **FC_FLOW FLEX (Pin B)** | FC_FLOW- | SHA-256 (unkeyed) | Cross-validation with Undisputed Coin (Pin A) in figure-8 topology |

### 1.2 Fundamental Incompatibility

| Aspect | PEU FLEX | FC_FLOW FLEX (Pin B) |
|--------|----------|----------------------|
| **Crypto Primitive** | HMAC-SHA256 (keyed) | SHA-256 (unkeyed) |
| **Master Secret** | Required | Not needed |
| **Token Size** | 94 bytes | 48 bytes (alignas 8) |
| **TTL** | 30s fixed | 500ms configurable |
| **Timestamp** | milliseconds | nanoseconds |
| **Verification** | Two-factor (factor_one + factor_two) | Single Pin B + freshness |
| **Tick Salt** | None | 16-byte self-destructing salt |
| **Stack/Sector** | Room IDs (0-5) | sector_id (0-6), stack_id (0x01/0x02) |

**Conclusion:** These are **fundamentally different protocols** serving different architectural contexts. They cannot be unified without breaking one or both architectures.

---

## 2. DIVISION PROPOSALS

### 2.1 Proposal A: Contextual Separation (Recommended)

**Principle:** Each FLEX implementation remains in its native architectural context with clear boundaries.

| Division | Name | Repository | Protocol | Authority |
|----------|------|------------|---------|-----------|
| **Division 1: PEU FLEX** | `mesh::FlexToken` | AI-FlowStation/src/peu/, Sovereign_PEU | HMAC-SHA256 keyed | LawGic (Room 2) validates; PredatorGate enforces; Room 0 issues TOTP after ruling |
| **Division 2: FC_FLOW FLEX (Pin B)** | `fc_flow::coin::FlexToken` | FC_FLOW- | SHA-256 unkeyed | FCFlowCore (figure-8 cycles); cross-validates with Pin A |

**Boundary Rules:**
- **PEU FLEX** never used in FC_FLOW context
- **FC_FLOW FLEX** never used in PEU mesh
- **No cross-validation** between Division 1 and Division 2 tokens
- **No shared TokenEngine** — each has own crypto engine

**Compatibility Layer:** None needed — complete separation.

---

### 2.2 Proposal B: Versioned FLEX Within PEU (If Unification Required)

**Principle:** If PEU must support both protocols, version them explicitly within PEU.

| Version | Name | Protocol | Use Case | Status |
|---------|------|----------|----------|--------|
| **FLEX v1 (Legacy)** | `mesh::FlexToken_v1` | HMAC-SHA256 keyed | PEU mesh room-to-room (current) | **ACTIVE** |
| **FLEX v2 (Pin B Compatible)** | `mesh::FlexToken_v2` | SHA-256 unkeyed + tick salt | FC_FLOW interop / Pin B validation | **PROPOSED** |
| **FLEX v3 (Unified)** | `mesh::FlexToken_v3` | Hybrid: HMAC-SHA256 + tick salt | Future unified protocol | **RESEARCH** |

**Version Negotiation:** Room handshake includes `flex_version` field; `TokenEngine` supports multiple versions.

**Migration Path:** v1 → v2 → v3 over 3 phases; v1 deprecated after v3 stable.

---

### 2.3 Proposal C: Protocol Adapter Layer (If Interop Required)

**Principle:** Adapter translates between PEU FLEX and FC_FLOW FLEX at boundary.

```
┌─────────────┐     ┌─────────────────────┐     ┌─────────────┐
│  PEU Mesh   │────►│   FLEX ADAPTER      │────►│  FC_FLOW    │
│ (HMAC-SHA256)│    │  (Protocol Translator)│    │ (SHA-256)   │
└─────────────┘     └─────────────────────┘     └─────────────┘
```

**Adapter Responsibilities:**
- PEU FlexToken → FC_FLOW FlexToken: Strip HMAC, recompute Pin B with tick salt
- FC_FLOW FlexToken → PEU FlexToken: Verify Pin B, wrap in HMAC-SHA256
- Timestamp conversion: ms ↔ ns
- Tick salt generation/validation
- Sector/stack mapping: Room ID ↔ sector_id + stack_id

**Risk:** Adds complexity, latency, new attack surface. **Not recommended** unless interop mandatory.

---

## 3. VERSION STRATEGY FOR PEU FLEX

### 3.1 Current State: v1 (Implicit)

| Attribute | Value |
|-----------|-------|
| **Version** | Implicit v1 (no version field) |
| **Struct** | `mesh::FlexToken` (94 bytes) |
| **Crypto** | HMAC-SHA256 keyed |
| **TTL** | 30s fixed |
| **Timestamp** | ms since epoch |
| **Verification** | Two-factor (factor_one + factor_two) |

### 3.2 Proposed v2: Enhanced Security

| Enhancement | Description |
|-------------|-------------|
| **Explicit Version Field** | `uint8_t version = 2` in FlexToken |
| **Tick Salt** | 16-byte self-destructing salt (like FC_FLOW) |
| **Configurable TTL** | Per-room or per-mission TTL |
| **Algorithm Agility** | `uint8_t algo_id` for future crypto migration |
| **Explicit Expiry** | `expires_at` already present |
| **Nonce/Replay Protection** | `uint64_t nonce` for replay detection |

**Proposed v2 Struct:**
```cpp
struct FlexToken_v2 {
    uint8_t   version = 2;
    uint8_t   source_room;
    uint8_t   target_room;
    int64_t   issued_at;
    int64_t   expires_at;
    TokenHash token_hash;
    uint8_t   algo_id;        // 1 = HMAC-SHA256, 2 = future
    uint64_t  nonce;          // Replay protection
    uint8_t   tick_salt[16];  // Self-destructing salt
    bool      factor_one;     // Source room vouched
    mutable bool factor_two;  // HMAC verified
};
```

### 3.3 Migration Strategy

| Phase | Action | Timeline |
|-------|--------|----------|
| **Phase 1** | Add version field to `FlexToken`; TokenEngine v2 mint/verify | Week 1-2 |
| **Phase 2** | Deploy v2 TokenEngine; dual mint v1+v2 for transition | Week 2-3 |
| **Phase 3** | Deprecate v1; all rooms use v2 | Week 3-4 |
| **Phase 4** | Remove v1 code; v2 becomes canonical | Week 5 |

---

## 4. FC_FLOW FLEX VERSIONING

### 4.1 Current: Single Version (Implicit)

| Attribute | Value |
|-----------|-------|
| **Struct** | `fc_flow::coin::FlexToken` (48 bytes, alignas 8) |
| **Crypto** | SHA-256 unkeyed |
| **Tick Salt** | 16-byte self-destructing |
| **TTL** | Configurable (default 500ms) |

### 4.2 Proposed Versioning

| Version | Changes |
|---------|---------|
| **v1 (Current)** | Implicit, current struct |
| **v2 (Proposed)** | Explicit `version` field, algorithm agility, extended sector/stack |

---

## 5. CROSS-DIVISION COMPATIBILITY MATRIX

| Scenario | PEU FLEX v1 | PEU FLEX v2 (Proposed) | FC_FLOW FLEX (Pin B) |
|----------|-------------|------------------------|----------------------|
| **PEU Mesh Room-to-Room** | ✅ Native | ✅ Native | ❌ Incompatible |
| **FC_FLOW Figure-8 Cycles** | ❌ Incompatible | ❌ Incompatible | ✅ Native |
| **PEU ↔ FC_FLOW Bridge** | ❌ Incompatible | ❌ Incompatible (needs adapter) | ✅ Native |
| **LawGic Validation** | ✅ Native | ✅ Native (v2) | ❌ Incompatible |
| **PredatorGate Enforcement** | ✅ Native | ✅ Native (v2) | ❌ Incompatible |
| **Room 0 TOTP Issuance** | ✅ Post-ruling | ✅ Post-ruling | N/A |

**Conclusion:** No cross-compatibility without adapter. Keep separated.

---

## 6. UNDISPUTED COIN (Pin A) VERSIONING

| Implementation | Version | Protocol | Status |
|----------------|---------|----------|--------|
| **PEU UndisputedCoinState** | v1 (implicit) | HMAC-SHA256 keyed | Active |
| **FC_FLOW UndisputedCoin (Pin A)** | v1 (implicit) | HMAC-SHA256 keyed | Active |
| **Compatibility** | ❌ Structs differ | ❌ Different fields | Separate |

**Note:** Both are HMAC-SHA256 keyed but struct layouts differ. No cross-compatibility.

---

## 6. DIVISION BOUNDARY ENFORCEMENT

### 6.1 Compile-Time Enforcement

```cpp
// In PEU code: only PEU FLEX types visible
namespace mesh {
    using FlexToken = FlexToken_v1;  // or v2
    // No FC_FLOW types visible
}

// In FC_FLOW code: only FC_FLOW FLEX types visible
namespace fc_flow::coin {
    using FlexToken = FlexToken;  // Pin B
    // No PEU types visible
}
```

### 6.2 Runtime Boundary Checks

```cpp
// TokenEngine::verify_flex() - PEU only
bool TokenEngine::verify_flex(const FlexToken& token, int64_t now) {
    static_assert(sizeof(FlexToken) == 94, "PEU FLEX only");
    // ... HMAC-SHA256 verification
}

// fc_flow::coin::verify_flex() - FC_FLOW only
std::expected<void, FlexError> verify_flex(const FlexToken& token, ...) {
    static_assert(sizeof(FlexToken) == 48, "FC_FLOW FLEX only");
    // ... SHA-256 verification
}
```

---

## 7. MIGRATION ROADMAP

### 7.1 If Proposal A (Separation) — Immediate

| Action | Timeline |
|--------|----------|
| Document PEU FLEX as Division 1 | Week 1 |
| Document FC_FLOW FLEX as Division 2 | Week 1 |
| Add compile-time boundary enforcement | Week 1 |
| Update documentation | Week 1 |
| No code changes needed (already separated) | — |

### 7.2 If Proposal B (Versioning) — 4-5 Weeks

| Phase | Tasks | Duration |
|-------|-------|----------|
| Phase 1: v2 Struct + TokenEngine v2 | Add version field, tick salt, nonce, algo_id | 2 weeks |
| Phase 2: Dual Mint | TokenEngine mints v1+v2 during transition | 1 week |
| Phase 3: Deprecate v1 | Remove v1 code, v2 canonical | 1 week |
| Phase 4: Testing | Full regression suite | 1 week |

### 7.3 If Proposal C (Adapter) — 3-4 Weeks (Only If Required)

| Phase | Tasks |
|-------|-------|
| Phase 1 | Design adapter protocol, message formats |
| Phase 2 | Implement adapter (C++ or Python) |
| Phase 2 | Integrate at PEU/FC_FLOW boundary |
| Phase 3 | End-to-end testing |

---

## 8. RECOMMENDATION SUMMARY

### 8.1 Primary Recommendation: **Proposal A — Contextual Separation**

**Rationale:**
- ✅ Zero code changes required (already separated)
- ✅ Zero runtime overhead
- ✅ Zero attack surface increase
- ✅ Respects distinct architectural contexts
- ✅ No version migration risk
- ✅ Clear ownership boundaries

**Implementation:** Document the separation; enforce compile-time boundaries; update documentation.

---

### 8.2 Conditional: **Proposal B (Versioning) — Only If PEU Must Support Both**

**Trigger:** If PEU must interoperate with FC_FLOW systems directly.

**Cost:** 4-5 weeks development, migration risk, testing burden.

---

### 8.3 Reject: **Proposal C (Adapter)**

**Rationale:** Adds complexity, latency, attack surface. Only if business requirement mandates real-time PEU↔FC_FLOW interop.

---

## 9. DECISION REGISTER

| Decision | Status | Required By |
|----------|--------|-------------|
| **Adopt Proposal A (Separation)** | ✅ RECOMMENDED | Founder |
| **Adopt Proposal B (Versioning)** | ❌ NOT RECOMMENDED | Founder (if interop needed) |
| **Adopt Proposal C (Adapter)** | ❌ REJECTED | Founder |
| **PEU FLEX v2 Development** | ⏸ DEFERRED | Founder (if B chosen) |
| **FC_FLOW FLEX v2** | ⏸ DEFERRED | Founder (if B chosen) |
| **Cross-Division Adapter** | ❌ REJECTED | Founder |

---

## 10. CONFIDENCE ASSESSMENT

| Finding | Confidence | Evidence |
|---------|------------|----------|
| Two distinct FLEX implementations | CONFIRMED | Source code in AI-FlowStation vs FC_FLOW- |
| PEU FLEX = HMAC-SHA256 keyed | CONFIRMED | `token.cpp` lines 114-118 |
| FC_FLOW FLEX = SHA-256 unkeyed | CONFIRMED | `flex_token.cpp` line 119 |
| Structurally incompatible | CONFIRMED | 94 vs 48 bytes, different fields |
| Different TTL models | CONFIRMED | 30s fixed vs 500ms configurable |
| Different verification models | CONFIRMED | Two-factor vs single Pin B |
| No current cross-usage | CONFIRMED | No cross-repo includes |
| Proposal A requires no code changes | CONFIRMED | Already separated by repo |

---

**Report Generated:** 2026-12-13  
**Mission:** PEU-FLEX-ARCH-ARCHAEOLOGY-001  
**Authority:** Founder — Sole Final Decision-Maker