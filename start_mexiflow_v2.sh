#!/bin/bash
# MexiFLOW Industrial v2 — Startup Script
# Starts the full MexiFLOW Industrial application (API + Dashboard)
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
MEXIFLOW_DIR="$REPO_ROOT/mexiflow_industrial"
API_PORT=8081
DASHBOARD_PORT=8080
API_PID_FILE="/tmp/mexiflow_api.pid"
DASHBOARD_PID_FILE="/tmp/mexiflow_dashboard.pid"
API_LOG_FILE="/tmp/mexiflow_api.log"
DASHBOARD_LOG_FILE="/tmp/mexiflow_dashboard.log"

echo -e "${CYAN}${BOLD}╔══════════════════════════════════════════════════════════════╗${RESET}"
echo -e "${CYAN}${BOLD}║       MexiFLOW Industrial v2 — Local Startup                ║${RESET}"
echo -e "${CYAN}${BOLD}║       Mission 001 — Foundation Forge                        ║${RESET}"
echo -e "${CYAN}${BOLD}╚══════════════════════════════════════════════════════════════╝${RESET}"
echo ""

# Function to check if process is running
check_pid() {
    local pid_file=$1
    if [ -f "$pid_file" ]; then
        local pid=$(cat "$pid_file" 2>/dev/null)
        if [ -n "$pid" ] && kill -0 "$pid" 2>/dev/null; then
            echo "$pid"
            return 0
        fi
    fi
    return 1
}

# Function to stop existing process
stop_existing() {
    local pid_file=$1
    local name=$2
    local pid=$(check_pid "$pid_file")
    if [ -n "$pid" ]; then
        echo -e "${YELLOW}Stopping existing $name (PID: $pid)...${RESET}"
        kill "$pid" 2>/dev/null
        sleep 1
        if kill -0 "$pid" 2>/dev/null; then
            kill -9 "$pid" 2>/dev/null
        fi
        rm -f "$pid_file"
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

# Check Python
echo -e "${CYAN}Checking Python...${RESET}"
if ! command -v python3 &> /dev/null; then
    echo -e "${RED}Error: python3 not found${RESET}"
    exit 1
fi
echo -e "  Python: ${GREEN}$(python3 --version)${RESET}"

# Check dependencies
echo -e "${CYAN}Checking dependencies...${RESET}"
cd "$MEXIFLOW_DIR"
if [ -f "requirements.txt" ]; then
    if ! python3 -c "import fastapi, uvicorn, sqlalchemy, pydantic" 2>/dev/null; then
        echo -e "${YELLOW}Installing dependencies...${RESET}"
        pip install -r requirements.txt -q
    fi
    echo -e "${GREEN}Dependencies OK.${RESET}"
else
    echo -e "${YELLOW}requirements.txt not found, skipping dependency check${RESET}"
fi

# Initialize database
echo -e "${CYAN}Initializing database...${RESET}"
cd "$MEXIFLOW_DIR"
python3 -m mexiflow_industrial.scripts.init_db --seed --env development
echo -e "${GREEN}Database initialized.${RESET}"

# Stop any existing servers
stop_existing "$API_PID_FILE" "API server"
stop_existing "$DASHBOARD_PID_FILE" "Dashboard server"

# Start API server
echo -e "${CYAN}Starting API server on port $API_PORT...${RESET}"
cd "$MEXIFLOW_DIR"
nohup python3 -m mexiflow_industrial.api.main \
    --host 0.0.0.0 \
    --port $API_PORT \
    > "$API_LOG_FILE" 2>&1 &
API_PID=$!
echo $API_PID > "$API_PID_FILE"

# Wait for API server
sleep 3
if kill -0 "$API_PID" 2>/dev/null; then
    echo -e "${GREEN}API server started (PID: $API_PID)${RESET}"
else
    echo -e "${RED}Failed to start API server. Check log: $API_LOG_FILE${RESET}"
    cat "$API_LOG_FILE"
    exit 1
fi

# Test API health
sleep 2
if curl -s -f "http://localhost:$API_PORT/health" > /dev/null 2>&1; then
    echo -e "${GREEN}API health check passed.${RESET}"
else
    echo -e "${YELLOW}API health check not responding yet.${RESET}"
fi

# Start Dashboard server
echo -e "${CYAN}Starting Dashboard server on port $DASHBOARD_PORT...${RESET}"
cd "$MEXIFLOW_DIR"
nohup python3 -m mexiflow_industrial.web.dashboard \
    --host 0.0.0.0 \
    --port $DASHBOARD_PORT \
    --repo-root "$REPO_ROOT" \
    > "$DASHBOARD_LOG_FILE" 2>&1 &
DASHBOARD_PID=$!
echo $DASHBOARD_PID > "$DASHBOARD_PID_FILE"

# Wait for Dashboard server
sleep 3
if kill -0 "$DASHBOARD_PID" 2>/dev/null; then
    echo -e "${GREEN}Dashboard server started (PID: $DASHBOARD_PID)${RESET}"
else
    echo -e "${RED}Failed to start Dashboard server. Check log: $DASHBOARD_LOG_FILE${RESET}"
    cat "$DASHBOARD_LOG_FILE"
    exit 1
fi

# Test Dashboard health
sleep 2
if curl -s -f "http://localhost:$DASHBOARD_PORT/api/health" > /dev/null 2>&1; then
    echo -e "${GREEN}Dashboard health check passed.${RESET}"
else
    echo -e "${YELLOW}Dashboard health check not responding yet.${RESET}"
fi

# Get local IP
LOCAL_IP=$(hostname -I | awk '{print $1}')
if [ -z "$LOCAL_IP" ]; then
    LOCAL_IP="localhost"
fi

echo ""
echo -e "${CYAN}${BOLD}╔══════════════════════════════════════════════════════════════╗${RESET}"
echo -e "${CYAN}${BOLD}║  MexiFLOW Industrial v2 — RUNNING                           ║${RESET}"
echo -e "${CYAN}${BOLD}╚══════════════════════════════════════════════════════════════╝${RESET}"
echo ""
echo -e "  ${BOLD}API Server:${RESET}"
echo -e "    Local:      http://localhost:$API_PORT"
echo -e "    Network:    http://$LOCAL_IP:$API_PORT"
echo -e "    Docs:       http://localhost:$API_PORT/docs"
echo -e "    Health:     http://localhost:$API_PORT/health"
echo ""
echo -e "  ${BOLD}Dashboard:${RESET}"
echo -e "    Local:      http://localhost:$DASHBOARD_PORT"
echo -e "    Network:    http://$LOCAL_IP:$DASHBOARD_PORT"
echo -e "    API:        http://localhost:$DASHBOARD_PORT/api/industrial/status"
echo ""
echo -e "  ${BOLD}Logs:${RESET}"
echo -e "    API:        $API_LOG_FILE"
echo -e "    Dashboard:  $DASHBOARD_LOG_FILE"
echo ""
echo -e "  ${BOLD}PID Files:${RESET}"
echo -e "    API:        $API_PID_FILE"
echo -e "    Dashboard:  $DASHBOARD_PID_FILE"
echo ""
echo -e "${YELLOW}Press Ctrl+C to stop, or run: ${BOLD}./stop_mexiflow_v2.sh${RESET}"
echo ""

# Keep script running to show logs (optional)
if [ "${1:-}" = "--follow" ] || [ "${1:-}" = "-f" ]; then
    echo -e "${CYAN}Following logs (Ctrl+C to stop)...${RESET}"
    tail -f "$API_LOG_FILE" "$DASHBOARD_LOG_FILE"
fi