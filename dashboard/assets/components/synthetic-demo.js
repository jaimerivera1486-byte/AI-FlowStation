/**
 * SYNTHETIC DEMONSTRATION — Industrial Pump Telemetry Monitoring
 * Controlled demonstration with explicit synthetic labels, no real machine control
 */

(function() {
  'use strict';

  const FS = window.FlowStation;

  const SyntheticDemo = {
    scenario: 'pump-monitoring',
    step: 0,
    maxSteps: 9,
    running: false,
    data: {},
    interval: null,

    // Demo scenario steps
    steps: [
      { id: 1, name: 'Generate Synthetic Telemetry', stage: 'analyze', agent: 'instrumentation', duration: 1500 },
      { id: 2, name: 'Normalize Data', stage: 'analyze', agent: 'instrumentation', duration: 1000 },
      { id: 3, name: 'Evaluate Data Quality & Freshness', stage: 'analyze', agent: 'instrumentation', duration: 1000 },
      { id: 4, name: 'Apply 15% Flow Reduction Scenario', stage: 'execute', agent: 'process', duration: 1500 },
      { id: 5, name: 'Analyze Against Thresholds', stage: 'validate', agent: 'process', duration: 1000 },
      { id: 6, name: 'Generate TECUANI Investigation Proposal', stage: 'validate', agent: 'reliability', duration: 1500 },
      { id: 7, name: 'Record Evidence in Memory Depot', stage: 'review', agent: 'operations', duration: 1000 },
      { id: 8, name: 'Present Result for Operator Review', stage: 'review', agent: 'operations', duration: 1000 },
      { id: 9, name: 'Operator Acknowledgment', stage: 'deliver', agent: 'operator', duration: 0 }
    ],

    init() {
      this.subscribe();
      console.log('[SyntheticDemo] Initialized');
    },

    subscribe() {
      FS.on('demo:run', () => this.run());
      FS.on('demo:acknowledge', () => this.acknowledge());
      FS.on('demo:investigate', () => this.investigate());
      FS.on('demo:approve', () => this.approveProposal());
      FS.on('demo:reject', () => this.rejectProposal());
      FS.on('demo:store', () => this.storeInMemory());
    },

    run() {
      if (this.running) return;
      this.running = true;
      this.step = 0;
      this.data = {};
      FS.config.demoMode = true;
      FS.emit('config.demoMode', true);
      this.nextStep();
    },

    nextStep() {
      if (this.step >= this.maxSteps) {
        this.complete();
        return;
      }

      this.step++;
      const stepInfo = this.steps[this.step - 1];

      // Update state
      FS.state.demo = {
        running: true,
        scenario: this.scenario,
        step: this.step,
        maxSteps: this.maxSteps,
        currentAgent: stepInfo.agent,
        status: stepInfo.name,
        data: this.data
      };
      FS.emit('demo.data', this.data);

      // Execute step logic
      this.executeStep(stepInfo);
    },

    executeStep(stepInfo) {
      switch(stepInfo.id) {
        case 1:
          // Generate synthetic pump telemetry
          this.data.telemetry = {
            flow: 100 + (Math.random() - 0.5) * 5,      // ~100 L/s
            pressure: 5.0 + (Math.random() - 0.5) * 0.3, // ~5 bar
            temp: 42 + (Math.random() - 0.5) * 2,        // ~42°C
            timestamp: new Date().toISOString(),
            sensorId: 'PMP-001-FLOW',
            quality: 'GOOD'
          };
          break;

        case 2:
          // Normalize data
          this.data.normalized = {
            flow_lps: Math.round(this.data.telemetry.flow * 100) / 100,
            pressure_bar: Math.round(this.data.telemetry.pressure * 100) / 100,
            temp_c: Math.round(this.data.telemetry.temp * 10) / 10,
            normalizedAt: new Date().toISOString(),
            method: 'SI_units_conversion'
          };
          break;

        case 3:
          // Evaluate quality
          this.data.quality = {
            freshness: 'OK',
            completeness: '100%',
            validity: 'OK',
            staleness: '0s',
            evaluatedAt: new Date().toISOString()
          };
          break;

        case 4:
          // Apply 15% flow reduction (deterministic transformation)
          const originalFlow = this.data.normalized.flow_lps;
          this.data.transformed = {
            originalFlow: originalFlow,
            reducedFlow: Math.round(originalFlow * 0.85 * 100) / 100,
            reductionPercent: 15,
            transformation: 'deterministic_flow_reduction_15pct',
            transformedAt: new Date().toISOString()
          };
          // Update telemetry with transformed values for subsequent steps
          this.data.telemetry.flow = this.data.transformed.reducedFlow;
          this.data.normalized.flow_lps = this.data.transformed.reducedFlow;
          break;

        case 5:
          // Analyze against thresholds
          const flow = this.data.normalized.flow_lps;
          this.data.analysis = {
            flowThreshold: { warning: 90, critical: 70, unit: 'L/s' },
            pressureThreshold: { warning: 6.0, critical: 7.5, unit: 'bar' },
            tempThreshold: { warning: 60, critical: 80, unit: '°C' },
            flowStatus: flow < 70 ? 'CRITICAL' : flow < 90 ? 'WARNING' : 'NORMAL',
            pressureStatus: 'NORMAL',
            tempStatus: 'NORMAL',
            analyzedAt: new Date().toISOString()
          };
          break;

        case 6:
          // Generate TECUANI proposal
          this.data.proposal = {
            id: 'tecuani-' + Date.now(),
            title: 'Pump Flow Degradation Anomaly',
            type: 'FLOW_REDUCTION_DETECTED',
            description: `Pump PMP-001 flow reduced from ${this.data.transformed.originalFlow} to ${this.data.transformed.reducedFlow} L/s (15% reduction). Warning threshold (90 L/s) breached.`,
            confidence: 0.87,
            severity: 'WARNING',
            recommendedActions: [
              'Acknowledge anomaly and schedule maintenance inspection',
              'Monitor for continued degradation',
              'Verify sensor calibration'
            ],
            evidenceRefs: ['synthetic_telemetry_log', 'deterministic_transform_record', 'threshold_eval_trace'],
            generatedAt: new Date().toISOString(),
            source: 'TECUANI Reliability Specialist (SYNTHETIC)'
          };
          break;

        case 7:
          // Record evidence (simulated)
          this.data.evidenceRecorded = {
            recordId: 'ev-' + Date.now(),
            type: 'anomaly_evidence',
            references: this.data.proposal.evidenceRefs,
            recordedAt: new Date().toISOString(),
            storedIn: 'Memory Depot (SIMULATED)'
          };
          break;

        case 8:
          // Present for review
          this.data.result = {
            title: 'Anomaly Investigation Complete',
            summary: `Flow degradation confirmed. 15% reduction detected on Pump PMP-001. Threshold breach at ${this.data.analysis.flowThreshold.warning} L/s warning level. TECUANI proposal generated with 87% confidence. Operator acknowledgment required.`,
            proposal: this.data.proposal,
            evidence: this.data.evidenceRecorded,
            presentedAt: new Date().toISOString()
          };
          break;

        case 9:
          // Wait for operator acknowledgment
          this.data.acknowledged = false;
          break;
      }

      // Schedule next step (except for final step which waits for acknowledgment)
      if (stepInfo.id < this.maxSteps) {
        this.interval = setTimeout(() => this.nextStep(), stepInfo.duration);
      }
    },

    acknowledge() {
      if (!this.running || this.step !== this.maxSteps) return;

      this.data.acknowledged = true;
      this.data.acknowledgedAt = new Date().toISOString();
      this.data.acknowledgedBy = 'operator';

      FS.state.demo = {
        ...FS.state.demo,
        status: 'Completed - Acknowledged',
        result: this.data.result,
        data: this.data
      };
      FS.emit('demo.data', this.data);

      // Complete demo
      setTimeout(() => this.complete(), 1000);
    },

    investigate() {
      // Open inspector with detailed analysis
      FS.emit('inspector:open', {
        title: '🔍 Investigation Detail',
        content: this.renderInvestigationDetail()
      });
    },

    approveProposal() {
      if (!this.data.proposal) return;
      this.data.proposal.status = 'approved';
      this.data.proposal.approvedAt = new Date().toISOString();
      this.data.proposal.approvedBy = 'operator';
      this.nextStep(); // Continue to evidence recording
    },

    rejectProposal() {
      if (!this.data.proposal) return;
      this.data.proposal.status = 'rejected';
      this.data.proposal.rejectedAt = new Date().toISOString();
      this.data.proposal.rejectedBy = 'operator';
      this.data.rejectionReason = prompt('Rejection reason:') || 'No reason provided';
      this.complete();
    },

    storeInMemory() {
      FS.api.recordMemory('report', 'Pump Anomaly Report', this.data.result?.summary || 'Synthetic demo report', 'demo:pump-monitoring', ['synthetic', 'pump', 'anomaly', 'tecuani'])
        .then(() => alert('Stored in Memory Depot (simulated)'))
        .catch(e => alert('Failed: ' + e.message));
    },

    complete() {
      this.running = false;
      if (this.interval) clearTimeout(this.interval);

      FS.state.demo = {
        running: false,
        scenario: this.scenario,
        step: this.maxSteps,
        status: 'Completed',
        data: this.data,
        result: this.data.result
      };
      FS.emit('demo.data', this.data);

      console.log('[SyntheticDemo] Completed');
    },

    renderInvestigationDetail() {
      return `
        <div class="fs-flex fs-flex-col fs-gap-3">
          <div class="fs-p-3 fs-rounded-md fs-border-magenta" style="background: var(--fs-magenta-dim);">
            <h4 class="fs-heading fs-mb-2">TECUANI Investigation Detail</h4>
            <div class="fs-mono" style="font-size:var(--fs-text-sm); white-space: pre-wrap;">
[SYNTHETIC INVESTIGATION]
Asset: Pump PMP-001 (Centrifugal, 150 L/s rated)
Location: Facility FAC-001, Sector 3
Timestamp: ${new Date().toISOString()}

ANOMALY DETECTION:
- Parameter: Flow rate
- Baseline: 100.0 L/s
- Current: 85.0 L/s
- Deviation: -15.0%
- Threshold: Warning at -10% (90 L/s), Critical at -30% (70 L/s)
- Status: WARNING threshold breached

ROOT CAUSE ANALYSIS (Simulated):
1. Impeller wear (probability: 0.45)
2. Suction line restriction (probability: 0.30)
3. Sensor drift (probability: 0.15)
4. Process change (probability: 0.10)

EVIDENCE CHAIN:
- Synthetic telemetry log (simulated)
- Deterministic transformation record (15% reduction)
- Threshold evaluation trace (crossbolt_integrity: PASSED)
- TECUANI proposal (confidence: 0.87)

RECOMMENDATIONS:
1. IMMEDIATE: Acknowledge anomaly, increase monitoring frequency
2. SHORT-TERM: Schedule borescope inspection of impeller
3. MEDIUM-TERM: Plan impeller replacement at next outage

OPERATOR ACTION REQUIRED: Acknowledge to proceed to DELIVER stage
            </div>
          </div>
          <div class="fs-flex fs-gap-2">
            <button class="fs-btn fs-btn-sm fs-btn-primary" onclick="FlowStation.emit('inspector:close')">Close</button>
          </div>
        </div>
      `;
    },

    // Get demo status for API
    getStatus() {
      return {
        running: this.running,
        scenario: this.scenario,
        step: this.step,
        maxSteps: this.maxSteps,
        data: this.data
      };
    }
  };

  window.SyntheticDemo = SyntheticDemo;
  FS.registerComponent('SyntheticDemo', SyntheticDemo);
})();