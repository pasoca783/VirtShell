#ifndef SERVERCONFIG_H
#define SERVERCONFIG_H

#include <netinet/in.h>

typedef struct
{
    char host[INET_ADDRSTRLEN];
    int port;
    int sock_server;
    struct sockaddr_in addr;
}server_configs;

int configs(server_configs *sc, int port);

#endif