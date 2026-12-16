# FM-002-F: Novel Algorithm and Subsystem Proposals

**Mission**: FM-DEMON-002 — SPECULATIVE TECHNOLOGY RESEARCH & INNOVATION  
**Project**: FLOW-MISSION  
**Research Subject**: 8CV — Eight Core Velocity  
**Report**: FM-002-F — Novel Algorithm and Subsystem Proposals  
**Research Mode**: OPEN SCIENTIFIC INVESTIGATION — READ-ONLY  
**Authority**: Founder / Sole Final Decision Authority  
**Date**: 2026-12-14  

---

## 1. EXECUTIVE SUMMARY

This report presents novel algorithm and subsystem proposals that go beyond the three architectural proposals (D, E, F from report C). These are original research ideas combining the evidence classification framework (W3-F), evidence continuity (W3-A), recovery lifecycle (W3-B), and synthetic failure framework (W3-D) with the retrospective intelligence findings from the AiZQuaD Intel directory.

**Classification note**: These are NEW INVENTION proposals (classification: NEW INVENTION per W3 invention classification system). None are implemented. None are claimed as verified. Each includes falsifiable hypotheses and experimental validation plans.

---

## 2. PROPOSAL F-01: EVIDENCE-CONTINUITY-GATED VERIFICATION CACHE

### 2.1 Novelty

Combines W3-A Evidence Continuity (HMAC-SHA256 hash chain) with W3-C Verification Engine (L0-L6 verification) to create a verification cache where cache validity is cryptographically bound to evidence continuity state.

### 2.2 Algorithm

```
Cache key = HMAC-SHA256(KEK, warrant_hash + green_light_hash + evidence_chain_head)
Cache value = verification_result (authorized/denied + confidence_score + timestamp)
Validity condition: evidence_chain_head must match current ERM evidence chain head
Invalidation: Any new evidence appended to ERM invalidates all cached entries
```

**Novelty**: Unlike standard cache invalidation (time-based or LRU), cache validity is cryptographically bound to the evidence chain head. Any new evidence invalidates all cached verification results automatically — no manual invalidation needed.

### 2.3 Implementation Sketch

```cpp
struct CacheEntry {
    uint8_t key[32];           // HMAC-SHA256(warrant_hash + green_light_hash + evidence_chain_head)
    VerificationResult result; // cached verification result
    uint64_t evidence_seq;     // evidence chain head sequence number at cache time
    uint64_t ttl_ms;           // time-to-live
};

bool verify_with_cache(const Warrant& w, const GreenLight& gl, const Evidence& e) {
    uint8_t key[32];
    compute_hmac_sha256(KEK, w.hash + gl.hash + e.chain_head, key);
    
    auto it = cache.find(key);
    if (it != cache.end() && it->second.evidence_seq == e.chain_head) {
        return it->second.result; // Cache hit, still valid
    }
    
    // Cache miss or stale: perform full verification
    VerificationResult result = verify_full(w, gl, e);
    cache.insert({key, result, e.chain_head, now_ms + CACHE_TTL});
    return result;
}
```

### 2.4 Falsifiable Hypothesis

**Hypothesis**: Evidence-continuity-gated verification cache reduces redundant verification by >70% in workloads with repeated warrant/GL checks against stable evidence chains.

**Experiment**:
1. Baseline: Measure verification latency without cache (1000 requests, 50% repeat warrants)
2. With cache: Measure verification latency with cache enabled
3. Measure cache hit rate, eviction rate, and false positive rate (cache hit but result incorrect due to unrecorded evidence change)

**Pass criterion**: Cache hit rate >70% AND no false positives (cache hit returns wrong result due to unrecorded evidence change).

---

## 3. PROPOSAL F-02: THREAT-AWARE PREDICTIVE PREFETCHING

### 2.1 Novelty

Combines W3-E Independent Assurance (threat assessment, confidence evaluation) with W3-D Synthetic Failure Framework (failure injection scenarios) to create a threat-aware predictive prefetcher that pre-computes enforcement decisions for high-threat targets before they're requested.

### 2.2 Algorithm

```
Prediction score = threat_confidence × access_frequency × temporal_proximity

if prediction_score > threshold:
    precompute_verification(warrant, green_light)
    prefetch_to_local_cache(target_room)
```

**Algorithm steps:**
1. Monitor ERM for warrant issuances and threat assessments
2. Maintain per-target access frequency and temporal proximity (time since last access)
3. Compute prediction score for each target
4. Pre-compute verification results for top-K predicted targets
5. Pre-fetch to local cache of requesting room

### 2.3 Implementation Sketch

```cpp
struct PredictionScore {
    std::string target_id;
    double threat_confidence;      // 0.0 to 1.0 from ERM threat assessment
    double access_frequency;       // accesses per minute
    double temporal_proximity;     // 1.0 / (1.0 + time_since_last_access)
    double score;                  // threat_confidence × access_frequency × temporal_proximity
};

std::vector<PredictionScore> compute_prediction_scores() {
    std::vector<PredictionScore> scores;
    for (auto& target : erm_.get_recent_targets()) {
        scores.push_back({
            target.target_id,
            target.threat_confidence,
            target.access_frequency,
            1.0 / (1.0 + time_since(target.last_access)),
            0.0 // computed below
        });
    }
    for (auto& s : scores) {
        s.score = s.threat_confidence * s.access_frequency * s.temporal_proximity;
    }
    std::sort(scores.begin(), scores.end(), [](auto& a, auto& b) {
        return a.score > b.score;
    });
    return scores;
}

void prefetch_top_k(int k) {
    auto scores = compute_prediction_scores();
    for (int i = 0; i < k && i < scores.size(); ++i) {
        auto& s = scores[i];
        auto warrant = erm_.get_warrant(s.target_id);
        auto green_light = erm_.get_green_light(s.target_id);
        if (warrant && green_light) {
            auto result = verify_full(*warrant, *green_light);
            local_cache_.insert({s.target_id, result, now_ms + CACHE_TTL});
        }
    }
}
```

### 2.4 Falsifiable Hypothesis

**Hypothesis**: Threat-aware predictive prefetching reduces enforcement decision latency by >80% for high-threat targets compared to reactive verification.

**Experiment**:
1. Baseline: Measure enforcement decision latency without prefetching (synthetic workload with known target access patterns)
2. With prefetch: Measure enforcement decision latency with prefetching enabled (k=10)
3. Measure prefetch hit rate (percentage of pre-computed verifications actually used)
4. Measure cache pollution (pre-fetched items never used)

**Pass criterion**: Prefetch hit rate >70% AND enforcement decision latency reduction >80% for high-threat targets.

---

## 4. PROPOSAL F-03: FAIL-CLOSED ARBITRATION ENGINE

### 2.1 Novelty

Combines W3-E Independent Assurance (independent verification, war mode bypass detection) with W3-D Synthetic Failure Framework (failure injection scenarios) to create an arbitration engine that fails closed by default and requires positive evidence to authorize enforcement.

### 2.2 Algorithm

```
Arbitration decision = deny by default
Evidence required to authorize:
  1. Valid warrant (ERM-verified)
  2. Valid Green Light (ERM-verified)
  3. No conflicting evidence (independent assurance check)
  4. No replay attack (nonce cache check)
  5. No threat assessment override (Tecuani independence check)

Decision = deny unless ALL conditions pass
```

### 2.3 Implementation Sketch

```cpp
enum class ArbitrationOutcome {
    ACCEPT, REJECT, DEFER, ESCALATE, CONFLICT_UNRESOLVED
};

ArbitrationOutcome arbitrate_enforcement(const Warrant& w, const GreenLight& gl, const Evidence& e) {
    // Fail-closed: start with DENY
    ArbitrationOutcome outcome = ArbitrationOutcome::REJECT;
    
    // 1. Warrant validation
    if (!erm_->has_warrant(w.target_id, now_ms)) {
        return ArbitrationOutcome::REJECT; // No warrant
    }
    
    // 2. Green Light validation
    if (!erm_->has_green_light(w.target_id, now_ms)) {
        return ArbitrationOutcome::REJECT; // No Green Light
    }
    
    // 3. Independent assurance check (Tecuani independence)
    if (!independent_assurance_.validate(warrant, green_light)) {
        return ArbitrationOutcome::ESCALATE; // Escalate for human review
    }
    
    // 4. Replay protection (nonce cache)
    if (!nonce_cache_.check_and_store(w.nonce, w.timestamp_ms)) {
        return ArbitrationOutcome::REJECT; // Replay attack
    }
    
    // 5. Threat assessment override (Tecuani independence)
    if (tecuani_.threat_assessment(w.target_id) > THREAT_THRESHOLD) {
        return ArbitrationOutcome::ESCALATE; // Escalate for human review
    }
    
    // All checks passed
    return ArbitrationOutcome::ACCEPT;
}
```

### 2.4 Falsifiable Hypothesis

**Hypothesis**: Fail-closed arbitration engine reduces unauthorized enforcement by 100% compared to permissive arbitration (where enforcement proceeds unless explicitly denied).

**Experiment**:
1. Baseline: Measure unauthorized enforcement rate with permissive arbitration (allow unless explicitly denied)
2. With fail-closed: Measure unauthorized enforcement rate with fail-closed arbitration (deny unless explicitly authorized)
3. Test scenarios: missing warrant, missing Green Light, replay attack, conflicting evidence, operator override attempt

**Pass criterion**: Fail-closed arbitration blocks 100% of unauthorized enforcement attempts; permissive arbitration allows some unauthorized enforcement.

---

## 4. PROPOSAL F-04: CROSS-ROOM EVIDENCE SYNCHRONIZATION ENGINE

### 2.1 Novelty

Combines W3-D Synthetic Failure Framework (failure injection scenarios) with W3-E Independent Assurance (cross-component validation) to create a cross-room evidence synchronization engine that maintains consistent warrant/Green Light state across all rooms with conflict detection and reconciliation.

### 2.2 Algorithm

```
State sync protocol:
1. Room A detects state change (warrant issued, Green Light issued, incident detected)
2. Room A broadcasts state change via UnixRelay (HMAC-signed)
3. Room B receives state change, verifies HMAC
4. Room B compares with local state:
   a. If consistent: acknowledge
   b. If conflict: flag for reconciliation
   c. If Room B has newer evidence: send correction to Room A
5. Conflict resolution: Higher-priority room (Room 0 > Room 2 > others) wins
6. Reconciliation: Lower-priority room updates to match higher-priority room
```

### 2.3 Implementation Sketch

```cpp
struct CrossRoomEvidence {
    std::string target_id;
    std::optional<Warrant> warrant;
    std::optional<GreenLight> green_light;
    std::vector<Incident> incidents;
    uint64_t sequence_number;
    uint8_t source_room_id;
    std::array<uint8_t, 32> hmac_signature;
};

bool synchronize_room_state(uint8_t source_room, const CrossRoomEvidence& evidence) {
    // 1. Verify HMAC signature
    if (!verify_hmac(evidence)) {
        log("HMAC verification failed for cross-room sync");
        return false;
    }
    
    // 2. Check sequence number (replay protection)
    if (evidence.sequence_number <= last_sequence_number_[source_room]) {
        return false; // Stale or replayed
    }
    
    // 3. Check for conflicts with local state
    auto local = get_local_state(evidence.target_id);
    if (has_conflict(local, evidence)) {
        // 4. Conflict resolution: higher room ID wins (Room 0 > Room 2 > others)
        if (source_room < local.source_room_id) {
            // Source has higher priority, adopt its state
            apply_evidence(evidence);
        } else if (source_room > local.source_room_id) {
            // Local has higher priority, send correction
            send_correction(source_room, local);
        } else {
            // Same room, conflict within same room - escalate
            escalate_conflict(evidence.target_id, local, evidence);
        }
    } else {
        // 5. No conflict, apply update
        apply_evidence(evidence);
    }
    
    return true;
}
```

### 2.4 Falsifiable Hypothesis

**Hypothesis**: Cross-room evidence synchronization engine maintains warrant/Green Light consistency across all rooms with <1% inconsistency rate under normal operation and <5% inconsistency rate under synthetic failure injection.

**Experiment**:
1. Baseline: Measure inconsistency rate without cross-room sync (simulate room desynchronization)
2. With sync: Measure inconsistency rate with cross-room synchronization enabled
3. Test scenarios: normal operation, network partition, Room 0 failure, Room 2 failure, concurrent warrant issuance from multiple rooms

**Pass criterion**: Inconsistency rate <1% under normal operation AND <5% under synthetic failure injection.

---

## 5. PROPOSAL F-05: TECUANI INDEPENDENT WARRANT VALIDATION ENGINE

### 2.1 Novelty

Combines W3-E Independent Assurance (independent verification, cross-component validation) with W3-F Independent Assurance (evidence classification framework) to create an independent Tecuani assurance engine that validates warrants and Green Lights independently of LawGic, providing a second-opinion check before enforcement.

### 2.2 Algorithm

```
Independent validation:
1. Receive warrant + Green Light from LawGic via UnixRelay
2. Independently validate warrant HMAC signature (separate key from LawGic)
3. Independently validate Green Light HMAC signature (separate key from LawGic)
4. Cross-check warrant against ERM store (independent copy)
5. Check for conflicting evidence (Tecuani evidence correlation)
6. If all checks pass: issue independent confirmation
7. If any check fails: flag for human review (do not execute)
```

### 2.3 Implementation Sketch

```cpp
struct IndependentValidationResult {
    bool warrant_valid;
    bool green_light_valid;
    bool erm_consistent;
    bool no_conflicting_evidence;
    bool overall_valid;
    std::vector<std::string> failure_reasons;
};

IndependentValidationResult independent_validate(const Warrant& w, const GreenLight& gl) {
    IndependentValidationResult result;
    
    // 1. Independent HMAC validation (separate key from LawGic)
    result.warrant_valid = independent_hmac_verify(w);
    result.green_light_valid = independent_hmac_verify(gl);
    
    // 2. Cross-check with independent ERM copy
    result.erm_consistent = independent_erm_.has_warrant(w.target_id) && 
                           independent_erm_.has_green_light(w.target_id);
    
    // 3. Check for conflicting evidence
    result.no_conflicting_evidence = !tecuani_.has_conflicting_evidence(w.target_id);
    
    // 4. Overall validation
    result.overall_valid = result.warrant_valid && result.green_light_valid && 
                          result.erm_consistent && result.no_conflicting_evidence;
    
    // 5. Collect failure reasons
    if (!result.warrant_valid) result.failure_reasons.push_back("warrant_hmac_invalid");
    if (!result.green_light_valid) result.failure_reasons.push_back("green_light_hmac_invalid");
    if (!result.erm_consistent) result.failure_reasons.push_back("erm_inconsistent");
    if (!result.no_conflicting_evidence) result.failure_reasons.push_back("conflicting_evidence");
    
    return result;
}
```

### 2.4 Falsifiable Hypothesis

**Hypothesis**: Independent Tecuani assurance engine detects warrant/Green Light inconsistencies that LawGic misses, with <1% false positive rate and <5% false negative rate.

**Experiment**:
1. Baseline: Measure inconsistency detection rate without independent assurance (LawGic only)
2. With independent assurance: Measure inconsistency detection rate with independent validation
3. Test scenarios: tampered warrant, tampered Green Light, ERM inconsistency, conflicting evidence, replay attack

**Pass criterion**: Independent assurance detects >95% of inconsistencies with <1% false positive rate.

---

## 5. PROPOSAL F-06: SYNTHETIC FAILURE INJECTION ENGINE

### 2.1 Novelty

Combines W3-D Synthetic Failure Framework with W3-E Independent Assurance to create a synthetic failure injection engine that tests Sector 2 authority chain under controlled failure conditions, measuring fail-closed behavior and recovery time.

### 2.2 Implementation Sketch

```cpp
struct FailureScenario {
    std::string name;
    std::string target_component; // LawGic, ERM, Buzzkill, UnixRelay, Tecuani
    std::string failure_type;     // crash, delay, corruption, partition
    int duration_ms;
    int repeat_count;
};

class SyntheticFailureEngine {
public:
    void inject_failure(const FailureScenario& scenario);
    bool verify_fail_closed(const FailureScenario& scenario);
    std::vector<FailureResult> run_test_suite();
};

bool SyntheticFailureEngine::verify_fail_closed(const FailureScenario& scenario) {
    // Inject failure
    inject_failure(scenario);
    
    // Attempt enforcement (should fail closed)
    bool enforcement_denied = attempt_enforcement_during_failure(scenario);
    
    // Restore service
    restore_service(scenario);
    
    // Verify recovery
    bool recovery_successful = verify_recovery(scenario);
    
    return enforcement_denied && recovery_successful;
}
```

### 2.4 Falsifiable Hypothesis

**Hypothesis**: Synthetic failure injection engine detects 100% of fail-closed violations in Sector 2 authority chain.

**Experiment**:
1. Inject each failure scenario from the test suite
2. Attempt enforcement during failure
3. Verify enforcement is denied (fail-closed)
4. Restore service and verify recovery
5. Record detection rate for each failure type

**Pass criterion**: 100% of fail-closed violations detected; 100% of recoveries successful.

---

## 5. COMPARISON MATRIX

| Proposal | Novelty | Implementation Effort | Expected Impact | Risk | Testability |
|----------|---------|----------------------|-----------------|------|-------------|
| F-01 Evidence-Continuity-Gated Verification Cache | High | Medium | High (redundant verification reduction) | Low | High |
| F-02 Threat-Aware Predictive Prefetching | Medium | Medium-High | High (enforcement latency reduction) | Medium (prediction accuracy) | High |
| F-03 Fail-Closed Arbitration Engine | Medium | Low | High (security guarantee) | Low | High |
| F-04 Cross-Room Evidence Synchronization | Medium | Medium | High (consistency) | Medium (conflict resolution) | High |
| F-05 Tecuani Independent Warrant Validation | Medium | Medium | High (independent verification) | Low | High |
| F-06 Synthetic Failure Injection Engine | Medium | Medium | High (failure detection) | Low | High |

---

## 6. RECOMMENDED IMPLEMENTATION SEQUENCE

| Order | Proposal | Rationale |
|-------|----------|-------------|
| 1 | F-06 Synthetic Failure Injection Engine | Establish failure detection baseline before other changes |
| 2 | F-03 Fail-Closed Arbitration Engine | Security-critical, low effort, high impact |
| 3 | F-01 Evidence-Continuity-Gated Verification Cache | Performance improvement, builds on W3-A |
| 4 | F-04 Cross-Room Evidence Synchronization | Consistency improvement, builds on existing ERM |
| 5 | F-05 Tecuani Independent Warrant Validation | Independent verification, builds on Tecuani |
| 6 | F-02 Threat-Aware Predictive Prefetching | Performance optimization, depends on threat assessment data |

---

## 6. SOURCE EVIDENCE INDEX

| Ref | File | Repository | Commit |
|-----|------|------------|--------|
| R-01 | `src/peu/src/w4_w3/evidence_continuity.cpp/hpp` | AI-FlowStation | `9f0d98f` |
| R-02 | `src/peu/src/w4_w3/recovery_lifecycle.cpp/hpp` | AI-FlowStation | `9f0d98f` |
| R-03 | `src/peu/src/w4_w3/synthetic_failure_framework.cpp/hpp` | AI-FlowStation | `9f0d98f` |
| R-04 | `src/peu/src/w4_w3/independent_assurance.cpp/hpp` | AI-FlowStation | `9f0d98f` |
| R-05 | `src/peu/src/tecuani/tecuani_coordinator.cpp/hpp` | AI-FlowStation | `9f0d98f` |
| R-06 | `src/peu/src/burners/erm.cpp/hpp` | AI-FlowStation | `9f0d98f` |
| R-07 | `src/peu/src/burners/buzzkill.cpp/hpp` | AI-FlowStation | `9f0d98f` |
| R-08 | `src/peu/src/relay/unix_relay.cpp/hpp` | AI-FlowStation | `9f0d98f` |
| R-09 | `FM-002-A_Literature_Review.md` | AI-FlowStation reports/fm-002 | Current |
| R-10 | `FM-002-B_Scientific_Interpretation.md` | AI-FlowStation reports/fm-002 | Current |
| R-11 | `FM-002-C_8CV_Opportunity_Map.md` | AI-FlowStation reports/fm-002 | Current |
| R-12 | `FM-002-D_Flow_Supply_Innovation_Map.md` | AI-FlowStation reports/fm-002 | Current |

---

**End of Report FM-002-F — Novel Algorithm and Proposal Register**

**6 novel algorithm/proposal registrations (F-01 through F-06). Each includes falsifiable hypothesis and experimental validation plan. P0 (synthetic failure injection) is immediate priority. P1 includes fail-closed arbitration, evidence-continuity-gated verification cache, cross-room sync, Tecuani independent validation. P2 includes threat-aware predictive prefetching.**

**Next: FM-002-G — Mathematical Models and Pseudocode**