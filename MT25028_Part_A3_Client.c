/*
 * MT25028_Part_A2_Client.c
 * Client remains unchanged from A1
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

    size_t total_size = NUM_FIELDS * field_size;

    int sock = socket(AF_INET, SOCK_STREAM, 0);

    struct sockaddr_in server_addr = {0};
    server_addr.sin_family = AF_INET;
    server_addr.sin_port = htons(port);
    inet_pton(AF_INET, server_ip, &server_addr.sin_addr);

    connect(sock, (struct sockaddr *)&server_addr,
            sizeof(server_addr));

    char *send_buf = malloc(total_size);
    char *recv_buf = malloc(total_size);
    memset(send_buf, 'X', total_size);

    time_t start = time(NULL);
    size_t bytes_sent = 0;

    while (time(NULL) - start < duration) {
        send(sock, send_buf, total_size, 0);
        recv(sock, recv_buf, total_size, 0);
        bytes_sent += total_size;
    }

    printf("Bytes sent: %zu\n", bytes_sent);

    free(send_buf);
    free(recv_buf);
    close(sock);
    return 0;
}
