#!/bin/bash
# AI-FlowStation — Flow Operations Dashboard Startup
# Mission R-004: FlowStation Operationalization
# Phase One: Reliable Startup and First Operator Access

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
PID_FILE="/tmp/flowstation_dashboard.pid"
LOG_FILE="/tmp/flowstation_dashboard.log"
STARTUP_TIMEOUT=30
HEALTH_CHECK_RETRIES=10
HEALTH_CHECK_INTERVAL=2

echo -e "${CYAN}${BOLD}╔══════════════════════════════════════════════════════════════╗${RESET}"
echo -e "${CYAN}${BOLD}║       AI-FlowStation — Flow Operations Dashboard            ║${RESET}"
echo -e "${CYAN}${BOLD}║       Mission R-004: FlowStation Operationalization         ║${RESET}"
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
            echo -e "${YELLOW}Force killed.${RESET}"
        fi
        rm -f "$PID_FILE"
        echo -e "${GREEN}Stopped.${RESET}"
    fi
}

# Function to check port availability
check_port() {
    if command -v ss >/dev/null 2>&1; then
        ss -ltn | grep -q ":$1 "
    elif command -v netstat >/dev/null 2>&1; then
        netstat -ltn | grep -q ":$1 "
    else
        # Fallback: try to bind
        (timeout 1 bash -c "cat < /dev/null > /dev/tcp/127.0.0.1/$1" 2>/dev/null) && return 0 || return 1
    fi
}

# Function to wait for health endpoint
wait_for_health() {
    local retries=$1
    local interval=$2
    local url="http://localhost:$DASHBOARD_PORT/api/health"
    
    echo -e "${CYAN}Waiting for health endpoint...${RESET}"
    for ((i=1; i<=retries; i++)); do
        if curl -s -f --max-time 5 "$url" > /dev/null 2>&1; then
            echo -e "${GREEN}Health check passed.${RESET}"
            return 0
        fi
        echo -e "  Attempt $i/$retries..."
        sleep $interval
    done
    return 1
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
    MISSING=0
    for lib in "${LIBS[@]}"; do
        if [ ! -f "$BUILD_DIR/$lib" ]; then
            echo -e "${YELLOW}Library missing: $lib${RESET}"
            MISSING=1
        fi
    done
    if [ $MISSING -eq 1 ]; then
        echo -e "${YELLOW}Rebuilding missing libraries...${RESET}"
        cd "$REPO_ROOT/build"
        make -j$(nproc)
    fi
fi
echo -e "${GREEN}Build verified.${RESET}"

# Run tests (optional, with timeout)
if [ "${1:-}" = "--test" ] || [ "${1:-}" = "--full-test" ]; then
    echo -e "${CYAN}Running tests (with timeout)...${RESET}"
    cd "$BUILD_DIR"
    # Run tests with timeout per test
    timeout 120 ctest --output-on-failure --timeout 30 2>&1 | head -50
    if [ ${PIPESTATUS[0]} -eq 0 ]; then
        echo -e "${GREEN}All tests passed.${RESET}"
    elif [ ${PIPESTATUS[0]} -eq 124 ]; then
        echo -e "${YELLOW}Tests timed out. Continuing anyway...${RESET}"
    else
        echo -e "${YELLOW}Some tests failed. Continuing anyway...${RESET}"
    fi
else
    echo -e "${CYAN}Skipping full test suite (use --test to run). Running quick smoke test...${RESET}"
    cd "$BUILD_DIR"
    # Quick smoke test - just run a few critical tests
    for test in test_peu_governance test_operator_shell test_execution_console; do
        if [ -f "./$test" ]; then
            timeout 10 ./"$test" > /dev/null 2>&1 && echo -e "  ${GREEN}✓${RESET} $test" || echo -e "  ${YELLOW}⚠${RESET} $test (failed or timed out)"
        fi
    done
    echo -e "${GREEN}Smoke test complete.${RESET}"
fi

# Check dashboard files
echo -e "${CYAN}Checking dashboard...${RESET}"
if [ ! -f "$DASHBOARD_DIR/flow-operations.html" ]; then
    echo -e "${RED}Error: Dashboard not found at $DASHBOARD_DIR/flow-operations.html${RESET}"
    exit 1
fi
if [ ! -f "$DASHBOARD_DIR/flow_server.py" ]; then
    echo -e "${RED}Error: Dashboard server not found at $DASHBOARD_DIR/flow_server.py${RESET}"
    exit 1
fi
if [ ! -d "$DASHBOARD_DIR/assets" ]; then
    echo -e "${RED}Error: Assets directory not found at $DASHBOARD_DIR/assets${RESET}"
    exit 1
fi

# Check Python
if ! command -v python3 &> /dev/null; then
    echo -e "${RED}Error: python3 not found${RESET}"
    exit 1
fi
echo -e "  Python: ${GREEN}$(python3 --version)${RESET}"

# Check port availability
echo -e "${CYAN}Checking port $DASHBOARD_PORT...${RESET}"
if check_port $DASHBOARD_PORT; then
    echo -e "${YELLOW}Port $DASHBOARD_PORT is in use. Checking if it's our process...${RESET}"
    if check_pid > /dev/null; then
        echo -e "${GREEN}Our process is already running on this port.${RESET}"
    else
        echo -e "${RED}Port $DASHBOARD_PORT is occupied by another process.${RESET}"
        echo -e "${YELLOW}Attempting to stop existing process on port...${RESET}"
        # Try to find and kill the process on the port
        if command -v fuser >/dev/null 2>&1; then
            fuser -k "${DASHBOARD_PORT}/tcp" 2>/dev/null || true
        elif command -v lsof >/dev/null 2>&1; then
            lsof -ti:"$DASHBOARD_PORT" | xargs kill -9 2>/dev/null || true
        fi
        sleep 1
    fi
fi

# Stop any existing dashboard
stop_existing

# Start dashboard
echo -e "${CYAN}Starting AI-FlowStation Flow Operations Dashboard on port $DASHBOARD_PORT...${RESET}"
cd "$DASHBOARD_DIR"

# Run in background with proper process group
nohup python3 flow_server.py --host 0.0.0.0 --port $DASHBOARD_PORT > "$LOG_FILE" 2>&1 &
DASHBOARD_PID=$!
echo $DASHBOARD_PID > "$PID_FILE"

# Wait for server to start
sleep 2

# Verify server process is running
if ! kill -0 "$DASHBOARD_PID" 2>/dev/null; then
    echo -e "${RED}Failed to start dashboard. Check log: $LOG_FILE${RESET}"
    cat "$LOG_FILE"
    exit 1
fi

echo -e "${GREEN}Dashboard process started (PID: $DASHBOARD_PID)${RESET}"

# Wait for health endpoint
if wait_for_health $HEALTH_CHECK_RETRIES $HEALTH_CHECK_INTERVAL; then
    echo -e "${GREEN}Server is healthy and responding.${RESET}"
else
    echo -e "${RED}Health check failed after $((HEALTH_CHECK_RETRIES * HEALTH_CHECK_INTERVAL)) seconds.${RESET}"
    echo -e "${YELLOW}Server log:${RESET}"
    cat "$LOG_FILE"
    stop_existing
    exit 1
fi

# Get local IP for display
LOCAL_IP=$(hostname -I | awk '{print $1}')
if [ -z "$LOCAL_IP" ]; then
    LOCAL_IP="localhost"
fi

echo ""
echo -e "${CYAN}${BOLD}╔══════════════════════════════════════════════════════════════╗${RESET}"
echo -e "${CYAN}${BOLD}║  AI-FlowStation Flow Operations Dashboard — RUNNING         ║${RESET}"
echo -e "${CYAN}${BOLD}╚══════════════════════════════════════════════════════════════╝${RESET}"
echo ""
echo -e "  ${BOLD}Local Access:${RESET}    http://localhost:$DASHBOARD_PORT"
echo -e "  ${BOLD}Network Access:${RESET}  http://$LOCAL_IP:$DASHBOARD_PORT"
echo -e "  ${BOLD}API Endpoints:${RESET}"
echo -e "    • http://localhost:$DASHBOARD_PORT/api/health"
echo -e "    • http://localhost:$DASHBOARD_PORT/api/state"
echo -e "    • http://localhost:$DASHBOARD_PORT/api/runtime"
echo -e "    • http://localhost:$DASHBOARD_PORT/api/services"
echo -e "    • http://localhost:$DASHBOARD_PORT/api/system"
echo -e "    • http://localhost:$DASHBOARD_PORT/api/pipeline/executions"
echo -e "    • http://localhost:$DASHBOARD_PORT/api/terminal/sessions"
echo -e "    • http://localhost:$DASHBOARD_PORT/api/files"
echo -e "    • http://localhost:$DASHBOARD_PORT/api/memory"
echo -e "    • http://localhost:$DASHBOARD_PORT/api/governance"
echo -e "    • http://localhost:$DASHBOARD_PORT/api/demo/status"
echo ""
echo -e "  ${BOLD}Log File:${RESET}        $LOG_FILE"
echo -e "  ${BOLD}PID File:${RESET}        $PID_FILE"
echo ""
echo -e "${YELLOW}To stop: ${BOLD}./stop_flow_operations.sh${RESET}"
echo -e "${YELLOW}To follow logs: ${BOLD}tail -f $LOG_FILE${RESET}"
echo ""

# Keep script running to show logs (optional)
if [ "${1:-}" = "--follow" ] || [ "${1:-}" = "-f" ]; then
    echo -e "${CYAN}Following logs (Ctrl+C to stop)...${RESET}"
    tail -f "$LOG_FILE"
fi