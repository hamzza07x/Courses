/* Minimal static-file HTTP/1.0 server (POSIX: Linux/macOS/WSL). EDUCATIONAL: no TLS, no keep-alive, no auth.
 * Usage: ./http_server [-p port] [-d docroot]     default port 8080, docroot "./www"; -p 0 picks a free port and prints it.
 * Methods: GET, HEAD.  Security: path traversal blocked (decoded-path checks + realpath prefix check), request size limit,
 * receive timeout, bounded concurrency, only regular files are served, listens on 127.0.0.1 only. */
#define _XOPEN_SOURCE 700                 /* POSIX.1-2008 + XSI: realpath, strcasecmp, sigaction */
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <strings.h>
#include <ctype.h>
#include <errno.h>
#include <limits.h>
#include <pthread.h>
#include <semaphore.h>
#include <signal.h>
#include <unistd.h>
#include <fcntl.h>
#include <sys/stat.h>
#include <sys/time.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>

#define MAX_REQUEST 8192
#define MAX_CONNECTIONS 16

static char docroot[PATH_MAX];
static sem_t slots;
static pthread_mutex_t log_lock = PTHREAD_MUTEX_INITIALIZER;
static volatile sig_atomic_t stop_flag;
static void on_signal(int s) { (void)s; stop_flag = 1; }

static int has_header_end(const char *b, size_t n)                                 /* portable memmem for "\r\n\r\n" */
{
    for (size_t i = 0; i + 4 <= n; i++) if (b[i] == '\r' && b[i + 1] == '\n' && b[i + 2] == '\r' && b[i + 3] == '\n') return 1;
    return 0;
}
static int send_all(int fd, const char *p, size_t n)
{
    while (n) { ssize_t w = send(fd, p, n, MSG_NOSIGNAL); if (w < 0) { if (errno == EINTR) continue; return -1; } p += w; n -= (size_t)w; }
    return 0;
}
static const char *reason(int code)
{
    switch (code) { case 200: return "OK"; case 400: return "Bad Request"; case 403: return "Forbidden"; case 404: return "Not Found";
                    case 405: return "Method Not Allowed"; case 431: return "Request Header Fields Too Large"; case 500: return "Internal Server Error"; default: return "Error"; }
}
static const char *mime_for(const char *path)
{
    static const struct { const char *ext, *type; } map[] = {
        {".html", "text/html; charset=utf-8"}, {".htm", "text/html; charset=utf-8"}, {".css", "text/css"}, {".js", "text/javascript"},
        {".json", "application/json"}, {".txt", "text/plain; charset=utf-8"}, {".png", "image/png"}, {".jpg", "image/jpeg"},
        {".jpeg", "image/jpeg"}, {".gif", "image/gif"}, {".svg", "image/svg+xml"}, {".ico", "image/x-icon"} };
    const char *dot = strrchr(path, '.');
    if (dot) for (size_t i = 0; i < sizeof map / sizeof map[0]; i++) if (strcasecmp(dot, map[i].ext) == 0) return map[i].type;
    return "application/octet-stream";
}
static void send_error(int fd, int code, int head_only, const char *extra)
{
    char body[256], hdr[512];
    int bl = snprintf(body, sizeof body, "<html><body><h1>%d %s</h1></body></html>\n", code, reason(code));
    int hl = snprintf(hdr, sizeof hdr, "HTTP/1.0 %d %s\r\nContent-Type: text/html\r\nContent-Length: %d\r\n%sConnection: close\r\nServer: edu-httpd\r\n\r\n", code, reason(code), bl, extra ? extra : "");
    send_all(fd, hdr, (size_t)hl);
    if (!head_only) send_all(fd, body, (size_t)bl);
}
/* %XX decoding, performed exactly once. Returns -1 on malformed escapes, NUL bytes or overlong paths. */
static int url_decode(const char *src, char *dst, size_t size)
{
    size_t o = 0;
    for (; *src && *src != '?' && *src != '#'; src++) {
        unsigned char c = (unsigned char)*src;
        if (c == '%') {
            if (!isxdigit((unsigned char)src[1]) || !isxdigit((unsigned char)src[2])) return -1;
            char hex[3] = {src[1], src[2], 0}; c = (unsigned char)strtol(hex, NULL, 16); src += 2;
            if (c == 0) return -1;
        }
        if (o + 1 >= size) return -1;
        dst[o++] = (char)c;
    }
    dst[o] = '\0';
    return 0;
}
static int path_is_safe(const char *p)
{
    if (p[0] != '/' || strchr(p, '\\')) return 0;
    for (const char *s = p; *s; s++) if ((unsigned char)*s < 0x20) return 0;
    for (const char *s = p; (s = strstr(s, "..")) != NULL; s += 2) {                    /* reject any ".." path component */
        int starts = (s == p || s[-1] == '/'), ends = (s[2] == '\0' || s[2] == '/');
        if (starts && ends) return 0;
    }
    return 1;
}

static void log_request(const char *method, const char *target, int code, long bytes)
{
    pthread_mutex_lock(&log_lock);
    printf("%s %s -> %d (%ld bytes)\n", method, target, code, bytes); fflush(stdout);
    pthread_mutex_unlock(&log_lock);
}

static void handle(int fd)
{
    char req[MAX_REQUEST + 1]; size_t len = 0;
    while (len < MAX_REQUEST && !has_header_end(req, len)) {
        ssize_t n = recv(fd, req + len, MAX_REQUEST - len, 0);
        if (n <= 0) { if (len > 0) { send_error(fd, 400, 0, NULL); log_request("?", "(incomplete)", 400, 0); } return; }       /* timeout or close */
        len += (size_t)n;
    }
    req[len] = '\0';
    if (!has_header_end(req, len)) { send_error(fd, 431, 0, NULL); log_request("?", "(too large)", 431, 0); return; }
    char method[16], target[2048], version[16];
    if (sscanf(req, "%15s %2047s %15s", method, target, version) != 3 || strncmp(version, "HTTP/1.", 7) != 0) { send_error(fd, 400, 0, NULL); log_request("?", "(malformed)", 400, 0); return; }
    int head = strcmp(method, "HEAD") == 0;
    if (!head && strcmp(method, "GET") != 0) { send_error(fd, 405, 0, "Allow: GET, HEAD\r\n"); log_request(method, target, 405, 0); return; }

    char path[2048];
    if (url_decode(target, path, sizeof path) != 0 || !path_is_safe(path)) { send_error(fd, 400, head, NULL); log_request(method, target, 400, 0); return; }
    if (strcmp(path, "/") == 0) strcpy(path, "/index.html");
    char full[PATH_MAX + 2100], real[PATH_MAX];
    if (snprintf(full, sizeof full, "%s%s", docroot, path) >= (int)sizeof full) { send_error(fd, 400, head, NULL); log_request(method, target, 400, 0); return; }
    if (!realpath(full, real)) { send_error(fd, errno == EACCES ? 403 : 404, head, NULL); log_request(method, target, errno == EACCES ? 403 : 404, 0); return; }
    size_t rl = strlen(docroot);
    if (strncmp(real, docroot, rl) != 0 || (real[rl] != '/' && real[rl] != '\0')) { send_error(fd, 403, head, NULL); log_request(method, target, 403, 0); return; }   /* symlink escape */
    int file = open(real, O_RDONLY | O_NOFOLLOW);
    struct stat st;
    if (file < 0 || fstat(file, &st) != 0 || !S_ISREG(st.st_mode)) { if (file >= 0) close(file); send_error(fd, 403, head, NULL); log_request(method, target, 403, 0); return; }
    char hdr[512];
    int hl = snprintf(hdr, sizeof hdr, "HTTP/1.0 200 OK\r\nContent-Type: %s\r\nContent-Length: %lld\r\nConnection: close\r\nServer: edu-httpd\r\n\r\n", mime_for(real), (long long)st.st_size);
    long sent = 0;
    if (send_all(fd, hdr, (size_t)hl) == 0 && !head) {
        char buf[16384]; ssize_t r;
        while ((r = read(file, buf, sizeof buf)) > 0) { if (send_all(fd, buf, (size_t)r) != 0) break; sent += r; }
    }
    close(file);
    log_request(method, target, 200, head ? 0 : sent);
}

static void *connection_thread(void *arg)
{
    int fd = (int)(intptr_t)arg;
    struct timeval tv = {5, 0};
    setsockopt(fd, SOL_SOCKET, SO_RCVTIMEO, &tv, sizeof tv);                          /* slow-loris protection */
    handle(fd);
    shutdown(fd, SHUT_RDWR); close(fd);
    sem_post(&slots);
    return NULL;
}

int main(int argc, char *argv[])
{
    int port = 8080, opt; const char *root = "./www";
    while ((opt = getopt(argc, argv, "p:d:")) != -1) { if (opt == 'p') port = atoi(optarg); else if (opt == 'd') root = optarg; else { fprintf(stderr, "usage: %s [-p port] [-d docroot]\n", argv[0]); return 2; } }
    if (port < 0 || port > 65535) { fprintf(stderr, "bad port\n"); return 2; }
    if (!realpath(root, docroot)) { fprintf(stderr, "docroot %s: %s\n", root, strerror(errno)); return 1; }
    signal(SIGPIPE, SIG_IGN);
    struct sigaction sa; memset(&sa, 0, sizeof sa);
    sa.sa_handler = on_signal; sigemptyset(&sa.sa_mask); sa.sa_flags = 0;           /* no SA_RESTART: accept() must return EINTR so the loop can see stop_flag */
    sigaction(SIGINT, &sa, NULL); sigaction(SIGTERM, &sa, NULL);
    sem_init(&slots, 0, MAX_CONNECTIONS);
    int lfd = socket(AF_INET, SOCK_STREAM, 0);
    if (lfd < 0) { perror("socket"); return 1; }
    int yes = 1; setsockopt(lfd, SOL_SOCKET, SO_REUSEADDR, &yes, sizeof yes);
    struct sockaddr_in a = {0}; a.sin_family = AF_INET; a.sin_port = htons((uint16_t)port); a.sin_addr.s_addr = htonl(INADDR_LOOPBACK);
    if (bind(lfd, (struct sockaddr *)&a, sizeof a) != 0) { perror("bind"); return 1; }
    if (listen(lfd, 32) != 0) { perror("listen"); return 1; }
    socklen_t al = sizeof a; getsockname(lfd, (struct sockaddr *)&a, &al);
    printf("serving %s on http://127.0.0.1:%d/\n", docroot, ntohs(a.sin_port)); fflush(stdout);
    while (!stop_flag) {
        int cfd = accept(lfd, NULL, NULL);
        if (cfd < 0) { if (errno == EINTR) continue; perror("accept"); break; }
        sem_wait(&slots);                                                               /* at most 16 concurrent connections */
        pthread_t t; pthread_attr_t at; pthread_attr_init(&at); pthread_attr_setdetachstate(&at, PTHREAD_CREATE_DETACHED);
        if (pthread_create(&t, &at, connection_thread, (void *)(intptr_t)cfd) != 0) { close(cfd); sem_post(&slots); }
        pthread_attr_destroy(&at);
    }
    close(lfd);
    puts("server stopped");
    return 0;
}
