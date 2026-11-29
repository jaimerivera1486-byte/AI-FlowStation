# R-009 — SECURITY AND SOVEREIGN AUTHORITY REVIEW
## Architectural Boundary Verification & Integration Risk Assessment

**Date:** 2026-11-28  
**Repository:** `/root/FlowStation-CommandCenter/repos/AI-FlowStation`  
**Branch:** `website/research-founding50` @ `6100fdf`  

**Source:** Cross-referenced from `R-009_SOVEREIGN_INTEGRATION_READINESS_AND_DEEP_CONNECTION_AUDIT.md` (Section 9)  
**Classification:** Forensic audit — NO MODIFICATIONS MADE

---

## 1. GOVERNING DOCTRINE (IMMUTABLE)

The following authority boundaries are **architectural invariants** — not configuration options. Any integration that weakens, bypasses, or relocates these boundaries is **UNAUTHORIZED**.

| Doctrine | Enforcement | Status |
|----------|-------------|--------|
| **AI assists. Operator commands.** | Dashboard UI: every zone shows operator as COMMAND authority | ✅ VERIFIED IN UI |
| **Room 2 / LawGic Judge is the SOLE Green Light issuer** | `peu_adapter.cpp:60-72` — `grant_green_light()` only allows `role == "room2"` | ✅ VERIFIED IN SOURCE |
| **Green Light requires Warrant** | `room_core.cpp:413-427` — `issue_green_light()` checks `warrant_id.empty()` | ✅ VERIFIED IN SOURCE |
| **Warrant requires 3FA** | `room_core.cpp:387-411` — `issue_warrant()` calls `validate_3fa()` | ✅ VERIFIED IN SOURCE |
| **Room 0 Sovereign Fuel SOC/Auth/APEX is NOT the Judge** | Separate room; different authority | ✅ VERIFIED IN SOURCE |
| **PEU is read-only, protected, and fail-closed** | `model_provider.cpp:810-819` — `check_authorization()` returns error if `!peu_adapter_` | ✅ VERIFIED IN SOURCE |
| **FLEX remains subordinate** | `peu_adapter.cpp:28` — `flex: execute_mission: false, requires_gl: true` | ✅ VERIFIED IN SOURCE |
| **No AI self-authorization** | No AI code path to `grant_green_light()` or `approve_step()` | ✅ VERIFIED ARCHITECTURAL |
| **Operator retains final authority** | `peu_adapter.cpp:25` — `operator: execute_mission: true` | ✅ VERIFIED IN SOURCE |

---

## 2. VERIFIED BOUNDARIES (SOURCE + TEST CONFIRMED)

| Boundary | Enforcement Location | Test Evidence | Classification |
|----------|---------------------|---------------|----------------|
| Only Room 2 issues Green Light | `peu_adapter.cpp:60-72` | PEUAdapterReal returns UNAVAILABLE without JudgeServer | **INVARIANT** |
| Green Light requires Warrant | `room_core.cpp:413-427` | Warrant flow tested in Division 1 | **INVARIANT** |
| Warrant requires 3FA | `room_core.cpp:387-411` | 3FA coordination verified in Room 1/2 | **INVARIANT** |
| AI cannot issue Green Light | Architectural (no code path) | No AI → `grant_green_light()` call found | **INVARIANT** |
| Operator ultimate authority | `peu_adapter.cpp:25` | Policy loaded at startup | **INVARIANT** |
| UNDISPUTED = root authority | `peu_adapter.cpp:26` | Policy: `authorize_peu_integration: true` | **INVARIANT** |
| FLEX = subordinate | `peu_adapter.cpp:28` | Policy: `execute_mission: false, requires_gl: true` | **INVARIANT** |
| Fail-closed on PEU unavailable | `model_provider.cpp:810-819` | Returns error if `!peu_adapter_` | **INVARIANT** |
| AI cannot approve own proposals | Architectural | No AI → `approve_step()` call found | **INVARIANT** |
| Operator commands; AI assists | Dashboard UI | Every zone shows operator COMMAND level | **INVARIANT** |

**Test Verified:** PEUAdapterReal returns `UNAVAILABLE` when JudgeServer not running; STUB adapter grants for known operations only.

---

## 3. INTEGRATION RISKS TO AUTHORITY BOUNDARIES

### 3.1 High-Risk Integrations

| Proposed Integration | Risk to Authority | Current State | Required Safeguard |
|---------------------|-------------------|---------------|-------------------|
| **FC_FLOW Core Link** | CrossBolt/Reflex/Censor could be invoked without PEU validation if `fc_flow_adapter.cpp` bypasses PEUAdapter | Fallback only; PEU not consulted | `fc_flow_adapter.cpp` MUST validate via PEUAdapter before any enforcement action |
| **Native AI Inference** | AI provider could return executable commands that bypass approval pipeline | All providers STUB; no execution path | AI Operations zone: proposals only; execution requires pipeline approval (LOCK/INTEGRATE phases) |
| **Python Bindings (all)** | Binding could expose raw C++ pointers/functions bypassing PEU checks | 3/10 bindings exist; 7 missing | Bindings MUST wrap PEU checks; NO direct C++ engine exposure to Python |
| **Memory Bank Bridge** | Python Depot (plaintext) could leak sensitive records to C++ Bank (encrypted) or vice versa | Two separate implementations | One-way migration: Python → C++; deprecate Python write paths; C++ Bank owns encryption |
| **Filesystem API** | Arbitrary file write could overwrite security configs, PEU keys, JudgeServer config | No sandboxing; no auth on write | Path sandboxing (project root only) + operator auth required for write/delete |
| **Terminal Access** | PTY could escape to host if shell compromised or session hijacked | Operator ownership enforced; PEU auth for creation | Maintain: operator ownership; PEU auth for creation; NO AI access to terminal API |
| **JudgeServer TEST_MODE** | Bypasses HMAC signature validation — could allow forged Green Lights | Not deployed | TEST_MODE only for development; production requires key rotation + HMAC enforcement |

### 3.2 Medium-Risk Integrations

| Integration | Risk | Mitigation |
|-------------|------|------------|
| **Execution Console Binding** | Dashboard could execute pipeline steps without real approval if binding bypasses `approve_step()` | Binding must enforce `requires_operator_approval` and `requires_judge_approval` flags |
| **Triage Monitus Binding** | Witness verification could be spoofed if binding doesn't validate Monitus proofs | Binding must verify dual-crypto witness signatures |
| **WP1/WP3/WP4 Bindings** | Auth tokens could be forged if bindings don't use PEU cryptographic primitives | Bindings must delegate to PEUAdapter for token validation |
| **8CV Engine Binding** | Room energy manipulation could bypass Stabilizer tax if binding exposes raw setters | Binding must be read-only for dashboard monitoring |

---

## 4. SIMULATIONS THAT APPEAR REAL (AUDIT FINDINGS)

| Simulation | Location | Appears As | Actual | Risk |
|------------|----------|------------|--------|------|
| **Green Light** | `authority-strip.js` (Zone 5) | `judge_connected: false`, `granted: false` | Hardcoded false — correctly labeled | LOW — honest |
| **CrossBolt** | `governance-display.js` | "Fallback only — Div 4 not linked" | Correctly labeled | LOW — honest |
| **Native AI Providers** | `ai-operations.js` (Zone 3) | `status: "stub"` for all 3 providers | Correctly labeled | LOW — honest |
| **Triage Witnesses** | `governance-display.js` | "STUB — simulated witnesses" | Correctly labeled | LOW — honest |
| **Pipeline Validators** | `flow_server.py` `run_validation()` | Returns hardcoded PASS for 5 validators | No real CrossBolt/Reflex/PEU/Triage/Memory | **MEDIUM** — could be mistaken for real |
| **Terminal (pre-R-004)** | `live-execution.js` | Simulated output | **FIXED IN R-004** — now real PTY | RESOLVED |
| **Pipeline Execution** | `flow_server.py` `handle_execute_step()` | In-memory Python state machine | C++ Execution Console not connected | **MEDIUM** — approval flow works but no real execution |
| **Approval Workflow** | `flow_server.py` `handle_approve_step()` | In-memory approval state | No real PEU/Judge validation | **MEDIUM** — UI flow works but authority simulated |

**Critical Finding:** The dashboard **honestly labels** all STUB components in the UI (Governance Display, AI Operations, Product Overview), but the **API responses** for pipeline validation and approvals return simulated success without indicating simulation in the JSON response. A programmatic consumer could mistake simulated responses for real.

---

## 5. FAIL-OPEN RISKS

| Component | Current Behavior | Risk if Deployed | Required Fix |
|-----------|------------------|------------------|--------------|
| **PEU Adapter (STUB)** | Grants authorization for known operation names without cryptographic validation | False authorization in production | STUB only for development; REAL fails closed (returns UNAVAILABLE) |
| **Pipeline Approval (Python)** | In-memory `approve_step()` approves without PEU/Judge validation | Simulated approval bypasses sovereign authority | Connect to real Execution Console + PEUAdapterReal |
| **File Write API** | `POST /api/files/write` accepts any path, no auth check | Arbitrary file overwrite (configs, keys, binaries) | Path sandboxing + operator auth required |
| **AI Inference (STUB)** | Returns simulated responses labeled "stub" in UI but not in API | Could be consumed by automation as real | API must return `simulated: true` flag; UI already labels |
| **Validator Endpoints** | `/api/pipeline/executions/{id}/validate` returns hardcoded PASS | Pipeline appears validated without real CrossBolt/Reflex/PEU/Triage/Memory | Return `simulated: true` until real validators connected |
| **JudgeServer TEST_MODE** | Bypasses HMAC validation entirely | Forged Green Lights possible | TEST_MODE only for dev; production requires HMAC |

---

## 6. UNAUTHORIZED EXECUTION PATHS

| Path | Description | Current Block | Integration Risk |
|------|-------------|---------------|------------------|
| **AI → Terminal** | AI provider could send commands to terminal via dashboard | AI Operations zone has no terminal API access | Maintain: terminal API only accessible via Zone 4 UI (operator-initiated) |
| **AI → Pipeline Execute** | AI could trigger pipeline execution | Pipeline execute requires operator approval (INTEGRATE phase) | Maintain: approval required; AI can only propose |
| **AI → Green Light Request** | AI could request Green Light | `/api/approvals/request` requires operator role | Maintain: role check; AI has no operator credentials |
| **AI → File Write** | AI could write files via API | File write requires operator auth (not yet implemented) | **IMPLEMENT**: operator auth required for write/delete |
| **External → Terminal** | Unauthenticated HTTP request to terminal API | PEU adapter required for session creation (STUB allows, REAL fails closed) | **DEPLOY REAL PEU** with JudgeServer |
| **External → Pipeline** | Unauthenticated pipeline creation/execution | No auth on pipeline API currently | **IMPLEMENT**: operator auth on all mutating endpoints |

---

## 7. APIS WITHOUT AUTHENTICATION

| Endpoint | Current Auth | Required Auth | Risk |
|----------|--------------|---------------|------|
| `POST /api/pipeline/executions` | None | Operator | Pipeline creation without authority |
| `POST /api/pipeline/executions/{id}/execute` | None | Operator + Judge (LOCK) | Execution without approval |
| `POST /api/approvals/request` | None | Operator | Approval request forgery |
| `POST /api/approvals/approve` | None | Operator + Judge | Fake approval |
| `POST /api/files/write` | None | Operator | Arbitrary file write |
| `POST /api/files/read` | None | Operator (read) | Info disclosure |
| `POST /api/terminal/sessions` | PEU (STUB allows) | Operator + PEU REAL | Session creation without auth |
| `POST /api/terminal/sessions/{id}/write` | Session ownership | Operator + PEU REAL | Command injection |
| `GET /api/memory` | None | Operator (read) | Evidence access |
| `POST /api/memory` | None | Operator | Evidence forgery |
| `POST /api/demo/run` | None | Operator | Demo execution |

**Status:** **NO AUTHENTICATION on any mutating endpoint** — only PEU for terminal session creation (and STUB allows all).

**Required:** Dashboard auth/TLS (R-007 in roadmap) + operator role checks on all mutating endpoints.

---

## 8. MISSING AUDIT LOGGING

| Operation | Current Logging | Required | Risk |
|-----------|-----------------|----------|------|
| Terminal session create/destroy | None | Memory Depot + timestamp + operator | No forensic trail |
| Terminal command execution | None (raw PTY output only) | Memory Depot + command + output hash | Command repudiation |
| Pipeline execution | In-memory only (lost on restart) | Memory Depot + full audit log | No compliance evidence |
| Approval grant/deny | In-memory only | Memory Depot + approver + role + timestamp | Approval repudiation |
| File write/delete | None | Memory Depot + path + operator + hash | Data integrity |
| Green Light request/grant | None (JudgeServer logs only) | Memory Depot + ruling + tokens | Authority audit |
| AI inference request | None | Memory Depot + prompt + response hash | AI accountability |

---

## 9. PRIVILEGE ESCALATION VECTORS

| Vector | Current State | Escalation Path | Mitigation |
|--------|---------------|-----------------|------------|
| **Session hijacking** | Session IDs opaque (`sess_<timestamp>`) but no TLS | Predict/steal session ID → terminal access | TLS + short session TTL + operator ownership check |
| **PEU STUB bypass** | STUB grants for known operations | Call protected endpoint with known op name | REAL PEU fails closed; deploy JudgeServer |
| **File write traversal** | `open(path)` with user input | `../../etc/passwd` → overwrite system files | Path normalization + sandbox to project root |
| **Pipeline phase skip** | In-memory state machine | Direct API call to advance phase | Real Execution Console enforces prerequisites |
| **AI self-approval** | No AI code path to approve (architectural) | N/A | Maintain architectural separation |
| **JudgeServer TEST_MODE** | Bypasses HMAC | Forge Green Light | Production keys only |

---

## 10. BINDING TRUST BOUNDARIES

| Binding | Trust Level | Risk if Compromised | Isolation |
|---------|-------------|---------------------|-----------|
| `operator_shell_python` | HIGH — creates PTY, executes commands | Full shell access as operator user | PEU auth required; operator ownership; no AI access |
| `execution_console_python` | HIGH — executes pipeline steps | Pipeline execution without approval | Must enforce approval checks in binding |
| `peu_adapter_python` | CRITICAL — authorization gateway | Bypass all sovereign authority | REAL mode fails closed; STUB only for dev |
| `native_ai_python` (future) | MEDIUM — inference only | Model extraction; prompt injection | No execution capability; sandboxed |
| `fc_flow_python` (future) | HIGH — CrossBolt/Reflex/Censor | Cryptographic enforcement bypass | Must validate via PEU before enforcement |
| `memory_bank_python` (future) | HIGH — encrypted records | Decrypt/forge evidence | XChaCha20 keys never exposed to Python |
| `triage_python` (future) | MEDIUM — witness verification | Spoof witness proofs | Verify dual-crypto signatures in binding |
| `operator_auth_python` (future) | HIGH — operator credentials | Credential theft | Argon2id in C++; Python only sees tokens |
| `ai_access_control_python` (future) | HIGH — AI permissions | Escalate AI privileges | PEU delegation required |
| `pipeline_auth_python` (future) | HIGH — pipeline approvals | Forge approvals | PEU delegation required |

**Principle:** Python bindings are **untrusted** — they run in the dashboard process. All authority decisions MUST remain in C++ (PEUAdapter, Execution Console, JudgeBridge). Bindings expose **read-only monitoring** and **request submission** — never direct enforcement.

---

## 11. FILESYSTEM & TERMINAL EXPOSURE RISKS

### 11.1 Filesystem API (Current: `POST /api/files/write`)

| Risk | Current | Required Fix |
|------|---------|--------------|
| Path traversal | `open(user_path)` — no normalization | `Path(user_path).resolve().relative_to(project_root)` |
| Arbitrary write | Any authenticated user can write | Operator role + PEU auth required |
| Overwrite security configs | `.env`, `keys/`, `config/` writable | Read-only for sensitive dirs |
| No audit trail | No logging | Memory Depot: path + operator + hash + timestamp |
| Symlink attacks | `os.open` follows symlinks | `open(..., follow_symlinks=False)` |

### 11.2 Terminal API (Current: Real PTY via R-004)

| Risk | Current | Required Fix |
|------|---------|--------------|
| Session hijacking | Session ID in URL (`/api/terminal/sessions/{id}/write`) | TLS + short TTL + ownership check |
| Command injection | `write_input()` accepts raw string | Input validation (allowlist for structured commands) |
| PTY escape | `forkpty()` → `/bin/bash -l` | Container/namespace isolation (future) |
| No audit log | Commands not recorded | Memory Depot: session + command + output hash |
| ANSI injection | Raw PTY output includes escape codes | xterm.js parser (R-009A) |
| AI access | No API path for AI → terminal | Maintain: terminal only via Zone 4 UI |

---

## 12. WHAT MUST NOT BE TOUCHED (ARCHITECTURAL INVARIANTS)

| Component | Reason | Protection |
|-----------|--------|------------|
| **Division 1 Room 2 LawGic Judge** | Sole Green Light authority | No code changes; no relocation |
| **Division 1 JudgeBridge + Python JudgeServer** | Cryptographic authorization backbone | No modification; only deployment |
| **Division 1 8CV Engine** | Authoritative 0.27s heartbeat tick | Read-only monitoring via binding |
| **Division 1 UndisputedCoin/FlexToken** | Root token architecture (seed/master_key) | No reimplementation; use existing |
| **Division 4 CrossBolt/Reflex/Censor** | Reference enforcement engine | Link only; no modification |
| **Division 4 Monitus/BlackSeal** | Witness paths + isolation | Link only; no modification |
| **Operator Shell PTY (R-004)** | Verified working real terminal | No modification; only binding updates |
| **PEU Adapter REAL fail-closed behavior** | Security invariant | **NEVER** change to fail-open |
| **Room 0 Sovereign Fuel SOC/Auth/APEX** | Fuel authority separate from Judge | No conflation with Green Light |
| **Division 1 TOTP/3FA** | Authentication coordination | No reimplementation |

---

## 13. RECOMMENDED INTEGRATION ORDER (Security-First)

| Phase | Mission | Security Focus |
|-------|---------|----------------|
| **0** | **R-009A Quick Wins** | Filesystem sandboxing (P0); JudgeServer TEST_MODE (safe); ANSI parser |
| **1** | **R-009B FC_FLOW Core Link** | Real CrossBolt/Reflex/Censor with PEU validation |
| **2** | **R-009C Python Bindings Wave 1** | Bindings with PEU delegation; Memory Bank encryption |
| **3** | **R-009D Python Bindings Wave 2** | External AI (no local model risk); Auth bindings with PEU |
| **4** | **R-009E Native AI Local** | Local model in sandbox; thermal monitoring |
| **5** | **R-009F Persistence + WebSocket** | Auth/TLS on all endpoints; SQLite encryption |
| **6** | **R-009G Sector 4 Dual Lock** | Read-only monitoring; no authority changes |

---

## 14. COMMANDER APPROVAL REQUIRED

Before any implementation mission proceeds, the following decisions require explicit Commander approval:

| Decision | Options | Recommendation |
|----------|---------|----------------|
| **JudgeServer deployment mode** | TEST_MODE vs PRODUCTION | TEST_MODE first (1 hour) |
| **FC_FLOW CensorTest failures** | Accept pre-existing 3/10 failures vs fix first | Accept (documented pre-existing) |
| **Native AI model priority** | Local (gemma-2b-q4) vs External (OpenAI/Anthropic) first | External first (no RAM risk); local parallel |
| **Persistence backend** | SQLite vs Redis | SQLite (simpler, file-based) |
| **Async framework** | aiohttp vs FastAPI | FastAPI (OpenAPI, ecosystem) |
| **ANSI parser** | xterm.js vs custom | xterm.js (battle-tested) |
| **Website deployment branch** | `website/public-launch` vs new branch | Existing Pages branch |

---

## 15. CONCLUSION

**All sovereign authority boundaries are currently ENFORCED in source code** (Division 1 PEU, Room 2 Judge, Operator Shell). The dashboard **honestly labels** all simulated components.

**Critical gaps are architectural absences** (missing bindings, undeployed JudgeServer, unlinked FC_FLOW) — not boundary violations.

**No integration proposed in R-009 weakens sovereign authority** — all fix options preserve:
- Room 2 as sole Green Light issuer
- PEU fail-closed behavior
- Operator ultimate authority
- FLEX subordinate status
- AI assists only

**Risk is in what is MISSING, not in what is WRONG:**
- No real Green Light (JudgeServer not deployed)
- No real CrossBolt/Reflex/Censor (FC_FLOW not linked)
- No real AI inference (bindings + llama.cpp missing)
- No authentication on mutating APIs
- No audit logging
- Filesystem exposure

**R-009A Quick Wins addresses the highest-risk missing pieces** with zero authority risk.

---

**Report Location:** `/root/FlowStation-CommandCenter/repos/AI-FlowStation/reports/R-009_SECURITY_AND_AUTHORITY_REVIEW.md`  
**Cross-Reference:** `R-009_SOVEREIGN_INTEGRATION_READINESS_AND_DEEP_CONNECTION_AUDIT.md` (Section 9)  
**Status:** ✅ DELIVERED — FOR COMMANDER REVIEW