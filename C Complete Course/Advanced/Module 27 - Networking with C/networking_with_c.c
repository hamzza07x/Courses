/*
 * Module 27: Networking with C                       (C17 + POSIX sockets)
 * PLATFORM: Linux / macOS / WSL (BSD sockets). Windows needs Winsock2 (WSAStartup, closesocket, ws2_32) and different headers.
 * Build: gcc -std=c17 -D_POSIX_C_SOURCE=200809L -Wall -Wextra -Wpedantic networking_with_c.c -o net -pthread
 * Everything runs on the loopback interface (127.0.0.1) inside ONE process: servers are threads, ports are chosen by the OS (port 0).
 */
#define _POSIX_C_SOURCE 200809L
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <errno.h>
#include <unistd.h>
#include <pthread.h>
#include <ctype.h>
#include <sys/types.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>

static void die(const char *w) { perror(w); exit(EXIT_FAILURE); }

/* Create a TCP or UDP socket bound to 127.0.0.1:0 and report the port the OS picked. */
static int make_bound_socket(int type, int do_listen, uint16_t *port_out)
{
    int fd = socket(AF_INET, type, 0);                        /* socket(): create an endpoint */
    if (fd < 0) die("socket");
    struct sockaddr_in a; memset(&a, 0, sizeof a);
    a.sin_family = AF_INET; a.sin_port = htons(0); inet_pton(AF_INET, "127.0.0.1", &a.sin_addr);
    if (bind(fd, (struct sockaddr *)&a, sizeof a) != 0) die("bind");              /* bind(): attach a local address+port */
    if (do_listen && listen(fd, 8) != 0) die("listen");                           /* listen(): mark as passive, backlog 8 */
    socklen_t len = sizeof a;
    if (getsockname(fd, (struct sockaddr *)&a, &len) != 0) die("getsockname");
    *port_out = ntohs(a.sin_port);
    return fd;
}
static int connect_to(uint16_t port)
{
    int fd = socket(AF_INET, SOCK_STREAM, 0);
    if (fd < 0) die("socket");
    struct sockaddr_in a; memset(&a, 0, sizeof a);
    a.sin_family = AF_INET; a.sin_port = htons(port); inet_pton(AF_INET, "127.0.0.1", &a.sin_addr);
    if (connect(fd, (struct sockaddr *)&a, sizeof a) != 0) { int e = errno; close(fd); errno = e; return -1; }   /* connect(): TCP handshake */
    return fd;
}
static int send_all(int fd, const char *buf, size_t n)         /* send() may transmit FEWER bytes than requested: loop */
{
    size_t done = 0;
    while (done < n) { ssize_t w = send(fd, buf + done, n - done, 0); if (w < 0) { if (errno == EINTR) continue; return -1; } done += (size_t)w; }
    return 0;
}

/* ---------- 1. fundamentals + addresses and ports ------------------------- */
static void demo_fundamentals(void)
{
    printf("=== fundamentals ===\n");
    printf("client-server: a server listens on a well-known (IP, port); clients initiate connections. TCP = reliable ordered byte stream; UDP = unreliable independent datagrams.\n");
    printf("layers: application (HTTP) / transport (TCP, UDP) / internet (IP) / link (Ethernet, Wi-Fi). A connection is identified by (src IP, src port, dst IP, dst port).\n");
    struct in_addr ia; char text[INET_ADDRSTRLEN];
    inet_pton(AF_INET, "192.168.1.10", &ia);
    inet_ntop(AF_INET, &ia, text, sizeof text);
    printf("IPv4 address 192.168.1.10 as a 32-bit number in network order: first byte in memory = %u; round trip text = %s\n", ((unsigned char *)&ia)[0], text);
    printf("htons(8080)=0x%04X on this host (network byte order is big-endian): %s-endian host\n", htons(8080), htons(1) == 1 ? "big" : "little");
    printf("ports: 0-1023 well-known (80 HTTP, 443 HTTPS, 22 SSH), 1024-49151 registered, 49152+ ephemeral; port 0 in bind() asks the OS to choose.\n");
    printf("inet_pton(\"999.1.1.1\") valid? %s\n", inet_pton(AF_INET, "999.1.1.1", &ia) == 1 ? "yes" : "no (error handling)");
}

/* ---------- 2. TCP echo server and client ---------------------------------- */
static void *echo_server(void *arg)
{
    int lfd = (int)(size_t)arg;
    int cfd = accept(lfd, NULL, NULL);                        /* accept(): blocks until a client connects; returns a NEW socket */
    if (cfd < 0) return NULL;
    char buf[128]; ssize_t n;
    while ((n = recv(cfd, buf, sizeof buf, 0)) > 0) {         /* recv(): 0 means the peer closed; <0 is an error */
        for (ssize_t i = 0; i < n; i++) buf[i] = (char)toupper((unsigned char)buf[i]);
        if (send_all(cfd, buf, (size_t)n) != 0) break;
    }
    close(cfd);
    return NULL;
}
static void demo_tcp_echo(void)
{
    printf("\n=== TCP client-server: socket, bind, listen, accept, connect, send, recv ===\n");
    uint16_t port; int lfd = make_bound_socket(SOCK_STREAM, 1, &port);
    pthread_t srv; pthread_create(&srv, NULL, echo_server, (void *)(size_t)lfd);
    int c = connect_to(port);
    if (c < 0) die("connect");
    const char *msg = "hello tcp server";
    send_all(c, msg, strlen(msg));
    char reply[64]; ssize_t n = recv(c, reply, sizeof reply - 1, 0);
    if (n < 0) die("recv");
    reply[n] = '\0';
    printf("client sent \"%s\", server (echo, upper-cased) replied \"%s\"\n", msg, reply);
    close(c); pthread_join(srv, NULL); close(lfd);
    printf("TCP is a STREAM: message boundaries are not preserved; a single recv may return part of a message or several messages: frame your protocol (length prefix or delimiter).\n");
}

/* ---------- 3. multi-client server: one thread per connection --------------- */
typedef struct { int fd; } ClientArg;
static void *client_handler(void *arg)
{
    ClientArg *ca = arg; char buf[64], out[96];
    ssize_t n = recv(ca->fd, buf, sizeof buf - 1, 0);
    if (n > 0) { buf[n] = '\0'; int len = snprintf(out, sizeof out, "ACK[%s]", buf); send_all(ca->fd, out, (size_t)len); }
    close(ca->fd); free(ca);
    return NULL;
}
static void *multi_server(void *arg)
{
    int lfd = (int)(size_t)arg; pthread_t workers[3];
    for (int i = 0; i < 3; i++) {
        int cfd = accept(lfd, NULL, NULL);
        if (cfd < 0) return NULL;
        ClientArg *ca = malloc(sizeof *ca); if (!ca) { close(cfd); return NULL; }
        ca->fd = cfd; pthread_create(&workers[i], NULL, client_handler, ca);
    }
    for (int i = 0; i < 3; i++) pthread_join(workers[i], NULL);
    return NULL;
}
typedef struct { uint16_t port; int id; char reply[96]; } ClientJob;
static void *client_thread(void *arg)
{
    ClientJob *j = arg; j->reply[0] = '\0';
    int fd = connect_to(j->port); if (fd < 0) return NULL;
    char msg[32]; int len = snprintf(msg, sizeof msg, "client-%d", j->id);
    send_all(fd, msg, (size_t)len);
    ssize_t n = recv(fd, j->reply, sizeof j->reply - 1, 0);
    j->reply[n > 0 ? n : 0] = '\0'; close(fd);
    return NULL;
}
static void demo_multi_client(void)
{
    printf("\n=== basic multi-client server (thread per client) ===\n");
    uint16_t port; int lfd = make_bound_socket(SOCK_STREAM, 1, &port);
    pthread_t srv, cl[3]; ClientJob jobs[3];
    pthread_create(&srv, NULL, multi_server, (void *)(size_t)lfd);
    for (int i = 0; i < 3; i++) { jobs[i].port = port; jobs[i].id = i + 1; pthread_create(&cl[i], NULL, client_thread, &jobs[i]); }
    for (int i = 0; i < 3; i++) pthread_join(cl[i], NULL);
    pthread_join(srv, NULL); close(lfd);
    for (int i = 0; i < 3; i++) printf("client %d got: %s\n", jobs[i].id, jobs[i].reply);
    printf("alternatives to thread-per-client: fork per client, or ONE thread with poll()/select()/epoll() multiplexing (scales to thousands of connections).\n");
}

/* ---------- 4. UDP ---------------------------------------------------------- */
static void demo_udp(void)
{
    printf("\n=== UDP programming: socket(SOCK_DGRAM), bind, sendto, recvfrom ===\n");
    uint16_t port; int rx = make_bound_socket(SOCK_DGRAM, 0, &port);
    int tx = socket(AF_INET, SOCK_DGRAM, 0); if (tx < 0) die("socket");
    struct sockaddr_in dst; memset(&dst, 0, sizeof dst);
    dst.sin_family = AF_INET; dst.sin_port = htons(port); inet_pton(AF_INET, "127.0.0.1", &dst.sin_addr);
    const char *msg = "one datagram";
    if (sendto(tx, msg, strlen(msg), 0, (struct sockaddr *)&dst, sizeof dst) < 0) die("sendto");   /* no connection, no handshake */
    char buf[64]; struct sockaddr_in from; socklen_t flen = sizeof from;
    ssize_t n = recvfrom(rx, buf, sizeof buf - 1, 0, (struct sockaddr *)&from, &flen);
    if (n < 0) die("recvfrom");
    buf[n] = '\0';
    char ip[INET_ADDRSTRLEN]; inet_ntop(AF_INET, &from.sin_addr, ip, sizeof ip);
    printf("receiver got \"%s\" (%zd bytes) from %s; message boundaries ARE preserved in UDP\n", buf, n, ip);
    printf("UDP gives no delivery, ordering or duplicate protection: use it for DNS, games, streaming, or build your own reliability on top.\n");
    close(tx); close(rx);
}

/* ---------- 5. network error handling --------------------------------------- */
static void demo_errors(void)
{
    printf("\n=== network error handling ===\n");
    uint16_t dead; int tmp = make_bound_socket(SOCK_STREAM, 0, &dead); close(tmp);       /* a port nobody listens on */
    int fd = connect_to(dead);
    printf("connect to a closed port: fd=%d errno=%d (%s)\n", fd, errno, strerror(errno));
    uint16_t p1; int l1 = make_bound_socket(SOCK_STREAM, 1, &p1);
    int l2 = socket(AF_INET, SOCK_STREAM, 0);
    struct sockaddr_in a; memset(&a, 0, sizeof a); a.sin_family = AF_INET; a.sin_port = htons(p1); inet_pton(AF_INET, "127.0.0.1", &a.sin_addr);
    int rc = bind(l2, (struct sockaddr *)&a, sizeof a);
    printf("second bind to the same port: rc=%d errno=%d (%s)\n", rc, errno, strerror(errno));
    close(l1); close(l2);
    int sp[2]; if (socketpair(AF_UNIX, SOCK_STREAM, 0, sp) == 0) {
        close(sp[1]); char b[4]; ssize_t n = recv(sp[0], b, sizeof b, 0);
        printf("recv after the peer closed returns %zd (0 = orderly shutdown, not an error)\n", n); close(sp[0]);
    }
    printf("checklist: check EVERY return value; handle EINTR (retry); loop on partial send/recv; use timeouts (SO_RCVTIMEO/poll); ignore SIGPIPE (MSG_NOSIGNAL); never trust peer data (validate lengths); close sockets on all paths.\n");
}

int main(void)
{
    demo_fundamentals();
    demo_tcp_echo();
    demo_multi_client();
    demo_udp();
    demo_errors();
    return 0;
}
