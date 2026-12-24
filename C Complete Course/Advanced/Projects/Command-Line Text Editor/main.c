/* Command-Line Text Editor (POSIX terminals: Linux/macOS/WSL). Two modes over the same buffer code:
 *   ./command_line_text_editor FILE          full-screen editor (raw terminal mode, ANSI escape codes)
 *   ./command_line_text_editor --ex FILE     line-oriented "ex" mode (works over pipes: used for automated tests)
 *   ./command_line_text_editor --selftest    unit tests of the buffer without a terminal
 * Full-screen keys: arrows/Home/End/PgUp/PgDn move | printable keys insert | Enter splits | Backspace/Delete erase |
 *                   Ctrl-S save | Ctrl-F find next | Ctrl-Q quit (press twice if there are unsaved changes) */
#define _POSIX_C_SOURCE 200809L
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <errno.h>
#include <unistd.h>
#include <termios.h>
#include <sys/ioctl.h>
#include "buffer.h"

#define CTRL_KEY(k) ((k) & 0x1f)
enum { KEY_ARROW_UP = 1000, KEY_ARROW_DOWN, KEY_ARROW_LEFT, KEY_ARROW_RIGHT, KEY_HOME, KEY_END, KEY_PGUP, KEY_PGDN, KEY_DEL, KEY_BACKSPACE = 127 };

static struct termios orig_termios;
static int raw_enabled;
static void out_str(const char *s) { size_t n = strlen(s); if (write(STDOUT_FILENO, s, n) < 0) { /* terminal gone: nothing sensible to do */ } }
static void disable_raw(void) { if (raw_enabled) { tcsetattr(STDIN_FILENO, TCSAFLUSH, &orig_termios); raw_enabled = 0; } }
static int enable_raw(void)
{
    if (tcgetattr(STDIN_FILENO, &orig_termios) != 0) return -1;
    struct termios raw = orig_termios;
    raw.c_iflag &= ~(unsigned)(BRKINT | ICRNL | INPCK | ISTRIP | IXON);              /* IXON off so Ctrl-S/Q reach us */
    raw.c_oflag &= ~(unsigned)OPOST;
    raw.c_cflag |= CS8;
    raw.c_lflag &= ~(unsigned)(ECHO | ICANON | IEXTEN | ISIG);                       /* ISIG off: Ctrl-C does not kill us, we restore the terminal ourselves */
    raw.c_cc[VMIN] = 0; raw.c_cc[VTIME] = 1;                                         /* read() times out after 0.1 s */
    if (tcsetattr(STDIN_FILENO, TCSAFLUSH, &raw) != 0) return -1;
    raw_enabled = 1; atexit(disable_raw); return 0;
}
static int read_key(void)
{
    char c; ssize_t n;
    while ((n = read(STDIN_FILENO, &c, 1)) != 1) { if (n < 0 && errno != EAGAIN && errno != EINTR) return -1; }   /* n == 0: VTIME timeout, keep waiting */
    if (c != '\x1b') return (unsigned char)c;
    char seq[4];
    if (read(STDIN_FILENO, &seq[0], 1) != 1 || read(STDIN_FILENO, &seq[1], 1) != 1) return '\x1b';
    if (seq[0] == '[') {
        if (isdigit((unsigned char)seq[1])) {
            if (read(STDIN_FILENO, &seq[2], 1) != 1) return '\x1b';
            if (seq[2] == '~') switch (seq[1]) { case '1': case '7': return KEY_HOME; case '3': return KEY_DEL; case '4': case '8': return KEY_END; case '5': return KEY_PGUP; case '6': return KEY_PGDN; }
        } else switch (seq[1]) { case 'A': return KEY_ARROW_UP; case 'B': return KEY_ARROW_DOWN; case 'C': return KEY_ARROW_RIGHT; case 'D': return KEY_ARROW_LEFT; case 'H': return KEY_HOME; case 'F': return KEY_END; }
    } else if (seq[0] == 'O') switch (seq[1]) { case 'H': return KEY_HOME; case 'F': return KEY_END; }
    return '\x1b';
}

typedef struct { Buffer buf; size_t cx, cy, rowoff, rows, cols; const char *path; char status[160]; int quit_warn; } Editor;

static void window_size(Editor *e)
{
    struct winsize ws;
    if (ioctl(STDOUT_FILENO, TIOCGWINSZ, &ws) == 0 && ws.ws_col > 0) { e->rows = ws.ws_row > 2 ? ws.ws_row - 2 : 1; e->cols = ws.ws_col; } else { e->rows = 22; e->cols = 80; }
}
static void refresh(Editor *e)
{
    window_size(e);
    if (e->cy < e->rowoff) e->rowoff = e->cy;
    if (e->cy >= e->rowoff + e->rows) e->rowoff = e->cy - e->rows + 1;
    char *out = NULL; size_t len = 0, cap = 0;
#define APPEND(s, n) do { if (len + (n) + 1 > cap) { cap = (len + (n) + 1) * 2; char *t_ = realloc(out, cap); if (!t_) { free(out); return; } out = t_; } memcpy(out + len, (s), (n)); len += (n); } while (0)
    APPEND("\x1b[?25l\x1b[H", 9);                                                    /* hide cursor, go home */
    for (size_t y = 0; y < e->rows; y++) {
        size_t row = y + e->rowoff;
        if (row < e->buf.count) { size_t n = strlen(e->buf.lines[row]); if (n > e->cols) n = e->cols; APPEND(e->buf.lines[row], n); }
        else APPEND("~", 1);
        APPEND("\x1b[K\r\n", 5);                                                     /* clear to end of line */
    }
    char bar[160];
    int bl = snprintf(bar, sizeof bar, "\x1b[7m%.30s%s  line %zu/%zu col %zu\x1b[K\x1b[m\r\n", e->path, e->buf.dirty ? " [modified]" : "", e->cy + 1, e->buf.count, e->cx + 1);
    APPEND(bar, (size_t)bl);
    int ml = snprintf(bar, sizeof bar, "\x1b[K%.*s", (int)(e->cols < 90 ? e->cols : 90), e->status);
    APPEND(bar, (size_t)ml);
    int cl = snprintf(bar, sizeof bar, "\x1b[%zu;%zuH\x1b[?25h", e->cy - e->rowoff + 1, e->cx + 1);
    APPEND(bar, (size_t)cl);
    if (write(STDOUT_FILENO, out, len) < 0) { }
    free(out);
}
static void clamp_cursor(Editor *e) { if (e->cy >= e->buf.count) e->cy = e->buf.count - 1; size_t n = buf_line_len(&e->buf, e->cy); if (e->cx > n) e->cx = n; }
static void set_status(Editor *e, const char *msg) { snprintf(e->status, sizeof e->status, "%s", msg); }
static int prompt(Editor *e, const char *label, char *out, size_t size)
{
    size_t n = 0; out[0] = '\0';
    for (;;) {
        char m[160]; snprintf(m, sizeof m, "%s%s", label, out); set_status(e, m); refresh(e);
        int k = read_key();
        if (k == '\r') return n ? 0 : -1;
        if (k == '\x1b') return -1;
        if (k == KEY_BACKSPACE && n) out[--n] = '\0';
        else if (k >= 32 && k < 127 && n + 1 < size) { out[n++] = (char)k; out[n] = '\0'; }
    }
}
static int process_key(Editor *e)
{
    int k = read_key();
    switch (k) {
    case CTRL_KEY('q'):
        if (e->buf.dirty && !e->quit_warn) { set_status(e, "Unsaved changes! Press Ctrl-Q again to quit without saving."); e->quit_warn = 1; return 0; }
        return 1;
    case CTRL_KEY('s'): set_status(e, buf_save(&e->buf, e->path) == 0 ? "saved" : "SAVE FAILED"); break;
    case CTRL_KEY('f'): { char q[64]; if (prompt(e, "Find: ", q, sizeof q) == 0) { size_t r, c; if (buf_find(&e->buf, q, e->cy, e->cx + 1, &r, &c) == 0) { e->cy = r; e->cx = c; set_status(e, "found"); } else set_status(e, "not found"); } else set_status(e, ""); break; }
    case KEY_ARROW_UP: if (e->cy > 0) e->cy--; break;
    case KEY_ARROW_DOWN: if (e->cy + 1 < e->buf.count) e->cy++; break;
    case KEY_ARROW_LEFT: if (e->cx > 0) e->cx--; else if (e->cy > 0) { e->cy--; e->cx = buf_line_len(&e->buf, e->cy); } break;
    case KEY_ARROW_RIGHT: if (e->cx < buf_line_len(&e->buf, e->cy)) e->cx++; else if (e->cy + 1 < e->buf.count) { e->cy++; e->cx = 0; } break;
    case KEY_HOME: e->cx = 0; break;
    case KEY_END: e->cx = buf_line_len(&e->buf, e->cy); break;
    case KEY_PGUP: e->cy = e->cy > e->rows ? e->cy - e->rows : 0; break;
    case KEY_PGDN: e->cy = e->cy + e->rows < e->buf.count ? e->cy + e->rows : e->buf.count - 1; break;
    case '\r': buf_split_line(&e->buf, e->cy, e->cx); e->cy++; e->cx = 0; break;
    case KEY_BACKSPACE: case CTRL_KEY('h'):
        if (e->cx > 0) { buf_delete_char(&e->buf, e->cy, e->cx - 1); e->cx--; }
        else if (e->cy > 0) { size_t prev = buf_line_len(&e->buf, e->cy - 1); buf_delete_char(&e->buf, e->cy - 1, prev); e->cy--; e->cx = prev; }
        break;
    case KEY_DEL: buf_delete_char(&e->buf, e->cy, e->cx); break;
    case '\t': for (int i = 0; i < 4; i++) { buf_insert_char(&e->buf, e->cy, e->cx, ' '); e->cx++; } break;
    case -1: return 1;
    default: if (k >= 32 && k < 127) { buf_insert_char(&e->buf, e->cy, e->cx, k); e->cx++; } break;
    }
    if (k != CTRL_KEY('q')) e->quit_warn = 0;
    clamp_cursor(e);
    return 0;
}
static int run_fullscreen(const char *path)
{
    Editor e; memset(&e, 0, sizeof e); e.path = path;
    if (buf_init(&e.buf) != 0) return 1;
    int lr = buf_load(&e.buf, path);
    if (lr < 0) { fprintf(stderr, "cannot read %s\n", path); buf_free(&e.buf); return 1; }
    if (!isatty(STDIN_FILENO) || enable_raw() != 0) { fprintf(stderr, "full-screen mode needs a terminal; use --ex FILE for piped input\n"); buf_free(&e.buf); return 1; }
    set_status(&e, lr == 1 ? "new file | Ctrl-S save, Ctrl-F find, Ctrl-Q quit" : "Ctrl-S save, Ctrl-F find, Ctrl-Q quit");
    out_str("\x1b[?1049h");                                                          /* alternate screen buffer */
    for (;;) { refresh(&e); if (process_key(&e)) break; }
    out_str("\x1b[?1049l");
    disable_raw(); buf_free(&e.buf);
    return 0;
}

/* ------------------------------ line ("ex") mode ------------------------------ */
static int run_ex(const char *path)
{
    Buffer b; if (buf_init(&b) != 0) return 1;
    int lr = buf_load(&b, path);
    if (lr < 0) { fprintf(stderr, "cannot read %s\n", path); buf_free(&b); return 1; }
    printf("%s: %zu line(s)%s\n", path, b.count, lr == 1 ? " (new file)" : "");
    char line[1024];
    while (fgets(line, sizeof line, stdin)) {
        line[strcspn(line, "\n")] = '\0';
        char cmd = line[0]; const char *arg = line[0] && line[1] == ' ' ? line + 2 : "";
        size_t n; int rc = 0;
        switch (cmd) {
        case 'p': for (size_t i = 0; i < b.count; i++) printf("%3zu| %s\n", i + 1, b.lines[i]); break;
        case 'a': if (b.count == 1 && b.lines[0][0] == '\0') rc = buf_replace_line(&b, 0, arg); else rc = buf_insert_line(&b, b.count, arg); break;     /* an empty new buffer is filled, not appended to */
        case 'i': { char *end; long at = strtol(arg, &end, 10); if (end == arg || at < 1 || (size_t)at > b.count + 1) { puts("?"); break; } rc = buf_insert_line(&b, (size_t)at - 1, *end == ' ' ? end + 1 : end); break; }
        case 'd': { char *end; long at = strtol(arg, &end, 10); if (end == arg || at < 1 || (size_t)at > b.count) { puts("?"); break; } rc = buf_delete_line(&b, (size_t)at - 1); break; }
        case 'r': { char *end; long at = strtol(arg, &end, 10); if (end == arg || at < 1 || (size_t)at > b.count) { puts("?"); break; } rc = buf_replace_line(&b, (size_t)at - 1, *end == ' ' ? end + 1 : end); break; }
        case 'f': { size_t r, c; if (buf_find(&b, arg, 0, 0, &r, &c) == 0) printf("found at line %zu, column %zu\n", r + 1, c + 1); else puts("not found"); break; }
        case 'w': puts(buf_save(&b, path) == 0 ? "written" : "write failed"); break;
        case 'q': n = b.dirty; if (n) { puts("unsaved changes (use w, or Q to discard)"); break; } buf_free(&b); return 0;
        case 'Q': buf_free(&b); return 0;
        case '\0': break;
        default: puts("? (p a i d r f w q Q)");
        }
        if (rc != 0) puts("error");
    }
    buf_free(&b);
    return 0;
}

/* ------------------------------ self test of the buffer ------------------------------ */
static int fails, total;
#define T(c) do { total++; if (!(c)) { fails++; printf("FAIL line %d: %s\n", __LINE__, #c); } } while (0)
static int selftest(void)
{
    Buffer b; T(buf_init(&b) == 0 && b.count == 1);
    const char *s = "hello"; for (size_t i = 0; s[i]; i++) T(buf_insert_char(&b, 0, i, s[i]) == 0);
    T(strcmp(b.lines[0], "hello") == 0 && b.dirty);
    T(buf_split_line(&b, 0, 2) == 0 && b.count == 2 && strcmp(b.lines[0], "he") == 0 && strcmp(b.lines[1], "llo") == 0);
    T(buf_delete_char(&b, 0, 2) == 0 && b.count == 1 && strcmp(b.lines[0], "hello") == 0);                      /* delete at end of line joins */
    T(buf_delete_char(&b, 0, 0) == 0 && strcmp(b.lines[0], "ello") == 0);
    T(buf_insert_char(&b, 0, 99, '!') == 0 && strcmp(b.lines[0], "ello!") == 0);                                 /* column clamped */
    T(buf_insert_line(&b, 0, "top") == 0 && buf_insert_line(&b, 2, "bottom") == 0 && b.count == 3 && strcmp(b.lines[2], "bottom") == 0);
    size_t r, c; T(buf_find(&b, "llo", 0, 0, &r, &c) == 0 && r == 1 && c == 1);
    T(buf_find(&b, "top", 2, 0, &r, &c) == 0 && r == 0 && c == 0);                                              /* wraps around */
    T(buf_find(&b, "nothing", 0, 0, &r, &c) != 0);
    T(buf_replace_line(&b, 0, "TOP") == 0 && strcmp(b.lines[0], "TOP") == 0 && buf_replace_line(&b, 9, "x") != 0);
    T(buf_delete_line(&b, 1) == 0 && b.count == 2);
    T(buf_save(&b, "selftest_tmp.txt") == 0 && !b.dirty);
    Buffer b2; buf_init(&b2); T(buf_load(&b2, "selftest_tmp.txt") == 0 && b2.count == 2 && strcmp(b2.lines[1], "bottom") == 0);
    remove("selftest_tmp.txt"); T(buf_load(&b2, "no_such_file_here.txt") == 1);
    for (int i = 0; i < 1000; i++) buf_insert_line(&b, b.count, "x");
    T(b.count == 1002); while (b.count > 1) buf_delete_line(&b, 0); T(b.count == 1);
    buf_delete_line(&b, 0); T(b.count == 1 && b.lines[0][0] == '\0');                                           /* never fewer than one line */
    buf_free(&b); buf_free(&b2);
    printf("buffer self-test: %d checks, %d failure(s)\n", total, fails);
    return fails != 0;
}

int main(int argc, char *argv[])
{
    if (argc == 2 && strcmp(argv[1], "--selftest") == 0) return selftest();
    if (argc == 3 && strcmp(argv[1], "--ex") == 0) return run_ex(argv[2]);
    if (argc == 2 && argv[1][0] != '-') return run_fullscreen(argv[1]);
    fprintf(stderr, "usage: %s FILE | --ex FILE | --selftest\n", argv[0]);
    return 2;
}
