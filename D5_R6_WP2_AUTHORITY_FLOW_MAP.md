# D5_R6_WP2_AUTHORITY_FLOW_MAP.md
## Authority Flow Map — Sovereign PEU Ultra Build

### Executive Summary

This map traces the complete authoritative decision boundary in the current Ultra Build implementation, identifying where authority is established, evaluated, transferred, and enforced. The map confirms that **all authoritative decisions flow through native C++17 code** — Python bridges provide supporting capabilities but are not part of the authoritative chain.

### Authority Flow Diagram

```
┌─────────────────────────────────────────────────────────────────┐
│  SOVEREIGN PEU — AUTHORITY FLOW MAP                             │
│  (All arrows show actual execution paths in current daemon)      │
└─────────────────────────────────────────────────────────────────┘
```

```
┌───────────────────┐     ┌─────────────────────┐     ┌───────────────────┐
│  TOKEN ENGINE     │     │   FUEL FLOW         │     │ GATE STATS        │
│  (HMAC-SHA256)    │     │ (150 units/sec regen│     │ (hit/miss rates)  │
│  verify_flex()    │     │  3/10 ping rule)    │     │ hit_rate/miss_rate│
└───────────────────┘     └─────────────────────┘     └───────────────────┘
        │                       │                       │
        │                       │                       │
        ▼                       ▼                       ▼
┌───────────────────┐     ┌─────────────────────┐     ┌───────────────────┐
│   PREDATOR GATE   │     │   LAWGIC (Room 2)   │     │   BUZZKILL        │
│   (token gate)    │     │   (Judge authority) │     │   (enforcement)   │
│   check_fuel()    │◀────│   validate_3fa()    │◀────│   execute()       │
│   record_result() │     │   score_to_level()  │     │   has_warrant()   │
└───────────────────┘     │   add_court_points│     │   has_green_light│
        │                 │   decay_court_score│     │   execute_zero_tol│
        ▼                 │   score_to_level   │     │   .execute()      │
┌─────────────────────────────────────────────────────────────────────┐
│                        COURT POINTS ESCALATION LADDER               │
│  CHALLENGE(1) → ENGAGE(5) → GREEN_LIGHT(10) → WARRANT(20) → WAR_MODE │
│  Decay: 1 point per quiet interval (configurable threshold)         │
└─────────────────────────────────────────────────────────────────────┘
                 ▲                           ▲                           ▲
                 │                           │                           │
                 │                           │                           │
        ┌─────────────────────┐  ┌─────────────────────┐  ┌─────────────────────┐
        │   ERM (C++ native)  │  │   GREEN LIGHT TRIG  │  │   UNIX RELAY        │
        │   (bounded arrays)  │  │   (warrant→GL→buzzkill)│  │   (KEK-HMAC IPC)    │
        │   receive_warrant() │  │   issue_warrant()   │  │   sign_wire_msg()   │
        │   has_warrant()     │  │   issue_green_light()│  │   verify_wire_msg() │
        │   has_green_light()│  │                     │  │                     │
        └─────────────────────┘  └─────────────────────┘  └─────────────────────┘
                 │                           │                           │
                 │                           │                           │
        ┌─────────────────────┐  ┌─────────────────────┐  ┌─────────────────────┐
        │   LAWGIC::receive   │  │   LAWGIC::issue_warrant│  │   RELAY MESSAGE     │
        │  _warrant(w,ts)     │  │   (LawGic→ERM→GL→Buzzkill)│  │   WARRANT: id       │
        │   → erm_->receiv    │  └─────────────────────┘  │   GREEN_LIGHT: gl   │
        │   ernt_warrant()    │                            │                     │
        └─────────────────────┘                            └─────────────────────┘
                                                           ▲
                                                           │
                                                           │ (gl_trigger callback)
                                              ┌─────────────────────┐
                                              │   BUZZKILL EXECUTE  │
                                              │   (target, mode,   │
                                              │    reason, now_ms)  │
                                              │   → NO_WARRANT/OK/DENIED/ESCALATED/SELF_DEFENSE │
                                              └─────────────────────┘
```

### Detailed Call Paths

#### 1. Token Validation → 3FA → Court Points → Warrant Eligibility

```
TokenEngine::verify_flex(token, now_ms)
  → bool result (HMAC-SHA256 compare + factor check)
  → if passed: LawGic::add_court_points(target, 1, now_ms)
    → court_score++
    → if court_score >= threshold: warrant eligible
    → LawGic::score_to_level(score) → L1-L5
    → if level >= GREEN_LIGHT(10): GL can be issued
    → Buzzkill::execute(target, mode, reason, now_ms)
      → if erm_->has_warrant(target) ∧ erm_->has_green_light(target):
          → BuzzResult::OK (execution authorized)
      → else: BuzzResult::NO_WARRANT or DENIED
```

**Authority established at**: TokenEngine HMAC-SHA256 verification (C++17)
**Authority evaluated at**: LawGic score-to-level + court point thresholds (C++17)
**Authority enforced at**: Buzzkill execute() condition check (C++17)

#### 2. Evidence → Warrant → GL → Buzzkill Pipeline

```
ErmBridge::submit_evidence(session, target, items)
  → ErmBridge::score_with_erm() → sends JSON to Python ERM socket
    → On socket failure: score=0.0, passed=false (fail-closed)
    → On success: ERM returns score 0.0-1.0
    → if score >= WARRANT_SCORE_THRESHOLD: score_passed=true
      → ErmBridge::process_scored_bundle(scored)
        → relay.send_to(2, WARRANT, "EVIDENCE_REQUEST|payload")
        → LawGic::receive_warrant(w, now_ms) → erm_->receive_warrant(w, now_ms)
          → warrant stored in ERM bounded array (MAX=64)
        → GreenLightTrigger::issue_green_light(gl, w, now_ms)
          → gl stored in ERM bounded array (MAX=32)
        → Buzzkill::execute(target, mode, reason, now_ms)
          → if has_warrant ∧ has_gl: OK
          → else: DENIED
```

**NOTE**: `submit_evidence()` is **dead code** in current daemon — no callsite. The pipeline exists but is not activated. C++ ERM independently manages warrants/GLs without Python.

**Authority established at**: LawGic::receive_warrant() → erm_->receive_warrant() (C++17)
**Authority evaluated at**: GreenLightTrigger + Buzzkill condition check (C++17)

#### 3. 3FA Authentication Flow

```
AuthFlow::request_auth(user_id, email, location)
  → relay.send_to(2, AUTH_REQUEST, payload)
  → AuthFlow::handle_auth_request(AUTH_REQUEST msg)
    → Rooms 3,4,5: email_checker/location_checker → send TOKEN_PASS to Room 2
    → Room 1: cert_checker → send TOKEN_PASS to Room 2
  → AuthFlow sets judge_ruling callback
    → (callback set but never invoked in current code)
    → if invoked: AuthJudgeRuling (coin_verified, flex_verified, factors_complete)
  → AuthFlow::is_granted(session_id) → state == GRANTED
  → AuthFlow::get_totp_pass(session_id) → AuthTOTPPass result
```

**Authority established at**: AuthUndisputedToken.valid() ∧ AuthFlexToken.valid() (C++17, factor checks)
**Authority evaluated at**: AuthFlow state transitions (C++17)
**NOTE**: JudgeBridge → Python Judge → ruling pathway is set up but never invoked

### Authority Boundary Markers

| Boundary | Location | Description |
|----------|----------|-------------|
| **TOKEN AUTHORITY** | TokenEngine::verify_flex() | HMAC-SHA256 comparison + factor check. All C++17. Deterministic. |
| **3FA AUTHORITY** | LawGic::validate_3fa() | Three boolean ANDs from in-memory state. All C++17. Deterministic. |
| **WARRANT AUTHORITY** | ERM::receive_warrant() + Buzzkill::has_warrant() | Bounded std::array storage, C++17. Deterministic. |
| **GREEN LIGHT AUTHORITY** | GreenLight::valid() + Buzzkill::has_green_light() | 5 validity checks (executed+expired, warrant+target match, etc.). C++17. Deterministic. |
| **EXECUTION AUTHORITY** | Buzzkill::execute() | Returns BuzzResult enum: OK/DENIED/NO_WARRANT/ESCALATED/SELF_DEFENSE. C++17. Deterministic. |
| **JUDGE STATUS AUTHORITY** | LawGic::judge_status_ transitions | ACTIVE→PROBATION→WAR_MODE via court point thresholds. C++17. Deterministic. |
| **COURT SCORE AUTHORITY** | LawGic::court_score_ + decay_court_score() | Counter-based, 1 point per quiet interval. C++17. Deterministic. |

### Failure Modes & Fallback Behavior

| Failure Scenario | Current Behavior | Fail-Closed | C++ Fallback Available |
|-----------------|-----------------|-------------|-----------------------|
| Python Judge unavailable | All 3FA validation continues via C++ LawGic::validate_3fa() | ✅ Yes | ✅ LawGic::validate_3fa() |
| Python ERM unavailable | ERM bridge fail-closed: score=0.0, no warrants issued | ✅ Yes | ✅ C++ ERM manages warrants natively |
| Unix socket connection refused | Same as Python unavailable | ✅ Yes | ✅ All C++ pathways independent |
| LawGic.shutdown() called | Threads join; lawgic destructor risk (mitigated by scope block) | ✅ Yes (with scope block) | ✅ Yes |
| Clock skew in distributed mesh | System clock used; risk of invalid expiry comparisons | ⚠️ Conditional | ✅ Monotonic clock could be adopted |
| Bearer token replay | HMAC-SHA256 constant-time compare prevents replay | ✅ Yes | ✅ Yes |

### Non-Authoritative Pathways (Python Overlays)

| Pathway | Status | Role |
|---------|--------|------|
| JudgeBridge → Python Judge → AuthJudgeRuling | Set up but never invoked | Optional audit overlay |
| ERMBridge → Python ERM → Evidence scoring | `submit_evidence()` never called | Optional scoring layer |
| Python TEST_MODE bypass | Environment variable skips HMAC verification | Security risk; Python-only |
| AuthFlow recertification | Functional when Python running | Recovery support, not authoritative |

### Key Findings

1. **All authority is native C++17** — no Python dependency for core decisions
2. **Python bridges are optional overlays** — pathways exist but are not wired into core decision pipeline
3. **Fail-closed behavior is intrinsic** — denial defaults to C++ logic, not Python availability
4. **No single point of failure in core** — all 6 engines function independently
5. **The authoritative decision boundary is entirely within** `src/rooms/room2_lawgic/room_core.cpp`, `src/burners/erm.cpp`, and `src/burners/buzzkill.cpp`

### Map Metadata

| Field | Value |
|-------|-------|
| Report ID | D5_R6_WP2_AUTHORITY_FLOW_MAP.md |
| Mission | D5-R6-WP2 Lightning Challenger |
| Classification | READ-ONLY / AUTHORITY MAP |
| Source Base | `/root/FlowStation-CommandCenter/repos/Sovereign_PEU/` |
| HEAD SHA | `b0efe92f88dfba1cb04cf910dad2dc801f235812` |
| Date | 2026-12-08 |
| Authority | Founder — Sole Final Decision-Maker |

---