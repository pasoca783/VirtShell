#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include "clientconnection.h"
#include "command_handler.h"
#include "protocol.h"

static int execute_commands(client_config *cc, const char *command)
{
    FILE *pipe = popen(command, "r");
    if (!pipe) {
        perror("popen");
        return send_frame(cc->sock, NULL, 0);
    }

    char response[1024];
    size_t n;
    int result = 0;
    while ((n = fread(response, 1, sizeof(response), pipe)) > 0) {
        if (send_frame(cc->sock, response, (uint32_t)n) < 0) {
            result = -1;
            break;
        }
    }
    pclose(pipe);
    if (result < 0) return -1;
    return send_frame(cc->sock, NULL, 0);
}

int Recv_command(client_config *cc)
{
    char command[500];
    uint32_t len;
    while (recv_frame(cc->sock, command, sizeof(command) - 1, &len) == 0) {
        command[len] = '\0';
        if (memchr(command, '\0', len)) return EXIT_FAILURE;
        if (execute_commands(cc, command) < 0) return EXIT_FAILURE;
    }
    return EXIT_SUCCESS;
}
