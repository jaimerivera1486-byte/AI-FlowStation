# OPEN_DECISIONS.md

**Mission:** AIZQUAD-FLOWSTATION-PREBUILD-LB-001  
**Date:** 2026-12-13  
**Authority:** Founder — Sole Final Decision-Maker  

---

## 1. DECISION REGISTER OVERVIEW

| ID | Decision | Status | Urgency | Blocking |
|----|----------|--------|---------|----------|
| DEC-001 | FCFlowCore Fate | ⏳ PENDING | HIGH | Architecture cleanup |
| DEC-002 | ERM Scoring Authority | ⏳ PENDING | HIGH | Evidence pipeline |
| DEC-003 | Python Judge → Secretary Rebuild | ⏳ PENDING | CRITICAL | All integration |
| DEC-004 | FCFlowCore Authority Fate | ⏳ PENDING | HIGH | Architecture cleanup |
| DEC-005 | FLEX Division Strategy | ⏳ PENDING | HIGH | Architecture boundary |
| DEC-006 | FLEX Versioning Strategy | 🔄 DEFERRED | MEDIUM | If unification needed |
| DEC-007 | ERM Scoring Authority | ⏳ PENDING | HIGH | Evidence pipeline |
| DEC-008 | Python Judge → Secretary Approval | ⏳ PENDING | CRITICAL | All integration |
| DEC-009 | FCFlowCore Authority Fate | ⏳ PENDING | HIGH | Architecture cleanup |
| DEC-009 | ERM Scoring Authority | ⏳ PENDING | HIGH | Evidence pipeline |
| DEC-010 | Secretary Persistence Model | ⏳ PENDING | MEDIUM | Delivery tracking |
| DEC-011 | Room Registration Protocol | ⏳ PENDING | MEDIUM | Communication topology |
| DEC-012 | ScrambleBoot Key Sync | ⏳ PENDING | MEDIUM | Key management |
| DEC-013 | Secretary Scope | ⏳ PENDING | MEDIUM | Implementation scope |
| DEC-014 | Room Registration Protocol | ⏳ PENDING | MEDIUM | Communication topology |
| DEC-015 | ScrambleBoot ↔ Room0 Sync | ⏳ PENDING | MEDIUM | Key management |

---

## 2. DETAILED DECISION SPECIFICATIONS

---

### DEC-001: FCFlowCore Fate
**Status:** ⏳ PENDING  
**Urgency:** HIGH  
**Blocking:** Architecture cleanup, authority clarification

**Context:** FCFlowCore runs autonomous token cycles with `room2_fuse()` and `room3_decide()` methods that perform judgment-like functions. LawGic owns the FCFlowCore instance but doesn't control its internal decisions.

**Options:**
| Option | Description | Pros | Cons |
|--------|-------------|------|------|
| **A: REMOVE** | Remove FCFlowCore entirely; LawGic handles all token logic | Simplifies architecture; removes competing authority; loses figure-8 topology | Loses figure-8 token routing; major refactor |
| **B: REPURPOSE (RECOMMENDED)** | Restrict FCFlowCore to pure token routing; remove `room2_fuse()`, `room3_decide()` | Preserves figure-8 topology; removes competing judgment; minimal code change | Requires audit of all FCFlowCore call sites |
| **C: KEEP WITH DEFINED BOUNDARY** | Keep FCFlowCore but explicitly document: "FCFlowCore routes tokens only; LawGic makes all judgments" | Preserves topology; clear boundary | Requires strict code audit; risk of drift |
| **D: REPURPOSE AS SECRETARY HELPER** | FCFlowCore becomes Secretary's routing engine for distribution | Aligns with Secretary architecture; new role | New design; untested |

**Evidence:**
- `FCFlowCore::room2_fuse(const FlexToken&, const FlexToken&)` — fuses two tokens (judgment-like)
- `FCFlowCore::room3_decide(const FlexToken&, uint32_t energy)` — decides on fused token (judgment-like)
- `FCFlowCore::run_cycle()` runs autonomous mint/fuse/decide cycles
- LawGic owns FCFlowCore instance but doesn't control its decisions

**Recommendation:** **Option B (REPURPOSE)** — Restrict to token routing only; remove judgment methods.

**Founder Decision:** ⏳ **PENDING** — [ ] A [ ] B [ ] C [ ] D [ ] Custom

---

### DEC-002: ERM Scoring Authority
**Status:** ⏳ PENDING  
**Urgency:** HIGH  
**Blocking:** Evidence pipeline, authority clarity

**Context:** Evidence scoring currently split between LawGic (threat scoring) and Python ERM (`erm_server.py` independent scoring with hardcoded weights).

**Options:**
| Option | Description | Impact |
|--------|-------------|--------|
| **A: LAWGIC ONLY (RECOMMENDED)** | LawGic sole evidence scorer; Python ERM becomes pure relay | ✅ Restores LawGic sole Judge; removes duplicate authority; simpler |
| **B: PYTHON ASSISTED** | LawGic requests Python ERM scoring; LawGic makes final decision | Partial delegation; Python still scores |
| **C: SPLIT** | LawGic scores threats; Python ERM scores evidence patterns | Dual authority; complex; violates sole Judge |

**Evidence:**
- `LawGic::update_threat_score()`, `add_court_points()` — threat scoring
- `ERMBridge::score_with_erm()` → Python ERM → `ErmServer::_score_evidence()` — independent scoring
- `ErmServer::_score_evidence()` uses hardcoded `EVIDENCE_WEIGHTS` and decides `passed = score >= 0.75`

**Recommendation:** **Option A (LAWGIC ONLY)** — Restores LawGic sole Judge principle; removes duplicate authority.

**Founder Decision:** ⏳ **PENDING** — [ ] A [ ] B [ ] C [ ] Custom

---

### DEC-003: Python Judge → Secretary Rebuild
**Status:** ⏳ PENDING  
**Urgency:** CRITICAL  
**Blocking:** All integration, authority model

**Context:** Python `judge_server.py` implements independent judgment authority (validates tokens, decides `factors_complete`, issues rulings). Must be rebuilt as Secretary/Recorder/Distribution Hub.

**Required Changes to `judge_server.py`:**

| Current (Judge) | Target (Secretary) |
|-----------------|-------------------|
| Validates tokens independently (`_validate_token()`) | Receives LawGic's pre-validated decisions |
| Decides `factors_complete` (judgment) | Records LawGic's decisions |
| Issues `ruling_id`, `signature` (authority) | Records LawGic's `ruling_id`, `signature` |
| Returns GRANTED/DENIED (judgment) | Distributes LawGic's GL/Warrant |
| Signs rulings with `SECRET_KEY` | Records LawGic's Ed25519 signatures |
| No delivery tracking | Tracks `DELIVERY_ACK`, retries |

**Required New Handlers:**
- `GREEN_LIGHT_NOTIFICATION` / `WARRANT_NOTIFICATION` / `ALARM_NOTIFICATION` — receive from LawGic
- `ROOM_REGISTER` / `ROOM_HEARTBEAT` / `DELIVERY_ACK` — room communication
- Append-only HMAC log for all records
- Distribution logic with `DELIVERY_ACK` tracking
- Room registration endpoint

**Effort Estimate:** 2-3 days development + 1 day testing

**Recommendation:** **APPROVE REBUILD** — Mandatory for architectural integrity.

**Founder Decision:** ⏳ **PENDING** — [ ] APPROVE REBUILD [ ] REJECT [ ] MODIFY SCOPE

---

### DEC-004: FCFlowCore Authority Fate
**Status:** ⏳ PENDING  
**Urgency:** HIGH  
**Blocking:** Architecture cleanup

**Context:** Same as DEC-001 (FCFlowCore authority). This is a duplicate entry for emphasis.

**Options:** Same as DEC-001.

**Recommendation:** **Option B (REPURPOSE)** — Restrict to token routing only; remove `room2_fuse()`, `room3_decide()`.

**Founder Decision:** ⏳ **PENDING** — [ ] A [ ] B [ ] C [ ] D [ ] Custom

---

### DEC-005: FLEX Division Strategy
**Status:** ⏳ PENDING  
**Urgency:** HIGH  
**Blocking:** Architecture boundary definition

**Context:** Two fundamentally incompatible FLEX implementations exist:
- **PEU FLEX:** HMAC-SHA256 keyed, 94 bytes, 30s TTL, two-factor validation
- **FC_FLOW FLEX (Pin B):** SHA-256 unkeyed, 48 bytes, 500ms TTL, single Pin B

**Options:**
| Option | Description | Impact |
|--------|-------------|--------|
| **A: CONTEXTUAL SEPARATION (RECOMMENDED)** | Keep separate; PEU FLEX in PEU, FC_FLOW FLEX in FC_FLOW; compile-time boundaries | ✅ Zero code changes; ✅ Zero risk; ✅ Clear ownership |
| **B: VERSIONED UNIFICATION** | Create PEU FLEX v2 supporting both protocols; version negotiation | 4-5 weeks dev; migration risk; testing burden |
| **C: ADAPTER LAYER** | Runtime protocol translator at PEU/FC_FLOW boundary | Adds complexity, latency, attack surface |

**Recommendation:** **Option A (CONTEXTUAL SEPARATION)** — Zero code changes, zero risk, clear ownership.

**Founder Decision:** ⏳ **PENDING** — [ ] A [ ] B [ ] C [ ] Custom

---

### DEC-006: FLEX Versioning Strategy
**Status:** 🔄 **DEFERRED** (Depends on DEC-005)  
**Urgency:** MEDIUM  
**Trigger:** Only if DEC-005 chooses unification (Option B)

**Context:** If PEU must support both protocols, versioning required.

**Options:**
| Option | Description |
|--------|-------------|
| **A: Explicit Version Field** | Add `uint8_t version` to `FlexToken`; TokenEngine v2 supports v1+v2 |
| **B: Separate Types** | `FlexToken_v1`, `FlexToken_v2` distinct types |
| **C: Protocol Adapter** | Runtime protocol translator at boundary |

**Recommendation:** **DEFERRED** — Only if DEC-005 chooses unification.

**Founder Decision:** 🔄 **DEFERRED** — [ ] Will decide if needed

---

### DEC-007: ERM Scoring Authority
**Status:** ⏳ PENDING  
**Urgency:** HIGH  
**Blocking:** Evidence pipeline, authority clarity

**Context:** Same as DEC-002 (ERM Scoring Authority). Duplicate for emphasis.

**Options:** Same as DEC-002.

**Recommendation:** **Option A (LAWGIC ONLY)** — LawGic sole evidence scorer.

**Founder Decision:** ⏳ **PENDING** — [ ] A [ ] B [ ] C [ ] Custom

---

### DEC-008: Python Judge → Secretary Rebuild Approval
**Status:** ⏳ PENDING  
**Urgency:** CRITICAL  
**Blocking:** All integration, authority model

**Context:** Same as DEC-003. Explicit approval required for rebuild.

**Approval Required For:**
- [ ] Remove all judgment logic (`_validate_token`, `_sign_ruling`, `factors_complete` decision)
- [ ] Add Secretary functions (record, distribute, ACK tracking, room registration)
- [ ] Rebuild `erm_server.py` as Evidence Relay (forward to LawGic, relay decisions)
- [ ] Update `run_servers.py` to start Secretary + ERM Relay
- [ ] Update `test_python_servers.py` for Secretary tests

**Effort:** 2-3 days development + 1 day testing

**Founder Decision:** ⏳ **PENDING** — [ ] APPROVE REBUILD [ ] REJECT [ ] MODIFY SCOPE

---

### DEC-009: ERM Scoring Authority
**Status:** ⏳ PENDING  
**Urgency:** HIGH  
**Blocking:** Evidence pipeline, authority clarity

**Context:** Duplicate of DEC-002/DEC-007 for emphasis.

**Options:** Same as DEC-002.

**Recommendation:** **Option A (LAWGIC ONLY)** — Restores LawGic sole Judge principle.

**Founder Decision:** ⏳ **PENDING** — [ ] A [ ] B [ ] C [ ] Custom

---

### DEC-010: Secretary Persistence Model
**Status:** ⏳ PENDING  
**Urgency:** MEDIUM  
**Blocking:** Delivery tracking implementation

**Context:** Secretary must record all decisions, track deliveries, maintain room registry.

**Options:**
| Option | Description | Pros | Cons |
|--------|-------------|------|------|
| **A: IN-MEMORY** | Simple, fast; lost on restart | Simple, fast | Lost on restart |
| **B: FILE (Append-only HMAC)** | Tamper-evident, survives restart | Tamper-evident, survives restart | Moderate complexity |
| **C: DATABASE** | Queryable, scalable | Queryable, scalable | Overkill for current scale |

**Recommendation:** **Option B (FILE)** — Tamper-evident, survives restart, appropriate complexity.

**Founder Decision:** ⏳ **PENDING** — [ ] A [ ] B [ ] C [ ] Custom

---

### DEC-011: Room Registration Protocol
**Status:** ⏳ PENDING  
**Urgency:** MEDIUM  
**Blocking:** Communication topology

**Context:** How rooms register with Secretary for distribution tracking.

**Options:**
| Protocol | Pros | Cons |
|----------|------|------|
| **EXPLICIT** | Room sends `ROOM_REGISTER` with capabilities; Secretary acknowledges | Secure, authorized mesh | Extra round-trip |
| **IMPLICIT** | Secretary discovers rooms via heartbeat | Simpler | Less secure |

**Recommendation:** **EXPLICIT** — Security first.

**Founder Decision:** ⏳ **PENDING** — [ ] EXPLICIT [ ] IMPLICIT [ ] Custom

---

### DEC-012: ScrambleBoot Key Sync
**Status:** ⏳ PENDING  
**Urgency:** MEDIUM  
**Blocking:** Key management

**Context:** Master secret → multiple derived keys with domain separation.

**Current Derivation (sovereign_daemon.cpp):**
- KEK: `derive_kek(master, "sovereign-relay-kek", epoch=0)` → UnixRelay
- Judge HMAC: `derive_kek(master, "sovereign-judge-hmac", epoch=0)` → JudgeBridge
- TOTP Secret: `derive_kek(master, "sovereign-totp-secret", epoch=0)` → Room 0

**Decisions Needed:**
| Question | Options |
|----------|---------|
| Room 0 key rotation sync | PUSH (ScrambleBoot→Room0) / PULL (Room0→ScrambleBoot) / EVENT-DRIVEN |
| Room 0 key vault update on rotation | Auto-update / Manual / Versioned |
| Key hierarchy depth | Flat (all from master) / Hierarchical (intermediate) |

**Recommendation:** EVENT-DRIVEN push from ScrambleBoot → Room0 with versioned key vault.

**Founder Decision:** ⏳ **PENDING** — [ ] PUSH [ ] PULL [ ] EVENT-DRIVEN / [ ] AUTO [ ] MANUAL [ ] VERSIONED / [ ] FLAT [ ] HIERARCHICAL [ ] Custom

---

### DEC-013: Secretary Scope
**Status:** ⏳ PENDING  
**Urgency:** MEDIUM  
**Blocking:** Implementation scope

**Options:**
| Scope | Functions |
|-------|-----------|
| **MINIMAL** | Relay GL/Warrant/Alarm only |
| **STANDARD (RECOMMENDED)** | Relay + Record (HMAC log) + Distribute + ACK Tracking |
| **FULL** | Standard + Replay protection + Replay detection + Health monitoring + Replay |

**Recommendation:** **STANDARD** — Recording + Distribution + ACK tracking.

**Founder Decision:** ⏳ **PENDING** — [ ] MINIMAL [ ] STANDARD [ ] FULL [ ] Custom

---

### DEC-014: Room Registration Protocol
**Status:** ⏳ PENDING  
**Urgency:** MEDIUM  
**Blocking:** Communication topology

**Context:** Same as DEC-011.

**Options:**
| Protocol | Pros | Cons |
|----------|------|------|
| **EXPLICIT** | Room sends `ROOM_REGISTER` with capabilities; Secretary acknowledges | Secure, authorized mesh | Extra round-trip |
| **IMPLICIT** | Secretary discovers via heartbeat | Simpler | Less secure |

**Recommendation:** **EXPLICIT** — Security first.

**Founder Decision:** ⏳ **PENDING** — [ ] EXPLICIT [ ] IMPLICIT [ ] Custom

---

### DEC-015: ScrambleBoot ↔ Room 0 Key Sync
**Status:** ⏳ PENDING  
**Urgency:** MEDIUM  
**Blocking:** Key management

**Context:** ScrambleBoot rotates keys every 3 hours; Room 0 key vault not updated.

**Options:**
| Sync Method | Description |
|-------------|-------------|
| **PUSH** | ScrambleBoot → Room0: `room0.issue_key(new_key)` after rotation |
| **PULL** | Room0 → ScrambleBoot: `room0.request_key_rotation()` on timer |
| **EVENT-DRIVEN** | ScrambleBoot emits `KEY_ROTATED` event; Room0 subscribes |

**Recommendation:** **EVENT-DRIVEN** — Decoupled, scalable, observable.

**Founder Decision:** ⏳ **PENDING** — [ ] PUSH [ ] PULL [ ] EVENT-DRIVEN [ ] Custom

---

## 3. DECISION SUMMARY TABLE

| ID | Decision | Status | Recommendation | Blocking |
|----|----------|--------|----------------|----------|
| DEC-001 | FCFlowCore Fate | ⏳ PENDING | Option B (REPURPOSE) | Architecture |
| DEC-002 | ERM Scoring Authority | ⏳ PENDING | Option A (LAWGIC ONLY) | Evidence pipeline |
| DEC-003 | Python Judge → Secretary | ⏳ PENDING | APPROVE REBUILD | ALL integration |
| DEC-004 | FCFlowCore Authority | ⏳ PENDING | Option B (REPURPOSE) | Architecture |
| DEC-005 | FLEX Division | ⏳ PENDING | Option A (SEPARATION) | Architecture boundary |
| DEC-006 | FLEX Versioning | 🔄 DEFERRED | — | If unification |
| DEC-007 | ERM Scoring Authority | ⏳ PENDING | Option A (LAWGIC ONLY) | Evidence pipeline |
| DEC-008 | Python Judge Rebuild | ⏳ PENDING | APPROVE REBUILD | CRITICAL |
| DEC-009 | ERM Scoring Authority | ⏳ PENDING | Option A (LAWGIC ONLY) | Evidence pipeline |
| DEC-010 | Secretary Persistence | ⏳ PENDING | Option B (FILE) | Delivery tracking |
| DEC-011 | Room Registration | ⏳ PENDING | EXPLICIT | Communication |
| DEC-012 | ScrambleBoot Key Sync | ⏳ PENDING | EVENT-DRIVEN | Key management |
| DEC-013 | Secretary Scope | ⏳ PENDING | STANDARD | Implementation |
| DEC-014 | Room Registration | ⏳ PENDING | EXPLICIT | Communication |
| DEC-015 | ScrambleBoot ↔ Room0 Sync | ⏳ PENDING | EVENT-DRIVEN | Key management |

---

## 4. DECISION DEPENDENCY CHAIN

```
DEC-003 (Python Judge → Secretary)  ──► Enables DEC-010, DEC-013, DEC-014
       │
       ▼
DEC-002 (ERM Scoring) ──► DEC-004 (FCFlowCore) ──► Architecture Clean
       │
       ▼
DEC-001 (FCFlowCore) ──► DEC-005 (FLEX Division) ──► Architecture Boundary
       │
       ▼
DEC-012 (Key Sync) ──► DEC-015 (Sync Method) ──► Key Management
```

---

## 5. CRITICAL PATH

**Immediate (This Week):**
1. DEC-003 (Python Judge → Secretary) — CRITICAL
2. DEC-002/007/009 (ERM Scoring) — HIGH
3. DEC-001/004 (FCFlowCore) — HIGH
4. DEC-005 (FLEX Division) — HIGH

**Next Week:**
5. DEC-010 (Secretary Persistence) — MEDIUM
6. DEC-013 (Secretary Scope) — MEDIUM

**Following Week:**
7. DEC-011/014 (Room Registration) — MEDIUM
8. DEC-012/015 (Key Sync) — MEDIUM
9. DEC-006 (FLEX Versioning) — DEFERRED

---

## 6. FOUNDER SIGN-OFF REQUIRED

For each decision above, Founder must provide:
- [ ] Explicit approval (✅/❌/🔄)
- [ ] Rationale (if different from recommendation)
- [ ] Implementation owner (if approved)
- [ ] Timeline expectation

**Sign-off Format:**
```
DEC-XXX: [APPROVED/REJECTED/DEFERRED]
Rationale: <one sentence>
Owner: <name/role>
Timeline: <weeks/days>
```

---

**Register Generated:** 2026-12-13  
**Mission:** AIZQUAD-FLOWSTATION-PREBUILD-LB-001  
**Authority:** Founder — Sole Final Decision-Maker  
**Total Decisions:** 15 (1 Critical, 8 High, 5 Medium, 1 Deferred)