# FAILURE_ANALYSIS.md

## Failure Analysis — Crash, Recovery, Replay, Disconnect

**Mission**: AF-INTEL-HUB-001  
**Repository**: AI-FlowStation  
**Branch**: rebuild/peu-evidence-baseline (e660777)  
**Date**: 2026-12-08  

---

## Failure Mode Taxonomy

| Category | Failure Mode | Detection | Recovery | Status |
|----------|--------------|-----------|----------|--------|
| **Process Crash** | PEU daemon terminates | Watchdog/heartbeat | Manual restart | ⚠️ PARTIAL |
| **Bridge Crash** | FlowStation bridge terminates | Requests fail | Manual restart | ⚠️ PARTIAL |
| **Network Partition** | PEU-FlowStation link down | Heartbeat timeout | Independent ops | ⚠️ PARTIAL |
| **Partial Write** | PEU reads mid-write | None | None | ❌ MISSING |
| **Replay Attack** | Replayed request accepted | None | None | ❌ MISSING |
| **Symlink Attack** | Path traversal via symlink | None | None | ❌ MISSING |
| **Audit Tampering** | Audit log modified | None | None | ❌ MISSING |
| **Session Expiry** | Stale session accepted | Cache expiry check | Force refresh | ⚠️ PARTIAL |
| **Bridge Compromise** | FlowStation bridge hijacked | None | PEU validates | ⚠️ PARTIAL |
| **Resource Exhaustion** | Request flood / large payloads | None | None | ❌ MISSING |

---

## Failure Mode Analysis

### 1. PEU Process Crash

| Aspect | Details |
|--------|---------|
| **Trigger** | SIGSEGV, OOM, SIGKILL, panic |
| **Detection** | Heartbeat timeout (5s), missing `.session` updates |
| **Current Recovery** | Manual restart required |
| **State Recovery** | `recover_from_crash()` stub returns `true` |
| **Evidence Continuity** | HMAC chain verification stub returns `true` |
| **Gap** | No actual crash recovery, no state reconciliation |

**Evidence**: `src/peu/src/w4_w3/evidence_continuity.cpp:384` — `recover_from_crash()` returns `true` without actual recovery logic.

---

### 2. Bridge Process Crash

| Aspect | Details |
|--------|---------|
| **Trigger** | SIGSEGV, OOM, SIGKILL |
| **Detection** | Requests fail, no responses |
| **Current Recovery** | Manual restart |
| **State Recovery** | None — in-memory state lost |
| **Request Reconciliation** | None — `*_req_*.json` files may be orphaned |
| **Gap** | No automatic bridge restart, no request reconciliation |

---

### 3. Network Partition / PEU-FlowStation Disconnect

| Aspect | Details |
|--------|---------|
| **Trigger** | Network failure, firewall, process isolation |
| **Detection** | Heartbeat timeout (5s), `.session` not updated |
| **Bridge Behavior** | Returns `OFFLINE` / `NOT_CONFIGURED` |
| **PEU Behavior** | Continues operating independently |
| **FlowStation Behavior** | Requests fail, queues locally? |
| **Reconnect** | Bridge detects `.pin`/`.session`, resumes |
| **Gap** | 2-second cache window allows stale `ACTIVE` status |

---

### 4. Partial Write / Torn Write

| Aspect | Details |
|--------|---------|
| **Trigger** | PEU reads request file mid-write |
| **Root Cause** | Direct `ofstream` write, no atomic pattern |
| **Current Behavior** | PEU reads partial JSON, parse fails or corrupts |
| **Expected** | Atomic write (temp file + rename) |
| **Gap** | **No atomic writes** — P0 finding C-005 |

**Attack Scenario**:
```
Bridge writes: {"type":"verification","component":"room2"}
                ▲
                │ PEU reads here → partial JSON → parse error or corruption
                ▼
             {"type":"verification","component":"room2","level":"L4"}
```

---

### 5. Replay Attack

| Aspect | Details |
|--------|---------|
| **Trigger** | Attacker captures `*_req_*.json` and replays |
| **Root Cause** | Timestamp-only filenames, no request IDs |
| **Current Behavior** | PEU processes replayed request as new |
| **Expected** | Request IDs + PEU-side deduplication |
| **Gap** | **No replay protection** — P0 finding C-003 |

**Attack Scenario**:
```bash
# Attacker captures request
cp shared/verification_req_1234567890.json /tmp/replay.json

# Later, replays it
cp /tmp/replay.json shared/verification_req_9876543210.json

# PEU processes as new request
```

---

### 6. Symlink / Path Traversal Attack

| Aspect | Details |
|--------|---------|
| **Trigger** | Attacker creates symlink in `shared/` |
| **Root Cause** | No path validation, no `canonical()` check |
| **Current Behavior** | Bridge follows symlink, writes outside `shared/` |
| **Expected** | Path validation, `canonical()` check, prefix check |
| **Gap** | **No symlink/path protection** — P0 finding C-007 |

**Attack Scenario**:
```bash
# Attacker creates symlink
ln -s /etc/passwd /shared/verification_req_attack.json

# Bridge writes request (follows symlink)
# PEU reads /etc/passwd as request data
```

---

### 7. Audit Log Tampering

| Aspect | Details |
|--------|---------|
| **Trigger** | Attacker modifies `audit.log` |
| **Root Cause** | No integrity verification (no HMAC) |
| **Current Behavior** | Tampering undetected |
| **Expected** | HMAC-SHA256 chain on audit entries |
| **Gap** | **No audit integrity** — P0 finding C-002 (audit) |

---

### 8. Session Expiry / Stale Cache

| Aspect | Details |
|--------|---------|
| **Trigger** | PEU session expires, bridge cache stale |
| **Root Cause** | 2-second cache TTL, no force-refresh on critical ops |
| **Current Behavior** | Returns stale `ACTIVE` for up to 2 seconds |
| **Expected** | Force refresh on critical operations |
| **Gap** | **2-second stale window** — P1 finding C-011 |

---

### 9. Bridge Process Compromise

| Aspect | Details |
|--------|---------|
| **Trigger** | Attacker gains control of bridge process |
| **Capabilities** | Forge requests, modify audit.log, inject requests |
| **Current Protection** | PEU validates all requests (3FA, warrants) |
| **Gap** | No request authentication, no audit integrity, no replay protection |

---

### 9. Resource Exhaustion (DoS)

| Aspect | Details |
|--------|---------|
| **Trigger** | Flood requests, oversized payloads |
| **Root Cause** | No rate limiting, no payload size limits |
| **Current Behavior** | Unbounded memory/disk consumption |
| **Expected** | Rate limiting, payload limits, timeouts |
| **Gap** | **No DoS protection** — P1 finding C-009 |

---

## Recovery Procedures (Current)

### PEU Crash Recovery
```bash
# Current: Manual restart
systemctl restart sovereign_daemon

# Expected: Automatic with state reconciliation
# 1. Detect crash (heartbeat)
# 2. Restart daemon
# 2. reconcile_evidence() - verify HMAC chains
# 4. reconcile_recovery() - check recovery states
# 5. reconcile_audit() - verify audit HMAC chain
```

### Bridge Crash Recovery
```bash
# Current: Manual restart
systemctl restart flowstation_bridge

# Expected:
# 1. Detect crash (heartbeat)
# 2. Restart bridge
# 3. Reconcile pending requests (*_req_*.json)
# 4. Deduplicate against PEU processed set
# 5. Clean orphaned request files
```

### Network Partition Recovery
```bash
# Current: Automatic on reconnect
# 1. Detect connectivity
# 2. Bridge reconnects to PEU
# 3. Sync pending requests
# 4. Verify audit continuity

# Gap: 2-second stale cache window
```

---

## Failure Evidence from Testing

### Stress Bench Evidence
```
Bench 2 (Verify Throughput): 100% crypto failures
  Root cause: Test design defect — timestamp mismatch

Bench 3 (Concurrent): 100% crypto failures  
  Root cause: verify_flex() fails despite valid mint

Bench 6 (Full Pipeline Reject): 100% crypto failures
  Root cause: Same as Bench 3

Bench 7 (Endurance): 100% crypto failures
  Root cause: Same as Bench 3
```

**Conclusion**: Benchmarks 2,3,6,7 failures are **test/implementation defects in verification**, not cryptographic failures.

---

## Recovery Evidence Gaps

| Gap | Description | Impact |
|-----|-------------|--------|
| No crash recovery testing | `recover_from_crash()` untested | HIGH |
| No disconnect/reconnect testing | Tecuani local ops untested | HIGH |
| No replay attack testing | No replay protection | HIGH |
| No partial write testing | No atomic write verification | HIGH |
| No audit HMAC verification | Audit log has no integrity check | HIGH |
| No crash recovery testing | `recover_from_crash()` untested | HIGH |

---

## Recovery Procedure Documentation (Needed)

### PEU Crash Recovery (Required)
1. Detect crash via heartbeat
2. Restart `sovereign_daemon`
3. Call `evidence_engine.recover_from_crash()`
4. Verify HMAC chain integrity
5. Verify hash chain continuity
6. Reconcile recovery states
7. Verify audit HMAC chain

### Bridge Crash Recovery (Required)
1. Detect bridge crash
2. Restart bridge process
3. Scan `shared/*_req_*.json` for orphaned requests
4. Deduplicate against PEU processed requests
5. Clean orphaned request files

### Network Partition Recovery (Required)
1. Detect connectivity restoration
2. Bridge reconnects to PEU sockets
3. Sync pending requests
4. Verify audit continuity
5. Force cache refresh (`force_refresh=true`)

---

**Last Updated**: 2026-12-08  
**HEAD**: e660777  
**Branch**: rebuild/peu-evidence-baseline