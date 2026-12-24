# Simple Banking System

> **Level:** Beginner | **Platform:** Portable standard C (Linux, macOS, Windows with MinGW-w64/MSYS2 or WSL).

## 1. Overview

Create accounts, deposit, withdraw, transfer money and list all balances, using parallel arrays.

## 2. Requirements

- Up to 20 accounts with auto-numbered IDs.
- Deposit, withdraw, transfer with validation.
- List accounts in a table.

## 3. Concepts Demonstrated

- Parallel arrays (`acc_no`, `acc_name`, `acc_bal`)
- String copying with explicit termination
- Helper functions and a search function
- Menu loop

## 4. Files

- `main.c`

## 5. Architecture / Design

Each account index `i` is shared by three arrays. `find` maps an account number to an index; transactions use a signed multiplier to share code between deposit and withdraw.

## 6. Build and Run

```bash
gcc -std=c17 -Wall -Wextra -Wpedantic main.c -o simple_banking_system
./simple_banking_system 
```

## 7. Sample Execution

Input supplied (typed by the user):

```text
1
Alice
500
1
Bob
100
2
1001
250
3
1002
500
4
1001
1002
300
5
0
```

```text

1 Create  2 Deposit  3 Withdraw  4 Transfer  5 List  0 Exit
Choice: Holder name: Opening deposit: Account 1001 created for Alice.

1 Create  2 Deposit  3 Withdraw  4 Transfer  5 List  0 Exit
Choice: Holder name: Opening deposit: Account 1002 created for Bob.

1 Create  2 Deposit  3 Withdraw  4 Transfer  5 List  0 Exit
Choice: Account number: Amount: OK. Alice's balance: 750.00

1 Create  2 Deposit  3 Withdraw  4 Transfer  5 List  0 Exit
Choice: Account number: Amount: Insufficient funds.

1 Create  2 Deposit  3 Withdraw  4 Transfer  5 List  0 Exit
Choice: From account: To account: Amount: Transferred 300.00 from 1001 to 1002.

1 Create  2 Deposit  3 Withdraw  4 Transfer  5 List  0 Exit
Choice: No.    Name                    Balance
1001   Alice                    450.00
1002   Bob                      400.00

1 Create  2 Deposit  3 Withdraw  4 Transfer  5 List  0 Exit
Choice: Goodbye.
```


The transcripts above were captured from real runs of this program. Because the input is piped, the characters you would type are not echoed between prompts; in a terminal they appear after each prompt.

## 8. Input Validation and Error Handling

Invalid numbers, missing accounts, negative or zero amounts, overdrafts and self-transfers are rejected.

## 9. Possible Improvements

- Replace parallel arrays by an array of structs (Module 14).
- Persist accounts to a file (Module 18).
- Add transaction history and interest.
- Add PIN-protected accounts.

