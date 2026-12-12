#!/bin/bash

mkdir -p Logs


if [ ! -f "./agent" ]; then
    echo "[Monitor] Compiling agent.cpp..."
    g++ agent.cpp -o agent
fi

echo "[Monitor] System Health and Active Security Agent started..."
echo "[Monitor] Press Ctrl + C to stop."

while true; do
    echo "----------------------------------------"
    echo "[Monitor] Scan at $(date)"


    echo "=== Active Users at $(date) ===" >> Logs/user_activity.log
    who >> Logs/user_activity.log

    # Capture all running processes in the exact 4 columns agent.cpp reads:
    # Column 1: PID | Column 2: USER | Column 3: COMMAND | Column 4: %MEM
    ps -eo pid=,user:32=,comm=,%mem= | awk '{print $1, $2, $3, $NF}' > Logs/snapshot.txt


    ./agent

    sleep 5
done