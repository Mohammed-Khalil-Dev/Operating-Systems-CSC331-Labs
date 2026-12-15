# System Health and Active Security Agent

An automated Linux monitoring and defense tool built with Bash and C++ for multi-user environments (CSC 331 — Operating Systems). It continuously tracks active processes, logs user activity, detects blacklisted programs and memory spikes, terminates offending processes, and locks compromised user accounts.

## Project Files

| File | Description |
| :--- | :--- |
| `monitor.sh` | Bash orchestrator that compiles `agent.cpp` automatically, logs active users, takes process snapshots every 5 seconds, and runs the agent. |
| `agent.cpp` | C++ detection and defense engine that scans snapshots, enforces the blacklist and 2-strike memory policy, logs incidents, and neutralizes threats. |
| `test_virus.cpp` | C++ test simulator that creates temporary test users (`tempuser_XXXX`) to safely test virus detection, memory spikes, and account locking. |
| `Logs/` | Auto-generated directory storing `snapshot.txt`, `incident_log.txt`, `strikes.txt`, and `user_activity.log`. |

## Key Features

- **Virus Signature Detection:** Immediately terminates (`kill -9`) any process matching the blacklist (`virus_sim`, `malware_test`, `cryptominer`) and locks the user account (`passwd -l`).
- **2-Strike Memory Protection:** Flags processes exceeding `MAX_MEMORY_PERCENT` (default `10.0%` for safe testing):
  - **Strike 1:** Kills the process and records the strike in `Logs/strikes.txt`.
  - **Strike 2:** Kills the process and locks the offending user's account.
- **Admin Safeguard:** Automatically ignores `root`, the current user, and the invoking `sudo` administrator to prevent accidental self-lockout.
- **Automated Logging:** Records every security action in `Logs/incident_log.txt` and active sessions in `Logs/user_activity.log`.

## Requirements

- Linux or WSL2 (Ubuntu)
- `g++` compiler
- `sudo` privileges (required for terminating other users' processes, locking accounts, and creating test users)

## How to Run & Test

### 1. Start the Security Monitor (Terminal 1)
`monitor.sh` automatically compiles `agent.cpp` if `./agent` does not exist or has been updated:
```bash
sudo bash monitor.sh
```

### 2. Compile & Run the Test Simulator (Terminal 2)
```bash
g++ test_virus.cpp -o test_virus
```

- **Test Blacklisted Virus (Immediate Kill + Account Lock):**
  ```bash
  sudo ./test_virus auto
  ```
- **Test Memory Spike — Strike 1 (Kill Only):**
  ```bash
  sudo ./test_virus auto hog
  ```
- **Test Memory Spike — Strike 2 (Kill + Account Lock):**
  Use the username printed by the previous command:
  ```bash
  sudo ./test_virus auto hog <tempuser_XXXX>
  ```
- **View All Test Options:**
  ```bash
  ./test_virus help
  ```

### 3. Verify Logs & Account Status
```bash
cat Logs/incident_log.txt
cat Logs/strikes.txt
sudo passwd -S <tempuser_XXXX>
```
*(An `L` in the second column of `passwd -S` confirms the account is locked.)*

### 4. Clean Up
Remove all temporary `tempuser_*` accounts and `/tmp` test binaries, then press `Ctrl + C` in Terminal 1 to stop the monitor:
```bash
sudo ./test_virus cleanup
```

## Configuration

Thresholds and signatures can be adjusted at the top of `agent.cpp`:
- `MAX_MEMORY_PERCENT` — Memory percentage threshold (set to `10.0` for quick WSL2 demos; can be raised to `50.0`–`80.0` on full Linux machines).
- `MAX_STRIKES` — Number of memory violations before locking a user account (default `2`).
- `BLACKLIST` — Array of banned process names.

