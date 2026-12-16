# FM-002-E: Three Competing Architecture Proposals

**Mission**: FM-DEMON-002 — SPECULATIVE TECHNOLOGY RESEARCH & INNOVATION  
**Project**: FLOW-MISSION  
**Research Subject**: 8CV — Eight Core Velocity + Flow Supply  
**Report**: FM-002-E — Three Competing Architecture Proposals  
**Research Mode**: OPEN SCIENTIFIC INVESTIGATION — READ-ONLY  
**Authority**: Founder / Sole Final Decision Authority  
**Date**: 2026-12-14  

---

## 1. EXECUTIVE SUMMARY

This report presents three competing architectural proposals for evolving the 8CV (Eight Core Velocity) engine and Flow Supply (ERM/Ecosystem Reactive Mesh) from their current single-threaded, fixed-capacity implementations into more sophisticated architectures. Each proposal is evaluated independently with:

- Underlying scientific principle
- Proposed architecture
- Encode/decode cycle
- Flow Supply integration
- Potential performance advantages
- Implementation complexity
- Technical limitations and failure modes
- Proposed experiments for validation/falsification

**No proposal is selected as the winner.** All three are presented as viable alternatives with different trade-offs. The Founder must decide which direction (if any) to pursue.

---

## 2. PROPOSAL A: EVENT-DRIVEN ARBITRATION ENGINE (EDAE)

### 2.1 Underlying Scientific Principle

**Event-driven architecture + synthetic event correlation.**

Instead of a fixed 0.27s tick that polls all rooms regardless of activity, the system becomes event-driven: components emit events (token issued, warrant created, threat detected, room fall detected) into an event bus, and interested components react asynchronously. This is the same principle as Unix domain sockets with epoll (already in mesh_socket.hpp) but applied at the application layer: instead of polling rooms every 270ms, rooms are notified when relevant events occur.

Scientific basis: Event-driven architecture, publish-subscribe pattern, reactive programming, actor model (Erlang/Akka), Unix domain sockets with epoll (already in mesh_socket.hpp).

### 2.2 Proposed Architecture

```
┌─────────────────────────────────────────────────────────────────┐
│                    EVENT-DRIVEN ARBITRATION ENGINE              │
├─────────────────────────────────────────────────────────────────┤
│  Event Bus (UnixRelay with topic-based subscription)            │
│  ─────────────────────────────────────────────────────────────  │
│  Topics: warrant.issued, greenlight.issued, incident.detected,  │
│          room.fall, token.expired, enforcement.executed         │
│                                                                 │
│  Subscribers:                                                   │
│  ├─ Room 0 (Apex): subscribes to all events (SOC monitoring)   │
│  ├─ Room 2 (LawGic): subscribes to incident.detected            │
│  ├─ Room 3 (Retribution): subscribes to token.expired          │
│  ├─ Buzzkill: subscribes to greenlight.issued                    │
│  └─ ERM: subscribes to all (evidence store)                     │
└─────────────────────────────────────────────────────────────────┘
```

**Components:**
- **Event Bus**: UnixRelay with topic-based publish/subscribe (extend existing UnixRelay with topic filtering)
- **Event Store**: ERM stores all events as tamper-evident records (hash chain)
- **Arbiters**: Room-specific arbiters subscribe to relevant topics and act autonomously
- **Backpressure**: If subscriber is slow, event bus applies backpressure (drop or queue with bounded size)

### 2.3 Encode/Decode Cycle

**Encode (Event Publication):**
1. Room detects event (e.g., token expiry, threat detection)
2. Room creates event envelope: `{event_type, target_id, timestamp, payload, hmac}`
3. Room computes HMAC-SHA256(KEK, header|payload) for authentication
4. Room publishes to UnixRelay topic (e.g., `token.expired`)
5. UnixRelay broadcasts to all subscribers of that topic

**Decode (Event Consumption):**
1. Subscriber receives event via UnixRelay
2. Subscriber verifies HMAC-SHA256; drops if invalid
3. Subscriber checks event timestamp against replay cache (nonce protection)
4. Subscriber processes event according to its arbitration logic
5. Subscriber may publish new events (chaining)

### 2.4 Flow Supply Integration

- ERM becomes an event subscriber: subscribes to `warrant.issued`, `greenlight.issued`, `incident.detected`
- ERM stores all events as tamper-evident records (hash chain)
- When Buzzkill requests warrant validation, ERM checks its local store (fast path)
- If not in local store, ERM queries LawGic via UnixRelay (slow path)
- Green Light triggers Buzzkill execution directly via event bus (no polling)

### 2.5 Potential Performance Advantages

| Metric | Current (Tick-Based) | Event-Driven | Improvement |
|--------|---------------------|--------------|-------------|
| Idle CPU usage | 0.27s tick regardless of activity | Zero CPU when no events | ~90% reduction at idle |
| Warrant/GL latency | Up to 270ms (wait for next tick) | <1ms (immediate broadcast) | ~99% reduction |
| Unnecessary validation | Every tick validates all tokens | Only validate when token changes | ~90% reduction |
| Room 0 awareness | Polls Room 2 every 270ms | Receives warrants/GLs immediately | Real-time awareness |

### 2.6 Implementation Complexity

**High (2-4 weeks)**

- Modify UnixRelay to support topic-based publish/subscribe
- Implement event store in ERM (hash chain)
- Rewrite LawGic to publish events instead of polling
- Implement fail-closed behavior for event bus failures
- Test event ordering and exactly-once semantics

### 2.7 Limitations and Failure Modes

| Limitation | Mitigation |
|------------|------------|
| Event loss if subscriber down | Bounded buffer with backpressure; dead-letter queue |
| Event ordering across rooms | Sequence numbers + vector clocks |
| Event storms (burst of events) | Rate limiting per room; backpressure |
| HMAC verification overhead | Batch verification; cache verified events |
| Event loop (A triggers B triggers A) | Cycle detection; max hop count |

### 2.6 Proposed Experiments

| Experiment | Hypothesis | Measurement |
|------------|------------|-------------|
| Idle CPU usage | Event-driven uses <10% of tick-based CPU at idle | Measure CPU% with no events vs 0.27s tick |
| Warrant/GL latency | Event-driven reduces latency by >90% | Measure time from warrant issuance to Buzzkill receipt |
| Event storm resilience | System remains stable under 1000 events/sec | Measure latency degradation under burst |
| HMAC overhead | HMAC adds <1ms per event | Measure with/without HMAC |

---

## 3. PROPOSAL B: EVIDENCE-CENTRIC ARCHITECTURE (ECA)

### 2.1 Underlying Scientific Principle

**Content-addressable storage + content hash + immutable log + lazy evaluation.**

Instead of treating ERM as a mutable store of warrants/GLs that rooms query on demand, treat every piece of evidence (warrant, Green Light, incident, enforcement result) as an immutable, content-addressed object. Retrieval is by content hash, not by target ID. Computation results (verification outcomes, arbitration decisions) are memoized and keyed by input hash.

Scientific basis: Content-addressable storage (CAS), content-addressable memory (CAM), memoization, independent assurance (W3-E), evidence continuity (W3-A).

### 2.2 Proposed Architecture

```
┌─────────────────────────────────────────────────────────────────┐
│                    EVIDENCE-CENTRIC ARCHITECTURE                │
├─────────────────────────────────────────────────────────────────┤
│  Content-Addressable Store (ERM as CAS)                         │
│  ─────────────────────────────────────────────────────────────  │
│  Key = SHA256(content)  →  Value = {warrant, GL, incident,      │
│                                    verification_result}         │
│                                                                 │
│  Index: target_id → [content_hashes]                            │
│  Index: green_light_id → content_hash                            │
│  Index: warrant_id → content_hash                                │
│                                                                 │
│  Computation Cache (Memoization Layer)                          │
│  ─────────────────────────────────────────────────────────────  │
│  Key = hash(warrant_hash + green_light_hash + evidence_hash)   │
│  Value = verification_result (authorized/denied + reason)       │
│                                                                 │
│  Consumers:                                                     │
│  ├─ Buzzkill: queries cache before contacting ERM               │
│  ├─ LawGic: queries cache before issuing duplicate warrant      │
│  └─ Tecuani: queries cache for cross-sector intelligence        │
└─────────────────────────────────────────────────────────────────┘
```

**Components:**
- **Content-Addressable Store (CAS)**: ERM stores all objects by content hash. Retrieval by hash, not by target ID.
- **Inverse Index**: target_id → [content_hashes] for lookup by target.
- **Computation Cache**: Memoized verification results keyed by input hash.
- **Garbage Collection**: Evict unreachable content (no references from any index).

### 2.3 Encode/Decode Cycle

**Encode (Store Evidence):**
1. LawGic issues warrant → serializes warrant object
2. Compute content_hash = SHA256(warrant_bytes)
3. Store {warrant_hash → warrant_bytes} in ERM CAS
4. Index: target_id → warrant_hash; warrant_id → warrant_hash
5. Return warrant_hash to requester

**Decode (Retrieve Evidence):**
1. Buzzkill needs warrant for target X
2. Look up target_id → [warrant_hashes] in index
3. For each warrant_hash, retrieve warrant_bytes from ERM CAS
4. Validate HMAC signature on warrant
5. If valid, return warrant to Buzzkill

**Encode (Verification):**
1. Buzzkill has warrant_hash, green_light_hash, evidence_hash
2. Compute verification_key = SHA256(warrant_hash + green_light_hash + evidence_hash)
3. Check computation cache: verification_result = cache.get(verification_key)
4. If cache hit: return cached result
5. If cache miss: perform verification, store result in cache, return result

### 2.4 Flow Supply Integration

- ERM becomes a content-addressable store: all evidence stored by content hash
- Buzzkill checks computation cache before querying ERM (fast path)
- LawGic checks computation cache before issuing duplicate warrant (deduplication)
- Tecuani queries computation cache for cross-sector intelligence (reuse)
- Green Light Trigger delegates to cache: if warrant+GL already validated, skip re-validation

### 2.5 Potential Performance Advantages

| Metric | Current (Direct Query) | Evidence-Centric | Improvement |
|--------|----------------------|------------------|-------------|
| Warrant lookup | ERM query every time | Cache hit: O(1) memory access | ~90% reduction for repeated checks |
| Verification computation | Full validation every time | Cache hit: instant | ~100% reduction for repeated checks |
| Duplicate warrant detection | Scan all warrants | Content hash dedup: O(1) | ~100% reduction |
| Storage | Duplicates stored multiple times | Content-addressed: store once | ~50% storage reduction |

### 2.6 Implementation Complexity

**Medium (2-4 weeks)**

- Modify ERM to store by content hash instead of sequential array
- Implement content-addressable index (target_id → content_hashes)
- Implement computation cache with TTL and invalidation
- Modify Buzzkill to check cache before querying ERM
- Implement cache invalidation on warrant/GL expiration

### 2.7 Limitations and Failure Modes

| Limitation | Mitigation |
|------------|------------|
| Cache staleness (warrant expires but cache still has result) | TTL on cache entries tied to warrant/GL expiration |
| Cache memory growth | LRU/ARC eviction policy on cache |
| Content hash collisions | Use SHA-256 (negligible collision probability) |
| Cache poisoning (malicious actor injects false result) | HMAC verification on cache read; cryptographic signatures |

### 2.8 Proposed Experiments

| Experiment | Hypothesis | Measurement |
|------------|------------|-------------|
| Cache hit rate | >80% of warrant/GL lookups are cache hits in typical workload | Measure hit rate under synthetic workload |
| Verification latency | Cache hit reduces verification time by >90% | Measure with/without cache |
| Memory overhead | Cache adds <10MB overhead for typical workload | Measure RSS with/without cache |
| Deduplication | Content-addressed storage reduces duplicate storage by >50% | Measure storage with/without dedup |

---

## 3. PROPOSAL C: PREDICTIVE REACTIVE MESH (PRM)

### 3.1 Underlying Scientific Principle

**Predictive prefetching + temporal correlation + working-set management.**

Instead of reacting to events after they occur (reactive) or polling every 270ms (polling), the system predicts which rooms will need which warrants/Green Lights/evidence and pre-computes/pre-fetches them before they're requested. This leverages temporal address correlation (groups of related accesses happen together) and temporal stream locality (recently accessed streams likely to recur).

Scientific basis: Temporal Streaming (Rotem et al., ISCA 2005), SARC (Gill et al., USENIX FAST 2005), working-set theory, predictive caching.

### 3.2 Proposed Architecture

```
┌─────────────────────────────────────────────────────────────────┐
│              PREDICTIVE REACTIVE MESH (PRM)                     │
├─────────────────────────────────────────────────────────────────┤
│  Predictor Engine                                               │
│  ─────────────────────────────────────────────────────────────  │
│  Tracks access patterns: Room A → warrant for target X          │
│  Predicts: Room B will need warrant for target X soon           │
│  Pre-fetches: Pre-fetches warrant for target X to Room B        │
│                                                                 │
│  Pre-compute Engine                                             │
│  ─────────────────────────────────────────────────────────────  │
│  Pre-computes verification results for anticipated              │
│  warrant+Green Light pairs before they're requested             │
│                                                                 │
│  Pre-fetch Queue                                                │
│  ─────────────────────────────────────────────────────────────  │
│  Priority-ordered queue of pre-fetch requests                   │
│  Eviction: LRU-based eviction when queue full                   │
└─────────────────────────────────────────────────────────────────┘
```

**Components:**
- **Predictor Engine**: Tracks cross-room access patterns; predicts which warrants/GLs will be needed soon
- **Pre-compute Engine**: Pre-computes verification results for anticipated warrant+GL pairs
- **Pre-fetch Queue**: Priority-ordered queue of pre-fetch requests
- **Stream Engine**: Groups related accesses into streams; streams related warrants/GLs together

### 2.4 Encode/Decode Cycle

**Encode (Predictive Prefetch):**
1. Predictor observes Room 3 requesting warrant for target X
2. Predictor identifies pattern: Room 4 typically requests warrant for same target within 500ms
3. Predictor pre-fetches warrant for target X to Room 4's local cache
4. Pre-compute Engine pre-computes verification result for (warrant_X, green_light_X)
5. Both stored in Room 4's local cache

**Decode (Predictive Consumption):**
1. Room 4 needs warrant for target X
2. Room 4 checks local cache first (pre-fetched)
3. If cache hit: use immediately (zero latency)
4. If cache miss: fall back to ERM query (slow path)

### 2.4 Flow Supply Integration

- ERM becomes both a store and a prediction target
- Prefetch engine populates room-local caches before requests arrive
- Pre-compute engine pre-computes verification results
- ERM serves as the source of truth; prefetch is an optimization, not a replacement

### 2.5 Potential Performance Advantages

| Metric | Current (Reactive) | Predictive Reactive | Improvement |
|--------|-------------------|---------------------|-------------|
| Warrant lookup latency | ERM query every time (~5-10ms) | Cache hit: <1ms | ~90% reduction for predicted accesses |
| Verification latency | Full validation every time | Pre-computed: instant | ~100% reduction for predicted pairs |
| Cross-room IPC | Every warrant/GL requires IPC | Prefetch eliminates many IPCs | ~70% reduction |
| Room 0 awareness | Polls or waits for broadcasts | Proactive push of relevant warrants | Real-time awareness |

### 2.5 Implementation Complexity

**Medium-High (2-3 weeks)**

- Implement predictor engine (access pattern tracking, prediction algorithm)
- Implement pre-compute engine (pre-compute verification results)
- Implement pre-fetch queue with priority and eviction
- Modify room-local caches to check pre-fetched data first
- Implement stream grouping for related warrants/GLs

### 2.5 Limitations and Failure Modes

| Limitation | Mitigation |
|------------|------------|
| Prediction inaccuracy (prefetch unused resources) | TTL on pre-fetched items; adaptive prefetch rate based on hit rate |
| Cache pollution (prefetched items evict useful items) | Separate pre-fetch cache from demand cache; LRU eviction |
| Stale pre-computed results (warrant expired before use) | TTL on pre-computed results tied to warrant/GL expiration |
| Cold start (no access history yet) | Fall back to reactive mode until patterns learned |

### 2.6 Proposed Experiments

| Experiment | Hypothesis | Measurement |
|------------|------------|-------------|
| Prefetch hit rate | >70% of predicted warrants/GLs are actually used | Measure hit rate under synthetic workload |
| Prefetch accuracy | >80% of pre-fetched warrants are used before expiry | Measure precision of predictions |
| Latency reduction | Predictive lookup reduces warrant latency by >80% | Measure with/without prefetch |
| Cache pollution | Prefetch doesn't displace more useful items than it helps | Measure hit rate of demand cache with/without prefetch |

---

## 3. COMPARISON MATRIX

| Criterion | Proposal A: Event-Driven | Proposal B: Evidence-Centric | Proposal C: Predictive Reactive |
|-----------|-------------------------|-------------------------------|-----------------------------------|
| **Core principle** | Event-driven pub/sub | Content-addressable storage + memoization | Predictive prefetching + temporal correlation |
| **Primary benefit** | Eliminates polling; real-time events | Eliminates redundant computation; tamper-evident | Eliminates latency via pre-computation |
| **Implementation effort** | High (2-4 weeks) | Medium (2-4 weeks) | Medium-High (2-3 weeks) |
| **Performance gain** | High for event-driven workloads | High for repeated queries | High for predictable access patterns |
| **Complexity risk** | Medium (event ordering, backpressure) | Low (well-understood patterns) | Medium-High (prediction accuracy) |
| **Backward compatible** | Partial (requires UnixRelay changes) | High (additive cache layer) | Medium (additive prefetch layer) |
| **Authority boundary impact** | Low (same authority model) | Low (same authority model) | Low (same authority model) |
| **Best for** | Cross-room coordination, real-time events | Repeated verification, audit trails | Predictable access patterns, high-frequency rooms |

### Recommendation Matrix

| Scenario | Recommended Proposal |
|----------|---------------------|
| High event volume, cross-room coordination critical | Proposal A (Event-Driven) |
| Repeated warrant/GL verification, audit critical | Proposal B (Evidence-Centric) |
| Predictable access patterns, latency-sensitive | Proposal C (Predictive Reactive) |
| Mixed workload | Hybrid: Proposal B (cache) + Proposal C (prefetch) |

---

## 3.6 MANDATORY EXPERIMENT DESIGN

Each proposal includes experiments with falsifiable hypotheses. Before implementing any proposal:

1. **Establish baseline**: Measure current performance (test_stress_bench baseline: 100% crypto failures, pre-existing).
2. **Implement prototype**: Implement one proposal at a time.
3. **Measure**: Run the same benchmarks before and after.
4. **Validate hypothesis**: Confirm or reject the predicted improvement.
5. **Rollback if negative**: If performance degrades or authority boundaries are violated, revert.

**Critical**: No architecture change is accepted unless it:
- Preserves all authority boundaries (LawGic sole GL authority, Buzzkill fail-closed)
- Passes all existing tests (test_room2 91/91, test_integration_authority 11/11, test_cah_integration 7/7)
- Does not regress pre-existing test_stress_bench results (pre-existing failure)
- Demonstrates measurable improvement in at least one metric

---

**End of Report FM-002-E — Three Competing Architecture Proposals**

**Three architectures proposed: Event-Driven (P0), Evidence-Centric (P1), Predictive Reactive (P1). All preserve PEU authority boundaries. Each includes experiments with falsifiable hypotheses. No winner selected; Founder must decide.**

**Next: FM-002-F — Novel Algorithm and Subsystem Proposals**