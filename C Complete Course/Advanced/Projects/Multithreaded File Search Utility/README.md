# Multithreaded File Search Utility

> **Level:** Advanced | **Platform:** **POSIX only: Linux, macOS, or Windows via WSL.** Uses system calls that standard Windows MinGW does not provide.

## 1. Overview

`grep -r` with threads: the main thread walks a directory tree and feeds file names to a pool of worker threads that search each file line by line. Results are sorted, so the output is identical for any thread count.

## 2. Requirements

- `PATTERN DIRECTORY` with options `-t threads`, `-i` (ignore case), `-n` (line numbers).
- Bounded producer/consumer queue between the directory walker and the workers.
- Skip binary files and never follow symbolic links.
- Deterministic, sorted output regardless of thread timing; exit status 0 if there was a match, 1 if not, 2 on usage errors.

## 3. Concepts Demonstrated

- Producer-consumer with a mutex and two condition variables (Modules 25-26)
- `pthread_create`/`join` and result collection under a lock (Module 25)
- Directory traversal with `opendir`/`readdir`/`lstat` (Module 24)
- Dynamic arrays with `realloc` (Module 13)
- `qsort` with a custom comparator (Module 11)

## 4. Files

- `main.c`

## 5. Architecture / Design

The **walker** (main thread) recurses with `opendir/readdir/lstat` and `q_push`es each regular file's path (heap copy) into a 64-slot ring-buffer queue guarded by `q_mutex`, `q_not_full` and `q_not_empty`. **Workers** `q_pop` a path, scan it with `fgets` (4 KB lines), classify it as binary if it contains a control byte below 9, and append `Match` records to a shared growing array under `m_mutex`. When the walker finishes it sets `q_done` and broadcasts so idle workers exit. After joining, the results are sorted by (path, line) and printed, then a summary line. Because output order is imposed by the final sort, 1 and 16 threads produce byte-identical match lists: this was verified on a 600-file generated tree.

## 6. Build and Run

```bash
gcc -std=c17 -Wall -Wextra -Wpedantic main.c -o multithreaded_file_search_utility -pthread
./multithreaded_file_search_utility 
```

## 7. Sample Execution


```text
$ rm -rf /tmp/fs_demo && mkdir -p /tmp/fs_demo/src/util /tmp/fs_demo/docs && printf 'int main(void) {\n  return 0; /* TODO: parse args */\n}\n' > /tmp/fs_demo/src/main.c && printf '// Todo: add tests\nvoid helper(void) {}\n' > /tmp/fs_demo/src/util/helper.c && printf 'Project notes\nTODO write docs\nnothing here\n' > /tmp/fs_demo/docs/notes.txt && printf '\000\001\002binary blob' > /tmp/fs_demo/docs/blob.bin && printf 'todo\n' > /tmp/fs_demo/empty_match.txt
$ ./multithreaded_file_search_utility -n -i TODO /tmp/fs_demo
docs/notes.txt:2: TODO write docs
empty_match.txt:1: todo
src/main.c:2:   return 0; /* TODO: parse args */
src/util/helper.c:1: // Todo: add tests
-- 4 match(es) in 4 file(s) scanned (1 skipped as unreadable/binary), 142 bytes, 4 thread(s)
$ ./multithreaded_file_search_utility -t 1 -n TODO /tmp/fs_demo
docs/notes.txt:2: TODO write docs
src/main.c:2:   return 0; /* TODO: parse args */
-- 2 match(es) in 4 file(s) scanned (1 skipped as unreadable/binary), 142 bytes, 1 thread(s)
$ ./multithreaded_file_search_utility zzzz /tmp/fs_demo; echo "exit status: $?"
-- 0 match(es) in 4 file(s) scanned (1 skipped as unreadable/binary), 142 bytes, 4 thread(s)
exit status: 1
$ ./multithreaded_file_search_utility -t 0 x /tmp/fs_demo; echo "exit status: $?"
usage: ./multithreaded_file_search_utility [-t threads] [-i] [-n] PATTERN DIRECTORY
exit status: 2
```


The transcripts above were captured from real runs of this program. Because the input is piped, the characters you would type are not echoed between prompts; in a terminal they appear after each prompt.

## 8. Input Validation and Error Handling

Thread count must be 1-64, the pattern must be non-empty and exactly two positional arguments are required (otherwise a usage message and status 2). Unreadable files and directories are counted/reported instead of aborting; paths longer than 4096 bytes are skipped; symlinks are skipped to avoid loops and escaping the root. `qsort` is never called with a NULL pointer (found by UBSan during testing).

## 9. Possible Improvements

- Regular expressions (POSIX `regcomp`) or the Boyer-Moore-Horspool algorithm for faster plain search.
- Stream results as they are found with a per-file buffer, keeping order deterministic by file.
- Honor `.gitignore`, file-type filters and context lines (`-C`).
- Memory-map large files (`mmap`) and split them into chunks per thread.
- A thread pool that scales with `sysconf(_SC_NPROCESSORS_ONLN)`.

**Limits:** lines longer than 4095 bytes are split; no encoding awareness (UTF-8 is treated as bytes); case-insensitive matching is ASCII only; results are held in memory until the end.