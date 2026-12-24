/* TCP chat server (POSIX: Linux/macOS/WSL). Single thread, poll() multiplexing, per-client input buffers.
 * Usage: ./server [port]   (port 0 = let the OS choose; the chosen port is printed) */
#define _POSIX_C_SOURCE 200809L
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <errno.h>
#include <poll.h>
#include <signal.h>
#include <unistd.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>
#include "protocol.h"

typedef struct { int fd; char nick[MAX_NICK + 1]; char buf[MAX_LINE + 1]; size_t len; int has_nick; } Client;
static Client clients[MAX_CLIENTS];
static int nclients;
static volatile sig_atomic_t stop;
static void on_signal(int sig) { (void)sig; stop = 1; }

static void send_line(Client *c, const char *fmt, ...) __attribute__((format(printf, 2, 3)));
#include <stdarg.h>
static void send_line(Client *c, const char *fmt, ...)
{
    char out[MAX_LINE + 64]; va_list ap; va_start(ap, fmt);
    int n = vsnprintf(out, sizeof out - 1, fmt, ap); va_end(ap);
    if (n < 0) return;
    if ((size_t)n > sizeof out - 2) n = (int)sizeof out - 2;
    out[n++] = '\n';
    ssize_t w = send(c->fd, out, (size_t)n, MSG_NOSIGNAL | MSG_DONTWAIT);   /* a slow reader must not block everybody: drop its message */
    (void)w;
}
static void broadcast(const Client *except, const char *fmt, const char *a, const char *b)
{
    for (int i = 0; i < nclients; i++) if (clients[i].has_nick && &clients[i] != except) send_line(&clients[i], fmt, a, b);
}
static int valid_nick(const char *s)
{
    size_t n = strlen(s);
    if (n < 1 || n > MAX_NICK) return 0;
    for (size_t i = 0; i < n; i++) if (!isalnum((unsigned char)s[i]) && s[i] != '_') return 0;
    return 1;
}
static int nick_taken(const char *nick) { for (int i = 0; i < nclients; i++) if (clients[i].has_nick && strcmp(clients[i].nick, nick) == 0) return 1; return 0; }

static void drop_client(int idx, const char *why)
{
    Client *c = &clients[idx];
    if (c->has_nick) { printf("[server] %s left (%s)\n", c->nick, why); broadcast(c, "* %s left the chat%s", c->nick, ""); }
    else printf("[server] unnamed connection closed (%s)\n", why);
    fflush(stdout);
    close(c->fd);
    clients[idx] = clients[--nclients];
}

static void handle_line(int idx, char *line)
{
    Client *c = &clients[idx];
    line[strcspn(line, "\r")] = '\0';
    if (!c->has_nick) {
        if (!valid_nick(line)) { send_line(c, "* invalid nickname (1-%d letters, digits or _). Try again.", MAX_NICK); return; }
        if (nick_taken(line)) { send_line(c, "* nickname '%s' is taken. Try again.", line); return; }
        snprintf(c->nick, sizeof c->nick, "%s", line); c->has_nick = 1;
        send_line(c, "* welcome %s, %d user(s) online. Commands: /who /quit", c->nick, nclients);
        printf("[server] %s joined\n", c->nick); fflush(stdout);
        broadcast(c, "* %s joined the chat%s", c->nick, "");
        return;
    }
    if (line[0] == '\0') return;
    if (strcmp(line, "/quit") == 0) { drop_client(idx, "quit"); return; }
    if (strcmp(line, "/who") == 0) {
        char list[MAX_LINE] = ""; size_t used = 0;
        for (int i = 0; i < nclients; i++) if (clients[i].has_nick) used += (size_t)snprintf(list + used, sizeof list - used, "%s%s", used ? ", " : "", clients[i].nick);
        send_line(c, "* online: %s", list); return;
    }
    printf("[server] %s: %s\n", c->nick, line); fflush(stdout);
    char tag[MAX_NICK + 4]; snprintf(tag, sizeof tag, "<%s>", c->nick);
    broadcast(c, "%s %s", tag, line);
}

int main(int argc, char *argv[])
{
    int port = argc > 1 ? atoi(argv[1]) : 5000;
    if (port < 0 || port > 65535) { fprintf(stderr, "bad port\n"); return 2; }
    signal(SIGINT, on_signal); signal(SIGTERM, on_signal); signal(SIGPIPE, SIG_IGN);
    int lfd = socket(AF_INET, SOCK_STREAM, 0);
    if (lfd < 0) { perror("socket"); return 1; }
    int yes = 1; setsockopt(lfd, SOL_SOCKET, SO_REUSEADDR, &yes, sizeof yes);
    struct sockaddr_in a = {0}; a.sin_family = AF_INET; a.sin_port = htons((uint16_t)port); a.sin_addr.s_addr = htonl(INADDR_LOOPBACK);   /* loopback only: see README before exposing it */
    if (bind(lfd, (struct sockaddr *)&a, sizeof a) != 0) { perror("bind"); return 1; }
    if (listen(lfd, 16) != 0) { perror("listen"); return 1; }
    socklen_t al = sizeof a; getsockname(lfd, (struct sockaddr *)&a, &al);
    printf("[server] listening on 127.0.0.1:%d\n", ntohs(a.sin_port)); fflush(stdout);

    while (!stop) {
        struct pollfd pfds[MAX_CLIENTS + 1];
        pfds[0].fd = lfd; pfds[0].events = POLLIN;
        for (int i = 0; i < nclients; i++) { pfds[i + 1].fd = clients[i].fd; pfds[i + 1].events = POLLIN; }
        int r = poll(pfds, (nfds_t)nclients + 1, 1000);
        if (r < 0) { if (errno == EINTR) continue; perror("poll"); break; }
        if (r == 0) continue;
        if (pfds[0].revents & POLLIN) {
            int cfd = accept(lfd, NULL, NULL);
            if (cfd >= 0) {
                if (nclients == MAX_CLIENTS) { const char *m = "* server full\n"; send(cfd, m, strlen(m), MSG_NOSIGNAL); close(cfd); }
                else { memset(&clients[nclients], 0, sizeof clients[0]); clients[nclients].fd = cfd; nclients++; send_line(&clients[nclients - 1], "* connected. Enter a nickname:"); }
            }
        }
        for (int i = nclients - 1; i >= 0; i--) {                         /* iterate backwards: drop_client swaps the last into slot i */
            if (i + 1 >= (int)(sizeof pfds / sizeof pfds[0]) || pfds[i + 1].fd != clients[i].fd) continue;
            if (!(pfds[i + 1].revents & (POLLIN | POLLHUP | POLLERR))) continue;
            Client *c = &clients[i];
            ssize_t n = recv(c->fd, c->buf + c->len, MAX_LINE - c->len, 0);
            if (n <= 0) { if (n < 0 && (errno == EINTR || errno == EAGAIN)) continue; drop_client(i, n == 0 ? "disconnected" : "error"); continue; }
            c->len += (size_t)n; c->buf[c->len] = '\0';
            char *nl; int dropped = 0;
            while (!dropped && (nl = memchr(c->buf, '\n', c->len)) != NULL) {
                *nl = '\0'; size_t used = (size_t)(nl - c->buf) + 1;
                int before = nclients; handle_line(i, c->buf);
                if (nclients != before) { dropped = 1; break; }            /* client was removed (/quit): stop touching it */
                memmove(c->buf, c->buf + used, c->len - used); c->len -= used; c->buf[c->len] = '\0';
            }
            if (!dropped && c->len >= MAX_LINE) drop_client(i, "line too long");
        }
    }
    printf("[server] shutting down\n");
    for (int i = 0; i < nclients; i++) close(clients[i].fd);
    close(lfd);
    return 0;
}
