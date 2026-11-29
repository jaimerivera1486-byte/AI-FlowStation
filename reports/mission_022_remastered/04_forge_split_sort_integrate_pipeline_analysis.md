# Mission 022 — FORGE/SPLIT/SORT/INTEGRATE Pipeline Analysis
## WP2: Original Pipeline Deep Dive

**Date**: 2026-11-24  
**Repository**: `Sovereign_FC_FLOWStation` (Division 2)  
**Evidence Classification**: VERIFIED / PARTIALLY VERIFIED  

---

## Executive Summary

The original FlowStation pipeline is a **4-phase sovereign build system** that transforms raw room logic into a cryptographically sealed, dependency-ordered mesh. Each phase has a specific purpose, input/output contracts, and validation gates.

**Pipeline Flow**: `FORGE` → `SPLIT` → `SORT` → `INTEGRATE`

---

## Phase 1: FORGE — `flow_lock.py`

### Purpose
Lock approved room logic with a SHA-256 signature so it cannot be modified without detection.

### Input
- `forge/active/{room}/` — Active development directory for a room

### Process
1. Validate source exists and has content
2. Check version not already locked
3. Archive to `forge/versions/{room}/{version}/`
4. Copy to `splitter/input/{room}/` (feeds Phase 2)
5. Generate SHA-256 directory signature
6. Write lock record: `forge/locked/{room}.lock.json`
7. Update `pipeline_state.json`

### Lock Record Structure
```json
{
  "room": "room-2",
  "version": "v1",
  "locked_at": "2026-11-24T10:30:00.000Z",
  "signature": "a1b2c3d4...",
  "files": ["module1.py", "core/engine.cpp"],
  "file_count": 42,
  "status": "SOVEREIGN_APPROVED"
}
```

### Verification
```python
# Recalculates signature from version archive
# Compares with lock record signature
# Returns: UNTAMPERED / COMPROMISED
```

### Phase Gate
- **Entry**: `make forge ROOM=room-2` (creates active forge)
- **Exit**: `make lock ROOM=room-2 V=v1` → produces lock file
- **Next**: `make split ROOM=room-2`

---

## Phase 2: SPLIT — `flow_split.py`

### Purpose
Decompose locked logic into clean, individual modules. Divide and conquer — each module does ONE thing.

### Input
- `splitter/input/{room}/` (copied from FORGE output)

### Process
1. Validate lock exists for room
2. Find all source files (`.py`, `.cpp`, `.c`, `.h`, `.hpp`, `.cc`)
3. For each file, choose splitter:
   - **PythonSplitter**: AST-based (functions, classes, constants, imports)
   - **GenericSplitter**: Regex-based (C/C++ functions)
4. Extract modules with metadata:
   - Name, kind (function/class/constant/imports)
   - Source code, origin file, line range
   - Docstring
   - Dependencies (name references)
4. Write modules to `splitter/output/{room}/`
5. Generate `manifest.json` per room
6. Copy to `sorter/input/{room}/` (feeds Phase 3)

### Module Structure
```
splitter/output/room-2/
├── _imports.py          # Consolidated imports
├── _constants.py        # Top-level constants
├── process_data.py      # Individual function
├── DataProcessor.py     # Individual class
├── validate_input.py    # Validator function
└── manifest.json        # Complete module inventory
```

### Manifest Example
```json
{
  "room": "room-2",
  "source_file": "splitter/input/room-2/core.py",
  "split_at": "2026-11-24T10:35:00.000Z",
  "total_lines": 1250,
  "modules": [
    {
      "name": "process_data",
      "kind": "function",
      "file": "process_data.py",
      "lines": "10→45",
      "depends_on": ["validate_input", "DataProcessor"],
      "docstring": "Process input data with configuration."
    }
  ],
  "imports_file": "_imports.py",
  "constants_file": "_constants.py",
  "file_count": 15
}
```

### Phase Gate
- **Entry**: `make split ROOM=room-2` (requires lock)
- **Exit**: Modules in `splitter/output/{room}/` + manifest
- **Next**: `make sort ROOM=room-2`

---

## Phase 3: SORT — `flow_sort.py`

### Purpose
Organize split modules into a clean, sovereign Unix file structure. Every file has a place. Every place has a purpose.

### Input
- `sorter/input/{room}/` (copied from SPLIT output)

### Classification System (Priority-Ordered)

| Priority | Category | Description | Patterns |
|----------|----------|-------------|----------|
| 1 | **core** | Core logic, algorithms, main processing | `main\|core\|engine\|processor\|handler\|controller\|manager`, `algorithm\|logic\|compute\|calculate\|process\|execute\|run` |
| 2 | **data** | Data models, schemas, structures, types | `model\|schema\|struct\|type\|entity\|record\|data` |
| 3 | **io** | Input/output, file operations, streams | `reader\|writer\|loader\|saver\|parser\|serializer\|io` |
| 4 | **validation** | Validators, sanitizers, checkers | `valid\|check\|verify\|assert\|guard\|sanitize\|clean` |
| 5 | **utils** | Utilities, helpers, common functions | `util\|helper\|common\|shared\|tool\|misc\|format` |
| 6 | **config** | Configuration, constants, settings | `_constants\|config\|setting\|env\|constant\|param` |
| 7 | **interfaces** | Abstract classes, interfaces, protocols | `interface\|abstract\|protocol\|base\|abc\|contract` |
| 8 | **headers** | C/C++ header files | Extension: `.h`, `.hpp` |
| 9 | **imports** | Import declarations | `_imports` prefix |
| 10 | **tests** | Test files, fixtures | `test\|spec\|fixture\|mock\|stub\|fake` |
| 99 | **misc** | Uncategorized | Fallback |

### Process
1. Classify each file (name patterns → content scan for Python)
2. Copy to `sorter/output/{room}/{category}/`
3. Handle name collisions (append `_1`, `_2`, etc.)
4. Write `sort_manifest.json` + `README.md` per category
5. Copy to `integration/input/{room}/` (feeds Phase 4)

### Output Structure
```
sorter/output/room-2/
├── core/
│   ├── process_data.py
│   ├── DataProcessor.py
│   └── README.md
├── data/
│   ├── DataModel.py
│   └── README.md
├── validation/
│   ├── validate_input.py
│   └── README.md
├── config/
│   ├── _constants.py
│   └── README.md
├── imports/
│   └── _imports.py
└── sort_manifest.json
```

### Phase Gate
- **Entry**: `make sort ROOM=room-2` (requires split output)
- **Exit**: Organized modules in `sorter/output/{room}/`
- **Next**: `make integrate ROOM=room-2`

---

## Phase 4: INTEGRATE — `flow_integrate.py`

### Purpose
Merge versions, seal logic with LogicLock, generate AI surfaces, wire the sovereign mesh.

### Sub-Commands
| Command | Purpose |
|---------|---------|
| `unlock` | PIN unlock workstation |
| `lock` | PIN lock workstation |
| `merge <room>` | Merge all versions → best-of |
| `seal <room>` | LogicLock SHA-256 + surface extraction |
| `surface <room>` | Generate `_surface.py` for AI |
| `wire <room>` | Dependency graph + topological sort + mesh wiring |
| `verify <room>` | Verify LogicLock integrity |
| `access <room> <grant\|deny\|revoke>` | AI access control |
| `audit <room>` | Show audit log |
| `build <room>` | Full pipeline (merge→seal→surface→wire) |
| `status` | Integration status dashboard |

---

### 4.1 Merge Engine — Best-of Version Selection

```python
def _score_file(self, path: Path) -> int:
    content = path.read_text()
    lines = len(content.splitlines())
    docstrings = content.count('"""') // 2
    comments = content.count('#')
    return lines + (docstrings * 10) + (comments * 2)

# For each module across all versions:
# 1. Collect all versions of each file
# 2. Score each version
# 3. Pick highest score (tie: most recent version)
# 4. Write merged output to integration/merge/{room}/
```

### 4.2 LogicLock — Cryptographic Sealing

```python
def _hash_dir(self, dir_path: Path) -> str:
    sha256 = hashlib.sha256()
    for file in sorted(dir_path.rglob("*")):
        if file.is_file() and file.name != "logic_lock.json":
            sha256.update(str(file.relative_to(dir_path)).encode())
            with open(file, "rb") as f:
                for chunk in iter(lambda: f.read(8192), b""):
                    sha256.update(chunk)
    return sha256.hexdigest()

def _extract_surface(self, dir_path: Path) -> dict:
    # AST parsing of .py files
    # For each top-level function/class:
    #   - name, args, return annotation, docstring
    # For each class: name, kind="class", docstring
    # Returns: {file_rel: [surface_entries]}
```

### Lock Record
```json
{
  "room": "room-2",
  "sealed_at": "2026-11-24T10:45:00.000Z",
  "signature": "a1b2c3d4...",
  "surface": {
    "core/process_data.py": [
      {"name": "process_data", "args": ["input", "config"], "returns": "dict", "doc": "Process input...", "line": 10}
    ]
  },
  "status": "SEALED",
  "version": "1.0"
}
```

### 4.3 Surface Generation — `_surface.py`

```python
# Generated file — what AI sees
SURFACE_VERSION = "1.0"
ROOM = "room-2"

# ── core/process_data.py ──
def process_data(input: str, config: dict) -> dict:
    """Process input data with configuration."""
    ...

class DataProcessor:
    """Handles data transformation pipelines."""
    ...
```

### 4.4 Mesh Wiring — Dependency Resolution

```python
# Build dependency graph from split manifests
graph = {"process_data": ["validate_input", "DataProcessor"], ...}

# Kahn's algorithm for topological sort
def topological_sort(graph):
    in_degree = {n: 0 for n in graph}
    for node, deps in graph.items():
        for dep in deps:
            in_degree[dep] += 1
    queue = [n for n, d in in_degree.items() if d == 0]
    order = []
    while queue:
        node = queue.pop(0)
        order.append(node)
        for dep in graph.get(node, []):
            in_degree[dep] -= 1
            if in_degree[dep] == 0:
                queue.append(dep)
    cycles = [n for n in graph if n not in order]
    return order, cycles

# Generate __init__.py files with explicit imports
# Master mesh __init__.py with room imports
```

### 4.4 AI Access Control (Integrated)

```python
class AIAccessControl:
    def grant(self, room: str, level: str = "surface"):
        # level: 'surface' or 'read'
        # Interactive user prompt for level selection
    
    def check(self, room: str, file_path: str) -> tuple[bool, str]:
        # Returns (allowed, level)
        # Audit logs every check
```

---

## Pipeline State Machine

**File**: `pipeline_state.json` + `lab_status.py`

```json
{
  "phase_1_forge": {"status": "active", "locked_rooms": ["room-2"]},
  "phase_2_split": {"status": "active", "modules_created": 42, "last_room": "room-2"},
  "phase_3_sort": {"status": "active", "files_sorted": 156, "categories": {"core": 15, "data": 8}},
  "phase_4_integrate": {"status": "active", "rooms_integrated": ["room-2"]},
  "engine_cores": {"active": [1,2,3], "idle": [4,5,6,7,8]}
}
```

### Phase Dependencies
```
FORGE (lock) 
    → SPLIT (requires lock)
        → SORT (requires split output)
            → INTEGRATE (requires sort output)
                → merge (requires versions)
                → seal (requires merge output)
                → surface (requires logic lock)
                → wire (requires surface + sorted)
                → verify (requires logic lock)
```

---

## Room Zero Approval Gate

### Original Design Intent
- **Room 0 (Sovereign Fuel)** = Authentication, SOC alarms, entropy source
- **FORGE phase** requires Room 0 approval for logic lock
- **LogicLock** signature = Room 0 authority stamp
- **Green Light** from Room 2 (Justice Py) required for INTEGRATE

### Implementation Evidence
```python
# In flow_integrate.py - SessionManager requires PIN unlock
# All commands gated by session.require_session()
# AIAccessControl requires interactive user approval
# LogicLock seal = sovereign approval
```

---

## Division 5 Comparison

| Pipeline Component | Division 2 (Original) | Division 5 (Current) | Status |
|--------------------|----------------------|---------------------|--------|
| `flow_lock.py` | ✅ Complete | ✅ Copied to `src/pipeline/` | **PRESENT** |
| `flow_split.py` | ✅ Complete | ✅ Copied to `src/pipeline/` | **PRESENT** |
| `flow_sort.py` | ✅ Complete | ✅ Copied to `src/pipeline/` | **PRESENT** |
| `flow_integrate.py` | ✅ Complete | ✅ Copied to `src/pipeline/` | **PRESENT** |
| `lab_status.py` | ✅ Complete | ✅ Copied to `src/pipeline/` | **PRESENT** |
| **Authorization** | PIN gate + interactive AI approval | ❌ MISSING | **GAP** |
| **LogicLock Verification** | SHA-256 + surface extraction | Python only, no C++ | **PARTIAL** |
| **Mesh Wiring** | Topological sort + __init__.py | Python only | **PARTIAL** |
| **AI Access Control** | Interactive user approval | ❌ MISSING | **GAP** |
| **PIN/TTL Gate** | 6-digit PIN, 4hr TTL | ❌ MISSING | **GAP** |
| **Audit Logging** | JSON audit log | ❌ MISSING | **GAP** |

---

## Evidence Summary

| Finding | Classification | Evidence |
|---------|----------------|----------|
| 4-phase pipeline implemented | **VERIFIED** | 4 complete Python tools |
| FORGE: SHA-256 directory lock | **VERIFIED** | `flow_lock.py` lines 55-204 |
| SPLIT: AST + regex decomposition | **VERIFIED** | `flow_split.py` lines 149-330 |
| SORT: 11-category classification | **VERIFIED** | `flow_sort.py` lines 65-179 |
| INTEGRATE: merge/seal/surface/wire | **VERIFIED** | `flow_integrate.py` lines 410-1250 |
| LogicLock SHA-256 sealing | **VERIFIED** | `flow_integrate.py` lines 510-650 |
| Surface extraction (AST) | **VERIFIED** | `flow_integrate.py` lines 528-602 |
| Topological sort (Kahn's) | **VERIFIED** | `flow_integrate.py` lines 864-893 |
| Cycle detection (DFS) | **VERIFIED** | `flow_integrate.py` lines 895-924 |
| AI Access Control | **VERIFIED** | `flow_integrate.py` lines 306-408 |
| PIN/TTL Session Manager | **VERIFIED** | `flow_integrate.py` lines 143-290 |
| Audit Logging | **VERIFIED** | `flow_integrate.py` lines 125-136 |
| Pipeline State JSON | **VERIFIED** | `pipeline_state.json` + `lab_status.py` |

---

## Critical Gaps for Division 5

1. **No Authorization Integration** — Python tools run independently, no PEU governance
2. **No C++ LogicLock** — Verification only in Python
3. **No C++ Mesh Wiring** — Dependency resolution only in Python
4. **No PIN/TTL in C++** — Workstation lock only in Python
5. **No AI Access Control in C++** — Only Python interactive prompts
6. **No Audit Log Integration** — Python audit.log not connected to C++ Memory Depot

---

## Conclusion

The original FORGE→SPLIT→SORT→INTEGRATE pipeline is **fully implemented and functional in Python** (Division 2). It provides:
- Cryptographic logic locking (SHA-256)
- Automated module decomposition (AST + regex)
- Sovereign file organization (11 categories)
- Best-of-version merging
- LogicLock sealing with AI surface extraction
- Dependency-ordered mesh wiring (topological sort)
- Interactive AI access control
- PIN/TTL workstation security
- Complete audit trail

**Division 5 has the Python tools but lacks the authorization integration** — they run as standalone scripts without PEU governance, PIN gates, or C++ equivalents.

**Phase 4 Recovery Must Include**: C++ authorization wrappers for all pipeline tools, PIN/TTL in C++, LogicLock verification in C++, AI Access Control in C++.