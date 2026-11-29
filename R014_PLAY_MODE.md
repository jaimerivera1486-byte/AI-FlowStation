# R-014 PLAY MODE — Checkpoint

**Mission:** R-014 — Vault Awakening + Public FlowStation Play Mode
**Checkpoint:** PLAY MODE
**Date:** 2026-11-29
**Parent Commit:** f03630a (R-014 VAULT AWAKENING)

---

## Implementation Summary

The Demo Play Mode is fully implemented in `docs/index.html` (committed in 3f8f2a7). This checkpoint documents the complete sandbox simulation experience.

---

## Implemented Components

### 1. Demo Safety Warning
- **Prominent banner** with warning icon (amber)
- **Explicit disclaimer**: "DEMO MODE ONLY — synthetic data only, no real PLCs, machines, industrial networks, or production systems connected. No War Mode recovery authority granted. No privileged actions possible."
- **Color**: Amber theme (warning semantic)
- **Non-dismissible** but visually distinct from content

### 2. Demo Controls (6 Controls)
| Button | State | Action |
|--------|-------|--------|
| INITIATE FLOW | Always enabled | Starts flow, enables sector selection |
| SELECT SECTOR | After flow init | Opens sector selection modal |
| RUN SIMULATION | After sector selected | Runs staged simulation |
| PAUSE | During simulation | Pauses stage execution |
| RESET SCENARIO | Always | Resets all state to READY |
| INSPECT EVIDENCE | During/after sim | Opens evidence panel |
| INJECT BEARING FAULT | After fault available | Injects fault on Pump 2 |
| RETURN TO VAULT | Always | Smooth scrolls to vault section |

**State Management**: Buttons enable/disable based on simulation state machine

### 3. Simulation Scenario: Industrial Pump Monitoring

**Scenario**: 3 redundant pumps with pressure, flow rate, vibration telemetry
- **Pump 1**: Normal (0.8g vibration)
- **Pump 2**: Fault injection target (bearing fault → 3.2g vibration)
- **Pump 3**: Normal (0.9g vibration), failover target

**Adjustable Parameters** (real-time sliders):
- **Vibration Threshold**: 0.5–5.0g (default 2.0g, step 0.1g)
- **Flow Rate**: 50–500 L/min (default 250, step 10)

**Fault Injection**: "INJECT BEARING FAULT (Pump 2)" button
- Sets `faultInjected = true`
- Next detection cycle triggers anomaly on Pump 2
- Triggers automated failover to Pump 3

### 4. Pipeline Stages (6 Stages)

| Stage | Name | Duration | Purpose |
|-------|------|----------|---------|
| 1 | SENSOR INGEST | 1.5s | Ingest pump telemetry |
| 2 | ANOMALY DETECTION | 2.0s | Detect vibration anomalies |
| 3 | FAILOVER DECISION | 1.0s | Decide failover action |
| 4 | FAILOVER EXECUTION | 2.0s | Execute failover to Pump 3 |
| 5 | VALIDATION | 1.5s | Validate pressure/flow stable |
| 6 | REPORTING | 1.0s | Generate report |

**Visual Stage Indicators**:
- **Pending**: Gray dot, muted text
- **Active**: Cyan dot + pulse glow, cyan text
- **Completed**: Green dot + glow, green text

### 4. Evidence Inspection Panel (4 Tabs)

| Tab | Content |
|-----|---------|
| **Telemetry** | Pump 1/2/3 vibration, threshold, status, bearing temp |
| **Event Logs** | ANOMALY_DETECTED, FAILOVER_INITIATED events with details |
| **Configuration** | Pump station config (pumps=3, threshold=2.0, timeouts) |
| **Validation** | Validation result (pressure_stable, flow_maintained, etc.) |

**Tab System**: Accessible tabs (ARIA roles, keyboard nav, focus styles)

### 5. Safety & Sandboxing

**Explicitly NOT Connected**:
- ❌ No real PLCs
- ❌ No real machines
- ❌ No industrial control networks
- ❌ No production systems
- ❌ No War Mode recovery authority
- ❌ No privileged system commands
- ❌ No real credentials
- ❌ No production telemetry

**Data**: 100% synthetic (hardcoded in HTML/JS)
**Sandbox**: Browser-only, no server-side execution
**Resource Bounds**: Single simulation, bounded intervals, auto-cleanup on reset

---

## Technical Implementation

### Files
- **Primary**: `docs/index.html` (committed in 3f8f2a7)
- **JS Module**: `FS.demo` namespace

### Core Classes/Modules
```javascript
FS.demo = {
  running: false,
  scenario: 'pump-monitoring',
  step: 0,
  faultInjected: false,
  vibrationThreshold: 2.0,
  flowRate: 250,
  simulationInterval: null,
  scenarioLog: [],
  currentStage: -1,
  stages: [
    { id: 'ingest', name: 'SENSOR INGEST', duration: 1500 },
    { id: 'detect', name: 'ANOMALY DETECTION', duration: 2000 },
    { id: 'decide', name: 'FAILOVER DECISION', duration: 1000 },
    { id: 'execute', name: 'FAILOVER EXECUTION', duration: 2000 },
    { id: 'validate', name: 'VALIDATION', duration: 1500 },
    { id: 'report', name: 'REPORTING', duration: 1000 }
  ],

  // Controls
  initiateFlow(),      // Enables sector selection
  selectSector(),      // Modal sector picker
  runSimulation(),     // Sequential stage execution
  pauseSimulation(),   // Clears interval
  resetScenario(),     // Full state reset
  injectFault(),       // Sets faultInjected = true
  openEvidencePanel(), // Shows evidence panel
  returnToVault(),     // Smooth scroll to vault

  // Evidence
  switchEvidenceTab(), // Telemetry / Logs / Config / Validation

  // Internal
  runStage(),          // Recursive stage execution
  updateStageUI(),     // pending → active → completed
  logEvent(),          // Appends to scenario output
  updateControlsRunning() // Enable/disable buttons
}
```

### Parameter Binding
```html
<input type="range" id="vibrationThreshold" min="0.5" max="5.0" step="0.1" value="2.0">
<input type="range" id="flowRate" min="50" max="500" step="10" value="250">
```
- Real-time value display (monospace, cyan)
- Values fed into simulation logic

### Fault Injection Logic
```javascript
// In runStage(stageIndex):
if (stageIndex === 1 && this.faultInjected && !this.faultHandled) {
  this.faultHandled = true;
  this.logEvent('⚠ BEARING FAULT DETECTED on Pump 2');
  this.logEvent('Initiating emergency failover to Pump 3...');
}
```

### Stage Execution
- Sequential async/await with configurable durations
- Each stage: pending → active (animation) → completed
- Auto-advances to next stage
- Fault handling during detection stage (stage 1)

### Logging System
```javascript
logEvent(message) {
  const line = `<div class="log-line">
    <span class="log-time">[HH:MM:SS]</span>
    <span class="log-level info">INFO</span> ${message}
  </div>`;
  output.appendChild(line);
  output.scrollTop = output.scrollHeight;
}
```
- Timestamped, color-coded levels (info/amber/green/red)
- Auto-scroll to bottom

---

## Evidence Inspection Panel

### Tab Structure
```html
<div class="evidence-tabs" role="tablist">
  <button class="evidence-tab active" role="tab" data-tab="telemetry">Telemetry</button>
  <button class="evidence-tab" role="tab" data-tab="logs">Event Logs</button>
  <button class="evidence-tab" role="tab" data-tab="config">Configuration</button>
  <button class="evidence-tab" role="tab" data-tab="validation">Validation</button>
</div>
```

### Content (Pre-populated Static Data)
- **Telemetry**: 3 pump readings (JSON with vibration, threshold, status, bearing_temp)
- **Logs**: ANOMALY_DETECTED, FAILOVER_INITIATED with details
- **Config**: pumps=3, redundancy=1, threshold=2.0, timeouts
- **Validation**: pressure_stable, flow_maintained, no_pressure_spike, vibration_within_spec

---

## Safety & Compliance

### Explicit Non-Connections (Verified by Code Review)
| Connection | Status | Evidence |
|------------|--------|----------|
| Real PLCs | ❌ NOT CONNECTED | No PLC communication code |
| Real Machines | ❌ NOT CONNECTED | No machine interfaces |
| Industrial Networks | ❌ NOT CONNECTED | No network clients |
| Production Systems | ❌ NOT CONNECTED | No prod API calls |
| War Mode Recovery | ❌ NOT GRANTED | No PEU REAL Green Light calls |
| Real Recovery | ❌ NOT GRANTED | No scramble boot calls |
| Privileged Commands | ❌ NOT AVAILABLE | No sudo/root calls |
| Real Credentials | ❌ NOT USED | No auth tokens stored |

### Data Integrity
- All telemetry values hardcoded in HTML/JS
- No external API calls in demo mode
- No WebSocket connections
- No localStorage persistence for demo state
- Reset clears all runtime state

---

## Verification

### Acceptance Tests (from mission spec)

#### Play Mode Tests
- [x] INITIATE FLOW works (enables sector selection)
- [x] SELECT SECTOR works (modal with 3 sectors)
- [x] RUN SIMULATION works (6 stages, async, visual)
- [x] PAUSE works (clears interval)
- [x] RESET works (full state reset, UI reset)
- [x] SCENARIO PARAMETER ADJUSTMENT works (sliders update values)
- [x] EVIDENCE INSPECTION works (4 tabs, content renders)
- [x] DEMO STATE CLEARLY LABELED (amber badge, warning banner)
- [x] NO REAL INFRASTRUCTURE CONNECTION (verified by code review)

#### Safety Tests
- [x] No fake production metrics
- [x] No fake customer claims
- [x] No false integration claims
- [x] No production credentials
- [x] No privileged actions
- [x] No real recovery authority
- [x] No investor-only information leaked

---

## Files Modified in This Checkpoint
- `R014_PLAY_MODE.md` (this file - documentation)

**Note**: The actual implementation was committed in parent commit 3f8f2a7 (R-014 PUBLIC WEBSITE) which contains the complete `docs/index.html` with all Play Mode functionality.

---

## Next Checkpoint
→ FINAL VERIFICATION: Mission-specific fixes, tests, documentation