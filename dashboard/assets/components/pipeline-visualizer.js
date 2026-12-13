/**
 * FLOW OPERATIONS VISUAL ENGINE — Pipeline Visualizer
 * Centerpiece: ANALYZE → DISPATCH → EXECUTE → VALIDATE → REVIEW → DELIVER
 * Interactive, inspectable, timeline, event inspector
 */

(function() {
  'use strict';

  const FS = window.FlowStation;

  const PipelineVisualizer = {
    stages: [
      { id: 'analyze', name: 'ANALYZE', purpose: 'Ingest, normalize, validate input data and context', phase: 'FORGE', icon: '🔍' },
      { id: 'dispatch', name: 'DISPATCH', purpose: 'Route to appropriate AI specialists and agents', phase: 'LOCK', icon: '📤' },
      { id: 'execute', name: 'EXECUTE', purpose: 'Run computation, inference, transformation operations', phase: 'SPLIT', icon: '⚙️' },
      { id: 'validate', name: 'VALIDATE', purpose: 'Verify results against criteria, run automated validators', phase: 'VERIFY', icon: '✅' },
      { id: 'review', name: 'REVIEW', purpose: 'Present evidence and recommendations for operator review', phase: 'INTEGRATE', icon: '👁️' },
      { id: 'deliver', name: 'DELIVER', purpose: 'Commit artifacts, update memory depot, notify stakeholders', phase: 'COMPLETE', icon: '📦' }
    ],

    init() {
      // This component integrates with MissionWorkspace and provides inspector functionality
      this.subscribe();
      console.log('[PipelineVisualizer] Initialized');
    },

    subscribe() {
      FS.subscribe('pipeline.currentExecution', exec => this.updateExecution(exec));
      FS.subscribe('demo.data', data => this.updateDemo(data));
      FS.subscribe('ui.selectedStage', stageId => this.openInspector(stageId));
    },

    updateExecution(exec) {
      // Update stage states based on execution
      if (!exec) return;

      const phaseMap = {
        'FORGE': ['analyze'],
        'LOCK': ['analyze', 'dispatch'],
        'SPLIT': ['analyze', 'dispatch', 'execute'],
        'SORT': ['analyze', 'dispatch', 'execute'],
        'INTEGRATE': ['analyze', 'dispatch', 'execute', 'validate', 'review'],
        'VERIFY': ['analyze', 'dispatch', 'execute', 'validate', 'review'],
        'COMPLETE': ['analyze', 'dispatch', 'execute', 'validate', 'review', 'deliver'],
        'FAILED': ['analyze', 'dispatch', 'execute', 'validate', 'review', 'deliver']
      };

      const completedPhases = phaseMap[exec.current_phase] || [];
      const currentPhase = exec.current_phase;

      this.stages.forEach(stage => {
        let status = 'idle';
        if (completedPhases.includes(stage.id)) status = 'completed';
        else if (this.isCurrentStage(stage.id, currentPhase)) status = 'active';
        else if (exec.current_phase === 'FAILED' && this.isCurrentStage(stage.id, currentPhase)) status = 'failed';

        stage.status = status;
        stage.executionData = exec;
      });

      this.emitStageUpdate();
    },

    isCurrentStage(stageId, currentPhase) {
      const stagePhaseMap = {
        'analyze': 'FORGE',
        'dispatch': 'LOCK',
        'execute': 'SPLIT',
        'validate': 'VERIFY',
        'review': 'INTEGRATE',
        'deliver': 'COMPLETE'
      };
      return stagePhaseMap[stageId] === currentPhase;
    },

    updateDemo(data) {
      // Map demo steps to stages
      const stepMap = {
        1: 'analyze',    // Generate synthetic telemetry
        2: 'analyze',    // Normalize data
        3: 'analyze',    // Evaluate quality
        4: 'execute',    // Apply 15% flow reduction
        5: 'validate',   // Analyze against thresholds
        6: 'validate',   // Generate TECUANI proposal
        7: 'review',     // Record evidence
        8: 'review',     // Present for review
        9: 'deliver'     // Acknowledge
      };

      const currentStage = stepMap[data.step];
      if (currentStage) {
        this.stages.forEach(s => {
          const idx = this.stages.indexOf(s);
          const currentIdx = this.stages.findIndex(st => st.id === currentStage);
          if (idx < currentIdx) s.status = 'completed';
          else if (idx === currentIdx) s.status = 'active';
          else s.status = 'idle';
          s.demoData = data;
        });
        this.emitStageUpdate();
      }
    },

    emitStageUpdate() {
      FS.emit('pipeline:stagesUpdated', { stages: this.stages });
    },

    openInspector(stageId) {
      const stage = this.stages.find(s => s.id === stageId);
      if (!stage) return;

      const content = this.renderInspectorContent(stage);
      FS.emit('inspector:open', {
        title: `${stage.icon} ${stage.name} Stage Inspector`,
        content
      });
    },

    renderInspectorContent(stage) {
      const statusClass = stage.status;
      const statusLabel = FS.utils.statusLabel(statusClass);

      let metaHtml = '';
      if (stage.executionData) {
        const exec = stage.executionData;
        metaHtml = `
          <div class="fs-flex fs-flex-col fs-gap-1 fs-mb-3 fs-p-2 fs-rounded-sm" style="background: var(--fs-surface-3);">
            <div class="fs-text-dim fs-mono" style="font-size:var(--fs-text-xs);">Execution Context</div>
            <div class="fs-flex fs-gap-3 fs-flex-wrap" style="font-size:var(--fs-text-xs);">
              <span class="fs-flex fs-items-center fs-gap-1"><span class="fs-text-dim">ID:</span><span class="fs-mono">${exec.execution_id}</span></span>
              <span class="fs-flex fs-items-center fs-gap-1"><span class="fs-text-dim">Phase:</span><span class="fs-mono">${exec.current_phase}</span></span>
              <span class="fs-flex fs-items-center fs-gap-1"><span class="fs-text-dim">Progress:</span><span class="fs-mono">${Math.round((exec.progress||0)*100)}%</span></span>
              <span class="fs-flex fs-items-center fs-gap-1"><span class="fs-text-dim">Operator:</span><span class="fs-mono">${exec.operator_id}</span></span>
            </div>
          </div>
        `;
      }

      if (stage.demoData) {
        const d = stage.demoData;
        metaHtml += `
          <div class="fs-flex fs-flex-col fs-gap-1 fs-mb-3 fs-p-2 fs-rounded-sm fs-border-amber" style="background: var(--fs-amber-dim);">
            <div class="fs-text-dim fs-mono" style="font-size:var(--fs-text-xs);">Synthetic Demo Data</div>
            <div class="fs-flex fs-flex-col fs-gap-1" style="font-size:var(--fs-text-xs);">
              ${d.telemetry ? `<span class="fs-flex fs-items-center fs-gap-1"><span class="fs-text-dim">Telemetry:</span><span class="fs-mono">Flow=${d.telemetry.flow} L/s, P=${d.telemetry.pressure} bar, T=${d.telemetry.temp}°C</span></span>` : ''}
              ${d.normalized ? `<span class="fs-flex fs-items-center fs-gap-1"><span class="fs-text-dim">Normalized:</span><span class="fs-mono">${JSON.stringify(d.normalized)}</span></span>` : ''}
              ${d.anomaly ? `<span class="fs-flex fs-items-center fs-gap-1 fs-text-magenta"><span class="fs-text-dim">Anomaly:</span><span class="fs-mono">${d.anomaly.type}: ${d.anomaly.description}</span></span>` : ''}
              ${d.report ? `<span class="fs-flex fs-items-center fs-gap-1 fs-text-green"><span class="fs-text-dim">Report:</span><span class="fs-mono">${d.report.title}</span></span>` : ''}
            </div>
          </div>
        `;
      }

      // Timeline events for this stage
      const timeline = this.getStageTimeline(stage.id);
      const timelineHtml = timeline.length ? `
        <div class="fs-mb-3">
          <div class="fs-text-dim fs-mono fs-mb-2" style="font-size:var(--fs-text-xs);">Stage Timeline</div>
          <div class="fs-flex fs-flex-col fs-gap-1">
            ${timeline.map(t => `
              <div class="fs-timeline-event ${t.status}">
                <div class="fs-timeline-time">${FS.utils.formatTimestamp(t.timestamp)}</div>
                <div class="fs-timeline-content">
                  <div class="fs-timeline-label">${t.label}</div>
                  <div class="fs-timeline-detail">${t.detail}</div>
                </div>
              </div>
            `).join('')}
          </div>
        </div>
      ` : '';

      // Actions available
      const actions = this.getStageActions(stage);
      const actionsHtml = actions.length ? `
        <div class="fs-pipeline-stage-actions">
          ${actions.map(a => `<button class="fs-btn fs-btn-sm ${a.primary ? 'fs-btn-primary' : ''}" data-action="${a.action}">${a.label}</button>`).join('')}
        </div>
      ` : '';

      return `
        <div class="fs-flex fs-flex-col fs-gap-3">
          <div class="fs-flex fs-items-start fs-gap-3 fs-p-3 fs-rounded-md" style="background: var(--fs-surface-3);">
            <span class="fs-status-dot ${statusClass}" style="width:16px;height:16px;margin-top:2px;flex-shrink:0;"></span>
            <div class="fs-flex-1">
              <div class="fs-heading" style="font-size:var(--fs-text-lg);">${stage.icon} ${stage.name}</div>
              <div class="fs-text-dim" style="margin-top:4px;">${stage.purpose}</div>
              <div class="fs-flex fs-items-center fs-gap-2 fs-mt-2">
                <span class="fs-badge ${this.statusBadgeClass(statusClass)} fs-mono">${statusLabel}</span>
                <span class="fs-text-dim fs-mono" style="font-size:var(--fs-text-xs);">Phase: ${stage.phase}</span>
              </div>
            </div>
          </div>

          ${metaHtml}
          ${timelineHtml}

          <div class="fs-flex fs-flex-col fs-gap-2 fs-p-2 fs-rounded-sm" style="background: var(--fs-surface-3);">
            <div class="fs-text-dim fs-mono" style="font-size:var(--fs-text-xs);">Available Actions</div>
            ${actionsHtml || '<div class="fs-text-dim" style="font-size:var(--fs-text-xs);">No actions available in current state</div>'}
          </div>

          <div class="fs-flex fs-gap-2">
            <button class="fs-btn fs-btn-sm" onclick="FlowStation.emit('inspector:close')">Close</button>
          </div>
        </div>
      `;
    },

    getStageTimeline(stageId) {
      // In real implementation, would fetch from execution console audit log
      const events = [];
      const now = Date.now();

      if (stageId === 'analyze') {
        events.push(
          { timestamp: new Date(now - 30000).toISOString(), label: 'Telemetry ingested', detail: 'Pump sensors: flow, pressure, temperature', status: 'completed' },
          { timestamp: new Date(now - 25000).toISOString(), label: 'Data normalized', detail: 'Units converted, timestamps aligned', status: 'completed' },
          { timestamp: new Date(now - 20000).toISOString(), label: 'Quality check', detail: 'Freshness: OK, Completeness: 100%, Validity: OK', status: 'completed' }
        );
      } else if (stageId === 'execute') {
        events.push(
          { timestamp: new Date(now - 15000).toISOString(), label: 'Transformation applied', detail: 'Deterministic 15% flow reduction', status: 'completed' },
          { timestamp: new Date(now - 10000).toISOString(), label: 'Threshold evaluation', detail: 'Flow 85 L/s < 90 L/s warning threshold', status: 'completed' }
        );
      } else if (stageId === 'validate') {
        events.push(
          { timestamp: new Date(now - 8000).toISOString(), label: 'Validator: crossbolt_integrity', detail: 'PASSED - dual witness verified', status: 'completed' },
          { timestamp: new Date(now - 5000).toISOString(), label: 'Validator: reflex_halt', detail: 'PASSED - halt mechanism <5ms', status: 'completed' }
        );
      } else if (stageId === 'review') {
        events.push(
          { timestamp: new Date(now - 3000).toISOString(), label: 'TECUANI proposal generated', detail: 'Anomaly: flow degradation, confidence: 0.87', status: 'completed' },
          { timestamp: new Date(now - 1000).toISOString(), label: 'Evidence recorded', detail: 'Memory Depot: synthetic telemetry + transformation trace', status: 'completed' }
        );
      }

      return events;
    },

    getStageActions(stage) {
      const actions = [];
      const exec = stage.executionData;
      const demo = FS.state.demo;

      if (demo.running && stage.status === 'active') {
        if (stage.id === 'review' && demo.proposal) {
          actions.push({ action: 'approve', label: 'Approve Proposal', primary: true });
          actions.push({ action: 'reject', label: 'Reject' });
        }
        if (stage.id === 'deliver' && demo.result) {
          actions.push({ action: 'acknowledge', label: 'Acknowledge Result', primary: true });
          actions.push({ action: 'store', label: 'Store in Memory Depot' });
        }
      } else if (exec && stage.status === 'active') {
        if (exec.current_phase === 'LOCK' || exec.current_phase === 'INTEGRATE') {
          actions.push({ action: 'request_approval', label: 'Request Green Light', primary: true });
        }
        actions.push({ action: 'execute_step', label: 'Execute Step' });
        actions.push({ action: 'view_logs', label: 'View Logs' });
      } else if (stage.status === 'completed') {
        actions.push({ action: 'view_output', label: 'View Output' });
        actions.push({ action: 'view_audit', label: 'View Audit Log' });
      } else if (stage.status === 'failed') {
        actions.push({ action: 'view_error', label: 'View Error', primary: true });
        actions.push({ action: 'retry', label: 'Retry Step' });
      }

      return actions;
    },

    statusBadgeClass(status) {
      const map = { 'idle': 'stub', 'queued': 'info', 'active': 'info', 'completed': 'ok', 'blocked': 'warn', 'failed': 'danger' };
      return map[status] || 'stub';
    }
  };

  window.PipelineVisualizer = PipelineVisualizer;
  FS.registerComponent('PipelineVisualizer', PipelineVisualizer);
})();