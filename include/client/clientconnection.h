#ifndef CLIENTCONNECTION_H
#define CLIENTCONNECTION_H

#include <netinet/in.h>

typedef struct
{
    char IP[INET_ADDRSTRLEN];
    struct sockaddr_in addr;
    int sock;
}client_config;

#endif