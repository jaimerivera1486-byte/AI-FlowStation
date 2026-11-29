/**
 * PRODUCT OVERVIEW — Market Presentation Layer
 * Professional capability-status presentation for technical audience
 */

(function() {
  'use strict';

  const FS = window.FlowStation;

  const ProductOverview = {
    init() {
      this.subscribe();
      console.log('[ProductOverview] Initialized');
    },

    subscribe() {
      FS.on('panel:open', data => {
        if (data.panel === 'productOverview') this.open();
      });
    },

    open() {
      const modal = document.createElement('div');
      modal.className = 'fs-modal-overlay';
      modal.style.cssText = `
        position: fixed; top: 0; left: 0; right: 0; bottom: 0;
        background: rgba(0,0,0,0.8); z-index: ${FS.zIndex.modal || 1000};
        display: flex; flex-direction: column;
      `;
      modal.innerHTML = `
        <div class="fs-flex fs-flex-col" style="flex:1; background: var(--fs-surface-1); border: 1px solid var(--fs-border-default); margin: var(--fs-space-4); border-radius: var(--fs-radius-lg); overflow: hidden; display: flex; flex-direction: column; max-width: 1000px; max-height: calc(100vh - 80px); margin: auto;">
          <div class="fs-panel-header fs-flex fs-items-center fs-justify-between">
            <div class="fs-flex fs-items-center fs-gap-2">
              <span class="fs-panel-title">AI-FlowStation — Product Overview</span>
              <span class="fs-panel-source real">REAL</span>
            </div>
            <button class="fs-btn fs-btn-sm" id="poClose">✕</button>
          </div>
          <div class="fs-flex-1 fs-overflow-y-auto fs-p-3" id="poContent"></div>
          <div class="fs-panel-footer fs-flex fs-items-center fs-justify-between">
            <span class="fs-text-dim fs-mono" style="font-size:var(--fs-text-xs);">Branch: mission/001-foundation | Commit: e6196cc | Build: CMake Release</span>
            <span class="fs-badge warn fs-mono" style="font-size:var(--fs-text-xs);">Ambitious but Credible</span>
          </div>
        </div>
      `;

      document.body.appendChild(modal);
      modal.querySelector('#poClose').onclick = () => modal.remove();
      modal.onclick = e => { if (e.target === modal) modal.remove(); };

      this.render(modal);
    },

    render(modal) {
      const content = modal.querySelector('#poContent');

      content.innerHTML = `
        <div class="fs-flex fs-flex-col fs-gap-6">
          <!-- Hero -->
          <section class="fs-flex fs-flex-col fs-gap-3 fs-text-center fs-p-4" style="background: linear-gradient(180deg, var(--fs-surface-2), var(--fs-surface-1)); border: 1px solid var(--fs-border-subtle); border-radius: var(--fs-radius-lg);">
            <div class="fs-flex fs-items-center fs-justify-center fs-gap-3">
              <div style="width:64px;height:64px;background:linear-gradient(135deg,var(--fs-cyan),var(--fs-purple));border-radius:var(--fs-radius-lg);display:flex;align-items:center;justify-content:center;font-weight:700;color:var(--fs-text-inverse);font-size:24px;">FS</div>
              <div>
                <h1 class="fs-heading" style="font-size:var(--fs-text-3xl);background:linear-gradient(90deg,var(--fs-cyan),var(--fs-purple));-webkit-background-clip:text;-webkit-text-fill-color:transparent;">AI-FlowStation</h1>
                <p class="fs-text-dim" style="font-size:var(--fs-text-lg);margin-top:4px;">Governed AI Development & Orchestration Workstation</p>
              </div>
            </div>
            <p class="fs-text-secondary" style="max-width:700px;margin:0 auto;">AI assists. The operator commands. A coordinated development environment with modular workflow, traceable operations, and governed execution — not another AI chat interface.</p>
          </section>

          <!-- What It Is / Is Not -->
          <section>
            <h2 class="fs-heading fs-mb-3 fs-flex fs-items-center fs-gap-2">
              <span class="fs-badge info fs-mono">WHAT IT IS</span>
              Identity & Boundaries
            </h2>
            <div class="fs-grid fs-grid-cols-2 fs-gap-3" style="font-size:var(--fs-text-sm);">
              <div class="fs-p-3 fs-rounded-md fs-border-green" style="background: var(--fs-green-dim);">
                <h4 class="fs-heading fs-mb-2 fs-flex fs-items-center fs-gap-1"><span class="fs-status-dot ok"></span>IS</h4>
                <ul class="fs-flex fs-flex-col fs-gap-1" style="margin-left:20px;">
                  <li>Autonomous development environment</li>
                  <li>Governed workflow (FORGE→LOCK→SPLIT→SORT→INTEGRATE→VERIFY)</li>
                  <li>Coordinated AI assistance with operator authority</li>
                  <li>Modular, traceable operations</li>
                  <li>Industrial-grade operator interface</li>
                  <li>Real PTY terminal, IPC, file explorer</li>
                </ul>
              </div>
              <div class="fs-p-3 fs-rounded-md fs-border-red" style="background: var(--fs-red-dim);">
                <h4 class="fs-heading fs-mb-2 fs-flex fs-items-center fs-gap-1"><span class="fs-status-dot failed"></span>IS NOT</h4>
                <ul class="fs-flex fs-flex-col fs-gap-1" style="margin-left:20px;">
                  <li>Generic chatbot or LLM wrapper</li>
                  <li>Reskinned VS Code clone</li>
                  <li>Generic SaaS admin dashboard</li>
                  <li>Fake SCADA system</li>
                  <li>Unrestricted autonomous agent</li>
                  <li>Marketing-only mockup</li>
                </ul>
              </div>
            </div>
          </section>

          <!-- Core Differentiators -->
          <section>
            <h2 class="fs-heading fs-mb-3 fs-flex fs-items-center fs-gap-2">
              <span class="fs-badge purple fs-mono">DIFFERENTIATORS</span>
              Why AI-FlowStation Is Different
            </h2>
            <div class="fs-flex fs-flex-col fs-gap-2">
              ${this.renderDifferentiator('Coordinated AI Assistance', 'Multiple specialist agents (reliability, process, safety, environmental, instrumentation, operations) with challenge-phase consensus, routed by orchestrator.', 'IMPLEMENTED, NOT YET FULLY VALIDATED')}
              ${this.renderDifferentiator('Modular Development Workflow', 'FORGE→LOCK→SPLIT→SORT→INTEGRATE→VERIFY pipeline with explicit phases, prerequisites, approvals, and validations.', 'IMPLEMENTED AND TESTED')}
              ${this.renderDifferentiator('Traceable Operations', 'Execution console with audit log, validation results, approval chain, and Memory Depot evidence links.', 'IMPLEMENTED AND TESTED')}
              ${this.renderDifferentiator('Operator Authority', 'AI proposes, operator commands. Green Light from Room 2 required for privileged operations. Fail-closed PEU integration.', 'IMPLEMENTED AND TESTED')}
              ${this.renderDifferentiator('Governed Execution', 'PEU adapter, FC_FLOW CrossBolt/REFLEX, Triage witnesses — all with explicit STUB/REAL labeling.', 'INTEGRATION IN PROGRESS')}
              ${this.renderDifferentiator('Industrial Operator Interface', 'Three modes (LIVE/ELEGANT/HYPEMODE), three layouts (HYBRID/COCKPIT/MODULAR), five-zone workspace.', 'IMPLEMENTED AND TESTED')}
            </div>
          </section>

          <!-- Architecture Overview -->
          <section>
            <h2 class="fs-heading fs-mb-3 fs-flex fs-items-center fs-gap-2">
              <span class="fs-badge info fs-mono">ARCHITECTURE</span>
              Division 5 in the Ecosystem
            </h2>
            <div class="fs-flex fs-flex-col fs-gap-2">
              ${this.renderArchRow('AI-FlowStation (Division 5)', 'Development & AI orchestration environment', 'IMPLEMENTED AND TESTED', 'This repository')}
              ${this.renderArchRow('MexiFLOW Industrial', 'Separate industrial application (GitLab Project B)', 'INTEGRATION IN PROGRESS', 'External product')}
              ${this.renderArchRow('FC_FLOW MESH (Division 4)', 'Governed orchestration/security backbone — CrossBolt, REFLEX, BlackSeal, Censor', 'PARTIAL (fallback only)', 'Cross-division adapter')}
              ${this.renderArchRow('Sovereign PEU (Division 1)', 'Protected common root security authority — Room 0, Room 2, Undisputed, FLEX', 'ADAPTER ONLY (STUB)', 'Division 1 authoritative')}
              ${this.renderArchRow('Triage Monitus (Division 3)', 'Witness engine S0/S3/S5 — HMAC/SHA256 verification paths', 'STUB', 'Division 3 integration')}
            </div>
          </section>

          <!-- Capability Classification -->
          <section>
            <h2 class="fs-heading fs-mb-3 fs-flex fs-items-center fs-gap-2">
              <span class="fs-badge warn fs-mono">CAPABILITIES</span>
              Honest Classification
            </h2>
            <div class="fs-flex fs-flex-col fs-gap-2">
              ${this.renderCapability('C++ Core Libraries (11)', 'PEU, FC_FLOW, Native AI, Operator Shell, Execution Console, Triage, Operator Auth, Memory Bank, AI Access Control, Pipeline Auth, Integration', 'IMPLEMENTED AND TESTED', 'ok')}
              ${this.renderCapability('Test Suites (15)', 'All 15 test executables built and passing', 'IMPLEMENTED AND TESTED', 'ok')}
              ${this.renderCapability('Operator Shell (PTY + IPC)', 'Real forkpty, Unix socket IPC, session ownership, reconnect, 32 concurrent sessions', 'IMPLEMENTED AND TESTED', 'ok')}
              ${this.renderCapability('Execution Console Pipeline', '6-phase pipeline, approvals, validations, audit log, room assignment', 'IMPLEMENTED AND TESTED', 'ok')}
              ${this.renderCapability('Memory Bank (WP2)', 'SQLite + XChaCha20-Poly1305 + Argon2id, trusted/untrusted separation', 'IMPLEMENTED AND TESTED', 'ok')}
              ${this.renderCapability('Native AI Architecture', 'Provider abstraction, model registry, inference engine, compute detection', 'IMPLEMENTED, NOT YET FULLY VALIDATED', 'warn')}
              ${this.renderCapability('Live Model Inference', 'llama.cpp, OpenAI, Anthropic providers — all STUB/simulated', 'INTEGRATION IN PROGRESS', 'stub')}
              ${this.renderCapability('PEU Cryptographic Operations', 'Real operations delegate to Division 1; adapter is STUB', 'INTEGRATION IN PROGRESS', 'stub')}
              ${this.renderCapability('FC_FLOW CrossBolt/REFLEX', 'Fallback implementation only; Div 4 core_engine not linked', 'INTEGRATION IN PROGRESS', 'stub')}
              ${this.renderCapability('Synthetic Pump Demo', '9-step deterministic simulation with explicit SYNTHETIC labels', 'IMPLEMENTED AND TESTED', 'ok')}
              ${this.renderCapability('Web Dashboard (Flow Operations)', 'Five-zone workspace, three modes/layouts, pipeline visualizer, file explorer', 'IMPLEMENTED AND TESTED', 'ok')}
              ${this.renderCapability('Production Certifications', 'None — development platform only', 'PLANNED', 'stub')}
              ${this.renderCapability('Commercial Deployments', 'None — pre-product', 'PLANNED', 'stub')}
              ${this.renderCapability('Validated Vendor Integrations', 'None — OPC UA, Modbus, MQTT not implemented', 'PLANNED', 'stub')}
            </div>
          </section>

          <!-- Visual Identity -->
          <section>
            <h2 class="fs-heading fs-mb-3 fs-flex fs-items-center fs-gap-2">
              <span class="fs-badge purple fs-mono">VISUAL IDENTITY</span>
              Industrial Command Center Aesthetic
            </h2>
            <div class="fs-grid fs-grid-cols-2 fs-gap-3" style="font-size:var(--fs-text-sm);">
              <div class="fs-p-3 fs-rounded-md" style="background: var(--fs-surface-2); border: 1px solid var(--fs-border-default);">
                <h4 class="fs-heading fs-mb-2">Primary Surfaces</h4>
                <div class="fs-flex fs-flex-wrap fs-gap-1">
                  <span class="fs-badge" style="background:#05070a;color:#00d4aa;border:1px solid #00d4aa;">Obsidian #05070a</span>
                  <span class="fs-badge" style="background:#0a0e14;color:#00d4aa;border:1px solid #00d4aa;">Graphite #0a0e14</span>
                  <span class="fs-badge" style="background:#111820;color:#00d4aa;border:1px solid #00d4aa;">Deep Navy #111820</span>
                  <span class="fs-badge" style="background:#2a3444;color:#00d4aa;border:1px solid #00d4aa;">Metallic #2a3444</span>
                </div>
              </div>
              <div class="fs-p-3 fs-rounded-md" style="background: var(--fs-surface-2); border: 1px solid var(--fs-border-default);">
                <h4 class="fs-heading fs-mb-2">Semantic Accents</h4>
                <div class="fs-flex fs-flex-wrap fs-gap-1">
                  <span class="fs-badge info">Cyan → Active Info</span>
                  <span class="fs-badge warn">Amber → Execution</span>
                  <span class="fs-badge ok">Green → Validated</span>
                  <span class="fs-badge" style="background:#f472b622;color:#f472b6;border:1px solid #f472b6;">Magenta → Detection</span>
                  <span class="fs-badge purple">Purple → Intelligence</span>
                  <span class="fs-badge danger">Red → Critical</span>
                </div>
              </div>
              <div class="fs-p-3 fs-rounded-md" style="background: var(--fs-surface-2); border: 1px solid var(--fs-border-default);">
                <h4 class="fs-heading fs-mb-2">Typography</h4>
                <ul class="fs-flex fs-flex-col fs-gap-1" style="margin-left:20px;">
                  <li>Headings: Space Grotesk / IBM Plex Sans</li>
                  <li>UI: IBM Plex Sans / Inter</li>
                  <li>Code/Telemetry: JetBrains Mono / Fira Code</li>
                  <li>Base: 13px, responsive on Android</li>
                </ul>
              </div>
              <div class="fs-p-3 fs-rounded-md" style="background: var(--fs-surface-2); border: 1px solid var(--fs-border-default);">
                <h4 class="fs-heading fs-mb-2">Modes</h4>
                <ul class="fs-flex fs-flex-col fs-gap-1" style="margin-left:20px;">
                  <li>LIVE — Calm everyday operations</li>
                  <li>ELEGANT — Presentations, partner reviews</li>
                  <li>HYPEMODE — Dense debug/emergency</li>
                </ul>
              </div>
            </div>
          </section>

          <!-- Footer -->
          <section class="fs-p-4 fs-rounded-md fs-border-subtle" style="background: var(--fs-surface-2);">
            <h3 class="fs-heading fs-mb-2">Product Boundaries (Clear)</h3>
            <div class="fs-grid fs-grid-cols-2 fs-gap-3" style="font-size:var(--fs-text-sm);">
              <div>
                <h4 class="fs-heading fs-mb-1 fs-text-cyan">AI-FlowStation</h4>
                <p class="fs-text-dim">Development & AI orchestration environment. This repository.</p>
              </div>
              <div>
                <h4 class="fs-heading fs-mb-1 fs-text-amber">MexiFLOW Industrial</h4>
                <p class="fs-text-dim">Separate industrial application. GitLab Project B. Not a module.</p>
              </div>
              <div>
                <h4 class="fs-heading fs-mb-1 fs-text-green">FC_FLOW MESH</h4>
                <p class="fs-text-dim">Governed orchestration/security backbone. Division 4.</p>
              </div>
              <div>
                <h4 class="fs-heading fs-mb-1 fs-text-purple">Sovereign PEU</h4>
                <p class="fs-text-dim">Protected common root security authority. Division 1.</p>
              </div>
            </div>
            <div class="fs-mt-3 fs-p-3 fs-rounded-md fs-border-amber" style="background: var(--fs-amber-dim);">
              <p class="fs-text-amber fs-mono" style="font-size:var(--fs-text-sm);"><strong>No fabricated operational status.</strong> No fake Green Light, no simulated PEU connection, no claimed production deployments. Ambition with credibility.</p>
            </div>
          </section>
        </div>
      `;
    },

    renderDifferentiator(title, desc, status) {
      const statusClass = status === 'IMPLEMENTED AND TESTED' ? 'ok' : status === 'IMPLEMENTED, NOT YET FULLY VALIDATED' ? 'warn' : 'stub';
      return `
        <div class="fs-p-3 fs-rounded-md" style="background: var(--fs-surface-2); border: 1px solid var(--fs-border-default);">
          <div class="fs-flex fs-items-start fs-gap-3">
            <span class="fs-badge ${statusClass} fs-mono" style="font-size:var(--fs-text-xs); flex-shrink:0;">${status}</span>
            <div class="fs-flex-1">
              <h4 class="fs-heading fs-mb-1">${title}</h4>
              <p class="fs-text-secondary" style="font-size:var(--fs-text-sm);">${desc}</p>
            </div>
          </div>
        </div>
      `;
    },

    renderArchRow(name, desc, status, source) {
      const statusClass = status === 'IMPLEMENTED AND TESTED' ? 'ok' : status === 'PARTIAL (fallback only)' ? 'warn' : 'stub';
      return `
        <div class="fs-p-3 fs-rounded-md" style="background: var(--fs-surface-2); border: 1px solid var(--fs-border-default);">
          <div class="fs-flex fs-items-center fs-justify-between fs-mb-1">
            <span class="fs-heading" style="font-size:var(--fs-text-base);">${name}</span>
            <span class="fs-badge ${statusClass} fs-mono">${status}</span>
          </div>
          <p class="fs-text-secondary" style="font-size:var(--fs-text-sm);">${desc}</p>
          <p class="fs-text-dim fs-mono" style="font-size:var(--fs-text-xs); margin-top:4px;">Source: ${source}</p>
        </div>
      `;
    },

    renderCapability(name, desc, status, statusType) {
      const statusClass = statusType === 'ok' ? 'ok' : statusType === 'warn' ? 'warn' : 'stub';
      const statusIcon = statusType === 'ok' ? '✓' : statusType === 'warn' ? '◐' : '✗';
      return `
        <div class="fs-p-3 fs-rounded-md" style="background: var(--fs-surface-2); border: 1px solid var(--fs-border-default);">
          <div class="fs-flex fs-items-center fs-justify-between fs-mb-1">
            <span class="fs-heading" style="font-size:var(--fs-text-base);">${name}</span>
            <span class="fs-badge ${statusClass} fs-mono">${statusIcon} ${status}</span>
          </div>
          <p class="fs-text-secondary" style="font-size:var(--fs-text-sm);">${desc}</p>
        </div>
      `;
    }
  };

  window.ProductOverview = ProductOverview;
  FS.registerComponent('ProductOverview', ProductOverview);
})();