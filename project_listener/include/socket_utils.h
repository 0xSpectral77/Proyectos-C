#ifndef SOCKET_UTILS_H
#define SOCKET_UTILS_H

#include <netinet/in.h>

void modify_addr_params(struct sockaddr_in *addr, int *port, char *ip);
int build_and_configure_socket(struct sockaddr_in *addr);

#endif