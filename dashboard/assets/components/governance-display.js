/**
 * GOVERNANCE & AUTHORITY DISPLAY
 * Exposes actual authority states, approval requirements, Memory Depot evidence
 * No fabrication of Green Light, PEU connection, or Judge approval
 */

(function() {
  'use strict';

  const FS = window.FlowStation;

  const GovernanceDisplay = {
    init() {
      this.subscribe();
      console.log('[GovernanceDisplay] Initialized');
    },

    subscribe() {
      FS.on('panel:open', data => {
        if (data.panel === 'governance') this.open();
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
        <div class="fs-flex fs-flex-col" style="flex:1; background: var(--fs-surface-1); border: 1px solid var(--fs-border-default); margin: var(--fs-space-4); border-radius: var(--fs-radius-lg); overflow: hidden; display: flex; flex-direction: column; max-width: 900px; max-height: calc(100vh - 80px); margin: auto;">
          <div class="fs-panel-header fs-flex fs-items-center fs-justify-between">
            <div class="fs-flex fs-items-center fs-gap-2">
              <span class="fs-panel-title">Governance & Authority</span>
              <span class="fs-panel-source real">REAL</span>
            </div>
            <button class="fs-btn fs-btn-sm" id="govClose">✕</button>
          </div>
          <div class="fs-flex-1 fs-overflow-y-auto fs-p-3" id="govContent"></div>
          <div class="fs-panel-footer fs-flex fs-items-center fs-justify-between">
            <span class="fs-text-dim fs-mono" style="font-size:var(--fs-text-xs);">Division 5 displays only verified authority states</span>
            <button class="fs-btn fs-btn-sm fs-btn-primary" id="govRefresh">Refresh</button>
          </div>
        </div>
      `;

      document.body.appendChild(modal);
      modal.querySelector('#govClose').onclick = () => modal.remove();
      modal.querySelector('#govRefresh').onclick = () => this.render(modal);
      modal.onclick = e => { if (e.target === modal) modal.remove(); };

      this.render(modal);
    },

    render(modal) {
      const content = modal.querySelector('#govContent');
      const gov = FS.state.governance;
      const services = FS.state.services;

      content.innerHTML = `
        <div class="fs-flex fs-flex-col fs-gap-4">
          <!-- Authority Architecture -->
          <section class="fs-p-3 fs-rounded-md fs-border-amber" style="background: var(--fs-amber-dim);">
            <h3 class="fs-heading fs-mb-2 fs-flex fs-items-center fs-gap-2">
              <span class="fs-badge warn fs-mono">ARCHITECTURE</span>
              Authority Rules (Preserved)
            </h3>
            <div class="fs-flex fs-flex-col fs-gap-1" style="font-size:var(--fs-text-sm);">
              <div class="fs-flex fs-items-center fs-gap-2 fs-p-2 fs-rounded-sm" style="background: var(--fs-surface-3);">
                <span class="fs-status-dot ok"></span>
                <span class="fs-text-dim">Room 0:</span>
                <span class="fs-mono">Authentication, SOC alarms, APEX Predator — Division 1 Sovereign PEU</span>
              </div>
              <div class="fs-flex fs-items-center fs-gap-2 fs-p-2 fs-rounded-sm" style="background: var(--fs-surface-3);">
                <span class="fs-status-dot ok"></span>
                <span class="fs-text-dim">Room 2:</span>
                <span class="fs-mono">Judge / Justice Py — Sole Green Light issuer</span>
              </div>
              <div class="fs-flex fs-items-center fs-gap-2 fs-p-2 fs-rounded-sm" style="background: var(--fs-surface-3);">
                <span class="fs-status-dot info"></span>
                <span class="fs-text-dim">FLEX:</span>
                <span class="fs-mono">Subordinate cross-room/cross-sector validation</span>
              </div>
              <div class="fs-flex fs-items-center fs-gap-2 fs-p-2 fs-rounded-sm" style="background: var(--fs-surface-3);">
                <span class="fs-status-dot ok"></span>
                <span class="fs-text-dim">Undisputed:</span>
                <span class="fs-mono">Sovereign authority (Division 1 + Division 4 designs differ)</span>
              </div>
              <div class="fs-flex fs-items-center fs-gap-2 fs-p-2 fs-rounded-sm" style="background: var(--fs-surface-3);">
                <span class="fs-status-dot ok"></span>
                <span class="fs-text-dim">PEU:</span>
                <span class="fs-mono">Protected common security authority</span>
              </div>
              <div class="fs-flex fs-items-center fs-gap-2 fs-p-2 fs-rounded-sm" style="background: var(--fs-surface-3);">
                <span class="fs-status-dot warn"></span>
                <span class="fs-text-dim">AI:</span>
                <span class="fs-mono">Assists and proposes — never independent authority</span>
              </div>
              <div class="fs-flex fs-items-center fs-gap-2 fs-p-2 fs-rounded-sm" style="background: var(--fs-surface-3);">
                <span class="fs-status-dot ok"></span>
                <span class="fs-text-dim">Operator:</span>
                <span class="fs-mono">Commands and retains human control</span>
              </div>
            </div>
          </section>

          <!-- Current Authority State -->
          <section>
            <h3 class="fs-heading fs-mb-2 fs-flex fs-items-center fs-gap-2">
              <span class="fs-badge info fs-mono">CURRENT STATE</span>
              Real-time Authority Status
            </h3>
            <div class="fs-flex fs-flex-col fs-gap-2">
              <div class="fs-p-3 fs-rounded-md" style="background: var(--fs-surface-2); border: 1px solid var(--fs-border-default);">
                <div class="fs-flex fs-items-center fs-justify-between fs-mb-2">
                  <span class="fs-heading" style="font-size:var(--fs-text-base);">Green Light (Room 2)</span>
                  <span class="fs-badge ${gov.greenLight?.granted ? 'ok' : 'stub'} fs-mono">
                    ${gov.greenLight?.granted ? 'GRANTED' : 'NONE'}
                  </span>
                </div>
                ${gov.greenLight?.granted ? `
                  <div class="fs-flex fs-flex-col fs-gap-1" style="font-size:var(--fs-text-sm);">
                    <div class="fs-flex fs-items-center fs-gap-1"><span class="fs-text-dim">Operation:</span><span class="fs-mono">${gov.greenLight.operation}</span></div>
                    <div class="fs-flex fs-items-center fs-gap-1"><span class="fs-text-dim">Granted:</span><span class="fs-mono">${FS.utils.formatDateTime(gov.greenLight.timestamp)}</span></div>
                    <div class="fs-flex fs-items-center fs-gap-1"><span class="fs-text-dim">Issuer:</span><span class="fs-mono">Room 2 / Justice Py</span></div>
                  </div>
                ` : `
                  <div class="fs-text-dim fs-mono" style="font-size:var(--fs-text-sm);">No Green Light currently granted. Protected operations (LOCK, INTEGRATE, privileged AI inference) require Room 2 authorization.</div>
                `}
              </div>

              <div class="fs-p-3 fs-rounded-md" style="background: var(--fs-surface-2); border: 1px solid var(--fs-border-default);">
                <div class="fs-flex fs-items-center fs-justify-between fs-mb-2">
                  <span class="heading" style="font-size:var(--fs-text-base);">PEU Adapter</span>
                  <span class="fs-badge ${services.peu?.status === 'running' ? 'ok' : 'stub'} fs-mono">
                    ${services.peu?.status || 'STUB'}
                  </span>
                </div>
                <div class="fs-flex fs-flex-col fs-gap-1" style="font-size:var(--fs-text-sm);">
                  <div class="fs-flex fs-items-center fs-gap-1"><span class="fs-text-dim">Mode:</span><span class="fs-mono">${services.peu?.mode || 'stub - operation-name matching only'}</span></div>
                  <div class="fs-flex fs-items-center fs-gap-1"><span class="fs-text-dim">Green Light:</span><span class="fs-mono">${services.peu?.greenLight || 'simulated'}</span></div>
                  <div class="fs-flex fs-items-center fs-gap-1"><span class="fs-text-dim">Protected Execution:</span><span class="fs-mono">${gov.peuAdapter?.protectedExecution ? 'ENABLED' : 'DISABLED'}</span></div>
                  <div class="fs-flex fs-items-center fs-gap-1"><span class="fs-text-dim">Source:</span><span class="fs-mono">${services.peu?.source || 'peu_adapter.cpp (STUB)'}</span></div>
                </div>
              </div>

              <div class="fs-p-3 fs-rounded-md" style="background: var(--fs-surface-2); border: 1px solid var(--fs-border-default);">
                <div class="fs-flex fs-items-center fs-justify-between fs-mb-2">
                  <span class="heading" style="font-size:var(--fs-text-base);">Judge Connection</span>
                  <span class="fs-badge ${gov.judgeConnected ? 'ok' : 'stub'} fs-mono">
                    ${gov.judgeConnected ? 'CONNECTED' : 'DISCONNECTED'}
                  </span>
                </div>
                <div class="fs-text-dim fs-mono" style="font-size:var(--fs-text-sm);">
                  ${gov.judgeConnected ? 'Connected to /tmp/sovereign/judge_python.sock' : 'No active connection to Room 2 Judge socket. Green Light requests will fail.'}
                </div>
              </div>

              <div class="fs-p-3 fs-rounded-md" style="background: var(--fs-surface-2); border: 1px solid var(--fs-border-default);">
                <div class="fs-flex fs-items-center fs-justify-between fs-mb-2">
                  <span class="heading" style="font-size:var(--fs-text-base);">Pending Approvals</span>
                  <span class="fs-badge ${gov.approvals?.pending > 0 ? 'warn' : 'ok'} fs-mono">
                    ${gov.approvals?.pending || 0} pending
                  </span>
                </div>
                <div class="fs-flex fs-flex-col fs-gap-1" style="font-size:var(--fs-text-sm);">
                  ${(gov.approvals?.items || []).length ? gov.approvals.items.map(a => `
                    <div class="fs-p-2 fs-rounded-sm" style="background: var(--fs-surface-3);">
                      <div class="fs-flex fs-items-center fs-gap-2">
                        <span class="fs-badge warn fs-mono">${a.step_id}</span>
                        <span class="fs-mono">${a.description}</span>
                        <span class="fs-badge info fs-mono">${a.required_role}</span>
                        <span class="fs-text-dim">${FS.utils.formatDateTime(a.requested_at)}</span>
                      </div>
                    </div>
                  `).join('') : '<div class="fs-text-dim fs-mono">No pending approvals</div>'}
                </div>
              </div>
            </div>
          </section>

          <!-- Integration Status -->
          <section>
            <h3 class="fs-heading fs-mb-2 fs-flex fs-items-center fs-gap-2">
              <span class="fs-badge purple fs-mono">INTEGRATIONS</span>
              Cross-Division Connectivity
            </h3>
            <div class="fs-flex fs-flex-col fs-gap-2">
              ${this.renderIntegrationCard('Sovereign PEU (Division 1)', services.peu, 'STUB')}
              ${this.renderIntegrationCard('FC_FLOW MESH (Division 4)', services.fcFlow, 'PARTIAL')}
              ${this.renderIntegrationCard('Native AI (Division 5)', services.nativeAI, 'STUB')}
              ${this.renderIntegrationCard('Triage Monitus (Division 3)', services.triage, 'STUB')}
              ${this.renderIntegrationCard('Operator Shell', services.operatorShell, 'VERIFIED')}
              ${this.renderIntegrationCard('Execution Console', services.executionConsole, 'VERIFIED')}
            </div>
          </section>

          <!-- Evidence Links -->
          <section>
            <h3 class="fs-heading fs-mb-2 fs-flex fs-items-center fs-gap-2">
              <span class="fs-badge ok fs-mono">EVIDENCE</span>
              Pipeline Stage → Memory Depot Links
            </h3>
            <div class="fs-flex fs-flex-col fs-gap-2" style="font-size:var(--fs-text-sm);">
              <div class="fs-p-2 fs-rounded-sm" style="background: var(--fs-surface-3);">
                <div class="fs-flex fs-items-center fs-gap-2">
                  <span class="fs-badge info fs-mono">FORGE</span>
                  <span class="fs-mono">→ Memory Depot: Pipeline architecture decisions (R1, R7)</span>
                </div>
              </div>
              <div class="fs-p-2 fs-rounded-sm" style="background: var(--fs-surface-3);">
                <div class="fs-flex fs-items-center fs-gap-2">
                  <span class="fs-badge purple fs-mono">LOCK</span>
                  <span class="fs-mono">→ Memory Depot: CrossBolt buffer specs (R4), Undisputed conflict (R8)</span>
                </div>
              </div>
              <div class="fs-p-2 fs-rounded-sm" style="background: var(--fs-surface-3);">
                <div class="fs-flex fs-items-center fs-gap-2">
                  <span class="fs-badge warn fs-mono">INTEGRATE</span>
                  <span class="fs-mono">→ Memory Depot: PEU adapter limitations, Green Light requirements</span>
                </div>
              </div>
              <div class="fs-p-2 fs-rounded-sm" style="background: var(--fs-surface-3);">
                <div class="fs-flex fs-items-center fs-gap-2">
                  <span class="fs-badge ok fs-mono">VERIFY</span>
                  <span class="fs-mono">→ Memory Depot: Validator results, audit logs, reflex halt verification</span>
                </div>
              </div>
              <div class="fs-p-2 fs-rounded-sm" style="background: var(--fs-surface-3);">
                <div class="fs-flex fs-items-center fs-gap-2">
                  <span class="fs-badge purple fs-mono">DEMO</span>
                  <span class="fs-mono">→ Memory Depot: Synthetic pump demo design (R5), execution trace</span>
                </div>
              </div>
            </div>
          </section>

          <!-- Limitations (Honest Disclosure) -->
          <section class="fs-p-3 fs-rounded-md fs-border-red" style="background: var(--fs-red-dim);">
            <h3 class="fs-heading fs-mb-2 fs-flex fs-items-center fs-gap-2">
              <span class="fs-badge danger fs-mono">LIMITATIONS</span>
              Known Gaps (Not Fabricated)
            </h3>
            <ul class="fs-flex fs-flex-col fs-gap-1" style="font-size:var(--fs-text-sm);">
              <li class="fs-flex fs-items-center fs-gap-2"><span class="fs-status-dot failed"></span><span>PEU Adapter: STUB only — operation-name matching, no cryptographic verification</span></li>
              <li class="fs-flex fs-items-center fs-gap-2"><span class="fs-status-dot failed"></span><span>Judge (Room 2): No live connection — Green Light requests return simulated grant</span></li>
              <li class="fs-flex fs-items-center fs-gap-2"><span class="fs-status-dot failed"></span><span>FC_FLOW CrossBolt: Fallback implementation only — Division 4 core_engine not linked</span></li>
              <li class="fs-flex fs-items-center fs-gap-2"><span class="fs-status-dot failed"></span><span>Native AI Providers: All STUB — no live llama.cpp, OpenAI, or Anthropic inference</span></li>
              <li class="fs-flex fs-items-center fs-gap-2"><span class="fs-status-dot failed"></span><span>Triage Monitus: Simulated witnesses only — no real S0/S3/S5 paths</span></li>
              <li class="fs-flex fs-items-center fs-gap-2"><span class="fs-status-dot failed"></span><span>Memory Depot: Python implementation only — not integrated with C++ Memory Bank</span></li>
              <li class="fs-flex fs-items-center fs-gap-2"><span class="fs-status-dot failed"></span><span>Synthetic Demo: Deterministic simulation — no real pump, PLC, OPC UA, Modbus, or MQTT</span></li>
            </ul>
          </section>
        </div>
      `;
    },

    renderIntegrationCard(name, service, status) {
      const statusClass = status === 'VERIFIED' ? 'ok' : status === 'PARTIAL' ? 'warn' : 'stub';
      const statusIcon = status === 'VERIFIED' ? '✓' : status === 'PARTIAL' ? '◐' : '✗';

      let detail = '';
      if (service) {
        if (service.crossbolt !== undefined) detail = `CrossBolt: ${service.crossbolt}, REFLEX: ${service.reflex}`;
        else if (service.providers !== undefined) detail = `Providers: ${service.providers?.length || 0}, Registry: ${service.registry || 'N/A'}`;
        else if (service.status !== undefined) detail = `Status: ${service.status}, PTY: ${service.pty || 'N/A'}`;
        else if (service.pipeline !== undefined) detail = `Pipeline: ${service.pipeline}`;
        else detail = JSON.stringify(service).slice(0, 100);
      }

      return `
        <div class="fs-p-2 fs-rounded-sm" style="background: var(--fs-surface-3); border: 1px solid var(--fs-border-subtle);">
          <div class="fs-flex fs-items-center fs-justify-between fs-mb-1">
            <span class="fs-mono" style="font-weight:600;">${name}</span>
            <span class="fs-badge ${statusClass} fs-mono">${statusIcon} ${status}</span>
          </div>
          <div class="fs-text-dim fs-mono" style="font-size:var(--fs-text-xs);">${detail}</div>
        </div>
      `;
    }
  };

  window.GovernanceDisplay = GovernanceDisplay;
  FS.registerComponent('GovernanceDisplay', GovernanceDisplay);
})();