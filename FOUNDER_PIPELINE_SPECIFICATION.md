# FOUNDER_PIPELINE_SPECIFICATION.md

**Mission:** AIZQUAD-FLOWSTATION-PREBUILD-LB-001  
**Date:** 2026-12-13  
**Authority:** Founder — Sole Final Decision-Maker  
**Repository:** `/root/FlowStation-CommandCenter/repos/Sovereign_FC_FLOWStation` (Primary)

---

## 1. PIPELINE OVERVIEW

### 1.1 Founder's Original Vision (from FlowStationLab_Notes)

```
FORGE → SPLIT → SORT → INTEGRATE
```

**Core Philosophy:**
- Human + AI build logic together (collaborative lab)
- Versions compete, best wins
- Room Zero (SOC) signs off — sovereign approval
- Locked logic enters splitter → clean modules
- Modules sorted into Unix structure (headers/sources separated)
- Python logic → C++ precision compilation
- Tight, fast, sovereign mesh

---

## 2. PHASE SPECIFICATIONS

---

## PHASE 1 — LOGIC FORGE (FORGE & LOCK)

### 1.1 Purpose
Create active workspace, develop logic, lock approved version with cryptographic signature.

### 1.2 Commands

| Command | Description | Implementation |
|---------|-------------|----------------|
| `make forge ROOM=<room>` | Create active workspace | `flow_lock.py` + Makefile |
| `make lock ROOM=<room> V=<version>` | Lock active work | `flow_lock.py lock` |
| `make verify ROOM=<room>` | Verify lock integrity | `flow_lock.py verify` |
| `make list` | List locked rooms | `flow_lock.py list` |
| `make unlock ROOM=<room>` | Remove lock | `flow_lock.py unlock` |

### 1.3 Data Structures

**Lock Record (`forge/locked/<room>.lock.json`):**
```json
{
  "room": "room-2",
  "version": "v1",
  "locked_at": "2026-12-13T14:22:01Z",
  "signature": "a3f8b2c1...",
  "files": ["logic.py", "validate.py"],
  "file_count": 2,
  "status": "SOVEREIGN_APPROVED"
}
```

**Version Archive (`forge/versions/<room>/<version>/`):**
- Full copy of locked source
- Immutable reference

**Pipeline State (`shared/pipeline_state.json`):**
```json
{
  "phase_1_forge": {
    "status": "active",
    "locked_rooms": ["room-0", "room-2"]
  }
}
```

### 1.4 Lock Verification
- Recomputes SHA-256 of version directory
- Compares to stored signature
- Tamper detection → FAIL

### 1.5 Splitter Input Copy
On lock: `forge/active/<room>/` → `splitter/input/<room>/`

---

## PHASE 2 — MODULAR SPLITTER (SPLIT)

### 2.1 Purpose
Takes locked room logic and splits into clean, individual modules.

### 2.2 Commands

| Command | Description |
|---------|-------------|
| `make split ROOM=<room>` | Split locked code into modules |
| `make split-status ROOM=<room>` | Show split status |
| `make split-list` | List all split rooms |
| `make split-clean ROOM=<room>` | Clean split output |

### 2.3 Splitter Architecture

**Input:** `splitter/input/<room>/` (copied from lock)
**Output:** `splitter/output/<room>/`

#### 2.3.1 Python Splitter (`PythonSplitter`)
- Uses `ast` module for AST parsing
- Extracts: functions, classes, constants, imports
- Resolves dependencies between modules
- Deduplicates imports

#### 2.3.2 Generic Splitter (`GenericSplitter`)
- Regex-based for C/C++/JS
- C/C++ function pattern matching
- Handles `.cpp`, `.c`, `.h`, `.hpp`, `.cc`

#### 2.3.3 Module Writer
Writes to `splitter/output/<room>/`:
- `_imports.py` — consolidated imports
- `_constants.py` — all constants
- `<module_name>.py` / `.cpp` — individual modules
- `manifest.json` — complete module metadata

**Manifest Schema:**
```json
{
  "room": "room-2",
  "source_file": "forge/versions/room-2/v1/logic.py",
  "split_at": "2026-12-13T14:22:01Z",
  "total_lines": 450,
  "modules": [
    {
      "name": "validate",
      "kind": "function",
      "file": "validate.py",
      "lines": "10→45",
      "depends_on": ["check_signature"],
      "docstring": "Validate token signature"
    }
  ],
  "imports_file": "_imports.py",
  "constants_file": "_constants.py",
  "file_count": 12
}
```

### 2.4 Splitter Commands

| Command | Function |
|---------|----------|
| `cmd_split(room)` | Main split operation |
| `cmd_status(room)` | Show split manifest |
| `cmd_list()` | List all split rooms |
| `cmd_clean(room)` | Remove split output |

---

## PHASE 3 — UNIX FILE SORTER (SORT)

### 3.1 Purpose
Organizes split modules into sovereign Unix directory structure.

### 3.1 Categories (Priority Order)

| Priority | Category | Description | Patterns |
|----------|----------|-------------|----------|
| 1 | `core` | Core logic, algorithms | `main`, `core`, `engine`, `processor`, `handler`, `controller`, `manager` |
| 2 | `data` | Data models, schemas | `model`, `schema`, `struct`, `type`, `entity`, `record` |
| 3 | `io` | Input/output, streams | `reader`, `writer`, `loader`, `parser`, `stream` |
| 4 | `validation` | Validators, checkers | `valid`, `check`, `verify`, `guard`, `sanitize` |
| 5 | `utils` | Helpers, tools | `util`, `helper`, `format`, `convert`, `parse` |
| 6 | `config` | Settings, constants | `config`, `setting`, `constant`, `_constants` |
| 7 | `interfaces` | Abstract classes | `interface`, `abstract`, `protocol`, `base` |
| 8 | `headers` | C/C++ headers | `.h`, `.hpp` |
| 9 | `imports` | Import declarations | `_imports` |
| 10 | `tests` | Test files | `test_`, `_test`, `Test` |
| 99 | `misc` | Uncategorized | fallback |

### 3.2 Sorter Architecture

**Input:** `sorter/input/<room>/` (from splitter output)
**Output:** `sorter/output/<room>/<category>/`

**Process:**
1. Classify each file (name + content scan)
2. Copy to `sorter/output/<room>/<category>/`
3. Handle name collisions (append counter)
4. Write `sort_manifest.json`
5. Create category READMEs
6. Copy to `integration/input/<room>/`

### 3.3 Sort Manifest

```json
{
  "room": "room-2",
  "sort_at": "2026-12-13T14:22:01Z",
  "total_files": 42,
  "categories": {
    "core": 12,
    "data": 8,
    "validation": 5,
    "utils": 10,
    "tests": 6
  },
  "files": [
    {
      "name": "validate.py",
      "category": "validation",
      "reason": "name matches /validat/",
      "dest": "sorter/output/room-2/validation/validate.py"
    }
  ]
}
```

---

## PHASE 4 — INTEGRATION (INTEGRATE)

### 4.1 Purpose
Merge versions, seal logic, generate AI surface, wire into sovereign mesh.

### 4.2 Commands

| Command | Description |
|---------|-------------|
| `make unlock` | Unlock workstation (PIN) |
| `make lock-ws` | Lock workstation |
| `make integrate ROOM=<room>` | Full integration pipeline |
| `make merge ROOM=<room>` | Merge versions |
| `make seal ROOM=<room>` | Seal logic with signature |
| `make surface ROOM=<room>` | Generate AI surface |
| `make wire ROOM=<room>` | Wire into mesh |
| `make verify ROOM=<room>` | Verify logic lock |
| `make access ROOM=<room> LEVEL=grant|revoke` | Manage AI access |
| `make audit ROOM=<room>` | Show audit log |
| `make build ROOM=<room>` | Full pipeline (merge→seal→surface→wire) |

### 4.3 Integration Pipeline

```
merge → seal → surface → wire → mesh_manifest
  │         │        │        │
  ▼         ▼        ▼        ▼
merge/    locks/   surface/  output/mesh/
<room>/   <room>.  _surface.py  <room>/
          logic.json             mesh_manifest.json
```

### 4.4 Component Specifications

#### 4.4.1 Session Manager (`SessionManager`)
- **PIN:** PBKDF2-SHA256 (260,000 iterations, salt: `aizquad_sovereign_salt_v1`)
- **Session TTL:** 4 hours
- **Max PIN Attempts:** 3
- **Session Storage:** `shared/.session` (JSON, mode 0600)
- **PIN Storage:** `shared/.pin` (PBKDF2 hash, mode 0600)

#### 4.4.2 AI Access Control (`AIAccessControl`)
- **Levels:** `surface` (signatures only), `read` (full read), `none`
- **Persistence:** `shared/ai_access.json` (mode 0600)
- **Interactive Grant:** Prompts user for level choice

#### 4.4.3 Merge Engine (`MergeEngine`)
- **Input:** `forge/versions/<room>/` (all versions)
- **Scoring:** lines + (docstrings×10) + (comments×2)
- **Output:** `integration/merge/<room>/` + `merge_manifest.json`

#### 4.4.4 Logic Lock (`LogicLock`)
- **Seal:** SHA-256 of entire directory + surface extraction (AST)
- **Surface:** Function signatures + docstrings (AST extraction)
- **Lock File:** `integration/logic_locks/<room>.logic.json`
- **Verify:** Re-hash directory, compare signatures (HMAC)

#### 4.4.5 Surface Generator (`SurfaceGenerator`)
- **Input:** Logic lock surface dict
- **Output:** `_surface.py` (function signatures + docstrings only)
- **Purpose:** AI sees contract, not implementation

#### 4.4.6 Init Generator (`InitGenerator`)
- **Category `__init__.py`:** Exports all modules in category
- **Room `__init__.py`:** Imports categories + `_surface` + `get_surface()`
- **Mesh `__init__.py`:** Imports all rooms, `get_room(name)`

#### 4.4.6 Dependency Graph (`DependencyGraph`)
- **Source:** `manifest.json` from split phase
- **Algorithm:** Kahn's topological sort
- **Cycle Detection:** DFS with recursion stack
- **Output:** Topological order + cycle list

#### 4.4.7 Mesh Wirer (`MeshWirer`)
- **Input:** Sorted rooms + surfaces
- **Process:** Copy → Generate inits → Generate mesh manifest
- **Output:** `integration/output/mesh/<room>/` + `mesh_manifest.json`
- **Cycle Detection:** Reports cycles, continues wiring

---

## 5. TERMINAL BRIDGE SPECIFICATION (TypeScript)

### 5.1 Configuration
```typescript
interface BridgeConfig {
  workspaceRoot: string;      // default: process.cwd()
  pythonBinary: string;       // default: "python3"
  sessionTTLHours: number;    // default: 4
  maxPinAttempts: number;     // default: 3
  logLevel: LogLevel;         // default: "INFO"
  commandTimeout: number;     // default: 300000ms (5 min)
}
```

### 5.2 Pipeline Commands (TypeScript)

```typescript
// Phase 1
async lock(room: string, version: string): Promise<CommandResult>

// Phase 2
async split(room: string): Promise<CommandResult>

// Phase 3
async sort(room: string): Promise<CommandResult>

// Phase 4
async integrate(room: string): Promise<CommandResult>

// Full Pipeline
async runFullPipeline(room: string, version: string): Promise<void>

// Resume from failure
async resume(room?: string): Promise<void>
```

### 5.2 Session Management
- **PIN:** PBKDF2-SHA256 (260,000 iterations, salt: `aizquad_sovereign_salt_v1`)
- **Session TTL:** 4 hours (configurable)
- **Max PIN Attempts:** 3 (then locked)
- **Session File:** `shared/.session` (JSON, mode 0600)
- **PIN File:** `shared/.pin` (PBKDF2 hash, mode 0600)
- **Auto-lock:** Timer-based on session expiry

### 5.3 AI Access Control (TypeScript)
```typescript
// Levels: "surface" | "read" | "none"
async grantAIAccess(room: string, level: AIAccessLevel): void
revokeAIAccess(room: string): void
revokeAllAIAccess(): void
getAIAccessLevel(room: string): AIAccessLevel
canAIAccess(room: string): boolean
```

### 5.3 Pipeline State (TypeScript)
```typescript
interface PipelineState {
  lastRoom: string | null;
  lastAction: PipelinePhase | null;
  lastCompleted: PipelinePhase | null;
  lastFailed: PipelinePhase | null;
  resumeFrom: PipelinePhase | null;
  timestamp: string;
}
```

### 5.4 Audit Log (TypeScript)
```typescript
interface LogEntry {
  ts: string;      // ISO timestamp
  action: string;
  room: string;
  detail: string;
}

// Methods:
audit(action, room, detail)
getAuditLog(limit=50): LogEntry[]
getAuditByAction(action, limit=20): LogEntry[]
getAuditByRoom(room, limit=20): LogEntry[]
```

### 5.5 Mesh & Lock Readers
```typescript
getMeshManifest(): MeshManifest | null
listMeshRooms(): string[]
getLogicLock(room: string): LockRecord | null
async verifyRoom(room: string): Promise<boolean>
listLockedRooms(): LockRecord[]
```

---

## 6. LAB STATUS SPECIFICATION (Python)

### 6.1 Dashboard Sections

| Section | Check |
|---------|-------|
| Pipeline Phases | forge/splitter/sorter/integration dirs |
| Mesh Rooms | 6 rooms (0-5), lock status, module count |
| 8 Core Engine | 8 cores, active/idle status |
| Lab Rooms | Human/AI room notes, chat log |

### 6.2 Room Status Logic
```python
# Room status:
if room_path.exists():
    cpp_files = room_path.rglob("*.cpp")
    if cpp_files: status = "● N modules"
    else: status = "◌ initialized"
else: status = "◯ empty"

# Lock status:
if locked_path.exists(): "🔒 LOCKED"
```

### 6.3 Engine Status
- 8 cores (1-8)
- Active: `engine/core-N/` has files
- Visual: `[1][2]...` (green=active, dim=idle)

---

## 7. MAKEFILE TARGET SPECIFICATION

### 7.1 Phase Targets
| Target | Phase | Command |
|--------|-------|---------|
| `forge` | 1 | `mkdir -p forge/active/$(ROOM)` |
| `lock` | 1 | `python3 flow_lock.py lock $(ROOM) $(VERSION)` |
| `split` | 2 | `python3 flow_split.py split $(ROOM)` |
| `sort` | 3 | `python3 flow_sort.py sort $(ROOM)` |
| `unlock` | 4 | `python3 flow_integrate.py unlock` |
| `lock-ws` | 4 | `python3 flow_integrate.py lock` |
| `integrate` | 4 | `python3 flow_integrate.py build $(ROOM)` |
| `verify` | 4 | `python3 flow_integrate.py verify $(ROOM)` |
| `build` | All | `forge → lock → split → sort → integrate` |

### 7.2 Quality Targets
| Target | Command |
|--------|---------|
| `test` | `pytest tests/ -v` (venv aware) |
| `lint` | `ruff check *.py` (venv aware) |
| `format` | `black *.py` (venv aware) |
| `check` | `mypy *.py --ignore-missing-imports` |

### 7.3 C++ Build Targets
| Target | Command |
|--------|---------|
| `cpp-build` | `cmake + cmake --build` in `build/cpp` |
| `cpp-test` | `ctest --output-on-failure` |
| `cpp-clean` | `rm -rf build/cpp` |

### 7.4 Utility Targets
| Target | Action |
|--------|--------|
| `status` | `flow_integrate.py status` |
| `list` | Locked/split/sorted/integrated rooms |
| `clean` | Remove all output dirs + build |
| `reset` | Clean + delete locks/versions/session |
| `install` | Create venv, install requirements.txt |
| `package` | Tarball mesh + locks + state |
| `release` | `test lint verify package` |

---

## 8. FILE SYSTEM CONTRACT

### 8.1 Directory Structure
```
FlowStation/
├── .devcontainer/
│   ├── devcontainer.json
│   └── post-create.sh
├── .flowstation/
│   ├── config.json
│   └── pipeline.json
├── forge/
│   ├── active/<room>/           # Active work
│   ├── locked/<room>.lock.json  # Lock records
│   └── versions/<room>/<ver>/   # Version archives
├── splitter/
│   ├── input/<room>/            # From lock
│   └── output/<room>/           # Split modules
├── sorter/
│   ├── input/<room>/            # From splitter
│   └── output/<room>/<cat>/     # Sorted modules
├── integration/
│   ├── input/<room>/            # From sorter
│   ├── merge/<room>/            # Merged versions
│   ├── logic_locks/<room>.logic.json
│   └── output/mesh/<room>/      # Wired mesh
├── shared/
│   ├── pipeline_state.json
│   ├── .session                 # Session token
│   ├── .pin                     # PBKDF2 hash
│   ├── ai_access.json           # AI permissions
│   ├── audit.log                # Append-only JSON lines
│   └── chat_log.md
├── engine/
│   └── core-1..8/
├── tools/
│   ├── flow_lock.py
│   ├── flow_split.py
│   ├── flow_sort.py
│   ├── flow_integrate.py
│   └── lab_status.py
├── Makefile
├── CMakeLists.txt
└── requirements.txt / pyproject.toml
```

---

## 9. CRYPTOGRAPHIC SPECIFICATIONS

### 9.1 Hashing
- **SHA-256:** Lock signatures, directory hashes
- **HMAC-SHA256:** JudgeBridge auth, response verification
- **PBKDF2-SHA256:** PIN hashing (260,000 iterations)
- **HKDF-SHA256:** Key derivation (KEK, Judge HMAC, TOTP secret)

### 9.2 Key Derivation (Master Secret → Derived Keys)
| Key | Context | Domain Separation | Epoch |
|-----|---------|-------------------|-------|
| KEK | Relay IPC | `sovereign-relay-kek` | 0 |
| Judge HMAC | JudgeBridge ↔ Python | `sovereign-judge-hmac` | 0 |
| TOTP Secret | Room 0 TOTP | `sovereign-totp-secret` | 0 |

### 9.3 TOTP (RFC 6238)
- **Algorithm:** HMAC-SHA256 (stronger than RFC 6238 SHA-1)
- **Time Step:** 30 seconds
- **Digits:** 6
- **Counter:** `floor(timestamp_ms / 30000)`
- **Signature:** HMAC-SHA256 over `totp_code|patrol_token|session_id|user_id|ruling_id|issued_at`

---

## 10. SECURITY REQUIREMENTS

### 10.1 Fail-Closed Principles
- All validation functions return `false` on error
- Missing evidence → DENIED
- Exceptions caught → logged + denied
- No implicit authorization

### 10.2 Memory Security
- `SecureBuffer<N>` RAII wrapper (mlock + deep wipe)
- `RAMWiper::secure_zero()` — volatile write + memory barrier
- `RAMWiper::deep_wipe()` — 4-pass (0xFF, 0x00, 0xAA, 0x00)
- `mlock`/`munlock` for sensitive buffers

### 10.3 Constant-Time Operations
- HMAC comparison: XOR diff across all bytes
- Token verification: constant-time compare
- PIN verification: `hmac.compare_digest()`

### 10.4 Audit Trail
- Append-only JSON lines (`shared/audit.log`)
- Every significant action logged
- Tamper-evident (HMAC on each entry in production)

---

## 11. TEST SPECIFICATIONS

### 11.1 Acceptance Tests (Light Build)

| Test | Description |
|------|-------------|
| **TEST 1** | Import 5 versions → all originals intact |
| **TEST 2** | Contribution comparison → trace to source |
| **TEST 3** | Fusion proposal + conflict report |
| **TEST 4** | Founder selection → frozen snapshot |
| **TEST 5** | Shift Desk → load brief, record, close, fresh session |
| **TEST 6** | Preservation → originals unchanged |

### 11.2 Required Test Coverage
| Component | Test Types |
|-----------|------------|
| `flow_lock.py` | Lock, verify, list, unlock, tamper detection |
| `flow_split.py` | Split, status, list, clean, Python + C++ |
| `flow_sort.py` | Sort, status, tree, list, clean, classification |
| `flow_integrate.py` | Merge, seal, surface, wire, verify, access, audit, build |
| `TerminalBridge.ts` | Command exec, session, AI access, pipeline state |
| `lab_status.py` | Phase check, rooms, engine, lab rooms |

---

**Specification Complete.**

**Document Generated:** 2026-12-13  
**Mission:** AIZQUAD-FLOWSTATION-PREBUILD-LB-001  
**Authority:** Founder — Sole Final Decision-Maker