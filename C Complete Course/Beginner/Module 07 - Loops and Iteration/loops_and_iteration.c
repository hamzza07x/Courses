/*
 * Module 07: Loops and Iteration                   (C17)
 * Demonstrates: for, while, do-while, nested loops, infinite loops with
 * break, continue, loop control variables, and classic loop mistakes.
 */
#include <stdio.h>

static void demo_for(void)
{
    printf("for: ");
    for (int i = 1; i <= 5; i++) printf("%d ", i);        /* init; condition; update */
    printf("\nfor (counting down by 2): ");
    for (int i = 10; i > 0; i -= 2) printf("%d ", i);
    printf("\nfor (several control variables): ");
    for (int lo = 0, hi = 5; lo < hi; lo++, hi--) printf("(%d,%d) ", lo, hi);
    printf("\n");
}

static void demo_while(void)
{
    int n = 12345, digits = 0, sum = 0;
    int copy = n;
    while (copy > 0) {                   /* pre-test: may run zero times */
        sum += copy % 10;
        copy /= 10;
        digits++;
    }
    printf("while: %d has %d digits, digit sum %d\n", n, digits, sum);
}

static void demo_do_while(void)
{
    int tries = 0, value = 100;
    do {                                  /* post-test: runs at least once */
        value /= 3;
        tries++;
    } while (value > 1);
    printf("do-while: divided by 3 until <=1 took %d steps (value=%d)\n", tries, value);
}

static void demo_nested(void)
{
    printf("nested loops (triangle):\n");
    for (int row = 1; row <= 4; row++) {
        for (int col = 1; col <= row; col++) printf("* ");
        printf("\n");
    }
    printf("multiplication grid 3x4:\n");
    for (int r = 1; r <= 3; r++) {
        for (int c = 1; c <= 4; c++) printf("%3d", r * c);
        printf("\n");
    }
}

static void demo_break_continue_infinite(void)
{
    int n = 0, found = -1;
    for (;;) {                            /* intentional infinite loop, exits via break */
        n++;
        if (n % 2 == 0) continue;         /* skip even numbers */
        if (n * n > 200) { found = n; break; }
    }
    printf("infinite loop + continue + break: first odd n with n*n>200 is %d\n", found);
    printf("continue demo (skip multiples of 3 up to 10): ");
    for (int i = 1; i <= 10; i++) { if (i % 3 == 0) continue; printf("%d ", i); }
    printf("\n");
}

static void demo_search_nested_break(void)
{
    int grid[3][3] = {{1,2,3},{4,5,6},{7,8,9}};
    int target = 6, fr = -1, fc = -1;
    for (int r = 0; r < 3 && fr < 0; r++)       /* break only exits ONE loop: use a flag */
        for (int c = 0; c < 3; c++)
            if (grid[r][c] == target) { fr = r; fc = c; break; }
    printf("nested search: %d found at row %d col %d\n", target, fr, fc);
}

static void demo_mistakes(void)
{
    printf("common mistakes (safe versions shown):\n");
    int count = 0;
    for (int i = 0; i < 5; i++) count++;          /* correct: runs 5 times, i = 0..4 */
    printf("  off-by-one: i<5 runs %d times; i<=5 would run 6.\n", count);
    printf("  float counters drift: ");
    int steps = 0;
    for (double x = 0.0; steps < 10; x += 0.1, steps++) { }
    printf("after 10 additions of 0.1 the loop count was controlled by an int (%d), not by x==1.0\n", steps);
    printf("  semicolon after for(...) makes an EMPTY body; unsigned i>=0 is always true.\n");
}

int main(void)
{
    demo_for();
    demo_while();
    demo_do_while();
    demo_nested();
    demo_break_continue_infinite();
    demo_search_nested_break();
    demo_mistakes();
    return 0;
}
