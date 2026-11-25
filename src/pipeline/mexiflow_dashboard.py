#!/usr/bin/env python3
"""
MexiFLOW Industrial — Local Dashboard Server
Lightweight HTTP server serving real-time system status.
No external dependencies beyond stdlib + rich (for terminal).
"""

import argparse
import json
import os
import sys
import threading
import time
from datetime import datetime, timezone
from http.server import HTTPServer, SimpleHTTPRequestHandler
from pathlib import Path
from typing import Any, Dict, List, Optional
from urllib.parse import urlparse, parse_qs

# Add repo root to path for imports
sys.path.insert(0, str(Path(__file__).parent.parent.parent))

# ─── ANSI Colors (for terminal logs) ───
CYAN   = "\033[96m"
GREEN  = "\033[92m"
YELLOW = "\033[93m"
RED    = "\033[91m"
BOLD   = "\033[1m"
RESET  = "\033[0m"
DIM    = "\033[2m"

# ─── Configuration ───
DEFAULT_HOST = "0.0.0.0"
DEFAULT_PORT = 8080


class MexiFlowDashboard:
    """Main dashboard data collector and state manager."""
    
    def __init__(self, repo_root: Path):
        self.repo_root = repo_root
        self.start_time = time.time()
        self._lock = threading.Lock()
        self._cached_data: Optional[Dict] = None
        self._cache_time = 0
        self.cache_ttl = 2.0  # seconds
    
    def collect_status(self) -> Dict[str, Any]:
        """Collect all system status data."""
        with self._lock:
            now = time.time()
            if self._cached_data and (now - self._cache_time) < self.cache_ttl:
                return self._cached_data
            
            data = {
                "timestamp": datetime.now(timezone.utc).isoformat(),
                "uptime_seconds": now - self.start_time,
                "identity": self._get_identity(),
                "pipeline": self._get_pipeline_status(),
                "rooms": self._get_rooms_status(),
                "engine": self._get_engine_status(),
                "security": self._get_security_status(),
                "resources": self._get_resource_status(),
                "audit": self._get_recent_audit(),
            }
            
            self._cached_data = data
            self._cache_time = now
            return data
    
    def _get_identity(self) -> Dict[str, str]:
        return {
            "name": "MexiFLOW Industrial",
            "version": "1.0.0",
            "platform": "AI-FlowStation",
            "security": "Sovereign PEU | FC_FLOW MESH",
            "founder": "Juan Jaime Rivera Zamorano",
            "mode": "LOCAL_DEVELOPMENT",
        }
    
    def _get_pipeline_status(self) -> Dict[str, Any]:
        phases = [
            ("Phase 1 — Forge", "forge"),
            ("Phase 2 — Split", "splitter"),
            ("Phase 3 — Sort", "sorter"),
            ("Phase 4 — Integrate", "integration"),
        ]
        
        result = {}
        for name, path in phases:
            phase_path = self.repo_root / path
            if phase_path.exists():
                files = list(phase_path.rglob("*"))
                file_count = len([f for f in files if f.is_file()])
                result[name] = {
                    "status": "active",
                    "files": file_count,
                    "path": str(path),
                }
            else:
                result[name] = {
                    "status": "not_initialized",
                    "files": 0,
                    "path": str(path),
                }
        return result
    
    def _get_rooms_status(self) -> List[Dict[str, Any]]:
        rooms_config = {
            "room-0": "Sovereign Fuel",
            "room-1": "CypheReign",
            "room-2": "Lawgic",
            "room-3": "Retribution",
            "room-4": "Sniper",
            "room-5": "The Forge",
            "mexiflow-demo": "MexiFLOW Demo",
        }
        
        result = []
        for folder, name in rooms_config.items():
            room_path = self.repo_root / "integration" / folder
            locked_path = self.repo_root / "forge" / "locked" / f"{folder}.lock.json"
            version_path = self.repo_root / "forge" / "versions" / folder
            
            status = "empty"
            modules = 0
            locked = False
            versions = 0
            
            if room_path.exists():
                cpp_files = list(room_path.rglob("*.cpp"))
                py_files = list(room_path.rglob("*.py"))
                modules = len(cpp_files) + len(py_files)
                if modules > 0:
                    status = "active"
                else:
                    status = "initialized"
            
            if locked_path.exists():
                locked = True
                try:
                    lock_data = json.loads(locked_path.read_text())
                    status = "locked"
                except Exception:
                    pass
            
            if version_path.exists():
                versions = len([d for d in version_path.iterdir() if d.is_dir()])
            
            result.append({
                "id": folder,
                "name": name,
                "status": status,
                "modules": modules,
                "locked": locked,
                "versions": versions,
                "path": str(room_path.relative_to(self.repo_root)) if room_path.exists() else None,
            })
        
        return result
    
    def _get_engine_status(self) -> Dict[str, Any]:
        cores = []
        active_count = 0
        
        for core_num in range(1, 9):
            core_path = self.repo_root / "engine" / f"core-{core_num}"
            if core_path.exists():
                files = list(core_path.rglob("*"))
                file_count = len([f for f in files if f.is_file()])
                if file_count > 0:
                    cores.append({
                        "id": core_num,
                        "status": "active",
                        "files": file_count,
                    })
                    active_count += 1
                else:
                    cores.append({"id": core_num, "status": "idle", "files": 0})
            else:
                cores.append({"id": core_num, "status": "idle", "files": 0})
        
        return {
            "total": 8,
            "active": active_count,
            "idle": 8 - active_count,
            "cores": cores,
        }
    
    def _get_security_status(self) -> Dict[str, Any]:
        # Check PEU status
        peu_status = "unknown"
        pin_file = self.repo_root / "shared" / ".pin"
        session_file = self.repo_root / "shared" / ".session"
        audit_file = self.repo_root / "shared" / "audit.log"
        
        if pin_file.exists():
            peu_status = "configured"
        else:
            peu_status = "not_configured"
        
        session_active = False
        session_expires = None
        if session_file.exists():
            try:
                session = json.loads(session_file.read_text())
                session_active = session.get("active", False) and time.time() < session.get("expires_at", 0)
                if session_active:
                    session_expires = datetime.fromtimestamp(session["expires_at"], tz=timezone.utc).isoformat()
            except Exception:
                pass
        
        # Count audit entries
        audit_count = 0
        if audit_file.exists():
            try:
                audit_count = len(audit_file.read_text().strip().split("\n"))
            except Exception:
                pass
        
        return {
            "peu_status": peu_status,
            "session_active": session_active,
            "session_expires": session_expires,
            "audit_entries": audit_count,
            "workstation_locked": not session_active,
        }
    
    def _get_resource_status(self) -> Dict[str, Any]:
        import shutil
        
        # Disk usage
        total, used, free = shutil.disk_usage(self.repo_root)
        
        # Memory (if available)
        mem_info = {}
        try:
            with open("/proc/meminfo") as f:
                for line in f:
                    if line.startswith(("MemTotal:", "MemAvailable:", "MemFree:")):
                        key, val = line.split(":")
                        mem_info[key.lower().replace("mem", "").strip("_")] = val.strip()
        except Exception:
            pass
        
        # CPU load
        load_avg = os.getloadavg() if hasattr(os, "getloadavg") else (0, 0, 0)
        
        return {
            "disk": {
                "total_gb": round(total / (1024**3), 2),
                "used_gb": round(used / (1024**3), 2),
                "free_gb": round(free / (1024**3), 2),
                "usage_percent": round(used / total * 100, 1),
            },
            "memory": mem_info,
            "load_average": {
                "1m": load_avg[0],
                "5m": load_avg[1],
                "15m": load_avg[2],
            },
            "python_version": sys.version.split()[0],
            "platform": sys.platform,
        }
    
    def _get_recent_audit(self, limit: int = 10) -> List[Dict[str, Any]]:
        audit_file = self.repo_root / "shared" / "audit.log"
        if not audit_file.exists():
            return []
        
        entries = []
        try:
            lines = audit_file.read_text().strip().split("\n")
            for line in lines[-limit:]:
                if line.strip():
                    try:
                        entries.append(json.loads(line))
                    except Exception:
                        pass
        except Exception:
            pass
        
        return entries[::-1]  # Most recent first


class DashboardHandler(SimpleHTTPRequestHandler):
    """HTTP request handler for the dashboard."""
    
    dashboard: Optional[MexiFlowDashboard] = None
    
    def __init__(self, *args, **kwargs):
        # Set directory for static files
        self.repo_root = Path(__file__).parent.parent.parent
        super().__init__(*args, directory=str(self.repo_root), **kwargs)
    
    def do_GET(self):
        parsed = urlparse(self.path)
        path = parsed.path
        
        # API endpoints
        if path == "/api/status":
            self._serve_json(self.dashboard.collect_status())
            return
        elif path == "/api/pipeline":
            self._serve_json(self.dashboard.collect_status()["pipeline"])
            return
        elif path == "/api/rooms":
            self._serve_json(self.dashboard.collect_status()["rooms"])
            return
        elif path == "/api/engine":
            self._serve_json(self.dashboard.collect_status()["engine"])
            return
        elif path == "/api/security":
            self._serve_json(self.dashboard.collect_status()["security"])
            return
        elif path == "/api/resources":
            self._serve_json(self.dashboard.collect_status()["resources"])
            return
        elif path == "/api/audit":
            self._serve_json(self.dashboard.collect_status()["audit"])
            return
        elif path == "/api/identity":
            self._serve_json(self.dashboard.collect_status()["identity"])
            return
        
        # Static files / HTML
        if path == "/" or path == "/index.html":
            self._serve_dashboard_html()
            return
        elif path == "/favicon.ico":
            self._serve_favicon()
            return
        
        # Try to serve static file
        super().do_GET()
    
    def _serve_json(self, data: Any):
        self.send_response(200)
        self.send_header("Content-Type", "application/json")
        self.send_header("Access-Control-Allow-Origin", "*")
        self.end_headers()
        self.wfile.write(json.dumps(data, indent=2).encode())
    
    def _serve_dashboard_html(self):
        html = self._generate_dashboard_html()
        self.send_response(200)
        self.send_header("Content-Type", "text/html; charset=utf-8")
        self.end_headers()
        self.wfile.write(html.encode())
    
    def _serve_favicon(self):
        # Simple SVG favicon
        svg = '''<svg xmlns="http://www.w3.org/2000/svg" viewBox="0 0 32 32"><rect fill="#00d4aa" width="32" height="32" rx="4"/><text x="16" y="22" text-anchor="middle" fill="white" font-size="16" font-weight="bold">M</text></svg>'''
        self.send_response(200)
        self.send_header("Content-Type", "image/svg+xml")
        self.end_headers()
        self.wfile.write(svg.encode())
    
    def _generate_dashboard_html(self) -> str:
        return '''<!DOCTYPE html>
<html lang="en">
<head>
    <meta charset="UTF-8">
    <meta name="viewport" content="width=device-width, initial-scale=1.0, user-scalable=yes">
    <title>MexiFLOW Industrial — Dashboard</title>
    <style>
        * { box-sizing: border-box; margin: 0; padding: 0; }
        :root {
            --bg: #0a0f1a;
            --bg-elevated: #111827;
            --border: #1e293b;
            --text: #e2e8f0;
            --text-dim: #64748b;
            --accent: #00d4aa;
            --accent-dim: #00d4aa33;
            --warning: #fbbf24;
            --danger: #ef4444;
            --success: #22c55e;
            --info: #3b82f6;
        }
        @media (prefers-color-scheme: light) {
            :root {
                --bg: #f8fafc;
                --bg-elevated: #ffffff;
                --border: #e2e8f0;
                --text: #1e293b;
                --text-dim: #64748b;
            }
        }
        body {
            font-family: -apple-system, BlinkMacSystemFont, 'Segoe UI', Roboto, 'JetBrains Mono', monospace;
            background: var(--bg);
            color: var(--text);
            min-height: 100vh;
            line-height: 1.5;
        }
        .container { max-width: 1200px; margin: 0 auto; padding: 16px; }
        
        /* Header */
        header {
            display: flex; align-items: center; justify-content: space-between;
            padding: 16px 0; border-bottom: 1px solid var(--border);
            margin-bottom: 16px; flex-wrap: wrap; gap: 12px;
        }
        .logo { display: flex; align-items: center; gap: 12px; }
        .logo-mark {
            width: 40px; height: 40px; border-radius: 8px;
            background: linear-gradient(135deg, #00d4aa, #0099ff);
            display: flex; align-items: center; justify-content: center;
            font-weight: 800; font-size: 18px; color: #0a0f1a;
        }
        .logo-text h1 { font-size: 18px; font-weight: 700; letter-spacing: -0.5px; }
        .logo-text span { font-size: 11px; color: var(--text-dim); text-transform: uppercase; letter-spacing: 1px; }
        .status-badge {
            display: inline-flex; align-items: center; gap: 6px;
            padding: 6px 12px; border-radius: 20px; font-size: 11px; font-weight: 600;
            background: var(--accent-dim); color: var(--accent);
        }
        .status-badge .dot { width: 8px; height: 8px; border-radius: 50%; background: var(--accent); animation: pulse 2s infinite; }
        @keyframes pulse { 0%, 100% { opacity: 1; } 50% { opacity: 0.4; } }
        
        /* Grid */
        .grid { display: grid; gap: 16px; }
        @media (min-width: 640px) { .grid { grid-template-columns: repeat(2, 1fr); } }
        @media (min-width: 1024px) { .grid { grid-template-columns: repeat(3, 1fr); } }
        
        /* Cards */
        .card {
            background: var(--bg-elevated); border: 1px solid var(--border);
            border-radius: 12px; padding: 16px;
            transition: border-color 0.2s, box-shadow 0.2s;
        }
        .card:hover { border-color: var(--accent-dim); box-shadow: 0 0 0 1px var(--accent-dim); }
        .card-header { display: flex; align-items: center; justify-content: space-between; margin-bottom: 12px; }
        .card-title { font-size: 13px; font-weight: 600; text-transform: uppercase; letter-spacing: 0.5px; color: var(--text-dim); }
        .card-icon { width: 20px; height: 20px; opacity: 0.7; }
        
        /* Pipeline */
        .pipeline-phase { display: flex; align-items: center; gap: 12px; padding: 10px 0; border-bottom: 1px solid var(--border); }
        .pipeline-phase:last-child { border-bottom: none; }
        .phase-indicator { width: 10px; height: 10px; border-radius: 50%; flex-shrink: 0; }
        .phase-indicator.active { background: var(--success); box-shadow: 0 0 8px var(--success); }
        .phase-indicator.idle { background: var(--border); }
        .phase-info { flex: 1; min-width: 0; }
        .phase-name { font-size: 13px; font-weight: 500; white-space: nowrap; overflow: hidden; text-overflow: ellipsis; }
        .phase-detail { font-size: 11px; color: var(--text-dim); }
        
        /* Rooms */
        .room-row { display: flex; align-items: center; gap: 10px; padding: 8px 0; border-bottom: 1px solid var(--border); }
        .room-row:last-child { border-bottom: none; }
        .room-status { width: 10px; height: 10px; border-radius: 50%; flex-shrink: 0; }
        .room-status.active { background: var(--success); }
        .room-status.locked { background: var(--info); }
        .room-status.initialized { background: var(--warning); }
        .room-status.empty { background: var(--border); }
        .room-info { flex: 1; min-width: 0; }
        .room-name { font-size: 12px; font-weight: 500; white-space: nowrap; overflow: hidden; text-overflow: ellipsis; }
        .room-meta { font-size: 10px; color: var(--text-dim); }
        .room-lock { font-size: 10px; color: var(--info); }
        
        /* Engine */
        .engine-cores { display: flex; flex-wrap: wrap; gap: 6px; }
        .core { width: 36px; height: 36px; border-radius: 8px; display: flex; align-items: center; justify-content: center; font-size: 11px; font-weight: 600; }
        .core.active { background: var(--accent-dim); color: var(--accent); border: 1px solid var(--accent); }
        .core.idle { background: var(--border); color: var(--text-dim); }
        
        /* Security */
        .security-row { display: flex; justify-content: space-between; padding: 8px 0; border-bottom: 1px solid var(--border); }
        .security-row:last-child { border-bottom: none; }
        .security-label { font-size: 12px; color: var(--text-dim); }
        .security-value { font-size: 12px; font-weight: 500; font-family: 'JetBrains Mono', monospace; }
        .security-value.locked { color: var(--danger); }
        .security-value.unlocked { color: var(--success); }
        .security-value.configured { color: var(--success); }
        .security-value.not_configured { color: var(--warning); }
        
        /* Resources */
        .resource-bar { height: 6px; background: var(--border); border-radius: 3px; overflow: hidden; margin: 8px 0; }
        .resource-fill { height: 100%; border-radius: 3px; transition: width 0.3s; }
        .resource-fill.disk { background: var(--info); }
        .resource-fill.cpu { background: var(--accent); }
        .resource-fill.mem { background: var(--warning); }
        .resource-label { display: flex; justify-content: space-between; font-size: 11px; margin-bottom: 4px; }
        
        /* Audit */
        .audit-entry { padding: 8px 0; border-bottom: 1px solid var(--border); font-size: 11px; }
        .audit-entry:last-child { border-bottom: none; }
        .audit-time { color: var(--text-dim); font-family: 'JetBrains Mono', monospace; }
        .audit-action { color: var(--accent); font-weight: 500; margin: 0 8px; }
        .audit-detail { color: var(--text-dim); }
        
        /* Footer */
        footer { margin-top: 24px; padding-top: 16px; border-top: 1px solid var(--border); text-align: center; color: var(--text-dim); font-size: 11px; }
        
        /* Loading */
        .loading { display: flex; align-items: center; justify-content: center; height: 100px; color: var(--text-dim); }
        .spinner { width: 24px; height: 24px; border: 2px solid var(--border); border-top-color: var(--accent); border-radius: 50%; animation: spin 1s linear infinite; margin-right: 12px; }
        @keyframes spin { to { transform: rotate(360deg); } }
        
        /* Error */
        .error { padding: 24px; text-align: center; color: var(--danger); }
    </style>
</head>
<body>
    <div class="container">
        <header>
            <div class="logo">
                <div class="logo-mark">M</div>
                <div class="logo-text">
                    <h1>MexiFLOW Industrial</h1>
                    <span>AI-FlowStation | Sovereign PEU | FC_FLOW MESH</span>
                </div>
            </div>
            <div class="status-badge">
                <span class="dot"></span>
                <span id="connection-status">Connected</span>
            </div>
        </header>
        
        <div class="grid" id="dashboard-grid">
            <div class="loading"><div class="spinner"></div>Loading dashboard...</div>
        </div>
        
        <footer>
            <p>MexiFLOW Industrial — Local Development Dashboard</p>
            <p>Sovereign PEU Protected | Operator Controlled | No Cloud Dependencies</p>
        </footer>
    </div>
    
    <script>
        // ─── Configuration ───
        const API_BASE = '/api';
        const REFRESH_INTERVAL = 3000; // 3 seconds
        
        // ─── State ───
        let connected = true;
        let refreshTimer = null;
        
        // ─── DOM Helpers ───
        const $ = (sel, ctx = document) => ctx.querySelector(sel);
        const $$ = (sel, ctx = document) => [...ctx.querySelectorAll(sel)];
        
        function createCard(title, iconSvg, content) {
            return `
                <div class="card">
                    <div class="card-header">
                        <span class="card-title">${title}</span>
                        <span class="card-icon">${iconSvg}</span>
                    </div>
                    <div class="card-content">${content}</div>
                </div>
            `;
        }
        
        // ─── SVG Icons ───
        const ICONS = {
            pipeline: '<svg viewBox="0 0 24 24" fill="none" stroke="currentColor" stroke-width="2"><path d="M3 3h18v18H3z"/><path d="M7 7h10v10H7z"/></svg>',
            rooms: '<svg viewBox="0 0 24 24" fill="none" stroke="currentColor" stroke-width="2"><rect x="3" y="3" width="7" height="7" rx="1"/><rect x="14" y="3" width="7" height="7" rx="1"/><rect x="3" y="14" width="7" height="7" rx="1"/><rect x="14" y="14" width="7" height="7" rx="1"/></svg>',
            engine: '<svg viewBox="0 0 24 24" fill="none" stroke="currentColor" stroke-width="2"><circle cx="12" cy="12" r="10"/><path d="M12 6v6l4 2"/></svg>',
            security: '<svg viewBox="0 0 24 24" fill="none" stroke="currentColor" stroke-width="2"><rect x="3" y="11" width="18" height="11" rx="2"/><path d="M7 11V7a5 5 0 0 1 10 0v4"/></svg>',
            resources: '<svg viewBox="0 0 24 24" fill="none" stroke="currentColor" stroke-width="2"><polyline points="22 12 18 12 15 21 9 3 6 12 2 12"/></svg>',
            audit: '<svg viewBox="0 0 24 24" fill="none" stroke="currentColor" stroke-width="2"><path d="M14 2H6a2 2 0 0 0-2 2v16a2 2 0 0 0 2 2h12a2 2 0 0 0 2-2V8z"/><polyline points="14 2 14 8 20 8"/><line x1="16" y1="13" x2="8" y2="13"/><line x1="16" y1="17" x2="8" y2="17"/><polyline points="10 9 9 9 8 9"/></svg>',
        };
        
        // ─── Render Functions ───
        function renderPipeline(data) {
            const phases = Object.entries(data).map(([name, info]) => `
                <div class="pipeline-phase">
                    <div class="phase-indicator ${info.status === 'active' ? 'active' : 'idle'}"></div>
                    <div class="phase-info">
                        <div class="phase-name">${name}</div>
                        <div class="phase-detail">${info.files} files · ${info.path}</div>
                    </div>
                </div>
            `).join('');
            return phases;
        }
        
        function renderRooms(rooms) {
            const rows = rooms.map(room => `
                <div class="room-row">
                    <div class="room-status ${room.status}"></div>
                    <div class="room-info">
                        <div class="room-name">${room.name} <span style="font-weight:400;color:var(--text-dim)">(${room.id})</span></div>
                        <div class="room-meta">${room.modules} modules · ${room.versions} versions</div>
                    </div>
                    ${room.locked ? '<span class="room-lock">🔒 LOCKED</span>' : ''}
                </div>
            `).join('');
            return rows;
        }
        
        function renderEngine(engine) {
            const cores = engine.cores.map(core => `
                <div class="core ${core.status}">${core.id}</div>
            `).join('');
            return `
                <div style="margin-bottom:8px">
                    <span style="color:var(--text-dim)">Active: ${engine.active}/8</span>
                    <span style="margin-left:16px;color:var(--text-dim)">Idle: ${engine.idle}/8</span>
                </div>
                <div class="engine-cores">${cores}</div>
            `;
        }
        
        function renderSecurity(sec) {
            const rows = [
                { label: 'PEU Status', value: sec.peu_status, class: sec.peu_status === 'configured' ? 'configured' : 'not_configured' },
                { label: 'Workstation', value: sec.workstation_locked ? 'LOCKED' : 'UNLOCKED', class: sec.workstation_locked ? 'locked' : 'unlocked' },
                { label: 'Session', value: sec.session_active ? 'ACTIVE' : 'INACTIVE', class: sec.session_active ? 'unlocked' : 'locked' },
                { label: 'Audit Entries', value: sec.audit_entries, class: '' },
            ].map(r => `
                <div class="security-row">
                    <span class="security-label">${r.label}</span>
                    <span class="security-value ${r.class}">${r.value}</span>
                </div>
            `).join('');
            
            let expiryHtml = '';
            if (sec.session_expires) {
                expiryHtml = `<div class="security-row" style="border-top:1px solid var(--border);margin-top:8px;padding-top:8px;">
                    <span class="security-label">Expires</span>
                    <span class="security-value">${new Date(sec.session_expires).toLocaleString()}</span>
                </div>`;
            }
            
            return rows + expiryHtml;
        }
        
        function renderResources(res) {
            const disk = res.disk;
            const cpu = res.load_average;
            const bars = [
                { label: 'Disk Usage', value: disk.usage_percent, class: 'disk', max: 100 },
                { label: 'CPU Load (1m)', value: Math.min((cpu['1m'] / 4) * 100, 100), class: 'cpu', max: 100 },
                { label: 'CPU Load (5m)', value: Math.min((cpu['5m'] / 4) * 100, 100), class: 'cpu', max: 100 },
            ].map(b => `
                <div>
                    <div class="resource-label"><span>${b.label}</span><span>${b.value.toFixed(1)}%</span></div>
                    <div class="resource-bar"><div class="resource-fill ${b.class}" style="width:${b.value}%"></div></div>
                </div>
            `).join('');
            
            const mem = res.memory;
            let memHtml = '';
            if (mem.Total && mem.Available) {
                const total = parseInt(mem.Total.replace('kB', '')) * 1024;
                const avail = parseInt(mem.Available.replace('kB', '')) * 1024;
                const usedPct = ((total - avail) / total * 100).toFixed(1);
                memHtml = `
                    <div>
                        <div class="resource-label"><span>Memory Usage</span><span>${usedPct}%</span></div>
                        <div class="resource-bar"><div class="resource-fill mem" style="width:${usedPct}%"></div></div>
                    </div>
                `;
            }
            
            return bars + memHtml + `
                <div style="margin-top:12px;font-size:11px;color:var(--text-dim)">
                    <div>Disk: ${disk.used_gb}GB / ${disk.total_gb}GB (${disk.free_gb}GB free)</div>
                    <div>Platform: ${res.platform} · Python ${res.python_version}</div>
                </div>
            `;
        }
        
        function renderAudit(audit) {
            if (!audit.length) {
                return '<div class="audit-entry" style="text-align:center;color:var(--text-dim)">No audit entries</div>';
            }
            return audit.map(entry => `
                <div class="audit-entry">
                    <span class="audit-time">${new Date(entry.ts).toLocaleTimeString()}</span>
                    <span class="audit-action">${entry.action}</span>
                    <span class="audit-detail">${entry.room || ''} ${entry.detail || ''}</span>
                </div>
            `).join('');
        }
        
        // ─── Main Render ───
        function renderDashboard(data) {
            const grid = $('#dashboard-grid');
            grid.innerHTML = `
                ${createCard('Pipeline Status', ICONS.pipeline, `<div id="pipeline-content">${renderPipeline(data.pipeline)}</div>`)}
                ${createCard('Mesh Rooms', ICONS.rooms, `<div id="rooms-content">${renderRooms(data.rooms)}</div>`)}
                ${createCard('8-Core Engine', ICONS.engine, `<div id="engine-content">${renderEngine(data.engine)}</div>`)}
                ${createCard('Security', ICONS.security, `<div id="security-content">${renderSecurity(data.security)}</div>`)}
                ${createCard('Resources', ICONS.resources, `<div id="resources-content">${renderResources(data.resources)}</div>`)}
                ${createCard('Recent Audit', ICONS.audit, `<div id="audit-content">${renderAudit(data.audit)}</div>`)}
            `;
        }
        
        // ─── Data Fetching ───
        async function fetchStatus() {
            try {
                const resp = await fetch(`${API_BASE}/status`, { cache: 'no-store' });
                if (!resp.ok) throw new Error(`HTTP ${resp.status}`);
                const data = await resp.json();
                renderDashboard(data);
                updateConnectionStatus(true);
            } catch (err) {
                console.error('Fetch failed:', err);
                updateConnectionStatus(false);
            }
        }
        
        function updateConnectionStatus(ok) {
            connected = ok;
            const el = $('#connection-status');
            const dot = $('.status-badge .dot');
            if (ok) {
                el.textContent = 'Connected';
                dot.style.background = 'var(--accent)';
                dot.style.animation = 'pulse 2s infinite';
            } else {
                el.textContent = 'Disconnected';
                dot.style.background = 'var(--danger)';
                dot.style.animation = 'none';
            }
        }
        
        // ─── Refresh Loop ───
        function startRefresh() {
            fetchStatus();
            refreshTimer = setInterval(fetchStatus, REFRESH_INTERVAL);
        }
        
        function stopRefresh() {
            if (refreshTimer) clearInterval(refreshTimer);
        }
        
        // ─── Lifecycle ───
        document.addEventListener('visibilitychange', () => {
            if (document.hidden) stopRefresh();
            else startRefresh();
        });
        
        window.addEventListener('beforeunload', stopRefresh);
        
        // ─── Init ───
        startRefresh();
    </script>
</body>
</html>'''


def run_server(host: str, port: int, repo_root: Path):
    """Run the HTTP server."""
    global dashboard_instance
    dashboard_instance = MexiFlowDashboard(repo_root)
    DashboardHandler.dashboard = dashboard_instance
    
    server = HTTPServer((host, port), DashboardHandler)
    
    print(f"{CYAN}{BOLD}")
    print(f"╔═══════════════════════════════════════════════════════════════════╗")
    print(f"║  MexiFLOW Industrial Dashboard                                     ║")
    print(f"║  Serving on http://{host}:{port:<5}                                      ║")
    print(f"║  Repository: {str(repo_root):<50}║")
    print(f"╚═══════════════════════════════════════════════════════════════════╝")
    print(f"{RESET}")
    
    try:
        server.serve_forever()
    except KeyboardInterrupt:
        print(f"\n{YELLOW}Shutting down...{RESET}")
    finally:
        server.server_close()


# ─── CLI Entry Point ───
dashboard_instance: Optional[MexiFlowDashboard] = None


def main():
    parser = argparse.ArgumentParser(description="MexiFLOW Industrial Dashboard Server")
    parser.add_argument("--host", default=DEFAULT_HOST, help="Host to bind to")
    parser.add_argument("--port", type=int, default=DEFAULT_PORT, help="Port to bind to")
    parser.add_argument("--repo-root", type=Path, required=True, help="Repository root path")
    
    args = parser.parse_args()
    
    run_server(args.host, args.port, args.repo_root.resolve())


if __name__ == "__main__":
    main()