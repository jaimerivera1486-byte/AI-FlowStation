/**
 * MISSION WORKSPACE — Zone 2
 * Central working area: current mission, task, pipeline state, artifacts, next action
 */

(function() {
  'use strict';

  const FS = window.FlowStation;

  const MissionWorkspace = {
    init(container) {
      this.container = container || document.getElementById('zone2');
      this.render();
      this.bindEvents();
      this.subscribe();
    },

    subscribe() {
      FS.subscribe('ui.currentMission', () => this.renderMissionHeader());
      FS.subscribe('ui.currentProject', () => this.renderMissionHeader());
      FS.subscribe('pipeline.currentExecution', exec => this.renderPipelineSummary(exec));
      FS.subscribe('pipeline.timeline', () => this.renderTimeline());
      FS.subscribe('demo.data', () => this.renderDemoArtifacts());
    },

    render() {
      this.container.innerHTML = `
        <div class="fs-flex fs-flex-col fs-h-full" style="gap: var(--fs-space-3);">
          <!-- Mission Header -->
          <section class="fs-panel" style="flex: 0 0 auto; min-height: 140px;" id="missionHeader"></section>

          <!-- Pipeline Visualizer (embedded) -->
          <section class="fs-panel" style="flex: 1; min-height: 0; display: flex; flex-direction: column;" id="pipelineZone">
            <div class="fs-panel-header">
              <span class="fs-panel-title">Flow Pipeline</span>
              <span class="fs-panel-source demo">SYNTHETIC</span>
            </div>
            <div class="fs-panel-content fs-flex fs-flex-col fs-min-h-0" id="pipelineContainer"></div>
          </section>

          <!-- Artifacts / Next Action -->
          <section class="fs-panel" style="flex: 0 0 auto; min-height: 120px; max-height: 200px;" id="artifactsZone">
            <div class="fs-panel-header">
              <span class="fs-panel-title">Artifacts & Next Action</span>
              <span class="fs-panel-source demo">SYNTHETIC</span>
            </div>
            <div class="fs-panel-content" id="artifactsContent"></div>
          </section>
        </div>
      `;
      this.renderMissionHeader();
      this.renderPipelineSummary(null);
      this.renderArtifacts();
    },

    renderMissionHeader() {
      const el = document.getElementById('missionHeader');
      if (!el) return;

      const mission = FS.state.ui.currentMission;
      const project = FS.state.ui.currentProject;
      const exec = FS.state.pipeline.currentExecution;

      el.innerHTML = `
        <div class="fs-panel-header">
          <span class="fs-panel-title">Mission Workspace</span>
          <span class="fs-panel-source demo">SYNTHETIC</span>
        </div>
        <div class="fs-panel-content fs-flex fs-flex-col fs-gap-2">
          <div class="fs-flex fs-items-start fs-justify-between fs-gap-3 fs-flex-wrap">
            <div>
              <div class="fs-flex fs-items-center fs-gap-2 fs-mb-1">
                <span class="fs-badge info">MISSION</span>
                <h2 class="fs-heading" style="font-size:var(--fs-text-xl);">${mission ? this.getMissionName(mission) : 'No mission selected'}</h2>
              </div>
              <div class="fs-text-dim fs-mono" style="font-size:var(--fs-text-sm);">
                Project: ${project ? this.getProjectName(project) : 'None'} |
                ${mission ? 'Pipeline: ' + (exec?.current_phase || 'IDLE') : 'Select a mission to begin'}
              </div>
            </div>
            <div class="fs-flex fs-items-center fs-gap-2">
              ${exec ? `
                <span class="fs-badge ${this.phaseBadgeClass(exec.current_phase)} fs-mono">${exec.current_phase}</span>
                <span class="fs-mono fs-text-dim">Progress: ${Math.round((exec.progress || 0) * 100)}%</span>
              ` : ''}
            </div>
          </div>

          <div class="fs-flex fs-flex-wrap fs-gap-2" style="font-size:var(--fs-text-sm);">
            <div class="fs-flex fs-items-center fs-gap-1 fs-p-2 fs-rounded-sm" style="background: var(--fs-surface-3);">
              <span class="fs-text-dim">Task:</span>
              <span class="fs-mono">${exec?.name || '—'}</span>
            </div>
            <div class="fs-flex fs-items-center fs-gap-1 fs-p-2 fs-rounded-sm" style="background: var(--fs-surface-3);">
              <span class="fs-text-dim">Description:</span>
              <span>${exec?.description || 'No active execution'}</span>
            </div>
            <div class="fs-flex fs-items-center fs-gap-1 fs-p-2 fs-rounded-sm" style="background: var(--fs-surface-3);">
              <span class="fs-text-dim">Operator:</span>
              <span class="fs-mono">${exec?.operator_id || 'operator'}</span>
            </div>
            <div class="fs-flex fs-items-center fs-gap-1 fs-p-2 fs-rounded-sm" style="background: var(--fs-surface-3);">
              <span class="fs-text-dim">Created:</span>
              <span class="fs-mono">${exec?.created_at ? FS.utils.formatDateTime(exec.created_at) : '—'}</span>
            </div>
          </div>
        </div>
      `;
    },

    getMissionName(id) {
      const names = {
        'r003-flow-ops': 'R-003 Flow Operations',
        'pump-monitoring': 'Pump Telemetry Monitoring',
        'pipeline-validation': 'Pipeline Validation'
      };
      return names[id] || id;
    },

    getProjectName(id) {
      const names = {
        'mexiflow-demo': 'MexiFLOW Demo',
        'flowstation-core': 'FlowStation Core'
      };
      return names[id] || id;
    },

    phaseBadgeClass(phase) {
      const map = {
        'FORGE': 'info', 'LOCK': 'purple', 'SPLIT': 'info',
        'SORT': 'info', 'INTEGRATE': 'warn', 'VERIFY': 'purple',
        'COMPLETE': 'ok', 'FAILED': 'danger', 'IDLE': 'stub',
        'ANALYZE': 'info', 'DISPATCH': 'purple', 'EXECUTE': 'warn',
        'VALIDATE': 'ok', 'REVIEW': 'purple', 'DELIVER': 'ok'
      };
      return map[phase] || 'stub';
    },

    renderPipelineSummary(exec) {
      const container = document.getElementById('pipelineContainer');
      if (!container) return;

      if (!exec) {
        container.innerHTML = `
          <div class="fs-flex fs-flex-1 fs-items-center fs-justify-center fs-text-dim">
            <div class="fs-text-center">
              <div style="font-size:48px;margin-bottom:var(--fs-space-3);opacity:0.3;">⬡</div>
              <div class="fs-heading" style="font-size:var(--fs-text-lg);">No active execution</div>
              <div class="fs-mono" style="margin-top:var(--fs-space-2);">Select a mission and create an execution to begin</div>
            </div>
          </div>
        `;
        return;
      }

      // Render pipeline stages inline
      const stages = [
        { id: 'analyze', name: 'ANALYZE', phase: 'FORGE' },
        { id: 'dispatch', name: 'DISPATCH', phase: 'LOCK' },
        { id: 'execute', name: 'EXECUTE', phase: 'SPLIT' },
        { id: 'validate', name: 'VALIDATE', phase: 'VERIFY' },
        { id: 'review', name: 'REVIEW', phase: 'INTEGRATE' },
        { id: 'deliver', name: 'DELIVER', phase: 'COMPLETE' }
      ];

      const currentPhase = exec.current_phase;
      const phaseOrder = ['FORGE', 'LOCK', 'SPLIT', 'SORT', 'INTEGRATE', 'VERIFY', 'COMPLETE'];
      const currentIdx = phaseOrder.indexOf(currentPhase);

      container.innerHTML = `
        <div class="fs-flex fs-flex-1 fs-flex-col fs-gap-2 fs-min-h-0" style="overflow:auto;">
          ${stages.map((s, i) => {
            let status = 'idle';
            if (i < currentIdx) status = 'completed';
            else if (i === currentIdx && currentPhase !== 'IDLE' && currentPhase !== 'COMPLETE') status = 'active';
            else if (currentPhase === 'FAILED' && i === currentIdx) status = 'failed';
            else if (currentPhase === 'COMPLETE') status = 'completed';

            return `
              <div class="fs-pipeline-stage ${status}" data-stage="${s.id}" style="flex: 1; min-height: 60px;">
                <div class="fs-pipeline-stage-header">
                  <div>
                    <div class="fs-pipeline-stage-name">
                      <span class="fs-status-dot ${status}"></span>
                      ${s.name}
                    </div>
                    <div class="fs-pipeline-stage-purpose">${this.getStagePurpose(s.id)}</div>
                  </div>
                  <div class="fs-flex fs-items-center fs-gap-2">
                    <span class="fs-badge ${status === 'active' ? 'info' : status === 'completed' ? 'ok' : status === 'failed' ? 'danger' : 'stub'}">${FS.utils.statusLabel(status)}</span>
                  </div>
                </div>
                <div class="fs-pipeline-stage-meta">
                  <span>Phase: ${s.phase}</span>
                  <span>Status: ${status}</span>
                </div>
              </div>
            `;
          }).join('')}
        </div>
      `;
    },

    getStagePurpose(id) {
      const purposes = {
        'analyze': 'Ingest, normalize, validate input telemetry and context',
        'dispatch': 'Route to appropriate AI specialists and agents',
        'execute': 'Run computation, inference, transformation operations',
        'validate': 'Verify results against criteria, run automated validators',
        'review': 'Present evidence and recommendations for operator review',
        'deliver': 'Commit artifacts, update memory depot, notify stakeholders'
      };
      return purposes[id] || '';
    },

    renderTimeline() {
      // Timeline is rendered in the pipeline visualizer component
    },

    renderArtifacts() {
      const el = document.getElementById('artifactsContent');
      if (!el) return;

      const exec = FS.state.pipeline.currentExecution;
      const demo = FS.state.demo;

      if (demo.running && Object.keys(demo.data).length) {
        el.innerHTML = this.renderDemoArtifacts(demo.data);
      } else if (exec) {
        el.innerHTML = `
          <div class="fs-flex fs-flex-col fs-gap-2">
            <div class="fs-flex fs-items-center fs-gap-2 fs-p-2 fs-rounded-sm" style="background: var(--fs-surface-3);">
              <span class="fs-badge info">NEXT ACTION</span>
              <span class="fs-flex-1 fs-mono">Waiting for ${exec.current_phase} phase to complete...</span>
            </div>
            <div class="fs-text-dim fs-mono" style="font-size:var(--fs-text-xs);">No artifacts generated yet</div>
          </div>
        `;
      } else {
        el.innerHTML = `
          <div class="fs-flex fs-flex-1 fs-items-center fs-justify-center fs-text-dim">
            Select a mission and start an execution to see artifacts and next actions
          </div>
        `;
      }
    },

    renderDemoArtifacts(data) {
      return `
        <div class="fs-flex fs-flex-col fs-gap-2 fs-overflow-y-auto">
          <div class="fs-flex fs-items-center fs-gap-2 fs-p-2 fs-rounded-sm fs-border-amber" style="background: var(--fs-amber-dim);">
            <span class="fs-badge warn">SYNTHETIC DEMO</span>
            <span class="fs-flex-1 fs-mono">Pump monitoring demonstration — Step ${data.step || 0}/9</span>
          </div>
          ${data.telemetry ? `
            <div class="fs-p-2 fs-rounded-sm" style="background: var(--fs-surface-3);">
              <div class="fs-text-dim fs-mono fs-mb-1">Telemetry: Flow=${data.telemetry.flow} L/s, Pressure=${data.telemetry.pressure} bar, Temp=${data.telemetry.temp}°C</div>
            </div>
          ` : ''}
          ${data.normalized ? `
            <div class="fs-p-2 fs-rounded-sm" style="background: var(--fs-surface-3);">
              <div class="fs-text-dim fs-mono fs-mb-1">Normalized: ${JSON.stringify(data.normalized)}</div>
            </div>
          ` : ''}
          ${data.anomaly ? `
            <div class="fs-p-2 fs-rounded-sm fs-border-magenta" style="background: var(--fs-magenta-dim);">
              <div class="fs-text-dim fs-mono fs-mb-1">Anomaly Detected: ${data.anomaly.type} — ${data.anomaly.description}</div>
              <div class="fs-flex fs-gap-2 fs-mt-2">
                <button class="fs-btn fs-btn-sm fs-btn-primary" data-action="acknowledge">Acknowledge</button>
                <button class="fs-btn fs-btn-sm" data-action="investigate">Investigate</button>
              </div>
            </div>
          ` : ''}
          ${data.report ? `
            <div class="fs-p-2 fs-rounded-sm fs-border-green" style="background: var(--fs-green-dim);">
              <div class="fs-text-dim fs-mono fs-mb-1">Report Generated: ${data.report.title}</div>
              <div class="fs-flex fs-gap-2 fs-mt-2">
                <button class="fs-btn fs-btn-sm fs-btn-primary" data-action="view-report">View Report</button>
                <button class="fs-btn fs-btn-sm" data-action="store-memory">Store in Memory Depot</button>
              </div>
            </div>
          ` : ''}
        </div>
      `;
    },

    bindEvents() {
      this.container.addEventListener('click', e => {
        const action = e.target.dataset.action;
        if (!action) return;

        switch(action) {
          case 'acknowledge':
            FS.emit('demo:acknowledge');
            break;
          case 'investigate':
            FS.emit('demo:investigate');
            break;
          case 'view-report':
            FS.emit('inspector:open', {
              title: 'Anomaly Report',
              content: this.renderReportDetail()
            });
            break;
          case 'store-memory':
            FS.api.recordMemory('report', 'Pump Anomaly Report', 'Synthetic demonstration report', 'demo:pump-monitoring', ['synthetic', 'pump', 'anomaly'])
              .then(() => alert('Stored in Memory Depot'));
            break;
        }
      });
    },

    renderReportDetail() {
      return `
        <div class="fs-flex fs-flex-col fs-gap-3">
          <div class="fs-p-3 fs-rounded-md" style="background: var(--fs-surface-3);">
            <h4 class="fs-heading fs-mb-2">Synthetic Pump Anomaly Report</h4>
            <div class="fs-mono" style="font-size:var(--fs-text-sm); white-space: pre-wrap;">
[SYNTHETIC DEMONSTRATION]
Timestamp: ${new Date().toISOString()}
Scenario: Industrial pump 15% flow reduction
Telemetry Source: Simulated (not real equipment)

FINDINGS:
- Flow rate dropped from 100 to 85 L/s (15% reduction)
- Pressure increased from 5.0 to 5.8 bar
- Temperature stable at 42°C

ANALYSIS:
- Deterministic transformation applied
- Threshold breach: flow < 90 L/s (warning)
- No safety threshold breached

RECOMMENDATION:
- Operator acknowledgment required
- Schedule maintenance inspection
- Monitor for continued degradation

EVIDENCE:
- Synthetic telemetry log (simulated)
- Deterministic transformation record
- Threshold evaluation trace
            </div>
          </div>
          <div class="fs-flex fs-gap-2">
            <button class="fs-btn fs-btn-sm fs-btn-primary" onclick="FlowStation.emit('inspector:close')">Close</button>
          </div>
        </div>
      `;
    }
  };

  window.MissionWorkspace = MissionWorkspace;
  FS.registerComponent('MissionWorkspace', MissionWorkspace);
})();