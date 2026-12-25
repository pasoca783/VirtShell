#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>
#include <errno.h>

typedef struct server_config {
    char host[40];
    int port;
    struct sockaddr_in addr;
} server_config;

int get_port(void)
{
    char buffer_input[20] = {0};
    int port = -1;
    printf("Set The Server Port: ");
    fgets(buffer_input, sizeof(buffer_input), stdin);
    
    port = atoi(buffer_input);
    if(port == 0)
    {
        port = 5050;
        return port; 
    }
    return port;
}

int configs()
{
    int sock_server = socket(AF_INET, SOCK_STREAM, IPPROTO_TCP);
    int port_server = get_port();
    char ip[INET_ADDRSTRLEN];

    if(sock_server == -1)
    {
        perror("socket");
        return EXIT_FAILURE;
    }

    server_config sc = {0};
    sc.addr.sin_family = AF_INET;
    sc.addr.sin_port = htons(port_server);
    sc.addr.sin_addr.s_addr = htonl(INADDR_ANY);
    
   if(bind(sock_server, (struct sockaddr*)&sc.addr, sizeof(sc.addr)) != 0)
   {
        int error = errno;
        fprintf(stderr, "bind: error: %d (%s)\n", error, strerror(error));
        close(sock_server);
        return EXIT_FAILURE;
   }

   if (inet_ntop(AF_INET, &sc.addr.sin_addr, ip, sizeof(ip)) == NULL)
   {
        strcpy(sc.host, "Error Retrieving IP.");
        perror("inet_ntop");
   }
   return EXIT_SUCCESS;
}

int main(void)
{
    if(configs() == EXIT_FAILURE)
    {
        return EXIT_FAILURE;
    }
    return EXIT_SUCCESS;
}