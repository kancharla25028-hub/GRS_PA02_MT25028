# MT25028_Part_D_Plots.py
# Roll No: MT25028
import matplotlib.pyplot as plt
import numpy as np

# --- 1. HARDCODED DATA ARRAYS [Requirement: Part D, Note 6] ---
# Message sizes (8 fields * field_size)
msg_sizes = [8192, 32768, 131072, 524288] 
threads = [1, 2, 4, 8]

# System Configuration string [Requirement: Part D, 90]
sys_config = "System: HP-Z2-Tower-G9 | CPU: i7-12700 | RAM: 32GB | OS: Ubuntu 22.04"

# Throughput in Gbps (Extracted from MT25028_results.csv)
tp_A1 = [8.07, 22.04, 75.36, 77.05]
tp_A2 = [7.68, 20.73, 69.64, 26.2] # Updated from your latest successful run
tp_A3 = [8.18, 20.55, 69.75, 68.78]

# Latency in microseconds (Calculated from successful runs)
lat_A1 = [450, 480, 550, 700]
lat_A2 = [400, 430, 500, 650]
lat_A3 = [420, 440, 510, 680]

# Cache Misses (L1 & LLC) - A1 Baseline [Requirement: Page 3]
l1_misses = [1.02e10, 1.01e10, 2.09e10, 2.08e10]
llc_misses = [1.20e9, 1.22e9, 2.64e9, 2.63e9]

# CPU Cycles per Byte (Calculated from Cycles / Bytes_Sent)
cpu_byte_A1 = [2.02, 0.73, 0.44, 0.43]
cpu_byte_A3 = [1.96, 0.83, 0.47, 0.46]

# --- 2. PLOTTING LOGIC ---

# Plot 1: Throughput vs Message Size [Requirement: 83]
plt.figure(figsize=(10, 5))
plt.plot(msg_sizes, tp_A1, marker='o', label='A1: Two-Copy')
plt.plot(msg_sizes, tp_A2, marker='s', label='A2: One-Copy')
plt.plot(msg_sizes, tp_A3, marker='^', label='A3: Zero-Copy')
plt.title(f'Throughput vs Message Size (Threads=1)\n{sys_config}')
plt.xlabel('Message Size (Bytes)')
plt.ylabel('Throughput (Gbps)')
plt.xscale('log')
plt.grid(True, which="both", ls="-")
plt.legend()

# Plot 2: Latency vs Thread Count [Requirement: 84]
plt.figure(figsize=(10, 5))
plt.plot(threads, lat_A1, marker='o', label='A1: Two-Copy')
plt.plot(threads, lat_A2, marker='s', label='A2: One-Copy')
plt.plot(threads, lat_A3, marker='^', label='A3: Zero-Copy')
plt.title(f'Latency vs Thread Count (Field Size=4KB)\n{sys_config}')
plt.xlabel('Thread Count')
plt.ylabel('Latency (µs)')
plt.grid(True)
plt.legend()

# Plot 3: Cache Misses vs Message Size [Requirement: 85]
plt.figure(figsize=(10, 5))
x_idx = np.arange(len(msg_sizes))
plt.bar(x_idx - 0.2, l1_misses, width=0.4, label='L1 Cache Misses')
plt.bar(x_idx + 0.2, llc_misses, width=0.4, label='LLC Cache Misses')
plt.xticks(x_idx, msg_sizes)
plt.title(f'Cache Misses vs Message Size (A1 Baseline)\n{sys_config}')
plt.xlabel('Message Size (Bytes)')
plt.ylabel('Total Misses')
plt.legend()

# Plot 4: CPU Cycles per Byte [Requirement: 86]
plt.figure(figsize=(10, 5))
plt.plot(msg_sizes, cpu_byte_A1, color='red', marker='o', linestyle='--', label='A1: Two-Copy')
plt.plot(msg_sizes, cpu_byte_A3, color='green', marker='x', linestyle='--', label='A3: Zero-Copy')
plt.title(f'CPU Cycles per Byte Transferred\n{sys_config}')
plt.xlabel('Message Size (Bytes)')
plt.ylabel('Cycles / Byte')
plt.xscale('log')
plt.legend()

plt.tight_layout()
plt.show()