#!/bin/bash
# ════════════════════════════════════════════════════════════════════════════════
#  MEXIFLOW INDUSTRIAL — Local Startup Script
#  AI-FlowStation | Sovereign PEU | FC_FLOW MESH
# ════════════════════════════════════════════════════════════════════════════════

set -euo pipefail

# Colors
CYAN='\033[96m'
GREEN='\033[92m'
YELLOW='\033[93m'
RED='\033[91m'
BOLD='\033[1m'
RESET='\033[0m'
DIM='\033[2m'

# Configuration
REPO_ROOT="$(cd "$(dirname "${BASH_SOURCE[0]}")" && pwd)"
VENV_DIR="${REPO_ROOT}/.venv"
DASHBOARD_PORT="${MEXIFLOW_PORT:-8080}"
DASHBOARD_HOST="${MEXIFLOW_HOST:-0.0.0.0}"
PID_FILE="${REPO_ROOT}/.mexiflow.pid"
LOG_FILE="${REPO_ROOT}/mexiflow.log"

print_banner() {
    echo -e "${CYAN}${BOLD}"
    cat << 'EOF'
╔══════════════════════════════════════════════════════════════════════════════════╗
║                                                                              ║
║    ███╗   ███╗ ██████╗ ██████╗ ███████╗██████╗ ██╗     ██╗ ██████╗ ██████╗    ║
║    ████╗ ████║██╔═══██╗██╔══██╗██╔════╝██╔══██╗██║     ██║██╔═══██╗██╔══██╗   ║
║    ██╔████╔██║██║   ██║██║  ██║█████╗  ██████╔╝██║     ██║██║   ██║██║  ██║   ║
║    ██║╚██╔╝██║██║   ██║██║  ██║██╔══╝  ██╔══██╗██║     ██║██║   ██║██║  ██║   ║
║    ██║ ╚═╝ ██║╚██████╔╝██████╔╝███████╗██║  ██║███████╗██║╚██████╔╝██████╔╝   ║
║    ╚═╝     ╚═╝ ╚═════╝ ╚═════╝ ╚══════╝╚═╝  ╚═╝╚══════╝╚═╝ ╚═════╝ ╚═════╝    ║
║                                                                              ║
║           INDUSTRIAL — AI-FlowStation | Sovereign PEU | FC_FLOW MESH        ║
║                                                                              ║
╚═════════════════════════════════════════════════════════════════════════════════╝
EOF
    echo -e "${RESET}"
}

log() {
    echo "[$(date '+%Y-%m-%d %H:%M:%S')] $*" | tee -a "$LOG_FILE"
}

check_dependencies() {
    log "${CYAN}Checking dependencies...${RESET}"
    
    # Check Python
    if ! command -v python3 &> /dev/null; then
        log "${RED}Python 3 not found${RESET}"
        return 1
    fi
    
    # Check virtual environment
    if [[ ! -d "$VENV_DIR" ]]; then
        log "${YELLOW}Virtual environment not found, creating...${RESET}"
        python3 -m venv "$VENV_DIR"
        "$VENV_DIR/bin/pip" install -q cryptography==42.0.8 rich==13.7.1 tqdm==4.66.4 pydantic==1.10.13 PyYAML==6.0.1 click==8.1.7 watchdog==4.0.1 2>&1 | tail -3
    fi
    
    # Check C++ build
    if [[ ! -f "${REPO_ROOT}/build/libpeu_adapter.a" ]]; then
        log "${YELLOW}C++ libraries not built, building...${RESET}"
        cd "$REPO_ROOT"
        mkdir -p build
        cd build
        cmake .. -DCMAKE_BUILD_TYPE=Release 2>&1 | tail -5
        make -j$(nproc) 2>&1 | tail -5
    fi
    
    log "${GREEN}✓ Dependencies ready${RESET}"
    return 0
}

initialize_workspace() {
    log "${CYAN}Initializing workspace...${RESET}"
    
    cd "$REPO_ROOT"
    
    # Create directory structure
    local dirs=(
        "forge/active"
        "forge/locked"
        "forge/versions"
        "splitter/input"
        "splitter/output"
        "sorter/input"
        "sorter/output"
        "integration/input"
        "integration/merge"
        "integration/logic_locks"
        "integration/output/mesh"
        "shared"
        "engine"
        ".lab/human-room"
        ".lab/ai-room"
    )
    
    for dir in "${dirs[@]}"; do
        mkdir -p "$dir"
    done
    
    # Create demo room if it doesn't exist
    if [[ ! -d "forge/active/mexiflow-demo" ]]; then
        mkdir -p "forge/active/mexiflow-demo"
        cat > "forge/active/mexiflow-demo/main.py" << 'EOF'
"""
MexiFLOW Industrial — Demo Room
Sovereign PEU | FC_FLOW MESH
"""

from typing import Dict, List, Optional
from dataclasses import dataclass
from datetime import datetime


@dataclass
class SensorReading:
    """Industrial sensor data point."""
    sensor_id: str
    value: float
    unit: str
    timestamp: datetime
    quality: str = "GOOD"


@dataclass
class ProcessStatus:
    """Process control status."""
    process_id: str
    state: str  # RUNNING, STOPPED, ALARM, MAINTENANCE
    setpoint: float
    actual: float
    alarm_active: bool = False


def read_sensor(sensor_id: str) -> Optional[SensorReading]:
    """Read a sensor value (simulated)."""
    import random
    return SensorReading(
        sensor_id=sensor_id,
        value=round(random.uniform(20.0, 100.0), 2),
        unit="°C",
        timestamp=datetime.now(),
    )


def control_loop(process: ProcessStatus) -> ProcessStatus:
    """Basic PID-like control loop (simulated)."""
    error = process.setpoint - process.actual
    adjustment = error * 0.1
    process.actual += adjustment
    process.alarm_active = abs(error) > 5.0
    return process


def get_system_health() -> Dict[str, str]:
    """Return overall system health status."""
    return {
        "plc_connection": "OK",
        "scada_link": "OK",
        "historian": "OK",
        "safety_system": "ARMED",
        "redundancy": "ACTIVE",
    }


def emergency_stop(process_id: str) -> bool:
    """Emergency stop a process (requires authorization)."""
    # In production: check PEU authorization
    print(f"EMERGENCY STOP: {process_id}")
    return True
EOF
    fi
    
    log "${GREEN}✓ Workspace initialized${RESET}"
    return 0
}

start_dashboard() {
    log "${CYAN}Starting MexiFLOW Industrial Dashboard on ${DASHBOARD_HOST}:${DASHBOARD_PORT}...${RESET}"
    
    cd "$REPO_ROOT"
    
    # Start the dashboard server in background
    nohup "$VENV_DIR/bin/python" src/pipeline/mexiflow_dashboard.py \
        --host "$DASHBOARD_HOST" \
        --port "$DASHBOARD_PORT" \
        --repo-root "$REPO_ROOT" \
        >> "$LOG_FILE" 2>&1 &
    
    local pid=$!
    echo $pid > "$PID_FILE"
    
    # Wait for server to start
    sleep 2
    
    # Check if process is still running
    if kill -0 $pid 2>/dev/null; then
        log "${GREEN}✓ Dashboard started (PID: $pid)${RESET}"
        log "${GREEN}✓ Access at: http://localhost:${DASHBOARD_PORT}${RESET}"
        return 0
    else
        log "${RED}✗ Dashboard failed to start${RESET}"
        return 1
    fi
}

run_pipeline_demo() {
    log "${CYAN}Running pipeline demo...${RESET}"
    
    cd "$REPO_ROOT"
    
    # Run flow_lock to lock the demo room
    "$VENV_DIR/bin/python" src/pipeline/flow_lock.py lock mexiflow-demo v1 2>&1 | tail -10
    
    # Run flow_split
    "$VENV_DIR/bin/python" src/pipeline/flow_split.py split mexiflow-demo 2>&1 | tail -10
    
    # Run flow_sort
    "$VENV_DIR/bin/python" src/pipeline/flow_sort.py sort mexiflow-demo 2>&1 | tail -10
    
    # Set up PIN for flow_integrate (demo mode - use fixed PIN)
    local pin="123456"
    local shared_dir="${REPO_ROOT}/shared"
    mkdir -p "$shared_dir"
    
    # Hash the PIN using the same method as flow_integrate
    local pin_hash=$("$VENV_DIR/bin/python" -c "
import hashlib, hmac
salt = b'aizquad_sovereign_salt_v1'
key = hashlib.pbkdf2_hmac('sha256', b'$pin', salt, iterations=260_000)
print(key.hex())
")
    echo "$pin_hash" > "$shared_dir/.pin"
    
    # Create a valid session
    local now=$(date +%s)
    local expires=$((now + 14400))
    cat > "$shared_dir/.session" << EOF
{"created_at": $now, "expires_at": $expires, "active": true}
EOF
    
    # Run flow_integrate with unlocked workstation
    "$VENV_DIR/bin/python" src/pipeline/flow_integrate.py merge mexiflow-demo 2>&1 | tail -10
    "$VENV_DIR/bin/python" src/pipeline/flow_integrate.py seal mexiflow-demo 2>&1 | tail -10
    "$VENV_DIR/bin/python" src/pipeline/flow_integrate.py surface mexiflow-demo 2>&1 | tail -10
    "$VENV_DIR/bin/python" src/pipeline/flow_integrate.py wire mexiflow-demo 2>&1 | tail -10
    
    log "${GREEN}✓ Pipeline demo complete${RESET}"
}

show_status() {
    log "${CYAN}System Status:${RESET}"
    "$VENV_DIR/bin/python" src/pipeline/lab_status.py
}

main() {
    print_banner
    
    log "Starting MexiFLOW Industrial..."
    
    # Check if already running
    if [[ -f "$PID_FILE" ]] && kill -0 "$(cat "$PID_FILE")" 2>/dev/null; then
        log "${YELLOW}MexiFLOW already running (PID: $(cat "$PID_FILE"))${RESET}"
        log "Use stop_mexiflow.sh to stop first"
        exit 1
    fi
    
    check_dependencies || exit 1
    initialize_workspace || exit 1
    run_pipeline_demo || log "${YELLOW}Pipeline demo had issues (non-fatal)${RESET}"
    start_dashboard || exit 1
    show_status
    
    log ""
    log "${GREEN}${BOLD}╔══════════════════════════════════════════════════════════════════════════════╗${RESET}"
    log "${GREEN}${BOLD}║  MEXIFLOW INDUSTRIAL — RUNNING                                             ║${RESET}"
    log "${GREEN}${BOLD}╚══════════════════════════════════════════════════════════════════════════════╝${RESET}"
    log ""
    log "Dashboard: http://localhost:${DASHBOARD_PORT}"
    log "Logs:      ${LOG_FILE}"
    log "Stop:      ./stop_mexiflow.sh"
    log ""
    log "${DIM}Press Ctrl+C to stop (or run ./stop_mexiflow.sh)${RESET}"
    
    # Keep script running if in foreground mode
    if [[ "${MEXIFLOW_FOREGROUND:-0}" == "1" ]]; then
        wait "$(cat "$PID_FILE")"
    fi
}

# Handle arguments
case "${1:-}" in
    --help|-h)
        echo "Usage: $0 [options]"
        echo ""
        echo "Options:"
        echo "  --help, -h       Show this help"
        echo "  --foreground     Run in foreground (don't daemonize)"
        echo "  --no-demo        Skip pipeline demo"
        echo ""
        echo "Environment variables:"
        echo "  MEXIFLOW_PORT    Dashboard port (default: 8080)"
        echo "  MEXIFLOW_HOST    Dashboard host (default: 0.0.0.0)"
        exit 0
        ;;
    --foreground)
        export MEXIFLOW_FOREGROUND=1
        main
        ;;
    --no-demo)
        # Skip demo but still start dashboard
        print_banner
        check_dependencies || exit 1
        initialize_workspace || exit 1
        start_dashboard || exit 1
        show_status
        if [[ "${MEXIFLOW_FOREGROUND:-0}" == "1" ]]; then
            wait "$(cat "$PID_FILE")"
        fi
        ;;
    *)
        main
        ;;
esac