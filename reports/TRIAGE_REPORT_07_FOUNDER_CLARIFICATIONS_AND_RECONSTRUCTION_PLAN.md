# TRIAGE_REPORT_07_FOUNDER_CLARIFICATIONS_AND_RECONSTRUCTION_PLAN.md
## Triage Monitus — Founder Clarifications and Reconstruction Plan

**Classification:** INTELLIGENCE — Read-Only Investigation  
**Date:** 2026-12-03  
**Authority:** Founder retains final authority  
**Status:** COMPLETE — Awaiting Founder decisions

---

## EXECUTIVE SUMMARY

This report consolidates all findings from the Triage Monitus investigation and presents **12 specific clarifications required from the Founder** before any reconstruction can proceed. The investigation has revealed a **critical cryptographic discrepancy** (HMAC vs XOR), **missing core architectural components** (8-Core Velocity, Sector 1/4), and **documentation that contradicts implementation**.

**Current State:** Working cryptographic prototype with broken core authorization path.  
**Required:** Founder decisions on 12 clarifications before any reconstruction.

---

## 1. TWELVE FOUNDER CLARIFICATIONS REQUIRED

### CLARIFICATION 1: HMAC vs XOR — Core Algorithm Decision

**Question:** Which algorithm should the Executor Node use for proof verification?

**Options:**
- **A) HMAC-SHA256 (Recommended)** — Align Executor with Proof Engine; use `master_secret_` for verification; stronger cryptographic guarantees
- **B) XOR** — Keep current Executor; change Proof Engine to generate XOR signatures; simpler but no keyed security
- **C) Dual Support** — Support both with version flag; complex but backwards compatible

**Evidence:** 
- Proof Engine generates HMAC-SHA256 using `master_secret_` (lines 122-160, `monitus_proof_engine.cpp`)
- Executor verifies via XOR of `undisputed_coin` ⊕ `challenge_hash` (lines 71-91, `executor_node.cpp`)
- **No test validates end-to-end** — discrepancy undetected

**Recommendation:** **Option A (HMAC)** — Stronger security, matches Proof Engine, aligns with ARCHITECTURE.md claim "Pure HMAC (No XOR)"

**Founder Decision Required:** A / B / C

---

### CLARIFICATION 2: 8-Core Velocity — Scope and Implementation

**Question:** What is the intended 8-Core Velocity timing engine? Is it required for MVP?

**Options:**
- **A) Full Implementation** — 3.7 Hz tick scheduler, 8 workers, skipped tick cadence (1,3,5,...), Proof-of-Life broadcast
- **B) Minimal Scheduler** — Configurable tick rate (default 3.7 Hz), single worker, basic Proof-of-Life
- **C) Remove 8CV Claims** — Rename to "Dual-Witness Crypto"; remove all 8CV references from docs
- **D) Defer** — Keep current counter; implement 8CV in Phase 2

**Evidence:**
- Founder Directive: "skipped ticks: 1, then 3, then 5, followed by a further cadence that still requires Founder clarification"
- README claims: "8-Core Velocity", "3.7 Hz Proof-of-Life", "8 workers/cores"
- **Current implementation:** Simple counter (`++flow_cycle_`) only

**Recommendation:** **Option B (Minimal Scheduler)** for MVP — configurable tick rate, single worker, Proof-of-Life broadcast. Defer 8 workers and skipped cadence.

**Founder Decision Required:** A / B / C / D

---

### CLARIFICATION 3: Tick Cadence — "1, 3, 5, ..." Pattern

**Question:** What is the intended skipped tick cadence pattern?

**Options:**
- **A) Odd Numbers Only** — Ticks 1, 3, 5, 7, 9... (skip evens)
- **B) Fibonacci** — 1, 2, 3, 5, 8, 13... (Fibonacci sequence)
- **C) Prime Numbers** — 2, 3, 5, 7, 11, 13...
- **D) Exponential Backoff** — 1, 2, 4, 8, 16, 32...
- **E) Custom Pattern** — Founder to specify exact sequence
- **F) Not Needed** — Remove from design; simple fixed interval

**Evidence:** Founder Directive: "skipped ticks: 1, then 3, then 5, followed by a further cadence that still requires Founder clarification"

**Recommendation:** **Option E** — Founder must specify exact sequence and rationale (security? timing? power?)

**Founder Decision Required:** A / B / C / D / E / F + exact sequence if E

---

### CLARIFICATION 4: Master Secret vs Authority ID — HMAC Key Decision

**Question:** Which key should HMAC operations use?

**Options:**
- **A) Master Secret** — Use `master_secret_` for all HMAC operations (stronger, matches Proof Engine generation)
- **B) Authority ID** — Use `authority_id_` as HMAC key (current Proof Engine behavior)
- **C) Derived Key** — Derive session keys from master secret + hardware DNA
- **D) Dual Keys** — Master secret for signing, Authority ID for verification

**Evidence:**
- Proof Engine `derive_hidden_core()` uses `authority_id_` as HMAC key (line 77-78)
- Proof Engine `generate_proof_signature()` uses `master_secret_` (line 152-155)
- **Inconsistency within Proof Engine itself**

**Recommendation:** **Option A (Master Secret)** for all HMAC — stronger, simpler key management. Use key derivation for session keys.

**Founder Decision Required:** A / B / C / D

---

### CLARIFICATION 5: Sector 1 (Guardian) — Implement or Remove?

**Question:** Sector 1 (Guardian/Authority Manager) is defined but not implemented. What is the intent?

**Options:**
- **A) Implement Full Guardian** — Key management, policy enforcement, sector delegation, emergency override
- **B) Minimal Guardian** — Key rotation API only; defer policy/delegation
- **C) Remove Sector 1** — Remove from enum; collapse authority into Sector 0 (Monitus)
- **D) Defer** — Keep enum placeholder; implement in Phase 2

**Evidence:**
- `triage_types.hpp:15` defines `GUARDIAN = 1` as "Authority manager"
- **Zero implementation** — no source files, no tests, no CMake target
- Architecture incomplete without authority management

**Recommendation:** **Option B (Minimal Guardian)** — Key rotation API + key versioning in proofs. Defer policy/delegation.

**Founder Decision Required:** A / B / C / D

---

### CLARIFICATION 6: Sector 4 (Monitor/Interceptor) — Link or Remove?

**Question:** Sector 4 (Monitor/Interceptor) has source files but is not linked. What is the intent?

**Options:**
- **A) Link and Complete** — Add to CMakeLists, implement patient vitals monitoring, integrate with dialysis pump
- **B) Minimal Monitor** — Basic vitals ingestion only; defer interception logic
- **C) Remove Sector 4** — Delete source files; collapse vitals into Sector 0
- **D) Defer** — Keep files; link in Phase 2

**Evidence:**
- Files exist: `src/sectors/s0_monitus/sector4_interceptor.cpp/hpp`
- **Not in CMakeLists.txt** — not compiled
- Enum defines `MONITOR = 4` as "Patient vitals"

**Recommendation:** **Option B (Minimal Monitor)** — Link in CMake, basic vitals ingestion from dialysis pump. Defer interception.

**Founder Decision Required:** A / B / C / D

---

### CLARIFICATION 7: Hardware DNA / Device Identity Provisioning

**Question:** How should hardware DNA (device identity) be provisioned?

**Options:**
- **A) TPM 2.0 / HSM** — Hardware-backed device identity, attestation, secure storage
- **B) Software-Derived** — Derive from CPU ID, MAC address, disk ID (weaker but portable)
- **C) Provisioned at Build** — Embedded at firmware build time (simpler)
- **D) Runtime Configuration** — Provided via config file / environment variable
- **E) Defer** — Keep placeholder; implement in Phase 2

**Evidence:**
- `hardware_dna_` is a constructor parameter (placeholder)
- No provisioning mechanism exists
- Critical for hardware binding in HMAC derivation

**Recommendation:** **Option A (TPM 2.0)** for medical device certification path. Option B for rapid prototype.

**Founder Decision Required:** A / B / C / D / E

---

### CLARIFICATION 8: Key Rotation and Secret Management

**Question:** Is key rotation required for MVP, and what is the model?

**Options:**
- **A) Full Rotation** — Automated rotation with versioning, grace period, revocation
- **B) Manual Rotation** — CLI/API to rotate keys; version embedded in proofs
- **C) No Rotation (MVP)** — Static keys; document as known limitation
- **D) Hardware-Backed** — Keys in TPM/HSM; rotation via hardware

**Evidence:**
- `MonitusProofEngine::wipe()` zeros memory on destruction
- **No rotation API** — keys static for process lifetime
- No key versioning in proofs
- Required for FDA/IEC 62304 compliance

**Recommendation:** **Option B (Manual Rotation)** for MVP — CLI/API + proof versioning. Full automation in Phase 2.

**Founder Decision Required:** A / B / C / D

---

### CLARIFICATION 9: Nonce Store / Replay Protection Persistence

**Question:** Is persistent nonce store required, or is 500ms window sufficient?

**Options:**
- **A) Persistent Nonce Store** — Survives restart, deduplicates across restarts, configurable window
- **B) In-Memory Only (Current)** — 500ms window, lost on restart
- **C) Distributed Nonce Store** — Multi-node coordination, consensus
- **E) Defer** — Keep 500ms; document as known limitation

**Evidence:**
- `MAX_COMMAND_AGE_MS = 500` only freshness check
- No nonce store, no persistence, no cross-node coordination
- Replay possible after restart

**Recommendation:** **Option A (Persistent Store)** for medical device — SQLite/Redis with TTL. Configurable window (default 500ms).

**Founder Decision Required:** A / B / C / D / E

---

### CLARIFICATION 10: OpenSSL API Migration

**Question:** Migrate from deprecated `HMAC_CTX_*` to modern `EVP_MAC` API?

**Options:**
- **A) Full Migration** — Replace all `HMAC_CTX_*` with `EVP_MAC`/`EVP_MAC_CTX`
- **B) Suppress Warnings (Current)** — Keep `-DOPENSSL_SUPPRESS_DEPRECATED`
- **C) Dual Support** — Compile-time detection, use modern API when available

**Evidence:**
- `monitus_proof_engine.cpp` uses deprecated `HMAC_CTX_new`, `HMAC_Final`, `HMAC_CTX_free`
- Legacy commit `c60795a` has modern `EVP_MAC` implementation
- OpenSSL 3.0+ deprecates `HMAC_CTX_*` APIs

**Recommendation:** **Option A (Full Migration)** — Use legacy commit `c60795a` as reference. Required for FIPS 140-3 path.

**Founder Decision Required:** A / B / C

---

### CLARIFICATION 11: Single-Threaded vs Multi-Threaded Architecture

**Question:** Should the architecture utilize 8 cores (per "8-Core Velocity" name)?

**Options:**
- **A) Full Parallelism** — 8 worker threads, parallel proof generation, async I/O
- **B) Pipeline Parallelism** — Proof gen / Crossover / Executor on separate threads
- **C) Single-Threaded (Current)** — Keep simple; document as design choice
- **D) Configurable** — Thread pool size configurable (1-8)

**Evidence:**
- "8-Core Velocity" name implies 8-core utilization
- **Current:** Entirely single-threaded
- No thread pool, no async, no parallel proof generation

**Recommendation:** **Option B (Pipeline Parallelism)** for MVP — Proof Gen / Crossover / Executor on 3 threads. Full 8-worker in Phase 2.

**Founder Decision Required:** A / B / C / D

---

### CLARIFICATION 12: Documentation Strategy

**Question:** How to handle documentation that claims unimplemented features?

**Options:**
- **A) Full Alignment** — Update all docs to match implementation; remove unimplemented claims
- **B) Aspirational + Implemented Tags** — Tag each claim: `[IMPLEMENTED]` / `[PLANNED]` / `[DEFERRED]`
- **C) Separate Specs** — Keep `ARCHITECTURE.md` as spec; add `IMPLEMENTATION_STATUS.md`
- **D) Remove Unimplemented Claims** — Strip all unimplemented features from README/ARCHITECTURE

**Evidence:**
- README/ARCHITECTURE claim 8CV, heartbeat, 8 workers, skipped cadence — **none implemented**
- ARCHITECTURE.md claims "Pure HMAC (No XOR)" but Executor uses XOR
- Founder Directive references unimplemented cadence

**Recommendation:** **Option B (Aspirational + Implemented Tags)** — Preserves vision, honest about status.

**Founder Decision Required:** A / B / C / D

---

## 2. RECONSTRUCTION PLAN — PHASED APPROACH

### Phase 0: Critical Fixes (Week 1) — **BLOCKS ALL WORK**

| Task | Owner | Dependency | Verification |
|------|-------|------------|--------------|
| Fix HMAC/XOR discrepancy (CLARIFICATION 1) | Crypto | CLARIFICATION 1 | E2E test passes |
| Add E2E integration test (CLARIFICATION 2) | QA | HMAC/XOR fixed | Test passes |
| Fix documentation contradictions (CLARIFICATION 12) | Docs | CLARIFICATION 12 | Docs match impl |
| Migrate OpenSSL API (CLARIFICATION 10) | Crypto | CLARIFICATION 10 | Build clean, no warnings |

**Gate:** All 4 tasks complete → Phase 1 authorized

---

### Phase 1: Core Security Hardening (Weeks 2-3)

| Task | Owner | Clarification | Verification |
|------|-------|---------------|--------------|
| Persistent nonce store (CLARIFICATION 9) | Backend | CLARIFICATION 9 | Replay blocked post-restart |
| Key rotation API (CLARIFICATION 8) | Crypto | CLARIFICATION 8 | Key version in proofs |
| Hardware DNA provisioning (CLARIFICATION 7) | HW/Sec | CLARIFICATION 7 | Device identity bound |
| OpenSSL API migration (CLARIFICATION 10) | Crypto | CLARIFICATION 10 | Build clean, no deprecation |
| Input validation on commands (GAP-M005) | Backend | — | Fuzzing passes |

**Gate:** All tasks complete + security audit → Phase 2 authorized

---

### Phase 2: 8-Core Velocity MVP (Weeks 4-6)

| Task | Owner | Clarification | Verification |
|------|-------|---------------|--------------|
| Tick scheduler with configurable rate | Core | CLARIFICATION 2 | 3.7 Hz heartbeat observed |
| Proof-of-Life broadcast | Core | CLARIFICATION 2 | Broadcast received by all sectors |
| Configurable tick cadence | Core | CLARIFICATION 3 | Pattern matches spec |
| Pipeline parallelism (3 threads) | Core | CLARIFICATION 11 | 3 threads active |
| Proof-of-Life broadcast to all sectors | Core | CLARIFICATION 2 | All sectors receive |

**Gate:** 3.7 Hz heartbeat + Proof-of-Life broadcast + pipeline parallelism → Phase 3 authorized

---

### Phase 3: Sector Completion (Weeks 7-9)

| Task | Owner | Clarification | Verification |
|------|-------|---------------|--------------|
| Sector 1 (Guardian) minimal — key rotation | Security | CLARIFICATION 5 | Key rotation works |
| Sector 4 (Monitor) link + vitals ingestion | Backend | CLARIFICATION 6 | Vitals ingested from pump |
| Mutual sector authentication | Security | CLARIFICATION 11 (GAP-M003) | Sector-to-sector auth |
| Rate limiting on Executor | Backend | GAP-M004 | DoS mitigated |

**Gate:** All 4 sectors functional + mutual auth + rate limiting → Phase 4 authorized

---

### Phase 4: Medical Device Hardening (Weeks 10-12)

| Task | Owner | Verification |
|------|-------|--------------|
| Persistent nonce store (SQLite/Redis) | Backend | Replay blocked post-restart |
| Key rotation with versioning | Crypto | Proofs contain key version |
| Hardware DNA provisioning (TPM 2.0) | HW/Sec | Device identity bound |
| OpenSSL 3.0 migration complete | Crypto | No deprecation warnings |
| Full E2E integration test suite | QA | 100% coverage on critical paths |
| Chaos testing (kill/restart/network) | QA | Graceful degradation |
| Documentation alignment (CLARIFICATION 12) | Docs | All claims tagged [IMPLEMENTED]/[PLANNED] |

**Gate:** All hardening complete + chaos testing passes → Phase 5 authorized

---

### Phase 5: Medical Device Certification Prep (Weeks 13-16)

| Task | Owner | Standard |
|------|-------|----------|
| IEC 62304 Class C documentation | QA | IEC 62304 |
| ISO 14971 risk management | Security | ISO 14971 |
| FDA 510(k) / PMA prep | Regulatory | FDA |
| Independent security audit | External | — |
| Clinical validation protocol | Clinical | — |

---

## 3. DECISION MATRIX SUMMARY

| # | Clarification | Options | Recommendation | Impact if Deferred |
|---|---------------|---------|----------------|-------------------|
| 1 | HMAC vs XOR | A/B/C | **A (HMAC)** | Core path broken |
| 2 | 8CV Scope | A/B/C/D | **B (Minimal)** | No heartbeat/scheduler |
| 3 | Tick Cadence | A-F | **E (Founder Specify)** | No cadence logic |
| 4 | HMAC Key | A/B/C/D | **A (Master Secret)** | Inconsistent keys |
| 5 | Sector 1 | A/B/C/D | **B (Minimal)** | No authority mgmt |
| 6 | Sector 4 | A/B/C/D | **B (Minimal)** | No vitals monitoring |
| 7 | HW DNA | A-E | **A (TPM 2.0)** | No hardware binding |
| 8 | Key Rotation | A-D | **B (Manual)** | No rotation |
| 9 | Nonce Store | A-E | **A (Persistent)** | Replay post-restart |
| 10 | OpenSSL API | A/B/C | **A (Full Migration)** | Deprecated API |
| 11 | Threading | A-D | **B (Pipeline)** | Single-threaded |
| 12 | Docs Strategy | A-D | **B (Tagged)** | Misleading claims |

---

## 4. RISK REGISTER

| Risk | Likelihood | Impact | Mitigation |
|------|------------|--------|------------|
| HMAC/XOR fix breaks existing tests | High | High | Fix tests alongside fix |
| 8CV scheduler introduces timing bugs | Medium | High | Extensive timing tests |
| TPM 2.0 not available on target HW | Low | High | Fallback to software-derived |
| OpenSSL migration breaks HMAC | Medium | High | Compare vectors pre/post |
| Founder unavailable for clarifications | Medium | Critical | Batch clarifications; set deadlines |
| Documentation alignment scope creep | High | Medium | Strict tagging policy |

---

## 5. SUCCESS CRITERIA FOR MVP

| Criterion | Target | Measurement |
|-----------|--------|-------------|
| **Core crypto path** | HMAC end-to-end | E2E test passes |
| **Attack blocking** | 100% | Benchmark 100% |
| **Latency (avg)** | < 50 μs | Benchmark mean |
| **Max latency** | < 500 μs | Benchmark p99 |
| **Heartbeat** | 3.7 Hz ± 5% | Log analysis |
| **Uptime** | 99.9% (72h test) | Chaos test |
| **Replay protection** | 100% post-restart | Restart test |
| **Key rotation** | < 5 min | Rotation test |
| **Documentation accuracy** | 100% tagged | Doc audit |

---

## 6. FINAL RECOMMENDATION

**Proceed with Option B (Minimal 8CV + HMAC Fix + Pipeline Parallelism) as MVP.**

This delivers:
- ✅ Working cryptographic core (HMAC end-to-end)
- ✅ 3.7 Hz heartbeat + Proof-of-Life
- ✅ Pipeline parallelism (3 threads)
- ✅ Persistent security (nonce store, key rotation, HW DNA)
- ✅ Honest documentation (tagged claims)

**Deferred to Phase 2+:**
- ⏳ Skipped tick cadence (await Founder spec)
- ⏳ 8-worker full parallelism
- ⏳ Sector 1/4 full implementation
- ⏳ Full key rotation automation
- ⏳ Medical device certification prep

**Required Immediately:** Founder decisions on **all 12 clarifications** — they are blocking dependencies for every subsequent phase.

---

**REPORT COMPLETE** — All clarifications documented, reconstruction plan phased, risks identified. Awaiting Founder decisions on 12 clarifications.

*Prepared by: OpenCode (Nemotron 3 Ultra)*  
*Date: 2026-12-03*  
*Authority: Founder retains final authority*  
*File: `/root/FlowStation-CommandCenter/repos/AI-FlowStation/reports/TRIAGE_REPORT_07_FOUNDER_CLARIFICATIONS_AND_RECONSTRUCTION_PLAN.md`*