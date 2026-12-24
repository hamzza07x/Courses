# Command-Line Text Editor

> **Level:** Advanced | **Platform:** **POSIX only: Linux, macOS, or Windows via WSL.** Uses system calls that standard Windows MinGW does not provide. Full-screen mode needs a terminal that understands ANSI escape sequences (all modern ones, Windows Terminal with WSL included).

## 1. Overview

A small terminal text editor in the style of *kilo*: raw terminal mode, ANSI escape output, cursor movement, insertion/deletion, line splitting and joining, search, safe saving and an unsaved-changes guard. A line-oriented `--ex` mode and a `--selftest` run over the same buffer code, so everything except the screen rendering is testable without a terminal.

## 2. Requirements

- Full-screen editing of a file (arrows, Home/End, PgUp/PgDn, Enter, Backspace, Delete, Tab).
- Ctrl-S save (write to a temporary file, then replace), Ctrl-F find with wrap-around, Ctrl-Q quit with a confirmation when there are unsaved changes.
- Always restore the terminal (including on exit paths) and use the alternate screen.
- Buffer module independent of the UI, with unit tests.
- `--ex FILE` mode over stdin and `--selftest`.

## 3. Concepts Demonstrated

- Terminal control with `termios` (raw mode), `ioctl(TIOCGWINSZ)` and ANSI escapes (Module 24)
- Dynamic arrays of lines, `realloc`, `memmove` (Module 13)
- Separation of model and view; testable core (Modules 22, 28)
- Safe file saving (temporary file + rename) (Module 18)
- Escape-sequence parsing and timeouts with `VMIN/VTIME` (Module 24)
- String search (Module 10)

## 4. Files

- `buffer.c`
- `main.c`
- `buffer.h`

## 5. Architecture / Design

`buffer.c` owns an array of heap-allocated lines without newlines: `insert_char`, `delete_char` (joins lines at end of line), `split_line` (Enter), `insert/delete/replace_line`, `find` (wraps around), `load` (tolerates CRLF and a missing final newline) and `save`. `main.c` builds each screen into one memory buffer (hide cursor, redraw every row, status bar, message line, position the cursor) and sends it with **one `write`** to avoid flicker. Keys are read with `read` using `VMIN=0, VTIME=1`, so a lone ESC can be told apart from an escape sequence by timeout; arrow keys, Home/End/Delete/PgUp/PgDn sequences (`ESC [ ...`, `ESC O ...`) are decoded to key codes. `atexit(disable_raw)` restores the original `termios` state.

## 6. Build and Run

```bash
gcc -std=c17 -Wall -Wextra -Wpedantic buffer.c main.c -o command-line_text_editor
./command-line_text_editor 
```

## 7. Sample Execution


```text
$ ./command-line_text_editor --selftest
buffer self-test: 23 checks, 0 failure(s)
$ printf 'a first line\na second line\na third line with TODO\ni 2 inserted line\nr 4 third line (edited)\nd 1\nf edited\np\nq\nw\np\nq\n' | ./command-line_text_editor --ex /tmp/ed_demo.txt
/tmp/ed_demo.txt: 1 line(s) (new file)
found at line 3, column 13
  1| inserted line
  2| second line
  3| third line (edited)
unsaved changes (use w, or Q to discard)
written
  1| inserted line
  2| second line
  3| third line (edited)
$ cat /tmp/ed_demo.txt
inserted line
second line
third line (edited)
```


Full-screen mode cannot be shown as a captured transcript, so it was tested by driving the editor through a **pseudo-terminal** from a Python script: it sent arrow keys, End, typing, Enter, Home, Delete, Ctrl-S and Ctrl-Q, and checked the resulting file (`ine one` / `line two EDITED` / `new line three` from the start text `line one` / `line two`) and a clean exit. The buffer logic is covered by `--selftest`; the line-oriented `--ex` mode above is used for scripted tests.

## 8. Input Validation and Error Handling

Cursor positions are clamped after every edit; the buffer always contains at least one line; allocation failures return error codes; saving writes `FILE.tmp` and replaces the original only if every write succeeded (so a full disk cannot truncate your file); quitting with unsaved changes needs a second Ctrl-Q. The buffer self-test (23 checks) runs clean under ASan/UBSan.

## 9. Possible Improvements

- Undo/redo with a stack of edit operations; selection, copy/paste, line numbers.
- Syntax highlighting (a small state machine per line) and soft wrapping.
- Use gap buffers or ropes/piece tables for large files; UTF-8 aware cursor movement and widths.
- Incremental search as you type, replace, multiple buffers.
- Handle `SIGWINCH` to redraw on resize; support Windows Console API for native Windows.

**Limits:** ASCII/bytes only (UTF-8 text displays but cursor math is per byte), the whole file is held in memory, no undo, no line wrapping (long lines are cut off at the screen edge).