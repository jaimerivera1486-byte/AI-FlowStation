/**
 * AUTHORITY & STATUS STRIP — Zone 5
 * Persistent status area with governance, approvals, validation, connectivity
 */

(function() {
  'use strict';

  const FS = window.FlowStation;

  const AuthorityStrip = {
    init(container) {
      this.container = container || document.getElementById('zone5');
      this.render();
      this.subscribe();
      this.startClock();
    },

    subscribe() {
      FS.subscribe('governance.judgeConnected', v => this.updateJudgeStatus(v));
      FS.subscribe('governance.greenLight', v => this.updateGreenLight(v));
      FS.subscribe('governance.approvals', v => this.updateApprovals(v));
      FS.subscribe('governance.peuAdapter', v => this.updatePEU(v));
      FS.subscribe('services.peu', v => this.updatePEU(v));
      FS.subscribe('services.nativeAI', v => this.updateAIConnectivity(v));
      FS.subscribe('runtime.pipeline', v => this.updatePipelineStatus(v));
    },

    render() {
      this.container.innerHTML = `
        <div class="fs-flex fs-items-center fs-justify-between fs-w-full fs-flex-wrap fs-gap-2">
          <!-- Left: Application Status -->
          <div class="fs-flex fs-items-center fs-gap-3" id="appStatus">
            <span class="fs-badge info fs-mono">AI-FlowStation</span>
            <span class="fs-badge ok fs-mono" id="appStatusBadge">OPERATIONAL</span>
            <span class="fs-text-dim fs-mono" id="projectBadge">No project</span>
            <span class="fs-text-dim fs-mono" id="sessionBadge">Session: active</span>
          </div>

          <!-- Center: Governance Status -->
          <div class="fs-flex fs-items-center fs-gap-2" id="governanceStatus">
            <div class="fs-flex fs-items-center fs-gap-1 fs-p-1 fs-rounded-sm" style="background: var(--fs-surface-2); border: 1px solid var(--fs-border-subtle);">
              <span class="fs-text-dim fs-mono" style="font-size:var(--fs-text-xs);">GOVERNANCE</span>
              <span class="fs-status-dot" id="judgeDot"></span>
              <span class="fs-text-dim fs-mono" style="font-size:var(--fs-text-xs);" id="judgeLabel">Judge: Disconnected</span>
              <span class="fs-status-dot" id="greenLightDot"></span>
              <span class="fs-text-dim fs-mono" style="font-size:var(--fs-text-xs);" id="greenLightLabel">Green Light: None</span>
              <span class="fs-status-dot" id="peuDot"></span>
              <span class="fs-text-dim fs-mono" style="font-size:var(--fs-text-xs);" id="peuLabel">PEU: STUB</span>
            </div>
            <div class="fs-flex fs-items-center fs-gap-1 fs-p-1 fs-rounded-sm" style="background: var(--fs-surface-2); border: 1px solid var(--fs-border-subtle);">
              <span class="fs-text-dim fs-mono" style="font-size:var(--fs-text-xs);">APPROVALS</span>
              <span class="fs-badge warn fs-mono" style="font-size:var(--fs-text-xs);" id="approvalsCount">0 pending</span>
            </div>
            <div class="fs-flex fs-items-center fs-gap-1 fs-p-1 fs-rounded-sm" style="background: var(--fs-surface-2); border: 1px solid var(--fs-border-subtle);">
              <span class="fs-text-dim fs-mono" style="font-size:var(--fs-text-xs);">VALIDATION</span>
              <span class="fs-badge ok fs-mono" style="font-size:var(--fs-text-xs);" id="validationStatus">Ready</span>
            </div>
          </div>

          <!-- Right: Connectivity & Operator Authority -->
          <div class="fs-flex fs-items-center fs-gap-3" id="connectivityStatus">
            <div class="fs-flex fs-items-center fs-gap-1 fs-p-1 fs-rounded-sm" style="background: var(--fs-surface-2); border: 1px solid var(--fs-border-subtle);">
              <span class="fs-status-dot" id="aiDot"></span>
              <span class="fs-text-dim fs-mono" style="font-size:var(--fs-text-xs);" id="aiLabel">AI: Simulated</span>
            </div>
            <div class="fs-flex fs-items-center fs-gap-1 fs-p-1 fs-rounded-sm" style="background: var(--fs-surface-2); border: 1px solid var(--fs-border-subtle);">
              <span class="fs-status-dot" id="fcFlowDot"></span>
              <span class="fs-text-dim fs-mono" style="font-size:var(--fs-text-xs);" id="fcFlowLabel">FC_FLOW: Unavailable</span>
            </div>
            <div class="fs-flex fs-items-center fs-gap-1 fs-p-1 fs-rounded-sm fs-border-amber" style="background: var(--fs-amber-dim);">
              <span class="fs-badge warn fs-mono" style="font-size:var(--fs-text-xs);">OPERATOR AUTHORITY</span>
              <span class="fs-text-dim fs-mono" style="font-size:var(--fs-text-xs);" id="authorityLevel">COMMAND</span>
            </div>
          </div>
        </div>
      `;
    },

    startClock() {
      setInterval(() => {
        const now = new Date();
        // Could add clock display here
      }, 1000);
    },

    updateJudgeStatus(connected) {
      const dot = document.getElementById('judgeDot');
      const label = document.getElementById('judgeLabel');
      if (dot && label) {
        if (connected) {
          dot.className = 'fs-status-dot completed';
          label.textContent = 'Judge: Connected';
          label.className = 'fs-text-ok fs-mono';
        } else {
          dot.className = 'fs-status-dot stub';
          label.textContent = 'Judge: Disconnected';
          label.className = 'fs-text-dim fs-mono';
        }
      }
    },

    updateGreenLight(data) {
      const dot = document.getElementById('greenLightDot');
      const label = document.getElementById('greenLightLabel');
      if (dot && label) {
        if (data?.granted) {
          dot.className = 'fs-status-dot completed';
          label.textContent = `Green Light: ${data.operation || 'granted'}`;
          label.className = 'fs-text-ok fs-mono';
        } else {
          dot.className = 'fs-status-dot idle';
          label.textContent = 'Green Light: None';
          label.className = 'fs-text-dim fs-mono';
        }
      }
    },

    updateApprovals(data) {
      const count = document.getElementById('approvalsCount');
      if (count) {
        const pending = data?.pending || (Array.isArray(data) ? data.length : 0);
        count.textContent = pending > 0 ? `${pending} pending` : 'None';
        count.className = pending > 0 ? 'fs-badge warn fs-mono' : 'fs-badge ok fs-mono';
      }
    },

    updatePEU(data) {
      const dot = document.getElementById('peuDot');
      const label = document.getElementById('peuLabel');
      if (dot && label) {
        const status = data?.status || data?.mode || 'UNKNOWN';
        const protectedExec = data?.protectedExecution || data?.green_light === 'granted';

        if (status === 'running' || status === 'connected' || protectedExec) {
          dot.className = 'fs-status-dot completed';
          label.textContent = `PEU: ${protectedExec ? 'Protected' : 'Connected'}`;
          label.className = 'fs-text-ok fs-mono';
        } else if (status === 'stub' || status === 'STUB') {
          dot.className = 'fs-status-dot stub';
          label.textContent = 'PEU: STUB (operation-name matching only)';
          label.className = 'fs-text-dim fs-mono';
        } else {
          dot.className = 'fs-status-dot idle';
          label.textContent = `PEU: ${status}`;
          label.className = 'fs-text-dim fs-mono';
        }
      }
    },

    updateAIConnectivity(data) {
      const dot = document.getElementById('aiDot');
      const label = document.getElementById('aiLabel');
      if (dot && label) {
        const providers = data?.providers || [];
        const connected = providers.some(p => p.connected);
        const hasReal = providers.some(p => p.status === 'operational');

        if (connected && hasReal) {
          dot.className = 'fs-status-dot completed';
          label.textContent = 'AI: Connected';
        } else if (providers.length > 0) {
          dot.className = 'fs-status-dot demo';
          label.textContent = 'AI: Simulated (stub providers)';
        } else {
          dot.className = 'fs-status-dot idle';
          label.textContent = 'AI: Unavailable';
        }
      }
    },

    updatePipelineStatus(data) {
      // Could show current pipeline phase here
    }
  };

  window.AuthorityStrip = AuthorityStrip;
  FS.registerComponent('AuthorityStrip', AuthorityStrip);
})();