#include "config.h"
#include "client.h"

static void *write_client(void *arg) {
    int *client_fd = (int *)arg;
    char buffer[BUFFER_SIZE];
    while (1) {
        ssize_t n = read(STDIN_FILENO, buffer, sizeof(buffer));
        if (n <= 0) break;
        send(*client_fd, buffer, n, 0);
    }
    return NULL;
}

void handle_client(int *client_fd) {
    char buffer[BUFFER_SIZE];
    pthread_t tid;
    pthread_create(&tid, NULL, write_client, client_fd);

    ssize_t n;
    while ((n = recv(*client_fd, buffer, sizeof(buffer) - 1, 0)) > 0) {
        buffer[n] = '\0';
        write(STDOUT_FILENO, buffer, n);
    }

    puts("[-] El cliente se desconectó");
    close(*client_fd);
    pthread_cancel(tid);
    pthread_join(tid, NULL);
}