#ifndef BUFFER_H
#define BUFFER_H
#include <stddef.h>
/* Text buffer: an array of heap-allocated lines (without '\n'). All editing logic lives here so it can be tested without a terminal. */
typedef struct { char **lines; size_t count, cap; int dirty; } Buffer;

int    buf_init(Buffer *b);                                        /* starts with one empty line */
void   buf_free(Buffer *b);
int    buf_load(Buffer *b, const char *path);                      /* 0 ok, 1 file missing (buffer stays empty), -1 error */
int    buf_save(Buffer *b, const char *path);                      /* writes to path.tmp then renames; 0 ok */
int    buf_insert_char(Buffer *b, size_t row, size_t col, int c);  /* col <= line length */
int    buf_delete_char(Buffer *b, size_t row, size_t col);         /* deletes the character AT col (joins lines at end of line) */
int    buf_split_line(Buffer *b, size_t row, size_t col);          /* Enter key */
int    buf_insert_line(Buffer *b, size_t at, const char *text);
int    buf_delete_line(Buffer *b, size_t row);
int    buf_replace_line(Buffer *b, size_t row, const char *text);
size_t buf_line_len(const Buffer *b, size_t row);
int    buf_find(const Buffer *b, const char *needle, size_t from_row, size_t from_col, size_t *row, size_t *col);   /* 0 if found */
#endif
