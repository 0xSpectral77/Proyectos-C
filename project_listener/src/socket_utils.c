#include "config.h"
#include "socket_utils.h"

void modify_addr_params(struct sockaddr_in *addr, int *port, char *ip) {
    addr->sin_family = AF_INET;
    addr->sin_addr.s_addr = inet_addr(ip);
    addr->sin_port = htons(*port);
}

int build_and_configure_socket(struct sockaddr_in *addr) {
    int fd = socket(AF_INET, SOCK_STREAM, 0);
    if (fd == -1) {
        puts("No se ha podido crear el socket");
        exit(1);
    }
    int opt = 1;
    setsockopt(fd, SOL_SOCKET, SO_REUSEADDR, &opt, sizeof(opt));
    if (bind(fd, (struct sockaddr *)addr, sizeof(*addr)) != 0) {
        puts("No se ha podido bindear");
        exit(1);
    }
    if (listen(fd, 1) != 0) {
        puts("No se puede escuchar");
        exit(1);
    }
    return fd;
}