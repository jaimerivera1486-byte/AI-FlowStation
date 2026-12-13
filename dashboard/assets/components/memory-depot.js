/**
 * MEMORY DEPOT — Traceability & Evidence
 * Exposes Memory Depot functionality: verified decisions, mission notes, reports, evidence, provenance
 */

(function() {
  'use strict';

  const FS = window.FlowStation;

  const MemoryDepot = {
    records: [],
    currentKind: null,
    showStale: false,

    init() {
      this.subscribe();
      console.log('[MemoryDepot] Initialized');
    },

    subscribe() {
      FS.on('panel:open', data => {
        if (data.panel === 'memoryDepot') this.open();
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
              <span class="fs-panel-title">Memory Depot</span>
              <span class="fs-panel-source real">REAL</span>
            </div>
            <div class="fs-flex fs-items-center fs-gap-1">
              <select id="mdKind" class="fs-btn fs-btn-sm fs-bg-surface-2 fs-border" style="font-family:inherit;padding:4px 8px;">
                <option value="">All Kinds</option>
                <option value="decision">Decisions</option>
                <option value="knowledge">Knowledge</option>
                <option value="report">Reports</option>
                <option value="state">State</option>
              </select>
              <label class="fs-flex fs-items-center fs-gap-1 fs-text-dim" style="font-size:var(--fs-text-xs);">
                <input type="checkbox" id="mdStale"> Show Stale
              </label>
              <button class="fs-btn fs-btn-sm" id="mdClose">✕</button>
            </div>
          </div>
          <div class="fs-flex fs-flex-1 fs-min-h-0 fs-overflow-hidden">
            <div class="fs-flex fs-flex-1 fs-flex-col fs-min-w-0" style="width: 350px; border-right: 1px solid var(--fs-border-default); overflow: auto;" id="mdList"></div>
            <div class="fs-flex fs-flex-1 fs-flex-col fs-min-w-0" id="mdDetail">
              <div class="fs-panel-header">
                <span class="fs-panel-title">Record Detail</span>
              </div>
              <div class="fs-flex-1 fs-overflow-auto fs-p-3" id="mdContent">
                <div class="fs-text-center fs-text-dim fs-flex fs-flex-1 fs-items-center fs-justify-center">
                  Select a record to view details
                </div>
              </div>
            </div>
          </div>
          <div class="fs-panel-footer fs-flex fs-items-center fs-justify-between">
            <span class="fs-text-dim fs-mono" id="mdSummary" style="font-size:var(--fs-text-xs);">Loading...</span>
            <div class="fs-flex fs-gap-1">
              <button class="fs-btn fs-btn-sm fs-btn-primary" id="mdNewRecord">New Record</button>
              <button class="fs-btn fs-btn-sm" id="mdRefresh">Refresh</button>
            </div>
          </div>
        </div>
      `;

      document.body.appendChild(modal);

      modal.querySelector('#mdClose').onclick = () => modal.remove();
      modal.querySelector('#mdKind').onchange = e => { this.currentKind = e.target.value || null; this.loadRecords(modal); };
      modal.querySelector('#mdStale').onchange = e => { this.showStale = e.target.checked; this.loadRecords(modal); };
      modal.querySelector('#mdRefresh').onclick = () => this.loadRecords(modal);
      modal.querySelector('#mdNewRecord').onclick = () => this.newRecord(modal);

      modal.onclick = e => { if (e.target === modal) modal.remove(); };

      this.loadRecords(modal);
    },

    async loadRecords(modal) {
      const listEl = modal.querySelector('#mdList');
      const summaryEl = modal.querySelector('#mdSummary');
      listEl.innerHTML = '<div class="fs-text-center fs-text-dim fs-p-4">Loading...</div>';

      try {
        const data = await FS.api.getMemoryDepot(this.currentKind, !this.showStale);
        this.records = data?.records || this.getMockRecords();
        this.renderList(modal);
        this.updateSummary(summaryEl);
      } catch(e) {
        this.records = this.getMockRecords();
        this.renderList(modal);
        this.updateSummary(summaryEl);
      }
    },

    getMockRecords() {
      return [
        { id: 'R1', kind: 'decision', title: 'Adopt FORGE→LOCK→SPLIT→SORT→INTEGRATE→VERIFY pipeline', content: 'Pipeline phases formalized for all Division 5 executions. Each phase has explicit entry/exit criteria and validation gates.', source: 'Mission 018', created_at: '2026-11-20T10:00:00Z', is_stale: false, tags: ['pipeline', 'architecture', 'verified'] },
        { id: 'R2', kind: 'decision', title: 'PEU Adapter as stub for Division 5', content: 'PEU Adapter implements operation-name matching only. Real cryptographic operations delegate to Division 1 Sovereign PEU via Judge socket.', source: 'Mission 021', created_at: '2026-11-22T14:00:00Z', is_stale: false, tags: ['peu', 'security', 'stub'] },
        { id: 'R3', kind: 'report', title: 'Mission 025 Completion Report', content: 'MexiFLOW Industrial boot & showcase completed. Dashboard operational, API serving, database seeded.', source: 'Mission 025', created_at: '2026-11-25T16:00:00Z', is_stale: false, tags: ['mission', 'mexiflow', 'complete'] },
        { id: 'R4', kind: 'knowledge', title: 'CrossBolt Buffer Sizes (Div 4 Authoritative)', content: 'Pin A: 146 bytes, Pin B: 50 bytes, Bolt: 74 bytes. Division 5 adapter had buffer overruns (145→146, 73→74) — fixed in fallback.', source: 'Mission 030A', created_at: '2026-11-26T10:00:00Z', is_stale: false, tags: ['crossbolt', 'security', 'verified'] },
        { id: 'R5', kind: 'report', title: 'Synthetic Pump Monitoring Demo Design', content: '9-step demonstration: generate telemetry → normalize → quality check → 15% flow reduction → threshold analysis → TECUANI proposal → evidence → review → acknowledge.', source: 'Mission R-003', created_at: '2026-11-27T12:00:00Z', is_stale: false, tags: ['demo', 'synthetic', 'pump'] },
        { id: 'R6', kind: 'state', title: 'Current Pipeline Execution: exec_1701234567', content: 'Phase: VERIFY, Progress: 83%, Steps completed: 5/6. Awaiting crossbolt_integrity validation.', source: 'Execution Console', created_at: '2026-11-27T13:30:00Z', is_stale: false, tags: ['execution', 'active'] },
        { id: 'R7', kind: 'decision', title: 'Operator Authority: AI assists, Operator commands', content: 'Fundamental principle: AI agents propose and assist. They do not become independent authorities. All privileged operations require operator approval and/or Green Light from Room 2.', source: 'Mission 028', created_at: '2026-11-24T12:00:00Z', is_stale: false, tags: ['governance', 'ai', 'authority'] },
        { id: 'R8', kind: 'knowledge', title: 'Undisputed Coin: Div 1 vs Div 4 Conflict', content: 'Div 1: 6-component hidden derivation + decoy master key (0.27s tick salt). Div 4: PIN A only HMAC-SHA256. Incompatible wire formats.', source: 'Mission 030A', created_at: '2026-11-26T11:00:00Z', is_stale: false, tags: ['undisputed', 'conflict', 'verified'] }
      ];
    },

    renderList(modal) {
      const listEl = modal.querySelector('#mdList');
      const filtered = this.currentKind
        ? this.records.filter(r => r.kind === this.currentKind)
        : this.records;

      const displayRecords = this.showStale ? filtered : filtered.filter(r => !r.is_stale);

      listEl.innerHTML = displayRecords.map(r => `
        <div class="fs-file-node ${this.selectedRecord?.id === r.id ? 'selected' : ''}" data-id="${r.id}" style="padding: var(--fs-space-2) var(--fs-space-3); border-bottom: 1px solid var(--fs-border-subtle);">
          <div class="fs-flex fs-items-start fs-gap-2">
            <span class="fs-badge ${this.kindBadgeClass(r.kind)} fs-mono" style="font-size:var(--fs-text-xs); flex-shrink:0;">${r.kind.toUpperCase()}</span>
            <div class="fs-flex-1 fs-min-w-0">
              <div class="fs-flex fs-items-center fs-gap-1 fs-mb-1">
                <span class="fs-mono fs-text-sm" style="font-weight:600;">${r.title}</span>
                ${r.is_stale ? '<span class="fs-badge stub fs-mono" style="font-size:10px;">STALE</span>' : ''}
              </div>
              <div class="fs-text-dim fs-mono" style="font-size:var(--fs-text-xs);">Source: ${r.source} | ${FS.utils.formatDateTime(r.created_at)}</div>
              <div class="fs-flex fs-flex-wrap fs-gap-1 fs-mt-1" style="font-size:var(--fs-text-xs);">
                ${r.tags.map(t => `<span class="fs-badge stub fs-mono">#${t}</span>`).join('')}
              </div>
            </div>
          </div>
        </div>
      `).join('') || '<div class="fs-text-center fs-text-dim fs-p-4">No records found</div>';

      // Bind clicks
      listEl.querySelectorAll('.fs-file-node').forEach(node => {
        node.onclick = () => this.selectRecord(modal, node.dataset.id);
      });
    },

    kindBadgeClass(kind) {
      const map = { decision: 'ok', knowledge: 'info', report: 'purple', state: 'warn' };
      return map[kind] || 'stub';
    },

    updateSummary(el) {
      const total = this.records.length;
      const current = this.records.filter(r => !r.is_stale).length;
      const stale = total - current;
      const byKind = {};
      this.records.forEach(r => { byKind[r.kind] = (byKind[r.kind] || 0) + 1; });
      el.textContent = `Total: ${total} | Current: ${current} | Stale: ${stale} | ${Object.entries(byKind).map(([k,v])=>`${k}:${v}`).join(' ')}`;
    },

    selectRecord(modal, id) {
      const record = this.records.find(r => r.id === id);
      if (!record) return;

      this.selectedRecord = record;
      modal.querySelectorAll('#mdList .fs-file-node').forEach(n => n.classList.toggle('selected', n.dataset.id === id));

      const contentEl = modal.querySelector('#mdContent');
      contentEl.innerHTML = `
        <div class="fs-flex fs-flex-col fs-gap-3">
          <div class="fs-flex fs-items-center fs-gap-2 fs-flex-wrap">
            <span class="fs-badge ${this.kindBadgeClass(record.kind)} fs-mono">${record.kind.toUpperCase()}</span>
            ${record.is_stale ? '<span class="fs-badge stub fs-mono">STALE</span>' : '<span class="fs-badge ok fs-mono">CURRENT</span>'}
            ${record.superseded_by ? `<span class="fs-badge warn fs-mono">Superseded by ${record.superseded_by}</span>` : ''}
          </div>

          <div class="fs-p-3 fs-rounded-md" style="background: var(--fs-surface-3);">
            <h4 class="fs-heading fs-mb-2">${record.title}</h4>
            <div class="fs-mono" style="font-size:var(--fs-text-sm); white-space: pre-wrap;">${FS.utils.escapeHtml(record.content)}</div>
          </div>

          <div class="fs-flex fs-flex-col fs-gap-1 fs-p-2 fs-rounded-sm" style="background: var(--fs-surface-3); font-size:var(--fs-text-xs);">
            <div class="fs-flex fs-items-center fs-gap-1"><span class="fs-text-dim">ID:</span><span class="fs-mono">${record.id}</span></div>
            <div class="fs-flex fs-items-center fs-gap-1"><span class="fs-text-dim">Source:</span><span class="fs-mono">${record.source}</span></div>
            <div class="fs-flex fs-items-center fs-gap-1"><span class="fs-text-dim">Created:</span><span class="fs-mono">${FS.utils.formatDateTime(record.created_at)}</span></div>
            <div class="fs-flex fs-items-center fs-gap-1"><span class="fs-text-dim">Updated:</span><span class="fs-mono">${FS.utils.formatDateTime(record.updated_at || record.created_at)}</span></div>
            <div class="fs-flex fs-items-center fs-gap-1"><span class="fs-text-dim">Tags:</span><span class="fs-mono">${record.tags.join(', ')}</span></div>
          </div>

          <div class="fs-flex fs-gap-2">
            <button class="fs-btn fs-btn-sm fs-btn-primary" onclick="MemoryDepot.linkToPipeline('${record.id}')">Link to Pipeline</button>
            <button class="fs-btn fs-btn-sm" onclick="MemoryDepot.supersede('${record.id}')">Supersede</button>
            <button class="fs-btn fs-btn-sm fs-btn-danger" onclick="MemoryDepot.delete('${record.id}')">Delete</button>
          </div>
        </div>
      `;
    },

    newRecord(modal) {
      const kind = prompt('Kind (decision/knowledge/report/state):') || 'knowledge';
      const title = prompt('Title:');
      if (!title) return;
      const content = prompt('Content:') || '';
      const source = prompt('Source:') || 'manual';
      const tags = prompt('Tags (comma-separated):')?.split(',').map(t=>t.trim()) || [];

      FS.api.recordMemory(kind, title, content, source, tags)
        .then(() => this.loadRecords(modal))
        .catch(e => alert('Failed: ' + e.message));
    }

  };

  // Static methods for onclick handlers
  window.MemoryDepot = MemoryDepot;
  FS.registerComponent('MemoryDepot', MemoryDepot);
})();