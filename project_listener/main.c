#include "config.h"
#include "args.h"
#include "socket_utils.h"
#include "client.h"

static void run_server(int *server_fd, struct sockaddr_in *addr) {
    char ip[INET_ADDRSTRLEN];
    printf("[+] Servidor escuchando en [%s:%d]\n", inet_ntop(AF_INET, &addr->sin_addr, ip, sizeof(ip)), ntohs(addr->sin_port));

    while (1) {
        struct sockaddr_in client_addr;
        socklen_t len = sizeof(client_addr);
        int client_fd = accept(*server_fd, (struct sockaddr *)&client_addr, &len);
        if (client_fd == -1) { 
            perror("accept"); 
            continue; 
        }

        char client_ip[INET_ADDRSTRLEN];
        inet_ntop(AF_INET, &client_addr.sin_addr, client_ip, sizeof(client_ip));
        printf("[+] Cliente conectado desde [%s:%d]\n",
               client_ip, ntohs(client_addr.sin_port));

        handle_client(&client_fd);
    }
}

int main(int argc, char *argv[]) {
    check_args(argc, argv);
    int port = atoi(argv[2]);
    struct sockaddr_in server_address;
    modify_addr_params(&server_address,&port, argv[1]);
    int server_fd = build_and_configure_socket(&server_address);
    run_server(&server_fd, &server_address);
    return 0;
}