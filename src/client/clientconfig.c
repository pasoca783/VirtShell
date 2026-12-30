#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <arpa/inet.h>

#include "clientconfig.h"
#include "terminal.h"

int client_config(const char *IP, int port)
{
    ClientConnectionConfig clientconnectionconfig = {0};

    clientconnectionconfig.sock = socket(AF_INET, SOCK_STREAM, IPPROTO_TCP);

    if(clientconnectionconfig.sock == -1)
    {
        perror("socket");
        return EXIT_FAILURE;
    }

    clientconnectionconfig.addr.sin_family = AF_INET;
    clientconnectionconfig.addr.sin_port = htons(port);
    
    if(inet_pton(AF_INET, IP, &clientconnectionconfig.addr.sin_addr) == -1)
    {
        fprintf(stderr, "IP invalido\n");
        return EXIT_FAILURE;
    }

    if(connect(clientconnectionconfig.sock, (
        struct sockaddr*)&clientconnectionconfig.addr, 
        sizeof(clientconnectionconfig.addr)) < 0)
    {
        perror("connect");
        close(clientconnectionconfig.sock);
        return EXIT_FAILURE;
    }

    return Terminal(IP, &clientconnectionconfig);
}