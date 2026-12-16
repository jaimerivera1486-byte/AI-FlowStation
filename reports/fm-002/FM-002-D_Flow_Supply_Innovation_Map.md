# FM-002-D: Flow Supply Innovation Map

**Mission**: FM-DEMON-002 — SPECULATIVE TECHNOLOGY RESEARCH & INNOVATION  
**Project**: FLOW-MISSION  
**Research Subject**: Flow Supply / Ecosystem Reactive Mesh (ERM)  
**Report**: FM-002-D — Flow Supply Innovation Map  
**Research Mode**: OPEN SCIENTIFIC INVESTIGATION — READ-ONLY  
**Authority**: Founder / Sole Final Decision Authority  
**Date**: 2026-12-14  

---

## 1. EXECUTIVE SUMMARY

This report maps technology opportunities for the ERM (Ecosystem Reactive Mesh) — the "Fuel Supply" / "Flow Supply" component of Sovereign PEU. The ERM is the evidence arbitration and outcome management system: warrant store, Green Light store, incident tracking, watchlist, replay cache, and rate limiter.

Current state: ERM is implemented with fixed-size arrays (64 warrants, 32 Green Lights, 128 incidents, 64 watchlist), HMAC-SHA256 validation, replay cache (10k entries, 1hr TTL), and rate limiter (100/60s). When arrays are full, new entries are rejected (no eviction policy).

**Key finding:** The ERM is a fixed-capacity store with no adaptive eviction, no predictive prefetching, no cross-room state synchronization, and no evidence continuation across restarts. Multiple evidence-based improvement paths exist, ranging from cache replacement policies to predictive prefetching to Processing-in-Memory principles.

---

## 2. INNOVATION OPPORTUNITY MAP

| Opp ID | Opportunity | Evidence Base | Implementation Effort | Expected Benefit | Priority |
|--------|-------------|---------------|----------------------|------------------|----------|
| FSP-01 | Implement ARC/LIRS cache replacement for ERM stores | ARC (IEEE Computer 2004), LIRS (SIGMETRICS 2002) | Medium | Better hit rates under memory pressure | P1 |
| OPP-02 | Implement eviction policy for full arrays (warrants/GLs/incidents) | LRU, LRU-2, 2Q, ARC | Medium | Graceful degradation under load | P1 |
| OPP-03 | Implement predictive prefetching of warrant/GL lookups | Temporal Streaming (ISCA 2005), SARC (USENIX FAST 2005) | Medium-High | Reduced latency for warrant/GL checks | P1 |
| OPP-04 | Implement working-set management for room states | Working-set theory, adaptive cache sizing | Medium | Better memory utilization under load | P2 |
| OPP-05 | Implement Processing-in-Memory principles for ERM queries | PIM (Samsung HBM-PIM, UPMEM, T-PIM) | High | Reduce data movement for ERM queries | P2 |
| OPP-06 | Implement evidence continuation across restarts | Evidence Continuity (W3-A), hash chain | Medium | Crash recovery for ERM state | P1 |
| OPP-07 | Implement rate limiter adaptation based on load | Adaptive algorithms, control theory | Medium | Better rate limiting under variable load | P2 |
| OPP-08 | Implement cross-room state synchronization (ERM ↔ Room 0 ↔ LawGic) | UnixRelay HMAC, existing ERM methods | Medium | Consistent cross-room state | P1 |
| OPP-09 | Implement priority-based warrant/GL eviction | ARC/LIRS with priority classes | Medium | Critical warrants preserved under pressure | P2 |
| OPP-10 | Implement synthetic failure testing for ERM | W3-D synthetic failure framework | Low | Verify ERM behavior under stress | P0 |

---

## 3. DETAILED OPPORTUNITY ANALYSIS

### FSP-01: Implement ARC/LIRS Cache Replacement for ERM Stores

**Evidence Base:** ARC (Megiddo & Modha, IEEE Computer 2004), LIRS (Jiang & Zhang, SIGMETRICS 2002), DLIRS, SHARC.

**Current State:** ERM uses fixed-size arrays (`warrants_[64]`, `greenlights_[32]`, `incidents_[128]`, `watchlist_[64]`). When full, `receive_warrant()`/`receive_green_light()`/`detect()` return false (no eviction).

**Implementation:**
- Replace fixed arrays with ARC-managed caches for warrants and Green Lights
- ARC maintains L1 (recent) and L2 (frequent) lists, adaptively balances size
- On cache miss and full: evict from appropriate list based on adaptive size
- LIRS alternative: use Inter-Reference Recency (IRR) instead of pure recency

**Effort:** Medium (3-5 days)

**Benefit:** Better cache hit rates under memory pressure; graceful degradation when warrants/GLs exceed capacity.

**Evidence:** ARC (IEEE Computer 2004), LIRS (SIGMETRICS 2002), DLIRS, SHARC (Middleware 2021)

---

### OPP-02: Implement Eviction Policy for Full Arrays

**Evidence Base:** LRU, LRU-2, 2Q, ARC cache replacement literature.

**Current State:** When warrants_ array is full (64 entries), `receive_warrant()` returns false without evicting. Same for Green Lights (32), Incidents (128), Watchlist (64).

**Implementation:**
- Implement LRU or LRU-2 eviction for each array
- When full and new item arrives: evict least-recently-used entry, insert new one
- For warrants: consider warrant expiration time as eviction priority (expire soonest first)
- For Green Lights: consider Green Light expiration + execution status

**Effort:** Medium (2-4 days)

**Benefit:** Graceful degradation under load instead of hard rejection.

**Evidence:** LRU, LRU-2, 2Q, ARC cache replacement literature

---

### OPP-03: Implement Predictive Prefetching of Warrant/GL Lookups

**Evidence Base:** Temporal Streaming (ISCA 2005), SARC (USENIX FAST 2005), temporal address correlation + stream locality.

**Implementation:**
- Track cross-room warrant/GL query patterns: which rooms query which targets, in what order
- When Room 3 queries warrant for target X, predict Room 4 will query same target soon
- Prefetch warrant/GL data into room-local cache before Room 4 requests
- Use Coherence Miss Order Buffer (CMOB) concept: record order of warrant/GL misses; when stream detected, prefetch

**Effort:** Medium-High (1-2 weeks)

**Benefit:** Reduced latency for warrant/GL checks. Most beneficial for rooms with predictable query patterns (e.g., Room 3 frequently checks warrants that Room 4 also checks).

**Evidence:** Temporal Streaming (ISCA 2005), SARC (USENIX FAST 2005)

---

### OPP-04: Implement Working-Set Management for Room States

**Evidence Base:** Working-set theory (Denning), adaptive cache sizing (ARC/DLIRS), predictive working sets (parzen windows).

**Implementation:**
- Track which rooms are "active" (recently issued warrants, had incidents, sent alarms)
- Maintain working set of active rooms; evict inactive room states from ERM
- Use Parzen window density estimation to predict which rooms will be active soon
- Adjust working set size based on available memory

**Effort:** Medium (3-5 days)

**Benefit:** Better memory utilization under load; active rooms get priority for ERM resources.

**Evidence:** Working-set theory, adaptive cache sizing (ARC/DLIRS), predictive working sets (Parzen windows)

---

### OPP-05: Implement Processing-in-Memory Principles for ERM Queries

**Evidence Base:** PIM (Samsung HBM-PIM, UPMEM, T-PIM), compute near data.

**Implementation:**
- Concept: Instead of copying warrant/GL data from ERM to requester for validation, bring the validation logic to the ERM data
- In C++ terms: instead of `erm_->has_warrant(target_id)` copying data out, run the validation logic inside the ERM process and return only boolean result
- More ambitious: in-memory compute for common queries (warrant check, GL check, incident count)

**Effort:** High (2-3 weeks)

**Benefit:** Reduces data movement between ERM store and requester. For frequent warrant/GL checks, this reduces IPC overhead and memory copies.

**Evidence:** PIM literature (Samsung HBM-PIM 2021, UPMEM, T-PIM)

**Note:** On a single machine (Android), this is implemented as "co-located computation" — run validation logic in the same process as ERM, avoid data copying. True PIM requires hardware support not available here.

---

### OPP-06: Implement Evidence Continuity Across Restarts

**Evidence Base:** Evidence Continuity Engine (W3-A `evidence_continuity.cpp`), hash chain, crash recovery (W3-B `recovery_lifecycle.cpp`).

**Implementation:**
- Persist ERM warrants, Green Lights, incidents to disk periodically (WAL or snapshot)
- On restart: load persisted state, replay events from evidence log
- Hash-chain evidence records for tamper detection
- Quarantine unresolvable states (Recovery Lifecycle QUARANTINED state)

**Effort:** Medium (3-5 days)

**Benefit:** Crash recovery for ERM state. System can resume from last consistent state after crash/power loss without losing warrants/GLs.

**Evidence:** `evidence_continuity.cpp` (W3-A), `recovery_lifecycle.cpp` (W3-B)

---

### OPP-07: Implement Rate Limiter Adaptation Based on Load

**Evidence Base:** Adaptive algorithms, control theory for resource management.

**Current State:** `detect_rate_limiter_` uses fixed config `{100, 60s}` (100 events per 60 seconds).

**Implementation:**
- Monitor detection rate per room; adapt rate limit based on current load
- High-load rooms: higher rate limit (more events allowed)
- Low-load rooms: lower rate limit (stricter)
- Use adaptive algorithm (similar to adaptive cache sizing in ARC/DLIRS)

**Effort:** Medium (2-3 days)

**Benefit:** Rate limiting adapts to actual load; high-activity rooms aren't artificially throttled; low-activity rooms are protected from spam.

**Evidence:** Adaptive algorithms literature, adaptive cache sizing (ARC/DLIRS)

---

### OPP-08: Implement Cross-Room State Synchronization (ERM ↔ Room 0 ↔ LawGic)

**Evidence Base:** UnixRelay HMAC (existing), `erm.cpp` `command_room()` (Room Zero only), `push_update()` / `receive_update()` (Room Zero evolution push).

**Implementation:**
- Room 0 (Apex Predator) pushes state updates to ERM rooms via `push_update()`
- Rooms receive via `receive_update()` and verify HMAC
- Rooms push warrant/GL copies to Room 0 via `receive_warrant_copy()` / `receive_gl_copy()`
- Both sides maintain consistent view of warrants, GLs, incidents

**Effort:** Medium (3-5 days)

**Benefit:** Consistent cross-room state. Room 0 has accurate view of ERM warrants/GLs; ERM rooms have accurate view of Room 0's status board.

**Evidence:** `erm.cpp` `command_room()`, `push_update()`, `receive_update()`, `receive_warrant_copy()`, `receive_gl_copy()`

---

### OPP-09: Implement Priority-Based Warrant/GL Eviction

**Evidence Base:** ARC/LIRS with priority classes, priority-based cache eviction.

**Implementation:**
- Assign priority to warrants: federal warrants (Room 0) > ordinary warrants > watchlist entries
- When evicting from warrant cache: evict lowest priority first
- Within same priority: LRU eviction
- Green Lights: active GLs > executed GLs > expired GLs

**Effort:** Medium (3-5 days)

**Benefit:** Critical warrants (federal, high-threat) preserved under memory pressure; less important warrants evicted first.

**Evidence:** ARC/LIRS with priority classes

---

### OPP-10: Implement Synthetic Failure Testing for ERM

**Evidence Base:** W3-D `synthetic_failure_framework.cpp`, `test_synthetic_failure.cpp`.

**Implementation:**
- Inject synthetic failures into ERM: warrant store full, Green Light store full, ERM unreachable, HMAC key corrupted, replay cache full
- Test Buzzkill fail-closed behavior when ERM unavailable
- Test LawGic behavior when ERM rejects warrants
- Test automatic recovery when ERM returns

**Effort:** Low (1-2 days)

**Benefit:** Verify ERM behavior under stress; identify failure modes before production.

**Evidence:** `synthetic_failure_framework.cpp` (W3-D), `test_synthetic_failure.cpp`

---

## 5. OPPORTUNITY PRIORITY MATRIX

| Priority | Opp IDs | Total Effort | Expected Impact |
|----------|---------|--------------|-----------------|
| P0 (Immediate) | OPP-10 | 1-2 days | Failure injection testing, identify ERM weaknesses |
| P1 (High) | OPP-01, OPP-02, OPP-03, OPP-08, OPP-11 | 1-2 weeks each | Cache replacement, eviction, prefetching, cross-room sync, War Mode |
| P2 (Medium) | OPP-04, OPP-05, OPP-06, OPP-07, OPP-08, OPP-09 | 2-5 days each | Working-set, PIM principles, crash recovery, rate adaptation, priority eviction |

---

## 6. IMPLEMENTATION SEQUENCE RECOMMENDATION

**Recommended order:**

1. **OPP-10** (Synthetic failure testing) — Establish failure mode baseline before changes
2. **OPP-02** (Eviction policy) — Prevent hard failures when stores full
3. **OPP-01** (ARC/LIRS cache replacement) — Better cache utilization
4. **OPP-03** (Predictive prefetching) — Reduce warrant/GL lookup latency
5. **OPP-09** (Cross-room sync) — Consistent cross-room state
6. **OPP-06** (Evidence continuity) — Crash recovery
7. **OPP-07** (Rate limiter adaptation) — Better rate limiting under variable load
8. **OPP-08** (Priority eviction) — Critical warrants preserved under pressure
9. **OPP-04** (Working-set management) — Better memory utilization
10. **OPP-05** (PIM principles) — Highest effort, highest complexity, do last

---

## 6. INNOVATION OPPORTUNITIES BEYOND EXISTING CODE

### Opportunity: Distributed ERM Across Rooms

**Concept:** Instead of single ERM in Room 0, each room maintains local ERM cache with eventual consistency via UnixRelay. Warrants/GLs issued by LawGic broadcast to all rooms; each room caches locally.

**Evidence:** Distributed cache literature, UnixRelay HMAC for authentication.

**Benefit:** Reduce cross-room IPC for warrant/GL checks; rooms can validate locally.

**Risk:** Consistency challenges; stale warrants/GLs; conflict resolution.

**Effort:** High (2-3 weeks)

### Opportunity: Evidence Continuation Hash Chain

**Concept:** Each ERM event (warrant issued, GL issued, incident detected, enforcement executed) forms a hash chain. Each event's hash includes previous event's hash. Tamper-evident audit trail.

**Evidence:** `evidence_continuity.cpp` (W3-A), HMAC-SHA256 (existing).

**Effort:** Medium (3-5 days)

**Benefit:** Tamper-evident audit trail for all ERM events. Critical for accountability.

**Effort:** Medium (3-5 days)

### Opportunity: Predictive Warrant Expiration

**Evidence:** Predictive analytics, survival analysis.

**Concept:** Predict when a warrant/GL will expire based on usage pattern; proactively notify LawGic to renew or reissue before expiry.

**Effort:** Medium-High (1-2 weeks)

**Benefit:** Prevent warrant/GL expiration gaps; continuous enforcement coverage.

**Effort:** Medium-High (1-2 weeks)

---

## 6. SOURCE EVIDENCE INDEX

| Ref | File | Repository | Commit |
|-----|------|------------|--------|
| R-01 | `src/peu/src/burners/erm.cpp/hpp` | AI-FlowStation | `9f0d98f` |
| R-02 | `src/peu/src/burners/buzzkill.cpp/hpp` | AI-FlowStation | `9f0d98f` |
| R-03 | `src/peu/src/relay/unix_relay.cpp/hpp` | AI-FlowStation | `9f0d98f` |
| R-04 | `src/peu/src/rooms/room2_lawgic/room_core.cpp` | AI-FlowStation | `9f0d98f` |
| R-05 | `src/peu/src/tecuani/tecuani_coordinator.cpp/hpp` | AI-FlowStation | `9f0d98f` |
| R-06 | `src/peu/src/w4_w3/evidence_continuity.cpp/hpp` | AI-FlowStation | `9f0d98f` |
| R-07 | `src/peu/src/w4_w3/recovery_lifecycle.cpp/hpp` | AI-FlowStation | `9f0d98f` |
| R-08 | `src/peu/src/w4_w3/synthetic_failure_framework.cpp/hpp` | AI-FlowStation | `9f0d98f` |
| R-09 | `src/peu/src/w4_w3/independent_assurance.cpp/hpp` | AI-FlowStation | `9f0d98f` |
| R-10 | `FM-002-A_Literature_Review.md` | AI-FlowStation reports/fm-002 | Current |
| R-11 | `FM-002-B_Scientific_Interpretation.md` | AI-FlowStation reports/fm-002 | Current |
| R-12 | `FM-002-C_8CV_Opportunity_Map.md` | AI-FlowStation reports/fm-002 | Current |

---

**End of Report FM-002-D — Flow Supply Innovation Map**

**10 opportunities identified for ERM/Flow Supply. P0 (synthetic failure testing) is immediate. P1 includes ARC/LIRS cache replacement, eviction policy, predictive prefetching, cross-room sync, crash recovery. P2 includes working-set management, PIM principles, rate adaptation, priority eviction.**

**Next: FM-002-E — At Least Three Competing Architecture Proposals**