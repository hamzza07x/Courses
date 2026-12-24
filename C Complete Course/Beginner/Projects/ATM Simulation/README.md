# ATM Simulation

> **Level:** Beginner | **Platform:** Portable standard C (Linux, macOS, Windows with MinGW-w64/MSYS2 or WSL).

## 1. Overview

A menu-driven ATM with PIN login (3 attempts), balance, deposit, withdrawal in multiples of 10, and a mini-statement of the last 5 transactions.

## 2. Requirements

- PIN check with a maximum of 3 attempts and card block.
- Deposit and withdraw with validation.
- Prevent overdraft.
- Keep the last 5 transactions (circular buffer).

## 3. Concepts Demonstrated

- Static (file-scope) state
- `switch` menu loop
- Circular array indexing with `%`
- `strtol`/`strtod` validation

## 4. Files

- `main.c`

## 5. Architecture / Design

Global `balance` and a `history[5][48]` ring buffer indexed by `hist_count % 5`. `login` returns 0 on failure or EOF. Money input rejects non-numbers, non-positive amounts and unrealistic sizes.

## 6. Build and Run

```bash
gcc -std=c17 -Wall -Wextra -Wpedantic main.c -o atm_simulation
./atm_simulation 
```

## 7. Sample Execution

Input supplied (typed by the user):

```text
9999
1234
1
2
250.50
3
100
3
35
3
99999
4
5
```

```text
Enter PIN: Wrong PIN (1/3).
Enter PIN: 
1) Balance  2) Deposit  3) Withdraw  4) Mini-statement  5) Exit
Choose: Balance: 500.00

1) Balance  2) Deposit  3) Withdraw  4) Mini-statement  5) Exit
Choose: Deposit amount: Deposited 250.50. New balance 750.50

1) Balance  2) Deposit  3) Withdraw  4) Mini-statement  5) Exit
Choose: Withdraw amount (multiples of 10): Dispensed 100.00. New balance 650.50

1) Balance  2) Deposit  3) Withdraw  4) Mini-statement  5) Exit
Choose: Withdraw amount (multiples of 10): Invalid amount.

1) Balance  2) Deposit  3) Withdraw  4) Mini-statement  5) Exit
Choose: Withdraw amount (multiples of 10): Invalid amount.

1) Balance  2) Deposit  3) Withdraw  4) Mini-statement  5) Exit
Choose: DEPOSIT       250.50  -> balance 750.50
WITHDRAW      100.00  -> balance 650.50

1) Balance  2) Deposit  3) Withdraw  4) Mini-statement  5) Exit
Choose: Thank you. Please take your card.
```


The transcripts above were captured from real runs of this program. Because the input is piped, the characters you would type are not echoed between prompts; in a terminal they appear after each prompt.

## 8. Input Validation and Error Handling

Invalid menu choices, amounts that are not multiples of 10, overdrafts and bad PINs are all rejected with a message. This is an educational simulation: the PIN is hard-coded and nothing is encrypted.

## 9. Possible Improvements

- Persist the balance in a file.
- Hash the PIN instead of storing it.
- Multiple accounts and cards.
- Daily withdrawal limit and receipt printing.

