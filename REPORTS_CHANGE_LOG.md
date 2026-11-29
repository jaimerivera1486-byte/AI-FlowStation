# R-013 Engineering Improvements — Change Log

## Build Date: 2026-11-29

## Changes Made (3 files in FC_FLOW- core_engine)

### 1. censor.cpp — Warrant/Green Light null-safety fix
**Problem**: When `erm_` pointer is nullptr, the `erm_ &&` guard in `enforce()` causes the warrant and green light checks to be skipped entirely, returning `CensorResult::CLEAR` instead of `CensorResult::NO_WARRANT`. This means the Censor can operate without a valid warrant when the ERM (Ecosystem Reactive Mesh) is not configured.

**Fix**: Changed the check from `if (erm_ && !erm_->has_warrant(...))` to `bool warrant_valid = (erm_ && erm_->has_warrant(...)); if (!warrant_valid)` — so that when `erm_` is nullptr, `warrant_valid` is false and `NO_WARRANT` is returned. Same fix applied to green light check.

**Files**: `repos/FC_FLOW-/core_engine/src/enforcement/censor.cpp`

### 2. censor.cpp — Zero tolerance incident type expansion
**Problem**: `enforce_zero_tolerance()` only accepted 4 incident types (ROOM_FALL, ACCOUNT_TAKEOVER, HOSTILE_CONNECT, MESH_PROBE), rejecting TOKEN_FORGE, FUEL_DRAIN, REPLAY_ATTACK as "not a zero tolerance incident".

**Fix**: Added the three missing incident types to the valid list. Now all 7 incident types (ROOM_FALL, ACCOUNT_TAKEOVER, HOSTILE_CONNECT, MESH_PROBE, TOKEN_FORGE, FUEL_DRAIN, REPLAY_ATTACK) are accepted for zero tolerance enforcement.

**Files**: `repos/FC_FLOW-/core_engine/src/enforcement/censor.cpp`

### 3. PEU adapter header restructure (pre-existing, not mission-driven)
**Change**: `include/peu/peu_adapter.hpp` restructured to move `PEUAdapterReal` class definition to `peu/peu_adapter.hpp` inclusion boundary, with factory function declarations in header and definitions in `.cpp`. Minor formatting changes (std::fprintf → fprintf). PEU adapter behavior unchanged.

**Files**: `include/peu/peu_adapter.hpp`, `src/peu/peu_adapter.cpp`

## Test Results

| Test Suite | Result |
|---|---|
| PEU Governance (12 tests) | ✅ All passed |
| PEU Real Adapter (10 tests) | ✅ All passed |
| Censor (10 tests) | ✅ All passed (3 previously failed now pass) |
| CrossBolt (6 tests) | ✅ All passed |
| Reflex Engine (7 tests) | ✅ All passed |

## Mission Impact

**Before**: 3 Censor test failures prevented correct Censor operation without ERM configured; zero tolerance only supported 4 of 7 incident types; warrant check bypassed when ERM pointer null.

**After**: All 35+ tests across PEU, FC_FLOW, CrossBolt, and Reflex test suites pass. The Censor now correctly:
- Returns NO_WARRANT when no warrant exists (even without ERM configured)
- Supports all 7 incident types for zero tolerance enforcement
- Requires warrant even in Sector Zero for purge operations

## Doctrine

BUILD → IDENTIFY → REQUISITION → INTEGRATE

AI assists. Operator commands.
