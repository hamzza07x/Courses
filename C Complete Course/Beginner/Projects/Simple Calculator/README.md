# Simple Calculator

> **Level:** Beginner | **Platform:** Portable standard C (Linux, macOS, Windows with MinGW-w64/MSYS2 or WSL).

## 1. Overview

A command-line calculator that evaluates one `number operator number` expression per line and repeats until the user types `q`.

## 2. Requirements

- Support `+ - * / % ^`.
- Reject division/modulo by zero with a message.
- Reject malformed lines without crashing.
- Loop until `q` or end of input.

## 3. Concepts Demonstrated

- `fgets` + `sscanf` input parsing with return-value check
- `switch` with `default`
- Loops and `continue`
- `pow` from `<math.h>` (needs `-lm` on Linux)

## 4. Files

- `main.c`

## 5. Architecture / Design

`parse_line` isolates input parsing: `sscanf` must convert exactly three items and no trailing junk (a fourth `%c` would convert only if extra text exists). The main loop reads lines with `fgets` so overlong or invalid input cannot overflow. The `%` operator truncates operands to `long`.

## 6. Build and Run

```bash
gcc -std=c17 -Wall -Wextra -Wpedantic main.c -o simple_calculator -lm
./simple_calculator 
```

## 7. Sample Execution

Input supplied (typed by the user):

```text
12.5 * 4
7 / 0
2 ^ 10
17 % 5
hello
9 $ 3
q
```

```text
Simple Calculator. Enter: number operator number  (operators: + - * / % ^). 'q' quits.
> = 50
> Error: division by zero.
> = 1024
> = 2
> Invalid input. Example: 12.5 * 4
> Unknown operator '$'.
> Goodbye.
```


The transcripts above were captured from real runs of this program. Because the input is piped, the characters you would type are not echoed between prompts; in a terminal they appear after each prompt.

## 8. Input Validation and Error Handling

Lines that do not parse print a usage hint. Zero divisors are rejected before dividing. EOF ends the loop cleanly.

## 9. Possible Improvements

- Parse full expressions with precedence (shunting-yard).
- Add memory (`M+`, `MR`) and the previous result as `ans`.
- Support parentheses and functions (`sqrt`, `sin`).
- Use `strtod` for stricter number validation.

