#include "config.h"
#include "args.h"

void check_args(int argc, char *argv[]) {
    if (argc != 3) {
        puts("Uso: <IP> <Port>");
        exit(1);
    }
    for (int i = 1; i < argc; i++) {
        if (i == 1) {
            regex_t re;
            const char *ip_pattern = "^(25[0-5]|2[0-4][0-9]|1[0-9][0-9]|[1-9][0-9]|[0-9])(\\.(25[0-5]|2[0-4][0-9]|1[0-9][0-9]|[1-9][0-9]|[0-9])){3}$";
            regcomp(&re, ip_pattern, REG_EXTENDED);
            if (regexec(&re, argv[i], 0, NULL, 0) != 0) {
                puts("Por favor proporciona una IP válida");
                regfree(&re);
                exit(1);
            }
            regfree(&re);
        } else if (i == 2) {
            char *end;
            long value = strtol(argv[i], &end, 10);
            if (*end != '\0') {
                puts("Por favor proporciona un número para el puerto");
                exit(1);
            }
            if (value < 0 || value > 65535) {
                puts("Puerto inválido (0-65535)");
                exit(1);
            }
        }
    }
}