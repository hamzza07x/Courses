# Inventory Management System

> **Level:** Intermediate | **Platform:** Portable standard C (Linux, macOS, Windows with MinGW-w64/MSYS2 or WSL).

## 1. Overview

Track stock for items identified by SKU: receive and sell stock, flag low stock and compute total inventory value.

## 2. Requirements

- Items with SKU, name, quantity and unit price.
- Refuse to sell more than is in stock.
- Report value per item and in total, flagging items at or below 5 units.
- Persist to a text file.

## 3. Concepts Demonstrated

- Structs and arrays
- Floating-point money caveat
- Validation helper functions
- Reports with formatted output

## 4. Files

- `main.c`

## 5. Architecture / Design

A fixed `Item inv[MAX_ITEMS]`; `adjust(+1/-1)` shares code for receiving and selling. Money is stored as `double` **for simplicity**; real accounting code uses integer cents.

## 6. Build and Run

```bash
gcc -std=c17 -Wall -Wextra -Wpedantic main.c -o inventory_management_system
./inventory_management_system inventory.txt
```

## 7. Sample Execution

Input supplied (typed by the user):

```text
1
1001
USB Cable
40
3.50
1
1002
Keyboard
4
25
3
1001
15
3
1002
10
2
1002
20
4
0
```

```text
0 item(s) loaded.

1 Add item  2 Receive stock  3 Sell stock  4 Report  0 Save & Exit
Choice: SKU (1-999999): Name: Quantity: Unit price: Item added.

1 Add item  2 Receive stock  3 Sell stock  4 Report  0 Save & Exit
Choice: SKU (1-999999): Name: Quantity: Unit price: Item added.

1 Add item  2 Receive stock  3 Sell stock  4 Report  0 Save & Exit
Choice: SKU: Quantity sold: USB Cable now has 25 in stock.

1 Add item  2 Receive stock  3 Sell stock  4 Report  0 Save & Exit
Choice: SKU: Quantity sold: Only 4 in stock.

1 Add item  2 Receive stock  3 Sell stock  4 Report  0 Save & Exit
Choice: SKU: Quantity received: Keyboard now has 24 in stock.

1 Add item  2 Receive stock  3 Sell stock  4 Report  0 Save & Exit
Choice: SKU     Name                   Qty      Price        Value
1001    USB Cable               25       3.50        87.50
1002    Keyboard                24      25.00       600.00
Total inventory value: 687.50

1 Add item  2 Receive stock  3 Sell stock  4 Report  0 Save & Exit
Choice: Saved. Bye.
```

**Second run** with input `2 / 4 / 0` (data loaded from the file saved by the first run):

```text
2 item(s) loaded.

1 Add item  2 Receive stock  3 Sell stock  4 Report  0 Save & Exit
Choice: SKU: No such item.

1 Add item  2 Receive stock  3 Sell stock  4 Report  0 Save & Exit
Choice: Saved. Bye.
```

The transcripts above were captured from real runs of this program. Because the input is piped, the characters you would type are not echoed between prompts; in a terminal they appear after each prompt.

## 8. Input Validation and Error Handling

Quantities must be whole non-negative numbers, prices non-negative, SKUs unique and in range.

## 9. Possible Improvements

- Store money as integer cents.
- Reorder points and supplier data.
- Transaction log file.
- Sort the report by value or name.

