#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include <unistd.h>
#include "terminal.h"
#include "protocol.h"

int Terminal(const char *IP, ClientConnectionConfig *config)
{
    char command[500], response[1024];
    int result = EXIT_SUCCESS;
    for (;;) {
        printf("VirtShell -- %s -> ", IP);
        fflush(stdout);
        if (!fgets(command, sizeof(command), stdin)) break;
        if (!strchr(command, '\n') && !feof(stdin)) {
            int ch;
            while ((ch = getchar()) != '\n' && ch != EOF) {}
            fprintf(stderr, "Comando muito longo (máximo 498 caracteres).\n");
            continue;
        }
        command[strcspn(command, "\n")] = '\0';
        if (strcmp(command, "exit") == 0) break;
        if (!*command) continue;
        if (send_frame(config->sock, command, (uint32_t)strlen(command)) < 0)
            goto disconnected;
        for (;;) {
            uint32_t len;
            if (recv_frame(config->sock, response, sizeof(response), &len) < 0)
                goto disconnected;
            if (!len) break;
            fwrite(response, 1, len, stdout);
            fflush(stdout);
        }
        putchar('\n');
    }
    goto done;
disconnected:
    fprintf(stderr, "Servidor desconectado ou resposta inválida.\n");
    result = EXIT_FAILURE;
done:
    close(config->sock);
    return result;
}
