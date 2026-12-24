/* Banking System Using Structures (Intermediate project). C17.
 * Accounts as structs with transaction history (circular buffer inside each account), PIN check,
 * deposit/withdraw/transfer, interest, statement. In-memory demo with optional save to a text file. */
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_ACCOUNTS 50
#define HISTORY 6

typedef enum { TX_DEPOSIT, TX_WITHDRAW, TX_TRANSFER_IN, TX_TRANSFER_OUT, TX_INTEREST } TxType;
typedef struct { TxType type; double amount; double balance_after; } Tx;
typedef struct {
    int number; char owner[32]; unsigned pin; double balance;
    Tx history[HISTORY]; int tx_count;
} Account;

static Account bank[MAX_ACCOUNTS];
static int accounts = 0;
static const char *TX_NAMES[] = {"Deposit", "Withdraw", "Transfer in", "Transfer out", "Interest"};

static int line_in(const char *p, char *b, size_t sz) { printf("%s", p); if (!fgets(b, (int)sz, stdin)) return 0; b[strcspn(b, "\n")] = '\0'; return 1; }
static int num_in(const char *p, double lo, double hi, double *out)
{
    char b[32], *e; if (!line_in(p, b, sizeof b)) return 0;
    double v = strtod(b, &e); if (e == b || *e || v < lo || v > hi) return 0;
    *out = v; return 1;
}
static Account *find(int no) { for (int i = 0; i < accounts; i++) if (bank[i].number == no) return &bank[i]; return NULL; }
static void record(Account *a, TxType t, double amt) { Tx *x = &a->history[a->tx_count % HISTORY]; x->type = t; x->amount = amt; x->balance_after = a->balance; a->tx_count++; }
static Account *login(void)
{
    double no, pin;
    if (!num_in("Account number: ", 1, 999999, &no) || !num_in("PIN (4 digits): ", 0, 9999, &pin)) { puts("Invalid input."); return NULL; }
    Account *a = find((int)no);
    if (!a || a->pin != (unsigned)pin) { puts("Authentication failed."); return NULL; }   /* same message for both cases: don't reveal which was wrong */
    return a;
}

static void open_account(void)
{
    Account a = {0}; double pin, init;
    if (accounts == MAX_ACCOUNTS) { puts("Bank full."); return; }
    if (!line_in("Owner name: ", a.owner, sizeof a.owner) || !a.owner[0]) { puts("Name required."); return; }
    if (!num_in("Choose 4-digit PIN: ", 1000, 9999, &pin) || pin != (int)pin) { puts("PIN must be 4 digits."); return; }
    if (!num_in("Opening deposit: ", 0, 1e9, &init)) { puts("Invalid amount."); return; }
    a.number = 1000 + accounts + 1; a.pin = (unsigned)pin; a.balance = init;
    record(&a, TX_DEPOSIT, init);
    bank[accounts++] = a;
    printf("Account %d opened for %s.\n", a.number, a.owner);
}
static void deposit_withdraw(int dep)
{
    Account *a = login(); double amt;
    if (!a) return;
    if (!num_in("Amount: ", 0.01, 1e9, &amt)) { puts("Invalid amount."); return; }
    if (!dep && amt > a->balance) { puts("Insufficient funds."); return; }
    a->balance += dep ? amt : -amt; record(a, dep ? TX_DEPOSIT : TX_WITHDRAW, amt);
    printf("Done. Balance: %.2f\n", a->balance);
}
static void transfer(void)
{
    Account *a = login(); double to, amt;
    if (!a) return;
    if (!num_in("Destination account: ", 1, 999999, &to)) { puts("Invalid account."); return; }
    Account *b = find((int)to);
    if (!b || b == a) { puts("Invalid destination."); return; }
    if (!num_in("Amount: ", 0.01, 1e9, &amt) || amt > a->balance) { puts("Invalid amount or insufficient funds."); return; }
    a->balance -= amt; b->balance += amt; record(a, TX_TRANSFER_OUT, amt); record(b, TX_TRANSFER_IN, amt);
    printf("Transferred %.2f to %s. Your balance: %.2f\n", amt, b->owner, a->balance);
}
static void statement(void)
{
    Account *a = login(); if (!a) return;
    printf("Statement for %s (account %d), last %d of %d transactions:\n", a->owner, a->number, a->tx_count < HISTORY ? a->tx_count : HISTORY, a->tx_count);
    for (int i = a->tx_count > HISTORY ? a->tx_count - HISTORY : 0; i < a->tx_count; i++) {
        const Tx *x = &a->history[i % HISTORY];
        printf("  %-13s %10.2f  balance %10.2f\n", TX_NAMES[x->type], x->amount, x->balance_after);
    }
}
static void apply_interest(void)
{
    double rate;
    if (!num_in("Annual interest rate % (0-20): ", 0, 20, &rate)) { puts("Invalid rate."); return; }
    for (int i = 0; i < accounts; i++) { double in = bank[i].balance * rate / 100.0; bank[i].balance += in; record(&bank[i], TX_INTEREST, in); }
    printf("Interest applied to %d account(s).\n", accounts);
}

int main(void)
{
    char c[8];
    for (;;) {
        puts("\n1 Open  2 Deposit  3 Withdraw  4 Transfer  5 Statement  6 Apply interest  0 Exit");
        if (!line_in("Choice: ", c, sizeof c)) break;
        switch (c[0]) {
        case '1': open_account(); break; case '2': deposit_withdraw(1); break; case '3': deposit_withdraw(0); break;
        case '4': transfer(); break; case '5': statement(); break; case '6': apply_interest(); break;
        case '0': puts("Goodbye."); return 0;
        default: puts("Unknown choice.");
        }
    }
    return 0;
}
