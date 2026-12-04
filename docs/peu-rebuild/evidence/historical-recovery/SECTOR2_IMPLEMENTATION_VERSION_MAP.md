# SECTOR2_IMPLEMENTATION_VERSION_MAP.md
## Sector 2 — Implementation Version Map

**Mission**: S2-E01-L
**Date**: 2026-12-01
**Agent**: Nemotron 3.5 Lightning

---

## VERSION MAP BY DIVISION

### Division 1: Sovereign_PEU (Authoritative LawGic)

| Version/Commit | LawGic (Room 2) | Key Components | Notes |
|----------------|-----------------|----------------|-------|
| `v0.1.0-stable` (`fa4b551`) | Root `rooms/room2_lawgic/` (494 lines) | Basic Judge, ERM, Buzzkill | First clean build |
| `v1.0-SOVEREIGN-LIVE` (`a973dc5`) | Root `rooms/room2_lawgic/` (494 lines) | Full mesh boot, 6 rooms online | Milestone tag |
| `main` @ `6957962` | **`src/rooms/room2_lawgic/` (1,060 lines)** | **Complete Judge**: 3FA, warrant, GL, threat L1–L5, override (2), Room Fall, justice log, verdict archive, judge status machine, court decay, AVP self-destruct | **Authoritative production** |
| `feature/rebrand` @ `f83c5e0` | **DELETED** (1,525 lines removed) | Replaced by `src/sectors/s2_evo_fuse/EvoFuse` (58 lines, TODO) | Breaking change |
| `fix/restore-core-build` @ `b276980` | Same as main | + `undisputed_coin_clean.cpp` (456 lines) | Testing artifacts only |
| `mesh/socket-layer` @ `f0666e9` | Root `rooms/room2_lawgic/` (494 lines) + `src/rooms/room2_lawgic/` (minor) | Mesh socket layer, HKDF, transfer/decoy tokens | **BROKEN** (daemon CMake deleted) |

### Division 2: Sovereign_FC_FLOWStation (8CV Engine)

| Version/Commit | Engine | Room 2 Role | Key Components |
|----------------|--------|-------------|----------------|
| `main` @ `b29ef02` | `FlowStation-v1.1.0-FC_FLOW.py` (~700 lines) | **R2 = EvoFuse Hub** (8CV crossover) | Figure-8 topology, crossover validator, health scorer, buzzkill tiers, override gear shift |
| `feat/ai-k9-integration` @ `6f3b3b6` | Same + AI | R2 = file status HTML | Mock AI brain, pipeline executor |
| `organize-files` @ `aa983a0` | **DELETED** main engine | N/A | Reorganized to VS Code extension |
| `refactor/modularize-burners` @ `430a23b` | N/A | N/A | Skeleton fixtures only |

### Division 3: Triage_Monitus- (Dual Lock)

| Version/Commit | Proof Engine | Executor | Key Components |
|----------------|--------------|----------|----------------|
| `v1.0.0` @ `e284ce6` | HMAC 6-component | **XOR verify** (mismatch) | Dual witness (HMAC+SHA256), crossover, honeypot, proof rotation |
| `main` @ `b43483d` | Same | Same | README updates only |

### Division 4: FC_FLOW- (Rebranded)

| Version/Commit | Sector 2 (EvoFuse) | Censor | CrossBolt | Other |
|----------------|-------------------|--------|-----------|-------|
| `initial` @ `f5e9cdb` | N/A | N/A | N/A | Empty |
| `main` @ `31a6b68` | **STUB** (23 lines) | **1,087 lines** (real) | **Real** (libsodium) | BlackSeal, React, Reflex, Monitus, PredatorGate, Fuel, Coin — **not built** |

---

## COMPONENT VERSION LINEAGE

### LawGic / Judge
```
D1 v0.1.0-stable (root, 494 lines)
    │
    ├─► D1 v1.0 tags (root, 494 lines) — milestone tags
    │
    ├─► D1 main (src/, 1,060 lines) — AUTHORITATIVE
    │       │
    │       ├─► D1 feature/rebrand: DELETED → EvoFuse stub (58 lines)
    │       │
    │       └─► D1 mesh/socket-layer: root version (494 lines) + minor src changes
    │
    └─► D2 main: "EvoFuse" name used for 8CV HUB (not Judge)
    │
    └─► D4 main: EvoFuse STUB (23 lines) — sectors/s2_evofuse.cpp
```

### 8CV Engine
```
D1 main: mesh::EightCV (C++, integrated with EnergyBank/Stabilizer)
    │
    ├─► D2 main: Figure8Engine (Python, figure-8 topology innovation)
    │
    └─► D4: Eight_Core_Velocity module (stub) + engine/eight_cv.hpp (stub)
```

### Buzzkill / Censor
```
D1 main: mesh::Buzzkill (C++, warrant+GL required, 4 modes)
    │
    └─► D4 main: mesh::Censor (C++, warrant+GL required, 7 modes, case records, SIT)
            │
            └─► WIRED TO ERM STUB (non-functional)
```

### PredatorGate
```
D1 main: mesh::PredatorGate (HMAC birth/admit, replay, strike, burn)
    │
    ├─► D2 main: burner::PredatorGate (IDENTICAL pattern, C++)
    │
    └─► D4 main: fc_flow::burner::PredatorGate (same pattern, libsodium)
```

### Dual Lock / Proof
```
D3 v1.0.0: MonitusProofEngine (HMAC 6-comp) + CrossoverNode (SHA256)
    │
    └─► ExecutorNode: **XOR verify** (not HMAC) — MISMATCH
    │
    └─► D4 main: mesh::Monitus (ported subset, ring buffer only)
```

---

## VERSION COMPARISON MATRIX

| Capability | D1 main | D1 rebrand | D2 main | D3 v1.0.0 | D4 main |
|------------|---------|------------|---------|-----------|---------|
| **Judge/Justice** | 1,060 lines ✅ | **DELETED** ❌ | N/A (EvoFuse=hub) | N/A | STUB (23 lines) |
| **Warrant/GL** | ✅ GreenLightTrigger | N/A | N/A | N/A | Censor requires (but ERM stub) |
| **3FA** | ✅ boolean checks | N/A | N/A | N/A | STUB |
| **Room Fall** | ✅ TuRF detection | N/A | N/A | N/A | N/A |
| **Justice Log** | ✅ std::hash ring buffer | N/A | N/A | N/A | N/A |
| **Verdict Archive** | ✅ | N/A | N/A | N/A | N/A |
| **Override (2 max)** | ✅ | N/A | Override gear shift | N/A | N/A |
| **8CV Engine** | ✅ C++ native | ✅ sectors | ✅ Python figure-8 | N/A | STUB |
| **Dual Lock** | N/A | N/A | N/A | HMAC→XOR mismatch | Ported subset |
| **Token Enforcement** | ✅ PredatorGate | ✅ sectors | ✅ PredatorGate C++ | N/A | ✅ PredatorGate |
| **Crypto** | OpenSSL HMAC | OpenSSL | OpenSSL | OpenSSL | **libsodium** |
| **Enforcement** | ✅ Buzzkill | N/A | BuzzkillEngine (callback) | N/A | ✅ Censor (real, unwired) |

---

## BREAKING CHANGES IDENTIFIED

1. **D1 `feature/rebrand`**: Deletes LawGic (1,525 lines) → adds EvoFuse stub (58 lines) — **complete removal of Judge authority**
2. **D1 `mesh/socket-layer`**: Deletes `src/daemon/CMakeLists.txt` and `src/burners/undisputed_coin.*` — **breaks daemon build**
3. **D2 `organize-files`**: Deletes `predator_gate/`, `burner/`, main engine file — **removes all Sector 2 related code**
4. **D3 HMAC→XOR**: ProofEngine generates HMAC, ExecutorNode verifies XOR — **crypto mismatch**
5. **D4 CMake**: Builds only crypto + censor + coin/token — **sectors/engine/predator/fuel not built**

---

**END OF VERSION MAP**