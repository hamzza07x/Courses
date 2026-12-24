/* kvdb command-line shell. Usage: ./database_engine_fundamentals [datafile]   (default: data.kvdb)
 * Commands:  SET key value... | GET key | DEL key | LIST | STATS | COMPACT | HELP | EXIT   (keys have no spaces; values are text) */
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include "kvdb.h"

static int cmp_str(const void *a, const void *b) { return strcmp(*(char *const *)a, *(char *const *)b); }
typedef struct { char **keys; size_t n, cap; } KeyList;
static void collect(const char *key, uint32_t len, void *ctx)
{
    KeyList *l = ctx; (void)len;
    if (l->n == l->cap) { l->cap = l->cap ? l->cap * 2 : 16; l->keys = realloc(l->keys, l->cap * sizeof *l->keys); if (!l->keys) exit(EXIT_FAILURE); }
    l->keys[l->n++] = (char *)key;
}
static char *trim(char *s) { while (isspace((unsigned char)*s)) s++; char *e = s + strlen(s); while (e > s && isspace((unsigned char)e[-1])) *--e = '\0'; return s; }

int main(int argc, char *argv[])
{
    const char *path = argc > 1 ? argv[1] : "data.kvdb";
    KvDb db; KvStatus st = kv_open(&db, path);
    if (st != KV_OK) { fprintf(stderr, "cannot open %s: %s\n", path, kv_status_str(st)); return 1; }
    printf("opened %s: %zu key(s), %llu bytes\n", path, db.live_keys, (unsigned long long)db.file_size);
    if (db.recovered_bytes_dropped) printf("recovery: dropped %u corrupt/torn byte(s) at the end of the log\n", db.recovered_bytes_dropped);
    char line[2048];
    while (fgets(line, sizeof line, stdin)) {
        char *cmd = trim(line); if (!*cmd) continue;
        char *rest = cmd; while (*rest && !isspace((unsigned char)*rest)) rest++;
        if (*rest) *rest++ = '\0';
        rest = trim(rest);
        for (char *c = cmd; *c; c++) *c = (char)toupper((unsigned char)*c);
        if (strcmp(cmd, "SET") == 0) {
            char *key = rest; char *val = key; while (*val && !isspace((unsigned char)*val)) val++;
            if (*val) { *val++ = '\0'; }
            val = trim(val);
            if (!*key || !*val) { puts("usage: SET key value"); continue; }
            st = kv_put(&db, key, val, strlen(val)); puts(st == KV_OK ? "OK" : kv_status_str(st));
        } else if (strcmp(cmd, "GET") == 0) {
            void *v; size_t n; st = kv_get(&db, rest, &v, &n);
            if (st == KV_OK) { printf("%.*s\n", (int)n, (char *)v); free(v); } else puts(st == KV_NOT_FOUND ? "(nil)" : kv_status_str(st));
        } else if (strcmp(cmd, "DEL") == 0) { st = kv_delete(&db, rest); puts(st == KV_OK ? "deleted" : st == KV_NOT_FOUND ? "(not found)" : kv_status_str(st)); }
        else if (strcmp(cmd, "LIST") == 0) {
            KeyList l = {NULL, 0, 0}; kv_foreach(&db, collect, &l); qsort(l.keys, l.n, sizeof *l.keys, cmp_str);
            for (size_t i = 0; i < l.n; i++) puts(l.keys[i]);
            printf("(%zu key%s)\n", l.n, l.n == 1 ? "" : "s"); free(l.keys);
        } else if (strcmp(cmd, "STATS") == 0) {
            printf("live keys: %zu | file size: %llu bytes | reclaimable garbage: ~%llu bytes\n", db.live_keys, (unsigned long long)db.file_size, (unsigned long long)db.garbage_bytes);
        } else if (strcmp(cmd, "COMPACT") == 0) { unsigned long long before = db.file_size; st = kv_compact(&db); if (st == KV_OK) printf("compacted: %llu -> %llu bytes\n", before, (unsigned long long)db.file_size); else puts(kv_status_str(st)); }
        else if (strcmp(cmd, "HELP") == 0) puts("SET key value | GET key | DEL key | LIST | STATS | COMPACT | EXIT");
        else if (strcmp(cmd, "EXIT") == 0 || strcmp(cmd, "QUIT") == 0) break;
        else puts("unknown command (try HELP)");
    }
    kv_close(&db);
    return 0;
}
