/*
 * Module 24: Advanced File and System Operations     (C17 + POSIX.1-2008)
 * PLATFORM: Linux / macOS / WSL. NOT available on plain Windows MinGW.
 * Build: gcc -std=c17 -D_POSIX_C_SOURCE=200809L -Wall -Wextra -Wpedantic advanced_file_and_system_operations.c -o sysops
 * Uses a private temporary directory that is removed at the end.
 */
#define _POSIX_C_SOURCE 200809L
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <errno.h>
#include <fcntl.h>
#include <unistd.h>
#include <dirent.h>
#include <sys/stat.h>
#include <sys/types.h>
#include <limits.h>

extern char **environ;

static void die(const char *what) { perror(what); exit(EXIT_FAILURE); }

static void demo_fd_io(const char *dir)
{
    printf("=== file descriptors: open, write, lseek, read, close ===\n");
    char path[PATH_MAX + 32]; snprintf(path, sizeof path, "%s/data.txt", dir);
    int fd = open(path, O_CREAT | O_WRONLY | O_TRUNC, 0640);    /* mode is masked by the umask */
    if (fd < 0) die("open");
    const char msg[] = "POSIX file I/O: 0123456789\n";
    ssize_t w = write(fd, msg, sizeof msg - 1);                 /* may write FEWER bytes than asked: check! */
    if (w != (ssize_t)(sizeof msg - 1)) die("write");
    if (close(fd) != 0) die("close");
    printf("fd for stdin/stdout/stderr are %d/%d/%d; a new file got fd >= 3; wrote %zd bytes\n", STDIN_FILENO, STDOUT_FILENO, STDERR_FILENO, w);

    fd = open(path, O_RDONLY);
    if (fd < 0) die("open");
    char buf[16]; ssize_t n;
    off_t pos = lseek(fd, 16, SEEK_SET);                        /* jump to byte 16 */
    n = read(fd, buf, 10);                                      /* read() returns bytes read, 0 at EOF, -1 on error */
    if (n < 0) die("read");
    buf[n] = '\0';
    printf("lseek to %lld, read %zd bytes: \"%s\"\n", (long long)pos, n, buf);
    off_t end = lseek(fd, 0, SEEK_END);
    printf("file size via lseek(SEEK_END) = %lld bytes; read at EOF returns %zd\n", (long long)end, read(fd, buf, 1));
    close(fd);
    printf("FILE* (stdio) vs fd: FILE* adds user-space buffering and formatting; fd is the raw kernel handle (fdopen/fileno convert between them).\n");
}

static void demo_metadata_permissions(const char *dir)
{
    printf("\n=== metadata and permissions ===\n");
    char path[PATH_MAX + 32]; snprintf(path, sizeof path, "%s/data.txt", dir);
    struct stat st;
    if (stat(path, &st) != 0) die("stat");
    printf("size=%lld regular=%d directory=%d permission bits=%04o links=%lu\n", (long long)st.st_size, S_ISREG(st.st_mode) != 0, S_ISDIR(st.st_mode) != 0, (unsigned)(st.st_mode & 07777), (unsigned long)st.st_nlink);
    if (chmod(path, 0600) != 0) die("chmod");
    stat(path, &st);
    printf("after chmod 0600: %04o; owner can read: %s; access(W_OK)=%d\n", (unsigned)(st.st_mode & 07777), (st.st_mode & S_IRUSR) ? "yes" : "no", access(path, W_OK));
    printf("permission bits: r=4 w=2 x=1 for user/group/other (0640 = rw-r-----); umask clears bits at creation.\n");
}

static void demo_directories(const char *dir)
{
    printf("\n=== directory operations ===\n");
    char sub[PATH_MAX + 32], f1[PATH_MAX + 64];
    snprintf(sub, sizeof sub, "%s/sub", dir);
    if (mkdir(sub, 0755) != 0) die("mkdir");
    for (int i = 0; i < 3; i++) { snprintf(f1, sizeof f1, "%s/file%d.txt", sub, i); int fd = open(f1, O_CREAT | O_WRONLY, 0644); if (fd >= 0) close(fd); }
    DIR *d = opendir(sub);
    if (!d) die("opendir");
    char names[8][NAME_MAX + 1]; int count = 0; struct dirent *e;
    while ((e = readdir(d)) != NULL) {
        if (strcmp(e->d_name, ".") == 0 || strcmp(e->d_name, "..") == 0) continue;
        if (count < 8) snprintf(names[count++], sizeof names[0], "%s", e->d_name);
    }
    closedir(d);
    for (int i = 0; i < count; i++) for (int j = i + 1; j < count; j++) if (strcmp(names[i], names[j]) > 0) { char t[NAME_MAX + 1]; strcpy(t, names[i]); strcpy(names[i], names[j]); strcpy(names[j], t); }   /* readdir order is unspecified: sort for stable output */
    printf("entries in sub/ (sorted): ");
    for (int i = 0; i < count; i++) printf("%s ", names[i]);
    printf("\n");
    for (int i = 0; i < 3; i++) { snprintf(f1, sizeof f1, "%s/file%d.txt", sub, i); unlink(f1); }
    printf("rmdir on now-empty dir: %s\n", rmdir(sub) == 0 ? "ok" : strerror(errno));
}

static void demo_errors(void)
{
    printf("\n=== errno, perror, strerror ===\n");
    int fd = open("/nonexistent/file", O_RDONLY);
    int saved = errno;                                          /* errno is overwritten by the next library call: save it */
    printf("open failed: fd=%d errno=%d (ENOENT=%d) strerror: %s\n", fd, saved, ENOENT, strerror(saved));
    errno = 0;
    if (unlink("/nonexistent/file") != 0 && errno == ENOENT) printf("unlink failed with ENOENT as expected\n");
    printf("rules: check the return value FIRST, only then read errno; errno is thread-local; success does not reset it to 0.\n");
    fprintf(stderr, "(perror example goes to stderr) ");
    perror("open");
}

static void demo_process_environment(void)
{
    printf("\n=== system calls and process environment ===\n");
    printf("pid is positive: %d, parent pid is positive: %d (getpid/getppid are system calls)\n", getpid() > 0, getppid() > 0);
    if (setenv("COURSE_DEMO_VAR", "C-Complete-Course", 1) != 0) die("setenv");
    const char *v = getenv("COURSE_DEMO_VAR");
    printf("getenv(COURSE_DEMO_VAR) = %s\n", v ? v : "(unset)");
    unsetenv("COURSE_DEMO_VAR");
    printf("after unsetenv: %s; getenv(\"NO_SUCH_VARIABLE\") = %s\n", getenv("COURSE_DEMO_VAR") ? "still set" : "unset", getenv("NO_SUCH_VARIABLE") ? "set" : "NULL");
    size_t count = 0; for (char **p = environ; *p; p++) count++;
    printf("environment has at least one variable: %s (environ is an array of \"NAME=value\" strings)\n", count > 0 ? "yes" : "no");
    char cwd[PATH_MAX];
    printf("getcwd works: %s\n", getcwd(cwd, sizeof cwd) ? "yes" : "no");
    printf("a system call = controlled entry into the kernel (open/read/write/fork/exec...); library functions like fopen/printf wrap them and add buffering.\n");
}

int main(void)
{
    char tmpl[] = "/tmp/c_course_m24_XXXXXX";
    char *dir = mkdtemp(tmpl);
    if (!dir) die("mkdtemp");
    demo_fd_io(dir);
    demo_metadata_permissions(dir);
    demo_directories(dir);
    demo_errors();
    demo_process_environment();
    char path[PATH_MAX + 32]; snprintf(path, sizeof path, "%s/data.txt", dir);
    unlink(path); rmdir(dir);                                   /* clean up */
    return 0;
}
