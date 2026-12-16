# SHIFT_DESK_SPECIFICATION.md

**Mission:** AIZQUAD-FLOWSTATION-PREBUILD-LB-001  
**Date:** 2026-12-13  
**Authority:** Founder — Sole Final Decision-Maker  

---

## 1. SHIFT DESK OVERVIEW

The Shift Desk is the AI's persistent operational console. It ensures continuity across AI shift boundaries and provides the Founder with a complete record of AI activity.

### 1.1 Core Principle
> **The AI is a worker, not the authority.** The Shift Desk enforces this by making all AI activity visible, attributable, and reversible.

### 1.2 Shift Lifecycle

```
CLOCK IN → WORK → CLOCK OUT
```

---

## 2. CLOCK IN PROCEDURE

Before any development work, the AI must:

### 2.1 Load Context (Automatic)
1. **Situation Brief** — Current project state, active issues
2. **Project Intelligence** — Architecture, decisions, risks
3. **Current Founder Instructions** — Active directives, constraints
4. **Pipeline State** — `shared/pipeline_state.json`
5. **Approved Decisions** — `shared/decisions.md` (if exists)
6. **Previous Shift Report** — Last `SHIFT_REPORT_<MISSION>_<SHIFT>.md`
6. **Pending Work** — Open issues, unresolved conflicts

### 2.2 Acknowledgment (Required)
The AI must explicitly acknowledge:
- Active assignment and boundaries
- Current Founder instructions
- Active decisions and constraints
- Pipeline state and active room

**Acknowledgment Format:**
```
SHIFT CLOCK-IN: 2026-12-13T14:30:00Z
MISSION: AIZQUAD-FLOWSTATION-PREBUILD-LB-001
ASSIGNMENT: Pre-build architecture recovery + light build
BOUNDARIES: READ-ONLY investigation, documentation, pre-build design
ACTIVE DECISIONS: DEC-001 through DEC-015 (see FOUNDER_DECISION_REGISTER.md)
PIPELINE STATE: Phase 4 initialized, room-0 locked v2
ACKNOWLEDGED: Yes — boundaries understood, no implementation without approval
```

---

## 3. SHIFT DESK COMPONENTS

### 3.1 Persistent Records (Survive Shift Boundaries)

| Record | Location | Purpose |
|--------|----------|---------|
| **Situation Brief** | `shared/situation_brief.md` | Current project state |
| **Project Intelligence** | `shared/project_intelligence.md` | Architecture, decisions, risks |
| **Founder Instructions** | `shared/founder_instructions.md` | Active directives |
| **Pipeline State** | `shared/pipeline_state.json` | Phase, locked rooms, engine |
| **Approved Decisions** | `shared/decisions.md` | Founder-approved decisions |
| **AI Observations** | `.lab/ai-room/notes.md` | AI insights, suggestions |
| **Human Notes** | `.lab/human-room/notes.md` | Founder notes, decisions |
| **Decisions Log** | `shared/decisions_log.md` | All decisions with rationale |
| **Chat Log** | `shared/chat_log.md` | Full session history |
| **Approved Work** | `.lab/human-room/approved/` | Founder-approved implementations |
| **Rejected Proposals** | `.lab/human-room/rejected/` | Founder-rejected proposals |
| **Open Questions** | `shared/open_questions.md` | Unresolved items |

### 3.2 Session-Only Data (Cleared on Clock Out)

| Data | Location | Cleared On Clock Out |
|------|----------|---------------------|
| AI working drafts | `.lab/ai-room/drafts/` | ✅ |
| AI suggestions queue | `.lab/ai-room/suggestions/` | ✅ |
| Temporary working notes | `.lab/ai-room/temp/` | ✅ |
| Session-only scratch data | `.lab/ai-room/scratch/` | ✅ |
| Unverified hypotheses | `.lab/ai-room/hypotheses/` | ✅ |

### 3.3 Protected Records (Never Cleared)

| Record | Location | Protection |
|--------|----------|------------|
| Founder decisions | `shared/decisions.md` | Immutable |
| Audit log | `shared/audit.log` | Append-only |
| Pipeline state | `shared/pipeline_state.json` | Versioned |
| Decisions log | `shared/decisions_log.md` | Append-only |
| Chat log | `shared/chat_log.md` | Append-only |
| Approved implementations | `.lab/human-room/approved/` | Immutable |
| Rejected proposals | `.lab/human-room/rejected/` | Immutable |

---

## 4. CLOCK OUT PROCEDURE

### 4.1 Pre-Checklist (Required)

Before clocking out, AI must verify:

- [ ] All completed work saved with exact status
- [ ] Modified files recorded (git status captured)
- [ ] Tests run and actual results recorded
- [ ] Failures and unresolved problems documented
- [ ] Decisions and their source recorded
- [ ] AI observations separated from Founder instructions
- [ ] Final shift report prepared
- [ ] Persistent project intelligence preserved
- [ ] Temporary working notes and session-only scratch data cleared
- [ ] Next shift can reconstruct context from saved records

### 4.2 Final Shift Report (Required)

**Format:** `SHIFT_REPORT_<MISSION>_<SHIFT>.md`

**Required Sections:**
1. **Shift Metadata** — Start/end time, duration, AI identity
2. **Work Completed** — Files modified, tests run, features implemented
3. **Tests Run** — Actual results (not "passed", exact output)
4. **Failures & Unresolved** — Exact errors, blockers
5. **Decisions Made** — With source references
6. **AI Observations** — Separated from Founder instructions
6. **Pending Work** — What remains, blockers
7. **Next Shift Handoff** — What next AI needs to know

### 4.3 Cleanup (Automatic)

On clock out, system clears:
- `.lab/ai-room/drafts/` → deleted
- `.lab/ai-room/suggestions/` → deleted
- `.lab/ai-room/temp/` → deleted
- `.lab/ai-room/scratch/` → deleted
- `.lab/ai-room/hypotheses/` → deleted
- `.lab/ai-room/scratch/` → deleted

**Preserved:** All persistent records (see 3.1)

---

## 5. SHIFT DESK DATA MODEL

### 5.1 Situation Brief (`shared/situation_brief.md`)
```markdown
# Situation Brief — 2026-12-13

## Project: AIZQUAD-FLOWSTATION-PREBUILD-LB-001
## Phase: Pre-build Architecture Recovery
## Status: Architecture recovery complete, light build pending decisions

## Active Issues:
1. Python Judge authority conflict (CRITICAL)
2. Boolean 3FA validation (BLOCKER-005)
3. 4 rooms missing (1,3,4,5)
4. JudgeBridge delegation to Python (wrong authority)

## Pipeline State:
- Phase 1 (Lock): room-0 v2, room-2 pending
- Phase 2 (Split): Ready
- Phase 3 (Sort): Ready
- Phase 4 (Integrate): Awaiting decisions
```

### 5.2 Project Intelligence (`shared/project_intelligence.md`)
```markdown
# Project Intelligence — AIZQUAD Lab

## Architecture:
- LawGic (Room 2) = Sole Judge (design)
- Room 0 = SOC/Fuel (key vault, TOTP, SOC)
- Python = Secretary/Recorder (NOT Judge)
- Rooms 1-5 = Enforcers/Sensors (missing)

## Key Decisions:
- DEC-001: FCFlowCore repurpose (PENDING)
- DEC-002: ERM scoring → LawGic only (PENDING)
- DEC-003: Python Judge → Secretary (PENDING)
- DEC-005: FLEX separation (PENDING)

## Risks:
- Boolean 3FA (BLOCKER-005) — CRITICAL
- Python Judge authority — CRITICAL
- 4 rooms missing — CRITICAL
```

### 5.3 Founder Instructions (`shared/founder_instructions.md`)
```markdown
# Founder Instructions — Active

## Current Directives:
1. DO NOT implement — pre-build design only
2. DO NOT modify locked logic
3. DO NOT execute untrusted code
4. Preserve all originals
4. Document all contradictions
5. Report ambiguities, don't invent answers

## Constraints:
- READ-ONLY investigation
- No implementation without approval
- No commits/pushes
- No branch changes
```

### 5.4 Decisions Log (`shared/decisions.md`)
```markdown
# Founder Decisions Log

| ID | Decision | Status | Date |
|----|----------|--------|------|
| DEC-001 | FCFlowCore repurpose | PENDING | - |
| DEC-002 | ERM scoring → LawGic only | PENDING | - |
| DEC-003 | Python Judge → Secretary | PENDING | - |
| DEC-004 | FCFlowCore authority | PENDING | - |
| DEC-005 | FLEX separation | PENDING | - |
| DEC-006 | FLEX versioning | DEFERRED | - |
| DEC-007 | ERM scoring authority | PENDING | - |
| DEC-007 | Python Judge rebuild | PENDING | - |
| DEC-008 | FCFlowCore authority | PENDING | - |
| DEC-009 | ERM scoring | PENDING | - |
| DEC-010 | Secretary persistence | PENDING | - |
| DEC-011 | Room registration | PENDING | - |
| DEC-012 | ScrambleBoot key sync | PENDING | - |
| DEC-013 | Secretary scope | PENDING | - |
| DEC-014 | Room registration | PENDING | - |
| DEC-015 | ScrambleBoot sync | PENDING | - |
```

### 5.4 Decisions Log (`shared/decisions_log.md`)
```markdown
# Decisions Log — Detailed

## DEC-001: FCFlowCore Fate
- **Date:** 2026-12-13
- **Options:** A) Remove, B) Repurpose (routing only), C) Keep with boundary, D) Secretary helper
- **Recommendation:** B — Repurpose to token routing only
- **Reason:** Removes competing judgment, preserves figure-8 topology
- **Status:** PENDING Founder approval

## DEC-002: ERM Scoring Authority
- **Date:** 2026-12-13
- **Options:** A) LawGic only, B) Python assisted, C) Split
- **Recommendation:** A — LawGic sole Judge
- **Reason:** Sole Judge principle, removes duplicate authority
- **Status:** PENDING Founder approval
```

---

## 6. SHIFT HANDOFF PROTOCOL

### 6.1 Next Shift Reconstruction

The next AI shift must reconstruct context from:

1. **Read in order:**
   - `shared/situation_brief.md`
   - `shared/project_intelligence.md`
   - `shared/founder_instructions.md`
   - `shared/decisions.md`
   - `shared/decisions_log.md`
   - `shared/pipeline_state.json`
   - `shared/decisions.md`
   - Last `SHIFT_REPORT_<MISSION>_<SHIFT>.md`

2. **Verify:**
   - Pipeline state matches `shared/pipeline_state.json`
   - Git status matches expected (17 commits ahead, 17 modified, 55 untracked)
   - No uncommitted destructive changes

3. **Acknowledge:**
   - Read `shared/founder_instructions.md`
   - Confirm boundaries (READ-ONLY, no implementation)
   - Acknowledge active decisions (DEC-001 through DEC-015)

---

## 7. SHIFT DESK COMMANDS (Makefile Integration)

### 7.1 Shift Management Targets

| Target | Description |
|--------|-------------|
| `make session-start` | Clock in: load context, show dashboard, log start |
| `make session-end` | Clock out: save report, clear temp, log end |
| `make shift-report` | Generate final shift report |
| `make shift-handoff` | Prepare handoff package for next shift |

### 5.2 Implementation (Makefile)

```makefile
.PHONY: session-start session-end shift-report shift-handoff

session-start:
	@echo "$(CYAN)$(BOLD)╔═══════════════════════════════════════════╗$(RESET)"
	@echo "$(CYAN)$(BOLD)║  SHIFT CLOCK-IN                           ║$(RESET)"
	@echo "$(CYAN)$(BOLD)╚═══════════════════════════════════════════╝$(RESET)"
	@$(PYTHON) -c "
import json, datetime
from pathlib import Path
ROOT = Path('.')
# Load context
situation = (ROOT / 'shared' / 'situation_brief.md').read_text()
intelligence = (ROOT / 'shared' / 'project_intelligence.md').read_text()
instructions = (ROOT / 'shared' / 'founder_instructions.md').read_text()
decisions = (ROOT / 'shared' / 'decisions.md').read_text()
pipeline = json.loads((ROOT / 'shared' / 'pipeline_state.json').read_text())
print('SITUATION BRIEF:')
print(situation[:500])
print('...')
print('\nPROJECT INTELLIGENCE:')
print(intelligence[:500])
print('...')
print('\nFOUNDER INSTRUCTIONS:')
print(instructions[:500])
print('...')
print('\nPIPELINE STATE:')
print(json.dumps(pipeline, indent=2))
print('\nACTIVE DECISIONS:')
for line in decisions.split('\n'):
    if 'PENDING' in line or 'APPROVED' in line:
        print(f'  {line}')
"
	@echo ""
	@echo "$(YELLOW)Acknowledge boundaries: READ-ONLY, no implementation without approval$(RESET)"
	@read -p "Type 'ACKNOWLEDGED' to confirm: " ack; \
	if [ "$$ack" = "ACKNOWLEDGED" ]; then \
		echo "$(GREEN)✓ Clock-in confirmed$(RESET)"; \
		echo "$(shell date -u +%Y-%m-%dT%H:%M:%SZ) CLOCK_IN" >> shared/shift_log.md; \
	else \
		echo "$(RED)✗ Clock-in aborted$(RESET)"; exit 1; \
	fi

session-end:
	@echo "$(CYAN)$(BOLD)╔═══════════════════════════════════════════╗$(RESET)"
	@echo "$(CYAN)$(BOLD)║  SHIFT CLOCK-OUT                          ║$(RESET)"
	@echo "$(CYAN)$(BOLD)╚═══════════════════════════════════════════╝$(RESET)"
	@echo ""
	@echo "$(BOLD)Final Shift Report:$(RESET)"
	@read -p "Work completed (files modified): " work_done
	@read -p "Tests run (exact results): " test_results
	@read -p "Failures/unresolved: " failures
	@read -p "Decisions made (with sources): " decisions
	@read -p "AI observations (separate from Founder): " ai_obs
	@read -p "Pending work/blockers: " pending
	@read -p "Next shift needs to know: " handoff
	@$(PYTHON) -c "
import datetime, json
from pathlib import Path
ROOT = Path('.')
report = f'''# SHIFT REPORT - $$(date -u +%Y-%m-%dT%H:%M:%SZ)
MISSION: AIZQUAD-FLOWSTATION-PREBUILD-LB-001
SHIFT: $$(date -u +%Y%m%d-%H%M)
DURATION: $$(date -u +%H:%M) - $$(cat shared/shift_start.txt 2>/dev/null || echo 'unknown')

## WORK COMPLETED
{work_done}

## TESTS RUN
{test_results}

## FAILURES & UNRESOLVED
{failures}

## DECISIONS MADE
{decisions}

## AI OBSERVATIONS (SEPARATE FROM FOUNDER)
{ai_obs}

## PENDING WORK & BLOCKERS
{pending}

## NEXT SHIFT HANDOFF
{handoff}
'''
Path('SHIFT_REPORT_AIZQUAD-FLOWSTATION-PREBUILD-LB-001_$$(date -u +%Y%m%d-%H%M).md').write_text(report)
"
	@echo "$(GREEN)✓ Shift report saved$(RESET)"
	@echo ""
	@echo "$(YELLOW)Clearing session-only data...$(RESET)"
	@rm -rf .lab/ai-room/drafts/* .lab/ai-room/suggestions/* .lab/ai-room/temp/* .lab/ai-room/scratch/* .lab/ai-room/hypotheses/*
	@echo "$(GREEN)✓ Session data cleared$(RESET)"
	@echo "$(shell date -u +%Y-%m-%dT%H:%M:%SZ) CLOCK_OUT" >> shared/shift_log.md
	@echo "$(CYAN)Shift complete. Next AI: run 'make session-start'$(RESET)"
```

---

## 7. SHIFT LOG (`shared/shift_log.md`)

```markdown
# Shift Log — AIZQUAD-FLOWSTATION-PREBUILD-LB-001

2026-12-13T14:30:00Z CLOCK_IN
2026-12-13T16:45:00Z CLOCK_OUT
2026-12-14T09:00:00Z CLOCK_IN
...
```

---

## 8. PERSISTENCE GUARANTEES

| Data | Survives Clock Out | Survives Reboot | Survives Git Reset |
|------|-------------------|-----------------|-------------------|
| Founder decisions | ✅ | ✅ | ✅ |
| Audit log | ✅ | ✅ | ✅ |
| Pipeline state | ✅ | ✅ | ✅ |
| Decisions log | ✅ | ✅ | ✅ |
| Chat log | ✅ | ✅ | ✅ |
| Approved work | ✅ | ✅ | ✅ |
| Rejected proposals | ✅ | ✅ | ✅ |
| AI observations | ✅ | ✅ | ✅ |
| Human notes | ✅ | ✅ | ✅ |
| Chat log | ✅ | ✅ | ✅ |
| AI drafts | ❌ | ❌ | ❌ |
| AI suggestions | ❌ | ❌ | ❌ |
| Temp files | ❌ | ❌ | ❌ |
| Scratch data | ❌ | ❌ | ❌ |

---

## 8. SHIFT DESK UI SPECIFICATION (Future)

### 8.1 Room 1 — Command Post (Shift Desk View)
```
┌─────────────────────────────────────────────┐
│  SHIFT DESK — AIZQUAD LAB                   │
├─────────────────────────────────────────────┤
│  CLOCK: 2026-12-13 14:30:00 UTC             │
│  SHIFT: 3 of 7                              │
│  STATUS: CLOCKED IN                         │
├─────────────────────────────────────────────┤
│  SITUATION BRIEF                            │
│  ┌─────────────────────────────────────┐   │
│  │ Project: PREBUILD-LB-001            │   │
│  │ Phase: Architecture Recovery        │   │
│  │ Status: 5 CRITICAL decisions pending│   │
│  └─────────────────────────────────────┘   │
├─────────────────────────────────────────────┤
│  PIPELINE STATE                             │
│  Phase 1 (Lock):  🔒 room-0, room-2       │
│  Phase 2 (Split):  ⏳ Ready                │
│  Phase 3 (Sort):   ⏳ Ready                │
│  Phase 4 (Integrate): ⏳ Awaiting decisions│
├─────────────────────────────────────────────┤
│  ACTIVE DECISIONS (5 CRITICAL)              │
│  ☐ DEC-001: FCFlowCore fate                │
│  ☐ DEC-002: ERM scoring authority          │
│  ☐ DEC-003: Python Judge → Secretary      │
│  ☐ DEC-004: FCFlowCore authority          │
│  ☐ DEC-005: FLEX separation               │
├─────────────────────────────────────────────┤
│  ACTIONS                                    │
│  [ CLOCK IN ]  [ CLOCK OUT ]  [ REPORT ]   │
└─────────────────────────────────────────────┘
```

---

## 9. SHIFT DESK DATA PERSISTENCE

### 9.1 File Locations
```
shared/
├── situation_brief.md          # Current state
├── project_intelligence.md     # Architecture, decisions, risks
├── founder_instructions.md     # Active directives
├── decisions.md                # Decision register (summary)
├── decisions_log.md            # Decision details
├── pipeline_state.json         # Phase, locks, engine
├── audit.log                   # Append-only JSON lines
├── chat_log.md                 # Full history
├── decisions_log.md            # Detailed decisions
├── situation_brief.md          # Current state
├── project_intelligence.md     # Architecture, decisions
├── founder_instructions.md     # Active directives
├── shift_log.md                # Clock in/out timestamps
├── .session                    # Session token (0600)
├── .pin                        # PBKDF2 hash (0600)
├── ai_access.json              # AI permissions (0600)
└── audit.log                   # Audit trail
```

### 9.2 Session Data (Cleared on Clock Out)
```
.lab/ai-room/
├── drafts/              # → CLEARED
├── suggestions/         # → CLEARED
├── temp/                # → CLEARED
├── scratch/             # → CLEARED
├── hypotheses/          # → CLEARED
└── notes.md             # → PRESERVED (AI observations)
```

---

## 10. COMPLIANCE CHECKLIST

### 10.1 Clock-In Requirements
- [ ] Load situation brief, project intelligence, founder instructions
- [ ] Load pipeline state, approved decisions
- [ ] Read previous shift report
- [ ] Acknowledge boundaries (READ-ONLY)
- [ ] Confirm active assignment
- [ ] Log clock-in timestamp

### 10.2 Clock-Out Requirements
- [ ] Save completed work (files, tests, exact results)
- [ ] Document failures, unresolved issues
- [ ] Record decisions with sources
- [ ] Separate AI observations from Founder instructions
- [ ] Document pending work, blockers
- [ ] Prepare next shift handoff
- [ ] Generate shift report
- [ ] Clear session-only data
- [ ] Log clock-out timestamp

### 10.3 Shift Report Required Fields
- Mission, shift, duration
- Work completed (files modified)
- Tests run (exact results)
- Failures & unresolved issues
- Decisions made (with sources)
- AI observations (separated)
- Pending work & blockers
- Next shift handoff

---

**Specification Complete.**

**Document Generated:** 2026-12-13  
**Mission:** AIZQUAD-FLOWSTATION-PREBUILD-LB-001  
**Authority:** Founder — Sole Final Decision-Maker