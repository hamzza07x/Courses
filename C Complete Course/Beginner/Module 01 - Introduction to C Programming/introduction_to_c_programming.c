/*
 * Module 01: Introduction to C Programming        (C17)
 * Demonstrates: program structure, the build pipeline, what the compiler
 * tells you about itself, and the first "real" program with a result.
 * Build: gcc -std=c17 -Wall -Wextra -Wpedantic introduction_to_c_programming.c -o intro
 */
#include <stdio.h>   /* preprocessor directive: copies the declaration of printf */
#include <limits.h>  /* INT_MAX etc. */

/* ---- Demo 1: the classic first program -------------------------------- */
static void demo_hello(void)
{
    printf("=== Demo 1: first program ===\n");
    printf("Hello, C world!\n");
}

/* ---- Demo 2: what the toolchain defines for us ------------------------ */
static void demo_environment(void)
{
    printf("\n=== Demo 2: facts the compiler gives us ===\n");
#ifdef __STDC_VERSION__
    /* 201710L means C17, 201112L means C11, 199901L means C99 */
    printf("__STDC_VERSION__ = %ldL\n", (long)__STDC_VERSION__);
#else
    printf("Compiled as C89/C90 (no __STDC_VERSION__)\n");
#endif
    printf("__FILE__ = %s\n", __FILE__);
    printf("__LINE__ = %d\n", __LINE__);
    printf("CHAR_BIT = %d bits per byte on this system\n", CHAR_BIT);
    printf("INT_MAX  = %d\n", INT_MAX);
}

/* ---- Demo 3: the build pipeline as an ordered list -------------------- */
static void demo_pipeline(void)
{
    static const char *stages[] = {
        "1. Preprocessing : handles #include/#define  (gcc -E)",
        "2. Compilation   : C text -> assembly        (gcc -S)",
        "3. Assembly      : assembly -> object file   (gcc -c)",
        "4. Linking       : objects + libraries -> executable"
    };
    size_t count = sizeof stages / sizeof stages[0];
    printf("\n=== Demo 3: compilation pipeline ===\n");
    for (size_t i = 0; i < count; i++)
        printf("%s\n", stages[i]);
}

/* ---- Demo 4: a program that takes input data and computes ------------- */
static int add(int a, int b) { return a + b; }

static void demo_first_computation(void)
{
    int a = 20, b = 22;               /* variables: named storage */
    int sum = add(a, b);              /* function call */
    printf("\n=== Demo 4: a tiny computation ===\n");
    printf("%d + %d = %d\n", a, b, sum);
}

/* ---- Demo 5: C compared with other languages (static comparison) ------ */
static void demo_comparison(void)
{
    printf("\n=== Demo 5: C vs C++ vs Java vs Python (summary) ===\n");
    printf("%-8s | %-26s | %-22s\n", "Language", "Execution model", "Memory management");
    printf("%-8s | %-26s | %-22s\n", "C",      "compiled to machine code", "manual (malloc/free)");
    printf("%-8s | %-26s | %-22s\n", "C++",    "compiled to machine code", "manual + RAII");
    printf("%-8s | %-26s | %-22s\n", "Java",   "bytecode on the JVM (JIT)", "garbage collected");
    printf("%-8s | %-26s | %-22s\n", "Python", "interpreted bytecode",     "ref count + GC");
}

int main(void)                      /* execution begins here */
{
    demo_hello();
    demo_environment();
    demo_pipeline();
    demo_first_computation();
    demo_comparison();
    return 0;                       /* 0 tells the OS "success" */
}
