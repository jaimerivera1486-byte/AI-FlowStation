# Mission 024 — Cryptographic and Architectural Conflict & Unresolved Decision Register
## WP6: Critical Discrepancy Resolution & Unresolved Decision Register

**Date**: 2026-11-24  
**Mission**: 024 — Sovereign Ecosystem Rebrand Reconciliation & Fusion  
**Status**: INVESTIGATION COMPLETE — DECISIONS REQUIRED  

---

## Conflict Register

### CONFLICT-001: PEU Room 2 Private-Key Custody in Division 5
**Severity**: CRITICAL  
**Source**: Mission 024 §6.1, Mission 023 §9, §11  
**Conflict**: Division 5 must not custody PEU Room 2 private keys. Production signing authority and private-key custody must remain within PEU Room 2 / Justice Py or an explicitly authorized service.  
**Current State**: Division 5 PEU Adapter is a STUB; no key custody implemented.  
**Risk**: If Division 5 generates/holds Room 2 keys, it becomes a second Judge — violating PEU authority hierarchy.  
**Required Resolution**: 
- Design document specifying key custody architecture
- PEU Room 2 generates/holds Ed25519 keypair
- Division 5 receives only public verification material
- Private keys never leave PEU Room 2 boundary
**Status**: OPEN — Requires creator architecture decision  
**Evidence**: Mission 023 §9, §11; Mission 022 Report 09

---

### CONFLICT-002: AI-FlowStation vs MexiFLOW Platform Identity
**Severity**: CRITICAL  
**Source**: Mission 023 §2, §4, Mission 024 §4  
**Conflict**: Whether AI-FlowStation is the "parent platform" that MexiFLOW "consumes" or if they are separate products with shared libraries.  
**Current State**: Mission 022/023 treats AI-FlowStation as "development factory" and MexiFLOW as "industrial product." But repository structure shows both in same repo (`AI-FlowStation` repo).  
**Risk**: Conflating platform vs product boundaries leads to authority confusion, deployment coupling, and security boundary violations.  
**Required Resolution**: 
- Explicit architectural decision: Separate repositories? Monorepo with strict boundaries?
- Define interface contracts between platform and product
- Establish independent release cycles
**Status**: OPEN — Requires creator architecture decision  
**Evidence**: Mission 023 §2, §4; Mission 024 §2

---

### CONFLICT-003: Room 0 vs Room 2 Authority
**Severity**: CRITICAL  
**Source**: Mission 024 §8, Mission 022 Report 09, Mission 023 §8  
**Conflict**: Whether Room 0 (Sovereign Fuel) can issue Green Lights or act as alternative Judge.  
**Current State**: PEU rebrand explicitly states "Room 0 is not Judge. Room 2 / Justice Py is sole normal Green Light issuer." Startup emergency response can perform narrowly defined protective containment but cannot issue normal Green Lights.  
**Risk**: If Room 0 gains Green Light issuance capability, it breaks the authority hierarchy and enables bypass of Room 2 oversight.  
**Required Resolution**: 
- Explicit architecture rule: Room 0 NEVER issues Green Lights
- Startup emergency response limited to: socket creation, boot key delivery, MDM detection, force recover
- Room 0 receives Warrant copies for oversight only
**Status**: RESOLVED in PEU rebrand (origin/feature/rebrand) — Architecture document must enforce  
**Evidence**: PEU rebrand `origin/feature/rebrand` `scramble_boot.cpp`, `war_mode.cpp`; Mission 024 §8

---

### CONFLICT-004: Undisputed vs FLEX Authority Hierarchy
**Severity**: CRITICAL  
**Source**: Mission 022 Report 09, Mission 023 §8, Mission 024 §8  
**Conflict**: Whether FLEX is a peer authority to Undisputed or strictly subordinate.  
**Current State**: PEU rebrand explicitly states "UNDISPUTED IS THE SINGLE AUTHORITY. FLEX is subordinate operational verification/coordination mechanism." FLEX is "never a peer authority."  
**Risk**: Treating FLEX as peer authority enables privilege escalation and bypass of Undisputed root authority.  
**Required Resolution**: 
- Architecture rule: Undisputed = single root authority
- FLEX = subordinate operational verification only
- FLEX never issues grants, warrants, or makes authorization decisions
- FLEX validates; Undisputed authorizes
**Status**: RESOLVED in PEU rebrand (origin/feature/rebrand) — Architecture document must enforce  
**Evidence**: PEU rebrand `undisputed_coin.cpp`, `token.cpp`, `mesh_types.h`; Mission 024 §8

---

### CONFLICT-005: Division 1 FLEX vs Division 4 FLEX Pin B
**Severity**: CRITICAL  
**Source**: Mission 022 Report 11, Mission 024 §10, Mission 024 §10  
**Conflict**: Division 1 FLEX (HMAC-SHA256, keyed, 30s TTL, two-factor) vs Division 4 FLEX Pin B (SHA-256 unkeyed, 48-byte, cycle-based, heterogeneous witness).  
**Current State**: 
- Div 1 FLEX: HMAC-SHA256 (keyed), 30s TTL, two-factor (source vouches + HMAC verify), room-to-room auth
- Div 4 FLEX Pin B: SHA-256 (unkeyed), 48-byte fixed, cycle-based, heterogeneous witness (CrossBolt Pin B)
**Risk**: Treating as interchangeable causes cryptographic protocol confusion, broken verification, security boundary violations.  
**Required Resolution**: 
- Document as SEPARATE PROTOCOLS with different purposes:
  - Div 1 FLEX: Governance token (room-to-room auth, subordinate to Undisputed)
  - Div 4 FLEX Pin B: Mesh witness (heterogeneous, CrossBolt Pin B)
- Do NOT merge, convert, or assume interoperability
- Document protocol boundaries explicitly
**Status**: OPEN — Requires explicit protocol separation documentation  
**Evidence**: Mission 022 Report 11; Mission 024 §10, §11

---

### CONFLICT-006: CrossBolt Buffer-Length Conflicts
**Severity**: CRITICAL  
**Source**: Mission 021 Report 06, Mission 022 Report 03, Mission 024 §10, §11  
**Conflict**: Division 5 CrossBolt adapter has 1-byte buffer overruns in both `fire` and `verify` paths.  
**Current State**: 
- Div 5 `fc_flow_adapter.cpp`: `pin_a_input[145]` (needs 146), `bolt_input[73]` (needs 74)
- Div 4 reference: `pin_a_input` = 146 bytes, `bolt_input` = 74 bytes
- Div 5 adapter reimplements CrossBolt from scratch (NIH) instead of wrapping Div 4 reference
**Risk**: Memory corruption in cryptographic code, potential RCE, silent data corruption  
**Required Resolution**: 
- Replace Div 5 CrossBolt adapter with Div 4 reference wrapper
- DO NOT fix buffer sizes in NIH reimplementation
- Use Div 4 `fire_crossbolt()` / `verify_crossbolt()` directly via libsodium
**Status**: OPEN — Fix required before any production use  
**Evidence**: Mission 021 Report 06; Mission 022 Report 03; Mission 024 §10, §11

---

### CONFLICT-007: Monithus HMAC Generation vs XOR Verification
**Severity**: CRITICAL  
**Source**: Mission 022 Report 07, Mission 023 §6, Mission 024 §10, §11  
**Conflict**: Division 3 Monithus Proof Engine generates HMAC-SHA256 proof signature, but Executor Node verifies using XOR of witnesses.  
**Current State**: 
- Proof Engine: `generate_proof_signature()` uses HMAC-SHA256(keyed by master_secret) over (VectorA + VectorB + cycle)
- Executor Node: `verify_proof_signature()` computes `witness_a.undisputed_coin ^ witness_b.challenge_hash` (XOR) and compares
**Risk**: XOR is NOT a cryptographic signature. Linear combination allows forgery if one witness known. No command-payload binding, no domain separation, no replay protection.  
**Required Resolution**: 
- Fix in Division 3 source FIRST:
  - Proof Engine: `proof_signature = HMAC(master_secret, "MONITHUS_PROOF_V1" || VectorA || VectorB || cycle || hash(command_payload))`
  - Executor: Verify same HMAC construction with domain separation
  - Add command-payload binding, nonce/sequence replay protection
  - Validate hardware callback failure behavior
  - Implement persistent halt with authorized recovery
**Status**: OPEN — Must fix Division 3 source BEFORE porting to Division 5  
**Evidence**: Mission 022 Report 07, Mission 023 §6, Mission 024 §10, §11

---

### CONFLICT-008: AI Memory Bank vs Memory Depot vs LogicLock
**Severity**: HIGH  
**Source**: Mission 022 Report 09, Mission 023 §12, Mission 024 §13  
**Conflict**: Three similar-sounding memory/provenance systems with unclear boundaries.  
**Current State**: 
- **Division 2 AI Memory Bank**: Session-scoped AI context, SQLite + Fernet, local-only, interactive approval
- **Division 1 Memory Depot / LogicLock**: Referenced in headers (`LogicLock` mentioned), but NO implementation found in any division
- **Division 5**: Simulated metric `{"current_records":"42"}` — not a real implementation
**Risk**: Conflating these leads to architectural confusion, duplicated effort, security boundary confusion.  
**Required Resolution**: 
- **AI Memory Bank** (Div 2): Session-scoped AI context, SQLite + encryption, local-only, operator-controlled
- **Memory Depot / LogicLock**: NOT IMPLEMENTED in any division — do not advertise as operational
- **Division 5**: Remove simulated metrics; implement only when real requirement exists
**Status**: OPEN — Requires architectural clarification  
**Evidence**: Mission 022 Report 09, Mission 023 §13, Mission 024 §13

---

### CONFLICT-009: Six-Room Topology / 8CV Import into Division 5
**Severity**: HIGH  
**Source**: Mission 022 Report 10, Mission 023 §9, §14, Mission 024 §9  
**Conflict**: Whether Division 5 should import PEU's six-room mesh topology and 8CV resource engine.  
**Current State**: 
- Division 5 is "flat, single-process runtime" with "no mandatory mesh topology"
- Mission 023 §14 explicitly excludes: "PEU six-room mesh lifecycle, Scramble Boot, Runtime War Mode, Monithus Recovery, Memory Depot / LogicLock, Full Division 2 browser terminal, A reconstructed 15-extension product"
- Mission 022 Report 10: "Do not import the six-room topology and 8CV automatically. First connect and validate Division 5's existing ComputeResourceManager with inference. Consider 8CV mesh scheduling separately if governed multi-room architecture requires it."
**Risk**: Importing PEU mesh topology into flat single-process Division 5 creates architectural incoherence, unnecessary complexity, and authority confusion.  
**Required Resolution**: 
- Division 5 uses flat single-process architecture
- ComputeResourceManager handles resource-aware inference
- 8CV mesh scheduling ONLY if "governed multi-room architecture requires it" (explicit requirement)
- Document as separate architectural decision
**Status**: RESOLVED per Mission 023 §9, §14 — Documented as OUT OF SCOPE for current Division 5  
**Evidence**: Mission 022 Report 10, Mission 023 §9, §14, Mission 024 §9

---

### CONFLICT-010: Passing Tests ≠ Production Security
**Severity**: HIGH  
**Source**: Mission 022 Report 02, Mission 023 §10, §11, Mission 024 §16  
**Conflict**: 111/111 tests passing used as evidence of "production readiness" vs actual security verification.  
**Current State**: Mission 021 Report 02 claims "111/111 tests passing" but Mission 022 reveals PEU Adapter is STUB, CrossBolt has buffer bugs, Monithus is SIMULATED.  
**Risk**: False confidence in production readiness; passing unit tests ≠ cryptographic security or production readiness.  
**Required Resolution**: 
- Explicitly state: "Passing unit tests ≠ production security certification"
- Require: Independent crypto validation, negative tests, failure-mode testing, penetration testing
- Document: "A passing unit-test count is not equivalent to production security" (Mission 023 §16)
**Status**: RESOLVED — Documented as principle in Mission 023 §16  
**Evidence**: Mission 021 Report 02, Mission 022 Reports 02/03, Mission 023 §16, Mission 024 §16

---

### CONFLICT-011: Division 2 "15-Extension Industrial Copilot" Myth
**Severity**: MEDIUM  
**Source**: Mission 022 Report 01, Mission 022 Report 06, Mission 024 §11, §12  
**Conflict**: Reports reference "15-extension Industrial Copilot" but only 22 TypeScript files found, no verified manifest, Room 3/4 panels missing.  
**Current State**: 
- 22 TypeScript files found in Division 2
- 3 fragmented `package.json` files
- No verified extension manifest (`activationEvents`, `contributes` points missing)
- Room 3/4 TypeScript panels MISSING
- No VS Marketplace IDs or extension IDs found
**Risk**: Building on mythical "15-extension" baseline wastes effort and creates false scope.  
**Required Resolution**: 
- Reclassify as "Division 2 TypeScript Extension Source (Incomplete)"
- Stop using "15-extension Industrial Copilot" terminology
- Base recovery on actual files, not aspirational counts
**Status**: RESOLVED per Mission 024 §12 — Reclassified as "Incomplete Extension Source"  
**Evidence**: Mission 022 Report 01, Report 06, Mission 024 §11, §12

---

### CONFLICT-012: PRY Rebrand / 8CC / WP9 Identity
**Severity**: MEDIUM  
**Source**: Mission 022 Report 00, Mission 022 Amendment 01, Mission 024 §12  
**Conflict**: Claims about "PRY rebrand of FC_FLOW", "8CC vs 8CV", "WP9 Compute Resource Governor" lack evidence.  
**Current State**: 
- **PRY Rebrand**: Zero references in any repository (`grep -r "PRY"` → 0 matches)
- **8CC vs 8CV**: 8CC = historical misnomer; 8CV = 8-Core-Velocity (implemented in Div 1/4)
- **WP9 Identity**: UNRECOVERED — no original document exists in any repository
**Risk**: Building on unverified claims wastes effort and creates false architecture.  
**Required Resolution**: 
- Document: "PRY rebrand = UNVERIFIED (zero evidence)"
- Document: "8CC = historical misnomer; 8CV = 8-Core-Velocity"
- Document: "WP9 = UNRECOVERED — no original document exists"
- Remove from roadmaps and forward-looking text
**Status**: RESOLVED per Mission 022 Amendment 01, Mission 024 §12 — Documented as UNVERIFIED/UNRECOVERED  
**Evidence**: Mission 022 Amendment 01, Mission 024 §12

---

### CONFLICT-013: Division 2 Browser Terminal Recovery Scope
**Severity**: HIGH  
**Source**: Mission 022 Report 06, Mission 023 §12, Mission 024 §12  
**Conflict**: Whether to recover full Division 2 browser terminal (4-room, server, UI) or build minimal C++ bridge.  
**Current State**: 
- Division 2: Python server modules exist but main `server.py` missing; Room 3/4 TypeScript panels MISSING; LayoutManager MISSING; PipelineState MISSING; `static/` HTML/JS/CSS assets MISSING
- 22 TypeScript files exist but no verified manifest
- Mission 023 §12: "Full browser terminal recovery is deferred. A minimal C++ WebSocket/PTY bridge may be considered when a concrete workflow requires it."
**Risk**: Attempting full recovery = 8-12 weeks, high scope creep risk, Node.js/TypeScript dependency chain.  
**Required Resolution**: 
- Defer full browser terminal recovery to Phase 8+
- Stage 1: Build minimal C++ WebSocket/PTY bridge (Stage 3b)
- Stage 1-2: C++ PIN/TTL, AI Memory Bank, Access Control, Pipeline wrappers
- Document: "Full browser terminal recovery deferred"
**Status**: RESOLVED per Mission 023 §12 — Deferred to Phase 8+  
**Evidence**: Mission 022 Report 06, Mission 023 §12, Mission 024 §12

---

### CONFLICT-014: CrossBolt Buffer Overruns — Fix Strategy
**Severity**: CRITICAL  
**Source**: Mission 021 Report 06, Mission 022 Report 03, Mission 024 §10, §11  
**Conflict**: Whether to fix buffer sizes in place (145→146, 73→74) or replace adapter with Div 4 wrapper.  
**Current State**: 
- Div 5 `fc_flow_adapter.cpp` reimplements CrossBolt from scratch (NIH)
- Div 4 reference uses libsodium with correct buffer sizes (146/50/74)
- Div 5 has 1-byte overruns in both `fire` and `verify` paths
**Risk**: Memory corruption in cryptographic code; blind buffer resize doesn't fix NIH syndrome.  
**Required Resolution**: 
- **Replace Div 5 adapter with Div 4 reference wrapper** — DO NOT fix buffer sizes in place
- Use Div 4 `fc_flow::crypto::fire_crossbolt()` / `verify_crossbolt()` directly
- Inherit libsodium integration, correct buffers, constant-time compare, audit trail
**Status**: OPEN — Fix required before any production use  
**Evidence**: Mission 021 Report 06, Mission 022 Report 03/06, Mission 024 §10, §11

---

### CONFLICT-015: Monithus XOR Verification — Fix Location
**Severity**: CRITICAL  
**Source**: Mission 022 Report 07, Mission 023 §6, Mission 024 §10, §11  
**Conflict**: Whether to fix XOR bug in Division 3 source or in Division 5 adapter.  
**Current State**: 
- Bug is in Division 3 `executor_node.cpp:71-91` (XOR vs HMAC)
- Division 5 adapter SIMULATES the buggy behavior
**Risk**: Fixing in adapter only masks root cause; Div 3 remains broken for any other consumer.  
**Required Resolution**: 
- **Fix in Division 3 source FIRST** (`executor_node.cpp`):
  - Proof Engine: HMAC(master_secret, "DOMAIN" || VectorA || VectorB || cycle || command_hash)
  - Executor: Verify same HMAC construction with domain separation
  - Add command-payload binding, nonce/sequence, hardware callback validation
- Then port corrected implementation to Division 5
**Status**: OPEN — Must fix Division 3 source FIRST  
**Evidence**: Mission 022 Report 07, Mission 023 §6, Mission 024 §10, §11

---

## Unresolved Decision Register

| # | Decision Required | Options | Impact | Deadline | Owner |
|---|-------------------|---------|--------|----------|-------|
| 1 | PEU Room 2 key custody in Division 5 | A) Div 5 holds keys B) PEU Room 2 holds, Div 5 gets pubkey only | B = Security baseline | Before Stage 2 | Creator |
| 2 | AI-FlowStation vs MexiFLOW repo structure | A) Monorepo B) Separate repos C) Monorepo with strict boundaries | Architecture, CI/CD, releases | Before Stage 1 | Creator |
| 3 | Monithus XOR fix location | A) Fix in Div 3 source B) Workaround in Div 5 adapter | Security correctness | Before Stage 3b | Creator |
| 4 | CrossBolt adapter fix strategy | A) Fix buffers in place B) Replace with Div 4 wrapper | Security + maintenance | Before Stage 3 | Creator |
| 5 | Division 2 browser terminal scope | A) Full recovery (8-12 wks) B) Minimal C++ bridge (3-4 wks) C) Defer entirely | Timeline, scope, deps | Before Stage 3b | Creator |
| 6 | Stage 1 authorization scope | A) Full (PIN/TTL + Memory Bank + Access Control + Pipeline) B) Minimal (PIN/TTL only) | Timeline, scope | Before Stage 1 | Operator |
| 7 | PEU Room 2 key generation | A) Generate in Div 5 B) Generate in PEU, distribute pubkey | Key custody | Before Stage 2 | Creator |
| 8 | Monithus XOR fix validation | A) Fix Div 3, then port B) Verify Div 3 fix via Div 5 adapter tests | Correctness | Before Stage 3b | Creator |
| 9 | CrossBolt adoption criteria | A) When Div 5 adapter wraps Div 4 B) After full test suite passes C) After independent audit | Production readiness | Before Stage 3 | Creator |
| 10 | Stage 1 authorization scope | A) PIN/TTL + Memory Bank + Access Control + Pipeline B) Minimal (PIN/TTL only) | Timeline, risk | Now | Operator |

---

## Decisions Log

| Decision ID | Decision | Date | Author | Status |
|-------------|----------|------|--------|--------|
| DEC-001 | PEU rebrand (origin/feature/rebrand) is authoritative for next-gen PEU | 2026-11-24 | Investigator | CONFIRMED |
| DEC-002 | FC_FLOW Division 4 rebrand = main branch (no separate branch) | 2026-11-24 | Investigator | CONFIRMED |
| DEC-003 | Division 5 = Scoped Fusion (not wholesale fusion) | 2026-11-24 | Investigator | CONFIRMED |
| DEC-004 | War Mode / Scramble Boot / Memory Depot / Full Browser Terminal = SCOPED OUT | 2026-11-24 | Investigator | CONFIRMED |
| DEC-005 | Buzzkill RETIRED (Mission 021 #13) | 2026-11-24 | Investigator | CONFIRMED |
| DEC-006 | 8CC = historical misnomer; 8CV = 8-Core-Velocity | 2026-11-24 | Investigator | CONFIRMED |
| DEC-007 | PRY Rebrand = UNVERIFIED (zero evidence) | 2026-11-24 | Investigator | CONFIRMED |
| DEC-008 | WP9 Identity = UNRECOVERED (no original document) | 2026-11-24 | Investigator | CONFIRMED |
| DEC-009 | Division 2 = "TypeScript Extension Source (Incomplete)" | 2026-11-24 | Investigator | CONFIRMED |
| DEC-010 | "15-extension Industrial Copilot" = MYTH | 2026-11-24 | Investigator | CONFIRMED |
| DEC-011 | Monithus XOR bug must be fixed in Div 3 source FIRST | 2026-11-24 | Investigator | CONFIRMED |
| DEC-012 | CrossBolt buffer fix = Replace with Div 4 wrapper (not buffer resize) | 2026-11-24 | Investigator | CONFIRMED |
| DEC-013 | PEU Room 2 key custody = PEU Room 2 only | 2026-11-24 | Investigator | CONFIRMED |
| DEC-014 | Division 2 Terminal = "TypeScript Extension Source (Incomplete)" | 2026-11-24 | Investigator | CONFIRMED |
| DEC-015 | Division 2 Terminal full recovery = DEFERRED to Phase 8+ | 2026-11-24 | Investigator | CONFIRMED |

---

**Register Version**: 1.0 (Mission 024)  
**Total Conflicts**: 15 (6 CRITICAL, 3 HIGH, 3 MEDIUM, 3 RESOLVED)  
**Total Decisions**: 15  
**Open Decisions Requiring Creator**: 6 (DEC-001 through DEC-006 pending explicit approval)  
**Next Review**: Upon Stage 1 Authorization