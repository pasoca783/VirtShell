#include <stdio.h>
#include <string.h>
#include <stdlib.h>

#include "../include/serverconfig.h"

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

    return EXIT_SUCCESS;
}