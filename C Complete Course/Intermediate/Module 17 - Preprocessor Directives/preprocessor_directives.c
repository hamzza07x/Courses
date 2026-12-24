/*
 * Module 17: Preprocessor Directives               (C17)
 * Demonstrates: #include, #define (object-like, function-like), #undef,
 * stringizing (#) and pasting (##), conditional compilation, header
 * guards, predefined macros, and the classic macro pitfalls.
 * Try: gcc -E preprocessor_directives.c | tail -40     (see the expanded code)
 *      gcc -DDEBUG_LEVEL=2 ...                         (override a macro from the command line)
 */
#include <stdio.h>
#include <string.h>

#define PI 3.14159265358979          /* object-like macro */
#define MAX_ITEMS 10
#define SQUARE(x) ((x) * (x))        /* function-like macro: parenthesize arguments AND the whole body */
#define MAX(a, b) ((a) > (b) ? (a) : (b))
#define STR(x) #x                    /* stringizing: turns the argument into a string literal */
#define CONCAT(a, b) a##b            /* token pasting */
#define LOG(fmt, ...) printf("[%s:%d] " fmt "\n", __FILE__, __LINE__, __VA_ARGS__)   /* variadic macro (C99) */

#ifndef DEBUG_LEVEL
#define DEBUG_LEVEL 1                /* default value unless -DDEBUG_LEVEL=n was given */
#endif

#if DEBUG_LEVEL >= 2
#define TRACE(msg) printf("TRACE: %s\n", msg)
#elif DEBUG_LEVEL == 1
#define TRACE(msg) printf("trace (level 1): %s\n", msg)
#else
#define TRACE(msg) ((void)0)         /* compiled away completely */
#endif

#if defined(_WIN32)
#define PLATFORM "Windows"
#elif defined(__linux__)
#define PLATFORM "Linux"
#elif defined(__APPLE__)
#define PLATFORM "macOS"
#else
#define PLATFORM "unknown"
#endif

#define TEMP_LIMIT 50
#undef TEMP_LIMIT                    /* remove a macro definition */
#define TEMP_LIMIT 75                /* ...so it can be redefined */

static int calls = 0;
static int counted(int v) { calls++; return v; }

int main(void)
{
    printf("=== object-like and function-like macros ===\n");
    printf("PI=%.5f MAX_ITEMS=%d SQUARE(5)=%d MAX(3,8)=%d\n", PI, MAX_ITEMS, SQUARE(5), MAX(3, 8));
    printf("STR(hello world) -> \"%s\", STR(MAX_ITEMS) -> \"%s\" (not expanded!)\n", STR(hello world), STR(MAX_ITEMS));
    int CONCAT(var, 1) = 42;                            /* declares 'var1' */
    printf("CONCAT(var,1) created variable var1 = %d\n", var1);
    LOG("variadic macro with %d args: %s", 2, "ok");

    printf("\n=== conditional compilation ===\n");
    TRACE("this line depends on DEBUG_LEVEL");
    printf("DEBUG_LEVEL=%d, platform=%s, TEMP_LIMIT=%d\n", DEBUG_LEVEL, PLATFORM, TEMP_LIMIT);

    printf("\n=== predefined macros ===\n");
    printf("__FILE__=%s __LINE__=%d __DATE__=%s __TIME__=%s\n", __FILE__, __LINE__, __DATE__, __TIME__);
    printf("__STDC__=%d __STDC_VERSION__=%ldL __func__=%s\n", __STDC__, (long)__STDC_VERSION__, __func__);

    printf("\n=== macro pitfalls ===\n");
#define BAD_SQUARE(x) x * x
    printf("BAD_SQUARE(2+3) = %d (expands to 2+3*2+3), correct SQUARE(2+3) = %d\n", BAD_SQUARE(2 + 3), SQUARE(2 + 3));
    int r = SQUARE(counted(4));                          /* argument evaluated TWICE: side effects repeat */
    printf("SQUARE(counted(4)) = %d but counted() ran %d times\n", r, calls);
    printf("Prefer 'static inline' functions: typed, evaluated once, debuggable.\n");
    printf("Header guards (#ifndef X_H / #define X_H / #endif or #pragma once) prevent double inclusion, see storage_classes.h in Module 16.\n");
    return 0;
}
