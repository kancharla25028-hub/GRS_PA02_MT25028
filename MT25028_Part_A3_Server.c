/*
 * MT25028_Part_A3_Server.c
 * Zero-copy TCP server using sendmsg(MSG_ZEROCOPY)
 * Roll No: MT25028
 */

#define _GNU_SOURCE
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <pthread.h>
#include <arpa/inet.h>
#include <sys/socket.h>
#include <sys/uio.h>
#include <linux/errqueue.h>

#define NUM_FIELDS 8

typedef struct {
    int client_fd;
    size_t field_size;
} client_arg_t;

/* * MSG_ZEROCOPY requires memory to be page-aligned. 
 * We use posix_memalign to ensure each field starts on a 4KB boundary.
 */
char **allocate_fields(size_t field_size) {
    char **fields = malloc(NUM_FIELDS * sizeof(char *));
    for (int i = 0; i < NUM_FIELDS; i++) {
        if (posix_memalign((void **)&fields[i], 4096, field_size) != 0) {
            perror("posix_memalign failed");
            exit(EXIT_FAILURE);
        }
        memset(fields[i], 'Z', field_size);
    }
    return fields;
}

void free_fields(char **fields) {
    for (int i = 0; i < NUM_FIELDS; i++)
        free(fields[i]);
    free(fields);
}

void *client_thread(void *arg) {
    client_arg_t *carg = (client_arg_t *)arg;
    int sock = carg->client_fd;
    size_t field_size = carg->field_size;
    free(carg);

    size_t total_size = NUM_FIELDS * field_size;
    char **fields = allocate_fields(field_size);
    char *recv_buf = malloc(total_size);

    /* Build iovec pointing directly to aligned heap fields */
    struct iovec iov[NUM_FIELDS];
    for (int i = 0; i < NUM_FIELDS; i++) {
        iov[i].iov_base = fields[i];
        iov[i].iov_len  = field_size;
    }

    struct msghdr msg = {0};
    msg.msg_iov = iov;
    msg.msg_iovlen = NUM_FIELDS;

    while (1) {
        ssize_t r = recv(sock, recv_buf, total_size, 0);
        if (r <= 0) break;

        /* * Perform Zero-copy send. 
         * The kernel will map these pages directly to the NIC.
         */
        if (sendmsg(sock, &msg, MSG_ZEROCOPY) < 0) {
            perror("sendmsg MSG_ZEROCOPY failed");
            break;
        }

        /* * DONTWAIT: Drain the error queue to release pinned pages.
         * This prevents memory exhaustion and socket resets.
         */
        struct msghdr err_msg = {0};
        char control[256];
        err_msg.msg_control = control;
        err_msg.msg_controllen = sizeof(control);
        while (recvmsg(sock, &err_msg, MSG_ERRQUEUE | MSG_DONTWAIT) > 0);
    }

    free(recv_buf);
    free_fields(fields);
    close(sock);
    return NULL;
}

int main(int argc, char *argv[]) {
    if (argc != 4) {
        fprintf(stderr, "Usage: %s <port> <field_size> <threads>\n", argv[0]);
        exit(EXIT_FAILURE);
    }

    int port = atoi(argv[1]);
    size_t field_size = (size_t)atoi(argv[2]);

    int server_fd = socket(AF_INET, SOCK_STREAM, 0);
    if (server_fd < 0) {
        perror("socket failed");
        exit(EXIT_FAILURE);
    }

    /* * MANDATORY: Enable Zero-copy on the socket. 
     * Without this, sendmsg with MSG_ZEROCOPY flag will return an error.
     */
    int one = 1;
    if (setsockopt(server_fd, SOL_SOCKET, SO_ZEROCOPY, &one, sizeof(one)) < 0) {
        perror("setsockopt SO_ZEROCOPY failed");
        close(server_fd);
        exit(EXIT_FAILURE);
    }

    struct sockaddr_in addr = {0};
    addr.sin_family = AF_INET;
    addr.sin_addr.s_addr = INADDR_ANY;
    addr.sin_port = htons(port);

    if (bind(server_fd, (struct sockaddr *)&addr, sizeof(addr)) < 0) {
        perror("bind failed");
        close(server_fd);
        exit(EXIT_FAILURE);
    }

    listen(server_fd, 128);
    printf("MT25028 A3 Zero-Copy server listening on port %d\n", port);

    while (1) {
        int client_fd = accept(server_fd, NULL, NULL);
        if (client_fd < 0) continue;

        client_arg_t *arg = malloc(sizeof(client_arg_t));
        arg->client_fd = client_fd;
        arg->field_size = field_size;

        pthread_t tid;
        pthread_create(&tid, NULL, client_thread, arg);
        pthread_detach(tid);
    }

    close(server_fd);
    return 0;
}