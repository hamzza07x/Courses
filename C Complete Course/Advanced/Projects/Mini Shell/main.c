/* Mini Shell (POSIX: Linux/macOS/WSL). Pipes, redirection, background jobs, builtins cd/pwd/exit/export, $VAR and $?. */
#define _POSIX_C_SOURCE 200809L
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <errno.h>
#include <fcntl.h>
#include <signal.h>
#include <unistd.h>
#include <sys/wait.h>
#include "parser.h"

static int last_status = 0;

static int builtin(Command *c, int *handled)
{
    *handled = 1;
    if (strcmp(c->argv[0], "exit") == 0) { int code = c->argc > 1 ? atoi(c->argv[1]) : last_status; exit(code); }
    if (strcmp(c->argv[0], "cd") == 0) {
        const char *dir = c->argc > 1 ? c->argv[1] : getenv("HOME");
        if (!dir || chdir(dir) != 0) { fprintf(stderr, "cd: %s: %s\n", dir ? dir : "(no HOME)", strerror(errno)); return 1; }
        return 0;
    }
    if (strcmp(c->argv[0], "pwd") == 0) { char buf[4096]; if (getcwd(buf, sizeof buf)) puts(buf); return 0; }
    if (strcmp(c->argv[0], "export") == 0) {
        for (int i = 1; i < c->argc; i++) { char *eq = strchr(c->argv[i], '='); if (eq) { *eq = '\0'; setenv(c->argv[i], eq + 1, 1); *eq = '='; } }
        return 0;
    }
    *handled = 0; return 0;
}

static void child_setup(Command *c, int in_fd, int out_fd)
{
    signal(SIGINT, SIG_DFL);                                       /* children must be interruptible */
    if (c->in_file) { int f = open(c->in_file, O_RDONLY); if (f < 0) { fprintf(stderr, "%s: %s\n", c->in_file, strerror(errno)); _exit(1); } dup2(f, STDIN_FILENO); close(f); }
    else if (in_fd != STDIN_FILENO) { dup2(in_fd, STDIN_FILENO); }
    if (c->out_file) { int f = open(c->out_file, O_WRONLY | O_CREAT | (c->append ? O_APPEND : O_TRUNC), 0644); if (f < 0) { fprintf(stderr, "%s: %s\n", c->out_file, strerror(errno)); _exit(1); } dup2(f, STDOUT_FILENO); close(f); }
    else if (out_fd != STDOUT_FILENO) { dup2(out_fd, STDOUT_FILENO); }
}

static int run_pipeline(Pipeline *p)
{
    if (p->ncmds == 1) { int handled; int st = builtin(&p->cmds[0], &handled); if (handled) return st; }   /* builtins run in the shell itself */
    pid_t pids[MAX_CMDS]; int prev_read = STDIN_FILENO;
    for (int i = 0; i < p->ncmds; i++) {
        int fds[2] = {-1, -1};
        if (i + 1 < p->ncmds && pipe(fds) != 0) { perror("pipe"); return 1; }
        fflush(stdout);
        pid_t pid = fork();
        if (pid < 0) { perror("fork"); return 1; }
        if (pid == 0) {
            if (fds[0] >= 0) close(fds[0]);                         /* child does not read its own pipe */
            child_setup(&p->cmds[i], prev_read, fds[1] >= 0 ? fds[1] : STDOUT_FILENO);
            if (prev_read != STDIN_FILENO) close(prev_read);
            if (fds[1] >= 0) close(fds[1]);
            int handled; int st = builtin(&p->cmds[i], &handled);   /* e.g. "pwd | cat" */
            if (handled) _exit(st);
            execvp(p->cmds[i].argv[0], p->cmds[i].argv);
            fprintf(stderr, "%s: %s\n", p->cmds[i].argv[0], errno == ENOENT ? "command not found" : strerror(errno));
            _exit(127);
        }
        pids[i] = pid;
        if (prev_read != STDIN_FILENO) close(prev_read);            /* parent closes used ends so EOF propagates */
        if (fds[1] >= 0) close(fds[1]);
        prev_read = fds[0] >= 0 ? fds[0] : STDIN_FILENO;
    }
    if (p->background) { printf("[started pid %d]\n", (int)pids[p->ncmds - 1]); return 0; }
    int status = 0;
    for (int i = 0; i < p->ncmds; i++) {
        int st; while (waitpid(pids[i], &st, 0) < 0 && errno == EINTR) { }
        if (i == p->ncmds - 1) status = WIFEXITED(st) ? WEXITSTATUS(st) : 128 + WTERMSIG(st);
    }
    return status;
}

static void reap_background(void)
{
    int st; pid_t pid;
    while ((pid = waitpid(-1, &st, WNOHANG)) > 0) printf("[done pid %d status %d]\n", (int)pid, WIFEXITED(st) ? WEXITSTATUS(st) : 128 + WTERMSIG(st));
}

int main(void)
{
    char line[4096], err[128];
    int interactive = isatty(STDIN_FILENO);
    signal(SIGINT, SIG_IGN);                                       /* Ctrl+C kills the foreground job, not the shell */
    for (;;) {
        reap_background();
        if (interactive) { printf("mini$ "); fflush(stdout); }
        if (!fgets(line, sizeof line, stdin)) break;
        if (strchr(line, '\n') == NULL && !feof(stdin)) { int ch; while ((ch = getchar()) != '\n' && ch != EOF) { } fprintf(stderr, "line too long\n"); last_status = 1; continue; }
        err[0] = '\0';
        Pipeline p; int rc = parse_line(line, last_status, &p, err, sizeof err);
        if (rc == 1) continue;
        if (rc < 0) { fprintf(stderr, "syntax error: %s\n", err); last_status = 2; continue; }
        last_status = run_pipeline(&p);
        pipeline_free(&p);
    }
    if (interactive) putchar('\n');
    reap_background();
    return last_status;
}
