#include "parser.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

typedef enum { T_WORD, T_PIPE, T_IN, T_OUT, T_APPEND, T_BG, T_END } TokType;
typedef struct { TokType type; char *text; } Token;


/* Append src to a growing heap string. */
static int append(char **buf, size_t *len, size_t *cap, const char *src, size_t n)
{
    if (*len + n + 1 > *cap) {
        size_t nc = (*cap ? *cap * 2 : 32); while (nc < *len + n + 1) nc *= 2;
        char *t = realloc(*buf, nc); if (!t) return 0;
        *buf = t; *cap = nc;
    }
    memcpy(*buf + *len, src, n); *len += n; (*buf)[*len] = '\0';
    return 1;
}

static int expand_var(const char **pp, char **buf, size_t *len, size_t *cap, int last_status)
{
    const char *p = *pp + 1;                                   /* after '$' */
    char name[64]; size_t n = 0; const char *val;
    char status[16];
    if (*p == '?') { snprintf(status, sizeof status, "%d", last_status); *pp = p + 1; return append(buf, len, cap, status, strlen(status)); }
    while ((isalnum((unsigned char)*p) || *p == '_') && n < sizeof name - 1) name[n++] = *p++;
    if (n == 0) { *pp = *pp + 1; return append(buf, len, cap, "$", 1); }
    name[n] = '\0'; *pp = p;
    val = getenv(name);
    return val ? append(buf, len, cap, val, strlen(val)) : 1;
}

static int tokenize(const char *s, int last_status, Token *toks, int max, char *err, size_t es)
{
    int n = 0;
    while (*s) {
        while (isspace((unsigned char)*s)) s++;
        if (!*s) break;
        if (n >= max - 1) { snprintf(err, es, "too many tokens"); return -1; }
        if (*s == '|') { toks[n++] = (Token){T_PIPE, NULL}; s++; continue; }
        if (*s == '&') { toks[n++] = (Token){T_BG, NULL}; s++; continue; }
        if (*s == '<') { toks[n++] = (Token){T_IN, NULL}; s++; continue; }
        if (*s == '>') { if (s[1] == '>') { toks[n++] = (Token){T_APPEND, NULL}; s += 2; } else { toks[n++] = (Token){T_OUT, NULL}; s++; } continue; }
        char *word = NULL; size_t len = 0, cap = 0; int ok = 1;
        if (!append(&word, &len, &cap, "", 0)) return -1;
        while (*s && !isspace((unsigned char)*s) && !strchr("|&<>", *s) && ok) {
            if (*s == '\'') {                                  /* single quotes: everything literal */
                const char *e = strchr(s + 1, '\'');
                if (!e) { snprintf(err, es, "unterminated '"); ok = 0; break; }
                ok = append(&word, &len, &cap, s + 1, (size_t)(e - s - 1)); s = e + 1;
            } else if (*s == '"') {                            /* double quotes: $ expansion and \" allowed */
                s++;
                while (*s && *s != '"' && ok) {
                    if (*s == '\\' && (s[1] == '"' || s[1] == '\\' || s[1] == '$')) { ok = append(&word, &len, &cap, s + 1, 1); s += 2; }
                    else if (*s == '$') ok = expand_var(&s, &word, &len, &cap, last_status);
                    else { ok = append(&word, &len, &cap, s, 1); s++; }
                }
                if (*s != '"') { snprintf(err, es, "unterminated \""); ok = 0; break; }
                s++;
            } else if (*s == '\\' && s[1]) { ok = append(&word, &len, &cap, s + 1, 1); s += 2; }
            else if (*s == '$') ok = expand_var(&s, &word, &len, &cap, last_status);
            else { ok = append(&word, &len, &cap, s, 1); s++; }
        }
        if (!ok) { free(word); return -1; }
        toks[n++] = (Token){T_WORD, word};
    }
    toks[n++] = (Token){T_END, NULL};
    return n;
}

void pipeline_free(Pipeline *p)
{
    for (int i = 0; i < p->ncmds; i++) {
        for (int a = 0; a < p->cmds[i].argc; a++) free(p->cmds[i].argv[a]);
        free(p->cmds[i].in_file); free(p->cmds[i].out_file);
    }
    p->ncmds = 0;
}

int parse_line(const char *line, int last_status, Pipeline *out, char *err, size_t es)
{
    Token toks[256]; memset(out, 0, sizeof *out);
    int n = tokenize(line, last_status, toks, 256, err, es);
    if (n < 0) { if (!err[0]) snprintf(err, es, "out of memory"); return -1; }
    if (n == 1) return 1;                                      /* only T_END */
    Command *cur = &out->cmds[0]; out->ncmds = 1; int rc = 0;
    for (int i = 0; i < n && rc == 0; i++) {
        Token t = toks[i];
        switch (t.type) {
        case T_WORD:
            if (cur->argc >= MAX_ARGS) { snprintf(err, es, "too many arguments"); free(t.text); rc = -1; break; }
            cur->argv[cur->argc++] = t.text; break;
        case T_IN: case T_OUT: case T_APPEND:
            if (toks[i + 1].type != T_WORD) { snprintf(err, es, "missing file after redirection"); rc = -1; break; }
            if (t.type == T_IN) { free(cur->in_file); cur->in_file = toks[++i].text; }
            else { free(cur->out_file); cur->out_file = toks[++i].text; cur->append = (t.type == T_APPEND); }
            break;
        case T_PIPE:
            if (cur->argc == 0) { snprintf(err, es, "empty command before |"); rc = -1; break; }
            if (out->ncmds == MAX_CMDS) { snprintf(err, es, "pipeline too long"); rc = -1; break; }
            cur = &out->cmds[out->ncmds++]; break;
        case T_BG:
            if (toks[i + 1].type != T_END) { snprintf(err, es, "& must be last"); rc = -1; break; }
            out->background = 1; break;
        case T_END: break;
        }
    }
    for (int i = 0; i < n; i++) if (toks[i].type == T_WORD) { int owned = 0; for (int c = 0; c < out->ncmds && !owned; c++) { for (int a = 0; a < out->cmds[c].argc; a++) if (out->cmds[c].argv[a] == toks[i].text) owned = 1; if (out->cmds[c].in_file == toks[i].text || out->cmds[c].out_file == toks[i].text) owned = 1; } if (!owned) free(toks[i].text); }
    if (rc == 0 && out->cmds[out->ncmds - 1].argc == 0) { snprintf(err, es, "empty command"); rc = -1; }
    if (rc != 0) pipeline_free(out);
    return rc;
}
