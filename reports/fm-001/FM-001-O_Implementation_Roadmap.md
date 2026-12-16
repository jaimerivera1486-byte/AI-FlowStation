# FM-001-O: Implementation Roadmap

**Mission**: FM-DEMON-001 — FLOW-MISSION — Master Engineering Directive  
**Report**: FM-001-O — Implementation Roadmap  
**Classification**: FOUNDER-DIRECTED ENGINEERING MISSION — READ-ONLY RESEARCH  
**Date**: 2026-12-14  
**Authority**: Founder — Sole Final Decision-Maker  
**Execution Mode**: READ-ONLY — NO SOURCE MODIFICATIONS  

---

## 1. EXECUTIVE SUMMARY

This report presents the implementation roadmap for FLOW-MISSION across 8 phases over 8-12 weeks. Each phase has explicit entry/exit criteria, dependencies, and Founder authorization gates. **No implementation begins until the Founder approves each phase.**

---

## 2. IMPLEMENTATION PHASES

### Phase 0: Pre-Implementation (Read-Only)

| Attribute | Value |
|-----------|-------|
| Objective | Complete all investigation and architectural design |
| Deliverables | FM-001-A through FM-001-O (all 15 reports) |
| Duration | Complete (this report) |
| Dependencies | None |
| Founder Authorization | Required to proceed to Phase 1 |

**Exit Criteria:**
- All 15 FM-001 reports complete and verified
- Founder approval of Architecture A (Pure Termux Native)
- Founder approval of implementation roadmap

---

### Phase 1: Core Infrastructure

| Attribute | Value |
|-----------|-------|
| Objective | Install dependencies, create project structure, implement build system |
| Deliverables | CMakeLists.txt, directory structure, build scripts, basic daemon skeleton |
| Duration | 1-2 weeks |
| Dependencies | Phase 0 complete, Founder approval |
| Founder Authorization | Required |

**Tasks:**
1. Install apt packages (neovim, libncurses-dev, libsqlite3-dev, etc.)
2. Create project directory structure
3. Create CMakeLists.txt for FLOW-MISSION
4. Implement basic daemon skeleton (main loop, signal handling)
5. Implement configuration file parser
6. Implement logging system

**Exit Criteria:**
- Project builds successfully
- Daemon starts and runs without errors
- Configuration file is readable
- Logging works

---

### Phase 2: Terminal UI Foundation

| Attribute | Value |
|-----------|-------|
| Objective | Implement tmux session, ncurses file tree, neovim integration |
| Deliverables | tmux session layout, ncurses file tree, neovim configuration |
| Duration | 1-2 weeks |
| Dependencies | Phase 1 complete |
| Founder Authorization | Required |

**Tasks:**
1. Configure tmux with 4-pane layout
2. Implement ncurses file tree
3. Configure neovim with syntax highlighting
4. Implement file preview pane
5. Implement keyboard shortcuts
6. Implement floating control popup

**Exit Criteria:**
- tmux session launches with 4 panes
- File tree displays directory structure
- neovim opens and edits files
- Floating controls open and close
- Keyboard shortcuts work

---

### Phase 3: Performance Monitoring

| Attribute | Value |
|-----------|-------|
| Objective | Implement performance notes engine with SQLite storage |
| Deliverables | SQLite schema, monitoring daemon, C++ metrics collector |
| Duration | 1-2 weeks |
| Dependencies | Phase 2 complete |
| Founder Authorization | Required |

**Tasks:**
1. Design SQLite schema (sessions, snapshots, benchmarks, commands, cache_stats, regressions)
2. Implement metrics collector (CPU, memory, disk, temperature)
3. Implement benchmark harness
4. Implement regression detector
5. Implement JSON/CSV export
6. Implement CLI interface (fm-perf status, bench, report)

**Exit Criteria:**
- Monitoring daemon collects CPU, memory, I/O
- SQLite database stores metrics
- Benchmark suite runs and produces results
- Regression detection works
- Export to JSON/CSV works

---

### Phase 4: AI Integration

| Attribute | Value |
|-----------|-------|
| Objective | Implement AI integration with OpenCode API, context manager, authority gate |
| Deliverables | OpenCode API client, context manager, authority gate, provenance tracker |
| Duration | 1-2 weeks |
| Dependencies | Phase 3 complete |
| Founder Authorization | Required |

**Tasks:**
1. Implement OpenCode API client
2. Implement context manager (repository-aware context assembly)
3. Implement model router (task-based model selection)
4. Implement cache store (SQLite + provenance)
5. Implement provenance tracker
6. Implement authority gate (fail-closed enforcement)
7. Implement retrieval engine (ripgrep-based search)

**Exit Criteria:**
- AI suggestions are generated
- Authority gate blocks unauthorized suggestions
- Cache stores results with provenance
- Provenance is tracked for all suggestions
- Retrieval engine finds relevant code

---

### Phase 5: Sovereign Authority Integration

| Attribute | Value |
|-----------|-------|
| Objective | Integrate with Sovereign PEU authority (LawGic, ERM, Buzzkill, UnixRelay) |
| Deliverables | Authority gate integration, nonce handling, audit integrity, recovery state machine |
| Duration | 1-2 weeks |
| Dependencies | Phase 4 complete |
| Founder Authorization | Required |

**Tasks:**
1. Integrate with LawGic (warrant/GL issuance)
2. Integrate with ERM (warrant/GL store, replay cache)
3. Integrate with Buzzkill (enforcement execution)
4. Integrate with UnixRelay (HMAC-authenticated IPC)
5. Implement nonce handling and replay protection
6. Implement audit integrity (HMAC-SHA256 signing, hash chain)
7. Implement recovery state machine (NORMAL → WAR → RECOVERED)

**Exit Criteria:**
- AI suggestions pass authority gate
- Nonce validation prevents replay attacks
- Audit integrity verified (HMAC-SHA256)
- Recovery state machine transitions correctly
- Fail-closed behavior verified

---

### Phase 6: Code-File System

| Attribute | Value |
|-----------|-------|
| Objective | Implement file indexing, Git integration, search capabilities |
| Deliverables | SQLite file index, Git integration, ripgrep search, persistent state |
| Duration | 1 week |
| Dependencies | Phase 5 complete |
| Founder Authorization | Required |

**Tasks:**
1. Implement SQLite file index
2. Implement Git integration (status, diff, log)
3. Implement ripgrep-based search
4. Implement persistent state (open files, cursor positions)
5. Implement file creation/deletion/rename

**Exit Criteria:**
- File indexing works
- Git status indicators display correctly
- Search finds files and content
- Persistent state saves and restores

---

### Phase 6.5: Integration Testing

| Attribute | Value |
|-----------|-------|
| Objective | Integrate all components, run full test suite |
| Deliverables | Integrated FLOW-MISSION, test results, performance baseline |
| Duration | 1 week |
| Dependencies | Phases 1-6 complete |
| Founder Authorization | Required |

**Tasks:**
1. Integrate all components into single build
2. Run FM-001-M benchmark suite
3. Record baseline performance metrics
4. Fix integration bugs
5. Verify fail-closed behavior
6. Verify authority boundaries

**Exit Criteria:**
- All components build and link
- All benchmarks produce results
- Authority gate blocks unauthorized actions
- Fail-closed behavior verified
- Performance baseline established

---

### Phase 7: Polish and Documentation

| Attribute | Value |
|-----------|-------|
| Objective | Polish UI, document usage, create installation packages |
| Deliverables | Installation script, user documentation, troubleshooting guide |
| Duration | 1 week |
| Dependencies | Phase 6.5 complete |
| Founder Authorization | Required |

**Tasks:**
1. Create installation script
2. Create user documentation
3. Create troubleshooting guide
4. Polish UI (key bindings, color scheme, responsiveness)
5. Test on target device (Motorola Moto G Stylus 5G)
6. Verify memory budget (<500MB)

**Exit Criteria:**
- Installation script works
- Documentation is complete
- Troubleshooting guide covers common issues
- Memory budget met (<500MB)
- Device testing successful

---

### Phase 8: Founder Review and Approval

| Attribute | Value |
|-----------|-------|
| Objective | Present complete FLOW-MISSION to Founder for approval |
| Deliverables | Complete FLOW-MISSION, all reports, demonstration |
| Duration | 1 week |
| Dependencies | Phase 7 complete |
| Founder Authorization | Required (final approval) |

**Tasks:**
1. Demonstrate FLOW-MISSION to Founder
2. Walk through all 15 FM-001 reports
3. Demonstrate authority boundaries and fail-closed behavior
4. Demonstrate performance monitoring
5. Obtain Founder approval for deployment

**Exit Criteria:**
- Founder approves FLOW-MISSION
- All deliverables accepted
- Deployment authorized

---

## 3. DEPENDENCY MATRIX

| Phase | Depends On | Blocks |
|-------|------------|--------|
| Phase 0 | None | Phase 1 |
| Phase 1 | Phase 0 | Phase 2 |
| Phase 2 | Phase 1 | Phase 3 |
| Phase 3 | Phase 2 | Phase 4 |
| Phase 4 | Phase 3 | Phase 5 |
| Phase 5 | Phase 4 | Phase 6 |
| Phase 6 | Phase 5 | Phase 6.5 |
| Phase 6.5 | Phase 6 | Phase 7 |
| Phase 7 | Phase 6.5 | Phase 8 |
| Phase 8 | Phase 7 | Deployment |

---

## 4. RISK REGISTER

| Risk | Severity | Likelihood | Mitigation |
|------|----------|------------|------------|
| tmux popup rendering issues on Android | MEDIUM | MEDIUM | Test early; fall back to split-pane |
| neovim LSP slow on ARM64 | LOW | MEDIUM | Use lightweight LSP or disable |
| SQLite corruption on power loss | LOW | LOW | WAL mode + regular backups |
| test_stress_bench pre-existing failure | LOW | HIGH | Document as pre-existing, don't count against FLOW-MISSION |
| Android OOM kill | HIGH | LOW | Keep under 500MB RSS, monitor |
| Cross-repository search slow | MEDIUM | MEDIUM | Limit search scope, use ripgrep |
| Authority gate blocks legitimate actions | MEDIUM | LOW | Careful authority boundary definition |
| Build failures on ARM64 | LOW | LOW | Test on target device early |

---

## 5. ESTIMATED TIMELINE

| Phase | Duration | Cumulative |
|-------|----------|------------|
| Phase 0 (Complete) | — | 0 weeks |
| Phase 1 | 1-2 weeks | 1-2 weeks |
| Phase 2 | 1-2 weeks | 2-4 weeks |
| Phase 3 | 1-2 weeks | 3-6 weeks |
| Phase 4 | 1-2 weeks | 4-8 weeks |
| Phase 5 | 1-2 weeks | 5-10 weeks |
| Phase 6 | 1 week | 6-11 weeks |
| Phase 6.5 | 1 week | 7-12 weeks |
| Phase 7 | 1 week | 8-13 weeks |
| Phase 8 | 1 week | 9-14 weeks |

**Total Estimated Duration: 9-14 weeks**

---

## 6. SOURCE EVIDENCE INDEX

| Ref | File | Repository | Commit |
|-----|------|------------|--------|
| R-01 | `FM-001-A_Hardware_Inventory.md` | AI-FlowStation reports/fm-001 | Current |
| R-02 | `FM-001-B_Technology_Comparison_Matrix.md` | AI-FlowStation reports/fm-001 | Current |
| R-03 | `FM-001-C_Three_Architectures.md` | AI-FlowStation reports/fm-001 | Current |
| R-04 | `FM-001-D_Selected_Architecture.md` | AI-FlowStation reports/fm-001 | Current |
| R-05 | `FM-001-E_8GB_Memory_Budget.md` | AI-FlowStation reports/fm-001 | Current |
| R-06 | `FM-001-F_Interface_Specification.md` | AI-FlowStation reports/fm-001 | Current |
| R-07 | `FM-001-G_Floating_Control_Architecture.md` | AI-FlowStation reports/fm-001 | Current |
| R-08 | `FM-001-H_Code_File_System.md` | AI-FlowStation reports/fm-001 | Current |
| R-09 | `FM-001-I_Multiplexer_Architecture.md` | AI-FlowStation reports/fm-001 | Current |
| R-10 | `FM-001-J_Performance_Notes_Specification.md` | AI-FlowStation reports/fm-001 | Current |
| R-11 | `FM-001-K_AI_Integration_Architecture.md` | AI-FlowStation reports/fm-001 | Current |
| R-12 | `FM-001-L_Sovereign_Authority_Integration.md` | AI-FlowStation reports/fm-001 | Current |
| R-13 | `FM-001-M_Benchmark_Suite.md` | AI-FlowStation reports/fm-001 | Current |
| R-14 | `FM-001-N_Installation_Recovery.md` | AI-FlowStation reports/fm-001 | Current |

---

**End of Report FM-001-O — Implementation Roadmap**

**Roadmap: 9-14 weeks, 9 phases, Architecture A (Pure Termux Native), ~250-400MB RAM target, Founder approval required at each phase.**

**FM-001 Mission Complete: All 15 reports (A-O) produced. Read-only investigation complete. No source code modified. No commits or pushes. Ready for Founder approval to proceed to implementation.**