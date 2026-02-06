# PA02: Analysis of Network I/O Primitives
**Course:** Graduate Systems (CSE638)  
**Name:** Kancharla Tholi Kiran 
**Roll Number:** MT25028  
**System Config:** HP-Z2-Tower-G9 | CPU: i7-12700 | RAM: 32GB | OS: Ubuntu 22.04  

## 1. Project Overview
This project analyzes the performance of different network I/O copy primitives:
- **A1:** Two-copy baseline (standard send/recv).
- **A2:** One-copy optimization using `iovec` and `sendmsg()`.
- **A3:** Zero-copy optimization using `MSG_ZEROCOPY` and `setsockopt`.

## 2. File Structure
- `MT25028_Part_A1_Server.c` / `MT25028_Part_A1_Client.c`
- `MT25028_Part_A2_Server.c` / `MT25028_Part_A2_Client.c`
- `MT25028_Part_A3_Server.c` / `MT25028_Part_A3_Client.c`
- `MT25028_Part_B_Throughput_Client.c`
- `MT25028_Part_C_Experiment.sh` (Automation script)
- `MT25028_Part_D_Plots.py` (Plotting script)
- `MT25028_results.csv` (Raw measurement data)
- `MT25028_Part_E_Report.pdf` (Analysis and plots)

## 3. How to Run
1. **Compile all files:**
   ```bash
   make
2.run ./MT25028_Part_C_Experiment.sh
3. run python3 MT25028_Part_D_Plots.py

