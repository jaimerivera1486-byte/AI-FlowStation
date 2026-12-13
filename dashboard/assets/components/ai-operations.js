/**
 * AI OPERATIONS — Zone 3
 * Shows AI orchestration layer: providers, agents, proposals, active operations
 */

(function() {
  'use strict';

  const FS = window.FlowStation;

  const AIOperations = {
    providers: [],
    agents: [],
    proposals: [],
    activeOperation: null,

    init(container) {
      this.container = container || document.getElementById('zone3');
      this.render();
      this.bindEvents();
      this.subscribe();
      this.loadProviders();
    },

    subscribe() {
      FS.subscribe('services.nativeAI', data => {
        if (data?.providers) this.providers = data.providers;
        this.renderProviders();
      });
      FS.subscribe('industrial.ai', data => {
        if (data?.analyses) this.agents = data.analyses;
        if (data?.responses) this.proposals = data.responses;
        this.renderAgents();
        this.renderProposals();
      });
    },

    render() {
      this.container.innerHTML = `
        <div class="fs-flex fs-flex-col fs-h-full" style="gap: var(--fs-space-3);">
          <!-- Provider Status -->
          <section class="fs-panel" style="flex: 0 0 auto;">
            <div class="fs-panel-header">
              <span class="fs-panel-title">AI Providers</span>
              <span class="fs-panel-source stub">STUB</span>
            </div>
            <div class="fs-panel-content" id="providersList"></div>
          </section>

          <!-- Active Operation -->
          <section class="fs-panel" style="flex: 0 0 auto; min-height: 120px;">
            <div class="fs-panel-header">
              <span class="fs-panel-title">Active Operation</span>
              <span class="fs-panel-source demo">SYNTHETIC</span>
            </div>
            <div class="fs-panel-content" id="activeOperation"></div>
          </section>

          <!-- Agent Assignments -->
          <section class="fs-panel" style="flex: 1; min-height: 0; display: flex; flex-direction: column;">
            <div class="fs-panel-header">
              <span class="fs-panel-title">Agent Assignments</span>
              <span class="fs-panel-source demo">SYNTHETIC</span>
            </div>
            <div class="fs-panel-content fs-flex-1 fs-overflow-y-auto" id="agentsList"></div>
          </section>

          <!-- Proposals / Output -->
          <section class="fs-panel" style="flex: 0 0 auto; min-height: 100px; max-height: 180px;">
            <div class="fs-panel-header">
              <span class="fs-panel-title">Proposals & Output</span>
              <span class="fs-panel-source demo">SYNTHETIC</span>
            </div>
            <div class="fs-panel-content fs-overflow-y-auto" id="proposalsList"></div>
          </section>
        </div>
      `;
      this.renderProviders();
      this.renderActiveOperation();
      this.renderAgents();
      this.renderProposals();
    },

    loadProviders() {
      // Simulated provider data matching native_ai architecture
      this.providers = [
        { name: 'llama.cpp', type: 'local', status: 'stub', models: ['llama-3-8b-q4', 'mistral-7b-q4', 'phi-3-mini-q4'], connected: false },
        { name: 'openai', type: 'external', status: 'stub', models: ['gpt-4o', 'gpt-4o-mini', 'gpt-3.5-turbo'], connected: false },
        { name: 'anthropic', type: 'external', status: 'stub', models: ['claude-3.5-sonnet', 'claude-3.5-haiku'], connected: false }
      ];
      FS.emit('services.nativeAI', { providers: this.providers });
    },

    renderProviders() {
      const el = document.getElementById('providersList');
      if (!el) return;

      el.innerHTML = this.providers.map(p => `
        <div class="fs-flex fs-items-center fs-justify-between fs-p-2 fs-rounded-sm fs-border-subtle" style="background: var(--fs-surface-3); margin-bottom: var(--fs-space-1);">
          <div class="fs-flex fs-items-center fs-gap-2">
            <span class="fs-status-dot ${p.connected ? 'completed' : 'stub'}"></span>
            <div>
              <div class="fs-flex fs-items-center fs-gap-1">
                <span class="fs-mono fs-text-sm" style="font-weight:600;">${p.name}</span>
                <span class="fs-badge ${p.type === 'local' ? 'info' : 'purple'} fs-mono" style="font-size:var(--fs-text-xs);">${p.type.toUpperCase()}</span>
              </div>
              <div class="fs-text-dim fs-mono" style="font-size:var(--fs-text-xs);">${p.models?.join(', ') || 'No models'}</div>
            </div>
          </div>
          <span class="fs-badge ${p.status === 'operational' ? 'ok' : 'stub'} fs-mono">${p.status.toUpperCase()}</span>
        </div>
      `).join('');

      // Add legend
      el.innerHTML += `
        <div class="fs-flex fs-flex-wrap fs-gap-1 fs-mt-2 fs-p-2 fs-rounded-sm" style="background: var(--fs-surface-1); font-size:var(--fs-text-xs);">
          <span class="fs-badge stub fs-mono">STUB = Simulated, no live inference</span>
          <span class="fs-badge info fs-mono">LOCAL = Runs on device</span>
          <span class="fs-badge purple fs-mono">EXTERNAL = API call</span>
        </div>
      `;
    },

    renderActiveOperation() {
      const el = document.getElementById('activeOperation');
      if (!el) return;

      const op = FS.state.pipeline.currentExecution;
      const demo = FS.state.demo;

      if (demo.running) {
        el.innerHTML = `
          <div class="fs-flex fs-flex-col fs-gap-2">
            <div class="fs-flex fs-items-center fs-gap-2 fs-p-2 fs-rounded-sm fs-border-amber" style="background: var(--fs-amber-dim);">
              <span class="fs-status-dot active"></span>
              <span class="fs-flex-1 fs-mono">Synthetic Demo: ${demo.scenario}</span>
            </div>
            <div class="fs-flex fs-gap-2" style="font-size:var(--fs-text-sm);">
              <div class="fs-flex fs-items-center fs-gap-1 fs-p-2 fs-rounded-sm fs-flex-1" style="background: var(--fs-surface-3);">
                <span class="fs-text-dim">Step:</span>
                <span class="fs-mono">${demo.step || 0}/9</span>
              </div>
              <div class="fs-flex fs-items-center fs-gap-1 fs-p-2 fs-rounded-sm fs-flex-1" style="background: var(--fs-surface-3);">
                <span class="fs-text-dim">Agent:</span>
                <span class="fs-mono">${demo.currentAgent || '—'}</span>
              </div>
            </div>
            <div class="fs-metric">
              <span class="fs-metric-label">Status</span>
              <span class="fs-metric-value warn">${demo.status || 'running'}</span>
            </div>
          </div>
        `;
      } else if (op) {
        el.innerHTML = `
          <div class="fs-flex fs-flex-col fs-gap-2">
            <div class="fs-flex fs-items-center fs-gap-2 fs-p-2 fs-rounded-sm fs-border-cyan" style="background: var(--fs-cyan-dim);">
              <span class="fs-status-dot ${op.overall_status === 'RUNNING' ? 'active' : 'completed'}"></span>
              <span class="fs-flex-1 fs-mono">${op.name}</span>
            </div>
            <div class="fs-flex fs-gap-2" style="font-size:var(--fs-text-sm);">
              <div class="fs-flex fs-items-center fs-gap-1 fs-p-2 fs-rounded-sm fs-flex-1" style="background: var(--fs-surface-3);">
                <span class="fs-text-dim">Phase:</span>
                <span class="fs-mono">${op.current_phase}</span>
              </div>
              <div class="fs-flex fs-items-center fs-gap-1 fs-p-2 fs-rounded-sm fs-flex-1" style="background: var(--fs-surface-3);">
                <span class="fs-text-dim">Progress:</span>
                <span class="fs-mono">${Math.round((op.progress || 0) * 100)}%</span>
              </div>
            </div>
          </div>
        `;
      } else {
        el.innerHTML = `
          <div class="fs-flex fs-flex-1 fs-items-center fs-justify-center fs-text-dim">
            No active AI operation. Start an execution or run the synthetic demo.
          </div>
        `;
      }
    },

    renderAgents() {
      const el = document.getElementById('agentsList');
      if (!el) return;

      const agents = [
        { id: 'reliability', name: 'Reliability Specialist', role: 'Asset health & degradation', status: 'idle' },
        { id: 'process', name: 'Process Specialist', role: 'Thermodynamic & flow analysis', status: 'idle' },
        { id: 'safety', name: 'Safety Specialist', role: 'Hazard & compliance', status: 'idle' },
        { id: 'environmental', name: 'Environmental Specialist', role: 'Emissions & regulatory', status: 'idle' },
        { id: 'instrumentation', name: 'Instrumentation Specialist', role: 'Sensor validation & calibration', status: 'idle' },
        { id: 'operations', name: 'Operations Specialist', role: 'Procedural & operational', status: 'idle' }
      ];

      // Update with demo state
      if (FS.state.demo.running && FS.state.demo.currentAgent) {
        const idx = agents.findIndex(a => a.id === FS.state.demo.currentAgent);
        if (idx >= 0) agents[idx].status = 'active';
      }

      el.innerHTML = agents.map(a => `
        <div class="fs-flex fs-items-start fs-gap-2 fs-p-2 fs-rounded-sm ${a.status === 'active' ? 'fs-border-cyan' : 'fs-border-subtle'}" style="background: var(--fs-surface-3); margin-bottom: var(--fs-space-1);">
          <span class="fs-status-dot ${a.status === 'active' ? 'active' : 'idle'}" style="margin-top: 4px; flex-shrink: 0;"></span>
          <div class="fs-flex-1 fs-min-w-0">
            <div class="fs-flex fs-items-center fs-gap-1">
              <span class="fs-mono fs-text-sm" style="font-weight:600;">${a.name}</span>
              <span class="fs-badge ${a.status === 'active' ? 'info' : 'stub'} fs-mono" style="font-size:var(--fs-text-xs);">${a.status.toUpperCase()}</span>
            </div>
            <div class="fs-text-dim" style="font-size:var(--fs-text-xs); margin-top: 2px;">${a.role}</div>
          </div>
        </div>
      `).join('');
    },

    renderProposals() {
      const el = document.getElementById('proposalsList');
      if (!el) return;

      const demo = FS.state.demo;

      if (demo.running && demo.proposal) {
        el.innerHTML = `
          <div class="fs-flex fs-flex-col fs-gap-2">
            <div class="fs-p-2 fs-rounded-sm fs-border-magenta" style="background: var(--fs-magenta-dim);">
              <div class="fs-flex fs-items-center fs-gap-2 fs-mb-1">
                <span class="fs-badge warn fs-mono">PROPOSAL</span>
                <span class="fs-mono">${demo.proposal.title}</span>
              </div>
              <div class="fs-text-dim" style="font-size:var(--fs-text-sm);">${demo.proposal.description}</div>
              <div class="fs-flex fs-gap-2 fs-mt-2">
                <button class="fs-btn fs-btn-sm fs-btn-primary" data-action="approve">Approve</button>
                <button class="fs-btn fs-btn-sm" data-action="reject">Reject</button>
                <button class="fs-btn fs-btn-sm" data-action="modify">Modify</button>
              </div>
            </div>
          </div>
        `;
      } else if (demo.running && demo.result) {
        el.innerHTML = `
          <div class="fs-flex fs-flex-col fs-gap-2">
            <div class="fs-p-2 fs-rounded-sm fs-border-green" style="background: var(--fs-green-dim);">
              <div class="fs-flex fs-items-center fs-gap-2 fs-mb-1">
                <span class="fs-badge ok fs-mono">RESULT</span>
                <span class="fs-mono">${demo.result.title}</span>
              </div>
              <div class="fs-text-dim" style="font-size:var(--fs-text-sm);">${demo.result.summary}</div>
              <div class="fs-flex fs-gap-2 fs-mt-2">
                <button class="fs-btn fs-btn-sm fs-btn-primary" data-action="acknowledge">Acknowledge</button>
                <button class="fs-btn fs-btn-sm" data-action="store">Store in Memory</button>
              </div>
            </div>
          </div>
        `;
      } else {
        el.innerHTML = `
          <div class="fs-flex fs-flex-1 fs-items-center fs-justify-center fs-text-dim">
            AI proposals appear here during active operations
          </div>
        `;
      }
    },

    bindEvents() {
      this.container.addEventListener('click', e => {
        const action = e.target.dataset.action;
        if (!action) return;
        FS.emit('demo:' + action);
      });
    }
  };

  window.AIOperations = AIOperations;
  FS.registerComponent('AIOperations', AIOperations);
})();