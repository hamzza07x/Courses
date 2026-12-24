/*
 * Module 03: Data Types                            (C17)
 * Demonstrates: basic types, modifiers, sizeof, limits, conversions,
 * casting, and floating-point representation limits.
 * Type sizes are IMPLEMENTATION-DEFINED: never assume them.
 */
#include <stdio.h>
#include <limits.h>
#include <float.h>
#include <stdint.h>
#include <inttypes.h>

static void demo_sizes(void)
{
    printf("=== Demo 1: sizeof (bytes) ===\n");
    printf("char=%zu short=%zu int=%zu long=%zu long long=%zu\n",
           sizeof(char), sizeof(short), sizeof(int), sizeof(long), sizeof(long long));
    printf("float=%zu double=%zu long double=%zu\n",
           sizeof(float), sizeof(double), sizeof(long double));
    printf("void* (pointer)=%zu\n", sizeof(void *));
    /* void has no size in standard C: sizeof(void) is a GCC extension, never use it */
}

static void demo_limits(void)
{
    printf("\n=== Demo 2: ranges from <limits.h> and <float.h> ===\n");
    printf("signed char  : %d .. %d\n", SCHAR_MIN, SCHAR_MAX);
    printf("unsigned char: 0 .. %u\n", (unsigned)UCHAR_MAX);
    printf("short        : %d .. %d\n", SHRT_MIN, SHRT_MAX);
    printf("unsigned int : 0 .. %u\n", UINT_MAX);
    printf("int          : %d .. %d\n", INT_MIN, INT_MAX);
    printf("long long    : %lld .. %lld\n", LLONG_MIN, LLONG_MAX);
    printf("float  max=%e digits=%d epsilon=%e\n", (double)FLT_MAX, FLT_DIG, (double)FLT_EPSILON);
    printf("double max=%e digits=%d epsilon=%e\n", DBL_MAX, DBL_DIG, DBL_EPSILON);
}

static void demo_fixed_width(void)
{
    int32_t a = 2147483647;
    uint8_t b = 255;
    printf("\n=== Demo 3: fixed-width types from <stdint.h> ===\n");
    printf("int32_t max = %" PRId32 ", uint8_t max = %" PRIu8 "\n", a, b);
    printf("These have EXACT sizes, ideal for binary formats and hardware registers.\n");
}

static void demo_signed_unsigned(void)
{
    unsigned int u = 0;
    u = u - 1;                         /* unsigned wrap-around is DEFINED (modulo 2^N) */
    printf("\n=== Demo 4: signed vs unsigned ===\n");
    printf("0u - 1 = %u (wraps around, well-defined)\n", u);
    printf("Signed overflow (INT_MAX + 1) is UNDEFINED behavior: never rely on it.\n");
    signed char sc = -1;
    unsigned char uc = (unsigned char)sc;
    printf("(signed char)-1 viewed as unsigned char = %d\n", uc);
}

static void demo_conversions(void)
{
    printf("\n=== Demo 5: implicit and explicit conversion ===\n");
    int a = 7, b = 2;
    printf("7 / 2         = %d   (integer division)\n", a / b);
    printf("7 / 2.0       = %.2f (b promoted implicitly to double)\n", a / 2.0);
    printf("(double)7 / 2 = %.2f (explicit cast)\n", (double)a / b);
    printf("(double)(7 / 2) = %.2f (cast applied too late!)\n", (double)(a / b));
    double pi = 3.99;
    int truncated = (int)pi;           /* fractional part discarded, not rounded */
    printf("(int)3.99 = %d (truncation toward zero)\n", truncated);
    char c = 'A';
    int promoted = c + 1;              /* char promoted to int in arithmetic */
    printf("'A' + 1 = %d -> '%c'\n", promoted, (char)promoted);
}

static void demo_float_repr(void)
{
    printf("\n=== Demo 6: floating-point representation (introduction) ===\n");
    double x = 0.1 + 0.2;
    printf("0.1 + 0.2 = %.17f (not exactly 0.3: binary fractions)\n", x);
    printf("x == 0.3 ? %s\n", x == 0.3 ? "yes" : "no");
    double diff = x - 0.3;
    if (diff < 0) diff = -diff;
    printf("|x - 0.3| < DBL_EPSILON ? %s (compare with a tolerance)\n", diff < DBL_EPSILON ? "yes" : "no");
    printf("float has about %d significant decimal digits; 16777217.0f is stored as %.1f\n",
           FLT_DIG, (double)16777217.0f);
}

int main(void)
{
    demo_sizes();
    demo_limits();
    demo_fixed_width();
    demo_signed_unsigned();
    demo_conversions();
    demo_float_repr();
    return 0;
}
