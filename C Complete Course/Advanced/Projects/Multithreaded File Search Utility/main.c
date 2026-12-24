/* Multithreaded File Search Utility (POSIX: Linux/macOS/WSL).
 * Usage: ./multithreaded_file_search_utility [-t threads] [-i] [-n] PATTERN DIRECTORY
 *   -t N  worker threads (default 4)   -i  case-insensitive   -n  show line numbers
 * Design: the main thread walks the directory tree and pushes file paths into a bounded queue;
 * N workers pop paths, search each file line by line (skipping binary files) and store matches;
 * results are sorted by path and line so the output is deterministic regardless of thread timing. */
#define _POSIX_C_SOURCE 200809L
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <errno.h>
#include <dirent.h>
#include <pthread.h>
#include <sys/stat.h>
#include <unistd.h>

#define QCAP 64
#define MAX_PATH 4096

typedef struct { char *path; long line; char *text; } Match;

static char *queue[QCAP];
static int q_head, q_count, q_done;
static pthread_mutex_t q_mutex = PTHREAD_MUTEX_INITIALIZER;
static pthread_cond_t q_not_empty = PTHREAD_COND_INITIALIZER, q_not_full = PTHREAD_COND_INITIALIZER;

static Match *matches; static size_t n_matches, cap_matches;
static pthread_mutex_t m_mutex = PTHREAD_MUTEX_INITIALIZER;
static long files_scanned, files_skipped, bytes_scanned;

static const char *pattern; static int icase;

static void q_push(char *path)
{
    pthread_mutex_lock(&q_mutex);
    while (q_count == QCAP) pthread_cond_wait(&q_not_full, &q_mutex);
    queue[(q_head + q_count++) % QCAP] = path;
    pthread_cond_signal(&q_not_empty);
    pthread_mutex_unlock(&q_mutex);
}
static char *q_pop(void)                                        /* returns NULL when producers are done and the queue is empty */
{
    pthread_mutex_lock(&q_mutex);
    while (q_count == 0 && !q_done) pthread_cond_wait(&q_not_empty, &q_mutex);
    char *p = NULL;
    if (q_count > 0) { p = queue[q_head]; q_head = (q_head + 1) % QCAP; q_count--; pthread_cond_signal(&q_not_full); }
    pthread_mutex_unlock(&q_mutex);
    return p;
}
static void q_finish(void) { pthread_mutex_lock(&q_mutex); q_done = 1; pthread_cond_broadcast(&q_not_empty); pthread_mutex_unlock(&q_mutex); }

static const char *find_text(const char *hay, const char *needle)
{
    if (!icase) return strstr(hay, needle);
    size_t n = strlen(needle);
    for (; *hay; hay++) { size_t i = 0; while (i < n && hay[i] && tolower((unsigned char)hay[i]) == tolower((unsigned char)needle[i])) i++; if (i == n) return hay; }
    return NULL;
}
static void add_match(const char *path, long line, const char *text)
{
    pthread_mutex_lock(&m_mutex);
    if (n_matches == cap_matches) { cap_matches = cap_matches ? cap_matches * 2 : 64; Match *t = realloc(matches, cap_matches * sizeof *t); if (!t) { pthread_mutex_unlock(&m_mutex); return; } matches = t; }
    matches[n_matches].path = strdup(path); matches[n_matches].line = line;
    matches[n_matches].text = strdup(text); n_matches++;
    pthread_mutex_unlock(&m_mutex);
}

static int looks_binary(FILE *fp)                                 /* heuristic used by git and grep: a NUL or control byte in the first 8 KB */
{
    unsigned char probe[8192];
    size_t n = fread(probe, 1, sizeof probe, fp);
    for (size_t i = 0; i < n; i++) if (probe[i] < 9 && probe[i] != '\t') return 1;
    rewind(fp);
    return 0;
}

static void search_file(const char *path)
{
    FILE *fp = fopen(path, "rb");
    if (!fp) { pthread_mutex_lock(&m_mutex); files_skipped++; pthread_mutex_unlock(&m_mutex); return; }
    if (looks_binary(fp)) { fclose(fp); pthread_mutex_lock(&m_mutex); files_skipped++; pthread_mutex_unlock(&m_mutex); return; }
    char line[4096]; long ln = 0, bytes = 0;
    while (fgets(line, sizeof line, fp)) {                           /* a text file has no NUL bytes, so strlen-based handling is safe here */
        ln++; bytes += (long)strlen(line);
        line[strcspn(line, "\r\n")] = '\0';
        if (find_text(line, pattern)) add_match(path, ln, line);
    }
    fclose(fp);
    pthread_mutex_lock(&m_mutex); files_scanned++; bytes_scanned += bytes; pthread_mutex_unlock(&m_mutex);
}

static void *worker(void *arg)
{
    (void)arg;
    char *path;
    while ((path = q_pop()) != NULL) { search_file(path); free(path); }
    return NULL;
}

static void walk(const char *dir)
{
    DIR *d = opendir(dir);
    if (!d) { fprintf(stderr, "cannot open %s: %s\n", dir, strerror(errno)); return; }
    struct dirent *e;
    while ((e = readdir(d)) != NULL) {
        if (strcmp(e->d_name, ".") == 0 || strcmp(e->d_name, "..") == 0) continue;
        char full[MAX_PATH];
        if (snprintf(full, sizeof full, "%s/%s", dir, e->d_name) >= (int)sizeof full) continue;
        struct stat st;
        if (lstat(full, &st) != 0 || S_ISLNK(st.st_mode)) continue;        /* do not follow symlinks (avoids loops) */
        if (S_ISDIR(st.st_mode)) walk(full);
        else if (S_ISREG(st.st_mode)) { char *copy = strdup(full); if (copy) q_push(copy); }
    }
    closedir(d);
}

static int cmp_match(const void *a, const void *b)
{
    const Match *x = a, *y = b; int c = strcmp(x->path, y->path);
    return c ? c : (x->line > y->line) - (x->line < y->line);
}

int main(int argc, char *argv[])
{
    int threads = 4, show_line = 0, opt;
    while ((opt = getopt(argc, argv, "t:in")) != -1) {
        if (opt == 't') threads = atoi(optarg);
        else if (opt == 'i') icase = 1;
        else if (opt == 'n') show_line = 1;
        else { fprintf(stderr, "usage: %s [-t threads] [-i] [-n] PATTERN DIRECTORY\n", argv[0]); return 2; }
    }
    if (optind + 2 != argc || threads < 1 || threads > 64 || !*argv[optind]) { fprintf(stderr, "usage: %s [-t threads] [-i] [-n] PATTERN DIRECTORY\n", argv[0]); return 2; }
    pattern = argv[optind]; const char *root = argv[optind + 1];

    pthread_t tid[64];
    for (int i = 0; i < threads; i++) if (pthread_create(&tid[i], NULL, worker, NULL) != 0) { perror("pthread_create"); return 1; }
    walk(root);
    q_finish();
    for (int i = 0; i < threads; i++) pthread_join(tid[i], NULL);

    if (n_matches > 1) qsort(matches, n_matches, sizeof *matches, cmp_match);      /* qsort must not receive NULL */
    size_t root_len = strlen(root);
    for (size_t i = 0; i < n_matches; i++) {
        const char *shown = strncmp(matches[i].path, root, root_len) == 0 ? matches[i].path + root_len + (matches[i].path[root_len] == '/') : matches[i].path;
        if (show_line) printf("%s:%ld: %s\n", shown, matches[i].line, matches[i].text); else printf("%s: %s\n", shown, matches[i].text);
        free(matches[i].path); free(matches[i].text);
    }
    free(matches);
    printf("-- %zu match(es) in %ld file(s) scanned (%ld skipped as unreadable/binary), %ld bytes, %d thread(s)\n", n_matches, files_scanned, files_skipped, bytes_scanned, threads);
    return n_matches ? 0 : 1;
}
