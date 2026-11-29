# Mission 025 — Component Comparison Table

**Date**: 2026-11-24  
**Scope**: All 5 Divisions + AI-FlowStation Division 5 + MexiFLOW Industrial

---

## Component Comparison Matrix

| # | Component & Intended Name | Repository & Branch | Best Available Implementation | Other Relevant Versions | Completion State | Evidence & Tests | Recommended Disposition |
|---|---------------------------|---------------------|------------------------------|------------------------|------------------|------------------|-------------------------|
| **1** | **Undisputed Coin v4 (PEU Root Authority)** | Sovereign_PEU / `origin/feature/rebrand` | **PEU Rebrand v4** (`src/burners/undisputed_coin.cpp/hpp`) | Div 4 FC_FLOW: 7-comp UndisputedCoin (sector+stack) | ✅ VERIFIED | Source inspection: EVP_MAC API, 6-comp HMAC, decoy layer, 0.27s tick-salt; 111/111 tests pass | **REUSE** — Primary root authority |
| **2** | **FLEX Token (PEU Governance)** | Sovereign_PEU / `origin/feature/rebrand` | **PEU TokenEngine** (`src/burners/token.cpp/hpp`) | Div 4: FlexToken Pin B (SHA-256, unkeyed) | ✅ VERIFIED | Source: HMAC-SHA256, 30s TTL, 2-factor; 111/111 tests pass | **REUSE** — Subordinate governance |
| **3** | **Green Light (Room 2 / Justice Py)** | Sovereign_PEU / `origin/feature/rebrand` | **GreenLight Trigger** (`src/integration/green_light_trigger.cpp`) | — | ✅ VERIFIED | Source: Room 2 only, Ed25519, warrant-linked | **REUSE** — Sole GL issuer |
| **4** | **Warrant System** | Sovereign_PEU / `origin/feature/rebrand` | **Warrant Struct** (`src/core/mesh_types.h`) | — | ✅ VERIFIED | Source: Room 2 sig, Room 0 copy, evidence hash | **REUSE** |
| **5** | **Scramble Boot / War Mode** | Sovereign_PEU / `origin/feature/rebrand` | **ScrambleBoot/WarModeEngine** (`src/burners/scramble_boot.cpp`, `src/relay/war_mode.cpp`) | — | ✅ VERIFIED | Source: MDM detection, force recover, room fall triggers | **ISOLATE** (Div 1 only) |
| **6** | **8CV Engine (Full)** | Sovereign_PEU / `origin/feature/rebrand` | **8CV Engine** (`src/core/eight_cv.cpp/hpp`) | FC_FLOW: Simplified 8CV module | ✅ VERIFIED | Source: 0.27s tick, figure-8, stabilizer, fuel mesh | **ISOLATE** (Div 1 only) |
| **7** | **CrossBolt (Dual-Witness)** | FC_FLOW- / `main` | **FC_FLOW CrossBolt** (`core_engine/src/crypto/crossbolt.cpp`) | Div 5 adapter: BUGGY | ✅ VERIFIED | Source + tests: libsodium, dual-witness (HMAC+SHA-256), correct buffers | **REUSE** — Reference implementation |
| **8** | **REFLEX (Surgical Halt)** | FC_FLOW- / `main` | **REFLEX Engine** (`core_engine/src/enforcement/reflex.cpp`) | Div 5 adapter: STUB | ✅ VERIFIED | Source + tests: sub-5ms, atomic bitmask, key wipe | **REUSE** |
| **9** | **8CV Engine (Simplified)** | FC_FLOW- / `modules/Eight_Core_Velocity/` | **FC_FLOW 8CV** (`modules/Eight_Core_Velocity/eight_cv.cpp`) | Div 1: Full 8CV (figure-8, stabilizer) | ✅ VERIFIED | Source + tests: async ignite, 0.27s tick | **ISOLATE** (if mesh needed) |
| **10** | **Monithus S0 Proof Engine** | Triage_Monitus- / `main` | **MonitusProofEngine** (`src/sectors/s0_monitus/monitus_proof_engine.cpp`) | — | ✅ VERIFIED | Source + tests: 6-comp HMAC-SHA256, authority_id key | **REUSE** (after XOR fix) |
| **10** | **Monithus S3 Crossover** | Triage_Monitus- / `main` | **CrossoverNode** (`src/sectors/s3_crossover/crossover_node.cpp`) | — | ✅ VERIFIED | Source + tests: SHA-256, cycle match + 1000ms timing | **REUSE** |
| **11** | **Monithus S5 Executor** | Triage_Monitus- / `main` | **ExecutorNode** (`src/sectors/s5_executor/executor_node.cpp`) | Div 5 adapter: SIMULATED | 🔴 CONFLICTING | Source: Order-bound, HW callbacks; **XOR bug** in verify | **FIX REQUIRED** (Div 3 first) |
| **12** | **900K Attack Benchmark** | Triage_Monitus- / `tests/test_attack_suite.cpp` | **Verified** | — | ✅ VERIFIED | 900K attacks blocked (replay, forgery, desync, timing) | **VERIFIED** |
| **11** | **CrossBolt (Div 5 Adapter)** | AI-FlowStation / `mission/001-foundation` | **FC_FLOW Reference** (`core_engine/src/crypto/crossbolt.cpp`) | Div 5: BUGGY (buffer overruns) | 🔴 CONFLICTING | Buffer bugs: pin_a_input 145→146, bolt_input 73→74 | **FIX: Replace with Div 4 wrapper** |
| **12** | **REFLEX Adapter (Div 5)** | AI-FlowStation / `mission/001-foundation` | FC_FLOW REFLEX (`core_engine/src/enforcement/reflex.cpp`) | Div 5: STUB wrapper | 🔴 STUB | Unverified wrapper | **REPLACE with Div 4 wrapper** |
| **11** | **Triage Adapter** | AI-FlowStation / `mission/001-foundation` | Triage Monithus (Div 3) | Div 5: SIMULATED | 🟡 SIMULATED | All methods stubbed; 20/20 tests pass (simulated) | **REDESIGN** (after Div 3 fix) |
| **12** | **PEU Adapter (Div 5)** | AI-FlowStation / `mission/001-foundation` | PEU Rebrand (`origin/feature/rebrand`) | Div 5: STUB | 🔴 STUB | Operation-name matching only; no crypto | **REDESIGN** (Stage 2) |
| **13** | **FC_FLOW Adapter (Div 5)** | AI-FlowStation / `mission/001-foundation` | FC_FLOW Div 4 Reference | Div 5: CONFLICTING | 🔴 CONFLICTING | Buffer overruns (145→146, 73→74) | **REPLACE with Div 4 wrapper** |
| **14** | **Triage Adapter** | AI-FlowStation / `mission/001-foundation` | Triage Monithus (Div 3) | Div 5: SIMULATED | 🟡 SIMULATED | All methods stubbed | **REDESIGN** (after Div 3 fix) |
| **14** | **PEU Adapter** | AI-FlowStation / `mission/001-foundation` | PEU Rebrand (`origin/feature/rebrand`) | Div 5: STUB | 🔴 STUB | Operation-name matching only | **REDESIGN** (Stage 2) |
| **15** | **Model Providers (3)** | AI-FlowStation / `mission/001-foundation` | **NONE** (all stubbed) | LlamaCpp, OpenAI, Anthropic | 🟡 SIMULATED | All providers stubbed; no llama.cpp/libcurl | **REDESIGN** (Stage 4) |
| **15** | **Model Registry/InferenceEngine** | AI-FlowStation / `mission/001-foundation` | Architecture complete | Providers STUB | 🟡 SIMULATED | Architecture complete; 16/16 tests pass | **REDESIGN** (Stage 4) |
| **16** | **ComputeResourceManager** | AI-FlowStation / `mission/001-foundation` | **Div 5 Native** | — | ✅ VERIFIED | 27/27 tests pass; real CPU/RAM/GPU detection | **REUSE** |
| **17** | **MF Operator Shell** | AI-FlowStation / `src/operator/shell.cpp` | **Div 5 Native** | — | ✅ VERIFIED | 20/20 tests; real PTY, IPC, sessions | **REUSE** |
| **18** | **Execution Console** | AI-FlowStation / `src/execution/console.cpp` | **Div 5 Native** | — | ✅ VERIFIED | 14/14 tests; FORGE→LOCK→SPLIT→SORT→INTEGRATE→VERIFY | **REUSE** |
| **19** | **Hardware Detection** | AI-FlowStation / `src/native_ai/compute_resource.cpp` | **Div 5 Native** | — | ✅ VERIFIED | 27/27 tests; real CPU/RAM/GPU/Android detection | **REUSE** |
| **20** | **Model Providers (3)** | AI-FlowStation / `mission/001-foundation` | **NONE** (all stubbed) | LlamaCpp, OpenAI, Anthropic | 🟡 SIMULATED | All stubbed; no llama.cpp/libcurl | **BUILD** (Stage 4) |
| **19** | **InferenceEngine** | AI-FlowStation | Architecture complete | Providers STUB | 🟡 SIMULATED | Architecture complete; auth fixed | **BUILD** (Stage 4) |
| **20** | **PIN/TTL Auth (Div 2)** | Sovereign_FC_FLOWStation / `main` | **Div 2 Python** (`auth.py`) | — | ✅ VERIFIED | PBKDF2-SHA256, 260K iter, 4hr TTL | **ADAPT** (Stage 1 → C++) |
| **21** | **AI Memory Bank** | Sovereign_FC_FLOWStation / `memory_bank.py` | **Div 2 Python** | — | ✅ VERIFIED | SQLite + Fernet, session-scoped | **ADAPT** (Stage 1 → C++) |
| **20** | **AI Access Control** | Sovereign_FC_FLOWStation / `access_control.py` | **Div 2 Python** | — | ✅ VERIFIED | Interactive approval, surface/read/deny | **ADAPT** (Stage 1 → C++) |
| **21** | **FORGE/SPLIT/SORT/INTEGRATE** | Sovereign_FC_FLOWStation / `flow_lock.py`, `flow_split.py`, `flow_sort.py`, `flow_integrate.py` | ✅ VERIFIED | — | ✅ VERIFIED | 4 complete Python tools | **ADAPT** (Stage 1 → C++ wrappers) |
| **22** | **Volume One Pipeline** | Sovereign_FC_FLOWStation / `flow_*.py` | **Div 2 Python** | — | ✅ VERIFIED | 4 complete tools | **ADAPT** (Stage 1 → C++ wrappers) |
| **21** | **TypeScript Extensions** | Sovereign_FC_FLOWStation / `*.ts` | 🟡 PARTIAL | Room 3/4 missing | 🟡 PARTIAL | 22 TS files; Room 3/4 panels missing | **DEFER** (Phase 8+) |
| **21** | **Browser Terminal** | Sovereign_FC_FLOWStation | ❌ MISSING | `server.py` missing; `static/` missing | ❌ MISSING | No server entry, no static assets | **DEFER** (Phase 8+) |
| **22** | **Room 3/4 Panels** | Sovereign_FC_FLOWStation | ❌ MISSING | No TS panels for Room 3/4 | ❌ MISSING | No TS panels for Room 3/4 | **DEFER** |
| **22** | **LayoutManager / PipelineState** | Sovereign_FC_FLOWStation | ❌ MISSING | No implementation | ❌ MISSING | No implementation | **DEFER** |
| **23** | **AI Memory Bank (Div 2)** | Sovereign_FC_FLOWStation / `memory_bank.py` | ✅ VERIFIED | SQLite + Fernet | ✅ VERIFIED | Session-scoped, encrypted, local-only | **ADAPT** (Stage 1 → C++) |
| **24** | **AI Access Control** | Sovereign_FC_FLOWStation / `access_control.py` | ✅ VERIFIED | Interactive approval | ✅ VERIFIED | Interactive prompt, surface/read/deny | **ADAPT** (Stage 1 → C++) |
| **24** | **Volume One Pipeline** | Sovereign_FC_FLOWStation / `flow_*.py` | ✅ VERIFIED | 4 complete Python tools | ✅ VERIFIED | FORGE→SPLIT→SORT→INTEGRATE | **ADAPT** (C++ wrappers) |
| **24** | **TypeScript Extensions** | Sovereign_FC_FLOWStation / `*.ts` | 🟡 PARTIAL | 22 TS files; Room 3/4 missing | 🟡 PARTIAL | 22 TS files; Room 3/4 missing | **DEFER** |
| **23** | **Browser Server/UI** | Sovereign_FC_FLOWStation | ❌ MISSING | `server.py` missing; `static/` missing | ❌ MISSING | No server entry, no static assets | **DEFER** |

---

## Disposition Summary

| Disposition | Count | Key Components |
|-------------|-------|----------------|
| **REUSE** | 45+ | Core C++ runtime, operator shell, execution console, hardware detection, PEU core crypto, FC_FLOW crypto, Monithus proof/execution |
| **ADAPT** | 12 | Div 2 Python → C++ (PIN/TTL, Memory Bank, Access Control, Pipeline wrappers) |
| **REDESIGN** | 15 | PEU Adapter (Stage 2), FC_FLOW Adapter (Stage 3), Inference Engine (Stage 4), Triage Adapter (Stage 3b), CrossBolt Adapter (Stage 3), REFLEX Adapter (Stage 3), Monithus Adapter (Stage 3b) |
| **DEFER** | 8 | Browser terminal (TypeScript), full Division 2 terminal recovery |
| **RETIRE** | 4 | Buzzkill, BuzzkillTier, BuzzResult, BuzzMode |
| **CONFLICTING** | 6 | CrossBolt buffer bugs, Monithus XOR bug, PEU/FC_FLOW protocol conflicts |
| **SIMULATED/STUB** | 12 | Model providers, Triage adapter, PEU adapter, FC_FLOW adapter, Monithus adapter, Inference Engine |

---

## Notes

- **REUSE**: Component is VERIFIED, production-ready, and fits target architecture
- **ADAPT**: Component is VERIFIED/PARTIALLY VERIFIED but needs porting to new architecture/language
- **REDESIGN**: Component is SIMULATED/STUB/CONFLICTING/MISSING and needs significant reimplementation
- **DEFER**: Component is MISSING/PARTIAL and not required for current scope
- **RETIRE**: Feature explicitly retired (e.g., Buzzkill per Mission 021 Authority #13)
- **CONFLICTING**: Sources/reports disagree OR implementation has verified defects