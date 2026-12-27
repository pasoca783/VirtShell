#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>
#include <errno.h>

#include "../include/serverconfig.h"
#include "../include/clientconnection.h"

int ACCEPT(server_configs *sc)
{
    client_config cc = {0};
    socklen_t addr_len = sizeof(cc.addr);

    cc.sock = accept(sc->sock_server, (struct sockaddr*)&cc.addr, &addr_len);

    if(cc.sock == -1)
    {
        perror("accept");
        return EXIT_FAILURE;
    }

    inet_ntop(AF_INET, &cc.addr.sin_addr, cc.IP, sizeof(cc.IP));

    printf("client connect, IP: %s.\n", cc.IP);

    close(cc.sock);

    //create a function to communicate with the client.

    close(sc->sock_server);
    return EXIT_SUCCESS;
}