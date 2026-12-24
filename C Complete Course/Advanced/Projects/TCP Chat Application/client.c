/* TCP chat client (POSIX). Usage: ./client HOST PORT   - type lines to send, /who, /quit. EOF on stdin quits. */
#define _POSIX_C_SOURCE 200809L
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <errno.h>
#include <poll.h>
#include <unistd.h>
#include <sys/socket.h>
#include <netdb.h>
#include "protocol.h"

static int connect_to(const char *host, const char *port)
{
    struct addrinfo hints = {0}, *res, *rp; int fd = -1;
    hints.ai_family = AF_UNSPEC; hints.ai_socktype = SOCK_STREAM;
    int rc = getaddrinfo(host, port, &hints, &res);
    if (rc != 0) { fprintf(stderr, "getaddrinfo: %s\n", gai_strerror(rc)); return -1; }
    for (rp = res; rp; rp = rp->ai_next) {
        fd = socket(rp->ai_family, rp->ai_socktype, rp->ai_protocol);
        if (fd < 0) continue;
        if (connect(fd, rp->ai_addr, rp->ai_addrlen) == 0) break;
        close(fd); fd = -1;
    }
    freeaddrinfo(res);
    if (fd < 0) fprintf(stderr, "could not connect to %s:%s: %s\n", host, port, strerror(errno));
    return fd;
}
static int send_all(int fd, const char *p, size_t n) { while (n) { ssize_t w = send(fd, p, n, MSG_NOSIGNAL); if (w < 0) { if (errno == EINTR) continue; return -1; } p += w; n -= (size_t)w; } return 0; }

int main(int argc, char *argv[])
{
    if (argc != 3) { fprintf(stderr, "usage: %s HOST PORT\n", argv[0]); return 2; }
    int fd = connect_to(argv[1], argv[2]);
    if (fd < 0) return 1;
    struct pollfd p[2] = {{STDIN_FILENO, POLLIN, 0}, {fd, POLLIN, 0}};
    char buf[MAX_LINE + 2], net[MAX_LINE + 2]; int stdin_open = 1;
    for (;;) {
        if (poll(p, stdin_open ? 2 : 1, -1) < 0) { if (errno == EINTR) continue; perror("poll"); break; }
        int si = stdin_open ? 0 : -1, ni = stdin_open ? 1 : 0;
        if (ni >= 0 && (p[ni].revents & (POLLIN | POLLHUP))) {
            ssize_t n = recv(fd, net, sizeof net - 1, 0);
            if (n <= 0) { puts("[connection closed by server]"); break; }
            net[n] = '\0'; fputs(net, stdout); fflush(stdout);
        }
        if (si >= 0 && (p[si].revents & (POLLIN | POLLHUP))) {
            if (!fgets(buf, sizeof buf, stdin)) { stdin_open = 0; shutdown(fd, SHUT_WR); continue; }   /* EOF: finish sending, keep reading */
            if (send_all(fd, buf, strlen(buf)) != 0) { perror("send"); break; }
            if (strncmp(buf, "/quit", 5) == 0) break;
        }
    }
    close(fd);
    return 0;
}
