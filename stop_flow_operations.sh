#!/bin/bash
# AI-FlowStation — Flow Operations Dashboard Stop Script
# Mission R-004: FlowStation Operationalization

PID_FILE="/tmp/flowstation_dashboard.pid"
DASHBOARD_PORT=8080

echo -e "\033[0;36mStopping AI-FlowStation Flow Operations Dashboard...\033[0m"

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

# Stop by PID file
PID=$(check_pid)
if [ -n "$PID" ]; then
    echo -e "\033[1;33mStopping dashboard (PID: $PID)...\033[0m"
    kill "$PID" 2>/dev/null
    sleep 1
    if kill -0 "$PID" 2>/dev/null; then
        kill -9 "$PID" 2>/dev/null
        echo -e "\033[1;33mForce killed.\033[0m"
    else
        echo -e "\033[0;32mStopped gracefully.\033[0m"
    fi
    rm -f "$PID_FILE"
else
    echo -e "\033[0;33mNo PID file found or process not running.\033[0m"
fi

# Also check for any process on the dashboard port
if command -v fuser >/dev/null 2>&1; then
    fuser -k "${DASHBOARD_PORT}/tcp" 2>/dev/null || true
elif command -v lsof >/dev/null 2>&1; then
    lsof -ti:"$DASHBOARD_PORT" | xargs kill -9 2>/dev/null || true
fi

echo -e "\033[0;32mDone.\033[0m"