#!/usr/bin/env python3
"""
MexiFLOW Industrial — Local Dashboard Server
Lightweight HTTP server for real-time runtime, service, and system state display.
Runs on Debian/Termux/Android without desktop dependencies.
"""

import json
import time
import threading
import subprocess
import os
import sys
from pathlib import Path
from http.server import HTTPServer, BaseHTTPRequestHandler
from urllib.parse import urlparse, parse_qs
import socket

# Add AI-FlowStation build libs to path for potential C++ integration
sys.path.insert(0, str(Path(__file__).parent.parent / "build"))

# Try to import compute resource detection
try:
    from native_ai import ComputeResourceManager
    HAS_NATIVE_AI = True
except ImportError:
    HAS_NATIVE_AI = False

# Global state
DASHBOARD_STATE = {
    "started_at": time.time(),
    "version": "0.1.0-mission025",
    "identity": "MexiFLOW Industrial",
    "runtime": {},
    "services": {},
    "system": {},
    "demo_mode": True,
    "demo_data_label": "[DEMO DATA]",
}

class MexiFlowHandler(BaseHTTPRequestHandler):
    """HTTP request handler for MexiFLOW Industrial dashboard."""

    def do_GET(self):
        parsed = urlparse(self.path)
        path = parsed.path

        if path == "/" or path == "/index.html":
            self.serve_dashboard()
        elif path == "/api/state":
            self.serve_api_state()
        elif path == "/api/runtime":
            self.serve_api_runtime()
        elif path == "/api/services":
            self.serve_api_services()
        elif path == "/api/system":
            self.serve_api_system()
        elif path == "/api/health":
            self.serve_health_check()
        elif path.startswith("/static/"):
            self.serve_static(path)
        else:
            self.send_error(404, "Not Found")

    def serve_dashboard(self):
        """Serve the main dashboard HTML."""
        html = self.get_dashboard_html()
        self.send_response(200)
        self.send_header("Content-Type", "text/html; charset=utf-8")
        self.send_header("Cache-Control", "no-cache")
        self.end_headers()
        self.wfile.write(html.encode("utf-8"))

    def serve_api_state(self):
        """Serve complete state as JSON."""
        self.update_state()
        self.send_json(DASHBOARD_STATE)

    def serve_api_runtime(self):
        """Serve runtime state."""
        self.update_runtime()
        self.send_json(DASHBOARD_STATE["runtime"])

    def serve_api_services(self):
        """Serve services state."""
        self.update_services()
        self.send_json(DASHBOARD_STATE["services"])

    def serve_api_system(self):
        """Serve system state."""
        self.update_system()
        self.send_json(DASHBOARD_STATE["system"])

    def serve_health_check(self):
        """Health check endpoint."""
        self.send_json({
            "status": "healthy",
            "uptime_seconds": time.time() - DASHBOARD_STATE["started_at"],
            "version": DASHBOARD_STATE["version"],
            "identity": DASHBOARD_STATE["identity"],
        })

    def serve_static(self, path):
        """Serve static files (CSS, JS)."""
        # For now, return 404 - we embed everything in HTML
        self.send_error(404, "Static files embedded in HTML")

    def send_json(self, data):
        """Send JSON response."""
        self.send_response(200)
        self.send_header("Content-Type", "application/json; charset=utf-8")
        self.send_header("Cache-Control", "no-cache")
        self.end_headers()
        self.wfile.write(json.dumps(data, indent=2).encode("utf-8"))

    def update_state(self):
        """Update all state components."""
        self.update_runtime()
        self.update_services()
        self.update_system()

    def update_runtime(self):
        """Update runtime state from actual system."""
        runtime = {
            "timestamp": time.time(),
            "uptime_seconds": time.time() - DASHBOARD_STATE["started_at"],
            "identity": DASHBOARD_STATE["identity"],
            "version": DASHBOARD_STATE["version"],
            "build_branch": "mission/001-foundation",
            "build_commit": "4c45280",
        }

        # Try to get compute resources if available
        if HAS_NATIVE_AI:
            try:
                manager = ComputeResourceManager()
                resources = manager.detect_system_resources()
                runtime["compute"] = {
                    "architecture": resources.architecture.name,
                    "cpu_model": resources.cpu_model,
                    "cpu_cores": resources.cpu_cores,
                    "cpu_threads": resources.cpu_threads,
                    "total_ram_gb": round(resources.total_ram_bytes / (1024**3), 2),
                    "available_ram_gb": round(resources.available_ram_bytes / (1024**3), 2),
                    "is_android": resources.is_android,
                    "is_termux": resources.is_termux,
                    "is_proot": resources.is_proot,
                    "devices": [
                        {
                            "name": d.name,
                            "type": d.type.name,
                            "memory_gb": round(d.total_memory_bytes / (1024**3), 2),
                        }
                        for d in resources.devices
                    ],
                    "source": "native_ai.ComputeResourceManager (REAL)",
                }
            except Exception as e:
                runtime["compute"] = {"error": str(e), "source": "native_ai (FAILED)"}
        else:
            # Fallback to system detection
            runtime["compute"] = self.get_fallback_compute()
            runtime["compute"]["source"] = "fallback (DEMO)"

        # Pipeline/execution status (from Execution Console)
        runtime["pipeline"] = {
            "phases": ["FORGE", "LOCK", "SPLIT", "SORT", "INTEGRATE", "VERIFY"],
            "current_phase": "IDLE",
            "executions_total": 0,
            "executions_active": 0,
            "source": "execution_console (NOT CONNECTED - DEMO)",
        }

        # Operator shell status
        runtime["operator_shell"] = {
            "sessions_active": 0,
            "max_sessions": 32,
            "ipc_server": "stopped",
            "source": "operator_shell (NOT CONNECTED - DEMO)",
        }

        DASHBOARD_STATE["runtime"] = runtime

    def get_fallback_compute(self):
        """Fallback compute detection using /proc and sysfs."""
        compute = {}

        # CPU info
        try:
            with open("/proc/cpuinfo", "r") as f:
                cpuinfo = f.read()
            compute["cpu_cores"] = cpuinfo.count("processor\t:")
            compute["cpu_model"] = "Unknown"
            for line in cpuinfo.split("\n"):
                if line.startswith("model name"):
                    compute["cpu_model"] = line.split(":")[1].strip()
                    break
                elif line.startswith("Hardware"):
                    compute["cpu_model"] = line.split(":")[1].strip()
                    break
        except:
            compute["cpu_cores"] = os.cpu_count() or 0
            compute["cpu_model"] = "Unknown"

        # Memory info
        try:
            with open("/proc/meminfo", "r") as f:
                meminfo = f.read()
            total_kb = 0
            avail_kb = 0
            for line in meminfo.split("\n"):
                if line.startswith("MemTotal:"):
                    total_kb = int(line.split()[1])
                elif line.startswith("MemAvailable:"):
                    avail_kb = int(line.split()[1])
            compute["total_ram_gb"] = round(total_kb / (1024**2), 2)
            compute["available_ram_gb"] = round(avail_kb / (1024**2), 2)
        except:
            compute["total_ram_gb"] = 0
            compute["available_ram_gb"] = 0

        # Architecture
        compute["architecture"] = os.uname().machine

        # Android/Termux detection
        compute["is_android"] = os.path.exists("/system/bin") or "ANDROID_ROOT" in os.environ
        compute["is_termux"] = "TERMUX_VERSION" in os.environ or "TERMUX_PREFIX" in os.environ
        compute["is_proot"] = os.path.exists("/proc/1/root/proot") or "PROOT" in os.environ.get("LD_PRELOAD", "")

        return compute

    def update_services(self):
        """Update services state."""
        services = {
            "timestamp": time.time(),
            "peu_adapter": {
                "status": "running (STUB)",
                "mode": "stub - operation-name matching only",
                "green_light": "simulated",
                "source": "peu_adapter.cpp (STUB)",
            },
            "fc_flow": {
                "crossbolt": "available (Division 4 wrapper)" if HAS_NATIVE_AI else "unavailable",
                "reflex": "available (stub)",
                "fuel_line": "stub",
                "fuel_tank": "stub",
                "source": "fc_flow_adapter.cpp",
            },
            "native_ai": {
                "model_registry": "architecture ready, providers stubbed",
                "inference_engine": "simulated",
                "providers": ["llama.cpp (stub)", "OpenAI (stub)", "Anthropic (stub)"],
                "source": "native_ai (WP3 SIMULATED)",
            },
            "triage": {
                "status": "stub - all witnesses simulated",
                "source": "triage_adapter.cpp (SIMULATED)",
            },
            "operator_shell": {
                "status": "library built, not running",
                "pty_support": "real",
                "ipc_support": "real",
                "source": "operator_shell.cpp (VERIFIED)",
            },
            "execution_console": {
                "status": "library built, not running",
                "pipeline": "FORGE→LOCK→SPLIT→SORT→INTEGRATE→VERIFY",
                "source": "execution_console.cpp (VERIFIED)",
            },
        }

        DASHBOARD_STATE["services"] = services

    def update_system(self):
        """Update system state."""
        # Load average
        load_avg = [0, 0, 0]
        try:
            with open("/proc/loadavg", "r") as f:
                load_avg = [float(x) for x in f.read().split()[:3]]
        except:
            pass

        # Disk usage
        disk = {"total_gb": 0, "free_gb": 0, "used_percent": 0}
        try:
            stat = os.statvfs("/")
            total = stat.f_blocks * stat.f_frsize
            free = stat.f_bavail * stat.f_frsize
            disk["total_gb"] = round(total / (1024**3), 2)
            disk["free_gb"] = round(free / (1024**3), 2)
            disk["used_percent"] = round((total - free) / total * 100, 1)
        except:
            pass

        # Network
        net = {"interfaces": []}
        try:
            with open("/proc/net/dev", "r") as f:
                lines = f.readlines()[2:]
            for line in lines:
                parts = line.split()
                if len(parts) >= 10:
                    name = parts[0].rstrip(":")
                    if name != "lo":
                        net["interfaces"].append({
                            "name": name,
                            "rx_bytes": int(parts[1]),
                            "tx_bytes": int(parts[9]),
                        })
        except:
            pass

        system = {
            "timestamp": time.time(),
            "hostname": socket.gethostname(),
            "platform": f"{os.uname().sysname} {os.uname().release}",
            "architecture": os.uname().machine,
            "load_average": load_avg,
            "disk": disk,
            "network": net,
            "environment": {
                "android": os.path.exists("/system/bin"),
                "termux": "TERMUX_VERSION" in os.environ,
                "proot": "PROOT" in os.environ.get("LD_PRELOAD", ""),
                "user": os.environ.get("USER", "unknown"),
                "home": os.environ.get("HOME", "unknown"),
            },
        }

        DASHBOARD_STATE["system"] = system

    def get_dashboard_html(self):
        """Generate the dashboard HTML."""
        return """<!DOCTYPE html>
<html lang="en">
<head>
    <meta charset="UTF-8">
    <meta name="viewport" content="width=device-width, initial-scale=1.0, maximum-scale=1.0, user-scalable=no">
    <title>MexiFLOW Industrial — Command Center</title>
    <style>
        * {{ box-sizing: border-box; margin: 0; padding: 0; }}
        body {{
            font-family: 'Monospace', 'Courier New', monospace;
            background: #0a0a0f;
            color: #e0e0e0;
            line-height: 1.4;
            font-size: 13px;
            overflow-x: hidden;
        }}
        .header {{
            background: linear-gradient(90deg, #0d1117 0%, #1a1f2e 50%, #0d1117 100%);
            border-bottom: 2px solid #00d4aa;
            padding: 12px 16px;
            position: sticky;
            top: 0;
            z-index: 100;
            display: flex;
            justify-content: space-between;
            align-items: center;
            flex-wrap: wrap;
            gap: 8px;
        }}
        .logo {{ display: flex; align-items: center; gap: 10px; }}
        .logo-icon {{
            width: 32px; height: 32px;
            background: linear-gradient(135deg, #00d4aa 0%, #0066ff 100%);
            border-radius: 6px;
            display: flex; align-items: center; justify-content: center;
            font-weight: bold; color: #000; font-size: 14px;
        }}
        .logo-text {{
            font-size: 18px; font-weight: 700;
            background: linear-gradient(90deg, #00d4aa, #0066ff);
            -webkit-background-clip: text; -webkit-text-fill-color: transparent;
        }}
        .status-badge {{
            padding: 4px 10px;
            border-radius: 12px;
            font-size: 11px;
            font-weight: 600;
            text-transform: uppercase;
            letter-spacing: 0.5px;
        }}
        .status-running {{ background: #00d4aa22; color: #00d4aa; border: 1px solid #00d4aa44; }}
        .status-demo {{ background: #ffaa0022; color: #ffaa00; border: 1px solid #ffaa0044; }}
        .container {{ padding: 16px; max-width: 100%; }}
        .grid {{ display: grid; grid-template-columns: 1fr; gap: 12px; }}
        @media (min-width: 600px) {{
            .grid {{ grid-template-columns: repeat(2, 1fr); }}
        }}
        @media (min-width: 900px) {{
            .grid {{ grid-template-columns: repeat(3, 1fr); }}
        }}
        .card {{
            background: #11151c;
            border: 1px solid #222833;
            border-radius: 8px;
            padding: 14px;
            transition: border-color 0.2s;
        }}
        .card:hover {{ border-color: #00d4aa44; }}
        .card-header {{
            display: flex; justify-content: space-between; align-items: center;
            margin-bottom: 10px; padding-bottom: 8px;
            border-bottom: 1px solid #222833;
        }}
        .card-title {{ font-weight: 600; color: #00d4aa; font-size: 13px; text-transform: uppercase; letter-spacing: 0.5px; }}
        .card-source {{ font-size: 10px; color: #666; font-family: monospace; }}
        .card-source.real {{ color: #00d4aa; }}
        .card-source.demo {{ color: #ffaa00; }}
        .card-source.stub {{ color: #ff6666; }}
        .metric {{ display: flex; justify-content: space-between; padding: 6px 0; border-bottom: 1px solid #1a1f2e; }}
        .metric:last-child {{ border-bottom: none; }}
        .metric-label {{ color: #888; }}
        .metric-value {{ color: #fff; font-weight: 500; font-family: monospace; }}
        .metric-value.warn {{ color: #ffaa00; }}
        .metric-value.error {{ color: #ff4444; }}
        .metric-value.ok {{ color: #00d4aa; }}
        .phase-bar {{ display: flex; gap: 4px; margin-top: 8px; }}
        .phase {{ flex: 1; padding: 6px 4px; text-align: center; border-radius: 4px; font-size: 10px; font-weight: 600; background: #1a1f2e; color: #666; }}
        .phase.active {{ background: #00d4aa22; color: #00d4aa; border: 1px solid #00d4aa44; }}
        .phase.completed {{ background: #0066ff22; color: #0066ff; }}
        .service-status {{ display: inline-block; width: 8px; height: 8px; border-radius: 50%; margin-right: 8px; }}
        .service-status.running {{ background: #00d4aa; box-shadow: 0 0 6px #00d4aa; }}
        .service-status.stub {{ background: #ff6666; }}
        .service-status.demo {{ background: #ffaa00; }}
        .refresh-btn {{
            background: transparent; border: 1px solid #00d4aa; color: #00d4aa;
            padding: 6px 12px; border-radius: 4px; cursor: pointer;
            font-family: inherit; font-size: 11px; transition: all 0.2s;
        }}
        .refresh-btn:hover {{ background: #00d4aa; color: #000; }}
        .refresh-btn:disabled {{ opacity: 0.5; cursor: not-allowed; }}
        .footer {{ text-align: center; padding: 20px; color: #444; font-size: 11px; border-top: 1px solid #1a1f2e; margin-top: 20px; }}
        .demo-banner {{
            background: #ffaa0022; border: 1px solid #ffaa0044; color: #ffaa00;
            padding: 8px 12px; border-radius: 6px; margin-bottom: 16px;
            font-size: 12px; display: flex; align-items: center; gap: 8px;
        }}
        .demo-banner::before {{ content: "⚠"; font-size: 14px; }}
        .pulse {{ animation: pulse 2s infinite; }}
        @keyframes pulse {{ 0%, 100% {{ opacity: 1; }} 50% {{ opacity: 0.5; }} }}
        .collapsible {{ cursor: pointer; }}
        .collapsible .chevron {{ transition: transform 0.2s; display: inline-block; }}
        .collapsible.collapsed .chevron {{ transform: rotate(-90deg); }}
        .collapsible-content {{ overflow: hidden; transition: max-height 0.3s ease; }}
        .collapsible.collapsed + .collapsible-content {{ max-height: 0; }}
    </style>
</head>
<body>
    <header class="header">
        <div class="logo">
            <div class="logo-icon">MF</div>
            <span class="logo-text">MexiFLOW Industrial</span>
        </div>
        <div style="display: flex; align-items: center; gap: 12px;">
            <span id="uptime" class="metric-value">00:00:00</span>
            <span id="statusBadge" class="status-badge status-demo">Demo Mode</span>
            <button id="refreshBtn" class="refresh-btn" onclick="refreshAll()">⟳ Refresh</button>
        </div>
    </header>

    <div class="container">
        <div class="demo-banner">
            <strong>DEMO MODE ACTIVE</strong> — Data labeled <code>[DEMO]</code> is simulated. Real integrations show <span class="card-source real">REAL</span> source.
        </div>

        <div class="grid">
            <!-- Runtime Identity -->
            <div class="card">
                <div class="card-header">
                    <span class="card-title">Runtime Identity</span>
                    <span id="runtimeSource" class="card-source demo">DEMO</span>
                </div>
                <div class="metric"><span class="metric-label">Product</span><span id="rtIdentity" class="metric-value">MexiFLOW Industrial</span></div>
                <div class="metric"><span class="metric-label">Version</span><span id="rtVersion" class="metric-value">0.1.0-mission025</span></div>
                <div class="metric"><span class="metric-label">Branch</span><span id="rtBranch" class="metric-value">mission/001-foundation</span></div>
                <div class="metric"><span class="metric-label">Commit</span><span id="rtCommit" class="metric-value">4c45280</span></div>
                <div class="metric"><span class="metric-label">Uptime</span><span id="rtUptime" class="metric-value">00:00:00</span></div>
                <div class="metric"><span class="metric-label">Build</span><span id="rtBuild" class="metric-value">CMake/Release</span></div>
            </div>

            <!-- Compute Resources -->
            <div class="card">
                <div class="card-header">
                    <span class="card-title">Compute Resources</span>
                    <span id="computeSource" class="card-source demo">DEMO</span>
                </div>
                <div class="metric"><span class="metric-label">Architecture</span><span id="compArch" class="metric-value">ARM64</span></div>
                <div class="metric"><span class="metric-label">CPU Model</span><span id="compCpuModel" class="metric-value">Unknown</span></div>
                <div class="metric"><span class="metric-label">Cores/Threads</span><span id="compCores" class="metric-value">8/8</span></div>
                <div class="metric"><span class="metric-label">Total RAM</span><span id="compTotalRam" class="metric-value">7.0 GB</span></div>
                <div class="metric"><span class="metric-label">Available RAM</span><span id="compAvailRam" class="metric-value">2.0 GB</span></div>
                <div class="metric"><span class="metric-label">Android/Termux</span><span id="compEnv" class="metric-value">Yes/Yes</span></div>
                <div class="metric"><span class="metric-label">Devices</span><span id="compDevices" class="metric-value">CPU only</span></div>
            </div>

            <!-- System Health -->
            <div class="card">
                <div class="card-header">
                    <span class="card-title">System Health</span>
                    <span class="card-source real">REAL</span>
                </div>
                <div class="metric"><span class="metric-label">Hostname</span><span id="sysHost" class="metric-value">flowstation</span></div>
                <div class="metric"><span class="metric-label">Platform</span><span id="sysPlatform" class="metric-value">Linux</span></div>
                <div class="metric"><span class="metric-label">Load (1/5/15m)</span><span id="sysLoad" class="metric-value">0.00 / 0.00 / 0.00</span></div>
                <div class="metric"><span class="metric-label">Disk Free</span><span id="sysDisk" class="metric-value">XX GB / XX GB</span></div>
                <div class="metric"><span class="metric-label">Disk Used</span><span id="sysDiskPct" class="metric-value">XX%</span></div>
                <div class="metric"><span class="metric-label">Network</span><span id="sysNet" class="metric-value">X interfaces</span></div>
            </div>

            <!-- Pipeline Phases -->
            <div class="card">
                <div class="card-header">
                    <span class="card-title">Pipeline Status</span>
                    <span id="pipeSource" class="card-source demo">DEMO</span>
                </div>
                <div class="metric"><span class="metric-label">Current Phase</span><span id="pipePhase" class="metric-value">IDLE</span></div>
                <div class="metric"><span class="metric-label">Executions Total</span><span id="pipeTotal" class="metric-value">0</span></div>
                <div class="metric"><span class="metric-label">Executions Active</span><span id="pipeActive" class="metric-value">0</span></div>
                <div class="phase-bar" id="phaseBar">
                    <div class="phase" data-phase="FORGE">FORGE</div>
                    <div class="phase" data-phase="LOCK">LOCK</div>
                    <div class="phase" data-phase="SPLIT">SPLIT</div>
                    <div class="phase" data-phase="SORT">SORT</div>
                    <div class="phase" data-phase="INTEGRATE">INTEGRATE</div>
                    <div class="phase" data-phase="VERIFY">VERIFY</div>
                </div>
            </div>

            <!-- Operator Shell -->
            <div class="card">
                <div class="card-header">
                    <span class="card-title">Operator Shell</span>
                    <span id="shellSource" class="card-source demo">DEMO</span>
                </div>
                <div class="metric"><span class="metric-label">Sessions Active</span><span id="shellSessions" class="metric-value">0</span></div>
                <div class="metric"><span class="metric-label">Max Sessions</span><span id="shellMax" class="metric-value">32</span></div>
                <div class="metric"><span class="metric-label">IPC Server</span><span id="shellIpc" class="metric-value">stopped</span></div>
                <div class="metric"><span class="metric-label">PTY Support</span><span class="metric-value ok">Real</span></div>
                <div class="metric"><span class="metric-label">Reconnect</span><span class="metric-value ok">Supported</span></div>
            </div>

            <!-- Services Status -->
            <div class="card">
                <div class="card-header">
                    <span class="card-title">Services</span>
                    <span id="svcSource" class="card-source demo">DEMO</span>
                </div>
                <div id="servicesList">
                    <div class="metric"><span class="metric-label"><span class="service-status stub"></span>PEU Adapter</span><span class="metric-value warn">STUB</span></div>
                    <div class="metric"><span class="metric-label"><span class="service-status running"></span>FC_FLOW (CrossBolt)</span><span class="metric-value ok">Division 4</span></div>
                    <div class="metric"><span class="metric-label"><span class="service-status stub"></span>FC_FLOW (REFLEX)</span><span class="metric-value warn">STUB</span></div>
                    <div class="metric"><span class="metric-label"><span class="service-status stub"></span>Native AI</span><span class="metric-value warn">SIMULATED</span></div>
                    <div class="metric"><span class="metric-label"><span class="service-status stub"></span>Triage Monitus</span><span class="metric-value warn">SIMULATED</span></div>
                    <div class="metric"><span class="metric-label"><span class="service-status running"></span>Operator Shell</span><span class="metric-value ok">VERIFIED</span></div>
                    <div class="metric"><span class="metric-label"><span class="service-status running"></span>Execution Console</span><span class="metric-value ok">VERIFIED</span></div>
                </div>
            </div>
        </div>
    </div>

    <footer class="footer">
        <div>MexiFLOW Industrial — Mission 025 Boot & Showcase</div>
        <div>AI assists; the operator commands. | Sovereign PEU | FC_FLOW MESH</div>
        <div>Branch: mission/001-foundation | Commit: 4c45280 | Build: CMake Release</div>
    </footer>

    <script>
        let refreshInterval = null;
        let isRefreshing = false;

        function formatUptime(seconds) {
            const h = Math.floor(seconds / 3600).toString().padStart(2, '0');
            const m = Math.floor((seconds % 3600) / 60).toString().padStart(2, '0');
            const s = Math.floor(seconds % 60).toString().padStart(2, '0');
            return `${h}:${m}:${s}`;
        }

        async function fetchJSON(url) {
            try {
                const resp = await fetch(url, { cache: 'no-cache' });
                return await resp.json();
            } catch (e) {
                console.error('Fetch error:', e);
                return null;
            }
        }

        function updateRuntime(data) {
            if (!data) return;
            document.getElementById('rtIdentity').textContent = data.identity || 'MexiFLOW Industrial';
            document.getElementById('rtVersion').textContent = data.version || '0.1.0';
            document.getElementById('rtBranch').textContent = data.build_branch || 'mission/001-foundation';
            document.getElementById('rtCommit').textContent = data.build_commit || '4c45280';
            document.getElementById('rtUptime').textContent = formatUptime(data.uptime_seconds || 0);
            document.getElementById('rtBuild').textContent = 'CMake/Release';

            // Update compute
            if (data.compute) {
                const c = data.compute;
                document.getElementById('compArch').textContent = c.architecture || 'ARM64';
                document.getElementById('compCpuModel').textContent = c.cpu_model || 'Unknown';
                document.getElementById('compCores').textContent = `${c.cpu_cores || 0}/${c.cpu_threads || 0}`;
                document.getElementById('compTotalRam').textContent = `${c.total_ram_gb || 0} GB`;
                document.getElementById('compAvailRam').textContent = `${c.available_ram_gb || 0} GB`;
                const env = [];
                if (c.is_android) env.push('Android');
                if (c.is_termux) env.push('Termux');
                if (c.is_proot) env.push('PRoot');
                document.getElementById('compEnv').textContent = env.join('/') || 'Linux';
                if (c.devices && c.devices.length) {
                    document.getElementById('compDevices').textContent = c.devices.map(d => `${d.name} (${d.type})`).join(', ');
                }
                // Update source label
                const src = document.getElementById('computeSource');
                src.textContent = c.source || 'DEMO';
                src.className = 'card-source ' + (c.source?.includes('REAL') ? 'real' : c.source?.includes('FAILED') ? 'stub' : 'demo');
            }
        }

        function updateServices(data) {
            if (!data) return;
            const list = document.getElementById('servicesList');
            if (data.peu_adapter) {
                const pe = data.peu_adapter;
                list.children[0].querySelector('.metric-value').textContent = pe.status || 'STUB';
                list.children[0].querySelector('.service-status').className = 'service-status ' + (pe.status.includes('STUB') ? 'stub' : 'running');
            }
            if (data.fc_flow) {
                const fc = data.fc_flow;
                list.children[1].querySelector('.metric-value').textContent = fc.crossbolt || 'unknown';
                list.children[2].querySelector('.metric-value').textContent = fc.reflex || 'stub';
            }
            if (data.native_ai) {
                list.children[3].querySelector('.metric-value').textContent = 'SIMULATED';
            }
            if (data.triage) {
                list.children[4].querySelector('.metric-value').textContent = 'SIMULATED';
            }
            if (data.operator_shell) {
                list.children[5].querySelector('.metric-value').textContent = 'VERIFIED';
            }
            if (data.execution_console) {
                list.children[6].querySelector('.metric-value').textContent = 'VERIFIED';
            }
        }

        function updateSystem(data) {
            if (!data) return;
            document.getElementById('sysHost').textContent = data.hostname || 'unknown';
            document.getElementById('sysPlatform').textContent = data.platform || 'Linux';
            if (data.load_average) {
                document.getElementById('sysLoad').textContent = data.load_average.map(x => x.toFixed(2)).join(' / ');
            }
            if (data.disk) {
                document.getElementById('sysDisk').textContent = `${data.disk.free_gb} GB / ${data.disk.total_gb} GB`;
                document.getElementById('sysDiskPct').textContent = `${data.disk.used_percent}%`;
            }
            if (data.network && data.network.interfaces) {
                document.getElementById('sysNet').textContent = `${data.network.interfaces.length} interfaces`;
            }
        }

        function updatePipeline(data) {
            if (!data) return;
            document.getElementById('pipePhase').textContent = data.current_phase || 'IDLE';
            document.getElementById('pipeTotal').textContent = data.executions_total || 0;
            document.getElementById('pipeActive').textContent = data.executions_active || 0;

            // Update phase bar
            const phases = ['FORGE', 'LOCK', 'SPLIT', 'SORT', 'INTEGRATE', 'VERIFY'];
            const current = data.current_phase || 'IDLE';
            const currentIdx = phases.indexOf(current);
            phases.forEach((p, i) => {
                const el = document.querySelector(`.phase[data-phase="${p}"]`);
                if (el) {
                    el.classList.remove('active', 'completed');
                    if (i < currentIdx) el.classList.add('completed');
                    else if (i === currentIdx && current !== 'IDLE' && current !== 'COMPLETE') el.classList.add('active');
                }
            });
        }

        function updateShell(data) {
            if (!data) return;
            document.getElementById('shellSessions').textContent = data.sessions_active || 0;
            document.getElementById('shellMax').textContent = data.max_sessions || 32;
            document.getElementById('shellIpc').textContent = data.ipc_server || 'stopped';
        }

        function updateUptime(uptime) {
            document.getElementById('uptime').textContent = formatUptime(uptime);
            document.getElementById('rtUptime').textContent = formatUptime(uptime);
        }

        async function refreshAll() {
            if (isRefreshing) return;
            isRefreshing = true;
            const btn = document.getElementById('refreshBtn');
            btn.disabled = true;
            btn.textContent = '⟳ Loading...';

            try {
                const [state, runtime, services, system] = await Promise.all([
                    fetchJSON('/api/state'),
                    fetchJSON('/api/runtime'),
                    fetchJSON('/api/services'),
                    fetchJSON('/api/system'),
                ]);

                if (state) {
                    updateRuntime(state.runtime || runtime);
                    updateServices(state.services || services);
                    updateSystem(state.system || system);
                    updatePipeline(state.runtime?.pipeline || (runtime?.pipeline || {}));
                    updateShell(state.runtime?.operator_shell || (runtime?.operator_shell || {}));
                    updateUptime(state.runtime?.uptime_seconds || 0);

                    // Update status badge
                    const badge = document.getElementById('statusBadge');
                    if (state.demo_mode) {
                        badge.textContent = 'Demo Mode';
                        badge.className = 'status-badge status-demo';
                    } else {
                        badge.textContent = 'Live';
                        badge.className = 'status-badge status-running';
                    }
                }
            } catch (e) {
                console.error('Refresh error:', e);
            } finally {
                btn.disabled = false;
                btn.textContent = '⟳ Refresh';
                isRefreshing = false;
            }
        }

        // Auto-refresh every 5 seconds
        function startAutoRefresh() {
            refreshAll();
            refreshInterval = setInterval(refreshAll, 5000);
        }

        // Stop auto-refresh when tab hidden
        document.addEventListener('visibilitychange', () => {
            if (document.hidden) {
                clearInterval(refreshInterval);
            } else {
                startAutoRefresh();
            }
        });

        // Initial load
        startAutoRefresh();
    </script>
</body>
</html>"""

def run_server(host="0.0.0.0", port=8080):
    """Run the HTTP server."""
    server = HTTPServer((host, port), MexiFlowHandler)
    print(f"MexiFLOW Industrial Dashboard starting on http://{host}:{port}")
    print(f"Identity: {DASHBOARD_STATE['identity']}")
    print(f"Version: {DASHBOARD_STATE['version']}")
    print(f"Demo Mode: {DASHBOARD_STATE['demo_mode']}")
    print("Press Ctrl+C to stop")
    try:
        server.serve_forever()
    except KeyboardInterrupt:
        print("\nShutting down...")
        server.shutdown()

if __name__ == "__main__":
    import argparse
    parser = argparse.ArgumentParser(description="MexiFLOW Industrial Dashboard Server")
    parser.add_argument("--host", default="0.0.0.0", help="Host to bind to")
    parser.add_argument("--port", type=int, default=8080, help="Port to listen on")
    args = parser.parse_args()
    run_server(args.host, args.port)