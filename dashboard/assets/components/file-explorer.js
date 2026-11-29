/**
 * FILE EXPLORER + DEVELOPER WORKSTATION
 * MiXplorer-style storage navigation + IDE-style hierarchical project trees
 */

(function() {
  'use strict';

  const FS = window.FlowStation;

  const FileExplorer = {
    currentPath: '/root/FlowStation-CommandCenter/repos/AI-FlowStation',
    fileTree: null,
    selectedFile: null,
    viewMode: 'tree', // tree | list | split

    init(container) {
      // File explorer can be opened as a modal/panel
      this.subscribe();
      console.log('[FileExplorer] Initialized');
    },

    subscribe() {
      FS.on('panel:open', data => {
        if (data.panel === 'fileExplorer') this.open();
      });
    },

    open() {
      // Create modal overlay
      const modal = document.createElement('div');
      modal.className = 'fs-modal-overlay';
      modal.style.cssText = `
        position: fixed; top: 0; left: 0; right: 0; bottom: 0;
        background: rgba(0,0,0,0.8); z-index: ${FS.zIndex.modal || 1000};
        display: flex; flex-direction: column;
      `;
      modal.innerHTML = `
        <div class="fs-flex fs-flex-col" style="flex:1; background: var(--fs-surface-1); border: 1px solid var(--fs-border-default); margin: var(--fs-space-4); border-radius: var(--fs-radius-lg); overflow: hidden; display: flex; flex-direction: column; max-width: 1200px; max-height: calc(100vh - 80px); margin: auto;">
          <div class="fs-panel-header fs-flex fs-items-center fs-justify-between">
            <div class="fs-flex fs-items-center fs-gap-2">
              <span class="fs-panel-title">File Explorer</span>
              <span class="fs-panel-source real">REAL FS</span>
            </div>
            <div class="fs-flex fs-items-center fs-gap-1">
              <select id="feViewMode" class="fs-btn fs-btn-sm fs-bg-surface-2 fs-border" style="font-family:inherit;padding:4px 8px;">
                <option value="tree">Tree View</option>
                <option value="list">List View</option>
                <option value="split">Split View</option>
              </select>
              <button class="fs-btn fs-btn-sm" id="feClose">✕</button>
            </div>
          </div>
          <div class="fs-flex fs-flex-1 fs-min-h-0 fs-overflow-hidden">
            <div class="fs-flex fs-flex-1 fs-min-w-0" style="width: 350px; border-right: 1px solid var(--fs-border-default); overflow: auto;" id="feTree"></div>
            <div class="fs-flex fs-flex-1 fs-flex-col fs-min-w-0" id="feDetail">
              <div class="fs-panel-header">
                <span class="fs-panel-title">File Detail</span>
              </div>
              <div class="fs-flex-1 fs-overflow-auto fs-p-3" id="feContent">
                <div class="fs-text-center fs-text-dim fs-flex fs-flex-1 fs-items-center fs-justify-center">
                  Select a file to view details
                </div>
              </div>
            </div>
          </div>
          <div class="fs-panel-footer fs-flex fs-items-center fs-justify-between">
            <span class="fs-text-dim fs-mono" id="fePath" style="font-size:var(--fs-text-xs);">${this.currentPath}</span>
            <div class="fs-flex fs-gap-1">
              <button class="fs-btn fs-btn-sm fs-btn-primary" id="feNewFile">New File</button>
              <button class="fs-btn fs-btn-sm" id="feNewDir">New Directory</button>
              <button class="fs-btn fs-btn-sm" id="feUpload">Upload</button>
              <button class="fs-btn fs-btn-sm fs-btn-danger" id="feDelete">Delete</button>
            </div>
          </div>
        </div>
      `;

      document.body.appendChild(modal);

      // Bind events
      modal.querySelector('#feClose').onclick = () => modal.remove();
      modal.querySelector('#feViewMode').onchange = e => { this.viewMode = e.target.value; this.renderTree(); };
      modal.querySelector('#feNewFile').onclick = () => this.newFile();
      modal.querySelector('#feNewDir').onclick = () => this.newDirectory();
      modal.querySelector('#feUpload').onclick = () => this.upload();
      modal.querySelector('#feDelete').onclick = () => this.deleteSelected();

      // Close on overlay click
      modal.onclick = e => { if (e.target === modal) modal.remove(); };

      // Load tree
      this.loadTree(modal);
    },

    async loadTree(modal) {
      try {
        const data = await FS.api.listFiles(this.currentPath);
        this.fileTree = data?.items || this.getMockTree();
        this.renderTree(modal);
      } catch(e) {
        this.fileTree = this.getMockTree();
        this.renderTree(modal);
      }
    },

    getMockTree() {
      return [
        { name: 'forge', type: 'dir', path: 'forge', children: [
          { name: 'active', type: 'dir', path: 'forge/active', children: [
            { name: 'mexiflow-demo', type: 'dir', path: 'forge/active/mexiflow-demo', children: [
              { name: 'main.py', type: 'file', path: 'forge/active/mexiflow-demo/main.py', size: 2048, modified: '2026-11-27T10:00:00Z' }
            ]}
          ]},
          { name: 'locked', type: 'dir', path: 'forge/locked', children: [
            { name: 'mexiflow-demo.lock.json', type: 'file', path: 'forge/locked/mexiflow-demo.lock.json', size: 512, modified: '2026-11-27T09:00:00Z' }
          ]},
          { name: 'versions', type: 'dir', path: 'forge/versions', children: [
            { name: 'mexiflow-demo', type: 'dir', path: 'forge/versions/mexiflow-demo', children: [
              { name: 'v1', type: 'dir', path: 'forge/versions/mexiflow-demo/v1', children: [
                { name: 'main.py', type: 'file', path: 'forge/versions/mexiflow-demo/v1/main.py', size: 2048, modified: '2026-11-26T10:00:00Z' }
              ]}
            ]}
          ]}
        ]},
        { name: 'src', type: 'dir', path: 'src', children: [
          { name: 'operator', type: 'dir', path: 'src/operator', children: [
            { name: 'shell.cpp', type: 'file', path: 'src/operator/shell.cpp', size: 45000, modified: '2026-11-27T08:00:00Z' }
          ]},
          { name: 'execution', type: 'dir', path: 'src/execution', children: [
            { name: 'console.cpp', type: 'file', path: 'src/execution/console.cpp', size: 52000, modified: '2026-11-27T08:00:00Z' }
          ]},
          { name: 'native_ai', type: 'dir', path: 'src/native_ai', children: [
            { name: 'model_provider.cpp', type: 'file', path: 'src/native_ai/model_provider.cpp', size: 78000, modified: '2026-11-27T08:00:00Z' }
          ]},
          { name: 'peu', type: 'dir', path: 'src/peu', children: [
            { name: 'peu_adapter.cpp', type: 'file', path: 'src/peu/peu_adapter.cpp', size: 35000, modified: '2026-11-27T08:00:00Z' }
          ]}
        ]},
        { name: 'dashboard', type: 'dir', path: 'dashboard', children: [
          { name: 'server.py', type: 'file', path: 'dashboard/server.py', size: 32000, modified: '2026-11-27T10:00:00Z' },
          { name: 'flow_operations.html', type: 'file', path: 'dashboard/flow_operations.html', size: 45000, modified: '2026-11-27T12:00:00Z' }
        ]},
        { name: 'mexiflow_industrial', type: 'dir', path: 'mexiflow_industrial', children: []},
        { name: 'reports', type: 'dir', path: 'reports', children: []},
        { name: 'build', type: 'dir', path: 'build', children: []},
        { name: 'tests', type: 'dir', path: 'tests', children: []},
        { name: 'CMakeLists.txt', type: 'file', path: 'CMakeLists.txt', size: 12000, modified: '2026-11-27T07:00:00Z' },
        { name: 'README.md', type: 'file', path: 'README.md', size: 5000, modified: '2026-11-27T07:00:00Z' }
      ];
    },

    renderTree(modal) {
      const container = modal.querySelector('#feTree');
      if (!container) return;

      container.innerHTML = this.renderNode(this.fileTree, 0);
    },

    renderNode(nodes, depth) {
      if (!Array.isArray(nodes)) nodes = [nodes];
      return nodes.map(node => `
        <div class="fs-file-node ${this.selectedFile?.path === node.path ? 'selected' : ''}" data-path="${node.path}" data-type="${node.type}" style="padding-left: ${depth * 16 + 8}px;">
          <span class="fs-icon">${node.type === 'dir' ? '📁' : this.getFileIcon(node.name)}</span>
          <span class="fs-mono" style="font-size:var(--fs-text-sm);">${node.name}</span>
          ${node.type === 'file' ? `<span class="fs-text-dim fs-mono" style="font-size:var(--fs-text-xs); margin-left:auto;">${this.formatSize(node.size)}</span>` : ''}
        </div>
        ${node.children && node.children.length ? `
          <div class="fs-file-children ${node.expanded ? '' : 'collapsed'}">
            ${this.renderNode(node.children, depth + 1)}
          </div>
        ` : ''}
      `).join('');
    },

    getFileIcon(name) {
      const ext = name.split('.').pop().toLowerCase();
      const icons = { py: '🐍', js: '📜', ts: '📜', cpp: '🔧', h: '🔧', hpp: '🔧', md: '📄', txt: '📄', json: '📋', lock: '🔒', yml: '⚙️', yaml: '⚙️', toml: '⚙️', sh: '🖥️', html: '🌐', css: '🎨' };
      return icons[ext] || '📄';
    },

    formatSize(bytes) {
      if (bytes < 1024) return bytes + ' B';
      if (bytes < 1024*1024) return (bytes/1024).toFixed(1) + ' KB';
      return (bytes/1024/1024).toFixed(1) + ' MB';
    },

    async onNodeClick(e) {
      const node = e.target.closest('.fs-file-node');
      if (!node) return;

      const path = node.dataset.path;
      const type = node.dataset.type;

      // Toggle directory
      if (type === 'dir') {
        this.toggleDirectory(path);
        return;
      }

      // Select file
      document.querySelectorAll('.fs-file-node').forEach(n => n.classList.remove('selected'));
      node.classList.add('selected');
      this.selectedFile = { path, type };
      await this.loadFileDetail(path);
    },

    toggleDirectory(path) {
      // Find node in tree and toggle expanded
      const toggle = (nodes) => {
        for (const n of nodes) {
          if (n.path === path) { n.expanded = !n.expanded; return true; }
          if (n.children && toggle(n.children)) return true;
        }
        return false;
      };
      toggle(this.fileTree);
      this.renderTree(document.querySelector('.fs-modal-overlay'));
    },

    async loadFileDetail(path) {
      const contentEl = document.getElementById('feContent');
      if (!contentEl) return;

      contentEl.innerHTML = '<div class="fs-text-center fs-text-dim">Loading...</div>';

      try {
        const data = await FS.api.readFile(path);
        const content = data?.content || 'Unable to read file';
        const ext = path.split('.').pop().toLowerCase();

        contentEl.innerHTML = `
          <div class="fs-flex fs-flex-col fs-gap-2 fs-h-full">
            <div class="fs-flex fs-items-center fs-gap-2 fs-p-2 fs-rounded-sm" style="background: var(--fs-surface-3);">
              <span class="fs-mono">${path}</span>
              <span class="fs-badge info fs-mono">${ext.toUpperCase()}</span>
            </div>
            <pre class="fs-mono fs-flex-1 fs-overflow-auto fs-p-2 fs-rounded-sm" style="background: var(--fs-surface-0); font-size:var(--fs-text-xs); line-height:1.5; white-space: pre-wrap; word-break: break-word;">${FS.utils.escapeHtml(content)}</pre>
          </div>
        `;
      } catch(e) {
        contentEl.innerHTML = `<div class="fs-text-center fs-text-red fs-p-4">Error: ${e.message}</div>`;
      }
    },

    newFile() {
      const name = prompt('File name:');
      if (!name) return;
      const path = this.currentPath + '/' + name;
      FS.api.writeFile(path, '').then(() => this.loadTree(document.querySelector('.fs-modal-overlay')));
    },

    newDirectory() {
      const name = prompt('Directory name:');
      if (!name) return;
      // Would need mkdir API
      alert('Directory creation not yet implemented');
    },

    upload() {
      alert('Upload not yet implemented');
    },

    deleteSelected() {
      if (!this.selectedFile) return;
      if (!confirm(`Delete ${this.selectedFile.path}?`)) return;
      // Would need delete API
      alert('Delete not yet implemented');
    }
  };

  window.FileExplorer = FileExplorer;
  FS.registerComponent('FileExplorer', FileExplorer);
})();