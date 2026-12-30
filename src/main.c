#include <stdio.h>
#include <string.h>
#include <stdlib.h>

#include "serverconfig.h"
#include "clientconfig.h"

int main(int argc, char *argv[])
{
    if(argc != 4)
    {
        fprintf(stderr, "Use: %s <command> <IP> <port>\n", argv[0]);
        return EXIT_FAILURE;
    }

    if(strcmp(argv[1], "listen") == 0)
    {
        server_configs sc = {0};

        int port = atoi(argv[3]);

        return configs(&sc, port);
    }

    if(strcmp(argv[1], "connect") == 0)
    {
        const char *IP = argv[2];
        int port = atoi(argv[3]);

        return client_config(IP, port);
    }

    return EXIT_SUCCESS;
}