/*
 * MT25028_Part_B_Throughput_Client.c
 * Client for throughput measurement
 */

#define _GNU_SOURCE
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <time.h>
#include <arpa/inet.h>
#include <sys/socket.h>

#define NUM_FIELDS 8

static inline double time_diff_sec(struct timespec a, struct timespec b) {
    return (b.tv_sec - a.tv_sec) +
           (b.tv_nsec - a.tv_nsec) / 1e9;
}

int main(int argc, char *argv[]) {
    if (argc != 5) {
        fprintf(stderr,
            "Usage: %s <server_ip> <port> <field_size> <duration_sec>\n",
            argv[0]);
        exit(EXIT_FAILURE);
    }

    char *server_ip = argv[1];
    int port = atoi(argv[2]);
    size_t field_size = atoi(argv[3]);
    int duration = atoi(argv[4]);

    size_t msg_size = NUM_FIELDS * field_size;

    int sock = socket(AF_INET, SOCK_STREAM, 0);

    struct sockaddr_in server_addr = {0};
    server_addr.sin_family = AF_INET;
    server_addr.sin_port = htons(port);
    inet_pton(AF_INET, server_ip, &server_addr.sin_addr);

    connect(sock, (struct sockaddr *)&server_addr,
            sizeof(server_addr));

    char *send_buf = malloc(msg_size);
    char *recv_buf = malloc(msg_size);
    memset(send_buf, 'X', msg_size);

    struct timespec start, now;
    clock_gettime(CLOCK_MONOTONIC, &start);

    size_t bytes_sent = 0;

    while (1) {
        clock_gettime(CLOCK_MONOTONIC, &now);
        if (time_diff_sec(start, now) >= duration)
            break;

        send(sock, send_buf, msg_size, 0);
        recv(sock, recv_buf, msg_size, 0);
        bytes_sent += msg_size;
    }

    double elapsed = time_diff_sec(start, now);

    /* CSV-friendly output */
    printf("bytes_sent=%zu,elapsed_sec=%.3f\n",
           bytes_sent, elapsed);

    free(send_buf);
    free(recv_buf);
    close(sock);
    return 0;
}
