/**
 * LIVE EXECUTION — Zone 4
 * Integrates terminal, PTY, IPC, pipeline execution, build/test activity
 * Real PTY terminal via operator_shell C++ bindings
 */

(function() {
  'use strict';

  const FS = window.FlowStation;

  const LiveExecution = {
    terminalSessions: [],
    activeSession: null,
    terminalBuffer: '',
    outputBuffer: [],
    pollInterval: null,
    lastOutputLength: 0,

    init(container) {
      this.container = container || document.getElementById('zone4');
      this.render();
      this.bindEvents();
      this.subscribe();
      this.loadSessions();
    },

    subscribe() {
      FS.subscribe('runtime.operatorShell', data => {
        if (data) {
          this.renderShellStatus(data);
        }
      });
      FS.subscribe('pipeline.currentExecution', exec => {
        this.renderPipelineExecution(exec);
      });
    },

    render() {
      this.container.innerHTML = `
        <div class="fs-flex fs-flex-col fs-h-full" style="gap: var(--fs-space-2);">
          <!-- Header with tabs -->
          <div class="fs-flex fs-items-center fs-justify-between fs-p-2 fs-border-subtle fs-rounded-md" style="background: var(--fs-surface-2);">
            <div class="fs-flex fs-items-center fs-gap-1" id="executionTabs">
              <button class="fs-btn fs-btn-sm fs-btn-primary" data-tab="terminal">Terminal</button>
              <button class="fs-btn fs-btn-sm" data-tab="pipeline">Pipeline</button>
              <button class="fs-btn fs-btn-sm" data-tab="processes">Processes</button>
              <button class="fs-btn fs-btn-sm" data-tab="logs">Logs</button>
            </div>
            <div class="fs-flex fs-items-center fs-gap-2">
              <span id="shellStatus" class="fs-badge stub fs-mono">Shell: Stopped</span>
              <button class="fs-btn fs-btn-sm fs-btn-primary" id="newSessionBtn">New Session</button>
              <button class="fs-btn fs-btn-sm fs-btn-danger" id="destroySessionBtn" style="display: none;">Close Session</button>
            </div>
          </div>

          <!-- Tab Panels -->
          <div class="fs-flex-1 fs-flex fs-flex-col fs-min-h-0 fs-overflow-hidden">
            <!-- Terminal Tab -->
            <div class="fs-tab-panel fs-flex fs-flex-col fs-h-full" id="tab-terminal" style="display: none;">
              <div class="fs-flex-1 fs-terminal fs-min-h-0" id="terminalOutput" role="log" aria-live="polite"></div>
              <div class="fs-terminal-input">
                <span class="fs-terminal-prompt fs-mono">operator@flowstation:~$</span>
                <input type="text" class="fs-terminal-input-field" id="terminalInput" placeholder="Enter command..." autocomplete="off" spellcheck="false">
              </div>
            </div>

            <!-- Pipeline Tab -->
            <div class="fs-tab-panel fs-flex fs-flex-col fs-h-full" id="tab-pipeline" style="display: none;">
              <div class="fs-flex-1 fs-overflow-y-auto fs-p-2" id="pipelineDetail"></div>
            </div>

            <!-- Processes Tab -->
            <div class="fs-tab-panel fs-flex fs-flex-col fs-h-full" id="tab-processes" style="display: none;">
              <div class="fs-flex-1 fs-overflow-y-auto fs-p-2" id="processesList">
                <div class="fs-text-dim fs-mono">No active processes</div>
              </div>
            </div>

            <!-- Logs Tab -->
            <div class="fs-tab-panel fs-flex fs-flex-col fs-h-full" id="tab-logs" style="display: none;">
              <div class="fs-flex-1 fs-terminal fs-min-h-0 fs-overflow-y-auto" id="logsOutput"></div>
            </div>
          </div>
        </div>
      `;

      this.showTab('terminal');
      this.renderShellStatus(FS.state.runtime.operatorShell);
      this.renderPipelineExecution(FS.state.pipeline.currentExecution);
    },

    showTab(tab) {
      document.querySelectorAll('.fs-tab-panel').forEach(p => p.style.display = 'none');
      document.querySelectorAll('[data-tab]').forEach(b => b.classList.remove('fs-btn-primary'));
      document.getElementById('tab-' + tab).style.display = 'flex';
      document.querySelector('[data-tab="' + tab + '"]')?.classList.add('fs-btn-primary');
      
      // Show/hide destroy button only on terminal tab
      const destroyBtn = document.getElementById('destroySessionBtn');
      if (destroyBtn) {
        destroyBtn.style.display = tab === 'terminal' && this.activeSession ? 'inline-flex' : 'none';
      }
      
      // Start/stop polling when switching to/from terminal tab
      if (tab === 'terminal') {
        this.startPolling();
      } else {
        this.stopPolling();
      }
    },

    bindEvents() {
      // Tab switching
      this.container.addEventListener('click', e => {
        const tabBtn = e.target.closest('[data-tab]');
        if (tabBtn) { this.showTab(tabBtn.dataset.tab); return; }

        if (e.target.id === 'newSessionBtn') this.createSession();
        if (e.target.id === 'destroySessionBtn') this.destroyActiveSession();
      });

      // Terminal input
      const input = document.getElementById('terminalInput');
      input?.addEventListener('keydown', e => {
        if (e.key === 'Enter') {
          const cmd = input.value.trim();
          if (cmd) this.sendCommand(cmd);
          input.value = '';
        }
      });

      // Focus terminal on click
      document.getElementById('tab-terminal')?.addEventListener('click', () => {
        input?.focus();
      });
    },

    async loadSessions() {
      try {
        const result = await FS.api.listTerminalSessions();
        if (result?.sessions) {
          this.terminalSessions = result.sessions.map(s => ({
            id: s.session_id,
            name: `Session (${s.size.cols}x${s.size.rows})`,
            status: s.status,
            cols: s.size.cols,
            rows: s.size.rows,
            owner_id: s.owner_id
          }));
          if (this.terminalSessions.length > 0) {
            this.activeSession = this.terminalSessions[0];
          }
        }
        this.renderSessionList();
      } catch(e) { 
        console.error('Load sessions failed:', e); 
        this.appendTerminalOutput(`[Error loading sessions: ${e.message}]\n`, 'error');
      }
    },

    async createSession() {
      try {
        const result = await FS.api.createTerminalSession('operator', {
          command: '/bin/bash',
          working_directory: '/root/FlowStation-CommandCenter/repos/AI-FlowStation',
          cols: 120,
          rows: 30
        });
        if (result?.session_id) {
          this.terminalSessions.push({
            id: result.session_id,
            name: 'Session ' + (this.terminalSessions.length + 1),
            status: 'active',
            cols: 120,
            rows: 30
          });
          this.activeSession = this.terminalSessions[this.terminalSessions.length - 1];
          this.renderSessionList();
          this.appendTerminalOutput(`[Session created: ${result.session_id}]\n`, 'system');
          this.startPolling();
        }
      } catch(e) {
        this.appendTerminalOutput(`[Error creating session: ${e.message}]\n`, 'error');
      }
    },

    async destroyActiveSession() {
      if (!this.activeSession) return;
      
      try {
        await FS.api.destroyTerminalSession(this.activeSession.id);
        this.terminalSessions = this.terminalSessions.filter(s => s.id !== this.activeSession.id);
        this.appendTerminalOutput(`[Session destroyed: ${this.activeSession.id}]\n`, 'system');
        this.activeSession = this.terminalSessions[0] || null;
        this.renderSessionList();
        this.updateDestroyButton();
      } catch(e) {
        this.appendTerminalOutput(`[Error destroying session: ${e.message}]\n`, 'error');
      }
    },

    updateDestroyButton() {
      const destroyBtn = document.getElementById('destroySessionBtn');
      if (destroyBtn) {
        destroyBtn.style.display = this.activeSession ? 'inline-flex' : 'none';
      }
    },

    async sendCommand(cmd) {
      if (!this.activeSession) return;

      // Display the command locally
      this.appendTerminalOutput(`operator@flowstation:~$ ${cmd}\n`, 'prompt');

      try {
        await FS.api.writeTerminal(this.activeSession.id, cmd + '\n');
        // Output will be captured by polling
      } catch(e) {
        this.appendTerminalOutput(`[Error: ${e.message}]\n`, 'error');
      }
    },

    startPolling() {
      if (this.pollInterval) return;
      
      this.pollInterval = setInterval(async () => {
        if (!this.activeSession) return;
        
        try {
          const result = await FS.api.readTerminal(this.activeSession.id, 8192);
          if (result?.output) {
            // Only append new output (not the prompt we already displayed)
            const newOutput = result.output.slice(this.lastOutputLength);
            if (newOutput) {
              this.appendTerminalOutput(newOutput, 'output');
            }
            this.lastOutputLength = result.output.length;
          }
        } catch(e) {
          console.error('Terminal poll error:', e);
        }
      }, 200); // Poll every 200ms
    },

    stopPolling() {
      if (this.pollInterval) {
        clearInterval(this.pollInterval);
        this.pollInterval = null;
        this.lastOutputLength = 0;
      }
    },

    appendTerminalOutput(text, type = 'output') {
      const output = document.getElementById('terminalOutput');
      if (!output) return;

      // Split by lines and append each
      const lines = text.split('\n');
      for (const line of lines) {
        if (line === '') continue;
        const div = document.createElement('div');
        div.className = 'fs-terminal-line';
        if (type === 'prompt') div.innerHTML = `<span class="fs-terminal-prompt fs-mono">${FS.utils.escapeHtml(line)}</span>`;
        else if (type === 'error') div.innerHTML = `<span class="fs-terminal-error fs-mono">${FS.utils.escapeHtml(line)}</span>`;
        else if (type === 'system') div.innerHTML = `<span class="fs-terminal-system fs-mono">${FS.utils.escapeHtml(line)}</span>`;
        else div.innerHTML = `<span class="fs-terminal-output fs-mono">${FS.utils.escapeHtml(line)}</span>`;

        output.appendChild(div);
      }
      output.scrollTop = output.scrollHeight;

      // Limit buffer
      while (output.children.length > 1000) output.removeChild(output.firstChild);
    },

    renderShellStatus(data) {
      const el = document.getElementById('shellStatus');
      if (!el) return;

      if (data?.sessions_active > 0) {
        el.textContent = `Shell: ${data.sessions_active}/${data.max_sessions} sessions`;
        el.className = 'fs-badge ok fs-mono';
      } else {
        el.textContent = 'Shell: Stopped';
        el.className = 'fs-badge stub fs-mono';
      }
    },

    renderSessionList() {
      // Could add session switcher UI here
      this.updateDestroyButton();
    },

    renderPipelineExecution(exec) {
      const el = document.getElementById('pipelineDetail');
      if (!el) return;

      if (!exec) {
        el.innerHTML = '<div class="fs-text-dim fs-mono fs-text-center fs-p-4">No active pipeline execution</div>';
        return;
      }

      const phases = ['FORGE', 'LOCK', 'SPLIT', 'SORT', 'INTEGRATE', 'VERIFY'];
      const currentIdx = phases.indexOf(exec.current_phase);

      el.innerHTML = `
        <div class="fs-flex fs-flex-col fs-gap-3">
          <div class="fs-p-3 fs-rounded-md" style="background: var(--fs-surface-3);">
            <div class="fs-flex fs-items-center fs-justify-between fs-mb-2">
              <h4 class="fs-heading">${exec.name}</h4>
              <span class="fs-badge ${this.phaseBadgeClass(exec.current_phase)} fs-mono">${exec.current_phase}</span>
            </div>
            <div class="fs-metric"><span class="fs-metric-label">Execution ID</span><span class="fs-metric-value fs-mono">${exec.execution_id}</span></div>
            <div class="fs-metric"><span class="fs-metric-label">Operator</span><span class="fs-metric-value fs-mono">${exec.operator_id}</span></div>
            <div class="fs-metric"><span class="fs-metric-label">Progress</span><span class="fs-metric-value">${Math.round((exec.progress || 0) * 100)}%</span></div>
            <div class="fs-metric"><span class="fs-metric-label">Status</span><span class="fs-metric-value ${this.statusClass(exec.overall_status)}">${exec.overall_status}</span></div>
          </div>

          <div class="fs-flex fs-flex-col fs-gap-2">
            ${phases.map((p, i) => {
              let status = 'idle';
              if (i < currentIdx) status = 'completed';
              else if (i === currentIdx && exec.current_phase !== 'IDLE' && exec.current_phase !== 'COMPLETE') status = 'active';
              else if (exec.current_phase === 'FAILED' && i === currentIdx) status = 'failed';
              else if (exec.current_phase === 'COMPLETE') status = 'completed';

              const step = exec.steps?.find(s => s.phase === p);
              return `
                <div class="fs-pipeline-stage ${status}" style="padding: var(--fs-space-2);">
                  <div class="fs-flex fs-items-center fs-gap-2">
                    <span class="fs-status-dot ${status}"></span>
                    <span class="fs-mono fs-text-sm" style="font-weight:600;text-transform:uppercase;min-width:80px;">${p}</span>
                    <span class="fs-flex-1 fs-text-dim" style="font-size:var(--fs-text-sm);">${step?.description || 'No step'}</span>
                    <span class="fs-badge ${status === 'active' ? 'info' : status === 'completed' ? 'ok' : status === 'failed' ? 'danger' : 'stub'} fs-mono">${FS.utils.statusLabel(status)}</span>
                  </div>
                  ${step ? `
                    <div class="fs-flex fs-gap-2 fs-mt-2" style="font-size:var(--fs-text-xs);">
                      <span class="fs-text-dim">Cmd: ${step.command}</span>
                      <span class="fs-text-dim">Room: ${step.room}</span>
                      ${step.requires_operator_approval ? '<span class="fs-badge warn fs-mono">REQUIRES APPROVAL</span>' : ''}
                    </div>
                  ` : ''}
                </div>
              `;
            }).join('')}
          </div>
        </div>
      `;
    },

    phaseBadgeClass(phase) {
      const map = { 'FORGE': 'info', 'LOCK': 'purple', 'SPLIT': 'info', 'SORT': 'info', 'INTEGRATE': 'warn', 'VERIFY': 'purple', 'COMPLETE': 'ok', 'FAILED': 'danger', 'IDLE': 'stub' };
      return map[phase] || 'stub';
    },

    statusClass(status) {
      const map = { 'RUNNING': 'warn', 'COMPLETED': 'ok', 'FAILED': 'danger', 'AWAITING_APPROVAL': 'warn', 'PENDING': 'stub' };
      return map[status] || 'stub';
    }
  };

  window.LiveExecution = LiveExecution;
  FS.registerComponent('LiveExecution', LiveExecution);
})();