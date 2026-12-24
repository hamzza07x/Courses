/* Simple Banking System (Beginner project). C17. Uses parallel arrays (structs come in Module 14). */
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_ACCOUNTS 20
#define NAME_LEN 32

static int    acc_no[MAX_ACCOUNTS];
static char   acc_name[MAX_ACCOUNTS][NAME_LEN];
static double acc_bal[MAX_ACCOUNTS];
static int    count = 0;

static int read_line(const char *prompt, char *buf, size_t size)
{
    printf("%s", prompt);
    if (!fgets(buf, (int)size, stdin)) return 0;
    buf[strcspn(buf, "\n")] = '\0';
    return 1;
}
static int read_number(const char *prompt, double *out)
{
    char b[48], *end;
    if (!read_line(prompt, b, sizeof b)) return 0;
    double v = strtod(b, &end);
    if (end == b || *end != '\0') return 0;
    *out = v; return 1;
}
static int find(int no) { for (int i = 0; i < count; i++) if (acc_no[i] == no) return i; return -1; }

static void create_account(void)
{
    char name[NAME_LEN]; double init;
    if (count == MAX_ACCOUNTS) { printf("Bank is full.\n"); return; }
    if (!read_line("Holder name: ", name, sizeof name) || name[0] == '\0') { printf("Name required.\n"); return; }
    if (!read_number("Opening deposit: ", &init) || init < 0) { printf("Invalid amount.\n"); return; }
    acc_no[count] = 1001 + count;
    snprintf(acc_name[count], NAME_LEN, "%s", name);                /* bounded and always terminated (strncpy is neither) */
    acc_bal[count] = init;
    printf("Account %d created for %s.\n", acc_no[count], acc_name[count]);
    count++;
}
static void transact(int sign)
{
    double n, amt;
    if (!read_number("Account number: ", &n)) { printf("Invalid.\n"); return; }
    int i = find((int)n);
    if (i < 0) { printf("No such account.\n"); return; }
    if (!read_number("Amount: ", &amt) || amt <= 0) { printf("Invalid amount.\n"); return; }
    if (sign < 0 && amt > acc_bal[i]) { printf("Insufficient funds.\n"); return; }
    acc_bal[i] += sign * amt;
    printf("OK. %s's balance: %.2f\n", acc_name[i], acc_bal[i]);
}
static void transfer(void)
{
    double a, b, amt;
    if (!read_number("From account: ", &a) || !read_number("To account: ", &b) || !read_number("Amount: ", &amt)) { printf("Invalid.\n"); return; }
    int i = find((int)a), j = find((int)b);
    if (i < 0 || j < 0 || i == j) { printf("Invalid accounts.\n"); return; }
    if (amt <= 0 || amt > acc_bal[i]) { printf("Invalid or insufficient amount.\n"); return; }
    acc_bal[i] -= amt; acc_bal[j] += amt;
    printf("Transferred %.2f from %d to %d.\n", amt, acc_no[i], acc_no[j]);
}
static void list_accounts(void)
{
    printf("%-6s %-20s %10s\n", "No.", "Name", "Balance");
    for (int i = 0; i < count; i++) printf("%-6d %-20s %10.2f\n", acc_no[i], acc_name[i], acc_bal[i]);
}

int main(void)
{
    char c[8];
    for (;;) {
        printf("\n1 Create  2 Deposit  3 Withdraw  4 Transfer  5 List  0 Exit\n");
        if (!read_line("Choice: ", c, sizeof c)) break;
        switch (c[0]) {
        case '1': create_account(); break;
        case '2': transact(+1); break;
        case '3': transact(-1); break;
        case '4': transfer(); break;
        case '5': list_accounts(); break;
        case '0': printf("Goodbye.\n"); return 0;
        default: printf("Unknown choice.\n");
        }
    }
    return 0;
}
