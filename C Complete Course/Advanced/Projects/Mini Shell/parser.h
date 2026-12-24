#ifndef PARSER_H
#define PARSER_H
#include <stddef.h>

#define MAX_ARGS 64
#define MAX_CMDS 16

typedef struct {
    char *argv[MAX_ARGS + 1];     /* NULL-terminated, each element heap-allocated */
    int argc;
    char *in_file;                /* < file */
    char *out_file;               /* > file or >> file */
    int append;                   /* 1 for >> */
} Command;

typedef struct {
    Command cmds[MAX_CMDS];       /* pipeline stages separated by | */
    int ncmds;
    int background;               /* trailing & */
} Pipeline;

/* Parse one input line. Supports 'single' and "double" quotes, backslash escapes, $VAR and $? expansion,
 * redirections (< > >>), pipes and a trailing &. Returns 0 on success, 1 for an empty line, -1 on a syntax error
 * (message written to err). Caller must call pipeline_free() after success. */
int  parse_line(const char *line, int last_status, Pipeline *out, char *err, size_t err_size);
void pipeline_free(Pipeline *p);
#endif
