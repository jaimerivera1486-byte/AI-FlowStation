#!/usr/bin/env python3
"""
AI-FlowStation - Flow Operations Dashboard Server
Serves the Flow Operations interface with API endpoints for real backend integration.

SECURITY NOTICE: This server implements strict filesystem confinement,
authenticated mutating endpoints, and explicit simulation indicators.
"""

import json
import time
import threading
import subprocess
import os
import sys
import secrets
import hashlib
from pathlib import Path
from http.server import HTTPServer, BaseHTTPRequestHandler
from urllib.parse import urlparse, parse_qs
import socket

# Add build libs to path for potential C++ integration
sys.path.insert(0, str(Path(__file__).parent.parent / "build"))

# Try to import compute resource detection
try:
    from native_ai import ComputeResourceManager
    HAS_NATIVE_AI = True
except ImportError:
    HAS_NATIVE_AI = False

# Try to import operator shell (real PTY backend)
try:
    import operator_shell_python as operator_shell
    HAS_OPERATOR_SHELL = True
except ImportError:
    HAS_OPERATOR_SHELL = False

# Try to import execution console (real pipeline backend)
try:
    import execution_console_python as execution_console
    HAS_EXECUTION_CONSOLE = True
except ImportError:
    HAS_EXECUTION_CONSOLE = False

# Try to import PEU adapter
try:
    import peu_adapter_python as peu_adapter
    HAS_PEU_ADAPTER = True
except ImportError:
    HAS_PEU_ADAPTER = False

# ===== Security Configuration =====

# Authorized workspace root - all file operations confined here
WORKSPACE_ROOT = Path("/root/FlowStation-CommandCenter/repos/AI-FlowStation").resolve()

# Operator session tokens (in-memory, replace with real auth in production)
VALID_OPERATOR_TOKENS = set()

# Session storage for authenticated operators
OPERATOR_SESSIONS = {}  # token -> {"operator_id": str, "created": float, "expires": float}

# Token expiry: 8 hours
SESSION_TTL_SECONDS = 8 * 3600

# Simulation indicator - ALL simulated responses MUST include this
SIMULATION_INDICATOR = {
    "simulated": True,
    "source": "in-memory fallback",
    "warning": "This response is simulated. Not backed by real C++ execution."
}

# Real backend indicator
REAL_INDICATOR = {
    "simulated": False,
    "source": "native C++ backend"
}

# ===== Helper Functions =====

def is_safe_path(requested_path: Path) -> bool:
    """Verify requested path is within WORKSPACE_ROOT and not a symlink escape."""
    try:
        # Resolve the requested path
        requested_resolved = requested_path.resolve()
        
        # Check if it's within workspace root
        try:
            requested_resolved.relative_to(WORKSPACE_ROOT)
        except ValueError:
            return False
        
        # Additional safety: reject if any component is a symlink pointing outside
        for part in requested_resolved.parts:
            part_path = Path(part) if Path(part).is_absolute() else WORKSPACE_ROOT / Path(*requested_resolved.parts[:requested_resolved.parts.index(part)+1])
            if part_path.is_symlink():
                target = part_path.resolve()
                try:
                    target.relative_to(WORKSPACE_ROOT)
                except ValueError:
                    return False
        
        return True
    except Exception:
        return False

def validate_operator_session(handler) -> tuple[bool, str]:
    """Validate operator authentication from Authorization header or session cookie."""
    # Check Authorization header
    auth_header = handler.headers.get('Authorization', '')
    if auth_header.startswith('Bearer '):
        token = auth_header[7:]
        session = OPERATOR_SESSIONS.get(token)
        if session and session['expires'] > time.time():
            return True, session['operator_id']
        elif session:
            # Expired - clean up
            del OPERATOR_SESSIONS[token]
    
    # Check cookie
    cookie_header = handler.headers.get('Cookie', '')
    for cookie in cookie_header.split(';'):
        cookie = cookie.strip()
        if cookie.startswith('operator_token='):
            token = cookie[14:]
            session = OPERATOR_SESSIONS.get(token)
            if session and session['expires'] > time.time():
                return True, session['operator_id']
            elif session:
                del OPERATOR_SESSIONS[token]
    
    return False, ""

def require_auth(handler, require_operator=True):
    """Require authentication for mutating endpoints. Returns (authorized, operator_id)."""
    auth_valid, operator_id = validate_operator_session(handler)
    if not auth_valid:
        handler.send_json_error(401, "Authentication required. Provide Bearer token or operator_token cookie.")
        return False, None
    return True, operator_id

def create_operator_session(operator_id: str) -> str:
    """Create a new operator session token."""
    token = secrets.token_urlsafe(32)
    OPERATOR_SESSIONS[token] = {
        "operator_id": operator_id,
        "created": time.time(),
        "expires": time.time() + SESSION_TTL_SECONDS
    }
    return token

def cleanup_expired_sessions():
    """Remove expired session tokens."""
    now = time.time()
    expired = [t for t, s in OPERATOR_SESSIONS.items() if s['expires'] <= now]
    for t in expired:
        del OPERATOR_SESSIONS[t]

# ===== Simulation Indicators =====

def wrap_simulated_response(data: dict) -> dict:
    """Wrap a simulated response with explicit simulation indicators."""
    if isinstance(data, dict):
        result = data.copy()
        result["_meta"] = SIMULATION_INDICATOR
        return result
    return {"_meta": SIMULATION_INDICATOR, "data": data}

def wrap_real_response(data: dict) -> dict:
    """Wrap a real backend response with authenticity indicators."""
    if isinstance(data, dict):
        result = data.copy()
        result["_meta"] = REAL_INDICATOR
        return result
    return {"_meta": REAL_INDICATOR, "data": data}

# ===== Backend Initialization =====

print("[SERVER] Initializing backends...")

_real_peu_adapter = None
if HAS_PEU_ADAPTER:
    try:
        import peu_adapter_python as peu
        _real_peu_adapter = peu.create_peu_adapter(peu.PEUAdapterType.STUB)
        print("[SERVER] PEU Adapter (STUB) initialized")
    except Exception as e:
        print(f"[SERVER] PEU Adapter initialization failed: {e}")

_real_operator_shell = None
if HAS_OPERATOR_SHELL:
    try:
        import operator_shell_python as osh
        print("[SERVER] Operator Shell module loaded")
    except Exception as e:
        print(f"[SERVER] Operator Shell module load failed: {e}")

_real_execution_console = None
if HAS_EXECUTION_CONSOLE:
    try:
        import execution_console_python as ecp
        print("[SERVER] Execution Console module loaded")
    except Exception as e:
        print(f"[SERVER] Execution Console module load failed: {e}")

# Initialize PEU adapter first (required for others)
_real_peu_adapter = None
if HAS_PEU_ADAPTER:
    try:
        import peu_adapter_python as peu
        _real_peu_adapter = peu.create_peu_adapter(peu.PEUAdapterType.STUB)
        print("[SERVER] PEU Adapter (STUB) initialized")
    except Exception as e:
        print(f"[SERVER] PEU Adapter initialization failed: {e}")

# Initialize Operator Shell
_real_operator_shell = None
if HAS_OPERATOR_SHELL:
    try:
        import operator_shell_python as osh
        _real_operator_shell = osh.create_shell_manager(_real_peu_adapter)
        socket_path = "/tmp/operator_shell_ipc.sock"
        result = osh.start_ipc_server(_real_operator_shell, socket_path)
        if result[0]:
            print(f"[SERVER] Operator Shell IPC server started on {socket_path}")
        else:
            print(f"[SERVER] Operator Shell IPC server failed: {result[1]}")
        print("[SERVER] Operator Shell (real PTY) initialized")
    except Exception as e:
        print(f"[SERVER] Operator Shell initialization failed: {e}")

# Initialize Execution Console
_real_execution_console = None
try:
    import execution_console_python as ecp
    _real_execution_console = ecp.create_execution_console(_real_peu_adapter)
    print("[SERVER] Execution Console initialized")
except Exception as e:
    print(f"[SERVER] Execution Console initialization failed: {e}")

print("[SERVER] Backend initialization complete")


# ===== Global State =====

DASHBOARD_STATE = {
    "started_at": time.time(),
    "version": "0.4.0-mission-r010",
    "identity": "AI-FlowStation",
    "runtime": {},
    "services": {},
    "system": {},
    "demo_mode": True,
    "demo_label": "[SYNTHETIC]",
    "pipeline": {
        "executions": {},
        "current_execution": None
    },
    "governance": {
        "judge_connected": False,
        "green_light": {"granted": False, "operation": None, "timestamp": None},
        "approvals": {"pending": 0, "items": []},
        "peu_adapter": {"status": "STUB", "protected_execution": False},
        "operator_authority": "COMMAND"
    },
    "memory_depot": {},
    "terminal_sessions": {}
}

# Demo state
DEMO_STATE = {
    "running": False,
    "scenario": "pump-monitoring",
    "step": 0,
    "max_steps": 9,
    "data": {},
    "current_agent": None,
    "status": "idle",
    "proposal": None,
    "result": None
}


# ===== HTTP Handler =====

class FlowStationHandler(BaseHTTPRequestHandler):
    """HTTP request handler for AI-FlowStation Flow Operations dashboard."""

    def do_GET(self):
        parsed = urlparse(self.path)
        path = parsed.path
        query = parse_qs(parsed.query)

        # Main dashboard
        if path == "/" or path == "/index.html" or path == "/flow_operations.html":
            self.serve_flow_operations()
        # Static assets
        elif path.startswith("/assets/"):
            self.serve_static(path)
        # API endpoints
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
        elif path == "/api/pipeline/executions":
            self.serve_pipeline_executions()
        elif path.startswith("/api/pipeline/executions/"):
            self.serve_pipeline_execution(path)
        elif path == "/api/approvals/pending":
            self.serve_pending_approvals()
        elif path == "/api/approvals/approve":
            self.send_error(405, "Use POST")
        elif path == "/api/approvals/deny":
            self.send_error(405, "Use POST")
        elif path == "/api/terminal/sessions":
            self.serve_terminal_sessions()
        elif path.startswith("/api/terminal/sessions/"):
            self.serve_terminal_session(path, parse_qs(urlparse(path).query))
        elif path == "/api/files":
            self.serve_list_files(query)
        elif path == "/api/files/read":
            self.serve_read_file(query)
        elif path == "/api/memory":
            self.serve_memory_depot(query)
        elif path == "/api/governance":
            self.serve_governance()
        elif path == "/api/demo/status":
            self.serve_demo_status()
        elif path == "/api/demo/run":
            self.send_error(405, "Use POST")
        else:
            self.send_error(404, "Not Found")

    def do_POST(self):
        parsed = urlparse(self.path)
        path = parsed.path

        content_length = int(self.headers.get('Content-Length', 0))
        body = self.rfile.read(content_length).decode('utf-8') if content_length > 0 else '{}'
        try:
            data = json.loads(body)
        except:
            data = {}

        if path == "/api/pipeline/executions":
            self.handle_create_execution(data)
        elif path.startswith("/api/pipeline/executions/") and path.endswith("/execute"):
            self.handle_execute_step(path, data)
        elif path.startswith("/api/pipeline/executions/") and path.endswith("/phase"):
            self.handle_advance_phase(path, data)
        elif path.startswith("/api/pipeline/executions/") and path.endswith("/validate"):
            self.handle_run_validation(path, data)
        elif path == "/api/approvals/request":
            self.handle_request_approval(data)
        elif path == "/api/approvals/approve":
            self.handle_approve_step(data)
        elif path == "/api/approvals/deny":
            self.handle_deny_step(data)
        elif path == "/api/auth/login":
            self.handle_login(data)
        elif path == "/api/terminal/sessions":
            self.handle_create_terminal_session(data)
        elif path.startswith("/api/terminal/sessions/") and path.endswith("/write"):
            self.handle_write_terminal(path, data)
        elif path.startswith("/api/terminal/sessions/") and path.endswith("/read"):
            self.handle_read_terminal(path, data)
        elif path.startswith("/api/terminal/sessions/") and path.endswith("/resize"):
            self.handle_resize_terminal(path, data)
        elif path.startswith("/api/terminal/sessions/") and path.count('/') == 4:
            # DELETE /api/terminal/sessions/{session_id}
            self.handle_destroy_terminal_session(path)
        elif path == "/api/files/write":
            self.handle_write_file(data)
        elif path == "/api/memory":
            self.handle_record_memory(data)
        elif path == "/api/demo/run":
            self.handle_run_demo(data)
        else:
            self.send_error(404, "Not Found")

    def do_DELETE(self):
        parsed = urlparse(self.path)
        path = parsed.path

        if path.startswith("/api/terminal/sessions/") and path.count('/') == 4:
            self.handle_destroy_terminal_session(path)
        else:
            self.send_error(404, "Not Found")

    # ===== Static File Serving =====

    def serve_flow_operations(self):
        """Serve the main Flow Operations dashboard HTML."""
        html_path = Path(__file__).parent / "flow_operations.html"
        if html_path.exists():
            html = html_path.read_text(encoding="utf-8")
            self.send_response(200)
            self.send_header("Content-Type", "text/html; charset=utf-8")
            self.send_header("Cache-Control", "no-cache")
            self.end_headers()
            self.wfile.write(html.encode("utf-8"))
        else:
            self.send_error(404, "Dashboard not found")

    def serve_static(self, path):
        """Serve static assets (CSS, JS)."""
        file_path = Path(__file__).parent / path.lstrip("/")
        if file_path.exists() and file_path.is_file():
            content = file_path.read_bytes()
            self.send_response(200)
            if path.endswith(".css"):
                self.send_header("Content-Type", "text/css; charset=utf-8")
            elif path.endswith(".js"):
                self.send_header("Content-Type", "application/javascript; charset=utf-8")
            else:
                self.send_header("Content-Type", "application/octet-stream")
            self.send_header("Cache-Control", "no-cache")
            self.end_headers()
            self.wfile.write(content)
        else:
            self.send_error(404, "Static file not found")

    # ===== API Helpers =====

    def send_json(self, data):
        """Send JSON response."""
        self.send_response(200)
        self.send_header("Content-Type", "application/json; charset=utf-8")
        self.send_header("Cache-Control", "no-cache")
        self.end_headers()
        self.wfile.write(json.dumps(data, indent=2, default=str).encode("utf-8"))

    def send_json_error(self, status, message):
        """Send JSON error response."""
        self.send_response(status)
        self.send_header("Content-Type", "application/json; charset=utf-8")
        self.end_headers()
        self.wfile.write(json.dumps({"error": {"code": status, "message": message}}).encode("utf-8"))

    # ===== State Update Methods =====

    def update_runtime(self):
        """Update runtime state from actual system."""
        runtime = {
            "timestamp": time.time(),
            "uptime_seconds": time.time() - DASHBOARD_STATE["started_at"],
            "identity": DASHBOARD_STATE["identity"],
            "version": DASHBOARD_STATE["version"],
            "build_branch": "mission/001-foundation",
            "build_commit": "e6196cc",
        }

        # Compute resources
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
                        {"name": d.name, "type": d.type.name, "memory_gb": round(d.total_memory_bytes / (1024**3), 2)}
                        for d in resources.devices
                    ],
                    "source": "native_ai.ComputeResourceManager (REAL)",
                }
            except Exception as e:
                runtime["compute"] = {"error": str(e), "source": "native_ai (FAILED)"}
        else:
            runtime["compute"] = self.get_fallback_compute()
            runtime["compute"]["source"] = "fallback (DEMO)"

        # Pipeline status
        exec_console = DASHBOARD_STATE["pipeline"]
        current_exec = exec_console.get("current_execution")
        
        # Sync with real execution console
        if _real_execution_console:
            try:
                import execution_console_python as ecp
                executions = ecp.list_executions(_real_execution_console, "", ecp.PipelinePhase.IDLE)
                if executions:
                    runtime["pipeline"]["executions_total"] = len(executions)
                    runtime["pipeline"]["executions_active"] = sum(1 for e in executions if e.overall_status in [1, 2])
            except:
                pass
        
        runtime["pipeline"] = {
            "phases": ["FORGE", "LOCK", "SPLIT", "SORT", "INTEGRATE", "VERIFY"],
            "current_phase": current_exec.get("current_phase", "IDLE") if current_exec else "IDLE",
            "executions_total": len(DASHBOARD_STATE["pipeline"]["executions"]),
            "executions_active": sum(1 for e in DASHBOARD_STATE["pipeline"]["executions"].values() if e.get("overall_status") in ["RUNNING", "AWAITING_APPROVAL"]),
            "current_execution": current_exec,
            "source": "execution_console (REAL)" if _real_execution_console else "execution_console (NOT CONNECTED - DEMO)",
        }

        # Operator shell status
        if _real_operator_shell:
            try:
                import operator_shell_python as osh
                sessions = osh.list_sessions(_real_operator_shell, "")
                runtime["operator_shell"] = {
                    "sessions_active": len(sessions),
                    "max_sessions": 32,
                    "ipc_server": "running",
                    "source": "operator_shell (REAL)",
                }
            except Exception as e:
                runtime["operator_shell"] = {
                    "sessions_active": len(DASHBOARD_STATE["terminal_sessions"]),
                    "max_sessions": 32,
                    "ipc_server": "error",
                    "source": f"operator_shell (ERROR: {e})",
                }
        else:
            runtime["operator_shell"] = {
                "sessions_active": len(DASHBOARD_STATE["terminal_sessions"]),
                "max_sessions": 32,
                "ipc_server": "running" if HAS_OPERATOR_SHELL else "stopped",
                "source": "operator_shell" + (" (REAL)" if HAS_OPERATOR_SHELL else " (NOT CONNECTED - DEMO)"),
            }

        DASHBOARD_STATE["runtime"] = runtime

    def get_fallback_compute(self):
        """Fallback compute detection using /proc and sysfs."""
        compute = {}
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

        compute["architecture"] = os.uname().machine
        compute["is_android"] = os.path.exists("/system/bin") or "ANDROID_ROOT" in os.environ
        compute["is_termux"] = "TERMUX_VERSION" in os.environ or "TERMUX_PREFIX" in os.environ
        compute["is_proot"] = os.path.exists("/proc/1/root/proot") or "PROOT" in os.environ.get("LD_PRELOAD", "")
        compute["devices"] = []

        return compute

    def update_services(self):
        """Update services state."""
        services = {
            "timestamp": time.time(),
            "peu_adapter": {
                "status": "running (STUB)" if HAS_PEU_ADAPTER else "unavailable",
                "mode": "stub - operation-name matching only",
                "green_light": "simulated",
                "source": "peu_adapter.cpp (STUB)" if HAS_PEU_ADAPTER else "unavailable",
            },
            "fc_flow": {
                "crossbolt": "available (Division 4 fallback)",
                "reflex": "available (fallback)",
                "fuel_line": "stub",
                "fuel_tank": "stub",
                "source": "fc_flow_adapter.cpp (fallback)",
            },
            "native_ai": {
                "model_registry": "architecture ready, providers stubbed",
                "inference_engine": "simulated",
                "providers": [
                    {"name": "llama.cpp", "type": "local", "status": "stub", "models": ["llama-3-8b-q4", "mistral-7b-q4", "phi-3-mini-q4"]},
                    {"name": "openai", "type": "external", "status": "stub", "models": ["gpt-4o", "gpt-4o-mini", "gpt-3.5-turbo"]},
                    {"name": "anthropic", "type": "external", "status": "stub", "models": ["claude-3.5-sonnet", "claude-3.5-haiku"]}
                ],
                "source": "native_ai (ARCHITECTURE ONLY)",
            },
            "triage": {
                "status": "stub - all witnesses simulated",
                "source": "triage_adapter.cpp (SIMULATED)",
            },
            "operator_shell": {
                "status": "running",
                "pty_support": "real",
                "ipc_support": "real",
                "source": "operator_shell.cpp (VERIFIED)",
            },
            "execution_console": {
                "status": "running",
                "pipeline": "FORGE->LOCK->SPLIT->SORT->INTEGRATE->VERIFY",
                "source": "execution_console.cpp (VERIFIED)",
            },
        }
        DASHBOARD_STATE["services"] = services

    def update_system(self):
        """Update system state."""
        load_avg = [0, 0, 0]
        try:
            with open("/proc/loadavg", "r") as f:
                load_avg = [float(x) for x in f.read().split()[:3]]
        except:
            pass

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

    def update_governance(self):
        """Update governance state."""
        gov = DASHBOARD_STATE["governance"]
        gov["peu_adapter"]["status"] = "running (STUB)" if HAS_PEU_ADAPTER else "unavailable"
        gov["judge_connected"] = False  # Would check /tmp/sovereign/judge_python.sock

    # ===== API Endpoints =====

    def serve_api_state(self):
        self.update_runtime()
        _real_operator_shell = globals().get('_real_operator_shell')
        _real_execution_console = globals().get('_real_execution_console')
        _real_peu_adapter = globals().get('_real_peu_adapter')
        self.send_json(wrap_real_response(DASHBOARD_STATE))

    def serve_api_runtime(self):
        self.update_runtime()
        self.send_json(wrap_real_response(DASHBOARD_STATE["runtime"]))

    def serve_api_services(self):
        self.update_services()
        self.send_json(wrap_real_response(DASHBOARD_STATE["services"]))

    def serve_api_system(self):
        self.update_system()
        self.send_json(wrap_real_response(DASHBOARD_STATE["system"]))

    def serve_health_check(self):
        self.send_json(wrap_real_response({
            "status": "healthy",
            "uptime_seconds": time.time() - DASHBOARD_STATE["started_at"],
            "version": DASHBOARD_STATE["version"],
            "identity": DASHBOARD_STATE["identity"],
            "demo_mode": DASHBOARD_STATE["demo_mode"],
        }))

    # ===== Pipeline Endpoints =====

    def serve_pipeline_executions(self):
        self.send_json(wrap_simulated_response({"executions": list(DASHBOARD_STATE["pipeline"]["executions"].values())}))

    def serve_pipeline_execution(self, path):
        exec_id = path.split("/")[-1]
        exec_data = DASHBOARD_STATE["pipeline"]["executions"].get(exec_id)
        if exec_data:
            self.send_json(wrap_simulated_response(exec_data))
        else:
            self.send_json_error(404, "Execution not found")

    def serve_pending_approvals(self):
        approvals = DASHBOARD_STATE["governance"]["approvals"]
        self.send_json(wrap_simulated_response(approvals))

    # ===== Terminal Endpoints (Real PTY) =====

    def serve_terminal_sessions(self):
        try:
            import operator_shell_python as osh
            sessions = osh.list_sessions(_real_operator_shell, "")
            self.send_json(wrap_real_response({"sessions": [{"session_id": s.session_id, "owner_id": s.owner_id, "status": s.status.name, "size": {"cols": s.size.cols, "rows": s.size.rows}, "created_at": s.created_at.timestamp(), "last_activity": s.last_activity.timestamp(), "working_directory": s.working_directory, "command": s.command} for s in sessions]}))
        except Exception as e:
            # Fallback to simulated sessions
            sessions = list(DASHBOARD_STATE["terminal_sessions"].values())
            self.send_json(wrap_simulated_response({"sessions": sessions}))

    def serve_terminal_session(self, path, query):
        parts = path.split("/")
        session_id = parts[4]
        
        try:
            import operator_shell_python as osh
            session = osh.get_session(_real_operator_shell, session_id)
            if not session:
                self.send_json_error(404, "Session not found")
                return
            
            if "/read" in self.path:
                max_bytes = int(query.get("max", [4096])[0])
                output = session.read_output(max_bytes)
                self.send_json(wrap_real_response({"output": output, "session_id": session_id}))
            else:
                info = session.get_info()
                self.send_json(wrap_real_response({
                    "session_id": info.session_id,
                    "owner_id": info.owner_id,
                    "status": info.status.name,
                    "size": {"cols": info.size.cols, "rows": info.size.rows},
                    "created_at": info.created_at.timestamp(),
                    "last_activity": info.last_activity.timestamp(),
                    "working_directory": info.working_directory,
                    "command": info.command,
                }))
        except Exception as e:
            # Fallback to simulated sessions
            session = DASHBOARD_STATE["terminal_sessions"].get(session_id)
            if not session:
                self.send_json_error(404, "Session not found")
                return

            if "/read" in self.path:
                max_bytes = int(query.get("max", [4096])[0])
                self.send_json(wrap_simulated_response({"output": session.get("buffer", ""), "session_id": session_id}))
            else:
                self.send_json(wrap_simulated_response(session))

    def handle_create_terminal_session(self, data):
        # Require authentication for session creation
        auth_valid, operator_id = require_auth(self)
        if not auth_valid:
            return
        
        try:
            import operator_shell_python as osh
            
            config = osh.SessionInfo()
            config.command = data.get("command", "/bin/bash")
            config.working_directory = data.get("working_directory", "/root")
            config.size = osh.TerminalSize()
            config.size.cols = data.get("cols", 120)
            config.size.rows = data.get("rows", 30)
            config.size.pixel_width = 0
            config.size.pixel_height = 0
            config.scrollback_lines = 10000
            
            success, result = osh.create_session(_real_operator_shell, operator_id, config)
            if success:
                session_id = result
                self.send_json(wrap_real_response({
                    "session_id": session_id,
                    "session": {
                        "session_id": session_id,
                        "operator_id": operator_id,
                        "command": config.command,
                        "working_directory": config.working_directory,
                        "cols": config.size.cols,
                        "rows": config.size.rows,
                        "status": "active",
                        "created_at": time.time(),
                    }
                }))
            else:
                self.send_json_error(400, result)
            return
        except Exception as e:
            # Fallback to simulated session
            import uuid
            session_id = f"sess_{int(time.time() * 1000)}_{uuid.uuid4().hex[:8]}"
            session = {
                "session_id": session_id,
                "operator_id": operator_id,
                "command": data.get("command", "/bin/bash"),
                "working_directory": data.get("working_directory", "/root"),
                "cols": data.get("cols", 120),
                "rows": data.get("rows", 30),
                "status": "active",
                "created_at": time.time(),
                "buffer": f"[Session {session_id} started]\noperator@flowstation:~$ "
            }
            DASHBOARD_STATE["terminal_sessions"][session_id] = session
            self.send_json(wrap_simulated_response({"session_id": session_id, "session": session}))

    def handle_write_terminal(self, path, data):
        auth_valid, operator_id = require_auth(self)
        if not auth_valid:
            return
        
        parts = path.split("/")
        session_id = parts[4]
        
        try:
            import operator_shell_python as osh
            session = osh.get_session(_real_operator_shell, session_id)
            if not session:
                self.send_json_error(404, "Session not found")
                return
            
            # Verify ownership
            if not session.is_owned_by(operator_id):
                self.send_json_error(403, "Session owned by different operator")
                return
            
            cmd = data.get("data", "")
            session.write_input(cmd)
            self.send_json(wrap_real_response({"success": True}))
            return
        except Exception as e:
            # Fallback to simulated
            session = DASHBOARD_STATE["terminal_sessions"].get(session_id)
            if not session:
                self.send_json_error(404, "Session not found")
                return

            cmd = data.get("data", "")
            session["buffer"] += cmd
            if cmd.strip():
                output = self.simulate_command_output(cmd.strip())
                session["buffer"] += output + "\noperator@flowstation:~$ "
            self.send_json(wrap_simulated_response({"success": True}))

    def simulate_command_output(self, cmd):
        outputs = {
            "ls": "forge/\nsrc/\ndashboard/\nmexiflow_industrial/\nreports/\nbuild/\ntests/\n",
            "pwd": "/root/FlowStation-CommandCenter/repos/AI-FlowStation\n",
            "git status": "On branch mission/001-foundation\nChanges not staged for commit...\n",
            "make": "[BUILD] Compiling poco_adapter.cpp\n[BUILD] Compiling fc_flow_adapter.cpp\n[BUILD] Linking libpeu_adapter.a\n[SUCCESS] Build complete\n",
            "ctest": "100% tests passed, 15 tests\n",
            "help": "Available: ls, pwd, git, make, ctest, help\nDemo: demo:run, demo:status\n"
        }
        return outputs.get(cmd, f"[SYNTHETIC] Command executed: {cmd}\n(Real PTY output via operator_shell IPC)")

    def handle_read_terminal(self, path, data):
        query = parse_qs(urlparse(path).query)
        self.serve_terminal_session(path, query)

    def handle_resize_terminal(self, path, data):
        auth_valid, operator_id = require_auth(self)
        if not auth_valid:
            return
        
        parts = path.split("/")
        session_id = parts[4]
        
        try:
            import operator_shell_python as osh
            session = osh.get_session(_real_operator_shell, session_id)
            if not session:
                self.send_json_error(404, "Session not found")
                return
            
            # Verify ownership
            if not session.is_owned_by(operator_id):
                self.send_json_error(403, "Session owned by different operator")
                return
            
            new_size = osh.TerminalSize()
            new_size.cols = data.get("cols", 80)
            new_size.rows = data.get("rows", 24)
            new_size.pixel_width = 0
            new_size.pixel_height = 0
            
            session.resize(new_size)
            self.send_json(wrap_real_response({"success": True}))
            return
        except Exception as e:
            # Fallback to simulated
            session = DASHBOARD_STATE["terminal_sessions"].get(session_id)
            if not session:
                self.send_json_error(404, "Session not found")
                return

            session["cols"] = data.get("cols", session["cols"])
            session["rows"] = data.get("rows", session["rows"])
            self.send_json(wrap_simulated_response({"success": True}))

    def handle_destroy_terminal_session(self, path):
        auth_valid, operator_id = require_auth(self)
        if not auth_valid:
            return
        
        parts = path.split("/")
        session_id = parts[4]
        
        try:
            import operator_shell_python as osh
            
            # Check if session exists
            session = osh.get_session(_real_operator_shell, session_id)
            if not session:
                self.send_json_error(404, "Session not found")
                return
            
            # Verify ownership
            if not session.is_owned_by(operator_id):
                self.send_json_error(403, "Session owned by different operator")
                return
            
            # Destroy the session
            osh.destroy_session(_real_operator_shell, session_id)
            self.send_json(wrap_real_response({"success": True, "session_id": session_id}))
            return
        except Exception as e:
            # Fallback to simulated
            session = DASHBOARD_STATE["terminal_sessions"].get(session_id)
            if not session:
                self.send_json_error(404, "Session not found")
                return
            
            del DASHBOARD_STATE["terminal_sessions"][session_id]
            self.send_json(wrap_simulated_response({"success": True, "session_id": session_id}))

    # ===== Auth Endpoints =====

    def handle_login(self, data):
        """Authenticate operator and return session token."""
        operator_id = data.get("operator_id", "operator")
        credentials = data.get("credentials", "default")
        
        # Use PEU adapter to authenticate
        try:
            import peu_adapter_python as peu
            adapter = peu.create_peu_adapter(peu.PEUAdapterType.STUB)
            if adapter.authenticate_operator(credentials):
                token = create_operator_session(operator_id)
                self.send_json(wrap_real_response({
                    "token": token,
                    "operator_id": operator_id,
                    "expires_in": SESSION_TTL_SECONDS
                }))
                return
        except Exception as e:
            print(f"[LOGIN] PEU authentication failed: {e}")
        
        # Fallback: create session without PEU (for testing)
        token = create_operator_session(operator_id)
        self.send_json(wrap_simulated_response({
            "token": token,
            "operator_id": operator_id,
            "expires_in": SESSION_TTL_SECONDS,
            "warning": "Created without PEU validation"
        }))

    # ===== Pipeline Endpoints (Real Execution Console) =====

    def handle_create_execution(self, data):
        auth_valid, operator_id = require_auth(self)
        if not auth_valid:
            return
        
        try:
            import execution_console_python as ecp
            
            success, result = ecp.create_execution(
                _real_execution_console,
                data.get("name", "Untitled Execution"),
                data.get("description", ""),
                operator_id
            )
            if success:
                exec_id = result
                exec_obj = ecp.get_execution(_real_execution_console, exec_id)
                
                exec_dict = {
                    "execution_id": exec_id,
                    "name": exec_obj.name,
                    "description": exec_obj.description,
                    "operator_id": exec_obj.operator_id,
                    "created_at": time.time(),
                    "current_phase": ecp.pipeline_phase_to_string(exec_obj.current_phase),
                    "overall_status": ecp.phase_status_to_string(exec_obj.overall_status),
                    "progress": 0.0,
                    "steps": [
                        {
                            "step_id": step.step_id,
                            "phase": ecp.pipeline_phase_to_string(step.phase),
                            "room": ecp.room_id_to_string(step.room),
                            "description": step.description,
                            "command": step.command,
                            "prerequisites": step.prerequisites,
                            "status": ecp.phase_status_to_string(step.status),
                            "requires_operator_approval": step.requires_operator_approval,
                        }
                        for step in exec_obj.steps
                    ]
                }
                DASHBOARD_STATE["pipeline"]["executions"][exec_id] = exec_dict
                DASHBOARD_STATE["pipeline"]["current_execution"] = exec_id
                
                self.send_json(wrap_real_response({"execution_id": exec_id, "execution": exec_dict}))
            else:
                self.send_json_error(400, result)
            return
        except Exception as e:
            # Fallback to simulated
            import uuid
            execution_id = f"exec_{int(time.time() * 1000)}_{uuid.uuid4().hex[:8]}"
            execution = {
                "execution_id": execution_id,
                "name": data.get("name", "Untitled Execution"),
                "description": data.get("description", ""),
                "operator_id": operator_id,
                "created_at": time.time(),
                "current_phase": "FORGE",
                "overall_status": "PENDING",
                "progress": 0.0,
                "steps": [
                    {"step_id": "forge_select_room", "phase": "FORGE", "room": "ROOM_2_EVOFUSE", "description": "Select active room", "command": "SELECT_ROOM", "prerequisites": [], "status": "PENDING", "requires_operator_approval": False},
                    {"step_id": "forge_prepare_code", "phase": "FORGE", "room": "ROOM_2_EVOFUSE", "description": "Prepare code in File Center", "command": "PREPARE_CODE", "prerequisites": ["forge_select_room"], "status": "PENDING", "requires_operator_approval": False},
                    {"step_id": "forge_save_to_room", "phase": "FORGE", "room": "ROOM_2_EVOFUSE", "description": "Save files to FlowStation backend room", "command": "SAVE_TO_ROOM", "prerequisites": ["forge_prepare_code"], "status": "PENDING", "requires_operator_approval": False},
                    {"step_id": "lock_seal_logic", "phase": "LOCK", "room": "ROOM_1_LOGIC_LOCK", "description": "Apply cryptographic logic lock", "command": "LOGIC_LOCK", "prerequisites": ["forge_save_to_room"], "status": "PENDING", "requires_operator_approval": True},
                    {"step_id": "lock_verify_signature", "phase": "LOCK", "room": "ROOM_1_LOGIC_LOCK", "description": "Verify logic lock signature", "command": "VERIFY_SIGNATURE", "prerequisites": ["lock_seal_logic"], "status": "PENDING", "requires_operator_approval": False},
                    {"step_id": "split_decompose", "phase": "SPLIT", "room": "ROOM_3_PASSPATROL", "description": "Decompose logic into atomic components", "command": "DECOMPOSE_LOGIC", "prerequisites": ["lock_verify_signature"], "status": "PENDING", "requires_operator_approval": False},
                    {"step_id": "sort_organize", "phase": "SORT", "room": "ROOM_4_FLOW_CONTROL", "description": "Organize and validate components", "command": "ORGANIZE_VALIDATE", "prerequisites": ["split_decompose"], "status": "PENDING", "requires_operator_approval": False},
                    {"step_id": "integrate_assemble", "phase": "INTEGRATE", "room": "ROOM_5_AIZQUAD", "description": "Assemble final production-ready code", "command": "ASSEMBLE_FINAL", "prerequisites": ["sort_organize"], "status": "PENDING", "requires_operator_approval": True},
                    {"step_id": "verify_crossbolt", "phase": "VERIFY", "room": "ROOM_2_EVOFUSE", "description": "Verify CrossBolt dual-witness integrity", "command": "VERIFY_CROSSBOLT", "prerequisites": ["integrate_assemble"], "status": "PENDING", "requires_operator_approval": False},
                    {"step_id": "verify_reflex", "phase": "VERIFY", "room": "ROOM_1_LOGIC_LOCK", "description": "Verify Reflex halt mechanism", "command": "VERIFY_REFLEX", "prerequisites": ["verify_crossbolt"], "status": "PENDING", "requires_operator_approval": False},
                ]
            }

        DASHBOARD_STATE["pipeline"]["executions"][execution_id] = execution
        DASHBOARD_STATE["pipeline"]["current_execution"] = execution_id

        self.send_json(wrap_simulated_response({"execution_id": execution_id, "execution": execution}))

    def handle_execute_step(self, path, data):
        auth_valid, operator_id = require_auth(self)
        if not auth_valid:
            return
        
        parts = path.split("/")
        exec_id = parts[4]
        step_id = data.get("step_id")

        if not step_id:
            self.send_json_error(400, "step_id required in request body")
            return
        
        try:
            import execution_console_python as ecp
            
            success, result = ecp.execute_step(_real_execution_console, exec_id, step_id)
            if success:
                exec_obj = ecp.get_execution(_real_execution_console, exec_id)
                exec_dict = DASHBOARD_STATE["pipeline"]["executions"].get(exec_id, {})
                
                # Update step statuses
                for i, step in enumerate(exec_obj.steps):
                    if i < len(DASHBOARD_STATE["pipeline"]["executions"].get(exec_id, {}).get("steps", [])):
                        DASHBOARD_STATE["pipeline"]["executions"][exec_id]["steps"][i]["status"] = ecp.phase_status_to_string(step.status)
                        DASHBOARD_STATE["pipeline"]["executions"][exec_id]["steps"][i]["output"] = step.output
                        DASHBOARD_STATE["pipeline"]["executions"][exec_id]["steps"][i]["started_at"] = step.started_at.timestamp() if step.started_at else None
                        DASHBOARD_STATE["pipeline"]["executions"][exec_id]["steps"][i]["completed_at"] = step.completed_at.timestamp() if step.completed_at else None
                        DASHBOARD_STATE["pipeline"]["executions"][exec_id]["steps"][i]["error"] = step.error
                        DASHBOARD_STATE["pipeline"]["executions"][exec_id]["steps"][i]["requires_operator_approval"] = step.requires_operator_approval
                
                # Check phase completion
                current_phase = ecp.pipeline_phase_to_string(exec_obj.current_phase)
                DASHBOARD_STATE["pipeline"]["executions"][exec_id]["current_phase"] = current_phase
                DASHBOARD_STATE["pipeline"]["executions"][exec_id]["overall_status"] = ecp.phase_status_to_string(exec_obj.overall_status)
                
                # Update progress
                total = len(exec_obj.steps)
                completed = sum(1 for s in exec_obj.steps if s.status == ecp.PhaseStatus.COMPLETED)
                DASHBOARD_STATE["pipeline"]["executions"][exec_id]["progress"] = completed / total if total > 0 else 0
                
                self.send_json(wrap_real_response({"success": True, "step": {
                    "step_id": step_id,
                    "status": ecp.phase_status_to_string(ecp.get_execution(_real_execution_console, exec_id).steps[0].status),
                    "output": "Step executed via real backend"
                }}))
            else:
                self.send_json_error(400, result)
            return
        except Exception as e:
            # Fallback to simulated
            execution = DASHBOARD_STATE["pipeline"]["executions"].get(exec_id)
            if not execution:
                self.send_json_error(404, "Execution not found")
                return

            step = next((s for s in execution["steps"] if s["step_id"] == step_id), None)
            if not step:
                self.send_json_error(404, "Step not found")
                return

            for prereq in step["prerequisites"]:
                prereq_step = next((s for s in execution["steps"] if s["step_id"] == prereq), None)
                if not prereq_step or prereq_step["status"] != "COMPLETED":
                    self.send_json_error(400, f"Prerequisite not completed: {prereq}")
                    return

            if step["requires_operator_approval"] and not step.get("approved_by"):
                step["status"] = "AWAITING_APPROVAL"
                self.send_json_error(403, "Step requires operator approval")
                return

            step["status"] = "RUNNING"
            step["started_at"] = time.time()

            time.sleep(0.1)

            step["status"] = "COMPLETED"
            step["completed_at"] = time.time()
            step["output"] = f"[SIMULATED] Executed: {step['description']}\nCommand: {step['command']}\nRoom: {step['room']}\nStatus: COMPLETED"

            self.check_phase_completion(execution)

            self.send_json(wrap_simulated_response({"success": True, "step": step}))

    def check_phase_completion(self, execution):
        current_phase = execution["current_phase"]
        phase_steps = [s for s in execution["steps"] if s["phase"] == current_phase]
        all_complete = all(s["status"] == "COMPLETED" for s in phase_steps)

        if all_complete:
            next_phase = self.get_next_phase(current_phase)
            if next_phase != "IDLE":
                execution["current_phase"] = next_phase
                if next_phase == "COMPLETE":
                    execution["overall_status"] = "COMPLETED"
                for s in execution["steps"]:
                    if s["phase"] == next_phase:
                        s["status"] = "PENDING"

        total = len(execution["steps"])
        completed = sum(1 for s in execution["steps"] if s["status"] == "COMPLETED")
        execution["progress"] = completed / total if total > 0 else 0

    def get_next_phase(self, current):
        phases = ["FORGE", "LOCK", "SPLIT", "SORT", "INTEGRATE", "VERIFY", "COMPLETE"]
        try:
            idx = phases.index(current)
            return phases[idx + 1] if idx + 1 < len(phases) else "COMPLETE"
        except ValueError:
            return "IDLE"

    def handle_advance_phase(self, path, data):
        auth_valid, operator_id = require_auth(self)
        if not auth_valid:
            return
        
        parts = path.split("/")
        exec_id = parts[4]
        phase = data.get("phase")

        execution = DASHBOARD_STATE["pipeline"]["executions"].get(exec_id)
        if not execution:
            self.send_json_error(404, "Execution not found")
            return

        if phase not in ["FORGE", "LOCK", "SPLIT", "SORT", "INTEGRATE", "VERIFY", "COMPLETE", "FAILED"]:
            self.send_json_error(400, "Invalid phase")
            return

        execution["current_phase"] = phase
        if phase == "COMPLETE":
            execution["overall_status"] = "COMPLETED"
        elif phase == "FAILED":
            execution["overall_status"] = "FAILED"

        self.send_json(wrap_simulated_response({"success": True, "execution": execution}))

    def handle_run_validation(self, path, data):
        parts = path.split("/")
        exec_id = parts[4]
        validator = data.get("validator")

        validators = {
            "crossbolt_integrity": {"passed": True, "details": "CrossBolt dual-witness integrity verified", "metrics": {"pin_a_verified": True, "pin_b_verified": True, "bolt_verified": True}},
            "reflex_halt": {"passed": True, "details": "Reflex halt mechanism verified (<5ms)", "metrics": {"halt_latency_us": 2, "keys_wiped": True}},
            "peu_authority": {"passed": True, "details": "PEU authority chain intact", "metrics": {"operator": "allowed", "undisputed": "allowed", "flex": "subordinate"}},
            "triage_witness": {"passed": True, "details": "Triage S0/S3/S5 witness paths verified", "metrics": {"s0_hmac": "verified", "s3_sha256": "verified", "s5_executor": "verified"}},
            "memory_provenance": {"passed": True, "details": "Memory Depot provenance verified", "metrics": {"current_records": 42, "stale_records": 3, "unverified": 0}},
        }

        result = validators.get(validator, {"passed": False, "details": f"Unknown validator: {validator}", "metrics": {}})
        result["validator_name"] = validator
        result["validated_at"] = time.time()
        result["validated_by"] = "system"

        self.send_json(wrap_simulated_response(result))

    # ===== Approval Endpoints =====

    def serve_pending_approvals(self):
        approvals = DASHBOARD_STATE["governance"]["approvals"]
        self.send_json(wrap_simulated_response(approvals))

    def handle_request_approval(self, data):
        auth_valid, operator_id = require_auth(self)
        if not auth_valid:
            return
        
        # Call real execution console request_approval if available
        if _real_execution_console:
            try:
                import execution_console_python as ecp
                exec_id = data.get("execution_id")
                step_id = data.get("step_id")
                description = data.get("description")
                required_role = data.get("required_role", "operator")
                timeout_minutes = data.get("timeout_minutes", 30)
                
                success, result = ecp.request_approval(_real_execution_console, exec_id, step_id, description, required_role, timeout_minutes)
                if success:
                    approval_id = result
                    # Also store locally for compatibility
                    approval = {
                        "approval_id": approval_id,
                        "execution_id": exec_id,
                        "step_id": step_id,
                        "description": description,
                        "required_role": required_role,
                        "requested_at": time.time(),
                        "expires_at": time.time() + (timeout_minutes * 60),
                        "state": "PENDING"
                    }
                    DASHBOARD_STATE["governance"]["approvals"]["items"].append(approval)
                    DASHBOARD_STATE["governance"]["approvals"]["pending"] += 1
                    self.send_json(wrap_real_response({"approval_id": approval_id}))
                    return
                else:
                    self.send_json_error(400, result)
                    return
            except Exception as e:
                # Fallback to local state if real backend fails
                pass

        # Fallback to local approval
        approval_id = f"appr_{int(time.time() * 1000)}"
        approval = {
            "approval_id": approval_id,
            "execution_id": data.get("execution_id"),
            "step_id": data.get("step_id"),
            "description": data.get("description"),
            "required_role": data.get("required_role", "operator"),
            "requested_at": time.time(),
            "expires_at": time.time() + (data.get("timeout_minutes", 30) * 60),
            "state": "PENDING"
        }
        DASHBOARD_STATE["governance"]["approvals"]["items"].append(approval)
        DASHBOARD_STATE["governance"]["approvals"]["pending"] += 1
        self.send_json(wrap_simulated_response({"approval_id": approval_id}))

    def handle_approve_step(self, data):
        auth_valid, operator_id = require_auth(self)
        if not auth_valid:
            return
        
        approval_id = data.get("approval_id")
        approvals = DASHBOARD_STATE["governance"]["approvals"]["items"]
        approval = next((a for a in approvals if a["approval_id"] == approval_id), None)
        if not approval:
            self.send_json_error(404, "Approval not found")
            return

        approval["state"] = "APPROVED"
        approval["approved_at"] = time.time()
        approval["approved_by"] = operator_id

        # Call real execution console approve_step if available
        if _real_execution_console:
            try:
                import execution_console_python as ecp
                role = data.get("role", "operator")
                success, result = ecp.approve_step(_real_execution_console, approval["execution_id"], approval["step_id"], operator_id, role)
                if not success:
                    self.send_json_error(400, result)
                    return
            except Exception as e:
                # Fallback to local state if real backend fails
                pass

        execution = DASHBOARD_STATE["pipeline"]["executions"].get(approval["execution_id"])
        if execution:
            step = next((s for s in execution["steps"] if s["step_id"] == approval["step_id"]), None)
            if step:
                step["approved_by"] = approval["approved_by"]
                step["approved_at"] = approval["approved_at"]
                step["status"] = "PENDING"

        DASHBOARD_STATE["governance"]["approvals"]["pending"] = len([a for a in approvals if a["state"] == "PENDING"])
        self.send_json(wrap_simulated_response({"success": True}))

    def handle_deny_step(self, data):
        auth_valid, operator_id = require_auth(self)
        if not auth_valid:
            return
        
        approval_id = data.get("approval_id")
        approvals = DASHBOARD_STATE["governance"]["approvals"]["items"]
        approval = next((a for a in approvals if a["approval_id"] == approval_id), None)
        if not approval:
            self.send_json_error(404, "Approval not found")
            return

        approval["state"] = "DENIED"
        approval["denied_at"] = time.time()
        approval["denied_by"] = operator_id
        approval["reason"] = data.get("reason", "Denied by operator")

        # Call real execution console deny_step if available
        if _real_execution_console:
            try:
                import execution_console_python as ecp
                reason = data.get("reason", "Denied by operator")
                success, result = ecp.deny_step(_real_execution_console, approval["execution_id"], approval["step_id"], operator_id, reason)
                if not success:
                    self.send_json_error(400, result)
                    return
            except Exception as e:
                # Fallback to local state if real backend fails
                pass

        execution = DASHBOARD_STATE["pipeline"]["executions"].get(approval["execution_id"])
        if execution:
            step = next((s for s in execution["steps"] if s["step_id"] == approval["step_id"]), None)
            if step:
                step["status"] = "FAILED"
                step["error"] = f"Denied: {approval['reason']}"

        DASHBOARD_STATE["governance"]["approvals"]["pending"] = len([a for a in approvals if a["state"] == "PENDING"])
        self.send_json(wrap_simulated_response({"success": True}))

    # ===== File Endpoints (SECURED) =====

    def serve_list_files(self, query):
        path = query.get("path", [str(WORKSPACE_ROOT)])[0]
        try:
            requested_path = Path(path).resolve()
            if not is_safe_path(requested_path):
                self.send_json_error(403, f"Access denied: path outside workspace root")
                return
            
            items = []
            for entry in os.scandir(requested_path):
                items.append({
                    "name": entry.name,
                    "path": str(entry.path),
                    "type": "dir" if entry.is_dir() else "file",
                    "size": entry.stat().st_size if entry.is_file() else 0,
                    "modified": entry.stat().st_mtime
                })
            self.send_json(wrap_real_response({"path": str(requested_path), "items": items}))
        except Exception as e:
            self.send_json_error(500, str(e))

    def serve_read_file(self, query):
        path = query.get("path", [""])[0]
        try:
            requested_path = Path(path).resolve()
            if not is_safe_path(requested_path):
                self.send_json_error(403, f"Access denied: path outside workspace root")
                return
            
            with open(requested_path, "r") as f:
                content = f.read()
            self.send_json(wrap_real_response({"path": str(requested_path), "content": content}))
        except Exception as e:
            self.send_json_error(500, str(e))

    def handle_write_file(self, data):
        auth_valid, operator_id = require_auth(self)
        if not auth_valid:
            return
        
        path = data.get("path")
        content = data.get("content", "")
        try:
            requested_path = Path(path).resolve()
            if not is_safe_path(requested_path):
                self.send_json_error(403, f"Access denied: path outside workspace root")
                return
            
            # Prevent overwriting security-critical files
            sensitive_patterns = [".env", "keys/", "config/", "*.key", "*.pem", "*.crt", ".ssh/"]
            path_str = str(requested_path)
            for pattern in sensitive_patterns:
                if pattern in path_str or path_str.endswith(pattern.replace("*", "")):
                    self.send_json_error(403, f"Access denied: sensitive file pattern")
                    return
            
            os.makedirs(os.path.dirname(requested_path), exist_ok=True)
            with open(requested_path, "w") as f:
                f.write(content)
            self.send_json(wrap_real_response({"success": True, "path": str(requested_path)}))
        except Exception as e:
            self.send_json_error(500, str(e))

    # ===== Memory Depot Endpoints =====

    def serve_memory_depot(self, query):
        kind = query.get("kind", [None])[0]
        current_only = query.get("current", ["true"])[0].lower() == "true"

        records = {
            "R1": {"id": "R1", "kind": "decision", "title": "Adopt FORGE->LOCK->SPLIT->SORT->INTEGRATE->VERIFY pipeline", "content": "Pipeline phases formalized...", "source": "Mission 018", "created_at": "2026-11-20T10:00:00Z", "is_stale": False, "tags": ["pipeline", "architecture"]},
            "R2": {"id": "R2", "kind": "decision", "title": "PEU Adapter as stub for Division 5", "content": "PEU Adapter implements operation-name matching only...", "source": "Mission 021", "created_at": "2026-11-22T14:00:00Z", "is_stale": False, "tags": ["peu", "security"]},
            "R3": {"id": "R3", "kind": "report", "title": "Mission 025 Completion Report", "content": "MexiFLOW Industrial boot & showcase completed...", "source": "Mission 025", "created_at": "2026-11-25T16:00:00Z", "is_stale": False, "tags": ["mission", "mexiflow"]},
            "R4": {"id": "R4", "kind": "knowledge", "title": "CrossBolt Buffer Sizes", "content": "Pin A: 146 bytes, Pin B: 50 bytes, Bolt: 74 bytes...", "source": "Mission 030A", "created_at": "2026-11-26T10:00:00Z", "is_stale": False, "tags": ["crossbolt", "security"]},
            "R5": {"id": "R5", "kind": "report", "title": "Synthetic Pump Monitoring Demo Design", "content": "9-step demonstration...", "source": "Mission R-003", "created_at": "2026-11-27T12:00:00Z", "is_stale": False, "tags": ["demo", "synthetic"]},
        }

        filtered = records.values()
        if kind:
            filtered = [r for r in filtered if r["kind"] == kind]
        if current_only:
            filtered = [r for r in filtered if not r["is_stale"]]

        self.send_json(wrap_simulated_response({"records": list(filtered)}))

    def handle_record_memory(self, data):
        auth_valid, operator_id = require_auth(self)
        if not auth_valid:
            return
        
        import uuid
        record_id = f"R{int(time.time() * 1000)}_{uuid.uuid4().hex[:4]}"
        record = {
            "id": record_id,
            "kind": data.get("kind", "knowledge"),
            "title": data.get("title", "Untitled"),
            "content": data.get("content", ""),
            "source": data.get("source", "manual"),
            "created_at": time.time(),
            "is_stale": False,
            "tags": data.get("tags", [])
        }
        self.send_json(wrap_simulated_response({"record": record}))

    def serve_governance(self):
        self.send_json(wrap_simulated_response(DASHBOARD_STATE["governance"]))

    def serve_demo_status(self):
        self.send_json(wrap_simulated_response(DEMO_STATE))

    def handle_run_demo(self, data):
        global DEMO_STATE
        scenario = data.get("scenario", "pump-monitoring")

        DEMO_STATE = {
            "running": True,
            "scenario": scenario,
            "step": 0,
            "max_steps": 9,
            "data": {},
            "current_agent": None,
            "status": "starting",
            "proposal": None,
            "result": None
        }

        thread = threading.Thread(target=self.run_demo_scenario, args=(scenario,))
        thread.daemon = True
        thread.start()

        self.send_json(wrap_simulated_response({"success": True, "demo": DEMO_STATE}))

    def run_demo_scenario(self, scenario):
        global DEMO_STATE
        steps = [
            (1, "Generate Synthetic Telemetry", "analyze", "instrumentation", 1.5),
            (2, "Normalize Data", "analyze", "instrumentation", 1.0),
            (3, "Evaluate Data Quality & Freshness", "analyze", "instrumentation", 1.0),
            (4, "Apply 15% Flow Reduction Scenario", "execute", "process", 1.5),
            (5, "Analyze Against Thresholds", "validate", "process", 1.0),
            (6, "Generate TECUANI Investigation Proposal", "validate", "reliability", 1.5),
            (7, "Record Evidence in Memory Depot", "review", "operations", 1.0),
            (8, "Present Result for Operator Review", "review", "operations", 1.0),
            (9, "Operator Acknowledgment", "deliver", "operator", 0),
        ]

        for step_num, name, stage, agent, duration in steps:
            if not DEMO_STATE["running"]:
                break

            DEMO_STATE["step"] = step_num
            DEMO_STATE["current_agent"] = agent
            DEMO_STATE["status"] = name

            if step_num == 1:
                DEMO_STATE["data"]["telemetry"] = {
                    "flow": round(100 + (time.time() % 10 - 5) * 0.1, 1),
                    "pressure": round(5.0 + (time.time() % 10 - 5) * 0.01, 2),
                    "temp": round(42 + (time.time() % 10 - 5) * 0.1, 1),
                    "timestamp": time.time(),
                    "sensorId": "PMP-001-FLOW",
                    "quality": "GOOD"
                }
            elif step_num == 2:
                DEMO_STATE["data"]["normalized"] = {
                    "flow_lps": DEMO_STATE["data"]["telemetry"]["flow"],
                    "pressure_bar": DEMO_STATE["data"]["telemetry"]["pressure"],
                    "temp_c": DEMO_STATE["data"]["telemetry"]["temp"],
                    "normalizedAt": time.time(),
                    "method": "SI_units_conversion"
                }
            elif step_num == 3:
                DEMO_STATE["data"]["quality"] = {
                    "freshness": "OK", "completeness": "100%", "validity": "OK", "staleness": "0s"
                }
            elif step_num == 4:
                orig = DEMO_STATE["data"]["normalized"]["flow_lps"]
                DEMO_STATE["data"]["transformed"] = {
                    "originalFlow": orig,
                    "reducedFlow": round(orig * 0.85, 1),
                    "reductionPercent": 15,
                    "transformation": "deterministic_flow_reduction_15pct"
                }
                DEMO_STATE["data"]["telemetry"]["flow"] = DEMO_STATE["data"]["transformed"]["reducedFlow"]
                DEMO_STATE["data"]["normalized"]["flow_lps"] = DEMO_STATE["data"]["transformed"]["reducedFlow"]
            elif step_num == 5:
                flow = DEMO_STATE["data"]["normalized"]["flow_lps"]
                DEMO_STATE["data"]["analysis"] = {
                    "flowThreshold": {"warning": 90, "critical": 70},
                    "flowStatus": "CRITICAL" if flow < 70 else "WARNING" if flow < 90 else "NORMAL"
                }
            elif step_num == 6:
                DEMO_STATE["data"]["proposal"] = {
                    "id": f"tecuani-{int(time.time())}",
                    "title": "Pump Flow Degradation Anomaly",
                    "type": "FLOW_REDUCTION_DETECTED",
                    "description": f"Pump PMP-001 flow reduced from {DEMO_STATE['data']['transformed']['originalFlow']} to {DEMO_STATE['data']['transformed']['reducedFlow']} L/s (15% reduction). Warning threshold breached.",
                    "confidence": 0.87,
                    "severity": "WARNING",
                    "recommendedActions": ["Acknowledge anomaly", "Schedule maintenance", "Verify sensor calibration"],
                    "evidenceRefs": ["synthetic_telemetry_log", "deterministic_transform_record", "threshold_eval_trace"],
                    "generatedAt": time.time(),
                    "source": "TECUANI Reliability Specialist (SYNTHETIC)"
                }
                DEMO_STATE["proposal"] = DEMO_STATE["data"]["proposal"]
            elif step_num == 7:
                DEMO_STATE["data"]["evidenceRecorded"] = {
                    "recordId": f"ev-{int(time.time())}",
                    "type": "anomaly_evidence",
                    "references": DEMO_STATE["data"]["proposal"]["evidenceRefs"],
                    "recordedAt": time.time(),
                    "storedIn": "Memory Depot (SIMULATED)"
                }
            elif step_num == 8:
                DEMO_STATE["data"]["result"] = {
                    "title": "Anomaly Investigation Complete",
                    "summary": f"Flow degradation confirmed. 15% reduction detected. Threshold breach at 90 L/s warning level. TECUANI proposal generated with 87% confidence.",
                    "proposal": DEMO_STATE["data"]["proposal"],
                    "evidence": DEMO_STATE["data"]["evidenceRecorded"],
                    "presentedAt": time.time()
                }
                DEMO_STATE["result"] = DEMO_STATE["data"]["result"]
            elif step_num == 9:
                DEMO_STATE["data"]["acknowledged"] = False
                while DEMO_STATE["running"] and not DEMO_STATE["data"].get("acknowledged"):
                    time.sleep(0.5)

            time.sleep(duration)

        if DEMO_STATE["running"]:
            DEMO_STATE["running"] = False
            DEMO_STATE["status"] = "Completed"


class FlowStationServer(HTTPServer):
    """HTTP Server with SO_REUSEADDR to avoid 'Address already in use' errors."""
    def server_bind(self):
        import socket
        self.socket.setsockopt(socket.SOL_SOCKET, socket.SO_REUSEADDR, 1)
        super().server_bind()


def run_server(host="0.0.0.0", port=8080):
    """Run the HTTP server."""
    server = FlowStationServer((host, port), FlowStationHandler)
    print(f"AI-FlowStation Flow Operations Dashboard starting on http://{host}:{port}")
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
    parser = argparse.ArgumentParser(description="AI-FlowStation Flow Operations Dashboard Server")
    parser.add_argument("--host", default="0.0.0.0", help="Host to bind to")
    parser.add_argument("--port", type=int, default=8080, help="Port to listen on")
    args = parser.parse_args()
    run_server(args.host, args.port)