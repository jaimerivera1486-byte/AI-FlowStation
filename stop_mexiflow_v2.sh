#!/bin/bash
# MexiFLOW Industrial v2 — Stop Script
# Stops the API and Dashboard servers gracefully

set -e

# Colors
RED='\033[0;31m'
GREEN='\033[0;32m'
YELLOW='\033[1;33m'
CYAN='\033[0;36m'
BOLD='\033[1m'
RESET='\033[0m'

API_PID_FILE="/tmp/mexiflow_api.pid"
DASHBOARD_PID_FILE="/tmp/mexiflow_dashboard.pid"

echo -e "${CYAN}${BOLD}╔══════════════════════════════════════════════════════════════╗${RESET}"
echo -e "${CYAN}${BOLD}║       MexiFLOW Industrial v2 — Shutdown                     ║${RESET}"
echo -e "${CYAN}${BOLD}╚══════════════════════════════════════════════════════════════╝${RESET}"
echo ""

stop_server() {
    local pid_file=$1
    local name=$2
    
    if [ ! -f "$pid_file" ]; then
        echo -e "${YELLOW}No PID file found for $name.${RESET}"
        
        # Try to find and kill any matching processes
        local pids=$(pgrep -f "mexiflow_industrial.*$(basename $pid_file .pid)" 2>/dev/null || true)
        if [ -n "$pids" ]; then
            echo -e "${CYAN}Found $name processes: $pids${RESET}"
            for pid in $pids; do
                echo -e "  Stopping PID $pid..."
                kill "$pid" 2>/dev/null
                sleep 1
                if kill -0 "$pid" 2>/dev/null; then
                    kill -9 "$pid" 2>/dev/null
                    echo -e "  ${RED}Force killed${RESET}"
                else
                    echo -e "  ${GREEN}Stopped gracefully${RESET}"
                fi
            done
        else
            echo -e "${GREEN}No $name processes found.${RESET}"
        fi
        return 0
    fi
    
    local pid=$(cat "$pid_file" 2>/dev/null)
    
    if [ -z "$pid" ]; then
        echo -e "${YELLOW}PID file is empty for $name.${RESET}"
        rm -f "$pid_file"
        return 0
    fi
    
    echo -e "${CYAN}Stopping $name (PID: $pid)...${RESET}"
    
    if ! kill -0 "$pid" 2>/dev/null; then
        echo -e "${YELLOW}Process $pid not found (already stopped?).${RESET}"
        rm -f "$pid_file"
        return 0
    fi
    
    # Send SIGTERM for graceful shutdown
    kill "$pid" 2>/dev/null
    
    # Wait for graceful shutdown
    for i in {1..10}; do
        if ! kill -0 "$pid" 2>/dev/null; then
            echo -e "${GREEN}$name stopped gracefully.${RESET}"
            rm -f "$pid_file"
            return 0
        fi
        sleep 0.5
    done
    
    # Force kill if still running
    echo -e "${YELLOW}$name did not stop gracefully. Force killing...${RESET}"
    kill -9 "$pid" 2>/dev/null
    sleep 0.5
    
    if ! kill -0 "$pid" 2>/dev/null; then
        echo -e "${GREEN}$name force stopped.${RESET}"
    else
        echo -e "${RED}Failed to stop $name process $pid${RESET}"
        return 1
    fi
    
    rm -f "$pid_file"
}

# Stop API server
stop_server "$API_PID_FILE" "API server"

# Stop Dashboard server
stop_server "$DASHBOARD_PID_FILE" "Dashboard server"

echo ""
echo -e "${GREEN}MexiFLOW Industrial v2 stopped.${RESET}"