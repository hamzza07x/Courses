# Mini Shell

> **Level:** Advanced | **Platform:** **POSIX only: Linux, macOS, or Windows via WSL.** Uses system calls that standard Windows MinGW does not provide.

## 1. Overview

A small Unix shell: it reads commands, runs them with `fork`/`execvp`, connects pipelines with `pipe`/`dup2`, supports redirections, background jobs, `cd`/`pwd`/`export`/`exit`, quoting, `$VAR` and `$?`.

## 2. Requirements

- Parse quotes (`'...'`, `"..."`, backslash) and expand `$VAR` and `$?`.
- Pipelines of up to 16 stages with `<`, `>`, `>>` redirection.
- Builtins `cd`, `pwd`, `export NAME=value`, `exit [code]`.
- Background execution with `&` and reaping of finished jobs.
- Report the exit status of the last command; report syntax errors without crashing.

## 3. Concepts Demonstrated

- `fork`, `exec`, `wait` (Module 25)
- `pipe` and `dup2` for pipelines (Module 25)
- File descriptors and permissions (Module 24)
- Signal handling: shell ignores `SIGINT`, children restore the default (Module 25)
- Parsing with a tokenizer (Modules 10, 21)
- Memory ownership of tokens (Module 13)

## 4. Files

- `main.c`
- `parser.c`
- `parser.h`

## 5. Architecture / Design

`parser.c` turns a line into a `Pipeline` of `Command`s: a tokenizer produces words and operator tokens (quotes and `$` expansion happen while building a word), then a small parser assigns words to the current command's `argv`, redirection tokens to its file fields and `|` to a new command. All `argv` strings are heap-allocated and released by `pipeline_free`. `main.c` runs builtins in the shell process when the pipeline has one command (so `cd` affects the shell), otherwise forks one child per stage: each child connects stdin/stdout to the previous/next pipe or redirected files, closes every unused pipe end (so EOF propagates), and `execvp`s. The parent waits for every stage; the shell's status is the **last** stage's status (128+N if killed by signal N, 127 for command not found).

## 6. Build and Run

```bash
gcc -std=c17 -Wall -Wextra -Wpedantic main.c parser.c -o mini_shell
./mini_shell 
```

## 7. Sample Execution

Input supplied (typed by the user):

```text
echo "hello shell" | tr a-z A-Z
echo one two  three > /tmp/shell_demo.txt
cat < /tmp/shell_demo.txt | wc -w
echo appended >> /tmp/shell_demo.txt
wc -l < /tmp/shell_demo.txt
false
echo status=$?
export NAME=world
echo "hi $NAME and '$NAME'"
cd /tmp
pwd
nosuchcommand
echo $?
echo a |
exit 3
```

```text
HELLO SHELL
3
2
status=1
hi world and 'world'
/tmp
127

[stderr]
nosuchcommand: command not found
syntax error: empty command
```


The transcripts above were captured from real runs of this program. Because the input is piped, the characters you would type are not echoed between prompts; in a terminal they appear after each prompt.

## 8. Input Validation and Error Handling

Unterminated quotes, a missing file after `<`/`>`, an empty command before `|` (`echo a |`), `&` not at the end and over-long pipelines are reported as syntax errors (status 2). Missing commands print `command not found` (status 127). A line longer than 4095 bytes is rejected. Memory is freed after every command; the program runs clean under AddressSanitizer.

## 9. Possible Improvements

- Job control: `jobs`, `fg`, `bg`, process groups and terminal control (`tcsetpgrp`).
- Command history and line editing (readline or your own raw-mode editor).
- Globbing (`*`, `?`), `~` expansion, `;`, `&&` and `||`.
- `stderr` redirection (`2>`), here-documents, command substitution `$(...)`.
- Environment variable `PATH` search implemented manually instead of `execvp`.

**Limits:** no job control, globbing, history or scripting constructs. The sample uses a piped script, so the interactive prompt (`mini$ `) is only printed when stdin is a terminal.