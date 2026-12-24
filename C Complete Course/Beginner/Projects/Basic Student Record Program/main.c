/* Basic Student Record Program (Beginner project). C17.
 * Parallel arrays (structs come in Module 14). Add, list, search by roll, search by name, average, top student. */
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX 30
#define NAME_LEN 30

static int    roll[MAX];
static char   name[MAX][NAME_LEN];
static double marks[MAX];
static int    n = 0;

static int get_line(const char *p, char *b, size_t s)
{
    printf("%s", p);
    if (!fgets(b, (int)s, stdin)) return 0;
    b[strcspn(b, "\n")] = '\0';
    return 1;
}
static int get_double(const char *p, double *out, double lo, double hi)
{
    char b[40], *e;
    if (!get_line(p, b, sizeof b)) return 0;
    double v = strtod(b, &e);
    if (e == b || *e != '\0' || v < lo || v > hi) return 0;
    *out = v; return 1;
}
static void add(void)
{
    if (n == MAX) { puts("Record book is full."); return; }
    double r, m; char nm[NAME_LEN];
    if (!get_double("Roll number (1-9999): ", &r, 1, 9999)) { puts("Invalid roll."); return; }
    for (int i = 0; i < n; i++) if (roll[i] == (int)r) { puts("Duplicate roll number."); return; }
    if (!get_line("Name: ", nm, sizeof nm) || nm[0] == '\0') { puts("Name required."); return; }
    if (!get_double("Marks (0-100): ", &m, 0, 100)) { puts("Invalid marks."); return; }
    roll[n] = (int)r; snprintf(name[n], NAME_LEN, "%s", nm); marks[n] = m; n++;
    puts("Added.");
}
static void list(void)
{
    if (n == 0) { puts("No records."); return; }
    printf("%-6s %-20s %6s\n", "Roll", "Name", "Marks");
    for (int i = 0; i < n; i++) printf("%-6d %-20s %6.1f\n", roll[i], name[i], marks[i]);
}
static void search_name(void)
{
    char q[NAME_LEN]; int found = 0;
    if (!get_line("Name contains: ", q, sizeof q) || q[0] == '\0') return;
    for (int i = 0; i < n; i++) {
        char lower_n[NAME_LEN], lower_q[NAME_LEN];
        for (size_t k = 0; k < NAME_LEN; k++) { lower_n[k] = (char)tolower((unsigned char)name[i][k]); if (!name[i][k]) break; }
        for (size_t k = 0; k < NAME_LEN; k++) { lower_q[k] = (char)tolower((unsigned char)q[k]); if (!q[k]) break; }
        if (strstr(lower_n, lower_q)) { printf("%d %s %.1f\n", roll[i], name[i], marks[i]); found = 1; }
    }
    if (!found) puts("No match.");
}
static void stats(void)
{
    if (n == 0) { puts("No records."); return; }
    double sum = 0; int top = 0;
    for (int i = 0; i < n; i++) { sum += marks[i]; if (marks[i] > marks[top]) top = i; }
    printf("Students: %d  Average: %.2f  Top: %s (%.1f)\n", n, sum / n, name[top], marks[top]);
}

int main(void)
{
    char c[8];
    for (;;) {
        puts("\n1 Add  2 List  3 Search by name  4 Statistics  0 Exit");
        if (!get_line("Choice: ", c, sizeof c)) break;
        switch (c[0]) {
        case '1': add(); break;
        case '2': list(); break;
        case '3': search_name(); break;
        case '4': stats(); break;
        case '0': puts("Bye."); return 0;
        default: puts("Unknown choice.");
        }
    }
    return 0;
}
