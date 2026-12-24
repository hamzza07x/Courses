# Banking System Using Structures

> **Level:** Intermediate | **Platform:** Portable standard C (Linux, macOS, Windows with MinGW-w64/MSYS2 or WSL).

## 1. Overview

An in-memory bank: open accounts with a 4-digit PIN, deposit, withdraw, transfer, apply interest and print a statement of the last 6 transactions per account.

## 2. Requirements

- `Account` struct containing a circular transaction history array.
- PIN authentication with a generic failure message.
- Overdraft prevention.
- Interest applied to every account.

## 3. Concepts Demonstrated

- Nested structs and enums
- Circular buffer inside a struct
- Function decomposition
- Authentication flow

## 4. Files

- `main.c`

## 5. Architecture / Design

`record()` writes into `history[tx_count % HISTORY]`; the statement prints the last `min(tx_count, HISTORY)` entries in order. `login()` returns the same message for a wrong account or a wrong PIN so an attacker cannot tell which one was wrong.

## 6. Build and Run

```bash
gcc -std=c17 -Wall -Wextra -Wpedantic main.c -o banking_system_using_structures
./banking_system_using_structures 
```

## 7. Sample Execution

Input supplied (typed by the user):

```text
1
Alice
1234
500
1
Bob
4321
100
2
1001
1234
250
3
1002
4321
40
3
1002
4321
1000
4
1001
1234
1002
300
6
2
5
1001
9999
5
1001
1234
0
```

```text

1 Open  2 Deposit  3 Withdraw  4 Transfer  5 Statement  6 Apply interest  0 Exit
Choice: Owner name: Choose 4-digit PIN: Opening deposit: Account 1001 opened for Alice.

1 Open  2 Deposit  3 Withdraw  4 Transfer  5 Statement  6 Apply interest  0 Exit
Choice: Owner name: Choose 4-digit PIN: Opening deposit: Account 1002 opened for Bob.

1 Open  2 Deposit  3 Withdraw  4 Transfer  5 Statement  6 Apply interest  0 Exit
Choice: Account number: PIN (4 digits): Amount: Done. Balance: 750.00

1 Open  2 Deposit  3 Withdraw  4 Transfer  5 Statement  6 Apply interest  0 Exit
Choice: Account number: PIN (4 digits): Amount: Done. Balance: 60.00

1 Open  2 Deposit  3 Withdraw  4 Transfer  5 Statement  6 Apply interest  0 Exit
Choice: Account number: PIN (4 digits): Amount: Insufficient funds.

1 Open  2 Deposit  3 Withdraw  4 Transfer  5 Statement  6 Apply interest  0 Exit
Choice: Account number: PIN (4 digits): Destination account: Amount: Transferred 300.00 to Bob. Your balance: 450.00

1 Open  2 Deposit  3 Withdraw  4 Transfer  5 Statement  6 Apply interest  0 Exit
Choice: Annual interest rate % (0-20): Interest applied to 2 account(s).

1 Open  2 Deposit  3 Withdraw  4 Transfer  5 Statement  6 Apply interest  0 Exit
Choice: Account number: PIN (4 digits): Authentication failed.

1 Open  2 Deposit  3 Withdraw  4 Transfer  5 Statement  6 Apply interest  0 Exit
Choice: Account number: PIN (4 digits): Statement for Alice (account 1001), last 4 of 4 transactions:
  Deposit           500.00  balance     500.00
  Deposit           250.00  balance     750.00
  Transfer out      300.00  balance     450.00
  Interest            9.00  balance     459.00

1 Open  2 Deposit  3 Withdraw  4 Transfer  5 Statement  6 Apply interest  0 Exit
Choice: Goodbye.
```


No data file is used: all state is in memory. The transcript was captured from a real run.

## 8. Input Validation and Error Handling

All numbers are range-checked. PINs are stored in plain text because this is a teaching simulation: a real system stores a salted slow hash and never the PIN.

## 9. Possible Improvements

- Persist accounts to a file (with hashed PINs).
- Lock an account after 3 failed PIN attempts.
- Money in integer cents.
- Account types (savings/current) using a tagged union.

