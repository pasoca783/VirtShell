#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <sys/socket.h>

#include "../include/serverconfig.h"
#include "../include/accepter.h"
#include "network.h"

int LISTEN(server_configs *sc)
{

    if(listen(sc->sock_server, SOMAXCONN) == -1)
    {
        perror("listen");
        close(sc->sock_server);
        return EXIT_FAILURE;
    }

    print_server_ips(sc->port);
    fflush(stdout);

    int result = ACCEPT(sc);

    close(sc->sock_server);
    return result;
}