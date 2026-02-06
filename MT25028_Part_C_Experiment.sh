#!/bin/bash
# MT25028_Part_C_Experiment.sh
# Roll No: MT25028
# Stability-focused automation for PA02 Graduate Systems

# --- Configuration ---
ROLL_NO="MT25028"
SERVER_IP="127.0.0.1"
PORT=9500 # Using a high port to avoid conflicts
DURATION=5

FIELD_SIZES=(1024 4096 16384 65536) 
THREAD_COUNTS=(1 2 4 8)
VERSIONS=("A1" "A2" "A3")
OUTPUT_CSV="${ROLL_NO}_results.csv"

# 1. Compile
echo "[*] Compiling MT25028 implementations..."
gcc -pthread MT25028_Part_A1_Server.c -o A1_server
gcc -pthread MT25028_Part_A1_Client.c -o A1_client
gcc -pthread MT25028_Part_A2_Server.c -o A2_server
gcc -pthread MT25028_Part_A2_Client.c -o A2_client
gcc -pthread MT25028_Part_A3_Server.c -o A3_server
gcc -pthread MT25028_Part_A3_Client.c -o A3_client
gcc MT25028_Part_B_Throughput_Client.c -o throughput_client

# Initialize CSV Header including LLC misses
echo "version,threads,field_size,bytes_sent,elapsed_sec,throughput_gbps,context_switches,cpu_cycles,l1_misses,llc_misses" > $OUTPUT_CSV

# 2. Run experiments
for ver in "${VERSIONS[@]}"; do
    for threads in "${THREAD_COUNTS[@]}"; do
        for fsize in "${FIELD_SIZES[@]}"; do
            echo "[*] Testing: $ver | Threads: $threads | Field: $fsize"

            # Clean previous instances
            sudo pkill -9 -f "_server" 2>/dev/null
            sleep 1

            # Start Server
            ./${ver}_server $PORT $fsize $threads > /dev/null 2>&1 &
            SERVER_PID=$!
            sleep 3 # Critical for memory allocation stability

            PERF_OUT="perf_tmp.txt"
            CLIENT_OUT="client_tmp.txt"
            
            # Profile with L1 and LLC misses as per requirements 
            sudo perf stat -e context-switches,cycles,L1-dcache-load-misses,LLC-load-misses -o $PERF_OUT \
            timeout $((DURATION + 5)) ./throughput_client $SERVER_IP $PORT $fsize $DURATION > $CLIENT_OUT 2>&1 &
            MAIN_PID=$!

            # Start background worker clients
            for ((i=1; i<threads; i++)); do
                ./${ver}_client $SERVER_IP $PORT $fsize $DURATION > /dev/null 2>&1 &
            done

            wait $MAIN_PID
            sleep 2 # Time for perf to flush results
            sync

            # Extraction
            B_SENT=$(grep -a "bytes_sent" $CLIENT_OUT | awk -F'=' '{print $2}' | awk -F',' '{print $1}' | sed 's/[^0-9]//g')
            TIME_E=$(grep -a "elapsed_sec" $CLIENT_OUT | awk -F'=' '{print $3}' | sed 's/[^0-9\.]//g')
            CSWITCH=$(grep -a "context-switches" $PERF_OUT | awk '{print $1}' | sed 's/[^0-9]//g')
            CYCLES=$(grep -a "cycles" $PERF_OUT | awk '{print $1}' | sed 's/[^0-9]//g')
            L1_MISS=$(grep -a "L1-dcache-load-misses" $PERF_OUT | awk '{print $1}' | sed 's/[^0-9]//g')
            LLC_MISS=$(grep -a "LLC-load-misses" $PERF_OUT | awk '{print $1}' | sed 's/[^0-9]//g')

            # Default empty values to 0
            B_SENT=${B_SENT:-0}
            TIME_E=${TIME_E:-0}
            CSWITCH=${CSWITCH:-0}
            CYCLES=${CYCLES:-0}
            L1_MISS=${L1_MISS:-0}
            LLC_MISS=${LLC_MISS:-0}

            if [ "$B_SENT" != "0" ] && [ "$TIME_E" != "0" ]; then
                THROUGHPUT=$(echo "scale=4; ($B_SENT * 8) / ($TIME_E * 10^9)" | bc -l)
            else
                THROUGHPUT="0.0000"
            fi

            echo "$ver,$threads,$fsize,$B_SENT,$TIME_E,$THROUGHPUT,$CSWITCH,$CYCLES,$L1_MISS,$LLC_MISS" >> $OUTPUT_CSV

            sudo kill -9 $SERVER_PID 2>/dev/null
            sudo pkill -9 -f "_client" 2>/dev/null
            rm -f $CLIENT_OUT $PERF_OUT
        done
    done
done

echo "[*] Experiments complete. Results saved in $OUTPUT_CSV"