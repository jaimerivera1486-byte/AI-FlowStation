# DIVISION SOURCE INVENTORY
## Complete File & Component Inventory Across All Divisions

**Date:** 2026-11-28  
**Branch:** mission/001-foundation  

---

## 1. REPOSITORY OVERVIEW

| Repository | Path | Type | Divisions | C++ Files | Test Files | Python Files |
|------------|------|------|-----------|-----------|------------|--------------|
| AI-FlowStation | `/root/FlowStation-CommandCenter/repos/AI-FlowStation` | Division 5 | Division 5 | ~50 | 19 | ~15 |
| FC_FLOW- | `/root/FlowStation-CommandCenter/repos/FC_FLOW-` | Division 4 | Division 4 | ~50 | 4 | 0 |
| Sovereign_PEU | `/root/FlowStation-CommandCenter/repos/Sovereign_PEU` | Division 1 | Division 1 | 160 | 16 | 3 |
| Sovereign_FC_FLOWStation | `/root/FlowStation-CommandCenter/repos/Sovereign_FC_FLOWStation` | Division 4 Rebrand | Division 4 | ~15 | 1 | ~15 |
| Triage_Monitus- | `/root/FlowStation-CommandCenter/repos/Triage_Monitus-` | Division 2 | Division 2 | ~20 | 9 | 0 |

---

## 2. DIVISION 1 — SOVEREIGN_PEU (Authoritative Source)

### 2.1 Core Source Files (160 files)

```
Sovereign_PEU/
├── CampaignCorrelator.cpp/hpp
├── CommanderChannel.cpp/hpp
├── DoomSquad.cpp/hpp
├── EventType.hpp
├── HookNullifier.cpp/hpp
├── ResponseLevel.hpp
├── SovereignController.cpp/hpp
├── ThreatClass.hpp
├── Watchlist.cpp/hpp
├── bench_8080.cpp
├── bench_fast.cpp
├── burner_handler.cpp
├── examples/mesh_example.cpp
├── fc_flow_core.cpp/hpp
├── flag_666.cpp
├── flag_high.cpp
├── honeypot_127.cpp
├── main.cpp
├── main_8080.cpp
├── mesh_example.cpp
├── mesh_socket-1.hpp
├── mesh_socket.hpp
├── room0.cpp/hpp
├── room0_soc.cpp/hpp
├── sit.cpp/hpp
├── sit_special_ops.cpp
├── sovereign_8080_8core.cpp/hpp
├── sovereign_8080_bridge.cpp/hpp
├── zap_engine.cpp
├── src/
│   ├── auth/
│   │   ├── auth_flow.cpp/hpp
│   │   ├── judge_bridge.cpp/hpp
│   │   └── sovereign_shield.cpp
│   ├── burners/
│   │   ├── alert_ring.hpp
│   │   ├── burner_ipc.hpp
│   │   ├── buzzkill.cpp/hpp
│   │   ├── erm.cpp/hpp
│   │   ├── fuel_flow.cpp/hpp
│   │   ├── gate_stats.cpp/hpp
│   │   ├── predator_gate.cpp/hpp
│   │   ├── ram_wiper.cpp/hpp
│   │   ├── scramble_boot.cpp/hpp
│   │   ├── token.cpp/hpp
│   │   └── undisputed_coin.cpp/hpp
│   ├── core/
│   │   ├── av_in.cpp/hpp
│   │   ├── av_out.cpp/hpp
│   │   ├── eight_cv.cpp/hpp
│   │   ├── energy_bank.cpp/hpp
│   │   ├── fc_flow_core.cpp/hpp
│   │   ├── mesh_constants.h
│   │   ├── mesh_types.h
│   │   ├── predator.cpp/hpp
│   │   ├── room_core.cpp/h
│   │   ├── stabilizer.cpp/hpp
│   │   ├── turf.cpp/hpp
│   │   ├── withholding.cpp/hpp
│   ├── daemon/
│   │   └── sovereign_daemon.cpp
│   ├── decoy_adapter.cpp
│   ├── integration/
│   │   ├── erm_bridge.cpp/hpp
│   │   └── green_light_trigger.cpp/hpp
│   ├── relay/
│   │   ├── unix_relay.cpp/hpp
│   │   ├── war_mode.cpp/hpp
│   ├── room0/
│   │   ├── room0.cpp/hpp
│   │   └── room0_soc.cpp/hpp
│   ├── rooms/
│   │   ├── room1_3fa_cert/
│   │   │   ├── room1.cpp/hpp
│   │   │   └── room_core.cpp/h
│   │   ├── room2_lawgic/
│   │   │   ├── room_core.cpp/h
│   │   ├── room3_retribution/
│   │   │   ├── room_core.cpp/h
│   │   ├── room4_aizone/
│   │   │   ├── aizone.cpp/hpp
│   │   │   ├── tank_doctrine.hpp
│   │   ├── room5_sit/
│   │   │   ├── room_core.cpp/h
│   │   │   └── sit.cpp/hpp
│   ├── auth/
│   │   ├── auth_flow.cpp/hpp
│   │   ├── judge_bridge.cpp/hpp
│   │   └── sovereign_shield.cpp
│   └── ...
├── python/sovereign/
│   ├── judge_server.py
│   ├── erm_server.py
│   ├── main_8080.cpp
│   └── sovereign_8080_8core.cpp/hpp
├── tests/
│   ├── bench_showdown.cpp
│   ├── bench_sovereign.cpp
│   ├── stress_bench.cpp
│   ├── test_8cv.cpp
│   ├── test_aead.cpp
│   ├── test_buzzkill.cpp
│   ├── test_erm.cpp
│   ├── test_fuel.cpp
│   ├── test_gates.cpp
│   ├── test_integration.cpp
│   ├── test_nonce_store.cpp
│   ├── test_predator.cpp
│   ├── test_relay.cpp
│   ├── test_room0.cpp
│   ├── test_room2.cpp
│   ├── test_room3.cpp
│   ├── test_room4.cpp
│   ├── test_room4_tanks.cpp
│   ├── test_scramble.cpp
│   ├── test_token.cpp
│   ├── test_transfer_token.cpp
│   ├── test_wiper.cpp
└── transport/
    ├── bench/bench_client.cpp
    ├── bench/bench_server.cpp
    ├── client_example.cpp
    └── tcp_server.cpp/hpp
```

### 2.2 Room Implementations

| Room | Purpose | Files | Status |
|------|---------|-------|--------|
| Room 0 | Sovereign Fuel / SOC / APEX | `room0.cpp`, `room0_soc.cpp` | ✅ Complete |
| Room 1 | 3FA Certification | `rooms/room1_3fa_cert/` | ✅ Complete |
| Room 2 | LawGic Judge (Green Light) | `rooms/room2_lawgic/` | ✅ Complete |
| Room 3 | Retribution Force | `rooms/room3_retribution/` | ✅ Complete |
| Room 4 | AiZone (AiZquaD) | `rooms/room4_aizone/` | ✅ Complete |
| Room 5 | SIT Doom Squad | `rooms/room5_sit/` | ✅ Complete |

### 2.3 Key Components

| Component | Files | Status |
|-----------|-------|--------|
| 8CV Engine | `src/core/eight_cv.cpp/hpp` | ✅ Complete (tested) |
| FC_FLOW Core | `src/core/fc_flow_core.cpp/hpp` | ✅ Complete |
| Energy Bank | `src/core/energy_bank.cpp/hpp` | ✅ Complete |
| Stabilizer | `src/core/stabilizer.cpp/hpp` | ✅ Complete |
| Predator | `src/core/predator.cpp/hpp` | ✅ Complete |
| Judge Bridge | `src/auth/judge_bridge.cpp/hpp` | ✅ Complete |
| Python JudgeServer | `python/sovereign/judge_server.py` | ✅ Complete |
| ERM | `src/burners/erm.cpp/hpp` | ✅ Complete |
| Buzzkill | `src/burners/buzzkill.cpp/hpp` | ✅ Complete |
| Fuel Flow | `src/burners/fuel_flow.cpp/hpp` | ✅ Complete |
| Gate Stats | `src/burners/gate_stats.cpp/hpp` | ✅ Complete |
| Predator Gate | `src/burners/predator_gate.cpp/hpp` | ✅ Complete |
| RAM Wiper | `src/burners/ram_wiper.cpp/hpp` | ✅ Complete |
| Token/UndisputedCoin | `src/burners/token.cpp/hpp`, `undisputed_coin.cpp/hpp` | ✅ Complete |

### 2.4 Test Files (16 tests)

```
tests/
├── bench_showdown.cpp
├── bench_sovereign.cpp
├── stress_bench.cpp
├── test_8cv.cpp           ✅ PASS (7/7)
├── test_aead.cpp
├── test_buzzkill.cpp
├── test_erm.cpp
├── test_fuel.cpp
├── test_gates.cpp
├── test_integration.cpp
├── test_nonce_store.cpp
├── test_predator.cpp
├── test_relay.cpp
├── test_room0.cpp
├── test_room2.cpp
├── test_room3.cpp
├── test_room4.cpp
├── test_room4_tanks.cpp
├── test_scramble.cpp
├── test_token.cpp
├── test_transfer_token.cpp
└── test_wiper.cpp
```

---

## 3. DIVISION 2 — TRIAGE_MONITUS- (Independent)

### 3.1 Source Files

```
Triage_Monitus-/
├── include/
│   ├── crossover_node.hpp
│   ├── dialysis_pump.hpp
│   ├── executor_node.hpp
│   ├── mesh_types.hpp
│   └── monitus_proof_engine.hpp
├── src/
│   ├── core/
│   │   ├── mesh_types.hpp
│   │   └── triage_types.hpp
│   ├── hardware/
│   │   ├── dialysis_pump.cpp/hpp
│   ├── sectors/
│   │   ├── s0_monitus/
│   │   │   ├── monitus_core.cpp/hpp
│   │   │   ├── monitus_proof_engine.cpp/hpp
│   │   │   └── sector4_interceptor.cpp/hpp
│   │   ├── s3_crossover/
│   │   │   ├── crossover_node.cpp/hpp
│   │   ├── s5_executor/
│   │   │   ├── executor_node.cpp/hpp
│   └── ...
├── tests/
│   ├── test_attack_scenarios.cpp
│   ├── test_audit_logging.cpp
│   ├── test_dialysis_system.cpp
│   ├── test_dual_crypto.cpp
│   ├── test_executor_order_bound.cpp
│   ├── test_integration.cpp
│   ├── test_packet_sizes.cpp
│   └── test_version_metadata.cpp
```

---

## 4. DIVISION 3 — (Not Found as Separate Repository)

The founder's historical architecture mentions Division 3 for email verification and Undisputed token delivery. No separate Division 3 repository was found. Its responsibilities may be distributed across Division 1 (JudgeServer email verification) and Division 1's 3FA implementation.

---

## 5. DIVISION 4 — FC_FLOW- (Reference Engine)

### 5.1 Core Engine Source Files

```
FC_FLOW-/
└── core_engine/
    ├── include/fc_flow/
    │   ├── burner/
    │   │   ├── cross_validated_token.hpp
    │   │   ├── fuel_flow.hpp
    │   │   ├── predator_gate.hpp
    │   │   ├── ram_wiper.hpp
    │   │   ├── stats.hpp
    │   │   └── token.hpp
    │   ├── coin/
    │   │   ├── flex_token.hpp
    │   │   └── undisputed_coin.hpp
    │   ├── crypto/
    │   │   ├── crossbolt.hpp
    │   │   └── crossbolt_lock.hpp
    │   ├── enforcement/
    │   │   ├── blackseal.hpp
    │   │   ├── burner_bridge.hpp
    │   │   ├── censor.hpp
    │   │   ├── erm_stub.hpp
    │   │   ├── monitus.hpp
    │   │   ├── monitus_display.hpp
    │   │   ├── react.hpp
    │   │   └── reflex.hpp
    │   ├── engine/
    │   │   └── eight_cv.hpp
    │   ├── fuel/
    │   │   ├── fuel_line.hpp
    │   │   ├── fuel_tank.hpp
    │   │   └── protocol.hpp
    │   └── sectors/
    │       ├── s0_sovereign_fuel.hpp
    │       ├── s1_logic_lock.hpp
    │       ├── s2_evofuse.hpp
    │       ├── s3_vortex.hpp
    │       ├── s4_interceptor.hpp
    │       ├── s5_aizquad.hpp
    │       └── s6_flowstation.hpp
    ├── src/
    │   ├── burner/
    │   │   ├── cross_validator.cpp/hpp
    │   │   ├── fuel_flow.cpp
    │   │   ├── predator_gate.cpp
    │   │   ├── ram_wiper.cpp
    │   │   ├── slingshot_validator.cpp/hpp
    │   │   ├── stats.cpp
    │   │   ├── token.cpp
    │   ├── coin/
    │   │   ├── flex_token.cpp
    │   │   ├── undisputed_coin.cpp
    │   ├── crypto/
    │   │   └── crossbolt.cpp
    │   ├── enforcement/
    │   │   ├── blackseal.cpp
    │   │   ├── burner_bridge.cpp
    │   │   ├── censor.cpp
    │   │   ├── monitus.cpp
    │   │   ├── react.cpp
    │   │   └── reflex.cpp
    │   ├── engine.cpp
    │   ├── fuel/
    │   │   ├── fuel_line.cpp
    │   │   ├── fuel_tank.cpp
    │   │   └── protocol.cpp
    │   ├── sectors/
    │   │   ├── s0_sovereign_fuel.cpp
    │   │   ├── s1_logic_lock.cpp
    │   │   ├── s2_evofuse.cpp
    │   │   ├── s3_vortex.cpp
    │   │   ├── s4_interceptor.cpp
    │   │   ├── s5_aizquad.cpp
    │   │   └── s6_flowstation.cpp
    └── tests/cpp/
        ├── bench_7tier_135_crossval.cpp
        ├── bench_7tier_monitus.cpp
        ├── bench_7tier_telemetry.cpp
        ├── bench_fullstack.cpp
        ├── test_blackseal.cpp
        ├── test_censor.cpp
        ├── test_crossbolt.cpp
        ├── test_cross_validator.cpp
        ├── test_slingshot.cpp
        ├── test_flex_token.cpp
        ├── test_monitus_display.cpp
        ├── test_react.cpp
        ├── test_reflex.cpp
        ├── test_undisputed_coin.cpp
```

### 5.2 Module Structure

| Module | Source Directory | Status |
|--------|------------------|--------|
| Core Engine (fc_flow_core) | `core_engine/src/engine.cpp` | ✅ Built |
| Burner | `core_engine/src/burner/` | ✅ Built |
| Coin | `core_engine/src/coin/` | ✅ Built |
| Crypto | `core_engine/src/crypto/` | ✅ Built |
| Enforcement | `core_engine/src/enforcement/` | ✅ Built |
| Engine (8CV) | `core_engine/src/engine.cpp` | ⚠️ STUB |
| Fuel | `core_engine/src/fuel/` | ✅ Built |
| Sectors | `core_engine/src/sectors/` | ⚠️ STUB |
| Coin | `core_engine/src/coin/` | ✅ Built |
| Crypto | `core_engine/src/crypto/` | ✅ Built |
| Enforcement | `core_engine/src/enforcement/` | ✅ Built |
| Modules (AiZQuaD, Eight_Core_Velocity, etc.) | `modules/` | ✅ Built |

---

## 6. DIVISION 4 REBRAND — SOVEREIGN_FC_FLOWSTATION

### 6.1 Source Files

```
Sovereign_FC_FLOWStation/
├── predator_gate/
│   ├── include/
│   │   ├── fuel_flow.hpp
│   │   ├── logger.hpp
│   │   ├── predator_bridge_api.hpp
│   │   ├── predator_gate.hpp
│   │   ├── ram_wiper.hpp
│   │   ├── reject_reason.hpp
│   │   ├── stats.hpp
│   │   └── token.hpp
│   ├── src/
│   │   ├── fuel_flow.cpp
│   │   ├── logger.cpp
│   │   ├── predator_bridge_api.cpp
│   │   ├── predator_gate.cpp
│   │   ├── ram_wiper.cpp
│   │   ├── stats.cpp
│   │   └── token.cpp
│   └── tests/
│       └── test_predator_gate.cpp
├── burner/ (partial)
├── src/ (minimal)
├── TypeScript UI components (BridgeConnector, TerminalBridge, Room panels)
├── Python pipeline tools (flow_lock.py, flow_split.py, flow_sort.py, flow_integrate.py)
└── testscpptest_mesh_core.cpp
```

### 6.2 Rebrand Mapping

| Original (FC_FLOW-) | Rebranded (Sovereign_FC_FLOWStation) | Changes |
|---------------------|--------------------------------------|---------|
| `burner/token.hpp` | `predator_gate/include/token.hpp` | Namespace `burner` preserved |
| `burner/fuel_flow.hpp` | `predator_gate/include/fuel_flow.hpp` | Namespace `burner` preserved |
| `burner/stats.hpp` | `predator_gate/include/stats.hpp` | Namespace `burner` preserved |
| `burner/ram_wiper.hpp` | `predator_gate/include/ram_wiper.hpp` | Namespace `burner` preserved |
| `burner/predator_gate.cpp` | `predator_gate/src/predator_gate.cpp` | Namespace `burner` preserved |

**Lost in Rebrand:** CrossBolt, Reflex, Censor, EightCV, Monitus, BlackSeal, Sectors S0-S6, Fuel Line/Tank (except rebranded), CrossBoltLock, Reflex Halt, Censor Engine.

---

## 7. DIVISION 5 — AI-FLOWSTATION (Consumer)

### 7.1 Source Structure

```
AI-FlowStation/
├── dashboard/
│   ├── flow_server.py              # Main HTTP server
│   ├── flow_operations.html        # Main SPA
│   ├── assets/
│   │   ├── flowstation-design.css
│   │   ├── flowstation-core.js
│   │   └── components/
│   │       ├── command-rail.js
│   │       ├── mission-workspace.js
│   │       ├── ai-operations.js
│   │       ├── live-execution.js
│   │       ├── authority-strip.js
│   │       ├── pipeline-visualizer.js
│   │       ├── synthetic-demo.js
│   │       ├── file-explorer.js
│   │       ├── memory-depot.js
│   │       ├── governance-display.js
│   │       └── product-overview.js
│   └── start/stop_flow_operations.sh
├── src/
│   ├── peu/
│   │   ├── peu_adapter.cpp
│   │   ├── peu_adapter_real.cpp
│   │   └── python/peu_adapter_python.cpp
│   ├── fc_flow/
│   │   ├── fc_flow_adapter.cpp
│   │   └── python/ (missing)
│   ├── native_ai/
│   │   ├── native_ai.cpp
│   │   ├── model_provider.cpp
│   │   ├── compute_resource.cpp
│   │   └── python/ (missing)
│   ├── operator/
│   │   ├── shell.cpp
│   │   └── python/operator_shell_python.cpp
│   ├── execution/
│   │   ├── console.cpp
│   │   └── python/execution_console_python.cpp
│   ├── triage/
│   │   └── triage_adapter.cpp
│   └── ... (operator_auth, memory_bank, native_ai, pipeline, etc.)
├── tests/
│   ├── test_pty_binding.py
│   ├── test_peu_governance.cpp
│   ├── test_turf_control.cpp
│   ├── test_crossbolt_adapter.cpp
│   ├── test_reflex_adapter.cpp
│   ├── test_integration.cpp
│   ├── test_triage_adapter.cpp
│   ├── test_native_ai_model_provider.cpp
│   ├── test_compute_resource.cpp
│   ├── test_operator_shell.cpp
│   ├── test_execution_console.cpp
│   ├── test_operator_auth.cpp
│   ├── test_memory_bank.cpp
│   ├── test_ai_access_control.cpp
│   ├── test_pipeline_auth.cpp
│   └── test_peu_adapter_real.cpp
├── dashboard/ (mirror)
└── mexiflow_industrial/ (legacy)
```

### 7.2 Python Binding Status

| Module | C++ Source | Python Binding | Status |
|--------|------------|----------------|--------|
| Operator Shell | `src/operator/shell.cpp` | `operator_shell_python.cpp` | ✅ Built & Tested |
| Execution Console | `src/execution/console.cpp` | `execution_console_python.cpp` | ✅ Built & Tested |
| PEU Adapter | `src/peu/peu_adapter.cpp` | `peu_adapter_python.cpp` | ✅ Built & Tested |
| Native AI | `src/native_ai/` | ❌ MISSING | 🔴 MISSING |
| FC_FLOW Adapter | `src/fc_flow/fc_flow_adapter.cpp` | ❌ MISSING | 🔴 MISSING |
| Triage | `src/triage/triage_adapter.cpp` | ❌ MISSING | 🔴 MISSING |
| Memory Bank | `src/memory_bank/` | ❌ MISSING | 🔴 MISSING |
| Operator Auth | `src/operator_auth/` | ❌ MISSING | 🔴 MISSING |
| AI Access Control | `src/ai_access_control/` | ❌ MISSING | 🔴 MISSING |
| Pipeline Auth | `src/pipeline_auth/` | ❌ MISSING | 🔴 MISSING |
| Triage | `src/triage/` | ❌ MISSING | 🔴 MISSING |

---

## 8. BUILD ARTIFACTS (Verified)

### 8.1 AI-FlowStation Build (`/root/FlowStation-CommandCenter/repos/AI-FlowStation/build/`)

| Artifact | Size | Purpose |
|----------|------|---------|
| `liboperator_shell.a` | 116,018 bytes | C++ Operator Shell |
| `libexecution_console.a` | 185,446 bytes | C++ Execution Console |
| `libpeu_adapter.a` | 391,904 bytes | C++ PEU Adapter |
| `libfc_flow_adapter.a` | 49,292 bytes | C++ FC_FLOW Adapter |
| `libnative_ai.a` | 410,650 bytes | C++ Native AI |
| `libmemory_bank.a` | 196,348 bytes | C++ Memory Bank |
| `liboperator_auth.a` | 75,844 bytes | C++ Operator Auth |
| `libai_access_control.a` | 154,926 bytes | C++ AI Access Control |
| `libpipeline_auth.a` | 77,562 bytes | C++ Pipeline Auth |
| `libintegration_adapter.a` | 19,634 bytes | C++ Integration Adapter |
| `libtriage_adapter.a` | 45,192 bytes | C++ Triage Adapter |
| `operator_shell_python.cpython-313-aarch64-linux-gnu.so` | 331,656 bytes | Python Operator Shell |
| `execution_console_python.cpython-313-aarch64-linux-gnu.so` | 462,696 bytes | Python Execution Console |
| `peu_adapter_python.cpython-313-aarch64-linux-gnu.so` | 397,720 bytes | Python PEU Adapter |

### 8.2 Test Executables (Verified)

| Test | Status | Notes |
|------|--------|-------|
| test_peu_governance | ✅ PASS | |
| test_turf_control | ✅ PASS | |
| test_crossbolt_adapter | ✅ PASS | |
| test_reflex_adapter | ✅ PASS | |
| test_integration | ✅ PASS | |
| test_triage_adapter | ✅ PASS | |
| test_native_ai_model_provider | ✅ PASS | |
| test_compute_resource | ✅ PASS | |
| test_operator_shell | ✅ PASS | |
| test_execution_console | ✅ PASS | |
| test_operator_auth | ✅ PASS | |
| test_memory_bank | ✅ PASS | |
| test_ai_access_control | ✅ PASS | |
| test_pipeline_auth | ✅ PASS | |
| test_peu_adapter_real | ✅ PASS | |
| CrossBoltTest (FC_FLOW) | ✅ PASS | |
| UndisputedCoinTest (FC_FLOW) | ✅ PASS | |
| FlexTokenTest (FC_FLOW) | ✅ PASS | |
| CensorTest | ❌ 3/10 FAIL | Pre-existing Division 4 bug |

---

## 9. SUMMARY STATISTICS

| Metric | Count |
|--------|-------|
| Total C++ Source Files | ~300 |
| Total Test Files | ~30 |
| Total Python Files | ~35 |
| Built Static Libraries | 11 |
| Built Python Extensions | 3 |
| Test Executables (AI-FlowStation) | 19 |
| Test Executables (FC_FLOW core) | 4 |
| C++ Test Suites Passing | 18/19 (95%) |
| Python Test Suites Passing | 11/11 (R-004) |
| Division 1 Source Files | 160 |
| Division 4 Source Files | ~50 |
| Division 4 Rebrand Files | ~15 |
| Division 2 Source Files | ~20 |
| Division 5 Source Files | ~50 |
| TypeScript Files (Rebrand) | ~20 |
| Python Pipeline Tools | ~10 |