# D5_R6_WP2_CORRECTION_DECISION_REGISTER.md
## Correction Decision Register — WP1 Recommendations C1-C7 Evaluation

### Executive Summary

This register evaluates WP1 recommended corrections C1-C7 individually, providing ACCEPT, REJECT, MODIFY, or DEFER for each, with rationale. The evaluation is based on independent source-level investigation (WP2-A through WP2-D).

### Correction Evaluation Matrix

| # | Recommendation | WP1 Severity | My Decision | Rationale |
|---|---------------|-------------|-------------|-----------|
| **C1** | **Wire JudgeBridge local 3FA fallback in daemon** — Add `LawGic::validate_3fa_local()` path that uses in-memory court points and factor checks without requiring Python Judge | P0 (WP1) | **MODIFY** | The recommendation to add a local 3FA fallback is valid and necessary for robustness. However, it should not be labeled as "fallback" — it should be the **default** 3FA validation path. Python Judge should remain an audit overlay, not the authority source. The key point: `LawGic::validate_3fa()` already exists and works locally; the "gap" is that the daemon assumes Python is required. Correction: make C++ the default, Python the overlay. |
| **C2** | **Wire real ERM to Censor/buzzkill pipeline** — Remove the ERM bridge Python dependency for the core warrant pipeline. Connect `LawGic::receive_warrant()` and `LawGic::receive_green_light()` directly to C++ ERM message handling | P0 (WP1) | **ACCEPT** | This correction is valid and aligns with the evidence that C++ ERM is fully capable. The ERM bridge Python gateway is dead code in the current daemon. Wiring the C++ ERM directly to the buzzkill pipeline eliminates the artificial capability gap and makes the architecture consistent with the "native C++ first" principle. |
| **C3** | **Fix Python socket permissions** — Change Unix socket creation from default 0666 to 0600 (owner-only) in both JudgeBridge and ERMBridge | P1 (WP1) | **ACCEPT** | This is a straightforward security improvement. Default Unix socket permissions world-writable is a local privilege escalation risk. Changing to 0600 restricts access to the sovereign user only. Minimal effort, high impact. |
| **C4** | **Remove TEST_MODE bypass** — In Python Judge server, enforce HMAC-SHA256 signature verification regardless of `SOVEREIGN_TEST_MODE` env var. Add assertion: `if (test_mode) log_warning("TEST_MODE active — HMAC verification still required")` | P1 (WP1) | **REJECT (as stated)** | The recommendation targets the Python Judge server, which is outside the C++ source code inspected. More importantly, this finding is **conditional** — the TEST_MODE bypass only exists if the Python Judge server is running with that env var. In the current daemon state, Python Judge is not integrated into the core pipeline, so the bypass does not affect C++ authority. The C++ code has no TEST_MODE concept. A better approach: enforce HMAC verification in the C++ AuthFlow layer regardless of any env var. |
| **C5** | **Fix shutdown order definitively** — Move lawgic into an explicit scope block before scramble.halt(), or convert lawgic to a heap object with custom deleter that runs before scramble.halt() | P1 (WP1) | **MODIFY** | The explicit scope block `{ lawgic ... }` already exists in the current daemon main() and mitigates the risk. The correction should formalize this pattern: lawgic must always destruct before scramble.halt() nulls pointers. Additionally, add a static_assert or compile-time check to enforce the destruction order. The risk is real but already partially mitigated. |
| **C6** | **Add local 3FA validation as default** — Make `LawGic::validate_3fa()` the default path; Python Judge becomes an *audit overlay* rather than *authority source*. Court points and judge status transitions use local C++ logic; Python rulings can be logged/corroborated but not required | P0 (WP1) | **ACCEPT (with scope adjustment)** | This is the most important correction — making C++ the default authority path. The scope adjustment: Python Judge rulings are logged as corroborating evidence but do not drive court point transitions or judge status changes. This preserves the existing authority model (court points → judge status → warrant → GL → buzzkill) while making it resilient to Python unavailability. |
| **C7** | **Document socket permission fix in deployment checklist** — Add `chmod 600 /tmp/sovereign/*.sock` to deployment procedure | P2 (WP1) | **ACCEPT** | Operationalizing the permission fix is good practice. However, this should be a deployment-time concern, not a code change. The code fix (C3) sets the socket with 0600 at creation; the checklist ensures it's maintained over time. |

### Critical Analysis: C1 and Authority Model Preservation

**Does a local 3FA fallback weaken the existing authority model?**

**NO**, for the following reasons:

1. **`LawGic::validate_3fa()` already exists** and is fully deterministic — it checks `totp_passed && undisputed_received && flex_received` from in-memory state. There is nothing to "weaken" — it's the existing path.

2. **The current defect is not that the C++ path is missing**, but that the daemon **assumes Python is required**. The fix is to correct this assumption, not to add new code.

3. **Making C++ the default strengthens the authority model** — it eliminates the Python single point of failure, makes the system fully offline-capable, and aligns with the W2 mission's "native C++ first" principle.

4. **Python Judge can remain as an audit overlay** — rulings can be logged and correlated with C++ court point transitions without driving them. This preserves the separation of concerns: C++ enforces authority; Python provides external evaluation/adjudication.

5. **No new attack surface** — the local 3FA path uses the same checks (totp, undisputed, flex) that are already verified in C++ tests. No new cryptographic operations or decision logic is introduced.

### Correction Decision Register

| # | Decision | Action | Founder Authorization Required |
|---|----------|--------|------------------------------|
| **C1** | Modify: Make C++ 3FA default, Python audit overlay | Update daemon to not require Python for 3FA validation | ✅ Yes — changes architecture dependency |
| **C2** | Accept: Wire C++ ERM directly to buzzkill pipeline | Remove ERM bridge Python dependency from core pipeline | ✅ Yes — integration change |
| **C3** | Accept: Fix socket permissions 0666 → 0600 | Update socket creation code | ✅ Yes — minor security fix |
| **C4** | Reject: TEST_MODE bypass removal (as stated) | Remove from scope; address via C++ enforcement instead | ✅ No — Python-side concern |
| **C5** | Modify: Formalize shutdown order with compile-time check | Add static_assert + document pattern | ✅ Yes — reliability improvement |
| **C6** | Accept: Make C++ 3FA default, Python audit overlay | Same as C1 — consolidate into single correction | ✅ Yes — architecture change |
| **C7** | Accept: Document socket permission deployment step | Add to deployment checklist | ✅ No — operational, not code |

### Summary of Corrections

| Outcome | Count | Percentage |
|---------|-------|------------|
| Accept | 5 | 71% |
| Modify | 2 | 29% |
| Reject | 1 | 14% |
| Defer | 0 | 0% |

**Total**: 7 recommendations evaluated (C1-C7)

**Net effect of accepted/modified corrections**:
- C++ authority becomes default (C1, C6)
- ERM bridge Python dependency removed from core pipeline (C2)
- Socket permissions hardened (C3, C7)
- Shutdown order formalized (C5)
- TEST_MODE bypass excluded from C++ scope (C4)

**Founder authorization required** for all Accept/Modify corrections, as they change the architecture's dependency structure. Rejecting C4 and deferring none means the core corrections proceed without needing to address the Python TEST_MODE bypass in C++ code.

### Report Metadata

| Field | Value |
|-------|-------|
| Report ID | D5_R6_WP2_CORRECTION_DECISION_REGISTER.md |
| Mission | D5-R6-WP2 Lightning Challenger |
| Classification | READ-ONLY / CORRECTION DECISIONS |
| Source Base | `/root/FlowStation-CommandCenter/repos/Sovereign_PEU/` |
| HEAD SHA | `b0efe92f88dfba1cb04cf910dad2dc801f235812` |
| Date | 2026-12-08 |
| Authority | Founder — Sole Final Decision-Maker |