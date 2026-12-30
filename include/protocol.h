#ifndef VIRTSHELL_PROTOCOL_H
#define VIRTSHELL_PROTOCOL_H

#include <stdint.h>
#include <stddef.h>
#include <arpa/inet.h>
#include <sys/socket.h>
#include <errno.h>

static inline int send_all(int fd, const void *data, size_t len)
{
    const char *p = data;
    while (len) {
        ssize_t n = send(fd, p, len, MSG_NOSIGNAL);
        if (n < 0 && errno == EINTR) continue;
        if (n <= 0) return -1;
        p += n;
        len -= (size_t)n;
    }
    return 0;
}

static inline int recv_all(int fd, void *data, size_t len)
{
    char *p = data;
    while (len) {
        ssize_t n = recv(fd, p, len, 0);
        if (n < 0 && errno == EINTR) continue;
        if (n <= 0) return -1;
        p += n;
        len -= (size_t)n;
    }
    return 0;
}

static inline int send_frame(int fd, const void *data, uint32_t len)
{
    uint32_t size = htonl(len);
    if (send_all(fd, &size, sizeof(size)) < 0) return -1;
    return send_all(fd, data, len);
}

static inline int recv_frame(int fd, void *data, uint32_t capacity, uint32_t *len)
{
    uint32_t size;
    if (recv_all(fd, &size, sizeof(size)) < 0) return -1;
    *len = ntohl(size);
    if (*len > capacity) return -1;
    return recv_all(fd, data, *len);
}
#endif
