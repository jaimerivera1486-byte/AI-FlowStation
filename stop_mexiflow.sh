#!/bin/bash
# MexiFLOW Industrial — Stop Script
# Stops the local dashboard server gracefully

set -e

# Colors
RED='\033[0;31m'
GREEN='\033[0;32m'
YELLOW='\033[1;33m'
CYAN='\033[0;36m'
BOLD='\033[1m'
RESET='\033[0m'

PID_FILE="/tmp/mexiflow_dashboard.pid"
LOG_FILE="/tmp/mexiflow_dashboard.log"

echo -e "${CYAN}${BOLD}╔══════════════════════════════════════════════════════════════╗${RESET}"
echo -e "${CYAN}${BOLD}║       MexiFLOW Industrial — Shutdown                        ║${RESET}"
echo -e "${CYAN}${BOLD}╚══════════════════════════════════════════════════════════════╝${RESET}"
echo ""

# Check if PID file exists
if [ ! -f "$PID_FILE" ]; then
    echo -e "${YELLOW}No PID file found. Dashboard may not be running.${RESET}"
    
    # Try to find and kill any python server.py processes
    PIDS=$(pgrep -f "server.py" 2>/dev/null || true)
    if [ -n "$PIDS" ]; then
        echo -e "${CYAN}Found python server.py processes: $PIDS${RESET}"
        for pid in $PIDS; do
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
        echo -e "${GREEN}No dashboard processes found.${RESET}"
    fi
    exit 0
fi

PID=$(cat "$PID_FILE" 2>/dev/null)

if [ -z "$PID" ]; then
    echo -e "${YELLOW}PID file is empty.${RESET}"
    rm -f "$PID_FILE"
    exit 0
fi

echo -e "${CYAN}Stopping dashboard (PID: $PID)...${RESET}"

# Check if process exists
if ! kill -0 "$PID" 2>/dev/null; then
    echo -e "${YELLOW}Process $PID not found (already stopped?).${RESET}"
    rm -f "$PID_FILE"
    exit 0
fi

# Send SIGTERM for graceful shutdown
kill "$PID" 2>/dev/null

# Wait for graceful shutdown
for i in {1..10}; do
    if ! kill -0 "$PID" 2>/dev/null; then
        echo -e "${GREEN}Stopped gracefully.${RESET}"
        rm -f "$PID_FILE"
        exit 0
    fi
    sleep 0.5
done

# Force kill if still running
echo -e "${YELLOW}Process did not stop gracefully. Force killing...${RESET}"
kill -9 "$PID" 2>/dev/null
sleep 0.5

if ! kill -0 "$PID" 2>/dev/null; then
    echo -e "${GREEN}Force stopped.${RESET}"
else
    echo -e "${RED}Failed to stop process $PID${RESET}"
    exit 1
fi

rm -f "$PID_FILE"
echo -e "${GREEN}Dashboard stopped.${RESET}"