/*
 * MT25028_Part_A2_Server.c
 * One-copy TCP server using sendmsg() and iovec
 * Application-level memcpy is eliminated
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

#define NUM_FIELDS 8

typedef struct {
    int client_fd;
    size_t field_size;
} client_arg_t;

/* Allocate 8 heap-allocated message fields */
char **allocate_fields(size_t field_size) {
    char **fields = malloc(NUM_FIELDS * sizeof(char *));
    for (int i = 0; i < NUM_FIELDS; i++) {
        fields[i] = malloc(field_size);
        memset(fields[i], 'A' + i, field_size);
    }
    return fields;
}

void free_fields(char **fields) {
    for (int i = 0; i < NUM_FIELDS; i++)
        free(fields[i]);
    free(fields);
}

/* One thread per client */
void *client_thread(void *arg) {
    client_arg_t *carg = (client_arg_t *)arg;
    int sock = carg->client_fd;
    size_t field_size = carg->field_size;
    free(carg);

    size_t total_size = NUM_FIELDS * field_size;

    char **fields = allocate_fields(field_size);
    char *recv_buf = malloc(total_size);

    /* Build iovec array pointing directly to heap fields */
    struct iovec iov[NUM_FIELDS];
    for (int i = 0; i < NUM_FIELDS; i++) {
        iov[i].iov_base = fields[i];
        iov[i].iov_len  = field_size;
    }

    struct msghdr msg;
    memset(&msg, 0, sizeof(msg));
    msg.msg_iov = iov;
    msg.msg_iovlen = NUM_FIELDS;

    while (1) {
        ssize_t r = recv(sock, recv_buf, total_size, 0);
        if (r <= 0)
            break;

        /* One-copy send: no application-level memcpy */
        sendmsg(sock, &msg, 0);
    }

    free(recv_buf);
    free_fields(fields);
    close(sock);
    return NULL;
}

int main(int argc, char *argv[]) {
    if (argc != 4) {
        fprintf(stderr,
                "Usage: %s <port> <field_size> <threads>\n", argv[0]);
        exit(EXIT_FAILURE);
    }

    int port = atoi(argv[1]);
    size_t field_size = atoi(argv[2]);

    int server_fd = socket(AF_INET, SOCK_STREAM, 0);

    struct sockaddr_in addr = {0};
    addr.sin_family = AF_INET;
    addr.sin_addr.s_addr = INADDR_ANY;
    addr.sin_port = htons(port);

    bind(server_fd, (struct sockaddr *)&addr, sizeof(addr));
    listen(server_fd, 128);

    printf("A2 server listening on port %d\n", port);

    while (1) {
        int client_fd = accept(server_fd, NULL, NULL);

        client_arg_t *arg = malloc(sizeof(client_arg_t));
        arg->client_fd = client_fd;
        arg->field_size = field_size;

        pthread_t tid;
        pthread_create(&tid, NULL, client_thread, arg);
        pthread_detach(tid);
    }
}
