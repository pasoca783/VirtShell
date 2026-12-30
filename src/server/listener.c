#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <sys/socket.h>

#include "serverconfig.h"
#include "accepter.h"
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

    for (;;) {
        ACCEPT(sc);
    }
}