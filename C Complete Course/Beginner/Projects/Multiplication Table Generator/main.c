/* Multiplication Table Generator (Beginner project). C17. */
#include <stdio.h>
#include <stdlib.h>

static int ask(const char *prompt, int lo, int hi, int *out)
{
    char buf[32], *end;
    for (int i = 0; i < 5; i++) {
        printf("%s", prompt);
        if (!fgets(buf, sizeof buf, stdin)) return 0;
        long v = strtol(buf, &end, 10);
        if (end != buf && (*end == '\n' || *end == '\0') && v >= lo && v <= hi) { *out = (int)v; return 1; }
        printf("  Please enter a number from %d to %d.\n", lo, hi);
    }
    return 0;
}

int main(void)
{
    int n, upto, full;
    if (!ask("Table of which number (-1000..1000)? ", -1000, 1000, &n)) return 1;
    if (!ask("Up to which multiplier (1..100)? ", 1, 100, &upto)) return 1;
    printf("\nTable of %d\n", n);
    for (int i = 1; i <= upto; i++) printf("%d x %2d = %d\n", n, i, n * i);
    if (!ask("\nPrint a full grid 1..N (0 to skip, max 12)? ", 0, 12, &full)) return 1;
    if (full > 0) {
        printf("\n    |");
        for (int c = 1; c <= full; c++) printf("%4d", c);
        printf("\n----+");
        for (int c = 1; c <= full; c++) printf("----");
        printf("\n");
        for (int r = 1; r <= full; r++) {
            printf("%3d |", r);
            for (int c = 1; c <= full; c++) printf("%4d", r * c);
            printf("\n");
        }
    }
    return 0;
}
