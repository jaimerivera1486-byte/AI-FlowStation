/**
 * COMMAND RAIL — Zone 1
 * Compact navigation and command area
 */

(function() {
  'use strict';

  const FS = window.FlowStation;

  const CommandRail = {
    currentProject: null,
    currentMission: null,
    projects: [],
    missions: [],

    init(container) {
      this.container = container || document.getElementById('zone1');
      this.render();
      this.bindEvents();
      this.loadProjects();
      this.subscribe();
    },

    subscribe() {
      FS.subscribe('ui.mode', () => this.renderModeSelector());
      FS.subscribe('ui.layout', () => this.renderLayoutSelector());
      FS.subscribe('state.projects', projects => { this.projects = projects; this.renderProjectSelector(); });
      FS.subscribe('state.missions', missions => { this.missions = missions; this.renderMissionSelector(); });
    },

    render() {
      this.container.innerHTML = `
        <div class="fs-flex fs-flex-col fs-h-full fs-p-2" style="gap: var(--fs-space-3);">
          <!-- Product Identity -->
          <div class="fs-flex fs-flex-col fs-gap-1 fs-p-2 fs-border-subtle fs-rounded-md" style="background: var(--fs-surface-2);">
            <div class="fs-flex fs-items-center fs-gap-2">
              <div class="fs-flex fs-items-center fs-justify-center" style="width:28px;height:28px;background:linear-gradient(135deg,var(--fs-cyan),var(--fs-purple));border-radius:var(--fs-radius-sm);font-weight:700;color:var(--fs-text-inverse);font-size:12px;">FS</div>
              <div>
                <div class="fs-heading" style="font-size:var(--fs-text-base);">AI-FlowStation</div>
                <div class="fs-mono" style="font-size:var(--fs-text-xs);color:var(--fs-text-dim);">Flow Operations</div>
              </div>
            </div>
          </div>

          <!-- Project Selector -->
          <div class="fs-flex fs-flex-col fs-gap-1">
            <label class="fs-text-dim fs-mono" style="font-size:var(--fs-text-xs);text-transform:uppercase;letter-spacing:0.5px;">Project</label>
            <select id="projectSelect" class="fs-btn fs-btn-sm fs-w-full fs-bg-surface-2 fs-border" style="text-align:left;padding:var(--fs-space-2);font-family:inherit;">
              <option value="">Select project...</option>
            </select>
          </div>

          <!-- Mission Selector -->
          <div class="fs-flex fs-flex-col fs-gap-1">
            <label class="fs-text-dim fs-mono" style="font-size:var(--fs-text-xs);text-transform:uppercase;letter-spacing:0.5px;">Mission</label>
            <select id="missionSelect" class="fs-btn fs-btn-sm fs-w-full fs-bg-surface-2 fs-border" style="text-align:left;padding:var(--fs-space-2);font-family:inherit;">
              <option value="">Select mission...</option>
            </select>
          </div>

          <!-- Mode Selector -->
          <div class="fs-flex fs-flex-col fs-gap-1">
            <label class="fs-text-dim fs-mono" style="font-size:var(--fs-text-xs);text-transform:uppercase;letter-spacing:0.5px;">Operating Mode</label>
            <div class="fs-flex fs-flex-col fs-gap-1" id="modeButtons"></div>
          </div>

          <!-- Layout Selector -->
          <div class="fs-flex fs-flex-col fs-gap-1">
            <label class="fs-text-dim fs-mono" style="font-size:var(--fs-text-xs);text-transform:uppercase;letter-spacing:0.5px;">Workspace Layout</label>
            <div class="fs-flex fs-flex-col fs-gap-1" id="layoutButtons"></div>
          </div>

          <!-- Quick Actions -->
          <div class="fs-flex fs-flex-col fs-gap-1 fs-border-subtle fs-rounded-md fs-p-2" style="background: var(--fs-surface-2); margin-top: auto;">
            <label class="fs-text-dim fs-mono" style="font-size:var(--fs-text-xs);text-transform:uppercase;letter-spacing:0.5px;">Quick Actions</label>
            <div class="fs-flex fs-flex-col fs-gap-1">
              <button class="fs-btn fs-btn-sm fs-w-full fs-btn-primary" id="actionNewExecution">New Execution</button>
              <button class="fs-btn fs-btn-sm fs-w-full" id="actionRunDemo">Run Synthetic Demo</button>
              <button class="fs-btn fs-btn-sm fs-w-full" id="actionOpenFiles">File Explorer</button>
              <button class="fs-btn fs-btn-sm fs-w-full" id="actionOpenMemory">Memory Depot</button>
              <button class="fs-btn fs-btn-sm fs-w-full" id="actionProductOverview">Product Overview</button>
            </div>
          </div>

          <!-- Operator Identity -->
          <div class="fs-flex fs-items-center fs-gap-2 fs-p-2 fs-border-subtle fs-rounded-md" style="background: var(--fs-surface-2);">
            <div class="fs-flex fs-items-center fs-justify-center" style="width:24px;height:24px;background:var(--fs-cyan-dim);border-radius:50%;color:var(--fs-cyan);font-weight:600;font-size:var(--fs-text-xs);">OP</div>
            <div>
              <div class="fs-mono" style="font-size:var(--fs-text-sm);">Operator</div>
              <div class="fs-mono" style="font-size:var(--fs-text-xs);color:var(--fs-text-dim);">Session: active</div>
            </div>
          </div>
        </div>
      `;

      this.renderModeSelector();
      this.renderLayoutSelector();
      this.renderProjectSelector();
      this.renderMissionSelector();
    },

    renderModeSelector() {
      const container = document.getElementById('modeButtons');
      if (!container) return;
      const modes = [
        { id: 'live', label: 'LIVE', desc: 'Regular operations', icon: '◉' },
        { id: 'elegant', label: 'ELEGANT', desc: 'Presentation mode', icon: '◆' },
        { id: 'hypemode', label: 'HYPEMODE', desc: 'Emergency/Debug', icon: '▲' }
      ];
      container.innerHTML = modes.map(m => `
        <button class="fs-btn fs-btn-sm fs-w-full ${FS.state.ui.mode === m.id ? 'fs-btn-primary' : ''}"
                data-mode="${m.id}" title="${m.desc}" style="justify-content:space-between;">
          <span>${m.icon} ${m.label}</span>
          <span class="fs-text-dim fs-mono" style="font-size:var(--fs-text-xs);">${m.desc}</span>
        </button>
      `).join('');
    },

    renderLayoutSelector() {
      const container = document.getElementById('layoutButtons');
      if (!container) return;
      const layouts = [
        { id: 'hybrid', label: 'HYBRID', desc: 'Balanced workstation', icon: '⬜' },
        { id: 'cockpit', label: 'COCKPIT', desc: 'Operations-centered', icon: '⬛' },
        { id: 'modular', label: 'MODULAR', desc: 'Flexible panels', icon: '⬚' }
      ];
      container.innerHTML = layouts.map(l => `
        <button class="fs-btn fs-btn-sm fs-w-full ${FS.state.ui.layout === l.id ? 'fs-btn-primary' : ''}"
                data-layout="${l.id}" title="${l.desc}" style="justify-content:space-between;">
          <span>${l.icon} ${l.label}</span>
          <span class="fs-text-dim fs-mono" style="font-size:var(--fs-text-xs);">${l.desc}</span>
        </button>
      `).join('');
    },

    renderProjectSelector() {
      const select = document.getElementById('projectSelect');
      if (!select) return;
      const projects = this.projects.length ? this.projects : [
        { id: 'mexiflow-demo', name: 'MexiFLOW Demo', path: 'forge/active/mexiflow-demo' },
        { id: 'flowstation-core', name: 'FlowStation Core', path: 'src/' },
        { id: 'sovereign-peu', name: 'Sovereign PEU', path: '../Sovereign_PEU' }
      ];
      select.innerHTML = '<option value="">Select project...</option>' +
        projects.map(p => `<option value="${p.id}" ${this.currentProject === p.id ? 'selected' : ''}>${p.name}</option>`).join('');
    },

    renderMissionSelector() {
      const select = document.getElementById('missionSelect');
      if (!select) return;
      const missions = this.missions.length ? this.missions : [
        { id: 'r003-flow-ops', name: 'R-003 Flow Operations', project: 'mexiflow-demo' },
        { id: 'pump-monitoring', name: 'Pump Telemetry Monitoring', project: 'mexiflow-demo' },
        { id: 'pipeline-validation', name: 'Pipeline Validation', project: 'flowstation-core' }
      ];
      select.innerHTML = '<option value="">Select mission...</option>' +
        missions.filter(m => !this.currentProject || m.project === this.currentProject)
          .map(m => `<option value="${m.id}" ${this.currentMission === m.id ? 'selected' : ''}>${m.name}</option>`).join('');
    },

    bindEvents() {
      // Mode buttons
      this.container.addEventListener('click', e => {
        const modeBtn = e.target.closest('[data-mode]');
        if (modeBtn) { FS.setMode(modeBtn.dataset.mode); this.renderModeSelector(); return; }

        const layoutBtn = e.target.closest('[data-layout]');
        if (layoutBtn) { FS.setLayout(layoutBtn.dataset.layout); this.renderLayoutSelector(); return; }

        // Action buttons
        if (e.target.id === 'actionNewExecution') this.newExecution();
        if (e.target.id === 'actionRunDemo') this.runDemo();
        if (e.target.id === 'actionOpenFiles') this.openFiles();
        if (e.target.id === 'actionOpenMemory') this.openMemory();
        if (e.target.id === 'actionProductOverview') this.openProductOverview();
      });

      // Selectors
      this.container.addEventListener('change', e => {
        if (e.target.id === 'projectSelect') {
          this.currentProject = e.target.value || null;
          FS.setState('ui.currentProject', this.currentProject);
          this.renderMissionSelector();
        }
        if (e.target.id === 'missionSelect') {
          this.currentMission = e.target.value || null;
          FS.setState('ui.currentMission', this.currentMission);
        }
      });
    },

    async loadProjects() {
      try {
        // In real implementation, would fetch from API
        this.projects = [
          { id: 'mexiflow-demo', name: 'MexiFLOW Demo', path: 'forge/active/mexiflow-demo' },
          { id: 'flowstation-core', name: 'FlowStation Core', path: 'src/' }
        ];
        FS.emit('state.projects', this.projects);
      } catch(e) { console.error('Load projects failed:', e); }
    },

    newExecution() {
      const name = prompt('Execution name:');
      if (!name) return;
      const desc = prompt('Description:') || '';
      FS.api.createExecution(name, desc, 'operator')
        .then(result => {
          if (result?.execution_id) {
            FS.state.ui.activeExecution = result.execution_id;
            FS.emit('execution:created', result);
            alert(`Execution created: ${result.execution_id}`);
          }
        })
        .catch(e => alert('Failed: ' + e.message));
    },

    runDemo() {
      FS.emit('demo:run', { scenario: 'pump-monitoring' });
    },

    openFiles() {
      FS.emit('panel:open', { panel: 'fileExplorer' });
    },

    openMemory() {
      FS.emit('panel:open', { panel: 'memoryDepot' });
    },

    openProductOverview() {
      FS.emit('panel:open', { panel: 'productOverview' });
    }
  };

  window.CommandRail = CommandRail;
  FS.registerComponent('CommandRail', CommandRail);
})();