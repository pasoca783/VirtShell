#ifndef CLIENTCONFIG_H
#define CLIENTCONFIG_H

#include <netinet/in.h>

typedef struct
{
    int sock;
    struct sockaddr_in addr;
}ClientConnectionConfig;

int client_config(const char *IP, int port);

#endif