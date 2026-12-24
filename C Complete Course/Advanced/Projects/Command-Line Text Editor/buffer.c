#include "buffer.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

static char *dup_str(const char *s, size_t n) { char *p = malloc(n + 1); if (p) { memcpy(p, s, n); p[n] = '\0'; } return p; }
static int ensure(Buffer *b, size_t want)
{
    if (want <= b->cap) return 0;
    size_t nc = b->cap ? b->cap * 2 : 16; while (nc < want) nc *= 2;
    char **t = realloc(b->lines, nc * sizeof *t); if (!t) return -1;
    b->lines = t; b->cap = nc; return 0;
}
int buf_init(Buffer *b) { memset(b, 0, sizeof *b); if (ensure(b, 1)) return -1; b->lines[0] = dup_str("", 0); if (!b->lines[0]) return -1; b->count = 1; return 0; }
void buf_free(Buffer *b) { for (size_t i = 0; i < b->count; i++) free(b->lines[i]); free(b->lines); memset(b, 0, sizeof *b); }
size_t buf_line_len(const Buffer *b, size_t row) { return row < b->count ? strlen(b->lines[row]) : 0; }

int buf_load(Buffer *b, const char *path)
{
    FILE *fp = fopen(path, "rb"); if (!fp) return 1;
    for (size_t i = 0; i < b->count; i++) free(b->lines[i]);
    b->count = 0;
    char *line = NULL; size_t cap = 0, len = 0; int c, rc = 0;
    for (;;) {
        c = fgetc(fp);
        if (c == '\n' || c == EOF) {
            if (c == EOF && len == 0 && b->count > 0) break;                       /* no empty phantom line after a final newline */
            if (ensure(b, b->count + 1)) { rc = -1; break; }
            if (len > 0 && line[len - 1] == '\r') len--;                           /* tolerate CRLF files */
            char *copy = dup_str(line ? line : "", len); if (!copy) { rc = -1; break; }
            b->lines[b->count++] = copy; len = 0;
            if (c == EOF) break;
        } else {
            if (len + 2 > cap) { cap = cap ? cap * 2 : 128; char *t = realloc(line, cap); if (!t) { rc = -1; break; } line = t; }
            line[len++] = (char)c;
        }
    }
    free(line); fclose(fp);
    if (b->count == 0 && rc == 0) { if (ensure(b, 1) == 0) { b->lines[0] = dup_str("", 0); b->count = b->lines[0] ? 1 : 0; } }
    b->dirty = 0;
    return b->count ? rc : -1;
}
int buf_save(Buffer *b, const char *path)
{
    char *tmp = malloc(strlen(path) + 6); if (!tmp) return -1;
    sprintf(tmp, "%s.tmp", path);
    FILE *fp = fopen(tmp, "wb"); if (!fp) { free(tmp); return -1; }
    int ok = 1;
    for (size_t i = 0; i < b->count && ok; i++) ok = fputs(b->lines[i], fp) >= 0 && fputc('\n', fp) != EOF;
    if (fclose(fp) != 0) ok = 0;
    if (ok) { remove(path); ok = rename(tmp, path) == 0; } else remove(tmp);      /* remove() first: rename over an existing file is not portable */
    free(tmp);
    if (ok) b->dirty = 0;
    return ok ? 0 : -1;
}
int buf_insert_char(Buffer *b, size_t row, size_t col, int c)
{
    if (row >= b->count) return -1;
    size_t n = strlen(b->lines[row]); if (col > n) col = n;
    char *t = realloc(b->lines[row], n + 2); if (!t) return -1;
    memmove(t + col + 1, t + col, n - col + 1); t[col] = (char)c;
    b->lines[row] = t; b->dirty = 1; return 0;
}
int buf_delete_line(Buffer *b, size_t row)
{
    if (row >= b->count) return -1;
    free(b->lines[row]);
    memmove(&b->lines[row], &b->lines[row + 1], (b->count - row - 1) * sizeof *b->lines); b->count--;
    if (b->count == 0) { b->lines[0] = dup_str("", 0); if (!b->lines[0]) return -1; b->count = 1; }
    b->dirty = 1; return 0;
}
int buf_replace_line(Buffer *b, size_t row, const char *text)
{
    if (row >= b->count) return -1;
    char *copy = dup_str(text, strlen(text)); if (!copy) return -1;
    free(b->lines[row]); b->lines[row] = copy; b->dirty = 1; return 0;
}
int buf_delete_char(Buffer *b, size_t row, size_t col)
{
    if (row >= b->count) return -1;
    size_t n = strlen(b->lines[row]);
    if (col < n) { memmove(b->lines[row] + col, b->lines[row] + col + 1, n - col); b->dirty = 1; return 0; }
    if (row + 1 >= b->count) return 0;                                              /* end of buffer: nothing to do */
    size_t m = strlen(b->lines[row + 1]);                                            /* join the next line onto this one */
    char *t = realloc(b->lines[row], n + m + 1); if (!t) return -1;
    memcpy(t + n, b->lines[row + 1], m + 1); b->lines[row] = t;
    return buf_delete_line(b, row + 1);
}
int buf_insert_line(Buffer *b, size_t at, const char *text)
{
    if (at > b->count || ensure(b, b->count + 1)) return -1;
    char *copy = dup_str(text, strlen(text)); if (!copy) return -1;
    memmove(&b->lines[at + 1], &b->lines[at], (b->count - at) * sizeof *b->lines);
    b->lines[at] = copy; b->count++; b->dirty = 1; return 0;
}
int buf_split_line(Buffer *b, size_t row, size_t col)
{
    if (row >= b->count) return -1;
    size_t n = strlen(b->lines[row]); if (col > n) col = n;
    if (buf_insert_line(b, row + 1, b->lines[row] + col) != 0) return -1;
    b->lines[row][col] = '\0'; b->dirty = 1; return 0;
}
int buf_find(const Buffer *b, const char *needle, size_t from_row, size_t from_col, size_t *row, size_t *col)
{
    if (!*needle) return -1;
    for (size_t pass = 0, r = from_row; pass <= b->count; pass++, r = (r + 1) % b->count) {      /* wraps around the buffer */
        const char *start = b->lines[r] + (pass == 0 ? (from_col <= strlen(b->lines[r]) ? from_col : strlen(b->lines[r])) : 0);
        const char *hit = strstr(start, needle);
        if (hit) { *row = r; *col = (size_t)(hit - b->lines[r]); return 0; }
    }
    return -1;
}
