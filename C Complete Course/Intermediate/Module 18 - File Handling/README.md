# Module 18: File Handling

> **Level:** Intermediate | **C standard used:** C17 | **Platform:** Portable standard C: builds with GCC on Linux, macOS, and Windows (MinGW-w64 / MSYS2 / WSL).

## 1. Introduction

Variables vanish when the program ends. Files make data persistent. C's `<stdio.h>` provides buffered stream I/O for text and binary files, and `fopen` returns a `FILE *` that represents the stream.

## 2. Learning Objectives

By the end of this module you will be able to:

- Open, use and close text and binary files with error checking.
- Use the character, line, formatted and block I/O functions.
- Perform random access with `fseek`, `ftell`, `rewind`.
- Handle EOF and errors correctly.
- Rename and delete files and understand common pitfalls.

## 3. Prerequisites

Modules 04, 10, 12, 14 (I/O, strings, pointers, structures).

## 4. Detailed Conceptual Explanation

### 4.1. Introduction to file handling and File pointers

A **stream** is a source or sink of data. `FILE *fp` points to a structure (opaque) holding buffer, position and error flags. Three streams are always open: `stdin`, `stdout`, `stderr`. Output is buffered, so data may not reach the disk until `fflush` or `fclose`.

### 4.2. fopen() and File opening modes

`FILE *fopen(const char *path, const char *mode)` returns NULL on failure (check it, print `perror`). Modes: `"r"` read (must exist), `"w"` write (truncate/create), `"a"` append, `"r+"` read/write existing, `"w+"` read/write truncate, `"a+"` read/append. Add `b` for binary (`"rb"`, `"wb"`); on Windows text mode translates `\r\n`. C11 adds `x` for exclusive creation (`"wx"`).

### 4.3. fclose()

`fclose(fp)` flushes buffers and releases the stream; check its result because the final write can fail. Close every file you open; do not use the pointer afterwards.

### 4.4. fprintf() and fscanf()

`fprintf(fp, fmt, ...)` and `fscanf(fp, fmt, ...)` are `printf`/`scanf` for a stream. Same cautions apply: check `fscanf`'s return value and bound `%s`.

### 4.5. fgetc() and fputc()

`int fgetc(FILE *)` reads one character (store in an `int` to detect `EOF`); `int fputc(int, FILE *)` writes one.

### 4.6. fgets() and fputs()

`fgets(buf, size, fp)` reads a line safely; `fputs(s, fp)` writes a string (no newline added). Prefer `fgets` + parsing over `fscanf` for line-oriented text.

### 4.7. fread() and fwrite()

`size_t fread(void *buf, size_t size, size_t n, FILE *fp)` and `fwrite(...)` transfer whole blocks and return the number of **items** processed (compare with `n`). Used with binary files. Writing raw structs is not portable (padding, endianness, pointers inside); fine for same-machine caches.

### 4.8. fseek(), ftell(), rewind() and Random access files

`fseek(fp, offset, origin)` with `SEEK_SET`/`SEEK_CUR`/`SEEK_END` moves the position; `ftell(fp)` reports it; `rewind(fp)` returns to the start and clears error state. With fixed-size records, record *i* starts at `i * sizeof(Record)`: direct access without reading everything. Use binary mode for reliable seeking.

### 4.9. feof() and File error handling

`feof(fp)` is true only **after** a read attempt hits end-of-file; never use `while(!feof(fp))` as the loop test. Loop on the read function's return value instead. `ferror(fp)` reports errors, `perror("msg")` and `strerror(errno)` describe them, `clearerr` resets flags. Always check `fopen`, `fclose`, `fread`/`fwrite` counts.

### 4.10. Text files and Binary files

**Text files** hold human-readable characters organized in lines (portable, diff-able, slower to parse). **Binary files** store raw bytes (compact, fast, but format-dependent). Choose text unless performance or exact byte layout matters.

### 4.11. File management operations

`remove(path)` deletes, `rename(old, new)` renames/moves, `tmpfile()` creates an anonymous temp file, `fflush` forces writes. Directory listing and metadata (`stat`) need POSIX (Module 24). Avoid check-then-open races; just open and check the result.

## 5. Syntax and Rules

```c
FILE *fp = fopen("data.txt", "r");
if (!fp) { perror("data.txt"); return EXIT_FAILURE; }
while (fgets(line, sizeof line, fp)) { ... }
fclose(fp);
fwrite(&rec, sizeof rec, 1, fp);   fread(&rec, sizeof rec, 1, fp);
fseek(fp, idx * (long)sizeof rec, SEEK_SET);
```

## 6. Practical Examples

```c
/* copy a file */
int c; while ((c = fgetc(in)) != EOF) fputc(c, out);
```

## 7. Source Code Explanation

The file [`file_handling.c`](file_handling.c) is the runnable companion to this README.

The demo creates `demo_text.txt` and `demo_data.bin` in the current directory and removes them at the end. `demo_text_write_read` writes with `fprintf/fputs/fputc`, reads back with `fscanf/fgetc/fgets`, and shows EOF flags. `demo_append` uses mode `a`. `demo_binary_random_access` writes three `Record`s, jumps to record 1 with `fseek`, measures the file with `fseek/ftell` and loops with `fread`. `demo_errors_and_management` shows `errno`/`strerror`, `rename` and `remove`.

## 8. Compilation and Execution

Standard build (strict warnings):

```bash
gcc -std=c17 -Wall -Wextra -Wpedantic file_handling.c -o file_handling
./file_handling
```

Debug build (for GDB):

```bash
gcc -std=c17 -Wall -Wextra -Wpedantic -g file_handling.c -o file_handling
```

Sanitizer build (catches many memory errors and undefined behavior at run time; needs a GCC with libasan/libubsan, e.g. Linux or WSL):

```bash
gcc -std=c17 -Wall -Wextra -Wpedantic -g -fsanitize=address,undefined file_handling.c -o file_handling_san
./file_handling_san
```

On Windows (MinGW-w64 / MSYS2 shell) the executable is `file_handling.exe`; run it as `./file_handling.exe` (or `file_handling.exe` in cmd.exe).

## 9. Expected Output

Captured from a real run of the program (GCC 13, Linux x86-64, `-std=c17`). Values that depend on the implementation (type sizes, addresses, times) can differ on your machine.

```text
=== text files: fopen, fprintf, fputs, fputc, fclose ===
fscanf: name=Alice age=30 score=88.5
fgets line: "second line"
fgets line: "Z"
feof=1 ferror=0 (EOF reached after a failed read, not before)

=== append mode ===
the file now has 4 lines

=== binary files: fwrite, fread, fseek, ftell, rewind ===
wrote 3 records of 32 bytes each (same-machine format only: padding/endianness)
random access: record 1 = 2 grace 95.50, ftell=64
file size via fseek/ftell = 96 bytes = 3 records
rewind + loop read 3 records

=== error handling and file management ===
fopen failed: errno=2 (No such file or directory)
renamed demo_text.txt -> demo_renamed.txt
removed demo_renamed.txt
removed demo_data.bin
second remove fails as expected: No such file or directory
modes: r w a (text), r+ w+ a+ (update), b suffix for binary; 'x' (C11) = exclusive create
```

## 10. Common Mistakes

**1. Not checking `fopen`**  
NULL then crash.

**2. `while(!feof(fp))`**  
Processes the last item twice. Test the read's return value.

**3. Forgetting `fclose`**  
Lost buffered data and leaked descriptors.

**4. Writing raw structs for exchange**  
Not portable.

**5. Mixing reads and writes without `fseek`/`fflush`**  
Undefined for update modes.

## 11. Best Practices

- Check every open/read/write/close.
- Read lines with `fgets`.
- Use binary mode for binary data, with `b`.
- Write/read fixed-width explicit fields for portable formats.
- Close files on every exit path.
- Write to a temp file, then `rename` for atomic updates (POSIX).

## 12. Practice Exercises

### Beginner (5)

1. Write 5 lines to a file and read them back.
   *Hint: fprintf, fgets.*
2. Count characters, words and lines in a file.
   *Hint: fgetc.*
3. Copy one file to another.
   *Hint: fgetc/fputc.*
4. Append a line to a log file.
   *Hint: mode a.*
5. Print the size of a file with `fseek` and `ftell`.
   *Hint: SEEK_END.*

### Intermediate (3)

6. Store 5 `struct` records in a binary file and update record 3 in place.
   *Hint: fseek, fwrite.*
7. Read a CSV file of names and marks into an array and print the average.
   *Hint: strtok or sscanf.*
8. Reverse the lines of a text file.
   *Hint: Store in dynamic memory.*

### Challenging (2)

9. Implement a tiny key-value store file with fixed-size records, delete flags and compaction.
   *Hint: Random access.*
10. Write `fcopy` that handles errors and partial writes and reports the exact byte count.
   *Hint: Check `fwrite` results.*

Solve these without looking up full solutions first. Compile every attempt with `-Wall -Wextra -Wpedantic` and treat warnings as bugs.

## 13. Interview Questions

1. What does `fopen` return on failure?
2. Difference between `"w"` and `"a"`?
3. Why is `while(!feof(fp))` wrong?
4. What does `fread` return?
5. What does `rewind` do?
6. Text vs binary?
7. Why check `fclose`?
8. How do you get file size portably?
9. What is `stderr`?
10. Is writing a struct with `fwrite` portable?

### Answers

1. NULL.
2. `w` truncates; `a` appends at the end.
3. EOF is only detected after a failed read.
4. Number of items read.
5. Seeks to start and clears error/EOF flags.
6. Text is translated lines of characters; binary is raw bytes.
7. Final buffered writes may fail.
8. `fseek(SEEK_END)` + `ftell` (binary mode) or POSIX `stat`.
9. Unbuffered(ish) error stream.
10. No.

## 14. Quick Revision

- Open, check, use, close.
- Read loops test the read function's return value.
- `fgets` for lines; `fread/fwrite` for binary blocks.
- `fseek/ftell/rewind` for random access.
- `remove` and `rename` manage files.
- Don't `fwrite` structs for exchange.

## 15. Further Learning

- [cppreference - C language reference](https://en.cppreference.com/w/c)
- [GCC online documentation](https://gcc.gnu.org/onlinedocs/)
- [SEI CERT C Coding Standard](https://wiki.sei.cmu.edu/confluence/display/c/SEI+CERT+C+Coding+Standard)

*Video resources:* no YouTube links are included, because links could not be verified from the build environment and unverified links are worse than none. Search the topic name plus "C programming" and prefer courses that compile and run code live.
