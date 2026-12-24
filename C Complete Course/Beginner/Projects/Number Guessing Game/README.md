# Number Guessing Game

> **Level:** Beginner | **Platform:** Portable standard C (Linux, macOS, Windows with MinGW-w64/MSYS2 or WSL).

## 1. Overview

The computer picks a secret number from 1 to 100; the player has 7 tries and gets 'too high/low' hints.

## 2. Requirements

- Random secret by default (seeded from the clock).
- Optional command-line secret for reproducible testing.
- Invalid input must not consume a try.
- Report the number of tries on success.

## 3. Concepts Demonstrated

- `rand`/`srand`/`time`
- `argc`/`argv`
- `strtol` validation
- `while` loop with early return

## 4. Files

- `main.c`

## 5. Architecture / Design

`read_guess` returns 1 (valid), 0 (invalid) or -1 (EOF) so the main loop can distinguish the three cases. The secret is chosen by `LOW + rand() % (HIGH-LOW+1)` (slightly biased in theory, fine for a game).

## 6. Build and Run

```bash
gcc -std=c17 -Wall -Wextra -Wpedantic main.c -o number_guessing_game
./number_guessing_game 42
```

## 7. Sample Execution

Input supplied (typed by the user):

```text
50
abc
150
25
40
45
42
```

```text
I'm thinking of a number between 1 and 100. You have 7 tries.
Guess #1: Too high.
Guess #2: Please enter a whole number from 1 to 100.
Guess #2: Please enter a whole number from 1 to 100.
Guess #2: Too low.
Guess #3: Too low.
Guess #4: Too high.
Guess #5: Correct! You needed 5 tries.
```


The sample run passes `42` as the secret so the transcript is reproducible; without an argument the secret is random.

## 8. Input Validation and Error Handling

Non-numeric, trailing-garbage and out-of-range guesses are rejected with a message. A bad command-line secret exits with status 1 and an error on stderr.

## 9. Possible Improvements

- Difficulty levels with different ranges and tries.
- High-score file (Module 18).
- Let the computer guess the player's number using binary search.
- Use `/dev/urandom` or `getrandom` for better randomness (POSIX).

