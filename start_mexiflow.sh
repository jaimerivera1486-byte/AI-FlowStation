#!/bin/bash
# MexiFLOW Industrial — Startup Script
# Starts the local dashboard server and verifies system state
# Runs on Debian/Termux/Android

set -e

# Colors
RED='\033[0;31m'
GREEN='\033[0;32m'
YELLOW='\033[1;33m'
CYAN='\033[0;36m'
BOLD='\033[1m'
RESET='\033[0m'

# Configuration
REPO_ROOT="/root/FlowStation-CommandCenter/repos/AI-FlowStation"
DASHBOARD_DIR="$REPO_ROOT/dashboard"
BUILD_DIR="$REPO_ROOT/build"
DASHBOARD_PORT=8080
PID_FILE="/tmp/mexiflow_dashboard.pid"
LOG_FILE="/tmp/mexiflow_dashboard.log"

echo -e "${CYAN}${BOLD}╔══════════════════════════════════════════════════════════════╗${RESET}"
echo -e "${CYAN}${BOLD}║       MexiFLOW Industrial — Local Startup v0.1.0            ║${RESET}"
echo -e "${CYAN}${BOLD}║       Mission 025 — Boot & Showcase                         ║${RESET}"
echo -e "${CYAN}${BOLD}╚══════════════════════════════════════════════════════════════╝${RESET}"
echo ""

# Function to check if process is running
check_pid() {
    if [ -f "$PID_FILE" ]; then
        local pid=$(cat "$PID_FILE" 2>/dev/null)
        if [ -n "$pid" ] && kill -0 "$pid" 2>/dev/null; then
            echo "$pid"
            return 0
        fi
    fi
    return 1
}

# Function to stop existing dashboard
stop_existing() {
    local pid=$(check_pid)
    if [ -n "$pid" ]; then
        echo -e "${YELLOW}Stopping existing dashboard (PID: $pid)...${RESET}"
        kill "$pid" 2>/dev/null
        sleep 1
        if kill -0 "$pid" 2>/dev/null; then
            kill -9 "$pid" 2>/dev/null
        fi
        rm -f "$PID_FILE"
        echo -e "${GREEN}Stopped.${RESET}"
    fi
}

# Verify repository
echo -e "${CYAN}Verifying repository...${RESET}"
if [ ! -d "$REPO_ROOT/.git" ]; then
    echo -e "${RED}Error: Not a git repository: $REPO_ROOT${RESET}"
    exit 1
fi

cd "$REPO_ROOT"
BRANCH=$(git branch --show-current 2>/dev/null || echo "unknown")
COMMIT=$(git rev-parse --short HEAD 2>/dev/null || echo "unknown")
echo -e "  Branch: ${GREEN}$BRANCH${RESET}"
echo -e "  Commit: ${GREEN}$COMMIT${RESET}"

# Verify build
echo -e "${CYAN}Verifying build...${RESET}"
if [ ! -d "$BUILD_DIR" ]; then
    echo -e "${YELLOW}Build directory not found. Building...${RESET}"
    cd "$REPO_ROOT"
    mkdir -p build && cd build
    cmake .. -DCMAKE_BUILD_TYPE=Release
    make -j$(nproc)
else
    # Quick check - verify libraries exist
    LIBS=("libpeu_adapter.a" "libfc_flow_adapter.a" "libnative_ai.a" "liboperator_shell.a" "libexecution_console.a")
    for lib in "${LIBS[@]}"; do
        if [ ! -f "$BUILD_DIR/$lib" ]; then
            echo -e "${YELLOW}Library missing: $lib. Rebuilding...${RESET}"
            cd "$REPO_ROOT/build"
            make -j$(nproc)
            break
        fi
    done
fi
echo -e "${GREEN}Build verified.${RESET}"

# Run tests
echo -e "${CYAN}Running tests...${RESET}"
cd "$BUILD_DIR"
if ctest --output-on-failure 2>&1 | grep -q "100% tests passed"; then
    echo -e "${GREEN}All tests passed.${RESET}"
else
    echo -e "${YELLOW}Some tests failed. Continuing anyway...${RESET}"
fi

# Check dashboard script
echo -e "${CYAN}Checking dashboard...${RESET}"
if [ ! -f "$DASHBOARD_DIR/server.py" ]; then
    echo -e "${RED}Error: Dashboard server not found at $DASHBOARD_DIR/server.py${RESET}"
    exit 1
fi

# Check Python
if ! command -v python3 &> /dev/null; then
    echo -e "${RED}Error: python3 not found${RESET}"
    exit 1
fi
echo -e "  Python: ${GREEN}$(python3 --version)${RESET}"

# Stop any existing dashboard
stop_existing

# Start dashboard
echo -e "${CYAN}Starting MexiFLOW Industrial Dashboard on port $DASHBOARD_PORT...${RESET}"
cd "$DASHBOARD_DIR"

# Run in background
nohup python3 server.py --host 0.0.0.0 --port $DASHBOARD_PORT > "$LOG_FILE" 2>&1 &
DASHBOARD_PID=$!
echo $DASHBOARD_PID > "$PID_FILE"

# Wait for server to start
sleep 2

# Verify server is running
if kill -0 "$DASHBOARD_PID" 2>/dev/null; then
    echo -e "${GREEN}Dashboard started successfully (PID: $DASHBOARD_PID)${RESET}"
else
    echo -e "${RED}Failed to start dashboard. Check log: $LOG_FILE${RESET}"
    cat "$LOG_FILE"
    exit 1
fi

# Test health endpoint
sleep 1
if curl -s -f "http://localhost:$DASHBOARD_PORT/api/health" > /dev/null 2>&1; then
    echo -e "${GREEN}Health check passed.${RESET}"
else
    echo -e "${YELLOW}Health check not responding yet (may need more time).${RESET}"
fi

# Get local IP for display
LOCAL_IP=$(hostname -I | awk '{print $1}')
if [ -z "$LOCAL_IP" ]; then
    LOCAL_IP="localhost"
fi

echo ""
echo -e "${CYAN}${BOLD}╔══════════════════════════════════════════════════════════════╗${RESET}"
echo -e "${CYAN}${BOLD}║  MexiFLOW Industrial Dashboard — RUNNING                    ║${RESET}"
echo -e "${CYAN}${BOLD}╚══════════════════════════════════════════════════════════════╝${RESET}"
echo ""
echo -e "  ${BOLD}Local Access:${RESET}    http://localhost:$DASHBOARD_PORT"
echo -e "  ${BOLD}Network Access:${RESET}  http://$LOCAL_IP:$DASHBOARD_PORT"
echo -e "  ${BOLD}API Endpoints:${RESET}"
echo -e "    • http://localhost:$DASHBOARD_PORT/api/state"
echo -e "    • http://localhost:$DASHBOARD_PORT/api/runtime"
echo -e "    • http://localhost:$DASHBOARD_PORT/api/services"
echo -e "    • http://localhost:$DASHBOARD_PORT/api/system"
echo -e "    • http://localhost:$DASHBOARD_PORT/api/health"
echo ""
echo -e "  ${BOLD}Log File:${RESET}        $LOG_FILE"
echo -e "  ${BOLD}PID File:${RESET}        $PID_FILE"
echo ""
echo -e "${YELLOW}Press Ctrl+C to stop, or run: ${BOLD}./stop_mexiflow.sh${RESET}"
echo ""

# Keep script running to show logs (optional)
if [ "${1:-}" = "--follow" ] || [ "${1:-}" = "-f" ]; then
    echo -e "${CYAN}Following logs (Ctrl+C to stop)...${RESET}"
    tail -f "$LOG_FILE"
fi