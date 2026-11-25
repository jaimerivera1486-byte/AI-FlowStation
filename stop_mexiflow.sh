#!/bin/bash
# ════════════════════════════════════════════════════════════════════════════════
#  MEXIFLOW INDUSTRIAL — Stop Script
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

REPO_ROOT="$(cd "$(dirname "${BASH_SOURCE[0]}")" && pwd)"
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
║                    INDUSTRIAL — SHUTDOWN SEQUENCE                           ║
║                                                                              ║
╚═════════════════════════════════════════════════════════════════════════════════╝
EOF
    echo -e "${RESET}"
}

log() {
    echo "[$(date '+%Y-%m-%d %H:%M:%S')] $*" | tee -a "$LOG_FILE"
}

main() {
    print_banner
    
    log "Initiating MexiFLOW Industrial shutdown..."
    
    if [[ ! -f "$PID_FILE" ]]; then
        log "${YELLOW}No PID file found. Dashboard may not be running.${RESET}"
        
        # Try to find and kill any python dashboard processes
        local pids=$(pgrep -f "mexiflow_dashboard.py" 2>/dev/null || true)
        if [[ -n "$pids" ]]; then
            log "${YELLOW}Found dashboard processes: $pids${RESET}"
            for pid in $pids; do
                log "Stopping process $pid..."
                kill -TERM "$pid" 2>/dev/null || true
            done
            sleep 1
            for pid in $pids; do
                if kill -0 "$pid" 2>/dev/null; then
                    log "Force killing $pid..."
                    kill -KILL "$pid" 2>/dev/null || true
                fi
            done
            log "${GREEN}✓ Dashboard processes stopped${RESET}"
        else
            log "${DIM}No dashboard processes found${RESET}"
        fi
        return 0
    fi
    
    local pid=$(cat "$PID_FILE")
    
    if ! kill -0 "$pid" 2>/dev/null; then
        log "${YELLOW}Process $pid not running${RESET}"
        rm -f "$PID_FILE"
        return 0
    fi
    
    log "Stopping dashboard (PID: $pid)..."
    
    # Graceful shutdown
    kill -TERM "$pid" 2>/dev/null || true
    
    # Wait for graceful shutdown
    local count=0
    while kill -0 "$pid" 2>/dev/null && [[ $count -lt 10 ]]; do
        sleep 0.5
        ((count++))
    done
    
    # Force kill if still running
    if kill -0 "$pid" 2>/dev/null; then
        log "${YELLOW}Process did not stop gracefully, force killing...${RESET}"
        kill -KILL "$pid" 2>/dev/null || true
        sleep 0.5
    fi
    
    if kill -0 "$pid" 2>/dev/null; then
        log "${RED}✗ Failed to stop process $pid${RESET}"
        return 1
    else
        log "${GREEN}✓ Dashboard stopped${RESET}"
    fi
    
    # Clean up PID file
    rm -f "$PID_FILE"
    
    # Lock the workstation (Sovereign PEU)
    log "${CYAN}Locking workstation...${RESET}"
    cd "$REPO_ROOT"
    if [[ -d ".venv" ]]; then
        .venv/bin/python src/pipeline/flow_integrate.py lock 2>&1 | tail -5 || true
    fi
    
    log ""
    log "${GREEN}${BOLD}╔══════════════════════════════════════════════════════════════════════════════╗${RESET}"
    log "${GREEN}${BOLD}║  MEXIFLOW INDUSTRIAL — STOPPED                                             ║${RESET}"
    log "${GREEN}${BOLD}╚══════════════════════════════════════════════════════════════════════════════╝${RESET}"
    log ""
    log "Workstation locked. Session secured."
    log "Run ./start_mexiflow.sh to restart."
}

main "$@"