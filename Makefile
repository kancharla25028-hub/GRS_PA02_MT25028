# Makefile for PA02 Graduate Systems
# Roll No: MT25028

CC = gcc
CFLAGS = -Wall -Wextra -pthread -O2
# The 7 mandatory binaries as per Part A and Part B
TARGETS = A1_server A1_client A2_server A2_client A3_server A3_client throughput_client

all: $(TARGETS)

# Two-copy Baseline
A1_server: MT25028_Part_A1_Server.c
	$(CC) $(CFLAGS) MT25028_Part_A1_Server.c -o A1_server

A1_client: MT25028_Part_A1_Client.c
	$(CC) $(CFLAGS) MT25028_Part_A1_Client.c -o A1_client

# One-copy Optimized (iovec)
A2_server: MT25028_Part_A2_Server.c
	$(CC) $(CFLAGS) MT25028_Part_A2_Server.c -o A2_server

A2_client: MT25028_Part_A2_Client.c
	$(CC) $(CFLAGS) MT25028_Part_A2_Client.c -o A2_client

# Zero-copy Optimized (MSG_ZEROCOPY)
A3_server: MT25028_Part_A3_Server.c
	$(CC) $(CFLAGS) MT25028_Part_A3_Server.c -o A3_server

A3_client: MT25028_Part_A3_Client.c
	$(CC) $(CFLAGS) MT25028_Part_A3_Client.c -o A3_client

# Throughput Measurement Client
throughput_client: MT25028_Part_B_Throughput_Client.c
	$(CC) $(CFLAGS) MT25028_Part_B_Throughput_Client.c -o throughput_client

clean:
	rm -f $(TARGETS) *.o