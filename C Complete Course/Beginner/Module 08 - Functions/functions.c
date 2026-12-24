/*
 * Module 08: Functions                              (C17)
 * Demonstrates: declaration (prototype), definition, calls, parameters,
 * return values, call by value, scope, globals, and recursion.
 */
#include <stdio.h>

/* ---- Function declarations (prototypes) ------------------------------- */
int    add(int a, int b);
double average(int total, int count);
void   print_banner(const char *title);
int    is_prime(int n);
void   try_to_change(int x);
long   factorial(int n);
long   fibonacci(int n);
void   countdown(int n);
int    next_ticket(void);

int global_counter = 100;                  /* global variable: file scope, static storage */

/* ---- Function definitions --------------------------------------------- */
int add(int a, int b) { return a + b; }    /* a, b are parameters; callers pass arguments */

double average(int total, int count)
{
    if (count == 0) return 0.0;            /* guard against division by zero */
    return (double)total / count;
}

void print_banner(const char *title)       /* void: returns nothing */
{
    printf("---- %s ----\n", title);
}

int is_prime(int n)
{
    if (n < 2) return 0;
    for (int d = 2; d * d <= n; d++)
        if (n % d == 0) return 0;
    return 1;
}

void try_to_change(int x)                  /* receives a COPY of the argument */
{
    x = x * 10;
    printf("  inside try_to_change: x = %d\n", x);
}

long factorial(int n)                      /* recursion: base case + recursive case */
{
    if (n <= 1) return 1;                  /* base case */
    return n * factorial(n - 1);
}

long fibonacci(int n)                      /* correct but exponential: for teaching only */
{
    if (n < 2) return n;
    return fibonacci(n - 1) + fibonacci(n - 2);
}

void countdown(int n)
{
    if (n == 0) { printf("liftoff!\n"); return; }
    printf("%d ", n);
    countdown(n - 1);
}

int next_ticket(void)
{
    global_counter++;                      /* functions can use/modify globals (use sparingly) */
    return global_counter;
}

static void demo_scope(void)
{
    int x = 1;                             /* local to demo_scope */
    printf("outer x = %d\n", x);
    {
        int x = 2;                         /* block scope: shadows the outer x */
        printf("inner x = %d\n", x);
    }
    printf("outer x again = %d\n", x);
}

int main(void)
{
    print_banner("Calling and returning");
    printf("add(3, 4) = %d\n", add(3, 4));
    printf("average(17, 4) = %.2f\n", average(17, 4));

    print_banner("Call by value");
    int n = 5;
    try_to_change(n);
    printf("  after the call, n is still %d\n", n);

    print_banner("Return values in conditions");
    for (int i = 10; i <= 20; i++) if (is_prime(i)) printf("%d ", i);
    printf("<- primes between 10 and 20\n");

    print_banner("Scope");
    demo_scope();
    printf("global_counter before=%d\n", global_counter);
    int t1 = next_ticket();                /* separate statements: argument evaluation order is unspecified */
    int t2 = next_ticket();
    printf("tickets issued: %d, %d (global_counter now %d)\n", t1, t2, global_counter);

    print_banner("Recursion");
    printf("5! = %ld, 10! = %ld\n", factorial(5), factorial(10));
    printf("fibonacci(0..9): ");
    for (int i = 0; i < 10; i++) printf("%ld ", fibonacci(i));
    printf("\ncountdown: ");
    countdown(5);
    return 0;
}
