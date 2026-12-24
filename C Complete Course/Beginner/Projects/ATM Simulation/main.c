/* ATM Simulation (Beginner project). C17. Educational only: PIN stored in code.
 * Features: PIN check (3 attempts), balance, deposit, withdraw (multiples of 10), mini-statement. */
#include <stdio.h>
#include <stdlib.h>

#define CORRECT_PIN 1234
#define MAX_PIN_TRIES 3
#define HISTORY 5

static double balance = 500.00;
static char history[HISTORY][48];
static int hist_count = 0;

static int read_long(const char *prompt, long *out)
{
    char buf[32], *end;
    printf("%s", prompt);
    if (!fgets(buf, sizeof buf, stdin)) return -1;
    long v = strtol(buf, &end, 10);
    if (end == buf || (*end != '\n' && *end != '\0')) return 0;
    *out = v; return 1;
}
static int read_money(const char *prompt, double *out)
{
    char buf[32], *end;
    printf("%s", prompt);
    if (!fgets(buf, sizeof buf, stdin)) return -1;
    double v = strtod(buf, &end);
    if (end == buf || (*end != '\n' && *end != '\0') || v <= 0 || v > 100000) return 0;
    *out = v; return 1;
}
static void record(const char *what, double amount)
{
    int slot = hist_count % HISTORY;
    snprintf(history[slot], sizeof history[slot], "%-9s %10.2f  -> balance %.2f", what, amount, balance);
    hist_count++;
}
static int login(void)
{
    for (int t = 1; t <= MAX_PIN_TRIES; t++) {
        long pin;
        int r = read_long("Enter PIN: ", &pin);
        if (r < 0) return 0;
        if (r == 1 && pin == CORRECT_PIN) return 1;
        printf("Wrong PIN (%d/%d).\n", t, MAX_PIN_TRIES);
    }
    printf("Card blocked.\n");
    return 0;
}

int main(void)
{
    if (!login()) return 1;
    for (;;) {
        long choice;
        printf("\n1) Balance  2) Deposit  3) Withdraw  4) Mini-statement  5) Exit\n");
        int r = read_long("Choose: ", &choice);
        if (r < 0 || (r == 1 && choice == 5)) break;
        if (r == 0) { printf("Invalid choice.\n"); continue; }
        double amt;
        switch (choice) {
        case 1: printf("Balance: %.2f\n", balance); break;
        case 2:
            if (read_money("Deposit amount: ", &amt) != 1) { printf("Invalid amount.\n"); break; }
            balance += amt; record("DEPOSIT", amt); printf("Deposited %.2f. New balance %.2f\n", amt, balance); break;
        case 3:
            if (read_money("Withdraw amount (multiples of 10): ", &amt) != 1 || (long)amt % 10 != 0 || amt != (long)amt) { printf("Invalid amount.\n"); break; }
            if (amt > balance) { printf("Insufficient funds.\n"); break; }
            balance -= amt; record("WITHDRAW", amt); printf("Dispensed %.2f. New balance %.2f\n", amt, balance); break;
        case 4:
            if (hist_count == 0) printf("No transactions yet.\n");
            for (int i = hist_count > HISTORY ? hist_count - HISTORY : 0; i < hist_count; i++) printf("%s\n", history[i % HISTORY]);
            break;
        default: printf("Invalid choice.\n");
        }
    }
    printf("Thank you. Please take your card.\n");
    return 0;
}
