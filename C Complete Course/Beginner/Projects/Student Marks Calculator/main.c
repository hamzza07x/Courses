/* Student Marks Calculator (Beginner project). C17. */
#include <stdio.h>
#include <stdlib.h>

#define MAX_SUBJECTS 10

static int read_int_in_range(const char *prompt, int lo, int hi, int *out)
{
    char buf[32], *end;
    for (int attempts = 0; attempts < 5; attempts++) {
        printf("%s", prompt);
        if (!fgets(buf, sizeof buf, stdin)) return 0;
        long v = strtol(buf, &end, 10);
        if (end != buf && (*end == '\n' || *end == '\0') && v >= lo && v <= hi) { *out = (int)v; return 1; }
        printf("  Enter a whole number from %d to %d.\n", lo, hi);
    }
    return 0;
}

static char grade_for(double pct)
{
    if (pct >= 90) return 'A';
    if (pct >= 80) return 'B';
    if (pct >= 70) return 'C';
    if (pct >= 60) return 'D';
    return 'F';
}

int main(void)
{
    int n, marks[MAX_SUBJECTS], total = 0, hi = 0, lo = 100;
    if (!read_int_in_range("Number of subjects (1-10): ", 1, MAX_SUBJECTS, &n)) return 1;
    for (int i = 0; i < n; i++) {
        char prompt[32];
        snprintf(prompt, sizeof prompt, "Marks for subject %d (0-100): ", i + 1);
        if (!read_int_in_range(prompt, 0, 100, &marks[i])) return 1;
        total += marks[i];
        if (marks[i] > hi) hi = marks[i];
        if (marks[i] < lo) lo = marks[i];
    }
    double pct = (double)total / n;
    printf("\n--- Result ---\nTotal: %d / %d\nPercentage: %.2f%%\nHighest: %d  Lowest: %d\nGrade: %c (%s)\n",
           total, n * 100, pct, hi, lo, grade_for(pct), pct >= 60 ? "PASS" : "FAIL");
    return 0;
}
