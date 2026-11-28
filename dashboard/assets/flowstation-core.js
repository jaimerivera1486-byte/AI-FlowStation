/**
 * AI-FLOWSTATION — CORE JAVASCRIPT MODULE
 * Mission R-003: Flow Operations & Visual Prestige
 * Shared state, API client, mode/layout controllers, component registry
 */

(function(global) {
  'use strict';

  // ═══════════════════════════════════════════════════════════════════════════
  // NAMESPACE & VERSION
  // ═══════════════════════════════════════════════════════════════════════════
  const FS = global.FlowStation = global.FlowStation || {};
  FS.version = '0.3.0-mission-r003';
  FS.build = { branch: 'mission/001-foundation', commit: 'e6196cc', timestamp: Date.now() };

  // ═══════════════════════════════════════════════════════════════════════════
  // CONFIGURATION
  // ═══════════════════════════════════════════════════════════════════════════
  FS.config = {
    apiBase: '/api',
    industrialApiBase: '/api/v1',
    refreshInterval: 5000,
    demoMode: true,
    demoLabel: '[SYNTHETIC]',
    persistKeys: {
      mode: 'fs.mode',
      layout: 'fs.layout',
      theme: 'fs.theme'
    }
  };

  // ═══════════════════════════════════════════════════════════════════════════
  // STATE MANAGEMENT
  // ═══════════════════════════════════════════════════════════════════════════
  FS.state = {
    // Runtime
    runtime: {
      identity: 'AI-FlowStation',
      version: '0.3.0-mission-r003',
      uptime: 0,
      compute: {},
      pipeline: { phases: [], current: 'IDLE', executions: { total: 0, active: 0 } },
      operatorShell: { sessions: 0, max: 32, ipc: 'stopped' }
    },
    // Services
    services: {
      peu: { status: 'STUB', mode: 'stub', greenLight: 'simulated', connected: false },
      fcFlow: { crossbolt: 'unavailable', reflex: 'stub', fuelLine: 'stub', fuelTank: 'stub' },
      nativeAI: { providers: [], registry: 'architecture ready', inference: 'simulated' },
      triage: { status: 'stub', witnesses: 'simulated' },
      operatorShell: { status: 'verified', pty: 'real', ipc: 'real' },
      executionConsole: { status: 'verified', pipeline: 'FORGE→LOCK→SPLIT→SORT→INTEGRATE→VERIFY' }
    },
    // System
    system: {
      hostname: 'flowstation',
      platform: 'Linux',
      load: [0,0,0],
      disk: { total: 0, free: 0, used: 0 },
      network: { interfaces: [] },
      env: { android: false, termux: false, proot: false }
    },
    // Industrial (MexiFLOW)
    industrial: {
      facilities: [],
      assets: { byType: {}, total: 0 },
      telemetry: { stale: 0, details: [] },
      events: { total: 0, bySeverity: {} },
      incidents: { open: 0, byStatus: {} },
      ai: { pending: 0, analyses: [], responses: [] },
      integrations: { fcFlow: { status: 'STUB', available: false }, peu: { status: 'STUB', available: false, protected: false } }
    },
    // Flow Operations Pipeline
    pipeline: {
      stages: [
        { id: 'analyze', name: 'ANALYZE', purpose: 'Ingest, normalize, validate input data', status: 'IDLE' },
        { id: 'dispatch', name: 'DISPATCH', purpose: 'Route to appropriate agents/specialists', status: 'IDLE' },
        { id: 'execute', name: 'EXECUTE', purpose: 'Run computation, inference, transformation', status: 'IDLE' },
        { id: 'validate', name: 'VALIDATE', purpose: 'Verify results against criteria, run validators', status: 'IDLE' },
        { id: 'review', name: 'REVIEW', purpose: 'Present for operator review and approval', status: 'IDLE' },
        { id: 'deliver', name: 'DELIVER', purpose: 'Commit artifacts, update memory, notify', status: 'IDLE' }
      ],
      currentExecution: null,
      history: [],
      timeline: []
    },
    // Synthetic Demo
    demo: {
      running: false,
      scenario: 'pump-monitoring',
      step: 0,
      data: {}
    },
    // Governance
    governance: {
      judgeConnected: false,
      greenLight: { granted: false, operation: null, timestamp: null },
      approvals: { pending: 0, items: [] },
      peuAdapter: { status: 'STUB', protectedExecution: false },
      operatorAuthority: 'COMMAND'
    },
    // UI State
    ui: {
      mode: 'live',        // live | elegant | hypemode
      layout: 'hybrid',    // hybrid | cockpit | modular
      theme: 'dark',       // dark | light | auto
      railExpanded: false,
      panels: {
        zone1: true, zone2: true, zone3: true, zone4: true, zone5: true
      },
      activeExecution: null,
      selectedStage: null,
      inspectorOpen: false
    }
  };

  // State subscribers
  FS._subscribers = new Map();

  function notifyState(path, value) {
    const subs = FS._subscribers.get(path) || [];
    subs.forEach(fn => { try { fn(value); } catch(e) { console.error('State subscriber error:', e); } });
  }

  FS.subscribe = function(path, fn) {
    if (!FS._subscribers.has(path)) FS._subscribers.set(path, []);
    FS._subscribers.get(path).push(fn);
    return () => {
      const arr = FS._subscribers.get(path) || [];
      const idx = arr.indexOf(fn);
      if (idx >= 0) arr.splice(idx, 1);
    };
  };

  FS.setState = function(path, value) {
    const keys = path.split('.');
    let obj = FS.state;
    for (let i = 0; i < keys.length - 1; i++) {
      obj = obj[keys[i]];
      if (!obj) return;
    }
    obj[keys[keys.length - 1]] = value;
    notifyState(path, value);
    FS.persistUIState();
  };

  FS.getState = function(path) {
    const keys = path.split('.');
    let obj = FS.state;
    for (const k of keys) {
      if (!obj) return undefined;
      obj = obj[k];
    }
    return obj;
  };

  // ═══════════════════════════════════════════════════════════════════════════
  // PERSISTENCE
  // ═══════════════════════════════════════════════════════════════════════════
  FS.persistUIState = function() {
    try {
      localStorage.setItem(FS.config.persistKeys.mode, FS.state.ui.mode);
      localStorage.setItem(FS.config.persistKeys.layout, FS.state.ui.layout);
      localStorage.setItem(FS.config.persistKeys.theme, FS.state.ui.theme);
    } catch(e) { /* ignore */ }
  };

  FS.restoreUIState = function() {
    try {
      FS.state.ui.mode = localStorage.getItem(FS.config.persistKeys.mode) || 'live';
      FS.state.ui.layout = localStorage.getItem(FS.config.persistKeys.layout) || 'hybrid';
      FS.state.ui.theme = localStorage.getItem(FS.config.persistKeys.theme) || 'dark';
      document.documentElement.setAttribute('data-fs-mode', FS.state.ui.mode);
      document.documentElement.setAttribute('data-fs-layout', FS.state.ui.layout);
      document.documentElement.setAttribute('data-fs-theme', FS.state.ui.theme);
    } catch(e) { /* ignore */ }
  };

  // ═══════════════════════════════════════════════════════════════════════════
  // API CLIENT
  // ═══════════════════════════════════════════════════════════════════════════
  FS.api = {
    async fetch(url, options = {}) {
      const defaults = {
        headers: { 'Accept': 'application/json', 'Content-Type': 'application/json' },
        cache: 'no-store',
        credentials: 'same-origin'
      };
      const resp = await fetch(url, { ...defaults, ...options });
      if (!resp.ok) throw new Error(`HTTP ${resp.status}: ${resp.statusText}`);
      const ct = resp.headers.get('content-type') || '';
      if (ct.includes('application/json')) return resp.json();
      return resp.text();
    },

    async getState() {
      return this.fetch(`${FS.config.apiBase}/state`);
    },

    async getRuntime() {
      return this.fetch(`${FS.config.apiBase}/runtime`);
    },

    async getServices() {
      return this.fetch(`${FS.config.apiBase}/services`);
    },

    async getSystem() {
      return this.fetch(`${FS.config.apiBase}/system`);
    },

    async getIndustrialStatus() {
      return this.fetch(`${FS.config.industrialApiBase}/industrial/status`);
    },

    async getPipelineExecution(id) {
      return this.fetch(`${FS.config.apiBase}/pipeline/executions/${id}`);
    },

    async getApprovals() {
      return this.fetch(`${FS.config.apiBase}/approvals/pending`);
    },

    async requestApproval(executionId, stepId, description, role, timeoutMinutes) {
      return this.fetch(`${FS.config.apiBase}/approvals/request`, {
        method: 'POST',
        body: JSON.stringify({ executionId, stepId, description, role, timeoutMinutes })
      });
    },

    async approveStep(executionId, stepId, approverId, role) {
      return this.fetch(`${FS.config.apiBase}/approvals/approve`, {
        method: 'POST',
        body: JSON.stringify({ executionId, stepId, approverId, role })
      });
    },

    async denyStep(executionId, stepId, denierId, reason) {
      return this.fetch(`${FS.config.apiBase}/approvals/deny`, {
        method: 'POST',
        body: JSON.stringify({ executionId, stepId, denierId, reason })
      });
    },

    async createExecution(name, description, operatorId) {
      return this.fetch(`${FS.config.apiBase}/pipeline/executions`, {
        method: 'POST',
        body: JSON.stringify({ name, description, operatorId })
      });
    },

    async executeStep(executionId, stepId) {
      return this.fetch(`${FS.config.apiBase}/pipeline/executions/${executionId}/steps/${stepId}/execute`, {
        method: 'POST'
      });
    },

    async advancePhase(executionId, phase) {
      return this.fetch(`${FS.config.apiBase}/pipeline/executions/${executionId}/phase`, {
        method: 'POST',
        body: JSON.stringify({ phase })
      });
    },

    async runValidation(executionId, validator) {
      return this.fetch(`${FS.config.apiBase}/pipeline/executions/${executionId}/validate`, {
        method: 'POST',
        body: JSON.stringify({ validator })
      });
    },

    async getAuditLog(executionId) {
      return this.fetch(`${FS.config.apiBase}/pipeline/executions/${executionId}/audit`);
    },

    async getMemoryDepot(kind, currentOnly = true) {
      const params = new URLSearchParams({ kind: kind || '', current: currentOnly });
      return this.fetch(`${FS.config.apiBase}/memory?${params}`);
    },

    async recordMemory(kind, title, content, source, tags) {
      return this.fetch(`${FS.config.apiBase}/memory`, {
        method: 'POST',
        body: JSON.stringify({ kind, title, content, source, tags })
      });
    },

    async createTerminalSession(operatorId, config) {
      return this.fetch(`${FS.config.apiBase}/terminal/sessions`, {
        method: 'POST',
        body: JSON.stringify({ operatorId, config })
      });
    },

    async writeTerminal(sessionId, data) {
      return this.fetch(`${FS.config.apiBase}/terminal/sessions/${sessionId}/write`, {
        method: 'POST',
        body: JSON.stringify({ data })
      });
    },

    async readTerminal(sessionId, maxBytes) {
      return this.fetch(`${FS.config.apiBase}/terminal/sessions/${sessionId}/read?max=${maxBytes || 4096}`);
    },

    async resizeTerminal(sessionId, cols, rows) {
      return this.fetch(`${FS.config.apiBase}/terminal/sessions/${sessionId}/resize`, {
        method: 'POST',
        body: JSON.stringify({ cols, rows })
      });
    },

    async destroyTerminalSession(sessionId) {
      return this.fetch(`${FS.config.apiBase}/terminal/sessions/${sessionId}`, {
        method: 'DELETE'
      });
    },

    async listTerminalSessions() {
      return this.fetch(`${FS.config.apiBase}/terminal/sessions`);
    },

    async listFiles(path) {
      return this.fetch(`${FS.config.apiBase}/files?path=${encodeURIComponent(path || '/')}`);
    },

    async readFile(path) {
      return this.fetch(`${FS.config.apiBase}/files/read?path=${encodeURIComponent(path)}`);
    },

    async writeFile(path, content) {
      return this.fetch(`${FS.config.apiBase}/files/write`, {
        method: 'POST',
        body: JSON.stringify({ path, content })
      });
    },

    async runDemo(scenario) {
      return this.fetch(`${FS.config.apiBase}/demo/run`, {
        method: 'POST',
        body: JSON.stringify({ scenario })
      });
    },

    async getDemoStatus() {
      return this.fetch(`${FS.config.apiBase}/demo/status`);
    }
  };

  // ═══════════════════════════════════════════════════════════════════════════
  // MODE CONTROLLER
  // ═══════════════════════════════════════════════════════════════════════════
  FS.modes = {
    LIVE: 'live',
    ELEGANT: 'elegant',
    HYPEMODE: 'hypemode'
  };

  FS.setMode = function(mode) {
    if (!Object.values(FS.modes).includes(mode)) {
      console.warn('Invalid mode:', mode);
      return;
    }
    const oldMode = FS.state.ui.mode;
    FS.state.ui.mode = mode;
    document.documentElement.setAttribute('data-fs-mode', mode);
    FS.persistUIState();
    FS.emit('mode:changed', { mode, previous: oldMode });
    console.log(`[FS] Mode changed: ${oldMode} → ${mode}`);
  };

  FS.cycleMode = function() {
    const modes = [FS.modes.LIVE, FS.modes.ELEGANT, FS.modes.HYPEMODE];
    const idx = modes.indexOf(FS.state.ui.mode);
    FS.setMode(modes[(idx + 1) % modes.length]);
  };

  // ═══════════════════════════════════════════════════════════════════════════
  // LAYOUT CONTROLLER
  // ═══════════════════════════════════════════════════════════════════════════
  FS.layouts = {
    HYBRID: 'hybrid',
    COCKPIT: 'cockpit',
    MODULAR: 'modular'
  };

  FS.setLayout = function(layout) {
    if (!Object.values(FS.layouts).includes(layout)) {
      console.warn('Invalid layout:', layout);
      return;
    }
    const oldLayout = FS.state.ui.layout;
    FS.state.ui.layout = layout;
    document.documentElement.setAttribute('data-fs-layout', layout);
    FS.persistUIState();
    FS.emit('layout:changed', { layout, previous: oldLayout });
    console.log(`[FS] Layout changed: ${oldLayout} → ${layout}`);
    FS.reflowPanels();
  };

  FS.cycleLayout = function() {
    const layouts = [FS.layouts.HYBRID, FS.layouts.COCKPIT, FS.layouts.MODULAR];
    const idx = layouts.indexOf(FS.state.ui.layout);
    FS.setLayout(layouts[(idx + 1) % layouts.length]);
  };

  FS.reflowPanels = function() {
    // Trigger panel resize/reflow
    FS.emit('layout:reflow', { layout: FS.state.ui.layout });
  };

  // ═══════════════════════════════════════════════════════════════════════════
  // EVENT EMITTER
  // ═══════════════════════════════════════════════════════════════════════════
  FS._events = new Map();

  FS.on = function(event, fn) {
    if (!FS._events.has(event)) FS._events.set(event, []);
    FS._events.get(event).push(fn);
    return () => FS.off(event, fn);
  };

  FS.off = function(event, fn) {
    const arr = FS._events.get(event) || [];
    const idx = arr.indexOf(fn);
    if (idx >= 0) arr.splice(idx, 1);
  };

  FS.emit = function(event, data) {
    const arr = FS._events.get(event) || [];
    arr.forEach(fn => { try { fn(data); } catch(e) { console.error('Event handler error:', e); } });
  };

  FS.once = function(event, fn) {
    const wrapper = (data) => { fn(data); FS.off(event, wrapper); };
    FS.on(event, wrapper);
  };

  // ═══════════════════════════════════════════════════════════════════════════
  // UTILITIES
  // ═══════════════════════════════════════════════════════════════════════════
  FS.utils = {
    formatUptime(seconds) {
      const h = Math.floor(seconds / 3600).toString().padStart(2, '0');
      const m = Math.floor((seconds % 3600) / 60).toString().padStart(2, '0');
      const s = Math.floor(seconds % 60).toString().padStart(2, '0');
      return `${h}:${m}:${s}`;
    },

    formatDuration(ms) {
      if (ms < 1000) return `${ms}ms`;
      const s = Math.floor(ms / 1000);
      if (s < 60) return `${s}s`;
      const m = Math.floor(s / 60);
      return `${m}m ${s % 60}s`;
    },

    formatTimestamp(isoString) {
      if (!isoString) return '—';
      try {
        return new Date(isoString).toLocaleTimeString();
      } catch { return isoString; }
    },

    formatDateTime(isoString) {
      if (!isoString) return '—';
      try {
        return new Date(isoString).toLocaleString();
      } catch { return isoString; }
    },

    escapeHtml(text) {
      const div = document.createElement('div');
      div.textContent = text;
      return div.innerHTML;
    },

    truncate(text, max) {
      if (!text || text.length <= max) return text;
      return text.slice(0, max - 1) + '…';
    },

    statusClass(status) {
      const map = {
        'IDLE': 'idle', 'QUEUED': 'queued', 'ACTIVE': 'active', 'RUNNING': 'active',
        'COMPLETED': 'completed', 'COMPLETE': 'completed',
        'BLOCKED': 'blocked', 'AWAITING_APPROVAL': 'blocked', 'WAITING_FOR_OPERATOR': 'blocked', 'WAITING_FOR_JUDGE': 'blocked',
        'FAILED': 'failed', 'ERROR': 'failed',
        'STUB': 'stub', 'SIMULATED': 'stub', 'DEMO': 'demo',
        'VERIFIED': 'verified', 'REAL': 'verified', 'CONNECTED': 'verified',
        'HEALTHY': 'verified', 'SECURE': 'verified',
        'WARNING': 'warning', 'WARN': 'warning',
        'CRITICAL': 'critical', 'DANGER': 'critical'
      };
      return map[String(status).toUpperCase()] || 'unknown';
    },

    statusLabel(status) {
      const labels = {
        'IDLE': 'Idle', 'QUEUED': 'Queued', 'ACTIVE': 'Active', 'RUNNING': 'Running',
        'COMPLETED': 'Completed', 'COMPLETE': 'Complete',
        'BLOCKED': 'Blocked', 'AWAITING_APPROVAL': 'Awaiting Approval', 'WAITING_FOR_OPERATOR': 'Waiting for Operator', 'WAITING_FOR_JUDGE': 'Waiting for Judge',
        'FAILED': 'Failed', 'ERROR': 'Error',
        'STUB': 'Stub', 'SIMULATED': 'Simulated', 'DEMO': 'Demo',
        'VERIFIED': 'Verified', 'REAL': 'Real', 'CONNECTED': 'Connected',
        'HEALTHY': 'Healthy', 'SECURE': 'Secure'
      };
      return labels[String(status).toUpperCase()] || status;
    },

    demoLabel() {
      return FS.config.demoMode ? FS.config.demoLabel : '';
    },

    isDemo() {
      return FS.config.demoMode;
    },

    debounce(fn, ms) {
      let timer;
      return (...args) => {
        clearTimeout(timer);
        timer = setTimeout(() => fn(...args), ms);
      };
    },

    throttle(fn, ms) {
      let last = 0;
      return (...args) => {
        const now = Date.now();
        if (now - last >= ms) { last = now; fn(...args); }
      };
    },

    clamp(n, min, max) {
      return Math.max(min, Math.min(max, n));
    },

    generateId(prefix = 'fs') {
      return `${prefix}_${Date.now()}_${Math.random().toString(36).slice(2, 9)}`;
    }
  };

  // ═══════════════════════════════════════════════════════════════════════════
  // COMPONENT REGISTRY
  // ═══════════════════════════════════════════════════════════════════════════
  FS.components = new Map();

  FS.registerComponent = function(name, component) {
    if (FS.components.has(name)) {
      console.warn(`[FS] Component ${name} already registered, replacing`);
    }
    FS.components.set(name, component);
    console.log(`[FS] Registered component: ${name}`);
  };

  FS.getComponent = function(name) {
    return FS.components.get(name);
  };

  FS.initComponents = function() {
    // Initialize all registered components
    for (const [name, comp] of FS.components) {
      if (typeof comp.init === 'function') {
        try { comp.init(); } catch(e) { console.error(`[FS] Component ${name} init failed:`, e); }
      }
    }
    FS.emit('components:initialized');
  };

  // ═══════════════════════════════════════════════════════════════════════════
  // DATA REFRESH ENGINE
  // ═══════════════════════════════════════════════════════════════════════════
  FS.refresh = {
    timers: new Map(),
    running: false,

    start() {
      if (this.running) return;
      this.running = true;
      this.schedule('state', () => this.refreshState(), FS.config.refreshInterval);
      this.schedule('industrial', () => this.refreshIndustrial(), FS.config.refreshInterval);
      this.schedule('pipeline', () => this.refreshPipeline(), 2000);
      this.schedule('governance', () => this.refreshGovernance(), 3000);
      console.log('[FS] Refresh engine started');
    },

    stop() {
      this.running = false;
      for (const [key, timer] of this.timers) clearInterval(timer);
      this.timers.clear();
      console.log('[FS] Refresh engine stopped');
    },

    schedule(key, fn, interval) {
      fn(); // Initial
      const timer = setInterval(fn, interval);
      this.timers.set(key, timer);
    },

    async refreshState() {
      try {
        const data = await FS.api.getState();
        if (data) {
          FS.state.runtime = { ...FS.state.runtime, ...data.runtime };
          FS.state.services = { ...FS.state.services, ...data.services };
          FS.state.system = { ...FS.state.system, ...data.system };
          FS.emit('state:updated', data);
        }
      } catch(e) { console.debug('[FS] State refresh failed:', e); }
    },

    async refreshIndustrial() {
      try {
        const data = await FS.api.getIndustrialStatus();
        if (data) {
          FS.state.industrial = { ...FS.state.industrial, ...data };
          FS.emit('industrial:updated', data);
        }
      } catch(e) { console.debug('[FS] Industrial refresh failed:', e); }
    },

    async refreshPipeline() {
      try {
        const execId = FS.state.ui.activeExecution;
        if (!execId) return;
        const data = await FS.api.getPipelineExecution(execId);
        if (data) {
          FS.state.pipeline.currentExecution = data;
          FS.emit('pipeline:updated', data);
        }
      } catch(e) { console.debug('[FS] Pipeline refresh failed:', e); }
    },

    async refreshGovernance() {
      try {
        const approvals = await FS.api.getApprovals();
        if (approvals) {
          FS.state.governance.approvals = approvals;
          FS.emit('governance:updated', approvals);
        }
      } catch(e) { console.debug('[FS] Governance refresh failed:', e); }
    }
  };

  // ═══════════════════════════════════════════════════════════════════════════
  // INITIALIZATION
  // ═══════════════════════════════════════════════════════════════════════════
  FS.init = function() {
    console.log(`[FS] Initializing AI-FlowStation v${FS.version}`);
    FS.restoreUIState();
    FS.initComponents();
    FS.refresh.start();

    // Visibility change handling
    document.addEventListener('visibilitychange', () => {
      if (document.hidden) FS.refresh.stop();
      else FS.refresh.start();
    });

    window.addEventListener('beforeunload', () => FS.refresh.stop());

    // Keyboard shortcuts
    document.addEventListener('keydown', (e) => {
      if (e.target.tagName === 'INPUT' || e.target.tagName === 'TEXTAREA') return;
      if (e.ctrlKey || e.metaKey) return;
      switch(e.key.toLowerCase()) {
        case 'm': FS.cycleMode(); break;
        case 'l': FS.cycleLayout(); break;
        case 'r': FS.refresh.refreshState(); break;
        case 'd': FS.toggleDemo(); break;
      }
    });

    FS.emit('initialized');
    console.log('[FS] Initialization complete');
  };

  // Demo toggle
  FS.toggleDemo = function() {
    FS.config.demoMode = !FS.config.demoMode;
    FS.emit('demo:toggled', { enabled: FS.config.demoMode });
  };

  // Auto-init on DOM ready
  if (document.readyState === 'loading') {
    document.addEventListener('DOMContentLoaded', FS.init);
  } else {
    FS.init();
  }

})(window);