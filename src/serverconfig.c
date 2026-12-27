#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>
#include <errno.h>

#include "../include/serverconfig.h"
#include "../include/listener.h"

int configs(server_configs *sc, int port)
{
    int sock = socket(AF_INET, SOCK_STREAM, IPPROTO_TCP);
    int port_server = port;
    char ip[INET_ADDRSTRLEN];

    if(sock == -1)
    {
        perror("socket");
        return EXIT_FAILURE;
    }

    sc->sock_server = sock;
    sc->port = port;

    sc->addr.sin_family = AF_INET;
    sc->addr.sin_port = htons(port_server);
    sc->addr.sin_addr.s_addr = htonl(INADDR_ANY);

   if(bind(sc->sock_server, (struct sockaddr*)&sc->addr, sizeof(sc->addr)) != 0)
   {
        int error = errno;
        fprintf(stderr, "bind: error: %d (%s)\n", error, strerror(error));
        close(sc->sock_server);
        return EXIT_FAILURE;
   }

    if (inet_ntop(AF_INET, &sc->addr.sin_addr, sc->host, sizeof(ip)) == NULL)
   {
        strcpy(sc->host, "Error Retrieving IP.");
        perror("inet_ntop");
   }

   return LISTEN(sc);
}
