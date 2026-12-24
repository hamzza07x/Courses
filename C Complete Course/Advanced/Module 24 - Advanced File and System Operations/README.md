# Module 24: Advanced File and System Operations

> **Level:** Advanced | **C standard used:** C17 + POSIX.1-2008 | **Platform:** **Linux / POSIX only.** On Windows use WSL (Windows Subsystem for Linux) or a Linux VM; plain MinGW GCC does not provide this POSIX API.

## 1. Introduction

Standard C's `FILE *` functions are portable but hide the operating system. System programming means talking to the OS directly through **system calls**: file descriptors, permissions, metadata, directories and the process environment. This module uses the POSIX API (Linux, macOS, BSD; WSL on Windows). Plain Windows MinGW lacks most of it and exposes Win32 equivalents (`CreateFile`, `ReadFile`).

## 2. Learning Objectives

By the end of this module you will be able to:

- Use `open`, `read`, `write`, `close`, `lseek` and handle partial transfers.
- Explain file descriptors vs `FILE *` and when to use each.
- Read file metadata with `stat` and manage permissions with `chmod`/`access`.
- List, create and remove directories with `opendir`/`readdir`/`mkdir`/`rmdir`.
- Handle errors correctly with `errno`, `perror`, `strerror`.
- Read and modify the process environment (`getenv`, `setenv`, `environ`).

## 3. Prerequisites

Modules 12-13 and 18 (pointers, memory, stdio file handling). Linux, macOS or WSL.

## 4. Detailed Conceptual Explanation

### 4.1. Low-level file descriptors

A **file descriptor** (fd) is a small non-negative integer that indexes the process's table of open files. Every process starts with 0 (`STDIN_FILENO`), 1 (`STDOUT_FILENO`) and 2 (`STDERR_FILENO`). `open` returns the lowest unused fd. Besides regular files, an fd can refer to pipes, sockets, terminals and devices: that uniformity ('everything is a file') is why `read`/`write` work on all of them.

### 4.2. File descriptors vs FILE pointers

`FILE *` (stdio) is a **user-space buffered stream** built on top of an fd. It gives portable formatted I/O (`fprintf`, `fgets`), buffering and EOF/error flags. Raw fds give direct control and no buffering: needed for sockets, pipes, `fcntl`/`ioctl`, `mmap`, non-blocking I/O and exact write semantics. Convert with `fdopen(fd, mode)` and `fileno(fp)`. Do not mix buffered and unbuffered access to the same file without flushing.

### 4.3. POSIX file operations: open(), read(), write(), close() and lseek()

`int open(path, flags, mode)` with flags `O_RDONLY/O_WRONLY/O_RDWR` combined with `O_CREAT`, `O_TRUNC`, `O_APPEND`, `O_EXCL`; `mode` (e.g. `0644`) is used only with `O_CREAT`. `ssize_t read(fd, buf, n)` returns bytes read, **0 at end of file**, -1 on error; `ssize_t write(fd, buf, n)` returns bytes written, which can be **less than n** (disk full, pipe, signal): loop until done. Handle `EINTR` by retrying. `int close(fd)` releases the descriptor (check the result on files: delayed write errors surface here). `off_t lseek(fd, offset, whence)` repositions with `SEEK_SET/SEEK_CUR/SEEK_END` and returns the new position (-1 on error; pipes are not seekable).

### 4.4. File permissions

Each file has an owner, a group and mode bits: read (4), write (2), execute (1) for **user, group, other**, e.g. `0640` = `rw-r-----`. The `mode` given to `open` is masked by the process **umask** (`mode & ~umask`). Change with `chmod(path, mode)`, test with `access(path, R_OK|W_OK|X_OK)` (beware **TOCTOU**: checking then using is a race; just try the operation and handle failure). Setuid/setgid and sticky bits exist but are security-sensitive.

### 4.5. File metadata

`stat(path, &st)` / `fstat(fd, &st)` fill `struct stat`: size (`st_size`), type and permissions (`st_mode`, tested with `S_ISREG`, `S_ISDIR`, `S_ISLNK`), owner (`st_uid`, `st_gid`), link count (`st_nlink`), times (`st_atime`, `st_mtime`, `st_ctime`), inode (`st_ino`). `lstat` does not follow symlinks.

### 4.6. Directory operations

`DIR *d = opendir(path); struct dirent *e = readdir(d); ... closedir(d);` iterates entries (including `.` and `..`, in **unspecified order**: sort if you need stability). `mkdir(path, mode)`, `rmdir(path)` (must be empty), `unlink(path)`, `rename(old,new)`, `getcwd`, `chdir`. `mkdtemp`/`mkstemp` create unique temporary directories/files safely (never build temp names yourself).

### 4.7. System calls

A **system call** is a controlled transfer from user mode to the kernel (`syscall` instruction): `open`, `read`, `write`, `fork`, `execve`, `mmap`, `socket`, ... Library functions (`fopen`, `printf`, `malloc`) either wrap them or work purely in user space. System calls are slower than function calls (mode switch), which is why stdio **buffers**: one `write` of 4 KB beats 4096 one-byte writes. On Linux, inspect them with `strace ./prog`.

### 4.8. Error handling with errno, perror() and strerror()

Failing system calls return -1 (or NULL) and set the thread-local **`errno`**. Check the return value first; read `errno` immediately (the next library call may overwrite it, and success does not reset it). `perror("open")` prints `open: <message>` to stderr; `strerror(errno)` returns the message text (use `strerror_r` in threaded code). Common codes: `ENOENT` (no such file), `EACCES` (permission denied), `EEXIST`, `EINTR` (interrupted: retry), `EAGAIN`, `ENOSPC`, `EBADF`, `EINVAL`.

### 4.9. Process environment and Environment variables

Each process has an **environment**: an array of `"NAME=value"` strings inherited from the parent (`extern char **environ;`). `getenv("HOME")` returns a pointer into it (or NULL; do not modify the string); `setenv(name, value, overwrite)`, `unsetenv(name)` change this process and its future children (not the parent shell). Related: `getpid()`, `getppid()`, `getuid()`, `getcwd()`, command-line `argv`. Never trust environment variables in privileged programs.

## 5. Syntax and Rules

```c
int fd = open(path, O_CREAT | O_WRONLY | O_TRUNC, 0644);
if (fd < 0) { perror(path); return 1; }
ssize_t n = write(fd, buf, len);            /* n may be < len */
off_t pos = lseek(fd, 0, SEEK_END);
struct stat st; stat(path, &st);  S_ISREG(st.st_mode);
DIR *d = opendir("."); struct dirent *e; while ((e = readdir(d))) { ... } closedir(d);
const char *home = getenv("HOME");  setenv("MODE", "debug", 1);
```
Compile with `-D_POSIX_C_SOURCE=200809L` (the program defines it itself) when using `-std=c17`.

## 6. Practical Examples

```c
/* write all bytes, surviving partial writes and EINTR */
static int write_all(int fd, const char *p, size_t n) {
    while (n) { ssize_t w = write(fd, p, n); if (w < 0) { if (errno == EINTR) continue; return -1; } p += w; n -= (size_t)w; }
    return 0;
}
```

## 7. Source Code Explanation

The file [`advanced_file_and_system_operations.c`](advanced_file_and_system_operations.c) is the runnable companion to this README.

The program creates a private directory with `mkdtemp` and removes everything at the end. `demo_fd_io` writes with `open`/`write`, reopens, seeks and reads. `demo_metadata_permissions` shows `stat`, `chmod`, `access`. `demo_directories` creates a subdirectory and files, lists them (sorted), removes them. `demo_errors` shows `errno` capture, `strerror` and `perror`. `demo_process_environment` covers `getpid`, `setenv/getenv/unsetenv`, `environ` and `getcwd`.

## 8. Compilation and Execution

Standard build (strict warnings):

```bash
gcc -std=c17 -Wall -Wextra -Wpedantic advanced_file_and_system_operations.c -o advanced_file_and_system_operations
./advanced_file_and_system_operations
```

Debug build (for GDB):

```bash
gcc -std=c17 -Wall -Wextra -Wpedantic -g advanced_file_and_system_operations.c -o advanced_file_and_system_operations
```

Sanitizer build (catches many memory errors and undefined behavior at run time; needs a GCC with libasan/libubsan, e.g. Linux or WSL):

```bash
gcc -std=c17 -Wall -Wextra -Wpedantic -g -fsanitize=address,undefined advanced_file_and_system_operations.c -o advanced_file_and_system_operations_san
./advanced_file_and_system_operations_san
```

On Windows (MinGW-w64 / MSYS2 shell) the executable is `advanced_file_and_system_operations.exe`; run it as `./advanced_file_and_system_operations.exe` (or `advanced_file_and_system_operations.exe` in cmd.exe).

## 9. Expected Output

Captured from a real run of the program (GCC 13, Linux x86-64, `-std=c17`). Values that depend on the implementation (type sizes, addresses, times) can differ on your machine.

```text
=== file descriptors: open, write, lseek, read, close ===
fd for stdin/stdout/stderr are 0/1/2; a new file got fd >= 3; wrote 27 bytes
lseek to 16, read 10 bytes: "0123456789"
file size via lseek(SEEK_END) = 27 bytes; read at EOF returns 0
FILE* (stdio) vs fd: FILE* adds user-space buffering and formatting; fd is the raw kernel handle (fdopen/fileno convert between them).

=== metadata and permissions ===
size=27 regular=1 directory=0 permission bits=0640 links=1
after chmod 0600: 0600; owner can read: yes; access(W_OK)=0
permission bits: r=4 w=2 x=1 for user/group/other (0640 = rw-r-----); umask clears bits at creation.

=== directory operations ===
entries in sub/ (sorted): file0.txt file1.txt file2.txt 
rmdir on now-empty dir: ok

=== errno, perror, strerror ===
open failed: fd=-1 errno=2 (ENOENT=2) strerror: No such file or directory
unlink failed with ENOENT as expected
rules: check the return value FIRST, only then read errno; errno is thread-local; success does not reset it to 0.

=== system calls and process environment ===
pid is positive: 1, parent pid is positive: 1 (getpid/getppid are system calls)
getenv(COURSE_DEMO_VAR) = C-Complete-Course
after unsetenv: unset; getenv("NO_SUCH_VARIABLE") = NULL
environment has at least one variable: yes (environ is an array of "NAME=value" strings)
getcwd works: yes
a system call = controlled entry into the kernel (open/read/write/fork/exec...); library functions like fopen/printf wrap them and add buffering.

[stderr]
(perror example goes to stderr) open: No such file or directory
```

## 10. Common Mistakes

**1. Assuming `write` writes everything**  
It may write fewer bytes: loop.

**2. Ignoring `EINTR`**  
Signals can interrupt slow calls: retry.

**3. Reading `errno` after another call**  
It is overwritten: save it right after the failure.

**4. `access()` then `open()`**  
TOCTOU race: open and handle the error.

**5. Forgetting `close`**  
File descriptor leak; the process eventually hits `EMFILE`.

## 11. Best Practices

- Check every return value.
- Loop on partial reads and writes.
- Use `mkstemp`/`mkdtemp` for temporary files.
- Close descriptors on every path.
- Prefer `fstat` on an open fd over `stat` on a path.
- Use `O_CLOEXEC` for descriptors that must not leak into children.

## 12. Practice Exercises

### Beginner (5)

1. Copy a file using `open/read/write` with a 4 KB buffer.
   *Hint: Loop until `read` returns 0.*
2. Print the size and permissions of a file using `stat`.
   *Hint: `st_size`, `st_mode`.*
3. List the names in a directory.
   *Hint: `readdir`, skip `.` and `..`.*
4. Print `errno` and `strerror` for opening a missing file.
   *Hint: `ENOENT`.*
5. Print the value of `$HOME` or say it is unset.
   *Hint: `getenv`.*

### Intermediate (3)

6. Write `my_cat` that reads files named in `argv` and reports errors per file.
   *Hint: perror(argv[i]).*
7. Implement `ls -l`-style output (type, permissions, size, name).
   *Hint: Build the mode string.*
8. Create a file with `O_EXCL` and show the second attempt fails with `EEXIST`.
   *Hint: Run twice.*

### Challenging (2)

9. Write a recursive directory walker that sums file sizes and ignores symlinks.
   *Hint: `lstat`, recursion, path buffer.*
10. Implement `tail -n N` using `lseek` backwards from the end.
   *Hint: Read blocks in reverse.*

Solve these without looking up full solutions first. Compile every attempt with `-Wall -Wextra -Wpedantic` and treat warnings as bugs.

## 13. Interview Questions

1. What is a file descriptor?
2. fd vs FILE*?
3. What does `read` return at EOF?
4. Can `write` write fewer bytes than requested?
5. What is errno?
6. Why check the return value before errno?
7. What does umask do?
8. What is TOCTOU?
9. Why is `readdir` order not reliable?
10. What does `lseek(fd,0,SEEK_END)` return?
11. What is a system call?
12. How do child processes get environment variables?

### Answers

1. A small integer indexing the process's open-file table.
2. fd is the raw kernel handle; FILE* adds user-space buffering and formatting.
3. 0.
4. Yes: always handle partial writes.
5. Thread-local error code set by failing calls.
6. errno is meaningful only after a failure.
7. Clears permission bits from the mode of newly created files.
8. Time-of-check to time-of-use race, e.g. `access` then `open`.
9. The order is unspecified.
10. The file size (current end offset).
11. A controlled entry into the kernel for an OS service.
12. They inherit a copy of the parent's `environ`.

## 14. Quick Revision

- fd 0/1/2 are stdin/stdout/stderr.
- `read` 0 = EOF; `write` may be partial; retry on `EINTR`.
- `errno` right after failure; `perror`/`strerror`.
- `stat` gives size, type, permissions.
- `readdir` order is unspecified.
- Environment: `getenv/setenv`, inherited by children.

## 15. Further Learning

- [cppreference - C language reference](https://en.cppreference.com/w/c)
- [GCC online documentation](https://gcc.gnu.org/onlinedocs/)
- [SEI CERT C Coding Standard](https://wiki.sei.cmu.edu/confluence/display/c/SEI+CERT+C+Coding+Standard)
- [POSIX.1-2008 (Open Group) specifications](https://pubs.opengroup.org/onlinepubs/9699919799/)
- [Linux man pages online](https://man7.org/linux/man-pages/)

*Video resources:* no YouTube links are included, because links could not be verified from the build environment and unverified links are worse than none. Search the topic name plus "C programming" and prefer courses that compile and run code live.
