/*
 * Module 25: Operating System Concepts with C        (C17 + POSIX.1-2008)
 * PLATFORM: Linux / macOS / WSL only (fork, exec, pipes, FIFOs, signals, POSIX shm, POSIX threads).
 * Build: gcc -std=c17 -D_POSIX_C_SOURCE=200809L -Wall -Wextra -Wpedantic operating_system_concepts_with_c.c -o os_demo -pthread
 * Output is made deterministic by waiting/joining; run order of concurrent parts is controlled.
 */
#define _POSIX_C_SOURCE 200809L
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <errno.h>
#include <fcntl.h>
#include <signal.h>
#include <unistd.h>
#include <pthread.h>
#include <semaphore.h>
#include <stdatomic.h>
#include <sys/mman.h>
#include <sys/stat.h>
#include <sys/wait.h>

static void die(const char *w) { perror(w); exit(EXIT_FAILURE); }
static void write_or_exit(int fd, const char *s)                 /* child-side helper: a failed write is an error, never ignore it */
{
    size_t n = strlen(s);
    if (write(fd, s, n) != (ssize_t)n) _exit(1);
}

/* ---------- processes: fork, exec, wait, exit codes ------------------------- */
static void demo_processes(void)
{
    printf("=== processes: fork, exec, wait, waitpid, exit codes ===\n"); fflush(stdout);   /* flush BEFORE fork: otherwise the buffer is duplicated */
    pid_t pid = fork();
    if (pid < 0) die("fork");
    if (pid == 0) _exit(42);                                    /* child: _exit avoids flushing the parent's copied stdio buffers */
    int status;
    if (waitpid(pid, &status, 0) < 0) die("waitpid");
    printf("child exited normally=%d with code %d\n", WIFEXITED(status) != 0, WEXITSTATUS(status));

    pid = fork();
    if (pid == 0) { execlp("echo", "echo", "hello from exec()", (char *)NULL); _exit(127); }   /* replaces the child's program; only returns on error */
    fflush(stdout);
    waitpid(pid, &status, 0);
    printf("exec'ed echo finished with code %d (127 would mean exec failed)\n", WEXITSTATUS(status));

    pid = fork();
    if (pid == 0) { raise(SIGTERM); _exit(0); }                 /* child killed by a signal */
    waitpid(pid, &status, 0);
    printf("signal-terminated child: WIFSIGNALED=%d signal=%d (SIGTERM=%d)\n", WIFSIGNALED(status) != 0, WTERMSIG(status), SIGTERM);
    printf("zombie = terminated child not yet wait()ed; orphan = child whose parent died (adopted by init). Always wait for children.\n");
}

/* ---------- IPC: pipe, FIFO, shared memory ----------------------------------- */
static void demo_pipe_fifo_shm(void)
{
    printf("\n=== IPC: pipe, named pipe (FIFO), shared memory ===\n"); fflush(stdout);
    int fd[2];
    if (pipe(fd) != 0) die("pipe");
    pid_t pid = fork();
    if (pid == 0) { close(fd[0]); const char *m = "message through an anonymous pipe"; write_or_exit(fd[1], m); close(fd[1]); _exit(0); }
    close(fd[1]);
    char buf[64]; ssize_t n = read(fd[0], buf, sizeof buf - 1); if (n < 0) die("read"); buf[n] = '\0';
    close(fd[0]); waitpid(pid, NULL, 0);
    printf("parent read from pipe: \"%s\"\n", buf);

    char fifo[] = "/tmp/c_course_m25_fifo"; unlink(fifo);
    if (mkfifo(fifo, 0600) != 0) die("mkfifo");
    pid = fork();
    if (pid == 0) { int w = open(fifo, O_WRONLY); const char *m = "hello over a FIFO"; write_or_exit(w, m); close(w); _exit(0); }
    int r = open(fifo, O_RDONLY);                               /* blocks until a writer opens */
    n = read(r, buf, sizeof buf - 1); if (n < 0) die("read"); buf[n] = '\0';
    close(r); waitpid(pid, NULL, 0); unlink(fifo);
    printf("named pipe (a file system entry usable by unrelated processes): \"%s\"\n", buf);

    int *shared = mmap(NULL, sizeof *shared, PROT_READ | PROT_WRITE, MAP_SHARED | MAP_ANONYMOUS, -1, 0);   /* anonymous shared mapping inherited by fork */
    if (shared == MAP_FAILED) die("mmap");
    *shared = 1;
    pid = fork();
    if (pid == 0) { *shared = 4242; _exit(0); }
    waitpid(pid, NULL, 0);
    printf("shared memory: child wrote 4242, parent sees %d (no copying, but YOU must synchronize access)\n", *shared);
    munmap(shared, sizeof *shared);

    const char *name = "/c_course_m25_shm";
    int sfd = shm_open(name, O_CREAT | O_RDWR, 0600);
    if (sfd < 0) { printf("POSIX shm_open (named shared memory) unavailable here: %s\n", strerror(errno)); }
    else {
        if (ftruncate(sfd, 64) != 0) die("ftruncate");
        char *region = mmap(NULL, 64, PROT_READ | PROT_WRITE, MAP_SHARED, sfd, 0);
        if (region == MAP_FAILED) die("mmap");
        strcpy(region, "named POSIX shared memory");
        printf("shm_open + mmap: \"%s\" (other processes can shm_open the same name)\n", region);
        munmap(region, 64); close(sfd); shm_unlink(name);
    }
    printf("message queues: POSIX mq_open/mq_send/mq_receive (link with -lrt on older glibc) and System V msgget exist for typed, buffered messages; pipes/sockets are more common today.\n");
}

/* ---------- signals ---------------------------------------------------------- */
static volatile sig_atomic_t got_signal = 0;
static void on_usr1(int sig) { got_signal = sig; }               /* handlers must only do async-signal-safe things */

static void demo_signals(void)
{
    printf("\n=== signals and signal handling ===\n");
    struct sigaction sa; memset(&sa, 0, sizeof sa);
    sa.sa_handler = on_usr1; sigemptyset(&sa.sa_mask);
    if (sigaction(SIGUSR1, &sa, NULL) != 0) die("sigaction");   /* sigaction is preferred over signal(): portable semantics */
    kill(getpid(), SIGUSR1);
    printf("handler ran for signal %d (SIGUSR1=%d); flag is volatile sig_atomic_t\n", (int)got_signal, SIGUSR1);
    sigset_t block, old; sigemptyset(&block); sigaddset(&block, SIGUSR1);
    sigprocmask(SIG_BLOCK, &block, &old); got_signal = 0;
    kill(getpid(), SIGUSR1);
    sigset_t pending; sigpending(&pending);
    printf("while blocked the signal is pending: %d, handler not run yet: %d\n", sigismember(&pending, SIGUSR1) == 1, got_signal == 0);
    sigprocmask(SIG_SETMASK, &old, NULL);
    printf("after unblocking, handler ran: %d. SIGKILL and SIGSTOP can't be caught.\n", got_signal == SIGUSR1);
}

/* ---------- threads: create, join, mutex, semaphore, condition variable ------ */
#define THREADS 4
#define ITER 100000
static long racy_counter = 0, safe_counter = 0;
static atomic_long atomic_counter = 0;
static pthread_mutex_t lock = PTHREAD_MUTEX_INITIALIZER;

static void *worker(void *arg)
{
    (void)arg;
    for (int i = 0; i < ITER; i++) {
        racy_counter++;                                          /* DATA RACE: read-modify-write is not atomic (undefined behavior) */
        pthread_mutex_lock(&lock); safe_counter++; pthread_mutex_unlock(&lock);
        atomic_fetch_add(&atomic_counter, 1);
    }
    return NULL;
}

static sem_t sem_ready;
static pthread_cond_t cv = PTHREAD_COND_INITIALIZER;
static pthread_mutex_t cv_lock = PTHREAD_MUTEX_INITIALIZER;
static int cond_flag = 0;
static void *semaphore_waiter(void *arg) { (void)arg; sem_wait(&sem_ready); return (void *)(size_t)1; }
static void *cond_waiter(void *arg)
{
    (void)arg;
    pthread_mutex_lock(&cv_lock);
    while (!cond_flag) pthread_cond_wait(&cv, &cv_lock);        /* ALWAYS loop: spurious wakeups are allowed */
    pthread_mutex_unlock(&cv_lock);
    return (void *)(size_t)2;
}
static pthread_mutex_t A = PTHREAD_MUTEX_INITIALIZER, B = PTHREAD_MUTEX_INITIALIZER;

static void demo_threads(void)
{
    printf("\n=== threads, race conditions, mutexes, semaphores, condition variables ===\n");
    pthread_t t[THREADS];
    for (int i = 0; i < THREADS; i++) if (pthread_create(&t[i], NULL, worker, NULL) != 0) die("pthread_create");
    for (int i = 0; i < THREADS; i++) pthread_join(t[i], NULL);
    long expected = (long)THREADS * ITER;
    printf("expected %ld | mutex-protected %ld | atomic %ld | racy <= expected: %s (racy value varies per run: lost updates)\n", expected, safe_counter, (long)atomic_counter, racy_counter <= expected ? "yes" : "no");

    pthread_t s; void *ret;
    sem_init(&sem_ready, 0, 0);
    pthread_create(&s, NULL, semaphore_waiter, NULL);
    sem_post(&sem_ready);                                        /* wakes the waiter */
    pthread_join(s, &ret); sem_destroy(&sem_ready);
    printf("semaphore: waiter was released by sem_post and returned %zu\n", (size_t)ret);

    pthread_t c;
    pthread_create(&c, NULL, cond_waiter, NULL);
    pthread_mutex_lock(&cv_lock); cond_flag = 1; pthread_cond_signal(&cv); pthread_mutex_unlock(&cv_lock);
    pthread_join(c, &ret);
    printf("condition variable: waiter woke after the flag was set and returned %zu\n", (size_t)ret);

    pthread_mutex_lock(&A);
    int got_b = pthread_mutex_trylock(&B);                       /* 0 = acquired */
    printf("deadlock illustration: holding A then trylock(B) = %d (acquired); if another thread held B and wanted A, both would wait forever.\n", got_b);
    if (got_b == 0) pthread_mutex_unlock(&B);
    pthread_mutex_unlock(&A);
    printf("prevent deadlock: acquire locks in one global order, hold few locks, use timeouts/trylock, avoid calling unknown code under a lock.\n");
}

int main(void)
{
    printf("Introduction: system programming means using OS services directly (processes, files, signals, threads) instead of only the C library.\n\n");
    demo_processes();
    demo_pipe_fifo_shm();
    demo_signals();
    demo_threads();
    return 0;
}
