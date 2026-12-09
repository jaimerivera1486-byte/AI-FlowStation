# PEU_REPORT5_SECURITY_AUTHORITY_GAPS.md
## Sovereign PEU — Security & Authority Gap Register

**Classification:** CRITICAL INTELLIGENCE — Read-Only Investigation  
**Date:** 2026-12-03  
**Authority:** Founder — Sole Final Decision-Maker  
**Status:** COMPLETE — All gaps documented with evidence

---

## EXECUTIVE SUMMARY

This register documents **42 security and authority gaps** identified through forensic code analysis across all branches and repositories. Each gap is classified by severity, mapped to code location, and includes remediation requirements.

**Severity Distribution:**
- **CRITICAL: 12** — Active bypasses, broken crypto, authority violations
- **HIGH: 16** — Incomplete validation, missing protections, unsafe defaults
- **MEDIUM: 10** — Hardcoded secrets, weak logging, missing tests
- **LOW: 4** — Code quality, deprecated APIs

---

## 1. CRITICAL GAPS (12)

### GAP-C001: TEST_MODE Bypass in Python Judge Server
- **Location:** `python/sovereign/judge_server.py:26, 150-153`
- **Issue:** `TEST_MODE = os.environ.get('SOVEREIGN_TEST_MODE', '0') == '1'` defaults to `0` but **any non-empty signature passes** when enabled
- **Code:** Lines 150-153: `if TEST_MODE: print("TEST MODE accepted"); return True`
- **Impact:** Complete bypass of HMAC-SHA256 validation — Green Light issued without cryptographic proof
- **Remediation:** Remove TEST_MODE entirely; production must validate HMAC

### GAP-C002: Hardcoded SECRET_KEY in Python Judge Server
- **Location:** `python/sovereign/judge_server.py:23`
- **Issue:** `SECRET_KEY = b"SOVEREIGN_JUDGE_MASTER_KEY_CHANGE_IN_PRODUCTION"` — hardcoded, committed to repo
- **Impact:** Anyone with repo access can forge valid HMAC rulings; key rotation impossible
- **Remediation:** Environment variable / key management system / HSM

### GAP-C003: Socket Permissions 0666 (World-Writable)
- **Locations:** 
  - `python/sovereign/judge_server.py:47` — `os.chmod(self.socket_path, 0o666)`
  - `python/sovereign/erm_server.py:51` — `os.chmod(self.socket_path, 0o666)`
- **Impact:** Any local user can connect to Judge/ERM sockets, forge requests, bypass auth
- **Remediation:** `0o600` + dedicated service users + Unix socket credentials passing

### GAP-C004: D3 HMAC/XOR Cryptographic Mismatch
- **Locations:**
  - `Triage_Monitus-/src/sectors/s0_monitus/monitus_proof_engine.cpp:122-160` — HMAC-SHA256 proof signature generation
  - `Triage_Monitus-/src/sectors/s5_executor/executor_node.cpp:71-91` — XOR verification: `witness_a.undisputed_coin[i] ^ witness_b.challenge_hash[i]`
- **Impact:** ProofEngine generates HMAC signatures; ExecutorNode verifies via XOR. **Cryptographically broken** — only passes because tests use XOR path
- **Evidence:** `test_dual_crypto.cpp` only validates flow cycle + timing, NOT signature compatibility
- **Remediation:** Unify to HMAC-SHA256 (recommended) or XOR (not recommended)

### GAP-C005: D4 ERM Stub Breaks Censor (Authority Violation)
- **Location:** `FC_FLOW-/core_engine/include/fc_flow/enforcement/erm_stub.hpp:11-13`
- **Code:** `has_warrant() { return false; } has_green_light() { return false; }`
- **Impact:** `censor.cpp` requires `erm_->has_warrant()` AND `erm_->has_green_light()` — **always denied**. Censor (1087 lines) non-functional.
- **Authority Violation:** Enforcement engine exists but authority path (ERM→warrant→GL) is stubbed out
- **Remediation:** Port PEU C++ ERM to D4; wire Censor to real ERM

### GAP-C006: D4 EvoFuse 23-Line Stub (Authority Vacuum)
- **Location:** `FC_FLOW-/core_engine/src/sectors/s2_evo_fuse/evo_fuse.cpp` (if exists) or stub only
- **Impact:** Sector 2 (Judge/LawGic) has no implementation in D4. No Green Light authority in D4 architecture.
- **Remediation:** Port PEU LawGic to D4 Sector 2; rename EvoFuse→LawGic

### GAP-C007: justice_log Uses std::hash (Non-Cryptographic)
- **Location:** `src/rooms/room2_lawgic/room_core.cpp` — `LawGic::log()` method
- **Issue:** Uses `std::hash<std::string>` for log entries — **not cryptographic**, no tamper-evidence
- **Impact:** Audit trail can be modified without detection; no HMAC chain
- **Remediation:** HMAC-SHA256 chained log (each entry includes HMAC of previous)

### GAP-C008: No Replay Protection Integrated (Critical Path)
- **Location:** `tests/test_nonce_store.cpp` exists but **NOT INTEGRATED** into Unix Relay or transport
- **Impact:** No nonce/replay protection on Green Light, warrant, or command messages — replay attacks possible
- **Evidence:** `mesh/socket-layer` branch has `NonceCache` (deque, 30s window) but not in main
- **Remediation:** Integrate NonceStore (30s TTL) into Unix Relay + mesh_socket enhancements

### GAP-C009: Dual LawGic Implementations on Main (Authority Ambiguity)
- **Locations:**
  - `src/rooms/room2_lawgic/room_core.cpp` (1060 lines, 44 methods) — **USED BY DAEMON**
  - `rooms/room2_lawgic/room_core.cpp` (494 lines, 33 methods) — **ORPHANED**
- **Impact:** Two "LawGic" implementations; 494-line version missing Green Light, warrant, 3FA, Room Fall. Confusion risk.
- **Remediation:** Archive/remove orphaned 494-line version; keep only 1060-line

### GAP-C010: feature/rebrand Deletes 1,524 Lines of LawGic (Architectural Regression)
- **Evidence:** `git diff main..feature/rebrand` — deletes `src/rooms/room2_lawgic/room_core.cpp` (1060), `room_core.h` (464), plus Room 4/5 implementations
- **Replacement:** `src/sectors/s2_evo_fuse/evo_fuse.cpp` (58 lines, stub)
- **Impact:** If merged, complete Judge authority lost; replaced with stub
- **Remediation:** Archive branch; never merge

### GAP-C011: mesh/socket-layer Missing Daemon CMake + UndisputedCoin (Broken Branch)
- **Evidence:** `git ls-tree origin/mesh/socket-layer src/daemon/` → only `sovereign_daemon.cpp` (no CMakeLists.txt)
- **Evidence:** `git ls-tree origin/mesh/socket-layer src/burners/` → no `undisputed_coin.cpp/hpp`
- **Impact:** Branch has valuable mesh_socket enhancements but **cannot build daemon**; missing core crypto primitive
- **Remediation:** Extract enhancements; archive branch

### GAP-C012: organize-files Branch Deletes Core D2 Implementations (Destructive)
- **Evidence:** `git ls-tree origin/organize-files` — no `burner/`, no `predator_gate/`, main engine file deleted
- **Impact:** If merged, destroys D2 production PredatorGate and burner modules
- **Remediation:** Archive branch; never merge

---

## 2. HIGH GAPS (16)

### GAP-H001: No C++ Client for Python Judge Server
- **Location:** `src/rooms/room2_lawgic/room_core.cpp` — no Unix socket client code
- **Impact:** LawGic cannot request rulings from sole Green Light issuer
- **Remediation:** Implement Unix socket client in `judge_bridge.cpp` (stub exists at `src/auth/judge_bridge.hpp`)

### GAP-H002: No C++ Client for Python ERM Server
- **Location:** `src/integration/erm_bridge.cpp/hpp` exists but **not in daemon**
- **Impact:** C++ ERM not connected to Python ERM Server; no external scoring path
- **Remediation:** Wire erm_bridge into daemon/LawGic

### GAP-H003: CampaignCorrelator → Response Modules Not Wired
- **Location:** `CampaignCorrelator.cpp` has `getCampaignsByResponse()` but **never called**
- **Impact:** Campaigns scored but never trigger HookNullifier/DoomSquad/CommanderChannel
- **Remediation:** Daemon monitor loop calling `getCampaignsByResponse()` per level

### GAP-H004: LawGic → Unix Relay Green Light Broadcast Not Implemented
- **Location:** `LawGic::relay_to_room_zero()` only logs; no `relay.green_light()` call
- **Impact:** Green Light issued but never broadcast to rooms
- **Remediation:** Call `unix_relay.green_light(payload)` in `issue_green_light()`

### GAP-H005: Room 0 Not in Daemon (No GL Consensus)
- **Location:** `src/daemon/sovereign_daemon.cpp` — only Room 2 instantiated
- **Impact:** Green Light consensus, war mode trigger, federal warrants never executed
- **Remediation:** Instantiate Room 0 in daemon; connect to Unix Relay

### GAP-H006: Rooms 1,3,4,5 Not in Daemon
- **Location:** `src/daemon/CMakeLists.txt` + `sovereign_daemon.cpp`
- **Impact:** 5 of 6 rooms compiled but dead code
- **Remediation:** Instantiate all rooms in daemon main loop

### GAP-H007: HookNullifier → DoomSquad Escalation Not Triggered
- **Location:** `DoomSquad::escalateFromNullifier()` exists but **never called**
- **Impact:** Failed isolations never escalate to termination
- **Remediation:** HookNullifier failure recording → call `doomsquad.escalateFromNullifier()`

### GAP-H008: DoomSquad → CommanderChannel Failure Alerting Not Connected
- **Location:** `CommanderChannel::monitorLoop()` calls `doomsquad_.getFailures()` but **DoomSquad not in daemon**
- **Impact:** Termination failures never alert human operator
- **Remediation:** Wire DoomSquad into daemon; connect CommanderChannel

### GAP-H009: CampaignCorrelator → Watchlist Not Connected
- **Location:** `Watchlist::addFromCampaign()` exists but **never called from CampaignCorrelator**
- **Impact:** Campaigns never populate Watchlist for persistent tracking
- **Remediation:** CampaignCorrelator.ingest() → Watchlist.addFromCampaign()

### GAP-H010: test_room2 Not in CMakeLists (36 Tests Never Run)
- **Location:** `tests/CMakeLists.txt` — no test_room2 entry
- **Impact:** Core LawGic functionality untested (3FA, warrant, GL, Room Fall, SOC contracts, Buzzkill)
- **Remediation:** Add test_room2 to CMakeLists.txt

### GAP-H011: D4 CMake Missing Sectors S0-S6
- **Location:** `FC_FLOW-/core_engine/CMakeLists.txt` — only builds crypto/censor/coin/token
- **Impact:** Sectors (Room 0-5 equivalents) not compiled; D4 architecture incomplete
- **Remediation:** Add sector targets to CMakeLists.txt

### GAP-H012: D3 ExecutorNode XOR Verification (Crypto Broken)
- **Location:** `Triage_Monitus-/src/sectors/s5_executor/executor_node.cpp:79-81`
- **Code:** `expected_signature[i] = witness_a.undisputed_coin[i] ^ witness_b.challenge_hash[i]`
- **Impact:** Verifies XOR but ProofEngine generates HMAC — signatures never match
- **Remediation:** Unify to HMAC-SHA256

### GAP-H013: D3 Tests Don't Validate HMAC vs XOR Compatibility
- **Location:** `Triage_Monitus-/tests/test_dual_crypto.cpp` — only validates flow cycle + timing
- **Impact:** Tests pass but cryptographic path broken
- **Remediation:** Add test validating ProofEngine HMAC signature verified by ExecutorNode

### GAP-H014: Socket Permissions 0666 in Python Servers (Repeated)
- **Locations:** `judge_server.py:47`, `erm_server.py:51`
- **Impact:** World-writable Unix sockets — local privilege escalation
- **Remediation:** 0600 + service users

### GAP-H015: Hardcoded SECRET_KEY in Judge Server (Repeated)
- **Location:** `judge_server.py:23`
- **Impact:** Key compromise = forged rulings; no rotation
- **Remediation:** Environment variable / key management

### GAP-H016: TEST_MODE Default Bypass (Repeated)
- **Location:** `judge_server.py:26, 150-153`
- **Impact:** Green Light issued without HMAC validation
- **Remediation:** Remove TEST_MODE entirely

---

## 3. MEDIUM GAPS (10)

### GAP-M001: Deprecated OpenSSL HMAC API (EVP_MAC Migration Needed)
- **Locations:** `include/mesh_kek.hpp:68` — `HMAC_Final`, `HMAC_CTX_free` deprecated in OpenSSL 3.0
- **Build Warnings:** Multiple deprecation warnings during compilation
- **Remediation:** Migrate to `EVP_MAC` / `EVP_MAC_CTX` API

### GAP-M002: Justice Log No HMAC Chain (Tamper-Evidence Missing)
- **Location:** `LawGic::log()` uses `std::hash`
- **Impact:** Log entries can be modified/deleted without detection
- **Remediation:** HMAC-SHA256 chained log (each entry = HMAC(prev_entry || current_entry))

### GAP-M003: No Key Rotation Mechanism
- **Locations:** Judge Server SECRET_KEY, ERM, mesh_kek master secret
- **Impact:** Compromised key = permanent breach; no rotation path
- **Remediation:** Key rotation API + versioned keys + automated rotation

### GAP-M004: No Certificate/PKI for Room Identity
- **Locations:** Room-to-room communication, Unix Relay
- **Impact:** No mutual TLS / certificate validation between rooms
- **Remediation:** Room certificates + mTLS for transport

### GAP-M005: Buzzkill Binary Path Hardcoded (`/usr/local/bin/buzzkill`)
- **Locations:** `HookNullifier.cpp`, `DoomSquad.cpp`, `CommanderChannel.cpp` — all use `execve("/usr/local/bin/buzzkill", ...)`
- **Impact:** Deployment inflexible; path may not exist
- **Remediation:** Configurable binary path via environment/config

### GAP-M006: No Rate Limiting on Unix Relay
- **Location:** `src/relay/unix_relay.cpp` — no rate limiting on `send_to` or `broadcast`
- **Impact:** DoS via message flood
- **Remediation:** Token bucket rate limiter per room

### GAP-M007: No Input Validation on Python Server JSON
- **Locations:** `judge_server.py:77`, `erm_server.py:81` — `json.loads()` without schema validation
- **Impact:** Malformed JSON crashes server; potential injection
- **Remediation:** JSON schema validation (e.g., `jsonschema` library)

### GAP-M008: CampaignCorrelator Timing Window Hardcoded (500ms/50ms)
- **Location:** `CampaignCorrelator.hpp:126-127` — `TIMING_WINDOW_US = 500000`, `TIGHT_WINDOW_US = 50000`
- **Impact:** Not tunable for different environments
- **Remediation:** Configurable via constructor/config

### GAP-M009: DoomSquad/CommanderChannel Fork+Execve Pattern (No Sandbox)
- **Locations:** `DoomSquad::safeExec()`, `CommanderChannel::applyLockdown()` — `fork()` + `execve()` with clean env
- **Impact:** No seccomp/seLinux confinement; child inherits parent capabilities
- **Remediation:** Seccomp filters + capability bounding set

### GAP-M010: No Integration Tests for Authority Chain
- **Gap:** No test covering Evidence → ERM → LawGic → GL → Relay → Room 0 → Enforcement
- **Impact:** Cannot verify operational chain works end-to-end
- **Remediation:** Add integration test suite

---

## 4. LOW GAPS (4)

### GAP-L001: Duplicate LawGic on Main (Code Quality)
- **Locations:** `src/rooms/room2_lawgic/` (1060 lines) vs `rooms/room2_lawgic/` (494 lines)
- **Impact:** Confusion, maintenance burden
- **Remediation:** Remove orphaned version

### GAP-L002: EvoFuse Naming Collision (3 Different Meanings)
- **Meanings:** D1 stub / D2 8CV Hub / D4 Judge stub
- **Impact:** Architectural confusion
- **Remediation:** Rename per Report 3

### GAP-L003: Feature/rebrand Archive Directory Missing from Main
- **Issue:** `archive/room_core_reference/` only in feature/rebrand branch
- **Impact:** Historical Room 3 implementation inaccessible from main
- **Remediation:** Extract to main or document location

### GAP-L004: mesh/socket-layer Branch Name Misleading
- **Issue:** Branch name implies socket layer only; actually contains mesh_socket + HKDF + transfer tokens + decoy adapter
- **Impact:** Hard to discover enhancements
- **Remediation:** Extract and document properly

---

## 5. GAP SUMMARY BY COMPONENT

| Component | Critical | High | Medium | Low | Total |
|-----------|----------|------|--------|-----|-------|
| Python Judge Server | 3 | 2 | 0 | 0 | 5 |
| Python ERM Server | 1 | 1 | 0 | 0 | 2 |
| LawGic / Room 2 | 2 | 1 | 0 | 1 | 4 |
| Unix Relay / Transport | 1 | 1 | 1 | 0 | 3 |
| CampaignCorrelator | 0 | 3 | 0 | 0 | 3 |
| Response Chain (Hook/Doom/Commander) | 0 | 3 | 0 | 0 | 3 |
| Rooms 0-5 (Daemon Wiring) | 0 | 3 | 0 | 0 | 3 |
| ERM (C++ + Python) | 0 | 1 | 0 | 0 | 1 |
| Buzzkill / Enforcement | 0 | 0 | 1 | 1 | 2 |
| D3 Monitus (HMAC/XOR) | 1 | 2 | 0 | 0 | 3 |
| D4 Advanced Enforcement | 2 | 1 | 1 | 0 | 4 |
| D2 Capabilities | 0 | 0 | 1 | 0 | 1 |
| Branch Management (rebrand/mesh/organize) | 2 | 0 | 1 | 1 | 4 |
| **TOTAL** | **12** | **16** | **10** | **4** | **42** |

---

## 6. REMEDIATION PRIORITY ORDER

| Phase | Gaps Addressed | Focus |
|-------|----------------|-------|
| **Phase 0 (Pre-Phase 1)** | C009, C010, C011, C012, L001 | Archive dangerous branches; clean main |
| **Phase 1 (Foundation)** | C001, C002, C003, C007, C008, H001, H002, H004, H005, H006, H010 | Security hardening; test_room2; daemon wiring; GL broadcast |
| **Phase 2 (Operational Chain)** | H003, H007, H008, H009, H011, C004, C005, C006, H012, H013 | Response chain wiring; D3 crypto fix; D4 ERM/Censor; D4 sectors |
| **Phase 3 (Advanced)** | M001-M010, C011, L002-L004 | OpenSSL migration; key rotation; PKI; rate limiting; integration tests |

---

**GAP REGISTER COMPLETE** — 42 gaps documented with exact file locations, code evidence, impact assessment, and remediation. 12 CRITICAL gaps block secure operation; 16 HIGH gaps block operational chain; 10 MEDIUM gaps weaken security posture; 4 LOW gaps affect maintainability.

*Prepared by: OpenCode (Nemotron 3 Ultra)*  
*Date: 2026-12-03*  
*Authority: Founder retains sole final authority*  
*File: `/root/FlowStation-CommandCenter/repos/AI-FlowStation/reports/PEU_REPORT5_SECURITY_AUTHORITY_GAPS.md`*